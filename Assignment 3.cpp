// ============================================================================
// University of Haripur | Department of Information Technology
// Data Structures and Algorithms - Assignment 3
// Assigned System (U = 3): Food Delivery Order Management
// Student Name : Muhammad Tayyab
// Roll Number  : F24-0963
// File Name    : Assignment3.cpp
// ============================================================================

#include <iostream>
#include <string>
#include <ctime>

using namespace std;

// --------------------------- Student & Parameters ---------------------------
const string STUDENT_NAME = "Muhammad Tayyab";
const string ROLL_NUMBER  = "F24-0963";

const int RR = 63;            // Last two digits of F24-0963
const int T  = RR / 10;       // Tens digit = 6
const int U  = RR % 10;       // Units digit = 3 (Food Delivery Order Management)
const int N  = 8 + (RR % 5);  // 8 + 3 = 11 records

const int MAX_GEN_RECORDS = 12;
const int MAX_ARRAY_SIZE  = 50;

// ----------------------------- Order Structure ------------------------------
struct Order {
    string id;
    string customerName;
    string orderDetails;
    int priority; // 1 = Highest, 2 = Medium, 3 = Normal
};

// ---------------------------- Helper Functions ------------------------------
string twoDigit(int value) {
    if (value < 10) {
        return "0" + to_string(value);
    }
    return to_string(value);
}

string priorityLabel(int priority) {
    if (priority == 1) return "Highest";
    if (priority == 2) return "Medium";
    if (priority == 3) return "Normal";
    return "Unknown";
}

void printOrderFull(const Order& order) {
    cout << "ID: " << order.id
         << " | Customer: " << order.customerName
         << " | Order: " << order.orderDetails
         << " | Priority: " << order.priority << " (" << priorityLabel(order.priority) << ")";
}

void printOrderCompact(const Order& order) {
    cout << "[" << order.id << "|P" << order.priority << "]";
}

bool parseInt(const string& text, int& value) {
    size_t start = 0;
    while (start < text.length() &&
           (text[start] == ' ' || text[start] == '\t' || text[start] == '\r')) {
        start++;
    }
    size_t end = text.length();
    while (end > start &&
           (text[end - 1] == ' ' || text[end - 1] == '\t' || text[end - 1] == '\r')) {
        end--;
    }
    if (start == end) return false;

    bool negative = false;
    if (text[start] == '-') {
        negative = true;
        start++;
    } else if (text[start] == '+') {
        start++;
    }
    if (start == end) return false;

    long result = 0;
    for (size_t i = start; i < end; i++) {
        if (text[i] < '0' || text[i] > '9') return false;
        result = result * 10 + (text[i] - '0');
        if (result > 1000000000L) return false;
    }

    value = negative ? static_cast<int>(-result) : static_cast<int>(result);
    return true;
}

int readInt(const string& prompt, int defaultOnEOF = 0) {
    while (true) {
        cout << prompt;
        string line;
        if (!getline(cin, line)) {
            return defaultOnEOF;
        }
        int parsed = 0;
        if (parseInt(line, parsed)) {
            return parsed;
        }
        cout << "  Invalid number. Please try again.\n";
    }
}

string readNonEmptyLine(const string& prompt) {
    while (true) {
        cout << prompt;
        string line;
        if (!getline(cin, line)) {
            return "";
        }
        size_t start = 0;
        while (start < line.length() &&
               (line[start] == ' ' || line[start] == '\t' || line[start] == '\r')) {
            start++;
        }
        size_t end = line.length();
        while (end > start &&
               (line[end - 1] == ' ' || line[end - 1] == '\t' || line[end - 1] == '\r')) {
            end--;
        }
        if (end > start) {
            return line.substr(start, end - start);
        }
        cout << "  Input cannot be empty. Please try again.\n";
    }
}

Order readOrderFromUser() {
    Order order;
    order.id = readNonEmptyLine("  Enter Order ID (e.g., 6312): ");
    order.customerName = readNonEmptyLine("  Enter Customer Name: ");
    order.orderDetails = readNonEmptyLine("  Enter Food Order Details: ");
    while (true) {
        int p = readInt("  Enter Priority (1=Highest, 2=Medium, 3=Normal): ", 3);
        if (p >= 1 && p <= 3) {
            order.priority = p;
            break;
        }
        cout << "  Priority must be 1, 2, or 3.\n";
    }
    return order;
}

// --------------------- Mandatory Program Banner -----------------------------
void displayBanner() {
    time_t now = time(nullptr);
    tm timeInfo{};
#ifdef _MSC_VER
    localtime_s(&timeInfo, &now);
#else
    tm* localPtr = localtime(&now);
    if (localPtr != nullptr) {
        timeInfo = *localPtr;
    }
#endif

    char dateBuf[32];
    char timeBuf[32];
    strftime(dateBuf, sizeof(dateBuf), "%Y-%m-%d", &timeInfo);
    strftime(timeBuf, sizeof(timeBuf), "%I:%M:%S %p", &timeInfo);

    cout << "\n==========================================================\n";
    cout << "DATA STRUCTURES AND ALGORITHMS\n";
    cout << "ASSIGNMENT 3\n";
    cout << "Student Name: " << STUDENT_NAME << "\n";
    cout << "Roll Number: " << ROLL_NUMBER << "\n";
    cout << "Date: " << dateBuf << "\n";
    cout << "Time: " << timeBuf << "\n";
    cout << "==========================================================\n";
    cout << "System: Food Delivery Order Management (U = " << U << ")\n";
}

// ---------------------- Personalized Data Generation ------------------------
void generateRecords(Order records[]) {
    const string names[MAX_GEN_RECORDS] = {
        STUDENT_NAME,        // Record 1: Must contain student's full name
        "Hamza Tariq",
        "Ayesha Siddiqui",
        "Bilal Ahmed",
        "Sana Malik",
        "Usman Farooq",
        "Hira Nawaz",
        "Danish Raza",
        "Zainab Noor",
        "Saad Javed",
        "Mariam Qureshi",
        "Kamran Ali"
    };

    const string details[MAX_GEN_RECORDS] = {
        "Chicken Biryani, Regular",
        "Zinger Burger Combo",
        "Family Pizza Deal (Hot)",
        "Beef Karahi, Half",
        "Grilled Shawarma Platter",
        "Kids Meal + Milkshake",
        "Chicken Tikka Rice Bowl",
        "Club Sandwich & Fries",
        "Seekh Kabab Roll Box",
        "Mutton Pulao, Single",
        "Alfredo Pasta & Drink",
        "Crispy Broast Quarter"
    };

    string rrStr = twoDigit(RR);
    for (int i = 0; i < N; i++) {
        int k = i + 1;
        records[i].id = rrStr + twoDigit(k);
        records[i].customerName = names[i];
        records[i].orderDetails = details[i];
        records[i].priority = ((k * (U + 2) + T) % 3) + 1;
    }
}

Order buildVipOrder() {
    Order vip;
    vip.id = twoDigit(RR) + "99";
    vip.customerName = "Zeeshan Haider (VIP)";
    vip.orderDetails = "Express Family Catering Box";
    vip.priority = 1;
    return vip;
}

void displayParameters(const Order records[],
                       const string& existingSearchId,
                       const string& missingId,
                       const Order& vipOrder) {
    cout << "\n--- Personalized Parameters (Roll Number: " << ROLL_NUMBER << ") ---\n";
    cout << "RR = " << RR << ", T = " << T << ", U = " << U << "\n";
    cout << "Assigned System   : Food Delivery Order Management (U = 3)\n";
    cout << "Number of Records : N = 8 + (" << RR << " mod 5) = " << N << "\n";
    cout << "Priority Formula  : ((k * (U + 2) + T) mod 3) + 1 = ((5k + 6) mod 3) + 1\n";
    cout << "VIP Record ID     : " << vipOrder.id << " (Priority 1)\n";
    cout << "Existing SearchID : " << existingSearchId
         << "  [RR + ((" << RR << " mod " << N << ") + 1)]\n";
    cout << "MissingID         : " << missingId << "  [RR + 00]\n";

    cout << "\n--- Generated Food Delivery Orders (N = " << N << ") ---\n";
    for (int i = 0; i < N; i++) {
        cout << "  " << (i + 1) << ". ";
        if (i < 9) cout << " ";
        printOrderFull(records[i]);
        cout << "\n";
    }
}

// ============================================================================
// PART 1: Queue Using a Singly Linked List (FIFO)
// ============================================================================
class LinkedQueue {
private:
    struct Node {
        Order data;
        Node* next;
        explicit Node(const Order& order) : data(order), next(nullptr) {}
    };

    Node* head;
    Node* tail;
    int count;

public:
    LinkedQueue() : head(nullptr), tail(nullptr), count(0) {}
    LinkedQueue(const LinkedQueue&) = delete;
    LinkedQueue& operator=(const LinkedQueue&) = delete;

    ~LinkedQueue() {
        clear();
    }

    bool isEmpty() const {
        return head == nullptr;
    }

    int size() const {
        return count;
    }

    void enqueue(const Order& order) {
        Node* newNode = new Node(order);
        if (isEmpty()) {
            head = newNode;
            tail = newNode;
        } else {
            tail->next = newNode;
            tail = newNode;
        }
        count++;
    }

    bool dequeue(Order& removed) {
        if (isEmpty()) {
            return false;
        }
        Node* temp = head;
        removed = temp->data;
        head = head->next;
        if (head == nullptr) {
            tail = nullptr;
        }
        delete temp;
        count--;
        return true;
    }

    bool front(Order& out) const {
        if (isEmpty()) {
            return false;
        }
        out = head->data;
        return true;
    }

    bool rear(Order& out) const {
        if (isEmpty()) {
            return false;
        }
        out = tail->data;
        return true;
    }

    void clear() {
        Order dummy;
        while (dequeue(dummy)) {}
    }

    void display() const {
        if (isEmpty()) {
            cout << "  Queue is EMPTY. (Size: 0)\n";
            return;
        }
        cout << "  FRONT -> ";
        Node* curr = head;
        while (curr != nullptr) {
            printOrderCompact(curr->data);
            cout << " -> ";
            curr = curr->next;
        }
        cout << "NULL  (Size: " << count << ")\n";
    }
};

// ============================================================================
// PART 2: Priority Queue Using a Sorted Singly Linked List (FIFO on Ties)
// ============================================================================
class PriorityQueue {
private:
    struct Node {
        Order data;
        Node* next;
        explicit Node(const Order& order) : data(order), next(nullptr) {}
    };

    Node* head;
    int count;

public:
    PriorityQueue() : head(nullptr), count(0) {}
    PriorityQueue(const PriorityQueue&) = delete;
    PriorityQueue& operator=(const PriorityQueue&) = delete;

    ~PriorityQueue() {
        clear();
    }

    bool isEmpty() const {
        return head == nullptr;
    }

    int size() const {
        return count;
    }

    void insert(const Order& order) {
        Node* newNode = new Node(order);
        // Smaller priority number = higher urgency (1 before 2 before 3).
        // Using '<' for head and '<=' while traversing places new equal-priority
        // nodes AFTER existing ones, preserving FIFO arrival order on ties.
        if (head == nullptr || order.priority < head->data.priority) {
            newNode->next = head;
            head = newNode;
        } else {
            Node* curr = head;
            while (curr->next != nullptr && curr->next->data.priority <= order.priority) {
                curr = curr->next;
            }
            newNode->next = curr->next;
            curr->next = newNode;
        }
        count++;
    }

    bool removeHighest(Order& removed) {
        if (isEmpty()) {
            return false;
        }
        Node* temp = head;
        removed = temp->data;
        head = head->next;
        delete temp;
        count--;
        return true;
    }

    bool peek(Order& out) const {
        if (isEmpty()) {
            return false;
        }
        out = head->data;
        return true;
    }

    void clear() {
        Order dummy;
        while (removeHighest(dummy)) {}
    }

    void display() const {
        if (isEmpty()) {
            cout << "  Priority Queue is EMPTY. (Size: 0)\n";
            return;
        }
        cout << "  HEAD -> ";
        Node* curr = head;
        while (curr != nullptr) {
            printOrderCompact(curr->data);
            cout << " -> ";
            curr = curr->next;
        }
        cout << "NULL  (Size: " << count << ")\n";
    }
};

// ============================================================================
// PART 3: Deque Using a Doubly Linked List
// ============================================================================
class Deque {
private:
    struct DNode {
        Order data;
        DNode* prev;
        DNode* next;
        explicit DNode(const Order& order) : data(order), prev(nullptr), next(nullptr) {}
    };

    DNode* head;
    DNode* tail;
    int count;

public:
    Deque() : head(nullptr), tail(nullptr), count(0) {}
    Deque(const Deque&) = delete;
    Deque& operator=(const Deque&) = delete;

    ~Deque() {
        clear();
    }

    bool isEmpty() const {
        return head == nullptr;
    }

    int size() const {
        return count;
    }

    void insertFront(const Order& order) {
        DNode* newNode = new DNode(order);
        if (isEmpty()) {
            head = newNode;
            tail = newNode;
        } else {
            newNode->next = head;
            head->prev = newNode;
            head = newNode;
        }
        count++;
    }

    void insertRear(const Order& order) {
        DNode* newNode = new DNode(order);
        if (isEmpty()) {
            head = newNode;
            tail = newNode;
        } else {
            newNode->prev = tail;
            tail->next = newNode;
            tail = newNode;
        }
        count++;
    }

    bool deleteFront(Order& removed) {
        if (isEmpty()) {
            return false;
        }
        DNode* temp = head;
        removed = temp->data;
        if (head == tail) {
            head = nullptr;
            tail = nullptr;
        } else {
            head = head->next;
            head->prev = nullptr;
        }
        delete temp;
        count--;
        return true;
    }

    bool deleteRear(Order& removed) {
        if (isEmpty()) {
            return false;
        }
        DNode* temp = tail;
        removed = temp->data;
        if (head == tail) {
            head = nullptr;
            tail = nullptr;
        } else {
            tail = tail->prev;
            tail->next = nullptr;
        }
        delete temp;
        count--;
        return true;
    }

    void clear() {
        Order dummy;
        while (deleteFront(dummy)) {}
    }

    void display() const {
        if (isEmpty()) {
            cout << "  Deque is EMPTY. (Size: 0)\n";
            return;
        }
        cout << "  FRONT <-> ";
        DNode* curr = head;
        while (curr != nullptr) {
            printOrderCompact(curr->data);
            cout << " <-> ";
            curr = curr->next;
        }
        cout << "REAR  (Size: " << count << ")\n";
    }
};

// ============================================================================
// PART 4: Manual Sorting, Linear Search, and Binary Search
// ============================================================================
void swapOrders(Order& a, Order& b) {
    Order temp = a;
    a = b;
    b = temp;
}

void selectionSortById(Order arr[], int count) {
    for (int i = 0; i < count - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < count; j++) {
            if (arr[j].id < arr[minIdx].id) {
                minIdx = j;
            }
        }
        if (minIdx != i) {
            swapOrders(arr[i], arr[minIdx]);
        }
    }
}

bool isSortedById(const Order arr[], int count) {
    for (int i = 0; i < count - 1; i++) {
        if (arr[i].id > arr[i + 1].id) {
            return false;
        }
    }
    return true;
}

int linearSearch(const Order arr[], int count, const string& targetId, int& comparisons) {
    comparisons = 0;
    for (int i = 0; i < count; i++) {
        comparisons++;
        if (arr[i].id == targetId) {
            return i;
        }
    }
    return -1;
}

int binarySearch(const Order arr[], int count, const string& targetId, int& comparisons) {
    int low = 0;
    int high = count - 1;
    int iteration = 0;
    comparisons = 0;

    while (low <= high) {
        int mid = low + (high - low) / 2;
        iteration++;
        comparisons++;

        cout << "  Iter " << iteration
             << " | low=" << low
             << ", mid=" << mid
             << ", high=" << high
             << " | arr[mid].id=" << arr[mid].id;

        if (arr[mid].id == targetId) {
            cout << " -> MATCH\n";
            return mid;
        } else if (arr[mid].id < targetId) {
            cout << " (< " << targetId << ", move low to " << (mid + 1) << ")\n";
            low = mid + 1;
        } else {
            cout << " (> " << targetId << ", move high to " << (mid - 1) << ")\n";
            high = mid - 1;
        }
    }
    return -1;
}

void displayArray(const Order arr[], int count, const string& heading) {
    cout << "\n" << heading << " (Count: " << count << "):\n";
    for (int i = 0; i < count; i++) {
        cout << "  [" << i << "] ";
        printOrderFull(arr[i]);
        cout << "\n";
    }
}

// ============================================================================
// Part Demos & Interactive Submenus
// ============================================================================
void runPart1Demo(LinkedQueue& queue, const Order records[]) {
    displayBanner();
    cout << "\n=== PART 1 DEMO: QUEUE USING A SINGLY LINKED LIST (FIFO) ===\n";
    queue.clear();

    cout << "\n[Step 1] Enqueuing all " << N << " orders in arrival order...\n";
    for (int i = 0; i < N; i++) {
        queue.enqueue(records[i]);
    }

    cout << "\n[Step 2] Complete Queue:\n";
    queue.display();

    cout << "\n[Step 3] Dequeuing the first 3 records one at a time:\n";
    for (int i = 1; i <= 3; i++) {
        Order removed;
        if (queue.dequeue(removed)) {
            cout << "\n  Dequeue #" << i << " -> ";
            printOrderFull(removed);
            cout << "\n";

            Order f, r;
            if (queue.front(f) && queue.rear(r)) {
                cout << "    Front : ";
                printOrderFull(f);
                cout << "\n    Rear  : ";
                printOrderFull(r);
                cout << "\n    Size  : " << queue.size() << "\n";
            } else {
                cout << "    Queue is now EMPTY. (Size: 0)\n";
            }
        }
    }

    cout << "\n[Step 4] Draining remaining orders to demonstrate empty queue...\n";
    Order removed;
    while (queue.dequeue(removed)) {
        cout << "  Served: " << removed.id << " (" << removed.customerName << ")\n";
    }
    cout << "  Queue state after draining: ";
    queue.display();

    cout << "\n[Step 5] Attempting dequeue on an EMPTY queue:\n";
    if (!queue.dequeue(removed)) {
        cout << "  [UNDERFLOW] Cannot dequeue because the queue is empty.\n";
    }
}

void part1Menu(LinkedQueue& queue, const Order records[]) {
    while (true) {
        cout << "\n--- Part 1 Menu: Singly Linked List Queue ---\n";
        cout << "1. Run Complete Part 1 Automated Demo\n";
        cout << "2. Enqueue a New Order\n";
        cout << "3. Dequeue Front Order\n";
        cout << "4. View Front & Rear Orders\n";
        cout << "5. Display Queue\n";
        cout << "6. Check if Empty\n";
        cout << "0. Back to Main Menu\n";
        int choice = readInt("Select option: ", 0);

        if (choice == 0) return;
        if (choice == 1) {
            runPart1Demo(queue, records);
        } else if (choice == 2) {
            Order o = readOrderFromUser();
            queue.enqueue(o);
            cout << "  Enqueued successfully.\n";
            queue.display();
        } else if (choice == 3) {
            Order removed;
            if (queue.dequeue(removed)) {
                cout << "  Dequeued -> ";
                printOrderFull(removed);
                cout << "\n  Remaining size: " << queue.size() << "\n";
            } else {
                cout << "  [UNDERFLOW] Queue is empty! Cannot dequeue.\n";
            }
        } else if (choice == 4) {
            Order f, r;
            if (queue.front(f) && queue.rear(r)) {
                cout << "  Front: ";
                printOrderFull(f);
                cout << "\n  Rear : ";
                printOrderFull(r);
                cout << "\n";
            } else {
                cout << "  Queue is empty.\n";
            }
        } else if (choice == 5) {
            queue.display();
        } else if (choice == 6) {
            cout << (queue.isEmpty() ? "  Queue IS empty.\n" : "  Queue is NOT empty.\n");
        } else {
            cout << "  Invalid option.\n";
        }
    }
}

void runPart2Demo(PriorityQueue& pq, const Order records[]) {
    displayBanner();
    cout << "\n=== PART 2 DEMO: PRIORITY QUEUE (SORTED SINGLY LINKED LIST) ===\n";
    pq.clear();

    cout << "\n[Step 1] Inserting all " << N << " orders individually (displaying after each):\n";
    for (int i = 0; i < N; i++) {
        cout << "\n  Insert #" << (i + 1) << ": " << records[i].id
             << " (" << records[i].customerName << ", Priority " << records[i].priority << ")\n";
        pq.insert(records[i]);
        pq.display();
        if (i == 3) {
            cout << "  --> [State after 4 insertions: matches hand-drawn diagram!]\n";
        }
    }

    cout << "\n[Step 2] Serving all orders one at a time (ascending priority, FIFO on ties):\n";
    string servingOrder = "";
    Order served;
    int step = 0;
    while (pq.removeHighest(served)) {
        step++;
        cout << "  Serve #" << step << " -> ";
        printOrderFull(served);
        cout << "\n";
        if (!servingOrder.empty()) servingOrder += " -> ";
        servingOrder += served.id;
    }

    cout << "\n[Step 3] Final Serving Order:\n  " << servingOrder << "\n";
}

void part2Menu(PriorityQueue& pq, const Order records[]) {
    while (true) {
        cout << "\n--- Part 2 Menu: Sorted Linked List Priority Queue ---\n";
        cout << "1. Run Complete Part 2 Automated Demo\n";
        cout << "2. Insert a New Order\n";
        cout << "3. Serve (Remove) Highest Priority Order\n";
        cout << "4. Peek Highest Priority Order\n";
        cout << "5. Display Priority Queue\n";
        cout << "0. Back to Main Menu\n";
        int choice = readInt("Select option: ", 0);

        if (choice == 0) return;
        if (choice == 1) {
            runPart2Demo(pq, records);
        } else if (choice == 2) {
            Order o = readOrderFromUser();
            pq.insert(o);
            cout << "  Inserted into sorted priority queue.\n";
            pq.display();
        } else if (choice == 3) {
            Order served;
            if (pq.removeHighest(served)) {
                cout << "  Served -> ";
                printOrderFull(served);
                cout << "\n";
            } else {
                cout << "  [UNDERFLOW] Priority queue is empty!\n";
            }
        } else if (choice == 4) {
            Order top;
            if (pq.peek(top)) {
                cout << "  Next to serve -> ";
                printOrderFull(top);
                cout << "\n";
            } else {
                cout << "  Priority queue is empty.\n";
            }
        } else if (choice == 5) {
            pq.display();
        } else {
            cout << "  Invalid option.\n";
        }
    }
}

void runPart3Demo(Deque& deque, const Order records[], const Order& vipOrder) {
    displayBanner();
    cout << "\n=== PART 3 DEMO: DEQUE USING A DOUBLY LINKED LIST ===\n";
    deque.clear();

    cout << "\n[Step 1] Inserting all " << N << " original orders at REAR (displaying after each):\n";
    for (int i = 0; i < N; i++) {
        cout << "\n  insertRear(" << records[i].id << " - " << records[i].customerName << "):\n";
        deque.insertRear(records[i]);
        deque.display();
    }

    cout << "\n[Step 2] Inserting VIP order at FRONT:\n";
    cout << "  insertFront(" << vipOrder.id << " - " << vipOrder.customerName << ", P" << vipOrder.priority << "):\n";
    deque.insertFront(vipOrder);
    deque.display();

    Order removed;
    cout << "\n[Step 3] Removing most recently arrived original order from REAR:\n";
    if (deque.deleteRear(removed)) {
        cout << "  deleteRear() removed -> ";
        printOrderFull(removed);
        cout << "\n";
    }
    deque.display();

    cout << "\n[Step 4] Demonstrating deletion from FRONT as well:\n";
    if (deque.deleteFront(removed)) {
        cout << "  deleteFront() removed -> ";
        printOrderFull(removed);
        cout << "\n";
    }
    deque.display();

    cout << "\n[Note] Both ends demonstrated: insertRear, insertFront, deleteRear, deleteFront.\n";
}

void part3Menu(Deque& deque, const Order records[], const Order& vipOrder) {
    while (true) {
        cout << "\n--- Part 3 Menu: Doubly Linked List Deque ---\n";
        cout << "1. Run Complete Part 3 Automated Demo\n";
        cout << "2. Insert Order at Front\n";
        cout << "3. Insert Order at Rear\n";
        cout << "4. Delete Order from Front\n";
        cout << "5. Delete Order from Rear\n";
        cout << "6. Display Deque\n";
        cout << "7. Clear Deque\n";
        cout << "0. Back to Main Menu\n";
        int choice = readInt("Select option: ", 0);

        if (choice == 0) return;
        if (choice == 1) {
            runPart3Demo(deque, records, vipOrder);
        } else if (choice == 2) {
            Order o = readOrderFromUser();
            deque.insertFront(o);
            deque.display();
        } else if (choice == 3) {
            Order o = readOrderFromUser();
            deque.insertRear(o);
            deque.display();
        } else if (choice == 4) {
            Order removed;
            if (deque.deleteFront(removed)) {
                cout << "  Deleted from front -> ";
                printOrderFull(removed);
                cout << "\n";
                deque.display();
            } else {
                cout << "  [UNDERFLOW] Deque is empty!\n";
            }
        } else if (choice == 5) {
            Order removed;
            if (deque.deleteRear(removed)) {
                cout << "  Deleted from rear -> ";
                printOrderFull(removed);
                cout << "\n";
                deque.display();
            } else {
                cout << "  [UNDERFLOW] Deque is empty!\n";
            }
        } else if (choice == 6) {
            deque.display();
        } else if (choice == 7) {
            deque.clear();
            cout << "  Deque cleared.\n";
        } else {
            cout << "  Invalid option.\n";
        }
    }
}

void runPart4Demo(Order workArray[],
                  int& workCount,
                  const Order records[],
                  const string& existingSearchId,
                  const string& missingId) {
    displayBanner();
    cout << "\n=== PART 4 DEMO: LINEAR SEARCH & BINARY SEARCH ===\n";

    workCount = N;
    for (int i = 0; i < N; i++) {
        workArray[i] = records[i];
    }

    displayArray(workArray, workCount, "[Initial Records Array]");

    // A. Linear Search
    cout << "\n--- A. Linear Search ---\n";
    int comparisons = 0;
    int idx = linearSearch(workArray, workCount, existingSearchId, comparisons);
    cout << "  Search for Existing ID (" << existingSearchId << "): ";
    if (idx != -1) {
        cout << "FOUND at index " << idx << "\n    ";
        printOrderFull(workArray[idx]);
        cout << "\n";
    } else {
        cout << "NOT FOUND\n";
    }
    cout << "  Comparisons performed: " << comparisons << "\n";

    idx = linearSearch(workArray, workCount, missingId, comparisons);
    cout << "\n  Search for Missing ID (" << missingId << "): ";
    cout << (idx != -1 ? "FOUND" : "NOT FOUND") << "\n";
    cout << "  Comparisons performed: " << comparisons << "\n";

    // B. Sort + Binary Search
    cout << "\n--- B. Selection Sort (Ascending Order by Record ID) ---\n";
    selectionSortById(workArray, workCount);
    displayArray(workArray, workCount, "[Sorted Array Ready for Binary Search]");

    cout << "\n--- C. Binary Search ---\n";
    cout << "  Search for Existing ID (" << existingSearchId << "):\n";
    idx = binarySearch(workArray, workCount, existingSearchId, comparisons);
    if (idx != -1) {
        cout << "  Result: FOUND at index " << idx << "\n    ";
        printOrderFull(workArray[idx]);
        cout << "\n";
    } else {
        cout << "  Result: NOT FOUND\n";
    }
    cout << "  Comparisons performed: " << comparisons << "\n";

    cout << "\n  Search for Missing ID (" << missingId << "):\n";
    idx = binarySearch(workArray, workCount, missingId, comparisons);
    cout << "  Result: " << (idx != -1 ? "FOUND" : "NOT FOUND") << "\n";
    cout << "  Comparisons performed: " << comparisons << "\n";
}

void part4Menu(Order workArray[],
               int& workCount,
               const Order records[],
               const string& existingSearchId,
               const string& missingId) {
    while (true) {
        cout << "\n--- Part 4 Menu: Array Searching & Sorting ---\n";
        cout << "1. Run Complete Part 4 Automated Demo\n";
        cout << "2. Linear Search by Order ID\n";
        cout << "3. Sort Array by Order ID (Selection Sort)\n";
        cout << "4. Binary Search by Order ID (Auto-sorts if needed)\n";
        cout << "5. Add a Custom Order to Array\n";
        cout << "6. Display Current Array\n";
        cout << "0. Back to Main Menu\n";
        int choice = readInt("Select option: ", 0);

        if (choice == 0) return;
        if (choice == 1) {
            runPart4Demo(workArray, workCount, records, existingSearchId, missingId);
        } else if (choice == 2) {
            string target = readNonEmptyLine("  Enter Order ID to search: ");
            int comps = 0;
            int idx = linearSearch(workArray, workCount, target, comps);
            if (idx != -1) {
                cout << "  FOUND at index " << idx << " -> ";
                printOrderFull(workArray[idx]);
                cout << "\n";
            } else {
                cout << "  NOT FOUND.\n";
            }
            cout << "  Comparisons: " << comps << "\n";
        } else if (choice == 3) {
            selectionSortById(workArray, workCount);
            cout << "  Array sorted in ascending order of Record ID.\n";
            displayArray(workArray, workCount, "[Sorted Array]");
        } else if (choice == 4) {
            if (!isSortedById(workArray, workCount)) {
                cout << "  Array was unsorted. Sorting first with Selection Sort...\n";
                selectionSortById(workArray, workCount);
            }
            string target = readNonEmptyLine("  Enter Order ID to search: ");
            int comps = 0;
            int idx = binarySearch(workArray, workCount, target, comps);
            if (idx != -1) {
                cout << "  FOUND at index " << idx << " -> ";
                printOrderFull(workArray[idx]);
                cout << "\n";
            } else {
                cout << "  NOT FOUND.\n";
            }
            cout << "  Comparisons: " << comps << "\n";
        } else if (choice == 5) {
            if (workCount >= MAX_ARRAY_SIZE) {
                cout << "  Array is full (max " << MAX_ARRAY_SIZE << ").\n";
            } else {
                workArray[workCount++] = readOrderFromUser();
                cout << "  Order added. Total records: " << workCount << "\n";
            }
        } else if (choice == 6) {
            displayArray(workArray, workCount, "[Current Array]");
        } else {
            cout << "  Invalid option.\n";
        }
    }
}

// ============================================================================
// Main Function
// ============================================================================
int main() {
    Order records[MAX_GEN_RECORDS];
    generateRecords(records);

    Order vipOrder = buildVipOrder();
    string existingSearchId = twoDigit(RR) + twoDigit((RR % N) + 1); // 6309
    string missingId = twoDigit(RR) + "00";                          // 6300

    LinkedQueue queue;
    PriorityQueue priorityQueue;
    Deque deque;

    Order workArray[MAX_ARRAY_SIZE];
    int workCount = N;
    for (int i = 0; i < N; i++) {
        workArray[i] = records[i];
    }

    displayBanner();

    while (true) {
        cout << "\n================ MAIN MENU ================\n";
        cout << "1. Part 1: Queue (Singly Linked List)\n";
        cout << "2. Part 2: Priority Queue (Sorted Linked List)\n";
        cout << "3. Part 3: Deque (Doubly Linked List)\n";
        cout << "4. Part 4: Linear & Binary Search\n";
        cout << "5. View Personalized Parameters & Orders\n";
        cout << "6. Display Program Banner\n";
        cout << "0. Exit\n";
        cout << "===========================================\n";

        int choice = readInt("Enter choice: ", 0);
        if (choice == 0) {
            cout << "\nExiting Food Delivery Order Management System. Goodbye!\n";
            break;
        } else if (choice == 1) {
            part1Menu(queue, records);
        } else if (choice == 2) {
            part2Menu(priorityQueue, records);
        } else if (choice == 3) {
            part3Menu(deque, records, vipOrder);
        } else if (choice == 4) {
            part4Menu(workArray, workCount, records, existingSearchId, missingId);
        } else if (choice == 5) {
            displayParameters(records, existingSearchId, missingId, vipOrder);
        } else if (choice == 6) {
            displayBanner();
        } else {
            cout << "Invalid choice. Please enter 0 to 6.\n";
        }
    }

    return 0;
}
