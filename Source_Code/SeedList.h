#ifndef SEEDLIST_H
#define SEEDLIST_H

#include <iostream>
#include "Models.h"

using namespace std;

struct BatchNode {
    SeedBatch data;
    BatchNode *next;
};

class SeedList {
private:
    BatchNode *head;
    int count;

public:
    SeedList() {
        head = NULL;
        count = 0;
    }

    ~SeedList() {
        BatchNode *p = head;
        while (p != NULL) {
            BatchNode *nxt = p->next;
            delete p;
            p = nxt;
        }
        head = NULL;
        count = 0;
    }

    bool insertBatch(SeedBatch b) {
        if (searchBatch(b.batchId) != NULL) return false;

        BatchNode *newNode = new BatchNode;
        newNode->data = b;
        newNode->next = NULL;

        if (head == NULL) {
            head = newNode;
        } else {
            BatchNode *temp = head;
            while (temp->next != NULL) {
                temp = temp->next;
            }
            temp->next = newNode;
        }

        count++;
        return true;
    }

    bool deleteBatch(int batchId) {
        if (head == NULL) return false;

        if (head->data.batchId == batchId) {
            BatchNode *del = head;
            head = head->next;
            delete del;
            count--;
            return true;
        }

        BatchNode *prev = head;
        BatchNode *curr = head->next;
        while (curr != NULL) {
            if (curr->data.batchId == batchId) {
                prev->next = curr->next;
                delete curr;
                count--;
                return true;
            }
            prev = curr;
            curr = curr->next;
        }
        return false;
    }

    SeedBatch *searchBatch(int batchId) {
        BatchNode *p = head;
        while (p != NULL) {
            if (p->data.batchId == batchId) return &(p->data);
            p = p->next;
        }
        return NULL;
    }

    bool updateBatch(int batchId, int newQty, double newPrice) {
        SeedBatch *target = searchBatch(batchId);
        if (target == NULL) return false;
        target->quantityKg = newQty;
        target->pricePerKg = newPrice;
        return true;
    }

    int copyToArray(SeedBatch arr[], int maxLen) {
        int n = 0;
        BatchNode *p = head;
        while (p != NULL && n < maxLen) {
            arr[n] = p->data;
            n++;
            p = p->next;
        }
        return n;
    }

    void displayAll() {
        if (head == NULL) {
            cout << "No seed batches in inventory.\n";
            return;
        }

        cout << "\n-- Seed Inventory (" << count << " batches) --\n";
        BatchNode *p = head;
        while (p != NULL) {
            cout << "[" << p->data.batchId << "] "
                 << p->data.seedName << " - "
                 << p->data.quantityKg << " kg - "
                 << p->data.pricePerKg << " EGP/kg" << endl;
            p = p->next;
        }
    }

    bool isEmpty() {
        return head == NULL;
    }

    int size() {
        return count;
    }
};

#endif
