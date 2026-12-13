#include <catch2/catch_all.hpp>

#include <frt/meta/std/meta_either_std_expected.hpp>
#include <frt/meta/std/meta_either_std_optional.hpp>

#include <frt/algorithm/transform_right.hpp>

#include <test/helpers/data.hpp>

#include <string>

namespace
{

using ResultExp = std::expected<std::string, int>;
using ResultOpt = std::optional<std::string>;

} // namespace

TEST_CASE("frt::algorithm::transform_right constexpr -- std::expected", "[algorithm][transform_right][constexpr]")
{
  SECTION("func call")
  {
    constexpr auto valid = [] {
      const auto val = test::helpers::makeExpectedString();
      const ResultExp in{std::in_place, val};
      const ResultExp expectedResult{std::in_place, val + val};

      const auto actualResult = frt::algorithm::transform_right(in, [&val](const std::string &v) { return v + val; });

      return actualResult.value() == expectedResult.value();
    }();

    STATIC_REQUIRE(valid);
  }

  SECTION("pipe")
  {
    constexpr auto valid = [] {
      const auto val = test::helpers::makeExpectedString();
      const ResultExp in{std::in_place, val};
      const ResultExp expectedResult{std::in_place, val + val};

      const auto actualResult = in | frt::algorithm::transform_right([&val](const std::string &v) { return v + val; });

      return actualResult.value() == expectedResult.value();
    }();

    STATIC_REQUIRE(valid);
  }
}

TEST_CASE("frt::algorithm::transform_right constexpr -- std::optional", "[algorithm][transform_right][constexpr]")
{
  SECTION("func call")
  {
    constexpr auto valid = [] {
      const auto val = test::helpers::makeExpectedString();
      const ResultOpt in{val};
      const ResultOpt expectedResult{std::in_place, val + val};

      const auto actualResult = frt::algorithm::transform_right(in, [&val](const std::string &v) { return v + val; });

      return actualResult.value() == expectedResult.value();
    }();

    STATIC_REQUIRE(valid);
  }

  SECTION("pipe")
  {
    constexpr auto valid = [] {
      const auto val = test::helpers::makeExpectedString();
      const ResultOpt in{val};
      const ResultOpt expectedResult{std::in_place, val + val};

      const auto actualResult = in | frt::algorithm::transform_right([&val](const std::string &v) { return v + val; });

      return actualResult.value() == expectedResult.value();
    }();

    STATIC_REQUIRE(valid);
  }
}
