#pragma once

#include <array>

#include "bj/debug.h"
#include "bj/hand.h"
#include "bj/strategy.h"

namespace bj {

struct stats {
  double start_bank = 0;
  double end_bank = 0;
  size_t wins = 0;
  size_t losses = 0;
  size_t pushes = 0;
  size_t blackjacks = 0;
  size_t surrenders = 0;
  size_t splits = 0;

  double init_wagered = 0;
  double wagered = 0;

  [[nodiscard]]
  constexpr size_t rounds() const noexcept {
    return wins + losses + pushes + surrenders - splits;
  }

  [[nodiscard]]
  constexpr size_t hands() const noexcept {
    return wins + losses + pushes + surrenders;
  }

  [[nodiscard]]
  constexpr double profit() const noexcept {
    return end_bank - start_bank;
  }

  [[nodiscard]]
  constexpr double ev_per_round() const noexcept {
    return profit() / static_cast<double>(rounds()) * 100;
  }

  [[nodiscard]]
  constexpr double ev_per_hand() const noexcept {
    return profit() / static_cast<double>(hands()) * 100;
  }

  [[nodiscard]]
  constexpr double house_edge() const noexcept {
    return -profit() / init_wagered * 100;
  }

  constexpr void reset() noexcept {
    end_bank = 0;
    wins = 0;
    losses = 0;
    pushes = 0;
    blackjacks = 0;
    surrenders = 0;
    splits = 0;
    init_wagered = 0;
    wagered = 0;
  }

  stats& operator+=(stats const& s) noexcept {
    start_bank += s.start_bank;
    end_bank += s.end_bank;
    wins += s.wins;
    losses += s.losses;
    pushes += s.pushes;
    blackjacks += s.blackjacks;
    surrenders += s.surrenders;
    splits += s.splits;
    init_wagered += s.init_wagered;
    wagered += s.wagered;
    return *this;
  }

  stats& operator/=(size_t const& n) noexcept {
    start_bank /= n;
    end_bank /= n;
    wins /= n;
    losses /= n;
    pushes /= n;
    blackjacks /= n;
    surrenders /= n;
    splits /= n;
    init_wagered /= n;
    wagered /= n;
    return *this;
  }
};

template <strategy_t S>
class player {
  double bank_;
  size_t size_ = 1;
  std::array<hand, 4> hands_ = {};
  stats stats_{};

  static constexpr S strategy_{};

 public:
  constexpr player(double bank) noexcept : bank_(bank), stats_{bank} {}

  [[nodiscard]] constexpr size_t bank() const noexcept { return bank_; }

  [[nodiscard]] constexpr size_t size() const noexcept { return size_; }

  [[nodiscard]] constexpr std::array<hand, 4>& hands() noexcept {
    return hands_;
  }

  [[nodiscard]] constexpr std::array<hand, 4> const& hands() const noexcept {
    return hands_;
  }

  [[nodiscard]] constexpr action decide(size_t i,
                                        card_t upcard) const noexcept {
    debug_assert(i < size_);
    auto const& hand = hands_[i];
    card_t pair = hand.first();
    auto a = strategy_.decide({card::value(upcard), hand.value(), hand.soft(),
                               can_double(i), can_surrender(i), can_split(i),
                               card::value(pair)});
    return a;
  }

  [[nodiscard]] constexpr double bet(double tc) noexcept {
    auto bet = strategy_.bet({tc});
    stats_.wagered += bet;
    stats_.init_wagered += bet;
    return bet;
  }

  void hit(size_t i, card_t card) noexcept {
    debug_assert(i < size_);
    auto& hand = hands_[i];
    hand.add(card);
    if (hand.bust()) {
      hand.finish();
    }
  }

  void stand(size_t i) noexcept {
    debug_assert(i < size_);
    hands_[i].finish();
  }

  [[nodiscard]] constexpr bool can_double(size_t i) const noexcept {
    return hands_[i].size() == 2 &&
           (das || size_ == 1);  // Ony first hand if no DAS
  }

  void double_down(size_t i, card_t card) noexcept {
    debug_assert(i < size_);
    auto& hand = hands_[i];
    stats_.wagered += hand.bet;
    hand.bet *= 2;
    hand.add(card);
    hand.finish();
  }

  [[nodiscard]] constexpr bool can_split(size_t i) const noexcept {
    return hands_[i].pair() && size_ < 4;
  }

  void split(size_t i, std::array<card_t, 2> cards) noexcept {
    debug_assert(i < size_);
    auto& oldh = hands_[i];
    auto& newh = hands_[size_++];
    stats_.wagered += newh.bet;

    // Initialize new hand
    newh.reset();
    newh.bet = oldh.bet;
    newh.add(oldh.second());
    newh.add(cards[1]);

    // Update old hand
    auto first = oldh.first();
    oldh.reset();
    oldh.add(first);
    oldh.add(cards[0]);
    oldh.bet = newh.bet;

    // Ace pair special case
    if (card::value(oldh.first()) == 11) {
      if constexpr (rsa) {
        if (card::value(cards[0]) != 11) {
          oldh.finish();
        }
        if (card::value(cards[1]) != 11) {
          newh.finish();
        }
      } else {
        newh.finish();
        oldh.finish();
      }
    }
    stats_.splits++;
  }

  [[nodiscard]] constexpr bool can_surrender(size_t i) const noexcept {
    if (size_ > 1) {
      return false;
    }
    auto const& hand = hands_[i];
    return !hand.soft() && hand.size() == 2;
  }

  void surrender(size_t i) noexcept {
    debug_assert(i < size_);
    auto& hand = hands_[i];
    hand.surrender();
    bank_ -= hand.bet / 2;
    stats_.surrenders++;
  }

  void win(size_t i) noexcept {
    debug_assert(i < size_);
    if (auto const& hand = hands_[i]; hand.blackjack() && size_ == 1)
        [[unlikely]] {
      bank_ += hand.bet * blackjack_payout;
      ++stats_.blackjacks;
    } else {
      bank_ += hand.bet;
    }
    ++stats_.wins;
  }

  void lose(size_t i) noexcept {
    debug_assert(i < size_);
    auto const& hand = hands_[i];
    bank_ -= hand.bet;
    stats_.losses++;
  }

  void push(size_t i) noexcept {
    debug_assert(i < size_);
    stats_.pushes++;
  }

  constexpr void settle(size_t i, hand& dealer) noexcept {
    debug_assert(i < size_);
    if (hands_[i].surrendered()) {
      return;
    }
    if (hands_[i].bust()) {
      lose(i);
      return;
    }
    if (dealer.bust()) {
      win(i);
      return;
    }
    auto dv = dealer.value();
    if (auto const& hand = hands_[i];
        dealer.blackjack() && hand.blackjack() && size_ == 1) [[unlikely]] {
      push(i);
    } else if (dealer.blackjack()) [[unlikely]] {
      lose(i);
    } else if (hand.blackjack() && size_ == 1) [[unlikely]] {
      win(i);
    } else [[likely]] {
      auto v = hand.value();
      if (v == dv) {
        push(i);
      } else if (v > dv) {
        win(i);
      } else if (v < dv) {
        lose(i);
      }
    }
  }

  void clear() noexcept {
    for (auto& hand : hands_) {
      hand.reset();
    }
    size_ = 1;
  }

  void reset() noexcept {
    clear();
    stats_.reset();
    bank_ = 0;
  }

  constexpr stats const& stats() noexcept {
    stats_.end_bank = bank_;
    return stats_;
  }
};

using basic_player = player<basic_strategy>;
using count_player = player<count_strategy>;

}  // namespace bj