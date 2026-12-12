#include <catch2/catch_all.hpp>

#include <frt/meta/std/meta_either_std_expected.hpp>
#include <frt/meta/std/meta_either_std_optional.hpp>

#include <frt/algorithm/sequence.hpp>

TEST_CASE("frt::algorithm::sequence -- std::expected", "[algorithm][sequence]")
{
  using Result = std::expected<int, std::string>;

  std::array input{
      Result{std::in_place, 42},
      Result{std::in_place, 41},
      Result{std::in_place, 40},
  };

  const auto actualResult = frt::algorithm::sequence(input);

  const std::expected<std::vector<int>, std::string> expectedResult{std::in_place, std::vector{42, 41, 40}};

  REQUIRE(actualResult.value() == expectedResult.value());
}

TEST_CASE("frt::algorithm::sequence -- optional", "[algorithm][sequence]")
{
  using Result = std::optional<int>;

  std::array input{
      Result{std::in_place, 42},
      Result{std::in_place, 41},
      Result{std::in_place, 40},
  };

  const auto actualResult = frt::algorithm::sequence(input);

  const std::optional<std::vector<int>> expectedResult{std::in_place, std::vector{42, 41, 40}};

  REQUIRE(actualResult.value() == expectedResult.value());
}
