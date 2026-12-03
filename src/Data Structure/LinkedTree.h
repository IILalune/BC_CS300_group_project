/** 
 * @file LinkedTree.h 
 */

#ifndef LINKED_TREE_H_
#define LINKED_TREE_H_

#include "TreeInterface.h"
#include "TreeNode.h"

/**
 * @brief A general tree built from linked TreeNodes
 * @tparam ItemType The type of item stored in each node
 */
template <class ItemType>
class LinkedTree : public TreeInterface<ItemType> {
  public:

    LinkedTree();

    ~LinkedTree() override;

    LinkedTree(const LinkedTree&) = delete;
    LinkedTree& operator=(const LinkedTree&) = delete;

    TreeNode<ItemType>* getRoot() const override;
    TreeNode<ItemType>* setRoot(const ItemType& rootItem) override; //calls clear first, so if tree has nodes it will be cleared
    void clear() override;
    bool isEmpty() const override;
    int getNumberOfNodes() const override; //only used for testing

  private:

    int countNodes(const TreeNode<ItemType>* node) const;

    TreeNode<ItemType>* rootPtr;
};

#include "LinkedTree.cpp"

#endif
