module;
#include <cmath>
#include <numbers>
#include <entt/entt.hpp>
export module gengine.input:screenmovement;
import gengine.types.input;
import gengine.types.camera;
import gengine.types.primitives;
import gengine.doc;
import gengine.compare;

export namespace geng::input
{
void pan(geng::Doc& doc, double dx, double dy);

void zoom_by(geng::Doc& doc, double scale_delta);

void zoom_to(geng::Doc& doc, double factor);

void rotate_by(geng::Doc& doc, double radians);

void rotate_to(geng::Doc& doc, double radians);
} // namespace geng::input



namespace geng::input
{
void pan(geng::Doc& doc, double dx, double dy)
{
    auto& camera = doc.reg().ctx().get<geng::Camera>();

    camera.vec_offset += geng::Vec2(dx, dy);
}

void keep_screen_point_anchored_after_transformation(geng::Camera& camera, geng::Point screen_anchor, double scale_delta, double angle_delta)
{
    const geng::Vec2 vec_screen_anchor = geng::Vec2(screen_anchor.x, screen_anchor.y);
    const geng::Vec2 vec_screen_anchor_in_world = vec_screen_anchor + camera.vec_offset;

    const geng::Vec2 transformed_vec_screen_anchor_in_world = vec_screen_anchor_in_world.rotate(angle_delta) * scale_factor - vec_screen_anchor;

    camera.vec_offset = transformed_vec_screen_anchor_in_world;
}

void zoom_by(geng::Doc& doc, double scale_delta)
{
    assert(scale_delta > 0 && "zoom_by: delta must be above zero.");

    auto& camera = doc.reg().ctx().get<geng::Camera>();
    auto& mouse = doc.reg().ctx().get<geng::Mouse>();

    geng::input::keep_screen_point_anchored_after_transformation(camera, mouse.pos, scale_delta, 0.0);

    camera.scale *= scale_delta;
}

void zoom_to(geng::Doc& doc, double factor)
{
    assert(factor > 0 && "zoom_to: factor must be above zero.");

    auto& camera = doc.reg().ctx().get<geng::Camera>();

    const double scale_delta = factor / camera.scale;

    geng::input::zoom_by(doc, scale_delta);
}

void rotate_by(geng::Doc& doc, double radians)
{
    auto& camera = doc.reg().ctx().get<geng::Camera>();
    auto& viewport = doc.reg().ctx().get<geng::Viewport>();

    const auto new_angle = camera.angle + radians;
    const double normalized_angle = std::fmod(new_angle, 2 * std::numbers::pi);
    const double angle_delta = normalized_angle - camera.angle;

    geng::input::keep_screen_point_anchored_after_transformation(camera, {viewport.width / 2.0, viewport.height / 2.0}, 1.0, angle_delta);

    camera.angle = normalized_angle;
}

void rotate_to(geng::Doc& doc, double radians)
{
    auto& camera = doc.reg().ctx().get<geng::Camera>();

    const double angle_delta = radians - camera.angle;

    geng::input::rotate_by(doc, angle_delta);
}
} // namespace geng::input
