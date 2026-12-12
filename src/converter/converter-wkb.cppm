module;
#include <bit>
#include <cstdint>
#include <span>
#include <vector>
#include <array>
#include <tuple>
#include <ranges>
#include <algorithm>
#include <cstddef>
#include <cmath>
#include <stdexcept>
#include <format>
#include <type_traits>
export module gengine.converter:wkb;
import gengine.types.primitives;

export namespace geng::converter
{
/*!
    @brief
    Reads WKB geometry byte string and translates it into Geometry.

    @throws std::out_of_range
    Byte string ends before specified in header number of components have been parsed.<br>
    Contains offset in bytes on the string and failed to read number of bytes of component.

    @throws std::runtime_error
    Unsupported endian type (other than 1 or 0).<br>

    @throws std::runtime_error
     Unsupported by engine WKB geometry type.<br>
     Contains type in the error message.

    @throws std::runtime_error
    Nan coordinate in the middle of geometry that is not @ref geng::EmptyGeometry.<br>
    Contains offset range in bytes in string `[offset1, offset2]` where Nan is located.

    @throws std::runtime_error
    Outer ring of the polygon is empty when number of rings is specified (non empty polygon).<br>

    @throws std::runtime_error
    Inner ring of the polygon is empty.<br>
    Contains offset in bytes to the inner ring starting from `number_points`.

    @see
    OGC 06-103r4, OpenGIS® Implementation Standard for Geographic information -
    Simple feature access - Part 1: Common architecture,
    Version: 1.2.1,
    § 8.2.8 Description of WKBGeometry representations
 */
[[nodiscard]]
geng::Geometry wkb_to_geom(std::span<const std::byte> wkb_geom);

// [[nodiscard]]
// std::vector<std::byte> geom_to_wkb(const geng::Geometry& geom);
} // namespace geng::converter



/// @cond
namespace geng::converter
{
enum class WKBType : uint32_t
{
    Point = 1,
    LineString,
    Polygon,

};

template<typename Fn>
concept ReadGeometryFn =
std::invocable<Fn> && (
    std::convertible_to<std::invoke_result_t<Fn>, geng::Geometry>   ||
    std::convertible_to<std::invoke_result_t<Fn>, geng::LinearRing> ||
    std::convertible_to<std::invoke_result_t<Fn>, std::vector<geng::Point>>
);

class WKBReader
{
    std::span<const std::byte> geom_bytes;
    size_t offset = 0;
    std::endian byte_order = std::endian::native;

public:
    explicit WKBReader(std::span<const std::byte> wkb_geom_bytes) : geom_bytes(wkb_geom_bytes) {}

    [[nodiscard]]
    geng::Geometry read()
    {
        set_byte_order();

        return read_geometry();
    }

private:
    void set_byte_order()
    {
        const auto geom_byte_order = read_num<uint8_t>();

        if      (geom_byte_order == 1) byte_order = std::endian::little;
        else if (geom_byte_order == 0) byte_order = std::endian::big;
        else throw std::runtime_error("WKBReader: unsupported endiannes.");
    }

    /*!
        The only one interface to read sequence of bytes from `geom_bytes` representing sequece as `A` type.
        Moves offset further on sizeof(A) after read, thus cannot read previous bytes.
     */
    template<typename A>
        requires std::is_arithmetic_v<A>
    A read_num()
    {
        if (offset + sizeof(A) > geom_bytes.size())
        {
            const auto bad_geom_error = std::format("WKBReader: unexpected EOF of geometry byte string.\
                                                     \n Offset on string: {}\
                                                     \n Failed to read number of bytes past offset: {}\
                                                     \n", offset, sizeof(A));
            throw std::out_of_range(bad_geom_error);
        }

        const auto num_bytes_range = geom_bytes.subspan(offset, sizeof(A));
        std::array<std::byte, sizeof(A)> num_bytes;

        std::ranges::copy(num_bytes_range, num_bytes.begin());

        offset += sizeof(A);

        if (byte_order != std::endian::native)
        {
            std::ranges::reverse(num_bytes);
        }

        return std::bit_cast<A>(num_bytes);
    }

    geng::Geometry read_geometry()
    {
        using enum geng::converter::WKBType;

        const auto raw_type = read_num<uint32_t>();
        const auto wkb_geom_type = static_cast<geng::converter::WKBType>(raw_type);

        switch (wkb_geom_type)
        {
            case Point:
                return read_point();

            case LineString:
                return read_line_string();

            case Polygon:
                return read_polygon();

            default:
                throw std::runtime_error(std::format("WKBReader: unsupported WKB geometry type: {}.", raw_type));
        }
    }

    std::tuple<double, double> read_xy()
    {
        const auto x = read_num<double>();
        const auto y = read_num<double>();

        return {x, y};
    }

    void throw_nan_coordinate_error(size_t start_offset, size_t end_offset)
    {
        throw std::runtime_error(
                std::format("WKBReader: NaN coordinate in the middle of geometry in offset on string: [{}, {}].",
                    start_offset, end_offset)
                );
    }

    geng::Geometry read_point()
    {
        const auto [x, y] = read_xy();

        if (std::isnan(x) && std::isnan(y))
        {
            return geng::EmptyGeometry::Point;
        }
        if (std::isnan(x) || std::isnan(y))
        {
            throw_nan_coordinate_error(offset - 2 * sizeof(double), offset);
        }

        return geng::Point(x, y);
    }

    geng::Point read_coordinate()
    {
        const auto [x, y] = read_xy();

        if (std::isnan(x) || std::isnan(y))
        {
            throw_nan_coordinate_error(offset - 2 * sizeof(double), offset);
        }

        return geng::Point(x, y);
    }

    auto read_geom_for_number_view(uint32_t num, ReadGeometryFn auto&& read)
    {
        auto geom_iter = std::views::iota(0u, num);

        auto geom_sequence = geom_iter | std::views::transform([read](auto){
                return read();
                });

        return geom_sequence;
    }

    /*!
        @return
        Would be empty vector on 0 points in the coordinate sequence.
     */
    std::vector<geng::Point> read_coordinate_sequence()
    {
        const auto number_of_points = read_num<uint32_t>();

        auto coordinate_sequece = read_geom_for_number_view(number_of_points, [this](){ return read_coordinate(); });

        return std::ranges::to<std::vector>(coordinate_sequece);
    }

    geng::Geometry read_line_string()
    {
        auto point_sequence = read_coordinate_sequence();

        if (point_sequence.empty())
        {
            return geng::EmptyGeometry::LineString;
        }

        return geng::LineString(std::move(point_sequence));
    }

    geng::Geometry read_polygon()
    {
        const auto number_of_rings = read_num<uint32_t>();

        if (number_of_rings == 0)
        {
            return geng::EmptyGeometry::Polygon;
        }

        auto outer_ring_coordinate_sequence = read_coordinate_sequence();

        if (outer_ring_coordinate_sequence.empty())
        {
            throw std::runtime_error("WKBReader: no coordinates in outer ring of the polygon but polygon is not specified as empty.");
        }

        auto outer_ring = geng::LinearRing(std::move(outer_ring_coordinate_sequence));

        const auto number_of_inner_rings = number_of_rings - 1;

        auto inner_rings_view = read_geom_for_number_view(number_of_inner_rings, [this](){
                auto inner_point_sequence = read_coordinate_sequence();

                if (inner_point_sequence.empty())
                {
                throw std::runtime_error(
                        std::format("WKBReader: no coordinates in inner ring of the polygon at offset to ring: {}",
                            offset - sizeof(uint32_t))
                        );
                }

                return geng::LinearRing(std::move(inner_point_sequence));
                });

        auto vector_inner_rings = std::ranges::to<std::vector>(inner_rings_view);

        return geng::Polygon{std::move(outer_ring), std::move(vector_inner_rings)};
    }
};

geng::Geometry wkb_to_geom(std::span<const std::byte> wkb_geom)
{
    auto wkb_reader = geng::converter::WKBReader(wkb_geom);

    return wkb_reader.read();
}

// std::vector<std::byte> geom_to_wkb(const geng::Geometry& geom)
// {
//
// }
} // namespace geng::converter
/// @endcond
