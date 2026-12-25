#pragma once

#include <cmath>
#include <optional>

namespace rt {

struct Vec3 {
    double x = 0.0;
    double y = 0.0;
    double z = 0.0;

    Vec3& operator+=(const Vec3& v)
    {
        x += v.x;
        y += v.y;
        z += v.z;
        return *this;
    }
};

// Linear RGB, not gamma corrected.
using Color = Vec3;

inline Vec3 operator+(const Vec3& a, const Vec3& b) { return {a.x + b.x, a.y + b.y, a.z + b.z}; }
inline Vec3 operator-(const Vec3& a, const Vec3& b) { return {a.x - b.x, a.y - b.y, a.z - b.z}; }
inline Vec3 operator-(const Vec3& v) { return {-v.x, -v.y, -v.z}; }
inline Vec3 operator*(const Vec3& a, const Vec3& b) { return {a.x * b.x, a.y * b.y, a.z * b.z}; }
inline Vec3 operator*(double s, const Vec3& v) { return {s * v.x, s * v.y, s * v.z}; }
inline Vec3 operator*(const Vec3& v, double s) { return s * v; }
inline Vec3 operator/(const Vec3& v, double s) { return (1.0 / s) * v; }

inline double dot(const Vec3& a, const Vec3& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

inline Vec3 cross(const Vec3& a, const Vec3& b)
{
    return {a.y * b.z - a.z * b.y, a.z * b.x - a.x * b.z, a.x * b.y - a.y * b.x};
}

inline double length(const Vec3& v) { return std::sqrt(dot(v, v)); }
inline Vec3 normalized(const Vec3& v) { return v / length(v); }

inline Vec3 reflect(const Vec3& v, const Vec3& normal)
{
    return v - 2.0 * dot(v, normal) * normal;
}

// Snell's law for a unit direction and a unit normal facing against it.
// eta is n_incident / n_transmitted. Empty on total internal reflection.
inline std::optional<Vec3> refract(const Vec3& direction, const Vec3& normal, double eta)
{
    const double cos_in = -dot(direction, normal);
    const double sin2_out = eta * eta * (1.0 - cos_in * cos_in);
    if (sin2_out > 1.0) {
        return std::nullopt;
    }
    return eta * direction + (eta * cos_in - std::sqrt(1.0 - sin2_out)) * normal;
}

struct Ray {
    Vec3 origin;
    Vec3 direction; // not necessarily unit length

    Vec3 at(double t) const { return origin + t * direction; }
};

} // namespace rt
