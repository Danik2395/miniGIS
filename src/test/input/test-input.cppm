module;
#include <gtest/gtest.h>
export module geotest:input;
import :base;
import gengine.types;
import gengine.camera;
import gengine.input;

class input_Screenmovement : public test::base::GeoTestBase
{
protected:
    static constexpr double vh = 500.0;
    static constexpr double vw = 800.0;

    template<typename Fn>
    void test_anchor_point_is_the_same_before_and_after_move(geng::Doc& doc, geng::Point client_anchor_p, Fn transform)
    {
        geng::input::update_viewport(doc, vh, vw);

        const auto transform_mtx_before_transform = geng::camera::get_transform_matrix(doc);
        const auto world_point_before_transform = geng::camera::screen_to_world(transform_mtx_before_transform, client_anchor_p);

        transform();

        const auto transform_mtx_after_transform = geng::camera::get_transform_matrix(doc);
        const auto world_point_after_transform = geng::camera::screen_to_world(transform_mtx_after_transform, client_anchor_p);

        EXPECT_EQ(world_point_before_transform, world_point_after_transform);
    }
};

TEST_F(input_Screenmovement, ZoomByCursorAnchored)
{
    auto doc = app.get_current_doc();

    const auto mouse_pos_in_client = geng::Point{200.0, 300.0};
    const auto scale = 2.0;

    test_anchor_point_is_the_same_before_and_after_move(doc, mouse_pos_in_client, [&doc, scale, mouse_pos_in_client](){
            geng::input::update_mouse(doc, mouse_pos_in_client, {});
            geng::input::zoom_by(doc, scale);
            });
}

TEST_F(input_Screenmovement, ZoomByZeroFactorAssert)
{
    auto doc = app.get_current_doc();

    const auto zero_scale = 0.0;

    EXPECT_DEBUG_DEATH(geng::input::zoom_by(doc, zero_scale), "factor must be above zero");
}

TEST_F(input_Screenmovement, ZoomToCursorAnchored)
{
    auto doc = app.get_current_doc();

    const auto mouse_pos_in_client = geng::Point{200.0, 300.0};
    const auto fraction = 0.2;

    test_anchor_point_is_the_same_before_and_after_move(doc, mouse_pos_in_client, [&doc, fraction, mouse_pos_in_client](){
            geng::input::update_mouse(doc, mouse_pos_in_client, {});
            geng::input::zoom_to(doc, fraction);
            });
}

TEST_F(input_Screenmovement, ZoomToZeroFactorAssert)
{
    auto doc = app.get_current_doc();

    const auto zero_fraction = 0.0;

    EXPECT_DEBUG_DEATH(geng::input::zoom_to(doc, zero_fraction), "factor must be above zero");
}

TEST_F(input_Screenmovement, RotateToViewportCenterAnchored)
{
    auto doc = app.get_current_doc();

    const auto screen_center_p = geng::Point{vw / 2.0, vh / 2.0};
    const auto angle_rotate_to = 135.0;

    test_anchor_point_is_the_same_before_and_after_move(doc, screen_center_p, [&doc, angle_rotate_to](){ geng::input::rotate_to(doc, angle_rotate_to); });
}
