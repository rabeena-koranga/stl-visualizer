#include <stdio.h>
#include <stdlib.h>
#include "tree.h"

// Create TreeNode
TreeNode* createTreeNode(int val) {
    TreeNode* n = (TreeNode*)malloc(sizeof(TreeNode));

    if(n == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    n->data = val;
    n->left = n->right = NULL;

    return n;
}

// Insert (BST)
TreeNode* insertTreeNode(TreeNode* root, int val) {
    if(root == NULL)
        return createTreeNode(val);

    if(val < root->data)
        root->left = insertTreeNode(root->left, val);
    else if(val > root->data)
        root->right = insertTreeNode(root->right, val);

    return root;
}

// Search
TreeNode* searchTreeNode(TreeNode* root, int val) {
    if(root == NULL || root->data == val)
        return root;

    if(val < root->data)
        return searchTreeNode(root->left, val);

    return searchTreeNode(root->right, val);
}

// Find min
TreeNode* findMin(TreeNode* root) {
    while(root && root->left != NULL)
        root = root->left;
    return root;
}

// Find max
TreeNode* findMax(TreeNode* root) {
    while(root && root->right != NULL)
        root = root->right;
    return root;
}

// Delete TreeNode
TreeNode* deleteTreeNode(TreeNode* root, int val) {
    if(root == NULL) return root;

    if(val < root->data)
        root->left = deleteTreeNode(root->left, val);
    else if(val > root->data)
        root->right = deleteTreeNode(root->right, val);
    else {
        // Case 1: No child
        if(root->left == NULL && root->right == NULL) {
            free(root);
            return NULL;
        }

        // Case 2: One child
        if(root->left == NULL) {
            TreeNode* temp = root->right;
            free(root);
            return temp;
        }
        else if(root->right == NULL) {
            TreeNode* temp = root->left;
            free(root);
            return temp;
        }

        // Case 3: Two children
        TreeNode* temp = findMin(root->right);
        root->data = temp->data;
        root->right = deleteTreeNode(root->right, temp->data);
    }

    return root;
}

// Traversals
void inorder(TreeNode* root) {
    if(root == NULL) return;

    inorder(root->left);
    printf("%d ", root->data);
    inorder(root->right);
}

void preorder(TreeNode* root) {
    if(root == NULL) return;

    printf("%d ", root->data);
    preorder(root->left);
    preorder(root->right);
}

void postorder(TreeNode* root) {
    if(root == NULL) return;

    postorder(root->left);
    postorder(root->right);
    printf("%d ", root->data);
}

// Destroy tree
void destroyTree(TreeNode* root) {
    if(root == NULL) return;

    destroyTree(root->left);
    destroyTree(root->right);
    free(root);
}