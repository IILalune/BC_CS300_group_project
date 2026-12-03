#include <gtest/gtest.h>

#include <array>
#include <random>
#include <sstream>
#include <string>

#include "Classes/Character/Monster.h"
#include "Classes/Items and Skills/ItemId.h"
#include "Classes/Navigation/DungeonMap.h"

namespace {
BattleResult fight(DungeonMap& map, Character& player, const char* commands) {
    std::istringstream input(commands);
    return map.FightCurrentRoom(player, input);
}

// Exercise the victory and collection paths without depending on monster stats or AI.
BattleResult finishEncounter(DungeonMap& map, Character& player) {
    BattleResult result = BattleResult::NoEncounter;
    const int count = map.CurrentRoom()->enemyCount();
    for (int i = 0; i < count; ++i) {
        auto enemy = map.CurrentRoom()->frontEnemy();
        enemy->takeDamage(enemy->getHealth() - 1);
        result = fight(map, player, "m\n");
        if (result != BattleResult::InputClosed) break;
    }
    return result;
}
}  // namespace

TEST(LootTest, NormalVictoryRollsPotionAndGearIndependentlyAndOnlyOnce) {
    constexpr int trials = 4096;
    int outcomes[2][2] = {};
    for (int seed = 0; seed < trials; ++seed) {
        SCOPED_TRACE(seed);
        std::ostringstream report;
        DungeonMap map(report, std::mt19937(seed));
        Character player("Hero");
        map.GenerateNewRoom(RoomType::Normal, "Guard post");
        ASSERT_EQ(finishEncounter(map, player), BattleResult::Victory);

        const int potions = player.getConsumableItemCount();
        const int gear = player.getGearItemCount();
        ASSERT_GE(potions, 0);
        ASSERT_LE(potions, 1);
        ASSERT_GE(gear, 0);
        ASSERT_LE(gear, 1);
        if (potions) {
            EXPECT_EQ(player.getConsumableItem(1)->getItemId(), ItemId::HealthPotion);
        }
        if (gear) {
            EXPECT_TRUE(player.getGearItem(1)->isEquipable());
        }
        ++outcomes[potions][gear];
        EXPECT_EQ(fight(map, player, ""), BattleResult::NoEncounter);
        map.CollectCurrentLoot(player);
        EXPECT_EQ(player.getConsumableItemCount(), potions);
        EXPECT_EQ(player.getGearItemCount(), gear);
    }
    // Fixed seeds and broad sampling bounds keep this portable across RNG libraries.
    EXPECT_NEAR((outcomes[1][0] + outcomes[1][1]) / double(trials), 0.30, 0.03);
    EXPECT_NEAR((outcomes[0][1] + outcomes[1][1]) / double(trials), 0.05, 0.015);
    EXPECT_NEAR(outcomes[1][1] / double(trials), 0.30 * 0.05, 0.01);
    EXPECT_GT(outcomes[0][0], 0);
}

TEST(LootTest, OpeningAChestAwardsOnceEvenAfterLeavingAndReturning) {
    std::ostringstream report;
    DungeonMap map(report, std::mt19937(42));
    Character player("Hero");
    const int start = map.GenerateNewRoom(RoomType::Start, "Entrance");
    const int chest = map.GenerateNewRoom(RoomType::Treasure, "Vault");
    ASSERT_TRUE(map.ConnectBothRoom(start, chest));
    EXPECT_FALSE(map.OpenCurrentTreasure(player));
    ASSERT_TRUE(map.MoveToRoom(chest));
    map.CollectCurrentLoot(player);
    EXPECT_EQ(player.getConsumableItemCount(), 0);
    EXPECT_EQ(player.getGearItemCount(), 0);
    ASSERT_TRUE(map.OpenCurrentTreasure(player));
    ASSERT_EQ(player.getConsumableItemCount(), 1);
    EXPECT_EQ(player.getConsumableItem(1)->getItemId(), ItemId::HealthPotion);
    ASSERT_EQ(player.getGearItemCount(), 1);
    EXPECT_TRUE(player.getGearItem(1)->isEquipable());
    EXPECT_NE(report.str().find("dropped: Health Potion"), std::string::npos);
    EXPECT_NE(report.str().find("Health Potion added to consumable bag"), std::string::npos);
    const int potions = player.getConsumableItemCount();
    const int gear = player.getGearItemCount();
    EXPECT_FALSE(map.OpenCurrentTreasure(player));
    ASSERT_TRUE(map.GoBack());
    ASSERT_TRUE(map.MoveToRoom(chest));
    EXPECT_FALSE(map.OpenCurrentTreasure(player));
    map.CollectCurrentLoot(player);
    EXPECT_EQ(player.getConsumableItemCount(), potions);
    EXPECT_EQ(player.getGearItemCount(), gear);
}

TEST(LootTest, ChestsChooseUniformlyFromEveryRegisteredEquipmentItem) {
    constexpr int trials = 4096;
    std::array<int, ItemId::Count> gearCounts{};
    for (int seed = 0; seed < trials; ++seed) {
        SCOPED_TRACE(seed);
        std::ostringstream report;
        DungeonMap map(report, std::mt19937(seed));
        Character player("Hero");
        map.GenerateNewRoom(RoomType::Treasure, "Vault");
        ASSERT_TRUE(map.OpenCurrentTreasure(player));
        ASSERT_EQ(player.getConsumableItemCount(), 1);
        EXPECT_EQ(player.getConsumableItem(1)->getItemId(), ItemId::HealthPotion);
        ASSERT_EQ(player.getGearItemCount(), 1);
        ++gearCounts.at(player.getGearItem(1)->getItemId());
    }

    int gearTypes = 0;
    for (int id = 0; id < ItemId::Count; ++id) {
        SCOPED_TRACE(id);
        if (ItemRegistry::inventoryItem(id)->isEquipable()) {
            ++gearTypes;
            EXPECT_NEAR(gearCounts[id] / double(trials), 1.0 / 17, 0.02);
        } else {
            EXPECT_EQ(gearCounts[id], 0);
        }
    }
    EXPECT_EQ(gearTypes, 17);
}

TEST(LootTest, EarlyClearAndDefeatDoNotAwardLoot) {
    std::ostringstream report;
    DungeonMap map(report, std::mt19937(4));
    Character player("Hero");
    map.GenerateNewRoom(RoomType::Boss, "Dragon den");
    EXPECT_FALSE(map.ClearCurrentRoom());
    EXPECT_EQ(fight(map, player, ""), BattleResult::InputClosed);
    map.CollectCurrentLoot(player);
    EXPECT_EQ(player.getConsumableItemCount(), 0);
    EXPECT_EQ(player.getGearItemCount(), 0);
    player.takeDamage(player.getHealth() - 1);
    ASSERT_EQ(fight(map, player, "m\n"), BattleResult::Defeat);
    EXPECT_LE(player.getHealth(), 0);
    EXPECT_FALSE(map.CurrentRoom()->isCleared());
    map.CollectCurrentLoot(player);
    EXPECT_EQ(player.getConsumableItemCount(), 0);
    EXPECT_EQ(player.getGearItemCount(), 0);
}

TEST(LootTest, FullBagsLeaveBothBossDropsForSeparateRetriesInThatRoom) {
    // Check boss drop rates, then replay one of the seeds with full bags.
    constexpr int trials = 2048;
    int gearDrops = 0;
    int gearSeed = -1;
    int gearId = -1;
    for (int seed = 0; seed < trials; ++seed) {
        SCOPED_TRACE(seed);
        std::ostringstream report;
        DungeonMap map(report, std::mt19937(seed));
        Character player("Hero");
        map.GenerateNewRoom(RoomType::Boss, "Dragon den");
        ASSERT_EQ(finishEncounter(map, player), BattleResult::Victory);
        ASSERT_EQ(player.getConsumableItemCount(), 1);
        EXPECT_EQ(player.getConsumableItem(1)->getItemId(), ItemId::HealthPotion);
        if (player.getGearItemCount() != 0) {
            ASSERT_EQ(player.getGearItemCount(), 1);
            EXPECT_TRUE(player.getGearItem(1)->isEquipable());
            ++gearDrops;
            gearSeed = seed;
            gearId = player.getGearItem(1)->getItemId();
        }
    }
    EXPECT_NEAR(gearDrops / double(trials), 0.20, 0.04);
    ASSERT_GE(gearSeed, 0);

    std::ostringstream report;
    DungeonMap map(report, std::mt19937(gearSeed));
    Character player("Hero");
    const int boss = map.GenerateNewRoom(RoomType::Boss, "Dragon den");
    const int safe = map.GenerateNewRoom(RoomType::Start, "Camp");
    ASSERT_TRUE(map.ConnectBothRoom(boss, safe));
    for (int i = 0; i < 5; ++i) {
        ASSERT_TRUE(player.addItem(ItemRegistry::inventoryItem(ItemId::HealthPotion)));
    }
    for (int i = 0; i < 10; ++i) {
        ASSERT_TRUE(player.addItem(ItemRegistry::inventoryItem(ItemId::IronSword)));
    }
    ASSERT_EQ(finishEncounter(map, player), BattleResult::Victory);
    EXPECT_EQ(player.getConsumableItemCount(), 5);
    EXPECT_EQ(player.getGearItemCount(), 10);
    EXPECT_NE(report.str().find("consumable bag full"), std::string::npos);
    EXPECT_NE(report.str().find("gear bag full"), std::string::npos);

    ASSERT_TRUE(player.removeConsumableItem(1));
    map.CollectCurrentLoot(player);
    ASSERT_EQ(player.getConsumableItemCount(), 5);
    EXPECT_EQ(player.getGearItemCount(), 10);
    ASSERT_TRUE(player.removeConsumableItem(1));
    ASSERT_TRUE(player.removeGearItem(1));
    ASSERT_TRUE(map.MoveToRoom(safe));
    map.CollectCurrentLoot(player);
    EXPECT_EQ(player.getGearItemCount(), 9);
    ASSERT_TRUE(map.GoBack());
    map.CollectCurrentLoot(player);
    EXPECT_EQ(player.getConsumableItemCount(), 4);
    ASSERT_EQ(player.getGearItemCount(), 10);
    EXPECT_EQ(player.getGearItem(10)->getItemId(), gearId);
    ASSERT_TRUE(player.removeGearItem(1));
    map.CollectCurrentLoot(player);
    EXPECT_EQ(player.getGearItemCount(), 9);
    EXPECT_EQ(player.getConsumableItemCount(), 4);
}

TEST(LootTest, UsePotionCapsHealthRemovesOneSlotAndLeavesGearAlone) {
    Character player("Hero");
    auto potion = ItemRegistry::inventoryItem(ItemId::HealthPotion);
    auto sword = ItemRegistry::inventoryItem(ItemId::IronSword);
    ASSERT_TRUE(player.addItem(sword));
    ASSERT_TRUE(player.addItem(potion));
    ASSERT_TRUE(player.addItem(potion));
    EXPECT_FALSE(player.useConsumableItem(1));
    player.takeDamage(2);
    EXPECT_FALSE(player.useConsumableItem(0));
    EXPECT_FALSE(player.useConsumableItem(3));
    EXPECT_EQ(player.getConsumableItemCount(), 2);
    ASSERT_TRUE(player.useConsumableItem(2));
    EXPECT_EQ(player.getHealth(), player.getMaxHealth());
    EXPECT_EQ(player.getConsumableItemCount(), 1);
    EXPECT_EQ(player.getConsumableItem(1), potion);
    EXPECT_EQ(player.getGearItemCount(), 1);
    EXPECT_EQ(player.getGearItem(1), sword);
}

TEST(LootTest, DrinkingIsOneTurnAndOnlyTheLivingOpponentAttacks) {
    std::ostringstream report;
    DungeonMap map(report, std::mt19937(6));
    Character player("Hero");
    map.GenerateNewRoom(RoomType::Boss, "Dragon den");
    const auto dragon = map.CurrentRoom()->frontEnemy();
    const int dragonHealth = dragon->getHealth();
    player.takeDamage(20);
    const int hurtHealth = player.getHealth();
    ASSERT_TRUE(player.addItem(ItemRegistry::inventoryItem(ItemId::HealthPotion)));
    ASSERT_EQ(fight(map, player, "i\n1\n"), BattleResult::InputClosed);
    EXPECT_EQ(player.getConsumableItemCount(), 0);
    EXPECT_EQ(player.getHealth(), hurtHealth + 5 - dragon->getMinPhysicalAttack());
    EXPECT_EQ(dragon->getHealth(), dragonHealth);
    EXPECT_NE(report.str().find("Health Potion"), std::string::npos);
}

TEST(LootTest, FailedInventoryChoicesAndEofAreFreeAndCancelReturnsToCombat) {
    std::ostringstream report;
    DungeonMap map(report, std::mt19937(7));
    Character player("Hero");
    map.GenerateNewRoom(RoomType::Boss, "Dragon den");
    const auto dragon = map.CurrentRoom()->frontEnemy();
    const int dragonHealth = dragon->getHealth();
    EXPECT_EQ(fight(map, player, "i\n"), BattleResult::InputClosed);
    EXPECT_EQ(player.getHealth(), player.getMaxHealth());
    ASSERT_TRUE(player.addItem(ItemRegistry::inventoryItem(ItemId::HealthPotion)));
    EXPECT_EQ(fight(map, player, "i\n1\n"), BattleResult::InputClosed);
    EXPECT_EQ(player.getHealth(), player.getMaxHealth());
    EXPECT_EQ(player.getConsumableItemCount(), 1);
    player.takeDamage(10);
    const int hurtHealth = player.getHealth();
    for (const char* commands : {"i\n", "i\n99\n", "i\nbad\n", "i\n0\n", "i\nb\n"}) {
        SCOPED_TRACE(commands);
        EXPECT_EQ(fight(map, player, commands), BattleResult::InputClosed);
        EXPECT_EQ(player.getConsumableItemCount(), 1);
        EXPECT_EQ(player.getHealth(), hurtHealth);
        EXPECT_EQ(dragon->getHealth(), dragonHealth);
    }
    EXPECT_EQ(fight(map, player, "i\nb\nm\n"), BattleResult::InputClosed);
    EXPECT_EQ(dragon->getHealth(), dragonHealth - player.getMagicAttack());
    EXPECT_EQ(player.getHealth(), hurtHealth - dragon->getMinPhysicalAttack());
}
