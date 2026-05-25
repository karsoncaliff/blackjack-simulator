#pragma once

#include <array>
#include <cstdint>

#include "bj/card.h"
#include "bj/debug.h"

namespace bj {

class hand {
  alignas(16) std::array<card_t, 11> cards_;
  size_t size_ = 0;
  uint8_t value_ = 0;
  bool soft_ = false;
  bool active_ = false;
  bool surrendered_ = false;

  size_t aces_ = 0;

  constexpr void update(uint8_t v) noexcept {
    if (v == 11) {
      ++aces_;
    }

    while (value_ > 21 && aces_ > 0) {
      value_ -= 10;
      --aces_;
    }
    soft_ = aces_ > 0;
  }

 public:
  double bet = 0;

  constexpr hand() noexcept = default;
  constexpr hand(std::array<card_t, 11> cards) noexcept : cards_(cards) {}

  [[nodiscard]] constexpr uint8_t value() const noexcept { return value_; }

  [[nodiscard]] constexpr size_t size() const noexcept { return size_; }

  [[nodiscard]] constexpr bool soft() const noexcept { return soft_; }

  [[nodiscard]] constexpr bool active() const noexcept { return active_; }

  [[nodiscard]] constexpr bool surrendered() const noexcept {
    return surrendered_;
  }

  [[nodiscard]] constexpr card_t at(size_t i) const noexcept {
    debug_assert(i < size_);
    return cards_[i];
  }

  [[nodiscard]] constexpr card_t first() const noexcept { return cards_[0]; }

  [[nodiscard]] constexpr card_t second() const noexcept { return cards_[1]; }

  [[nodiscard]] constexpr card_t last() const noexcept {
    return cards_[size_ - 1];
  }

  constexpr void add(card_t card) noexcept {
    debug_assert(size_ < 11);
    cards_[size_++] = card;
    auto v = card::value(card);
    value_ += v;

    if (v == 11) {
      ++aces_;
    }

    while (value_ > 21 && aces_ > 0) {
      value_ -= 10;
      --aces_;
    }
    soft_ = aces_ > 0;
  }

  constexpr void remove(size_t i) noexcept {
    debug_assert(i < size_);
    size_--;
    auto v = card::value(cards_[i]);
    value_ -= v;

    if (v == 11) {
      --aces_;
    }

    while (value_ > 21 && aces_ > 0) {
      value_ -= 10;
      --aces_;
    }
    soft_ = aces_ > 0;
    for (size_t j = i; j < size_; ++j) {
      cards_[j] = cards_[j + 1];
    }
  }

  [[nodiscard]] constexpr bool pair() const noexcept {
    return card::value(first()) == card::value(second()) && size_ == 2;
  }

  [[nodiscard]] constexpr bool bust() const noexcept { return value_ > 21; }

  [[nodiscard]] constexpr size_t blackjack() const noexcept {
    return size_ == 2 && value_ == 21;
  }

  [[nodiscard]] constexpr bool empty() const noexcept { return size_ == 0; }

  constexpr void finish() noexcept { active_ = false; }

  constexpr void surrender() noexcept {
    surrendered_ = true;
    active_ = false;
  }

  constexpr void reset() noexcept {
    size_ = 0;
    value_ = 0;
    aces_ = 0;
    soft_ = false;
    active_ = true;
    surrendered_ = false;
  }
};
}  // namespace bj