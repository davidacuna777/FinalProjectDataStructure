#include "BinarySearchTree.h"
#include <algorithm>

BSTNode::BSTNode(const User& user) : data(user), left(nullptr), right(nullptr) {}

BinarySearchTree::BinarySearchTree() : root(nullptr) {}

BinarySearchTree::~BinarySearchTree() {
    destroyTree(root);
}

void BinarySearchTree::destroyTree(BSTNode* node) {
    if (node != nullptr) {
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }
}

void BinarySearchTree::insert(const User& user) {
    root = insertNode(root, user);
}

BSTNode* BinarySearchTree::insertNode(BSTNode* node, const User& user) {
    if (node == nullptr) {
        return new BSTNode(user);
    }
    
    if (user < node->data) {
        node->left = insertNode(node->left, user);
    } else if (user > node->data) {
        node->right = insertNode(node->right, user);
    }
    
    return node;
}

User* BinarySearchTree::search(int identification) {
    BSTNode* result = searchNode(root, identification);
    return result ? &(result->data) : nullptr;
}

BSTNode* BinarySearchTree::searchNode(BSTNode* node, int identification) {
    if (node == nullptr || node->data.getIdentification() == identification) {
        return node;
    }
    
    if (identification < node->data.getIdentification()) {
        return searchNode(node->left, identification);
    } else {
        return searchNode(node->right, identification);
    }
}

bool BinarySearchTree::remove(int identification) {
    int sizeBefore = getInOrder().size();
    root = deleteNode(root, identification);
    int sizeAfter = getInOrder().size();
    return sizeBefore > sizeAfter;
}

BSTNode* BinarySearchTree::deleteNode(BSTNode* node, int identification) {
    if (node == nullptr) {
        return node;
    }
    
    if (identification < node->data.getIdentification()) {
        node->left = deleteNode(node->left, identification);
    } else if (identification > node->data.getIdentification()) {
        node->right = deleteNode(node->right, identification);
    } else {
        if (node->left == nullptr) {
            BSTNode* temp = node->right;
            delete node;
            return temp;
        } else if (node->right == nullptr) {
            BSTNode* temp = node->left;
            delete node;
            return temp;
        }
        
        BSTNode* temp = findMin(node->right);
        node->data = temp->data;
        node->right = deleteNode(node->right, temp->data.getIdentification());
    }
    
    return node;
}

BSTNode* BinarySearchTree::findMin(BSTNode* node) {
    while (node->left != nullptr) {
        node = node->left;
    }
    return node;
}

std::vector<User> BinarySearchTree::getInOrder() {
    std::vector<User> users;
    inOrderTraversal(root, users);
    return users;
}

void BinarySearchTree::inOrderTraversal(BSTNode* node, std::vector<User>& users) {
    if (node != nullptr) {
        inOrderTraversal(node->left, users);
        users.push_back(node->data);
        inOrderTraversal(node->right, users);
    }
}

std::vector<User> BinarySearchTree::getPreOrder() {
    std::vector<User> users;
    preOrderTraversal(root, users);
    return users;
}

void BinarySearchTree::preOrderTraversal(BSTNode* node, std::vector<User>& users) {
    if (node != nullptr) {
        users.push_back(node->data);
        preOrderTraversal(node->left, users);
        preOrderTraversal(node->right, users);
    }
}

std::vector<User> BinarySearchTree::getPostOrder() {
    std::vector<User> users;
    postOrderTraversal(root, users);
    return users;
}

void BinarySearchTree::postOrderTraversal(BSTNode* node, std::vector<User>& users) {
    if (node != nullptr) {
        postOrderTraversal(node->left, users);
        postOrderTraversal(node->right, users);
        users.push_back(node->data);
    }
}

std::vector<User> BinarySearchTree::getUsersSortedByName() {
    std::vector<User> users = getInOrder();
    std::sort(users.begin(), users.end(), [](const User& a, const User& b) {
        return a.getName() < b.getName();
    });
    return users;
}

bool BinarySearchTree::isEmpty() {
    return root == nullptr;
}

void BinarySearchTree::clear() {
    destroyTree(root);
    root = nullptr;
}

BSTNode* BinarySearchTree::getRoot() const {
    return root;
}
