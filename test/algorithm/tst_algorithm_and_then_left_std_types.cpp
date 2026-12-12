#include <catch2/catch_all.hpp>

#include <frt/meta/std/meta_either_std_expected.hpp>
#include <frt/meta/std/meta_either_std_optional.hpp>

#include <frt/algorithm/and_then_left.hpp>

namespace
{
const std::string val{"42"};

using ResultExp = std::expected<int, std::string>;
using ResultOpt = std::optional<std::string>;
} // namespace

TEST_CASE("frt::algorithm::and_then_left -- std::expected", "[algorithm][and_then_left]")
{
  const ResultExp in{std::unexpect, val};
  const ResultExp expectedResult{std::unexpect, val + val};

  SECTION("func call")
  {
    const auto actualResult =
        frt::algorithm::and_then_left(in, [](const std::string &v) { return ResultExp{std::unexpect, v + val}; });

    REQUIRE(actualResult.error() == expectedResult.error());
  }

  SECTION("pipe")
  {
    const auto actualResult =
        in | frt::algorithm::and_then_left([](const std::string &v) { return ResultExp{std::unexpect, v + val}; });

    REQUIRE(actualResult.error() == expectedResult.error());
  }
}

TEST_CASE("frt::algorithm::and_then_left -- std::optional", "[algorithm][and_then_left]")
{
  const ResultOpt in{};
  const ResultOpt expectedResult{std::in_place, val};

  SECTION("func call")
  {
    const auto actualResult = frt::algorithm::and_then_left(in, [] { return ResultOpt{std::in_place, val}; });

    REQUIRE(actualResult.value() == expectedResult.value());
  }

  SECTION("pipe")
  {
    const auto actualResult = in | frt::algorithm::and_then_left([] { return ResultOpt{std::in_place, val}; });

    REQUIRE(actualResult.value() == expectedResult.value());
  }
}
