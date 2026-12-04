#include <gtest/gtest.h>

#include <random>
#include <sstream>
#include <stdexcept>

#include "Classes/Character/Character.h"
#include "Classes/Character/Monster.h"
#include "Classes/Navigation/DungeonMap.h"
#include "Classes/Items and Skills/ItemId.h"
#include "Classes/Items and Skills/Skill/FireSkill.h"
#include "Classes/Items and Skills/Skill/Skill.h"
#include "Classes/Items and Skills/Skill/WaterSkill.h"

TEST(CharacterInventoryTest, SeparatesGearAndConsumables) {
    Character player("Hero");

    EXPECT_FALSE(player.addItem(nullptr));
    ASSERT_TRUE(player.addItem(ItemRegistry::inventoryItem(ItemId::IronSword)));
    ASSERT_TRUE(player.addItem(ItemRegistry::inventoryItem(ItemId::HealthPotion)));

    EXPECT_EQ(player.getGearItemCount(), 1);
    EXPECT_EQ(player.getConsumableItemCount(), 1);
    EXPECT_EQ(player.getGearItem(1)->getItemId(), ItemId::IronSword);
    EXPECT_EQ(player.getConsumableItem(1)->getItemId(), ItemId::HealthPotion);
    EXPECT_THROW(player.getGearItem(0), std::out_of_range);
    EXPECT_THROW(player.getConsumableItem(2), std::out_of_range);
}

TEST(CharacterInventoryTest, EnforcesEachBagCapacityAndRemovesByPosition) {
    Character player("Hero");
    BaseItem* sword = ItemRegistry::inventoryItem(ItemId::IronSword);
    BaseItem* potion = ItemRegistry::inventoryItem(ItemId::HealthPotion);

    for (int i = 0; i < 10; ++i) {
        ASSERT_TRUE(player.addItem(sword));
    }
    EXPECT_FALSE(player.addItem(sword));
    EXPECT_EQ(player.getGearItemCount(), 10);
    EXPECT_FALSE(player.removeGearItem(0));
    EXPECT_TRUE(player.removeGearItem(10));
    EXPECT_EQ(player.getGearItemCount(), 9);

    for (int i = 0; i < 5; ++i) {
        ASSERT_TRUE(player.addItem(potion));
    }
    EXPECT_FALSE(player.addItem(potion));
    EXPECT_EQ(player.getConsumableItemCount(), 5);
    EXPECT_TRUE(player.removeConsumableItem(1));
    EXPECT_EQ(player.getConsumableItemCount(), 4);
}

TEST(CharacterInventoryTest, PotionUseHealsAndConsumesOnlyOnSuccess) {
    Character player("Hero");
    BaseItem* potion = ItemRegistry::inventoryItem(ItemId::HealthPotion);
    ASSERT_TRUE(player.addItem(potion));

    EXPECT_FALSE(player.useConsumableItem(0));
    EXPECT_FALSE(player.useConsumableItem(2));
    EXPECT_EQ(player.getConsumableItemCount(), 1);

    player.takeDamage(20);
    EXPECT_TRUE(player.useConsumableItem(1));
    EXPECT_EQ(player.getHealth(), 100);
    EXPECT_EQ(player.getConsumableItemCount(), 0);

    ASSERT_TRUE(player.addItem(potion));
    player.restoreHealth(player.getMaxHealth() - player.getHealth());
    EXPECT_FALSE(player.useConsumableItem(1)); // HP is full
    EXPECT_EQ(player.getConsumableItemCount(), 1);
}

TEST(CharacterEquipmentTest, EquipmentChangesStatusValuesAndSwapsItems) {
    Character player("Hero");
    auto* sword = ItemRegistry::inventoryItem(ItemId::IronSword);
    auto* shield = ItemRegistry::inventoryItem(ItemId::IronShield);
    auto* boots = ItemRegistry::inventoryItem(ItemId::PlateBoots);
    auto* charm = ItemRegistry::inventoryItem(ItemId::StrengthCharm);
    auto* staff = ItemRegistry::inventoryItem(ItemId::GreatStaff);

    ASSERT_TRUE(player.addItem(sword));
    ASSERT_TRUE(player.addItem(shield));
    ASSERT_TRUE(player.addItem(boots));
    ASSERT_TRUE(player.addItem(charm));

    ASSERT_TRUE(player.equipItem(1)); // weapon
    ASSERT_TRUE(player.equipItem(1)); // armor
    ASSERT_TRUE(player.equipItem(1)); // boots
    ASSERT_TRUE(player.equipItem(1)); // charm
    EXPECT_EQ(player.getGearItemCount(), 0);
    EXPECT_EQ(player.getMinPhysicalAttack(), 50); // sword + charm
    EXPECT_EQ(player.getMaxPhysicalAttack(), 90);
    EXPECT_EQ(player.getMagicAttack(), 25);
    EXPECT_EQ(player.getDefense(), 13); // shield + boots + charm

    ASSERT_TRUE(player.addItem(staff));
    ASSERT_TRUE(player.equipItem(1)); // replaces the sword in the weapon slot
    EXPECT_EQ(player.getGearItemCount(), 1);
    EXPECT_EQ(player.getGearItem(1)->getItemId(), ItemId::IronSword);
    EXPECT_EQ(player.getMinPhysicalAttack(), 50);
    EXPECT_EQ(player.getMaxPhysicalAttack(), 90);
    EXPECT_EQ(player.getMagicAttack(), 37);

    EXPECT_TRUE(player.unequipItem(Weapon_Slot));
    EXPECT_EQ(player.getGearItemCount(), 2);
    EXPECT_EQ(player.getMinPhysicalAttack(), 45); // charm remains equipped
    EXPECT_EQ(player.getMagicAttack(), 25);
}

TEST(CharacterEquipmentTest, InvalidEquipAndFullBagUnequipDoNotLoseGear) {
    Character player("Hero");
    auto* sword = ItemRegistry::inventoryItem(ItemId::IronSword);
    auto* shield = ItemRegistry::inventoryItem(ItemId::IronShield);

    ASSERT_TRUE(player.addItem(sword));
    EXPECT_FALSE(player.equipItem(0));
    EXPECT_FALSE(player.equipItem(2));
    ASSERT_TRUE(player.equipItem(1));
    EXPECT_FALSE(player.unequipItem(static_cast<EquipmentSlot>(99)));

    for (int i = 0; i < 10; ++i) {
        ASSERT_TRUE(player.addItem(shield));
    }
    EXPECT_FALSE(player.unequipItem(Weapon_Slot));
    EXPECT_EQ(player.getGearItemCount(), 10);
    EXPECT_EQ(player.getMinPhysicalAttack(), 45); // weapon stayed equipped
}

TEST(CharacterStatusTest, ExposesCurrentStatsAndXPForAStatusDisplay) {
    Character player("Hero");

    EXPECT_EQ(player.getName(), "Hero");
    EXPECT_EQ(player.getLevel(), 1);
    EXPECT_EQ(player.getExperiencePoints(), 0);
    EXPECT_EQ(player.getExperienceForNextLevel(), 100);
    EXPECT_EQ(player.getHealth(), 100);
    EXPECT_EQ(player.getMaxHealth(), 100);
    EXPECT_EQ(player.getMana(), 50);
    EXPECT_EQ(player.getMaxMana(), 50);
    EXPECT_EQ(player.getMinPhysicalAttack(), 40);
    EXPECT_EQ(player.getMaxPhysicalAttack(), 80);
    EXPECT_EQ(player.getMagicAttack(), 25);
    EXPECT_EQ(player.getDefense(), 0);
    EXPECT_EQ(player.getLevelPoint(), 2);
}

TEST(CharacterStatusTest, XPThresholdsAndLevelUpStatsFollowProgression) {
    Character player("Hero");
    const int xpRequired[] = {100, 105, 110, 115, 125, 135,
                              145, 155, 165, 180, 195};

    EXPECT_EQ(player.gainExperience(0), 0);
    EXPECT_EQ(player.gainExperience(-10), 0);
    EXPECT_EQ(player.getExperiencePoints(), 0);

    for (int i = 0; i < 11; ++i) {
        EXPECT_EQ(player.getExperienceForNextLevel(), xpRequired[i]) << "level "
            << player.getLevel();
        EXPECT_EQ(player.gainExperience(xpRequired[i]), 1);
        EXPECT_EQ(player.getLevel(), i + 2);
    }

    EXPECT_EQ(player.getExperiencePoints(), 0);
    EXPECT_EQ(player.getExperienceForNextLevel(), 210);
    EXPECT_EQ(player.getMaxHealth(), 155);
    EXPECT_EQ(player.getHealth(), 155);
    EXPECT_EQ(player.getMinPhysicalAttack(), 95);
    EXPECT_EQ(player.getMaxPhysicalAttack(), 135);
    EXPECT_EQ(player.getMagicAttack(), 47);
    EXPECT_EQ(player.getLevelPoint(), 13); // One new skill point for each of 11 levels.
}

TEST(CharacterStatusTest, LevelsGrantSkillPointsAndAllSkillsDefineMaxLevel) {
    Character player("Hero");
    EXPECT_FALSE(player.isMaxLevel());
    EXPECT_EQ(player.getLevelPoint(), 2);

    EXPECT_EQ(player.gainExperience(2730), 16); // Levels 2 through 17.
    EXPECT_EQ(player.getLevel(), 17);
    EXPECT_EQ(player.getLevelPoint(), 18);

    for (const auto& spell : spellCatalog) {
        for (int level = 0; level < 3; ++level) {
            ASSERT_TRUE(player.increaseSkillLevel(spell.id));
        }
    }
    EXPECT_EQ(player.getLevelPoint(), 0);
    EXPECT_TRUE(player.isMaxLevel());
    EXPECT_EQ(player.gainExperience(1000), 0);
    EXPECT_EQ(player.getLevel(), 17);
}

TEST(CharacterInventoryTest, ManaAndGreaterPotionsRestoreBothResourcesAndRespectCaps) {
    Character player("Hero");
    Character target("Target");
    ASSERT_TRUE(player.increaseSkillLevel(SkillId::Fire));
    ASSERT_TRUE(player.useSkill(SkillId::Fire, target));
    ASSERT_TRUE(player.addItem(ItemRegistry::inventoryItem(ItemId::ManaPotion)));
    EXPECT_EQ(player.getHealth(), player.getMaxHealth());
    EXPECT_EQ(player.getMana(), 40);
    ASSERT_TRUE(player.useConsumableItem(1)); // Works at full HP because MP is missing.
    EXPECT_EQ(player.getMana(), 50);

    ASSERT_TRUE(player.increaseSkillLevel(SkillId::Earth));
    ASSERT_TRUE(player.useSkill(SkillId::Earth, target));
    player.takeDamage(80);
    ASSERT_TRUE(player.addItem(ItemRegistry::inventoryItem(ItemId::GreaterRecoveryPotion)));
    EXPECT_EQ(player.getHealth(), 20);
    EXPECT_EQ(player.getMana(), 20);
    ASSERT_TRUE(player.useConsumableItem(1));
    EXPECT_EQ(player.getHealth(), 80);
    EXPECT_EQ(player.getMana(), 50);
}

TEST(CharacterEquipmentTest, NewGearCatalogContainsEightStatUpgrades) {
    const int newGear[] = {
        ItemId::DragonboneGreatsword, ItemId::RunicBattleaxe, ItemId::Spellblade,
        ItemId::AstralStaff, ItemId::MoonWand, ItemId::WarmageShield,
        ItemId::SageBoots, ItemId::DualityCharm
    };
    for (int id : newGear) {
        ASSERT_TRUE(ItemRegistry::inventoryItem(id)->isEquipable());
        EXPECT_GT(ItemRegistry::inventoryItem(id)->getPhysicalAttack() +
                  ItemRegistry::inventoryItem(id)->getMagicAttack(), 0);
    }
}

TEST(CharacterStatusTest, EveryMonsterHasFloorScaledExperienceReward) {
    const std::pair<MonsterKind, int> baseRewards[] = {
        {MonsterKind::Goblin, 25}, {MonsterKind::Wisp, 30},
        {MonsterKind::CaveShaman, 45}, {MonsterKind::Dragon, 100}
    };
    for (const auto& [kind, reward] : baseRewards) {
        Monster firstFloor(kind, 1);
        Monster secondFloor(kind, 2);
        EXPECT_EQ(firstFloor.getExperienceReward(), reward);
        EXPECT_EQ(secondFloor.getExperienceReward(), reward + (reward * 15 + 50) / 100);
    }
}

TEST(CharacterStatusTest, CarriesExcessXPAcrossMultipleLevels) {
    Character player("Hero");

    EXPECT_EQ(player.gainExperience(205), 2); // 100 to level 2, then 105 to 3
    EXPECT_EQ(player.getLevel(), 3);
    EXPECT_EQ(player.getExperiencePoints(), 0);
    EXPECT_EQ(player.getExperienceForNextLevel(), 110);
    EXPECT_EQ(player.getMaxHealth(), 110);
    EXPECT_EQ(player.getMinPhysicalAttack(), 50);
    EXPECT_EQ(player.getMagicAttack(), 29);
}

TEST(CharacterStatusTest, XPRequirementsKeepRisingByFifteenAfterLevelEleven) {
    Character player("Hero");
    ASSERT_EQ(player.gainExperience(2730), 16);
    ASSERT_EQ(player.getLevel(), 17);
    EXPECT_EQ(player.getExperienceForNextLevel(), 285);
    EXPECT_EQ(player.gainExperience(285), 1);
    EXPECT_EQ(player.getLevel(), 18);
    EXPECT_EQ(player.getExperienceForNextLevel(), 300);
}

TEST(CharacterExperienceTest, DefeatingBossAwardsXPAndLevelsThePlayerOnce) {
    std::ostringstream report;
    DungeonMap map(report, std::mt19937(1));
    int start = map.GenerateNewRoom(RoomType::Start, "Start");
    int boss = map.GenerateNewRoom(RoomType::Boss, "Boss");
    ASSERT_TRUE(map.ConnectBothRoom(start, boss));
    ASSERT_TRUE(map.MoveToRoom(boss));

    Character player("Hero");
    std::istringstream attacks("m\nm\nm\nm\n");
    EXPECT_EQ(map.FightCurrentRoom(player, attacks), BattleResult::Victory);
    EXPECT_EQ(player.getExperiencePoints(), 0);
    EXPECT_EQ(player.getLevel(), 2);
    EXPECT_EQ(player.getMaxHealth(), 105);
    EXPECT_NE(report.str().find("gained 100 XP"), std::string::npos);

    std::istringstream noMoreBattleInput;
    EXPECT_EQ(map.FightCurrentRoom(player, noMoreBattleInput), BattleResult::NoEncounter);
    EXPECT_EQ(player.getExperiencePoints(), 0);
    EXPECT_EQ(player.getLevel(), 2);
}

TEST(WaterSkillTest, AllLevelsScaleAndOnlyWaterMarksTriggerTheBonus) {
    for (int level = 1; level <= 3; ++level) {
        Character caster("Hero"), target("Enemy");
        caster.takeDamage(20);
        WaterSkill water("Water", level, 0);

        ASSERT_TRUE(water.useSkill(caster, target));
        const int firstHit = 30 + level * 5;
        const int heal = 3 + level * 2;
        EXPECT_EQ(target.getHealth(), 100 - firstHit);
        EXPECT_EQ(caster.getHealth(), 80 + heal);

        ASSERT_TRUE(water.useSkill(caster, target));
        int expectedHealth = 100 - firstHit - firstHit - 12;
        if (expectedHealth < 0) expectedHealth = 0;
        EXPECT_EQ(target.getHealth(), expectedHealth);
        EXPECT_EQ(caster.getHealth(), 80 + 2 * heal);
    }

    Character caster("Hero"), target("Enemy");
    FireSkill fire("Fire", 1, 0, 0);
    WaterSkill water("Water", 1, 0);
    ASSERT_TRUE(fire.useSkill(caster, target));
    ASSERT_TRUE(water.useSkill(caster, target));
    EXPECT_EQ(target.getHealth(), 65); // Fire does not trigger Water's next-hit bonus
}
