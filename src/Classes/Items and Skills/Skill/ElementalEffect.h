/** @file Affect.h */
#ifndef ELEMENTAL_EFFECT_
#define ELEMENTAL_EFFECT_

#include <stdexcept>

enum class ElementalType { NONE, ICE, AIR, FIRE, EARTH, WATER, LIGHTNING, LIGHTNIGHT = LIGHTNING };

enum class EffectType { DAMANGE, HEAL, BUFF, DEBUFF};


class ElementalEffect {
public:
    ElementalEffect() : ElementalEffect(ElementalType::NONE, 0, 0, 0) {}

    ElementalEffect(ElementalType affectType, int affectDamage,
                    int level, int turnLeft) {
        this->affectType = affectType;
        this->affectDamage = affectDamage;
        this->level = level;
        this->turnLeft = turnLeft;
    }

    // Fire's level determines its damage per tick and refreshed duration.
    static ElementalEffect createFire(int level) {
        if (level < 1 || level > 3) {
            throw std::out_of_range("Fire level must be between 1 and 3");
        }
        int duration = level == 3 ? 4 : 3;
        return ElementalEffect(ElementalType::FIRE, level * 5, level, duration);
    }

    // Air power is stored as a percentage: 150 means a 1.5x multiplier.
    static ElementalEffect createAir(int level) {
        if (level < 1 || level > 3) {
            throw std::out_of_range("Air level must be between 1 and 3");
        }
        int duration = level == 3 ? 3 : 2;
        return ElementalEffect(ElementalType::AIR, 100 + level * 50, level, duration);
    }

    ElementalType getAffectType() const { return affectType; }
    int getPower() const { return affectDamage; }
    int getLevel() const { return level; }
    int getTurnLeft() const { return turnLeft; }

    bool isExpired() const {
        return turnLeft <= 0;
    }

    void turnCount() {
        if (turnLeft > 0) {
            --turnLeft;
        }
    }

private:
    ElementalType affectType;
    int affectDamage;
    int level;
    int turnLeft;
};

#endif // ELEMENTAL_EFFECT_