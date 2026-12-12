module;
#include <bit>
#include <limits>
#include <concepts>
#include <vector>
#include <cstddef>
#include <stdexcept>
#include <gtest/gtest.h>
#include <gmock/gmock.h>
export module geotest:converter_wkbtogeometry;
import :table;
import :throwing;
import gengine.types.primitives;
import gengine.converter;

namespace test::converter::wkbtogeometry
{
using WKBGeom = std::vector<std::byte>;
constexpr std::byte native_endian_byte = static_cast<std::byte>(__BYTE_ORDER__ == __ORDER_LITTLE_ENDIAN__);
constexpr double dnan = std::numeric_limits<double>::quiet_NaN();

constexpr std::byte operator""_b(unsigned long long v) noexcept
{
    return static_cast<std::byte>(v);
}

struct ValidGeometryArrange
{
    const char* name;
    WKBGeom wkb_geom;
    geng::Geometry expected_geometry;
};

struct InvalidGeometryArrange
{
    const char* name;
    WKBGeom wkb_geom;
    const char* throw_find_regex;
};

template<typename B>
concept Builder = requires (B b, WKBGeom& v, const WKBGeom& cv) {
    { b(v) } -> std::same_as<void>;
    requires !requires { b(cv); }; // Possible because of copying const T& when param is T
};

WKBGeom wkb_from_builder(Builder auto&& builder)
{
    WKBGeom wkb_geometry;

    builder(wkb_geometry);

    return wkb_geometry;
}

template<typename A>
    requires std::is_arithmetic_v<A>
void apb(WKBGeom& geom, A num)
{
    const auto bytes = std::bit_cast<std::array<std::byte, sizeof(A)>>(num);

    geom.append_range(bytes);
}
} // namespace test::converter::wkbtogeometry

TEST(converter_WKBToGeometry, NonEmptyValidGeometries)
{
    using namespace test::converter::wkbtogeometry;

    const auto non_empty_valid_geometries_table = std::vector<ValidGeometryArrange>{
        {
            .name = "PointNDR",
            .wkb_geom = {
                0x1_b,
                0x1_b, 0x0_b, 0x0_b, 0x0_b,
                0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0xf8_b, 0x3f_b,  0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x04_b, 0x40_b,
            },
            .expected_geometry = geng::Point(1.5, 2.5),
        },
        {
            .name = "PointXDR",
            .wkb_geom = {
                0x0_b,
                0x0_b, 0x0_b, 0x0_b, 0x1_b,
                0x3f_b, 0xf8_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b,  0x40_b, 0x04_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b, 0x0_b,
            },
            .expected_geometry = geng::Point(1.5, 2.5),
        },
        {
            .name = "LineString",
            .wkb_geom = wkb_from_builder([](WKBGeom& geom){
                    apb(geom, uint8_t(native_endian_byte));
                    apb(geom, uint32_t(2));
                    apb(geom, uint32_t(3));
                    apb(geom, 1.5); apb(geom, 2.5);
                    apb(geom, 3.5); apb(geom, 4.5);
                    apb(geom, 5.5); apb(geom, 6.5);
                    }),
            .expected_geometry = geng::LineString({{1.5, 2.5}, {3.5, 4.5}, {5.5, 6.5}}),
        },
        {
            .name = "Polygon",
            .wkb_geom = wkb_from_builder([](WKBGeom& geom){
                    apb(geom, uint8_t(native_endian_byte));
                    apb(geom, uint32_t(3));
                    apb(geom, uint32_t(2));
                    apb(geom, uint32_t(4));
                    apb(geom, 1.5); apb(geom, 2.5);
                    apb(geom, 3.5); apb(geom, 4.5);
                    apb(geom, 5.5); apb(geom, 6.5);
                    apb(geom, 7.5); apb(geom, 8.5);
                    apb(geom, uint32_t(4));
                    apb(geom, 9.5); apb(geom, 10.5);
                    apb(geom, 11.5); apb(geom, 12.5);
                    apb(geom, 13.5); apb(geom, 14.5);
                    apb(geom, 15.5); apb(geom, 16.5);
                    }),
            .expected_geometry = geng::Polygon{
                {
                    {1.5, 2.5}, {3.5, 4.5}, {5.5, 6.5}, {7.5, 8.5},
                },
                {
                    {
                        {9.5, 10.5}, {11.5, 12.5}, {13.5, 14.5}, {15.5, 16.5},
                    },
                }
            },
        },
    };

    test::table::run_test_table(non_empty_valid_geometries_table, [](const auto& c){
            const auto result_geometry = geng::converter::wkb_to_geom(c.wkb_geom);

            EXPECT_EQ(result_geometry, c.expected_geometry);
            });
}

TEST(converter_WKBToGeometry, EmptyValidGeometries)
{
    using namespace test::converter::wkbtogeometry;

    const auto empty_valid_geometries_table = std::vector<ValidGeometryArrange>{
        {
            .name = "Point",
            .wkb_geom = wkb_from_builder([](WKBGeom& geom){
                    apb(geom, uint8_t(native_endian_byte));
                    apb(geom, uint32_t(1));
                    apb(geom, dnan); apb(geom, dnan);
                    }),
            .expected_geometry = geng::EmptyGeometry::Point,
        },
        {
            .name = "LineString",
            .wkb_geom = wkb_from_builder([](WKBGeom& geom){
                    apb(geom, uint8_t(native_endian_byte));
                    apb(geom, uint32_t(2));
                    apb(geom, uint32_t(0));
                    }),
            .expected_geometry = geng::EmptyGeometry::LineString,
        },
        {
            .name = "Polygon",
            .wkb_geom = wkb_from_builder([](WKBGeom& geom){
                    apb(geom, uint8_t(native_endian_byte));
                    apb(geom, uint32_t(3));
                    apb(geom, uint32_t(0));
                    }),
            .expected_geometry = geng::EmptyGeometry::Polygon,
        },
    };

    test::table::run_test_table(empty_valid_geometries_table, [](const auto& c){
            const auto result_geometry = geng::converter::wkb_to_geom(c.wkb_geom);

            EXPECT_EQ(result_geometry, c.expected_geometry);
            });
}

TEST(converter_WKBToGeometry, UnsupportedEndiannesException)
{
    using namespace test::converter::wkbtogeometry;

    const auto geom_with_unsupported_endiannes = wkb_from_builder([](WKBGeom& geom){
            apb(geom, uint8_t(3));
            apb(geom, uint32_t(1));
            apb(geom, 1.3); apb(geom, 9.3);
            });

    test::throwing::expect_throw<std::runtime_error>("unsupported endiannes",
                                                     &geng::converter::wkb_to_geom,
                                                     geom_with_unsupported_endiannes);
}

TEST(converter_WKBToGeometry, UnsupportedGeometryTypeException)
{
    using namespace test::converter::wkbtogeometry;

    const auto geom_with_unsupported_type = wkb_from_builder([](WKBGeom& geom){
            apb(geom, uint8_t(native_endian_byte));
            apb(geom, uint32_t(999));
            apb(geom, 1.3); apb(geom, 9.3);
            });

    test::throwing::expect_throw<std::runtime_error>("unsupported WKB geometry",
                                                     &geng::converter::wkb_to_geom,
                                                     geom_with_unsupported_type);
}

TEST(converter_WKBToGeometry, NanInTheMiddleOfGeometryException)
{
    using namespace test::converter::wkbtogeometry;

    const auto nan_in_the_middle_of_geometry_table = std::vector<InvalidGeometryArrange>{
        {
            .name = "NanCoordinateInPoint",
            .wkb_geom = wkb_from_builder([](WKBGeom& geom){
                    apb(geom, uint8_t(native_endian_byte));
                    apb(geom, uint32_t(1));
                    apb(geom, 0.1); apb(geom, dnan);
                    }),
            .throw_find_regex = "NaN coordinate.*: \\[5, 21\\]",
        },
        {
            .name = "NanCoordinateInLineString",
            .wkb_geom = wkb_from_builder([](WKBGeom& geom){
                    apb(geom, uint8_t(native_endian_byte));
                    apb(geom, uint32_t(2));
                    apb(geom, uint32_t(5));
                    apb(geom, 1.5); apb(geom, 2.5);
                    apb(geom, 3.5); apb(geom, 4.5);
                    apb(geom, dnan); apb(geom, 5.5);
                    apb(geom, 5.5); apb(geom, 6.5);
                    }),
            .throw_find_regex = "NaN coordinate.*: \\[41, 57\\]",
        },
    };

    test::table::run_test_table(nan_in_the_middle_of_geometry_table, [](const auto& c){
        test::throwing::expect_throw<std::runtime_error>(c.throw_find_regex,
                                                         &geng::converter::wkb_to_geom,
                                                         c.wkb_geom);
            });
}

TEST(converter_WKBToGeometry, UnexpectedEofOfGeometryException)
{
    using namespace test::converter::wkbtogeometry;

    const auto unexpected_eof_of_geometry_table = std::vector<InvalidGeometryArrange>{
        {
            .name = "NoGeometry",
            .wkb_geom = wkb_from_builder([](WKBGeom&){}),
            .throw_find_regex = "unexpected EOF.*Offset on string: 0.*bytes past offset: 1",
        },
        {
            .name = "EofOnEndiannes",
            .wkb_geom = wkb_from_builder([](WKBGeom& geom){
                    apb(geom, uint8_t(native_endian_byte));
                    }),
            .throw_find_regex = "unexpected EOF.*Offset on string: 1.*bytes past offset: 4",
        },
        {
            .name = "EofOnType",
            .wkb_geom = wkb_from_builder([](WKBGeom& geom){
                    apb(geom, uint8_t(native_endian_byte));
                    apb(geom, uint32_t(1));
                    }),
            .throw_find_regex = "unexpected EOF.*Offset on string: 5.*bytes past offset: 8",
        },
        {
            .name = "EofOnCoordinate",
            .wkb_geom = wkb_from_builder([](WKBGeom& geom){
                    apb(geom, uint8_t(native_endian_byte));
                    apb(geom, uint32_t(2));
                    apb(geom, uint32_t(5));
                    apb(geom, 1.3); apb(geom, 9.3);
                    apb(geom, 1.5); apb(geom, 2.5);
                    apb(geom, 3.5); apb(geom, 4.5);
                    }),
            .throw_find_regex = "unexpected EOF.*Offset on string: 57.*bytes past offset: 8",
        }
    };

    test::table::run_test_table(unexpected_eof_of_geometry_table, [](const auto& c){
        test::throwing::expect_throw<std::out_of_range>(c.throw_find_regex,
                                                         &geng::converter::wkb_to_geom,
                                                         c.wkb_geom);
            });
}

TEST(converter_WKBToGeometry, InvalidPolygon)
{
    using namespace test::converter::wkbtogeometry;

    const auto invalid_polygon_table = std::vector<InvalidGeometryArrange>{
        {
            .name = "InnerRingOfThePolygonIsEmptyGeometryException",
            .wkb_geom = wkb_from_builder([](WKBGeom& geom){
                    apb(geom, uint8_t(native_endian_byte));
                    apb(geom, uint32_t(3));
                    apb(geom, uint32_t(2));
                    apb(geom, uint32_t(4));
                    apb(geom, 1.5); apb(geom, 2.5);
                    apb(geom, 3.5); apb(geom, 4.5);
                    apb(geom, 5.5); apb(geom, 6.5);
                    apb(geom, 7.5); apb(geom, 8.5);
                    apb(geom, uint32_t(0));
                    apb(geom, uint32_t(4));
                    apb(geom, 9.5); apb(geom, 10.5);
                    apb(geom, 11.5); apb(geom, 12.5);
                    apb(geom, 13.5); apb(geom, 14.5);
                    apb(geom, 15.5); apb(geom, 16.5);
                    }),
            .throw_find_regex = "no coordinates in inner ring.*offset to ring: 77",
        },
        {
            .name = "InnerRingOfThePolygonIsEmptyGeometryException",
            .wkb_geom = wkb_from_builder([](WKBGeom& geom){
                    apb(geom, uint8_t(native_endian_byte));
                    apb(geom, uint32_t(3));
                    apb(geom, uint32_t(1));
                    apb(geom, uint32_t(0));
                    }),
            .throw_find_regex = "no coordinates in outer ring",
        }
    };

    test::table::run_test_table(invalid_polygon_table, [](const auto& c){
        test::throwing::expect_throw<std::runtime_error>(c.throw_find_regex,
                                                         &geng::converter::wkb_to_geom,
                                                         c.wkb_geom);
            });
}
