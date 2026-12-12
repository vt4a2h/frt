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

#include <optional>

namespace frt
{

namespace detail::meta_either_std_optional_
{
struct tag_t : common_::tag_t
{
};
} // namespace detail::meta_either_std_optional_

template <class T>
inline constexpr bool is_result_type<std::optional<T>> = true;

//! The \c frt::meta_either interface implementation for \c std::optional.
template <class L>
struct meta_either<std::optional<L>>
{
  using Self = std::optional<L>;

  using right_t = Self::value_type;
  using left_t = void_t;

  template <class U>
  using rebind_right = std::optional<U>;

  template <class>
  using rebind_left = std::optional<L>;

  using tag_t = detail::meta_either_std_optional_::tag_t;

  static constexpr auto left = []<class S>(S &&) -> decltype(auto)
    requires(std::same_as<detail::common_::bare_t<S>, Self>)
  { return void_val; };
  static constexpr auto right = []<class S>(S &&self) -> decltype(auto)
    requires(std::same_as<detail::common_::bare_t<S>, Self>)
  { return std::forward<S>(self).value(); };

  static constexpr auto is_left = [](const Self &self) { return !self.has_value(); };
  static constexpr auto is_right = [](const Self &self) { return self.has_value(); };

  static constexpr auto make_left = []<class U>(U &&) { return Self{}; };
  static constexpr auto make_right = []<class U>(U &&val) { return Self{std::in_place, std::forward<U>(val)}; };
};

} // namespace frt
