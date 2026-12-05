#pragma once

#include <fstream>
#include <map>
#include <string>

namespace r3d { namespace game { namespace rideHeightQA {

inline bool Enabled()
{
    static const bool enabled = std::ifstream("qa-car-ride-height.local").good();
    return enabled;
}

inline std::map<std::string, int>& Values()
{
    static std::map<std::string, int> values;
    return values;
}

inline bool IsTarget(const std::string& car)
{
    return car == "axel";
}

inline bool AppliesTo(const std::string& car)
{
    return Enabled() && IsTarget(car);
}

inline int DefaultCm(const std::string& car)
{
    return IsTarget(car) ? -5 : 0;
}

inline int Get(const std::string& car)
{
    if (!AppliesTo(car))
        return 0;
    const auto at = Values().find(car);
    return at == Values().end() ? DefaultCm(car) : at->second;
}

inline int Set(const std::string& car, int cm)
{
    if (!AppliesTo(car))
        return 0;
    cm = cm < -8 ? -8 : (cm > 6 ? 6 : cm);
    if (cm == DefaultCm(car))
        Values().erase(car);
    else
        Values()[car] = cm;
    return cm;
}

// QA: increase damping only when lowered; the original value returns at zero.
inline int DampingPercent(int cm)
{
    return cm >= 0 ? 0 : (cm < -8 ? 40 : -5 * cm);
}

// Fade lowering only under heavy compression, and never move the tire itself.
inline float BodyOffsetCm(int requestedCm, float compression)
{
    if (requestedCm >= 0)
        return static_cast<float>(requestedCm);
    float fade = (compression - 0.58f) / 0.30f;
    fade = fade < 0.0f ? 0.0f : (fade > 1.0f ? 1.0f : fade);
    return requestedCm * (1.0f - fade);
}

// The first render node is the body mesh (also used by SetCarColor).
// Neither the car actor nor any wheel shape moves.
template<class Car>
void ShiftRenderBody(Car& car, float deltaCm)
{
    auto& nodes = car.GetGrActor().GetNodes();
    if (!deltaCm || nodes.begin() == nodes.end())
        return;
    auto& body = nodes.front();
    auto pos = body.GetPos();
    pos.z += 0.01f * deltaCm;
    body.SetPos(pos);
}

}}}
