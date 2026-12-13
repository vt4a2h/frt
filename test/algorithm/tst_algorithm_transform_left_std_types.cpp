#include <catch2/catch_all.hpp>

#include <frt/meta/std/meta_either_std_expected.hpp>
#include <frt/meta/std/meta_either_std_optional.hpp>

#include <frt/algorithm/transform_left.hpp>

namespace
{
const std::string val{"42"};

using ResultExp = std::expected<int, std::string>;
using ResultOpt = std::optional<std::string>;
} // namespace

TEST_CASE("frt::algorithm::transform_left -- std::expected", "[algorithm][transform_left]")
{
  const ResultExp in{std::unexpect, val};
  const ResultExp expectedResult{std::unexpect, val + val};

  SECTION("func call")
  {
    const auto actualResult = frt::algorithm::transform_left(in, [](const std::string &v) { return v + val; });

    REQUIRE(actualResult.error() == expectedResult.error());
  }

  SECTION("pipe")
  {
    const auto actualResult = in | frt::algorithm::transform_left([](const std::string &v) { return v + val; });

    REQUIRE(actualResult.error() == expectedResult.error());
  }
}

TEST_CASE("frt::algorithm::transform_left -- std::optional", "[algorithm][transform_left]")
{
  SKIP("Is not supported by optional.");
}
