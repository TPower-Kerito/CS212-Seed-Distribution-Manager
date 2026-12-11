#include <iostream>
#include <string>
#include "Models.h"
#include "SeedList.h"
#include "SeedSort.h"
#include "RequestQueue.h"
#include "RequestBST.h"
#include "TransactionStack.h"

using namespace std;

int readInt(string prompt) {
    int val = 0;
    while (true) {
        cout << prompt;
        if (cin >> val) {
            cin.ignore(1000, '\n');
            return val;
        }
        if (cin.eof()) {
            return -1;
        }
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input. Please enter a whole number." << endl;
    }
}

double readDouble(string prompt) {
    double val = 0.0;
    while (true) {
        cout << prompt;
        if (cin >> val) {
            cin.ignore(1000, '\n');
            return val;
        }
        if (cin.eof()) {
            return -1.0;
        }
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input. Please enter a valid number." << endl;
    }
}

string readLine(string prompt) {
    string text = "";
    while (true) {
        cout << prompt;
        if (!getline(cin, text)) {
            return "";
        }
        if (text.length() == 0) {
            cout << "Input cannot be empty. Please try again." << endl;
        } else {
            return text;
        }
    }
}

void preloadSeedBatches(SeedList& inventory) {
    SeedBatch b1 = {101, "Wheat (Giza 171)", 500, 32.5};
    SeedBatch b2 = {102, "Corn (Hybrid 10)", 200, 55.0};
    SeedBatch b3 = {103, "Egyptian Clover (Berseem)", 800, 45.0};
    SeedBatch b4 = {104, "Rice (Sakha 108)", 350, 38.5};

    inventory.insertBatch(b1);
    inventory.insertBatch(b2);
    inventory.insertBatch(b3);
    inventory.insertBatch(b4);
}

void seedInventoryMenu(SeedList& inventory) {
    int choice = -1;
    while (choice != 0 && cin) {
        cout << "\n--- Seed Inventory Menu ---" << endl;
        cout << "1. Add Seed Batch" << endl;
        cout << "2. Update Seed Batch" << endl;
        cout << "3. Delete Seed Batch" << endl;
        cout << "4. Search Seed Batch" << endl;
        cout << "5. Display All Batches" << endl;
        cout << "6. Sort Batches by Quantity" << endl;
        cout << "0. Back to Main Menu" << endl;

        choice = readInt("Enter inventory option: ");
        if (!cin) {
            break;
        }

        switch (choice) {
            case 1: {
                SeedBatch batch;
                batch.batchId = readInt("Enter Batch ID: ");
                if (batch.batchId <= 0) {
                    cout << "Error: Batch ID must be greater than 0." << endl;
                    break;
                }
                if (inventory.searchBatch(batch.batchId) != NULL) {
                    cout << "Error: Batch ID " << batch.batchId << " already exists." << endl;
                    break;
                }

                batch.seedName = readLine("Enter Seed Name: ");
                if (!cin) {
                    break;
                }

                batch.quantityKg = readInt("Enter Quantity (kg): ");
                if (batch.quantityKg < 0) {
                    cout << "Error: Quantity cannot be negative." << endl;
                    break;
                }

                batch.pricePerKg = readDouble("Enter Price per kg (EGP): ");
                if (batch.pricePerKg < 0.0) {
                    cout << "Error: Price cannot be negative." << endl;
                    break;
                }

                if (inventory.insertBatch(batch)) {
                    cout << "Seed batch " << batch.batchId << " added." << endl;
                } else {
                    cout << "Error: Could not add seed batch." << endl;
                }
                break;
            }

            case 2: {
                int id = readInt("Enter Batch ID to update: ");
                if (inventory.searchBatch(id) == NULL) {
                    cout << "Batch ID " << id << " not found." << endl;
                    break;
                }

                int newQty = readInt("Enter New Quantity (kg): ");
                if (newQty < 0) {
                    cout << "Error: Quantity cannot be negative." << endl;
                    break;
                }

                double newPrice = readDouble("Enter New Price per kg (EGP): ");
                if (newPrice < 0.0) {
                    cout << "Error: Price cannot be negative." << endl;
                    break;
                }

                if (inventory.updateBatch(id, newQty, newPrice)) {
                    cout << "Batch ID " << id << " updated." << endl;
                } else {
                    cout << "Error: Could not update batch." << endl;
                }
                break;
            }

            case 3: {
                int id = readInt("Enter Batch ID to delete: ");
                if (inventory.deleteBatch(id)) {
                    cout << "Batch ID " << id << " deleted." << endl;
                } else {
                    cout << "Batch ID " << id << " not found." << endl;
                }
                break;
            }

            case 4: {
                int id = readInt("Enter Batch ID to search: ");
                SeedBatch* found = inventory.searchBatch(id);
                if (found != NULL) {
                    cout << "Found -> [" << found->batchId << "] "
                         << found->seedName << " - "
                         << found->quantityKg << " kg - "
                         << found->pricePerKg << " EGP/kg" << endl;
                } else {
                    cout << "Batch ID " << id << " not found." << endl;
                }
                break;
            }

            case 5:
                inventory.displayAll();
                break;

            case 6: {
                if (inventory.isEmpty()) {
                    cout << "No seed batches in inventory." << endl;
                    break;
                }
                SeedBatch arr[100];
                int n = inventory.copyToArray(arr, 100);
                insertionSortByQty(arr, n);

                cout << "\n-- Seed Inventory (Sorted by Quantity) --" << endl;
                for (int i = 0; i < n; i++) {
                    cout << "[" << arr[i].batchId << "] "
                         << arr[i].seedName << " - "
                         << arr[i].quantityKg << " kg - "
                         << arr[i].pricePerKg << " EGP/kg" << endl;
                }
                break;
            }

            case 0:
                cout << "Returning to main menu..." << endl;
                break;

            default:
                cout << "Invalid option. Please choose 0-6." << endl;
                break;
        }
    }
}

void submitFarmerRequest(RequestQueue& requestQueue, RequestBST& requestBST) {
    if (requestQueue.isFull()) {
        cout << "Error: Request queue is full. Process pending requests first." << endl;
        return;
    }

    SeedRequest req;
    req.requestId = readInt("Enter Request ID: ");
    if (req.requestId <= 0) {
        cout << "Error: Request ID must be greater than 0." << endl;
        return;
    }
    if (requestBST.search(req.requestId) != nullptr) {
        cout << "Error: Request ID " << req.requestId << " already exists." << endl;
        return;
    }

    req.farmerName = readLine("Enter Farmer Name: ");
    if (!cin) {
        return;
    }

    req.batchId = readInt("Enter Seed Batch ID: ");
    if (req.batchId <= 0) {
        cout << "Error: Batch ID must be greater than 0." << endl;
        return;
    }

    req.requestedKg = readInt("Enter Requested Quantity (kg): ");
    if (req.requestedKg <= 0) {
        cout << "Error: Requested quantity must be greater than 0." << endl;
        return;
    }

    req.status = "Pending";
    requestQueue.enqueue(req);
    requestBST.insert(req);
    cout << "Request #" << req.requestId << " submitted and queued (Status: Pending)." << endl;
}

void processNextRequest(SeedList& inventory, RequestQueue& requestQueue,
                        RequestBST& requestBST, TransactionStack& history) {
    SeedRequest req;
    if (!requestQueue.dequeue(req)) {
        cout << "No pending requests in queue to process." << endl;
        return;
    }

    cout << "Processing Req #" << req.requestId
         << " (" << req.farmerName
         << ", Batch " << req.batchId
         << ", " << req.requestedKg << " kg)..." << endl;

    SeedBatch* batch = inventory.searchBatch(req.batchId);
    if (batch == NULL) {
        requestBST.updateStatus(req.requestId, "Rejected");
        cout << "Request #" << req.requestId << " REJECTED: Seed Batch "
             << req.batchId << " does not exist." << endl;
        return;
    }

    if (batch->quantityKg < req.requestedKg) {
        requestBST.updateStatus(req.requestId, "Rejected");
        cout << "Request #" << req.requestId << " REJECTED: Insufficient stock for "
             << batch->seedName << " (Available: " << batch->quantityKg
             << " kg, Requested: " << req.requestedKg << " kg)." << endl;
        return;
    }

    batch->quantityKg -= req.requestedKg;
    requestBST.updateStatus(req.requestId, "Approved");

    DistributionRecord rec;
    rec.requestId = req.requestId;
    rec.farmerName = req.farmerName;
    rec.batchId = req.batchId;
    rec.quantityKg = req.requestedKg;

    if (!history.push(rec)) {
        cout << "Warning: Distribution history stack is full; record not logged." << endl;
    }

    cout << "Request #" << req.requestId << " APPROVED. Deducted "
         << req.requestedKg << " kg from " << batch->seedName
         << " (Remaining: " << batch->quantityKg << " kg)." << endl;
}

void undoLastDistribution(SeedList& inventory, RequestBST& requestBST,
                          TransactionStack& history) {
    DistributionRecord rec;
    if (!history.pop(rec)) {
        cout << "No distribution history to undo." << endl;
        return;
    }

    cout << "Undoing distribution for Req #" << rec.requestId
         << " (" << rec.farmerName
         << ", Batch " << rec.batchId
         << ", " << rec.quantityKg << " kg)..." << endl;

    SeedBatch* batch = inventory.searchBatch(rec.batchId);
    if (batch != NULL) {
        batch->quantityKg += rec.quantityKg;
        cout << "Restored " << rec.quantityKg << " kg to " << batch->seedName
             << " (New Stock: " << batch->quantityKg << " kg)." << endl;
    } else {
        cout << "Note: Batch " << rec.batchId
             << " was deleted from inventory; stock could not be restored." << endl;
    }

    if (requestBST.updateStatus(rec.requestId, "Reversed")) {
        cout << "Request #" << rec.requestId << " status updated to Reversed." << endl;
    } else {
        cout << "Note: Request #" << rec.requestId
             << " was not found in BST (already deleted)." << endl;
    }
}

void viewPendingQueue(RequestQueue& requestQueue) {
    requestQueue.display();
    cout << "Queue Size: " << requestQueue.size() << endl;

    if (!requestQueue.isEmpty()) {
        SeedRequest frontReq = requestQueue.peek();
        SeedRequest rearReq = requestQueue.getRear();
        cout << "Front: Req #" << frontReq.requestId
             << " (" << frontReq.farmerName << ", " << frontReq.requestedKg << " kg)" << endl;
        cout << "Rear : Req #" << rearReq.requestId
             << " (" << rearReq.farmerName << ", " << rearReq.requestedKg << " kg)" << endl;
    }
}

void viewTransactionStack(TransactionStack& history) {
    history.display();
    cout << "Stack Size: " << history.size() << endl;

    if (!history.isEmpty()) {
        DistributionRecord topRec = history.topRecord();
        cout << "Top: Req #" << topRec.requestId
             << " - " << topRec.farmerName
             << " (Batch " << topRec.batchId << ", " << topRec.quantityKg << " kg)" << endl;
    }
}

int main() {
    SeedList inventory;
    RequestQueue requestQueue;
    RequestBST requestBST;
    TransactionStack history;

    preloadSeedBatches(inventory);

    cout << "===== Seed Distribution Manager (CS212 - Team 141) =====" << endl;
    cout << "Loaded " << inventory.size() << " initial seed batches." << endl;

    int choice = -1;
    while (choice != 0 && cin) {
        cout << "\n===== Main Menu =====" << endl;
        cout << "1. Seed Inventory Menu" << endl;
        cout << "2. Submit Farmer Request" << endl;
        cout << "3. Process Next Request (FIFO)" << endl;
        cout << "4. Undo Last Distribution (LIFO)" << endl;
        cout << "5. View Pending Queue" << endl;
        cout << "6. Search Request (BST)" << endl;
        cout << "7. Delete Request (BST)" << endl;
        cout << "8. Display All Requests (Inorder & Preorder)" << endl;
        cout << "9. View Distribution History Stack" << endl;
        cout << "0. Exit" << endl;

        choice = readInt("Enter your choice: ");
        if (!cin) {
            break;
        }

        switch (choice) {
            case 1:
                seedInventoryMenu(inventory);
                break;

            case 2:
                submitFarmerRequest(requestQueue, requestBST);
                break;

            case 3:
                processNextRequest(inventory, requestQueue, requestBST, history);
                break;

            case 4:
                undoLastDistribution(inventory, requestBST, history);
                break;

            case 5:
                viewPendingQueue(requestQueue);
                break;

            case 6: {
                int id = readInt("Enter Request ID to search: ");
                SeedRequest* found = requestBST.search(id);
                if (found != nullptr) {
                    cout << "Found -> Req #" << found->requestId
                         << ", Farmer: " << found->farmerName
                         << ", Batch: " << found->batchId
                         << ", Qty: " << found->requestedKg << " kg"
                         << ", Status: " << found->status << endl;
                } else {
                    cout << "Request ID " << id << " not found in BST." << endl;
                }
                break;
            }

            case 7: {
                int id = readInt("Enter Request ID to delete from BST: ");
                if (requestBST.remove(id)) {
                    cout << "Request #" << id << " deleted from BST." << endl;
                } else {
                    cout << "Request ID " << id << " not found in BST." << endl;
                }
                break;
            }

            case 8:
                cout << "Total Requests in BST: " << requestBST.size() << endl;
                if (requestBST.isEmpty()) {
                    cout << "No requests in BST." << endl;
                } else {
                    requestBST.displayInorder();
                    requestBST.displayPreorder();
                }
                break;

            case 9:
                viewTransactionStack(history);
                break;

            case 0:
                cout << "Exiting Seed Distribution Manager. Goodbye!" << endl;
                break;

            default:
                cout << "Invalid choice. Please enter 0-9." << endl;
                break;
        }
    }

    return 0;
}
