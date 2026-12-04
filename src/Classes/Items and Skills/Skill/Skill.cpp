#include "Skill.h"
#include "FireSkill.h"
#include "AirSkill.h"
#include "EarthSkill.h"
#include "WaterSkill.h"
#include "LightningSkill.h"
#include "IceSkill.h"
#include <algorithm>
#include <cctype>
#include <ostream>

const SpellInfo& spellInfo(SkillId id) {
    return spellCatalog.at(static_cast<std::size_t>(id));
}

const SpellInfo* findSpell(std::string_view choice) {
    auto sameLetter = [](unsigned char a, unsigned char b) {
        return std::tolower(a) == std::tolower(b);
    };
    for (const auto& spell : spellCatalog) {
        std::string_view name = spell.name;
        if (std::equal(choice.begin(), choice.end(), name.begin(), name.end(), sameLetter)) {
            return &spell;
        }
    }
    return nullptr;
}

int Skill::getLevel(SkillId skill) const {
    const auto index = static_cast<std::size_t>(skill);
    return index < levels.size() ? levels[index] : 0;
}

bool Skill::upgrade(SkillId skill) {
    const auto index = static_cast<std::size_t>(skill);
    if (index >= levels.size() || levels[index] >= 3) {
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
    for (const auto& spell : spellCatalog) {
        out << spell.name << ": " << getLevel(spell.id) << '\n';
    }
}

bool Skill::use(SkillId skill, Character& caster, Character& target) const {
    int level = getLevel(skill);
    if (level == 0) return false;
    const auto& info = spellInfo(skill);
    switch (skill) {
        case SkillId::Fire: return FireSkill(info.name, level, info.manaCost, 15).useSkill(caster, target);
        case SkillId::Air: return AirSkill(info.name, level, info.manaCost).useSkill(caster, target);
        case SkillId::Earth: return EarthSkill(info.name, level, info.manaCost).useSkill(caster, target);
        case SkillId::Water: return WaterSkill(info.name, level, info.manaCost).useSkill(caster, target);
        case SkillId::Lightning: return LightningSkill(info.name, level, info.manaCost, 20).useSkill(caster, target);
        case SkillId::Ice: return IceSkill(info.name, level, info.manaCost).useSkill(caster, target);
        default: return false;
    }
}
