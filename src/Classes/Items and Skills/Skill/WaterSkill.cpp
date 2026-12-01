#include "WaterSkill.h"
#include "../../Character/Character.h"

#include <algorithm>
#include <stdexcept>

WaterSkill::WaterSkill(const std::string& name, int level, int manaCost)
    : BaseSkill(name, manaCost, ElementalType::WATER, level) {
    if (level > 3) {
        throw std::invalid_argument("Water skill level must be between 1 and 3");
    }
}

bool WaterSkill::useSkill(Character& caster, Character& target) const {
    if (caster.getHealth() <= 0 || target.getHealth() <= 0 ||
        caster.getMana() < getManaCost()) {
        return false;
    }

    const int magicAttack = caster.getMagicAttack();
    int damage = magicAttack + 5 + getLevel() * 5;
    int healing = 3 + getLevel() * 2;

    // The old mark triggers once. This cast then leaves a fresh mark.
    bool triggered = consumeEffect(target, ElementalType::WATER);
    addEffect(target, ElementalEffect(ElementalType::WATER, 0, getLevel(), 2));
    if (triggered) {
        damage += magicAttack / 2;
    }

    spendMana(caster, getManaCost());
    caster.restoreHealth(std::min(healing, caster.getMaxHealth() - caster.getHealth()));
    target.takeDamage(damage);
    return true;
}
