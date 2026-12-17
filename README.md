# Muhammad-Tayyab-F24-0963-
#DSA Assignment 3 — Food Delivery Order Management System

**University of Haripur | Department of Information Technology**  
Data Structures and Algorithms (Post-Midterm) — **ASSIGNMENT 3**

| Field | Details |
| :--- | :--- |
| **Student Name** | Muhammad Tayyab |
| **Roll Number** | F24-0963 |
| **Class / Section** | BSDS (A) |
| **Assignment** | ASSIGNMENT 3 (10 Marks) |
| **Assigned System** | Food Delivery Order Management (`U = 3`) |
| **Language** | C++ (custom implementations; no STL containers or pre-built DSA algorithms) |
| **Source File** | `Source_Code/Assignment3.cpp` |

---

## Project Description

This project is a menu-driven C++ application simulating a **Food Delivery Order Management System** personalized to university roll number **`F24-0963`** (`RR = 63`, `T = 6`, `U = 3`). Every run automatically retrieves the live system date and time via `<ctime>` for the mandatory startup banner.

Only allowed standard headers (`<iostream>`, `<string>`, and `<ctime>`) are used—no STL containers (`std::queue`, `std::deque`, `std::priority_queue`, `std::list`, `std::map`, `std::set`, `std::unordered_map`) or built-in sorting/searching functions are used anywhere in the implementation.

### Personalized Parameters (`F24-0963`)

- **RR / T / U:** `63` / `6` / `3`
- **Assigned System (`U = 3`):** Food Delivery Order Management
- **Number of Records (`N`):** `8 + (63 mod 5) = 11` (`6301` to `6311`; Record 1 is `Muhammad Tayyab`)
- **Priority Formula:** `((k * (U + 2) + T) mod 3) + 1 = ((5k + 6) mod 3) + 1` (`1` = Highest, `2` = Medium, `3` = Normal)
- **VIP Record ID:** `6399` (Priority `1`)
- **Existing `SearchID`:** `63` + `((63 mod 11) + 1)` = `6309`
- **`MissingID`:** `6300`

---

## Implemented Data Structures & Operations

1. **Part 1 — Queue Using a Singly Linked List (`LinkedQueue`)**
   - Operations: `enqueue()`, `dequeue()`, `front()`, `rear()`, `isEmpty()`, `size()`, `clear()`, `display()`
   - Enqueues all 11 orders in FIFO order, dequeues the first 3 records one by one (showing front, rear, and queue size after each), drains the remaining records, and demonstrates empty-queue underflow handling.

2. **Part 2 — Priority Queue Using a Sorted Singly Linked List (`PriorityQueue`)**
   - Operations: `insert()`, `removeHighest()`, `peek()`, `isEmpty()`, `size()`, `clear()`, `display()`
   - Maintains ascending priority (`1` before `2` before `3`), displaying the list after every insertion.
   - Equal-priority tie-breaking uses `<` at head check and `<=` during traversal to preserve FIFO arrival order within each tier.
   - Serving order: `6303 -> 6306 -> 6309 -> 6302 -> 6305 -> 6308 -> 6311 -> 6301 -> 6304 -> 6307 -> 6310`

3. **Part 3 — Deque Using a Doubly Linked List (`Deque`)**
   - Operations: `insertFront()`, `insertRear()`, `deleteFront()`, `deleteRear()`, `isEmpty()`, `size()`, `clear()`, `display()`
   - Inserts all 11 original orders at the rear, inserts VIP order `6399` at the front, removes the most recently arrived original order (`6311`) from the rear, and removes from the front to demonstrate both ends in `O(1)` time.

4. **Part 4 — Array Sorting & Searching**
   - Operations: `linearSearch()`, `selectionSortById()`, `isSortedById()`, `binarySearch()`
   - Runs Linear Search on `6309` (found, 9 comparisons) and `6300` (not found, 11 comparisons).
   - Manually sorts the array ascending by Record ID with Selection Sort, then runs Binary Search printing `low`, `mid`, `high`, and `arr[mid].id` on every iteration (`6309`: found in 2 comparisons; `6300`: not found in 3 comparisons).

---

## Compilation & Execution

**Windows (MinGW / PowerShell or CMD):**
```powershell
g++ -std=c++17 -Wall -Wextra -o Assignment3.exe Source_Code/Assignment3.cpp
.\Assignment3.exe
```

**Linux / Ubuntu / Git Bash:**
```bash
g++ -std=c++17 -Wall -Wextra -o Assignment3 Source_Code/Assignment3.cpp
./Assignment3
```

### Menu Options

- `1` → `1`: Run Part 1 automated demo (Linked-List Queue)
- `2` → `1`: Run Part 2 automated demo (Sorted Linked-List Priority Queue)
- `3` → `1`: Run Part 3 automated demo (Doubly Linked-List Deque)
- `4` → `1`: Run Part 4 automated demo (Linear Search, Selection Sort & Binary Search)
- `5`: View personalized parameters and all 11 generated orders
- `6`: Display program identification banner
- `0`: Exit

---

## Repository Structure

```text
DSA-Assignment-3-F24-0963/
|-- README.md
|-- Source_Code/
|   |-- Assignment3.cpp
|-- Screenshots/
|   |-- Part1_Queue/
|   |-- Part2_PriorityQueue/
|   |-- Part3_Deque/
|   |-- Part4_Searching/
|-- Report/
    |-- Assignment3_Report.pdf
```

*(Note: The hand-drawn pen diagram of the priority queue after the first 4 insertions—`HEAD -> [6303|P1] -> [6302|P2] -> [6301|P3] -> [6304|P3] -> NULL`—and the 7-line reflection are included inside the final report PDF and signed printed submission.)*
