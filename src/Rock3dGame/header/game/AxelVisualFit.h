#pragma once

#include <cmath>
#include <fstream>
#include <string>

namespace r3d { namespace game { namespace axelVisualFit {

inline bool IsAxel(const std::string& name) { return name == "axel"; }

struct Fit
{
	D3DXVECTOR3 points[4] = {};
	bool valid = false;
	Fit()
	{
		std::ifstream in("Data\\Car\\axelWheelV2Positions.txt");
		for (unsigned i = 0; i < 4; ++i)
		{
			auto& p = points[i];
			if (!(in >> p.x >> p.y >> p.z) ||
				!std::isfinite(p.x) || !std::isfinite(p.y) || !std::isfinite(p.z) ||
				std::abs(p.x) > 3.0f || std::abs(p.y) > 2.0f || std::abs(p.z) > 1.0f ||
				p.x == 0.0f || p.y == 0.0f ||
				(p.x > 0.0f) != (i < 2) || (p.y > 0.0f) != ((i & 1u) == 0))
				return;
		}
		std::string extra;
		if (in >> extra)
			return;
		const char* const requiredMeshes[] = {
			"Data\\Car\\axelWheelFront.r3d", "Data\\Car\\axelWheelFrontRight.r3d",
			"Data\\Car\\axelWheelRear.r3d", "Data\\Car\\axelWheelRearRight.r3d"
		};
		for (const char* mesh : requiredMeshes)
			if (!std::ifstream(mesh, std::ios::binary).good())
				return;
		valid = true;
	}
};

inline const Fit& GetFit()
{
	static const Fit fit;
	return fit;
}

inline unsigned Corner(float x, float y)
{
	return (x > 0.0f ? 0u : 2u) + (y > 0.0f ? 0u : 1u);
}

inline float Radius(unsigned corner)
{
	const float radii[] = {0.3376f, 0.3366f, 0.376f, 0.376f};
	return radii[corner];
}

}}}
