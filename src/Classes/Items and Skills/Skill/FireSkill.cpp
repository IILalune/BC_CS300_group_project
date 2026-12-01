#include "FireSkill.h"
#include "../../Character/Character.h"
#include <stdexcept>

FireSkill::FireSkill(const std::string& name, int level, int manaCost, int magicDamage)
    : BaseSkill(name, manaCost, ElementalType::FIRE, level), magicDamage(magicDamage) {
    if (level > 3 || magicDamage < 0) {
        throw std::invalid_argument("Fire skill level or damage is invalid");
    }
}

bool FireSkill::useSkill(Character& caster, Character& target) const {
    if (caster.getHealth() <= 0 || target.getHealth() <= 0 ||
        caster.getMana() < getManaCost()) {
        return false;
    }

    ElementalEffect burn = ElementalEffect::createFire(getLevel());
    // A higher-level cast upgrades one burn. Other casts add a separate burn.
    if (!upgradeEffect(target, burn)) {
        addEffect(target, burn);
    }
    spendMana(caster, getManaCost());
    target.takeDamage(magicDamage);
    return true;
}
