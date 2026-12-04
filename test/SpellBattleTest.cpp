#include <gtest/gtest.h>

#include <random>
#include <sstream>
#include <string>

#include "Classes/Character/Monster.h"
#include "Classes/Items and Skills/ItemId.h"
#include "Classes/Navigation/DungeonMap.h"

namespace {
class TestMage : public Character {
public:
    TestMage(int physical = 0, int magic = 4, int mana = 50)
        : Character(StartingStats{"Mage", 200, mana, physical, physical, magic}) {}
};

struct Encounter {
    std::ostringstream log;
    DungeonMap map;

    explicit Encounter(RoomType type = RoomType::Boss, int seed = 1)
        : map(log, std::mt19937(seed)) {
        map.GenerateNewRoom(type, "Den");
    }

    BattleResult play(Character& player, const std::string& commands) {
        std::istringstream input(commands);
        return map.FightCurrentRoom(player, input);
    }

    std::shared_ptr<Monster> enemy() const { return map.CurrentRoom()->frontEnemy(); }
};

// Search for the desired first monster so seeds work across standard libraries.
int seedFor(const std::string& name) {
    for (int seed = 0; seed < 256; ++seed) {
        Encounter encounter(RoomType::Normal, seed);
        if (encounter.enemy()->getName() == name) return seed;
    }
    return -1;
}
}  // namespace

TEST(SpellBattleTest, SixLearnedSpellsReportTheirHitsAndSpendExactlyOneTurn) {
    struct SpellCase {
        SkillId id;
        const char* command;
        const char* name;
        int cost;
        int hit;
    };
    const SpellCase spells[] = {
        {SkillId::Fire, "FiRe", "Fire", 10, 15},
        {SkillId::Air, "aIR", "Air", 10, 5},
        {SkillId::Earth, "EaRth", "Earth", 30, 25},
        {SkillId::Water, "WaTeR", "Water", 5, 14},
        {SkillId::Lightning, "liGhTNinG", "Lightning", 15, 24},
        {SkillId::Ice, "IcE", "Ice", 30, 24}
    };
    for (const auto& spell : spells) {
        SCOPED_TRACE(spell.name);
        Encounter encounter;
        TestMage player;
        // Zero base physical damage keeps Air deterministic. The sword adds 5 after a crit.
        ASSERT_TRUE(player.addItem(ItemRegistry::inventoryItem(ItemId::IronSword)));
        ASSERT_TRUE(player.equipItem(1));
        ASSERT_TRUE(player.increaseSkillLevel(spell.id));
        EXPECT_EQ(encounter.play(player, std::string("s\n") + spell.command + "\n"),
                  BattleResult::InputClosed);
        EXPECT_EQ(player.getMana(), 50 - spell.cost);
        const int burn = spell.id == SkillId::Fire ? 5 : 0;
        EXPECT_EQ(encounter.enemy()->getHealth(), 100 - spell.hit - burn);
        EXPECT_EQ(player.getHealth(), 200 - (spell.id == SkillId::Ice ? 2 : 12));
        const std::string hit = std::string("Mage casts ") + spell.name + " on Dragon for " +
                                std::to_string(spell.hit) + " damage (MP 50 -> " +
                                std::to_string(50 - spell.cost) + ").";
        EXPECT_NE(encounter.log.str().find(hit), std::string::npos);
    }
}

TEST(SpellBattleTest, FailedAndCancelledCastsAreFreeAndAllowAnImmediateRetry) {
    Encounter encounter;
    TestMage player(0, 4, 10);
    ASSERT_TRUE(player.increaseSkillLevel(SkillId::Earth));
    ASSERT_TRUE(player.increaseSkillLevel(SkillId::Fire));
    for (const char* commands : {"s\nunknown\n", "s\nfire extra\n", "s\nwater\n",
                                 "s\nearth\n", "s\nb\n", "s\n0\n", "s\n"}) {
        SCOPED_TRACE(commands);
        EXPECT_EQ(encounter.play(player, commands), BattleResult::InputClosed);
        EXPECT_EQ(player.getHealth(), 200);
        EXPECT_EQ(player.getMana(), 10);
        EXPECT_EQ(encounter.enemy()->getHealth(), 100);
    }
    EXPECT_NE(encounter.log.str().find("Unknown spell"), std::string::npos);
    EXPECT_NE(encounter.log.str().find("Water is locked"), std::string::npos);
    EXPECT_NE(encounter.log.str().find("Not enough MP for Earth"), std::string::npos);
    ASSERT_EQ(encounter.play(player, "s\nearth\ns\nfire\n"), BattleResult::InputClosed);
    EXPECT_EQ(player.getHealth(), 188);
    EXPECT_EQ(player.getMana(), 0);
    ASSERT_EQ(encounter.enemy()->getHealth(), 80);
    EXPECT_EQ(encounter.play(player, "s\nfire\ns\n0\ns\n"), BattleResult::InputClosed);
    EXPECT_EQ(player.getHealth(), 188);
    EXPECT_EQ(encounter.enemy()->getHealth(), 80);  // Menu input leaves the active burn alone.
    EXPECT_EQ(encounter.play(player, "m\n"), BattleResult::InputClosed);
    EXPECT_EQ(encounter.enemy()->getHealth(), 71);  // Basic magic and the next burn tick.
}

TEST(SpellBattleTest, AnEnemyWaterMarkTriggersOnTheNextCastOrExpiresAfterAnAction) {
    for (bool interveningAction : {false, true}) {
        SCOPED_TRACE(interveningAction);
        Encounter encounter;
        TestMage player;
        ASSERT_TRUE(player.increaseSkillLevel(SkillId::Water));
        ASSERT_EQ(encounter.play(player, "s\nwater\n"), BattleResult::InputClosed);
        ASSERT_EQ(encounter.enemy()->getHealth(), 86);
        if (interveningAction) {
            ASSERT_EQ(encounter.play(player, "m\n"), BattleResult::InputClosed);
        }
        ASSERT_EQ(encounter.play(player, "s\nb\n"), BattleResult::InputClosed);
        const int before = encounter.enemy()->getHealth();
        ASSERT_EQ(encounter.play(player, "s\nwater\n"), BattleResult::InputClosed);
        EXPECT_EQ(before - encounter.enemy()->getHealth(), interveningAction ? 14 : 16);
        EXPECT_EQ(player.getMana(), 40);
    }
}

TEST(SpellBattleTest, EnemyIceReducesOneClawAndThenExpires) {
    Encounter encounter;
    TestMage player;
    ASSERT_TRUE(player.increaseSkillLevel(SkillId::Ice));
    ASSERT_EQ(encounter.play(player, "s\nice\n"), BattleResult::InputClosed);
    EXPECT_EQ(player.getHealth(), 198);
    ASSERT_EQ(encounter.play(player, "m\n"), BattleResult::InputClosed);
    EXPECT_EQ(player.getHealth(), 186);
}

TEST(SpellBattleTest, WispIceWeakensTheNextPlayerAttackAndFreeInputsPreserveIt) {
    const int seed = seedFor("Wisp");
    ASSERT_GE(seed, 0);
    Encounter encounter(RoomType::Normal, seed);
    TestMage player(10, 0);
    const auto wisp = encounter.enemy();
    wisp->takeDamage(wisp->getMaxHealth() - wisp->getMaxHealth() / 3);
    ASSERT_EQ(encounter.play(player, "m\n"), BattleResult::InputClosed);
    ASSERT_EQ(wisp->getMana(), 0);
    ASSERT_EQ(player.getMinPhysicalAttack(), 0);
    ASSERT_EQ(encounter.play(player, "s\n0\ns\n"), BattleResult::InputClosed);
    EXPECT_EQ(player.getMinPhysicalAttack(), 0);
    const int before = wisp->getHealth();
    ASSERT_EQ(encounter.play(player, "p\n"), BattleResult::InputClosed);
    EXPECT_EQ(wisp->getHealth(), before);
    EXPECT_EQ(player.getMinPhysicalAttack(), 10);  // This low-HP wisp cannot reapply Ice.
}

TEST(SpellBattleTest, ShamanWaterMarksAgeOnlyOnSubsequentCommittedPlayerActions) {
    const int seed = seedFor("Cave Shaman");
    ASSERT_GE(seed, 0);
    for (int actions : {0, 1, 2}) {
        SCOPED_TRACE(actions);
        Encounter encounter(RoomType::Normal, seed);
        TestMage player(0, 0);
        const auto shaman = encounter.enemy();
        // Interrupt its opening chant to make the next counter its ordinary spell slot.
        ASSERT_EQ(encounter.play(player, "p\n"), BattleResult::InputClosed);
        shaman->takeDamage(shaman->getMaxHealth() - shaman->getMaxHealth() / 3);
        ASSERT_EQ(encounter.play(player, "m\n"), BattleResult::InputClosed);
        ASSERT_EQ(shaman->getMana(), 0);
        ASSERT_EQ(encounter.play(player, "s\nb\ns\n"), BattleResult::InputClosed);
        for (int i = 0; i < actions; ++i) {
            ASSERT_EQ(encounter.play(player, "m\n"), BattleResult::InputClosed);
        }

        // Water's extra damage exposes whether the monster's mark is still present.
        Character observer("Observer");
        ASSERT_TRUE(observer.increaseSkillLevel(SkillId::Water));
        const int before = player.getHealth();
        ASSERT_TRUE(observer.useSkill(SkillId::Water, player));
        EXPECT_EQ(before - player.getHealth(), actions < 2 ? 47 : 35);
    }
}

TEST(SpellBattleTest, ASpellThatDealsPhysicalDamageAlsoWeakensTheChargedBreath) {
    Encounter encounter;
    TestMage player;
    ASSERT_TRUE(player.increaseSkillLevel(SkillId::Air));
    ASSERT_TRUE(player.addItem(ItemRegistry::inventoryItem(ItemId::IronSword)));
    ASSERT_TRUE(player.equipItem(1));
    encounter.enemy()->takeDamage(50);
    ASSERT_EQ(encounter.play(player, "m\n"), BattleResult::InputClosed);
    ASSERT_EQ(player.getHealth(), 200);  // Dragon charges instead of countering.
    ASSERT_EQ(encounter.play(player, "s\n0\ns\n"), BattleResult::InputClosed);
    ASSERT_EQ(player.getHealth(), 200);
    ASSERT_EQ(encounter.play(player, "s\nair\n"), BattleResult::InputClosed);
    EXPECT_EQ(player.getHealth(), 188);
    EXPECT_NE(encounter.log.str().find("weakened fire breath"), std::string::npos);
    ASSERT_EQ(encounter.play(player, "m\n"), BattleResult::InputClosed);
    EXPECT_EQ(player.getHealth(), 171);  // One burn tick plus a normal claw.
}

TEST(SpellBattleTest, LethalSpellFinishesBeforeTheDragonCountersOrReadsTheNextAction) {
    Encounter encounter;
    TestMage player;
    ASSERT_TRUE(player.increaseSkillLevel(SkillId::Fire));
    encounter.enemy()->takeDamage(85);
    std::istringstream commands("s\nfire\nm\n");
    ASSERT_EQ(encounter.map.FightCurrentRoom(player, commands), BattleResult::Victory);
    EXPECT_EQ(commands.peek(), 'm');
    EXPECT_EQ(player.getHealth(), 200);
    EXPECT_EQ(player.getMana(), 40);
    EXPECT_TRUE(encounter.map.CurrentRoom()->isCleared());
}
