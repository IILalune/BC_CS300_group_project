#include "CharacterEffect.h"

void CharacterEffect::addEffect(const ElementalEffect& effect) {
    if (!effect.isExpired()) {
        effects.enqueue(effect);
    }
}

bool CharacterEffect::upgradeEffect(const ElementalEffect& upgradedEffect) {
    if (upgradedEffect.isExpired()) {
        return false;
    }

    bool upgraded = false;
    int startingCount = effects.getCurrentSize();
    for (int i = 0; i < startingCount; ++i) {
        ElementalEffect effect = effects.peek();
        effects.dequeue();
        if (!upgraded && effect.getAffectType() == upgradedEffect.getAffectType()
            && upgradedEffect.getLevel() > effect.getLevel()) {
            effect = upgradedEffect;
            upgraded = true;
        }
        effects.enqueue(effect);
    }
    return upgraded;
}

void CharacterEffect::updateEffects(ElementalType type) {
    int startingCount = effects.getCurrentSize();
    for (int i = 0; i < startingCount; ++i) {
        ElementalEffect effect = effects.peek();
        effects.dequeue();
        if (effect.getAffectType() == type) {
            effect.turnCount();
        }
        if (!effect.isExpired()) {
            effects.enqueue(effect);
        }
    }
}

void CharacterEffect::clearEffects() {
    effects.clear();
}

int CharacterEffect::getEffectCount() const {
    return effects.getCurrentSize();
}

bool CharacterEffect::isEmpty() const {
    return effects.isEmpty();
}

int CharacterEffect::getTotalPower(ElementalType type) const {
    int total = 0;
    int startingCount = effects.getCurrentSize();
    for (int i = 0; i < startingCount; ++i) {
        ElementalEffect effect = effects.peek();
        effects.dequeue();
        if (effect.getAffectType() == type) {
            total += effect.getPower();
        }
        effects.enqueue(effect);
    }
    return total;
}

double CharacterEffect::getAirMultiplier() {
    double multiplier = 1.0;
    int startingCount = effects.getCurrentSize();
    for (int i = 0; i < startingCount; ++i) {
        ElementalEffect effect = effects.peek();
        effects.dequeue();
        if (effect.getAffectType() == ElementalType::AIR) {
            multiplier *= effect.getPower() / 100.0;
        }
        effects.enqueue(effect);
    }
    return multiplier;
}

bool CharacterEffect::consumeEffect(ElementalType type) {
    bool consumed = false;
    int startingCount = effects.getCurrentSize();
    for (int i = 0; i < startingCount; ++i) {
        ElementalEffect effect = effects.peek();
        effects.dequeue();
        if (!consumed && effect.getAffectType() == type) {
            consumed = true;
        } else {
            effects.enqueue(effect);
        }
    }
    return consumed;
}
