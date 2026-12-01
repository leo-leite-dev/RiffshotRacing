#include "stdafx.h"

#include "game/PilotCatalog.h"

#include <algorithm>
#include <set>

namespace r3d
{

namespace game
{

namespace
{

std::string ToGameText(const wchar_t* text)
{
	return lsl::ConvertStrWToA(lsl::stringW(text));
}

PilotProfile MakePilot(
	const char* id,
	int gamerId,
	const std::vector<int>& legacyGamerIds,
	const std::vector<std::string>& legacyNameKeys,
	const wchar_t* name,
	const char* originId,
	const char* legacyPlanetTexture,
	const char* legacyPortraitTexture,
	const std::vector<PilotBonus>& bonuses)
{
	PilotProfile profile;
	profile.id = id;
	profile.gamerId = gamerId;
	profile.legacyGamerIds = legacyGamerIds;
	profile.legacyNameKeys = legacyNameKeys;
	profile.name = ToGameText(name);
	profile.vehicleId.clear();
	profile.originId = originId;
	profile.legacyPlanetTexture = legacyPlanetTexture;
	profile.legacyPortraitTexture = legacyPortraitTexture;
	profile.bonuses = bonuses;
	return profile;
}

}

const std::vector<PilotProfile>& GetPilotCatalog()
{
	static const std::vector<PilotProfile> pilots = {
		MakePilot("axel-ryder", 10, {0}, {"svTyler", "scTyler"},
			L"AXEL RYDER", "voltaris",
			"GUI\\Planets\\garryPlanet.dds", "GUI\\Chars\\tyler.png",
			{PilotBonus(pbtDamage, 1), PilotBonus(pbtArmor, 1)}),

		MakePilot("neon-kira", 7, {}, {"svKristoph"},
			L"NEON KIRA", "nyra-7",
			"GUI\\Planets\\christophPlanet.dds", "GUI\\Chars\\kristoph.png",
			{PilotBonus(pbtDamage, 2)}),

		MakePilot("brok-thorn", 6, {}, {"scGarry"},
			L"BROK THORN", "thorgar",
			"GUI\\earth.dds", "GUI\\Chars\\gerry.png",
			{PilotBonus(pbtArmor, 2)}),

		MakePilot("leonard-lyon", 5, {}, {"scTarquin"},
			L"LEONARD LYON", "kaelith",
			"GUI\\Planets\\tarquinnPlanet.dds", "GUI\\Chars\\tarquin.png",
			{PilotBonus(pbtSpeed, 1), PilotBonus(pbtDamage, 1)}),

		MakePilot("rox-z7", 4, {}, {"scSnake"},
			L"ROX Z-7", "solkar",
			"GUI\\Planets\\snakePlanet.dds", "GUI\\Chars\\snake.png",
			{PilotBonus(pbtSpeed, 1), PilotBonus(pbtArmor, 1)}),

		MakePilot("vyra-noctis", 8, {}, {"scViolet"},
			L"VYRA NOCTIS", "noctis-prime",
			"GUI\\Planets\\violetPlanet.dds", "GUI\\Chars\\violet.png",
			{PilotBonus(pbtSpeed, 2)}),

		MakePilot("dagger-raven", 9, {}, {"scViper"},
			L"DAGGER RAVEN", "eclipsis",
			"GUI\\Planets\\viperPlanet.dds", "GUI\\Chars\\viper.png",
			{PilotBonus(pbtDamage, 1), PilotBonus(pbtArmor, 1), PilotBonus(pbtSpeed, 1)}),

		MakePilot("cyber-dragon", 11, {}, {},
			L"CYBER DRAGON", "drakoryn",
			"", "",
			{PilotBonus(pbtDamage, 1), PilotBonus(pbtArmor, 1)}),

		MakePilot("drax-mare", 12, {}, {},
			L"DRAX MARÉ", "tidaris",
			"", "",
			{PilotBonus(pbtSpeed, 1), PilotBonus(pbtArmor, 1)})
	};
	return pilots;
}

const PilotProfile* FindPilotById(const std::string& id)
{
	const std::vector<PilotProfile>& pilots = GetPilotCatalog();
	for (std::vector<PilotProfile>::const_iterator iter = pilots.begin(); iter != pilots.end(); ++iter)
		if (iter->id == id)
			return &(*iter);
	return NULL;
}

const PilotProfile* FindPilotByGamerId(int gamerId)
{
	const std::vector<PilotProfile>& pilots = GetPilotCatalog();
	for (std::vector<PilotProfile>::const_iterator iter = pilots.begin(); iter != pilots.end(); ++iter)
	{
		if (iter->gamerId == gamerId)
			return &(*iter);
		if (std::find(iter->legacyGamerIds.begin(), iter->legacyGamerIds.end(), gamerId) != iter->legacyGamerIds.end())
			return &(*iter);
	}
	return NULL;
}

const PilotProfile* FindPilotByLegacyName(const std::string& nameKey)
{
	const std::vector<PilotProfile>& pilots = GetPilotCatalog();
	for (std::vector<PilotProfile>::const_iterator iter = pilots.begin(); iter != pilots.end(); ++iter)
		if (std::find(iter->legacyNameKeys.begin(), iter->legacyNameKeys.end(), nameKey) != iter->legacyNameKeys.end())
			return &(*iter);
	return NULL;
}

int CanonicalPilotGamerId(int gamerId)
{
	const PilotProfile* pilot = FindPilotByGamerId(gamerId);
	return pilot ? pilot->gamerId : gamerId;
}

const char* GetPilotBonusLabel(PilotBonusType type)
{
	static const char* const labels[cPilotBonusEnd] = {"VELOCIDADE", "DANO", "ARMADURA"};
	return type >= 0 && type < cPilotBonusEnd ? labels[type] : "";
}

std::string FormatPilotBonusText(const PilotProfile& pilot)
{
	std::string text;
	for (std::vector<PilotBonus>::const_iterator bonus = pilot.bonuses.begin(); bonus != pilot.bonuses.end(); ++bonus)
	{
		if (!text.empty())
			text += "\n";
		text += lsl::StrFmt("+%d %s", bonus->value, GetPilotBonusLabel(bonus->type));
	}
	return text;
}

bool ValidatePilotCatalog(std::string& error)
{
	const std::vector<PilotProfile>& pilots = GetPilotCatalog();
	if (pilots.size() != 9)
	{
		error = "Pilot catalog must contain exactly nine profiles";
		return false;
	}

	std::set<std::string> ids;
	std::set<int> gamerIds;
	for (std::vector<PilotProfile>::const_iterator iter = pilots.begin(); iter != pilots.end(); ++iter)
	{
		if (iter->id.empty() || !ids.insert(iter->id).second || iter->gamerId < 0 || !gamerIds.insert(iter->gamerId).second)
		{
			error = "Pilot catalog has an empty/duplicate id or an invalid gamer id";
			return false;
		}

		if (iter->bonuses.empty() || iter->bonuses.size() > 3)
		{
			error = "Pilot must have one to three native bonuses: " + iter->id;
			return false;
		}

		for (std::vector<PilotBonus>::const_iterator bonus = iter->bonuses.begin(); bonus != iter->bonuses.end(); ++bonus)
			if (bonus->type < 0 || bonus->type >= cPilotBonusEnd || bonus->value < 1 || bonus->value > 2)
			{
				error = "Pilot bonus is invalid for " + iter->id;
				return false;
			}
	}

	if (FindPilotByGamerId(0) != FindPilotByGamerId(10) || !FindPilotByGamerId(11) || !FindPilotByGamerId(12))
	{
		error = "Legacy Tyler alias or additional pilot gamer ids are missing";
		return false;
	}

	error.clear();
	return true;
}

}

}
