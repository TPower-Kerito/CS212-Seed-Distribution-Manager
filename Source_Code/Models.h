#ifndef MODELS_H
#define MODELS_H

#include <string>
using namespace std;

struct SeedBatch {
    int batchId;
    string seedName;
    int quantityKg;
    double pricePerKg;
};

struct SeedRequest {
    int requestId;
    string farmerName;
    int batchId;
    int requestedKg;
    string status;
};

struct DistributionRecord {
    int requestId;
    string farmerName;
    int batchId;
    int quantityKg;
};

#endif
