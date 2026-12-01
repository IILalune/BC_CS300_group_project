/**
 * 
 */

#ifndef Boots_
#define Boots_

#include "Classes/Items and Skills/BaseItem/BaseItem.h"

/**
 * Could manipulate the extra values to provide buffs to the character using them.
 */
class Boots : public BaseItem {
    public:
        Boots      (int itemId, 
                    const std::string& name,
                    int physicalAttack = 0,
                    int magicAttack = 0,
                    int physicalDefense = 0,
                    int magicDefense = 0,
                    int heal = 0);

        //More on these in BaseItem.h
        ItemType getItemType() const override;
        bool isEquipable() const override;

};

#endif