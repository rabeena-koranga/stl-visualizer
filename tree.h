#ifndef TREE_H
#define TREE_H

typedef struct TreeNode {
    int data;
    struct TreeNode* left;
    struct TreeNode* right;
} TreeNode;

// Core functions
TreeNode* insertTreeNode(TreeNode* root, int val);
TreeNode* searchTreeNode(TreeNode* root, int val);
TreeNode* deleteTreeNode(TreeNode* root, int val);

// Traversals
void inorder(TreeNode* root);
void preorder(TreeNode* root);
void postorder(TreeNode* root);

// Utility
void destroyTree(TreeNode* root);

#endif