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
    int bonusDamage = 20;
    if (getLevel() == 2) bonusDamage = 35;
    if (getLevel() == 3) bonusDamage = 45;
    target.takeDamage(caster.getMaxPhysicalAttack() + bonusDamage);
    return true;
}
