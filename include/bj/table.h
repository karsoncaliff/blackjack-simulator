#pragma once

#include <string>
#include <tuple>

#include "bj/dealer.h"
#include "bj/deck.h"
#include "bj/player.h"
#include "bj/strategy.h"

namespace bj {

template <size_t Shoe, typename... Players>
  requires(std::constructible_from<Players, double> && ...)
class table {
  deck<Shoe> deck_;
  dealer dealer_{};
  std::tuple<Players...> players_;
  int8_t count_ = 0;

  static constexpr size_t size_ = sizeof...(Players);

  static constexpr int8_t count_table[10] = {1, 1, 1, 1, 1, 0, 0, 0, -1, -1};

  constexpr void count(card_t card) noexcept {
    count_ += count_table[card::value(card) - 2];
  }

  template <typename F, size_t... I>
  constexpr void each_player_impl(F&& f, std::index_sequence<I...>) noexcept {
    (f(std::get<I>(players_), I), ...);
  }

  template <typename F>
  constexpr void each_player(F&& f) noexcept {
    each_player_impl(std::forward<F>(f), std::index_sequence_for<Players...>{});
  }

 public:
  constexpr table(uint64_t seed, double initial_bankroll) noexcept
      : deck_(seed), players_(Players{initial_bankroll}...) {}

  constexpr void play() noexcept {
    if (1 - deck_.remaining() > penetration) {
      deck_.shuffle();
      count_ = 0;
    }

    // Place bets
    each_player([&](auto& p, size_t i) {
      p.clear();
      double const dr = deck_.size() / 52;
      double b = p.bet(dr > 0 ? count_ / dr : 0);
      p.hands()[0].bet = b;
    });
    dealer_.hand.reset();

    // Deal 1st card
    auto fcards = deck_.template draw<size_ + 1>();
    each_player([&](auto& p, size_t i) {
      count(fcards[i]);
      p.hit(0, fcards[i]);
    });
    count(fcards[size_]);
    dealer_.hand.add(fcards[size_]);

    // Deal 2nd card
    auto scards = deck_.template draw<size_ + 1>();
    each_player([&](auto& p, size_t i) {
      count(scards[i]);
      p.hit(0, scards[i]);
    });
    dealer_.hand.add(scards[size_]);

    // Player turns
    if (!dealer_.hand.blackjack()) [[likely]] {
      each_player([&](auto& p, size_t i) {
        for (size_t h = 0; h < p.size(); ++h) {
          while (p.hands()[h].active()) {
            switch (p.decide(h, (dealer_.hand.first()))) {
              case action::stand: {
                p.stand(h);
                break;
              }
              case action::hit: {
                auto card = deck_.draw();
                count(card);
                p.hit(h, card);
                break;
              }
              case action::double_or_hit:
              case action::double_or_stand: {
                auto card = deck_.draw();
                count(card);
                p.double_down(h, card);
                break;
              }
              case action::split: {
                auto cards = deck_.template draw<2>();
                count(cards[0]);
                count(cards[1]);
                p.split(h, cards);
                break;
              }
              case action::surrender: {
                p.surrender(h);
                break;
              }
              default: {
                break;
              }
            }
          }
        }
      });
    }

    count(scards[size_]);
    // Dealer turn
    while (dealer_.decide() == action::hit) {
      auto c = deck_.draw();
      count(c);
      dealer_.hand.add(c);
    }

    // Settle
    each_player([&](auto& p, size_t i) {
      for (size_t h = 0; h < p.size(); ++h) {
        p.settle(h, dealer_.hand);
      }
    });
  }

  [[nodiscard]] constexpr deck<Shoe>& deck() noexcept { return deck_; }

  [[nodiscard]] constexpr std::array<stats, sizeof...(Players)>
  stats() noexcept {
    std::array<struct stats, sizeof...(Players)> stats;
    each_player([&](auto& p, size_t i) { stats[i] = p.stats(); });
    return stats;
  }

  constexpr void reset() noexcept {
    count_ = 0;
    each_player([&](auto& p, size_t i) { p.reset(); });
    deck_.shuffle();
  }

  [[nodiscard]] static constexpr size_t count() noexcept {
    return sizeof...(Players);
  }
};

}  // namespace bj