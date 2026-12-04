#ifndef CHARACTER_SKILL_H
#define CHARACTER_SKILL_H

#include "ElementalEffect.h"
#include <iosfwd>

class Character;

enum class SkillId { Fire, Air, Earth, Water, Lightning, Ice };

// Each supported element has one skill, starting at level 0.
class Skill {
public:
    int getLevel(SkillId skill) const;
    bool upgrade(SkillId skill);
    bool use(SkillId skill, Character& caster, Character& target) const;
    bool areAllMaxed() const;
    void showLevels(std::ostream& out) const;

private:
    int levels[6] = {0, 0, 0, 0, 0, 0};
    int indexOf(SkillId skill) const;
};

#endif // CHARACTER_SKILL_H
