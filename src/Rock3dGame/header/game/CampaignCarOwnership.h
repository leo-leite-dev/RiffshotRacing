#pragma once

#include <set>
#include <string>

namespace r3d::game
{
// Session state belongs to one player. Legacy profiles only prove ownership of
// their equipped car; the garage catalogue describes availability, not ownership.
class CampaignCarOwnership
{
public:
	enum class Offer { Unavailable, Owned, RewardOnly, ForSale };

	Offer GetOffer(const std::string& id, bool equipped) const
	{
		if (equipped || _acquired.count(id))
			return Offer::Owned;
		return _rewardOnly.count(id) ? Offer::RewardOnly : Offer::ForSale;
	}

	void ReserveReward(const std::string& id)
	{
		_rewardOnly.insert(id);
	}

	void Acquire(const std::string& id)
	{
		_acquired.insert(id);
	}

private:
	std::set<std::string> _acquired;
	std::set<std::string> _rewardOnly;
};
}
