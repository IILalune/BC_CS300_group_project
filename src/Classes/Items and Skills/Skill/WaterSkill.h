#ifndef WATER_SKILL_H
#define WATER_SKILL_H

#include "BaseSkill.h"

class WaterSkill : public BaseSkill {
public:
    WaterSkill(const std::string& name, int level, int manaCost);
    bool useSkill(Character& caster, Character& target) const override;
};

#endif // WATER_SKILL_H
