/** 
 * @file TreeNode.cpp
 */

#ifndef TREE_NODE_CPP_
#define TREE_NODE_CPP_

#include "TreeNode.h"

template <class ItemType>
TreeNode<ItemType>::TreeNode(const ItemType& anItem) : item(anItem) {}

template <class ItemType>
TreeNode<ItemType>::~TreeNode() {
    //Each childs destructor deletes its own children
    for (int position = 1; position <= children.getLength(); position++) {
        delete children.getEntry(position);
    }
}

template <class ItemType>
ItemType TreeNode<ItemType>::getItem() const {
    return item;
}

template <class ItemType>
TreeNode<ItemType>* TreeNode<ItemType>::addChild(const ItemType& childItem) {
    TreeNode<ItemType>* child = new TreeNode<ItemType>(childItem);
    children.insert(children.getLength() + 1, child);
    return child;
}

template <class ItemType>
int TreeNode<ItemType>::getChildCount() const {
    return children.getLength();
}

template <class ItemType>
TreeNode<ItemType>* TreeNode<ItemType>::getChild(int position) const {
    if (position < 1 || position > children.getLength()) {
        return nullptr;
    }
    return children.getEntry(position);
}

#endif