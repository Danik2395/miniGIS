export module gengine.types.input;
import gengine.types.primitives;

export namespace geng
{
struct [[nodiscard]] Viewport
{
    double height = 0.0;
    double width = 0.0;
    // geng::Box box;
};

struct [[nodiscard]] MouseButtons
{
    bool b1_pressed = false;
    bool b2_pressed = false;
    bool b3_pressed = false;
};

struct [[nodiscard]] Mouse
{
    geng::Point last_pos;
    geng::Point pos;

    geng::MouseButtons buttons;
};
} // namespace geng
