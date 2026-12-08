/*!
    @brief
    File to [document](@ref geng::Doc) and [document](@ref geng::Doc) to file functions.
 */
module;
#include <filesystem>
#include <stdexcept>
#include <ranges>
#include <entt/entt.hpp>
export module gengine.serialization;
import gengine.types;
import gengine.camera;

export namespace geng::serial
{
entt::registry reg_from_file(const std::filesystem::path& path);
} // namespace geng::serial



/// @cond
namespace hardcode
{
auto get_start_to_end_axis_coordinates()
{
    const int start       = -1000;
    const int spacing     = 100;
    const int lines_count = 1000 * 2 / spacing;

    auto lines_iter = std::views::iota(0, lines_count);

    auto coord_range = lines_iter | std::views::transform([](int i){ return start + i * spacing; });

    return coord_range;
}

void emplace_object(entt::registry& reg, geng::Geometry&& obj, geng::Style& style)
{
    auto obj_entity = reg.create();

    reg.emplace<geng::Geometry>(obj_entity, std::move(obj));
    reg.emplace<geng::Style>(obj_entity, style);
}

void create_lines_grid(entt::registry& reg)
{
    auto get_line_x = [](int line_coord) {

        auto x_start_p = geng::Point{-1e3, static_cast<double>(line_coord)};
        auto x_end_p   = geng::Point{ 1e3, static_cast<double>(line_coord)};

        auto line_x = geng::LineString{{x_start_p, x_end_p}};

        return line_x;
    };

    auto get_line_y = [](int line_coord) {

        auto y_start_p = geng::Point{static_cast<double>(line_coord), -1e3};
        auto y_end_p   = geng::Point{static_cast<double>(line_coord),  1e3};

        auto line_y = geng::LineString{{y_start_p, y_end_p}};

        return line_y;
    };

    auto get_line_style = []() {
        return geng::Style(geng::Color::RGB(0x0000FF), geng::Color(), 2.0f);
    };

    auto coord_range = get_start_to_end_axis_coordinates();

    for (int line_coord : coord_range)
    {
        auto line_x = get_line_x(line_coord);
        auto line_y = get_line_y(line_coord);

        auto line_style = get_line_style();

        emplace_object(reg, std::move(line_x), line_style);
        emplace_object(reg, std::move(line_y), line_style);
    }
}

void create_points_grid(entt::registry& reg)
{
    auto get_point_style = []() {
        return geng::Style(geng::Color::RGB(0xFF00FF), geng::Color(), 8.888f);
    };

    auto coord_range = get_start_to_end_axis_coordinates();

    auto points_grid = std::views::cartesian_product(coord_range, coord_range);

    for (auto [x, y] : points_grid)
    {
        auto point_style = get_point_style();

        emplace_object(reg, geng::Point(x, y), point_style);
    }
}

void create_poly_grid(entt::registry& reg)
{
    auto get_point_style = []() {
        return geng::Style(geng::Color::RGB(0xC6658F), geng::Color::RGBA(0x8F83F5A), 3.0f);
    };

    auto get_poly = [](int x, int y) {
        geng::Polygon poly;

        poly.outer.points = {
            {10.0 + x, 10.0 + y},
            {90.0 + x, 10.0 + y},
            {90.0 + x, 70.0 + y},
            {70.0 + x, 90.0 + y},
            {10.0 + x, 90.0 + y},
            {10.0 + x, 10.0 + y}
        };

        poly.inner = {
            {
                {
                    {35.0 + x, 35.0 + y},
                    {35.0 + x, 65.0 + y},
                    {65.0 + x, 65.0 + y},
                    {65.0 + x, 35.0 + y},
                    {35.0 + x, 35.0 + y}
                },
            }
        };

        return poly;
    };

    auto coord_range = get_start_to_end_axis_coordinates();

    auto poly_grid = std::views::cartesian_product(coord_range, coord_range);

    for (auto [x, y] : poly_grid)
    {
        auto poly = get_poly(x, y);

        auto poly_style = get_point_style();

        emplace_object(reg, std::move(poly), poly_style);
    }
}

void create_center_point(entt::registry& reg)
{
    const auto center_point = geng::Point{0.0, 0.0};

    auto center_point_style = geng::Style{
        .main_color = geng::Color::RGB(0xFF0000),
        .fill_color = geng::Color::RGBA(0x0000000),
        .thickness = 20.0f,
    };

    emplace_object(reg, std::move(center_point), center_point_style);
}

void create_test_objects(entt::registry& reg)
{
    create_lines_grid(reg);
    create_points_grid(reg);
    create_poly_grid(reg);
    create_center_point(reg);
}
} // namespace hardcode
/// @endcond



/// @cond
namespace geng::serial
{
void emplace_context_variables(entt::registry& reg)
{
    reg.ctx().emplace<geng::QuantizePrecision>(1e-9, 1e+9);

    reg.ctx().emplace<geng::Camera>();

    reg.ctx().emplace<geng::Viewport>();

    reg.ctx().emplace<geng::Mouse>();
}

entt::registry reg_from_file(const std::filesystem::path& path)
{
    // п.55
    if(!path.empty())
    {
        throw std::invalid_argument("Empty path needed for hardcoded scene.");
    }

    entt::registry registry;

    geng::serial::emplace_context_variables(registry);

    hardcode::create_test_objects(registry);

    return registry;
}
} // namespace geng::serial
/// @endcond
