/** @file Character */

#include "Character.h"
#include "DungeonMap.h"


#include <algorithm>
#include <iostream>
#include <limits>
#include <utility>

Character::Character(std::string name)
    : Character(StartingStats{std::move(name), 100, 50, 40, 80, 25}) {}

// Monsters supply their own starting stats and use the same combat methods.
Character::Character(StartingStats stats)
    : Name(std::move(stats.name)),
      Level(1),
      experiencePoints(0),
      levelPoint(2),
      minPhysicalAttack(stats.minPhysicalAttack),
      maxPhysicalAttack(stats.maxPhysicalAttack),
      criticalScalePoint(2),
      magicAttack(stats.magicAttack),
      Health(stats.health),
      maxHealth(stats.health),
      Mana(stats.mana),
      maxMana(stats.mana),
      Defense(0) {}


// Behavior
bool Character::move(DungeonMap& dungeon, int roomId) {
    return dungeon.MoveToRoom(roomId);
}

bool Character::physicalAttack(Character& target) {
    if (target.getHealth() <= 0) { return false;}

    const int* result = dice.rollDice();
    int damageDice = result[0];
    int attackRange = (maxPhysicalAttack - minPhysicalAttack) * (damageDice - 1) / 5;  
    int attackOutput = minPhysicalAttack + attackRange;
    
    attackOutput = std::max(0, attackOutput - activeEffects.getTotalPower(ElementalType::ICE));

    if (result[2] == 1) {
        attackOutput = static_cast<int>(attackOutput * criticalScalePoint *
                                        activeEffects.getAirMultiplier());
    }
    attackOutput += activeEffects.getTotalPower(ElementalType::EARTH);
    while (activeEffects.consumeEffect(ElementalType::EARTH)) {}
    
    target.takeDamage(std::max(0, attackOutput + equipment.getPhysicalAttackBonus() - target.getDefense()));
    return true;
}

bool Character::magicalAttack(Character& target) {
    if (target.getHealth() <= 0) { return false;}
    
    target.takeDamage(magicAttack + equipment.getMagicAttackBonus());
    return true;
}

int Character::getSkillLevel(SkillId skill) const {
    return skills.getLevel(skill);
}

bool Character::increaseSkillLevel(SkillId skill) {
    int currentSkillLevel = skills.getLevel(skill);
    if (levelPoint <= 0 ||
        (currentSkillLevel == 1 && Level < 4) ||
        (currentSkillLevel == 2 && Level < 7) ||
        !skills.upgrade(skill)) {
        return false;
    }
    --levelPoint;
    return true;
}

bool Character::addSkillPoints(int points) {
    if (points <= 0 || points > std::numeric_limits<int>::max() - levelPoint) {
        return false;
    }
    levelPoint += points;
    return true;
}

int Character::getExperiencePoints() const {
    return experiencePoints;
}

int Character::getExperienceForNextLevel() const {
    if (Level <= 1) {
        return 100;
    }
    if (Level <= 4) {
        return 100 + (Level - 1) * 5;
    }
    if (Level <= 9) {
        return 115 + (Level - 4) * 10;
    }
    if (Level <= 11) {
        return 165 + (Level - 9) * 15;
    }
    return 210 + (Level - 12) * 15;
}

int Character::gainExperience(int points) {
    if (isMaxLevel() || points <= 0 || points > std::numeric_limits<int>::max() - experiencePoints) {
        return 0;
    }

    experiencePoints += points;
    int levelsGained = 0;
    while (!isMaxLevel() && experiencePoints >= getExperienceForNextLevel()) {
        experiencePoints -= getExperienceForNextLevel();
        ++Level;

        // Each level gives a small stat increase and restores the added HP.
        maxHealth += 5;
        Health += 5;
        minPhysicalAttack += 5;
        maxPhysicalAttack += 5;
        magicAttack += 2;
        ++levelPoint;
        ++levelsGained;
    }
    return levelsGained;
}

bool Character::isMaxLevel() const {
    return skills.areAllMaxed();
}

bool Character::useSkill(SkillId skill, Character& target) {
    return skills.use(skill, *this, target);
}

void Character::showSkillLevels() const {
    showSkillLevels(std::cout);
}

void Character::showSkillLevels(std::ostream& out) const {
    out << "Current skill levels:\n";
    skills.showLevels(out);
}

bool Character::spendMana(int amount) {
    if (amount < 0 || Mana < amount) {
        return false;
    }
    Mana -= amount;
    return true;
}

void Character::addEffect(const ElementalEffect& effect) {
    activeEffects.addEffect(effect);
}

bool Character::upgradeEffect(const ElementalEffect& effect) {
    return activeEffects.upgradeEffect(effect);
}

void Character::updateEffects(ElementalType type) {
    if (type == ElementalType::FIRE) {
        takeDamage(activeEffects.getTotalPower(type));
    }
    activeEffects.updateEffects(type);
}

bool Character::consumeEffect(ElementalType type) {
    return activeEffects.consumeEffect(type);
}

void Character::takeDamage(int damageTaken) {
    Health = std::max(0, Health - std::max(0, damageTaken));
}


bool Character::isAlive () {
    return Health > 0;
}

// Inventory

bool Character::addItem(BaseItem* item) {
    // Check if item legit
    if (item == nullptr) {return false;}
    // Check item type if consumable to route to consumable tab
    if (item -> getItemType() == ItemType:: Consumable) {
        return consumableInventory.addItem(item);
    }
    return gearInventory.addItem(item);
}

bool Character::removeGearItem(int inventoryPosition) {
    return gearInventory.removeItem(inventoryPosition);
}
bool Character::removeConsumableItem(int inventoryPosition) {
    return consumableInventory.removeItem(inventoryPosition);
}

bool Character::useConsumableItem(int inventoryPosition) {
    if (Health <= 0 || inventoryPosition < 1 ||
        inventoryPosition > getConsumableItemCount()) {
        return false;
    }
    BaseItem* item = getConsumableItem(inventoryPosition);
    if (!item || item->getItemType() != ItemType::Consumable ||
        !item->isUsable()) {
        return false;
    }
    const bool canHeal = item->getHeal() > 0 && Health < maxHealth;
    const bool canRestoreMana = item->getManaRestore() > 0 && Mana < maxMana;
    if (!canHeal && !canRestoreMana) return false;
    item->useItem(*this);
    return removeConsumableItem(inventoryPosition);
}

BaseItem* Character::getGearItem(int inventoryPosition) const {
    return gearInventory.getItem(inventoryPosition);
}
BaseItem* Character::getConsumableItem(int inventoryPosition) const {
    return consumableInventory.getItem(inventoryPosition);
}

int Character::getGearItemCount() const {
    return gearInventory.getItemCount();
}
int Character::getConsumableItemCount() const {
    return consumableInventory.getItemCount();
}

void Character::restoreHealth(int restoreValue) {Health += restoreValue;}
void Character::restoreMana(int restoreValue) {Mana += restoreValue;}


const std::string& Character::getName() const {
    return Name;
}

int Character::getLevel() const {
    return Level;
}

int Character::getLevelPoint() const {
    return levelPoint;
}

int Character::getHealth() const {
    return Health;
}

int Character::getMaxHealth() const {
    return maxHealth;
}

int Character::getMinPhysicalAttack() const {
    return std::max(0, minPhysicalAttack - activeEffects.getTotalPower(ElementalType::ICE))
           + equipment.getPhysicalAttackBonus();
}

int Character::getMaxPhysicalAttack() const {
    return std::max(0, maxPhysicalAttack - activeEffects.getTotalPower(ElementalType::ICE))
           + equipment.getPhysicalAttackBonus();
}

int Character::getMagicAttack() const {
    return magicAttack + equipment.getMagicAttackBonus();
}

int Character::getMana() const {
    return Mana;
}

int Character::getMaxMana() const {
    return maxMana;
}

int Character::getDefense() const {
    return std::max(0, Defense + equipment.getPhysicalDefenseBonus() -
                       activeEffects.getTotalPower(ElementalType::LIGHTNING));
}


bool Character::equipItem(int inventoryPosition) {
    if (inventoryPosition < 1 || inventoryPosition > gearInventory.getItemCount()) {
        return false;
    }

    BaseItem* newItem = gearInventory.getItem(inventoryPosition);
    if (!newItem -> isEquipable()) {
        return false;
    }

    // Find appropriate equipment Slot for Item
    EquipmentSlot targetSlot;
    switch (newItem -> getItemType()) {
        case ItemType::Weapon: targetSlot = Weapon_Slot; break;
        case ItemType::Armor: targetSlot = Armor_Slot; break;
        case ItemType::Boots: targetSlot = Boots_Slot; break;
        case ItemType::Charm: targetSlot = Charm_Slot; break;
        case ItemType::Consumable: return false;
        default: return false;
    }

    // Slot is empty
    if (equipment.isSlotEmpty(targetSlot)) {
        if (!equipment.equipItem(newItem, targetSlot)) {
            return false;
        }
        return gearInventory.removeItem(inventoryPosition);
    }

    // Slot already equiped with an item
    BaseItem* equipedItem = equipment.unequipItem(targetSlot);
    if(!equipment.equipItem(newItem, targetSlot)) {
        equipment.equipItem(equipedItem, targetSlot);
        return false;
    }
    return gearInventory.replaceItem(inventoryPosition, equipedItem);
}

bool Character::unequipItem(EquipmentSlot targetSlot) {
    // inventory full
    if (gearInventory.isFull()) {return false;}
        
    BaseItem* equipedItem = equipment.unequipItem(targetSlot);
    if (equipedItem == nullptr) {return false;}
    return gearInventory.addItem(equipedItem);

}

