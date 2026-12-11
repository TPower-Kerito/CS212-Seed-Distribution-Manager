# Agricultural Seed Distribution Manager

CS212 - Data Structures Project (Fall 2026-2027)
Misr University for Science and Technology (MUST) - College of Information Technology
Practical Section: Tuesday 3:00 PM - 5:00 PM | CRN 7193 | Team 141

## Team 141
1. Omar Abdul Nabi Ali Ahmed Ali (200067858) - Seed Inventory Linked List (`SeedList.h`)
2. Shahd Rashad Saad Abdulaziz (200068381) - Circular Request Queue (`RequestQueue.h`)
3. Ziad Hesham Basiouny Ali shawat (200069063) - Request Binary Search Tree (`RequestBST.h`)
4. Anas Mustafa Moawad Ibrahim Saleh (200069154) - Team Leader, Shared Models & Main Menu (`Models.h`, `main.cpp`)
5. Mostafa Moemen Ezz Eldin Ahmed Mohamed (200071372) - Transaction Stack, Undo & Insertion Sort (`TransactionStack.h`, `SeedSort.h`)
6. Yousef Alaa Eldin Elsayed Soltan (200088187) - Testing, Screenshots & Documentation

## Project Files
- `Source_Code/` - C++ source files (`Models.h`, `SeedList.h`, `SeedSort.h`, `RequestQueue.h`, `RequestBST.h`, `TransactionStack.h`, and `main.cpp`)
- `Report/` - Project report in Word (`.docx`) and PDF (`.pdf`) formats
- `Screenshots/` - Console screenshots covering inventory, queue, undo stack, BST, and edge cases
- `Tests/` - Test cases table (`test_cases.md`), sample input, and recorded interactive output

## How to Compile and Run
Open a terminal in the `CS212_SeedDistributionManager` folder and compile with `g++`:

```bash
g++ Source_Code/main.cpp -o main
./main
```

On Windows PowerShell or Command Prompt:

```bat
g++ Source_Code/main.cpp -o main.exe
.\main.exe
```

You can also open `Source_Code/main.cpp` and the `.h` headers in a Visual Studio C++ console project and run it directly.

## What the Program Does
- Manages Egyptian seed batches (prices in EGP/kg) in a singly linked list with add, update, delete, search, display, and Insertion Sort by quantity.
- Queues farmer seed requests in a circular array queue so they are processed in first-in, first-out (FIFO) order.
- Indexes all requests in a Binary Search Tree by Request ID for searching, deletion (0, 1, or 2 children), and Inorder/Preorder display.
- Logs approved distributions in an array stack so the most recent distribution can be undone (LIFO), restoring batch stock and marking the request as `Reversed`.
