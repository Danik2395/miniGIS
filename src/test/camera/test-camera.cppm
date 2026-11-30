module;
#include <gtest/gtest.h>
export module geotest:camera;
import :base;
import gengine.types;
import gengine.camera;
import gengine.math.angles;

namespace test::camera
{
struct CameraWorldToScreen
{
    geng::Camera camera;
    geng::Point world_point;
    geng::Point expected_screen_point;
};
} // namespace test::camera


class camera_Camera : public test::base::GeoTestBase
{
protected:
    static constexpr double vh = 500.0;
    static constexpr double vw = 800.0;

    void test_world_to_screen(geng::Doc& doc, const test::camera::CameraWorldToScreen& c)
    {
        auto& viewport = doc.reg().ctx().get<geng::Viewport>();
        auto& camera = doc.reg().ctx().get<geng::Camera>();

        viewport = {
            .height = vh,
            .width = vw
        };
        camera = c.camera;

        const auto transform_mtx = geng::camera::get_transform_matrix(doc);
        const auto result_screen_point = geng::camera::world_to_screen(transform_mtx, c.world_point);

        EXPECT_EQ(result_screen_point, c.expected_screen_point);
    }
};

TEST_F(camera_Camera, NoTransformations)
{
    using test::camera::CameraWorldToScreen;

    auto doc = app.get_current_doc();

    const auto c = CameraWorldToScreen{
        .camera = {
            .vec_offset = {0.0, 0.0},
            .scale = 1.0,
            .angle = 0.0,
        },
        .world_point = {0.0, 0.0},
        .expected_screen_point = {vw / 2, vh / 2},
    };

    test_world_to_screen(doc, c);
}

TEST_F(camera_Camera, Pan)
{
    using test::camera::CameraWorldToScreen;

    auto doc = app.get_current_doc();

    const auto c = CameraWorldToScreen{
        .camera = {
            .vec_offset = {200.0, 200.0},
            .scale = 1.0,
            .angle = 0.0,
        },
        .world_point = {250.0, 210.0},
        .expected_screen_point = {vw / 2 + 50.0, vh / 2 - 10.0},
    };

    test_world_to_screen(doc, c);
}

TEST_F(camera_Camera, Zoom)
{
    using test::camera::CameraWorldToScreen;

    auto doc = app.get_current_doc();

    const auto c = CameraWorldToScreen{
        .camera = {
            .vec_offset = {0.0, 0.0},
            .scale = 2.0,
            .angle = 0.0,
        },
        .world_point = {0.0, 0.0},
        .expected_screen_point = {vw, 0.0},
    };

    test_world_to_screen(doc, c);
}

TEST_F(camera_Camera, Rotate)
{
    using test::camera::CameraWorldToScreen;

    auto doc = app.get_current_doc();

    const auto c = CameraWorldToScreen{
        .camera = {
            .vec_offset = {0.0, 0.0},
            .scale = 1.0,
            .angle = geng::math::deg_to_rad(90.0),
        },
        .world_point = {0.0, 0.0},
        .expected_screen_point = {-vh / 2, vh - vw / 2},
    };

    test_world_to_screen(doc, c);
}
