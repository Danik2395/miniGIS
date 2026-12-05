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
/*!
    Moves camera by `dx` on the horizontal axis and by `dy` on the vertical axis.

    @note
    Panning with mouse is handled in @ref geng::input::update_mouse() automatically by the flag in config.

    @param dx, dy
    Offset in normalized coordinates in DIPs

    @see @ref coordinates_model
 */
void pan(geng::Doc& doc, double dx, double dy);

/*!
    Zooms to cursor by factor.<br>
    Multiplies existing [scale](@ref geng::Camera::scale) by factor.

    @param factor
    0.01 = 1% of zoom
 */
void zoom_by(geng::Doc& doc, double factor);

/*!
    Zooms to cursor to factor.<br>
    Sets [scale](@ref geng::Camera::scale) to factor.

    @param factor
    0.01 = 1% of zoom
 */
void zoom_to(geng::Doc& doc, double factor);

/*!
    Rotates about screen center.<br>
    Adds radians to existing [angle](@ref geng::Camera::angle).

    @param ang
    Angle in radians.<br>
    \+ for left rotate<br>
    \- for right rotate
 */
void rotate_by(geng::Doc& doc, double ang);

/*!
    Rotates about screen center.<br>
    Sets existing [angle](@ref geng::Camera::angle) to ang.

    @param ang
    Angle in radians.
 */
void rotate_to(geng::Doc& doc, double ang);
} // namespace geng::input



/// @cond
namespace geng::input
{
void pan(geng::Doc& doc, double dx, double dy)
{
    auto& camera = doc.reg().ctx().get<geng::Camera>();

    camera.vec_offset += geng::Vec2(dx, dy);
}

void keep_screen_point_anchored_after_transformation(geng::Camera& camera, geng::Point screen_anchor, double scale_delta, double angle_delta)
{
    const auto vec_screen_anchor = screen_anchor.to_Vec2();
    const auto vec_screen_anchor_in_world = vec_screen_anchor + camera.vec_offset;

    const auto transformed_vec_screen_anchor_in_world = vec_screen_anchor_in_world.rotate(angle_delta) * scale_delta;

    const auto vec_offset_after_transformations = transformed_vec_screen_anchor_in_world - vec_screen_anchor;

    camera.vec_offset = vec_offset_after_transformations;
}

void apply_anchor_transform(geng::Doc& doc, geng::Point screen_anchor, double scale_delta, double angle_delta)
{
    auto& camera = doc.reg().ctx().get<geng::Camera>();

    const auto normalized_angle_delta = geng::math::shortest_angle_diff(0.0, angle_delta);
    const auto normalized_new_angle = camera.angle + normalized_angle_delta;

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

    const auto scale_delta = factor / camera.scale;

    geng::input::zoom_by(doc, scale_delta);
}

void rotate_by(geng::Doc& doc, double ang)
{
    const auto& viewport = doc.reg().ctx().get<geng::Viewport>();

    geng::input::apply_anchor_transform(doc, {viewport.width / 2.0, viewport.height / 2.0}, 1.0, ang);
}

void rotate_to(geng::Doc& doc, double ang)
{
    const auto& camera = doc.reg().ctx().get<geng::Camera>();

    const auto angle_delta = ang - camera.angle;

    geng::input::rotate_by(doc, angle_delta);
}
} // namespace geng::input
/// @endcond
