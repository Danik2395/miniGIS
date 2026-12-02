module;
#include <entt/entt.hpp>
export module gengine.input:hid;
import gengine.types.input;
import gengine.types.camera;
import gengine.types.primitives;
import gengine.doc;

export namespace geng::input
{
void update_viewport(geng::Doc& doc, double vh, double vw);

void update_mouse(geng::Doc& doc, geng::Point pos, geng::MouseButtons buttons);
} // namespace geng::input



/// @cond
namespace geng::input
{
void update_viewport(geng::Doc& doc, double vh, double vw)
{
    auto& viewport = doc.reg().ctx().get<geng::Viewport>();

    viewport.height = vh;
    viewport.width  = vw;
}

void update_camera_on_mouse_move(geng::Doc& doc)
{
    auto& mouse = doc.reg().ctx().get<geng::Mouse>();

    // п.77
    // if (config.mouse_middle_button_pan)
    // {
    // if (config.pan_button)
    if (mouse.buttons.b1_pressed)
    {
        auto& camera = doc.reg().ctx().get<geng::Camera>();

        const auto vec_mouse_move = geng::Vec2{mouse.last_pos, mouse.pos};

        camera.vec_offset -= vec_mouse_move;
    }
    // }
}

void update_mouse(geng::Doc& doc, geng::Point pos, geng::MouseButtons buttons)
{
    auto& mouse = doc.reg().ctx().get<geng::Mouse>();
    const auto& viewport = doc.reg().ctx().get<geng::Viewport>();

    mouse.last_pos = mouse.pos;
    mouse.pos = {pos.x, viewport.height - pos.y}; // from client coordinates to screen normalized
    mouse.buttons = buttons;

    geng::input::update_camera_on_mouse_move(doc);
}
} // namespace geng::input
/// @endcond
