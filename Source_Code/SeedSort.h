#ifndef SEEDSORT_H
#define SEEDSORT_H

#include "Models.h"

void insertionSortByQty(SeedBatch arr[], int n)
{
    for (int i = 1; i < n; ++i)
    {
        SeedBatch key = arr[i];
        int j = i - 1;

        while (j >= 0 && (arr[j].quantityKg > key.quantityKg ||
               (arr[j].quantityKg == key.quantityKg && arr[j].batchId > key.batchId)))
        {
            arr[j + 1] = arr[j];
            j = j - 1;
        }
        arr[j + 1] = key;
    }
}

#endif
