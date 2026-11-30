module;
#include <gtest/gtest.h>
export module geotest:types_segment;
import gengine.types;

TEST(types_Segment, SegmentsEqualReturnTrue)
{
    // п.64
    const auto p0 = geng::Point{4.0, 3.0};
    const auto p1 = geng::Point{6.8, 6.8};
    const auto seg1 = geng::Segment{p0, p1};
    const auto seg2 = geng::Segment{p0, p1};

    const auto is_seg_equal = seg1 == seg2;

    EXPECT_TRUE(is_seg_equal);
}
