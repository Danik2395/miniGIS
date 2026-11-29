module;
#include <cmath>
#include <vector>
#include <numbers>
#include <gtest/gtest.h>
export module geotest:math_angles;
import :table;
import gengine.types;
import gengine.math.angles;
import gengine.compare;

namespace test::angles
{
struct AnglesNormalizationArrange
{
    const char* name;
    const double ang;
    const double expected_normalize_ang;
};

struct ShortestAnglesDiffArrange
{
    const char* name;
    const double ang0;
    const double ang1;
    const double expected_diff_ang;
};
} // namespace test::angles

TEST(math_Angles, AnglesNormalization)
{
    using test::angles::AnglesNormalizationArrange;
    using std::numbers::pi;

    const std::vector<AnglesNormalizationArrange> angles_normalization_table = {
        {
            .name = "ZeroIncluded",
            .ang = 0.0,
            .expected_normalize_ang = 0.0,
        },
        {
            .name = "2PiNotIncluded",
            .ang = 2 * pi,
            .expected_normalize_ang = 0.0,
        },
        {
            .name = "NearMinusZeroIs2PiBecauseItPassesLessThanZeroncondition",
            .ang = -1e-16,
            .expected_normalize_ang = 2 * pi,
        },
        {
            .name = "NoNegativeAngles",
            .ang = geng::math::deg_to_rad(-45.0),
            .expected_normalize_ang = geng::math::deg_to_rad(315.0),
        },
        {
            .name = "NanTolerant",
            .ang = NAN,
            .expected_normalize_ang = NAN,
        },
    };

    test::table::run_test_table(angles_normalization_table, [](const AnglesNormalizationArrange& c){
            const double result_normalized_ang = geng::math::normalize_angle(c.ang);

            EXPECT_TRUE(geng::is_equal(result_normalized_ang, c.expected_normalize_ang));
            });
}

TEST(math_Angles, ShortestAnglesDiff)
{
    using test::angles::ShortestAnglesDiffArrange;
    using std::numbers::pi;

    const std::vector<ShortestAnglesDiffArrange> shortest_angles_diff_table = {
        {
            .name = "LittleBeforePiAngleToZeroAngle",
            .ang0 = pi - 0.05,
            .ang1 = 0.0,
            .expected_diff_ang = -(pi - 0.05),
        },
        {
            .name = "LittleAfterPiAngleToZeroAngle",
            .ang0 = pi + 0.05,
            .ang1 = 0.0,
            .expected_diff_ang = -(-pi + 0.05),
        },
        {
            .name = "PositiveAngOverZeroToPozitiveAngNotNegativeDiff",
            .ang0 = geng::math::deg_to_rad(350.0),
            .ang1 = geng::math::deg_to_rad(10.0),
            .expected_diff_ang = geng::math::deg_to_rad(20.0),
        },
        {
            .name = "PiEdgeAssymetric",
            .ang0 = 0,
            .ang1 = pi,
            .expected_diff_ang = pi,
        },
        {
            .name = "NegativePiEdgeAssymetric",
            .ang0 = 0,
            .ang1 = -pi,
            .expected_diff_ang = -pi,
        },
    };

    test::table::run_test_table(shortest_angles_diff_table, [](const ShortestAnglesDiffArrange& c){
            const double result_diff_ang = geng::math::shortest_angle_diff(c.ang0, c.ang1);

            EXPECT_TRUE(geng::is_equal(result_diff_ang, c.expected_diff_ang));
            });
}

TEST(math_Angles, RadToDeg)
{
    using std::numbers::pi;

    const double rad_ang = pi / 4;
    const double expected_deg_ang = 45.0;

    const double result_deg_ang = geng::math::rad_to_deg(rad_ang);

    EXPECT_DOUBLE_EQ(result_deg_ang, expected_deg_ang);
}

TEST(math_Angles, DegToRad)
{
    using std::numbers::pi;

    const double deg_ang = 45.0;
    const double expected_rad_ang = pi / 4;

    const double result_rad_ang = geng::math::deg_to_rad(deg_ang);

    EXPECT_DOUBLE_EQ(result_rad_ang, expected_rad_ang);
}
