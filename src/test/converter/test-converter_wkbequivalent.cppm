module;
#include <vector>
#include <gtest/gtest.h>
export module geotest:converter_wkbequivalent;
import :table;
import gengine.types.primitives;
import gengine.converter;

namespace test::converter::wkbequivalent
{
struct WKBEquivalentArrange
{
    const char* name;
    geng::Geometry geom;
};
} // namespace test::converter::wkbequivalent

TEST(converter_WKBConverterFunctionsEquivalent, NonEmptyValidGeometries)
{
    using namespace test::converter::wkbequivalent;

    const auto example_table = std::vector<WKBEquivalentArrange>{
        {
            .name = "Point",
            .geom = geng::Point(1.3, 9.3),
        },
        {
            .name = "LineString",
            .geom = geng::LineString({{1.5, 2.5}, {3.5, 4.5}, {5.5, 6.5}}),
        },
        {
            .name = "Polygon",
            .geom = geng::Polygon({
                {
                    {1.5, 2.5}, {3.5, 4.5}, {5.5, 6.5}, {7.5, 8.5},
                },
                {
                    {
                        {9.5, 10.5}, {11.5, 12.5}, {13.5, 14.5}, {15.5, 16.5},
                    },
                }
            }),
        },
    };

    test::table::run_test_table(example_table, [](const auto& c){
            const auto wkb_geometry = geng::converter::geom_to_wkb(c.geom);
            const auto result_geometry = geng::converter::wkb_to_geom(wkb_geometry);

            EXPECT_EQ(result_geometry, c.geom);
            });
}

TEST(converter_WKBConverterFunctionsEquivalent, EmptyValidGeometries)
{
    using namespace test::converter::wkbequivalent;

    const auto example_table = std::vector<WKBEquivalentArrange>{
        {
            .name = "Point",
            .geom = geng::EmptyGeometry::Point,
        },
        {
            .name = "LineString",
            .geom = geng::EmptyGeometry::LineString,
        },
        {
            .name = "Polygon",
            .geom = geng::EmptyGeometry::Polygon,
        },
    };

    test::table::run_test_table(example_table, [](const auto& c){
            const auto wkb_geometry = geng::converter::geom_to_wkb(c.geom);
            const auto result_geometry = geng::converter::wkb_to_geom(wkb_geometry);

            EXPECT_EQ(result_geometry, c.geom);
            });
}
