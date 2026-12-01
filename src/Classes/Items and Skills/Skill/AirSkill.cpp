#include "AirSkill.h"
#include "../../Character/Character.h"
#include <stdexcept>

AirSkill::AirSkill(const std::string& name, int level, int manaCost)
    : BaseSkill(name, manaCost, ElementalType::AIR, level) {
    if (level > 3) {
        throw std::invalid_argument("Air skill level must be between 1 and 3");
    }
}

bool AirSkill::useSkill(Character& caster, Character& target) const {
    if (caster.getHealth() <= 0 || target.getHealth() <= 0 ||
        caster.getMana() < getManaCost()) {
        return false;
    }

    addEffect(caster, ElementalEffect::createAir(getLevel()));
    spendMana(caster, getManaCost());
    return caster.physicalAttack(target);
}
