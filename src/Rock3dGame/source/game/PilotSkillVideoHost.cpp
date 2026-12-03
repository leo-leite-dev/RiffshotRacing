#include "stdafx.h"

#include "game/PilotSkillVideoHost.h"

#include <mfapi.h>
#include <mferror.h>
#include <mfidl.h>
#include <mfreadwrite.h>
#include <propvarutil.h>

#include <algorithm>
#include <chrono>

namespace r3d
{

namespace game
{

namespace n
{

namespace
{

const unsigned cMaxPilotSkillVideoWidth = 1920;
const unsigned cMaxPilotSkillVideoHeight = 1080;

std::string HResultText(HRESULT result)
{
	return lsl::StrFmt("0x%08lX", static_cast<unsigned long>(result));
}

}

PilotSkillVideoHost::PilotSkillVideoHost():
	_loadAttempted(false), _visible(false), _stopRequested(false),
	_frameWidth(0), _frameHeight(0), _frameReady(false), _frameSerial(0),
	_lastCopiedSerial(0), _decodeError(0), _errorReported(false)
{
}

PilotSkillVideoHost::~PilotSkillVideoHost()
{
	StopVideo();
}

void PilotSkillVideoHost::StartVideo()
{
	if (_loadAttempted || _path.empty())
		return;

	_loadAttempted = true;
	_stopRequested.store(false);
	try
	{
		_decoderThread = std::thread(&PilotSkillVideoHost::DecodeVideo, this);
	}
	catch (const std::exception& error)
	{
		LSL_LOG(std::string("Could not start pilot skill video decoder: ") + error.what());
	}
}

void PilotSkillVideoHost::StopVideo()
{
	_stopRequested.store(true);
	_waitCondition.notify_all();
	if (_decoderThread.joinable())
		_decoderThread.join();
	_stopRequested.store(false);
}

void PilotSkillVideoHost::ClearFrame()
{
	std::lock_guard<std::mutex> lock(_frameMutex);
	_frame.clear();
	_frameWidth = 0;
	_frameHeight = 0;
	_frameReady = false;
	_frameSerial = 0;
	_lastCopiedSerial = 0;
}

void PilotSkillVideoHost::DecodeVideo()
{
	const HRESULT comResult = CoInitializeEx(NULL, COINIT_MULTITHREADED);
	if (FAILED(comResult))
	{
		_decodeError.store(static_cast<long>(comResult));
		return;
	}

	HRESULT hr = MFStartup(MF_VERSION, MFSTARTUP_FULL);
	const bool mediaFoundationStarted = SUCCEEDED(hr);
	IMFAttributes* attributes = NULL;
	IMFSourceReader* reader = NULL;
	IMFMediaType* outputType = NULL;
	IMFMediaType* currentType = NULL;

	if (SUCCEEDED(hr))
		hr = MFCreateAttributes(&attributes, 1);
	if (SUCCEEDED(hr))
		hr = attributes->SetUINT32(MF_SOURCE_READER_ENABLE_VIDEO_PROCESSING, TRUE);
	const std::wstring filePath = lsl::GetAppFilePath(_path);
	if (SUCCEEDED(hr))
		hr = MFCreateSourceReaderFromURL(filePath.c_str(), attributes, &reader);
	if (SUCCEEDED(hr))
		hr = MFCreateMediaType(&outputType);
	if (SUCCEEDED(hr))
		hr = outputType->SetGUID(MF_MT_MAJOR_TYPE, MFMediaType_Video);
	if (SUCCEEDED(hr))
		hr = outputType->SetGUID(MF_MT_SUBTYPE, MFVideoFormat_RGB32);
	if (SUCCEEDED(hr))
		hr = reader->SetCurrentMediaType(
			MF_SOURCE_READER_FIRST_VIDEO_STREAM, NULL, outputType);
	if (SUCCEEDED(hr))
		hr = reader->GetCurrentMediaType(
			MF_SOURCE_READER_FIRST_VIDEO_STREAM, &currentType);

	UINT32 width = 0;
	UINT32 height = 0;
	UINT32 strideValue = 0;
	if (SUCCEEDED(hr))
		hr = MFGetAttributeSize(currentType, MF_MT_FRAME_SIZE, &width, &height);
	if (SUCCEEDED(hr) &&
		(width == 0 || height == 0 || width > cMaxPilotSkillVideoWidth ||
			height > cMaxPilotSkillVideoHeight))
		hr = MF_E_INVALIDMEDIATYPE;
	if (SUCCEEDED(hr))
	{
		HRESULT strideResult = currentType->GetUINT32(MF_MT_DEFAULT_STRIDE, &strideValue);
		if (FAILED(strideResult))
		{
			LONG stride = 0;
			strideResult = MFGetStrideForBitmapInfoHeader(
				MFVideoFormat_RGB32.Data1, width, &stride);
			strideValue = static_cast<UINT32>(stride);
		}
		if (FAILED(strideResult) || strideValue == 0)
			hr = FAILED(strideResult) ? strideResult : MF_E_INVALIDMEDIATYPE;
	}

	std::chrono::steady_clock::time_point loopStart;
	LONGLONG firstSampleTime = 0;
	bool haveFirstSampleTime = false;
	while (SUCCEEDED(hr) && !_stopRequested.load())
	{
		DWORD streamIndex = 0;
		DWORD flags = 0;
		LONGLONG sampleTime = 0;
		IMFSample* sample = NULL;
		hr = reader->ReadSample(
			MF_SOURCE_READER_FIRST_VIDEO_STREAM, 0,
			&streamIndex, &flags, &sampleTime, &sample);

		if (SUCCEEDED(hr) && (flags & MF_SOURCE_READERF_ENDOFSTREAM))
		{
			PROPVARIANT position;
			PropVariantInit(&position);
			position.vt = VT_I8;
			position.hVal.QuadPart = 0;
			hr = reader->SetCurrentPosition(GUID_NULL, position);
			PropVariantClear(&position);
			haveFirstSampleTime = false;
			loopStart = std::chrono::steady_clock::now();
			if (sample)
				sample->Release();
			continue;
		}

		if (FAILED(hr) || !sample)
		{
			if (sample)
				sample->Release();
			continue;
		}

		if (!haveFirstSampleTime)
		{
			firstSampleTime = sampleTime;
			loopStart = std::chrono::steady_clock::now();
			haveFirstSampleTime = true;
		}

		const LONGLONG elapsed100ns = std::max<LONGLONG>(sampleTime - firstSampleTime, 0);
		const std::chrono::steady_clock::time_point targetTime =
			loopStart + std::chrono::microseconds(elapsed100ns / 10);
		{
			std::unique_lock<std::mutex> lock(_waitMutex);
			_waitCondition.wait_until(lock, targetTime,
				[this]() { return _stopRequested.load(); });
		}
		if (_stopRequested.load())
		{
			sample->Release();
			break;
		}

		IMFMediaBuffer* buffer = NULL;
		hr = sample->ConvertToContiguousBuffer(&buffer);
		sample->Release();
		if (FAILED(hr) || !buffer)
		{
			if (buffer)
				buffer->Release();
			continue;
		}

		BYTE* source = NULL;
		DWORD maxLength = 0;
		DWORD currentLength = 0;
		hr = buffer->Lock(&source, &maxLength, &currentLength);
		if (SUCCEEDED(hr))
		{
			const LONG stride = static_cast<LONG>(strideValue);
			const unsigned rowBytes = width * 4;
			const unsigned sourcePitch = static_cast<unsigned>(std::abs(stride));
			const unsigned requiredBytes = sourcePitch * height;
			if (sourcePitch < rowBytes || currentLength < requiredBytes)
				hr = MF_E_BUFFERTOOSMALL;
			else
			{
				std::lock_guard<std::mutex> lock(_frameMutex);
				_frame.resize(static_cast<size_t>(rowBytes) * height);
				for (unsigned row = 0; row < height; ++row)
				{
					const unsigned sourceRow = stride < 0 ? height - row - 1 : row;
					memcpy(&_frame[static_cast<size_t>(row) * rowBytes],
						source + static_cast<size_t>(sourceRow) * sourcePitch, rowBytes);
				}
				_frameWidth = width;
				_frameHeight = height;
				_frameReady = true;
				++_frameSerial;
			}
			buffer->Unlock();
		}
		buffer->Release();

		if (FAILED(hr))
			break;
	}

	if (FAILED(hr) && !_stopRequested.load())
		_decodeError.store(static_cast<long>(hr));

	if (currentType)
		currentType->Release();
	if (outputType)
		outputType->Release();
	if (reader)
		reader->Release();
	if (attributes)
		attributes->Release();
	if (mediaFoundationStarted)
		MFShutdown();
	CoUninitialize();
}

void PilotSkillVideoHost::SetVideo(const std::string& path, bool visible)
{
	if (_path != path)
	{
		StopVideo();
		ClearFrame();
		_path = path;
		_loadAttempted = false;
		_decodeError.store(0);
		_errorReported = false;
	}

	_visible = visible && !path.empty();
	if (!_visible)
	{
		StopVideo();
		_loadAttempted = false;
		return;
	}

	if (!_loadAttempted)
		StartVideo();
}

bool PilotSkillVideoHost::CopyLatestFrame(std::vector<unsigned char>& pixels,
	unsigned& width, unsigned& height, unsigned long& serial)
{
	const HRESULT error = static_cast<HRESULT>(_decodeError.load());
	if (error != S_OK && !_errorReported)
	{
		_errorReported = true;
		LSL_LOG("Pilot skill video decode failed: " + HResultText(error));
	}

	std::lock_guard<std::mutex> lock(_frameMutex);
	if (!_frameReady || _frame.empty() || _frameSerial == _lastCopiedSerial)
		return false;

	pixels = _frame;
	width = _frameWidth;
	height = _frameHeight;
	serial = _frameSerial;
	_lastCopiedSerial = _frameSerial;
	return true;
}

}

}

}
