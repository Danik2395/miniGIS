module;
#include <utility>
#include <gtest/gtest.h>
export module geotest:math_vectorops;
import gengine.types;
import gengine.math;

TEST(math_ProjCoeff, ValidVectors)
{
    const auto vec_projecting = geng::Vec2{2.648, 0.0};
    const auto vec_projected  = geng::Vec2{1.324, 9.8};
    const double expected_coeff = 0.5;

    const auto result_coeff = geng::math::proj_coeff(vec_projecting, vec_projected);

    EXPECT_DOUBLE_EQ(expected_coeff, result_coeff);
}

TEST(math_ProjCoeff, DegeneratedProjectingVectorAssert)
{
    const auto vec_projecting = geng::Vec2{0.0, 0.0};
    const auto vec_projected  = geng::Vec2{2.648, 0.0};

    ASSERT_DEBUG_DEATH(std::ignore = geng::math::proj_coeff(vec_projecting, vec_projected), "projecting must be non-zero");
}

TEST(math_CrossProduct, ValidVectors)
{
    const auto vec1 = geng::Vec2{2.648, 4.0};
    const auto vec2 = geng::Vec2{1.324, 9.8};
    const auto expected_cross = 20.6544;

    const auto result_cross = geng::math::cross(vec1, vec2);

    EXPECT_DOUBLE_EQ(result_cross, expected_cross);
}
