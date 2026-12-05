/*!
    @brief
    Unifying operations with angles.

    Angles are in radians.<br>
    Normalized angle = [0, 2π).
 */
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
constexpr T rad_to_deg(T rad) noexcept
{
    return rad * (static_cast<T>(180) / std::numbers::pi);
}

template<std::floating_point T>
[[nodiscard]]
constexpr T deg_to_rad(T deg) noexcept
{
    return deg * (std::numbers::pi / static_cast<T>(180));
}

/*!
    @note
    If `ang` is near negative zero (e.g. 1e-16) condition for negative angle would pass<br>
    and 2π + ang would be returned.
 */
[[nodiscard]]
double normalize_angle(double ang) noexcept;

[[nodiscard]]
double shortest_angle_diff(double ang0, double ang1) noexcept;
} // namespace geng::math



/// @cond
namespace geng::math
{
double normalize_angle(double ang) noexcept
{
    const auto plus_minus_2pi_angle =  std::fmod(ang, 2 * std::numbers::pi);

    if (plus_minus_2pi_angle < 0.0) return plus_minus_2pi_angle + 2 * std::numbers::pi;

    return plus_minus_2pi_angle;
}

double shortest_angle_diff(double ang0, double ang1) noexcept
{
    const auto plus_minus_pi_angle = std::remainder(ang1 - ang0, 2 * std::numbers::pi);
    return plus_minus_pi_angle;
}
} // namespace geng::math
/// @endcond
