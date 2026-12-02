module;
#include <cmath>
#include <algorithm>
#include <cstdint>
export module gengine.compare.doubles;
import gengine.types.precision;

export namespace geng
{
[[nodiscard]]
int64_t quantize(double val) noexcept;

[[nodiscard]]
bool is_zero(double val) noexcept;

[[nodiscard]]
bool is_equal(double val1, double val2) noexcept;

[[nodiscard]]
bool is_within(double val, double min, double max) noexcept;
} // namespace geng

export namespace geng::compare
{
class [[nodiscard]] CacheQuantizePrecision;
} // namespace geng::compare



/// @cond
namespace geng
{
thread_local geng::QuantizePrecision quantize_precision = {1e-9, 1e+9};

int64_t quantize(double val) noexcept
{
    return static_cast<int64_t>(std::round(val * quantize_precision.inverted_eps));
}

bool is_zero(double val) noexcept
{
    return geng::quantize(val) == 0;
}

bool is_equal(double val1, double val2) noexcept
{
    return geng::quantize(val1) == geng::quantize(val2);
}

bool is_within(double val, double min, double max) noexcept
{
    const auto [actual_min, actual_max] = std::minmax(min, max);

    const auto qval = geng::quantize(val);
    const auto qmin = geng::quantize(actual_min);
    const auto qmax = geng::quantize(actual_max);

    return qmin <= qval && qval <= qmax;
}
} // namespace geng
/// @endcond

namespace geng::compare
{
class CacheQuantizePrecision
{
    geng::QuantizePrecision previous_precision;

public:
    explicit CacheQuantizePrecision(geng::QuantizePrecision prec) noexcept
    {
        previous_precision = quantize_precision;
        quantize_precision = prec;
    }

    CacheQuantizePrecision(const CacheQuantizePrecision&) = delete;
    CacheQuantizePrecision(CacheQuantizePrecision&&)      = delete;

    CacheQuantizePrecision& operator=(const CacheQuantizePrecision&) = delete;
    CacheQuantizePrecision& operator=(CacheQuantizePrecision&&)      = delete;

    ~CacheQuantizePrecision()
    {
        quantize_precision = previous_precision;
    }
};
} // namespace geng::compare
