module;
#include <vector>
#include <utility>
#include <limits>
#include <cstddef>
#include <gtest/gtest.h>
export module geotest:converter_geometrytowkb;
import :table;
import gengine.types.primitives;
import gengine.converter;

namespace test::geometrytowkb
{
using WKBGeom = std::vector<std::byte>;
constexpr std::byte native_endian_byte = static_cast<std::byte>(__BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__);

constexpr std::byte operator""_b(unsigned long long v) noexcept
{
    return static_cast<std::byte>(v);
}

struct GeometryToWKBArrange
{
    const char* name;
    geng::Geometry geom;
    WKBGeom expected_wkb_geom;
};
} // namespace test::geometrytowkb

TEST(converter_GeometryToWKB, NonEmptyValidGeometries)
{
    using namespace test::geometrytowkb;

    const auto geometrytowkb_table = std::vector<GeometryToWKBArrange>{
        {
            .name = "Point",
            .geom = geng::Point(1.5, 2.5),
            .expected_wkb_geom = {
                native_endian_byte,
                0x1_b, 0x0_b, 0x0_b, 0x0_b,
                0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0xf8_b, 0x3f_b,  0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x04_b, 0x40_b,
            },

        },
        {
            .name = "LineString",
            .geom = geng::LineString({{1.5, 2.5}, {3.5, 4.5}, {5.5, 6.5}}),
            .expected_wkb_geom = {
                native_endian_byte,
                0x2_b, 0x0_b, 0x0_b, 0x0_b,
                0x3_b, 0x0_b, 0x0_b, 0x0_b,
                0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0xf8_b, 0x3f_b,  0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x04_b, 0x40_b,
                0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0c_b, 0x40_b,  0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x12_b, 0x40_b,
                0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x16_b, 0x40_b,  0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x1a_b, 0x40_b,
            },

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
            .expected_wkb_geom = {
                native_endian_byte,
                0x3_b, 0x0_b, 0x0_b, 0x0_b,
                0x2_b, 0x0_b, 0x0_b, 0x0_b,
                0x4_b, 0x0_b, 0x0_b, 0x0_b,
                0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0xf8_b, 0x3f_b,  0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x04_b, 0x40_b,
                0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0c_b, 0x40_b,  0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x12_b, 0x40_b,
                0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x16_b, 0x40_b,  0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x1a_b, 0x40_b,
                0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x1e_b, 0x40_b,  0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x21_b, 0x40_b,
                0x4_b, 0x0_b, 0x0_b, 0x0_b,
                0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x23_b, 0x40_b,  0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x25_b, 0x40_b,
                0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x27_b, 0x40_b,  0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x29_b, 0x40_b,
                0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x2b_b, 0x40_b,  0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x2d_b, 0x40_b,
                0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x2f_b, 0x40_b,  0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x80_b, 0x30_b, 0x40_b,
            },

        },
    };

    test::table::run_test_table(geometrytowkb_table, [](const auto& c){
            const auto result_wkb_geometry = geng::converter::geom_to_wkb(c.geom);

            EXPECT_EQ(result_wkb_geometry, c.expected_wkb_geom);
            });
}

TEST(converter_GeometryToWKB, EmptyValidGeometries)
{
    using namespace test::geometrytowkb;

    const auto geometrytowkb_table = std::vector<GeometryToWKBArrange>{
        {
            .name = "Point",
            .geom = geng::EmptyGeometry::Point,
            .expected_wkb_geom = {
                native_endian_byte,
                0x1_b, 0x0_b, 0x0_b, 0x0_b,
                0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0xf8_b, 0x7f_b,  0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0xf8_b, 0x7f_b,
            },
        },
        {
            .name = "LineString",
            .geom = geng::EmptyGeometry::LineString,
            .expected_wkb_geom = {
                native_endian_byte,
                0x2_b, 0x0_b, 0x0_b, 0x0_b,
                0x0_b, 0x0_b, 0x0_b, 0x0_b,
            },
        },
        {
            .name = "Polygon",
            .geom = geng::EmptyGeometry::Polygon,
            .expected_wkb_geom = {
                native_endian_byte,
                0x3_b, 0x0_b, 0x0_b, 0x0_b,
                0x0_b, 0x0_b, 0x0_b, 0x0_b,
            },
        },
    };

    test::table::run_test_table(geometrytowkb_table, [](const auto& c){
            const auto result_wkb_geometry = geng::converter::geom_to_wkb(c.geom);

            EXPECT_EQ(result_wkb_geometry, c.expected_wkb_geom);
            });
}

TEST(converter_GeometryToWKB, NotRealEmptyGeometriesAssert)
{
    using namespace test::geometrytowkb;

    const auto geometrytowkb_table = std::vector<GeometryToWKBArrange>{
        {
            .name = "LineString",
            .geom = geng::LineString(),
            .expected_wkb_geom = {},
        },
        {
            .name = "Polygon",
            .geom = geng::Polygon(),
            .expected_wkb_geom = {},
        },
    };

    test::table::run_test_table(geometrytowkb_table, [](const auto& c){
            EXPECT_DEBUG_DEATH(std::ignore = geng::converter::geom_to_wkb(c.geom), "not a real empty geometry");
            });
}

TEST(converter_GeometryToWKB, NanCoordinateAssert)
{
    constexpr double dnan = std::numeric_limits<double>::quiet_NaN();

    const auto nan_point = geng::Point(dnan, 5.3);

    EXPECT_DEBUG_DEATH(std::ignore = geng::converter::geom_to_wkb(nan_point), "coordinate must be finite");
}
