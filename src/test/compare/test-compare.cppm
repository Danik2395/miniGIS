module;
#include <cstdint>
#include <string>
#include <gtest/gtest.h>
export module geotest:compare;
import :table;
import gengine.types;
import gengine.compare;

namespace test::quantize
{
struct [[nodiscard]] QuantizeArrange
{
    const char* name;
    double raw_num;
    int64_t expected_quantized;
};
} // namespace test::quantize

TEST(compare_Quantize, ValidNumbers)
{
    using test::quantize::QuantizeArrange;

    const auto quantize_table = std::vector<QuantizeArrange>{
        {
            .name = "Positive",
            .raw_num = 59.123456,
            .expected_quantized = 59123456000,
        },

        {
            .name = "QuantizeToUpperDigit",
            .raw_num = 59.9876543215,
            .expected_quantized = 59987654322,
        },

        {
            .name = "QuantizeToLowerDigit",
            .raw_num = 59.9876543214,
            .expected_quantized = 59987654321,
        },

        {
            .name = "Negative",
            .raw_num = -74.9876,
            .expected_quantized = -74987600000,
        },
    };

    test::table::run_test_table(quantize_table, [](const auto& c){
            const auto actual_quantize = geng::quantize(c.raw_num);

            EXPECT_EQ(c.expected_quantized, actual_quantize);
            });
}

TEST(compare_Predicates, IsZeroScalarReturnTrue)
{
    const auto zero = 0.0;

    const auto result_is_zero = geng::is_zero(zero);

    EXPECT_TRUE(result_is_zero);
}

TEST(compare_Predicates, IsZeroScalarReturnFalse)
{
    const auto non_zero = 1.0;

    const auto result_non_zero = geng::is_zero(non_zero);

    EXPECT_FALSE(result_non_zero);
}

TEST(compare_Predicates, IsZeroVecReturnTrue)
{
    const auto zero_vec = geng::Vec2{0.0, 0.0};

    const auto result_is_zero_vec = geng::is_zero(zero_vec);

    EXPECT_TRUE(result_is_zero_vec);
}

TEST(compare_Predicates, IsZeroVecReturnFalse)
{
    const auto non_zero_vec = geng::Vec2{1.0, 1.0};

    const auto result_is_zero_vec = geng::is_zero(non_zero_vec);

    EXPECT_FALSE(result_is_zero_vec);
}

TEST(compare_Predicates, IsEqualScalarReturnTrueActualEqual)
{
    const auto v1 = 5.005844;

    const auto result_is_equal = geng::is_equal(v1, v1);

    EXPECT_TRUE(result_is_equal);
}

TEST(compare_Predicates, IsEqualScalarReturnTrueDifferentDigitsAfterDefaultPrecision)
{
    const auto v1 = 5.000844 + 0.123e-9;
    const auto v2 = 5.000844 + 0.321e-9;

    const auto result_is_equal = geng::is_equal(v1, v2);

    EXPECT_TRUE(result_is_equal);
}

TEST(compare_Predicates, IsEqualScalarReturnFalse)
{
    const auto v1 = 5.000844000;
    const auto v2 = 5.000844005;

    const auto result_is_equal = geng::is_equal(v1, v2);

    EXPECT_FALSE(result_is_equal);
}

TEST(compare_Predicates, IsWithinScalarReturnTrueCorrectOrder)
{
    const auto min = 5.000744;
    const auto max = 5.000844;
    const auto val_within = 5.00075;

    const auto result_is_within = geng::is_within(val_within, min, max);

    EXPECT_TRUE(result_is_within);
}

TEST(compare_Predicates, IsWithinScalarReturnTrueSwapOrder)
{
    const auto min = 5.000744;
    const auto max = 5.000844;
    const auto val_within = 5.00075;

    const auto result_is_within = geng::is_within(val_within, max, min);

    EXPECT_TRUE(result_is_within);
}

TEST(compare_Predicates, IsWithinScalarReturnFalseCorrectOrderValGreater)
{
    const auto min = 5.000744;
    const auto max = 5.000844;
    const auto val_not_within = 6.0;

    auto result_is_within = geng::is_within(val_not_within, min, max);

    EXPECT_FALSE(result_is_within);
}

TEST(compare_Predicates, IsWithinScalarReturnFalseSwapOrderValLess)
{
    const auto min = 5.000744;
    const auto max = 5.000844;
    const auto val_not_within = 3.0;

    const auto result_is_within = geng::is_within(val_not_within, max, min);

    EXPECT_FALSE(result_is_within);
}

TEST(compare_Predicates, CustomQuantizePrecisionIsEqualScalar)
{
    const auto v1 = 5.000844;
    const auto v2 = 5.000811;
    const auto v3 = 5.000899;

    {
        auto q_prec1 = geng::compare::CacheQuantizePrecision({1e-4, 1e+4});

        EXPECT_TRUE(geng::is_equal(v1, v2));
        EXPECT_FALSE(geng::is_equal(v1, v3));

        auto q_prec2 = geng::compare::CacheQuantizePrecision({1e-3, 1e+3});

        EXPECT_TRUE(geng::is_equal(v1, v2));
        EXPECT_TRUE(geng::is_equal(v1, v3));
    }

    EXPECT_FALSE(geng::is_equal(v1, v2));
    EXPECT_FALSE(geng::is_equal(v1, v3));
}
