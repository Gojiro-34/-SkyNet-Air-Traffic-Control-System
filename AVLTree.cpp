#include "AVLTree.h"
#include <iostream>
using namespace std;


AVLNode::AVLNode(Aircraft aircraft) {
    data = aircraft;
    left = nullptr;
    right = nullptr;
    height = 1;
}


AVLTree::AVLTree() {
    root = nullptr;
}


AVLTree::~AVLTree() {
    deleteTree(root);
}


int AVLTree::getHeight(AVLNode* node) {
    return (node == nullptr) ? 0 : node->height;
}


int AVLTree::getBalance(AVLNode* node) {
    return (node == nullptr) ? 0 : getHeight(node->left) - getHeight(node->right);
}


void AVLTree::updateHeight(AVLNode* node) {
    if (node != nullptr) {
        int leftHeight = getHeight(node->left);
        int rightHeight = getHeight(node->right);
        node->height = 1 + (leftHeight > rightHeight ? leftHeight : rightHeight);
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


AVLNode* AVLTree::insertHelper(AVLNode* node, Aircraft aircraft) {
    
    if (node == nullptr) {
        return new AVLNode(aircraft);
    }

    if (aircraft.timestamp < node->data.timestamp) {
        node->left = insertHelper(node->left, aircraft);
    }
    else if (aircraft.timestamp > node->data.timestamp) {
        node->right = insertHelper(node->right, aircraft);
    }
    else {
        return node; 
    }

    
    updateHeight(node);

    
    int balance = getBalance(node);

    
    if (balance > 1 && aircraft.timestamp < node->left->data.timestamp) {
        return rotateRight(node);
    }

    
    if (balance < -1 && aircraft.timestamp > node->right->data.timestamp) {
        return rotateLeft(node);
    }

    
    if (balance > 1 && aircraft.timestamp > node->left->data.timestamp) {
        node->left = rotateLeft(node->left);
        return rotateRight(node);
    }

    
    if (balance < -1 && aircraft.timestamp < node->right->data.timestamp) {
        node->right = rotateRight(node->right);
        return rotateLeft(node);
    }

    return node;
}


void AVLTree::inOrderHelper(AVLNode* node) {
    if (node != nullptr) {
        inOrderHelper(node->left);

        
        cout << "Flight: " << node->data.flightID
            << " | Status: " << node->data.status
            << " | Time: " << node->data.timestamp
            << " | From: " << node->data.origin
            << " | To: " << node->data.destination << endl;

        inOrderHelper(node->right);
    }
}


void AVLTree::deleteTree(AVLNode* node) {
    if (node != nullptr) {
        deleteTree(node->left);
        deleteTree(node->right);
        delete node;
    }
}


int AVLTree::countNodes(AVLNode* node) {
    if (node == nullptr) return 0;
    return 1 + countNodes(node->left) + countNodes(node->right);
}


void AVLTree::getAllHelper(AVLNode* node, Aircraft* arr, int& index) {
    if (node != nullptr) {
        getAllHelper(node->left, arr, index);
        arr[index++] = node->data;
        getAllHelper(node->right, arr, index);
    }
}


void AVLTree::insert(Aircraft aircraft) {
    root = insertHelper(root, aircraft);
}


void AVLTree::printInOrder() {
    if (root == nullptr) {
        cout << "No flight logs available." << endl;
        return;
    }
    cout << "\n========== Flight Log History (Chronological) ==========\n";
    inOrderHelper(root);
    cout << "========================================================\n";
}


bool AVLTree::isEmpty() {
    return root == nullptr;
}


int AVLTree::getCount() {
    return countNodes(root);
}


void AVLTree::getAllLogs(Aircraft* arr, int& count) {
    count = 0;
    getAllHelper(root, arr, count);
}