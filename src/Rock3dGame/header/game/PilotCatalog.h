#pragma once

#include <string>
#include <vector>

namespace r3d
{

namespace game
{

enum PilotBonusType
{
	pbtSpeed = 0,
	pbtDamage,
	pbtArmor,
	cPilotBonusEnd
};

struct PilotBonus
{
	PilotBonus(): type(cPilotBonusEnd), value(0) {}
	PilotBonus(PilotBonusType mType, int mValue): type(mType), value(mValue) {}

	PilotBonusType type;
	int value;
};

struct PilotProfile
{
	std::string id;
	std::string name;
	std::string vehicleId; // Intencionalmente vazio até a apresentação de veículos da etapa 5.
	std::string originId;
	std::string skillTitle;
	std::string skillDescription;
	std::string skillVideoPath; // Reservado para o vídeo demonstrativo futuro.
	// Compatibility artwork for the existing interim menu only; no V1 asset is loaded.
	std::string legacyPlanetTexture;
	std::string legacyPortraitTexture;
	std::vector<std::string> legacyNameKeys;
	std::vector<int> legacyGamerIds;
	std::vector<PilotBonus> bonuses;
	int gamerId;
};

static const unsigned cPilotCatalogVersion = 3;

const std::vector<PilotProfile>& GetPilotCatalog();
const PilotProfile* FindPilotById(const std::string& id);
const PilotProfile* FindPilotByGamerId(int gamerId);
const PilotProfile* FindPilotByLegacyName(const std::string& nameKey);
int CanonicalPilotGamerId(int gamerId);
const char* GetPilotBonusLabel(PilotBonusType type);
std::string FormatPilotBonusText(const PilotProfile& pilot);
bool ValidatePilotCatalog(std::string& error);

}

}
