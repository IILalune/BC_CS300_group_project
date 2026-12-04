#include "Monster.h"
#include "../Items and Skills/Skill/FireSkill.h"

#include <algorithm>
#include <limits>
#include <ostream>
#include <stdexcept>

namespace {
const SpellInfo* lowHealthSpell(MonsterKind kind) {
    switch (kind) {
        case MonsterKind::Goblin: return &spellInfo(SkillId::Earth);
        case MonsterKind::Wisp: return &spellInfo(SkillId::Ice);
        case MonsterKind::CaveShaman: return &spellInfo(SkillId::Water);
        case MonsterKind::Dragon: return nullptr;
    }
    throw std::invalid_argument("Unknown monster kind");
}
}  // namespace

Monster::Monster(MonsterKind kind)
    : Monster(kind, 1) {}

Monster::Monster(MonsterKind kind, int floorLevel)
    : Character(scaledStats(kind, floorLevel)), kind(kind), floorLevel(floorLevel),
      special(kind == MonsterKind::CaveShaman ? SpecialState::Chanting : SpecialState::Ready) {
    if (const auto* spell = lowHealthSpell(kind)) increaseSkillLevel(spell->id);
}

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
    // Enough mana for a single cast, including on higher floors.
    if (const auto* spell = lowHealthSpell(kind)) stats.mana = spell->manaCost;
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
        out << "Dragon is charging its breath. A magic attack weakens the initial hit, "
               "but the flames still burn.\n";
    }
}

void Monster::counterAttack(Character& player, PlayerAction action, std::ostream& out) {
    if (getHealth() <= 0 || player.getHealth() <= 0) return;
    const int before = player.getHealth();
    const char* attack;
    if (kind == MonsterKind::Dragon) {
        if (special == SpecialState::ChargingBreath) {
            const bool weakened = action == PlayerAction::Magic;
            attack = weakened ? "weakened fire breath" : "fire breath";
            const FireSkill breath(attack, 1, 0, getMagicAttack() * (weakened ? 1 : 2));
            if (!breath.useSkill(*this, player)) return;
            special = SpecialState::BreathSpent;
            if (player.getHealth() > 0) out << player.getName() << " catches fire.\n";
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
    } else {
        // The shaman has one regular counter between chants. Water can replace that counter.
        if (kind == MonsterKind::CaveShaman) special = SpecialState::Chanting;
        const auto* spell = lowHealthSpell(kind);
        const int healthBeforeCast = getHealth();
        if (spell && healthBeforeCast <= getMaxHealth() / 3 && getMana() >= spell->manaCost &&
            useSkill(spell->id, player)) {
            attack = spell->name;
            if (getHealth() > healthBeforeCast) {
                out << getName() << " recovers " << getHealth() - healthBeforeCast << " HP.\n";
            }
        } else if (attackStyle() == AttackStyle::Physical) {
            attack = "a physical attack";
            physicalAttack(player);
        } else {
            attack = "a magic attack";
            magicalAttack(player);
        }
    }
    out << getName() << " uses " << attack << " on " << player.getName()
        << " for " << before - player.getHealth() << " damage (" << player.getName()
        << " HP " << before << " -> " << player.getHealth() << ").\n";
}

int Monster::getExperienceReward() const {
    // TODO: When new monsters or balance changes are added, review these XP
    // rewards and update the corresponding experience tests as needed.
    int baseReward = 0;
    switch (kind) {
        case MonsterKind::Goblin: baseReward = 25; break;
        case MonsterKind::Wisp: baseReward = 30; break;
        case MonsterKind::CaveShaman: baseReward = 45; break;
        case MonsterKind::Dragon: baseReward = 100; break;
    }
    const long long scaled = baseReward +
        (1LL * baseReward * 15 * (floorLevel - 1) + 50) / 100;
    return scaled > std::numeric_limits<int>::max()
        ? std::numeric_limits<int>::max() : static_cast<int>(scaled);
}
