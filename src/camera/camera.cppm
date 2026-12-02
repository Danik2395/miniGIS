module;
#include <cmath>
#include <entt/entt.hpp>
export module gengine.camera;
import gengine.types.primitives;
import gengine.types.camera;
import gengine.types.input;
import gengine.doc;

export namespace geng::camera
{
constexpr geng::Point world_to_screen(const geng::Matrix3& mtx, geng::Point p) noexcept;

constexpr geng::Point screen_to_world(const geng::Matrix3& mtx, geng::Point p) noexcept;

geng::Matrix3 get_transform_matrix(const geng::Doc& doc);
} // namespace geng::camera



/// @cond
namespace geng::camera
{
constexpr geng::Point world_to_screen(const geng::Matrix3& mtx, geng::Point p) noexcept
{
    return mtx * p;
}

constexpr geng::Point screen_to_world(const geng::Matrix3& mtx, geng::Point p) noexcept
{
    return mtx.inverse() * p;
}

constexpr geng::Matrix3 create_viewport_coordinates_normalization_matrix(const geng::Viewport& viewport) noexcept
{
    return {
        1.0,  0.0, 0.0,
        0.0, -1.0, viewport.height,
        0.0,  0.0, 1.0,
    };
}

constexpr geng::Matrix3 create_center_matrix(const geng::Viewport& viewport) noexcept
{
    return {
        1.0, 0.0, viewport.width / 2,
        0.0, 1.0, viewport.height / 2,
        0.0, 0.0, 1.0,
    };
}

geng::Matrix3 create_rotate_matrix(const geng::Camera& camera) noexcept
{
    const auto a = camera.angle;

    return {
         std::cos(a), -std::sin(a), 0.0,
         std::sin(a),  std::cos(a), 0.0,
                 0.0,          0.0, 1.0,
    };
}

constexpr geng::Matrix3 create_zoom_matrix(const geng::Camera& camera) noexcept
{
    const auto s = camera.scale;
    return {
        s, 0.0, 0.0,
        0.0, s, 0.0,
        0.0, 0.0, 1.0,
    };
}

constexpr geng::Matrix3 create_pan_matrix(const geng::Camera& camera) noexcept
{
    return {
        1.0, 0.0, -camera.vec_offset.x,
        0.0, 1.0, -camera.vec_offset.y,
        0.0, 0.0, 1.0,
    };
}

geng::Matrix3 create_camera_matrix(const geng::Camera& camera, const geng::Viewport& viewport) noexcept
{
    const auto pan_mtx = geng::camera::create_pan_matrix(camera);
    const auto zoom_mtx = geng::camera::create_zoom_matrix(camera);
    const auto rotate_mtx = geng::camera::create_rotate_matrix(camera);
    const auto center_mtx = geng::camera::create_center_matrix(viewport);

    return pan_mtx * zoom_mtx * rotate_mtx * center_mtx;
}

geng::Matrix3 get_transform_matrix(const geng::Doc& doc)
{
    const auto& camera   = doc.reg().ctx().get<geng::Camera>();
    const auto& viewport = doc.reg().ctx().get<geng::Viewport>();

    const auto translation_matrix = geng::camera::create_camera_matrix(camera, viewport);
    const auto viewport_matrix = geng::camera::create_viewport_coordinates_normalization_matrix(viewport);

    return viewport_matrix * translation_matrix;
}
} // namespace geng::camera
/// @endcond
