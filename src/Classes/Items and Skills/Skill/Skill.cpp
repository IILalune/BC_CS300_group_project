#include "Skill.h"
#include "FireSkill.h"
#include "AirSkill.h"
#include "EarthSkill.h"
#include "WaterSkill.h"
#include "LightningSkill.h"
#include "IceSkill.h"
#include <ostream>

int Skill::indexOf(SkillId skill) const {
    switch (skill) {
        case SkillId::Fire: return 0;
        case SkillId::Air: return 1;
        case SkillId::Earth: return 2;
        case SkillId::Water: return 3;
        case SkillId::Lightning: return 4;
        case SkillId::Ice: return 5;
        default: return -1;
    }
}

int Skill::getLevel(SkillId skill) const {
    int index = indexOf(skill);
    return index < 0 ? 0 : levels[index];
}

bool Skill::upgrade(SkillId skill) {
    int index = indexOf(skill);
    if (index < 0 || levels[index] >= 3) {
        return false;
    }
    ++levels[index];
    return true;
}

bool Skill::areAllMaxed() const {
    for (int level : levels) {
        if (level < 3) return false;
    }
    return true;
}


void Skill::showLevels(std::ostream& out) const {
    out << "Fire: " << getLevel(SkillId::Fire) << "\n"
        << "Air: " << getLevel(SkillId::Air) << "\n"
        << "Earth: " << getLevel(SkillId::Earth) << "\n"
        << "Water: " << getLevel(SkillId::Water) << "\n"
        << "Lightning: " << getLevel(SkillId::Lightning) << "\n"
        << "Ice: " << getLevel(SkillId::Ice) << "\n";
}

bool Skill::use(SkillId skill, Character& caster, Character& target) const {
    int level = getLevel(skill);
    if (level == 0) return false;
    // Temporary balance values.
    switch (skill) {
        case SkillId::Fire: return FireSkill("Fire", level, 10, 15).useSkill(caster, target);
        case SkillId::Air: return AirSkill("Air", level, 10).useSkill(caster, target);
        case SkillId::Earth: return EarthSkill("Earth", level, 30).useSkill(caster, target);
        case SkillId::Water: return WaterSkill("Water", level, 5).useSkill(caster, target);
        case SkillId::Lightning: return LightningSkill("Lightning", level, 15, 20).useSkill(caster, target);
        case SkillId::Ice: return IceSkill("Ice", level, 30).useSkill(caster, target);
        default: return false;
    }
}
