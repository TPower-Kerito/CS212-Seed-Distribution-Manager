#ifndef REQUESTQUEUE_H
#define REQUESTQUEUE_H

#include <iostream>
#include "Models.h"

using namespace std;

#define QUEUE_CAP 100

class RequestQueue
{
private:
    SeedRequest queueArr[QUEUE_CAP];
    int frontIdx;
    int rearIdx;
    int len;

public:
    RequestQueue()
    {
        frontIdx = 0;
        rearIdx = -1;
        len = 0;
    }

    bool isEmpty()
    {
        if (len == 0)
            return true;
        else
            return false;
    }

    bool isFull()
    {
        if (len == QUEUE_CAP)
            return true;
        else
            return false;
    }

    int size()
    {
        return len;
    }

    bool enqueue(SeedRequest req)
    {
        if (isFull())
        {
            return false;
        }
        rearIdx = (rearIdx + 1) % QUEUE_CAP;
        queueArr[rearIdx] = req;
        len++;
        return true;
    }

    bool dequeue(SeedRequest& req)
    {
        if (isEmpty())
        {
            return false;
        }
        req = queueArr[frontIdx];
        frontIdx = (frontIdx + 1) % QUEUE_CAP;
        len--;
        return true;
    }

    SeedRequest peek()
    {
        if (isEmpty())
        {
            SeedRequest emptyReq;
            emptyReq.requestId = -1;
            emptyReq.batchId = -1;
            emptyReq.requestedKg = 0;
            return emptyReq;
        }
        return queueArr[frontIdx];
    }

    SeedRequest getRear()
    {
        if (isEmpty())
        {
            SeedRequest emptyReq;
            emptyReq.requestId = -1;
            emptyReq.batchId = -1;
            emptyReq.requestedKg = 0;
            return emptyReq;
        }
        return queueArr[rearIdx];
    }

    void display()
    {
        if (isEmpty())
        {
            cout << "No pending requests in queue." << endl;
            return;
        }

        cout << "=== Pending Requests ===" << endl;
        for (int i = 0; i < len; i++)
        {
            int pos = (frontIdx + i) % QUEUE_CAP;
            cout << (i + 1) << ") Req #" << queueArr[pos].requestId
                 << " - " << queueArr[pos].farmerName
                 << " (Batch " << queueArr[pos].batchId
                 << ", " << queueArr[pos].requestedKg << " kg)"
                 << " [" << queueArr[pos].status << "]" << endl;
        }
    }
};

#endif
