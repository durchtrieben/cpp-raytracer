#pragma once

#include <cmath>
#include <cstdint>
#include <numbers>

#include "rt/vec3.hpp"

namespace rt {

// SplitMix64. <random> distributions differ between standard libraries, and this
// is cheap enough to construct one per pixel.
class Rng {
public:
    explicit Rng(std::uint64_t seed) : state_(seed) {}

    // Independent sequence for a given (seed, index) pair.
    static Rng for_stream(std::uint64_t seed, std::uint64_t index)
    {
        // Mixed twice, otherwise neighbouring indices would just be shifted
        // copies of the same sequence.
        return Rng(mix(mix(seed) ^ index));
    }

    std::uint64_t next()
    {
        state_ += 0x9e3779b97f4a7c15ULL;
        return mix(state_);
    }

    // [0, 1)
    double uniform() { return static_cast<double>(next() >> 11) * 0x1.0p-53; }

    double uniform(double lo, double hi) { return lo + (hi - lo) * uniform(); }

private:
    static std::uint64_t mix(std::uint64_t v)
    {
        v = (v ^ (v >> 30)) * 0xbf58476d1ce4e5b9ULL;
        v = (v ^ (v >> 27)) * 0x94d049bb133111ebULL;
        return v ^ (v >> 31);
    }

    std::uint64_t state_;
};

inline Vec3 random_unit_vector(Rng& rng)
{
    const double z = rng.uniform(-1.0, 1.0);
    const double phi = rng.uniform(0.0, 2.0 * std::numbers::pi);
    const double r = std::sqrt(1.0 - z * z);
    return {r * std::cos(phi), r * std::sin(phi), z};
}

// Uniform point on the unit disk in the xy plane.
inline Vec3 random_in_unit_disk(Rng& rng)
{
    const double r = std::sqrt(rng.uniform());
    const double phi = rng.uniform(0.0, 2.0 * std::numbers::pi);
    return {r * std::cos(phi), r * std::sin(phi), 0.0};
}

} // namespace rt
