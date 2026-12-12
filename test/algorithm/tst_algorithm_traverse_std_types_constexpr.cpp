#include <catch2/catch_all.hpp>

#include <frt/meta/std/meta_either_std_expected.hpp>
#include <frt/meta/std/meta_either_std_optional.hpp>

#include <frt/algorithm/traverse.hpp>

#include <array>
#include <expected>
#include <functional>
#include <optional>
#include <utility>
#include <vector>

namespace
{

using ExpectedResult = std::expected<int, double>;

constexpr std::array inputExpected{
    ExpectedResult{std::in_place, 42},
    ExpectedResult{std::in_place, 41},
    ExpectedResult{std::in_place, 40},
};

using OptResult = std::optional<int>;

constexpr std::array inputOpt{
    OptResult{std::in_place, 42},
    OptResult{std::in_place, 41},
    OptResult{std::in_place, 40},
};

} // namespace

TEST_CASE("frt::algorithm::traverse constexpr -- std::expected", "[algorithm][traverse][constexpr]")
{
  SECTION("success")
  {
    constexpr auto valid = [] {
      const auto actual = frt::algorithm::traverse(inputExpected, std::identity{});
      const auto expected = std::expected<std::vector<int>, int>{std::in_place, std::vector{42, 41, 40}};
      return actual.value() == expected.value();
    }();

    STATIC_REQUIRE(valid);
  }

  SECTION("success with pipe operator")
  {
    constexpr auto valid = [] {
      const auto actual = inputExpected | frt::algorithm::traverse(std::identity{});
      const auto expected = std::expected<std::vector<int>, int>{std::in_place, std::vector{42, 41, 40}};
      return actual.value() == expected.value();
    }();

    STATIC_REQUIRE(valid);
  }

  SECTION("failure short-circuits and preserves error")
  {
    constexpr auto valid = [] {
      const std::array input{
          ExpectedResult{std::in_place, 42},
          ExpectedResult{std::unexpect, -1},
          ExpectedResult{std::in_place, 40},
      };

      const auto actual = frt::algorithm::traverse(input, std::identity{});
      return actual.error() == -1;
    }();

    STATIC_REQUIRE(valid);
  }
}

TEST_CASE("frt::algorithm::traverse constexpr -- std::expected<void, ...>", "[algorithm][traverse][constexpr]")
{
  using Result = std::expected<void, int>;
  constexpr std::array input{
      Result{std::in_place},
      Result{std::in_place},
      Result{std::in_place},
  };

  SECTION("success")
  {
    constexpr auto valid = [&input] {
      const auto actual =
          frt::algorithm::traverse(input, [](const Result &) -> std::expected<int, double> { return 42; });
      const auto expected = std::expected<std::vector<int>, int>{std::in_place, std::vector{42, 42, 42}};
      return actual.value() == expected.value();
    }();

    STATIC_REQUIRE(valid);
  }

  SECTION("success with pipe operator")
  {
    constexpr auto valid = [&input] {
      const auto actual =
          input | frt::algorithm::traverse([](const Result &) -> std::expected<int, double> { return 42; });
      const auto expected = std::expected<std::vector<int>, int>{std::in_place, std::vector{42, 42, 42}};
      return actual.value() == expected.value();
    }();

    STATIC_REQUIRE(valid);
  }

  SECTION("failure from mapped function")
  {
    constexpr auto valid = [&input] {
      int callCount = 0;
      auto fn = [&callCount](const Result &) -> std::expected<int, double> {
        ++callCount;
        if (callCount == 1) {
          return std::unexpected{-42};
        }
        return 100;
      };

      const auto actual = frt::algorithm::traverse(input, fn);
      return !actual.has_value() && actual.error() == -42 && callCount == 1;
    }();

    STATIC_REQUIRE(valid);
  }
}

TEST_CASE("frt::algorithm::traverse constexpr -- optional", "[algorithm][traverse][constexpr]")
{
  SECTION("success")
  {
    constexpr auto valid = [] {
      const auto actual = frt::algorithm::traverse(inputOpt, std::identity{});
      const auto expected = std::optional<std::vector<int>>{std::in_place, std::vector{42, 41, 40}};
      return actual.value() == expected.value();
    }();

    STATIC_REQUIRE(valid);
  }

  SECTION("success with pipe operator")
  {
    constexpr auto valid = [] {
      const auto actual = inputOpt | frt::algorithm::traverse(std::identity{});
      const auto expected = std::optional<std::vector<int>>{std::in_place, std::vector{42, 41, 40}};
      return actual.value() == expected.value();
    }();

    STATIC_REQUIRE(valid);
  }

  SECTION("empty optional short-circuits")
  {
    constexpr auto valid = [] {
      const std::array input{
          OptResult{std::in_place, 42},
          OptResult{},
          OptResult{std::in_place, 40},
      };

      const auto actual = frt::algorithm::traverse(input, std::identity{});
      return !actual.has_value();
    }();

    STATIC_REQUIRE(valid);
  }
}
