/*
 * FRT -- Result types for modern C++.
 *
 * Copyright (c) 2026-present Vitaly Fanaskov
 *
 * Use, modification and distribution are subject to the Boost Software License, Version 1.0.
 * See accompanying file LICENSE or a copy at https://www.boost.org/LICENSE_1_0.txt
 *
 * Project home: https://github.com/vt4a2h/frt
 */
#pragma once

#include <frt/concept/concept.hpp>
#include <frt/meta/meta_either.hpp>
#include <frt/util/void.hpp>

#include <expected>

namespace frt
{

namespace detail::meta_either_std_expected_
{
struct tag_t : common_::tag_t
{
};
} // namespace detail::meta_either_std_expected_

template <class T, class E>
inline constexpr bool is_result_type<std::expected<T, E>> = true;

//! The \c frt::meta_either interface implementation for \c std::expected.
template <class T, class E>
struct meta_either<std::expected<T, E>>
{
  using Self = std::expected<T, E>;

  using right_t = Self::value_type;
  using left_t = Self::error_type;

  template <class U>
  using rebind_right = Self::template rebind<U>;

  template <class U>
  using rebind_left = std::expected<T, U>;

  using tag_t = detail::meta_either_std_expected_::tag_t;

  static constexpr auto left = []<class S>(S &&self) -> decltype(auto)
    requires(std::same_as<detail::common_::bare_t<S>, Self>)
  { return std::forward<S>(self).error(); };
  static constexpr auto right = []<class S>(S &&self) -> decltype(auto)
    requires(std::same_as<detail::common_::bare_t<S>, Self>)
  {
    if constexpr (std::is_void_v<std::remove_cvref_t<right_t>>) {
      return void_val;
    } else {
      return std::forward<S>(self).value();
    }
  };

  static constexpr auto is_left = [](const Self &self) { return !self.has_value(); };
  static constexpr auto is_right = [](const Self &self) { return self.has_value(); };

  static constexpr auto make_left = []<class U>(U &&val) { return Self{std::unexpect, std::forward<U>(val)}; };
  static constexpr auto make_right = []<class U>(U &&val) {
    if constexpr (std::same_as<void_t, std::remove_cvref_t<U>>) {
      (void)val;
      return Self{std::in_place};
    } else {
      return Self{std::in_place, std::forward<U>(val)};
    }
  };
};

} // namespace frt
