#pragma once

#include <array>

#include "bj/card.h"

namespace bj {
template <size_t N = 1>
class deck {
  static_assert(N > 0);

  static constexpr size_t capacity_ = 52 * N;

  alignas(64) std::array<card_t, capacity_> cards_;

  size_t size_ = capacity_;

 public:
  uint64_t seed;

  constexpr explicit deck(uint64_t seed) : seed(seed) {
    size_t i = 0;
    for (size_t c = 0; c < N; ++c) {
      for (uint8_t v = 1; v < 53; ++v) {
        cards_[i++] = v;
      }
    }
  }

  constexpr deck& shuffle() noexcept {
    size_ = capacity_;
    for (size_t i = capacity_ - 1; i > 0; --i) {
      std::swap(cards_[i], cards_[boundf(i + 1)]);
    }
    return *this;
  }

  [[nodiscard]] constexpr card_t draw() {
    debug_assert(size_ > 0);
    return cards_[--size_];
  }

  template <size_t Distance>
  [[nodiscard]] constexpr std::array<card_t, Distance> draw() {
    if (size_ == 0) {
      shuffle();
    }
    debug_assert(size_ >= Distance);
    std::array<card_t, Distance> cards;
    for (size_t i = 0; i < Distance; ++i) {
      cards[i] = cards_[--size_];
    }
    return cards;
  }

  [[nodiscard]] constexpr size_t size() const noexcept { return size_; }

  [[nodiscard]] constexpr static size_t capacity() noexcept {
    return capacity_;
  }

  [[nodiscard]] constexpr bool empty() const noexcept { return size_ == 0; }

  [[nodiscard]] constexpr double remaining() const noexcept {
    return static_cast<double>(size_) / static_cast<double>(capacity_);
  }

  constexpr auto begin() noexcept { return std::begin(cards_); }

  constexpr auto end() noexcept { return std::end(cards_); }

 private:
  static constexpr uint64_t inc = 0x2d358dccaa6c78a5ULL;

  static constexpr uint64_t secret = 0x8bb84b93962eacc9ULL;

  [[nodiscard]]
  static uint64_t wymix(uint64_t const A, uint64_t const B) noexcept {
    __uint128_t const r = static_cast<__uint128_t>(A) * B;
    return static_cast<uint64_t>(r) ^ static_cast<uint64_t>(r >> 64);
  }

  [[nodiscard]]
  uint64_t next() noexcept {
    seed += inc;
    return wymix(seed, seed ^ secret);
  }

  [[nodiscard]] uint64_t nextf() noexcept {
    __uint128_t const tmp = static_cast<__uint128_t>(seed += inc) * secret;
    return static_cast<uint64_t>(tmp >> 64) ^ static_cast<uint64_t>(tmp);
  }

  [[nodiscard]]
  uint64_t bound(uint64_t k) noexcept {
    __uint128_t r = static_cast<__uint128_t>(next()) * k;
    return static_cast<uint64_t>(r >> 64);
  }

  [[nodiscard]] uint32_t boundf(uint32_t bound) noexcept {
    if (bound == 0) {
      return 0;
    }
    uint64_t value = nextf();
    __uint128_t result =
        static_cast<__uint128_t>(value) * static_cast<__uint128_t>(bound);
    return static_cast<uint32_t>(result >> 64);
  }
};

}  // namespace bj
