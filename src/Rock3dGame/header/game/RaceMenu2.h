#pragma once

#include "MenuSystem.h"

#include <string>
#include <vector>

namespace r3d
{

namespace graph
{
class Tex2DResource;
}

namespace game
{

struct PilotProfile;

namespace n
{

class RaceMenu;
class OwnedCarsFrame;
class PilotSkillVideoHost;
struct PilotPlanetScene;

// Share the campaign portrait asset and loading rules with the podium.
graph::Tex2DResource* GetCampaignPilotPortrait(Menu* menu, const PilotProfile& pilot,
	bool useSelectionFallback = true);

class CarFrame: public MenuFrame
{
public:
	enum CamStyle {csCar, csSlots, cCamStyleEnd};
private:
	RaceMenu* _raceMenu;
	Garage::Car* _car;
	CamStyle _camStyle;
	D3DXVECTOR3 _camLastPos;
	D3DXQUATERNION _camLastRot;

	MapObj* _garageMapObj;
	MapObj* _carMapObj;
	MapObj* _secretMapObj;
protected:
	virtual void OnShow(bool value);
public:
	CarFrame(Menu* menu, RaceMenu* raceMenu, gui::Widget* parent);
	virtual ~CarFrame();

	void OnProgress(float deltaTime);

	Garage::Car* GetCar();
	void SetCar(Garage::Car* value, const D3DXCOLOR& color, bool secret = false);
	void SetCar(MapObjRec* value, const D3DXCOLOR& color, bool secret = false);

	void AdjustRideHeightBody(int deltaCm);
	D3DXCOLOR GetCarColor();
	void SetCarColor(const D3DXCOLOR& value);

	void SetSlots(Player* player, bool includeDefSlots);

	void SetCamStyle(CamStyle value, bool instant);
};

class SpaceshipFrame: public MenuFrame
{
private:
	RaceMenu* _raceMenu;

	MapObj* _spaceMapObj;
	MapObj* _angarMapObj;
	float _redLampTime;
protected:
	virtual void OnShow(bool value);
public:
	SpaceshipFrame(Menu* menu, RaceMenu* raceMenu, gui::Widget* parent);
	virtual ~SpaceshipFrame();

	void OnProgress(float deltaTime);
};

class GarageFrame: public MenuFrame
{
private:
	enum MenuItem {miExit, miBuy, cMenuItemEnd};
	enum Label {mlHeader, mlCarName, mlCarInfo, mlPrice, cLabelEnd};

	struct CarData
	{
		CarData(): car(NULL), locked(false), revealIdentity(false) {}

		Garage::Car* car;
		bool locked;
		bool revealIdentity;
	};

	struct ColorSelectorVisual
	{
		ColorSelectorVisual(): button(NULL), tint(NULL), overlay(NULL),
			colorIndex(0), displaySlot(0), hovered(false), pressed(false),
			selectionAnimation(false), frameIndex(0), frameElapsed(0.0f) {}

		gui::Button* button;
		gui::PlaneFon* tint;
		gui::PlaneFon* overlay;
		unsigned colorIndex;
		unsigned displaySlot;
		bool hovered;
		bool pressed;
		bool selectionAnimation;
		unsigned frameIndex;
		float frameElapsed;
		std::string overlayPath;
	};

	struct ColorSelectorArrowVisual
	{
		ColorSelectorArrowVisual(): button(NULL), overlay(NULL), hovered(false),
			pressed(false), clickAnimation(false), frameIndex(0), frameElapsed(0.0f) {}

		gui::Button* button;
		gui::PlaneFon* overlay;
		bool hovered;
		bool pressed;
		bool clickAnimation;
		unsigned frameIndex;
		float frameElapsed;
		std::string overlayPath;
	};

	typedef std::list<CarData> Cars;
private:
	RaceMenu* _raceMenu;	
	int _lastCarIndex;
	Cars _cars;
	CarData _carData;

	gui::Button* _menuItems[cMenuItemEnd];
	gui::Label* _labels[cLabelEnd];

	gui::PlaneFon* _bottomPanel;
	gui::PlaneFon* _hudFrame;
	gui::PlaneFon* _topPanel;
	gui::PlaneFon* _leftPanel;
	gui::PlaneFon* _rightPanel;
	gui::PlaneFon* _headerBg;
	gui::Label* _balanceTitle;
	gui::PlaneFon* _balanceDivider;
	gui::Button* _shopCarArrows[2];
	gui::PlaneFon* _balanceIcon;
	gui::Label* _balanceValue;
	gui::PlaneFon* _priceIcon;
	gui::Label* _priceText;
	gui::PlaneFon* _priceStrike;
	gui::Label* _priceUnavailable;
	bool _shopMoneyLayoutPending = false;
	float _hudLayoutScale;
	float _topLayoutScale;
	gui::PlaneFon* _performanceCard;
	gui::PlaneFon* _performanceIcons[4];
	gui::Label* _performanceStaticLabels[4];
	gui::Label* _performanceLabels[3];
	enum { cPerformanceSegments = 10 };
	gui::ProgressBar* _performanceBars[3][cPerformanceSegments];

	gui::Button* _colorScrollUp;
	gui::Button* _colorScrollDown;
	gui::Grid* _colorGrid;
	unsigned _colorCarouselOffset;
	gui::Button* _rideHeightButtons[3];
	gui::Label* _rideHeightLabel;
	void UpdateRideHeightControls();
	float _colorSelectorLayoutScale;
	std::vector<ColorSelectorVisual> _colorSelectorVisuals;
	ColorSelectorArrowVisual _colorArrowVisuals[2];
	gui::PlaneFon* _colorEmptySlotOverlays[7];
	gui::Grid* _carGrid;

	gui::PlaneFon* AddCar(gui::Grid* grid, Garage::Car* car, bool locked, bool revealIdentity);
	void UpdateCarList(gui::Grid* grid);
	Cars::const_iterator FindCar(Garage::Car* car);
	void AdjustCarList();
	void SelectCar(const CarData& carData);
	void PrevCar();
	void NextCar();

	gui::Widget* AddColor(gui::Grid* grid, const D3DXCOLOR& color);
	void UpdateColorList();
	void RefreshColorList();
	void UpdateColorCarouselControls();
	void LayoutColorSelectorVisuals();
	void UpdateColorSelectorVisuals();
	void UpdateColorSelectorAnimations(float deltaTime);
	void SetColorSelectorOverlay(gui::PlaneFon* overlay, std::string& currentPath,
		const std::string& path);
	ColorSelectorVisual* FindColorSelectorVisual(gui::Widget* widget);
	bool IsColorSelectorSlotHit(const ColorSelectorVisual& visual,
		const D3DXVECTOR2& localPoint) const;
	void StartColorSelectionAnimation(ColorSelectorVisual& visual);
	void StartColorArrowAnimation(ColorSelectorArrowVisual& visual);
	void SelectColor(const D3DXCOLOR& value);
	CampaignCarOwnership::Offer SelectedOffer();
	void UpdateShopPriceText();
	void UpdateShopBalance();
	void UpdatePerformanceStats();

	void ShowMessage(StringValue message, gui::Widget* sender, const D3DXVECTOR2& slotSize);
	void ShowAccept(const std::string& message, gui::Widget* sender, const D3DXVECTOR2& slotSize);
protected:
	virtual void OnShow(bool value);
	virtual void OnAdjustLayout(const D3DXVECTOR2& vpSize);
	virtual void OnInvalidate();
	virtual bool OnClick(gui::Widget* sender, const gui::MouseClick& mClick);	
	virtual bool OnMouseEnter(gui::Widget* sender, const gui::MouseMove& mMove);
	virtual void OnMouseLeave(gui::Widget* sender, bool wasReset);
	virtual bool OnMouseOver(gui::Widget* sender, const gui::MouseMove& mMove);
	virtual bool OnMouseClick(gui::Widget* sender, const gui::MouseClick& mClick);
	virtual void OnFocusChanged(gui::Widget* sender);

	Garage::Car* car();
	D3DXCOLOR color();
public:
	GarageFrame(Menu* menu, RaceMenu* raceMenu, gui::Widget* parent);
	virtual ~GarageFrame();

	void SwitchCar(int direction);
	void OnProgress(float deltaTime);
	void OnProcessNetEvent(unsigned id, NetEventData* data);
};

class WorkshopFrame: public MenuFrame
{
private:
	enum MenuItem {miExit, cMenuItemEnd};
	enum Label {mlHeader, mlMoney, mlHint, cLabelEnd};

	struct SlotBox
	{
		int upLevel;
		bool selected;

		gui::PlaneFon* plane;
		gui::ViewPort3d* viewport;
		gui::Mesh3d* mesh3d;
		gui::Button* level;
		gui::PlaneFon* chargeBox;
		gui::ProgressBar* chargeBar;
		gui::Button* chargeButton;
		gui::PlaneFon* slotIcon;		
	};

	struct DragItem
	{
		gui::ViewPort3d* viewport;
		gui::Mesh3d* mesh3d;
		Slot* slot;
		Player::SlotType slotType;
		int chargeCount;
	};

	static constexpr int cUndefInfo = -1;
	static constexpr int cGoodInfo = 0;
	static constexpr int cSlotInfo = 1;	
private:
	RaceMenu* _raceMenu;
	int _goodScroll;
	DragItem _dragItem;
	SlotBox _slots[Player::cSlotTypeEnd];
	gui::Widget* _overGood;
	gui::Widget* _overGood2;
	int _infoId;
	int _numSelectedSlots;	

	gui::Button* _menuItems[cMenuItemEnd];
	gui::Label* _labels[cLabelEnd];

	gui::PlaneFon* _bottomPanel;
	gui::PlaneFon* _topPanel;
	gui::PlaneFon* _leftPanel;	
	gui::PlaneFon* _moneyBg;
	gui::PlaneFon* _stateBg;	
	gui::Grid* _goodGrid;
	gui::Button* _downArrow;
	gui::Button* _upArrow;	

	gui::ProgressBar* _speedBar;
	gui::ProgressBar* _armorBar;
	gui::ProgressBar* _damageBar;
	gui::ProgressBar* _speedBarBonus;
	gui::ProgressBar* _armorBarBonus;
	gui::ProgressBar* _damageBarBonus;
	gui::Label* _armorBarValue;
	gui::Label* _damageBarValue;
	gui::Label* _speedBarValue;

	gui::ViewPort3d* AddGood(Slot* slot, int index, int count);
	void UpdateGoods();
	void AdjustGood();
	void ScrollGood(int step);	

	void StartDrag(Slot* slot, Player::SlotType slotType, int chargeCount);
	bool StopDrag(bool dropOut, bool intoGood);
	void ResetDrag();
	bool IsDragItem();
	void UpdateDragPos(const D3DXVECTOR2& pos);

	void SetSlotActive(Player::SlotType type, bool active, bool enabled);
	void UpdateSlot(Player::SlotType type, Slot* slot);
	void UpdateSlots();
	bool UpgradeSlot(gui::Widget* sender, Player::SlotType type, int level);
	void SelectSlots(Slot* slot, bool select);
	void UpdateSelection();
	void SetOverGood(gui::Widget* value);
	void SetOverGood2(gui::Widget* value);

	void BuySlot(gui::Widget* sender, Slot* slot);
	void SellSlot(Slot* slot, bool sellDiscount, int chargeCount);
	void InstalSlot(Player::SlotType type, Slot* slot, int chargeCount);
	void UpdateMoney();

	void ShowInfo(Slot* slot, int cost, gui::Widget* sender, const D3DXVECTOR2& slotSize, int infoId);
	void ShowInfo(Slot* slot, gui::Widget* sender, const D3DXVECTOR2& slotSize, int infoId);
	void HideInfo(int infoId);
	bool UpdateSlotInfo(gui::Widget* sender, const SlotBox& slotBox, Slot* slot, Player::SlotType type);	

	void UpdateStats();
	void UpdateBonusStats(Player::SlotType type, Slot* slot);

	void ShowMessage(StringValue message, gui::Widget* sender, const D3DXVECTOR2& slotSize);
	void ShowAccept(const std::string& message, gui::Widget* sender, const D3DXVECTOR2& slotSize, Slot* slot);
protected:
	virtual void OnShow(bool value);
	virtual void OnAdjustLayout(const D3DXVECTOR2& vpSize);
	virtual void OnInvalidate();

	virtual bool OnClick(gui::Widget* sender, const gui::MouseClick& mClick);
	virtual bool OnMouseDown(gui::Widget* sender, const gui::MouseClick& mClick);
	virtual bool OnMouseMove(gui::Widget* sender, const gui::MouseMove& mMove);
	virtual bool OnMouseEnter(gui::Widget* sender, const gui::MouseMove& mMove);
	virtual void OnMouseLeave(gui::Widget* sender, bool wasReset);

	Garage::Car* car();
public:
	WorkshopFrame(Menu* menu, RaceMenu* raceMenu, gui::Widget* parent);
	virtual ~WorkshopFrame();

	void OnProcessEvent(unsigned id, EventData* data);
};

class GamersFrame: public MenuFrame, IGameUser
{
private:
	enum {cPilotCount = 9};
	enum {cPreviousArrow, cNextArrow, cArrowEnd};
	enum Label {mlPlayer, mlBonus1Value, mlBonus1Name, mlBonus2Value, mlBonus2Name, mlBonus3Value, mlBonus3Name, cLabelEnd};
private:
	RaceMenu* _raceMenu;
	int _pilotIndex;
	D3DXVECTOR2 _pilotNameplateBaseline;
	float _pilotNameplateLayoutScale;
	D3DXVECTOR2 _planetViewportCenter;
	float _planetViewportLayoutScale;
	D3DXVECTOR2 _vehicleViewportCenter;
	float _vehicleViewportLayoutScale;
	D3DXVECTOR2 _pilotSkillInfoBaseSize;
	bool _pilotSkillCardVisible;
	bool _selectHeroMouseOver;
	int _selectHeroAnimation;
	unsigned _selectHeroAnimationFrame;
	unsigned _selectHeroSequenceIndex;
	float _selectHeroAnimationElapsedMs;
	unsigned _pilotSkillGlowFrame;
	float _pilotSkillGlowElapsedMs;
	float _pilotSkillInfoPulseElapsedMs;
	bool _arrowMouseOver[cArrowEnd];
	int _arrowAnimation[cArrowEnd];
	unsigned _arrowAnimationFrame[cArrowEnd];
	unsigned _arrowSequenceIndex[cArrowEnd];
	float _arrowAnimationElapsedMs[cArrowEnd];
	D3DXVECTOR2 _arrowBaseSize[cArrowEnd];
	bool _exitPending;
	bool _confirmPending;
	float _confirmElapsed;
	int _confirmGamerId;

	gui::Label* _labels[cLabelEnd];
	gui::PlaneFon* _backgroundFill;
	gui::PlaneFon* _background;
	gui::PlaneFon* _portraitFrame;
	gui::PlaneFon* _pilotSkillIcon;
	gui::PlaneFon* _pilotSkillGlow;
	gui::PlaneFon* _pilotSkillInfoIcon;
	gui::PlaneFon* _pilotSkillCardBackground;
	gui::PlaneFon* _pilotSkillVideoPlane;
	gui::Label* _pilotSkillCardTitle;
	gui::Label* _pilotSkillCardDescriptionLabel;
	gui::Label* _pilotSkillCardDescription;
	PilotSkillVideoHost* _pilotSkillVideoHost;
	graph::Tex2DResource* _pilotSkillVideoTexture;
	unsigned _pilotSkillVideoTextureWidth;
	unsigned _pilotSkillVideoTextureHeight;
	bool _pilotSkillVideoFrameValid;
	std::string _pilotSkillVideoPath;
	std::vector<unsigned char> _pilotSkillVideoPixels;
	gui::PlaneFon* _portraitBackground;
	gui::PlaneFon* _portrait;
	gui::ViewPort3d* _planetViewport;
	gui::ViewPort3d* _vehicleViewport;
	PilotPlanetScene* _planetScenes[cPilotCount];
	PilotPlanetScene* _vehicleScenes[cPilotCount];
	gui::PlaneFon* _pilotNameplate;
	gui::PlaneFon* _playerLabel;
	gui::PlaneFon* _selectHeroArtwork;
	gui::PlaneFon* _arrowGlow[cArrowEnd];
	gui::Dummy* _previousButton;
	gui::Dummy* _nextButton;
	gui::Dummy* _confirmButton;
	gui::Dummy* _backButton;
	gui::Dummy* _pilotFocus[cPilotCount];

	void SelectPilot(int value);
	int GetNextPilotIndex(int sIndex);
	void ConfirmPilot();
	void CompletePilotConfirmation();
	void StartArrowPress(int arrow);
	void StartArrowAnimation(int arrow, int animation);
	void UpdateArrowAnimation(int arrow, float deltaTimeMs);
	void SetArrowFrame(int arrow, unsigned frame);
	void StartSelectHeroAnimation(int animation);
	void UpdateSelectHeroAnimation(float deltaTimeMs);
	void SetSelectHeroFrame(unsigned frame);
	void ResetSelectHeroAnimation();
	void SetPilotSkillGlowFrame(unsigned frame);
	void UpdatePilotSkillGlow(float deltaTimeMs);
	void UpdatePilotSkillInfoPulse(float deltaTimeMs);
	void SetPilotSkillCardVisible(bool visible);
	void UpdatePilotSkillVideo();
	void UploadPilotSkillVideoFrame();
	void LayoutPilotSkillVideo();
	void ResetPilotSkillVideoTexture();
	void LayoutPilotNameplate();
	void LayoutPilotPlanetViewport();
	void LayoutPilotVehicleViewport();
	PilotPlanetScene* CreatePilotPlanetScene(int pilotIndex, bool vehicle);
	void ActivatePilotPlanetScene(int pilotIndex);
protected:
	virtual void OnAdjustLayout(const D3DXVECTOR2& vpSize);
	virtual void OnShow(bool value);
	virtual void OnInvalidate();
	virtual bool OnClick(gui::Widget* sender, const gui::MouseClick& mClick);
	virtual bool OnMouseEnter(gui::Widget* sender, const gui::MouseMove& mMove);
	virtual bool OnMouseOver(gui::Widget* sender, const gui::MouseMove& mMove);
	virtual void OnMouseLeave(gui::Widget* sender, bool wasReset);
	virtual void OnFocusChanged(gui::Widget* sender);
public:
	GamersFrame(Menu* menu, RaceMenu* raceMenu, gui::Widget* parent);
	virtual ~GamersFrame();

	void OnProcessEvent(unsigned id, EventData* data);
	void OnProcessNetEvent(unsigned id, NetEventData* data);
	void OnProgress(float deltaTime);
};

class AngarFrame: public MenuFrame, IGameUser
{
private:
	enum MenuItem {miExit, miDebutRetry, cMenuItemEnd};
	enum Label {mlPlanetName, mlBossName, mlBossInfo, cLabelEnd};

	enum {cPlanetsPerPage = 6};

	struct PlanetBox
	{
		Planet* original = NULL;
		const PilotProfile* home = NULL;
		gui::ViewPort3d* viewport;
		gui::Label* caption;
		gui::Label* status;
		gui::Button* slot;
		gui::Dummy* slotClip;
		gui::PlaneFon* doorDown;
		gui::PlaneFon* doorUp;
	};
	typedef std::vector<PlanetBox> Planets;
private:
	RaceMenu* _raceMenu;	
	int _planetIndex;
	int _planetPrevIndex;
	float _doorTime;

	gui::Button* _menuItems[cMenuItemEnd];
	gui::Label* _labels[cLabelEnd];

	gui::Dummy* _bottomPanelBg;
	gui::PlaneFon* _bottomPanel;	
	gui::Grid* _planetGridBg;
	gui::Grid* _planetGrid;
	gui::PlaneFon* _planetInfo;
	gui::Button* _planetInfoClose;
	gui::PlaneFon* _planetBoss;	
	gui::ViewPort3d* _planetBossCar;
	gui::PlaneFon* _homePortrait;
	gui::ViewPort3d* _homePreviewCar;
	const PilotProfile* _homePreviewPilot = NULL;
	PilotPlanetScene* _homePreview = NULL;
	Planets _planets;

	void ShowHomePreview(const PilotProfile* pilot);

	int _page = 0;
	gui::Button* _pageButtons[2];
	gui::Label* _pageLabel;
	bool UsesHomeCatalog() const;
	bool HomeOnly() const;
	bool CanActOnPlanet(const PlanetBox& box) const;
	PlanetBox& AddPlanet(Planet* planet, const PilotProfile* home, int index);
	void UpdatePlanets();
	int PageCount() const;
	void ShowPage(int page);
	void RegisterPlanetNavigation();
	void SelectPlanet(int index);
	void SetDoorPos(PlanetBox& planet, float alpha);

	void ShowMessage(StringValue message, gui::Widget* sender, const D3DXVECTOR2& slotSize);
	void ShowAccept(const std::string& message, gui::Widget* sender, const D3DXVECTOR2& slotSize, lsl::Object* data);
protected:
	virtual void OnShow(bool value);
	virtual void OnAdjustLayout(const D3DXVECTOR2& vpSize);
	virtual void OnInvalidate();
	virtual bool OnClick(gui::Widget* sender, const gui::MouseClick& mClick);
	virtual void OnFocusChanged(gui::Widget* sender);
	virtual void OnProcessEvent(unsigned id, EventData* data);
public:
	AngarFrame(Menu* menu, RaceMenu* raceMenu, gui::Widget* parent);
	virtual ~AngarFrame();

	void OnProgress(float deltaTime);
};

class AchievmentFrame: public MenuFrame
{
private:
	enum MenuItem {miExit, cMenuItemEnd};
	enum Label {mlPoints, mlRewards, cLabelEnd};
	enum Box {mbViper, mbBuggi, mbAirblade, mbReflector, mbDroid, mbTankchetti, mbPhaser, mbMustang, mbMusicTrack, cMenuBoxEnd};

	struct AchievmentBox
	{
		gui::PlaneFon* image;
		gui::Label* price;
		gui::Button* button;

		Achievment* model;
	};

	typedef std::vector<AchievmentBox> Achievments;
private:
	RaceMenu* _raceMenu;	
	
	gui::Button* _menuItems[cMenuItemEnd];
	gui::Label* _labels[cLabelEnd];

	gui::PlaneFon* _bg;
	gui::PlaneFon* _bottomPanel;
	gui::PlaneFon* _panel;
	Achievments _achievments;

	const AchievmentBox* AddAchievment(unsigned index, const std::string& lockImg, const std::string& img, const D3DXVECTOR2& pos, Achievment* model);
	const AchievmentBox* GetAchievment(Achievment* model);
	void UpdateAchievments();
	void UpdateSelection(gui::Widget* sender, bool select);

	void ShowMessage(StringValue message, gui::Widget* sender);
	void ShowAccept(const std::string& message, gui::Widget* sender, Achievment* achievment);
protected:
	virtual void OnShow(bool value);
	virtual void OnAdjustLayout(const D3DXVECTOR2& vpSize);
	virtual void OnInvalidate();

	virtual bool OnClick(gui::Widget* sender, const gui::MouseClick& mClick);
	virtual bool OnMouseEnter(gui::Widget* sender, const gui::MouseMove& mMove);
	virtual void OnMouseLeave(gui::Widget* sender, bool wasReset);
public:
	AchievmentFrame(Menu* menu, RaceMenu* raceMenu, gui::Widget* parent);
	virtual ~AchievmentFrame();
};

class RaceMainFrame: public MenuFrame
{
private:
	enum MenuItem {miStartRace = 0, miWorkshop, miGarage, miSpace, miAchivments, miOptions, miExit, cMenuItemEnd};
	enum Label {mlPlayer = 0, mlPassing, mlTournamet, mlWeapons, mlBoss, mlMoney, mlPassInfo, mlTournamentInfo, cLabelEnd};	

	struct PlayerBox
	{
		gui::Dummy* bgRoot;
		gui::PlaneFon* bg;
		gui::PlaneFon* photo;
		gui::Label* name;
		gui::Label* readyLabel;
		gui::Button* kick;		
		gui::PlaneFon* readyState;
		gui::ViewPort3d* viewportCar;

		NetPlayer* netPlayer;
	};
	typedef lsl::Vector<PlayerBox> Players;
private:
	RaceMenu* _raceMenu;

	gui::Button* _menuItems[cMenuItemEnd];
	gui::Button* _startRaceAction;
	gui::Button* _ownedCarsAction;
	gui::Label* _labels[cLabelEnd];

	gui::PlaneFon* _bottomPanel;
	gui::PlaneFon* _bottomMenuBacking;
	gui::PlaneFon* _bottomMenuFrame;
	gui::PlaneFon* _bottomMenuButtons[cMenuItemEnd];
	gui::PlaneFon* _bottomMenuHoverGlow[cMenuItemEnd];
	float _bottomMenuHover[cMenuItemEnd] = {};
	double _bottomMenuHoverTime = 0.0;
	gui::PlaneFon* _bottomMenuIcons[cMenuItemEnd];
	gui::PlaneFon* _bottomMenuLabels[cMenuItemEnd];
	gui::PlaneFon* _bottomMenuActionStates[4];
	gui::PlaneFon* _bottomMenuActionContent;
	gui::PlaneFon* _topPanel;
	gui::PlaneFon* _topCardFrames[4];
	gui::PlaneFon* _topHudBaseQa;
	bool _hudAtlasBaseQaEnabled;
	gui::PlaneFon* _moneyBg;
	gui::PlaneFon* _carStatCardFrame;
	gui::Dummy* _stateBg;
	gui::PlaneFon* _championIcons[3];
	gui::Label* _championLabels[6];
	gui::Label* _championValues[6];
	gui::PlaneFon* _carStatIcons[3];
	gui::Label* _carStatNames[3];
	gui::Label* _carStatValues[3];
	gui::PlaneFon* _bossStatIcons[3];
	gui::Label* _bossPilotLabel;
	gui::PlaneFon* _photoImages[2];
	gui::PlaneFon* _playerPhotoFrameQa;
	bool _playerCardAlphaQaEnabled;
	gui::PlaneFon* _carStatTracks[3][10];
	gui::ProgressBar* _carStatBars[3][10];
	gui::PlaneFon* _bossStatTracks[3][10];
	gui::ProgressBar* _bossStatBars[3][10];
	gui::Label* _netInfo;

	gui::ViewPort3d* _viewportCar;
	gui::Dummy* _playerGrid;
	Players _players;
	bool _bottomMenuInteracted;

	void RaceRady(bool ready);	

	PlayerBox* AddPlayer(NetPlayer* netPlayer, unsigned index);
	void AdjustPlayer(PlayerBox* box, bool invert);
	void UpdatePlayers();
	void UpdateCarStats();
	void UpdateBossStats();
protected:	
	virtual void OnShow(bool value);
	virtual void OnAdjustLayout(const D3DXVECTOR2& vpSize);
	virtual void OnInvalidate();

	virtual bool OnClick(gui::Widget* sender, const gui::MouseClick& mClick);	
public:
	RaceMainFrame(Menu* menu, RaceMenu* raceMenu, gui::Widget* parent);
	virtual ~RaceMainFrame();
	void UpdateBottomMenuVisuals();

	void OnReceiveCmd(const net::NetMessage& msg, const net::NetCmdHeader& header, const void* data, unsigned size);
	void OnConnectedPlayer(NetPlayer* sender);
	void OnDisconnectedPlayer(NetPlayer* sender);
};

class RaceMenu: INetGameUser, gui::Widget::Event, IGameUser
{
public:
	enum State {msMain = 0, msGarage, msWorkshop, msGamers, msAngar, msAchievments, msOwnedCars, cStateEnd};
private:
	Menu* _menu;
	Player* _player;
	State _state;
	State _lastState;
	bool _offlineRaceStartPending = false;

	gui::Dummy* _root;

	CarFrame* _carFrame;
	SpaceshipFrame* _spaceshipFrame;
	RaceMainFrame* _mainFrame;
	GarageFrame* _garageFrame;
	OwnedCarsFrame* _ownedCarsFrame;
	WorkshopFrame* _workshopFrame;
	GamersFrame* _gamers;
	AngarFrame* _angarFrame;
	AchievmentFrame* _achievmentFrame;
	
	void ApplyState(State state);
protected:
	virtual void OnProcessEvent(unsigned id, EventData* data);
	virtual void OnReceiveCmd(const net::NetMessage& msg, const net::NetCmdHeader& header, const void* data, unsigned size);
	virtual void OnConnectedPlayer(NetPlayer* sender);
	virtual void OnDisconnectedPlayer(NetPlayer* sender);
	virtual void OnProcessNetEvent(unsigned id, NetEventData* data);
public:
	RaceMenu(Menu* menu, gui::Widget* parent, Player* player);
	virtual ~RaceMenu();

	gui::Button* CreateMenuButton(const std::string& icon, gui::Widget* parent, gui::Widget::Event* guiEvent);
	gui::Button* CreateMenuButton2(StringValue name, gui::Widget* parent, const D3DXCOLOR& textColor, gui::Widget::Event* guiEvent);
	gui::Button* CreateArrow(gui::Widget* parent, gui::Widget::Event* guiEvent);
	gui::Button* CreateArrow2(gui::Widget* parent, gui::Widget::Event* guiEvent);
	gui::Button* CreatePlusButton(gui::Widget* parent, gui::Widget::Event* guiEvent);
	void CreateCar(gui::ViewPort3d* viewport, Garage::Car* car, const D3DXCOLOR& color, Slot* slots[Player::cSlotTypeEnd]);
	void CreateCar(gui::ViewPort3d* viewport, Player* player);

	void AdjustLayout(const D3DXVECTOR2& vpSize);
	void Show(bool value);
	void UpdateStats(Garage::Car* car, Player* player, gui::ProgressBar* armorBar, gui::ProgressBar* speedBar, gui::ProgressBar* damageBar, gui::Label* armorBarValue, gui::Label* damageBarValue, gui::Label* speedBarValue);

	void OnProgress(float deltaTime);
	void QueueOfflineRaceStart() { _offlineRaceStartPending = true; }

	Player* GetPlayer();
	gui::Widget* GetRoot();
	
	State GetState() const;
	void SetState(State value);

	State GetLastState() const;

	CarFrame* carFrame();
	SpaceshipFrame* spaceshipFrame();

	void GarageSwitchCar(int direction);
};

}

}

}
