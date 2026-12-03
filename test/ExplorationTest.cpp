/** @file ExplorationTest.cpp
 * @brief Calls Exploration directly and checks what it returns.
 *
 * Combat reads the player's choices from std::cin.
 */

#include <gtest/gtest.h>

#include <iostream>
#include <memory>
#include <random>
#include <sstream>
#include <vector>

#include "Classes/Character/Character.h"
#include "Classes/Game/Exploration.h"
#include "Classes/Game/Menus/MainMenu.h"
#include "Classes/Items and Skills/ItemId.h"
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
    EXPECT_EQ(dungeon.hero.getGearItemCount(), 1);
    EXPECT_FALSE(dungeon.exploration->openChest());       // already open
}

TEST(ExplorationTest, NothingToOpenOrTakeAtTheEntrance) {
    TestRoom dungeon;
    EXPECT_FALSE(dungeon.exploration->openChest());
    dungeon.exploration->takeLoot();
    EXPECT_EQ(dungeon.hero.getGearItemCount(), 0);
    EXPECT_EQ(dungeon.hero.getConsumableItemCount(), 0);
}

TEST(ExplorationTest, StairsAreOptionalAndKeepTheHeroWhenReplacingTheFloor) {
    std::ostringstream report;
    auto floor = std::make_unique<DungeonMap>(report, std::mt19937(7));
    floor->GenerateNewRoom(RoomType::Start, "Entrance");
    floor->GenerateNewRoom(RoomType::Boss, "Dragon");
    floor->ConnectBothRoom(1, 2);

    Character hero("Bob");
    ASSERT_TRUE(hero.addItem(ItemRegistry::inventoryItem(ItemId::PlateBoots)));
    ASSERT_TRUE(hero.equipItem(1));
    ASSERT_TRUE(hero.increaseSkillLevel(SkillId::Fire));
    Character target("Target");
    ASSERT_TRUE(hero.useSkill(SkillId::Fire, target));
    const int mana = hero.getMana();
    Exploration exploration(std::move(floor), hero);
    MainMenu menu(exploration, hero);
    EXPECT_TRUE(menu.processCommand("n"));
    EXPECT_TRUE(menu.processCommand("finish"));
    EXPECT_EQ(menu.getOutcome(), Outcome::Continue);

    std::istringstream attacks("m\nm\nm\nm\n");
    auto* previousInput = std::cin.rdbuf(attacks.rdbuf());
    const auto afterBattle = exploration.go(2);
    std::cin.rdbuf(previousInput);
    ASSERT_EQ(afterBattle, Outcome::Continue);
    ASSERT_EQ(hero.getConsumableItemCount(), 1);
    const int health = hero.getHealth();
    const int gear = hero.getGearItemCount();

    // Walk away to collect missed rewards, then return to the unlocked stairs.
    EXPECT_EQ(exploration.back(), Outcome::Continue);
    EXPECT_EQ(exploration.leaveFloor(false), Outcome::Continue);
    EXPECT_EQ(exploration.go(2), Outcome::Continue);
    EXPECT_TRUE(menu.processCommand("finish"));
    EXPECT_EQ(menu.getOutcome(), Outcome::Won);
    EXPECT_TRUE(menu.processCommand("n"));
    EXPECT_EQ(menu.getOutcome(), Outcome::Continue);

    EXPECT_EQ(exploration.routes(), fromEntrance);
    EXPECT_EQ(exploration.back(), Outcome::Continue);
    EXPECT_NE(report.str().find("No previous room"), std::string::npos);
    EXPECT_EQ(exploration.leaveFloor(false), Outcome::Continue);
    EXPECT_EQ(hero.getHealth(), health);
    EXPECT_EQ(hero.getMana(), mana);
    EXPECT_EQ(hero.getDefense(), 5);
    EXPECT_EQ(hero.getSkillLevel(SkillId::Fire), 1);
    EXPECT_EQ(hero.getConsumableItemCount(), 1);
    EXPECT_EQ(hero.getGearItemCount(), gear);
}
