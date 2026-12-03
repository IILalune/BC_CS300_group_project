/** 
 * @file LinkedTree.cpp
 */

#ifndef LINKED_TREE_CPP_
#define LINKED_TREE_CPP_

#include "LinkedTree.h"

template <class ItemType>
LinkedTree<ItemType>::LinkedTree() : rootPtr(nullptr) {}

template <class ItemType>
LinkedTree<ItemType>::~LinkedTree() {
    clear();
}

template <class ItemType>
TreeNode<ItemType>* LinkedTree<ItemType>::getRoot() const {
    return rootPtr;
}

template <class ItemType>
TreeNode<ItemType>* LinkedTree<ItemType>::setRoot(const ItemType& rootItem) {
    clear();
    rootPtr = new TreeNode<ItemType>(rootItem);
    return rootPtr;
}

template <class ItemType>
void LinkedTree<ItemType>::clear() {
    delete rootPtr;  //the root's destructor deletes its children in turn
    rootPtr = nullptr;
}

template <class ItemType>
bool LinkedTree<ItemType>::isEmpty() const {
    if (rootPtr == nullptr) {
        return true;
    }
    return false;
}

template <class ItemType>
int LinkedTree<ItemType>::getNumberOfNodes() const {
    return countNodes(rootPtr);
}

template <class ItemType>
int LinkedTree<ItemType>::countNodes(const TreeNode<ItemType>* node) const {
    if (node == nullptr) {
        return 0;
    }

    int count = 1;
    for (int pos = 1; pos <= node->getChildCount(); pos++) {
        count =+ countNodes(node->getChild(pos));
    }
    return count;
} 

#endif
