#pragma once

#include "bj/card.h"
#include "bj/hand.h"
#include "bj/strategy.h"

namespace bj {

struct dealer {
  hand hand;

  [[nodiscard]] constexpr action decide() const noexcept {
    auto const v = hand.value();
    if (v == 17 && dh17 && hand.soft()) [[unlikely]] {
      return action::hit;
    }
    return v < 17 ? action::hit : action::stand;
  }
};
}  // namespace bj