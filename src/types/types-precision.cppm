export module gengine.types.precision;

export namespace geng
{
struct [[nodiscard]] Precision
{
    double eps          = 1e-9;
    double inverted_eps = 1e+9;
};

struct [[nodiscard]] QuantizePrecision : public Precision {};
} // namespace geng
