#include <gtest/gtest.h>
 
#include <memory>
 
#include "Classes/Items and Skills/BaseItem.h"
#include "Classes/Items and Skills/ItemTypes/Armor.h"
#include "Classes/Items and Skills/ItemTypes/Boots.h"
#include "Classes/Items and Skills/ItemTypes/Charm.h"
#include "Classes/Items and Skills/ItemTypes/Consumable.h"
#include "Classes/Items and Skills/ItemTypes/Weapon.h"
 
namespace {

class PlainItem : public BaseItem {
    public:
        using BaseItem::BaseItem;
        ItemType getItemType() const override { return ItemType::Weapon; }
};

}
 
//BaseItem Tests
 
TEST(BaseItemTest, ConstructorStoresEveryValue) {
    PlainItem item(7, "Test Item", 1, 2, 3, 4, 5);
 
    EXPECT_EQ(item.getItemId(), 7);
    EXPECT_EQ(item.getItemName(), "Test Item");
    EXPECT_EQ(item.getPhysicalAttack(), 1);
    EXPECT_EQ(item.getMagicAttack(), 2);
    EXPECT_EQ(item.getPhysicalDefense(), 3);
    EXPECT_EQ(item.getMagicDefense(), 4);
    EXPECT_EQ(item.getHeal(), 5);
}
 
TEST(BaseItemTest, OmittedStatsDefaultToZero) {
    PlainItem item(0, "Pebble");
 
    EXPECT_EQ(item.getPhysicalAttack(), 0);
    EXPECT_EQ(item.getMagicAttack(), 0);
    EXPECT_EQ(item.getPhysicalDefense(), 0);
    EXPECT_EQ(item.getMagicDefense(), 0);
    EXPECT_EQ(item.getHeal(), 0);
}
 
TEST(BaseItemTest, DefaultItemIsNeitherEquipableNorUsable) {
    PlainItem item(0, "Pebble");
 
    EXPECT_FALSE(item.isEquipable());
    EXPECT_FALSE(item.isUsable());
}
 
TEST(BaseItemTest, DescriptionWithNoStatsIsJustTheName) {
    PlainItem item(0, "Pebble");
 
    EXPECT_EQ(item.itemDescription(), "Pebble.");
}
 
TEST(BaseItemTest, DescriptionListsEveryNonZeroStatInOrder) {
    PlainItem item(0, "Test Item", 1, 2, 3, 4, 5);
 
    EXPECT_EQ(item.itemDescription(),
              "Test Item. physical attack is 1. magic attack is 2. physical defense is 3."
              " magic defense is 4. heal is 5.");
}
 
TEST(BaseItemTest, DescriptionSkipsZeroStats) {
    PlainItem item(0, "Test Item", 4, 0, 0, 0, 0);
 
    EXPECT_EQ(item.itemDescription(), "Test Item. physical attack is 4.");
}
 
TEST(BaseItemTest, DescriptionIncludesNegativeStats) {
    PlainItem item(0, "Test Item", 0, 0, -2, 0, 0);
 
    EXPECT_EQ(item.itemDescription(), "Test Item. physical defense is -2.");
}
 
//overridden methods
 
TEST(WeaponTest, OverridesTypeAndEquipable) {
    std::unique_ptr<BaseItem> item = std::make_unique<Weapon>(0, "Iron Sword", 5);
 
    EXPECT_EQ(item->getItemType(), ItemType::Weapon);
    EXPECT_TRUE(item->isEquipable());
}
 
TEST(ArmorTest, OverridesTypeAndEquipable) {
    std::unique_ptr<BaseItem> item = std::make_unique<Armor>(0, "Iron Shield", 0, 0, 5, 2);
 
    EXPECT_EQ(item->getItemType(), ItemType::Armor);
    EXPECT_TRUE(item->isEquipable());
}
 
TEST(BootsTest, OverridesTypeAndEquipable) {
    std::unique_ptr<BaseItem> item = std::make_unique<Boots>(0, "Plate Boots", 0, 0, 5);
 
    EXPECT_EQ(item->getItemType(), ItemType::Boots);
    EXPECT_TRUE(item->isEquipable());
}
 
TEST(CharmTest, OverridesTypeAndEquipable) {
    std::unique_ptr<BaseItem> item = std::make_unique<Charm>(0, "Ward Charm", 0, 0, 3, 3);
 
    EXPECT_EQ(item->getItemType(), ItemType::Charm);
    EXPECT_TRUE(item->isEquipable());
}
 
TEST(ConsumableTest, OverridesTypeAndUsable) {
    std::unique_ptr<BaseItem> item =
        std::make_unique<Consumable>(0, "Health Potion", 0, 0, 0, 0, 5);
 
    EXPECT_EQ(item->getItemType(), ItemType::Consumable);
    EXPECT_TRUE(item->isUsable());
}