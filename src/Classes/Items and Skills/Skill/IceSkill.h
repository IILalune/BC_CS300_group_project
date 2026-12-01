#ifndef ICE_SKILL_H
#define ICE_SKILL_H

#include "BaseSkill.h"

class IceSkill : public BaseSkill {
public:
    IceSkill(const std::string& name, int level, int manaCost);
    bool useSkill(Character& caster, Character& target) const override;
};

#endif // ICE_SKILL_H
