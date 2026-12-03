/**
 * @file MenuTree.cpp
 */

#include "MenuTree.h"

MenuTree::MenuTree(Exploration& exploration, Character& player)
    : main(exploration, player),
      inventory(player),
      gear(player),
      unequip(player),
      potions(player),
      skills(player) {
    TreeNode<MenuEntry>* root = tree.setRoot({"", &main});

    TreeNode<MenuEntry>* inventoryNode = root->addChild({"i", &inventory});
    TreeNode<MenuEntry>* gearNode = inventoryNode->addChild({"g", &gear});
    gearNode->addChild({"u", &unequip});
    inventoryNode->addChild({"p", &potions});
    root->addChild({"k", &skills});
}


