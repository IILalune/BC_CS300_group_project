#include "IceSkill.h"
#include "../../Character/Character.h"
#include <stdexcept>

IceSkill::IceSkill(const std::string& name, int level, int manaCost)
    : BaseSkill(name, manaCost, ElementalType::ICE, level) {
    if (level > 3) {
        throw std::invalid_argument("Ice skill level must be between 1 and 3");
    }
}

bool IceSkill::useSkill(Character& caster, Character& target) const {
    if (caster.getHealth() <= 0 || target.getHealth() <= 0 ||
        caster.getMana() < getManaCost()) {
        return false;
    }

    int attackReduction = 5 + getLevel() * 5;
    int bonusDamage = 5 + getLevel() * 15;
    int damage = caster.getMagicAttack() + bonusDamage;
    addEffect(target, ElementalEffect(ElementalType::ICE, attackReduction, getLevel(), 1));
    spendMana(caster, getManaCost());
    target.takeDamage(damage);
    return true;
}
