#include <chrono>
#include <iostream>
#include <string>

#include "bj/card.h"
#include "bj/simulation.h"
#include "bj/table.h"

using namespace bj;

int main() {
  auto sim = simulation<10, table<shoe, basic_player>>();

  sim.run(100'000'000);

  return 0;
}
