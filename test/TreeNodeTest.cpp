/** 
 * @file TreeNodeTest.cpp 
 */

#include <gtest/gtest.h>
#include <string>

#include "TreeNode.h"

TEST(TreeNodeTest, NewNodeHasItsItemAndNoChildren) {
    TreeNode<std::string> root("root");
    EXPECT_EQ(root.getItem(), "root");
    EXPECT_EQ(root.getChildCount(), 0);
}

TEST(TreeNodeTest, ChildrenKeepTheOrderAdded) {
    TreeNode<std::string> root("root");
    TreeNode<std::string>* first = root.addChild("a");
    root.addChild("b");
    root.addChild("c");

    EXPECT_EQ(root.getChildCount(), 3);
    EXPECT_EQ(root.getChild(1), first);
    EXPECT_EQ(root.getChild(1)->getItem(), "a");
    EXPECT_EQ(root.getChild(2)->getItem(), "b");
    EXPECT_EQ(root.getChild(3)->getItem(), "c");
}

TEST(TreeNodeTest, GetChildOutOfRangeReturnsNull) {
    TreeNode<std::string> root("root");
    EXPECT_EQ(root.getChild(1), nullptr);

    root.addChild("a");
    EXPECT_EQ(root.getChild(0), nullptr);
    EXPECT_EQ(root.getChild(2), nullptr);
}

TEST(TreeNodeTest, ChildrenCanHaveChildren) {
    TreeNode<std::string> root("root");
    TreeNode<std::string>* child = root.addChild("child");
    child->addChild("grandchild 1");
    child->addChild("grandchild 2");

    EXPECT_EQ(root.getChildCount(), 1);  // grandchildren belong to the child
    EXPECT_EQ(root.getChild(1)->getChildCount(), 2);
    EXPECT_EQ(root.getChild(1)->getChild(2)->getItem(), "grandchild 2");
}
