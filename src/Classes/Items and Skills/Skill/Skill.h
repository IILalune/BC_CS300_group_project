#ifndef CHARACTER_SKILL_H
#define CHARACTER_SKILL_H

#include "ElementalEffect.h"
#include <array>
#include <iosfwd>
#include <string_view>

class Character;

enum class SkillId { Fire, Air, Earth, Water, Lightning, Ice };

struct SpellInfo {
    SkillId id;
    const char* name;
    int manaCost;
};

inline constexpr std::array<SpellInfo, 6> spellCatalog{{
    {SkillId::Fire,      "Fire",      10},
    {SkillId::Air,       "Air",       10},
    {SkillId::Earth,     "Earth",     30},
    {SkillId::Water,     "Water",      5},
    {SkillId::Lightning, "Lightning", 15},
    {SkillId::Ice,       "Ice",       30},
}};

const SpellInfo& spellInfo(SkillId id);
const SpellInfo* findSpell(std::string_view choice);

// Each supported element has one skill, starting at level 0.
class Skill {
public:
    int getLevel(SkillId skill) const;
    bool upgrade(SkillId skill);
    bool use(SkillId skill, Character& caster, Character& target) const;
    bool areAllMaxed() const;
    void showLevels(std::ostream& out) const;

private:
    std::array<int, spellCatalog.size()> levels{};
};

#endif // CHARACTER_SKILL_H
