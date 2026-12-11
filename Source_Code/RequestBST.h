#ifndef REQUESTBST_H
#define REQUESTBST_H

#include <iostream>
#include "Models.h"

using namespace std;

struct BSTNode {
    SeedRequest data;
    BSTNode* left;
    BSTNode* right;

    BSTNode(SeedRequest r) {
        data = r;
        left = nullptr;
        right = nullptr;
    }
};

class RequestBST {
private:
    BSTNode* root;
    int count;

    BSTNode* insertNode(BSTNode* node, SeedRequest req) {
        if (node == nullptr) {
            return new BSTNode(req);
        }

        if (req.requestId < node->data.requestId) {
            node->left = insertNode(node->left, req);
        } else if (req.requestId > node->data.requestId) {
            node->right = insertNode(node->right, req);
        }
        return node;
    }

    BSTNode* searchNode(BSTNode* node, int id) {
        if (node == nullptr || node->data.requestId == id) {
            return node;
        }
        if (id < node->data.requestId) {
            return searchNode(node->left, id);
        }
        return searchNode(node->right, id);
    }

    BSTNode* getSuccessor(BSTNode* curr) {
        curr = curr->right;
        while (curr != nullptr && curr->left != nullptr) {
            curr = curr->left;
        }
        return curr;
    }

    BSTNode* delNode(BSTNode* node, int id) {
        if (node == nullptr) {
            return nullptr;
        }

        if (id < node->data.requestId) {
            node->left = delNode(node->left, id);
        } else if (id > node->data.requestId) {
            node->right = delNode(node->right, id);
        } else {
            if (node->left == nullptr) {
                BSTNode* temp = node->right;
                delete node;
                return temp;
            }
            if (node->right == nullptr) {
                BSTNode* temp = node->left;
                delete node;
                return temp;
            }
            BSTNode* succ = getSuccessor(node);
            node->data = succ->data;
            node->right = delNode(node->right, succ->data.requestId);
        }
        return node;
    }

    void printRequest(SeedRequest r) {
        cout << "  Req #" << r.requestId
             << ", Farmer: " << r.farmerName
             << ", Batch: " << r.batchId
             << ", Qty: " << r.requestedKg << " kg"
             << ", Status: " << r.status << endl;
    }

    void inorder(BSTNode* node) {
        if (node == nullptr) {
            return;
        }
        inorder(node->left);
        printRequest(node->data);
        inorder(node->right);
    }

    void preorder(BSTNode* node) {
        if (node == nullptr) {
            return;
        }
        printRequest(node->data);
        preorder(node->left);
        preorder(node->right);
    }

    void destroyTree(BSTNode* node) {
        if (node == nullptr) {
            return;
        }
        destroyTree(node->left);
        destroyTree(node->right);
        delete node;
    }

public:
    RequestBST() {
        root = nullptr;
        count = 0;
    }

    ~RequestBST() {
        destroyTree(root);
        root = nullptr;
        count = 0;
    }

    bool insert(SeedRequest req) {
        if (search(req.requestId) != nullptr) {
            return false;
        }
        root = insertNode(root, req);
        count++;
        return true;
    }

    SeedRequest* search(int id) {
        BSTNode* found = searchNode(root, id);
        if (found == nullptr) {
            return nullptr;
        }
        return &(found->data);
    }

    bool remove(int id) {
        if (search(id) == nullptr) {
            return false;
        }
        root = delNode(root, id);
        count--;
        return true;
    }

    bool updateStatus(int id, string newStatus) {
        BSTNode* found = searchNode(root, id);
        if (found == nullptr) {
            return false;
        }
        found->data.status = newStatus;
        return true;
    }

    void displayInorder() {
        if (root == nullptr) {
            cout << "No requests in BST." << endl;
            return;
        }
        cout << "Inorder:" << endl;
        inorder(root);
    }

    void displayPreorder() {
        if (root == nullptr) {
            cout << "No requests in BST." << endl;
            return;
        }
        cout << "Preorder:" << endl;
        preorder(root);
    }

    bool isEmpty() {
        return root == nullptr;
    }

    int size() {
        return count;
    }
};

#endif
