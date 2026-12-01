#ifndef FIRE_SKILL_H
#define FIRE_SKILL_H

#include "BaseSkill.h"

class FireSkill : public BaseSkill {
public:
    // Damage and mana cost are supplied by the game so they can be balanced.
    FireSkill(const std::string& name, int level, int manaCost, int magicDamage);
    bool useSkill(Character& caster, Character& target) const override;

private:
    int magicDamage;
};

#endif // FIRE_SKILL_H
