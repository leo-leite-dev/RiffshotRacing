#pragma once

#include <windows.h>

#include <atomic>
#include <condition_variable>
#include <mutex>
#include <string>
#include <thread>
#include <vector>

namespace r3d
{

namespace game
{

namespace n
{

// Decodes a pilot skill video on a worker thread. The render thread pulls the
// latest frame and uploads it to a Direct3D texture, so the video is composed
// inside the same Present as the rest of the scene instead of flickering as a
// GDI child window over the swap chain.
class PilotSkillVideoHost
{
private:
	std::string _path;
	bool _loadAttempted;
	bool _visible;
	std::atomic<bool> _stopRequested;
	std::thread _decoderThread;
	std::mutex _frameMutex;
	std::mutex _waitMutex;
	std::condition_variable _waitCondition;
	std::vector<unsigned char> _frame;
	unsigned _frameWidth;
	unsigned _frameHeight;
	bool _frameReady;
	unsigned long _frameSerial;
	unsigned long _lastCopiedSerial;
	std::atomic<long> _decodeError;
	bool _errorReported;

	void StartVideo();
	void StopVideo();
	void DecodeVideo();
	void ClearFrame();

public:
	PilotSkillVideoHost();
	virtual ~PilotSkillVideoHost();

	void SetVideo(const std::string& path, bool visible);
	// Copies the newest decoded frame once. Returns false when no new frame is
	// available since the previous call.
	bool CopyLatestFrame(std::vector<unsigned char>& pixels, unsigned& width,
		unsigned& height, unsigned long& serial);
};

}

}

}
