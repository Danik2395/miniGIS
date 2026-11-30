module;
#include <entt/entt.hpp>
export module gengine.input:screenmovement;
import gengine.types.input;
import gengine.types.camera;
import gengine.types.primitives;
import gengine.doc;
import gengine.compare;
import gengine.math.angles;

export namespace geng::input
{
void pan(geng::Doc& doc, double dx, double dy);

void zoom_by(geng::Doc& doc, double factor);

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

    const geng::Vec2 transformed_vec_screen_anchor_in_world = vec_screen_anchor_in_world.rotate(angle_delta) * scale_delta - vec_screen_anchor;

    camera.vec_offset = transformed_vec_screen_anchor_in_world;
}

void apply_anchor_transform(geng::Doc& doc, geng::Point screen_anchor, double scale_delta, double angle_delta)
{
    auto& camera = doc.reg().ctx().get<geng::Camera>();

    const double normalized_angle_delta = geng::math::shortest_angle_diff(0.0, angle_delta);
    const double normalized_new_angle = camera.angle + normalized_angle_delta;

    geng::input::keep_screen_point_anchored_after_transformation(camera, screen_anchor, scale_delta, normalized_angle_delta);

    camera.scale *= scale_delta;
    camera.angle = normalized_new_angle;
}

void zoom_by(geng::Doc& doc, double factor)
{
    assert(factor > 0 && "zoom_by: factor must be above zero.");

    const auto& mouse = doc.reg().ctx().get<geng::Mouse>();

    geng::input::apply_anchor_transform(doc, mouse.pos, factor, 0.0);
}

void zoom_to(geng::Doc& doc, double factor)
{
    assert(factor > 0 && "zoom_to: factor must be above zero.");

    const auto& camera = doc.reg().ctx().get<geng::Camera>();

    const double scale_delta = factor / camera.scale;

    geng::input::zoom_by(doc, scale_delta);
}

void rotate_by(geng::Doc& doc, double radians)
{
    const auto& viewport = doc.reg().ctx().get<geng::Viewport>();

    geng::input::apply_anchor_transform(doc, {viewport.width / 2.0, viewport.height / 2.0}, 1.0, radians);
}

void rotate_to(geng::Doc& doc, double radians)
{
    const auto& camera = doc.reg().ctx().get<geng::Camera>();

    const double angle_delta = radians - camera.angle;

    geng::input::rotate_by(doc, angle_delta);
}
} // namespace geng::input
