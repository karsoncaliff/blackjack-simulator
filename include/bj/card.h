#pragma once

#include <cstdint>
#include <string>

namespace bj {

using suit_t = uint8_t;
using card_t = uint8_t;

namespace card {

namespace detail {
inline constexpr uint8_t rank_table[52] = {
    1,  2,  3,  4, 5,  6,  7,  8,  9, 10, 11, 12, 13, 1,  2,  3, 4, 5,
    6,  7,  8,  9, 10, 11, 12, 13, 1, 2,  3,  4,  5,  6,  7,  8, 9, 10,
    11, 12, 13, 1, 2,  3,  4,  5,  6, 7,  8,  9,  10, 11, 12, 13};

inline constexpr uint8_t value_table[13] = {11, 2, 3,  4,  5,  6, 7,
                                            8,  9, 10, 10, 10, 10};

inline constexpr suit_t suit_table[52] = {
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 2, 2, 2, 2, 2,
    2, 2, 2, 2, 2, 2, 2, 2, 3, 3, 3, 3, 3, 3, 3, 3, 3, 3,
    3, 3, 3, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4, 4};
}  // namespace detail

[[nodiscard]] constexpr uint8_t rank(card_t c) noexcept {
  return detail::rank_table[c - 1];
}

[[nodiscard]] constexpr uint8_t value(card_t c) noexcept {
  return detail::value_table[rank(c) - 1];
}

}  // namespace card

}  // namespace bj
