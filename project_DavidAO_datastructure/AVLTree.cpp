#include "AVLTree.h"

AVLNode::AVLNode(const User& user) : data(user), left(nullptr), right(nullptr), height(1) {}

AVLTree::AVLTree() : root(nullptr) {}

AVLTree::~AVLTree() {
    destroyTree(root);
}

void AVLTree::destroyTree(AVLNode* node) {
    if (node != nullptr) {
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }
}

int AVLTree::getHeight(AVLNode* node) {
    if (node == nullptr) {
        return 0;
    }
    return node->height;
}

int AVLTree::getBalanceFactor(AVLNode* node) {
    if (node == nullptr) {
        return 0;
    }
    return getHeight(node->left) - getHeight(node->right);
}

void AVLTree::updateHeight(AVLNode* node) {
    if (node != nullptr) {
        node->height = 1 + std::max(getHeight(node->left), getHeight(node->right));
    }
}

AVLNode* AVLTree::rotateRight(AVLNode* y) {
    AVLNode* x = y->left;
    AVLNode* T2 = x->right;
    
    x->right = y;
    y->left = T2;
    
    updateHeight(y);
    updateHeight(x);
    
    return x;
}

AVLNode* AVLTree::rotateLeft(AVLNode* x) {
    AVLNode* y = x->right;
    AVLNode* T2 = y->left;
    
    y->left = x;
    x->right = T2;
    
    updateHeight(x);
    updateHeight(y);
    
    return y;
}

void AVLTree::insert(const User& user) {
    root = insertNode(root, user);
}

AVLNode* AVLTree::insertNode(AVLNode* node, const User& user) {
    if (node == nullptr) {
        return new AVLNode(user);
    }
    
    if (user < node->data) {
        node->left = insertNode(node->left, user);
    } else if (user > node->data) {
        node->right = insertNode(node->right, user);
    } else {
        return node;
    }
    
    updateHeight(node);
    
    int balance = getBalanceFactor(node);
    
    if (balance > 1 && user < node->left->data) {
        return rotateRight(node);
    }
    
    if (balance < -1 && user > node->right->data) {
        return rotateLeft(node);
    }
    
    if (balance > 1 && user > node->left->data) {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }
    
    if (balance < -1 && user < node->right->data) {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }
    
    return node;
}

User* AVLTree::search(int identification) {
    AVLNode* result = searchNode(root, identification);
    return result ? &(result->data) : nullptr;
}

AVLNode* AVLTree::searchNode(AVLNode* node, int identification) {
    if (node == nullptr || node->data.getIdentification() == identification) {
        return node;
    }
    
    if (identification < node->data.getIdentification()) {
        return searchNode(node->left, identification);
    } else {
        return searchNode(node->right, identification);
    }
}

bool AVLTree::remove(int identification) {
    int sizeBefore = getInOrder().size();
    root = deleteNode(root, identification);
    int sizeAfter = getInOrder().size();
    return sizeBefore > sizeAfter;
}

AVLNode* AVLTree::deleteNode(AVLNode* node, int identification) {
    if (node == nullptr) {
        return node;
    }
    
    if (identification < node->data.getIdentification()) {
        node->left = deleteNode(node->left, identification);
    } else if (identification > node->data.getIdentification()) {
        node->right = deleteNode(node->right, identification);
    } else {
        if (node->left == nullptr || node->right == nullptr) {
            AVLNode* temp = node->left ? node->left : node->right;
            
            if (temp == nullptr) {
                temp = node;
                node = nullptr;
            } else {
                *node = *temp;
            }
            delete temp;
        } else {
            AVLNode* temp = findMin(node->right);
            node->data = temp->data;
            node->right = deleteNode(node->right, temp->data.getIdentification());
        }
    }
    
    if (node == nullptr) {
        return node;
    }
    
    updateHeight(node);
    
    int balance = getBalanceFactor(node);
    
    if (balance > 1 && getBalanceFactor(node->left) >= 0) {
        return rotateRight(node);
    }
    
    if (balance > 1 && getBalanceFactor(node->left) < 0) {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }
    
    if (balance < -1 && getBalanceFactor(node->right) <= 0) {
        return rotateLeft(node);
    }
    
    if (balance < -1 && getBalanceFactor(node->right) > 0) {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }
    
    return node;
}

AVLNode* AVLTree::findMin(AVLNode* node) {
    while (node->left != nullptr) {
        node = node->left;
    }
    return node;
}

std::vector<User> AVLTree::getInOrder() {
    std::vector<User> users;
    inOrderTraversal(root, users);
    return users;
}

void AVLTree::inOrderTraversal(AVLNode* node, std::vector<User>& users) {
    if (node != nullptr) {
        inOrderTraversal(node->left, users);
        users.push_back(node->data);
        inOrderTraversal(node->right, users);
    }
}

std::vector<User> AVLTree::getPreOrder() {
    std::vector<User> users;
    preOrderTraversal(root, users);
    return users;
}

void AVLTree::preOrderTraversal(AVLNode* node, std::vector<User>& users) {
    if (node != nullptr) {
        users.push_back(node->data);
        preOrderTraversal(node->left, users);
        preOrderTraversal(node->right, users);
    }
}

std::vector<User> AVLTree::getPostOrder() {
    std::vector<User> users;
    postOrderTraversal(root, users);
    return users;
}

void AVLTree::postOrderTraversal(AVLNode* node, std::vector<User>& users) {
    if (node != nullptr) {
        postOrderTraversal(node->left, users);
        postOrderTraversal(node->right, users);
        users.push_back(node->data);
    }
}

std::vector<User> AVLTree::getUsersSortedByName() {
    std::vector<User> users = getInOrder();
    std::sort(users.begin(), users.end(), [](const User& a, const User& b) {
        return a.getName() < b.getName();
    });
    return users;
}

bool AVLTree::isEmpty() {
    return root == nullptr;
}

void AVLTree::clear() {
    destroyTree(root);
    root = nullptr;
}

AVLNode* AVLTree::getRoot() const {
    return root;
}
