
#ifndef MAIN_CHARACTER_H
#define MAIN_CHARACTER_H

#include <string>
#include <iosfwd>
#include <vector>

#include "Character Default Item/Dice.h"
#include "../Items and Skills/Skill/Skill.h"
#include "Character Default Item/CharacterEffect.h"
#include "Character Default Item/Equipment.h"
#include "Character Default Item/Inventory.h"
#include "BaseItem.h"

class DungeonMap;
class BaseSkill;
class Room;
enum class BattleResult;

class Character {
    public:
        // Constructor
        Character(std::string name);


        // Character Actions and status in Room
        bool move(DungeonMap& dungeon, int RoomId);
        bool physicalAttack(Character& target);
        bool magicalAttack(Character& target);
        void takeDamage(int damageTaken);
        void defend(); 
        bool isAlive();
        // std::vector<int> showStats(); TODO after
        bool useSkill(SkillId skill, Character& target);
        int getSkillLevel(SkillId skill) const;
        bool increaseSkillLevel(SkillId skill);
        void showSkillLevels() const;
        void showSkillLevels(std::ostream& out) const;
        bool addSkillPoints(int points);
        int getExperiencePoints() const;
        int getExperienceForNextLevel() const;
        int gainExperience(int points);
        bool isMaxLevel() const;
        
        // Inventory actions and affects:
        bool addItem(BaseItem* item);
        bool equipItem(int inventoryPosition);
        bool unequipItem(EquipmentSlot targetSlot);
        bool removeGearItem(int inventoryPosition);
        bool removeConsumableItem(int inventoryPosition);
        BaseItem* getGearItem(int inventoryPosition) const;
        BaseItem* getConsumableItem(int inventoryPosition) const;
        int getGearItemCount() const;
        int getConsumableItemCount() const;
        // Battle spends the player's turn only when a potion is consumed.
        bool useConsumableItem(int inventoryPosition);
        void restoreHealth(int restoreValue); 
        void restoreMana(int restoreValue); 

        
        // Accessors, value returned with bonus added
        const std::string& getName() const;
        int getLevel() const;
        int getLevelPoint() const;
        int getHealth() const; 
        int getMaxHealth() const;
        int getMinPhysicalAttack() const ;
        int getMaxPhysicalAttack() const;
        int getMagicAttack() const;
        int getMana() const;
        int getMaxMana() const;
        int getDefense() const;

    protected:
        struct StartingStats {
            std::string name;
            int health;
            int mana;
            int minPhysicalAttack;
            int maxPhysicalAttack;
            int magicAttack;
        };
        explicit Character(StartingStats stats);
    
    private:
        friend class BaseSkill;
        friend BattleResult RunBattle(Character& player, Room& room,
                                      std::istream& input, std::ostream& out);

        void addEffect(const ElementalEffect& effect);
        bool upgradeEffect(const ElementalEffect& effect);
        void updateEffects(ElementalType type);
        bool consumeEffect(ElementalType type);
        bool spendMana(int amount);

    /** Field*/
        std::string Name;
        int Level;
        int experiencePoints;
        int levelPoint;

        // Character Stats 
        int minPhysicalAttack;
        int maxPhysicalAttack;
        int criticalScalePoint;
        int magicAttack; // flat damage, damage multipler depended on weapon boost?
        int Health;       
        int maxHealth;
        int Mana;
        int maxMana;
        int Defense;    
        
        // Character default objects:
        Skill skills;
        CharacterEffect activeEffects;
        Dice dice;
        Inventory gearInventory{10};
        Inventory consumableInventory{5};
        Equipment equipment;
};

#endif
