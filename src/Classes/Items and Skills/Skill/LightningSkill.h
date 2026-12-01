#ifndef LIGHTNING_SKILL_H
#define LIGHTNING_SKILL_H

#include "BaseSkill.h"

class LightningSkill : public BaseSkill {
public:
    LightningSkill(const std::string& name, int level, int manaCost, int magicDamage);
    bool useSkill(Character& caster, Character& target) const override;

private:
    int magicDamage;
};

#endif // LIGHTNING_SKILL_H
