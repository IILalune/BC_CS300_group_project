#ifndef MONSTER_H_
#define MONSTER_H_

#include "Character.h"

enum class MonsterKind { Goblin, Wisp, Dragon, CaveShaman };
enum class AttackStyle { Physical, Magic };
enum class PlayerAction { Physical, Magic, Potion };

// Each kind uses Character's attacks with its own starting stats and counterattack style.
class Monster : public Character {
public:
    explicit Monster(MonsterKind kind);
    Monster(MonsterKind kind, int floorLevel);
    AttackStyle attackStyle() const;
<<<<<<< HEAD
    void printBattleIntent(std::ostream& out) const;
    void counterAttack(Character& player, PlayerAction action, std::ostream& out);
=======
    int getExperienceReward() const;
>>>>>>> origin/character

private:
    static StartingStats startingStats(MonsterKind kind);
    static StartingStats scaledStats(MonsterKind kind, int floorLevel);
    enum class SpecialState { Ready, Chanting, ChargingBreath, BreathSpent };
    MonsterKind kind;
    SpecialState special;
};

#endif
