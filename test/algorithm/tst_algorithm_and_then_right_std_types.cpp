#include <catch2/catch_all.hpp>

#include <frt/meta/std/meta_either_std_expected.hpp>
#include <frt/meta/std/meta_either_std_optional.hpp>

#include <frt/algorithm/and_then_right.hpp>

namespace
{
const std::string val{"42"};

using ResultExp = std::expected<std::string, int>;
using ResultOpt = std::optional<std::string>;
} // namespace

TEST_CASE("frt::algorithm::and_then_right -- std::expected", "[algorithm][and_then_right]")
{
  const ResultExp in{std::in_place, val};
  const ResultExp expectedResult{std::in_place, val + val};

  SECTION("func call")
  {
    const auto actualResult =
        frt::algorithm::and_then_right(in, [](const std::string &v) { return ResultExp{std::in_place, v + val}; });

    REQUIRE(actualResult.value() == expectedResult.value());
  }

  SECTION("pipe")
  {
    const auto actualResult =
        in | frt::algorithm::and_then_right([](const std::string &v) { return ResultExp{std::in_place, v + val}; });

    REQUIRE(actualResult.value() == expectedResult.value());
  }
}

TEST_CASE("frt::algorithm::and_then_right -- std::optional", "[algorithm][and_then_right]")
{
  const ResultOpt in{val};
  const ResultOpt expectedResult{std::in_place, val + val};

  SECTION("func call")
  {
    const auto actualResult =
        frt::algorithm::and_then_right(in, [](const std::string &v) { return ResultOpt{std::in_place, v + val}; });

    REQUIRE(actualResult.value() == expectedResult.value());
  }

  SECTION("pipe")
  {
    const auto actualResult =
        in | frt::algorithm::and_then_right([](const std::string &v) { return ResultOpt{std::in_place, v + val}; });

    REQUIRE(actualResult.value() == expectedResult.value());
  }
}
