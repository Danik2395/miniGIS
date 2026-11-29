module;
#include <cmath>
#include <numbers>
#include <concepts>
export module gengine.math.angles;
import gengine.types;
import gengine.compare;

export namespace geng::math
{
template<std::floating_point T>
[[nodiscard]]
T rad_to_deg(T rad)
{
    return rad * (static_cast<T>(180) / std::numbers::pi);
}

template<std::floating_point T>
[[nodiscard]]
T deg_to_rad(T deg)
{
    return deg * (std::numbers::pi / static_cast<T>(180));
}

[[nodiscard]]
double normalize_angle(double ang);

[[nodiscard]]
double shortest_angle_diff(double ang0, double ang1);
} // namespace geng::math



namespace geng::math
{
double normalize_angle(double ang)
{
    const double plus_minus_2pi_angle =  std::fmod(ang, 2 * std::numbers::pi);

    if (plus_minus_2pi_angle < 0.0) return plus_minus_2pi_angle + 2 * std::numbers::pi;

    return plus_minus_2pi_angle;
}

double shortest_angle_diff(double ang0, double ang1)
{
    const double plus_minus_pi_angle = std::remainder(ang1 - ang0, 2 * std::numbers::pi);
    return plus_minus_pi_angle;
}
} // namespace geng::math
