#pragma once

#include <string_view>

namespace r3d::game
{
struct CampaignDebutMap
{
	const char* path;
	int worldIndex; // Zero-based native World1..World6; never a Tournament index.
};

struct CampaignDebutRoute
{
	std::string_view pilotId;
	std::string_view originId;
	const char* rewardRecord;
	CampaignDebutMap authored;
	CampaignDebutMap fallback;
	int prizes[3];
	int pickupPerBox;
	int pickupCap;
	unsigned laps;
};

// Axel's Voltaris route is not present yet. Keep the approved local Fundição
// fixture as an explicit fallback; it is not the final campaign track.
inline constexpr CampaignDebutRoute kCampaignDebutRoutes[] = {
	{"axel-ryder", "voltaris", "axel",
	 {"Data\\Map\\RiffshotDebut\\voltaris.r3dMap", 1},
	 {"Data\\Map\\World1\\Fundicao-do-Axel-prototipo.r3dMap", 0},
	 {1000, 700, 400}, 100, 500, 4}
};

constexpr const CampaignDebutRoute* FindCampaignDebutRoute(
	std::string_view pilotId, std::string_view originId = {})
{
	if (pilotId.empty())
		return nullptr;
	for (const auto& route : kCampaignDebutRoutes)
		if (route.pilotId == pilotId &&
			(originId.empty() || route.originId == originId))
			return &route;
	return nullptr;
}

constexpr bool IsCampaignDebutMapDefined(const CampaignDebutMap& map)
{
	return map.path && *map.path && map.worldIndex >= 0 && map.worldIndex < 6;
}

template<typename Exists>
const CampaignDebutMap* SelectCampaignDebutMap(
	const CampaignDebutRoute& route, Exists exists)
{
	if (IsCampaignDebutMapDefined(route.authored) && exists(route.authored.path))
		return &route.authored;
	if (IsCampaignDebutMapDefined(route.fallback) && exists(route.fallback.path))
		return &route.fallback;
	return nullptr;
}

static_assert(kCampaignDebutRoutes[0].prizes[0] >=
	kCampaignDebutRoutes[0].prizes[1] &&
	kCampaignDebutRoutes[0].prizes[1] >=
	kCampaignDebutRoutes[0].prizes[2] &&
	kCampaignDebutRoutes[0].prizes[2] >= 0 &&
	kCampaignDebutRoutes[0].pickupCap <=
	kCampaignDebutRoutes[0].prizes[0]);
}
