#ifndef TRANSACTIONSTACK_H
#define TRANSACTIONSTACK_H

#include <iostream>
#include "Models.h"

using namespace std;

const int STACK_MAX = 100;

class TransactionStack
{
private:
    DistributionRecord stackArr[STACK_MAX];
    int top;

public:
    TransactionStack()
    {
        top = -1;
    }

    bool isEmpty()
    {
        return top == -1;
    }

    bool isFull()
    {
        return top == STACK_MAX - 1;
    }

    int size()
    {
        return top + 1;
    }

    bool push(DistributionRecord rec)
    {
        if (isFull())
        {
            return false;
        }
        top++;
        stackArr[top] = rec;
        return true;
    }

    bool pop(DistributionRecord& rec)
    {
        if (isEmpty())
        {
            return false;
        }
        rec = stackArr[top];
        top--;
        return true;
    }

    DistributionRecord topRecord()
    {
        if (isEmpty())
        {
            DistributionRecord emptyRec;
            emptyRec.requestId = -1;
            emptyRec.batchId = -1;
            emptyRec.quantityKg = 0;
            return emptyRec;
        }
        return stackArr[top];
    }

    void display()
    {
        if (isEmpty())
        {
            cout << "No distribution history found." << endl;
            return;
        }

        cout << "*** Distribution History ***" << endl;
        int num = 1;
        for (int i = top; i >= 0; i--)
        {
            cout << "#" << num;
            if (i == top)
            {
                cout << " (Top)";
            }
            cout << " Req " << stackArr[i].requestId
                 << " - " << stackArr[i].farmerName
                 << " - Batch " << stackArr[i].batchId
                 << " (" << stackArr[i].quantityKg << " kg)" << endl;
            num++;
        }
    }
};

#endif
