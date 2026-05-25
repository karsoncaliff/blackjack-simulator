#pragma once

#include <random>

namespace bj {

inline constexpr double initial_bankroll = 1'000;
inline constexpr double min_bet = 1;
inline constexpr double max_bet = 1'000;
inline constexpr double blackjack_payout = 1.5;  // 3:2
inline constexpr double bet_spread = 8;

inline constexpr double count_mult = 2;  // Increase in bet size per count
inline constexpr double count_ramp =
    bet_spread * min_bet / count_mult;  // Max count to raise bet

inline constexpr bool das = true;  // Double after spit
inline constexpr bool rsa = true;  // Resplit aces

inline constexpr size_t iterations = 100'000'000;
inline constexpr bool dh17 = true;
inline constexpr size_t shoe = 8;
inline constexpr double penetration = 0.75;

inline std::random_device rd;
inline std::mt19937 gen(rd());
inline std::uniform_int_distribution<size_t> dis(0, SIZE_MAX);

}  // namespace bj