#include "LightningSkill.h"
#include "../../Character/Character.h"
#include <stdexcept>

LightningSkill::LightningSkill(const std::string& name, int level, int manaCost,
                               int magicDamage)
    : BaseSkill(name, manaCost, ElementalType::LIGHTNING, level),
      magicDamage(magicDamage) {
    if (level > 3 || magicDamage < 0) {
        throw std::invalid_argument("Lightning skill level or damage is invalid");
    }
}

bool LightningSkill::useSkill(Character& caster, Character& target) const {
    if (caster.getHealth() <= 0 || target.getHealth() <= 0 ||
        caster.getMana() < getManaCost()) {
        return false;
    }

    int fireDamage = getLevel() == 1 ? 4 : getLevel() == 2 ? 6 : 9;
    int armorReduction = 2 + getLevel() * 2;

    // The first Fire tick happens now. The second remains on the target.
    addEffect(target, ElementalEffect(ElementalType::FIRE, fireDamage, getLevel(), 1));
    addEffect(target, ElementalEffect(ElementalType::LIGHTNING, armorReduction, getLevel(), 2));
    spendMana(caster, getManaCost());
    target.takeDamage(magicDamage + fireDamage);
    return true;
}
