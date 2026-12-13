#include "stdafx.h"
#include "game/AxelVisualFit.h"
#include "game/Menu.h"

#include "game/PilotCatalog.h"
#include "game/PilotSkillVideoHost.h"
#include "game/RaceMenu2.h"
#include "game/RideHeightQA.h"
#include "game/World.h"

#include <chrono>
#include <cmath>
#include <cstdlib>
#include <cstring>
#include <fstream>
#include <limits>
#include <sstream>

namespace r3d
{

namespace game
{

namespace n
{

namespace
{

const char* const cPilotSelectionBackground = "..\\..\\..\\assets\\ui\\character-selection\\character-selection-background.png";
const char* const cPilotSelectionBackgroundFill = "..\\..\\..\\assets\\ui\\character-selection\\backgraound_all.png";
const char* const cPlayerLabel = "..\\..\\..\\assets\\ui\\character-selection\\player-label-01.png";
const char* const cPilotArrowLeftAtlas = "..\\..\\..\\assets\\ui\\character-selection\\pilot-arrow-left-atlas.png";
const char* const cPilotArrowRightAtlas = "..\\..\\..\\assets\\ui\\character-selection\\pilot-arrow-right-atlas.png";
const char* const cPilotNameplates = "..\\..\\..\\assets\\ui\\character-selection\\pilot-nameplates-corrected.png";
const char* const cPilotSelectHero = "..\\..\\..\\assets\\ui\\character-selection\\select-hero.png";
const char* const cPilotSelectHeroAtlas = "..\\..\\..\\assets\\ui\\character-selection\\select-hero-animation.png";
const char* const cPilotPortraitFrame = "..\\..\\..\\assets\\ui\\character-selection\\pilot-portrait-frame.png";
const char* const cPilotPortraitRoot = "..\\..\\..\\assets\\ui\\character-selection\\portraits\\";
const char* const cPilotPortraitBackgroundRoot = "..\\..\\..\\assets\\ui\\character-selection\\backgrounds\\";
const char* const cPilotSkillIconRoot = "..\\..\\..\\assets\\ui\\character-selection\\skill-icons\\";
const char* const cPilotSkillGlowAtlas = "..\\..\\..\\assets\\ui\\character-selection\\skill-icon-glow-atlas.png";
const char* const cPilotSkillInfoIcon = "..\\..\\..\\assets\\ui\\character-selection\\skill-info.png";
const char* const cPilotSkillModalFrame = "..\\..\\..\\assets\\ui\\character-selection\\skill-modal-frame.png";
const unsigned cPilotSkillGlowColumns = 8;
const unsigned cPilotSkillGlowRows = 4;
const unsigned cPilotSkillGlowFrameCount = cPilotSkillGlowColumns * cPilotSkillGlowRows;
const float cPilotSkillGlowFrameDurationMs = 40.0f;
const unsigned cPilotNameplateSheetWidth = 2172;
const unsigned cPilotNameplateSheetHeight = 724;
const float cPilotNameplateMaxWidth = 560.0f;
const float cPilotNameplateMaxHeight = 70.0f;
const float cPilotNameplateMaxSourceWidth = 647.0f;
const float cPilotNameplateSourceHeight = 86.0f;
const float cPilotPlanetRotationPeriodSeconds = 30.0f;
const float cPilotPlanetPreviewTiltRadians = 5.0f * D3DX_PI / 36.0f;
const float cPilotVehiclePreviewCameraPitchRadians = 12.0f * D3DX_PI / 180.0f;
const float cPilotPlanetPolarAxisY = 0.9063077870f;
const float cPilotPlanetPolarAxisZ = 0.4226182617f;
const float cPilotPlanetViewportWidth = 510.0f;
const float cPilotPlanetViewportHeight = 510.0f;
// View3d scales each projected axis by its viewport dimension. A square
// fit keeps the pilot car's proportions while rotating on its display.
const float cPilotVehicleViewportSize = 480.0f;
const float cBottomMenuCanvasWidth = 2048.0f;
const float cBottomMenuCanvasHeight = 454.45f;
// Bleed the existing artwork into the viewport edges.
const float cBottomMenuSideBleed = 24.0f;
const float cBottomMenuBottomBleed = cBottomMenuCanvasHeight * (371.0f - 336.0f) / 371.0f;
const float cHudReferenceWidth = 4096.0f;
const float cHudReferenceHeight = 2304.0f;
const int cHudStatSegmentsPerBar = 10;
const float cHudStatSegmentStride = 31.0f;
const float cHudStatSegmentWidth = 32.0f;
const float cHudStatSegmentHeight = 26.0f;
const char* const cHudInferiorAssetRoot = "..\\..\\..\\assets\\ui\\hud-inferior\\";
const char* const cHudAlignedAssetRoot = "..\\..\\..\\assets\\ui\\hud-inferior\\aligned\\";
const char* const cHudTopFrameAssetRoot = "..\\..\\..\\assets\\ui\\hud\\top-frames\\";
const char* const cHudPlayerFrameAlphaQa = "player-frame-alpha-qa.png";
const char* const cHudTopBaseAtlasQa = "racehub-top-base-qa.png";
const float cHudTopBaseAtlasWidth = 1672.0f;
const float cHudTopBaseAtlasHeight = 552.0f;
const char* const cHudCarStatFramePath = "..\\..\\..\\assets\\ui\\hud\\card_infos_car.png";
const char* const cHudStatIds[] = {"dano", "armadura", "velocidade"};
const char* const cHudStatIcons[] = {
	"car-selection-damage.png", "car-selection-armor.png", "car-selection-speed.png"
};
const char* const cHudStatSegmentAssets[] = {"car-selection-damage_segment.png", "car-selection-armor_segment.png", "car-selection-speed_segment.png"};

struct HudRect
{
	float x;
	float y;
	float width;
	float height;
};

struct HudPoint
{
	float x;
	float y;
};

const HudRect cHudButtonHitRects[] = {
	{92.0f, 112.0f, 184.0f, 150.0f},
	{299.0f, 112.0f, 184.0f, 150.0f},
	{496.0f, 112.0f, 184.0f, 150.0f},
	{690.0f, 112.0f, 184.0f, 150.0f},
	{880.0f, 112.0f, 184.0f, 150.0f},
	{1072.0f, 112.0f, 184.0f, 150.0f},
	{1268.0f, 112.0f, 184.0f, 150.0f}
};
// Atlas stroke bounds; equally padded textures keep their centers and corners.
const HudRect cHudButtonFramePixels[] = {
	{67,93,166,115}, {246,93,148,115}, {407,93,146,115},
	{564,93,144,115}, {720,93,148,115}, {881,93,150,115}, {1037,93,144,115}
};
const D3DXVECTOR2 cHudButtonIconSize(128.0f, 72.0f);
const D3DXVECTOR2 cHudButtonLabelSize(180.0f, 32.0f);
const float cHudButtonIconVisibleHeight = 56.0f;
const HudPoint cHudFooterIconCenters[] = {{64.5f,35.5f},{64.5f,36.0f},{64.0f,35.5f},{66.5f,37.0f},{60.5f,36.0f},{62.0f,36.0f},{60.5f,37.0f}};
const float cHudButtonLabelVisibleHeight = 22.0f;
const HudPoint cHudFooterLabelCenters[] = {{90.0f,16.0f},{88.0f,13.5f},{90.0f,16.0f},{90.5f,15.5f},{87.0f,15.0f},{90.0f,16.0f},{90.0f,16.0f}};
const float cHudButtonIconLabelGap = 12.0f;
const HudPoint cHudButtonHitPolygonOffsets[] = {
	{20,0},{164,0},{184,20},{184,130},{164,150},{20,150},{0,130},{0,20}
};
const HudRect cHudActionHitRect = {330, 275, 940, 120};
const HudPoint cHudActionHitPolygon[] = {
	{395,275},{1205,275},{1270,335},{1205,395},{395,395},{330,335}
};
const HudRect cHudActionStateRect = {330, 271, 940, 134};
const HudRect cHudStatIconRects[] = {
	{73.5f,107,61,57}, {73.5f,188,61,57}, {73.1f,270,61,57}
};
const HudRect cHudStatLabelRects[] = {
	{145,104,272,28}, {145,185,272,28}, {145,267,272,28}
};
const HudRect cHudStatFillRects[] = {
	{145,134,272,25}, {145,215,272,25}, {145,297,272,25}
};
const HudRect cHudStatValueRects[] = {
	{419,122.5f,57,48}, {419,203.5f,57,48}, {419,285.5f,57,48}
};
void SetHudStatProgress(gui::ProgressBar** segments, float progress, bool showEmpty = false)
{
	const float segmentProgress = lsl::ClampValue(progress, 0.0f, 1.0f)
		* static_cast<float>(cHudStatSegmentsPerBar);
	for (int i = 0; i < cHudStatSegmentsPerBar; ++i)
	{
		const float fill = lsl::ClampValue(segmentProgress - i, 0.0f, 1.0f);
		segments[i]->SetVisible(showEmpty || fill > 0.0f);
		if (showEmpty) segments[i]->GetFront().SetAlpha(fill > 0.0f ? 1.0f : 0.0f);
		segments[i]->SetProgress(fill);
	}
}
bool HudPointInPolygon(float x, float y, const HudPoint* polygon, unsigned count)
{
	bool inside = false;
	for (unsigned i = 0, j = count - 1; i < count; j = i++)
	{
		const HudPoint& a = polygon[i];
		const HudPoint& b = polygon[j];
		const bool crosses = (a.y > y) != (b.y > y);
		if (crosses && x < (b.x - a.x) * (y - a.y) / (b.y - a.y) + a.x)
			inside = !inside;
	}
	return inside;
}
const char* const cBottomMenuIds[] = {
	"corrida", "upgrades", "loja", "viajar", "conquistas", "opcoes", "sair"
};
const char* BottomMenuVisualState(bool enabled, bool pressed, bool selected, bool hovered)
{
	if (!enabled)
		return "disabled";
	if (pressed)
		return "pressed";
	if (selected && hovered)
		return "selected_hover";
	if (selected)
		return "selected";
	if (hovered)
		return "hover";
	return "idle";
}
bool IsHudStateMatrixTestEnabled()
{
	static const bool enabled = []()
	{
		char* hudTestMode = NULL;
		char* stateTestMode = NULL;
		size_t hudTestModeLength = 0;
		size_t stateTestModeLength = 0;
		_dupenv_s(&hudTestMode, &hudTestModeLength, "RRR3D_HUD_TEST");
		_dupenv_s(&stateTestMode, &stateTestModeLength, "RRR3D_HUD_STATE_TEST");
		const bool isEnabled = hudTestMode && hudTestMode[0] == '1'
			&& stateTestMode && std::strcmp(stateTestMode, "matrix") == 0;
		std::free(hudTestMode);
		std::free(stateTestMode);
		return isEnabled;
	}();
	return enabled;
}
bool IsPlayerCardAlphaQaEnabled()
{
	const char* const value = std::getenv("RRR3D_PLAYER_CARD_ALPHA_QA");
	return value && std::strcmp(value, "1") == 0;
}
bool IsHudAtlasBaseQaEnabled()
{
	char* value = NULL;
	size_t valueLength = 0;
	_dupenv_s(&value, &valueLength, "RRR3D_HUD_ATLAS_BASE_QA");
	const bool enabled = !value || std::strcmp(value, "0") != 0;
	std::free(value);
	return enabled;
}
const float cNeonKiraPlanetOpacity = 0.65f;
// Per-artwork factors normalize the visible letter height to the DRAK MARÉ reference.
const float cPilotNameplateVisibleHeightScale[9] = {
	0.85f, 0.87f, 0.84f, 0.85f, 0.85f, 0.89f, 0.86f, 0.85f, 1.0f
};

enum PilotArrowAnimation
{
	paaIdle,
	paaHoverEnter,
	paaHoverExit,
	paaPressFromIdle,
	paaPressFromHover,
	paaReleaseToIdle,
	paaReleaseToHover,
	paaHoverHold
};

struct PilotArrowAtlasFrame
{
	unsigned x;
	unsigned y;
};

struct PilotArrowAnimationFrame
{
	unsigned frame;
	unsigned durationMs;
};

struct PilotArrowAnimationSequence
{
	const PilotArrowAnimationFrame* frames;
	unsigned count;
};

const unsigned cPilotArrowAtlasSize = 1024;
const unsigned cPilotArrowFrameSizeX = 224;
const unsigned cPilotArrowFrameSizeY = 160;
const PilotArrowAtlasFrame cPilotArrowFrames[] = {
	{0, 0}, {224, 0}, {448, 0}, {672, 0}, {0, 160}, {224, 160}, {448, 160},
	{672, 160}, {0, 320}, {224, 320}, {448, 320}, {672, 320}, {0, 480},
	{224, 480}, {448, 480}, {672, 480}, {0, 640}, {224, 640}, {448, 640},
	{672, 640}, {0, 800}, {224, 800}, {448, 800}
};

const PilotArrowAnimationFrame cPilotArrowHoverEnter[] = {
	{1, 25}, {2, 25}, {3, 25}, {4, 25}, {5, 25}, {6, 25}
};
const PilotArrowAnimationFrame cPilotArrowHoverExit[] = {
	{5, 25}, {4, 25}, {3, 25}, {2, 25}, {1, 25}, {0, 25}
};
const PilotArrowAnimationFrame cPilotArrowPressFromIdle[] = {
	{7, 20}, {8, 20}, {9, 25}, {10, 45}
};
const PilotArrowAnimationFrame cPilotArrowPressFromHover[] = {
	{11, 20}, {12, 20}, {13, 25}, {14, 45}
};
const PilotArrowAnimationFrame cPilotArrowReleaseToIdle[] = {
	{15, 25}, {16, 25}, {17, 25}, {18, 25}
};
const PilotArrowAnimationFrame cPilotArrowReleaseToHover[] = {
	{19, 25}, {20, 25}, {21, 25}, {22, 25}
};

PilotArrowAnimationSequence GetPilotArrowAnimationSequence(int animation)
{
	switch (animation)
	{
	case paaHoverEnter:
		return PilotArrowAnimationSequence{cPilotArrowHoverEnter, ARRAY_LENGTH(cPilotArrowHoverEnter)};
	case paaHoverExit:
		return PilotArrowAnimationSequence{cPilotArrowHoverExit, ARRAY_LENGTH(cPilotArrowHoverExit)};
	case paaPressFromIdle:
		return PilotArrowAnimationSequence{cPilotArrowPressFromIdle, ARRAY_LENGTH(cPilotArrowPressFromIdle)};
	case paaPressFromHover:
		return PilotArrowAnimationSequence{cPilotArrowPressFromHover, ARRAY_LENGTH(cPilotArrowPressFromHover)};
	case paaReleaseToIdle:
		return PilotArrowAnimationSequence{cPilotArrowReleaseToIdle, ARRAY_LENGTH(cPilotArrowReleaseToIdle)};
	case paaReleaseToHover:
		return PilotArrowAnimationSequence{cPilotArrowReleaseToHover, ARRAY_LENGTH(cPilotArrowReleaseToHover)};
	default:
		return PilotArrowAnimationSequence{NULL, 0};
	}
}

enum PilotSelectHeroAnimation
{
	pshaIdle,
	pshaHoverEnter,
	pshaHoverExit,
	pshaConfirmFromIdle,
	pshaConfirmFromHover,
	pshaHoverHold
};

struct PilotSelectHeroAtlasFrame
{
	unsigned x;
	unsigned y;
};

const unsigned cPilotSelectHeroAtlasSize = 2048;
const unsigned cPilotSelectHeroFrameSizeX = 768;
const unsigned cPilotSelectHeroFrameSizeY = 256;
const PilotSelectHeroAtlasFrame cPilotSelectHeroFrames[] = {
	{0, 0}, {768, 0}, {0, 256}, {768, 256}, {0, 512}, {768, 512},
	{0, 768}, {768, 768}, {0, 1024}, {768, 1024}, {0, 1280}, {768, 1280},
	{0, 1536}, {768, 1536}, {0, 1792}
};

const PilotArrowAnimationFrame cPilotSelectHeroHoverEnter[] = {
	{1, 25}, {2, 25}, {3, 25}, {4, 25}, {5, 25}, {6, 25}
};
const PilotArrowAnimationFrame cPilotSelectHeroHoverExit[] = {
	{5, 25}, {4, 25}, {3, 25}, {2, 25}, {1, 25}, {0, 25}
};
const PilotArrowAnimationFrame cPilotSelectHeroConfirmFromIdle[] = {
	{7, 20}, {9, 20}, {10, 20}, {11, 50}, {10, 20},
	{9, 70}, {10, 20}, {11, 50}, {10, 20}, {9, 50},
	{12, 25}, {13, 25}, {14, 25}, {0, 25}, {0, 160}
};
const PilotArrowAnimationFrame cPilotSelectHeroConfirmFromHover[] = {
	{8, 20}, {9, 20}, {10, 20}, {11, 50}, {10, 20},
	{9, 70}, {10, 20}, {11, 50}, {10, 20}, {9, 50},
	{12, 25}, {13, 25}, {14, 25}, {0, 25}, {0, 160}
};

PilotArrowAnimationSequence GetPilotSelectHeroAnimationSequence(int animation)
{
	switch (animation)
	{
	case pshaHoverEnter:
		return PilotArrowAnimationSequence{cPilotSelectHeroHoverEnter, ARRAY_LENGTH(cPilotSelectHeroHoverEnter)};
	case pshaHoverExit:
		return PilotArrowAnimationSequence{cPilotSelectHeroHoverExit, ARRAY_LENGTH(cPilotSelectHeroHoverExit)};
	case pshaConfirmFromIdle:
		return PilotArrowAnimationSequence{cPilotSelectHeroConfirmFromIdle, ARRAY_LENGTH(cPilotSelectHeroConfirmFromIdle)};
	case pshaConfirmFromHover:
		return PilotArrowAnimationSequence{cPilotSelectHeroConfirmFromHover, ARRAY_LENGTH(cPilotSelectHeroConfirmFromHover)};
	default:
		return PilotArrowAnimationSequence{NULL, 0};
	}
}

struct PilotAtlasCrop
{
	unsigned x;
	unsigned y;
	unsigned width;
	unsigned height;
};

// Alpha-trimmed name bounds from the normalized atlas; all visible labels share an 86px height.
const PilotAtlasCrop cPilotNameplateCrops[9] = {
	{60, 104, 604, 86}, {811, 104, 550, 86}, {1500, 104, 620, 86},
	{38, 345, 647, 86}, {857, 345, 457, 86}, {1507, 345, 606, 86},
	{45, 586, 633, 86}, {782, 586, 607, 86}, {1558, 586, 504, 86}
};

bool PilotHasVehicleModel(const PilotProfile& pilot)
{
	return pilot.id == "axel-ryder" || pilot.id == "brok-thorn" ||
		pilot.id == "leonard-lyon" || pilot.id == "neon-kira" ||
		pilot.id == "rox-z7" || pilot.id == "vyra-noctis" ||
		pilot.id == "dagger-raven" || pilot.id == "cyber-dragon" ||
		pilot.id == "drax-mare";
}

std::string PilotPlanetAssetRoot(const PilotProfile& pilot)
{
	return "..\\..\\..\\assets\\ui\\character-selection\\planets3d\\" + pilot.id + "\\";
}

std::string PilotPlanetFileRoot(const PilotProfile& pilot)
{
	return "..\\..\\assets\\ui\\character-selection\\planets3d\\" + pilot.id + "\\";
}

std::string PilotVehicleAssetRoot(const PilotProfile& pilot)
{
	return "..\\..\\..\\assets\\ui\\character-selection\\vehicles3d\\" + pilot.id + "\\";
}

std::string PilotVehicleFileRoot(const PilotProfile& pilot)
{
	return "..\\..\\assets\\ui\\character-selection\\vehicles3d\\" + pilot.id + "\\";
}

const char* const cPilotDisplayPlatformAssetRoot =
	"..\\..\\..\\assets\\ui\\character-selection\\platform3d\\display-platform\\";
const char* const cPilotDisplayPlatformFileRoot =
	"..\\..\\..\\assets\\ui\\character-selection\\platform3d\\display-platform\\";

const char* const cHomePlanetMesh = "GUI\\planet.r3d";

graph::Tex2DResource* GetHomePlanetTexture(Menu* menu, const PilotProfile& pilot)
{
	return pilot.originId.empty() ? NULL
		: menu->GetTexture("GUI\\Planets\\RiffshotHome\\" + pilot.originId + ".dds", false);
}

std::string PilotPortraitPath(const PilotProfile& pilot)
{
	const std::string portraitId = pilot.id == "drax-mare" ? "drak-mare" : pilot.id;
	return std::string(cPilotPortraitRoot) + portraitId + ".png";
}

} // namespace

graph::Tex2DResource* GetCampaignPilotPortrait(Menu* menu, const PilotProfile& pilot,
	bool useSelectionFallback)
{
	const std::string path = "assets\\ui\\hud\\pilot-portraits\\" + pilot.id + ".png";
	const std::string resource = "..\\..\\..\\" + path;
	if (graph::Tex2DResource* loaded = menu->GetTexture(resource, false))
		return loaded;
	const std::string fromExe = "..\\..\\" + path;
	std::ifstream file(fromExe.c_str(), std::ios::binary);
	if (file)
	{
		file.close();
		try
		{
			menu->GetGame()->GetWorld()->GetResManager()->GetImageLib().LoadImage(
				resource, 1, false, false, -1, true);
			if (graph::Tex2DResource* portrait = menu->GetTexture(resource, false))
				return portrait;
		}
		catch (const std::exception& error)
		{
			LSL_LOG(std::string("Unable to load campaign portrait: ") + error.what());
		}
	}
	return useSelectionFallback ? menu->GetTexture(PilotPortraitPath(pilot), false) : NULL;
}

namespace
{

std::string PilotSkillIconPath(const PilotProfile& pilot)
{
	return std::string(cPilotSkillIconRoot) + pilot.id + ".png";
}

DWORD ApplyPointColorFactor(DWORD color, const D3DXCOLOR& factor)
{
	const float alpha = static_cast<float>((color >> 24) & 0xff) * factor.a;
	const float red = static_cast<float>((color >> 16) & 0xff) * factor.r;
	const float green = static_cast<float>((color >> 8) & 0xff) * factor.g;
	const float blue = static_cast<float>(color & 0xff) * factor.b;
	return D3DCOLOR_ARGB(
		static_cast<BYTE>(std::min(255.0f, alpha) + 0.5f),
		static_cast<BYTE>(std::min(255.0f, red) + 0.5f),
		static_cast<BYTE>(std::min(255.0f, green) + 0.5f),
		static_cast<BYTE>(std::min(255.0f, blue) + 0.5f));
}

std::string PilotPortraitBackgroundPath(const PilotProfile& pilot)
{
	return std::string(cPilotPortraitBackgroundRoot) + pilot.id + ".png";
}

void SetAtlasCrop(gui::PlaneFon* plane, const PilotAtlasCrop& crop, unsigned sheetWidth, unsigned sheetHeight)
{
	graph::Sampler2d& sampler = plane->GetMaterial().GetSampler();
	sampler.SetScale(D3DXVECTOR3(
		static_cast<float>(crop.width) / sheetWidth,
		static_cast<float>(crop.height) / sheetHeight, 1.0f));
	sampler.SetOffset(Vec3Range(D3DXVECTOR3(
		static_cast<float>(crop.x) / sheetWidth,
		static_cast<float>(crop.y) / sheetHeight, 0.0f)));
	sampler.SetFiltering(graph::Sampler2d::sfLinear);
}

void SetCenterCrop(gui::PlaneFon* plane, const D3DXVECTOR2& targetSize, float verticalBias)
{
	graph::Sampler2d& sampler = plane->GetMaterial().GetSampler();
	const D3DXVECTOR2 sourceSize = sampler.GetSize();
	if (sourceSize.x <= 0.0f || sourceSize.y <= 0.0f || targetSize.x <= 0.0f || targetSize.y <= 0.0f)
		return;

	const float sourceAspect = sourceSize.x / sourceSize.y;
	const float targetAspect = targetSize.x / targetSize.y;
	float scaleX = 1.0f;
	float scaleY = 1.0f;
	float offsetX = 0.0f;
	float offsetY = 0.0f;
	if (sourceAspect > targetAspect)
	{
		scaleX = targetAspect / sourceAspect;
		offsetX = (1.0f - scaleX) / 2.0f;
	}
	else
	{
		scaleY = sourceAspect / targetAspect;
		offsetY = (1.0f - scaleY) * lsl::ClampValue(verticalBias, 0.0f, 1.0f);
	}

	sampler.SetScale(D3DXVECTOR3(scaleX, scaleY, 1.0f));
	sampler.SetOffset(Vec3Range(D3DXVECTOR3(offsetX, offsetY, 0.0f)));
	sampler.SetFiltering(graph::Sampler2d::sfLinear);
}

std::string FormatShopPrice(int amount)
{
	std::ostringstream value;
	value << amount;
	const std::string digits = value.str();
	std::string grouped;
	for (size_t i = 0; i < digits.size(); ++i)
	{
		if (i > 0 && (digits.size() - i) % 3 == 0 && digits[i] != '-')
			grouped += '.';
		grouped += digits[i];
	}
	return "R$ " + grouped;
}

struct VehicleShopCardRect
{
	float x;
	float y;
	float width;
	float height;
};

const float cVehicleShopCardWidth = 1670.0f;
const float cVehicleShopCardHeight = 941.0f;
const float cShopTopCompactScale = 0.79452f;
const float cShopSideCompactScale = 0.923f;
const float cShopFooterReferenceScale = 259.0f / 540.0f;
const float cVehicleShopHeaderWidth = cVehicleShopCardWidth;
const float cVehicleShopHeaderHeight = 220.0f;
#define SHOP_SLOT(x) {x, 57.0f, 120.0f, 107.0f}
#define SHOP_THUMB(x) {x + 10.0f, 72.0f, 100.0f, 77.0f}
#define SHOP_LOCK(x) {x + 46.0f, 97.0f, 28.0f, 29.0f}
#define SHOP_SLOTS(S) S(307.0f), S(439.0f), S(571.0f), S(703.0f), S(835.0f), S(967.0f), S(1099.0f), S(1231.0f)
const VehicleShopCardRect cVehicleShopHitRects[8] = {SHOP_SLOTS(SHOP_SLOT)};
const VehicleShopCardRect cVehicleShopThumbnailRects[8] = {SHOP_SLOTS(SHOP_THUMB)};
const VehicleShopCardRect cVehicleShopLockRects[8] = {SHOP_SLOTS(SHOP_LOCK)};
#undef SHOP_SLOTS
#undef SHOP_LOCK
#undef SHOP_THUMB
#undef SHOP_SLOT

const VehicleShopCardRect cVehicleShopTitleRect = {25.0f, 31.0f, 240.0f, 94.0f};
const VehicleShopCardRect cVehicleShopNameRect = {685.0f, 179.0f, 790.0f, 98.0f};
const VehicleShopCardRect cVehicleShopBackHitRect = {78.0f, 353.0f, 270.0f, 118.0f};
const VehicleShopCardRect cVehicleShopHudPriceLabelRect = {385.0f, 351.0f, 271.0f, 45.0f};
const VehicleShopCardRect cVehicleShopHudPriceIconRect = {414.0f, 400.0f, 52.0f, 45.0f};
const VehicleShopCardRect cVehicleShopHudPriceValueRect = {476.0f, 390.0f, 174.0f, 68.0f};
const VehicleShopCardRect cVehicleShopDescriptionSafeArea = {557.0f, 818.0f, 702.0f, 52.0f};
const VehicleShopCardRect cVehicleShopBuyHitRect = {1612.0f, 354.0f, 475.0f, 120.0f};

const float cVehiclePerformanceCardWidth = 460.0f;
const float cVehiclePerformanceCardHeight = 440.0f;
const unsigned cVehicleShopVisibleColorCount = 7;
const float cVehicleColorSelectorWidth = 710.0f;
const float cVehicleColorSelectorHeight = 2048.0f;
const float cVehicleColorSelectorVisibleLeft = 22.0f;
const float cVehicleColorSelectorVisibleTop = 44.0f;
const float cVehicleColorSelectorVisibleRight = 694.0f;
const float cVehicleColorSelectorVisibleBottom = 2029.0f;
const float cVehicleColorSelectorVisibleHeight =
	cVehicleColorSelectorVisibleBottom - cVehicleColorSelectorVisibleTop;

struct VehicleColorSelectorRect
{
	float x;
	float y;
	float width;
	float height;
};

const float cVehicleSwatchWidth = 360.0f;
const float cVehicleSwatchHeight = 142.0f;
const float cVehicleSwatchRadius = 35.0f;
const VehicleColorSelectorRect cVehicleColorSelectorSlotRects[7] = {
	{175.0f, 351.0f, cVehicleSwatchWidth, cVehicleSwatchHeight},
	{175.0f, 557.5f, cVehicleSwatchWidth, cVehicleSwatchHeight},
	{175.0f, 764.5f, cVehicleSwatchWidth, cVehicleSwatchHeight},
	{175.0f, 972.0f, cVehicleSwatchWidth, cVehicleSwatchHeight},
	{175.0f, 1179.0f, cVehicleSwatchWidth, cVehicleSwatchHeight},
	{175.0f, 1385.0f, cVehicleSwatchWidth, cVehicleSwatchHeight},
	{175.0f, 1591.0f, cVehicleSwatchWidth, cVehicleSwatchHeight}
};

const VehicleColorSelectorRect cVehicleColorSelectorArrowRects[2] = {
	{260.0f, 170.0f, 190.0f, 124.0f},
	{260.0f, 1750.0f, 190.0f, 115.0f}
};

const unsigned cVehicleColorSelectorArrowFrameDurationsMs[6] = {
	20, 20, 35, 25, 25, 25
};
const unsigned cVehicleColorSelectorSelectionFrameDurationsMs[5] = {
	30, 35, 40, 45, 60
};

const char* const cVehicleColorSelectorSelectionStates[5] = {
	"select_00", "select_01", "select_02", "select_03", "selected"
};
const char* const cVehicleColorSelectorArrowStates[] = {
	"idle", "hover", "pressed", "disabled",
	"press_00", "press_01", "press_02", "press_03", "press_04", "press_05"
};

struct VehiclePerformanceRect
{
	float x;
	float y;
	float width;
	float height;
};

enum VehiclePerformanceIcon
{
	vpiHeader,
	vpiSpeed,
	vpiArmor,
	vpiDamage,
	cVehiclePerformanceIconEnd
};

enum VehiclePerformanceBar
{
	vpbSpeed,
	vpbArmor,
	vpbDamage,
	cVehiclePerformanceBarEnd
};

const VehiclePerformanceRect cVehiclePerformanceIconRects[cVehiclePerformanceIconEnd] = {
	{109.0f, 62.0f, 35.0f, 33.0f},
	{115.0f, 116.0f, 29.0f, 18.0f},
	{119.0f, 206.0f, 21.0f, 23.0f},
	{118.0f, 300.0f, 23.0f, 23.0f}
};
const VehiclePerformanceRect cVehiclePerformanceStaticLabelRects[cVehiclePerformanceIconEnd] = {
	{151.0f, 54.0f, 232.0f, 41.0f},
	{152.0f, 111.0f, 126.0f, 28.0f},
	{152.0f, 204.0f, 126.0f, 28.0f},
	{152.0f, 298.0f, 126.0f, 28.0f}
};
// These tracks are the safe interior of the three recesses in the full HUD art.
const VehiclePerformanceRect cVehiclePerformanceBarRects[cVehiclePerformanceBarEnd] = {
	{116.0f, 158.0f, 241.0f, 20.0f},
	{116.0f, 251.0f, 241.0f, 20.0f},
	{116.0f, 339.0f, 241.0f, 18.0f}
};
const VehiclePerformanceRect cVehiclePerformanceValueRects[cVehiclePerformanceBarEnd] = {
	{268.0f, 111.0f, 89.0f, 28.0f},
	{268.0f, 204.0f, 89.0f, 28.0f},
	{268.0f, 298.0f, 89.0f, 28.0f}
};

std::string VehicleColorSelectorSlotPath(unsigned /*slot*/, const char* state)
{
	return std::string("GUI\\RiffshotShop\\ColorSelector\\Rounded\\") + state + ".png";
}

std::string VehicleColorSelectorArrowPath(unsigned arrow, const char* state)
{
	std::string path = "GUI\\RiffshotShop\\ColorSelector\\hud-pack\\sprites\\arrows\\";
	path += arrow == 0 ? "up\\" : "down\\";
	path += state;
	path += ".png";
	return path;
}

bool VehicleColorSelectorPointInPolygon(
	const float* polygon, unsigned pointCount, float x, float y)
{
	bool inside = false;
	for (unsigned i = 0, j = pointCount - 1; i < pointCount; j = i++)
	{
		const float xi = polygon[i * 2];
		const float yi = polygon[i * 2 + 1];
		const float xj = polygon[j * 2];
		const float yj = polygon[j * 2 + 1];
		const bool crosses = ((yi > y) != (yj > y)) &&
			(x < (xj - xi) * (y - yi) / (yj - yi) + xi);
		if (crosses)
			inside = !inside;
	}
	return inside;
}

bool VehicleColorsMatch(const D3DXCOLOR& left, const D3DXCOLOR& right)
{
	const float epsilon = 1.0f / 1024.0f;
	return std::fabs(left.r - right.r) <= epsilon &&
		std::fabs(left.g - right.g) <= epsilon &&
		std::fabs(left.b - right.b) <= epsilon;
}

float ShopLayoutX(float x, const float* from, const float* to, unsigned n)
{
	for (unsigned i = 1; i < n; ++i)
		if (x <= from[i] || i + 1 == n)
			return to[i - 1] + (x - from[i - 1]) * (to[i] - to[i - 1]) / (from[i] - from[i - 1]);
	return x;
}

float ShopTopX(float x)
{
	const float from[] = {0, 90, 304, 1352, 1580, 1670};
	const float to[] = {0, 71, 280, 1401, 1599, 1670};
	return -10.0f + ShopLayoutX(x, from, to, 6) * (1690.0f / 1670.0f);
}

float ShopFooterX(float x)
{
	const float from[] = {0, 95, 355, 685, 1550, 1790, 2075, 2170};
	const float to[] = {0, 45, 237, 530, 1256, 1461, 1625, 1670};
	return ShopLayoutX(x, from, to, 8);
}

D3DXVECTOR2 VehicleShopCardCenter(float scale, const VehicleShopCardRect& rect)
{
	// Template coordinates; edge caps retain their proportions and straight spans fill the HUD lane.
	return D3DXVECTOR2(
		((ShopFooterX(rect.x) + ShopFooterX(rect.x + rect.width)) * 0.5f - cVehicleShopCardWidth * 0.5f) * scale,
		(689.0f + (rect.y + rect.height * 0.5f - 92.0f) * cShopFooterReferenceScale - cVehicleShopCardHeight * 0.5f) * scale);
}

D3DXVECTOR2 VehicleShopCardSize(float scale, const VehicleShopCardRect& rect)
{
	return D3DXVECTOR2((ShopFooterX(rect.x + rect.width) - ShopFooterX(rect.x)) * scale, rect.height * scale * cShopFooterReferenceScale);
}

D3DXVECTOR2 VehiclePerformanceCardCenter(float scale, const VehiclePerformanceRect& rect)
{
	return D3DXVECTOR2(
		std::round((rect.x + rect.width * 0.5f - cVehiclePerformanceCardWidth * 0.5f) * scale),
		std::round((rect.y + rect.height * 0.5f - cVehiclePerformanceCardHeight * 0.5f) * scale));
}

D3DXVECTOR2 SelectionGuiPosition(float scale, float offsetX, float offsetY, float x, float y)
{
	return D3DXVECTOR2(offsetX + x * scale, offsetY + y * scale);
}

int PilotCatalogIndexByGamerId(int gamerId)
{
	const std::vector<PilotProfile>& pilots = GetPilotCatalog();
	for (size_t i = 0; i < pilots.size(); ++i)
		if (pilots[i].gamerId == gamerId)
			return static_cast<int>(i);
	return -1;
}

}

struct PilotPlanetScene
{
	enum Property {ppTranslation, ppRotation, ppScale};
	struct Key
	{
		float time;
		D3DXVECTOR4 value;
	};
	struct Channel
	{
		unsigned node;
		Property property;
		bool loop;
		bool step;
		float start;
		float end;
		float period;
		std::vector<Key> keys;
	};

	gui::Dummy3d* sceneRoot;
	gui::Dummy3d* spinRoot;
	gui::Dummy3d* transformRoot;
	bool vehicle;
	std::vector<gui::Dummy3d*> nodes;
	double elapsed;

	PilotPlanetScene(bool isVehicle): sceneRoot(NULL), spinRoot(NULL), transformRoot(NULL),
		vehicle(isVehicle), elapsed(0.0) {}

	void Advance(float deltaTime)
	{
		elapsed += std::max(deltaTime, 0.0f);
		if (spinRoot)
		{
			// The preview is drawn in the GUI XY plane, so the displayed axial
			// rotation must use Y (not the game's world Z-up axis).
		const float angle = static_cast<float>(fmod(elapsed * (2.0 * D3DX_PI / cPilotPlanetRotationPeriodSeconds), 2.0 * D3DX_PI));
		D3DXQUATERNION rotation;
		const D3DXVECTOR3 polarAxis = vehicle
			? D3DXVECTOR3(0.0f, 1.0f, 0.0f)
			: D3DXVECTOR3(0.0f, cPilotPlanetPolarAxisY, cPilotPlanetPolarAxisZ);
			D3DXQuaternionRotationAxis(&rotation, &polarAxis, angle);
			spinRoot->SetRot(rotation);
		}
	}
};

CarFrame::CarFrame(Menu* menu, RaceMenu* raceMenu, gui::Widget* parent): MenuFrame(menu, parent), _raceMenu(raceMenu), _car(NULL), _carMapObj(NULL), _camStyle(cCamStyleEnd)
{
	MapObjRec* record =  menu->GetDB()->GetRecord(MapObjLib::ctDecoration, "Misc\\garage");
	_garageMapObj = &menu->GetRace()->GetMap()->AddMapObj(record);	
	_garageMapObj->GetGameObj().GetGrActor().SetVisible(false);

	record = menu->GetDB()->GetRecord(MapObjLib::ctDecoration, "Misc\\question");
	_secretMapObj = &menu->GetRace()->GetMap()->AddMapObj(record);
	_secretMapObj->GetGameObj().SetWorldPos(D3DXVECTOR3(0, 0, 0.39f));
	_secretMapObj->GetGameObj().GetGrActor().SetVisible(false);
}

CarFrame::~CarFrame()
{
	Show(false);

	SetCar((Garage::Car*)NULL, clrWhite);

	menu()->GetRace()->GetMap()->DelMapObj(_secretMapObj);
	menu()->GetRace()->GetMap()->DelMapObj(_garageMapObj);
	menu()->GetRace()->GetWorld()->GetCamera()->ChangeStyle(CameraManager::csFreeView);
}

void CarFrame::OnProgress(float deltaTime)
{
	if (_secretMapObj->GetGameObj().GetGrActor().GetVisible())
	{
		D3DXQUATERNION rot = _secretMapObj->GetGameObj().GetRot();
		D3DXQUATERNION dRot;
		D3DXQuaternionRotationAxis(&dRot, &ZVector, 2.0f * D3DX_PI * deltaTime * 0.1f);
		_secretMapObj->GetGameObj().SetRot(dRot * rot);
	}
}

void CarFrame::OnShow(bool value)
{
	_garageMapObj->GetGameObj().GetGrActor().SetVisible(value);
	if (_carMapObj)
		_carMapObj->GetGameObj().GetGrActor().SetVisible(value);

	if (value)
	{
		menu()->GetEnv()->SetWorldType(Environment::wtGarage);
		menu()->GetEnv()->SetWheater(Environment::ewGarage);
		menu()->GetEnv()->StartScene();

		_camStyle = cCamStyleEnd;
		SetCamStyle(csCar, true);

		menu()->GetEnv()->SetLampPos(D3DXVECTOR3(-0.94673467f, 3.0021181f, 2.9447727f), 0);
		menu()->GetEnv()->SetLampRot(D3DXQUATERNION(0.19748747f, 0.34095559f, -0.46066701f, 0.79532242f), 0);
		menu()->GetEnv()->SetLampColor(clrWhite, 0);
		menu()->GetEnv()->SwitchOnLamp(0, true);

		menu()->GetEnv()->SetLampPos(D3DXVECTOR3(6.0344887f, -5.2521329f, 1.6322796f), 1);
		menu()->GetEnv()->SetLampRot(D3DXQUATERNION(-0.17059785f, 0.045529708f, 0.95100683f, 0.25379914f), 1);
		menu()->GetEnv()->SetLampColor(clrWhite, 1);
		menu()->GetEnv()->SwitchOnLamp(1, true);
	}
	else
		menu()->GetEnv()->ReleaseScene();
}

Garage::Car* CarFrame::GetCar()
{
	return _car;
}

void CarFrame::SetCar(Garage::Car* value, const D3DXCOLOR& color, bool secret)
{
	if (Object::ReplaceRef(_car, value) || (value && !secret && _carMapObj == NULL))
	{		
		if (_carMapObj)
			menu()->GetRace()->GetMap()->DelMapObj(_carMapObj);
		_carMapObj = NULL;

		_car = value;

		if (_car && !secret)
		{
			_carMapObj = &menu()->GetRace()->GetMap()->AddMapObj(_car->GetRecord());
			RockCar& gameCar = _carMapObj->GetGameObj<RockCar>();
			float wheelOffs = 0;

			for (GameCar::Wheels::const_iterator iter = gameCar.GetWheels().begin(); iter != gameCar.GetWheels().end(); ++iter) 
			{
				(*iter)->SetPos((*iter)->GetPos() + D3DXVECTOR3(0, 0, -0.5f) * (*iter)->GetShape()->GetSuspensionTravel() + (*iter)->GetOffset());

				if ((*iter)->invertWheel)
				{
					D3DXQUATERNION rot;
					const D3DXVECTOR3 zAxis(0, 0, 1);
					D3DXQuaternionRotationAxis(&rot, &zAxis, D3DX_PI);
					(*iter)->SetRot(rot);
				}

				wheelOffs = abs((*iter)->GetPos().z) + (*iter)->GetShape()->GetRadius() + (*iter)->GetOffset().z;
			}

			const bool isAxel = _car->GetRecord()->GetName() == "axel";
			D3DXVECTOR3 previewPos(0, 0, wheelOffs - 0.71f);
			gameCar.SetWorldPos(previewPos);
			if (isAxel)
			{
				const auto& fit = axelVisualFit::GetFit();
				bool haveFit = fit.valid;
				unsigned used = 0;
				for (auto it = gameCar.GetWheels().begin(); it != gameCar.GetWheels().end() && haveFit; ++it)
				{
					const auto pt = (*it)->GetPos();
					const unsigned corner = axelVisualFit::Corner(pt.x, pt.y);
					haveFit = (used & (1u << corner)) == 0;
					used |= 1u << corner;
				}
				haveFit = haveFit && used == 15;
				if (haveFit)
				{
					for (auto it = gameCar.GetWheels().begin(); it != gameCar.GetWheels().end(); ++it)
					{
						const auto pt = (*it)->GetPos();
						const unsigned corner = axelVisualFit::Corner(pt.x, pt.y);
						auto& draw = (*it)->GetGrActor();
						draw.SetPos(fit.points[corner]);
						draw.SetRot((corner & 1u) ? D3DXQUATERNION(0, 0, 1, 0) : NullQuaternion);
					}
				}
				// The garage platform under all four tires is z=-0.695.
				// Ground the preview against the rendered tire bounds rather than the PhysX radius.
				const float floorZ = _garageMapObj->GetGameObj().GetWorldPos().z - 0.695f;
				float bottom = std::numeric_limits<float>::max();
				for (auto it = gameCar.GetWheels().begin(); it != gameCar.GetWheels().end(); ++it)
					bottom = std::min(bottom, (*it)->GetGrActor().GetWorldAABB(true).min.z);
				if (bottom != std::numeric_limits<float>::max())
				{
					previewPos.z += floorZ - bottom;
					gameCar.SetWorldPos(previewPos);
					for (auto it = gameCar.GetWheels().begin(); it != gameCar.GetWheels().end(); ++it)
					{
						auto& wheel = (*it)->GetGrActor();
						const float gap = wheel.GetWorldAABB(true).min.z - floorZ;
						if (!haveFit && std::abs(gap) < 0.12f)
						{
							auto pos = wheel.GetPos();
							pos.z -= gap;
							wheel.SetPos(pos);
						}
					}
				}
			}
			_carMapObj->GetGameObj().GetGrActor().SetVisible(visible());

			SetCarColor(color);
			if (rideHeightQA::AppliesTo(_car->GetRecord()->GetName()))
				AdjustRideHeightBody(rideHeightQA::Get(_car->GetRecord()->GetName()));
		}

		_secretMapObj->GetGameObj().GetGrActor().SetVisible(_car && secret);
	}
}

void CarFrame::SetCar(MapObjRec* value, const D3DXCOLOR& color, bool secret)
{
	SetCar(menu()->GetRace()->GetGarage().FindCar(value), color, secret);
}

void CarFrame::AdjustRideHeightBody(int deltaCm)
{
	if (_carMapObj)
		rideHeightQA::ShiftRenderBody(_carMapObj->GetGameObj<RockCar>(), deltaCm);
}

D3DXCOLOR CarFrame::GetCarColor()
{
	if (_carMapObj)
	{
		graph::IVBMeshNode& mesh = static_cast<graph::IVBMeshNode&>(_carMapObj->GetGameObj().GetGrActor().GetNodes().front());
		return mesh.material.Get()->samplers[0].GetColor();
	}
	return clrWhite;
}

void CarFrame::SetCarColor(const D3DXCOLOR& value)
{
	if (_carMapObj)
	{
		graph::IVBMeshNode& mesh = static_cast<graph::IVBMeshNode&>(_carMapObj->GetGameObj().GetGrActor().GetNodes().front());
		mesh.material.Get()->samplers[0].SetColor(value);
	}
}

void CarFrame::SetSlots(Player* player, bool includeDefSlots)
{
	if (_carMapObj == NULL)
		return;

	RockCar& gameCar = _carMapObj->GetGameObj<RockCar>();
	gameCar.GetWeapons().Clear();

	for (int i = Player::stHyper; i <= Player::stWeapon4; ++i)
	{
		Player::SlotType type = (Player::SlotType)i;
		WeaponItem* slot = NULL;

		Garage::PlaceSlot placeSlot = _car->GetSlot(type);
		if (!placeSlot.active || !placeSlot.show)
			continue;

		if (includeDefSlots)
		{
			const Garage::PlaceItem* placeItem = placeSlot.defItem != NULL ? placeSlot.FindItem(placeSlot.defItem) : NULL;
			if (placeItem)
			{
				slot = &placeSlot.defItem->GetItem<WeaponItem>();
				slot->SetPos(placeSlot.pos + placeItem->offset);
				slot->SetRot(placeItem->rot);
			}
			else if (player)
			{
				Record* playerSlot = player->GetSlot(type);
				if (playerSlot && placeSlot.FindItem(playerSlot) == NULL)
					continue;
			}
		}

		if (player)
		{
			if (slot == NULL)
				slot = player->GetSlotInst(type) ? &player->GetSlotInst(type)->GetItem<WeaponItem>() : NULL;
		}

		if (slot)
		{	
			const Garage::PlaceItem* placeItem = placeSlot.FindItem(slot->GetSlot()->GetRecord());
			if (placeItem && slot->GetMapObj())
			{
				MapObj& wpn = gameCar.GetWeapons().Add(slot->GetMapObj());
				wpn.GetGameObj().SetPos(placeSlot.pos + placeItem->offset);
				wpn.GetGameObj().SetRot(placeItem->rot);
			}
		}
	}
}

void CarFrame::SetCamStyle(CamStyle value, bool instant)
{
	if (_camStyle == value)
		return;
	CamStyle lastCamStyle = _camStyle;
	_camStyle = value;

	D3DXVECTOR3 pos = NullVector;
	D3DXQUATERNION rot = NullQuaternion;
	CameraManager* camera = menu()->GetRace()->GetWorld()->GetCamera();
	graph::Camera* cameraInst = menu()->GetRace()->GetWorld()->GetGraph()->GetCamera();	

	camera->StopFly();

	switch (value)
	{
	case csCar:
	{
		if (lastCamStyle == csSlots)
		{
			pos = _camLastPos;
			rot = _camLastRot;
		}
		else
		{
			pos = D3DXVECTOR3(2.9176455f, 3.8489482f, 1.2934232f);
			rot = D3DXQUATERNION(0.11683256f, 0.058045074f, -0.88791621f, 0.44111854f);
		}

		camera->SetTarget(D3DXVECTOR4(0, 0, 0, 5.0f));
		camera->SetClampAngle(D3DXVECTOR4(0.0f, 0.0f, 25.0f * D3DX_PI/180, 80.0f * D3DX_PI/180));
		camera->SetAngleSpeed(D3DXVECTOR3(D3DX_PI/48, 0, 0));
		camera->SetStableAngle(D3DXVECTOR3(75.0f * D3DX_PI/180, 0, 0));
		break;
	}

	case csSlots:
	{
		D3DXVECTOR3 posList[8] = {
			D3DXVECTOR3(-5.6156259f, 4.3894496f, 1.3072476f),
			D3DXVECTOR3(1.0063084f, 6.9253764f, 1.7360222f),
			D3DXVECTOR3(5.6724834f, 4.9537153f, 1.3952403f),
			D3DXVECTOR3(7.0655332f, -1.0402107f, 1.2024049f),
			D3DXVECTOR3(5.4610982f, -5.3067584f, 1.2650701f),
			D3DXVECTOR3(-1.1062316f, -7.5020962f, 1.1599010f),
			D3DXVECTOR3(-5.9399834f, -4.8825927f, 1.0367264f),
			D3DXVECTOR3(-7.4102926f, 0.61909121f, 1.1492375f)
		};

		D3DXQUATERNION rotList[8] = {
			D3DXQUATERNION(0.021078700f, 0.10266567f, -0.20001189f, 0.97417259f),
			D3DXQUATERNION(0.093931124f, 0.099822313f, -0.67882264f, 0.72140080f),
			D3DXQUATERNION(0.098612130f, 0.053653944f, -0.87284911f, 0.47491166f),
			D3DXQUATERNION(0.10475823f, 0.0032271212f, -0.99402952f, 0.030623097f),
			D3DXQUATERNION(0.10137362f, -0.026610103f, -0.96191424f, -0.25249690f),
			D3DXQUATERNION(0.070100352f, -0.063905962f, -0.73568070f, -0.67066783f),
			D3DXQUATERNION(0.041057255f, -0.077143900f, -0.46803388f, -0.87939179f),
			D3DXQUATERNION(0.0077582477f, -0.092043117f, -0.083636492f, -0.99221748f)
		};

		D3DXQUATERNION camRot = cameraInst->GetRot();
		float minAngle;

		for (int i = 0; i < 8; ++i)
		{
			float angle = abs(QuatAngle(camRot, rotList[i]));
			if (i == 0 || minAngle > angle)
			{
				minAngle = angle;
				pos = posList[i];
				rot = rotList[i];
			}
		}

		camera->ChangeStyle(CameraManager::csBlock);
		break;
	}
	}

	_camLastPos = cameraInst->GetPos();
	_camLastRot = cameraInst->GetRot();

	if (instant)
	{
		cameraInst->SetPos(pos);
		cameraInst->SetRot(rot);
	}
	else
	{
		camera->FlyTo(pos, rot, 0.5f);
	}

	if (_camStyle == csCar)
		camera->ChangeStyle(CameraManager::csAutoObserver);

	if (lastCamStyle == csCar)
	{
		D3DXVECTOR4 target = camera->GetTarget();
		camera->GetObserverCoord(D3DXVECTOR3(target.x, target.y, target.z), target.w, &_camLastPos, _camLastRot, NullVec2, 0, false, false, true, NULL, NULL, NULL);
	}
}




SpaceshipFrame::SpaceshipFrame(Menu* menu, RaceMenu* raceMenu, gui::Widget* parent): MenuFrame(menu, parent), _raceMenu(raceMenu), _redLampTime(0.0f)
{
	{		
		D3DXVECTOR3 center = D3DXVECTOR3(63.0f, 0.0f, 23.0f);

		MapObjRec* record =  menu->GetDB()->GetRecord(MapObjLib::ctDecoration, "Misc\\space2");
		_spaceMapObj = &menu->GetRace()->GetMap()->AddMapObj(record);
		_spaceMapObj->GetGameObj().GetGrActor().SetVisible(false);		

		graph::PlaneNode* spaceSprite = &((graph::PlaneNode&)_spaceMapObj->GetGameObj().GetGrActor().GetNodes().front());		

		D3DXVECTOR2 imageSize = static_cast<graph::Sampler2d&>(spaceSprite->material.Get()->samplers.front()).GetSize();
		float aspect = imageSize.x/imageSize.y;
		spaceSprite->SetPos(center);
		spaceSprite->SetScale(D3DXVECTOR3(aspect * 70.0f, 70.0f, 1.0f));
		spaceSprite->SetPitchAngle(-D3DX_PI/2);
		spaceSprite->SetRollAngle(-D3DX_PI/2);
	}

	{
		MapObjRec* record =  menu->GetDB()->GetRecord(MapObjLib::ctDecoration, "Misc\\angar");
		_angarMapObj = &menu->GetRace()->GetMap()->AddMapObj(record);	
		_angarMapObj->GetGameObj().GetGrActor().SetVisible(false);
	}
}

SpaceshipFrame::~SpaceshipFrame()
{
	Show(false);

	menu()->GetRace()->GetMap()->DelMapObj(_angarMapObj);
	menu()->GetRace()->GetMap()->DelMapObj(_spaceMapObj);

	menu()->GetRace()->GetWorld()->GetCamera()->ChangeStyle(CameraManager::csFreeView);
}

void SpaceshipFrame::OnProgress(float deltaTime)
{
	_redLampTime = fmodf(_redLampTime, 3.0f);
	float redIntens = ClampValue((_redLampTime - 1.5f)/0.15f, 0.0f, 1.0f) - ClampValue((_redLampTime - 2.85f)/0.15f, 0.0f, 1.0f);
	redIntens = 0.7f * redIntens;
	_redLampTime += deltaTime;

	menu()->GetEnv()->SwitchOnLamp(1, _redLampTime >= 1.5f);
	menu()->GetEnv()->SetLampColor(clrRed * redIntens, 1);
}

void SpaceshipFrame::OnShow(bool value)
{
	_angarMapObj->GetGameObj().GetGrActor().SetVisible(value);
	_spaceMapObj->GetGameObj().GetGrActor().SetVisible(value);

	if (value)
	{
		menu()->GetEnv()->SetWorldType(Environment::wtAngar);
		menu()->GetEnv()->SetWheater(Environment::ewAngar);
		menu()->GetEnv()->StartScene();

		menu()->GetEnv()->SetLampPos(D3DXVECTOR3(22.169474f, -5.9075522f, 35.802311f), 0);
		menu()->GetEnv()->SetLampRot(D3DXQUATERNION(-0.47304764f, 0.077942163f, 0.86590993f, 0.14267041f), 0);
		menu()->GetEnv()->SetLampColor(clrWhite, 0);
		menu()->GetEnv()->SwitchOnLamp(0, true);

		menu()->GetEnv()->SetLampPos(D3DXVECTOR3(-20.881384f, -21.184746f, 26.121809f), 1);
		menu()->GetEnv()->SetLampRot(D3DXQUATERNION(-0.16464995f, 0.34524971f, 0.39772648f, 0.83397770f), 1);
		menu()->GetEnv()->SetLampColor(clrRed * 0.8f, 1);
		menu()->GetEnv()->SwitchOnLamp(1, false);

		menu()->GetEnv()->SetLampPos(D3DXVECTOR3(52.307316f, 24.327570f, 32.772705f), 2);
		menu()->GetEnv()->SetLampRot(D3DXQUATERNION(0.21948183f, 0.18329506f, -0.73549527f, 0.61423278f), 2);
		menu()->GetEnv()->SetLampColor(D3DXCOLOR(0xff88fefe), 2);
		menu()->GetEnv()->SwitchOnLamp(2, true);

		CameraManager* camera = menu()->GetRace()->GetWorld()->GetCamera();
		graph::Camera* cameraInst = menu()->GetRace()->GetWorld()->GetGraph()->GetCamera();	

		camera->StopFly();
		cameraInst->SetPos(D3DXVECTOR3(-43.756214f, -11.786510f, 21.129881f));
		cameraInst->SetRot(D3DXQUATERNION(-0.028391786f, 0.21455817f, 0.12807286f, 0.96786171f));
		camera->ChangeStyle(CameraManager::csAutoObserver);

		camera->SetTarget(D3DXVECTOR4(0, 0, 0, 50.0f));
		camera->SetClampAngle(D3DXVECTOR4(40.0f * D3DX_PI/180, 30.0f * D3DX_PI/180, 45.0f * D3DX_PI/180, 80.0f * D3DX_PI/180));
		camera->SetAngleSpeed(D3DXVECTOR3(D3DX_PI/96, 0, 0));
		camera->SetStableAngle(D3DXVECTOR3(65.0f * D3DX_PI/180, 0, 0));

		_redLampTime = 0.0f;
	}
	else
		menu()->GetEnv()->ReleaseScene();
}




GarageFrame::GarageFrame(Menu* menu, RaceMenu* raceMenu, gui::Widget* parent): MenuFrame(menu, parent), _raceMenu(raceMenu), _lastCarIndex(-1), _hudLayoutScale(1.0f), _topLayoutScale(1.0f), _colorCarouselOffset(0), _colorSelectorLayoutScale(1.0f)
{
	const D3DXCOLOR color2 = D3DXCOLOR(214.0f, 214.0f, 214.0f, 255.0f)/255.0f;

	StringValue strLabels[cLabelEnd] = {svNull, svNull, svNull, svNull};
	std::string fontLabels[cLabelEnd] = {"ShopPerformanceHeader", "ShopName", "Small", "Small"};
	gui::Text::HorAlign horLabels[cLabelEnd] = {gui::Text::haCenter, gui::Text::haCenter, gui::Text::haLeft, gui::Text::haCenter};
	gui::Text::VertAlign vertLabels[cLabelEnd] = {gui::Text::vaCenter, gui::Text::vaCenter, gui::Text::vaCenter, gui::Text::vaCenter};
	D3DXCOLOR colorLabels[cLabelEnd] = {color2, clrWhite, color2, color2};

	// Original approved artwork; every interactive widget is layered on top.
	_hudFrame = menu->CreatePlane(root(), this,
		"GUI\\RiffshotShop\\vehicle_shop_bordeaux_final_top_hud.png",
		false, IdentityVec2, gui::Material::bmTransparency);
	_hudFrame->SetAnchor(gui::Widget::waNone);
	_hudFrame->SetAlign(gui::Widget::waNone);

	_topPanel = menu->CreatePlane(root(), this,
		"GUI\\RiffshotShop\\Top\\header_hit_target.png",
		false, IdentityVec2, gui::Material::bmTransparency);
	_topPanel->SetAlign(gui::Widget::waTop);
	_topPanel->SetVisible(true);
	_carGrid = menu->CreateGrid(_topPanel, NULL, gui::Grid::gsHorizontal);
	_carGrid->SetAlign(gui::Widget::waLeftTop);

	_bottomPanel = menu->CreatePlane(root(), this, "GUI\\bottomPanel2.png", true, IdentityVec2, gui::Material::bmTransparency);
	_bottomPanel->SetAnchor(gui::Widget::waBottom);
	_bottomPanel->SetAlign(gui::Widget::waBottom);
	_bottomPanel->SetVisible(false);

	_rightPanel = menu->CreatePlane(root(), this, "GUI\\rightPanel2.png", true, IdentityVec2, gui::Material::bmTransparency);
	_rightPanel->SetAlign(gui::Widget::waRight);
	_rightPanel->SetVisible(false);

	_leftPanel = menu->CreatePlane(root(), this,
		"GUI\\RiffshotShop\\Top\\header_hit_target.png",
		false, IdentityVec2, gui::Material::bmTransparency);
	_leftPanel->SetAnchor(gui::Widget::waNone);
	_leftPanel->SetAlign(gui::Widget::waNone);

	_headerBg = menu->CreatePlane(_topPanel, this, "GUI\\header2.png", true, IdentityVec2, gui::Material::bmTransparency);
	_headerBg->SetAlign(gui::Widget::waCenter);
	_headerBg->SetVisible(false);

	for (unsigned i = 0; i < 2; ++i)
	{
		_shopCarArrows[i] = _raceMenu->CreateArrow(_topPanel, this);
		_shopCarArrows[i]->SetStyle(gui::Button::bsSimple);
		_shopCarArrows[i]->SetAnchor(gui::Widget::waNone);
		_shopCarArrows[i]->SetAlign(gui::Widget::waNone);
		_shopCarArrows[i]->SetRot(i == 0 ? 0.0f : D3DX_PI);
		_shopCarArrows[i]->GetFon()->SetColor(D3DXCOLOR(0xffffc54a));
		_shopCarArrows[i]->GetSel()->SetColor(D3DXCOLOR(0xffffe6a3));
		_shopCarArrows[i]->SetVisible(false);
	}
	_balanceDivider = menu->CreatePlane(_hudFrame, NULL, std::string(), false,
		IdentityVec2, gui::Material::bmTransparency);
	_balanceDivider->SetAlign(gui::Widget::waNone);
	_balanceDivider->SetAnchor(gui::Widget::waNone);
	_balanceDivider->SetEnabled(false);
	_balanceDivider->GetMaterial().SetColor(D3DXCOLOR(0xbbc8ad98));
	_balanceTitle = menu->CreateLabel("SALDO DO JOGADOR", _hudFrame,
		"ShopBalanceTitle", NullVec2, gui::Text::haCenter, gui::Text::vaCenter,
		D3DXCOLOR(0xfff2f2f2));
	_balanceTitle->SetFlag(gui::Widget::wfClientClip, true);
	_balanceIcon = menu->CreatePlane(_hudFrame, NULL,
		"GUI\\RiffshotShop\\Top\\real_currency.png", false,
		IdentityVec2, gui::Material::bmTransparency);
	_balanceValue = menu->CreateLabel("", _hudFrame,
		"ShopPrice", NullVec2, gui::Text::haCenter, gui::Text::vaCenter, D3DXCOLOR(0xffffd84d));
	// The measured safe area, not glyph clipping, keeps the balance in the frame.

	_menuItems[miExit] = menu->CreateMenuButton(svNull, "ShopDisplay", "", "", _hudFrame, this, IdentityVec2, gui::Button::bsSelAnim, clrWhite);
	_menuItems[miExit]->SetText("VOLTAR");

	_menuItems[miBuy] = menu->CreateMenuButton(svNull, "ShopDisplay", "", "GUI\\RiffshotShop\\vehicle_shop_buy_overlay.png", _hudFrame, this, IdentityVec2, gui::Button::bsSelAnim, clrWhite);
	_menuItems[miBuy]->SetText("COMPRAR");
	gui::Material* buyHover = _menuItems[miBuy]->GetOrCreateSel();
	buyHover->SetBlending(gui::Material::bmAdditive);
	buyHover->SetColor(D3DXCOLOR(0x39fff4db));

	_rideHeightLabel = NULL;
	for (int i = 0; i < 3; ++i)
		_rideHeightButtons[i] = NULL;
	if (rideHeightQA::Enabled())
	{
		_rideHeightLabel = menu->CreateLabel("ALTURA VISUAL  0 cm", root(), "Small", NullVec2,
			gui::Text::haCenter, gui::Text::vaCenter, D3DXCOLOR(0xffffd84d));
		_rideHeightLabel->SetAnchor(gui::Widget::waNone);
		_rideHeightLabel->SetAlign(gui::Widget::waNone);
		const char* captions[3] = {"- 1 cm", "+ 1 cm", "PADRAO"};
		for (int i = 0; i < 3; ++i)
		{
			_rideHeightButtons[i] = menu->CreateMenuButton(svNull, "Small", "", "", root(),
				this, IdentityVec2, gui::Button::bsSelAnim, clrWhite);
			_rideHeightButtons[i]->SetText(captions[i]);
			_rideHeightButtons[i]->SetAnchor(gui::Widget::waNone);
			_rideHeightButtons[i]->SetAlign(gui::Widget::waNone);
		}
	}

	gui::Widget* labelsParent[cLabelEnd] = {_hudFrame, _hudFrame, _hudFrame, _hudFrame};
	for (int i = 0; i < cLabelEnd; ++i)
		_labels[i] = menu->CreateLabel(strLabels[i], labelsParent[i], fontLabels[i], NullVec2, horLabels[i], vertLabels[i], colorLabels[i]);
	_labels[mlHeader]->SetText("Loja");
	_labels[mlHeader]->SetAnchor(gui::Widget::waNone);
	_labels[mlHeader]->SetAlign(gui::Widget::waNone);
	_labels[mlHeader]->SetEnabled(false);
	_labels[mlCarName]->SetText("");
	_labels[mlCarInfo]->SetWordWrap(true);
	_labels[mlCarInfo]->SetFlag(gui::Widget::wfClientClip, true);
	std::string priceCaption("PRE");
	priceCaption += static_cast<char>(0xc7);
	priceCaption += "O";
	_labels[mlPrice]->SetText(priceCaption);
	_priceUnavailable = menu->CreateLabel("-", _hudFrame, "Small", NullVec2, gui::Text::haCenter, gui::Text::vaCenter, D3DXCOLOR(0xffffd36b));
	_priceUnavailable->SetVisible(false);
	_priceText = menu->CreateLabel("", _hudFrame, "ShopPrice", NullVec2, gui::Text::haCenter, gui::Text::vaCenter, D3DXCOLOR(0xffffd84d));
	_priceText->SetVisible(false);
	_priceStrike = menu->CreatePlane(_hudFrame, NULL, std::string(), false,
		IdentityVec2, gui::Material::bmTransparency);
	_priceStrike->GetMaterial().SetColor(D3DXCOLOR(0xffff4444));
	_priceStrike->SetEnabled(false);
	_priceStrike->SetVisible(false);
	_priceIcon = menu->CreatePlane(_hudFrame, NULL,
		"GUI\\RiffshotShop\\Top\\real_currency.png", false,
		IdentityVec2, gui::Material::bmTransparency);
	_priceIcon->SetVisible(false);

	_colorGrid = menu->CreateGrid(_leftPanel, NULL, gui::Grid::gsVertical);
	_colorGrid->SetAlign(gui::Widget::waCenter);
	_colorGrid->SetRot(0.0f);
	_colorGrid->hideInvisible(true);
	UpdateColorList();

	_colorScrollUp = _raceMenu->CreateArrow(_leftPanel, this);
	_colorScrollUp->SetRot(0.0f);
	_colorScrollUp->GetFon()->SetAlpha(0.0f);
	_colorScrollUp->GetSel()->SetAlpha(0.0f);
	_colorArrowVisuals[0].button = _colorScrollUp;
	_colorArrowVisuals[0].overlay = menu->CreatePlane(_colorScrollUp, NULL,
		VehicleColorSelectorArrowPath(0, "idle"), false, IdentityVec2,
		gui::Material::bmTransparency);

	_colorScrollDown = _raceMenu->CreateArrow(_leftPanel, this);
	_colorScrollDown->SetRot(0.0f);
	_colorScrollDown->GetFon()->SetAlpha(0.0f);
	_colorScrollDown->GetSel()->SetAlpha(0.0f);
	_colorArrowVisuals[1].button = _colorScrollDown;
	_colorArrowVisuals[1].overlay = menu->CreatePlane(_colorScrollDown, NULL,
		VehicleColorSelectorArrowPath(1, "idle"), false, IdentityVec2,
		gui::Material::bmTransparency);
	for (unsigned i = 0; i < cVehicleShopVisibleColorCount; ++i)
	{
		_colorEmptySlotOverlays[i] = menu->CreatePlane(_leftPanel, NULL,
			VehicleColorSelectorSlotPath(i + 1, "disabled"), false,
			IdentityVec2, gui::Material::bmTransparency);
		_colorEmptySlotOverlays[i]->SetEnabled(false);
		_colorEmptySlotOverlays[i]->SetVisible(false);
	}
	RefreshColorList();

	_performanceCard = menu->CreatePlane(root(), this,
		"GUI\\RiffshotShop\\Top\\header_hit_target.png",
		false, IdentityVec2, gui::Material::bmTransparency);

	const std::string performanceIconPaths[cVehiclePerformanceIconEnd] = {
		"GUI\\RiffshotShop\\Performance\\header.png",
		"GUI\\RiffshotShop\\Performance\\speed.png",
		"GUI\\RiffshotShop\\Performance\\resistance.png",
		"GUI\\RiffshotShop\\Performance\\damage.png"
	};
	const char* performanceNames[cVehiclePerformanceIconEnd] = {
		"DESEMPENHO", "VELOCIDADE", "BLINDAGEM", "DANO"
	};
	for (int i = 0; i < cVehiclePerformanceIconEnd; ++i)
	{
		_performanceIcons[i] = menu->CreatePlane(_performanceCard, NULL,
			performanceIconPaths[i], false, IdentityVec2, gui::Material::bmTransparency);
		_performanceStaticLabels[i] = menu->CreateLabel(performanceNames[i], _performanceCard,
			i == vpiHeader ? "ShopPerformanceHeader" : "ShopPerformanceBody", NullVec2,
			gui::Text::haLeft, i == vpiHeader ? gui::Text::vaBottom : gui::Text::vaCenter, D3DXCOLOR(0xFFF4F3ED));
	}

	const std::string performanceBarPaths[cVehiclePerformanceBarEnd] = {
		"GUI\\RiffshotShop\\Performance\\speed_segment.png",
		"GUI\\RiffshotShop\\Performance\\armor_segment.png",
		"GUI\\RiffshotShop\\Performance\\damage_segment.png"
	};
	for (int i = 0; i < cVehiclePerformanceBarEnd; ++i)
		for (int cell = 0; cell < cPerformanceSegments; ++cell)
		{
			gui::ProgressBar* segment = menu->CreateBar(_performanceCard, NULL,
				performanceBarPaths[i], "GUI\\RiffshotShop\\Performance\\empty_segment.png");
			segment->GetBack().SetBlending(gui::Material::bmTransparency);
			segment->GetFront().SetColor(D3DXCOLOR(0x00FFFFFF));
			segment->SetProgress(0.0f);
			_performanceBars[i][cell] = segment;
		}

	for (int i = 0; i < cVehiclePerformanceBarEnd; ++i)
		_performanceLabels[i] = menu->CreateLabel("-", _performanceCard,
			"ShopPerformanceValue", NullVec2, gui::Text::haRight,
			gui::Text::vaCenter, D3DXCOLOR(0xFFF4F3ED));
}

GarageFrame::~GarageFrame()
{
	menu()->UnregNavElements(_menuItems[miExit]);

	for (int i = 0; i < cLabelEnd; ++i)
		menu()->ReleaseWidget(_labels[i]);
	menu()->ReleaseWidget(_balanceDivider);
	menu()->ReleaseWidget(_balanceTitle);
	menu()->ReleaseWidget(_balanceIcon);
	menu()->ReleaseWidget(_balanceValue);

	menu()->ReleaseWidget(_leftPanel);
	menu()->ReleaseWidget(_rightPanel);
	menu()->ReleaseWidget(_performanceCard);
	menu()->ReleaseWidget(_hudFrame);
	menu()->ReleaseWidget(_bottomPanel);
	menu()->ReleaseWidget(_topPanel);
}

gui::PlaneFon* GarageFrame::AddCar(gui::Grid* grid, Garage::Car* car, bool locked, bool revealIdentity)
{
	std::string thumbnailPath("GUI\\Cars\\");
	thumbnailPath += car->GetRecord()->GetName();
	thumbnailPath += ".png";

	gui::PlaneFon* plane = menu()->CreatePlane(grid, this,
		"GUI\\RiffshotShop\\Top\\header_hit_target.png",
		false, IdentityVec2, gui::Material::bmTransparency);
	plane->GetMaterial().SetAlpha(0.0f);
	plane->SetData(car);

	gui::PlaneFon* selection = menu()->CreatePlane(plane, NULL,
		"GUI\\RiffshotShop\\Top\\slot_bordeaux_selected.png", false, IdentityVec2, gui::Material::bmTransparency);
	selection->SetVisible(false);

	menu()->CreatePlane(plane, this,
		thumbnailPath,
		true, IdentityVec2, gui::Material::bmTransparency);

	gui::PlaneFon* lockIcon = menu()->CreatePlane(plane, this,
		"GUI\\RiffshotShop\\Top\\lock_icon_reconstructed.png",
		true, IdentityVec2, gui::Material::bmTransparency);
	lockIcon->SetVisible(locked);

	CarData data;
	data.car = car;
	data.locked = locked;
	data.revealIdentity = revealIdentity;
	_cars.push_back(data);

	return plane;
}

void GarageFrame::UpdateCarList(gui::Grid* grid)
{
	_cars.clear();
	grid->DeleteAllChildren();
	D3DXVECTOR2 size = NullVec2;

	Garage::Cars avCars;
	Garage::Cars secretCars;
	Garage::Cars lockCars;

	for (Garage::Cars::const_iterator iter = garage().GetCars().begin(); iter != garage().GetCars().end(); ++iter)
	{
		MapObjRec* record = (*iter)->GetRecord();
		if (!record)
			continue;
		const bool isAxel = record->GetName() == "axel";
		bool isSecret = true;
		for (Tournament::Planets::const_iterator iterPlanet = tournament().GetPlanets().begin(); iterPlanet != tournament().GetPlanets().end(); ++iterPlanet)
			if ((*iterPlanet)->FindCar(*iter) != (*iterPlanet)->GetCars().end())
			{
				isSecret = false;
				break;
			}

		const auto offer = menu()->IsCampaign() ? player()->GetCampaignCarOffer(*record)
			: CampaignCarOwnership::Offer::ForSale;
		if (menu()->IsCampaign() && isSecret && !isAxel && offer == CampaignCarOwnership::Offer::ForSale)
			continue;

		bool hasItem = garage().FindItem(*iter) != garage().GetItems().end();
		bool checkAch = achievment().CheckMapObj(record);

		if (offer == CampaignCarOwnership::Offer::RewardOnly)
			lockCars.push_back(*iter);
		else if (isAxel || offer == CampaignCarOwnership::Offer::Owned)
			avCars.push_back(*iter);
		else if (isSecret && checkAch)
			secretCars.push_back(*iter);
		else if (hasItem && checkAch)
			avCars.push_back(*iter);
		else
			lockCars.push_back(*iter);
	}

	struct Pred
	{
		bool operator()(Garage::Car* car1, Garage::Car* car2)
		{
			if (car1->GetCost() < car2->GetCost())
				return true;
			else
				return false;
		}
	};
	//lockCars.sort(Pred());

	for (Garage::Cars::const_iterator iter = avCars.begin(); iter != avCars.end(); ++iter)
	{
		gui::PlaneFon* plane = AddCar(grid, *iter, false, false);
		size = plane->GetSize();
	}

	for (Garage::Cars::const_iterator iter = secretCars.begin(); iter != secretCars.end(); ++iter)
	{
		gui::PlaneFon* plane = AddCar(grid, *iter, false, false);
		size = plane->GetSize();
	}

	for (Garage::Cars::const_iterator iter = lockCars.begin(); iter != lockCars.end(); ++iter)
	{
		const bool revealIdentity = (*iter)->GetRecord() &&
			(*iter)->GetRecord()->GetName() == "axel";
		gui::PlaneFon* plane = AddCar(grid, *iter, true, revealIdentity);
		size = plane->GetSize();
	}

	grid->cellSize(size + D3DXVECTOR2(0.0f, 0.0f));
	grid->Reposition();
}

GarageFrame::Cars::const_iterator GarageFrame::FindCar(Garage::Car* car)
{
	for (Cars::const_iterator iter = _cars.begin(); iter != _cars.end(); ++iter)
		if (iter->car == car)
			return iter;

	return _cars.end();
}

void GarageFrame::AdjustCarList()
{
	const int totalCars = static_cast<int>(_carGrid->GetChildren().size());
	const int visibleSlots = 8;
	int selectedIndex = -1;
	int currentIndex = 0;
	for (gui::Widget::Children::const_iterator iter = _carGrid->GetChildren().begin();
		iter != _carGrid->GetChildren().end(); ++iter, ++currentIndex)
	{
		if ((*iter)->GetData() == car())
		{
			selectedIndex = currentIndex;
			break;
		}
	}

	const int maxFirstIndex = std::max(totalCars - visibleSlots, 0);
	const int firstIndex = selectedIndex < 0
		? 0
		: lsl::ClampValue(selectedIndex - 3, 0, maxFirstIndex);
	_carGrid->SetPos(D3DXVECTOR2(-cVehicleShopHeaderWidth * _hudLayoutScale * 0.5f, 0.0f));
	_carGrid->SetSize(D3DXVECTOR2(cVehicleShopHeaderWidth * _hudLayoutScale,
		cVehicleShopHeaderHeight * _topLayoutScale));

	int index = 0;
	Cars::const_iterator carDataIter = _cars.begin();
	for (gui::Widget::Children::const_iterator iter = _carGrid->GetChildren().begin();
		iter != _carGrid->GetChildren().end(); ++iter, ++index, ++carDataIter)
	{
		gui::PlaneFon* carPlane = static_cast<gui::PlaneFon*>(*iter);
		gui::Widget::Children::const_iterator child = carPlane->GetChildren().begin();
		gui::PlaneFon* selection = static_cast<gui::PlaneFon*>(*child++);
		gui::PlaneFon* thumbnail = static_cast<gui::PlaneFon*>(*child++);
		gui::PlaneFon* lockIcon = static_cast<gui::PlaneFon*>(*child);
		const int slotIndex = index - firstIndex;
		const bool visible = slotIndex >= 0 && slotIndex < visibleSlots;
		carPlane->SetVisible(visible);
		if (!visible)
			continue;

		const VehicleShopCardRect& hitRect = cVehicleShopHitRects[slotIndex];
		const VehicleShopCardRect& thumbnailRect = cVehicleShopThumbnailRects[slotIndex];
		const VehicleShopCardRect& lockRect = cVehicleShopLockRects[slotIndex];
		const VehicleShopCardRect& selectionRect = hitRect;
		const float hitCenterX = hitRect.x + hitRect.width * 0.5f;
		const float hitCenterY = hitRect.y + hitRect.height * 0.5f;
		carPlane->SetPos(D3DXVECTOR2(ShopTopX(hitCenterX) * _hudLayoutScale,
			hitCenterY * _topLayoutScale));
		carPlane->SetSize(D3DXVECTOR2((ShopTopX(hitRect.x + hitRect.width) - ShopTopX(hitRect.x)) * _hudLayoutScale,
			hitRect.height * _topLayoutScale));
		selection->GetMaterial().GetSampler().SetTex(GetTexture("GUI\\RiffshotShop\\Top\\slot_bordeaux_selected.png"));
		selection->SetVisible(carDataIter->car == car());
		selection->SetPos(D3DXVECTOR2(
			(ShopTopX(selectionRect.x + selectionRect.width * 0.5f) - ShopTopX(hitCenterX)) * _hudLayoutScale,
			(selectionRect.y + selectionRect.height * 0.5f - hitCenterY) * _topLayoutScale));
		selection->SetSize(D3DXVECTOR2((ShopTopX(selectionRect.x + selectionRect.width) - ShopTopX(selectionRect.x)) * _hudLayoutScale,
			selectionRect.height * _topLayoutScale));
		thumbnail->SetPos(D3DXVECTOR2(
			(ShopTopX(thumbnailRect.x + thumbnailRect.width * 0.5f) - ShopTopX(hitCenterX)) * _hudLayoutScale,
			(thumbnailRect.y + thumbnailRect.height * 0.5f - hitCenterY) * _topLayoutScale));
		thumbnail->SetSize(menu()->StretchImage(thumbnail->GetMaterial(),
			D3DXVECTOR2(thumbnailRect.width * _hudLayoutScale,
				thumbnailRect.height * _topLayoutScale),
			true, false, true, false));

		lockIcon->SetPos(D3DXVECTOR2(
			(ShopTopX(lockRect.x + lockRect.width * 0.5f) - ShopTopX(hitCenterX)) * _hudLayoutScale,
			(lockRect.y + lockRect.height * 0.5f - hitCenterY) * _topLayoutScale));
		lockIcon->SetSize(menu()->StretchImage(lockIcon->GetMaterial(),
			D3DXVECTOR2(lockRect.width * _topLayoutScale,
				lockRect.height * _topLayoutScale),
			true, false, true, false));
	}

	const bool canStep[] = {selectedIndex > 0, selectedIndex >= 0 && selectedIndex + 1 < totalCars};
	for (unsigned i = 0; i < 2; ++i)
	{
		_shopCarArrows[i]->SetVisible(canStep[i]);
		_shopCarArrows[i]->SetEnabled(canStep[i]);
	}
	_lastCarIndex = selectedIndex;
}

void GarageFrame::SelectCar(const CarData& carData)
{
	_carData = carData;
	const bool hideIdentity = carData.locked && !carData.revealIdentity;
	_raceMenu->carFrame()->SetCar(carData.car, player()->GetColor(), hideIdentity);

	Invalidate();
}

void GarageFrame::PrevCar()
{
	Cars::const_iterator iter = FindCar(car());

	if (iter != _cars.begin())	
		SelectCar(*(--iter));
}

void GarageFrame::NextCar()
{
	Cars::const_iterator iter = FindCar(car());

	if (iter != _cars.end() && iter != --_cars.end())
		SelectCar(*(++iter));
}

void GarageFrame::SwitchCar(int direction)
{
	if (direction < 0)
		PrevCar();
	else if (direction > 0)
		NextCar();
}

gui::Widget* GarageFrame::AddColor(gui::Grid* grid, const D3DXCOLOR& color)
{
	const unsigned colorIndex = static_cast<unsigned>(_colorSelectorVisuals.size());
	gui::Button* box = menu()->CreateMenuButton("", "",
		"GUI\\RiffshotShop\\ColorSelector\\color_slot_fill.png",
		"GUI\\RiffshotShop\\ColorSelector\\color_slot_fill.png",
		grid, this, IdentityVec2, gui::Button::bsSelAnim, clrWhite, Menu::ssButton4);
	box->GetFon()->SetAlpha(0.0f);
	box->GetSel()->SetAlpha(0.0f);

	ColorSelectorVisual visual;
	visual.button = box;
	visual.colorIndex = colorIndex;
	visual.tint = menu()->CreatePlane(box, NULL,
		VehicleColorSelectorSlotPath(1, "tint"), false,
		IdentityVec2, gui::Material::bmTransparency);
	visual.tint->SetEnabled(false);
	visual.tint->GetMaterial().SetColor(color);
	visual.overlay = menu()->CreatePlane(box, NULL,
		VehicleColorSelectorSlotPath(1, "idle"), false,
		IdentityVec2, gui::Material::bmTransparency);
	visual.overlay->SetEnabled(false);
	_colorSelectorVisuals.push_back(visual);
	return box;
}

void GarageFrame::UpdateColorList()
{
	_colorGrid->DeleteAllChildren();
	D3DXVECTOR2 size = NullVec2;

	for (unsigned i = 0; i < Player::cColorsCount; ++i)
	{
		gui::Widget* plane = AddColor(_colorGrid, Player::cLeftColors[i]);
		size = plane->GetSize();
	}

	for (unsigned i = 0; i < Player::cColorsCount; ++i)
	{
		gui::Widget* plane = AddColor(_colorGrid, Player::cRightColors[i]);
		size = plane->GetSize();
	}

	_colorGrid->cellSize(size + D3DXVECTOR2(12.0f, 12.0f));
	_colorGrid->Reposition();
}

void GarageFrame::RefreshColorList()
{
	unsigned index = 0;
	unsigned displaySlot = 0;
	for (gui::Widget::Children::const_iterator iter = _colorGrid->GetChildren().begin();
		iter != _colorGrid->GetChildren().end(); ++iter, ++index)
	{
		ColorSelectorVisual& visual = _colorSelectorVisuals[index];
		const D3DXCOLOR itemColor = visual.tint->GetMaterial().GetColor();
		const bool available = !menu()->IsNetGame()
			|| net()->player()->CheckColor(itemColor);
		const bool inWindow = index >= _colorCarouselOffset
			&& index < _colorCarouselOffset + cVehicleShopVisibleColorCount;
		(*iter)->SetVisible(available && inWindow);
		(*iter)->SetEnabled(available && inWindow);
		if (available && inWindow)
			visual.displaySlot = displaySlot++;
	}
	_colorGrid->Reposition();
	UpdateColorCarouselControls();
	LayoutColorSelectorVisuals();
	UpdateColorSelectorVisuals();
}

void GarageFrame::UpdateColorCarouselControls()
{
	const unsigned colorCount = static_cast<unsigned>(_colorGrid->GetChildren().size());
	const unsigned maxOffset = colorCount > cVehicleShopVisibleColorCount
		? colorCount - cVehicleShopVisibleColorCount
		: 0;
	_colorCarouselOffset = std::min(_colorCarouselOffset, maxOffset);
	_colorScrollUp->SetVisible(true);
	_colorScrollDown->SetVisible(true);
	menu()->SetButtonEnabled(_colorScrollUp, _colorCarouselOffset > 0);
	menu()->SetButtonEnabled(_colorScrollDown, _colorCarouselOffset < maxOffset);
	_colorScrollUp->GetFon()->SetAlpha(0.0f);
	_colorScrollUp->GetSel()->SetAlpha(0.0f);
	_colorScrollDown->GetFon()->SetAlpha(0.0f);
	_colorScrollDown->GetSel()->SetAlpha(0.0f);
	UpdateColorSelectorVisuals();
}

void GarageFrame::LayoutColorSelectorVisuals()
{
	if (!_leftPanel || !_colorGrid)
		return;

	_colorGrid->SetSize(D3DXVECTOR2(
		cVehicleColorSelectorWidth * _colorSelectorLayoutScale,
		cVehicleColorSelectorHeight * _colorSelectorLayoutScale));
	_colorGrid->SetPos(NullVec2);

	unsigned displaySlot = 0;
	for (std::vector<ColorSelectorVisual>::iterator iter = _colorSelectorVisuals.begin();
		iter != _colorSelectorVisuals.end(); ++iter)
	{
		ColorSelectorVisual& visual = *iter;
		if (!visual.button->GetVisible())
			continue;

		visual.displaySlot = displaySlot++;
		const VehicleColorSelectorRect& rect =
			cVehicleColorSelectorSlotRects[visual.displaySlot];
		const D3DXVECTOR2 slotSize(
			rect.width * _colorSelectorLayoutScale,
			rect.height * _colorSelectorLayoutScale);
		visual.button->SetSize(slotSize);
		visual.button->SetPos(D3DXVECTOR2(
			(rect.x + rect.width * 0.5f - cVehicleColorSelectorWidth * 0.5f)
				* _colorSelectorLayoutScale,
			(rect.y + rect.height * 0.5f - cVehicleColorSelectorHeight * 0.5f)
				* _colorSelectorLayoutScale));
		visual.tint->SetPos(NullVec2);
		visual.tint->SetSize(slotSize);
		visual.overlay->SetPos(NullVec2);
		visual.overlay->SetSize(slotSize);
		visual.tint->GetMaterial().GetSampler().SetTex(menu()->GetTexture(
			VehicleColorSelectorSlotPath(visual.displaySlot + 1, "tint")));
		visual.selectionAnimation = false;
		visual.frameIndex = 0;
		visual.frameElapsed = 0.0f;
	}

	for (unsigned i = 0; i < cVehicleShopVisibleColorCount; ++i)
	{
		const VehicleColorSelectorRect& rect = cVehicleColorSelectorSlotRects[i];
		const D3DXVECTOR2 slotSize(
			rect.width * _colorSelectorLayoutScale,
			rect.height * _colorSelectorLayoutScale);
		_colorEmptySlotOverlays[i]->SetPos(D3DXVECTOR2(
			(rect.x + rect.width * 0.5f - cVehicleColorSelectorWidth * 0.5f)
				* _colorSelectorLayoutScale,
			(rect.y + rect.height * 0.5f - cVehicleColorSelectorHeight * 0.5f)
				* _colorSelectorLayoutScale));
		_colorEmptySlotOverlays[i]->SetSize(slotSize);
		_colorEmptySlotOverlays[i]->SetVisible(i >= displaySlot);
	}

	for (unsigned i = 0; i < 2; ++i)
	{
		const VehicleColorSelectorRect& rect = cVehicleColorSelectorArrowRects[i];
		ColorSelectorArrowVisual& visual = _colorArrowVisuals[i];
		const D3DXVECTOR2 arrowSize(
			rect.width * _colorSelectorLayoutScale,
			rect.height * _colorSelectorLayoutScale);
		visual.button->SetPos(D3DXVECTOR2(
			(rect.x + rect.width * 0.5f - cVehicleColorSelectorWidth * 0.5f)
				* _colorSelectorLayoutScale,
			(rect.y + rect.height * 0.5f - cVehicleColorSelectorHeight * 0.5f)
				* _colorSelectorLayoutScale));
		visual.button->SetSize(arrowSize);
		visual.overlay->SetPos(NullVec2);
		visual.overlay->SetSize(arrowSize);
	}
}

void GarageFrame::SetColorSelectorOverlay(
	gui::PlaneFon* overlay, std::string& currentPath, const std::string& path)
{
	if (currentPath == path)
		return;
	overlay->GetMaterial().GetSampler().SetTex(menu()->GetTexture(path));
	currentPath = path;
}

GarageFrame::ColorSelectorVisual* GarageFrame::FindColorSelectorVisual(gui::Widget* widget)
{
	for (std::vector<ColorSelectorVisual>::iterator iter = _colorSelectorVisuals.begin();
		iter != _colorSelectorVisuals.end(); ++iter)
		if (iter->button == widget)
			return &*iter;
	return NULL;
}

bool GarageFrame::IsColorSelectorSlotHit(
	const ColorSelectorVisual& visual, const D3DXVECTOR2& localPoint) const
{
	if (_colorSelectorLayoutScale <= 0.0f || visual.displaySlot >= cVehicleShopVisibleColorCount)
		return false;
	const float x = std::abs(localPoint.x / _colorSelectorLayoutScale);
	const float y = std::abs(localPoint.y / _colorSelectorLayoutScale);
	const float halfWidth = cVehicleSwatchWidth * 0.5f - 5.0f;
	const float halfHeight = cVehicleSwatchHeight * 0.5f - 5.0f;
	if (x > halfWidth || y > halfHeight)
		return false;
	const float dx = std::max(0.0f, x - (halfWidth - cVehicleSwatchRadius));
	const float dy = std::max(0.0f, y - (halfHeight - cVehicleSwatchRadius));
	return dx * dx + dy * dy <= cVehicleSwatchRadius * cVehicleSwatchRadius;
}

void GarageFrame::StartColorSelectionAnimation(ColorSelectorVisual& visual)
{
	visual.selectionAnimation = true;
	visual.frameIndex = 0;
	visual.frameElapsed = 0.0f;
	UpdateColorSelectorVisuals();
}

void GarageFrame::StartColorArrowAnimation(ColorSelectorArrowVisual& visual)
{
	visual.clickAnimation = true;
	visual.frameIndex = 0;
	visual.frameElapsed = 0.0f;
	UpdateColorSelectorVisuals();
}

void GarageFrame::UpdateColorSelectorVisuals()
{
	for (std::vector<ColorSelectorVisual>::iterator iter = _colorSelectorVisuals.begin();
		iter != _colorSelectorVisuals.end(); ++iter)
	{
		ColorSelectorVisual& visual = *iter;
		const bool selected = VehicleColorsMatch(
			visual.tint->GetMaterial().GetColor(), color());
		const bool focused = visual.button->IsFocused();
		const bool disabled = !visual.button->GetEnabled();
		const char* state = "idle";
		if (disabled)
			state = "disabled";
		else if (visual.pressed)
			state = "pressed";
		else if (visual.selectionAnimation && selected)
			state = cVehicleColorSelectorSelectionStates[
				std::min(visual.frameIndex, 4U)];
		else if (selected && (visual.hovered || focused))
			state = "selected_hover";
		else if (selected)
			state = "selected";
		else if (visual.hovered || focused)
			state = "hover";
		SetColorSelectorOverlay(visual.overlay, visual.overlayPath,
			VehicleColorSelectorSlotPath(visual.displaySlot + 1, state));
	}

	for (unsigned i = 0; i < 2; ++i)
	{
		ColorSelectorArrowVisual& visual = _colorArrowVisuals[i];
		if (!visual.button || !visual.overlay)
			continue;
		const bool disabled = !visual.button->GetEnabled();
		const bool highlighted = visual.hovered || visual.button->IsFocused();
		visual.overlay->GetMaterial().SetAlpha(disabled ? 0.35f : (highlighted ? 1.0f : 0.78f));
		const char* state = "hover";
		if (disabled)
			state = "disabled";
		else if (visual.pressed)
			state = "pressed";
		else if (visual.clickAnimation)
			state = cVehicleColorSelectorArrowStates[4 + visual.frameIndex];
		else if (visual.hovered || visual.button->IsFocused())
			state = "hover";
		SetColorSelectorOverlay(visual.overlay, visual.overlayPath,
			VehicleColorSelectorArrowPath(i, state));
	}
}

void GarageFrame::UpdateColorSelectorAnimations(float deltaTime)
{
	const float elapsedMs = std::max(deltaTime, 0.0f) * 1000.0f;
	for (std::vector<ColorSelectorVisual>::iterator iter = _colorSelectorVisuals.begin();
		iter != _colorSelectorVisuals.end(); ++iter)
	{
		ColorSelectorVisual& visual = *iter;
		if (!visual.selectionAnimation || !visual.button->GetVisible())
			continue;
		visual.frameElapsed += elapsedMs;
		while (visual.frameIndex < 5 &&
			visual.frameElapsed >= cVehicleColorSelectorSelectionFrameDurationsMs[visual.frameIndex])
		{
			visual.frameElapsed -= cVehicleColorSelectorSelectionFrameDurationsMs[visual.frameIndex];
			++visual.frameIndex;
		}
		if (visual.frameIndex >= 5)
		{
			visual.selectionAnimation = false;
			visual.frameIndex = 0;
			visual.frameElapsed = 0.0f;
		}
	}

	for (unsigned i = 0; i < 2; ++i)
	{
		ColorSelectorArrowVisual& visual = _colorArrowVisuals[i];
		if (!visual.clickAnimation)
			continue;
		visual.frameElapsed += elapsedMs;
		while (visual.frameIndex < 6 &&
			visual.frameElapsed >= cVehicleColorSelectorArrowFrameDurationsMs[visual.frameIndex])
		{
			visual.frameElapsed -= cVehicleColorSelectorArrowFrameDurationsMs[visual.frameIndex];
			++visual.frameIndex;
		}
		if (visual.frameIndex >= 6)
		{
			visual.clickAnimation = false;
			visual.frameIndex = 0;
			visual.frameElapsed = 0.0f;
		}
	}
	UpdateColorSelectorVisuals();
}

static void FitVehicleShopDescription(Menu* menu, gui::Label* label)
{
	graph::Engine& engine = menu->GetGame()->GetWorld()->GetGraph()->GetEngine();
	graph::TextFont* preferred = menu->GetFont("Small");
	// The description wraps inside its final box; load the font before measuring.
	preferred->Init(engine);
	label->SetFont(preferred);
	if (label->GetTextAABB().GetSize().y > label->GetSize().y)
	{
		graph::TextFont* compact = menu->GetFont("VerySmallThink");
		compact->Init(engine);
		label->SetFont(compact);
	}
}

void GarageFrame::OnProgress(float deltaTime)
{
	if (_shopMoneyLayoutPending && menu()->GetGame()->GetWorld()->GetGraph()->GetEngine().IsReset())
	{
		FitVehicleShopDescription(menu(), _labels[mlCarInfo]);
		UpdateShopBalance();
	}
	UpdateColorSelectorAnimations(deltaTime);
}

void GarageFrame::SelectColor(const D3DXCOLOR& value)
{
	_raceMenu->carFrame()->SetCarColor(value);
	menu()->SetCarColor(value);
}

void GarageFrame::ShowMessage(StringValue message, gui::Widget* sender, const D3DXVECTOR2& slotSize)
{
	D3DXVECTOR2 cellOffs = slotSize/4;
	cellOffs.y = -cellOffs.y;

	//menu()->ShowMessage(GetString(svWarning), GetString(message), GetString(svOk), sender->GetWorldPos() + cellOffs, gui::Widget::waLeftBottom, 0.0f);
	menu()->ShowMessage(GetString(svWarning), GetString(message), GetString(svOk), uiRoot()->GetVPSize()/2, gui::Widget::waCenter, 0.0f);
}

void GarageFrame::ShowAccept(const std::string& message, gui::Widget* sender, const D3DXVECTOR2& slotSize)
{
	D3DXVECTOR2 cellOffs = slotSize/4;
	cellOffs.y = -cellOffs.y;

	//menu()->ShowAccept(message, GetString(svYes), GetString(svNo), sender->GetWorldPos() + cellOffs, gui::Widget::waLeftBottom, this);
	menu()->ShowAccept(message, GetString(svYes), GetString(svNo), uiRoot()->GetVPSize()/2, gui::Widget::waCenter, this);
}

void GarageFrame::OnShow(bool value)
{
	_lastCarIndex = -1;

	if (value)
	{
		lsl::Vector<Menu::NavElement> navElements;

		UpdateCarList(_carGrid);

		Cars::const_iterator iter = FindCar(car());
		if (iter != _cars.end())
			_carData = *iter;

		std::vector<gui::Widget*> colorItems;
		for (gui::Widget::Children::const_iterator iter = _colorGrid->GetChildren().begin();
			iter != _colorGrid->GetChildren().end(); ++iter)
			colorItems.push_back(*iter);

		for (size_t index = 0; index < colorItems.size(); ++index)
		{
			gui::Widget* previous = index > 0 ? colorItems[index - 1] : _menuItems[miExit];
			gui::Widget* next = index + 1 < colorItems.size() ? colorItems[index + 1] : _menuItems[miBuy];
			Menu::NavElement navElement = {
				colorItems[index],
				{_menuItems[miExit], _menuItems[miBuy], previous, next},
				{cVirtualKeyEnd, cVirtualKeyEnd}
			};
			navElements.push_back(navElement);
		}

		{
			Menu::NavElement navElement = {_menuItems[miExit], {_menuItems[miBuy], _menuItems[miBuy], _menuItems[miBuy], _menuItems[miBuy]}, {vkBack, cVirtualKeyEnd}};
			navElements.push_back(navElement);
		}
		{
			Menu::NavElement navElement = {_menuItems[miBuy], {colorItems.back(), _menuItems[miExit], _menuItems[miExit], _menuItems[miExit]}, {cVirtualKeyEnd, cVirtualKeyEnd}};
			navElements.push_back(navElement);
		}

		menu()->SetNavElements(_menuItems[miExit], true, &navElements[0], navElements.size());
	}
	else
	{
		_cars.clear();
		_carGrid->DeleteAllChildren();
		menu()->UnregNavElements(_menuItems[miExit]);
	}
}

void GarageFrame::OnAdjustLayout(const D3DXVECTOR2& vpSize)
{
	if (_rideHeightLabel)
	{
		const float s = std::min(vpSize.x / 1280.0f, vpSize.y / 720.0f);
		const float x = vpSize.x * 0.22f;
		const float y = vpSize.y * 0.27f;
		_rideHeightLabel->SetPos(D3DXVECTOR2(x, y));
		_rideHeightLabel->SetSize(D3DXVECTOR2(345.0f * s, 24.0f * s));
		for (int i = 0; i < 3; ++i)
		{
			_rideHeightButtons[i]->SetPos(D3DXVECTOR2(x + (i - 1) * 77.0f * s, y + 29.0f * s));
			_rideHeightButtons[i]->SetSize(D3DXVECTOR2(74.0f * s, 28.0f * s));
		}
	}
	const float scale = std::min(vpSize.x / cVehicleShopCardWidth,
		vpSize.y / cVehicleShopCardHeight);
	if (scale <= 0.0f)
		return;
	const float left = (vpSize.x - cVehicleShopCardWidth * scale) * 0.5f;
	const float top = (vpSize.y - cVehicleShopCardHeight * scale) * 0.5f;
	_hudLayoutScale = scale; _topLayoutScale = scale * cShopTopCompactScale;
	_hudFrame->SetSize(D3DXVECTOR2(cVehicleShopCardWidth * scale, cVehicleShopCardHeight * scale));
	_hudFrame->SetPos(vpSize * 0.5f);
	_topPanel->SetSize(D3DXVECTOR2(cVehicleShopHeaderWidth * _hudLayoutScale, cVehicleShopHeaderHeight * _topLayoutScale));
	_topPanel->SetPos(vpSize.x * 0.5f, top - 4.0f * _topLayoutScale - 4.0f * scale);
	const float arrowCenters[] = {257.0f, 1412.0f};
	for (unsigned i = 0; i < 2; ++i)
	{
		_shopCarArrows[i]->SetPos(D3DXVECTOR2((arrowCenters[i] - cVehicleShopHeaderWidth * 0.5f) * scale, 106.0f * _topLayoutScale));
		_shopCarArrows[i]->SetSize(D3DXVECTOR2(20.0f * scale, 43.0f * _topLayoutScale));
		_shopCarArrows[i]->SetSelSize(D3DXVECTOR2(20.0f * scale, 43.0f * _topLayoutScale));
	}

	_colorSelectorLayoutScale = 0.212f * scale;
	_leftPanel->SetSize(D3DXVECTOR2(cVehicleColorSelectorWidth * _colorSelectorLayoutScale,
		cVehicleColorSelectorHeight * _colorSelectorLayoutScale));
	_leftPanel->SetPos(D3DXVECTOR2(left + 68.5f * scale, top + 415.0f * scale));
	_headerBg->SetPos(D3DXVECTOR2(0.0f, _topPanel->GetSize().y - 5));

	_menuItems[miExit]->SetPos(VehicleShopCardCenter(scale, cVehicleShopBackHitRect));
	_menuItems[miExit]->SetSize(VehicleShopCardSize(scale, cVehicleShopBackHitRect));
	_menuItems[miBuy]->SetPos(D3DXVECTOR2((1469.0f - cVehicleShopCardWidth * 0.5f) * scale, (844.0f - cVehicleShopCardHeight * 0.5f) * scale));
	_menuItems[miBuy]->SetSize(VehicleShopCardSize(scale, cVehicleShopBuyHitRect));
	_menuItems[miBuy]->SetSelSize(D3DXVECTOR2(344.0f * scale, 76.0f * scale));

	LayoutColorSelectorVisuals();
	UpdateColorCarouselControls();

	const VehicleShopCardRect& title = cVehicleShopTitleRect;
	_labels[mlHeader]->SetPos(D3DXVECTOR2(
		(title.x + title.width * 0.5f - cVehicleShopCardWidth * 0.5f) * scale,
		(title.y + title.height * 0.5f - cVehicleShopCardHeight * 0.5f) * scale));
	_labels[mlHeader]->SetSize(D3DXVECTOR2(title.width, title.height) * scale);
	_labels[mlHeader]->SetFont(menu()->GetFont(scale < 0.90f
		? "ShopPerformanceHeaderCompact" : "ShopPerformanceHeader"));

	const D3DXVECTOR2 nameCenter = VehicleShopCardCenter(scale, cVehicleShopNameRect);
	_labels[mlCarName]->SetPos(nameCenter);
	_labels[mlCarName]->SetSize(VehicleShopCardSize(scale, cVehicleShopNameRect));
	_labels[mlCarInfo]->SetPos(D3DXVECTOR2((cVehicleShopDescriptionSafeArea.x + cVehicleShopDescriptionSafeArea.width * 0.5f - cVehicleShopCardWidth * 0.5f) * scale, (cVehicleShopDescriptionSafeArea.y + cVehicleShopDescriptionSafeArea.height * 0.5f - cVehicleShopCardHeight * 0.5f) * scale));
	_labels[mlCarInfo]->SetSize(D3DXVECTOR2(cVehicleShopDescriptionSafeArea.width, cVehicleShopDescriptionSafeArea.height) * scale);
	FitVehicleShopDescription(menu(), _labels[mlCarInfo]);
	_labels[mlPrice]->SetPos(VehicleShopCardCenter(scale, cVehicleShopHudPriceLabelRect));
	_labels[mlPrice]->SetSize(VehicleShopCardSize(scale, cVehicleShopHudPriceLabelRect));
	_priceUnavailable->SetPos(VehicleShopCardCenter(scale, cVehicleShopHudPriceValueRect));
	_priceUnavailable->SetSize(VehicleShopCardSize(scale, cVehicleShopHudPriceValueRect));
	_priceText->SetPos(VehicleShopCardCenter(scale, cVehicleShopHudPriceValueRect));
	_priceText->SetSize(VehicleShopCardSize(scale, cVehicleShopHudPriceValueRect));
	_priceIcon->SetPos(VehicleShopCardCenter(scale, cVehicleShopHudPriceIconRect));
	_priceIcon->SetSize(VehicleShopCardSize(scale, cVehicleShopHudPriceIconRect));

	const float performanceScale = scale * cShopSideCompactScale;
	if (performanceScale <= 0.0f)
		_performanceCard->SetVisible(false);
	else
	{
		_performanceCard->SetVisible(true);
		const float performanceWidth = cVehiclePerformanceCardWidth * performanceScale;
		const float performanceHeight = cVehiclePerformanceCardHeight * performanceScale;
		const float performanceCenterX = std::round(left + 1485.0f * scale);
		const float performanceCenterY = std::round(top + 437.0f * scale);
		_performanceCard->SetSize(D3DXVECTOR2(performanceWidth, performanceHeight));
		_performanceCard->SetPos(D3DXVECTOR2(performanceCenterX, performanceCenterY));

		for (int i = 0; i < cVehiclePerformanceIconEnd; ++i)
		{
			_performanceIcons[i]->SetPos(VehiclePerformanceCardCenter(performanceScale, cVehiclePerformanceIconRects[i]));
			_performanceIcons[i]->SetSize(D3DXVECTOR2(
				cVehiclePerformanceIconRects[i].width * performanceScale,
				cVehiclePerformanceIconRects[i].height * performanceScale));
		}

		for (int i = 0; i < cVehiclePerformanceIconEnd; ++i)
		{
			_performanceStaticLabels[i]->SetPos(VehiclePerformanceCardCenter(
				performanceScale, cVehiclePerformanceStaticLabelRects[i]));
			_performanceStaticLabels[i]->SetSize(D3DXVECTOR2(
				cVehiclePerformanceStaticLabelRects[i].width * performanceScale,
				cVehiclePerformanceStaticLabelRects[i].height * performanceScale));
			const bool compact = performanceScale < 0.90f;
			_performanceStaticLabels[i]->SetFont(menu()->GetFont(i == vpiHeader
				? (compact ? "ShopPerformanceHeaderCompact" : "ShopPerformanceHeader")
				: (compact ? "ShopPerformanceBodyCompact" : "ShopPerformanceBody")));
		}

		for (int i = 0; i < cVehiclePerformanceBarEnd; ++i)
		{
			const VehiclePerformanceRect& track = cVehiclePerformanceBarRects[i];
			const float pitch = track.width / cPerformanceSegments;
			for (int cell = 0; cell < cPerformanceSegments; ++cell)
			{
				const float side = 19.0f;
				const VehiclePerformanceRect rect = {
					track.x + (cell + 0.5f) * pitch - side * 0.5f, track.y + (track.height - side) * 0.5f, side, side};
				gui::ProgressBar* segment = _performanceBars[i][cell];
				segment->SetPos(VehiclePerformanceCardCenter(performanceScale, rect));
				segment->SetSize(D3DXVECTOR2(rect.width * performanceScale, rect.height * performanceScale));
			}
			_performanceLabels[i]->SetPos(VehiclePerformanceCardCenter(
				performanceScale, cVehiclePerformanceValueRects[i]));
			_performanceLabels[i]->SetSize(D3DXVECTOR2(
				cVehiclePerformanceValueRects[i].width * performanceScale,
				cVehiclePerformanceValueRects[i].height * performanceScale));
			_performanceLabels[i]->SetFont(menu()->GetFont(
				performanceScale < 0.90f
					? "ShopPerformanceValueCompact"
					: "ShopPerformanceValue"));
		}
	}

	UpdateShopPriceText();
	UpdateShopBalance();
	UpdatePerformanceStats();

	AdjustCarList();
}

void GarageFrame::UpdateShopBalance()
{
	_balanceValue->SetText(FormatShopPrice(player()->GetMoney()));

	// The renderer initializes new fonts lazily. Measure them before the first draw,
	// otherwise a zero-width amount makes the icon overlap until the next car change.
	graph::Engine& engine = menu()->GetGame()->GetWorld()->GetGraph()->GetEngine();
	_shopMoneyLayoutPending = !engine.IsReset();
	const auto readyFont = [this, &engine](const char* name) {
		graph::TextFont* font = menu()->GetFont(name);
		font->Init(engine);
		return font;
	};

	// Safe interior of the balance window in vehicle_shop_bordeaux_final_top_hud.png.
	// The artwork lives on _hudFrame, not on the separately compressed _topPanel.
	const float scale = _hudLayoutScale;
	const float innerLeft = 1452.0f;
	const float innerRight = 1632.0f;
	const float center = (innerLeft + innerRight) * 0.5f;
	const float safeWidth = (innerRight - innerLeft) * scale;
	const float titleHeight = 26.0f * scale;
	const float amountHeight = 36.0f * scale;
	const auto spritePos = [scale](float x, float y) {
		return D3DXVECTOR2((x - cVehicleShopCardWidth * 0.5f) * scale,
			(y - cVehicleShopCardHeight * 0.5f) * scale);
	};

	_balanceTitle->SetSize(D3DXVECTOR2(safeWidth, titleHeight));
	_balanceTitle->SetPos(spritePos(center, 66.0f));
	const char* titleFonts[] = {"ShopBalanceTitle", "ShopPerformanceBody", "ShopPerformanceBodyCompact", "ShopBalanceMicro"};
	for (const char* font : titleFonts)
	{
		_balanceTitle->SetFont(readyFont(font));
		const D3DXVECTOR2 size = _balanceTitle->GetTextAABB().GetSize();
		if (size.x <= safeWidth - 4.0f * scale && size.y <= titleHeight)
			break;
	}

	_balanceDivider->SetPos(spritePos(center, 84.0f));
	_balanceDivider->SetSize(D3DXVECTOR2(156.0f * scale, std::max(1.0f, 2.0f * scale)));

	// Measure both strings at the actual render size, keeping their type identical.
	const float gap = 7.0f * scale;
	const float glyphPad = std::max(7.0f, 9.0f * scale);
	const float width = safeWidth - 12.0f * scale;
	const float preferredIcon = 38.0f * scale;
	const float minIcon = 24.0f * scale;
	const D3DXVECTOR2 priceSize = VehicleShopCardSize(scale, cVehicleShopHudPriceValueRect);
	const char* amountFonts[] = {"ShopPrice", "ShopBalanceAmountCompact",
		"ShopBalanceAmountSmall", "ShopPerformanceBody", "ShopPerformanceBodyCompact", "ShopBalanceMicro", "ShopBalanceMicroWideAmount"};
	float textWidth = 0.0f;
	for (const char* font : amountFonts)
	{
		_balanceValue->SetFont(readyFont(font));
		_priceText->SetFont(_balanceValue->GetFont());
		const D3DXVECTOR2 amount = _balanceValue->GetTextAABB().GetSize();
		const D3DXVECTOR2 price = _priceText->GetTextAABB().GetSize();
		textWidth = amount.x;
		if (amount.x + glyphPad + minIcon + gap <= width && amount.y <= amountHeight &&
			(_carData.locked || (price.x + glyphPad <= priceSize.x && price.y <= priceSize.y)))
			break;
	}

	const float iconWidth = std::min(preferredIcon, std::max(0.0f, width - textWidth - glyphPad - gap));
	const bool showIcon = iconWidth >= minIcon;
	const float usedIcon = showIcon ? iconWidth : 0.0f;
	const float usedGap = showIcon ? gap : 0.0f;
	const float fittedText = std::min(textWidth + glyphPad, width - usedIcon - usedGap);
	const float groupWidth = usedIcon + usedGap + fittedText;
	const float groupLeft = center - groupWidth * 0.5f / scale;
	_balanceIcon->SetVisible(showIcon);
	_balanceIcon->SetPos(spritePos(groupLeft + usedIcon * 0.5f / scale, 104.0f));
	_balanceIcon->SetSize(D3DXVECTOR2(usedIcon, usedIcon * (45.0f / 52.0f)));
	_balanceValue->SetPos(spritePos(groupLeft + (usedIcon + usedGap + fittedText * 0.5f) / scale, 104.0f));
	_balanceValue->SetSize(D3DXVECTOR2(fittedText, amountHeight));

	// Center the complete price block on the footer art rather than centering each label separately.
	const float priceCenterX = 384.0f;
	const float priceCenterY = 841.0f;
	_labels[mlPrice]->GetFont()->Init(engine);
	const float captionHeight = std::max(22.0f * scale, _labels[mlPrice]->GetTextAABB().GetSize().y);
	const float priceAmountHeight = std::max(30.0f * scale, _priceText->GetTextAABB().GetSize().y + 3.0f);
	const float rowGap = 2.0f * scale;
	const float groupHeight = captionHeight + rowGap + priceAmountHeight;
	const float captionY = priceCenterY - (groupHeight - captionHeight) * 0.5f / scale;
	const float priceY = priceCenterY + (groupHeight - priceAmountHeight) * 0.5f / scale;
	if (_carData.locked)
	{
		_labels[mlPrice]->SetPos(spritePos(priceCenterX, captionY));
		_labels[mlPrice]->SetSize(D3DXVECTOR2(220.0f * scale, captionHeight));
		_priceUnavailable->SetPos(spritePos(priceCenterX, priceY));
		_priceUnavailable->SetSize(D3DXVECTOR2(220.0f * scale, priceAmountHeight));
	}
	else
	{
		const float captionWidth = _labels[mlPrice]->GetTextAABB().GetSize().x + 4.0f;
		const float footerIcon = 36.0f * scale;
		const float footGap = 6.0f * scale;
		const float priceTextWidth = _priceText->GetTextAABB().GetSize().x + glyphPad;
		const float priceLeft = priceCenterX - (footerIcon + footGap + priceTextWidth) * 0.5f / scale;
		_labels[mlPrice]->SetPos(spritePos(priceCenterX, captionY));
		_labels[mlPrice]->SetSize(D3DXVECTOR2(captionWidth, captionHeight));
		_priceIcon->SetPos(spritePos(priceLeft + footerIcon * 0.5f / scale, priceY));
		_priceIcon->SetSize(D3DXVECTOR2(footerIcon, footerIcon * (45.0f / 52.0f)));
		_priceText->SetPos(spritePos(priceLeft + (footerIcon + footGap + priceTextWidth * 0.5f) / scale, priceY));
		_priceText->SetSize(D3DXVECTOR2(priceTextWidth, priceAmountHeight));
		_priceStrike->SetPos(_priceText->GetPos());
		_priceStrike->SetSize(D3DXVECTOR2(priceTextWidth - glyphPad, std::max(1.0f, 3.0f * scale)));
	}
}

CampaignCarOwnership::Offer GarageFrame::SelectedOffer()
{
	if (!car() || !car()->GetRecord() || _carData.locked)
		return CampaignCarOwnership::Offer::Unavailable;
	return menu()->IsCampaign() ? player()->GetCampaignCarOffer(*car()->GetRecord())
		: CampaignCarOwnership::Offer::ForSale;
}

void GarageFrame::UpdateShopPriceText()
{
	const auto offer = SelectedOffer();
	_priceStrike->SetVisible(offer == CampaignCarOwnership::Offer::Owned);
	menu()->SetButtonEnabled(_menuItems[miBuy], offer == CampaignCarOwnership::Offer::ForSale);
	if (!car())
		return;

	if (_carData.locked)
	{
		_priceUnavailable->SetVisible(true);
		_priceText->SetVisible(false);
		_priceIcon->SetVisible(false);
	}
	else
	{
		_priceUnavailable->SetVisible(false);
		_priceText->SetText(FormatShopPrice(garage().GetCarCost(car())));
		_priceText->SetVisible(true);
		_priceIcon->SetVisible(true);
	}
}

void GarageFrame::UpdatePerformanceStats()
{
	const auto apply = [this](int row, float fraction, float value, float maximum)
	{
		const bool valid = std::isfinite(fraction) && std::isfinite(value) &&
			std::isfinite(maximum) && maximum > 0.0f;
		const float cells = valid ? lsl::ClampValue(fraction, 0.0f, 1.0f) * cPerformanceSegments : 0.0f;
		for (int cell = 0; cell < cPerformanceSegments; ++cell)
		{
			const float fill = lsl::ClampValue(cells - cell, 0.0f, 1.0f);
			gui::ProgressBar* segment = _performanceBars[row][cell];
			if (segment->GetProgress() != fill)
			{
				// A zero-width DX9 quad can still sample its leftmost texel.
				segment->GetFront().SetColor(D3DXCOLOR(fill > 0.0f ? 0xFFFFFFFF : 0x00FFFFFF));
				segment->SetProgress(fill);
			}
		}
		_performanceLabels[row]->SetText(valid ? lsl::StrFmt("%0.0f", value) : "-");
	};

	if (car() == NULL)
	{
		for (int i = 0; i < cVehiclePerformanceBarEnd; ++i)
			apply(i, 0.0f, 0.0f, 0.0f);
		return;
	}

	Garage& vehicleGarage = garage();
	// The original garage displays its speed score on a scale of 300, not km/h.
	const float speed = vehicleGarage.GetSpeedSkill(car(), player());
	const float speedMaximum = 300.0f;
	apply(vpbSpeed, speed, lsl::ClampValue(speed, 0.0f, 1.0f) * speedMaximum, speedMaximum);

	float armor = 0.0f, maxArmor = 0.0f;
	const float armorFraction = vehicleGarage.GetArmorSkill(car(), player(), armor, maxArmor);
	apply(vpbArmor, armorFraction, armor, maxArmor);

	float damage = 0.0f, maxDamage = 0.0f;
	// The showroom previews the selected car, not the player's live weapon slots.
	const float damageFraction = vehicleGarage.GetDamageSkill(car(), NULL, damage, maxDamage);
	apply(vpbDamage, damageFraction, damage, maxDamage);
}

void GarageFrame::OnInvalidate()
{
	if (car() == NULL)
	{
		_carData.car = garage().GetCars().front();
		_carData.locked = false;
		_raceMenu->carFrame()->SetCar(_carData.car, player()->GetColor(), _carData.locked);
	}

	LSL_ASSERT(car());

	_raceMenu->carFrame()->SetSlots(NULL, true);
	UpdateRideHeightControls();

	std::string carName = car()->GetRecord()->GetName();
	for (size_t i = 0; i < carName.size(); ++i)
	{
		if (carName[i] >= 'a' && carName[i] <= 'z')
			carName[i] = static_cast<char>(carName[i] - 'a' + 'A');
	}
	const bool hideIdentity = _carData.locked && !_carData.revealIdentity;
	_labels[mlCarName]->SetText(hideIdentity ? GetString(_SC(svLockedCarName)) : carName);
	_labels[mlCarInfo]->SetText(GetString(!hideIdentity ? car()->GetDesc() : _SC(svLockedCarInfo)));
	UpdateShopPriceText();
	UpdateShopBalance();
	UpdatePerformanceStats();

	int carIndex = -1;
	int i = 0;
	Cars::const_iterator itemDataIter = _cars.begin();
	for (gui::Widget::Children::const_iterator iter = _carGrid->GetChildren().begin();
		iter != _carGrid->GetChildren().end(); ++iter, ++itemDataIter, ++i)
	{
		gui::PlaneFon* carPlane = static_cast<gui::PlaneFon*>(*iter);
		gui::Widget::Children::const_iterator child = carPlane->GetChildren().begin();
		++child;
		gui::PlaneFon* thumbnail = static_cast<gui::PlaneFon*>(*child);

		bool isSel = carPlane->GetData() == car();
		if (isSel)
			carIndex = i;
		const CarData& itemData = *itemDataIter;
		thumbnail->GetMaterial().SetColor(isSel
			? D3DXCOLOR(0xffffc02e)
			: D3DXCOLOR(0xffb8b8b8));
		gui::Widget::Children::const_iterator lockIconIter = child;
		++lockIconIter;
		gui::PlaneFon* lockIcon = static_cast<gui::PlaneFon*>(*lockIconIter);
		lockIcon->SetVisible(itemData.locked);
	}
	AdjustCarList();
	const bool canReturnToPilotSelection = _raceMenu->GetLastState() == RaceMenu::msGamers;
	const bool canReturn = canReturnToPilotSelection || player()->GetCar().record != NULL;
	menu()->SetButtonEnabled(_menuItems[miExit], canReturn);
	RefreshColorList();
	UpdateShopBalance();
}

void GarageFrame::UpdateRideHeightControls()
{
	if (!_rideHeightLabel)
		return;
	const bool available = car() && !_carData.locked &&
		rideHeightQA::IsTarget(car()->GetRecord()->GetName());
	const int cm = available ? rideHeightQA::Get(car()->GetRecord()->GetName()) : 0;
	_rideHeightLabel->SetVisible(available);
	_rideHeightLabel->SetText(lsl::StrFmt("ALTURA %+d cm   |   AMORT. +%d%%", cm, rideHeightQA::DampingPercent(cm)));
	for (int i = 0; i < 3; ++i)
	{
		_rideHeightButtons[i]->SetVisible(available);
		menu()->SetButtonEnabled(_rideHeightButtons[i], available && (i == 0 ? cm > -8 : (i == 1 ? cm < 6 : cm != rideHeightQA::DefaultCm(car()->GetRecord()->GetName()))));
	}
}

bool GarageFrame::OnClick(gui::Widget* sender, const gui::MouseClick& mClick)
{
	for (unsigned i = 0; i < 2; ++i)
		if (sender == _shopCarArrows[i])
		{
			if (sender->GetEnabled())
				SwitchCar(i == 0 ? -1 : 1);
			return true;
		}
	if (_rideHeightLabel && car() && !_carData.locked &&
		rideHeightQA::IsTarget(car()->GetRecord()->GetName()))
	{
		for (int i = 0; i < 3; ++i)
		{
			if (sender != _rideHeightButtons[i])
				continue;
			const auto& key = car()->GetRecord()->GetName();
			const int before = rideHeightQA::Get(key);
			const int after = rideHeightQA::Set(key, i == 2 ? rideHeightQA::DefaultCm(key) : before + (i == 0 ? -1 : 1));
			_raceMenu->carFrame()->AdjustRideHeightBody(after - before);
			UpdateRideHeightControls();
			return true;
		}
	}
	ColorSelectorVisual* colorVisual = FindColorSelectorVisual(sender);
	if (colorVisual)
	{
		if (!IsColorSelectorSlotHit(*colorVisual, mClick.coord))
			return true;
		SelectColor(colorVisual->tint->GetMaterial().GetColor());
		if (VehicleColorsMatch(color(), colorVisual->tint->GetMaterial().GetColor()))
			StartColorSelectionAnimation(*colorVisual);
		return true;
	}

	if (sender == _menuItems[miExit])
	{
		const RaceMenu::State returnState = _raceMenu->GetLastState() == RaceMenu::msGamers
			? RaceMenu::msGamers
			: RaceMenu::msMain;
		_raceMenu->SetState(returnState);
		return true;
	}

	if (sender == _menuItems[miBuy])
	{
		if (SelectedOffer() != CampaignCarOwnership::Offer::ForSale)
			return true;
		if (player()->GetCar().record != car()->GetRecord())
		{
			std::string message = GetString(svBuyCar);
			if (HasString(svBuyCar))
			{
				const int cost = garage().GetCarCost(car());
				const std::string price = menu()->GetLanguage() == "portuguese"
					? FormatShopPrice(cost) : menu()->FormatCurrency(cost);
				message = lsl::StrFmt(message.c_str(), price.c_str());
			}

			if (menu()->IsCampaign())
				ShowAccept(message, sender, sender->GetSize());
			else
			{
				const bool bought = menu()->BuyCar(car());
				const bool startCampaignDebut = bought
					&& menu()->GetRace()->RegisterCampaignDebutPurchase(player(), car());
				_raceMenu->SetState(startCampaignDebut ? RaceMenu::msAngar : RaceMenu::msMain);
			}
		}
		else
			_raceMenu->SetState(RaceMenu::msMain);
		return true;
	}

	gui::Widget* carItem = sender;
	if (carItem->GetParent() != _carGrid)
	{
		gui::Widget* parent = carItem->GetParent();
		if (parent && parent->GetParent() == _carGrid)
			carItem = parent;
	}

	if (carItem->GetParent() == _carGrid)
	{
		Garage::Car* selectedCar = static_cast<Garage::Car*>(carItem->GetData());
		Cars::const_iterator selected = FindCar(selectedCar);
		if (selected != _cars.end())
		{
			if (selected->locked)
				return true;
			SelectCar(*selected);
			return true;
		}
	}

	if (sender == _colorScrollUp || sender == _colorScrollDown)
	{
		if (sender == _colorScrollUp && _colorCarouselOffset > 0)
			--_colorCarouselOffset;
		else if (sender == _colorScrollDown)
		{
			const unsigned colorCount = static_cast<unsigned>(_colorGrid->GetChildren().size());
			const unsigned maxOffset = colorCount > cVehicleShopVisibleColorCount
				? colorCount - cVehicleShopVisibleColorCount
				: 0;
			if (_colorCarouselOffset < maxOffset)
				++_colorCarouselOffset;
		}
		RefreshColorList();
		return true;
	}

	if (sender == menu()->GetAcceptSender())
	{
		if (menu()->GetAcceptResultYes() && SelectedOffer() == CampaignCarOwnership::Offer::ForSale)
		{	
			const bool firstCampaignCar = menu()->IsCampaign() && player() && !player()->GetCar().record;
			if (menu()->BuyCar(car()))
			{
				const bool startCampaignDebut = firstCampaignCar
					&& menu()->GetRace()->RegisterCampaignDebutPurchase(player(), car());
				_raceMenu->SetState(startCampaignDebut ? RaceMenu::msAngar : RaceMenu::msMain);
			}
			else
				ShowMessage(svHintCantMoney, _menuItems[miBuy], _menuItems[miBuy]->GetSize());
		}
		return true;
	}

	return false;
}

bool GarageFrame::OnMouseEnter(gui::Widget* sender, const gui::MouseMove& mMove)
{
	ColorSelectorVisual* colorVisual = FindColorSelectorVisual(sender);
	if (colorVisual)
		colorVisual->hovered = IsColorSelectorSlotHit(*colorVisual, mMove.coord);
	else
		for (unsigned i = 0; i < 2; ++i)
			if (_colorArrowVisuals[i].button == sender)
				_colorArrowVisuals[i].hovered = true;
	UpdateColorSelectorVisuals();
	return false;
}

void GarageFrame::OnMouseLeave(gui::Widget* sender, bool wasReset)
{
	(void)wasReset;
	ColorSelectorVisual* colorVisual = FindColorSelectorVisual(sender);
	if (colorVisual)
	{
		colorVisual->hovered = false;
		colorVisual->pressed = false;
	}
	for (unsigned i = 0; i < 2; ++i)
	{
		ColorSelectorArrowVisual& visual = _colorArrowVisuals[i];
		if (visual.button != sender)
			continue;
		const bool wasPressed = visual.pressed;
		visual.hovered = false;
		visual.pressed = false;
		if (wasPressed && visual.button->GetEnabled())
			StartColorArrowAnimation(visual);
	}
	UpdateColorSelectorVisuals();
}

bool GarageFrame::OnMouseOver(gui::Widget* sender, const gui::MouseMove& mMove)
{
	ColorSelectorVisual* colorVisual = FindColorSelectorVisual(sender);
	if (colorVisual)
		colorVisual->hovered = IsColorSelectorSlotHit(*colorVisual, mMove.coord);
	else
		for (unsigned i = 0; i < 2; ++i)
			if (_colorArrowVisuals[i].button == sender)
				_colorArrowVisuals[i].hovered = true;
	UpdateColorSelectorVisuals();
	return false;
}

bool GarageFrame::OnMouseClick(gui::Widget* sender, const gui::MouseClick& mClick)
{
	ColorSelectorVisual* colorVisual = FindColorSelectorVisual(sender);
	if (colorVisual)
	{
		const bool validHit = IsColorSelectorSlotHit(*colorVisual, mClick.coord);
		if (mClick.key == gui::mkLeft && mClick.state == gui::ksDown)
			colorVisual->pressed = validHit;
		else if (mClick.key == gui::mkLeft && mClick.state == gui::ksUp)
			colorVisual->pressed = false;
		UpdateColorSelectorVisuals();
		return false;
	}

	for (unsigned i = 0; i < 2; ++i)
	{
		ColorSelectorArrowVisual& visual = _colorArrowVisuals[i];
		if (visual.button != sender)
			continue;
		if (mClick.key == gui::mkLeft && mClick.state == gui::ksDown)
			visual.pressed = visual.button->GetEnabled();
		else if (mClick.key == gui::mkLeft && mClick.state == gui::ksUp)
		{
			const bool wasPressed = visual.pressed;
			visual.pressed = false;
			if (wasPressed && visual.button->GetEnabled())
				StartColorArrowAnimation(visual);
		}
		UpdateColorSelectorVisuals();
		return false;
	}
	return false;
}

void GarageFrame::OnFocusChanged(gui::Widget* sender)
{
	UpdateColorSelectorVisuals();
	if (!sender->IsFocused())
		return;

	const gui::Widget::Children& colorItems = _colorGrid->GetChildren();
	unsigned row = 0;
	for (gui::Widget::Children::const_iterator iter = colorItems.begin();
		iter != colorItems.end(); ++iter, ++row)
	{
		if (*iter != sender)
			continue;

		if (row < _colorCarouselOffset)
			_colorCarouselOffset = row;
		else if (row >= _colorCarouselOffset + cVehicleShopVisibleColorCount)
			_colorCarouselOffset = row - cVehicleShopVisibleColorCount + 1;

		RefreshColorList();
		return;
	}
}

Garage::Car* GarageFrame::car()
{
	return _raceMenu->carFrame()->GetCar();
}

D3DXCOLOR GarageFrame::color()
{
	return _raceMenu->carFrame()->GetCarColor();
}

void GarageFrame::OnProcessNetEvent(unsigned id, NetEventData* data)
{
	if (id == cNetPlayerSetColor)
		RefreshColorList();
}




WorkshopFrame::WorkshopFrame(Menu* menu, RaceMenu* raceMenu, gui::Widget* parent): MenuFrame(menu, parent), _raceMenu(raceMenu), _goodScroll(0), _overGood(NULL), _overGood2(NULL), _infoId(-1), _numSelectedSlots(0)
{
	const D3DXCOLOR color2 = D3DXCOLOR(214.0f, 214.0f, 214.0f, 255.0f)/255.0f;
	const StringValue menuItemsStr[cMenuItemEnd] = {svBack};

	root()->SetEvent(this);

	StringValue strLabels[cLabelEnd] = {svWorkshop, svNull, svNull};
	std::string fontLabels[cLabelEnd] = {"Header", "Item", "VerySmall"};
	gui::Text::HorAlign horLabels[cLabelEnd] = {gui::Text::haCenter, gui::Text::haRight, gui::Text::haCenter};
	gui::Text::VertAlign vertLabels[cLabelEnd] = {gui::Text::vaCenter, gui::Text::vaCenter, gui::Text::vaTop};
	D3DXCOLOR colorLabels[cLabelEnd] = {color2, clrWhite, color2};

	_topPanel = menu->CreatePlane(root(), this, "GUI\\topPanel3.png", true, IdentityVec2, gui::Material::bmTransparency);
	_topPanel->SetAnchor(gui::Widget::waTop);
	_topPanel->SetAlign(gui::Widget::waTop);

	_bottomPanel = menu->CreatePlane(root(), this, "GUI\\bottomPanel3.png", true, IdentityVec2, gui::Material::bmTransparency);
	_bottomPanel->SetAnchor(gui::Widget::waBottom);
	_bottomPanel->SetAlign(gui::Widget::waBottom);

	_leftPanel = menu->CreatePlane(root(), this, "GUI\\leftPanel3.png", true, IdentityVec2, gui::Material::bmTransparency);
	_leftPanel->SetAlign(gui::Widget::waLeft);	

	_moneyBg = menu->CreatePlane(_bottomPanel, this, "GUI\\moneyBg.png", true, IdentityVec2, gui::Material::bmTransparency);
	_moneyBg->SetAlign(gui::Widget::waRightBottom);	

	_stateBg = menu->CreatePlane(_bottomPanel, this, "GUI\\statFrame2.png", true, IdentityVec2, gui::Material::bmTransparency);
	_stateBg->SetAlign(gui::Widget::waLeftTop);

	_speedBarBonus = menu->CreateBar(_stateBg, NULL, "GUI\\statBar2Plus.png", "");
	_armorBarBonus = menu->CreateBar(_stateBg, NULL, "GUI\\statBar2Plus.png", "");
	_damageBarBonus = menu->CreateBar(_stateBg, NULL, "GUI\\statBar2Plus.png", "");
	_speedBarBonus->SetAlign(gui::Widget::waLeftTop);
	_armorBarBonus->SetAlign(gui::Widget::waLeftTop);
	_damageBarBonus->SetAlign(gui::Widget::waLeftTop);
	_speedBarBonus->SetProgress(0.0f);
	_armorBarBonus->SetProgress(0.0f);
	_damageBarBonus->SetProgress(0.0f);

	_speedBar = menu->CreateBar(_speedBarBonus, NULL, "GUI\\statBar2.png", "");
	_armorBar = menu->CreateBar(_armorBarBonus, NULL, "GUI\\statBar2.png", "");
	_damageBar = menu->CreateBar(_damageBarBonus, NULL, "GUI\\statBar2.png", "");
	_speedBar->SetAlign(gui::Widget::waLeftTop);
	_armorBar->SetAlign(gui::Widget::waLeftTop);
	_damageBar->SetAlign(gui::Widget::waLeftTop);

	_speedBarBonus->SetSize(_speedBar->GetSize());
	_armorBarBonus->SetSize(_armorBar->GetSize());
	_damageBarBonus->SetSize(_damageBar->GetSize());

	_armorBarValue = menu->CreateLabel("", _armorBar, "Small", NullVec2, gui::Text::haRight, gui::Text::vaTop, color2);
	_armorBarValue->SetPos(D3DXVECTOR2(_armorBar->GetSize().x - 4.0f, 1.0f));

	_damageBarValue = menu->CreateLabel("", _damageBar, "Small", NullVec2, gui::Text::haRight, gui::Text::vaTop, color2);
	_damageBarValue->SetPos(D3DXVECTOR2(_damageBar->GetSize().x - 4.0f, 1.0f));

	_speedBarValue = menu->CreateLabel("", _speedBar, "Small", NullVec2, gui::Text::haRight, gui::Text::vaTop, color2);
	_speedBarValue->SetPos(D3DXVECTOR2(_speedBar->GetSize().x - 4.0f, 1.0f));

	_goodGrid = menu->CreateGrid(_leftPanel, this, gui::Grid::gsHorizontal, IdentityVec2, 3);
	_goodGrid->SetAlign(gui::Widget::waLeft);

	_downArrow = _raceMenu->CreateArrow(_leftPanel, this);
	_downArrow->SetRot(-D3DX_PI/2);
	D3DXVECTOR2 size = _downArrow->GetSize();
	_downArrow->SetSize(menu->StretchImage(*_downArrow->GetFon(), D3DXVECTOR2(30.0f, 30.0f), true, true, true, false));
	_downArrow->SetSelSize(menu->GetImageSize(*_downArrow->GetSel()) * _downArrow->GetSize().x / size.x);

	_upArrow = _raceMenu->CreateArrow(_leftPanel, this);
	_upArrow->SetRot(D3DX_PI/2);
	size = _upArrow->GetSize();
	_upArrow->SetSize(menu->StretchImage(*_upArrow->GetFon(), D3DXVECTOR2(30.0f, 30.0f), true, true, true, false));
	_upArrow->SetSelSize(menu->GetImageSize(*_upArrow->GetSel()) * _upArrow->GetSize().x / size.x);

	const std::string slotIcons[Player::cSlotTypeEnd] = {"", "", "", "", "GUI\\hyperSlot.png", "GUI\\mineSlot.png", "GUI\\wpnSlot.png", "GUI\\wpnSlot.png", "GUI\\wpnSlot.png", "GUI\\wpnSlot.png"};

	for (int i = 0; i < Player::cSlotTypeEnd; ++i)
	{
		SlotBox& slot = _slots[i];
		slot.upLevel = 0;
		slot.selected = false;

		slot.plane = menu->CreatePlane(root(), this, "GUI\\slot2.png", true, IdentityVec2, gui::Material::bmTransparency);

		if (slotIcons[i] != "")
			slot.slotIcon = menu->CreatePlane(slot.plane, NULL, slotIcons[i], true, IdentityVec2, gui::Material::bmTransparency);
		else
			slot.slotIcon = NULL;

		slot.viewport = menu->CreateViewPort3d(slot.plane, NULL, "", gui::ViewPort3d::msMouseOverAnim);
		float size = std::min(slot.plane->GetSize().x, slot.plane->GetSize().y);
		slot.viewport->SetSize(size, size);

		D3DXQUATERNION quat;
		D3DXQuaternionRotationAxis(&quat, &ZVector, D3DX_PI/2.0f);
		slot.viewport->SetRot3dSpeed(quat);

		slot.mesh3d = menu->CreateMesh3d(slot.viewport, NULL, NULL);
		slot.mesh3d->GetMaterial()->GetSampler().SetFiltering(graph::BaseSampler::sfAnisotropic);

		slot.level = _raceMenu->CreatePlusButton(slot.plane, this);
		slot.level->SetAlign(gui::Widget::waRightBottom);
		slot.level->SetPos(51.0f, 38.0f);

		slot.chargeBox = menu->CreatePlane(slot.plane, NULL, "GUI\\chargeBox.png", true);
		slot.chargeBox->SetAlign(gui::Widget::waLeftTop);
		slot.chargeBox->SetPos(68.0f, -12.0f);

		slot.chargeBar = menu->CreateBar(slot.chargeBox, NULL, "GUI\\chargeBar.png", "", gui::ProgressBar::psVertical);
		slot.chargeBar->SetAlign(gui::Widget::waLeftBottom);
		slot.chargeBar->SetPos(4.0f, slot.chargeBox->GetSize().y - 5.0f);

		slot.chargeButton = _raceMenu->CreatePlusButton(slot.chargeBox, this);
		slot.chargeButton->SetAlign(gui::Widget::waLeftBottom);
		slot.chargeButton->SetPos(0.0f, -5.0f);
	}

	for (int i = 0; i < cMenuItemEnd; ++i)
	{
		_menuItems[i] = _raceMenu->CreateMenuButton2(menuItemsStr[i], _bottomPanel, color2, this);
		_menuItems[i]->SetAlign(gui::Widget::waLeftTop);
	}

	gui::Widget* labelsParent[cLabelEnd] = {_topPanel, _moneyBg, _bottomPanel};
	for (int i = 0; i < cLabelEnd; ++i)
		_labels[i] = menu->CreateLabel(strLabels[i], labelsParent[i], fontLabels[i], NullVec2, horLabels[i], vertLabels[i], colorLabels[i]);
	_labels[mlHint]->SetWordWrap(true);

	_dragItem.viewport = menu->CreateViewPort3d(root(), NULL, "", gui::ViewPort3d::msStatic);
	_dragItem.mesh3d = menu->CreateMesh3d(_dragItem.viewport, NULL, NULL);
	_dragItem.mesh3d->GetMaterial()->GetSampler().SetFiltering(graph::BaseSampler::sfAnisotropic);
	_dragItem.slot = NULL;
}

WorkshopFrame::~WorkshopFrame()
{
	menu()->UnregNavElements(_menuItems[miExit]);

	HideInfo(cUndefInfo);
	SetOverGood(NULL);
	SetOverGood2(NULL);
	StopDrag(true, false);
	menu()->ReleaseWidget(_dragItem.viewport);

	for (int i = 0; i < Player::cSlotTypeEnd; ++i)
		menu()->ReleaseWidget(_slots[i].plane);

	for (int i = 0; i < cLabelEnd; ++i)
		menu()->ReleaseWidget(_labels[i]);

	menu()->ReleaseWidget(_leftPanel);
	menu()->ReleaseWidget(_bottomPanel);
	menu()->ReleaseWidget(_topPanel);
}

gui::ViewPort3d* WorkshopFrame::AddGood(Slot* slot, int index, int count)
{
	gui::ViewPort3d* viewPort = menu()->CreateMesh3dBox(_goodGrid, this, slot != NULL ? slot->GetItem().GetMesh() : NULL, slot != NULL ? slot->GetItem().GetTexture() : NULL, gui::ViewPort3d::msMouseOverAnim);
	viewPort->SetData(slot);

	if (slot)
	{
		gui::Mesh3d* mesh3d = static_cast<gui::Mesh3d*>(viewPort->GetBox()->GetChildren().front());
		mesh3d->GetOrCreateMaterial()->GetSampler().SetFiltering(graph::BaseSampler::sfAnisotropic);

		D3DXQUATERNION quat;
		D3DXQuaternionRotationAxis(&quat, &ZVector, D3DX_PI/2.0f);
		viewPort->SetRot3dSpeed(quat);
		D3DXQuaternionRotationAxis(&quat, &ZVector, 2.0f * D3DX_PI * index / count);
		viewPort->GetBox()->SetRot(quat * viewPort->GetBox()->GetRot());
	}

	gui::PlaneFon* box = menu()->CreatePlane(viewPort, NULL, "GUI\\slot2Frame.png", true, IdentityVec2, gui::Material::bmTransparency);
	float size = std::max(box->GetSize().x, box->GetSize().y);
	viewPort->SetSize(size, size);

	return viewPort;
}

void WorkshopFrame::UpdateGoods()
{
	const int cellsCount = 12;

	SetOverGood(NULL);
	SetOverGood2(NULL);
	_goodGrid->DeleteAllChildren();
	D3DXVECTOR2 size = IdentityVec2;

	struct Pred
	{
		bool operator()(Slot* slot1, Slot* slot2)
		{
			if (slot1->GetItem().GetCost() < slot2->GetItem().GetCost())
				return true;
			else
				return false;
		}
	};
	
	Workshop::Items items = workshop().GetItems();
	items.sort(Pred());

	int i = 0;
	for (Workshop::Items::const_iterator iter = items.begin(); iter != items.end(); ++iter)
	{
		Slot* slot = *iter;

		if (achievment().CheckMapObj(slot->GetRecord()) == false)
			continue;

		gui::ViewPort3d* viewPort = AddGood(slot, i, cellsCount);
		size = viewPort->GetSize();
		++i;
	}

	for (; i < 12; ++i)
	{
		gui::ViewPort3d* viewPort = AddGood(NULL, i, cellsCount);
		size = viewPort->GetSize();
	}

	_goodGrid->cellSize(size + D3DXVECTOR2(22.0f, 22.0f));
}

void WorkshopFrame::AdjustGood()
{
	_goodGrid->SetPos(D3DXVECTOR2(22.0f, 11.0f));

	int i = 0;
	for (gui::Widget::Children::const_iterator iter = _goodGrid->GetChildren().begin(); iter != _goodGrid->GetChildren().end(); ++iter)
	{
		gui::Widget* child = *iter;
		//is disposed
		if (child->disposed())
			continue;

		if (i >= _goodScroll * _goodGrid->maxCellsOnLine() && i < _goodScroll * _goodGrid->maxCellsOnLine() + 12)
			child->SetVisible(true);
		else
			child->SetVisible(false);
		++i;
	}

	_goodGrid->Reposition();

	_upArrow->SetVisible(_goodScroll > 0);
	_downArrow->SetVisible(_goodScroll < std::max((int)ceil(i / (float)_goodGrid->maxCellsOnLine()) - 4, 0));
}

void WorkshopFrame::ScrollGood(int step)
{
	_goodScroll += step;
	AdjustGood();
}

void WorkshopFrame::StartDrag(Slot* slot, Player::SlotType slotType, int chargeCount)
{
	LSL_ASSERT(_dragItem.slot == NULL && slot);

	if (Object::ReplaceRef(_dragItem.slot, slot))
	{
		_dragItem.slot = slot;
		_dragItem.mesh3d->SetMesh(slot->GetItem().GetMesh());
		_dragItem.mesh3d->GetMaterial()->GetSampler().SetTex(slot->GetItem().GetTexture());
		_dragItem.viewport->SetSize(_slots[0].viewport->GetSize());
	}

	_dragItem.slotType = slotType;
	_dragItem.chargeCount = chargeCount;

	UpdateDragPos(menu()->GetControl()->GetMouseVec());
	UpdateSelection();

	HideInfo(cUndefInfo);

	menu()->PlaySound("Sounds\\UI\\pickup_down.ogg");
}

bool WorkshopFrame::StopDrag(bool dropOut, bool intoGood)
{
	if (_dragItem.slot == NULL)
		return true;

	if (dropOut)
	{
		if (!intoGood && _dragItem.slotType != Player::cSlotTypeEnd && player()->GetSlot(_dragItem.slotType) == NULL)
		{
			InstalSlot(_dragItem.slotType, _dragItem.slot, _dragItem.chargeCount);			
		}
		else
		{
			if (menu()->IsCampaign() && _dragItem.slotType != Player::cSlotTypeEnd)
			{
				std::string message = GetString(svSellWeapon);
				if (HasString(svSellWeapon))
					message = lsl::StrFmt(message.c_str(), menu()->FormatCurrency(workshop().GetCostItem(_dragItem.slot, true, _dragItem.chargeCount)).c_str());

				ShowAccept(message, _dragItem.viewport, _dragItem.viewport->GetSize(), _dragItem.slot);
				return false;
			}
			else				
				SellSlot(_dragItem.slot, _dragItem.slotType != Player::cSlotTypeEnd, _dragItem.chargeCount);
		}
	}

	ResetDrag();
	return true;
}

void WorkshopFrame::ResetDrag()
{
	LSL_ASSERT(_dragItem.slot);

	lsl::SafeRelease(_dragItem.slot);
	_dragItem.slot = NULL;
	_dragItem.mesh3d->SetMesh(NULL);

	UpdateSelection();

	menu()->PlaySound("Sounds\\UI\\pickup_up.ogg");
}

bool WorkshopFrame::IsDragItem()
{
	return _dragItem.slot != NULL;
}

void WorkshopFrame::UpdateDragPos(const D3DXVECTOR2& pos)
{
	_dragItem.viewport->SetPos(pos);
}

void WorkshopFrame::SetSlotActive(Player::SlotType type, bool active, bool enabled)
{
	SlotBox& box = _slots[type];

	box.plane->SetVisible(active);

	if (!enabled)
	{
		box.mesh3d->SetActive(false);
		if (box.slotIcon)
			box.slotIcon->SetVisible(true);
		box.chargeBox->SetVisible(false);		
		box.chargeButton->SetVisible(false);
		box.level->SetVisible(false);
	}
}

void WorkshopFrame::UpdateSlot(Player::SlotType type, Slot* slot)
{
	LSL_ASSERT(car());

	SlotBox& box = _slots[type];	
	int wpnSlotIndex = type - Player::stWeapon1;

	if (!car()->GetSlot(type).active || 
		(menu()->IsSkirmish() && wpnSlotIndex >= 0 && wpnSlotIndex < Garage::cWeaponMaxLevel && wpnSlotIndex >= garage().GetWeaponMaxLevel()))
	{
		SetSlotActive(type, false, false);
		return;
	}

	if (slot != NULL)
	{
		SetSlotActive(type, true, true);

		box.mesh3d->SetActive(true);
		box.mesh3d->SetMesh(slot->GetItem().GetMesh());
		box.mesh3d->GetMaterial()->GetSampler().SetTex(slot->GetItem().GetTexture());

		if (box.slotIcon)
			box.slotIcon->SetVisible(box.selected);

		WeaponItem* wpn = slot->GetItem().IsWeaponItem();

		box.chargeBox->SetVisible(wpn != NULL);
		box.chargeButton->SetVisible(wpn != NULL);

		if (wpn)
		{
			bool maxCharge = wpn->GetCntCharge() >= wpn->GetMaxCharge();
			box.chargeButton->SetEnabled(!maxCharge);
			box.chargeButton->Select(maxCharge, true);
		}

		box.level->SetVisible(wpn == NULL);
		
		if (wpn)
		{	
			box.upLevel = wpn->GetCntCharge();
			box.chargeBar->SetProgress(box.upLevel / (float)wpn->GetMaxCharge());			
		}
		else
		{
			box.upLevel = garage().GetUpgradeCarLevel(car(), type, slot->GetRecord());
			int level = lsl::ClampValue(box.upLevel, 0, 2);
			const std::string imgs[3] = {"GUI\\upLevel1.png", "GUI\\upLevel2.png", "GUI\\upLevel3.png"};

			box.level->GetFon()->GetSampler().SetTex(GetTexture(imgs[level]));
			box.level->SetSize(menu()->GetImageSize(*box.level->GetFon()));

			box.level->GetSel()->GetSampler().SetTex(GetTexture(imgs[std::min(level + 1, 2)]));
			box.level->SetSelSize(menu()->GetImageSize(*box.level->GetSel()));

			box.level->SetEnabled(box.upLevel < Garage::cUpgMaxLevel && 
				(menu()->IsCampaign() || box.upLevel < garage().GetUpgradeMaxLevel()));
		}
	}
	else
	{
		SetSlotActive(type, true, false);
	}
}

void WorkshopFrame::UpdateSlots()
{
	for (int i = 0; i < Player::cSlotTypeEnd; ++i)
	{
		Player::SlotType type = (Player::SlotType)i;
		UpdateSlot(type, player()->GetSlotInst(type));
	}
}

bool WorkshopFrame::UpgradeSlot(gui::Widget* sender, Player::SlotType type, int level)
{
	Slot* slot = player()->GetSlotInst(type);
	bool isOk = false;
	D3DXVECTOR2 slotSize = sender->GetSize();

	WeaponItem* weapon = slot ? slot->GetItem().IsWeaponItem() : 0;
	if (weapon)
	{
		if (weapon->GetCntCharge() < weapon->GetMaxCharge())
		{
			isOk = workshop().BuyChargeFor(_raceMenu->GetPlayer(), weapon);
			UpdateSlot(type, slot);
			UpdateMoney();
		}
		else
			isOk = true;

		slotSize *= 4;
	}
	else
	{
		Record* slotRec = garage().GetUpgradeCar(car(), type, level);
		Slot* newSlot = workshop().BuyUpgrade(player(), slotRec);
		if (newSlot)
		{
			garage().InstalSlot(player(), type, car(), newSlot);
			UpdateSlot(type, newSlot);
			UpdateStats();
			UpdateMoney();
			slot = newSlot;
			isOk = true;
		}
	}

	if (!isOk)
	{
		ShowMessage(svHintCantMoney, sender, slotSize);
		return false;
	}

	UpdateSlotInfo(sender, _slots[type], slot, type);

	return true;
}

void WorkshopFrame::SelectSlots(Slot* slot, bool select)
{
	_numSelectedSlots = 0;
	float minDamage = -1.0f;
	Player::SlotType slotType = Player::cSlotTypeEnd;
	
	for (int i = 0; i < Player::cSlotTypeEnd; ++i)
	{
		Player::SlotType type = (Player::SlotType)i;
		bool checkSlot = slot != NULL ? car()->GetSlot(type).FindItem(slot) != NULL : false;
		bool selectSlot = select && checkSlot && !car()->GetSlot(type).lock;
		Slot* plrSlot = player()->GetSlotInst(type);

		if (selectSlot)
			++_numSelectedSlots;

		switch (type)
		{
		case Player::stWeapon1:
		case Player::stWeapon2:
		case Player::stWeapon3:
		case Player::stWeapon4:
			_slots[i].selected = selectSlot;
			_slots[i].slotIcon->GetMaterial().GetSampler().SetTex(GetTexture(selectSlot ? "GUI\\wpnSlotSel.png" : "GUI\\wpnSlot.png"));
			_slots[i].slotIcon->SetSize(menu()->GetImageSize(_slots[i].slotIcon->GetMaterial()));
			_slots[i].slotIcon->SetVisible(selectSlot || plrSlot == NULL);
			break;
		}

		if (checkSlot)
		{			
			WeaponItem* wpn = plrSlot ? plrSlot->GetItem().IsWeaponItem() : NULL;

			if (wpn)
			{
				float dmg = wpn->GetDamage(true);
				if (minDamage > dmg || minDamage == -1.0f)
				{
					minDamage = dmg;
					slotType = type;
				}
			}
			else if (slotType == Player::cSlotTypeEnd || plrSlot == NULL)
			{
				slotType = type;

				if (plrSlot == NULL)
					minDamage = 0.0f;
			}
		}
	}

	UpdateBonusStats(slotType, slot);
}

void WorkshopFrame::UpdateSelection()
{
	if (_dragItem.slot)
		SelectSlots(_dragItem.slot, true);
	else if (_overGood2 && _overGood2->GetData())
		SelectSlots(static_cast<Slot*>(_overGood2->GetData()), true);
	else if (_overGood && _overGood->GetData())
		SelectSlots(static_cast<Slot*>(_overGood->GetData()), true);
	else
		SelectSlots(NULL, false);
}

void WorkshopFrame::SetOverGood(gui::Widget* value)
{
	if (Object::ReplaceRef(_overGood, value))
	{
		_overGood = value;

		if (_overGood && _overGood->GetData())
		{
			Slot* slot = static_cast<Slot*>(_overGood->GetData());
			ShowInfo(slot, value, _goodGrid->cellSize(), cGoodInfo);
		}
		else
		{
			HideInfo(cGoodInfo);
		}

		UpdateSelection();
	}
}

void WorkshopFrame::SetOverGood2(gui::Widget* value)
{
	if (Object::ReplaceRef(_overGood2, value))
	{		
		if (_overGood2)
			lsl::StaticCast<gui::ViewPort3d*>(_overGood2)->SetStyle(_overGood2->GetParent() == _goodGrid ? gui::ViewPort3d::msMouseOverAnim : gui::ViewPort3d::msStatic);

		_overGood2 = value;

		if (_overGood2)
			lsl::StaticCast<gui::ViewPort3d*>(_overGood2)->SetStyle(gui::ViewPort3d::msAnim);

		UpdateSelection();
	}
}

void WorkshopFrame::BuySlot(gui::Widget* sender, Slot* slot)
{
	if (workshop().BuyItem(player(), slot))
	{
		StartDrag(slot, Player::cSlotTypeEnd, -1);
		UpdateGoods();
		AdjustGood();
		UpdateMoney();
	}
	else
	{
		ShowMessage(svHintCantMoney, sender, _goodGrid->cellSize());
	}
}

void WorkshopFrame::SellSlot(Slot* slot, bool sellDiscount, int chargeCount)
{
	workshop().SellItem(player(), slot, sellDiscount, chargeCount);

	UpdateGoods();
	AdjustGood();
	UpdateMoney();
}

void WorkshopFrame::InstalSlot(Player::SlotType type, Slot* slot, int chargeCount)
{
	garage().InstalSlot(player(), type, car(), slot, chargeCount);
	UpdateSlot(type, player()->GetSlotInst(type));
	UpdateStats();
	_raceMenu->carFrame()->SetSlots(player(), false);

}

void WorkshopFrame::UpdateMoney()
{
	_labels[mlMoney]->SetText(menu()->FormatCurrency(player()->GetMoney()));
}

void WorkshopFrame::ShowInfo(Slot* slot, int cost, gui::Widget* sender, const D3DXVECTOR2& slotSize, int infoId)
{
	_infoId = infoId;

	std::string damage = "-";
	WeaponItem* wpn = slot->GetItem().IsWeaponItem();
	if (wpn)
		damage = lsl::StrFmt("%0.0f", wpn->GetDamage());

	D3DXVECTOR2 cellOffs = slotSize/4;
	cellOffs.y = -cellOffs.y;

	menu()->ShowWeaponDialog(GetString(slot->GetItem().GetName()), GetString(slot->GetItem().GetInfo()), menu()->FormatCurrency(cost), damage, sender->GetWorldPos() + cellOffs, gui::Widget::waLeftBottom, 0.0f);
}

void WorkshopFrame::ShowInfo(Slot* slot, gui::Widget* sender, const D3DXVECTOR2& slotSize, int infoId)
{
	ShowInfo(slot, slot->GetItem().GetCost(), sender, slotSize, infoId);
}

void WorkshopFrame::HideInfo(int infoId)
{
	if (infoId != cUndefInfo && _infoId != infoId)
		return;
	_infoId = -1;

	menu()->HideWeaponDialog();
}

bool WorkshopFrame::UpdateSlotInfo(gui::Widget* sender, const SlotBox& slotBox, Slot* slot, Player::SlotType type)
{
	bool isSender = slotBox.level == sender || slotBox.plane == sender || slotBox.chargeButton == sender;
	if (!isSender)
		return false;

	int index = (int)type;	
	int infoId = cSlotInfo + index * 10;

	if (slotBox.chargeButton->IsMouseEnter())
	{
		ShowInfo(slot, slot->GetItem<WeaponItem>().GetChargeCost() * slot->GetItem<WeaponItem>().GetChargeStep(), sender, sender->GetSize() * 4.0f, infoId);
	}
	else if (slotBox.level->IsMouseEnter())
	{
		Record* slotRec = garage().GetUpgradeCar(car(), type, slotBox.upLevel + 1);
		if (slotRec != NULL)
			slot = workshop().FindSlot(slotRec);

		ShowInfo(slot, sender, sender->GetSize(), infoId);

		if (!IsDragItem())
			UpdateBonusStats(type, slot);
	}
	else if (slotBox.plane->IsMouseEnter())
	{
		ShowInfo(slot, sender, sender->GetSize(), infoId);
	}
	else
	{
		HideInfo(infoId);
	}

	if (!IsDragItem() && sender == slotBox.level && !sender->IsMouseEnter())
		UpdateBonusStats(type, NULL);

	return true;
}

void WorkshopFrame::UpdateStats()
{
	_raceMenu->UpdateStats(car(), player(), _armorBar, _speedBar, _damageBar, _armorBarValue, _damageBarValue, _speedBarValue);
}

void WorkshopFrame::UpdateBonusStats(Player::SlotType type, Slot* slot)
{
	if (slot && type != Player::cSlotTypeEnd)
	{
		Slot* slotInst = player()->GetSlotInst(type);
		Slot* curClot = slotInst ? workshop().FindSlot(slotInst->GetRecord()) : NULL;
		int chargeCount = slotInst && slotInst->GetItem().IsWeaponItem() ? slotInst->GetItem().IsWeaponItem()->GetCntCharge() : -1;

		garage().InstalSlot(player(), type, car(), slot);
		_raceMenu->UpdateStats(car(), player(), _armorBarBonus, _speedBarBonus, _damageBarBonus, _armorBarValue, _damageBarValue, _speedBarValue);
		garage().InstalSlot(player(), type, car(), curClot, chargeCount);
	}
	else
	{
		_raceMenu->UpdateStats(NULL, NULL, _armorBarBonus, _speedBarBonus, _damageBarBonus, NULL, NULL, NULL);
		UpdateStats();
	}
}

void WorkshopFrame::ShowMessage(StringValue message, gui::Widget* sender, const D3DXVECTOR2& slotSize)
{
	HideInfo(cUndefInfo);

	D3DXVECTOR2 cellOffs = slotSize/4;
	cellOffs.y = -cellOffs.y;

	menu()->ShowMessage(GetString(svWarning), GetString(message), GetString(svOk), sender->GetWorldPos() + cellOffs, gui::Widget::waLeftBottom, 0.0f);
}

void WorkshopFrame::ShowAccept(const std::string& message, gui::Widget* sender, const D3DXVECTOR2& slotSize, Slot* slot)
{
	HideInfo(cUndefInfo);

	D3DXVECTOR2 cellOffs = slotSize/4;
	cellOffs.y = -cellOffs.y;
	SetOverGood2(sender);

	menu()->ShowAccept(message, GetString(svYes), GetString(svNo), sender->GetWorldPos() + cellOffs, gui::Widget::waLeftBottom, this, slot);
}

void WorkshopFrame::OnShow(bool value)
{
	_goodScroll = 0;

	if (value)
	{
		_raceMenu->carFrame()->SetCamStyle(CarFrame::csSlots, false);
	}
	else
	{
		menu()->UnregNavElements(_menuItems[miExit]);

		HideInfo(cUndefInfo);
		SetOverGood(NULL);
		SetOverGood2(NULL);
		menu()->CarSlotsChanged();
		StopDrag(true, false);

		UpdateSelection();
	}
}

void WorkshopFrame::OnAdjustLayout(const D3DXVECTOR2& vpSize)
{
	_leftPanel->SetPos(D3DXVECTOR2(30, (_topPanel->GetSize().y - 30.0f + vpSize.y - _bottomPanel->GetSize().y)/2));
	_moneyBg->SetPos(D3DXVECTOR2(vpSize.x/2 + 1, -_bottomPanel->GetSize().y + 5));
	//_stateBg->SetPos(D3DXVECTOR2(418.0f, -_bottomPanel->GetSize().y + 25.0f));	
	_stateBg->SetPos(D3DXVECTOR2(vpSize.x/2 - _stateBg->GetSize().x - 15.0f, -_bottomPanel->GetSize().y + 25.0f));

	_damageBarBonus->SetPos(D3DXVECTOR2(48.0f, 3.0f));
	_armorBarBonus->SetPos(D3DXVECTOR2(48.0f, 41.0f));
	_speedBarBonus->SetPos(D3DXVECTOR2(48.0f, 78.0f));

	_upArrow->SetPos(D3DXVECTOR2(_leftPanel->GetSize().x/2, -_leftPanel->GetSize().y/2 + 65.0f));
	_downArrow->SetPos(D3DXVECTOR2(_leftPanel->GetSize().x/2, _leftPanel->GetSize().y/2 - 42.0f));

	AdjustGood();

	for (int i = 0; i < cMenuItemEnd; ++i)
		_menuItems[i]->SetPos(D3DXVECTOR2(-vpSize.x/2, -_bottomPanel->GetSize().y + 40.0f + i * (_menuItems[i]->GetSize().y + 10.0f)));

	_labels[mlHeader]->SetPos(D3DXVECTOR2(20.0f, 40.0f));
	_labels[mlMoney]->SetPos(D3DXVECTOR2(-53.0f, -29.0f));

	_labels[mlHint]->SetPos(D3DXVECTOR2((_menuItems[miExit]->GetPos().x + _menuItems[miExit]->GetSize().x + _stateBg->GetPos().x)/2, -72.0f));
	_labels[mlHint]->SetSize(D3DXVECTOR2(800.0f, 105.0f));
	
	float scale = vpSize.y/720.0f;
	float centerX = vpSize.x * 0.63f;
	float centerY = vpSize.y * 0.451f;
	float leftOffset = std::max(centerX - 330.0f * scale, _leftPanel->GetPos().x + _leftPanel->GetSize().x + 80.0f);
	float rightOffset = std::min(centerX + 330.0f * scale, vpSize.x - 120.0f);
	float topOffset = std::max(centerY - 180.0f * scale, _topPanel->GetSize().y + 65.0f);
	float bottomOffset = std::min(centerY + 180.0f * scale, vpSize.y - _bottomPanel->GetSize().y - 65.0f);

	D3DXVECTOR2 slotSize = _slots[0].plane->GetSize();
	float slotSpace = 15.0f;

	D3DXVECTOR2 slotOffset[Player::cSlotTypeEnd] = {
		D3DXVECTOR2(leftOffset, centerY + slotSize.y/2 + slotSpace), 
		D3DXVECTOR2(leftOffset, centerY - slotSize.y/2 - slotSpace), 
		D3DXVECTOR2(centerX - slotSize.x/2 - 6.0f * slotSpace, bottomOffset), 
		D3DXVECTOR2(centerX + slotSize.x/2 + 6.0f * slotSpace, bottomOffset), 
		D3DXVECTOR2(rightOffset, centerY - slotSize.y/2 - slotSpace), 
		D3DXVECTOR2(rightOffset, centerY + slotSize.y/2 + slotSpace),
		D3DXVECTOR2(centerX - (slotSize.x + 4.5f * slotSpace) * 1.5f, topOffset),
		D3DXVECTOR2(centerX - (slotSize.x + 4.5f * slotSpace) * 0.5f, topOffset),
		D3DXVECTOR2(centerX + (slotSize.x + 4.5f * slotSpace) * 0.5f, topOffset),
		D3DXVECTOR2(centerX + (slotSize.x + 4.5f * slotSpace) * 1.5f, topOffset),
	};

	for (int i = 0; i < Player::cSlotTypeEnd; ++i)
		_slots[i].plane->SetPos(slotOffset[i]);
}

void WorkshopFrame::OnInvalidate()
{
	LSL_ASSERT(car());

	UpdateMoney();
	UpdateGoods();
	UpdateSlots();
	UpdateStats();

	_labels[mlHint]->SetText(GetString(car()->GetDesc()));

	lsl::Vector<Menu::NavElement> navElements;

	gui::Widget* slots[Player::cSlotTypeEnd];
	Player::SlotType lastWeapon = Player::stWeapon1;

	for (int i = 0; i < Player::cSlotTypeEnd; ++i)
	{
		Player::SlotType type = (Player::SlotType)i;

		gui::Button* level = _slots[type].level && _slots[type].level->GetVisible() ? _slots[type].level : NULL;
		gui::Button* chargeButton = _slots[type].chargeButton && _slots[type].chargeButton->GetVisible() ? _slots[type].chargeButton : NULL;
		slots[i] = level ? level : (chargeButton ? chargeButton : _slots[type].level);

		if (chargeButton && type > lastWeapon)
			lastWeapon = type;
	}

	{
		Menu::NavElement navElement = {slots[Player::stArmor], {slots[Player::stWheel], slots[Player::stMotor], slots[Player::stWheel], _menuItems[miExit]}, {cVirtualKeyEnd, cVirtualKeyEnd}};
		navElements.push_back(navElement);
	}
	{
		Menu::NavElement navElement = {slots[Player::stMotor], {slots[Player::stArmor], slots[Player::stMine], slots[Player::stMine], _menuItems[miExit]}, {cVirtualKeyEnd, cVirtualKeyEnd}};
		navElements.push_back(navElement);
	}
	{
		Menu::NavElement navElement = {slots[Player::stMine], {slots[Player::stMotor], slots[Player::stHyper], slots[Player::stHyper], slots[Player::stMotor]}, {cVirtualKeyEnd, cVirtualKeyEnd}};
		navElements.push_back(navElement);
	}
	{
		Menu::NavElement navElement = {slots[Player::stHyper], {slots[lastWeapon], slots[Player::stMine], slots[lastWeapon], slots[Player::stMine]}, {cVirtualKeyEnd, cVirtualKeyEnd}};
		navElements.push_back(navElement);
	}
	{
		Menu::NavElement navElement = {slots[Player::stWeapon4], {slots[Player::stWeapon3], slots[Player::stHyper], slots[Player::stWeapon3], slots[Player::stHyper]}, {cVirtualKeyEnd, cVirtualKeyEnd}};
		navElements.push_back(navElement);
	}
	{
		Menu::NavElement navElement = {slots[Player::stWeapon3], {slots[Player::stWeapon2], slots[Player::stWeapon4], slots[Player::stWeapon2], slots[Player::stWeapon4]}, {cVirtualKeyEnd, cVirtualKeyEnd}};
		navElements.push_back(navElement);
	}
	{
		Menu::NavElement navElement = {slots[Player::stWeapon2], {slots[Player::stWeapon1], slots[Player::stWeapon3], slots[Player::stWeapon1], slots[Player::stWeapon3]}, {cVirtualKeyEnd, cVirtualKeyEnd}};
		navElements.push_back(navElement);
	}
	{
		Menu::NavElement navElement = {slots[Player::stWeapon1], {slots[Player::stTruba], slots[Player::stWeapon2], slots[Player::stTruba], slots[Player::stTruba]}, {cVirtualKeyEnd, cVirtualKeyEnd}};
		navElements.push_back(navElement);
	}
	{
		Menu::NavElement navElement = {slots[Player::stTruba], {slots[Player::stWheel], slots[Player::stWeapon1], slots[Player::stWeapon1], slots[Player::stWheel]}, {cVirtualKeyEnd, cVirtualKeyEnd}};
		navElements.push_back(navElement);
	}
	{
		Menu::NavElement navElement = {slots[Player::stWheel], {slots[Player::stTruba], slots[Player::stArmor], slots[Player::stTruba], slots[Player::stArmor]}, {cVirtualKeyEnd, cVirtualKeyEnd}};
		navElements.push_back(navElement);
	}

	{
		Menu::NavElement navElement = {_menuItems[miExit], {slots[Player::stArmor], slots[Player::stArmor], slots[Player::stArmor], slots[Player::stArmor]}, {vkBack, cVirtualKeyEnd}};
		navElements.push_back(navElement);
	}

	gui::Widget* focus = NULL;

	for (unsigned i = 0; i < navElements.size(); ++i)
		if (navElements[i].widget->IsFocused())
		{
			focus = navElements[i].widget;
			break;
		}

	menu()->SetNavElements(_menuItems[miExit], true, &navElements[0], navElements.size());

	if (focus)
		focus->SetFocused(true, true);
}

bool WorkshopFrame::OnClick(gui::Widget* sender, const gui::MouseClick& mClick)
{
	if (sender == _menuItems[miExit] && !IsDragItem())
	{
		_raceMenu->SetState(RaceMenu::msMain);
		return true;
	}

	if (sender == _downArrow && !IsDragItem())
	{
		ScrollGood(1);
		return true;
	}

	if (sender == _upArrow && !IsDragItem())
	{
		ScrollGood(-1);
		return true;
	}

	if (sender == menu()->GetAcceptSender())
	{
		if (menu()->GetAcceptResultYes())
		{
			if (IsDragItem())
			{
				SellSlot(_dragItem.slot, _dragItem.slotType != Player::cSlotTypeEnd, _dragItem.chargeCount);
				ResetDrag();
			}
			else
			{
				Slot* slot = static_cast<Slot*>(menu()->GetAcceptData());			
				BuySlot(_overGood2, slot);
			}
		}

		SetOverGood2(NULL);
		return true;
	}

	if (sender->GetParent() == _goodGrid)
	{
		Slot* slot = static_cast<Slot*>(sender->GetData());

		if (IsDragItem())
		{
			StopDrag(true, true);
		}
		else if (slot)
		{	
			if (_numSelectedSlots == 0)
			{
				ShowMessage(svHintWeaponNotSupport, sender, _goodGrid->cellSize());
			}
			else if (menu()->IsCampaign())			
			{
				std::string message = GetString(svBuyWeapon);
				if (HasString(svBuyWeapon))
					message = lsl::StrFmt(message.c_str(), menu()->FormatCurrency(slot->GetItem().GetCost()).c_str());

				ShowAccept(message, sender, _goodGrid->cellSize(), slot);
			}
			else
				BuySlot(sender, slot);
		}
		return true;
	}

	for (int i = 0; i < Player::cSlotTypeEnd; ++i)
	{
		Player::SlotType type = (Player::SlotType)i;
		Slot* slot = player()->GetSlotInst(type);
		const Garage::PlaceSlot& place = car()->GetSlot(type);

		Slot* slotShop = slot ? workshop().FindSlot(slot->GetRecord()) : NULL;
		int chargeCount = -1;
		if (slot && slot->GetItem().IsWeaponItem())
			chargeCount = slot->GetItem().IsWeaponItem()->GetCntCharge();

		if (_slots[i].chargeButton == sender && !IsDragItem())
		{
			if (slot)
				UpgradeSlot(sender, type, _slots[i].upLevel + 1);
			return true;
		}

		if (_slots[i].plane == sender)
		{
			if (!place.lock && !(IsDragItem() && place.FindItem(_dragItem.slot) == NULL))
			{
				InstalSlot(type, IsDragItem() ? _dragItem.slot : NULL, _dragItem.chargeCount);
				if (IsDragItem())
					UpdateSlotInfo(sender, _slots[i], _dragItem.slot, type);
				StopDrag(false, false);

				if (slotShop)
					StartDrag(slotShop, type, chargeCount);
			}

			return true;
		}

		if (_slots[i].level == sender && slot && !IsDragItem())
		{		
			UpgradeSlot(sender, type, _slots[i].upLevel + 1);
			return true;
		}
	}

	StopDrag(true, sender == _leftPanel || sender == _goodGrid);

	return false;
}

bool WorkshopFrame::OnMouseDown(gui::Widget* sender, const gui::MouseClick& mClick)
{
	if (sender == root() && mClick.state == ksDown && IsDragItem())
	{
		StopDrag(true, _leftPanel->GetWorldAABB(false).ContainsPoint(mClick.worldCoord));
		return true;
	}

	return false;
}

bool WorkshopFrame::OnMouseMove(gui::Widget* sender, const gui::MouseMove& mMove)
{
	if (sender == root())
	{
		if (_dragItem.slot)
			UpdateDragPos(D3DXVECTOR2(static_cast<float>(mMove.worldCoord.x), static_cast<float>(mMove.worldCoord.y)));
	}

	return false;
}

bool WorkshopFrame::OnMouseEnter(gui::Widget* sender, const gui::MouseMove& mMove)
{
	if (sender->GetParent() == _goodGrid)
	{
		SetOverGood(sender);
		return false;
	}

	for (int i = 0; i < Player::cSlotTypeEnd; ++i)
	{
		Player::SlotType type = (Player::SlotType)i;
		Slot* slot = player()->GetSlot(type) ? workshop().FindSlot(player()->GetSlot(type)) : NULL;
		if (slot == NULL)
			continue;

		if (UpdateSlotInfo(sender, _slots[i], slot, type))
			return false;
	}

	return false;
}

void WorkshopFrame::OnMouseLeave(gui::Widget* sender, bool wasReset)
{
	if (sender == _goodGrid)
	{
		SetOverGood(NULL);
		return;
	}

	for (int i = 0; i < Player::cSlotTypeEnd; ++i)
	{
		Player::SlotType type = (Player::SlotType)i;
		Slot* slot = player()->GetSlotInst(type);
		if (slot == NULL)
			continue;

		if (UpdateSlotInfo(sender, _slots[i], slot, type))
			return;
	}
}

Garage::Car* WorkshopFrame::car()
{
	return _raceMenu->carFrame()->GetCar();
}

void WorkshopFrame::OnProcessEvent(unsigned id, EventData* data)
{
	if (id == cUpgradeMaxLevelChanged ||
		id == cWeaponMaxLevelChanged)
	{
		UpdateSlots();
	}
}




static PilotPlanetScene* LoadPilotPreviewScene(Menu* activeMenu, gui::ViewPort3d* viewport,
	const PilotProfile& pilot, bool vehicle, bool withPlatform)
{
	const std::string directory = vehicle ? PilotVehicleAssetRoot(pilot) : PilotPlanetAssetRoot(pilot);
	const std::string fileDirectory = vehicle ? PilotVehicleFileRoot(pilot) : PilotPlanetFileRoot(pilot);
	const std::string manifestPath = fileDirectory + pilot.id + ".planet";
	std::ifstream input(manifestPath.c_str());
	if (!input)
		throw lsl::Error("pilot planet manifest not found: " + manifestPath);

	std::string token;
	int version = 0;
	input >> token >> version;
	if (!input || token != "PILOTPLANET" || version != 1)
		throw lsl::Error("unsupported pilot planet manifest: " + manifestPath);

	std::string manifestPilot;
	input >> token >> manifestPilot;
	if (!input || token != "ID" || manifestPilot != pilot.id)
		throw lsl::Error("pilot id mismatch in planet manifest: " + manifestPath);

	D3DXVECTOR3 center;
	float fitScale = 1.0f;
	int sourceSpin = 0;
	input >> token >> center.x >> center.y >> center.z;
	if (!input || token != "CENTER")
		throw lsl::Error("invalid center in pilot planet manifest: " + manifestPath);
	input >> token >> fitScale;
	if (!input || token != "FIT" || fitScale <= 0.0f)
		throw lsl::Error("invalid scale in pilot planet manifest: " + manifestPath);
	input >> token >> sourceSpin;
	if (!input || token != "SOURCESPIN")
		throw lsl::Error("invalid spin mode in pilot planet manifest: " + manifestPath);
	(void)sourceSpin;
	// Keep reading the legacy flag, but never use imported spin/scale/translation
	// channels for the selection preview. The scene root owns its fixed 30s turn.

	struct NodeRecord
	{
		int parent;
		D3DXVECTOR3 pos;
		D3DXQUATERNION rot;
		D3DXVECTOR3 scale;
	};
	struct MaterialRecord
	{
		std::string baseImage;
		std::string emissiveImage;
		D3DXCOLOR color;
		D3DXCOLOR emissive;
		std::string alphaMode;
		float alphaCutoff;
		bool doubleSided;
		float emissiveStrength;
	};
	struct PrimitiveRecord
	{
		unsigned node;
		std::string kind;
		std::string filename;
		int material;
	};

	unsigned nodeCount = 0;
	input >> token >> nodeCount;
	if (!input || token != "NODECOUNT" || nodeCount == 0)
		throw lsl::Error("invalid nodes in pilot planet manifest: " + manifestPath);
	std::vector<NodeRecord> nodeRecords(nodeCount);
	for (unsigned i = 0; i < nodeCount; ++i)
	{
		unsigned index = 0;
		NodeRecord& node = nodeRecords[i];
		input >> token >> index >> node.parent
			>> node.pos.x >> node.pos.y >> node.pos.z
			>> node.rot.x >> node.rot.y >> node.rot.z >> node.rot.w
			>> node.scale.x >> node.scale.y >> node.scale.z;
		if (!input || token != "NODE" || index != i || node.parent >= static_cast<int>(nodeCount))
			throw lsl::Error("invalid node record in pilot planet manifest: " + manifestPath);
	}

	unsigned materialCount = 0;
	input >> token >> materialCount;
	if (!input || token != "MATERIALCOUNT")
		throw lsl::Error("invalid materials in pilot planet manifest: " + manifestPath);
	std::vector<MaterialRecord> materials(materialCount);
	for (unsigned i = 0; i < materialCount; ++i)
	{
		unsigned index = 0;
		MaterialRecord& material = materials[i];
		float metallic = 0.0f, roughness = 1.0f;
		int doubleSided = 0;
		input >> token >> index >> material.baseImage >> material.emissiveImage;
		std::string normalImage, metallicImage, occlusionImage;
		input >> normalImage >> metallicImage >> occlusionImage
			>> material.color.r >> material.color.g >> material.color.b >> material.color.a
			>> material.emissive.r >> material.emissive.g >> material.emissive.b
			>> material.alphaMode >> material.alphaCutoff >> doubleSided >> metallic >> roughness >> material.emissiveStrength;
		if (!input || token != "MATERIAL" || index != i)
			throw lsl::Error("invalid material record in pilot planet manifest: " + manifestPath);
		material.doubleSided = doubleSided != 0;
	}

	unsigned primitiveCount = 0;
	input >> token >> primitiveCount;
	if (!input || token != "PRIMITIVECOUNT")
		throw lsl::Error("invalid primitives in pilot planet manifest: " + manifestPath);
	std::vector<PrimitiveRecord> primitives(primitiveCount);
	for (unsigned i = 0; i < primitiveCount; ++i)
	{
		PrimitiveRecord& primitive = primitives[i];
		input >> token >> primitive.node >> primitive.kind >> primitive.filename >> primitive.material;
		if (!input || token != "PRIMITIVE" || primitive.node >= nodeCount ||
			primitive.material >= static_cast<int>(materialCount))
			throw lsl::Error("invalid primitive record in pilot planet manifest: " + manifestPath);
	}

	unsigned channelCount = 0;
	input >> token >> channelCount;
	if (!input || token != "CHANNELCOUNT")
		throw lsl::Error("invalid animation channels in pilot planet manifest: " + manifestPath);
	std::vector<PilotPlanetScene::Channel> channels(channelCount);
	for (unsigned i = 0; i < channelCount; ++i)
	{
		PilotPlanetScene::Channel& channel = channels[i];
		std::string property, interpolation, mode;
		unsigned width = 0, keyCount = 0;
		input >> token >> channel.node >> property >> interpolation >> mode
			>> channel.start >> channel.end >> channel.period >> width >> keyCount;
		if (!input || token != "CHANNEL" || channel.node >= nodeCount || width < 3 || width > 4)
			throw lsl::Error("invalid animation channel in pilot planet manifest: " + manifestPath);
		if (property == "translation") channel.property = PilotPlanetScene::ppTranslation;
		else if (property == "rotation") channel.property = PilotPlanetScene::ppRotation;
		else if (property == "scale") channel.property = PilotPlanetScene::ppScale;
		else throw lsl::Error("unsupported pilot planet animation property: " + property);
		channel.loop = mode == "LOOP";
		channel.step = interpolation == "STEP";
		channel.keys.resize(keyCount);
		for (unsigned keyIndex = 0; keyIndex < keyCount; ++keyIndex)
		{
			PilotPlanetScene::Key& key = channel.keys[keyIndex];
			input >> token >> key.time >> key.value.x >> key.value.y >> key.value.z;
			key.value.w = 1.0f;
			if (width == 4)
				input >> key.value.w;
			if (!input || token != "KEY")
				throw lsl::Error("invalid animation key in pilot planet manifest: " + manifestPath);
		}
	}

	input >> token;
	if (!input || token != "END")
		throw lsl::Error("incomplete pilot planet manifest: " + manifestPath);

	ResourceManager* resources = activeMenu->GetGame()->GetWorld()->GetResManager();
	for (unsigned material = 0; material < materials.size(); ++material)
	{
		const MaterialRecord& record = materials[material];
		const std::string imageFiles[] = {record.baseImage, record.emissiveImage};
		for (unsigned image = 0; image < ARRAY_LENGTH(imageFiles); ++image)
		{
			if (imageFiles[image] != "-")
			{
				const std::string imageName = directory + imageFiles[image];
				if (!resources->GetImageLib().Find(imageName))
					resources->GetImageLib().LoadImage(imageName, 1, false, false, -1, true);
			}
		}
	}
	for (std::vector<PrimitiveRecord>::const_iterator primitive = primitives.begin(); primitive != primitives.end(); ++primitive)
		if (primitive->kind == "MESH" || primitive->kind == "EMISSIVE")
		{
			const std::string meshName = directory + primitive->filename;
			if (!resources->GetMeshLib().Find(meshName))
				resources->GetMeshLib().LoadMesh(meshName, false, false, false);
		}
	gui::Context& context = viewport->GetBox()->GetContext();
	PilotPlanetScene* scene = new PilotPlanetScene(vehicle);
	try
	{
		scene->sceneRoot = context.CreateDummy3d();
		viewport->GetBox()->InsertChild(scene->sceneRoot);
		if (vehicle)
		{
			// Tilt the preview group to simulate a slightly elevated camera.
			// Keeping this on the scene root leaves the vehicle's Y-axis spin intact.
			const D3DXVECTOR3 cameraPitchAxis(1.0f, 0.0f, 0.0f);
			D3DXQUATERNION cameraPitch;
			D3DXQuaternionRotationAxis(&cameraPitch, &cameraPitchAxis,
				cPilotVehiclePreviewCameraPitchRadians);
			scene->sceneRoot->SetRot(cameraPitch);
		}
		scene->spinRoot = context.CreateDummy3d();
		scene->sceneRoot->InsertChild(scene->spinRoot);
		scene->transformRoot = context.CreateDummy3d();
		scene->spinRoot->InsertChild(scene->transformRoot);
		D3DXQUATERNION coordinateRotation;
		if (vehicle)
			D3DXQuaternionIdentity(&coordinateRotation);
		else
		{
			D3DXQuaternionIdentity(&coordinateRotation);
			const D3DXVECTOR3 previewTiltAxis(1.0f, 0.0f, 0.0f);
			D3DXQuaternionRotationAxis(&coordinateRotation, &previewTiltAxis, cPilotPlanetPreviewTiltRadians);
		}
		const float previewScale = fitScale * (vehicle ? 1.2f : 1.0f);
		scene->transformRoot->SetScale(D3DXVECTOR3(previewScale, previewScale, previewScale));
		scene->transformRoot->SetRot(coordinateRotation);
		scene->transformRoot->SetPos(D3DXVECTOR3(
			-center.x * previewScale,
			-center.y * previewScale,
			-center.z * previewScale));

		scene->nodes.resize(nodeCount);
		for (unsigned i = 0; i < nodeCount; ++i)
		{
			const NodeRecord& record = nodeRecords[i];
			gui::Dummy3d* node = context.CreateDummy3d();
			node->SetPos(record.pos);
			node->SetRot(record.rot);
			node->SetScale(record.scale);
			scene->nodes[i] = node;
		}
		std::vector<unsigned> hierarchyOrder;
		if (pilot.id == "drax-mare" && nodeCount == 14)
		{
			// The source lists its blended atmosphere branch before the opaque
			// Earth surface. Draw the surface first so the GUI Z buffer cannot
			// hide it behind the transparent shell.
			const unsigned draxRenderOrder[] = {
				0, 1, 2, 3, 4, 5, 8, 6, 7, 9, 10, 11, 12, 13
			};
			hierarchyOrder.assign(draxRenderOrder, draxRenderOrder + ARRAY_LENGTH(draxRenderOrder));
		}
		else
		{
			for (unsigned i = 0; i < nodeCount; ++i)
				hierarchyOrder.push_back(i);
		}

		for (std::vector<unsigned>::const_iterator nodeIndex = hierarchyOrder.begin();
			nodeIndex != hierarchyOrder.end(); ++nodeIndex)
		{
			const int parent = nodeRecords[*nodeIndex].parent;
			if (parent >= 0)
				scene->nodes[parent]->InsertChild(scene->nodes[*nodeIndex]);
			else
				scene->transformRoot->InsertChild(scene->nodes[*nodeIndex]);
		}
		for (std::vector<PrimitiveRecord>::const_iterator primitive = primitives.begin(); primitive != primitives.end(); ++primitive)
		{
			const MaterialRecord* material = primitive->material >= 0 ? &materials[primitive->material] : NULL;
			const bool emissivePass = primitive->kind == "EMISSIVE";
			const D3DXCOLOR color = material
				? (emissivePass
					? D3DXCOLOR(material->emissive.r * material->emissiveStrength,
						material->emissive.g * material->emissiveStrength,
						material->emissive.b * material->emissiveStrength, 1.0f)
			: material->color)
			: clrWhite;
			const std::string imageFile = material
				? (emissivePass
					? (material->emissiveImage != "-" ? material->emissiveImage : material->baseImage)
					: material->baseImage)
				: "-";
			graph::Tex2DResource* texture = NULL;
			if (imageFile != "-")
				texture = activeMenu->GetTexture(directory + imageFile);

			if (primitive->kind == "POINTS")
			{
				const std::string pointPath = fileDirectory + primitive->filename;
				std::ifstream pointFile(pointPath.c_str(), std::ios::binary);
				char magic[4];
				unsigned pointVersion = 0, pointCount = 0;
				if (!pointFile.read(magic, sizeof(magic)) || std::string(magic, sizeof(magic)) != "PNTS" ||
					!pointFile.read(reinterpret_cast<char*>(&pointVersion), sizeof(pointVersion)) || pointVersion != 1 ||
					!pointFile.read(reinterpret_cast<char*>(&pointCount), sizeof(pointCount)))
					throw lsl::Error("invalid native point cloud: " + pointPath);
				const size_t pointRecordSize = sizeof(float) * 3 + sizeof(DWORD);
				if (pointCount > std::numeric_limits<size_t>::max() / pointRecordSize)
					throw lsl::Error("native point cloud is too large: " + pointPath);
				std::vector<char> pointData(static_cast<size_t>(pointCount) * pointRecordSize);
				if (pointCount > 0 &&
					!pointFile.read(&pointData[0], static_cast<std::streamsize>(pointData.size())))
					throw lsl::Error("truncated native point cloud: " + pointPath);
				gui::VBuf3d* points = context.CreateVBuf3d();
				graph::VBMesh* pointMesh = points->GetOrCreateMesh();
				pointMesh->primitiveType = D3DPT_POINTLIST;
				res::VertexData* vertexData = pointMesh->GetOrCreateData();
				res::VertexData::Format format;
				format.set(res::VertexData::vtPos3);
				format.set(res::VertexData::vtColor);
				vertexData->SetFormat(format);
				vertexData->SetVertexCount(pointCount);
				vertexData->Init();
				if (pointCount > 0)
					memcpy(vertexData->GetData(), &pointData[0], pointData.size());
				D3DXCOLOR pointColorFactor = material ? material->color : clrWhite;
				if (pilot.id == "neon-kira")
					pointColorFactor.a = cNeonKiraPlanetOpacity;
				const bool alphaOnlyColorFactor = pointColorFactor.r == 1.0f &&
					pointColorFactor.g == 1.0f && pointColorFactor.b == 1.0f;
				const bool applyColorFactor = !alphaOnlyColorFactor || pointColorFactor.a != 1.0f;
				if (applyColorFactor)
				{
					char* const vertexDataBytes = static_cast<char*>(vertexData->GetData());
					for (unsigned i = 0; i < pointCount; ++i)
					{
						char* const colorBytes = vertexDataBytes +
							static_cast<size_t>(i) * pointRecordSize + sizeof(float) * 3;
						DWORD diffuse = 0;
						memcpy(&diffuse, colorBytes, sizeof(diffuse));
						if (alphaOnlyColorFactor)
						{
							const float alpha = static_cast<float>((diffuse >> 24) & 0xff) *
								pointColorFactor.a;
							const BYTE adjustedAlpha = static_cast<BYTE>(
								std::min(255.0f, alpha) + 0.5f);
							diffuse = (diffuse & 0x00ffffff) |
								(static_cast<DWORD>(adjustedAlpha) << 24);
						}
						else
							diffuse = ApplyPointColorFactor(diffuse, pointColorFactor);
						memcpy(colorBytes, &diffuse, sizeof(diffuse));
					}
				}
				vertexData->Update();
				gui::Material* pointMaterial = points->GetOrCreateMaterial();
				pointMaterial->SetColor(clrWhite);
				pointMaterial->SetVertexColorEnabled(true);
				if (material && material->alphaMode == "BLEND")
					pointMaterial->SetBlending(gui::Material::bmTransparency);
				scene->nodes[primitive->node]->InsertChild(points);
				continue;
			}

			const std::string meshName = directory + primitive->filename;
			gui::Mesh3d* mesh = context.CreateMesh3d();
			mesh->SetMesh(activeMenu->GetMesh(meshName));
			gui::Material* meshMaterial = mesh->GetOrCreateMaterial();
			meshMaterial->SetColor(color);
			if (texture)
			{
				meshMaterial->GetSampler().SetTex(texture);
				meshMaterial->GetSampler().SetFiltering(graph::BaseSampler::sfAnisotropic);
			}
			if (emissivePass)
				meshMaterial->SetBlending(gui::Material::bmAdditive);
			else if (material && material->alphaMode == "BLEND")
				meshMaterial->SetBlending(gui::Material::bmTransparency);
			else if (material && material->alphaMode == "MASK")
				meshMaterial->SetAlphaTest(gui::Material::asLessOrEq);
			scene->nodes[primitive->node]->InsertChild(mesh);
			if (material && material->doubleSided)
			{
				gui::Mesh3d* backFace = context.CreateMesh3d();
				backFace->SetMesh(activeMenu->GetMesh(meshName));
				backFace->invertCullFace = true;
				gui::Material* backMaterial = backFace->GetOrCreateMaterial();
				backMaterial->SetColor(color);
				if (texture)
				{
					backMaterial->GetSampler().SetTex(texture);
					backMaterial->GetSampler().SetFiltering(graph::BaseSampler::sfAnisotropic);
				}
				if (emissivePass)
					backMaterial->SetBlending(gui::Material::bmAdditive);
				else if (material->alphaMode == "BLEND")
					backMaterial->SetBlending(gui::Material::bmTransparency);
				else if (material->alphaMode == "MASK")
					backMaterial->SetAlphaTest(gui::Material::asLessOrEq);
				scene->nodes[primitive->node]->InsertChild(backFace);
			}
		}
		if (vehicle && withPlatform)
		{
			ResourceManager* platformResources = activeMenu->GetGame()->GetWorld()->GetResManager();
			const char* const platformMeshes[] = {
				"primitive_2_0.r3d", "primitive_3_0.r3d"
			};
			for (unsigned i = 0; i < ARRAY_LENGTH(platformMeshes); ++i)
			{
				const std::string meshName = std::string(cPilotDisplayPlatformAssetRoot) +
					"textured_" + platformMeshes[i];
				if (!platformResources->GetMeshLib().Find(meshName))
					platformResources->GetMeshLib().LoadMesh(meshName, false, false, false);
			}
			const std::string platformTexturePath =
				std::string(cPilotDisplayPlatformAssetRoot) + "display-platform-deck.png";
			if (!platformResources->GetImageLib().Find(platformTexturePath))
				platformResources->GetImageLib().LoadImage(
					platformTexturePath, 1, false, false, -1, true);
			graph::Tex2DResource* platformTexture = activeMenu->GetTexture(platformTexturePath);

			// Keep the platform broad enough to span most of the preview panel,
			// matching the character-selection reference composition.
			const float platformScale = 2.0f * 0.0199997482f;
			gui::Dummy3d* platformRoot = context.CreateDummy3d();
			platformRoot->SetScale(D3DXVECTOR3(platformScale, platformScale, platformScale));
			platformRoot->SetPos(D3DXVECTOR3(
				0.00978660583f * platformScale,
				-0.20f,
				-0.0216368013f * platformScale));
			// The platform is the rotating display. The vehicle remains fixed
			// relative to it and follows the same rotation as a single assembly.
			scene->spinRoot->InsertChild(platformRoot);

			gui::Dummy3d* platformGroup = context.CreateDummy3d();
			const D3DXVECTOR3 sourceTiltAxis(1.0f, 0.0f, 0.0f);
			D3DXQUATERNION sourceTilt;
			D3DXQuaternionRotationAxis(&sourceTilt, &sourceTiltAxis, -0.000689259722f);
			platformGroup->SetRot(sourceTilt);
			platformRoot->InsertChild(platformGroup);
			for (unsigned i = 0; i < ARRAY_LENGTH(platformMeshes); ++i)
			{
				gui::Mesh3d* platformMesh = context.CreateMesh3d();
				platformMesh->SetMesh(activeMenu->GetMesh(
					std::string(cPilotDisplayPlatformAssetRoot) + "textured_" + platformMeshes[i]));
				gui::Material* platformMaterial = platformMesh->GetOrCreateMaterial();
				platformMaterial->SetColor(clrWhite);
				platformMaterial->GetSampler().SetTex(platformTexture);
				platformMaterial->GetSampler().SetFiltering(graph::Sampler2d::sfLinear);
				platformGroup->InsertChild(platformMesh);
			}

			// Align the vehicle's lowest transformed point with the platform top
			// instead of using a fixed lift that can leave different cars floating.
			const AABB vehicleBounds = scene->transformRoot->GetLocalAABB(true);
			const AABB platformBounds = platformRoot->GetLocalAABB(true);
			const D3DXVECTOR3 vehiclePosition = scene->transformRoot->GetPos();
			const float platformTop = platformRoot->GetPos().y +
				platformBounds.max.y * platformScale;
			const float vehicleBottom = vehiclePosition.y +
				vehicleBounds.min.y * previewScale;
			// The source vehicle meshes include small underbody details below
			// the tire contact patches. Seat the rendered tires on the deck
			// rather than leaving a visible gap at the mesh's absolute minimum.
			const float wheelSeatOffset = -0.055f;
			scene->transformRoot->SetPos(D3DXVECTOR3(
				vehiclePosition.x,
				vehiclePosition.y + platformTop - vehicleBottom + wheelSeatOffset,
				vehiclePosition.z));
		}
	}
	catch (...)
	{
		delete scene;
		throw;
	}
	return scene;
}

PilotPlanetScene* GamersFrame::CreatePilotPlanetScene(int pilotIndex, bool vehicle)
{
	const auto& pilots = GetPilotCatalog();
	if (pilotIndex < 0 || pilotIndex >= static_cast<int>(pilots.size()))
		return NULL;

	const auto& pilot = pilots[pilotIndex];
	if (vehicle)
		return PilotHasVehicleModel(pilot)
			? LoadPilotPreviewScene(menu(), _vehicleViewport, pilot, true, true) : NULL;

	graph::Tex2DResource* texture = GetHomePlanetTexture(menu(), pilot);
	if (!texture)
	{
		LSL_LOG("Missing home planet in pilot selection: " + pilot.originId);
		return NULL;
	}

	// Same mesh and texture as Viajar, in the existing selection viewport.
	gui::Context& context = _planetViewport->GetBox()->GetContext();
	gui::Mesh3d* display = context.CreateMesh3d();
	display->SetMesh(GetMesh(cHomePlanetMesh));
	display->GetMaterial()->GetSampler().SetTex(texture);
	display->GetMaterial()->GetSampler().SetFiltering(graph::BaseSampler::sfAnisotropic);

	const AABB bounds = display->GetLocalAABB(false);
	const D3DXVECTOR3 size = bounds.max - bounds.min;
	const float diameter = std::max(size.x, std::max(size.y, size.z));
	const float scale = diameter > 0.0f ? 1.0f / diameter : 1.0f;
	display->SetPos((bounds.min + bounds.max) * -0.5f);

	PilotPlanetScene* scene = new PilotPlanetScene(false);
	scene->sceneRoot = context.CreateDummy3d();
	scene->spinRoot = context.CreateDummy3d();
	scene->transformRoot = context.CreateDummy3d();
	scene->transformRoot->SetScale(D3DXVECTOR3(scale, scale, scale));
	D3DXQUATERNION rotation;
	D3DXQuaternionRotationAxis(&rotation, &XVector,
		D3DX_PI / 2.0f + cPilotPlanetPreviewTiltRadians);
	scene->transformRoot->SetRot(rotation);
	_planetViewport->GetBox()->InsertChild(scene->sceneRoot);
	scene->sceneRoot->InsertChild(scene->spinRoot);
	scene->spinRoot->InsertChild(scene->transformRoot);
	scene->transformRoot->InsertChild(display);
	return scene;
}

void GamersFrame::ActivatePilotPlanetScene(int pilotIndex)
{
	const std::vector<PilotProfile>& pilots = GetPilotCatalog();
	if (pilotIndex < 0 || pilotIndex >= static_cast<int>(pilots.size()))
		return;

	for (int i = 0; i < cPilotCount; ++i)
	{
		if (_planetScenes[i] && _planetScenes[i]->sceneRoot)
			_planetScenes[i]->sceneRoot->SetActive(i == pilotIndex);
		if (_vehicleScenes[i] && _vehicleScenes[i]->sceneRoot)
			_vehicleScenes[i]->sceneRoot->SetActive(i == pilotIndex);
	}

	if (_planetScenes[pilotIndex] == NULL)
		_planetScenes[pilotIndex] = CreatePilotPlanetScene(pilotIndex, false);
	_planetViewport->SetVisible(_planetScenes[pilotIndex] != NULL);

	const bool hasVehicle = PilotHasVehicleModel(pilots[pilotIndex]);
	_vehicleViewport->SetVisible(hasVehicle);
	if (hasVehicle && _vehicleScenes[pilotIndex] == NULL)
		_vehicleScenes[pilotIndex] = CreatePilotPlanetScene(pilotIndex, true);
}

GamersFrame::GamersFrame(Menu* menu, RaceMenu* raceMenu, gui::Widget* parent):
	MenuFrame(menu, parent), _raceMenu(raceMenu), _pilotIndex(-1),
	_pilotNameplateBaseline(NullVec2), _pilotNameplateLayoutScale(1.0f),
	_planetViewportCenter(NullVec2), _planetViewportLayoutScale(1.0f),
	_vehicleViewportCenter(NullVec2), _vehicleViewportLayoutScale(1.0f),
	_pilotSkillInfoBaseSize(NullVec2),
	_pilotSkillCardVisible(false),
	_selectHeroMouseOver(false), _selectHeroAnimation(pshaIdle), _selectHeroAnimationFrame(0),
	_selectHeroSequenceIndex(0), _selectHeroAnimationElapsedMs(0.0f),
	_pilotSkillGlowFrame(cPilotSkillGlowFrameCount), _pilotSkillGlowElapsedMs(0.0f),
	_pilotSkillInfoPulseElapsedMs(0.0f),
	_exitPending(false), _confirmPending(false), _confirmElapsed(0.0f), _confirmGamerId(-1),
	_backgroundFill(NULL), _background(NULL), _portraitFrame(NULL), _pilotSkillIcon(NULL), _pilotSkillGlow(NULL), _pilotSkillInfoIcon(NULL),
	_pilotSkillCardBackground(NULL), _pilotSkillVideoPlane(NULL),
	_pilotSkillCardTitle(NULL), _pilotSkillCardDescriptionLabel(NULL), _pilotSkillCardDescription(NULL),
	_pilotSkillVideoHost(NULL), _pilotSkillVideoTexture(NULL),
	_pilotSkillVideoTextureWidth(0), _pilotSkillVideoTextureHeight(0),
	_pilotSkillVideoFrameValid(false),
	_portraitBackground(NULL), _portrait(NULL),
	_planetViewport(NULL), _vehicleViewport(NULL), _pilotNameplate(NULL),
	_playerLabel(NULL), _selectHeroArtwork(NULL), _previousButton(NULL), _nextButton(NULL),
	_confirmButton(NULL), _backButton(NULL)
{
	ZeroMemory(_labels, sizeof(_labels));
	ZeroMemory(_pilotFocus, sizeof(_pilotFocus));
	ZeroMemory(_planetScenes, sizeof(_planetScenes));
	ZeroMemory(_vehicleScenes, sizeof(_vehicleScenes));
	ZeroMemory(_arrowGlow, sizeof(_arrowGlow));
	ZeroMemory(_arrowMouseOver, sizeof(_arrowMouseOver));
	ZeroMemory(_arrowAnimationElapsedMs, sizeof(_arrowAnimationElapsedMs));
	for (int i = 0; i < cArrowEnd; ++i)
	{
		_arrowAnimation[i] = paaIdle;
		_arrowAnimationFrame[i] = 0;
		_arrowSequenceIndex[i] = 0;
	}

	if (!menu->GetTexture(cPilotSelectionBackgroundFill, false))
		menu->GetGame()->GetWorld()->GetResManager()->GetImageLib().LoadImage(
			cPilotSelectionBackgroundFill, 1, false, false, -1, true);
	_backgroundFill = menu->CreatePlane(root(), NULL, cPilotSelectionBackgroundFill,
		false, IdentityVec2, gui::Material::bmOpaque);
	_planetViewport = menu->CreateViewPort3d(root(), NULL, "", gui::ViewPort3d::msStatic, false, false);
	_planetViewport->SetAlign(true);
	_planetViewport->GetBox()->SetScale(D3DXVECTOR3(2.0f, 2.0f, 2.0f));
	// The home planet sphere is normalized to one unit in selection.
	// This rotation-invariant cube keeps the preview fit and center fixed.
	_planetViewport->SetFitAABB(AABB(D3DXVECTOR3(-1.05f, -1.05f, -1.05f),
		D3DXVECTOR3(1.05f, 1.05f, 1.05f)));
	_vehicleViewport = menu->CreateViewPort3d(root(), NULL, "", gui::ViewPort3d::msStatic, false, false);
	_vehicleViewport->SetAlign(true);
	_vehicleViewport->GetBox()->SetScale(D3DXVECTOR3(3.5f, 3.5f, 3.5f));
	_vehicleViewport->SetFitAABB(AABB(D3DXVECTOR3(-1.05f, -1.05f, -1.05f),
		D3DXVECTOR3(1.05f, 1.05f, 1.05f)));
	_vehicleViewport->SetVisible(false);
	// This texture has a transparent aperture in the preview area and opaque
	// frame/card pixels. Drawing it after the 3D viewports masks their edges.
	_background = menu->CreatePlane(root(), NULL, cPilotSelectionBackground,
		false, IdentityVec2, gui::Material::bmTransparency);
	_arrowGlow[cPreviousArrow] = menu->CreatePlane(root(), NULL, menu->GetTexture(cPilotArrowLeftAtlas),
		false, IdentityVec2, gui::Material::bmTransparency);
	_arrowGlow[cNextArrow] = menu->CreatePlane(root(), NULL, menu->GetTexture(cPilotArrowRightAtlas),
		false, IdentityVec2, gui::Material::bmTransparency);
	_arrowGlow[cPreviousArrow]->GetMaterial().SetAlpha(0.0f);
	_arrowGlow[cNextArrow]->GetMaterial().SetAlpha(0.0f);
	_arrowGlow[cPreviousArrow]->GetMaterial().GetSampler().SetFiltering(graph::Sampler2d::sfLinear);
	_arrowGlow[cNextArrow]->GetMaterial().GetSampler().SetFiltering(graph::Sampler2d::sfLinear);
	_portraitBackground = menu->CreatePlane(root(), NULL, "", false, IdentityVec2, gui::Material::bmTransparency);
	_portrait = menu->CreatePlane(root(), NULL, "", false, IdentityVec2, gui::Material::bmTransparency);
	_portraitFrame = menu->CreatePlane(root(), NULL, cPilotPortraitFrame,
		false, IdentityVec2, gui::Material::bmTransparency);
	_pilotNameplate = menu->CreatePlane(root(), NULL, cPilotNameplates,
		false, IdentityVec2, gui::Material::bmTransparency);
	_playerLabel = menu->CreatePlane(root(), NULL, cPlayerLabel,
		false, IdentityVec2, gui::Material::bmTransparency);
	_selectHeroArtwork = menu->CreatePlane(root(), NULL, cPilotSelectHero,
		false, IdentityVec2, gui::Material::bmTransparency);
	_portraitBackground->GetMaterial().GetSampler().SetFiltering(graph::Sampler2d::sfLinear);
	_portrait->GetMaterial().GetSampler().SetFiltering(graph::Sampler2d::sfLinear);
	_portraitFrame->GetMaterial().GetSampler().SetFiltering(graph::Sampler2d::sfLinear);
	_pilotNameplate->GetMaterial().GetSampler().SetFiltering(graph::Sampler2d::sfLinear);
	_selectHeroArtwork->GetMaterial().GetSampler().SetFiltering(graph::Sampler2d::sfLinear);

	_labels[mlPlayer] = menu->CreateLabel("", root(), "Header", NullVec2,
		gui::Text::haCenter, gui::Text::vaCenter, clrWhite);
	_playerLabel->GetMaterial().GetSampler().SetFiltering(graph::Sampler2d::sfLinear);
	_labels[mlBonus1Value] = menu->CreateLabel("", root(), "Header", NullVec2,
		gui::Text::haCenter, gui::Text::vaCenter, D3DXCOLOR(0xffffff32));
	_labels[mlBonus1Name] = menu->CreateLabel("", root(), "Item", NullVec2,
		gui::Text::haCenter, gui::Text::vaBottom, clrWhite);
	_labels[mlBonus2Value] = menu->CreateLabel("", root(), "Header", NullVec2,
		gui::Text::haCenter, gui::Text::vaCenter, D3DXCOLOR(0xffffff32));
	_labels[mlBonus2Name] = menu->CreateLabel("", root(), "Item", NullVec2,
		gui::Text::haCenter, gui::Text::vaBottom, clrWhite);
	_labels[mlBonus3Value] = menu->CreateLabel("", root(), "Header", NullVec2,
		gui::Text::haCenter, gui::Text::vaCenter, D3DXCOLOR(0xffffff32));
	_labels[mlBonus3Name] = menu->CreateLabel("", root(), "Item", NullVec2,
		gui::Text::haCenter, gui::Text::vaBottom, clrWhite);
	_previousButton = menu->CreateDummy(root(), this);
	_nextButton = menu->CreateDummy(root(), this);
	_confirmButton = menu->CreateDummy(root(), this);
	_backButton = menu->CreateDummy(root(), this);
	for (int i = 0; i < cPilotCount; ++i)
	{
		_pilotFocus[i] = menu->CreateDummy(root(), this);
		_pilotFocus[i]->SetPos(D3DXVECTOR2(-1000.0f, -1000.0f));
		_pilotFocus[i]->SetSize(D3DXVECTOR2(1.0f, 1.0f));
	}
	_backButton->SetPos(D3DXVECTOR2(-1000.0f, -1000.0f));
	_backButton->SetSize(D3DXVECTOR2(1.0f, 1.0f));
	// Create last so the badge draws above the portrait and frame.
	_pilotSkillIcon = menu->CreatePlane(root(), this, "", false, IdentityVec2, gui::Material::bmTransparency);
	_pilotSkillIcon->GetMaterial().SetBlending(gui::Material::bmOpaque);
	_pilotSkillIcon->GetMaterial().GetSampler().SetFiltering(graph::Sampler2d::sfLinear);
	_pilotSkillGlow = menu->CreatePlane(root(), NULL, cPilotSkillGlowAtlas,
		false, IdentityVec2, gui::Material::bmAdditive);
	_pilotSkillGlow->GetMaterial().SetAlpha(0.75f);
	_pilotSkillGlow->GetMaterial().GetSampler().SetFiltering(graph::Sampler2d::sfLinear);
	SetPilotSkillGlowFrame(0);
	_pilotSkillInfoIcon = menu->CreatePlane(root(), this, cPilotSkillInfoIcon,
		false, IdentityVec2, gui::Material::bmOpaque);
	_pilotSkillInfoIcon->GetMaterial().GetSampler().SetFiltering(graph::Sampler2d::sfLinear);
	_pilotSkillCardBackground = menu->CreatePlane(root(), NULL, cPilotSkillModalFrame,
		false, IdentityVec2, gui::Material::bmTransparency);
	_pilotSkillCardBackground->GetMaterial().GetSampler().SetFiltering(graph::Sampler2d::sfLinear);
	// The video is a textured GUI plane drawn by the engine, not a GDI child
	// window, so it is composited in the same Direct3D frame as the modal.
	_pilotSkillVideoPlane = menu->CreatePlane(root(), NULL, "", false, IdentityVec2,
		gui::Material::bmOpaque);
	_pilotSkillVideoPlane->GetMaterial().GetSampler().SetFiltering(graph::Sampler2d::sfLinear);
	_pilotSkillVideoPlane->SetFlag(gui::Widget::wfCathMouseMessages, false);
	_pilotSkillVideoPlane->SetVisible(false);
	_pilotSkillCardTitle = menu->CreateLabel("", root(), "Header", NullVec2,
		gui::Text::haCenter, gui::Text::vaCenter, D3DXCOLOR(1.0f, 0.82f, 0.58f, 1.0f));
	_pilotSkillCardDescriptionLabel = menu->CreateLabel(
		lsl::ConvertStrWToA(lsl::stringW(L"DESCRIÇÃO")), root(), "Header", NullVec2,
		gui::Text::haLeft, gui::Text::vaCenter, D3DXCOLOR(1.0f, 0.82f, 0.58f, 1.0f));
	_pilotSkillCardDescription = menu->CreateLabel("", root(), "Item", NullVec2,
		gui::Text::haLeft, gui::Text::vaTop, clrWhite);
	_pilotSkillCardDescription->SetWordWrap(true);
	_pilotSkillCardVisible = true;
	SetPilotSkillCardVisible(false);
}

GamersFrame::~GamersFrame()
{
	menu()->UnregUser(this);
	menu()->UnregNavElements(_pilotFocus[0]);
	delete _pilotSkillVideoHost;
	_pilotSkillVideoHost = NULL;
	if (_pilotSkillVideoPlane)
		_pilotSkillVideoPlane->GetMaterial().GetSampler().SetTex(NULL);
	// The texture is owned by this frame: the sampler only holds a weak
	// reference, so the resource has to be deleted here.
	delete _pilotSkillVideoTexture;
	_pilotSkillVideoTexture = NULL;
	for (int i = 0; i < cPilotCount; ++i)
	{
		delete _planetScenes[i];
		_planetScenes[i] = NULL;
		delete _vehicleScenes[i];
		_vehicleScenes[i] = NULL;
	}

	menu()->ReleaseWidget(_background);
	menu()->ReleaseWidget(_backgroundFill);
	menu()->ReleaseWidget(_portraitFrame);
	menu()->ReleaseWidget(_pilotSkillIcon);
	menu()->ReleaseWidget(_pilotSkillGlow);
	menu()->ReleaseWidget(_pilotSkillInfoIcon);
	menu()->ReleaseWidget(_pilotSkillCardBackground);
	menu()->ReleaseWidget(_pilotSkillVideoPlane);
	menu()->ReleaseWidget(_pilotSkillCardTitle);
	menu()->ReleaseWidget(_pilotSkillCardDescriptionLabel);
	menu()->ReleaseWidget(_pilotSkillCardDescription);
	menu()->ReleaseWidget(_portraitBackground);
	menu()->ReleaseWidget(_portrait);
	menu()->ReleaseWidget(_planetViewport);
	menu()->ReleaseWidget(_vehicleViewport);
	menu()->ReleaseWidget(_pilotNameplate);
	menu()->ReleaseWidget(_playerLabel);
	menu()->ReleaseWidget(_selectHeroArtwork);
	for (int i = 0; i < cArrowEnd; ++i)
		menu()->ReleaseWidget(_arrowGlow[i]);
	menu()->ReleaseWidget(_previousButton);
	menu()->ReleaseWidget(_nextButton);
	menu()->ReleaseWidget(_confirmButton);
	menu()->ReleaseWidget(_backButton);
	for (int i = 0; i < cPilotCount; ++i)
		menu()->ReleaseWidget(_pilotFocus[i]);
	for (int i = 0; i < cLabelEnd; ++i)
		menu()->ReleaseWidget(_labels[i]);
}

void GamersFrame::SelectPilot(int value)
{
	const std::vector<PilotProfile>& pilots = GetPilotCatalog();
	if (value < 0 || value >= static_cast<int>(pilots.size()))
		return;
	const int gamerId = pilots[value].gamerId;
	if (!tournament().GetGamer(gamerId))
		return;
	if (menu()->IsNetGame() && !net()->player()->CheckGamerId(gamerId))
		return;
	if (_pilotIndex != value)
	{
		_pilotIndex = value;
		Invalidate();
	}
	_pilotFocus[value]->SetFocused(true);
}

int GamersFrame::GetNextPilotIndex(int sIndex)
{
	const std::vector<PilotProfile>& pilots = GetPilotCatalog();
	const int count = static_cast<int>(pilots.size());
	if (count == 0)
		return -1;
	for (int step = 1; step <= count; ++step)
	{
		const int index = (sIndex + step + count) % count;
		const int gamerId = pilots[index].gamerId;
		if (tournament().GetGamer(gamerId) &&
			(!menu()->IsNetGame() || net()->player()->CheckGamerId(gamerId)))
			return index;
	}
	return -1;
}

void GamersFrame::OnAdjustLayout(const D3DXVECTOR2& vpSize)
{
	const float scale = std::min(vpSize.x / 1672.0f, vpSize.y / 941.0f);
	const float offsetX = (vpSize.x - 1672.0f * scale) / 2.0f;
	const float offsetY = (vpSize.y - 941.0f * scale) / 2.0f;
	const float backgroundOverscanY = 16.0f * scale;
	const float backgroundScaleX = vpSize.x / 1672.0f;
	const float backgroundScaleY = (vpSize.y + backgroundOverscanY) / 941.0f;
	_background->SetPos(D3DXVECTOR2(vpSize.x / 2.0f, vpSize.y / 2.0f + backgroundOverscanY / 2.0f));
	_background->SetSize(D3DXVECTOR2(vpSize.x, vpSize.y + backgroundOverscanY));
	_backgroundFill->SetPos(vpSize / 2.0f);
	_backgroundFill->SetSize(vpSize);
	_planetViewportCenter = SelectionGuiPosition(scale, offsetX, offsetY, 872.0f, 182.0f);
	_planetViewportLayoutScale = scale;
	LayoutPilotPlanetViewport();
	// The vehicle preview sits on the center of the circular display platform,
	// separate from the planet preview above it.
	_vehicleViewportCenter = SelectionGuiPosition(scale, offsetX, offsetY, 590.0f, 356.0f);
	_vehicleViewportLayoutScale = scale;
	LayoutPilotVehicleViewport();
	// Keep both full source images at their original quad size; the foreground
	// frame sprite is the original background crop with only its aperture knocked out.
	_portraitBackground->SetPos(SelectionGuiPosition(scale, offsetX, offsetY, 218.0f, 614.0f));
	_portraitBackground->SetSize(D3DXVECTOR2(360.0f * scale, 286.0f * scale));
	_portrait->SetPos(_portraitBackground->GetPos());
	_portrait->SetSize(_portraitBackground->GetSize());
	// The ring is aligned with its source pixels and rendered above the portrait layers.
	_portraitFrame->SetPos(SelectionGuiPosition(scale, offsetX, offsetY, 218.0f, 614.0f));
	_portraitFrame->SetSize(D3DXVECTOR2(396.0f * scale, 328.0f * scale));
	// Keep the badge inset in the top-left of the planet card, clear of its frame.
	const D3DXVECTOR2 skillBadgePosition = SelectionGuiPosition(scale, offsetX, offsetY, 95.0f, 100.0f);
	_pilotSkillIcon->SetPos(skillBadgePosition);
	_pilotSkillIcon->SetSize(D3DXVECTOR2(72.0f * scale, 72.0f * scale));
	_pilotSkillGlow->SetPos(skillBadgePosition);
	_pilotSkillGlow->SetSize(D3DXVECTOR2(84.0f * scale, 84.0f * scale));
	_pilotSkillInfoBaseSize = D3DXVECTOR2(24.0f * scale, 24.0f * scale);
	_pilotSkillInfoIcon->SetPos(SelectionGuiPosition(scale, offsetX, offsetY, 126.0f, 131.0f));
	_pilotSkillInfoIcon->SetSize(_pilotSkillInfoBaseSize);
	const float modalScale = std::min(scale * 0.5f,
		std::min((vpSize.x - 24.0f) / 1312.0f, (vpSize.y - 24.0f) / 1199.0f));
	const float modalWidth = 1312.0f * modalScale;
	const float modalHeight = 1199.0f * modalScale;
	const float modalLeft = lsl::ClampValue(offsetX + 138.0f * scale, 12.0f,
		std::max(12.0f, vpSize.x - modalWidth - 12.0f));
	const float modalTop = lsl::ClampValue(offsetY + 80.0f * scale, 12.0f,
		std::max(12.0f, vpSize.y - modalHeight - 12.0f));
	const D3DXVECTOR2 modalPosition(modalLeft + modalWidth / 2.0f,
		modalTop + modalHeight / 2.0f);
	_pilotSkillCardBackground->SetPos(modalPosition);
	_pilotSkillCardBackground->SetSize(D3DXVECTOR2(modalWidth, modalHeight));
	_pilotSkillCardTitle->SetPos(D3DXVECTOR2(
		modalLeft + (115.0f + 1082.0f / 2.0f) * modalScale,
		modalTop + (205.0f + 112.0f / 2.0f) * modalScale));
	_pilotSkillCardTitle->SetSize(D3DXVECTOR2(1082.0f * modalScale,
		112.0f * modalScale));
	_pilotSkillCardDescriptionLabel->SetPos(D3DXVECTOR2(
		modalLeft + (720.0f + 495.0f / 2.0f) * modalScale,
		modalTop + (445.0f + 72.0f / 2.0f) * modalScale));
	_pilotSkillCardDescriptionLabel->SetSize(D3DXVECTOR2(495.0f * modalScale,
		72.0f * modalScale));
	_pilotSkillCardDescription->SetPos(D3DXVECTOR2(
		modalLeft + (720.0f + 495.0f / 2.0f) * modalScale,
		modalTop + (545.0f + 355.0f / 2.0f) * modalScale));
	_pilotSkillCardDescription->SetSize(D3DXVECTOR2(495.0f * modalScale,
		355.0f * modalScale));
	_pilotNameplateBaseline = SelectionGuiPosition(scale, offsetX, offsetY, 759.0f, 589.0f);
	_pilotNameplateLayoutScale = scale;
	LayoutPilotNameplate();
	_selectHeroArtwork->SetPos(D3DXVECTOR2(597.0f * backgroundScaleX, 851.0f * backgroundScaleY));
	_selectHeroArtwork->SetSize(D3DXVECTOR2(
		603.5f * backgroundScaleX, 201.45f * backgroundScaleY));

	_labels[mlPlayer]->SetPos(SelectionGuiPosition(scale, offsetX, offsetY, 759.0f, 485.0f));
	_labels[mlPlayer]->SetSize(D3DXVECTOR2(360.0f * scale, 52.0f * scale));
	_playerLabel->SetPos(D3DXVECTOR2(759.0f * backgroundScaleX, 485.0f * backgroundScaleY));
	_playerLabel->SetSize(D3DXVECTOR2(327.25f * backgroundScaleX, 89.25f * backgroundScaleY));
	// These are the centers of the three left-side value plates in the background art.
	_labels[mlBonus1Value]->SetPos(SelectionGuiPosition(scale, offsetX, offsetY, 520.0f, 620.0f));
	_labels[mlBonus1Value]->SetSize(D3DXVECTOR2(125.0f * scale, 42.0f * scale));
	_labels[mlBonus1Name]->SetPos(SelectionGuiPosition(scale, offsetX, offsetY, 833.0f, 617.0f));
	_labels[mlBonus1Name]->SetSize(D3DXVECTOR2(500.0f * scale, 42.0f * scale));
	_labels[mlBonus2Value]->SetPos(SelectionGuiPosition(scale, offsetX, offsetY, 520.0f, 675.0f));
	_labels[mlBonus2Value]->SetSize(D3DXVECTOR2(125.0f * scale, 42.0f * scale));
	_labels[mlBonus2Name]->SetPos(SelectionGuiPosition(scale, offsetX, offsetY, 833.0f, 668.0f));
	_labels[mlBonus2Name]->SetSize(D3DXVECTOR2(500.0f * scale, 42.0f * scale));
	_labels[mlBonus3Value]->SetPos(SelectionGuiPosition(scale, offsetX, offsetY, 520.0f, 729.0f));
	_labels[mlBonus3Value]->SetSize(D3DXVECTOR2(125.0f * scale, 42.0f * scale));
	_labels[mlBonus3Name]->SetPos(SelectionGuiPosition(scale, offsetX, offsetY, 833.0f, 719.0f));
	_labels[mlBonus3Name]->SetSize(D3DXVECTOR2(500.0f * scale, 42.0f * scale));

	_previousButton->SetPos(SelectionGuiPosition(scale, offsetX, offsetY, 130.0f, 848.0f));
	_previousButton->SetSize(D3DXVECTOR2(150.0f * scale, 100.0f * scale));
	_arrowGlow[cPreviousArrow]->SetPos(D3DXVECTOR2(132.0f * backgroundScaleX, 845.0f * backgroundScaleY));
	_arrowBaseSize[cPreviousArrow] = D3DXVECTOR2(224.0f * backgroundScaleX, 160.0f * backgroundScaleY);
	_arrowGlow[cPreviousArrow]->SetSize(_arrowBaseSize[cPreviousArrow]);
	_nextButton->SetPos(SelectionGuiPosition(scale, offsetX, offsetY, 1053.0f, 848.0f));
	_nextButton->SetSize(D3DXVECTOR2(155.0f * scale, 100.0f * scale));
	_arrowGlow[cNextArrow]->SetPos(D3DXVECTOR2(1054.0f * backgroundScaleX, 845.0f * backgroundScaleY));
	_arrowBaseSize[cNextArrow] = D3DXVECTOR2(224.0f * backgroundScaleX, 160.0f * backgroundScaleY);
	_arrowGlow[cNextArrow]->SetSize(_arrowBaseSize[cNextArrow]);
	_confirmButton->SetPos(SelectionGuiPosition(scale, offsetX, offsetY, 596.0f, 849.0f));
	_confirmButton->SetSize(D3DXVECTOR2(665.0f * scale, 92.0f * scale));
	_backButton->SetPos(D3DXVECTOR2(-1000.0f, -1000.0f));
	_backButton->SetSize(D3DXVECTOR2(1.0f, 1.0f));
	for (int i = 0; i < cPilotCount; ++i)
	{
		_pilotFocus[i]->SetPos(D3DXVECTOR2(-1000.0f, -1000.0f));
		_pilotFocus[i]->SetSize(D3DXVECTOR2(1.0f, 1.0f));
	}
	UpdatePilotSkillVideo();
}

void GamersFrame::LayoutPilotPlanetViewport()
{
	const D3DXVECTOR2 size(cPilotPlanetViewportWidth * _planetViewportLayoutScale,
		cPilotPlanetViewportHeight * _planetViewportLayoutScale);
	_planetViewport->SetSize(size);
	// Widget positions are center points in this GUI; subtracting half-size
	// would shift the viewport into the upper-left and crop the model.
	_planetViewport->SetPos(_planetViewportCenter);
}

void GamersFrame::LayoutPilotVehicleViewport()
{
	const float size = cPilotVehicleViewportSize * _vehicleViewportLayoutScale;
	_vehicleViewport->SetSize(D3DXVECTOR2(size, size));
	_vehicleViewport->SetPos(_vehicleViewportCenter);
}

void GamersFrame::OnShow(bool value)
{
	_exitPending = false;
	if (value)
	{
		_confirmPending = false;
		_confirmElapsed = 0.0f;
		_confirmGamerId = -1;
		_selectHeroMouseOver = false;
		_selectHeroArtwork->GetMaterial().SetColor(clrWhite);
		ResetSelectHeroAnimation();
		_pilotSkillGlowElapsedMs = 0.0f;
		SetPilotSkillGlowFrame(0);
		_pilotSkillInfoPulseElapsedMs = 0.0f;
		_pilotSkillInfoIcon->SetSize(_pilotSkillInfoBaseSize);
		SetPilotSkillCardVisible(false);
		ZeroMemory(_arrowMouseOver, sizeof(_arrowMouseOver));
		for (int i = 0; i < cArrowEnd; ++i)
		{
			_arrowAnimation[i] = paaIdle;
			_arrowAnimationFrame[i] = 0;
			_arrowSequenceIndex[i] = 0;
			_arrowAnimationElapsedMs[i] = 0.0f;
			_arrowGlow[i]->GetMaterial().SetAlpha(0.0f);
		}
		menu()->RegUser(this);
		Planet* current = tournament().GetGamer(player()->GetGamerId());
		const PilotProfile* currentPilot = current ? FindPilotByGamerId(current->GetId()) : NULL;
		if (currentPilot && (!menu()->IsNetGame() || net()->player()->CheckGamerId(currentPilot->gamerId)))
			_pilotIndex = PilotCatalogIndexByGamerId(currentPilot->gamerId);
		else
			_pilotIndex = GetNextPilotIndex(-1);

		if (_pilotIndex < 0)
			_pilotIndex = 0;

		Menu::NavElement elements[cPilotCount + 4];
		for (int i = 0; i < cPilotCount; ++i)
		{
			const int previous = (i + cPilotCount - 1) % cPilotCount;
			const int next = (i + 1) % cPilotCount;
			elements[i] = Menu::NavElement{_pilotFocus[i],
				{_pilotFocus[previous], _pilotFocus[next], _pilotFocus[previous], _pilotFocus[next]},
				{cVirtualKeyEnd, cVirtualKeyEnd}};
		}
		elements[cPilotCount] = Menu::NavElement{_previousButton,
			{_previousButton, _nextButton, _pilotFocus[_pilotIndex], _confirmButton},
			{vkShoulderLeft, cVirtualKeyEnd}};
		elements[cPilotCount + 1] = Menu::NavElement{_nextButton,
			{_previousButton, _nextButton, _pilotFocus[_pilotIndex], _confirmButton},
			{vkShoulderRight, cVirtualKeyEnd}};
		elements[cPilotCount + 2] = Menu::NavElement{_confirmButton,
			{_previousButton, _nextButton, _pilotFocus[_pilotIndex], _backButton},
			{cVirtualKeyEnd, cVirtualKeyEnd}};
		elements[cPilotCount + 3] = Menu::NavElement{_backButton,
			{_previousButton, _nextButton, _pilotFocus[_pilotIndex], _confirmButton},
			{vkBack, cVirtualKeyEnd}};
		menu()->SetNavElements(_pilotFocus[_pilotIndex], true, elements, ARRAY_LENGTH(elements));
		_pilotFocus[_pilotIndex]->SetFocused(true);
		Invalidate();
	}
	else
	{
		_confirmPending = false;
		_confirmElapsed = 0.0f;
		_confirmGamerId = -1;
		_selectHeroMouseOver = false;
		SetPilotSkillCardVisible(false);
		_selectHeroArtwork->GetMaterial().SetColor(clrWhite);
		ResetSelectHeroAnimation();
		ZeroMemory(_arrowMouseOver, sizeof(_arrowMouseOver));
		for (int i = 0; i < cArrowEnd; ++i)
		{
			_arrowAnimation[i] = paaIdle;
			_arrowAnimationFrame[i] = 0;
			_arrowSequenceIndex[i] = 0;
			_arrowAnimationElapsedMs[i] = 0.0f;
			_arrowGlow[i]->GetMaterial().SetAlpha(0.0f);
		}
		menu()->UnregUser(this);
		menu()->UnregNavElements(_pilotFocus[0]);
	}
}

void GamersFrame::OnInvalidate()
{
	const std::vector<PilotProfile>& pilots = GetPilotCatalog();
	if (_pilotIndex < 0 || _pilotIndex >= static_cast<int>(pilots.size()))
		return;

	const PilotProfile* pilot = &pilots[_pilotIndex];
	if (!tournament().GetGamer(pilot->gamerId))
	{
		LSL_LOG(lsl::StrFmt("pilot presentation missing for gamerId=%d", pilot->gamerId));
		return;
	}

	LayoutPilotNameplate();
	LayoutPilotPlanetViewport();
	ActivatePilotPlanetScene(_pilotIndex);
	_portraitBackground->GetMaterial().GetSampler().SetTex(GetTexture(PilotPortraitBackgroundPath(*pilot)));
	_portrait->GetMaterial().GetSampler().SetTex(GetTexture(PilotPortraitPath(*pilot)));
	const std::string skillIconPath = PilotSkillIconPath(*pilot);
	graph::Tex2DResource* skillIconTexture = GetTexture(skillIconPath);
	if (!skillIconTexture)
		LSL_LOG(lsl::StrFmt("pilot skill icon texture missing: %s", skillIconPath.c_str()));
	_pilotSkillIcon->GetMaterial().GetSampler().SetTex(skillIconTexture);
	_pilotSkillCardTitle->SetText(pilot->skillTitle);
	_pilotSkillCardDescription->SetText(pilot->skillDescription);
	UpdatePilotSkillVideo();
	const D3DXVECTOR2 skillIconImageSize = _pilotSkillIcon->GetMaterial().GetImageSize();
	const float layoutScale = _background->GetSize().x / 1672.0f;
	const float skillIconExtent = 72.0f * layoutScale;
	const float skillIconMaxDimension = std::max(skillIconImageSize.x, skillIconImageSize.y);
	if (skillIconMaxDimension > 0.0f)
		_pilotSkillIcon->SetSize(skillIconImageSize * (skillIconExtent / skillIconMaxDimension));
	SetCenterCrop(_portraitBackground, _portraitBackground->GetSize(), 0.5f);
	SetCenterCrop(_portrait, _portrait->GetSize(), 0.0f);
	_labels[mlPlayer]->SetText("");
	const Label bonusValueLabels[] = {mlBonus1Value, mlBonus2Value, mlBonus3Value};
	const Label bonusNameLabels[] = {mlBonus1Name, mlBonus2Name, mlBonus3Name};
	for (unsigned i = 0; i < ARRAY_LENGTH(bonusValueLabels); ++i)
	{
		if (i < pilot->bonuses.size())
		{
			const PilotBonus& bonus = pilot->bonuses[i];
			_labels[bonusValueLabels[i]]->SetText(lsl::StrFmt("+%d", bonus.value));
			_labels[bonusNameLabels[i]]->SetText(GetPilotBonusLabel(bonus.type));
		}
		else
		{
			_labels[bonusValueLabels[i]]->SetText("");
			_labels[bonusNameLabels[i]]->SetText("");
		}
	}
}

void GamersFrame::LayoutPilotNameplate()
{
	if (_pilotIndex < 0 || _pilotIndex >= cPilotCount)
		return;

	const PilotAtlasCrop& crop = cPilotNameplateCrops[_pilotIndex];
	SetAtlasCrop(_pilotNameplate, crop, cPilotNameplateSheetWidth, cPilotNameplateSheetHeight);
	const float widthScale = cPilotNameplateMaxWidth / cPilotNameplateMaxSourceWidth;
	const float heightScale = cPilotNameplateMaxHeight / cPilotNameplateSourceHeight;
	const float scale = _pilotNameplateLayoutScale * std::min(widthScale, heightScale) * cPilotNameplateVisibleHeightScale[_pilotIndex];
	const D3DXVECTOR2 size(crop.width * scale, crop.height * scale);
	_pilotNameplate->SetSize(size);
	_pilotNameplate->SetPos(D3DXVECTOR2(_pilotNameplateBaseline.x, _pilotNameplateBaseline.y - size.y / 2.0f));
}

bool GamersFrame::OnClick(gui::Widget* sender, const gui::MouseClick& mClick)
{
	if (_confirmPending || _exitPending)
		return true;
	if (sender == _pilotSkillIcon || sender == _pilotSkillInfoIcon)
	{
		SetPilotSkillCardVisible(true);
		return true;
	}

	for (int i = 0; i < cPilotCount; ++i)
		if (sender == _pilotFocus[i])
		{
			ConfirmPilot();
			return true;
		}
	if (sender == _previousButton)
	{
		StartArrowPress(cPreviousArrow);
		SelectPilot((_pilotIndex + cPilotCount - 1) % cPilotCount);
		return true;
	}
	if (sender == _nextButton)
	{
		StartArrowPress(cNextArrow);
		SelectPilot((_pilotIndex + 1) % cPilotCount);
		return true;
	}
	if (sender == _confirmButton)
	{
		ConfirmPilot();
		return true;
	}
	if (sender == _backButton)
	{
		// Exit after the input dispatcher finishes releasing deferred widgets.
		_exitPending = true;
		return true;
	}

	return false;
}

bool GamersFrame::OnMouseEnter(gui::Widget* sender, const gui::MouseMove& mMove)
{
	if (sender == _pilotSkillIcon || sender == _pilotSkillInfoIcon)
	{
		SetPilotSkillCardVisible(true);
		return true;
	}
	else if (sender == _previousButton)
	{
		_arrowMouseOver[cPreviousArrow] = true;
		if (_arrowAnimation[cPreviousArrow] != paaPressFromIdle &&
			_arrowAnimation[cPreviousArrow] != paaPressFromHover)
			StartArrowAnimation(cPreviousArrow, paaHoverEnter);
	}
	else if (sender == _nextButton)
	{
		_arrowMouseOver[cNextArrow] = true;
		if (_arrowAnimation[cNextArrow] != paaPressFromIdle &&
			_arrowAnimation[cNextArrow] != paaPressFromHover)
			StartArrowAnimation(cNextArrow, paaHoverEnter);
	}
	else if (sender == _confirmButton)
	{
		if (!_confirmPending)
		{
			_selectHeroMouseOver = true;
			StartSelectHeroAnimation(pshaHoverEnter);
		}
	}
	return false;
}

bool GamersFrame::OnMouseOver(gui::Widget* sender, const gui::MouseMove& mMove)
{
	if (sender == _pilotSkillIcon || sender == _pilotSkillInfoIcon)
	{
		SetPilotSkillCardVisible(true);
		return true;
	}
	else if (sender == _previousButton)
		_arrowMouseOver[cPreviousArrow] = true;
	else if (sender == _nextButton)
		_arrowMouseOver[cNextArrow] = true;
	else if (sender == _confirmButton)
	{
		if (!_confirmPending && !_selectHeroMouseOver)
		{
			_selectHeroMouseOver = true;
			StartSelectHeroAnimation(pshaHoverEnter);
		}
	}
	return false;
}

void GamersFrame::OnMouseLeave(gui::Widget* sender, bool wasReset)
{
	if (sender == _pilotSkillIcon || sender == _pilotSkillInfoIcon)
	{
		const D3DXVECTOR2 mousePosition = menu()->GetGUI()->GetMousePos();
		const bool overSkillIcon =
			_pilotSkillIcon->GetWorldAABB(false).ContainsPoint(mousePosition);
		const bool overInfoIcon =
			_pilotSkillInfoIcon->GetWorldAABB(false).ContainsPoint(mousePosition);
		if (wasReset || (!overSkillIcon && !overInfoIcon))
			SetPilotSkillCardVisible(false);
		return;
	}
	else if (sender == _previousButton)
	{
		_arrowMouseOver[cPreviousArrow] = false;
		if (_arrowAnimation[cPreviousArrow] != paaPressFromIdle &&
			_arrowAnimation[cPreviousArrow] != paaPressFromHover)
			StartArrowAnimation(cPreviousArrow, paaHoverExit);
	}
	else if (sender == _nextButton)
	{
		_arrowMouseOver[cNextArrow] = false;
		if (_arrowAnimation[cNextArrow] != paaPressFromIdle &&
			_arrowAnimation[cNextArrow] != paaPressFromHover)
			StartArrowAnimation(cNextArrow, paaHoverExit);
	}
	else if (sender == _confirmButton)
	{
		if (!_confirmPending)
		{
			_selectHeroMouseOver = false;
			StartSelectHeroAnimation(pshaHoverExit);
		}
	}
}

void GamersFrame::OnFocusChanged(gui::Widget* sender)
{
	if (_confirmPending || !sender->IsFocused())
		return;
	for (int i = 0; i < cPilotCount; ++i)
		if (sender == _pilotFocus[i])
		{
			if (_pilotIndex >= 0 && i != _pilotIndex)
			{
				if (i == (_pilotIndex + 1) % cPilotCount)
					StartArrowPress(cNextArrow);
				else if (i == (_pilotIndex + cPilotCount - 1) % cPilotCount)
					StartArrowPress(cPreviousArrow);
			}
			SelectPilot(i);
			return;
		}
}

void GamersFrame::ConfirmPilot()
{
	if (_confirmPending)
		return;

	const std::vector<PilotProfile>& pilots = GetPilotCatalog();
	if (_pilotIndex < 0 || _pilotIndex >= static_cast<int>(pilots.size()))
		return;

	const int gamerId = pilots[_pilotIndex].gamerId;
	if (!tournament().GetGamer(gamerId))
		return;

	_confirmPending = true;
	_confirmElapsed = 0.0f;
	_confirmGamerId = gamerId;
	StartSelectHeroAnimation(_selectHeroMouseOver ? pshaConfirmFromHover : pshaConfirmFromIdle);
}

void GamersFrame::StartSelectHeroAnimation(int animation)
{
	_selectHeroAnimation = animation;
	_selectHeroSequenceIndex = 0;
	_selectHeroAnimationElapsedMs = 0.0f;
	const PilotArrowAnimationSequence sequence = GetPilotSelectHeroAnimationSequence(animation);
	if (animation == pshaHoverEnter || animation == pshaHoverExit)
		for (unsigned i = 0; i < sequence.count; ++i)
			if (sequence.frames[i].frame == _selectHeroAnimationFrame)
			{
				_selectHeroSequenceIndex = i;
				break;
			}
}

void GamersFrame::SetSelectHeroFrame(unsigned frame)
{
	if (frame >= ARRAY_LENGTH(cPilotSelectHeroFrames) || _selectHeroAnimationFrame == frame)
		return;

	_selectHeroAnimationFrame = frame;
	graph::Sampler2d& sampler = _selectHeroArtwork->GetMaterial().GetSampler();
	if (frame == 0)
	{
		sampler.SetTex(menu()->GetTexture(cPilotSelectHero));
		sampler.SetScale(D3DXVECTOR3(1.0f, 1.0f, 1.0f));
		sampler.SetOffset(Vec3Range(NullVector));
	}
	else
	{
		const PilotSelectHeroAtlasFrame& atlasFrame = cPilotSelectHeroFrames[frame];
		sampler.SetTex(menu()->GetTexture(cPilotSelectHeroAtlas));
		sampler.SetScale(D3DXVECTOR3(
			static_cast<float>(cPilotSelectHeroFrameSizeX) / cPilotSelectHeroAtlasSize,
			static_cast<float>(cPilotSelectHeroFrameSizeY) / cPilotSelectHeroAtlasSize, 1.0f));
		sampler.SetOffset(Vec3Range(D3DXVECTOR3(
			static_cast<float>(atlasFrame.x) / cPilotSelectHeroAtlasSize,
			static_cast<float>(atlasFrame.y) / cPilotSelectHeroAtlasSize, 0.0f)));
	}
	sampler.SetFiltering(graph::Sampler2d::sfLinear);
	_selectHeroArtwork->GetMaterial().SetAlpha(1.0f);
}

void GamersFrame::ResetSelectHeroAnimation()
{
	_selectHeroAnimation = pshaIdle;
	_selectHeroSequenceIndex = 0;
	_selectHeroAnimationElapsedMs = 0.0f;
	SetSelectHeroFrame(0);
}

void GamersFrame::SetPilotSkillGlowFrame(unsigned frame)
{
	if (!_pilotSkillGlow || frame >= cPilotSkillGlowFrameCount ||
		_pilotSkillGlowFrame == frame)
		return;

	_pilotSkillGlowFrame = frame;
	graph::Sampler2d& sampler = _pilotSkillGlow->GetMaterial().GetSampler();
	sampler.SetScale(D3DXVECTOR3(
		1.0f / cPilotSkillGlowColumns,
		1.0f / cPilotSkillGlowRows, 1.0f));
	sampler.SetOffset(Vec3Range(D3DXVECTOR3(
		static_cast<float>(frame % cPilotSkillGlowColumns) / cPilotSkillGlowColumns,
		static_cast<float>(frame / cPilotSkillGlowColumns) / cPilotSkillGlowRows, 0.0f)));
}

void GamersFrame::UpdatePilotSkillGlow(float deltaTimeMs)
{
	_pilotSkillGlowElapsedMs += std::max(deltaTimeMs, 0.0f);
	while (_pilotSkillGlowElapsedMs >= cPilotSkillGlowFrameDurationMs)
	{
		_pilotSkillGlowElapsedMs -= cPilotSkillGlowFrameDurationMs;
		SetPilotSkillGlowFrame((_pilotSkillGlowFrame + 1) % cPilotSkillGlowFrameCount);
	}
}

void GamersFrame::UpdatePilotSkillInfoPulse(float deltaTimeMs)
{
	if (_pilotSkillInfoBaseSize.x <= 0.0f)
		return;

	const float pulsePeriodMs = 1100.0f;
	_pilotSkillInfoPulseElapsedMs = fmod(
		_pilotSkillInfoPulseElapsedMs + std::max(deltaTimeMs, 0.0f), pulsePeriodMs);
	const float pulse = 0.5f - 0.5f * cosf(
		_pilotSkillInfoPulseElapsedMs * (2.0f * D3DX_PI / pulsePeriodMs));
	_pilotSkillInfoIcon->SetSize(_pilotSkillInfoBaseSize * (1.0f + 0.16f * pulse));
}

void GamersFrame::SetPilotSkillCardVisible(bool visible)
{
	if (_pilotSkillCardVisible == visible)
		return;

	_pilotSkillCardVisible = visible;
	_pilotSkillCardBackground->SetVisible(visible);
	_pilotSkillCardTitle->SetVisible(visible);
	_pilotSkillCardDescriptionLabel->SetVisible(visible);
	_pilotSkillCardDescription->SetVisible(visible);
	if (!visible)
		ResetPilotSkillVideoTexture();
	UpdatePilotSkillVideo();
}

void GamersFrame::UpdatePilotSkillVideo()
{
	const bool wanted = _pilotSkillCardVisible && visible() && _pilotIndex >= 0 &&
		_pilotIndex < static_cast<int>(GetPilotCatalog().size()) &&
		!GetPilotCatalog()[_pilotIndex].skillVideoPath.empty();

	if (!wanted)
	{
		if (_pilotSkillVideoHost)
			_pilotSkillVideoHost->SetVideo("", false);
		ResetPilotSkillVideoTexture();
		return;
	}

	if (!_pilotSkillVideoHost)
		_pilotSkillVideoHost = new PilotSkillVideoHost();

	const std::string& path = GetPilotCatalog()[_pilotIndex].skillVideoPath;
	if (_pilotSkillVideoPath != path)
	{
		_pilotSkillVideoPath = path;
		ResetPilotSkillVideoTexture();
	}

	_pilotSkillVideoHost->SetVideo(path, true);
	LayoutPilotSkillVideo();
}

void GamersFrame::UploadPilotSkillVideoFrame()
{
	if (!_pilotSkillVideoHost || !_pilotSkillVideoPlane ||
		!_pilotSkillCardVisible || !visible())
		return;

	unsigned width = 0;
	unsigned height = 0;
	unsigned long serial = 0;
	if (!_pilotSkillVideoHost->CopyLatestFrame(_pilotSkillVideoPixels, width, height, serial))
		return;

	World* world = menu()->GetGame()->GetWorld();
	if (!world || !world->GetGraph())
		return;

	if (!_pilotSkillVideoTexture)
	{
		_pilotSkillVideoTexture = new graph::Tex2DResource();
		_pilotSkillVideoPlane->GetMaterial().GetSampler().SetTex(_pilotSkillVideoTexture);
	}

	try
	{
		graph::Engine& engine = world->GetGraph()->GetEngine();
		if (!_pilotSkillVideoTexture->UploadPixels(engine, _pilotSkillVideoPixels.data(),
			width, height, D3DFMT_X8R8G8B8))
			return;
	}
	catch (const std::exception& error)
	{
		LSL_LOG(std::string("Could not upload pilot skill video frame: ") + error.what());
		return;
	}

	_pilotSkillVideoTextureWidth = width;
	_pilotSkillVideoTextureHeight = height;
	_pilotSkillVideoFrameValid = true;
	LayoutPilotSkillVideo();
}

void GamersFrame::ResetPilotSkillVideoTexture()
{
	_pilotSkillVideoFrameValid = false;
	if (_pilotSkillVideoPlane)
		_pilotSkillVideoPlane->SetVisible(false);
}

void GamersFrame::LayoutPilotSkillVideo()
{
	if (!_pilotSkillVideoPlane)
		return;

	if (!_pilotSkillVideoFrameValid || _pilotSkillVideoTextureWidth == 0 ||
		_pilotSkillVideoTextureHeight == 0 || !_pilotSkillCardVisible || !visible())
	{
		_pilotSkillVideoPlane->SetVisible(false);
		return;
	}

	const D3DXVECTOR2 cardPosition = _pilotSkillCardBackground->GetPos();
	const D3DXVECTOR2 cardSize = _pilotSkillCardBackground->GetSize();
	if (cardSize.x <= 0.0f || cardSize.y <= 0.0f)
	{
		_pilotSkillVideoPlane->SetVisible(false);
		return;
	}

	const float scaleX = cardSize.x / 1312.0f;
	const float scaleY = cardSize.y / 1199.0f;
	const float cardLeft = cardPosition.x - cardSize.x / 2.0f;
	// Pilot selection uses the GUI's normal top-down Y axis; only msInfo inverts it.
	const float cardTop = cardPosition.y - cardSize.y / 2.0f;
	const float openingLeft = cardLeft + 122.0f * scaleX;
	const float openingTop = cardTop + 444.0f * scaleY;
	const float openingWidth = 464.0f * scaleX;
	const float openingHeight = 464.0f * scaleY;

	const float aspect = static_cast<float>(_pilotSkillVideoTextureWidth) /
		static_cast<float>(_pilotSkillVideoTextureHeight);
	float videoWidth = openingWidth;
	float videoHeight = openingWidth / aspect;
	if (videoHeight > openingHeight)
	{
		videoHeight = openingHeight;
		videoWidth = openingHeight * aspect;
	}

	_pilotSkillVideoPlane->SetPos(D3DXVECTOR2(
		openingLeft + openingWidth / 2.0f, openingTop + openingHeight / 2.0f));
	_pilotSkillVideoPlane->SetSize(D3DXVECTOR2(videoWidth, videoHeight));
	_pilotSkillVideoPlane->SetVisible(true);
}

void GamersFrame::UpdateSelectHeroAnimation(float deltaTimeMs)
{
	float remainingMs = std::max(deltaTimeMs, 0.0f);
	for (;;)
	{
		if (_selectHeroAnimation == pshaIdle)
		{
			SetSelectHeroFrame(0);
			return;
		}
		if (_selectHeroAnimation == pshaHoverHold)
		{
			SetSelectHeroFrame(6);
			return;
		}

		const PilotArrowAnimationSequence sequence =
			GetPilotSelectHeroAnimationSequence(_selectHeroAnimation);
		if (!sequence.frames || _selectHeroSequenceIndex >= sequence.count)
		{
			_selectHeroAnimation = pshaIdle;
			continue;
		}

		const PilotArrowAnimationFrame& current = sequence.frames[_selectHeroSequenceIndex];
		const float durationMs = static_cast<float>(current.durationMs);
		const float timeToNextFrame = durationMs - _selectHeroAnimationElapsedMs;
		if (remainingMs < timeToNextFrame)
		{
			_selectHeroAnimationElapsedMs += remainingMs;
			SetSelectHeroFrame(current.frame);
			return;
		}

		remainingMs -= timeToNextFrame;
		_selectHeroAnimationElapsedMs = 0.0f;
		++_selectHeroSequenceIndex;
		if (_selectHeroSequenceIndex < sequence.count)
			continue;

		if (_selectHeroAnimation == pshaHoverEnter)
			_selectHeroAnimation = pshaHoverHold;
		else
			_selectHeroAnimation = pshaIdle;
	}
}

void GamersFrame::CompletePilotConfirmation()
{
	const int gamerId = _confirmGamerId;
	if (gamerId < 0 || !tournament().GetGamer(gamerId))
	{
		_confirmPending = false;
		_confirmElapsed = 0.0f;
		_confirmGamerId = -1;
		_selectHeroMouseOver = false;
		ResetSelectHeroAnimation();
		return;
	}

	if (menu()->IsNetGame())
	{
		menu()->ShowMessageLoading();
		menu()->SetGamerId(gamerId);
		return;
	}

	menu()->SetGamerId(gamerId);
#ifndef _DEBUG
	if (menu()->IsCampaign() && !menu()->GetDisableVideo())
	{
		const Language* lang = menu()->GetLanguageParam();
		if (lang && lang->charset == lcRussian)
			menu()->PlayMovie("Data\\Video\\intaria.avi");
		else
			menu()->PlayMovie("Data\\Video\\intaria_eng.avi");
	}
	else
#endif
		_raceMenu->SetState(RaceMenu::msGarage);
}

void GamersFrame::StartArrowPress(int arrow)
{
	if (arrow < 0 || arrow >= cArrowEnd)
		return;
	StartArrowAnimation(arrow, _arrowMouseOver[arrow] ? paaPressFromHover : paaPressFromIdle);
}

void GamersFrame::StartArrowAnimation(int arrow, int animation)
{
	if (arrow < 0 || arrow >= cArrowEnd)
		return;

	_arrowAnimation[arrow] = animation;
	_arrowSequenceIndex[arrow] = 0;
	_arrowAnimationElapsedMs[arrow] = 0.0f;
	const PilotArrowAnimationSequence sequence = GetPilotArrowAnimationSequence(animation);
	if (animation == paaHoverEnter || animation == paaHoverExit)
		for (unsigned i = 0; i < sequence.count; ++i)
			if (sequence.frames[i].frame == _arrowAnimationFrame[arrow])
			{
				_arrowSequenceIndex[arrow] = i;
				break;
			}
}

void GamersFrame::SetArrowFrame(int arrow, unsigned frame)
{
	if (arrow < 0 || arrow >= cArrowEnd || frame >= ARRAY_LENGTH(cPilotArrowFrames))
		return;

	if (_arrowAnimationFrame[arrow] != frame)
	{
		_arrowAnimationFrame[arrow] = frame;
		const PilotArrowAtlasFrame& atlasFrame = cPilotArrowFrames[frame];
		graph::Sampler2d& sampler = _arrowGlow[arrow]->GetMaterial().GetSampler();
		sampler.SetScale(D3DXVECTOR3(
			static_cast<float>(cPilotArrowFrameSizeX) / cPilotArrowAtlasSize,
			static_cast<float>(cPilotArrowFrameSizeY) / cPilotArrowAtlasSize, 1.0f));
		sampler.SetOffset(Vec3Range(D3DXVECTOR3(
			static_cast<float>(atlasFrame.x) / cPilotArrowAtlasSize,
			static_cast<float>(atlasFrame.y) / cPilotArrowAtlasSize, 0.0f)));
	}
	_arrowGlow[arrow]->GetMaterial().SetAlpha(frame == 0 ? 0.0f : 1.0f);
}

void GamersFrame::UpdateArrowAnimation(int arrow, float deltaTimeMs)
{
	if (arrow < 0 || arrow >= cArrowEnd)
		return;

	float remainingMs = std::max(deltaTimeMs, 0.0f);
	for (;;)
	{
		if (_arrowAnimation[arrow] == paaIdle)
		{
			SetArrowFrame(arrow, 0);
			return;
		}
		if (_arrowAnimation[arrow] == paaHoverHold)
		{
			SetArrowFrame(arrow, 6);
			return;
		}

		const PilotArrowAnimationSequence sequence = GetPilotArrowAnimationSequence(_arrowAnimation[arrow]);
		if (!sequence.frames || _arrowSequenceIndex[arrow] >= sequence.count)
		{
			_arrowAnimation[arrow] = paaIdle;
			continue;
		}

		const PilotArrowAnimationFrame& current = sequence.frames[_arrowSequenceIndex[arrow]];
		const float durationMs = static_cast<float>(current.durationMs);
		const float timeToNextFrame = durationMs - _arrowAnimationElapsedMs[arrow];
		if (remainingMs < timeToNextFrame)
		{
			_arrowAnimationElapsedMs[arrow] += remainingMs;
			SetArrowFrame(arrow, current.frame);
			return;
		}

		remainingMs -= timeToNextFrame;
		_arrowAnimationElapsedMs[arrow] = 0.0f;
		++_arrowSequenceIndex[arrow];
		if (_arrowSequenceIndex[arrow] < sequence.count)
			continue;

		const int finishedAnimation = _arrowAnimation[arrow];
		if (finishedAnimation == paaHoverEnter)
			_arrowAnimation[arrow] = paaHoverHold;
		else if (finishedAnimation == paaHoverExit)
			_arrowAnimation[arrow] = paaIdle;
		else if (finishedAnimation == paaPressFromIdle || finishedAnimation == paaPressFromHover)
			StartArrowAnimation(arrow, _arrowMouseOver[arrow] ? paaReleaseToHover : paaReleaseToIdle);
		else
			_arrowAnimation[arrow] = _arrowMouseOver[arrow] ? paaHoverHold : paaIdle;
	}
}

void GamersFrame::OnProgress(float deltaTime)
{
	if (!visible())
		return;
	if (_exitPending)
	{
		_exitPending = false;
		menu()->ExitMatch();
		return;
	}
	UpdateSelectHeroAnimation(deltaTime * 1000.0f);
	UpdatePilotSkillGlow(deltaTime * 1000.0f);
	UpdatePilotSkillInfoPulse(deltaTime * 1000.0f);
	for (int i = 0; i < cArrowEnd; ++i)
		UpdateArrowAnimation(i, deltaTime * 1000.0f);
	if (_pilotIndex >= 0 && _pilotIndex < cPilotCount && _planetScenes[_pilotIndex])
		_planetScenes[_pilotIndex]->Advance(deltaTime);
	if (_pilotIndex >= 0 && _pilotIndex < cPilotCount && _vehicleScenes[_pilotIndex])
		_vehicleScenes[_pilotIndex]->Advance(deltaTime);

	UploadPilotSkillVideoFrame();

	if (_confirmPending && _confirmElapsed >= 0.0f)
	{
		_confirmElapsed += deltaTime;
		if (_confirmElapsed >= 0.6f)
		{
			_confirmElapsed = -1.0f;
			CompletePilotConfirmation();
		}
	}
}

void GamersFrame::OnProcessEvent(unsigned id, EventData* data)
{
	if (id == cVideoStopped)
	{
		_raceMenu->SetState(RaceMenu::msGarage);
	}
}

void GamersFrame::OnProcessNetEvent(unsigned id, NetEventData* data)
{
	switch (id)
	{
	case cNetPlayerSetGamerId:
		if (data->sender == netPlayer()->id())
		{
			menu()->HideMessage();

			if (data->failed)
			{
				_confirmPending = false;
				_confirmElapsed = 0.0f;
				_confirmGamerId = -1;
				_selectHeroMouseOver = false;
				ResetSelectHeroAnimation();
				menu()->ShowMessage(GetString(svWarning), GetString(svHintSetGamerFailed), GetString(svOk), uiRoot()->GetVPSize()/2, gui::Widget::waCenter, 0.0f);
			}
			else
				_raceMenu->SetState(RaceMenu::msGarage);
		}
		break;
	}
}




AngarFrame::AngarFrame(Menu* menu, RaceMenu* raceMenu, gui::Widget* parent): MenuFrame(menu, parent), _raceMenu(raceMenu), _planetIndex(-1), _planetPrevIndex(-1), _doorTime(-1.0f)
{
	const D3DXCOLOR color = D3DXCOLOR(0xff76cef2);
	const D3DXCOLOR color2 = D3DXCOLOR(214.0f, 214.0f, 214.0f, 255.0f)/255.0f;
	const StringValue menuItemsStr[cMenuItemEnd] = {svBack, svNull};

	StringValue strLabels[cLabelEnd] = {svNull, svNull, svNull};
	std::string fontLabels[cLabelEnd] = {"Item", "Small", "VerySmallThink"};
	gui::Text::HorAlign horLabels[cLabelEnd] = {gui::Text::haCenter, gui::Text::haCenter, gui::Text::haLeft};
	gui::Text::VertAlign vertLabels[cLabelEnd] = {gui::Text::vaCenter, gui::Text::vaCenter, gui::Text::vaTop};
	D3DXCOLOR colorLabels[cLabelEnd] = {clrWhite, color, color};

	_bottomPanelBg = menu->CreateDummy(root(), this);
	_bottomPanelBg->SetAlign(gui::Widget::waBottom);

	_planetGridBg = menu->CreateGrid(_bottomPanelBg, NULL, gui::Grid::gsHorizontal);
	_planetGridBg->SetAlign(gui::Widget::waLeft);
	_planetGridBg->hideInvisible(true);

	_bottomPanel = menu->CreatePlane(_bottomPanelBg, this, "GUI\\bottomPanel6.png", true, IdentityVec2, gui::Material::bmTransparency);	
	_bottomPanel->SetAlign(gui::Widget::waBottom);

	_planetGrid = menu->CreateGrid(_bottomPanel, NULL, gui::Grid::gsHorizontal);
	_planetGrid->SetAlign(gui::Widget::waLeft);
	_planetGrid->hideInvisible(true);

	_planetInfo = menu->CreatePlane(_bottomPanel, this, "GUI\\planetInfo.png", true, IdentityVec2, gui::Material::bmTransparency);	
	_planetInfo->SetAlign(gui::Widget::waBottom);

	_planetInfoClose = menu->CreateMenuButton(svNull, "", "GUI\\buttonBg6.png", "GUI\\buttonBgSel6.png", _planetInfo, this, IdentityVec2, gui::Button::bsSelAnim, clrWhite);

	_planetBoss = menu->CreatePlane(_planetInfo, this, "", true, IdentityVec2, gui::Material::bmTransparency);	

	_planetBossCar = menu->CreateViewPort3d(_planetInfo, NULL, "", gui::ViewPort3d::msAnim);	
	D3DXQUATERNION quat;
	D3DXQuaternionRotationAxis(&quat, &ZVector, D3DX_PI/2.0f);
	_planetBossCar->SetRot3dSpeed(quat);
	_homePortrait = menu->CreatePlane(_planetInfo, NULL, "", false, IdentityVec2,
		gui::Material::bmTransparency);
	_homePortrait->GetMaterial().GetSampler().SetFiltering(graph::Sampler2d::sfLinear);
	_homePortrait->SetEnabled(false);
	_homePortrait->SetVisible(false);
	_homePreviewCar = menu->CreateViewPort3d(_planetInfo, NULL, "", gui::ViewPort3d::msAnim);
	_homePreviewCar->SetRot3dSpeed(_planetBossCar->GetRot3dSpeed());
	_homePreviewCar->SetAlign(true);
	// The selected model supplies a rotation-safe fit after loading.
	_homePreviewCar->SetEnabled(false);
	_homePreviewCar->SetVisible(false);

	for (int i = 0; i < cMenuItemEnd; ++i)
	{
		_menuItems[i] = _raceMenu->CreateMenuButton2(menuItemsStr[i], root(), color2, this);
		_menuItems[i]->SetAlign(gui::Widget::waLeftTop);
	}

	_menuItems[miDebutRetry]->SetText("TENTAR ESTREIA");
	_menuItems[miDebutRetry]->SetSize(D3DXVECTOR2(322.0f, _menuItems[miDebutRetry]->GetSize().y));
	_menuItems[miDebutRetry]->SetVisible(false);

	for (int direction = 0; direction < 2; ++direction)
	{
		_pageButtons[direction] = _raceMenu->CreateArrow(root(), this);
		_pageButtons[direction]->SetRot(direction == 0 ? 0.0f : D3DX_PI);
		_pageButtons[direction]->GetFon()->SetColor(D3DXCOLOR(0xffffc54a));
		_pageButtons[direction]->GetSel()->SetColor(D3DXCOLOR(0xffffe6a3));
		_pageButtons[direction]->SetVisible(false);
	}
	_pageLabel = menu->CreateLabel("", root(), "Small", NullVec2,
		gui::Text::haCenter, gui::Text::vaCenter, clrWhite);
	_pageLabel->SetVisible(false);

	gui::Widget* labelsParent[cLabelEnd] = {_planetInfo, _planetInfo, _planetInfo};
	for (int i = 0; i < cLabelEnd; ++i)
		_labels[i] = menu->CreateLabel(strLabels[i], labelsParent[i], fontLabels[i], NullVec2, horLabels[i], vertLabels[i], colorLabels[i]);
	_labels[mlBossInfo]->SetAlign(gui::Widget::waLeftTop);
	_labels[mlBossInfo]->SetWordWrap(true);	
	_labels[mlBossInfo]->SetFlag(gui::Widget::wfClientClip, true);
}

AngarFrame::~AngarFrame()
{
	ShowHomePreview(NULL);
	menu()->UnregUser(this);
	menu()->UnregNavElements(_menuItems[miExit]);

	for (int i = 0; i < cMenuItemEnd; ++i)
		menu()->ReleaseWidget(_menuItems[i]);

	for (int i = 0; i < cLabelEnd; ++i)
		menu()->ReleaseWidget(_labels[i]);

	for (gui::Button* button : _pageButtons)
		menu()->ReleaseWidget(button);
	menu()->ReleaseWidget(_pageLabel);
	menu()->ReleaseWidget(_bottomPanelBg);
}

namespace
{
const char* HomePlanetName(const PilotProfile& pilot)
{
	const auto& id = pilot.originId;
	if (id == "voltaris") return "Voltaris";
	if (id == "nyra-7") return "Nyra-7";
	if (id == "thorgar") return "Thorgar";
	if (id == "kaelith") return "Kaelith";
	if (id == "solkar") return "Solkar";
	if (id == "noctis-prime") return "Noctis Prime";
	if (id == "eclipsis") return "Eclipsis";
	if (id == "drakoryn") return "Drakoryn";
	if (id == "tidaris") return "Tidaris";
	return id.c_str();
}
}

void AngarFrame::ShowHomePreview(const PilotProfile* pilot)
{
	if (_homePreviewPilot == pilot)
		return;

	_homePreviewPilot = pilot;
	delete _homePreview;
	_homePreview = NULL;
	_homePreviewCar->GetBox()->DeleteChildren();
	_homePreviewCar->SetVisible(false);
	_homePortrait->GetMaterial().GetSampler().SetTex(NULL);
	_homePortrait->SetVisible(false);
	if (!pilot)
		return;

	if (graph::Tex2DResource* portrait = GetCampaignPilotPortrait(menu(), *pilot))
	{
		_homePortrait->GetMaterial().GetSampler().SetTex(portrait);
		_homePortrait->SetSize(menu()->StretchImage(_homePortrait->GetMaterial(),
			D3DXVECTOR2(96.0f, 96.0f), true, false, true, false));
		_homePortrait->SetVisible(true);
	}
	else
		LSL_LOG("No home planet portrait for " + pilot->id);

	if (!PilotHasVehicleModel(*pilot))
		return;
	try
	{
		_homePreview = LoadPilotPreviewScene(menu(), _homePreviewCar, *pilot, true, false);
		if (_homePreview)
		{
			// Imported previews are Y-up. Convert to the original car viewer's
			// Z-up frame and leave the camera and spin to ViewPort3d, like bosses.
			D3DXQUATERNION toNative;
			D3DXQuaternionRotationAxis(&toNative, &XVector, D3DX_PI / 2.0f);
			_homePreview->sceneRoot->SetRot(toNative);
			_homePreviewCar->GetBox()->SetRot(_planetBossCar->GetBox()->GetRot());

			const AABB bounds = _homePreview->spinRoot->GetLocalAABB(true);
			const D3DXVECTOR3 sizes = bounds.GetSizes();
			const float diagonal = D3DXVec3Length(&sizes);
			if (diagonal > 0.0f && std::isfinite(diagonal))
			{
				// Use the original viewport's diagonal fit, with a fixed safe
				// inset through the full spin instead of the previous generic cube.
				const float halfFit = diagonal / (2.0f * std::sqrt(3.0f) * 0.95f);
				const D3DXVECTOR3 half(halfFit, halfFit, halfFit);
				_homePreview->transformRoot->SetPos(
					_homePreview->transformRoot->GetPos() - bounds.GetCenter());
				_homePreviewCar->SetFitAABB(AABB(NullVector - half, half));
			}
			_homePreviewCar->SetVisible(true);
		}
	}
	catch (const std::exception& error)
	{
		// A missing/corrupt preview must never break browsing or select another pilot's car.
		_homePreviewCar->GetBox()->DeleteChildren();
		LSL_LOG(std::string("Could not load home planet vehicle for ") + pilot->id + ": " + error.what());
	}
}

bool AngarFrame::UsesHomeCatalog() const
{
	return menu()->IsCampaign() && !menu()->IsNetGame() && player() && player()->GetPilotProfile();
}

bool AngarFrame::HomeOnly() const
{
	if (!UsesHomeCatalog())
		return false;
	const Race* race = menu()->GetRace();
	if (race->IsCampaignDebutPending())
		return true;
	if (race->IsCampaignDebutCompleted() && race->HasConfiguredCampaignDebut())
		return false;
	// Present the home first during the initial championship slot. Other
	// pilots keep their native Race Hub flow; a preview cannot start a track.
	return tournament().GetCurPlanetIndex() == 0 && tournament().GetCurTrackIndex() == 0
		&& tournament().GetCurPlanet().GetPass() <= 1 && !race->GetPlanetChampion();
}

bool AngarFrame::CanActOnPlanet(const PlanetBox& box) const
{
	if (menu()->IsNetGame() && net()->isClient())
		return false;
	Race* race = menu()->GetRace();
	if (box.home)
		return box.home == player()->GetPilotProfile() && race->CanBeginCampaignDebut(box.home);
	if (HomeOnly())
		return false;
	if (!UsesHomeCatalog())
		return true; // Preserve the original non-campaign and network menu.
	return box.original == &tournament().GetCurPlanet()
		|| (race->GetPlanetChampion() && box.original == tournament().GetNextPlanet());
}

AngarFrame::PlanetBox& AngarFrame::AddPlanet(Planet* planet, const PilotProfile* home, int index)
{
	PlanetBox* box = static_cast<unsigned>(index) < _planets.size() ? &_planets[index] : NULL;
	graph::IndexedVBMesh* mesh = planet ? planet->GetMesh() : GetMesh(cHomePlanetMesh);
	graph::Tex2DResource* texture = planet ? planet->GetTexture() : NULL;
	if (home)
	{
		texture = GetHomePlanetTexture(menu(), *home);
		if (!texture)
			texture = GetTexture(home->legacyPlanetTexture.empty() ? "GUI\\earth.dds" : home->legacyPlanetTexture);
	}

	if (box == NULL)
	{
		_planets.push_back(PlanetBox());
		box = &_planets.back();
		box->viewport = menu()->CreateMesh3dBox(_planetGrid, this, mesh, texture, gui::ViewPort3d::msStatic, Menu::ssButton5);
		D3DXQUATERNION quat;
		D3DXQuaternionRotationAxis(&quat, &ZVector, D3DX_PI/24.0f);
		box->viewport->SetRot3dSpeed(quat);
		D3DXQuaternionRotationAxis(&quat, &XVector, D3DX_PI/2.0f);
		box->viewport->GetBox()->SetRot(quat);
		box->viewport->SetSize(D3DXVECTOR2(180.0f, 180.0f));
		gui::Mesh3d* display = static_cast<gui::Mesh3d*>(box->viewport->GetBox()->GetChildren().front());
		display->GetMaterial()->GetSampler().SetFiltering(graph::BaseSampler::sfAnisotropic);
		box->caption = menu()->CreateLabel("", box->viewport, "VerySmall", D3DXVECTOR2(188.0f, 22.0f),
			gui::Text::haCenter, gui::Text::vaCenter, clrWhite);
		box->caption->SetEnabled(false);
		box->caption->SetPos(D3DXVECTOR2(0.0f, 61.0f));
		box->status = menu()->CreateLabel("", box->viewport, "VerySmall", D3DXVECTOR2(188.0f, 20.0f),
			gui::Text::haCenter, gui::Text::vaCenter, D3DXCOLOR(0xffffd56a));
		box->status->SetEnabled(false);
		box->status->SetPos(D3DXVECTOR2(0.0f, 82.0f));

		box->slot = menu()->CreateMenuButton(svNull, "Item", "GUI\\doorSlot.png", "GUI\\doorSlotSel.png", _planetGridBg, this, IdentityVec2, gui::Button::bsSelAnim, clrWhite);
		box->slotClip = menu()->CreateDummy(box->slot, NULL);
		box->slotClip->SetFlag(gui::Widget::wfClientClip, true);
		box->slotClip->SetSize(box->slot->GetSize() - D3DXVECTOR2(8.0f, 8.0f));
		box->doorDown = menu()->CreatePlane(box->slotClip, NULL, "GUI\\doorDown.png", true, IdentityVec2, gui::Material::bmTransparency);
		box->doorDown->SetAlign(gui::Widget::waTop);
		box->doorUp = menu()->CreatePlane(box->slotClip, NULL, "GUI\\doorUp.png", true, IdentityVec2, gui::Material::bmTransparency);
		box->doorUp->SetAlign(gui::Widget::waBottom);
	}
	else if (box->original != planet || box->home != home)
	{
		gui::Mesh3d* display = static_cast<gui::Mesh3d*>(box->viewport->GetBox()->GetChildren().front());
		display->SetMesh(mesh);
		display->GetMaterial()->GetSampler().SetTex(texture);
	}

	box->original = planet;
	box->home = home;
	box->caption->SetText(home ? HomePlanetName(*home) : GetString(planet->GetName()));
	box->caption->SetVisible(UsesHomeCatalog());
	return *box;
}

void AngarFrame::UpdatePlanets()
{
	int index = 0;
	const PilotProfile* pilot = UsesHomeCatalog() ? player()->GetPilotProfile() : NULL;
	if (pilot)
		AddPlanet(NULL, pilot, index++);

	for (Planet* planet : tournament().GetPlanets())
		AddPlanet(planet, NULL, index++);

	if (pilot)
		for (const PilotProfile& other : GetPilotCatalog())
			if (pilot != &other)
				AddPlanet(NULL, &other, index++);

	for (size_t i = index; i < _planets.size(); ++i)
	{
		menu()->ReleaseWidget(_planets[i].slot);
		menu()->ReleaseWidget(_planets[i].viewport);
	}
	_planets.resize(index);
	_planetGrid->cellSize(D3DXVECTOR2(224.0f, 130.0f));
	_planetGridBg->cellSize(_planetGrid->cellSize());
}

int AngarFrame::PageCount() const
{
	return std::max(1, (static_cast<int>(_planets.size()) + cPlanetsPerPage - 1) / cPlanetsPerPage);
}

void AngarFrame::ShowPage(int page)
{
	if (page < 0 || page >= PageCount() || page == _page)
		return;
	const int nextIndex = page * cPlanetsPerPage;
	_page = page;
	SelectPlanet(nextIndex);
	RegisterPlanetNavigation();
	_planets[nextIndex].viewport->SetFocused(true, true);
}

void AngarFrame::RegisterPlanetNavigation()
{
	lsl::Vector<Menu::NavElement> elements;
	const int begin = _page * cPlanetsPerPage;
	const int end = std::min(static_cast<int>(_planets.size()), begin + cPlanetsPerPage);
	gui::Widget* back = _menuItems[miExit];
	gui::Widget* retry = _menuItems[miDebutRetry]->GetVisible() ? _menuItems[miDebutRetry] : back;
	gui::Widget* previousPage = _page > 0 ? _pageButtons[0] : NULL;
	gui::Widget* nextPage = _page + 1 < PageCount() ? _pageButtons[1] : NULL;
	gui::Widget* first = begin < end ? _planets[begin].viewport : back;
	gui::Widget* last = begin < end ? _planets[end - 1].viewport : back;

	for (int i = begin; i < end; ++i)
	{
		gui::Widget* left = i > begin ? _planets[i - 1].viewport : (previousPage ? previousPage : last);
		gui::Widget* right = i + 1 < end ? _planets[i + 1].viewport : (nextPage ? nextPage : first);
		Menu::NavElement view = {_planets[i].viewport, {left, right, retry, _planets[i].slot}, {cVirtualKeyEnd, cVirtualKeyEnd}};
		Menu::NavElement action = {_planets[i].slot, {left, right, _planets[i].viewport, back}, {cVirtualKeyEnd, cVirtualKeyEnd}};
		elements.push_back(view);
		elements.push_back(action);
	}

	Menu::NavElement exit = {back, {NULL, retry, first, first}, {vkBack, cVirtualKeyEnd}};
	elements.push_back(exit);
	if (retry != back)
	{
		Menu::NavElement retryNav = {retry, {back, NULL, back, first}, {cVirtualKeyEnd, cVirtualKeyEnd}};
		elements.push_back(retryNav);
	}
	if (previousPage)
	{
		Menu::NavElement prev = {previousPage, {back, nextPage ? nextPage : first, back, first}, {cVirtualKeyEnd, cVirtualKeyEnd}};
		elements.push_back(prev);
	}
	if (nextPage)
	{
		Menu::NavElement next = {nextPage, {previousPage ? previousPage : first, back, back, last}, {cVirtualKeyEnd, cVirtualKeyEnd}};
		elements.push_back(next);
	}
	menu()->SetNavElements(back, true, &elements[0], elements.size());
}

void AngarFrame::SelectPlanet(int index)
{
	if (_planetIndex != index)
	{
		if (_planetPrevIndex != -1)
			SetDoorPos(_planets[_planetPrevIndex], 0.0f);

		_planetPrevIndex = _planetIndex;
		_planetIndex = index;
		_doorTime = 0.0f;

		Invalidate();
	}
}

void AngarFrame::SetDoorPos(PlanetBox& planet, float alpha)
{
	if (menu()->IsNetGame() && net()->isClient())
		alpha = 0.0f;

	float doorOffset = 16.0f * alpha;
	planet.doorDown->SetPos(D3DXVECTOR2(-1.0f, -4.0f + doorOffset));
	planet.doorUp->SetPos(D3DXVECTOR2(-1.0f, 4.0f - doorOffset));
}

void AngarFrame::ShowMessage(StringValue message, gui::Widget* sender, const D3DXVECTOR2& slotSize)
{
	D3DXVECTOR2 cellOffs = slotSize/2;
	cellOffs.y = -cellOffs.y;
	cellOffs.x = 0;

	menu()->ShowMessage(GetString(svWarning), GetString(message), GetString(svOk), sender->GetWorldPos() + cellOffs, gui::Widget::waBottom, 0.0f);
}

void AngarFrame::ShowAccept(const std::string& message, gui::Widget* sender, const D3DXVECTOR2& slotSize, lsl::Object* data)
{
	D3DXVECTOR2 cellOffs = slotSize/2;
	cellOffs.y = -cellOffs.y;
	cellOffs.x = 0;

	menu()->ShowAccept(message, GetString(svYes), GetString(svNo), (sender ? sender->GetWorldPos() : uiRoot()->GetVPSize()/2) + cellOffs, gui::Widget::waBottom, this, data);
}

void AngarFrame::OnShow(bool value)
{
	if (!value)
	{
		ShowHomePreview(NULL);
		menu()->UnregUser(this);
		menu()->UnregNavElements(_menuItems[miExit]);
		return;
	}

	const bool retry = menu()->GetRace()->CanRetryCampaignDebut();
	_menuItems[miDebutRetry]->SetVisible(retry);
	_menuItems[miDebutRetry]->SetEnabled(retry);
	_planetIndex = -1;
	_planetPrevIndex = -1;
	_doorTime = -1.0f;
	_page = 0;
	UpdatePlanets();

	if (HomeOnly() && !_planets.empty())
		_planetIndex = 0;
	else if (menu()->GetRace()->GetPlanetChampion())
	{
		const Planet* next = tournament().GetNextPlanet();
		for (size_t i = 0; next && i < _planets.size(); ++i)
			if (_planets[i].original == next)
			{
				_planetIndex = static_cast<int>(i);
				break;
			}
	}
	else if (UsesHomeCatalog())
	{
		// Preserve the original first boss and current campaign destination
		// after the initial gate, not a route to a preview-only home.
		for (size_t i = 0; i < _planets.size(); ++i)
			if (_planets[i].original == &tournament().GetCurPlanet())
			{
				_planetIndex = static_cast<int>(i);
				break;
			}
	}

	if (_planetIndex >= 0)
		_page = _planetIndex / cPlanetsPerPage;

	OnInvalidate();
	RegisterPlanetNavigation();
	if (_planetIndex >= 0)
	{
		auto& selected = _planets[_planetIndex];
		if (selected.slot->GetEnabled())
			selected.slot->SetFocused(true, true);
		else
			selected.viewport->SetFocused(true, true);
	}
	menu()->RegUser(this);
}

void AngarFrame::OnAdjustLayout(const D3DXVECTOR2& vpSize)
{
	_bottomPanelBg->SetPos(vpSize.x/2, vpSize.y - 20.0f);
	const float panelWidth = _bottomPanel->GetSize().x;
	const float panelHeight = _bottomPanel->GetSize().y;
	const float panelScale = UsesHomeCatalog()
		? std::min(1.0f, vpSize.x / (panelWidth + 132.0f)) : 1.0f;
	_bottomPanelBg->SetScale(panelScale, panelScale);
	const float arrowEdge = panelWidth * panelScale * 0.5f + 31.0f;
	const float arrowY = vpSize.y - 20.0f - panelHeight * panelScale * 0.5f;
	for (int i = 0; i < 2; ++i)
	{
		_pageButtons[i]->SetSize(D3DXVECTOR2(34.0f, 52.0f));
		_pageButtons[i]->SetSelSize(_pageButtons[i]->GetSize());
		_pageButtons[i]->SetPos(D3DXVECTOR2(vpSize.x * 0.5f + (i == 0 ? -arrowEdge : arrowEdge), arrowY));
	}
	_pageLabel->SetSize(D3DXVECTOR2(64.0f, 30.0f));
	_pageLabel->SetPos(D3DXVECTOR2(vpSize.x - 51.0f, 52.0f));
	_planetGrid->SetPos(D3DXVECTOR2(-_bottomPanel->GetSize().x/2 + 35.0f, -_bottomPanel->GetSize().y/2));
	_planetGridBg->SetPos(_planetGrid->GetPos() + D3DXVECTOR2(0.0f, -124.0f));

	if (_planetIndex != -1)
	{
		D3DXVECTOR2 pos = _planets[_planetIndex].slot->GetPos() + D3DXVECTOR2(0.0f, -37.0f) + _planetGridBg->GetPos();
		const float halfView = vpSize.x / (2.0f * panelScale);
		pos.x = lsl::ClampValue(pos.x, -halfView + _planetInfo->GetSize().x/2, halfView - _planetInfo->GetSize().x/2);
		_planetInfo->SetPos(pos);
	}
	_planetInfoClose->SetPos(D3DXVECTOR2(180.0f, -265.0f));
	_planetBoss->SetPos(D3DXVECTOR2(107.0f, -191.0f));

	_planetBossCar->SetPos(D3DXVECTOR2(107.0f, -78.0f));
	_planetBossCar->SetSize(D3DXVECTOR2(110.0f, 110.0f));
	_homePortrait->SetPos(D3DXVECTOR2(107.0f, -191.0f));
	_homePreviewCar->SetPos(D3DXVECTOR2(107.0f, -78.0f));
	_homePreviewCar->SetSize(_planetBossCar->GetSize());

	_labels[mlPlanetName]->SetPos(D3DXVECTOR2(0, -269.0f));
	_labels[mlBossName]->SetPos(D3DXVECTOR2(-60.0f, -238.0f));
	_labels[mlBossInfo]->SetPos(D3DXVECTOR2(-_planetInfo->GetSize().x/2 + 15, -222.0f));
	_labels[mlBossInfo]->SetSize(225.0f, 200.0f);

	for (int i = 0; i < cMenuItemEnd; ++i)
		_menuItems[i]->SetPos(D3DXVECTOR2(0.0f, 30.0f + i * (_menuItems[i]->GetSize().y + 10.0f)));
}

void AngarFrame::OnInvalidate()
{
	const int begin = _page * cPlanetsPerPage;
	const int end = begin + cPlanetsPerPage;
	const bool homeOnly = HomeOnly();
	const bool homeCatalog = UsesHomeCatalog();
	const bool paged = PageCount() > 1;
	_pageLabel->SetVisible(paged);
	if (paged)
		_pageLabel->SetText(lsl::StrFmt("%d / %d", _page + 1, PageCount()));
	_pageButtons[0]->SetVisible(paged);
	_pageButtons[1]->SetVisible(paged);
	menu()->SetButtonEnabled(_pageButtons[0], _page > 0);
	menu()->SetButtonEnabled(_pageButtons[1], _page + 1 < PageCount());

	for (int index = 0; index < static_cast<int>(_planets.size()); ++index)
	{
		auto& box = _planets[index];
		const bool onPage = index >= begin && index < end;
		const bool selected = index == _planetIndex;
		const bool canAct = CanActOnPlanet(box);
		const bool ownHome = box.home && box.home == player()->GetPilotProfile();
		box.viewport->SetVisible(onPage);
		box.caption->SetVisible(homeCatalog);
		box.status->SetVisible(homeCatalog);
		box.slot->SetVisible(onPage);
		box.viewport->SetStyle(selected ? gui::ViewPort3d::msAnim : gui::ViewPort3d::msMouseOverAnim);
		box.slot->SetEnabled(onPage && selected && canAct);
		if (!box.slot->GetEnabled())
			box.slot->SetFocused(false, true);
		SetDoorPos(box, selected && canAct ? 1.0f : 0.0f);

		if (box.home)
		{
			box.slot->SetText(canAct && selected ? "INICIAR ESTREIA" : "");
			box.status->SetText(!ownHome ? "TRANCADO" : canAct ? "ABERTO" : homeOnly ? "SEM PISTA" : "NATAL");
		}
		else
		{
			const Planet* planet = box.original;
			if (homeOnly || (homeCatalog && !canAct))
				box.slot->SetText(GetString(svClosed));
			else if (planet->GetState() == Planet::psOpen || (menu()->GetRace()->GetPlanetChampion()
				&& tournament().GetNextPlanet() == planet))
				box.slot->SetText(GetString(svOpen));
			else if (planet->GetState() == Planet::psClosed)
				box.slot->SetText(lsl::StrFmt(GetString(svRequestPoints).c_str(), planet->GetRequestPoints(planet->GetPass())));
			else if (planet->GetState() == Planet::psUnavailable)
				box.slot->SetText(GetString(menu()->IsCampaign() && tournament().GetNextPlanet() == planet
					? svUnavailableTitulA : svClosed));
			else if (planet->GetState() == Planet::psCompleted)
				box.slot->SetText(GetString(svCompleted));
			box.status->SetText(canAct ? GetString(svOpen) : "TRANCADO");
		}
	}
	_planetGrid->Reposition();
	_planetGridBg->Reposition();

	_planetInfo->SetVisible(_planetIndex >= begin && _planetIndex < end && _planetIndex < static_cast<int>(_planets.size()));
	if (!_planetInfo->GetVisible())
	{
		ShowHomePreview(NULL);
		return;
	}
	const PlanetBox& box = _planets[_planetIndex];
	ShowHomePreview(box.home);
	_labels[mlBossInfo]->SetSize(box.home ? 204.0f : 225.0f, 200.0f);
	// Original boss previews are read-only, independent of whether a race can be started.
	_planetBoss->SetVisible(false);
	_planetBossCar->SetVisible(false);
	if (box.home)
	{
		const bool ownHome = box.home == player()->GetPilotProfile();
		_labels[mlPlanetName]->SetText(HomePlanetName(*box.home));
		const bool canStart = ownHome && CanActOnPlanet(box);
		_labels[mlBossName]->SetText(!ownHome ? "TRANCADO" : canStart ? "ABERTO" : homeOnly ? "SEM PISTA" : "PLANETA NATAL");
		std::string details = ownHome ? "Planeta natal de\n" + box.home->name + "." : "Somente para consulta.";
		if (canStart)
			details += "\n\nCorrida de estreia";
		else if (ownHome && homeOnly)
			details += "\n\nPista de estreia indisponivel.";
		if (!_homePortrait->GetVisible())
			details += "\nRetrato indisponivel.";
		if (!_homePreview)
			details += "\nCarro 3D indisponivel.";
		_labels[mlBossInfo]->SetText(details);
	}
	else
	{
		Planet* planet = box.original;
		_labels[mlPlanetName]->SetText(GetString(planet->GetName()));
		_labels[mlBossName]->SetText(homeOnly ? "TRANCADO" : GetString(planet->GetBoss().name));
		_labels[mlBossInfo]->SetText(homeOnly ? "Somente para consulta." : GetString(planet->GetInfo()));
		const Planet::PlayerData& boss = planet->GetBoss();
		_planetBoss->GetMaterial().GetSampler().SetTex(boss.photo);
		if (boss.photo)
		{
			_planetBoss->SetSize(menu()->StretchImage(_planetBoss->GetMaterial(), D3DXVECTOR2(110.0f, 85.0f), true, false, true, false));
			_planetBoss->SetVisible(true);
		}
		auto* bossCar = boss.cars.empty() ? NULL : garage().FindCar(boss.cars.front().record);
		_raceMenu->CreateCar(_planetBossCar, bossCar, clrWhite, NULL);
		_planetBossCar->SetVisible(bossCar != NULL);
	}
}

bool AngarFrame::OnClick(gui::Widget* sender, const gui::MouseClick& mClick)
{
	for (int direction = 0; direction < 2; ++direction)
		if (sender == _pageButtons[direction])
		{
			ShowPage(_page + (direction == 0 ? -1 : 1));
			return true;
		}

	if (sender == _menuItems[miDebutRetry])
	{
		Race* race = menu()->GetRace();
		if (race->CanRetryCampaignDebut() && race->BeginCampaignDebut())
		{
			_raceMenu->SetState(RaceMenu::msMain);
			_raceMenu->QueueOfflineRaceStart();
		}
		return true;
	}

	if (sender == _menuItems[miExit])
	{
		if (menu()->GetRace()->GetPlanetChampion())
			ShowAccept(GetString(svYouReadyStayPlanet), NULL, NullVec2, &tournament().GetCurPlanet());
		else
			_raceMenu->SetState(RaceMenu::msMain);
		return true;
	}

	if (sender == _planetInfoClose)
	{
		SelectPlanet(-1);
		return true;
	}

	if (sender == menu()->GetAcceptSender())
	{
		if (menu()->GetAcceptResultYes())
		{
			Planet* planet = lsl::StaticCast<Planet*>(menu()->GetAcceptData());
			if (!planet || HomeOnly())
				return true;
			bool newPlanet = planet->GetState() == Planet::psClosed || planet->GetState() == Planet::psUnavailable;
			menu()->ChangePlanet(planet);

			if (newPlanet)
			{	
#ifndef _DEBUG
				if (!menu()->IsNetGame() && menu()->IsCampaign() && !menu()->GetDisableVideo())
				{
					const Language* lang = menu()->GetLanguageParam();
					if (lang && lang->charset == lcRussian)
						menu()->PlayMovie("Data\\Video\\" + planet->GetName() + ".avi");
					else
						menu()->PlayMovie("Data\\Video\\" + planet->GetName() + "_eng.avi");
				}
				else
#endif
				{
#ifdef STEAM_SERVICE
					if (steamService()->isInit() && menu()->IsCampaign())
						steamService()->steamStats()->UnlockAchievment(SteamStats::atWhereNoManHasGoneBefore);
#endif

					_raceMenu->SetState(RaceMenu::msMain);
				}
			}
			else
				_raceMenu->SetState(RaceMenu::msMain);
		}

		return true;
	}

	for (unsigned i = 0; i < _planets.size(); ++i)
	{
		const PlanetBox& planetBox = _planets[i];

		if (sender == planetBox.viewport)
		{
			if (UsesHomeCatalog() || _planetIndex != static_cast<int>(i))
				SelectPlanet(static_cast<int>(i));
			else
				SelectPlanet(-1);
			return true;
		}

		if (sender == planetBox.slot && static_cast<int>(i) == _planetIndex)
		{
			if (!CanActOnPlanet(planetBox))
				return true;

			if (planetBox.home)
			{
				if (menu()->GetRace()->BeginCampaignDebut(planetBox.home))
				{
					_raceMenu->SetState(RaceMenu::msMain);
					_raceMenu->QueueOfflineRaceStart();
				}
				return true;
			}

			Planet* planet = planetBox.original;
			Race* race = menu()->GetRace();
			const bool isCurrent = &tournament().GetCurPlanet() == planet;

			if (race->GetPlanetChampion())
			{
				if (isCurrent)
				{
					ShowAccept(GetString(svYouReadyStayPlanet), sender, sender->GetSize(), planet);
					return true;
				}
				else if (planet == tournament().GetNextPlanet())
				{
					ShowAccept(GetString(svYouReadyFlyPlanet), sender, sender->GetSize(), planet);
					return true;
				}
			}
			
			if (!menu()->IsCampaign() && planet->GetState() == Planet::psOpen)
			{
				menu()->ChangePlanet(planet);
				_raceMenu->SetState(RaceMenu::msMain);
			}
			else if (isCurrent)
				_raceMenu->SetState(RaceMenu::msMain);
			else
				ShowMessage(svHintCantFlyPlanet, sender, sender->GetSize());

			return true;
		}
	}

	return false;
}

void AngarFrame::OnFocusChanged(gui::Widget* sender)
{
	if (sender->IsFocused())
	{
		for (unsigned i = 0; i < _planets.size(); ++i)
		{
			PlanetBox planetBox = _planets[i]; 		

			if (sender == planetBox.viewport)
			{
				SelectPlanet(i);
				if (planetBox.slot->GetEnabled())
				{
					planetBox.viewport->SetFocused(false);
					planetBox.slot->SetFocused(true);
				}
				return;
			}
		}

		if (_menuItems[miExit] == sender)
			SelectPlanet(-1);
	}
}

void AngarFrame::OnProcessEvent(unsigned id, EventData* data)
{
	if (id == cVideoStopped)
	{
#ifdef STEAM_SERVICE
		if (steamService()->isInit() && menu()->IsCampaign())
			steamService()->steamStats()->UnlockAchievment(SteamStats::atWhereNoManHasGoneBefore);
#endif

		_raceMenu->SetState(RaceMenu::msMain);
	}
}

void AngarFrame::OnProgress(float deltaTime)
{
	if (_doorTime >= 0.0f)
	{
		float alpha = lsl::ClampValue(_doorTime / 0.25f, 0.0f, 1.0f);
		_doorTime += deltaTime;

		if (_planetIndex >= 0 && CanActOnPlanet(_planets[_planetIndex]))
			SetDoorPos(_planets[_planetIndex], alpha);
		if (_planetPrevIndex >= 0 && CanActOnPlanet(_planets[_planetPrevIndex]))
			SetDoorPos(_planets[_planetPrevIndex], 1.0f - alpha);

		if (alpha == 1.0f)
			_doorTime = -1.0f;
	}
}




AchievmentFrame::AchievmentFrame(Menu* menu, RaceMenu* raceMenu, gui::Widget* parent): MenuFrame(menu, parent), _raceMenu(raceMenu)
{
	const D3DXCOLOR color = D3DXCOLOR(0xFFFA5800);
	const D3DXCOLOR color2 = clrWhite;
	const StringValue menuItemsStr[cMenuItemEnd] = {svBack};

	StringValue strLabels[cLabelEnd] = {svNull, svRewards};
	std::string fontLabels[cLabelEnd] = {"Header", "Header"};
	gui::Text::HorAlign horLabels[cLabelEnd] = {gui::Text::haCenter, gui::Text::haCenter};
	gui::Text::VertAlign vertLabels[cLabelEnd] = {gui::Text::vaCenter, gui::Text::vaCenter};
	D3DXCOLOR colorLabels[cLabelEnd] = {color, color2};

	_bottomPanel = menu->CreatePlane(root(), this, "GUI\\achievmentBottomPanel.png", true, IdentityVec2, gui::Material::bmTransparency);	
	_bottomPanel->SetAlign(gui::Widget::waBottom);	
	_bottomPanel->GetMaterial().GetSampler().SetFiltering(graph::Sampler2d::sfLinear);

	_bg = menu->CreatePlane(root(), this, "GUI\\achievmentBg.dds", true, IdentityVec2, gui::Material::bmTransparency);
	_bg->SetAlign(gui::Widget::waCenter);
	_bg->SetAnchor(gui::Widget::waCenter);
	_bg->GetMaterial().GetSampler().SetFiltering(graph::Sampler2d::sfLinear);

	_panel = menu->CreatePlane(root(), this, "GUI\\achievmentPanel.png", true, IdentityVec2, gui::Material::bmTransparency);	
	_panel->GetMaterial().GetSampler().SetFiltering(graph::Sampler2d::sfLinear);
	_panel->SetAlign(gui::Widget::waTop);
	_panel->SetAnchor(gui::Widget::waTop);	

	for (int i = 0; i < cMenuItemEnd; ++i)
	{
		_menuItems[i] = _raceMenu->CreateMenuButton2(menuItemsStr[i], root(), color2, this);
		_menuItems[i]->SetAlign(gui::Widget::waLeftTop);
	}

	gui::Widget* labelsParent[cLabelEnd] = {_bottomPanel, _panel};
	for (int i = 0; i < cLabelEnd; ++i)
		_labels[i] = menu->CreateLabel(strLabels[i], labelsParent[i], fontLabels[i], NullVec2, horLabels[i], vertLabels[i], colorLabels[i]);
}

AchievmentFrame::~AchievmentFrame()
{
	menu()->UnregNavElements(_menuItems[miExit]);

	for (int i = 0; i < cMenuItemEnd; ++i)
		menu()->ReleaseWidget(_menuItems[i]);

	for (int i = 0; i < cLabelEnd; ++i)
		menu()->ReleaseWidget(_labels[i]);

	menu()->ReleaseWidget(_bottomPanel);
	menu()->ReleaseWidget(_panel);
	menu()->ReleaseWidget(_bg);
}

const AchievmentFrame::AchievmentBox* AchievmentFrame::AddAchievment(unsigned index, const std::string& lockImg, const std::string& img, const D3DXVECTOR2& pos, Achievment* model)
{
	LSL_ASSERT(model);

	AchievmentBox* box = index < _achievments.size() ? &_achievments[index] : NULL;;
	if (box == NULL)
	{
		AchievmentBox newBox;		
		newBox.image = menu()->CreatePlane(_panel, this, "", false, IdentityVec2, gui::Material::bmTransparency);
		newBox.image->GetMaterial().GetSampler().SetFiltering(graph::Sampler2d::sfLinear);

		newBox.price = menu()->CreateLabel(svNull, newBox.image, "Item", NullVec2, gui::Text::haCenter, gui::Text::vaCenter, D3DXCOLOR(0xFFC3C2C0));
		newBox.button = menu()->CreateMenuButton(svNull, "", "", "", newBox.image, this, IdentityVec2, gui::Button::bsSelAnim);		

		_achievments.push_back(newBox);
		box = &_achievments.back();
	}

	box->model = model;	

	box->image->SetData(model);	
	box->image->GetMaterial().GetSampler().SetTex(GetTexture(model->state() == Achievment::asOpened ? img : lockImg));
	box->image->SetSize(menu()->GetImageSize(box->image->GetMaterial()));
	box->image->SetPos(pos);

	box->button->SetData(model);
	box->button->SetEnabled(model->state() == Achievment::asUnlocked);

	box->price->SetVisible(model->state() == Achievment::asUnlocked);
	box->price->SetText(lsl::StrFmt("%d", model->price()));
	box->price->SetPos(D3DXVECTOR2(0.0f, box->image->GetSize().y/2 - 25.0f));

	if (model->state() == Achievment::asLocked)
		box->button->GetOrCreateFon()->GetSampler().SetTex(GetTexture("GUI\\closeBut.png"));
	else if (model->state() == Achievment::asUnlocked)
		box->button->GetOrCreateFon()->GetSampler().SetTex(GetTexture("GUI\\okBut.png"));
	else
		box->button->GetOrCreateFon()->GetSampler().SetTex(GetTexture("GUI\\okButSel.png"));
	
	box->button->GetFon()->GetSampler().SetFiltering(graph::Sampler2d::sfLinear);
	box->button->GetFon()->SetBlending(gui::Material::bmTransparency);
	box->button->SetSize(menu()->GetImageSize(*box->button->GetFon()));

	if (model->state() == Achievment::asUnlocked)
	{
		box->button->GetOrCreateSel()->GetSampler().SetTex(GetTexture("GUI\\okButSel.png"));
		box->button->GetOrCreateSel()->SetBlending(gui::Material::bmTransparency);
		box->button->GetSel()->GetSampler().SetFiltering(graph::Sampler2d::sfLinear);
		box->button->SetSelSize(menu()->GetImageSize(*box->button->GetSel()));
	}
	else
		box->button->SetSel(NULL);

	box->button->SetPos(box->image->GetSize()/2 - D3DXVECTOR2(15.0f, 25.0f));

	return box;
}

const AchievmentFrame::AchievmentBox* AchievmentFrame::GetAchievment(Achievment* model)
{
	for (Achievments::const_iterator iter = _achievments.begin(); iter != _achievments.end(); ++iter)
		if (iter->model == model)
			return &(*iter);
	return NULL;
}

void AchievmentFrame::UpdateAchievments()
{
	const std::string nameList[cMenuBoxEnd] = {AchievmentModel::cViper, AchievmentModel::cBuggi, AchievmentModel::cAirblade, AchievmentModel::cReflector, AchievmentModel::cDroid, AchievmentModel::cTankchetti, AchievmentModel::cPhaser, AchievmentModel::cMustang, AchievmentModel::cArmor4};
	const std::string lockImgList[cMenuBoxEnd] = {"GUI\\Rewards\\viperLock.png", "GUI\\Rewards\\buggiLock.png", "GUI\\Rewards\\airbladeLock.png", "GUI\\Rewards\\reflectorLock.png", "GUI\\Rewards\\droidLock.png", "GUI\\Rewards\\tankchettiLock.png", "GUI\\Rewards\\phaserLock.png", "GUI\\Rewards\\mustangLock.png", "GUI\\Rewards\\musicTrackLock.png"};
	const std::string imgList[cMenuBoxEnd] = {"GUI\\Rewards\\viper.png", "GUI\\Rewards\\buggi.png", "GUI\\Rewards\\airblade.png", "GUI\\Rewards\\reflector.png", "GUI\\Rewards\\droid.png", "GUI\\Rewards\\tankchetti.png", "GUI\\Rewards\\phaser.png", "GUI\\Rewards\\mustang.png", "GUI\\Rewards\\musicTrack.png"};
	const D3DXVECTOR2 posList[cMenuBoxEnd] = {D3DXVECTOR2(200.0f, 105.0f), D3DXVECTOR2(405.0f, 155.0f), D3DXVECTOR2(0.0f, 245.0f), D3DXVECTOR2(-190.0f, 125.0f), D3DXVECTOR2(-380.0f, 95.0f), D3DXVECTOR2(-325.0f, 265.0f), D3DXVECTOR2(-190.0f, 400.0f), D3DXVECTOR2(205.0f, 375.0f), D3DXVECTOR2(445.0f, 315.0f)};

	const Box sortBox[cMenuBoxEnd] = {mbMusicTrack, mbBuggi, mbViper, mbPhaser, mbMustang, mbAirblade, mbReflector, mbDroid, mbTankchetti};

	lsl::Vector<Menu::NavElement> navElements;
	unsigned count = 0;
	AchievmentBox achievments[cMenuBoxEnd];

	for (int i = 0; i < cMenuBoxEnd; ++i)
	{
		Box box = sortBox[i];
		Achievment* model = achievment().Get(nameList[box]);
		if (model)
		{
			achievments[box] = *AddAchievment(count++, lockImgList[box], imgList[box], posList[box] + D3DXVECTOR2(-30.0f, 0.0f), model);
		}
	}

	_labels[mlPoints]->SetText(GetString(svPoints) + " " + menu()->FormatCurrency(achievment().points()));

	{
		Menu::NavElement navElement = {achievments[mbPhaser].button, {achievments[mbTankchetti].button, achievments[mbMustang].button, achievments[mbAirblade].button, _menuItems[miExit]}, {cVirtualKeyEnd, cVirtualKeyEnd}};
		navElements.push_back(navElement);
	}
	{
		Menu::NavElement navElement = {achievments[mbMustang].button, {achievments[mbPhaser].button, achievments[mbMusicTrack].button, achievments[mbAirblade].button, _menuItems[miExit]}, {cVirtualKeyEnd, cVirtualKeyEnd}};
		navElements.push_back(navElement);
	}
	{
		Menu::NavElement navElement = {achievments[mbMusicTrack].button, {achievments[mbMustang].button, achievments[mbTankchetti].button, achievments[mbBuggi].button, _menuItems[miExit]}, {cVirtualKeyEnd, cVirtualKeyEnd}};
		navElements.push_back(navElement);
	}
	{
		Menu::NavElement navElement = {achievments[mbTankchetti].button, {achievments[mbMusicTrack].button, achievments[mbAirblade].button, achievments[mbDroid].button, achievments[mbPhaser].button}, {cVirtualKeyEnd, cVirtualKeyEnd}};
		navElements.push_back(navElement);
	}
	{
		Menu::NavElement navElement = {achievments[mbAirblade].button, {achievments[mbTankchetti].button, achievments[mbMusicTrack].button, achievments[mbReflector].button, achievments[mbPhaser].button}, {cVirtualKeyEnd, cVirtualKeyEnd}};
		navElements.push_back(navElement);
	}
	{
		Menu::NavElement navElement = {achievments[mbDroid].button, {achievments[mbBuggi].button, achievments[mbReflector].button, _menuItems[miExit], achievments[mbTankchetti].button}, {cVirtualKeyEnd, cVirtualKeyEnd}};
		navElements.push_back(navElement);
	}
	{
		Menu::NavElement navElement = {achievments[mbReflector].button, {achievments[mbDroid].button, achievments[mbViper].button, _menuItems[miExit], achievments[mbTankchetti].button}, {cVirtualKeyEnd, cVirtualKeyEnd}};
		navElements.push_back(navElement);
	}
	{
		Menu::NavElement navElement = {achievments[mbViper].button, {achievments[mbReflector].button, achievments[mbBuggi].button, _menuItems[miExit], achievments[mbAirblade].button}, {cVirtualKeyEnd, cVirtualKeyEnd}};
		navElements.push_back(navElement);
	}
	{
		Menu::NavElement navElement = {achievments[mbBuggi].button, {achievments[mbViper].button, achievments[mbDroid].button, _menuItems[miExit], achievments[mbMusicTrack].button}, {cVirtualKeyEnd, cVirtualKeyEnd}};
		navElements.push_back(navElement);
	}

	{
		Menu::NavElement navElement = {_menuItems[miExit], {NULL, NULL, achievments[mbPhaser].button, achievments[mbPhaser].button}, {vkBack, cVirtualKeyEnd}};
		navElements.push_back(navElement);
	}	

	menu()->SetNavElements(_menuItems[miExit], true, &navElements[0], navElements.size());
}

void AchievmentFrame::UpdateSelection(gui::Widget* sender, bool select)
{
	bool setSelection = false;

	for (Achievments::const_reverse_iterator iter = _achievments.rbegin(); iter != _achievments.rend(); ++iter)
	{
		if (iter->image->IsMouseEnter() && !setSelection)
		{
			iter->button->Select(true, false);
			setSelection = true;
		}
		else
		{
			iter->button->Select(false, false);
		}
	}
}

void AchievmentFrame::ShowMessage(StringValue message, gui::Widget* sender)
{
	menu()->ShowMessage(GetString(svWarning), GetString(message), GetString(svOk), uiRoot()->GetVPSize()/2, gui::Widget::waCenter, 0.0f);
}

void AchievmentFrame::ShowAccept(const std::string& message, gui::Widget* sender, Achievment* achievment)
{
	menu()->ShowAccept(message, GetString(svYes), GetString(svNo), uiRoot()->GetVPSize()/2, gui::Widget::waCenter, this, achievment);
}

void AchievmentFrame::OnShow(bool value)
{
	menu()->GetRace()->GetWorld()->GetGraph()->SetGUIMode(value);

	if (value)
	{
		UpdateAchievments();
	}
	else
	{
		menu()->CarSlotsChanged();
		menu()->UnregNavElements(_menuItems[miExit]);
	}
}

void AchievmentFrame::OnAdjustLayout(const D3DXVECTOR2& vpSize)
{
	_bottomPanel->SetPos(vpSize.x/2, vpSize.y - 80.0f);
	_bottomPanel->SetSize(vpSize.x, _bottomPanel->GetSize().y);

	_bg->SetSize(menu()->StretchImage(_bg->GetMaterial(), vpSize, true, true));

	float scale = std::min(vpSize.x/1090.0f, vpSize.y/720.0f);
	_panel->SetScale(scale, scale);

	_labels[mlPoints]->SetPos(D3DXVECTOR2(0, 40.0f));
	_labels[mlRewards]->SetPos(D3DXVECTOR2(0.0f, 555.0f));
	
	for (int i = 0; i < cMenuItemEnd; ++i)
		_menuItems[i]->SetPos(D3DXVECTOR2(0.0f, _bottomPanel->GetPos().y + 17.0f + i * (_menuItems[i]->GetSize().y + 10.0f)));
}

void AchievmentFrame::OnInvalidate()
{	
}

bool AchievmentFrame::OnClick(gui::Widget* sender, const gui::MouseClick& mClick)
{
	if (sender == _menuItems[miExit])
	{
		_raceMenu->SetState(RaceMenu::msMain);
		return true;
	}

	if (sender == menu()->GetAcceptSender() && menu()->GetAcceptResultYes())
	{
		Achievment* achievment = lsl::StaticCast<Achievment*>(menu()->GetAcceptData());
		if (achievment->Buy(player()))
			UpdateAchievments();
		else
			ShowMessage(svHintCantPoints, sender);
		return true;
	}
	
	const AchievmentBox* box = (sender->GetData() || sender->GetParent() && sender->GetParent()->GetData()) ? GetAchievment((Achievment*)sender->GetData()) : NULL;
	if (box)
	{
		if (box->model->state() == Achievment::asUnlocked)
			ShowAccept(GetString(svBuyReward), sender, box->model);
		return true;
	}	
	
	return false;
}

bool AchievmentFrame::OnMouseEnter(gui::Widget* sender, const gui::MouseMove& mMove)
{
	if (sender->GetData())
	{
		UpdateSelection(sender, true);

		/*const AchievmentBox* box = GetAchievment((Achievment*)sender->GetData());

		for (Achievments::const_iterator iter = _achievments.begin(); iter != _achievments.end(); ++iter)
			if (&(*iter) != box)
				iter->button->Select(false, false);

		if (box)
			box->button->Select(true, false);*/

		return false;
	}

	return false;
}

void AchievmentFrame::OnMouseLeave(gui::Widget* sender, bool wasReset)
{
	if (sender->GetData())
	{
		UpdateSelection(sender, false);

		/*const AchievmentBox* box = GetAchievment((Achievment*)sender->GetData());
		if (box)
			box->button->Select(false, false);
		return;*/
	}
}




class OwnedCarsFrame: public MenuFrame
{
public:
	OwnedCarsFrame(Menu* menu, RaceMenu* raceMenu, gui::Widget* parent)
		: MenuFrame(menu, parent), _raceMenu(raceMenu)
	{
		_title = menu->CreateLabel("GARAGEM", root(), "Header", NullVec2,
			gui::Text::haCenter, gui::Text::vaCenter, D3DXCOLOR(0xffffd84d));
		_carName = menu->CreateLabel("", root(), "ShopName", NullVec2,
			gui::Text::haCenter, gui::Text::vaCenter, clrWhite);
		_count = menu->CreateLabel("", root(), "Small", NullVec2,
			gui::Text::haCenter, gui::Text::vaCenter, D3DXCOLOR(0xfff2f2f2));
		_back = CreateButton("VOLTAR");
		_previous = CreateButton("<");
		_next = CreateButton(">");
	}

	~OwnedCarsFrame()
	{
		menu()->UnregNavElements(_back);
		root()->DeleteAllChildren();
	}

protected:
	void OnShow(bool value) override
	{
		if (value)
		{
			_cars.clear();
			_selected = 0;
			const MapObjRec* current = player()->GetCar().record;
			for (Garage::Car* car : garage().GetCars())
			{
				const MapObjRec* record = car->GetRecord();
				if (!record || player()->GetCampaignCarOffer(*record) != CampaignCarOwnership::Offer::Owned)
					continue;
				if (record == current)
					_selected = _cars.size();
				_cars.push_back(car);
			}
			_raceMenu->carFrame()->SetCamStyle(CarFrame::csCar, false);
		}
		else
		{
			_cars.clear();
		}

		Menu::NavElement elements[] = {
			{_back, {_previous, _next, _previous, _next}, {vkBack, cVirtualKeyEnd}},
			{_previous, {_back, _next, _back, _back}, {cVirtualKeyEnd, cVirtualKeyEnd}},
			{_next, {_previous, _back, _back, _back}, {cVirtualKeyEnd, cVirtualKeyEnd}}
		};
		menu()->SetNavElements(_back, value, elements, _cars.size() > 1 ? ARRAY_LENGTH(elements) : 1);
	}

	void OnInvalidate() override
	{
		Garage::Car* car = _cars.empty() ? NULL : _cars[_selected];
		_raceMenu->carFrame()->SetCar(car, player()->GetColor());
		_raceMenu->carFrame()->SetSlots(NULL, true);
		const bool browse = _cars.size() > 1;
		_previous->SetVisible(browse);
		_next->SetVisible(browse);
		if (!car)
		{
			_carName->SetText("NENHUM VEICULO ADQUIRIDO");
			_count->SetText("");
			return;
		}

		std::string name = car->GetRecord()->GetName();
		for (char& c : name)
			if (c >= 'a' && c <= 'z')
				c = static_cast<char>(c - 'a' + 'A');
		_carName->SetText(name);
		_count->SetText(lsl::StrFmt("%u / %u", static_cast<unsigned>(_selected + 1),
			static_cast<unsigned>(_cars.size())));
	}

	void OnAdjustLayout(const D3DXVECTOR2& vpSize) override
	{
		const float scale = std::min(vpSize.x / 1280.0f, vpSize.y / 720.0f);
		const auto place = [scale](gui::Widget* widget, float x, float y, float w, float h) {
			widget->SetPos(D3DXVECTOR2(x, y));
			widget->SetSize(D3DXVECTOR2(w * scale, h * scale));
		};
		const float center = vpSize.x * 0.5f;
		const float carLabelY = vpSize.y - 133.0f * scale;
		place(_title, center, 64.0f * scale, 340.0f, 48.0f);
		place(_carName, center, carLabelY, 310.0f, 48.0f);
		place(_count, center, carLabelY + 35.0f * scale, 128.0f, 30.0f);
		place(_previous, center - 183.0f * scale, carLabelY, 56.0f, 48.0f);
		place(_next, center + 183.0f * scale, carLabelY, 56.0f, 48.0f);
		place(_back, 111.0f * scale, vpSize.y - 86.0f * scale, 172.0f, 52.0f);
		_previous->SetSelSize(_previous->GetSize());
		_next->SetSelSize(_next->GetSize());
		_back->SetSelSize(_back->GetSize());
	}

	bool OnClick(gui::Widget* sender, const gui::MouseClick&) override
	{
		if (sender == _back)
		{
			_raceMenu->SetState(RaceMenu::msMain);
			return true;
		}
		if ((sender == _previous || sender == _next) && _cars.size() > 1)
		{
			const size_t count = _cars.size();
			_selected = (_selected + (sender == _next ? 1 : count - 1)) % count;
			Invalidate();
			return true;
		}
		return false;
	}

private:
	gui::Button* CreateButton(const char* text)
	{
		gui::Button* button = _raceMenu->CreateMenuButton2(svNull, root(), clrWhite, this);
		button->SetText(text);
		button->SetAnchor(gui::Widget::waNone);
		button->SetAlign(gui::Widget::waNone);
		return button;
	}

	RaceMenu* _raceMenu;
	std::vector<Garage::Car*> _cars;
	size_t _selected = 0;
	gui::Label* _title;
	gui::Label* _carName;
	gui::Label* _count;
	gui::Button* _back;
	gui::Button* _previous;
	gui::Button* _next;
};

RaceMainFrame::RaceMainFrame(Menu* menu, RaceMenu* raceMenu,
	gui::Widget* parent): MenuFrame(menu, parent), _raceMenu(raceMenu),
	_topHudBaseQa(NULL),
	_hudAtlasBaseQaEnabled(IsHudAtlasBaseQaEnabled()),
	_playerPhotoFrameQa(NULL),
	_playerCardAlphaQaEnabled(IsPlayerCardAlphaQaEnabled()),
	_bottomMenuInteracted(false)
{
	const D3DXCOLOR color1 = D3DXCOLOR(214.0f, 214.0f, 214.0f, 255.0f)/255.0f;
	const D3DXCOLOR color2 = D3DXCOLOR(214.0f, 184.0f, 164.0f, 255.0f)/255.0f;	
	const std::string menuItemsIcon[cMenuItemEnd] = {"GUI\\icoStart.png", "GUI\\icoWorkshop.png", "GUI\\icoGarage.png", "GUI\\icoSpace.png", "GUI\\icoAchivment.png", "GUI\\icoOptions.png", "GUI\\icoExit.png"};

	StringValue strLabels[cLabelEnd] = {svPlayer, svPassing, svTournament, svWeapons, svBossName, svNull, svPassInfo, svTournamentInfo};
	std::string fontLabels[cLabelEnd] = {"Small", "Small", "Small", "Small", "Small", "Item", "Small", "Small"};
	gui::Text::HorAlign horLabels[cLabelEnd] = {gui::Text::haCenter, gui::Text::haCenter, gui::Text::haCenter, gui::Text::haCenter, gui::Text::haCenter, gui::Text::haRight, gui::Text::haLeft, gui::Text::haLeft};
	gui::Text::VertAlign vertLabels[cLabelEnd] = {gui::Text::vaCenter, gui::Text::vaCenter, gui::Text::vaCenter, gui::Text::vaCenter, gui::Text::vaCenter, gui::Text::vaCenter, gui::Text::vaCenter, gui::Text::vaCenter};
	D3DXCOLOR colorLabels[cLabelEnd] = {color1, color1, color1, color1, color1, clrWhite, color2, color2};

	_topPanel = menu->CreatePlane(root(), this, "GUI\\topPanel.png", true);
	_topPanel->SetAnchor(gui::Widget::waTop);
	_topPanel->SetAlign(gui::Widget::waTop);
	// Keep the native parent and its children for their real data and events,
	// but retire the old panel texture.
	_topPanel->GetMaterial().SetBlending(gui::Material::bmTransparency);
	_topPanel->GetMaterial().SetAlpha(0.0f);
	const char* topFrameAssets[4] = {
		"player-frame.png", "championship-frame.png",
		"boss-frame.png", "boss-car-frame.png"
	};
	for (int i = 0; i < 4; ++i)
	{
		_topCardFrames[i] = menu->CreatePlane(root(), this,
			std::string(cHudTopFrameAssetRoot) + topFrameAssets[i], true,
			IdentityVec2, gui::Material::bmTransparency);
		_topCardFrames[i]->GetMaterial().GetSampler().SetFiltering(
			graph::BaseSampler::sfLinear);
		_topCardFrames[i]->SetVisible(!_hudAtlasBaseQaEnabled);
	}
	if (_hudAtlasBaseQaEnabled)
	{
		_topHudBaseQa = menu->CreatePlane(root(), NULL,
			std::string(cHudTopFrameAssetRoot) + cHudTopBaseAtlasQa,
			true, IdentityVec2, gui::Material::bmTransparency);
		_topHudBaseQa->GetMaterial().GetSampler().SetFiltering(
			graph::BaseSampler::sfLinear);
		_topHudBaseQa->SetVisible(true);
	}

	_bottomPanel = menu->CreatePlane(root(), this, "GUI\\bottomPanel.png", true, IdentityVec2, gui::Material::bmTransparency);
	_bottomPanel->SetAnchor(gui::Widget::waBottom);
	_bottomPanel->SetAlign(gui::Widget::waBottom);
	_bottomPanel->GetMaterial().SetAlpha(0.0f);
	_bottomMenuBacking = menu->CreatePlane(_bottomPanel, NULL, "", false,
		IdentityVec2, gui::Material::bmOpaque);
	_bottomMenuBacking->GetMaterial().SetColor(D3DXCOLOR(0.0f, 0.0f, 0.0f, 1.0f));
	_bottomMenuBacking->SetVisible(false);
	_bottomMenuFrame = menu->CreatePlane(_bottomPanel, NULL,
		std::string(cHudAlignedAssetRoot) + "racehub-reference-bottom.png", true,
		IdentityVec2, gui::Material::bmTransparency);
	_bottomMenuFrame->GetMaterial().GetSampler().SetFiltering(graph::BaseSampler::sfLinear);
	_bottomMenuFrame->SetVisible(true);

	_moneyBg = menu->CreatePlane(_bottomPanel, this, "GUI\\moneyBg.png", true, IdentityVec2, gui::Material::bmTransparency);
	_moneyBg->SetAlign(gui::Widget::waLeftBottom);
	// The old money strip is part of the legacy bottom HUD. Keep the widget
	// for its existing layout/chat measurements, but do not draw it behind
	// the replacement bottom-menu artwork.
	_moneyBg->SetVisible(false);

	_carStatCardFrame = menu->CreatePlane(_bottomPanel, NULL,
		cHudCarStatFramePath, true, IdentityVec2, gui::Material::bmTransparency);
	_carStatCardFrame->GetMaterial().GetSampler().SetFiltering(
		graph::BaseSampler::sfLinear);
	_carStatCardFrame->SetVisible(false); // The reference contains this panel.
	_stateBg = menu->CreateDummy(_bottomPanel, this);
	const std::string championIconPaths[3] = {
		"GUI\\RiffshotShop\\Top\\real_currency.png", std::string(cHudTopFrameAssetRoot) + "championship-division.png", std::string(cHudTopFrameAssetRoot) + "championship-races.png"
	};
	for (int i = 0; i < 3; ++i)
	{
		_championIcons[i] = menu->CreatePlane(root(), NULL,
			championIconPaths[i], true, IdentityVec2,
			gui::Material::bmTransparency);
		_championIcons[i]->GetMaterial().GetSampler().SetFiltering(
			graph::BaseSampler::sfLinear);
	}
	const char* championLabels[6] = {
		"DINHEIRO:", "DIVIS\xC3O:", "CORRIDAS:",
		"PONTUA\xC7\xC3O:", "NECESS\xC1RIA:", "ATUAL:"
	};
	for (int i = 0; i < 6; ++i)
	{
		_championLabels[i] = menu->CreateLabel(championLabels[i], root(),
			"Item", NullVec2, gui::Text::haLeft, gui::Text::vaCenter, color1);
		_championValues[i] = menu->CreateLabel("", root(), "Item", NullVec2,
			gui::Text::haRight, gui::Text::vaCenter,
			D3DXCOLOR(1.0f, 0.88f, 0.05f, 1.0f));
	}
	for (int i = 0; i < 3; ++i)
	{
		_carStatIcons[i] = menu->CreatePlane(_stateBg, NULL,
			std::string(cHudTopFrameAssetRoot) + cHudStatIcons[i],
			true, IdentityVec2, gui::Material::bmTransparency);
		_carStatIcons[i]->GetMaterial().GetSampler().SetFiltering(graph::BaseSampler::sfLinear);
		_carStatNames[i] = menu->CreateLabel(
			i == 0 ? "DANO" : i == 1 ? "ARMADURA" : "VELOCIDADE",
			_stateBg, "VerySmall", NullVec2, gui::Text::haLeft,
			gui::Text::vaCenter, clrWhite);
		_carStatValues[i] = menu->CreateLabel("", _stateBg, "ShopPerformanceValue",
			NullVec2, gui::Text::haCenter, gui::Text::vaCenter,
			D3DXCOLOR(1.0f, 0.85f, 0.05f, 1.0f));
		for (int segment = 0; segment < cHudStatSegmentsPerBar; ++segment)
		{
			_carStatTracks[i][segment] = menu->CreatePlane(_stateBg, NULL, "", false,
				IdentityVec2, gui::Material::bmOpaque);
			_carStatTracks[i][segment]->GetMaterial().SetColor(D3DXCOLOR(0xff16171a));
			_carStatTracks[i][segment]->SetVisible(segment == 0);
			_carStatBars[i][segment] = menu->CreateBar(_stateBg, NULL,
				std::string(cHudTopFrameAssetRoot) + cHudStatSegmentAssets[i],
				std::string(cHudTopFrameAssetRoot) + "car-selection-empty_segment.png");
			_carStatBars[i][segment]->GetBack().SetBlending(gui::Material::bmTransparency);
			_carStatBars[i][segment]->GetFront().SetAlpha(0.0f);
			_carStatBars[i][segment]->SetVisible(true);
			_carStatBars[i][segment]->SetProgress(0.0f);
		}

		_bossStatIcons[i] = menu->CreatePlane(root(), NULL,
			std::string(cHudTopFrameAssetRoot) + cHudStatIcons[i],
			true, IdentityVec2, gui::Material::bmTransparency);
		_bossStatIcons[i]->GetMaterial().GetSampler().SetFiltering(
			graph::BaseSampler::sfLinear);
		for (int segment = 0; segment < cHudStatSegmentsPerBar; ++segment)
		{
			_bossStatTracks[i][segment] = NULL;
			_bossStatBars[i][segment] = menu->CreateBar(root(), NULL,
				std::string(cHudTopFrameAssetRoot) + cHudStatSegmentAssets[i],
				std::string(cHudTopFrameAssetRoot) + "car-selection-empty_segment.png");
			_bossStatBars[i][segment]->GetBack().SetBlending(gui::Material::bmTransparency);
			_bossStatBars[i][segment]->GetFront().SetAlpha(0.0f);
			_bossStatBars[i][segment]->SetVisible(true);
			_bossStatBars[i][segment]->SetProgress(0.0f);
		}
	}

	_viewportCar = menu->CreateViewPort3d(root(), NULL, "", gui::ViewPort3d::msAnim);
	D3DXQUATERNION quat;
	D3DXQuaternionRotationAxis(&quat, &ZVector, D3DX_PI/2.0f);
	_viewportCar->SetRot3dSpeed(quat);

	_playerGrid = menu->CreateDummy(root(), NULL);

	for (int i = 0; i < 2; ++i)
	{
		_photoImages[i] = menu->CreatePlane(root(), NULL, "", true, IdentityVec2, gui::Material::bmTransparency);
		_photoImages[i]->GetMaterial().GetSampler().SetFiltering(graph::BaseSampler::sfLinear);
	}
	if (_playerCardAlphaQaEnabled)
	{
		_playerPhotoFrameQa = menu->CreatePlane(root(), NULL,
			std::string(cHudTopFrameAssetRoot) + cHudPlayerFrameAlphaQa,
			true, IdentityVec2, gui::Material::bmTransparency);
		_playerPhotoFrameQa->GetMaterial().GetSampler().SetFiltering(
			graph::BaseSampler::sfLinear);
		_playerPhotoFrameQa->SetVisible(false);
	}
	_bossPilotLabel = menu->CreateLabel("", root(), "Small", NullVec2,
		gui::Text::haCenter, gui::Text::vaCenter, color1);

	for (int i = 0; i < cMenuItemEnd; ++i)
	{
		_menuItems[i] = _raceMenu->CreateMenuButton(menuItemsIcon[i], _bottomPanel, this);
		_menuItems[i]->GetFon()->SetBlending(gui::Material::bmTransparency);
		_menuItems[i]->GetFon()->SetAlpha(0.0f);
		if (_menuItems[i]->GetSel())
		{
			_menuItems[i]->GetSel()->SetBlending(gui::Material::bmTransparency);
			_menuItems[i]->GetSel()->SetAlpha(0.0f);
		}
		if (_menuItems[i]->GetTextMaterial())
			_menuItems[i]->GetTextMaterial()->SetAlpha(0.0f);
		if (_menuItems[i]->GetTextSelMaterial())
			_menuItems[i]->GetTextSelMaterial()->SetAlpha(0.0f);
		for (gui::Widget::Children::const_iterator child = _menuItems[i]->GetChildren().begin();
			child != _menuItems[i]->GetChildren().end(); ++child)
		{
			gui::PlaneFon* childPlane = static_cast<gui::PlaneFon*>(*child);
			childPlane->GetMaterial().SetAlpha(0.0f);
			childPlane->SetVisible(false);
		}
		_bottomMenuButtons[i] = menu->CreatePlane(_bottomPanel, NULL, "", true,
			IdentityVec2, gui::Material::bmTransparency);
		_bottomMenuButtons[i]->GetMaterial().GetSampler().SetFiltering(graph::BaseSampler::sfLinear);
		_bottomMenuHoverGlow[i] = menu->CreatePlane(_bottomPanel, NULL,
			std::string(cHudAlignedAssetRoot) + "states\\" + cBottomMenuIds[i] + "-hover.png",
			true, IdentityVec2, gui::Material::bmTransparency);
		_bottomMenuHoverGlow[i]->GetMaterial().GetSampler().SetFiltering(graph::BaseSampler::sfLinear);
		_bottomMenuHoverGlow[i]->SetVisible(false);		_bottomMenuIcons[i] = menu->CreatePlane(_bottomPanel, NULL,
			std::string(cHudAlignedAssetRoot) + "icons\\" + cBottomMenuIds[i] + ".png",
			true, IdentityVec2, gui::Material::bmTransparency);
		_bottomMenuIcons[i]->GetMaterial().GetSampler().SetFiltering(graph::BaseSampler::sfLinear);
		_bottomMenuIcons[i]->SetVisible(true);
		_bottomMenuLabels[i] = menu->CreatePlane(_bottomPanel, NULL,
			std::string(cHudAlignedAssetRoot) + "labels\\" + cBottomMenuIds[i] + ".png",
			true, IdentityVec2, gui::Material::bmTransparency);
		_bottomMenuLabels[i]->GetMaterial().GetSampler().SetFiltering(graph::BaseSampler::sfLinear);
		_bottomMenuLabels[i]->SetVisible(true);
	}

	_startRaceAction = menu->CreateMenuButton(svNull, "", "", "", _bottomPanel,
		this, IdentityVec2, gui::Button::bsSimple, clrWhite);
	if (_startRaceAction->GetFon())
	{
		_startRaceAction->GetFon()->SetBlending(gui::Material::bmTransparency);
		_startRaceAction->GetFon()->SetAlpha(0.0f);
	}
	if (_startRaceAction->GetSel())
	{
		_startRaceAction->GetSel()->SetBlending(gui::Material::bmTransparency);
		_startRaceAction->GetSel()->SetAlpha(0.0f);
	}
	for (gui::Widget::Children::const_iterator child = _startRaceAction->GetChildren().begin();
		child != _startRaceAction->GetChildren().end(); ++child)
		static_cast<gui::PlaneFon*>(*child)->SetVisible(false);
	for (int i = 0; i < 4; ++i)
	{
		if (i == 1) continue;
		_bottomMenuActionStates[i] = menu->CreatePlane(_bottomPanel, NULL,
			std::string(cHudAlignedAssetRoot) + "states\\iniciar-corrida-"
				+ (i == 0 ? "idle" : i == 1 ? "hover" : i == 2 ? "pressed" : "disabled") + ".png",
			true, IdentityVec2, gui::Material::bmTransparency);
		_bottomMenuActionStates[i]->GetMaterial().GetSampler().SetFiltering(graph::BaseSampler::sfLinear);
		_bottomMenuActionStates[i]->SetVisible(false);
	}
	_bottomMenuActionContent = menu->CreatePlane(_bottomPanel, NULL,
		std::string(cHudAlignedAssetRoot) + "iniciar-corrida-content.png",
		true, IdentityVec2, gui::Material::bmTransparency);
	_bottomMenuActionContent->GetMaterial().GetSampler().SetFiltering(graph::BaseSampler::sfLinear);
	_bottomMenuActionContent->SetVisible(true);
	// Match the car arrows: same-size art pass, warmer highlight, no extra frame.
	_bottomMenuActionStates[1] = menu->CreatePlane(_bottomPanel, NULL,
		std::string(cHudAlignedAssetRoot) + "iniciar-corrida-content.png",
		true, IdentityVec2, gui::Material::bmTransparency);
	_bottomMenuActionStates[1]->GetMaterial().GetSampler().SetFiltering(graph::BaseSampler::sfLinear);
	_bottomMenuActionStates[1]->GetMaterial().SetColor(D3DXCOLOR(0xffffe6a3));
	_bottomMenuActionStates[1]->SetVisible(false);

	_ownedCarsAction = _raceMenu->CreateMenuButton2(svNull, root(), clrWhite, this);
	_ownedCarsAction->SetText("GARAGEM");
	_ownedCarsAction->SetAnchor(gui::Widget::waNone);
	_ownedCarsAction->SetAlign(gui::Widget::waNone);

	gui::Widget* labelsParent[cLabelEnd] = {
		root(), root(), root(), root(), root(),
		root(), root(), root()
	};
	for (int i = 0; i < cLabelEnd; ++i)
		_labels[i] = menu->CreateLabel(strLabels[i], labelsParent[i], fontLabels[i], NullVec2, horLabels[i], vertLabels[i], colorLabels[i]);
	_labels[mlPassing]->SetVisible(false);
	_labels[mlMoney]->SetVisible(false);
	_labels[mlPassInfo]->SetVisible(false);
	_labels[mlTournamentInfo]->SetVisible(false);

	_netInfo = menu->CreateLabel(svNull, root(), "Small", NullVec2, gui::Text::haLeft, gui::Text::vaTop);
	_netInfo->SetAlign(gui::Widget::waLeftTop);
	_netInfo->SetText("");
	UpdateBottomMenuVisuals();
}

RaceMainFrame::~RaceMainFrame()
{
	if (visible())
		menu()->ShowChat(false);

	menu()->UnregNavElements(_menuItems[miStartRace]);
	// MenuFrame releases the root, but its widget destructor only detaches children.
	// Release the HUD, including its 3D preview, while menu resources are alive.
	root()->DeleteAllChildren();
}

void RaceMainFrame::RaceRady(bool ready)
{
	net()->player()->RaceReady(ready);

	Invalidate();
}

RaceMainFrame::PlayerBox* RaceMainFrame::AddPlayer(NetPlayer* netPlayer, unsigned index)
{
	const D3DXCOLOR color1 = clrWhite;

	PlayerBox* box = index < _players.size() ? &_players[index] : NULL;
	if (box == NULL)
	{
		PlayerBox newBox;

		newBox.bgRoot = menu()->CreateDummy(_playerGrid, NULL);

		newBox.bg = menu()->CreatePlane(newBox.bgRoot, NULL, "GUI\\netPlayerFrame.png", true, IdentityVec2, gui::Material::bmTransparency);		

		newBox.photo = menu()->CreatePlane(newBox.bgRoot, NULL, "", false, IdentityVec2, gui::Material::bmTransparency);

		newBox.name = menu()->CreateLabel(svNull, newBox.bgRoot, "VerySmall", NullVec2, gui::Text::haLeft, gui::Text::vaCenter, color1);
		newBox.name->SetAlign(gui::Widget::waLeft);

		newBox.readyLabel = menu()->CreateLabel(svNull, newBox.bgRoot, "VerySmall", NullVec2, gui::Text::haLeft, gui::Text::vaCenter, color1);
		newBox.readyLabel->SetAlign(gui::Widget::waLeft);

		newBox.kick = menu()->CreateMenuButton(svNull, "", "GUI\\netPlayerKick.png", "GUI\\netPlayerKickSel.png", newBox.bgRoot, this, IdentityVec2, gui::Button::bsSelAnim);		

		newBox.readyState = menu()->CreatePlane(newBox.bgRoot, NULL, "", false, IdentityVec2, gui::Material::bmTransparency);

		newBox.viewportCar = menu()->CreateViewPort3d(newBox.bgRoot, NULL, "", gui::ViewPort3d::msAnim);
		D3DXQUATERNION quat;
		D3DXQuaternionRotationAxis(&quat, &ZVector, D3DX_PI/2.0f);
		newBox.viewportCar->SetRot3dSpeed(quat);

		_players.push_back(newBox);
		box = &_players.back();
	}

	box->netPlayer = netPlayer;

	box->name->SetText(GetString(netPlayer->model()->GetName()));
	box->photo->GetMaterial().GetSampler().SetTex(netPlayer->model()->GetPhoto());
	box->kick->SetVisible(net()->isHost());

	if (box->netPlayer->ownerId() == net::cServerPlayer)
		box->readyLabel->SetText(GetString(svHostLabel));		
	else
		box->readyLabel->SetText(GetString(netPlayer->IsRaceReady() ? svReadyRace : svCancelReadyRace));		

	box->readyState->SetVisible(box->netPlayer->ownerId() != net::cServerPlayer);
	box->readyState->GetMaterial().GetSampler().SetTex(GetTexture(netPlayer->IsRaceReady() ? "GUI\\netPlayerReadyStateSel.png" : "GUI\\netPlayerReadyState.png"));

	_raceMenu->CreateCar(box->viewportCar, netPlayer->model());	

	return box;
}

void RaceMainFrame::AdjustPlayer(PlayerBox* box, bool invert)
{
	float dir = invert ? -1.0f : 1.0f;

	box->bg->SetRot(invert ? D3DX_PI : 0.0f);

	box->photo->SetSize(menu()->StretchImage(box->photo->GetMaterial(), D3DXVECTOR2(100.0f, 97.0f), true, false, true, false));
	box->photo->SetPos(D3DXVECTOR2(-60.0f * dir, 0.0f));

	box->name->SetPos(D3DXVECTOR2(0.0f * dir, -70.0f));
	box->name->SetAlign(gui::Widget::waCenter);
	box->name->SetHorAlign(gui::Text::haCenter);
	
	box->readyLabel->SetPos(D3DXVECTOR2(0.0f * dir, 68.0f));
	box->readyLabel->SetAlign(gui::Widget::waCenter);
	box->readyLabel->SetHorAlign(gui::Text::haCenter);

	box->readyState->SetSize(menu()->GetImageSize(box->readyState->GetMaterial()));
	box->readyState->SetPos(D3DXVECTOR2(128.0f * dir, 68.0f));	

	box->kick->SetPos(D3DXVECTOR2(128.0f * dir, -68.0f));

	box->viewportCar->SetSize(D3DXVECTOR2(130.0f, 130.0f));
	box->viewportCar->SetPos(D3DXVECTOR2(72.0f * dir, 0.0f));
}

void RaceMainFrame::UpdatePlayers()
{
	unsigned index = 0;

	for (NetGame::NetPlayers::const_iterator iter = net()->netOpponents().begin(); iter != net()->netOpponents().end(); ++iter, ++index)
	{
		AddPlayer(*iter, index);
	}

	if (index < _players.size())
	{
		for (unsigned i = index; i < _players.size(); ++i)
		{	
			menu()->ReleaseWidget(_players[i].bgRoot);
		}

		_players.erase(_players.begin() + index, _players.end());
	}	
}

void RaceMainFrame::OnShow(bool value)
{
	if (value)
		_raceMenu->carFrame()->SetCamStyle(CarFrame::csCar, false);

	menu()->ShowChat(value);

	//menu()->ActivateCtrlButtons(_menuItems, value);

	const bool campaign = menu()->IsCampaign();
	_ownedCarsAction->SetVisible(campaign);
	Menu::NavElement elements[] = {
		{_menuItems[miStartRace], {_menuItems[miExit], _menuItems[miWorkshop], campaign ? _ownedCarsAction : NULL, NULL}, {cVirtualKeyEnd, cVirtualKeyEnd}},
		{_menuItems[miWorkshop], {_menuItems[miStartRace], _menuItems[miGarage], NULL, NULL}, {cVirtualKeyEnd, cVirtualKeyEnd}},
		{_menuItems[miGarage], {_menuItems[miWorkshop], _menuItems[miSpace], NULL, NULL}, {cVirtualKeyEnd, cVirtualKeyEnd}},
		{_menuItems[miSpace], {_menuItems[miGarage], _menuItems[miAchivments], NULL, NULL}, {cVirtualKeyEnd, cVirtualKeyEnd}},
		{_menuItems[miAchivments], {_menuItems[miSpace], _menuItems[miOptions], NULL, NULL}, {cVirtualKeyEnd, cVirtualKeyEnd}},
		{_menuItems[miOptions], {_menuItems[miAchivments], _menuItems[miExit], NULL, NULL}, {cVirtualKeyEnd, cVirtualKeyEnd}},
		{_menuItems[miExit], {_menuItems[miOptions], _menuItems[miStartRace], NULL, NULL}, {cVirtualKeyEnd, cVirtualKeyEnd}},
		{_ownedCarsAction, {NULL, NULL, NULL, _menuItems[miStartRace]}, {cVirtualKeyEnd, cVirtualKeyEnd}}
	};

	menu()->SetNavElements(_menuItems[miStartRace], value, elements,
		ARRAY_LENGTH(elements) - (campaign ? 0 : 1));
}

void RaceMainFrame::UpdateCarStats()
{
	Garage::Car* currentCar = player()->GetCar().record ? garage().FindCar(player()->GetCar().record) : NULL;
	if (!currentCar)
	{
		for (int i = 0; i < 3; ++i)
		{
			SetHudStatProgress(_carStatBars[i], 0.0f, true);
			_carStatValues[i]->SetText("-");
		}
		return;
	}

	float damage = 0.0f;
	float maxDamage = 0.0f;
	const float damageFraction = garage().GetDamageSkill(
		currentCar, player(), damage, maxDamage);
	float armor = 0.0f;
	float maxArmor = 0.0f;
	const float armorFraction = garage().GetArmorSkill(
		currentCar, player(), armor, maxArmor);

	float currentSpeed = 0.0f;
	float maxSpeed = 0.0f;
	for (Garage::Cars::const_iterator iter = garage().GetCars().begin();
		iter != garage().GetCars().end(); ++iter)
	{
		const float candidate =
			garage().GetMobilitySkill(*iter, NULL, Player::stMotor, Garage::cUpgMaxLevel)
			+ garage().GetMobilitySkill(*iter, NULL, Player::stTruba, Garage::cUpgMaxLevel)
			+ garage().GetMobilitySkill(*iter, NULL, Player::stWheel, Garage::cUpgMaxLevel);
		maxSpeed = std::max(maxSpeed, candidate);
	}
	currentSpeed =
		garage().GetMobilitySkill(currentCar, player(), Player::stMotor, -1)
		+ garage().GetMobilitySkill(currentCar, player(), Player::stTruba, -1)
		+ garage().GetMobilitySkill(currentCar, player(), Player::stWheel, -1);
	const float speedFraction = maxSpeed > 0.0f
		? lsl::ClampValue(currentSpeed / maxSpeed, 0.0f, 1.0f) : 0.0f;
	float statFractions[3] = {
		maxDamage > 0.0f ? damageFraction : 0.0f,
		maxArmor > 0.0f ? armorFraction : 0.0f,
		speedFraction
	};
	const float statValues[3] = {
		damage, armor, speedFraction * 300.0f
	};
	const float statMaximums[3] = {
		maxDamage, maxArmor, maxSpeed > 0.0f ? 300.0f : 0.0f
	};
	for (int i = 0; i < 3; ++i)
	{
		SetHudStatProgress(_carStatBars[i], statFractions[i], true);
		_carStatValues[i]->SetText(statMaximums[i] > 0.0f
			? lsl::StrFmt("%0.0f", statValues[i])
			: "-");
	}
}

void RaceMainFrame::UpdateBossStats()
{
	Garage::Car* bossCar = NULL;
	Planet& bossPlanet = tournament().GetCurPlanet();
	if (!bossPlanet.GetBoss().cars.empty())
		bossCar = garage().FindCar(bossPlanet.GetBoss().cars.front().record);

	float damage = 0.0f;
	float maxDamage = 0.0f;
	float armor = 0.0f;
	float maxArmor = 0.0f;
	float speedFraction = 0.0f;
	float fractions[3] = {0.0f, 0.0f, 0.0f};
	if (bossCar)
	{
		fractions[0] = garage().GetDamageSkill(
			bossCar, NULL, damage, maxDamage);
		fractions[1] = garage().GetArmorSkill(
			bossCar, NULL, armor, maxArmor);
		speedFraction = garage().GetSpeedSkill(bossCar, NULL);
		fractions[2] = speedFraction;
		if (maxDamage <= 0.0f)
			fractions[0] = 0.0f;
		if (maxArmor <= 0.0f)
			fractions[1] = 0.0f;
	}
	for (int i = 0; i < 3; ++i)
	{
		SetHudStatProgress(_bossStatBars[i], fractions[i], true);
	}
}

void RaceMainFrame::UpdateBottomMenuVisuals()
{
	const bool stateMatrixTest = IsHudStateMatrixTestEnabled();
	const double now = std::chrono::duration<double>(
		std::chrono::steady_clock::now().time_since_epoch()).count();
	const float elapsed = lsl::ClampValue(float(now - _bottomMenuHoverTime), 0.0f, 0.05f);
	_bottomMenuHoverTime = now;
	for (int i = 0; i < cMenuItemEnd; ++i)
	{
		bool enabled = _menuItems[i]->GetEnabled();
		bool pressed = _menuItems[i]->IsMouseDown();
		bool selected = _menuItems[i]->IsSelected();
		bool mouseOver = _menuItems[i]->IsMouseOver();
		bool focused = _menuItems[i]->IsFocused();

		// This visual-only matrix runs solely in the temporary HUD test match.
		// It never changes the native button state or gameplay/input rules.
		if (stateMatrixTest)
		{
			switch (i)
			{
			case 0: // selected + keyboard focus
				selected = true;
				focused = true;
				mouseOver = false;
				break;
			case 1: // focus alone must not become a persistent selection
				selected = false;
				focused = true;
				mouseOver = false;
				break;
			case 2: // pressed takes precedence over selection and hover
				selected = true;
				pressed = true;
				focused = true;
				break;
			case 3: // disabled takes precedence over every other state
				selected = true;
				enabled = false;
				pressed = true;
				focused = true;
				break;
			case 4: // selected without hover
				selected = true;
				break;
			case 5: // hover without selection
				selected = false;
				mouseOver = true;
				break;
			default:
				break;
			}
		}

		const bool hovered = mouseOver || focused;
		const char* state = BottomMenuVisualState(
			enabled, pressed, selected, false);
		float& hover = _bottomMenuHover[i];
		if (!enabled || pressed) hover = 0.0f;
		else if (stateMatrixTest) hover = hovered ? 1.0f : 0.0f;
		else hover = lsl::ClampValue(hover + elapsed * (hovered ? 7.0f : -5.0f), 0.0f, 1.0f);
		const float glow = hover * hover * (3.0f - 2.0f * hover);
		_bottomMenuHoverGlow[i]->SetVisible(glow > 0.0f);
		_bottomMenuHoverGlow[i]->GetMaterial().SetAlpha(glow);

		const std::string textureName = std::string(cHudAlignedAssetRoot)
			+ "states\\" + cBottomMenuIds[i] + "-" + state + ".png";
		gui::Material& stateMaterial = _bottomMenuButtons[i]->GetMaterial();
		stateMaterial.GetSampler().SetTex(menu()->GetTexture(textureName));
		stateMaterial.GetSampler().SetScale(D3DXVECTOR3(1.0f, 1.0f, 1.0f));
		stateMaterial.GetSampler().SetOffset(D3DXVECTOR3(0.0f, 0.0f, 0.0f));
		stateMaterial.SetBlending(gui::Material::bmTransparency);
		stateMaterial.SetColor(D3DXCOLOR(1.0f, 1.0f, 1.0f, 1.0f));

		// The native button remains enabled for its original input handler, but
		// its legacy background/selection/text must never tint the package art.
		if (_menuItems[i]->GetFon())
			_menuItems[i]->GetFon()->SetAlpha(0.0f);
		if (_menuItems[i]->GetSel())
			_menuItems[i]->GetSel()->SetAlpha(0.0f);
		if (_menuItems[i]->GetTextMaterial())
			_menuItems[i]->GetTextMaterial()->SetAlpha(0.0f);
		if (_menuItems[i]->GetTextSelMaterial())
			_menuItems[i]->GetTextSelMaterial()->SetAlpha(0.0f);
		const float contentAlpha = enabled ? 1.0f : 0.38f;
		_bottomMenuIcons[i]->GetMaterial().SetAlpha(contentAlpha);
		_bottomMenuLabels[i]->GetMaterial().SetAlpha(contentAlpha);
	}
	_startRaceAction->SetEnabled(_menuItems[miStartRace]->GetEnabled());
	if (_startRaceAction->GetFon())
		_startRaceAction->GetFon()->SetAlpha(0.0f);
	if (_startRaceAction->GetSel())
		_startRaceAction->GetSel()->SetAlpha(0.0f);
	const float actionAlpha = _startRaceAction->GetEnabled() ? 1.0f : 0.38f;
	_bottomMenuActionContent->GetMaterial().SetAlpha(actionAlpha);

	int actionState = 0;
	if (!_startRaceAction->GetEnabled())
		actionState = 3;
	else if (_startRaceAction->IsMouseDown())
		actionState = 2;
	else if (_startRaceAction->IsMouseOver() || _startRaceAction->IsFocused())
		actionState = 1;

	for (int i = 0; i < 4; ++i)
		_bottomMenuActionStates[i]->SetVisible(i == actionState || (i == 0 && actionState == 1));
}

void RaceMainFrame::OnAdjustLayout(const D3DXVECTOR2& vpSize)
{
	// The reference atlas has transparent edge padding. Inset the canvas
	// limits, not the artwork, and move all data with their frames.
	const float sideBleed = _topHudBaseQa ? 33.0f : 0.0f;
	// Compact each group without moving its labels or hit areas out of the frame.
	const float topFit = std::min(
		vpSize.x / (cHudReferenceWidth - 2.0f * sideBleed),
		vpSize.y / (cHudReferenceHeight - 2.0f * sideBleed));
	const float fullHudScale = topFit * ((220.0f * 0.79452f / 941.0f) * cHudReferenceHeight / 516.0f);
	const float shopFit = std::min(vpSize.x / 1670.0f, vpSize.y / 941.0f);
	const float contentWidth = 1670.0f * shopFit;
	const bool wholeAtlas = _hudAtlasBaseQaEnabled;
	// Align the default atlas by its visible border, not by its transparent padding.
	const float atlasUnitsPerPixel = cHudReferenceWidth / cHudTopBaseAtlasWidth;
	const float atlasSidePadding = 8.0f * atlasUnitsPerPixel;
	const float topScaleX = wholeAtlas
		? vpSize.x / (cHudReferenceWidth - 2.0f * atlasSidePadding)
		: vpSize.x / (3986.0f - 28.0f);
	const float topHudLeft = -28.0f * topScaleX;
	const float middleHudLeft = wholeAtlas ? -atlasSidePadding * topScaleX
		: (vpSize.x - cHudReferenceWidth * topScaleX) / 2.0f;
	const float rightHudLeft = vpSize.x - 3986.0f * topScaleX;
	const float topOriginY = wholeAtlas ? -7.0f * atlasUnitsPerPixel * fullHudScale : -38.0f * fullHudScale;
	const auto topHudPoint = [fullHudScale, topScaleX, topHudLeft, middleHudLeft, rightHudLeft,
		topOriginY, wholeAtlas](float x, float y) {
		const float origin = wholeAtlas ? middleHudLeft
			: (x < 1220.0f ? topHudLeft : (x < 2820.0f ? middleHudLeft : rightHudLeft));
		return D3DXVECTOR2(origin + x * topScaleX, topOriginY + y * fullHudScale);
	};
	const auto topHudSize = [fullHudScale, topScaleX](float width, float height) {
		return D3DXVECTOR2(width * topScaleX, height * fullHudScale);
	};
	const auto pixelAligned = [](const D3DXVECTOR2& p, const D3DXVECTOR2& size) {
		const float x = size.x * 0.5f, y = size.y * 0.5f;
		return D3DXVECTOR2(std::floor(p.x - x + 0.5f) + x, std::floor(p.y - y + 0.5f) + y);
	};
	// Width follows the full-width Race Hub reference; height follows Car Selection.
	const float shopFooterHeight = (941.0f - 689.0f) * shopFit;
	const float footerVisibleHeight = cBottomMenuCanvasHeight - cBottomMenuBottomBleed;
	const float menuScaleX = contentWidth / (cBottomMenuCanvasWidth - 2.0f * cBottomMenuSideBleed);
	const float menuScaleY = shopFooterHeight / footerVisibleHeight;
	const auto menuSize = [menuScaleX,menuScaleY](const D3DXVECTOR2& size) {
		return D3DXVECTOR2(size.x * menuScaleX, size.y * menuScaleY);
	};
	float bottomSafeInset = 0.0f;
#ifdef _WIN32
	World* world = menu()->GetGame()->GetWorld();
	if (world && world->GetGraph())
	{
		const auto& params = world->GetGraph()->GetEngine().GetParams();
		const HWND window = params.hDeviceWindow;
		if (params.Windowed && window)
		{
			RECT client = {};
			POINT origin = {};
			MONITORINFO monitor = {};
			monitor.cbSize = sizeof(monitor);
			if (::GetClientRect(window, &client) && client.bottom > 0
				&& ::ClientToScreen(window, &origin)
				&& ::GetMonitorInfo(::MonitorFromWindow(window, MONITOR_DEFAULTTONEAREST), &monitor))
			{
				const LONG visible = std::max(0L, std::min(client.bottom, monitor.rcWork.bottom - origin.y));
				bottomSafeInset = vpSize.y * static_cast<float>(client.bottom - visible) / client.bottom;
			}
		}
	}
#endif
	// The bleed remains part of the sprite; its visible edge stops above the taskbar.
	const float bottomBleed = cBottomMenuBottomBleed * menuScaleY - bottomSafeInset;
	const D3DXVECTOR2 garageActionSize(148.0f * shopFit, 44.0f * shopFit);
	_ownedCarsAction->SetSize(garageActionSize);
	_ownedCarsAction->SetSelSize(garageActionSize);
	_ownedCarsAction->SetPos(D3DXVECTOR2(94.0f * shopFit,
		vpSize.y - shopFooterHeight - bottomSafeInset - 30.0f * shopFit));
	const D3DXVECTOR2 hudSize(
		cBottomMenuCanvasWidth * menuScaleX,
		cBottomMenuCanvasHeight * menuScaleY);
	const auto canvasPoint = [menuScaleX, menuScaleY, hudSize, bottomBleed](float x, float y) {
		return D3DXVECTOR2(
			(x - cBottomMenuCanvasWidth / 2.0f) * menuScaleX,
			y * menuScaleY - hudSize.y + bottomBleed);
	};
	const HudRect statsPanelRect = {0.0f, 0.0f, 585.0f, cBottomMenuCanvasHeight};
	const float statsCanvasLeft = 1463.0f;
	const auto statsPoint = [menuScaleX, menuScaleY, statsPanelRect, hudSize](const HudRect& rect) {
		return D3DXVECTOR2(
			(rect.x + rect.width / 2.0f - statsPanelRect.width / 2.0f) * menuScaleX,
			(rect.y + rect.height / 2.0f) * menuScaleY - hudSize.y / 2.0f);
	};

	_moneyBg->SetPos(D3DXVECTOR2(-vpSize.x/2 - 1, -_bottomPanel->GetSize().y + 5));
	_bottomMenuFrame->SetSize(hudSize);
	_bottomMenuFrame->SetPos(D3DXVECTOR2(0.0f, bottomBleed - hudSize.y / 2.0f));
	_bottomPanel->SetSize(vpSize.x, cBottomMenuCanvasHeight);
	_carStatCardFrame->SetSize(D3DXVECTOR2(
		statsPanelRect.width * menuScaleX, 334.0f * menuScaleY));
	_carStatCardFrame->SetPos(canvasPoint(
		statsCanvasLeft + statsPanelRect.width / 2.0f,
		36.0f + 334.0f / 2.0f));
	_stateBg->SetSize(D3DXVECTOR2(statsPanelRect.width * menuScaleX,
		statsPanelRect.height * menuScaleY));
	_stateBg->SetPos(canvasPoint(statsCanvasLeft + statsPanelRect.width / 2.0f,
		cBottomMenuCanvasHeight / 2.0f));
	for (int i = 0; i < 3; ++i)
	{
		const HudRect iconRect = cHudStatIconRects[i];
		const HudRect labelRect = cHudStatLabelRects[i];
		const HudRect fillRect = cHudStatFillRects[i];
		const HudRect valueRect = cHudStatValueRects[i];
		_carStatIcons[i]->SetSize(D3DXVECTOR2(iconRect.width * menuScaleX,
			iconRect.height * menuScaleY));
		_carStatIcons[i]->SetPos(statsPoint(iconRect));
		_carStatNames[i]->SetSize(D3DXVECTOR2(labelRect.width * menuScaleX,
			labelRect.height * menuScaleY));
		_carStatNames[i]->SetPos(statsPoint(labelRect));
		const HudRect cleanTrack = {fillRect.x - 6.0f, fillRect.y - 3.0f, fillRect.width + 14.0f, fillRect.height + 7.0f};
		_carStatTracks[i][0]->SetSize(menuSize(D3DXVECTOR2(cleanTrack.width, cleanTrack.height)));
		_carStatTracks[i][0]->SetPos(statsPoint(cleanTrack));
		const float pitch = fillRect.width / cHudStatSegmentsPerBar;
		const float side = std::min(pitch - 3.0f, fillRect.height);
		for (int segment = 0; segment < cHudStatSegmentsPerBar; ++segment)
		{
			const HudRect cell = {fillRect.x + (segment + 0.5f) * pitch - side / 2.0f,
				fillRect.y + (fillRect.height - side) * 0.5f, side, side};
			_carStatBars[i][segment]->SetSize(menuSize(D3DXVECTOR2(side, side)));
			_carStatBars[i][segment]->SetPos(statsPoint(cell));
		}
		_carStatValues[i]->SetFont(menu()->GetFont(vpSize.x < 1500.0f ? "RaceHubStatValueCompact" : "RaceHubStatValue"));
		_carStatValues[i]->SetSize(D3DXVECTOR2(valueRect.width * menuScaleX,
			valueRect.height * menuScaleY));
		_carStatValues[i]->SetPos(statsPoint(valueRect));
	}

	_labels[mlPlayer]->SetText("JOGADOR");
	const std::string playerName = player()->GetName();
	const bool hasPlayerName = !playerName.empty() && playerName != "svNull";
	_labels[mlWeapons]->SetVisible(hasPlayerName);
	_labels[mlWeapons]->SetText(hasPlayerName
		? std::string("PILOTO: ") + playerName : "");
	const HudRect topLabelRects[cLabelEnd] = {
		{482,195,590,120}, {0,0,0,0}, {1490,134,1090,76},
		{482,327,590,82}, {3033,195,620,120}, {0,0,0,0},
		{0,0,0,0}, {0,0,0,0}
	};
	const char* titleFont = fullHudScale < 0.5f ? "Item" : "Header";
	const char* detailFont = fullHudScale < 0.5f ? "Small" : "Item";
	for (int i = 0; i < cLabelEnd; ++i)
	{
		_labels[i]->SetSize(topHudSize(
			topLabelRects[i].width, topLabelRects[i].height));
		_labels[i]->SetPos(topHudPoint(
			topLabelRects[i].x + topLabelRects[i].width / 2.0f,
			topLabelRects[i].y + topLabelRects[i].height / 2.0f));
	}
	_labels[mlPlayer]->SetFont(menu()->GetFont(titleFont));
	_labels[mlTournamet]->SetFont(menu()->GetFont(vpSize.x < 1200.0f ? "RaceHubChampionValueHD" : (vpSize.x < 1680.0f ? "VerySmallThink" : "RaceHubChampionTextFHD")));
	_labels[mlBoss]->SetFont(menu()->GetFont(titleFont));
	_labels[mlWeapons]->SetFont(menu()->GetFont(detailFont));
	_bossPilotLabel->SetFont(menu()->GetFont(detailFont));
	const HudRect championLabelRects[6] = {
		{1500,245,340,68}, {1500,320,340,68}, {1500,395,340,68},
		{2120,245,415,68}, {2120,320,390,68}, {2120,395,390,68}
	};
	const HudRect championValueRects[6] = {
		{1855,245,176,68}, {1855,320,176,68}, {1855,395,176,68},
		{2542,245,168,68}, {2542,320,168,68}, {2542,395,168,68}
	};
	const HudPoint championIconPoints[3] = {
		{1438,279}, {1438,354}, {1438,429}
	};
	for (int i = 0; i < 6; ++i)
	{
		_championLabels[i]->SetFont(menu()->GetFont(vpSize.x < 1200.0f ? "RaceHubChampionTextLow" : (vpSize.x < 1680.0f ? "VerySmallThink" : "RaceHubChampionTextFHD")));
		// Keep right-aligned values away from the divider and the frame edge.
		_championValues[i]->SetFont(menu()->GetFont(
			vpSize.x < 1200.0f ? "RaceHubChampionValueLow" : (vpSize.x < 1680.0f ? "RaceHubChampionValueHD" : "RaceHubChampionTextFHD")));
		_championLabels[i]->SetSize(topHudSize(championLabelRects[i].width,
			championLabelRects[i].height));
		_championLabels[i]->SetPos(topHudPoint(
			championLabelRects[i].x + championLabelRects[i].width / 2.0f,
			championLabelRects[i].y + championLabelRects[i].height / 2.0f));
		_championValues[i]->SetSize(topHudSize(championValueRects[i].width,
			championValueRects[i].height));
		_championValues[i]->SetPos(topHudPoint(
			championValueRects[i].x + championValueRects[i].width / 2.0f,
			championValueRects[i].y + championValueRects[i].height / 2.0f));
	}
	for (int i = 0; i < 3; ++i)
	{
		const D3DXVECTOR2 target = topHudSize(82.0f, 82.0f);
		const float iconSide = std::floor(std::min(target.x, target.y) + 0.5f);
		const D3DXVECTOR2 iconSize(iconSide, iconSide);
		const HudPoint offsets[3] = {{0.0f,0.0f},{-0.5f,-2.0f},{-0.5f,-1.0f}};
		D3DXVECTOR2 center = topHudPoint(championIconPoints[i].x, championIconPoints[i].y);
		center.x += offsets[i].x * iconSide / 96.0f;
		center.y += offsets[i].y * iconSide / 96.0f;
		_championIcons[i]->SetSize(iconSize);
		_championIcons[i]->SetPos(pixelAligned(center, iconSize));
	}
	_labels[mlBoss]->SetText("CHEFE");
	const HudRect topFrameRects[4] = {
		{28.0f, 38.0f, 1180.0f, 486.0f},
		{1238.0f, 38.0f, 1574.0f, 516.0f},
		{2830.0f, 38.0f, 1156.0f, 486.0f},
		{2830.0f, 548.0f, 1156.0f, 550.0f}
	};
	for (int i = 0; i < 4; ++i)
	{
		_topCardFrames[i]->SetSize(topHudSize(
			topFrameRects[i].width, topFrameRects[i].height));
		_topCardFrames[i]->SetPos(topHudPoint(
			topFrameRects[i].x + topFrameRects[i].width / 2.0f,
			topFrameRects[i].y + topFrameRects[i].height / 2.0f));
	}
	if (_playerPhotoFrameQa)
	{
		_playerPhotoFrameQa->SetSize(topHudSize(
			topFrameRects[0].width, topFrameRects[0].height));
		_playerPhotoFrameQa->SetPos(topHudPoint(
			topFrameRects[0].x + topFrameRects[0].width / 2.0f,
			topFrameRects[0].y + topFrameRects[0].height / 2.0f));
	}
	if (_topHudBaseQa)
	{
		const float atlasHeight = cHudReferenceWidth
			* cHudTopBaseAtlasHeight / cHudTopBaseAtlasWidth;
		_topHudBaseQa->SetSize(topHudSize(cHudReferenceWidth, atlasHeight));
		_topHudBaseQa->SetPos(topHudPoint(
			cHudReferenceWidth / 2.0f, atlasHeight / 2.0f));
	}

	for (int i = 0; i < cMenuItemEnd; ++i)
	{
		const HudRect hitRect = cHudButtonHitRects[i];
		const float cellCenterX = hitRect.x + hitRect.width / 2.0f;
		const float visibleContentHeight = cHudButtonIconVisibleHeight
			+ cHudButtonIconLabelGap + cHudButtonLabelVisibleHeight;
		const float visibleContentTop = hitRect.y
			+ (hitRect.height - visibleContentHeight) / 2.0f;
		_menuItems[i]->SetSize(D3DXVECTOR2(hitRect.width * menuScaleX,
			hitRect.height * menuScaleY));
		_menuItems[i]->SetPos(canvasPoint(hitRect.x + hitRect.width / 2.0f,
			hitRect.y + hitRect.height / 2.0f));
		const HudRect border = cHudButtonFramePixels[i];
		const float atlasX = cBottomMenuCanvasWidth / 1672.0f;
		const float atlasY = cBottomMenuCanvasHeight / 371.0f;
		const D3DXVECTOR2 center = canvasPoint(
			(border.x + border.width * 0.5f) * atlasX,
			(border.y + border.height * 0.5f) * atlasY);
		_bottomMenuButtons[i]->SetSize(menuSize(D3DXVECTOR2(
			(border.width + 10.0f) * atlasX, (border.height + 10.0f) * atlasY)));
		_bottomMenuButtons[i]->SetPos(center);
		_bottomMenuHoverGlow[i]->SetSize(_bottomMenuButtons[i]->GetSize());
		_bottomMenuHoverGlow[i]->SetPos(center);
		_bottomMenuIcons[i]->SetSize(menuSize(cHudButtonIconSize));
		_bottomMenuIcons[i]->SetPos(pixelAligned(canvasPoint(cellCenterX + cHudButtonIconSize.x / 2.0f - cHudFooterIconCenters[i].x,
			visibleContentTop + cHudButtonIconVisibleHeight / 2.0f - cHudFooterIconCenters[i].y
				+ cHudButtonIconSize.y / 2.0f), menuSize(cHudButtonIconSize)));
		_bottomMenuLabels[i]->SetSize(menuSize(cHudButtonLabelSize));
		_bottomMenuLabels[i]->SetPos(pixelAligned(canvasPoint(cellCenterX + cHudButtonLabelSize.x / 2.0f - cHudFooterLabelCenters[i].x,
			visibleContentTop + cHudButtonIconVisibleHeight
				+ cHudButtonIconLabelGap + cHudButtonLabelVisibleHeight / 2.0f - cHudFooterLabelCenters[i].y
				+ cHudButtonLabelSize.y / 2.0f), menuSize(cHudButtonLabelSize)));
	}
	_startRaceAction->SetSize(D3DXVECTOR2(
		cHudActionHitRect.width * menuScaleX, cHudActionHitRect.height * menuScaleY));
	_startRaceAction->SetPos(canvasPoint(
		cHudActionHitRect.x + cHudActionHitRect.width / 2.0f,
		cHudActionHitRect.y + cHudActionHitRect.height / 2.0f));
	_bottomMenuActionContent->SetSize(D3DXVECTOR2(
		cHudActionStateRect.width * menuScaleX,
		cHudActionStateRect.height * menuScaleY));
	_bottomMenuActionContent->SetPos(canvasPoint(
		cHudActionStateRect.x + cHudActionStateRect.width / 2.0f,
		cHudActionStateRect.y + cHudActionStateRect.height / 2.0f));
	for (int i = 0; i < 4; ++i)
	{
		_bottomMenuActionStates[i]->SetSize(D3DXVECTOR2(
			cHudActionStateRect.width * menuScaleX,
			cHudActionStateRect.height * menuScaleY));
		_bottomMenuActionStates[i]->SetPos(canvasPoint(
			cHudActionStateRect.x + cHudActionStateRect.width / 2.0f,
			cHudActionStateRect.y + cHudActionStateRect.height / 2.0f));
	}
	UpdateBottomMenuVisuals();

	if (menu()->IsCampaign() && !menu()->IsNetGame())
	{
		// The portrait ends before the two native text rows begin, at either
		// HUD aspect scale and clears the signed-off inner metal bevel.
		const D3DXVECTOR2 portraitLimit = topHudSize(270.0f, 324.0f);
		const float side = std::min(portraitLimit.x, portraitLimit.y);
		const D3DXVECTOR2 portraitSize(side, side);
		_photoImages[0]->SetSize(portraitSize);
		_photoImages[0]->SetPos(pixelAligned(topHudPoint(322.0f, 301.0f), portraitSize));
	}
	else
	{
		_photoImages[0]->SetSize(topHudSize(360.0f, 340.0f));
		_photoImages[0]->SetPos(topHudPoint(290.0f, 315.0f));
	}
	_photoImages[1]->SetSize(topHudSize(360.0f, 340.0f));
	_photoImages[1]->SetPos(topHudPoint(3825.0f, 315.0f));
	_bossPilotLabel->SetSize(topHudSize(620.0f, 82.0f));
	_bossPilotLabel->SetPos(topHudPoint(3343.0f, 368.0f));
	_viewportCar->SetSize(topHudSize(860.0f, 380.0f));
	_viewportCar->SetPos(topHudPoint(3475.0f, 850.0f));
	for (int i = 0; i < 3; ++i)
	{
		const float cardCenterX[] = {3069.0f, 3470.0f, 3868.0f};
		const float cardCenterY = 1234.0f;
		const float iconBox = 57.0f * std::min(topScaleX, fullHudScale);
		_bossStatIcons[i]->SetSize(D3DXVECTOR2(iconBox, iconBox));
		_bossStatIcons[i]->SetPos(topHudPoint(cardCenterX[i] - 105.0f, cardCenterY));
		const float pitch = 21.0f;
		const float side = 18.0f * std::min(topScaleX, fullHudScale);
		const D3DXVECTOR2 segmentSize(side, side);
		for (int segment = 0; segment < cHudStatSegmentsPerBar; ++segment)
		{
			const D3DXVECTOR2 segmentPos = topHudPoint(
				cardCenterX[i] - 62.0f + pitch * segment,
				cardCenterY);
			_bossStatBars[i][segment]->SetSize(segmentSize);
			_bossStatBars[i][segment]->SetPos(segmentPos);
		}
	}

	_netInfo->SetPos(20.0f, 20.0f);

	float leftSpace = vpSize.y - _topPanel->GetSize().y - _bottomPanel->GetSize().y - _stateBg->GetSize().y;
	for (int i = 0; i < (int)_players.size(); ++i)
	{
		D3DXVECTOR2 size = _players[i].bg->GetSize();
		float space = 25.0f;

		int leftCount = Floor<int>(leftSpace / (size.y + space * 0.5f));
		int col = std::min(i / leftCount, 1);
		int row = i - leftCount * col;

		AdjustPlayer(&_players[i], col > 0);
		_players[i].bgRoot->SetPos(D3DXVECTOR2(size.x/2 + 8.0f + col * (vpSize.x - size.x - 16.0f), size.y/2 + (size.y + space) * row));
	}
	_playerGrid->SetPos(D3DXVECTOR2(-1, _topPanel->GetSize().y + 30.0f));

	menu()->GetUserChat()->inputPos(D3DXVECTOR2(_moneyBg->GetSize().x + 10.0f, vpSize.y - _bottomPanel->GetSize().y - 10.0f));
	menu()->GetUserChat()->inputSize(D3DXVECTOR2(vpSize.x - _stateBg->GetSize().x - _moneyBg->GetSize().x, 300.0f));

	menu()->GetUserChat()->linesPos(D3DXVECTOR2(vpSize.x - 10.0f, _topPanel->GetSize().y));
	menu()->GetUserChat()->linesSize(D3DXVECTOR2(vpSize.x/3, vpSize.y - _topPanel->GetSize().y - _bottomPanel->GetSize().y - _moneyBg->GetSize().y));
}

void RaceMainFrame::OnInvalidate()
{
	if (net()->isStarted())
	{
		std::string text = "waiting for players...\n\n";

		for (NetGame::NetPlayers::const_iterator iter = net()->players().begin(); iter != net()->players().end(); ++iter)
		{
			NetPlayer* netPlayer = (*iter);
			text += lsl::StrFmt("player(%d) connected ready=%d car=%s\n", netPlayer->id(), (DWORD)netPlayer->IsRaceReady(), netPlayer->GetCar() ? GetString(netPlayer->GetCar()->GetName()).c_str() : "");
		}

		_netInfo->SetVisible(false);
		_netInfo->SetText(text);
	}
	else
	{
		_netInfo->SetVisible(false);		
	}

	for (int i = 0; i < cMenuItemEnd; ++i)
	{
		bool raceReady = net()->isStarted() && net()->isClient() && netPlayer()->IsRaceReady();

		if (i == miStartRace)
		{
			const bool debutPending = menu()->GetRace()->IsCampaignDebutPending();
			_menuItems[miStartRace]->Select(raceReady || debutPending, true);
			menu()->SetButtonEnabled(_menuItems[miStartRace], !debutPending);
		}
		else
		{
			menu()->SetButtonEnabled(_menuItems[i], !raceReady);
		}
	}

	const int points = menu()->GetRace()->GetTotalPoints();
	const int requiredPoints = tournament().GetCurPlanet().GetRequestPoints(
		tournament().GetCurPlanet().GetPass());
	const int division = tournament().GetCurPlanet().GetPass();
	const std::string divisionName = division <= 1 ? "B" : "A";
	const size_t totalRaces = menu()->IsCampaign()
		? tournament().GetCurPlanet().GetTracks().size()
		: tournament().GetCurPlanet().GetTrackList().size();
	const bool debutPending = menu()->GetRace()->IsCampaignDebutPending();
	_labels[mlTournamet]->SetText(debutPending
		? "CORRIDA DE ESTREIA"
		: std::string("CAMPEONATO - DIVISÃO ") + divisionName);
	_championValues[0]->SetText(menu()->FormatCurrency(player()->GetMoney()));
	_championValues[1]->SetText(debutPending ? "" : divisionName);
	_championValues[2]->SetText(debutPending
		? "AGUARDANDO"
		: lsl::StrFmt("%u DE %u",
			tournament().GetCurTrackIndex() + 1, static_cast<unsigned>(totalRaces)));
	_championValues[3]->SetText(""); // PONTUACAO is the section heading; ATUAL shows the value.
	_championValues[4]->SetText(debutPending ? "" : lsl::StrFmt("%d", requiredPoints));
	_championValues[5]->SetText(debutPending ? "" : lsl::StrFmt("%d", points));

	const std::string playerName = player()->GetName();
	const bool offlineCampaign = menu()->IsCampaign() && !menu()->IsNetGame();
	const PilotProfile* campaignPilot = offlineCampaign ? player()->GetPilotProfile() : NULL;
	graph::Tex2DResource* playerPortrait = campaignPilot
		? GetCampaignPilotPortrait(menu(), *campaignPilot) : player()->GetPhoto();
	const bool hasPlayerPhoto = !playerName.empty() && playerName != "svNull"
		&& playerPortrait != NULL;
	const bool usePlayerCardAlphaQa = _playerCardAlphaQaEnabled
		&& !_hudAtlasBaseQaEnabled
		&& hasPlayerPhoto;
	_photoImages[0]->SetVisible(hasPlayerPhoto);
	_photoImages[0]->GetMaterial().GetSampler().SetTex(hasPlayerPhoto ? playerPortrait : NULL);
	for (int i = 0; i < 4; ++i)
		_topCardFrames[i]->SetVisible(!_hudAtlasBaseQaEnabled
			&& !(i == 0 && usePlayerCardAlphaQa));
	if (_topHudBaseQa)
		_topHudBaseQa->SetVisible(_hudAtlasBaseQaEnabled);
	if (_playerPhotoFrameQa)
		_playerPhotoFrameQa->SetVisible(usePlayerCardAlphaQa);

	const Planet::PlayerData boss = tournament().GetCurPlanet().GetBoss();
	_photoImages[1]->SetVisible(!offlineCampaign && boss.photo != NULL);
	_photoImages[1]->GetMaterial().GetSampler().SetTex(offlineCampaign ? NULL : boss.photo);
	const std::string bossName = GetString(boss.name);
	const bool hasBossName = !bossName.empty() && bossName != "svNull";
	_bossPilotLabel->SetVisible(hasBossName);
	_bossPilotLabel->SetText(hasBossName ? std::string("PILOTO: ") + bossName : "");

	_raceMenu->carFrame()->SetCar(player()->GetCar().record, player()->GetColor());
	_raceMenu->carFrame()->SetSlots(player(), false);

	Planet& bossPlanet = tournament().GetCurPlanet();
	if (bossPlanet.GetBoss().cars.size() > 0)
		_raceMenu->CreateCar(_viewportCar, garage().FindCar(bossPlanet.GetBoss().cars.front().record), clrWhite, NULL);
	else
		_raceMenu->CreateCar(_viewportCar, NULL);

	UpdateCarStats();
	UpdateBossStats();

	UpdatePlayers();
}

bool RaceMainFrame::OnClick(gui::Widget* sender, const gui::MouseClick& mClick)
{
	if (sender == _ownedCarsAction && menu()->IsCampaign())
	{
		_raceMenu->SetState(RaceMenu::msOwnedCars);
		return true;
	}

	if (sender == menu()->GetAcceptSender())
	{
		if (menu()->GetAcceptResultYes())
			menu()->StartRace();
		return true;
	}

	if (sender == _startRaceAction)
	{
		const float scale = _bottomMenuFrame->GetSize().x / cBottomMenuCanvasWidth;
		const D3DXVECTOR2 local = _bottomPanel->WorldToLocalCoord(
			sender->LocalToWorldCoord(mClick.coord));
		const float canvasX = local.x / scale + cBottomMenuCanvasWidth / 2.0f;
		const float scaleY = _bottomMenuFrame->GetSize().y / cBottomMenuCanvasHeight;
		if (scaleY <= 0.0f) return false;
		const float canvasY = (local.y - _bottomMenuFrame->GetPos().y) / scaleY + cBottomMenuCanvasHeight / 2.0f;
		if (!HudPointInPolygon(canvasX, canvasY, cHudActionHitPolygon,
			ARRAY_LENGTH(cHudActionHitPolygon)))
			return true;
	}
	else
	{
		for (int i = 0; i < cMenuItemEnd; ++i)
		{
			if (sender != _menuItems[i])
				continue;
			const float scale = _bottomMenuFrame->GetSize().x / cBottomMenuCanvasWidth;
			const D3DXVECTOR2 local = _bottomPanel->WorldToLocalCoord(
				sender->LocalToWorldCoord(mClick.coord));
			const float canvasX = local.x / scale + cBottomMenuCanvasWidth / 2.0f;
			const float scaleY = _bottomMenuFrame->GetSize().y / cBottomMenuCanvasHeight;
			if (scaleY <= 0.0f) return false;
			const float canvasY = (local.y - _bottomMenuFrame->GetPos().y) / scaleY + cBottomMenuCanvasHeight / 2.0f;
			HudPoint hitPolygon[ARRAY_LENGTH(cHudButtonHitPolygonOffsets)];
			for (unsigned point = 0; point < ARRAY_LENGTH(cHudButtonHitPolygonOffsets); ++point)
			{
				hitPolygon[point].x = cHudButtonHitRects[i].x
					+ cHudButtonHitPolygonOffsets[point].x;
				hitPolygon[point].y = cHudButtonHitRects[i].y
					+ cHudButtonHitPolygonOffsets[point].y;
			}
			if (!HudPointInPolygon(canvasX, canvasY, hitPolygon,
				ARRAY_LENGTH(hitPolygon)))
				return true;
			break;
		}
	}

	if (sender == _menuItems[miStartRace] || sender == _startRaceAction)
	{
		if (menu()->GetRace()->IsCampaignDebutPending())
		{
			_raceMenu->SetState(RaceMenu::msAngar);
			return true;
		}

		if (menu()->IsNetGame())
		{
			if (net()->isHost())
			{
				if (net()->AllPlayersReady() && net()->netOpponents().size() > 0)
				{
					if (net()->race()->GetLeaverList().size() > 0)
						menu()->ShowAccept(GetString(svHintLeaversWillBeRemoved), GetString(svYes), GetString(svNo), uiRoot()->GetVPSize()/2, gui::Widget::waCenter, this);
					else
						menu()->StartRace();
				}
				else
					menu()->ShowMessage(GetString(svWarning), GetString(svHintPlayersIsNotReady), GetString(svOk), uiRoot()->GetVPSize()/2, gui::Widget::waCenter, 0.0f);
			}
			else
				RaceRady(!net()->player()->IsRaceReady());
		}
		else
			_raceMenu->QueueOfflineRaceStart();

		return true;
	}

	if (sender == _menuItems[miGarage])
	{
		_raceMenu->SetState(RaceMenu::msGarage);
		return true;
	}

	if (sender == _menuItems[miWorkshop])
	{
		_raceMenu->SetState(RaceMenu::msWorkshop);
		return true;
	}

	if (sender == _menuItems[miSpace])
	{
		_raceMenu->SetState(RaceMenu::msAngar);
		return true;
	}

	if (sender == _menuItems[miAchivments])
	{
		_raceMenu->SetState(RaceMenu::msAchievments);
		return true;
	}

	if (sender == _menuItems[miOptions])
	{
		menu()->ShowOptions(true);
		return true;
	}

	if (sender == _menuItems[miExit])
	{
		menu()->ExitMatch();
		return true;
	}

	for (Players::const_iterator iter = _players.begin(); iter != _players.end(); ++iter)
	{
		if (sender == iter->kick)
		{
			net()->DisconnectPlayer(iter->netPlayer);
			Invalidate();
			return true;
		}
	}

	return false;
}

void RaceMainFrame::OnReceiveCmd(const net::NetMessage& msg, const net::NetCmdHeader& header, const void* data, unsigned size)
{
	Invalidate();
}

void RaceMainFrame::OnConnectedPlayer(NetPlayer* sender)
{
	Invalidate();
}

void RaceMainFrame::OnDisconnectedPlayer(NetPlayer* sender)
{
	Invalidate();
}




RaceMenu::RaceMenu(Menu* menu, gui::Widget* parent, Player* player): _menu(menu), _state(msMain), _lastState(cStateEnd), _player(player)
{
	LSL_ASSERT(menu && _player);

	_player->AddRef();

	_root = _menu->GetGUI()->CreateDummy();
	_root->SetParent(parent);

	_carFrame = new CarFrame(menu, this, _root);
	_spaceshipFrame = new SpaceshipFrame(menu, this, _root);
	_mainFrame = new RaceMainFrame(menu, this, _root);
	_garageFrame = new GarageFrame(menu, this, _root);
	_ownedCarsFrame = new OwnedCarsFrame(menu, this, _root);
	_workshopFrame = new WorkshopFrame(menu, this, _root);	
	_gamers = new GamersFrame(menu, this, _root);
	_angarFrame = new AngarFrame(menu, this, _root);
	_achievmentFrame = new AchievmentFrame(menu, this, _root);

	ApplyState(_state);
	menu->GetRace()->GetWorld()->GetGraph()->BuildOctree();

	_menu->GetNet()->RegUser(this);
	_menu->GetGame()->RegUser(this);
}

RaceMenu::~RaceMenu()
{
	_menu->GetGame()->UnregUser(this);
	_menu->GetNet()->UnregUser(this);

	delete _achievmentFrame;
	delete _angarFrame;
	delete _gamers;
	delete _workshopFrame;
	delete _ownedCarsFrame;
	delete _garageFrame;
	delete _mainFrame;
	delete _spaceshipFrame;
	delete _carFrame;

	_menu->GetGUI()->ReleaseWidget(_root);

	_player->Release();
}

void RaceMenu::ApplyState(State state)
{
	bool carVisible = state == msMain || state == msGarage || state == msWorkshop || state == msOwnedCars;
	bool spaceshipVisible = state == msAngar;
	
	if (!carVisible)
		_carFrame->Show(false);
	if (!spaceshipVisible)
		_spaceshipFrame->Show(false);

	if (carVisible)
		_carFrame->Show(true);
	if (spaceshipVisible)
		_spaceshipFrame->Show(true);

	_mainFrame->Show(state == msMain);
	_garageFrame->Show(state == msGarage);
	_ownedCarsFrame->Show(state == msOwnedCars);
	_workshopFrame->Show(state == msWorkshop);
	_gamers->Show(state == msGamers);
	_angarFrame->Show(state == msAngar);
	_achievmentFrame->Show(state == msAchievments);
}

void RaceMenu::OnProcessEvent(unsigned id, EventData* data)
{
	if (_workshopFrame->visible())
		_workshopFrame->OnProcessEvent(id, data);

	if (id == cUpgradeMaxLevelChanged ||
		id == cWeaponMaxLevelChanged)
	{
		if (_mainFrame->visible())
			_mainFrame->Invalidate();
	}

	if (id == cRaceMenuInvalidate)
	{
		if (_mainFrame)
			_mainFrame->Invalidate();
		if (_garageFrame)
			_garageFrame->Invalidate();
		if (_workshopFrame)
			_workshopFrame->Invalidate();
		if (_gamers)
			_gamers->Invalidate();
		if (_angarFrame)
			_angarFrame->Invalidate();
		if (_achievmentFrame)
			_achievmentFrame->Invalidate();
	}
}

void RaceMenu::OnReceiveCmd(const net::NetMessage& msg, const net::NetCmdHeader& header, const void* data, unsigned size)
{
	if (_mainFrame->visible())
		_mainFrame->OnReceiveCmd(msg, header, data, size);
}

void RaceMenu::OnConnectedPlayer(NetPlayer* sender)
{
	if (_mainFrame->visible())
		_mainFrame->OnConnectedPlayer(sender);
}

void RaceMenu::OnDisconnectedPlayer(NetPlayer* sender)
{
	if (_mainFrame->visible())
		_mainFrame->OnDisconnectedPlayer(sender);
}

void RaceMenu::OnProcessNetEvent(unsigned id, NetEventData* data)
{
	if (_garageFrame->visible())
		_garageFrame->OnProcessNetEvent(id, data);
	if (_gamers->visible())
		_gamers->OnProcessNetEvent(id, data);

	if (id == cNetPlayerSetColor && data->failed)
	{
		_carFrame->SetCarColor(_menu->GetPlayer()->GetColor());
		_menu->ShowMessage(_menu->GetString(svWarning), _menu->GetString(svHintSetColorFailed), _menu->GetString(svOk), _menu->GetGUI()->GetVPSize()/2, gui::Widget::waCenter, 0.0f);
	}
}

gui::Button* RaceMenu::CreateMenuButton(const std::string& icon, gui::Widget* parent, gui::Widget::Event* guiEvent)
{
	gui::Button* button = _menu->CreateMenuButton(svNull, "", "GUI\\buttonBg1.png", "GUI\\buttonBgSel1.png", parent, guiEvent, IdentityVec2, gui::Button::bsSelAnim, clrWhite,  Menu::ssButton2);

	_menu->CreatePlane(button, NULL, icon, true, IdentityVec2, gui::Material::bmTransparency);

	return button;
}

gui::Button* RaceMenu::CreateMenuButton2(StringValue name, gui::Widget* parent, const D3DXCOLOR& textColor, gui::Widget::Event* guiEvent)
{	
	return _menu->CreateMenuButton(name, "Header", "GUI\\buttonBg2.png", "GUI\\buttonBgSel2.png", parent, guiEvent, IdentityVec2, gui::Button::bsSelAnim, textColor, Menu::ssButton1);
}

gui::Button* RaceMenu::CreateArrow(gui::Widget* parent, gui::Widget::Event* guiEvent)
{
	return _menu->CreateArrow(parent, guiEvent);
}

gui::Button* RaceMenu::CreateArrow2(gui::Widget* parent, gui::Widget::Event* guiEvent)
{
	return _menu->CreateMenuButton(svNull, "", "GUI\\arrow2.png", "GUI\\arrowSel2.png", parent, guiEvent, IdentityVec2, gui::Button::bsSelAnim);
}

gui::Button* RaceMenu::CreatePlusButton(gui::Widget* parent, gui::Widget::Event* guiEvent)
{
	return _menu->CreateMenuButton(svNull, "", "GUI\\chargeButton.png", "GUI\\chargeButtonSel.png", parent, guiEvent, IdentityVec2, gui::Button::bsSelAnim, clrWhite, Menu::ssButton3);
}

void RaceMenu::CreateCar(gui::ViewPort3d* viewport, Garage::Car* car, const D3DXCOLOR& color, Slot* slots[Player::cSlotTypeEnd])
{
	viewport->GetBox()->DeleteChildren();	

	if (car)
	{
		for (Garage::BodyMeshes::const_iterator iter = car->GetBodies().begin(); iter != car->GetBodies().end(); ++iter)
			if (iter->mesh)
			{
				gui::Mesh3d* body = _menu->CreateMesh3d(viewport, iter->mesh, iter->texture, iter->meshId);			
				if (iter->decal)
					body->GetMaterial()->GetSampler().SetColorMode(graph::Sampler2d::tmDecal);
				body->GetMaterial()->GetSampler().SetColor(color);
				body->GetMaterial()->GetSampler().SetFiltering(graph::BaseSampler::sfAnisotropic);			
			}			

		if (!car->GetWheels().empty() && car->GetWheel())
		{
			std::vector<D3DXVECTOR3> wheels;
			CarWheels::LoadPosTo(car->GetWheels(), wheels);
			static const char* const axelWheelV2Meshes[] = {
				"Car\\axelWheelFront.r3d", "Car\\axelWheelFrontRight.r3d",
				"Car\\axelWheelRear.r3d", "Car\\axelWheelRearRight.r3d"
			};
			bool axelWheelV2 = false;
			if (car->GetRecord() && car->GetRecord()->GetName() == "axel")
			{
				std::ifstream axlePositions("Data\\Car\\axelWheelV2Positions.txt");
				std::vector<D3DXVECTOR3> visualPositions(4);
				ComplexMeshLib& meshes = _menu->GetGame()->GetWorld()->GetResManager()->GetMeshLib();
				axelWheelV2 = !!axlePositions;
				for (unsigned i = 0; axelWheelV2 && i < 4; ++i)
				{
					D3DXVECTOR3& p = visualPositions[i];
					axelWheelV2 = meshes.Find(axelWheelV2Meshes[i]) &&
						!!(axlePositions >> p.x >> p.y >> p.z) &&
						std::isfinite(p.x) && std::isfinite(p.y) && std::isfinite(p.z);
				}
				if (axelWheelV2)
					wheels.swap(visualPositions);
			}
			for (unsigned i = 0; i < wheels.size(); ++i)
			{
				gui::Mesh3d* wheel = _menu->CreateMesh3d(viewport, axelWheelV2 ? _menu->GetMesh(axelWheelV2Meshes[i]) : car->GetWheel(), !car->GetBodies().empty() ? car->GetBodies().front().texture : 0);
				wheel->GetMaterial()->GetSampler().SetColorMode(graph::BaseSampler::tmReplace);
				wheel->GetMaterial()->GetSampler().SetFiltering(graph::BaseSampler::sfAnisotropic);
				wheel->SetPos(wheels[i]);
				if (wheels[i].y < 0 && !axelWheelV2)
				{
					wheel->SetScale(D3DXVECTOR3(1.0f, -1.0f, 1.0f));
					wheel->invertCullFace = true;
				}
			}
		}
	}

	if (car && slots)
	{
		for (int i = 0; i < Player::cSlotTypeEnd; ++i)
		{
			Player::SlotType type = Player::SlotType(i);

			Slot* slot = slots[i];
			Garage::PlaceSlot placeSlot = car->GetSlot(type);
			const Garage::PlaceItem* placeItem = placeSlot.FindItem(slot);

			if (slot && placeSlot.show && placeItem)
			{
				WeaponItem* wpn = slot->GetItem().IsWeaponItem();
				if (wpn != NULL && wpn->GetMapObj() == NULL)
					continue;

				D3DXVECTOR3 pos = placeSlot.pos + placeItem->offset;
				D3DXQUATERNION rot = placeItem ? placeItem->rot : NullQuaternion;

				gui::Mesh3d* carMesh = _menu->CreateMesh3d(viewport, slot->GetItem().GetMesh(), slot->GetItem().GetTexture());
				carMesh->GetMaterial()->GetSampler().SetFiltering(graph::BaseSampler::sfAnisotropic);
				carMesh->SetPos(pos);
				carMesh->SetRot(rot);
			}
		}
	}
}

void RaceMenu::CreateCar(gui::ViewPort3d* viewport, Player* player)
{
	Garage::Car* car = player && player->GetCar().record ? _menu->GetRace()->GetGarage().FindCar(player->GetCar().record) : NULL;

	Slot* slots[Player::cSlotTypeEnd];
	ZeroMemory(slots, sizeof(slots));

	if (player)
	{
		for (int i = 0; i < Player::cSlotTypeEnd; ++i)
		{
			Player::SlotType type = Player::SlotType(i);

			Record* record = player->GetSlot(type);
			slots[i] = _menu->GetRace()->GetWorkshop().FindSlot(record);
		}
	}

	CreateCar(viewport, car, player != NULL ? player->GetColor() : clrWhite, slots);
}

void RaceMenu::AdjustLayout(const D3DXVECTOR2& vpSize)
{
	_carFrame->AdjustLayout(vpSize);
	_spaceshipFrame->AdjustLayout(vpSize);
	_mainFrame->AdjustLayout(vpSize);
	_garageFrame->AdjustLayout(vpSize);
	_ownedCarsFrame->AdjustLayout(vpSize);
	_workshopFrame->AdjustLayout(vpSize);
	_gamers->AdjustLayout(vpSize);
	_angarFrame->AdjustLayout(vpSize);
	_achievmentFrame->AdjustLayout(vpSize);
}

void RaceMenu::Show(bool value)
{
	GetRoot()->SetVisible(value);
}

void RaceMenu::UpdateStats(Garage::Car* car, Player* player, gui::ProgressBar* armorBar, gui::ProgressBar* speedBar, gui::ProgressBar* damageBar, gui::Label* armorBarValue, gui::Label* damageBarValue, gui::Label* speedBarValue)
{
	float armor, maxArmor;
	float damage, maxDamage;

	armorBar->SetProgress(_menu->GetRace()->GetGarage().GetArmorSkill(car, player, armor, maxArmor));
	damageBar->SetProgress(_menu->GetRace()->GetGarage().GetDamageSkill(car, player, damage, maxDamage));
	speedBar->SetProgress(_menu->GetRace()->GetGarage().GetSpeedSkill(car, player));

	if (armorBarValue)
		armorBarValue->SetText(lsl::StrFmt("%0.0f/%0.0f", armor, maxArmor));
	if (damageBarValue)
		damageBarValue->SetText(lsl::StrFmt("%0.0f/%0.0f", damage, maxDamage));
	if (speedBarValue)
		speedBarValue->SetText(lsl::StrFmt("%0.0f/%0.0f", speedBar->GetProgress() * 300.0f, 300.0f));
}

void RaceMenu::OnProgress(float deltaTime)
{
	if (_menu->GetRace()->IsCampaignDebutPending()
		&& !_menu->GetRace()->IsCampaignDebutInProgress()
		&& _state == msMain && _lastState == cStateEnd)
	{
		_offlineRaceStartPending = false;
		SetState(msAngar);
		return;
	}

	// Do not tear down the Race Hub while the click is still being dispatched.
	if (_offlineRaceStartPending)
	{
		_offlineRaceStartPending = false;
		if (_state == msMain && _mainFrame->visible() && !_menu->IsNetGame())
		{
			_menu->StartRace();
			return;
		}
	}
	if (_mainFrame->visible())
		_mainFrame->UpdateBottomMenuVisuals();
	if (_carFrame->visible())
		_carFrame->OnProgress(deltaTime);
	if (_garageFrame && _garageFrame->visible())
		_garageFrame->OnProgress(deltaTime);
	if (_spaceshipFrame->visible())
		_spaceshipFrame->OnProgress(deltaTime);
	if (_angarFrame)
		_angarFrame->OnProgress(deltaTime);
	if (_gamers)
		_gamers->OnProgress(deltaTime);
}

Player* RaceMenu::GetPlayer()
{
	return _player;
}

gui::Widget* RaceMenu::GetRoot()
{
	return _root;
}

RaceMenu::State RaceMenu::GetState() const
{
	return _state;
}

void RaceMenu::SetState(State value)
{
	if (_state != value)
	{
		_lastState = _state;
		_state = value;
		ApplyState(_state);
	}
}

RaceMenu::State RaceMenu::GetLastState() const
{
	return _lastState;
}

CarFrame* RaceMenu::carFrame()
{
	return _carFrame;
}

SpaceshipFrame* RaceMenu::spaceshipFrame()
{
	return _spaceshipFrame;
}

void RaceMenu::GarageSwitchCar(int direction)
{
	if (_garageFrame)
		_garageFrame->SwitchCar(direction);
}

}

}

}
