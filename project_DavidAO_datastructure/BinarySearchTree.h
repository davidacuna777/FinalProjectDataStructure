#pragma once
#include "User.h"
#include <vector>
#include <functional>

struct BSTNode {
    User data;
    BSTNode* left;
    BSTNode* right;
    
    BSTNode(const User& user);
};

class BinarySearchTree {
private:
    BSTNode* root;
    
    BSTNode* insertNode(BSTNode* node, const User& user);
    BSTNode* searchNode(BSTNode* node, int identification);
    BSTNode* deleteNode(BSTNode* node, int identification);
    BSTNode* findMin(BSTNode* node);
    void destroyTree(BSTNode* node);
    void inOrderTraversal(BSTNode* node, std::vector<User>& users);
    void preOrderTraversal(BSTNode* node, std::vector<User>& users);
    void postOrderTraversal(BSTNode* node, std::vector<User>& users);

public:
    BinarySearchTree();
    ~BinarySearchTree();
    
    void insert(const User& user);
    User* search(int identification);
    bool remove(int identification);
    std::vector<User> getInOrder();
    std::vector<User> getPreOrder();
    std::vector<User> getPostOrder();
    std::vector<User> getUsersSortedByName();
    bool isEmpty();
    void clear();
    BSTNode* getRoot() const;
};
