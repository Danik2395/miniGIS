module;
#include <bit>
#include <cstdint>
#include <span>
#include <vector>
#include <array>
#include <ranges>
#include <algorithm>
#include <cstddef>
#include <stdexcept>
#include <format>
#include <type_traits>
export module gengine.converter:wkb;
import gengine.types.primitives;

export namespace geng::convert
{
/*!
    @brief
    Reads WKB geometry byte string and translates it into Geometry.

    @throws std::out_of_range
    Byte string ends before specified id header number of components have been parsed.<br>
    Message contains offset on the string and failed to read number of bytes of component.

    @throws std::runtime_error
    Unsupported endian type (other than 1 or 0).<br>
    Unsupported by engine WKB geometry type.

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
} // namespace geng::convert



/// @cond
namespace geng::convert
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
            throw std::out_of_range(std::format("WKBReader: unexpected EOF of geometry byte string.\n\
                                                          Offset on string: {}\n\
                                                          Failed to read number of bytes past offset: {}\n",
                                                          offset, sizeof(A)));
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
        using enum geng::convert::WKBType;

        const auto raw_type = read_num<uint32_t>();
        const auto wkb_geom_type = static_cast<geng::convert::WKBType>(raw_type);

        switch (wkb_geom_type)
        {
            case Point:
                return read_point();

            case LineString:
                return read_line_string();

            case Polygon:
                return read_polygon();

            default:
                throw std::runtime_error("WKBReader: unsupported WKB geometry type.");
        }
    }

    geng::Point read_point()
    {
        const auto x = read_num<double>();
        const auto y = read_num<double>();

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

    std::vector<geng::Point> read_coordinate_sequence()
    {
        const auto number_of_points = read_num<uint32_t>();

        auto point_sequence = read_geom_for_number_view(number_of_points, [this](){ return read_point(); });

        return std::ranges::to<std::vector>(point_sequence);
    }

    geng::LineString read_line_string()
    {
        auto point_sequence = read_coordinate_sequence();
        return geng::LineString(std::move(point_sequence));
    }

    geng::Polygon read_polygon()
    {
        const auto number_of_rings = read_num<uint32_t>();
        const auto number_of_inner_rings = number_of_rings - 1;

        auto inner_rings_view = read_geom_for_number_view(number_of_inner_rings, [this](){
                auto point_sequence =  read_coordinate_sequence();
                return geng::LinearRing(std::move(point_sequence));
                });

        auto outer_ring_point_sequence = read_coordinate_sequence();
        auto outer_ring = geng::LinearRing(std::move(outer_ring_point_sequence));

        auto vector_inner_rings = std::ranges::to<std::vector>(inner_rings_view);

        return {std::move(outer_ring), std::move(vector_inner_rings)};
    }
};

geng::Geometry wkb_to_geom(std::span<const std::byte> wkb_geom)
{
    auto wkb_reader = geng::convert::WKBReader(wkb_geom);

    return wkb_reader.read();
}

// std::vector<std::byte> geom_to_wkb(const geng::Geometry& geom)
// {
//
// }
} // namespace geng::convert
/// @endcond
