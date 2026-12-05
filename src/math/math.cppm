/*!
    @brief
    Math pure functions.

    All the functions assume planar projected coordinates.<br>
    All [geometry](@ref geng::Geometry) parameters must be WKT valid.<br>
    Math functions do not check this.

    Leading function is one that has parameter of type on what operation would be performed (e.g. geng::Segment seg).<br>
    Accompanying function is one with parameters decomposed from leading function's parameter type (e.g. geng::Point p0, p1).
 */
module;
#include <cmath>
#include <cassert>
#include <ranges>
#include <algorithm>
#include <optional>
#include <variant>
export module gengine.math;
export import gengine.math.angles;
import gengine.types;
import gengine.compare;

export namespace geng::math
{
/*!
    @pre
    `vec_projecting` must be non zero.
 */
[[nodiscard]]
double proj_coeff(geng::Vec2 vec_projecting, geng::Vec2 vec_projected) noexcept;

[[nodiscard]]
constexpr double cross(geng::Vec2 vec1, geng::Vec2 vec2) noexcept;

[[nodiscard]]
bool is_degenerated(const geng::Segment& seg) noexcept;

[[nodiscard]]
double distance_euclidean(geng::Point p0, geng::Point p1) noexcept;

[[nodiscard]]
double distance(geng::Point p, const geng::Segment& seg) noexcept;

[[nodiscard]]
double distance(geng::Point p, geng::Point seg_p0, geng::Point seg_p1) noexcept;

[[nodiscard]]
double area(const geng::Polygon& poly) noexcept;

enum class [[nodiscard]] Orientation
{
    LEFT,
    RIGHT,
    COLLINEAR
};

geng::math::Orientation orientation(geng::Point p, const geng::Segment& seg) noexcept;

geng::math::Orientation orientation(geng::Point p, geng::Point seg_p0, geng::Point seg_p1) noexcept;

[[nodiscard]]
bool is_point_on_segment(geng::Point p, const geng::Segment& seg) noexcept;

[[nodiscard]]
bool is_point_on_segment(geng::Point p, geng::Point seg_p0, geng::Point seg_p1) noexcept;

[[nodiscard]]
std::optional<geng::Point> is_point_end_of_segment(geng::Point p, const geng::Segment& seg) noexcept;

[[nodiscard]]
std::optional<geng::Point> is_point_end_of_segment(geng::Point p, geng::Point seg_p0, geng::Point seg_p1) noexcept;

using SegmentsIntersection = std::variant<std::monostate, geng::Point, geng::Segment>;

[[nodiscard]]
geng::math::SegmentsIntersection intersection(const geng::Segment& seg1, const geng::Segment& seg2) noexcept;

[[nodiscard]]
bool is_intersect(const geng::Segment& seg1, const geng::Segment& seg2) noexcept;
} // namespace geng::math



/// @cond
namespace geng::math
{
double proj_coeff(geng::Vec2 vec_projecting, geng::Vec2 vec_projected) noexcept
{
    assert(!(geng::is_zero(vec_projecting.x) && geng::is_zero(vec_projecting.y)) &&
           "proj_coeff: vec_projecting must be non-zero; guarantee on call side");

    return (vec_projecting * vec_projected) / (vec_projecting * vec_projecting);
}

constexpr double cross(geng::Vec2 vec1, geng::Vec2 vec2) noexcept
{
    return vec1.x * vec2.y - vec2.x * vec1.y;
}

bool is_degenerated(const geng::Segment& seg) noexcept
{
    return seg.p0 == seg.p1;
}

double distance_euclidean(geng::Point p0, geng::Point p1) noexcept
{
    const auto dx = p0.x - p1.x;
    const auto dy = p0.y - p1.y;
    return std::sqrt(dx * dx + dy * dy);
}

double distance(geng::Point p, const geng::Segment& seg) noexcept
{
    if (geng::math::is_degenerated(seg))
    {
        return geng::math::distance_euclidean(p, seg.p0);
    }

    const auto vec_seg_to_point = geng::Vec2{seg.p0, p};
    const auto vec_seg_guiding = geng::Vec2{seg.p0, seg.p1};

    auto proj_coeff_on_guiding = geng::math::proj_coeff(vec_seg_guiding, vec_seg_to_point);

    if (proj_coeff_on_guiding < 0)
    {
        return geng::math::distance_euclidean(p, seg.p0);
    }
    if (proj_coeff_on_guiding > 1)
    {
        return geng::math::distance_euclidean(p, seg.p1);
    }

    const auto p_projection_on_segment = seg.p0 + vec_seg_guiding * proj_coeff_on_guiding;
    return geng::math::distance_euclidean(p, p_projection_on_segment);
}

double distance(geng::Point p, geng::Point seg_p0, geng::Point seg_p1) noexcept
{
    return geng::math::distance(p, {seg_p0, seg_p1});
}

double area(const geng::Polygon& poly) noexcept
{
    namespace views  = std::views;
    namespace ranges = std::ranges;

    auto outer_trapezoid_peaks = poly.outer | views::pairwise;

    auto inner_trapezoid_peaks = poly.inner
                               | views::transform([](const auto& ring){ return ring | views::pairwise; })
                               | views::join;

    auto area_below_segment = [](const auto& seg_points) {
        const auto [p0, p1] = seg_points;
        return p0.x * p1.y - p0.y * p1.x;
    };

    auto areas_outer = outer_trapezoid_peaks | views::transform(area_below_segment);
    auto areas_inner = inner_trapezoid_peaks | views::transform(area_below_segment);

    const auto result_area = std::ranges::fold_left(
            areas_outer,
            ranges::fold_left(areas_inner, 0.0, std::plus{}),
            std::plus{}
            );

    return std::abs(result_area / 2);
}

geng::math::Orientation orientation(geng::Point p, const geng::Segment& seg) noexcept
{
    using Orient = geng::math::Orientation;

    const auto vec_seg_guiding  = geng::Vec2{seg.p0, seg.p1};
    const auto vec_seg_to_point = geng::Vec2{seg.p0, p};

    const auto cross_orientation = geng::math::cross(vec_seg_guiding, vec_seg_to_point);

    if (cross_orientation > 0)            return Orient::LEFT;
    if (geng::is_zero(cross_orientation)) return Orient::COLLINEAR;
    return Orientation::RIGHT;
}

geng::math::Orientation orientation(geng::Point p, geng::Point seg_p0, geng::Point seg_p1) noexcept
{
    return geng::math::orientation(p, {seg_p0, seg_p1});
}

bool is_point_on_segment(geng::Point p, const geng::Segment& seg) noexcept
{
    using Orient = geng::math::Orientation;

    if (geng::math::is_degenerated(seg))
    {
        return seg.p0 == p;
    }

    if (geng::math::orientation(p, seg.p0, seg.p1) != Orient::COLLINEAR)
    {
        return false;
    }

    const auto vec_seg_guiding  = geng::Vec2{seg.p0, seg.p1};
    const auto vec_seg_start_to_point = geng::Vec2{seg.p0, p};

    const auto proj_coeff_on_guiding = geng::math::proj_coeff(vec_seg_guiding, vec_seg_start_to_point);

    return geng::is_within(proj_coeff_on_guiding, 0.0, 1.0);
}

bool is_point_on_segment(geng::Point p, geng::Point seg_p0, geng::Point seg_p1) noexcept
{
    return geng::math::is_point_on_segment(p, {seg_p0, seg_p1});
}

std::optional<geng::Point> is_point_end_of_segment(geng::Point p, const geng::Segment& seg) noexcept
{
    if (p == seg.p0) return std::make_optional(seg.p0);
    if (p == seg.p1) return std::make_optional(seg.p1);
    return std::nullopt;
}

std::optional<geng::Point> is_point_end_of_segment(geng::Point p, geng::Point seg_p0, geng::Point seg_p1) noexcept
{
    return geng::math::is_point_end_of_segment(p, {seg_p0, seg_p1});
}

geng::math::SegmentsIntersection intersection(const geng::Segment& seg1, const geng::Segment& seg2) noexcept
{
    const auto is_seg1_degenerated = geng::math::is_degenerated(seg1);
    const auto is_seg2_degenerated = geng::math::is_degenerated(seg2);

    if (is_seg1_degenerated && geng::math::is_point_on_segment(seg1.p0, seg2)) return seg1.p0;
    if (is_seg2_degenerated && geng::math::is_point_on_segment(seg2.p0, seg1)) return seg2.p0;

    if (is_seg1_degenerated || is_seg2_degenerated) return std::monostate();

    const auto vec_seg1          = geng::Vec2{seg1.p0, seg1.p1};
    const auto vec_seg2          = geng::Vec2{seg2.p0, seg2.p1};
    const auto vec_begin1_begin2 = geng::Vec2{seg1.p0, seg2.p0};

    const auto cross_seg1_seg2 = geng::math::cross(vec_seg1, vec_seg2);

    if (!geng::is_equal(cross_seg1_seg2, 0.0))
    {
        const auto cross_begins_with_seg1 = geng::math::cross(vec_begin1_begin2, vec_seg1);
        const auto cross_begins_with_seg2 = geng::math::cross(vec_begin1_begin2, vec_seg2);

        // M(t), N(u) - are points of intersection on seg1 and seg2
        // M(t) = N(u)
        // x1 + t * p_x = x3 + u * q_x
        // y1 + t * p_y = y3 + u * q_y
        // Solve system to get t and u, that represents two variables below
        const auto coeff_seg1 = cross_begins_with_seg2 / cross_seg1_seg2;
        const auto coeff_seg2 = cross_begins_with_seg1 / cross_seg1_seg2;

        if (!geng::is_within(coeff_seg1, 0.0, 1.0) ||
            !geng::is_within(coeff_seg2, 0.0, 1.0))
        {
            return std::monostate();
        }

        const auto intersection_point = seg1.p0 + vec_seg1 * coeff_seg1;

        return intersection_point;
    }

    const auto vec_begin1_end2 = geng::Vec2{seg1.p0, seg2.p1};

    const auto cross_to_check_segments_on_one_line = geng::math::cross(vec_begin1_begin2, vec_begin1_end2);

    if (!geng::is_equal(cross_to_check_segments_on_one_line, 0.0))
    {
        return std::monostate();
    }

    const auto start_point_proj_coeff = geng::math::proj_coeff(vec_seg1, vec_begin1_begin2);
    const auto end_point_proj_coeff   = geng::math::proj_coeff(vec_seg1, vec_begin1_end2);

    //              *--------------------*   seg1
    //   *--------------------*              seg2
    //              *---------*              intersection_seg
    const auto start_coeff = std::max(0.0, std::min(start_point_proj_coeff, end_point_proj_coeff));
    const auto end_coeff   = std::min(1.0, std::max(start_point_proj_coeff, end_point_proj_coeff));

    if (start_coeff > end_coeff)
    {
        return std::monostate();
    }

    const auto intersection_point_begin = seg1.p0 + vec_seg1 * start_coeff;

    if (geng::is_equal(start_coeff, end_coeff))
    {
        return intersection_point_begin;
    }

    const auto intersection_point_end = seg1.p0 + vec_seg1 * end_coeff;

    return geng::Segment(intersection_point_begin, intersection_point_end);
}

bool is_intersect(const geng::Segment& seg1, const geng::Segment& seg2) noexcept
{
    return !std::holds_alternative<std::monostate>(geng::math::intersection(seg1, seg2));
}
} // namespace geng::math
/// @endcond
