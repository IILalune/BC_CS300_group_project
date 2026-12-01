#ifndef AIR_SKILL_H
#define AIR_SKILL_H

#include "BaseSkill.h"

class AirSkill : public BaseSkill {
public:
    AirSkill(const std::string& name, int level, int manaCost);
    bool useSkill(Character& caster, Character& target) const override;
};

#endif // AIR_SKILL_H
