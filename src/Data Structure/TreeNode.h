/** 
 * @file TreeNode.h
 */

#ifndef TREE_NODE_H_
#define TREE_NODE_H_

#include "ArrayList.h"

/**
 * @brief One node of a general tree: an item and any number of children.
 *
 * Each node is also the root of its own subtree
 * 
 * Children are kept in ArrayList, in the order they were added
 * 
 * A node owns its children, so deleting the root deletes the whole tree
 */
template <class ItemType>
class TreeNode {
public:
    /**
     * @brief Creates a node with no children.
     * @param anItem the item to store
     */
    explicit TreeNode(const ItemType& anItem);

    ~TreeNode();

    TreeNode(const TreeNode&) = delete;
    TreeNode& operator=(const TreeNode&) = delete;

    ItemType getItem() const;

    /**
     * @param childItem item for the new child
     * @return the new child so children can be added to it
     */
    TreeNode<ItemType>* addChild(const ItemType& childItem);

    int getChildCount() const;

    /**
     * @brief Gets a child by position.
     * @param position child position (starting at 1)
     * @return the child, or nullptr if there is none at that position
     */
    TreeNode<ItemType>* getChild(int position) const;

private:
    ItemType item;

    static const int STARTING_CHILD_CAPACITY = 2;  //list doubles when full

    ArrayList<TreeNode<ItemType>*> children{STARTING_CHILD_CAPACITY};  //in the order added
};

#include "TreeNode.cpp"

#endif
