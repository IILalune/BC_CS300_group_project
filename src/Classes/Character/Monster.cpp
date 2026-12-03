#include "Monster.h"

#include <algorithm>
#include <limits>
#include <ostream>
#include <stdexcept>

Monster::Monster(MonsterKind kind)
    : Monster(kind, 1) {}

Monster::Monster(MonsterKind kind, int floorLevel)
    : Character(scaledStats(kind, floorLevel)), kind(kind),
      special(kind == MonsterKind::CaveShaman ? SpecialState::Chanting : SpecialState::Ready) {}

Character::StartingStats Monster::startingStats(MonsterKind kind) {
    // Each row gives the name, HP, mana, physical damage range, and magic damage.
    switch (kind) {
        case MonsterKind::Goblin: return {"Goblin", 36, 0, 5, 9, 0};
        case MonsterKind::Wisp:   return {"Wisp", 30, 0, 0, 0, 6};
        case MonsterKind::Dragon: return {"Dragon", 100, 0, 12, 12, 12};
        case MonsterKind::CaveShaman: return {"Cave Shaman", 40, 0, 0, 0, 8};
    }
    throw std::invalid_argument("Unknown monster kind");
}

Character::StartingStats Monster::scaledStats(MonsterKind kind, int floorLevel) {
    if (floorLevel < 1) throw std::invalid_argument("Floor levels start at 1");
    auto stats = startingStats(kind);
    auto scale = [floorLevel](int base, int percent) {
        const long long increase = 1LL * base * percent * (floorLevel - 1);
        const long long scaled = base + (increase + 50) / 100;
        if (scaled > std::numeric_limits<int>::max()) {
            throw std::out_of_range("Monster stats exceed the supported range");
        }
        return static_cast<int>(scaled);
    };
    stats.health = scale(stats.health, 15);
    stats.minPhysicalAttack = scale(stats.minPhysicalAttack, 10);
    stats.maxPhysicalAttack = scale(stats.maxPhysicalAttack, 10);
    stats.magicAttack = scale(stats.magicAttack, 10);
    return stats;
}

AttackStyle Monster::attackStyle() const {
    return kind == MonsterKind::Goblin || kind == MonsterKind::Dragon
        ? AttackStyle::Physical : AttackStyle::Magic;
}

void Monster::printBattleIntent(std::ostream& out) const {
    if (special == SpecialState::Chanting) {
        out << "Cave Shaman is chanting. Strike with a physical attack to interrupt.\n";
    } else if (special == SpecialState::ChargingBreath) {
        out << "Dragon is charging its breath. A magic attack will weaken it this turn.\n";
    }
}

void Monster::counterAttack(Character& player, PlayerAction action, std::ostream& out) {
    const int before = player.getHealth();
    const char* attack;
    if (kind == MonsterKind::Dragon) {
        if (special == SpecialState::ChargingBreath) {
            special = SpecialState::BreathSpent;
            const bool weakened = action == PlayerAction::Magic;
            attack = weakened ? "weakened dragon breath" : "dragon breath";
            player.takeDamage(getMagicAttack() * (weakened ? 1 : 2));
        } else if (special == SpecialState::Ready && getHealth() <= getMaxHealth() / 2) {
            special = SpecialState::ChargingBreath;
            out << "Dragon draws a deep breath instead of attacking.\n";
            return;
        } else {
            attack = "a claw attack";
            player.takeDamage(std::max(0, getMinPhysicalAttack() - player.getDefense()));
        }
    } else if (special == SpecialState::Chanting) {
        special = SpecialState::Ready;
        if (action == PlayerAction::Physical) {
            out << "Cave Shaman's chant is interrupted. It cannot counter this turn.\n";
            return;
        }
        attack = "a charged spell";
        player.takeDamage(2 * getMagicAttack());
    } else if (attackStyle() == AttackStyle::Physical) {
        attack = "a physical attack";
        physicalAttack(player);
    } else {
        attack = "a magic attack";
        magicalAttack(player);
        // The shaman takes one ordinary turn between chants, even after an interruption.
        if (kind == MonsterKind::CaveShaman) special = SpecialState::Chanting;
    }
    out << getName() << " uses " << attack << " on " << player.getName()
        << " for " << before - player.getHealth() << " damage (" << player.getName()
        << " HP " << before << " -> " << player.getHealth() << ").\n";
}
