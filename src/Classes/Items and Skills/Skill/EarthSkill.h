#ifndef EARTH_SKILL_H
#define EARTH_SKILL_H

#include "BaseSkill.h"

class EarthSkill : public BaseSkill {
public:
    EarthSkill(const std::string& name, int level, int manaCost);
    bool useSkill(Character& caster, Character& target) const override;
};

#endif // EARTH_SKILL_H
