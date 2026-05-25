#pragma once

#include <algorithm>
#include <cstdint>

#include "bj/card.h"
#include "bj/config.h"
#include "bj/debug.h"

namespace bj {

enum class decider {
  dealer,
  basic,
};

enum class better {
  basic,
  count,
};

enum class action {
  stand,
  hit,
  double_or_hit,
  double_or_stand,
  split,
  surrender,
};

namespace decision {

namespace detail {

// The optimal basic blackjack strategy table can be found here:
// https://www.blackjackapprenticeship.com/wp-content/uploads/2024/09/H17-Basic-Strategy.pdf

inline constexpr action hard_table[18][10] = {

    // 4
    {
        action::hit,  // 2
        action::hit,  // 3
        action::hit,  // 4
        action::hit,  // 5
        action::hit,  // 6
        action::hit,  // 7
        action::hit,  // 8
        action::hit,  // 9
        action::hit,  // 10
        action::hit,  // Ace
    },

    // 5
    {
        action::hit,  // 2
        action::hit,  // 3
        action::hit,  // 4
        action::hit,  // 5
        action::hit,  // 6
        action::hit,  // 7
        action::hit,  // 8
        action::hit,  // 9
        action::hit,  // 10
        action::hit,  // Ace
    },

    // 6
    {
        action::hit,  // 2
        action::hit,  // 3
        action::hit,  // 4
        action::hit,  // 5
        action::hit,  // 6
        action::hit,  // 7
        action::hit,  // 8
        action::hit,  // 9
        action::hit,  // 10
        action::hit,  // Ace
    },

    // 7
    {
        action::hit,  // 2
        action::hit,  // 3
        action::hit,  // 4
        action::hit,  // 5
        action::hit,  // 6
        action::hit,  // 7
        action::hit,  // 8
        action::hit,  // 9
        action::hit,  // 10
        action::hit,  // Ace
    },

    // 8
    {
        action::hit,  // 2
        action::hit,  // 3
        action::hit,  // 4
        action::hit,  // 5
        action::hit,  // 6
        action::hit,  // 7
        action::hit,  // 8
        action::hit,  // 9
        action::hit,  // 10
        action::hit,  // Ace
    },

    // 9
    {
        action::hit,            // 2
        action::double_or_hit,  // 3
        action::double_or_hit,  // 4
        action::double_or_hit,  // 5
        action::double_or_hit,  // 6
        action::hit,            // 7
        action::hit,            // 8
        action::hit,            // 9
        action::hit,            // 10
        action::hit,            // Ace
    },

    // 10
    {
        action::double_or_hit,  // 2
        action::double_or_hit,  // 3
        action::double_or_hit,  // 4
        action::double_or_hit,  // 5
        action::double_or_hit,  // 6
        action::double_or_hit,  // 7
        action::double_or_hit,  // 8
        action::double_or_hit,  // 9
        action::hit,            // 10
        action::hit,            // Ace
    },

    // 11
    {
        action::double_or_hit,  // 2
        action::double_or_hit,  // 3
        action::double_or_hit,  // 4
        action::double_or_hit,  // 5
        action::double_or_hit,  // 6
        action::double_or_hit,  // 7
        action::double_or_hit,  // 8
        action::double_or_hit,  // 9
        action::double_or_hit,  // 10
        action::double_or_hit,  // Ace
    },

    // 12
    {
        action::hit,    // 2
        action::hit,    // 3
        action::stand,  // 4
        action::stand,  // 5
        action::stand,  // 6
        action::hit,    // 7
        action::hit,    // 8
        action::hit,    // 9
        action::hit,    // 10
        action::hit,    // Ace
    },

    // 13
    {
        action::stand,  // 2
        action::stand,  // 3
        action::stand,  // 4
        action::stand,  // 5
        action::stand,  // 6
        action::hit,    // 7
        action::hit,    // 8
        action::hit,    // 9
        action::hit,    // 10
        action::hit,    // Ace
    },

    // 14
    {
        action::stand,  // 2
        action::stand,  // 3
        action::stand,  // 4
        action::stand,  // 5
        action::stand,  // 6
        action::hit,    // 7
        action::hit,    // 8
        action::hit,    // 9
        action::hit,    // 10
        action::hit,    // Ace
    },

    // 15
    {
        action::stand,  // 2
        action::stand,  // 3
        action::stand,  // 4
        action::stand,  // 5
        action::stand,  // 6
        action::hit,    // 7
        action::hit,    // 8
        action::hit,    // 9
        action::hit,    // 10
        action::hit,    // Ace
    },

    // 16
    {
        action::stand,  // 2
        action::stand,  // 3
        action::stand,  // 4
        action::stand,  // 5
        action::stand,  // 6
        action::hit,    // 7
        action::hit,    // 8
        action::hit,    // 9
        action::hit,    // 10
        action::hit,    // Ace
    },

    // 17
    {
        action::stand,  // 2
        action::stand,  // 3
        action::stand,  // 4
        action::stand,  // 5
        action::stand,  // 6
        action::stand,  // 7
        action::stand,  // 8
        action::stand,  // 9
        action::stand,  // 10
        action::stand,  // Ace
    },

    // 18
    {
        action::stand,  // 2
        action::stand,  // 3
        action::stand,  // 4
        action::stand,  // 5
        action::stand,  // 6
        action::stand,  // 7
        action::stand,  // 8
        action::stand,  // 9
        action::stand,  // 10
        action::stand,  // Ace
    },

    // 19
    {
        action::stand,  // 2
        action::stand,  // 3
        action::stand,  // 4
        action::stand,  // 5
        action::stand,  // 6
        action::stand,  // 7
        action::stand,  // 8
        action::stand,  // 9
        action::stand,  // 10
        action::stand,  // Ace
    },

    // 20
    {
        action::stand,  // 2
        action::stand,  // 3
        action::stand,  // 4
        action::stand,  // 5
        action::stand,  // 6
        action::stand,  // 7
        action::stand,  // 8
        action::stand,  // 9
        action::stand,  // 10
        action::stand,  // Ace
    },

    // 21
    {
        action::stand,  // 2
        action::stand,  // 3
        action::stand,  // 4
        action::stand,  // 5
        action::stand,  // 6
        action::stand,  // 7
        action::stand,  // 8
        action::stand,  // 9
        action::stand,  // 10
        action::stand,  // Ace
    },
};

inline constexpr action soft_table[9][10] = {
    // A, 2
    {
        action::hit,            // 2
        action::hit,            // 3
        action::hit,            // 4
        action::double_or_hit,  // 5
        action::double_or_hit,  // 6
        action::hit,            // 7
        action::hit,            // 8
        action::hit,            // 9
        action::hit,            // 10
        action::hit,            // Ace
    },

    // A, 3
    {
        action::hit,            // 2
        action::hit,            // 3
        action::hit,            // 4
        action::double_or_hit,  // 5
        action::double_or_hit,  // 6
        action::hit,            // 7
        action::hit,            // 8
        action::hit,            // 9
        action::hit,            // 10
        action::hit,            // Ace
    },

    // A, 4
    {
        action::hit,            // 2
        action::hit,            // 3
        action::double_or_hit,  // 4
        action::double_or_hit,  // 5
        action::double_or_hit,  // 6
        action::hit,            // 7
        action::hit,            // 8
        action::hit,            // 9
        action::hit,            // 10
        action::hit,            // Ace
    },

    // A, 5
    {
        action::hit,            // 2
        action::hit,            // 3
        action::double_or_hit,  // 4
        action::double_or_hit,  // 5
        action::double_or_hit,  // 6
        action::hit,            // 7
        action::hit,            // 8
        action::hit,            // 9
        action::hit,            // 10
        action::hit,            // Ace
    },

    // A, 6
    {
        action::hit,            // 2
        action::double_or_hit,  // 3
        action::double_or_hit,  // 4
        action::double_or_hit,  // 5
        action::double_or_hit,  // 6
        action::hit,            // 7
        action::hit,            // 8
        action::hit,            // 9
        action::hit,            // 10
        action::hit,            // Ace
    },

    // A, 7
    {
        action::double_or_stand,  // 2
        action::double_or_stand,  // 3
        action::double_or_stand,  // 4
        action::double_or_stand,  // 5
        action::double_or_stand,  // 6
        action::stand,            // 7
        action::stand,            // 8
        action::hit,              // 9
        action::hit,              // 10
        action::hit,              // Ace
    },

    // A, 8
    {
        action::stand,            // 2
        action::stand,            // 3
        action::stand,            // 4
        action::stand,            // 5
        action::double_or_stand,  // 6
        action::stand,            // 7
        action::stand,            // 8
        action::stand,            // 9
        action::stand,            // 10
        action::stand,            // Ace
    },

    // A, 9
    {
        action::stand,  // 2
        action::stand,  // 3
        action::stand,  // 4
        action::stand,  // 5
        action::stand,  // 6
        action::stand,  // 7
        action::stand,  // 8
        action::stand,  // 9
        action::stand,  // 10
        action::stand,  // Ace
    },
    // A, 10
    {
        action::stand,  // 2
        action::stand,  // 3
        action::stand,  // 4
        action::stand,  // 5
        action::stand,  // 6
        action::stand,  // 7
        action::stand,  // 8
        action::stand,  // 9
        action::stand,  // 10
        action::stand,  // Ace
    },
};

inline constexpr bool pair_table[10][10] = {
    // 2s
    {
        false,  // 2
        false,  // 3
        true,   // 4
        true,   // 5
        true,   // 6
        true,   // 7
        false,  // 8
        false,  // 9
        false,  // 10
        false,  // Ace
    },

    // 3s
    {
        false,  // 2
        false,  // 3
        true,   // 4
        true,   // 5
        true,   // 6
        true,   // 7
        false,  // 8
        false,  // 9
        false,  // 10
        false,  // Ace
    },

    // 4s
    {
        false,  // 2
        false,  // 3
        false,  // 4
        false,  // 5
        false,  // 6
        false,  // 7
        false,  // 8
        false,  // 9
        false,  // 10
        false,  // Ace
    },

    // 5s
    {
        false,  // 2
        false,  // 3
        false,  // 4
        false,  // 5
        false,  // 6
        false,  // 7
        false,  // 8
        false,  // 9
        false,  // 10
        false,  // Ace
    },

    // 6s
    {
        false,  // 2
        true,   // 3
        true,   // 4
        true,   // 5
        true,   // 6
        false,  // 7
        false,  // 8
        false,  // 9
        false,  // 10
        false,  // Ace
    },

    // 7s
    {
        true,   // 2
        true,   // 3
        true,   // 4
        true,   // 5
        true,   // 6
        true,   // 7
        false,  // 8
        false,  // 9
        false,  // 10
        false,  // Ace
    },

    // 8s
    {
        true,  // 2
        true,  // 3
        true,  // 4
        true,  // 5
        true,  // 6
        true,  // 7
        true,  // 8
        true,  // 9
        true,  // 10
        true,  // Ace
    },

    // 9s
    {
        true,   // 2
        true,   // 3
        true,   // 4
        true,   // 5
        true,   // 6
        false,  // 7
        true,   // 8
        true,   // 9
        false,  // 10
        false,  // Ace
    },

    // 10s
    {
        false,  // 2
        false,  // 3
        false,  // 4
        false,  // 5
        false,  // 6
        false,  // 7
        false,  // 8
        false,  // 9
        false,  // 10
        false,  // Ace
    },

    // Aces
    {
        true,  // 2
        true,  // 3
        true,  // 4
        true,  // 5
        true,  // 6
        true,  // 7
        true,  // 8
        true,  // 9
        true,  // 10
        true,  // Ace
    },
};

inline constexpr bool pair_das_table[10][10] = {
    // 2s
    {
        true,   // 2
        true,   // 3
        true,   // 4
        true,   // 5
        true,   // 6
        true,   // 7
        false,  // 8
        false,  // 9
        false,  // 10
        false,  // Ace
    },

    // 3s
    {
        true,   // 2
        true,   // 3
        true,   // 4
        true,   // 5
        true,   // 6
        true,   // 7
        false,  // 8
        false,  // 9
        false,  // 10
        false,  // Ace
    },

    // 4s
    {
        false,  // 2
        false,  // 3
        false,  // 4
        true,   // 5
        true,   // 6
        false,  // 7
        false,  // 8
        false,  // 9
        false,  // 10
        false,  // Ace
    },

    // 5s
    {
        false,  // 2
        false,  // 3
        false,  // 4
        false,  // 5
        false,  // 6
        false,  // 7
        false,  // 8
        false,  // 9
        false,  // 10
        false,  // Ace
    },

    // 6s
    {
        true,   // 2
        true,   // 3
        true,   // 4
        true,   // 5
        true,   // 6
        false,  // 7
        false,  // 8
        false,  // 9
        false,  // 10
        false,  // Ace
    },

    // 7s
    {
        true,   // 2
        true,   // 3
        true,   // 4
        true,   // 5
        true,   // 6
        true,   // 7
        false,  // 8
        false,  // 9
        false,  // 10
        false,  // Ace
    },

    // 8s
    {
        true,  // 2
        true,  // 3
        true,  // 4
        true,  // 5
        true,  // 6
        true,  // 7
        true,  // 8
        true,  // 9
        true,  // 10
        true,  // Ace
    },

    // 9s
    {
        true,   // 2
        true,   // 3
        true,   // 4
        true,   // 5
        true,   // 6
        false,  // 7
        true,   // 8
        true,   // 9
        false,  // 10
        false,  // Ace
    },

    // 10s
    {
        false,  // 2
        false,  // 3
        false,  // 4
        false,  // 5
        false,  // 6
        false,  // 7
        false,  // 8
        false,  // 9
        false,  // 10
        false,  // Ace
    },

    // Aces
    {
        true,  // 2
        true,  // 3
        true,  // 4
        true,  // 5
        true,  // 6
        true,  // 7
        true,  // 8
        true,  // 9
        true,  // 10
        true,  // Ace
    },
};

inline constexpr bool surrender_table[3][10] = {
    // 15
    {
        false,  // 2
        false,  // 3
        false,  // 4
        false,  // 5
        false,  // 6
        false,  // 7
        false,  // 8
        false,  // 9
        true,   // 10
        true,   // Ace
    },

    // 16
    {
        false,  // 2
        false,  // 3
        false,  // 4
        false,  // 5
        false,  // 6
        false,  // 7
        false,  // 8
        true,   // 9
        true,   // 10
        true,   // Ace
    },

    // 17
    {
        false,  // 2
        false,  // 3
        false,  // 4
        false,  // 5
        false,  // 6
        false,  // 7
        false,  // 8
        false,  // 9
        false,  // 10
        true,   // Ace
    },
};

}  // namespace detail

struct context {
  uint8_t upcard{};
  uint8_t value{};
  bool soft = false;
  bool can_double = false;
  bool can_surrender = false;
  bool can_split = false;
  card_t pair = 0;
};

[[nodiscard]] constexpr action basic(context c) noexcept {
  auto a = action::stand;
  if (c.can_split) [[unlikely]] {
    if (c.pair == 8 && c.can_surrender && c.upcard == 11) [[unlikely]] {
      return action::surrender;
    }
    if constexpr (!das) {
      if (detail::pair_table[c.pair - 2][c.upcard - 2]) {
        return action::split;
      }
    } else {
      if (detail::pair_das_table[c.pair - 2][c.upcard - 2]) {
        return action::split;
      }
    }
  }
  if (c.value >= 15 && c.value < 18 &&
      detail::surrender_table[c.value - 15][c.upcard - 2] && c.can_surrender)
      [[unlikely]] {
    return action::surrender;
  }
  if (c.soft) [[unlikely]] {
    if (c.value == 12) {
      return action::hit;  // A,A when splitting is unavailable
    }
    debug_assert(c.value >= 13);
    a = detail::soft_table[c.value - 13][c.upcard - 2];
  } else {
    debug_assert(c.value >= 4);
    a = detail::hard_table[c.value - 4][c.upcard - 2];
  }
  if (a == action::double_or_hit && !c.can_double) {
    a = action::hit;
  } else if (a == action::double_or_stand && !c.can_double) [[unlikely]] {
    a = action::stand;
  }
  return a;
}
}  // namespace decision

namespace betting {
struct context {
  double true_count = 0;
};

[[nodiscard]] constexpr double basic(context /* c */) noexcept {
  return min_bet;
}

[[nodiscard]] constexpr double count(context c) noexcept {
  return c.true_count > 0
             ? min_bet * std::min(c.true_count, count_ramp) * count_mult
             : min_bet;
}

}  // namespace betting

template <decider D, better B>
class strategy {
 public:
  static constexpr action decide(decision::context c) noexcept {
    return decision::basic(c);
  }

  static constexpr double bet(betting::context c) noexcept {
    if constexpr (B == better::count) {
      return betting::count(c);
    } else {
      return betting::basic(c);
    }
  }
};

using basic_strategy = strategy<decider::basic, better::basic>;
using count_strategy = strategy<decider::basic, better::count>;

template <typename S>
concept strategy_t =
    requires(S strategy, decision::context dc, betting::context bc) {
      { strategy.decide(dc) } -> std::same_as<action>;
      { strategy.bet(bc) } -> std::convertible_to<double>;
      requires noexcept(strategy.decide(dc));
      requires noexcept(strategy.bet(bc));
    };

}  // namespace bj