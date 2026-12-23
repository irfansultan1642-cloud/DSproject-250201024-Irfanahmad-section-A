#include <iostream>
#include <string>
#include <chrono>
#include <iostream>
#include <string>
#include <chrono>
#include <fstream>

using namespace std;
using namespace chrono;

const int MAX_RECORDS = 100000;
const int MAX_EVENTS = 100;
const int MIXED_OPERATIONS = 10000;

struct Event {
    int id, seats;
    string name;
};

struct Reservation {
    int id, eventID, price;
    string eventName, seat, section, status;
};

class Array {
public:
    Reservation data[MAX_RECORDS];
    int count = 0;

    bool insert(const Reservation& r) {
        if (count >= MAX_RECORDS) return false;
        data[count++] = r;
        return true;
    }

    Reservation* search(int id) {
        for (int i = 0; i < count; i++)
            if (data[i].id == id) return &data[i];
        return NULL;
    }
};

struct ListNode {
    Reservation data;
    ListNode* next;

    ListNode(const Reservation& r) : data(r), next(NULL) {}
};

class LinkedList {
public:
    ListNode* head = NULL;

    void insert(const Reservation& r) {
        ListNode* n = new ListNode(r);
        n->next = head;
        head = n;
    }

    Reservation* search(int id) {
        ListNode* p = head;
        while (p != NULL) {
            if (p->data.id == id) return &p->data;
            p = p->next;
        }
        return NULL;
    }

    ~LinkedList() {
        while (head != NULL) {
            ListNode* p = head;
            head = head->next;
            delete p;
        }
    }
};

struct TreeNode {
    Reservation data;
    TreeNode *left, *right;
    int height;

    TreeNode(const Reservation& r)
        : data(r), left(NULL), right(NULL), height(1) {}
};

class AVL {
    int h(TreeNode* n) {
        return n ? n->height : 0;
    }

    int mx(int a, int b) {
        return a > b ? a : b;
    }

    int balance(TreeNode* n) {
        return n ? h(n->left) - h(n->right) : 0;
    }

    TreeNode* rotateRight(TreeNode* y) {
        TreeNode* x = y->left;
        TreeNode* t = x->right;

        x->right = y;
        y->left = t;

        y->height = 1 + mx(h(y->left), h(y->right));
        x->height = 1 + mx(h(x->left), h(x->right));

        return x;
    }

    TreeNode* rotateLeft(TreeNode* x) {
        TreeNode* y = x->right;
        TreeNode* t = y->left;

        y->left = x;
        x->right = t;

        x->height = 1 + mx(h(x->left), h(x->right));
        y->height = 1 + mx(h(y->left), h(y->right));

        return y;
    }

    TreeNode* add(TreeNode* n, const Reservation& r) {
        if (!n) return new TreeNode(r);

        if (r.id < n->data.id)
            n->left = add(n->left, r);
        else if (r.id > n->data.id)
            n->right = add(n->right, r);
        else
            return n;

        n->height = 1 + mx(h(n->left), h(n->right));

        int b = balance(n);

        if (b > 1 && r.id < n->left->data.id)
            return rotateRight(n);

        if (b < -1 && r.id > n->right->data.id)
            return rotateLeft(n);

        if (b > 1) {
            n->left = rotateLeft(n->left);
            return rotateRight(n);
        }

        if (b < -1) {
            n->right = rotateRight(n->right);
            return rotateLeft(n);
        }

        return n;
    }

    void destroy(TreeNode* n) {
        if (!n) return;

        destroy(n->left);
        destroy(n->right);
        delete n;
    }

public:
    TreeNode* root = NULL;

    void insert(const Reservation& r) {
        root = add(root, r);
    }

    Reservation* search(int id) {
        TreeNode* p = root;

        while (p) {
            if (id == p->data.id)
                return &p->data;

            p = id < p->data.id ? p->left : p->right;
        }

        return NULL;
    }

    ~AVL() {
        destroy(root);
    }
};

struct StackNode {
    int id;
    StackNode* next;

    StackNode(int x) : id(x), next(NULL) {}
};

class Stack {
    StackNode* topNode = NULL;

public:
    void push(int id) {
        StackNode* n = new StackNode(id);
        n->next = topNode;
        topNode = n;
    }

    void display() {
        if (!topNode) {
            cout << "No cancelled reservations.\n";
            return;
        }

        for (StackNode* p = topNode; p; p = p->next)
            cout << "Cancelled reservation ID: "
                 << p->id << '\n';
    }

    ~Stack() {
        while (topNode) {
            StackNode* p = topNode;
            topNode = topNode->next;
            delete p;
        }
    }
};

struct QueueNode {
    int eventID;
    string seat;
    QueueNode* next;

    QueueNode(int e, const string& s)
        : eventID(e), seat(s), next(NULL) {}
};

class Queue {
public:
    QueueNode *front = NULL, *rear = NULL;
    int count = 0;

    void enqueue(int eventID, const string& seat) {
        QueueNode* n = new QueueNode(eventID, seat);

        if (!rear)
            front = rear = n;
        else {
            rear->next = n;
            rear = n;
        }

        count++;
    }

    void dequeue() {
        if (!front) return;

        QueueNode* p = front;
        front = front->next;

        if (!front)
            rear = NULL;

        delete p;
        count--;
    }

    void display() {
        if (!front) {
            cout << "Waiting list is empty.\n";
            return;
        }

        for (QueueNode* p = front; p; p = p->next)
            cout << "Event: " << p->eventID
                 << " Seat: " << p->seat << '\n';
    }

    ~Queue() {
        while (front)
            dequeue();
    }
};

Array reservations;
LinkedList reservationList;
AVL reservationTree;
Stack cancelledReservations;
Queue waitingList;

Event events[MAX_EVENTS];
int eventCount = 0;
int nextReservationID = 1001;

Event* findEvent(int id) {
    for (int i = 0; i < eventCount; i++)
        if (events[i].id == id)
            return &events[i];

    return NULL;
}

bool normalizeSeat(const string& input, int capacity, string& output) {
    if (input.length() < 2 || input[0] != 'S')
        return false;

    int number = 0;

    for (int i = 1; i < (int)input.length(); i++) {
        if (input[i] < '0' || input[i] > '9')
            return false;

        number = number * 10 + input[i] - '0';

        if (number > capacity)
            return false;
    }

    if (number < 1)
        return false;

    output = "S" + to_string(number);
    return true;
}

bool seatAvailable(int eventID, const string& seat) {
    for (int i = 0; i < reservations.count; i++) {
        Reservation& r = reservations.data[i];

        if (r.eventID == eventID &&
            r.seat == seat &&
            r.status == "Reserved")
            return false;
    }

    return true;
}

bool addRecord(const Reservation& r) {
    if (!reservations.insert(r))
        return false;

    reservationList.insert(r);
    reservationTree.insert(r);

    return true;
}

void setStatus(int id, const string& status) {
    Reservation* a = reservations.search(id);
    Reservation* l = reservationList.search(id);
    Reservation* t = reservationTree.search(id);

    if (a) a->status = status;
    if (l) l->status = status;
    if (t) t->status = status;
}

void addEvent() {
    if (eventCount >= MAX_EVENTS) {
        cout << "Event limit reached.\n";
        return;
    }

    Event e;

    cout << "Event ID: ";
    cin >> e.id;

    if (e.id <= 0 || findEvent(e.id)) {
        cout << "Invalid or duplicate event ID.\n";
        return;
    }

    cout << "Event name: ";
    cin.ignore();
    getline(cin, e.name);

    cout << "Total seats: ";
    cin >> e.seats;

    if (e.seats <= 0) {
        cout << "Seat count must be positive.\n";
        return;
    }

    events[eventCount++] = e;

    cout << "Event added successfully.\n";
}

void displayEvents() {
    if (!eventCount) {
        cout << "No events available.\n";
        return;
    }

    for (int i = 0; i < eventCount; i++) {
        cout << "ID: " << events[i].id
             << " | Name: " << events[i].name
             << " | Seats: " << events[i].seats << '\n';
    }
}

void reserveSeat() {
    int eventID, price;
    string input, seat, section;

    cout << "Event ID: ";
    cin >> eventID;

    Event* e = findEvent(eventID);

    if (!e) {
        cout << "Event not found.\n";
        return;
    }

    cout << "Seat (S1, S2...): ";
    cin >> input;

    if (!normalizeSeat(input, e->seats, seat)) {
        cout << "Invalid seat.\n";
        return;
    }

    if (!seatAvailable(eventID, seat)) {
        cout << "Seat is booked. Request added to waiting list.\n";
        waitingList.enqueue(eventID, seat);
        return;
    }

    cout << "Section: ";
    cin >> section;

    cout << "Price: ";
    cin >> price;

    if (price <= 0) {
        cout << "Price must be positive.\n";
        return;
    }

    Reservation r = {
        nextReservationID,
        eventID,
        price,
        e->name,
        seat,
        section,
        "Reserved"
    };

    if (addRecord(r)) {
        cout << "Reservation successful. ID: "
             << nextReservationID << '\n';

        nextReservationID++;
    }
    else {
        cout << "Reservation storage is full.\n";
    }
}

void searchReservation() {
    int id;

    cout << "Reservation ID: ";
    cin >> id;

    Reservation* r = reservations.search(id);

    if (!r) {
        cout << "Reservation not found.\n";
        return;
    }

    cout << "ID: " << r->id
         << "\nEvent: " << r->eventName
         << "\nSeat: " << r->seat
         << "\nSection: " << r->section
         << "\nPrice: " << r->price
         << "\nStatus: " << r->status << '\n';
}

void promoteWaitingRequest(int eventID, const string& seat,
                           int price, const string& section) {
    int originalCount = waitingList.count;
    bool promoted = false;

    for (int i = 0; i < originalCount; i++) {
        int eID = waitingList.front->eventID;
        string requestedSeat = waitingList.front->seat;

        waitingList.dequeue();

        if (!promoted && eID == eventID &&
            requestedSeat == seat) {

            Event* e = findEvent(eID);

            if (e) {
                Reservation r = {
                    nextReservationID,
                    eID,
                    price,
                    e->name,
                    seat,
                    section,
                    "Reserved"
                };

                if (addRecord(r)) {
                    cout << "Waiting request promoted. New ID: "
                         << nextReservationID << '\n';

                    nextReservationID++;
                    promoted = true;
                }
            }
        }
        else {
            waitingList.enqueue(eID, requestedSeat);
        }
    }
}

void cancelReservation() {
    int id;

    cout << "Reservation ID: ";
    cin >> id;

    Reservation* r = reservations.search(id);

    if (!r || r->status == "Cancelled") {
        cout << "Reservation not found or already cancelled.\n";
        return;
    }

    int eventID = r->eventID;
    int price = r->price;

    string seat = r->seat;
    string section = r->section;

    setStatus(id, "Cancelled");
    cancelledReservations.push(id);

    cout << "Reservation cancelled.\n";

    promoteWaitingRequest(eventID, seat, price, section);
}

void updateReservation() {
    int id;
    string status;

    cout << "Reservation ID: ";
    cin >> id;

    Reservation* r = reservations.search(id);

    if (!r) {
        cout << "Reservation not found.\n";
        return;
    }

    cout << "New status (Reserved/Cancelled): ";
    cin >> status;

    if (status != "Reserved" && status != "Cancelled") {
        cout << "Invalid status.\n";
        return;
    }

    if (status == r->status) {
        cout << "No change required.\n";
        return;
    }

    if (status == "Reserved" &&
        !seatAvailable(r->eventID, r->seat)) {
        cout << "Seat is already booked by another reservation.\n";
        return;
    }

    int eventID = r->eventID;
    int price = r->price;

    string seat = r->seat;
    string section = r->section;

    if (status == "Cancelled") {
        cancelledReservations.push(id);
        setStatus(id, status);

        promoteWaitingRequest(eventID, seat, price, section);
    }
    else {
        setStatus(id, status);
    }

    cout << "Reservation updated.\n";
}

void checkAvailability() {
    int id;
    string input, seat;

    cout << "Event ID: ";
    cin >> id;

    Event* e = findEvent(id);

    if (!e) {
        cout << "Event not found.\n";
        return;
    }

    cout << "Seat: ";
    cin >> input;

    if (!normalizeSeat(input, e->seats, seat)) {
        cout << "Invalid seat.\n";
        return;
    }

    cout << (seatAvailable(id, seat)
             ? "Seat available.\n"
             : "Seat booked.\n");
}

void occupancyStatistics() {
    int id, reserved = 0;

    cout << "Event ID: ";
    cin >> id;

    Event* e = findEvent(id);

    if (!e) {
        cout << "Event not found.\n";
        return;
    }

    for (int i = 0; i < reservations.count; i++) {
        if (reservations.data[i].eventID == id &&
            reservations.data[i].status == "Reserved")
            reserved++;
    }

    cout << "Total seats: " << e->seats
         << "\nReserved seats: " << reserved
         << "\nAvailable seats: " << e->seats - reserved << '\n';
}

void generateDataset() {
    int requested, generated = 0;

    cout << "Number of records to generate: ";
    cin >> requested;

    if (requested <= 0 || eventCount == 0) {
        cout << "Enter a positive count and add an event first.\n";
        return;
    }

    if (requested > MAX_RECORDS - reservations.count)
        requested = MAX_RECORDS - reservations.count;

    for (int i = 0; i < eventCount && generated < requested; i++) {
        for (int j = 1; j <= events[i].seats &&
             generated < requested; j++) {

            string seat = "S" + to_string(j);

            if (seatAvailable(events[i].id, seat)) {
                Reservation r = {
                    nextReservationID,
                    events[i].id,
                    1000,
                    events[i].name,
                    seat,
                    "General",
                    "Reserved"
                };

                if (addRecord(r)) {
                    nextReservationID++;
                    generated++;
                }
            }
        }
    }

    cout << "Records generated: " << generated
         << "\nTotal records: " << reservations.count << '\n';

    if (generated < requested)
        cout << "Not enough free seats were available.\n";
}

void compareStructures() {
    int id;

    cout << "Reservation ID: ";
    cin >> id;

    cout << "Array: "
         << (reservations.search(id) ? "Found" : "Not Found") << '\n';

    cout << "Linked List: "
         << (reservationList.search(id) ? "Found" : "Not Found") << '\n';

    cout << "AVL Tree: "
         << (reservationTree.search(id) ? "Found" : "Not Found") << '\n';
}

void benchmarkOne(int n, ofstream& csvFile) {

    static Array testArray;
    testArray.count = 0;

    LinkedList testList;
    AVL testTree;

    auto start = steady_clock::now();

    for (int i = 1; i <= n; i++) {
        Reservation r = {
            i, 1, 1000,
            "Benchmark Event",
            "S" + to_string(i),
            "General",
            "Reserved"
        };

        testArray.insert(r);
    }

    auto end = steady_clock::now();

    long long arrayBuild =
        duration_cast<microseconds>(end - start).count();

    start = steady_clock::now();

    for (int i = 1; i <= n; i++) {
        Reservation r = {
            i, 1, 1000,
            "Benchmark Event",
            "S" + to_string(i),
            "General",
            "Reserved"
        };

        testList.insert(r);
    }

    end = steady_clock::now();

    long long listBuild =
        duration_cast<microseconds>(end - start).count();

    start = steady_clock::now();

    for (int i = 1; i <= n; i++) {
        Reservation r = {
            i, 1, 1000,
            "Benchmark Event",
            "S" + to_string(i),
            "General",
            "Reserved"
        };

        testTree.insert(r);
    }

    end = steady_clock::now();

    long long treeBuild =
        duration_cast<microseconds>(end - start).count();

    volatile int found = 0;

    start = steady_clock::now();

    for (int op = 0; op < MIXED_OPERATIONS; op++) {
        int id = 1 + ((op * 7919LL) % n);

        Reservation* r = testArray.search(id);

        if (r) {
            found++;

            if (op % 4 == 0)
                r->status = "Checked";
            else if (op % 4 == 1)
                r->status = "Reserved";
        }
    }

    end = steady_clock::now();

    long long arrayOps =
        duration_cast<microseconds>(end - start).count();

    start = steady_clock::now();

    for (int op = 0; op < MIXED_OPERATIONS; op++) {
        int id = 1 + ((op * 7919LL) % n);

        Reservation* r = testList.search(id);

        if (r) {
            found++;

            if (op % 4 == 0)
                r->status = "Checked";
            else if (op % 4 == 1)
                r->status = "Reserved";
        }
    }

    end = steady_clock::now();

    long long listOps =
        duration_cast<microseconds>(end - start).count();

    start = steady_clock::now();

    for (int op = 0; op < MIXED_OPERATIONS; op++) {
        int id = 1 + ((op * 7919LL) % n);

        Reservation* r = testTree.search(id);

        if (r) {
            found++;

            if (op % 4 == 0)
                r->status = "Checked";
            else if (op % 4 == 1)
                r->status = "Reserved";
        }
    }

    end = steady_clock::now();

    long long treeOps =
        duration_cast<microseconds>(end - start).count();

    cout << "\nDATASET SIZE: " << n << " records\n";

    cout << "MIXED OPERATIONS PER STRUCTURE: "
         << MIXED_OPERATIONS << '\n';

    cout << "CSV: Structure,Records,Build_us,MixedOps,"
         << "OperationTime_us,EstimatedMemory_KB\n";

    cout << "Array," << n << ',' << arrayBuild << ','
         << MIXED_OPERATIONS << ',' << arrayOps << ','
         << (n * sizeof(Reservation)) / 1024.0 << '\n';

    cout << "LinkedList," << n << ',' << listBuild << ','
         << MIXED_OPERATIONS << ',' << listOps << ','
         << (n * sizeof(ListNode)) / 1024.0 << '\n';

    cout << "AVL," << n << ',' << treeBuild << ','
         << MIXED_OPERATIONS << ',' << treeOps << ','
         << (n * sizeof(TreeNode)) / 1024.0 << '\n';
        if (csvFile.is_open()) {
        csvFile << "Array," << n << ',' << arrayBuild << ','
                << MIXED_OPERATIONS << ',' << arrayOps << ','
                << (n * sizeof(Reservation)) / 1024.0 << '\n';

        csvFile << "LinkedList," << n << ',' << listBuild << ','
                << MIXED_OPERATIONS << ',' << listOps << ','
                << (n * sizeof(ListNode)) / 1024.0 << '\n';

        csvFile << "AVL," << n << ',' << treeBuild << ','
                << MIXED_OPERATIONS << ',' << treeOps << ','
                << (n * sizeof(TreeNode)) / 1024.0 << '\n';
    }

    cout << "Memory is an estimate; string allocations "
         << "and allocator overhead are excluded.\n";
}

void runBenchmarks() {
    cout << "\n===== PERFORMANCE BENCHMARKS =====\n";

    ofstream csvFile("benchmarks/benchmark_results.csv");
    string savedPath = "benchmarks/benchmark_results.csv";
    if (!csvFile.is_open()) {
        csvFile.open("../benchmarks/benchmark_results.csv");
        savedPath = "../benchmarks/benchmark_results.csv";
    }

    if (csvFile.is_open()) {
        csvFile << "Structure,Records,Build_us,MixedOps,OperationTime_us,EstimatedMemory_KB\n";
    }

    benchmarkOne(10000, csvFile);
    benchmarkOne(25000, csvFile);
    benchmarkOne(50000, csvFile);
    benchmarkOne(100000, csvFile);

    if (csvFile.is_open()) {
        csvFile.close();
        cout << "\nCSV log successfully exported to: " << savedPath << '\n';
    } else {
        cout << "\nWarning: Could not open benchmarks/benchmark_results.csv for writing.\n";
    }
}




int main() {
    int choice;

    do {
        cout << "\n===== STADIUM SEAT RESERVATION SYSTEM =====\n"
             << "1. Add Event\n"
             << "2. Display Events\n"
             << "3. Reserve Seat\n"
             << "4. Search Reservation\n"
             << "5. Cancel Reservation\n"
             << "6. Update Reservation Status\n"
             << "7. Check Seat Availability\n"
             << "8. Occupancy Statistics\n"
             << "9. Generate Dataset\n"
             << "10. Compare Data Structures\n"
             << "11. Run Benchmarks\n"
             << "12. Display Cancelled Reservations (Stack)\n"
             << "13. Display Waiting List (Queue)\n"
             << "0. Exit\n"
             << "Enter choice: ";

        cin >> choice;

        switch (choice) {
            case 1:
                addEvent();
                break;

            case 2:
                displayEvents();
                break;

            case 3:
                reserveSeat();
                break;

            case 4:
                searchReservation();
                break;

            case 5:
                cancelReservation();
                break;

            case 6:
                updateReservation();
                break;

            case 7:
                checkAvailability();
                break;

            case 8:
                occupancyStatistics();
                break;

            case 9:
                generateDataset();
                break;

            case 10:
                compareStructures();
                break;

            case 11:
                runBenchmarks();
                break;

            case 12:
                cancelledReservations.display();
                break;

            case 13:
                waitingList.display();
                break;

            case 0:
                cout << "Program closed.\n";
                break;

            default:
                cout << "Invalid choice.\n";
        }

    } while (choice != 0);

    return 0;
}