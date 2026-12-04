#pragma once
#include "Song.h"

struct TreeNode {
    Song data;
    TreeNode* left;
    TreeNode* right;
    explicit TreeNode(const Song& song) : data(song), left(nullptr), right(nullptr) {}
};

class BinarySearchTree {
private:
    TreeNode* root;
    TreeNode* insertNode(TreeNode* node, const Song& song, bool& inserted);
    TreeNode* searchNode(TreeNode* node, int id) const;
    void inOrderNode(TreeNode* node) const;
    void preOrderNode(TreeNode* node) const;
    void postOrderNode(TreeNode* node) const;
    TreeNode* minimumNode(TreeNode* node) const;
    TreeNode* maximumNode(TreeNode* node) const;
    TreeNode* removeNode(TreeNode* node, int id, bool& removed);
    void clearNode(TreeNode* node);
public:
    BinarySearchTree();
    ~BinarySearchTree();
    BinarySearchTree(const BinarySearchTree&) = delete;
    BinarySearchTree& operator=(const BinarySearchTree&) = delete;
    bool Insert(const Song& song);
    bool Search(int id, Song& result) const;
    bool Remove(int id);
    void InOrder() const;
    void PreOrder() const;
    void PostOrder() const;
    bool FindMinimum(Song& result) const;
    bool FindMaximum(Song& result) const;
    void Clear();
};
