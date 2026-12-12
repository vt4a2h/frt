#include <catch2/catch_all.hpp>

#include <frt/meta/std/meta_either_std_expected.hpp>
#include <frt/meta/std/meta_either_std_optional.hpp>

#include <frt/algorithm/and_then_left.hpp>

#include <test/helpers/data.hpp>

#include <string>

namespace
{

using ResultExp = std::expected<int, std::string>;
using ResultOpt = std::optional<std::string>;

} // namespace

TEST_CASE("frt::algorithm::and_then_left constexpr -- std::expected", "[algorithm][and_then_left][constexpr]")
{
  SECTION("func call")
  {
    constexpr auto valid = [] {
      const auto val = test::helpers::makeExpectedString();
      const ResultExp in{std::unexpect, val};
      const ResultExp expectedResult{std::unexpect, val + val};

      const auto actualResult =
          frt::algorithm::and_then_left(in, [&val](const std::string &v) { return ResultExp{std::unexpect, v + val}; });

      return actualResult.error() == expectedResult.error();
    }();

    STATIC_REQUIRE(valid);
  }

  SECTION("pipe")
  {
    constexpr auto valid = [] {
      const auto val = test::helpers::makeExpectedString();
      const ResultExp in{std::unexpect, val};
      const ResultExp expectedResult{std::unexpect, val + val};

      const auto actualResult = in | frt::algorithm::and_then_left(
                                         [&val](const std::string &v) { return ResultExp{std::unexpect, v + val}; });

      return actualResult.error() == expectedResult.error();
    }();

    STATIC_REQUIRE(valid);
  }
}

TEST_CASE("frt::algorithm::and_then_left constexpr -- std::optional", "[algorithm][and_then_left][constexpr]")
{
  SECTION("func call")
  {
    constexpr auto valid = [] {
      const auto val = test::helpers::makeExpectedString();
      const ResultOpt in{};
      const ResultOpt expectedResult{std::in_place, val};

      const auto actualResult = frt::algorithm::and_then_left(in, [&val] { return ResultOpt{std::in_place, val}; });

      return actualResult.value() == expectedResult.value();
    }();

    STATIC_REQUIRE(valid);
  }

  SECTION("pipe")
  {
    constexpr auto valid = [] {
      const auto val = test::helpers::makeExpectedString();
      const ResultOpt in{};
      const ResultOpt expectedResult{std::in_place, val};

      const auto actualResult = in | frt::algorithm::and_then_left([&val] { return ResultOpt{std::in_place, val}; });

      return actualResult.value() == expectedResult.value();
    }();

    STATIC_REQUIRE(valid);
  }
}
