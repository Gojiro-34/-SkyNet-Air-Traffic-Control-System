#ifndef AVLTREE_H
#define AVLTREE_H

#include "Aircraft.h"


struct AVLNode {
    Aircraft data;
    AVLNode* left;
    AVLNode* right;
    int height;

    AVLNode(Aircraft aircraft);
};


class AVLTree {
private:
    AVLNode* root;

    
    int getHeight(AVLNode* node);
    int getBalance(AVLNode* node);
    void updateHeight(AVLNode* node);

    
    AVLNode* rotateRight(AVLNode* y);
    AVLNode* rotateLeft(AVLNode* x);

    
    AVLNode* insertHelper(AVLNode* node, Aircraft aircraft);
    void inOrderHelper(AVLNode* node);
    void deleteTree(AVLNode* node);
    int countNodes(AVLNode* node);
    void getAllHelper(AVLNode* node, Aircraft* arr, int& index);
    void printInOrderHelper(AVLNode* node);
    int getCountHelper(AVLNode* node);
    void getAllLogsHelper(AVLNode* node, Aircraft* arr, int& index);

public:
    AVLTree();
    ~AVLTree();

    
    void insert(Aircraft aircraft);
    void printInOrder();
    bool isEmpty();
    int getCount();
    void getAllLogs(Aircraft* arr, int& count);
};

#endif