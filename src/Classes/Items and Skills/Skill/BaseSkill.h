#ifndef BASE_SKILL_
#define BASE_SKILL_

#include "ElementalEffect.h"
#include <string>

class Character;

// Shared information and interface for all skills.
class BaseSkill {
public:
    BaseSkill(const std::string& name, int manaCost, ElementalType element, int level);
    virtual ~BaseSkill() = default;

    const std::string& getName() const;
    int getManaCost() const;
    ElementalType getElement() const;
    int getLevel() const;

    // Returns false when the caster or target cannot use the skill.
    virtual bool useSkill(Character& caster, Character& target) const = 0;

protected:
    static void addEffect(Character& target, const ElementalEffect& effect);
    static bool upgradeEffect(Character& target, const ElementalEffect& effect);
    static bool consumeEffect(Character& target, ElementalType type);
    static bool spendMana(Character& caster, int amount);

private:
    std::string name;
    int manaCost;
    ElementalType element;
    int level;
};

#endif // BASE_SKILL_
