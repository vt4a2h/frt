#include <catch2/catch_all.hpp>

#include <frt/meta/std/meta_either_std_expected.hpp>
#include <frt/meta/std/meta_either_std_optional.hpp>

#include <frt/algorithm/sequence.hpp>

TEST_CASE("frt::algorithm::sequence constexpr -- std::expected", "[algorithm][sequence][constexpr]")
{
  constexpr auto valid = [] {
    using Result = std::expected<int, std::string>;

    const std::array input{
        Result{std::in_place, 42},
        Result{std::in_place, 41},
        Result{std::in_place, 40},
    };

    const auto actualResult = frt::algorithm::sequence(input);

    const std::expected<std::vector<int>, std::string> expectedResult{std::in_place, std::vector{42, 41, 40}};

    return actualResult.value() == expectedResult.value();
  }();

  STATIC_REQUIRE(valid);
}

TEST_CASE("frt::algorithm::sequence constexpr -- optional", "[algorithm][sequence][constexpr]")
{
  constexpr auto valid = [] {
    using Result = std::optional<int>;

    const std::array input{
        Result{std::in_place, 42},
        Result{std::in_place, 41},
        Result{std::in_place, 40},
    };

    const auto actualResult = frt::algorithm::sequence(input);

    const std::optional<std::vector<int>> expectedResult{std::in_place, std::vector{42, 41, 40}};

    return actualResult.value() == expectedResult.value();
  }();

  STATIC_REQUIRE(valid);
}
