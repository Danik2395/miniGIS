module;
#include <cmath>
#include <utility>
#include <gtest/gtest.h>
export module geotest:types_vec2;
import gengine.types;
import gengine.math.angles;

namespace test::vec2
{
void expect_vec_eq(const geng::Vec2 vec, double x, double y)
{
    EXPECT_DOUBLE_EQ(vec.x, x);
    EXPECT_DOUBLE_EQ(vec.y, y);
}

void expect_vec_eq(const geng::Vec2 vec1, const geng::Vec2 vec2)
{
    expect_vec_eq(vec1, vec2.x, vec2.y);
}
} // namespace test::vec2

TEST(types_Vec2, ConstructorArgsFromPoints)
{
    const auto p0 = geng::Point{3.0, 2.0};
    const auto p1 = geng::Point{5.8, 5.8};
    const auto expected_vec = geng::Vec2{2.8, 3.8};

    const auto vec = geng::Vec2{p0, p1};

    test::vec2::expect_vec_eq(vec, expected_vec);
}

TEST(types_Vec2, ConstructorListFromPoints)
{
    const auto p0 = geng::Point{4.0, 3.0};
    const auto p1 = geng::Point{6.8, 6.8};
    const auto expected_vec = geng::Vec2{2.8, 3.8};

    const auto vec = geng::Vec2{p0, p1};

    test::vec2::expect_vec_eq(vec, expected_vec);
}

TEST(types_Vec2, ConstructorListWrongSizeAssert)
{
    ASSERT_DEBUG_DEATH(std::ignore = geng::Vec2{geng::Point{}}, "must be 2 points");
}

TEST(types_Vec2, DotProduct)
{
    const auto v1 = geng::Vec2{1.0, 2.0};
    const auto v2 = geng::Vec2{3.0, 4.0};

    const auto dot_product = v1 * v2;
    const auto dot_product_swap_order = v1 * v2;

    EXPECT_DOUBLE_EQ(dot_product, 11.0);
    EXPECT_DOUBLE_EQ(dot_product_swap_order, 11.0);
}

TEST(types_Vec2, MultiplyScalar)
{
    const auto vec = geng::Vec2{1.0, -2.0};
    const auto scalar = 3.0;

    const auto result_vec = vec * scalar;

    test::vec2::expect_vec_eq(result_vec, 3.0, -6.0);
}

TEST(types_Vec2, Addition)
{
    const auto v1 = geng::Vec2{1.0, 2.0};
    const auto v2 = geng::Vec2{3.0, 4.0};

    const auto result_vec = v1 + v2;

    test::vec2::expect_vec_eq(result_vec, 4.0, 6.0);
}

TEST(types_Vec2, Subtraction)
{
    const auto v1 = geng::Vec2{5.0, 8.0};
    const auto v2 = geng::Vec2{3.0, 4.0};

    const auto result_vec = v1 - v2;

     test::vec2::expect_vec_eq(result_vec, 2.0, 4.0);
}

TEST(types_Vec2, Length)
{
    const auto vec = geng::Vec2{3.0, 4.0};
    const auto expected_length = 5.0;

    const auto vec_length = vec.length();

    EXPECT_DOUBLE_EQ(vec_length, expected_length);
}

TEST(types_Vec2, Projection)
{
    const auto vec_projecting = geng::Vec2{2.0, 0.0};
    const auto vec_projected = geng::Vec2{5.0, 9.0};
    const auto expected_projection = 5.0;

    const auto projection = vec_projecting.projection(vec_projected);

    EXPECT_DOUBLE_EQ(projection, expected_projection);
}

TEST(types_Vec2, Rotate)
{
    const auto v = geng::Vec2{3.0, 1.0};
    const auto expected_vec_rotation = geng::Vec2{std::sqrt(2), 2 * std::sqrt(2)};
    const auto radians = geng::math::deg_to_rad(45.0);

    const auto result_vec_rotation = v.rotate(radians);

    test::vec2::expect_vec_eq(result_vec_rotation, expected_vec_rotation);
}

TEST(types_Vec2, RotateKeepLengthUnchanged)
{
    const auto v = geng::Vec2{3.0, 1.0};
    const auto radians = geng::math::deg_to_rad(90.0);
    const auto length_before_rotate = v.length();

    const auto v_rotated = v.rotate(radians);
    const auto length_after_rotate = v_rotated.length();

    EXPECT_DOUBLE_EQ(length_before_rotate, length_after_rotate);
}
