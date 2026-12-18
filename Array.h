// SPDX-FileCopyrightText: 2018-2019, 2021-2023, 2025-2026 Carlo Wood
// SPDX-License-Identifier: MIT

/**
 * ai-utils -- C++ Core utilities
 *
 * @file
 * @brief Definition of template classes ArrayIndex and Array in namespace utils.
 */

#pragma once

#include "is_complete.h"
#include <array>
#include <iostream>
#include <concepts>
#include "debug.h"

namespace utils {

template <typename Category>
class ArrayIndex;

template<typename Category>
std::ostream& operator<<(std::ostream& os, ArrayIndex<Category> const& index);

template <typename Category>
class ArrayIndex
{
  static_assert(is_complete_v<Category>, "Category must be a complete type at the time of instantiation of ArrayIndex<Category>.");

 protected:
  int m_value;

 public:
  constexpr ArrayIndex() : m_value(-1) { }
  explicit constexpr ArrayIndex(int value) : m_value(value) { }
  constexpr int get_value() const { return m_value; }
  explicit constexpr operator std::size_t() const { return m_value; }

  ArrayIndex& operator++() { ++m_value; return *this; }
  ArrayIndex operator++(int) { ArrayIndex old(m_value); ++m_value; return old; }
  ArrayIndex& operator--() { --m_value; return *this; }
  ArrayIndex operator--(int) { ArrayIndex old(m_value); --m_value; return old; }

  void set_to_zero() { m_value = 0; }
  bool is_zero() const { return m_value == 0; }
  void set_to_undefined() { m_value = -1; }
  bool undefined() const { return m_value == -1; }

  constexpr bool operator==(ArrayIndex const& index) const { return m_value == index.m_value; }
  constexpr bool operator!=(ArrayIndex const& index) const { return m_value != index.m_value; }
  constexpr bool operator<(ArrayIndex const& index) const { return m_value < index.m_value; }
  constexpr bool operator>(ArrayIndex const& index) const { return m_value > index.m_value; }
  constexpr bool operator<=(ArrayIndex const& index) const { return m_value <= index.m_value; }
  constexpr bool operator>=(ArrayIndex const& index) const { return m_value >= index.m_value; }

  constexpr ssize_t operator-(ArrayIndex n) const { return m_value - n.m_value; }
  ArrayIndex operator-(std::integral auto n) const { return ArrayIndex{m_value - n}; }
  ArrayIndex operator+(std::integral auto n) const { return ArrayIndex{m_value + n}; }

  friend std::ostream& operator<<<Category>(std::ostream& os, ArrayIndex<Category> const& index);
};

template<typename Category>
std::ostream& operator<<(std::ostream& os, ArrayIndex<Category> const& index)
{
  os << '#' << index.m_value;
  return os;
}

template<typename T, std::size_t N, typename _Index = ArrayIndex<T>>
class Array : public std::array<T, N>
{
 protected:
  using _Base = std::array<T, N>;

  template <std::size_t... Is>
  constexpr Array(std::initializer_list<T> ilist, std::index_sequence<Is...>) : std::array<T, N>{T{*(ilist.begin() + Is)}...}
  {
  }

 public:
  using reference = typename _Base::reference;
  using const_reference = typename _Base::const_reference;
  using index_type = _Index;

  Array() = default;
  constexpr Array(std::initializer_list<T> ilist) : Array(ilist, std::make_index_sequence<N>{})
  {
    // The number of arguments must be equal the size of the array, because
    // each is accessed in the above constructor. Unfortunately we can't pass
    // std::make_index_sequence<ilist.size()>{}.
    ASSERT(ilist.size() == N);
  }

  constexpr reference operator[](index_type __n) _GLIBCXX_NOEXCEPT { return _Base::operator[](static_cast<size_t>(__n)); }
  constexpr const_reference operator[](index_type __n) const _GLIBCXX_NOEXCEPT { return _Base::operator[](static_cast<size_t>(__n)); }

  constexpr reference at(index_type __n) { return _Base::at(static_cast<size_t>(__n)); }
  constexpr const_reference at(index_type __n) const { return _Base::at(static_cast<size_t>(__n)); }

  index_type ibegin() const { return index_type(size_t{0}); }
  index_type iend() const { return index_type{N}; }
};

} // namespace utils
