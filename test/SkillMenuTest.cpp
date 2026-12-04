#include <gtest/gtest.h>

#include <iostream>
#include <sstream>
#include <string>

#include "Classes/Game/Menus/SkillMenu.h"

TEST(SkillMenuTest, HelpListsEverySkillItsLevelAndCastingCost) {
    Character hero("Hero");
    SkillMenu menu(hero);
    ASSERT_TRUE(hero.increaseSkillLevel(SkillId::Ice));

    std::ostringstream display;
    auto* saved = std::cout.rdbuf(display.rdbuf());
    const bool handled = menu.processCommand("h");
    std::cout.rdbuf(saved);

    EXPECT_TRUE(handled);
    const auto text = display.str();
    EXPECT_NE(text.find("Skill points: 1"), std::string::npos);
    EXPECT_NE(text.find("1 skill point"), std::string::npos);
    for (const auto& spell : spellCatalog) {
        const auto expected = std::string(spell.name) + ": level " +
            std::to_string(hero.getSkillLevel(spell.id)) + "/3, " +
            std::to_string(spell.manaCost) + " MP";
        EXPECT_NE(text.find(expected), std::string::npos);
    }
}

TEST(SkillMenuTest, NameLearnsASkillAndRejectedUpgradesPreservePoints) {
    Character hero("Hero");
    SkillMenu menu(hero);
    EXPECT_FALSE(menu.processCommand("Fir"));
    EXPECT_FALSE(menu.processCommand("Fireball"));
    EXPECT_EQ(hero.getLevelPoint(), 2);

    ASSERT_TRUE(menu.processCommand("fIrE"));
    EXPECT_EQ(hero.getSkillLevel(SkillId::Fire), 1);
    EXPECT_EQ(hero.getLevelPoint(), 1);
    EXPECT_TRUE(menu.processCommand("Fire"));  // Hero level 1 cannot raise Fire to level 2.
    EXPECT_EQ(hero.getSkillLevel(SkillId::Fire), 1);
    EXPECT_EQ(hero.getLevelPoint(), 1);
    ASSERT_TRUE(menu.processCommand("water"));
    EXPECT_EQ(hero.getSkillLevel(SkillId::Water), 1);
    EXPECT_TRUE(menu.processCommand("Ice"));   // The last point was spent on Water.
    EXPECT_EQ(hero.getSkillLevel(SkillId::Ice), 0);
    EXPECT_EQ(hero.getLevelPoint(), 0);
    EXPECT_EQ(hero.getMana(), hero.getMaxMana());
}

TEST(SkillMenuTest, AllSixLearnedSkillsCostTheAmountShownWhenCast) {
    for (const auto& spell : spellCatalog) {
        SCOPED_TRACE(spell.name);
        Character hero("Hero"), target("Enemy");
        SkillMenu menu(hero);
        EXPECT_EQ(findSpell(spell.name), &spellInfo(spell.id));
        EXPECT_FALSE(hero.useSkill(spell.id, target));
        ASSERT_TRUE(menu.processCommand(spell.name));
        ASSERT_EQ(hero.getSkillLevel(spell.id), 1);
        const int before = hero.getMana();
        ASSERT_TRUE(hero.useSkill(spell.id, target));
        EXPECT_EQ(hero.getMana(), before - spell.manaCost);
    }
}
