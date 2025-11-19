#pragma once
#include "User.h"
#include <vector>
#include <algorithm>

struct AVLNode {
    User data;
    AVLNode* left;
    AVLNode* right;
    int height;
    
    AVLNode(const User& user);
};

class AVLTree {
private:
    AVLNode* root;
    
    int getHeight(AVLNode* node);
    int getBalanceFactor(AVLNode* node);
    void updateHeight(AVLNode* node);
    
    AVLNode* rotateRight(AVLNode* y);
    AVLNode* rotateLeft(AVLNode* x);
    AVLNode* insertNode(AVLNode* node, const User& user);
    AVLNode* deleteNode(AVLNode* node, int identification);
    AVLNode* findMin(AVLNode* node);
    AVLNode* searchNode(AVLNode* node, int identification);
    
    void destroyTree(AVLNode* node);
    void inOrderTraversal(AVLNode* node, std::vector<User>& users);
    void preOrderTraversal(AVLNode* node, std::vector<User>& users);
    void postOrderTraversal(AVLNode* node, std::vector<User>& users);

public:
    AVLTree();
    ~AVLTree();
    
    void insert(const User& user);
    User* search(int identification);
    bool remove(int identification);
    std::vector<User> getInOrder();
    std::vector<User> getPreOrder();
    std::vector<User> getPostOrder();
    std::vector<User> getUsersSortedByName();
    bool isEmpty();
    void clear();
    AVLNode* getRoot() const;
};
