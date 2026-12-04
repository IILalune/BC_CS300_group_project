#include <gtest/gtest.h>

#include <sstream>
#include <stdexcept>

#include "Classes/Character/Character.h"
#include "Classes/Character/Monster.h"
#include "Classes/Navigation/DungeonMap.h"
#include "Classes/Items and Skills/ItemId.h"
#include "Classes/Items and Skills/Skill/AirSkill.h"
#include "Classes/Items and Skills/Skill/EarthSkill.h"
#include "Classes/Items and Skills/Skill/FireSkill.h"
#include "Classes/Items and Skills/Skill/IceSkill.h"
#include "Classes/Items and Skills/Skill/LightningSkill.h"
#include "Classes/Items and Skills/Skill/WaterSkill.h"

TEST(SkillProgressTest, StartsLockedWithTwoPointsAndRejectsEarlyUpgrade) {
    Character player("Hero"), enemy("Enemy");
    EXPECT_EQ(player.getLevelPoint(), 2);
    EXPECT_EQ(player.getSkillLevel(SkillId::Fire), 0);
    EXPECT_FALSE(player.useSkill(SkillId::Fire, enemy));
    EXPECT_TRUE(player.increaseSkillLevel(SkillId::Fire));
    EXPECT_EQ(player.getLevelPoint(), 1);
    EXPECT_FALSE(player.increaseSkillLevel(SkillId::Fire));
    EXPECT_EQ(player.getSkillLevel(SkillId::Fire), 1);
    EXPECT_EQ(player.getLevelPoint(), 1);
    EXPECT_FALSE(player.increaseSkillLevel(static_cast<SkillId>(999)));
    EXPECT_EQ(player.getLevelPoint(), 1);
    std::ostringstream out;
    player.showSkillLevels(out);
    EXPECT_NE(out.str().find("Fire: 1"), std::string::npos);
    EXPECT_NE(out.str().find("Ice: 0"), std::string::npos);
}

TEST(SkillProgressTest, AwardedPointsRejectInvalidAmounts) {
    Character player("Hero");
    EXPECT_FALSE(player.addSkillPoints(0));
    EXPECT_FALSE(player.addSkillPoints(-1));
    EXPECT_TRUE(player.addSkillPoints(2));
    EXPECT_EQ(player.getLevelPoint(), 4);
}

TEST(ElementalEffectTest, FireAndAirLevelsHaveExpectedPowerAndDuration) {
    for (int level = 1; level <= 3; ++level) {
        auto fire = ElementalEffect::createFire(level);
        EXPECT_EQ(fire.getPower(), level * 5);
        EXPECT_EQ(fire.getTurnLeft(), level == 3 ? 4 : 3);
        auto air = ElementalEffect::createAir(level);
        EXPECT_EQ(air.getPower(), 100 + level * 50);
        EXPECT_EQ(air.getTurnLeft(), level == 3 ? 3 : 2);
    }
    EXPECT_THROW(ElementalEffect::createFire(0), std::out_of_range);
    EXPECT_THROW(ElementalEffect::createAir(4), std::out_of_range);
}

TEST(ElementalEffectTest, AirStacksAndExpiresIndependently) {
    CharacterEffect effects;
    effects.addEffect(ElementalEffect::createAir(1));
    effects.addEffect(ElementalEffect::createAir(3));
    EXPECT_DOUBLE_EQ(effects.getAirMultiplier(), 3.75);
    effects.updateEffects(ElementalType::AIR);
    effects.updateEffects(ElementalType::AIR);
    EXPECT_DOUBLE_EQ(effects.getAirMultiplier(), 2.5);
    effects.updateEffects(ElementalType::AIR);
    EXPECT_TRUE(effects.isEmpty());
}

TEST(FireSkillTest, StackedBurnsTickDuringBattle) {
    std::ostringstream report;
    DungeonMap map(report, std::mt19937(1));
    int start = map.GenerateNewRoom(RoomType::Start, "Start");
    int boss = map.GenerateNewRoom(RoomType::Boss, "Boss");
    ASSERT_TRUE(map.ConnectBothRoom(start, boss));
    ASSERT_TRUE(map.MoveToRoom(boss));
    Character player("Hero");
    auto enemy = map.CurrentRoom()->frontEnemy();
    FireSkill fire("Fire", 1, 0, 0);
    ASSERT_TRUE(fire.useSkill(player, *enemy));
    ASSERT_TRUE(fire.useSkill(player, *enemy));
    std::istringstream input("m\nm\nm\n");
    EXPECT_EQ(map.FightCurrentRoom(player, input), BattleResult::Victory);
    EXPECT_NE(report.str().find("takes 10 Fire damage"), std::string::npos);
}

TEST(ElementSkillsTest, EarthScalesMagicAttackAndCostsMana) {
    for (int level = 1; level <= 3; ++level) {
        Character caster("Hero"), target("Enemy");
        ASSERT_TRUE(caster.addItem(ItemRegistry::inventoryItem(ItemId::GreatStaff)));
        ASSERT_TRUE(caster.equipItem(1));
        EarthSkill earth("Earth", level, 30);
        ASSERT_TRUE(earth.useSkill(caster, target));
        int multiplierTenths = level == 1 ? 15 : level == 2 ? 20 : 25;
        int bonus = level == 1 ? 20 : level == 2 ? 30 : 40;
        int expectedHealth = 100 - caster.getMagicAttack() * multiplierTenths / 10 - bonus;
        if (expectedHealth < 0) expectedHealth = 0;
        EXPECT_EQ(target.getHealth(), expectedHealth);
        EXPECT_EQ(caster.getMana(), 20);
    }
}

TEST(ElementSkillsTest, WaterHealsAndTriggersOnlyOnAnotherWaterCast) {
    Character caster("Hero"), target("Enemy");
    caster.takeDamage(30);
    WaterSkill water("Water", 1, 5);
    ASSERT_TRUE(water.useSkill(caster, target));
    EXPECT_EQ(caster.getHealth(), 75);
    EXPECT_EQ(target.getHealth(), 65);
    ASSERT_TRUE(water.useSkill(caster, target));
    EXPECT_EQ(target.getHealth(), 18);
    EXPECT_EQ(caster.getHealth(), 80);
}

TEST(ElementSkillsTest, LightningDealsDirectDamageAndReducesDefense) {
    for (int level = 1; level <= 3; ++level) {
        Character caster("Hero"), target("Enemy");
        ASSERT_TRUE(target.addItem(ItemRegistry::inventoryItem(ItemId::IronShield)));
        ASSERT_TRUE(target.equipItem(1));
        LightningSkill lightning("Lightning", level, 10, 20);
        ASSERT_TRUE(lightning.useSkill(caster, target));
        EXPECT_EQ(target.getHealth(), 80); // Battle applies the Fire effect on its turn tick.
        EXPECT_EQ(target.getDefense(), level == 1 ? 1 : 0);
    }
}

TEST(ElementSkillsTest, IceDamageAndPhysicalDebuffScaleWithLevel) {
    for (int level = 1; level <= 3; ++level) {
        Character caster("Hero"), target("Enemy");
        IceSkill ice("Ice", level, 30);
        ASSERT_TRUE(ice.useSkill(caster, target));
        EXPECT_EQ(target.getHealth(), 100 - 25 - (5 + level * 15));
        EXPECT_EQ(target.getMinPhysicalAttack(), 40 - (5 + level * 5));
    }
}

TEST(ElementSkillsTest, RejectsInsufficientManaAndDefeatedTarget) {
    Character caster("Hero"), target("Enemy");
    FireSkill costly("Fire", 1, 100, 15);
    EXPECT_FALSE(costly.useSkill(caster, target));
    EXPECT_EQ(caster.getMana(), 50);
    EXPECT_EQ(target.getHealth(), 100);
    target.takeDamage(200);
    EXPECT_EQ(target.getHealth(), 0);
    EXPECT_FALSE(target.isAlive());
    EXPECT_FALSE(caster.magicalAttack(target));
    FireSkill fire("Fire", 1, 10, 15);
    EXPECT_FALSE(fire.useSkill(caster, target));
    EXPECT_EQ(caster.getMana(), 50);
}

TEST(ElementSkillsTest, AirBuffAttacksAndSpendsMana) {
    Character caster("Hero"), target("Enemy");
    AirSkill air("Air", 2, 10);
    ASSERT_TRUE(air.useSkill(caster, target));
    EXPECT_LT(target.getHealth(), 100);
    EXPECT_EQ(caster.getMana(), 40);
    EXPECT_FALSE(AirSkill("Air", 1, 100).useSkill(caster, target));
    EXPECT_EQ(caster.getMana(), 40);
}

TEST(ElementSkillsTest, InvalidLevelsAndDamageAreRejected) {
    EXPECT_THROW(FireSkill("Fire", 0, 10, 15), std::invalid_argument);
    EXPECT_THROW(AirSkill("Air", 4, 10), std::invalid_argument);
    EXPECT_THROW(IceSkill("Ice", 4, 10), std::invalid_argument);
    EXPECT_THROW(LightningSkill("Lightning", 1, 10, -1), std::invalid_argument);
}
