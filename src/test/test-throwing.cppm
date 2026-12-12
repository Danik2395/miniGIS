module;
#include <exception>
#include <concepts>
#include <utility>
#include <string>
#include <gtest/gtest.h>
#include <gmock/gmock.h>
export module geotest:throwing;

namespace test::throwing
{
template<typename E>
concept Exception = std::derived_from<E, std::exception>;

template<typename Fn, typename... Args>
concept ThrowingFn = requires (Fn fn, Args... args)
{
    { fn(std::forward<Args>(args)...) };
};

template<Exception E, typename... Args>
void expect_throw(const std::string& throw_find_regex,
                  test::throwing::ThrowingFn<Args...> auto&& fn,
                  Args&&... args)
{
    using ::testing::ThrowsMessage;
    using ::testing::ContainsRegex;

    auto throwing_wrapper =[&args..., &fn](){
        static_cast<void>(fn(std::forward<Args>(args)...));
        };

    EXPECT_THAT(throwing_wrapper, ThrowsMessage<E>(ContainsRegex(throw_find_regex)));
}
} // namespace test::throwing
