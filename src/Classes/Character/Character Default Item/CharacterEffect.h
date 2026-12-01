/** @file CharacterEffect.h */
#ifndef CHARACTER_EFFECT_H
#define CHARACTER_EFFECT_H

#include "ArrayQueue.h"
#include "../../Items and Skills/Skill/ElementalEffect.h"

class CharacterEffect {
public:
    void addEffect(const ElementalEffect& effect);
    bool upgradeEffect(const ElementalEffect& upgradedEffect);
    void updateEffects(ElementalType type);
    void clearEffects();

    int getEffectCount() const;
    bool isEmpty() const;
    int getTotalPower(ElementalType type) const;
    double getAirMultiplier();
    bool consumeEffect(ElementalType type);

private:
    mutable ArrayQueue<ElementalEffect> effects;
};
#endif // CHARACTER_EFFECT_H
