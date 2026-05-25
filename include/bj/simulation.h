#pragma once

#include <chrono>
#include <iostream>

#include "bj/table.h"

namespace bj {

template <size_t N, typename T>
class simulation {
  T table_;
  std::array<long long, N> timespans_;
  std::array<std::array<stats, T::count()>, N> results_;
  std::array<stats, T::count()> averages_;

  constexpr auto iterate(size_t i) noexcept {
    auto const before = std::chrono::steady_clock::now();
    for (size_t j = 0; j < i; ++j) {
      table_.play();
    }
    auto const after = std::chrono::steady_clock::now();
    return std::chrono::duration_cast<std::chrono::milliseconds>(after - before)
        .count();
  }

 public:
  constexpr simulation(double bank = initial_bankroll) noexcept
      : table_(0, bank) {}

  constexpr void run(size_t i, std::optional<std::array<uint64_t, N>> seeds =
                                   std::nullopt) noexcept {
    auto const before = std::chrono::steady_clock::now();
    for (size_t j = 0; j < N; ++j) {
      if (seeds != std::nullopt) {
        table_.deck().seed = seeds.value()[j];
      } else {
        table_.deck().seed = dis(gen);
      }
      table_.reset();
      timespans_[j] = iterate(i);
      results_[j] = table_.stats();
    }
    auto const after = std::chrono::steady_clock::now();
    auto const ms =
        std::chrono::duration_cast<std::chrono::milliseconds>(after - before)
            .count();
    auto const sps = ms > 0 ? N * 1000 / static_cast<size_t>(ms) : N;
    std::cout << "\nCompleted " << std::to_string(N) << " simulations in " << ms
              << " ms (~" << sps << " simulations/second)\n";
    std::cout << "Dealer: " << (dh17 ? "H17" : "S17") << "\n"
              << "Shoe: " << table_.deck().capacity() / 52 << "\n"
              << "DAS: " << (das ? "true" : "false") << "\n"
              << "RSA: " << (rsa ? "true" : "false") << "\n"
              << "LS: " << "true" << "\n\n";
    for (size_t j = 0; j < N; ++j) {
      auto const time = timespans_[j];
      auto const rps = time > 0 ? i * 1000 / static_cast<size_t>(time) : i;
      std::cout << "\nSimulation " << j + 1 << ": " << i << " rounds in "
                << timespans_[j] << " ms (~" << rps << " rounds/second)\n";
      auto const stats = results_[j];
      for (size_t p = 0; p < T::count(); ++p) {
        auto const s = stats[p];
        averages_[p] += s;
        std::cout << "  Player " << p + 1 << ":\n"
                  << "    wins: " << s.wins << "\n"
                  << "    losses: " << s.losses << "\n"
                  << "    pushes: " << s.pushes << "\n"
                  << "    surrenders: " << s.surrenders << "\n"
                  << "    splits: " << s.splits << "\n"
                  << "    bjs: " << s.blackjacks << "\n"
                  << "    rounds: " << s.rounds() << "\n"
                  << "    start bank: " << s.start_bank << "\n"
                  << "    end bank: " << s.end_bank << "\n"
                  << "    profit: " << s.profit() << "\n"
                  << "    house edge: " << s.house_edge() << "\n\n";
      }
    }

    std::cout << "Averages:\n";
    for (size_t p = 0; p < T::count(); ++p) {
      auto s = averages_[p];
      s /= N;
      std::cout << "  Player " << p + 1 << ":\n"
                << "    wins: " << s.wins << "\n"
                << "    losses: " << s.losses << "\n"
                << "    pushes: " << s.pushes << "\n"
                << "    surrenders: " << s.surrenders << "\n"
                << "    splits: " << s.splits << "\n"
                << "    bjs: " << s.blackjacks << "\n"
                << "    rounds: " << s.rounds() << "\n"
                << "    start bank: " << s.start_bank << "\n"
                << "    end bank: " << s.end_bank << "\n"
                << "    profit: " << s.profit() << "\n"
                << "    house edge: " << s.house_edge() << "\n\n";
    }
  }
};

}  // namespace bj