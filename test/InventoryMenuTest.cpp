/** 
 * @file InventoryMenuTest.cpp
 */

#include <gtest/gtest.h>

#include <string>

#include "../src/Data Structure/LinkedStack.h"
#include "Classes/Character/Character.h"
#include "Classes/Game/InventoryMenu.h"
#include "Classes/Game/Menu.h"
#include "Classes/Items and Skills/ItemId.h"

namespace {

struct InventoryScreen {

    Character hero{"Bob"};  //player char
    InventoryMenu inventory{hero};  //InventoryMenu
    LinkedStack<Menu> path;  //Stack

    //constructor
    InventoryScreen() {
        path.push(Menu::Main);
        inventory.open(Menu::Inventory, path);
    }

    //helper
    bool give(int itemId) {
        return hero.addItem(ItemRegistry::inventoryItem(itemId));
    }
};
} 

TEST(InventoryMenuTest, KeysOpenMenusAndBackCloses) {
    InventoryScreen screen;
    EXPECT_EQ(screen.path.peek(), Menu::Inventory);  // open() pushed it

    EXPECT_TRUE(screen.inventory.processCommand("g", screen.path));
    EXPECT_EQ(screen.path.peek(), Menu::Gear);
    EXPECT_TRUE(screen.inventory.processCommand("h", screen.path));  // help stays put
    EXPECT_EQ(screen.path.peek(), Menu::Gear);
    EXPECT_TRUE(screen.inventory.processCommand("u", screen.path));
    EXPECT_EQ(screen.path.peek(), Menu::Unequip);
    EXPECT_EQ(screen.path.getCurrentSize(), 4);

    EXPECT_TRUE(screen.inventory.processCommand("b", screen.path));
    EXPECT_TRUE(screen.inventory.processCommand("b", screen.path));
    EXPECT_TRUE(screen.inventory.processCommand("p", screen.path));
    EXPECT_EQ(screen.path.peek(), Menu::Potions);

    EXPECT_TRUE(screen.inventory.processCommand("b", screen.path));
    EXPECT_TRUE(screen.inventory.processCommand("b", screen.path));
    EXPECT_EQ(screen.path.peek(), Menu::Main);
    EXPECT_FALSE(screen.inventory.processCommand("b", screen.path));  // Main is Game's job
    EXPECT_EQ(screen.path.getCurrentSize(), 1);
}

TEST(InventoryMenuTest, UnknownCommandsReturnFalse) {
    InventoryScreen screen;
    EXPECT_FALSE(screen.inventory.processCommand("z", screen.path));
    EXPECT_FALSE(screen.inventory.processCommand("e", screen.path));  // e is a Gear command

    screen.inventory.processCommand("g", screen.path);
    screen.inventory.processCommand("u", screen.path);
    EXPECT_FALSE(screen.inventory.processCommand("helmet", screen.path));
    EXPECT_EQ(screen.path.peek(), Menu::Unequip);
}

TEST(InventoryMenuTest, EquipChecksTheSlotAndSwaps) {
    InventoryScreen screen;
    ASSERT_TRUE(screen.give(ItemId::IronSword));
    ASSERT_TRUE(screen.give(ItemId::BattleAxe));
    const int attack = screen.hero.getMinPhysicalAttack();

    EXPECT_FALSE(screen.inventory.equipFromBag(0));
    EXPECT_FALSE(screen.inventory.equipFromBag(3));  // empty slot
    EXPECT_TRUE(screen.inventory.equipFromBag(1));   // sword
    EXPECT_EQ(screen.hero.getMinPhysicalAttack(), attack + 5);
    EXPECT_EQ(screen.hero.getGearItemCount(), 1);

    EXPECT_TRUE(screen.inventory.equipFromBag(1));   // axe; the sword goes back in the bag
    EXPECT_EQ(screen.hero.getGearItemCount(), 1);
    EXPECT_EQ(screen.hero.getGearItem(1)->getItemName(), "Iron Sword");
}

TEST(InventoryMenuTest, UnequipDirectlyAndFromTheMenu) {
    InventoryScreen screen;
    ASSERT_TRUE(screen.give(ItemId::IronShield));

    EXPECT_FALSE(screen.inventory.unequipSlot(Armor_Slot, "armor"));  // nothing equipped yet
    ASSERT_TRUE(screen.inventory.equipFromBag(1));
    EXPECT_TRUE(screen.inventory.unequipSlot(Armor_Slot, "armor"));
    EXPECT_EQ(screen.hero.getGearItemCount(), 1);

    ASSERT_TRUE(screen.inventory.equipFromBag(1));
    screen.inventory.processCommand("g", screen.path);
    screen.inventory.processCommand("u", screen.path);
    EXPECT_TRUE(screen.inventory.processCommand("armor", screen.path));
    EXPECT_EQ(screen.hero.getGearItemCount(), 1);  // the shield is back in the bag
}

TEST(InventoryMenuTest, DrinkReturnsWhetherItWorked) {
    InventoryScreen screen;
    ASSERT_TRUE(screen.give(ItemId::HealthPotion));

    EXPECT_FALSE(screen.inventory.drinkPotion(1));  // full HP: potion kept
    EXPECT_EQ(screen.hero.getConsumableItemCount(), 1);

    screen.hero.takeDamage(20);
    EXPECT_FALSE(screen.inventory.drinkPotion(2));  // no potion there
    EXPECT_TRUE(screen.inventory.drinkPotion(1));
    EXPECT_EQ(screen.hero.getHealth(), screen.hero.getMaxHealth() - 15);
    EXPECT_EQ(screen.hero.getConsumableItemCount(), 0);
}

TEST(InventoryMenuTest, DropReturnsWhetherItWorked) {
    InventoryScreen screen;
    ASSERT_TRUE(screen.give(ItemId::IronSword));

    EXPECT_FALSE(screen.inventory.dropGear(0));
    EXPECT_FALSE(screen.inventory.dropGear(2));
    EXPECT_TRUE(screen.inventory.dropGear(1));
    EXPECT_EQ(screen.hero.getGearItemCount(), 0);
}
