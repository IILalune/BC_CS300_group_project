#include <random>

#include "Classes/Game/Game.h"

int main() {
    Game game{std::mt19937(std::random_device{}())};
    game.run();
}