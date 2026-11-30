export module gengine.types.camera;
import gengine.types.primitives;

export namespace geng
{
struct [[nodiscard]] Camera;
} // namespace geng



namespace geng
{
struct Camera
{
    geng::Vec2 vec_offset;

    double scale = 1.0;

    double angle = 0.0;
};
} // namespace geng
