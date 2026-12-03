/**
 * @file TreeInterface.h
 */

#ifndef TREE_INTERFACE_H_
#define TREE_INTERFACE_H_

#include "TreeNode.h"

template <class ItemType>
class TreeInterface {
    public:

        virtual bool isEmpty() const = 0;

        /** 
         * @return root node or nullptr if tree is empty 
         */
        virtual TreeNode<ItemType>* getRoot() const = 0;

        /**
         * @param rootItem item for the root
         * @return new root
         */
        virtual TreeNode<ItemType>* setRoot(const ItemType& rootItem) = 0;

        virtual void clear() = 0;

        virtual int getNumberOfNodes() const = 0;

        virtual ~TreeInterface() {}
};

#endif
