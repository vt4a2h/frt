#include <catch2/catch_all.hpp>

#include <frt/meta/std/meta_either_std_expected.hpp>
#include <frt/meta/std/meta_either_std_optional.hpp>

#include <frt/algorithm/transform_left.hpp>

#include <test/helpers/data.hpp>

#include <string>

namespace
{

using ResultExp = std::expected<int, std::string>;
using ResultOpt = std::optional<std::string>;

} // namespace

TEST_CASE("frt::algorithm::transform_left constexpr -- std::expected", "[algorithm][transform_left][constexpr]")
{
  SECTION("func call")
  {
    constexpr auto valid = [] {
      const auto val = test::helpers::makeExpectedString();
      const ResultExp in{std::unexpect, val};
      const ResultExp expectedResult{std::unexpect, val + val};

      const auto actualResult = frt::algorithm::transform_left(in, [&val](const std::string &v) { return v + val; });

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

      const auto actualResult = in | frt::algorithm::transform_left([&val](const std::string &v) { return v + val; });

      return actualResult.error() == expectedResult.error();
    }();

    STATIC_REQUIRE(valid);
  }
}

TEST_CASE("frt::algorithm::transform_left constexpr -- std::optional", "[algorithm][transform_left][constexpr]")
{
  SKIP("Is not supported by optional.");
}
