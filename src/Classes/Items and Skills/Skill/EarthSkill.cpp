#include "EarthSkill.h"
#include "../../Character/Character.h"
#include <stdexcept>

EarthSkill::EarthSkill(const std::string& name, int level, int manaCost)
    : BaseSkill(name, manaCost, ElementalType::EARTH, level) {
    if (level > 3) {
        throw std::invalid_argument("Earth skill level must be between 1 and 3");
    }
}

bool EarthSkill::useSkill(Character& caster, Character& target) const {
    if (caster.getHealth() <= 0 || target.getHealth() <= 0 ||
        caster.getMana() < getManaCost()) {
        return false;
    }
    spendMana(caster, getManaCost());
    double multiplier = 1.5;
    int bonusDamage = 20;
    if (getLevel() == 2) {
        multiplier = 2.0;
        bonusDamage = 30;
    } else if (getLevel() == 3) {
        multiplier = 2.5;
        bonusDamage = 40;
    }
    int damage = static_cast<int>(caster.getMagicAttack() * multiplier) + bonusDamage;
    target.takeDamage(damage);
    return true;
}
