#include "BaseSkill.h"
#include "../../Character/Character.h"
#include <stdexcept>

BaseSkill::BaseSkill(const std::string& name, int manaCost,
                     ElementalType element, int level)
    : name(name), manaCost(manaCost), element(element), level(level) {
    if (manaCost < 0 || level < 1) {
        throw std::invalid_argument("Skill mana cost or level is invalid");
    }
}

const std::string& BaseSkill::getName() const { return name; }
int BaseSkill::getManaCost() const { return manaCost; }
ElementalType BaseSkill::getElement() const { return element; }
int BaseSkill::getLevel() const { return level; }


void BaseSkill::addEffect(Character& target, const ElementalEffect& effect) {
    target.addEffect(effect);
}
bool BaseSkill::upgradeEffect(Character& target, const ElementalEffect& effect) {
    return target.upgradeEffect(effect);
}
bool BaseSkill::consumeEffect(Character& target, ElementalType type) {
    return target.consumeEffect(type);
}
bool BaseSkill::spendMana(Character& caster, int amount) {
    return caster.spendMana(amount);
}
