/** @file LinkedTreeTest.cpp */

#include <gtest/gtest.h>

#include <string>

#include "LinkedTree.h"

namespace {

void buildSample(LinkedTree<std::string>& tree) {
    TreeNode<std::string>* a = tree.setRoot("a");
    TreeNode<std::string>* b = a->addChild("b");
    a->addChild("c");
    TreeNode<std::string>* d = b->addChild("d");
    d->addChild("e");
}
}

TEST(LinkedTreeTest, NewTreeIsEmpty) {
    LinkedTree<std::string> tree;
    EXPECT_TRUE(tree.isEmpty());
    EXPECT_EQ(tree.getNumberOfNodes(), 0);
    EXPECT_EQ(tree.getRoot(), nullptr);
}

TEST(LinkedTreeTest, SetRootStartsTheTree) {
    LinkedTree<std::string> tree;
    TreeNode<std::string>* root = tree.setRoot("a");

    EXPECT_FALSE(tree.isEmpty());
    EXPECT_EQ(tree.getRoot(), root);
    EXPECT_EQ(root->getItem(), "a");
    EXPECT_EQ(tree.getNumberOfNodes(), 1);
}

TEST(LinkedTreeTest, ClearEmptiesTheTree) {
    LinkedTree<std::string> tree;
    buildSample(tree);
    tree.clear();

    EXPECT_TRUE(tree.isEmpty());
    EXPECT_EQ(tree.getNumberOfNodes(), 0);
    EXPECT_EQ(tree.getRoot(), nullptr);
}

TEST(LinkedTreeTest, SetRootReplacesTheOldTree) {
    LinkedTree<std::string> tree;
    buildSample(tree);
    tree.setRoot("z");

    EXPECT_EQ(tree.getNumberOfNodes(), 1);
    EXPECT_EQ(tree.getRoot()->getItem(), "z");
}
