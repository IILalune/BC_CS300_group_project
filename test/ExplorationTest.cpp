/** @file ExplorationTest.cpp
 * @brief Calls Exploration directly and checks what it returns.
 *
 * These floors have no combat rooms: entering one starts a battle, which
 * reads the player's choices from std::cin.
 */

#include <gtest/gtest.h>

#include <iostream>
#include <memory>
#include <random>
#include <vector>

#include "Classes/Character/Character.h"
#include "Classes/Game/Exploration.h"
#include "Classes/Navigation/DungeonMap.h"

namespace {
// An entrance (#1) connected to a treasure room (#2).
struct TestRoom {
    Character hero{"Bob"};
    std::unique_ptr<Exploration> exploration;

    TestRoom() {
        auto floor = std::make_unique<DungeonMap>(std::cout, std::mt19937(7));
        floor->GenerateNewRoom(RoomType::Start, "Entrance");
        floor->GenerateNewRoom(RoomType::Treasure, "Vault");
        floor->ConnectBothRoom(1, 2);
        exploration = std::make_unique<Exploration>(std::move(floor), hero);
    }
};

const std::vector<int> fromEntrance{2};  // the routes listed from room #1
const std::vector<int> fromVault{1};     // the routes listed from room #2
}  // namespace

TEST(ExplorationTest, RoutesListConnectedRooms) {
    TestRoom dungeon;
    EXPECT_EQ(dungeon.exploration->routes(), fromEntrance);
    dungeon.exploration->look();  // only prints
    EXPECT_EQ(dungeon.exploration->routes(), fromEntrance);
}

TEST(ExplorationTest, GoAndBackMoveBetweenRooms) {
    TestRoom dungeon;
    EXPECT_EQ(dungeon.exploration->go(2), Outcome::Continue);
    EXPECT_EQ(dungeon.exploration->routes(), fromVault);
    EXPECT_EQ(dungeon.exploration->back(), Outcome::Continue);
    EXPECT_EQ(dungeon.exploration->routes(), fromEntrance);
}

TEST(ExplorationTest, ImpossibleMovesStayPut) {
    TestRoom dungeon;
    EXPECT_EQ(dungeon.exploration->go(5), Outcome::Continue);  // not connected
    EXPECT_EQ(dungeon.exploration->back(), Outcome::Continue);  // nowhere to go back to
    EXPECT_EQ(dungeon.exploration->routes(), fromEntrance);
}

TEST(ExplorationTest, OpeningTheChestGivesLootOnce) {
    TestRoom dungeon;
    dungeon.exploration->go(2);

    EXPECT_TRUE(dungeon.exploration->openChest());
    EXPECT_EQ(dungeon.hero.getConsumableItemCount(), 1);  // a potion
    EXPECT_EQ(dungeon.hero.getGearItemCount(), 1);        // a sword or shield
    EXPECT_FALSE(dungeon.exploration->openChest());       // already open
}

TEST(ExplorationTest, NothingToOpenOrTakeAtTheEntrance) {
    TestRoom dungeon;
    EXPECT_FALSE(dungeon.exploration->openChest());
    dungeon.exploration->takeLoot();
    EXPECT_EQ(dungeon.hero.getGearItemCount(), 0);
    EXPECT_EQ(dungeon.hero.getConsumableItemCount(), 0);
}
