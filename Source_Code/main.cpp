#include <iostream>
#include <string>
#include "bookings.h"
#include "tasks.h"
#include "confirmations.h"
#include "changes.h"
#include "sortsearch.h"
using namespace std;

const int MAX_ID = 99999;
const int MAX_GUESTS = 2000;
bool inputEnded = false;

string readLine() {
    string line;
    if (!getline(cin, line)) {
        inputEnded = true;
        return "";
    }
    if (!line.empty() && line[line.size() - 1] == '\r') line.erase(line.size() - 1);
    return line;
}

string trim(string s) {
    size_t first = s.find_first_not_of(" \t");
    if (first == string::npos) return "";
    size_t last = s.find_last_not_of(" \t");
    return s.substr(first, last - first + 1);
}

int readNumber(int low, int high) {
    while (true) {
        string s = trim(readLine());
        if (inputEnded) return low;
        bool ok = !s.empty() && s.size() <= 9;
        for (size_t i = 0; i < s.size() && ok; i++)
            if (s[i] < '0' || s[i] > '9') ok = false;
        if (!ok) {
            cout << "Invalid input. Enter a whole number: ";
            continue;
        }
        int value = stoi(s);
        if (value < low || value > high) {
            cout << "Out of range. Enter a number from " << low << " to " << high << ": ";
            continue;
        }
        return value;
    }
}

string readWord() {
    while (true) {
        string s = trim(readLine());
        if (inputEnded) return "";
        string error = "";
        if (s.empty()) error = "Empty input.";
        else if (s.find(' ') != string::npos || s.find('\t') != string::npos)
            error = "Enter one word only.";
        else if (s.size() > 20) error = "Too long (max 20 letters).";
        else {
            for (size_t i = 0; i < s.size(); i++) {
                bool letter = (s[i] >= 'a' && s[i] <= 'z') || (s[i] >= 'A' && s[i] <= 'Z');
                if (!letter) error = "Letters only.";
            }
        }
        if (error != "") {
            cout << error << " Try again: ";
            continue;
        }
        for (size_t i = 0; i < s.size(); i++) {
            if (i == 0 && s[i] >= 'a' && s[i] <= 'z') s[i] = char(s[i] - 32);
            if (i > 0 && s[i] >= 'A' && s[i] <= 'Z') s[i] = char(s[i] + 32);
        }
        return s;
    }
}

Booking* askBooking() {
    cout << "Booking ID: ";
    int id = readNumber(1, MAX_ID);
    if (inputEnded) return nullptr;
    Booking* b = searchBooking(root, id);
    if (b == nullptr) cout << "Booking " << id << " not found.\n";
    return b;
}

Task* askTask() {
    cout << "Task ID: ";
    int id = readNumber(1, MAX_ID);
    if (inputEnded) return nullptr;
    Task* t = searchNode(id);
    if (t == nullptr) cout << "Task " << id << " not found.\n";
    return t;
}

void addBooking() {
    cout << "Booking ID (1-" << MAX_ID << "): ";
    int id = readNumber(1, MAX_ID);
    if (inputEnded) return;
    if (searchBooking(root, id) != nullptr) {
        cout << "Booking ID " << id << " already exists. Duplicate IDs are not allowed.\n";
        return;
    }
    cout << "Couple name (one word): ";
    string couple = readWord();
    if (inputEnded) return;
    cout << "Wedding day number (1-365): ";
    int day = readNumber(1, 365);
    if (inputEnded) return;
    cout << "Guests count (1-" << MAX_GUESTS << "): ";
    int guests = readNumber(1, MAX_GUESTS);
    if (inputEnded) return;
    root = insertBooking(root, createBooking(id, couple, day, guests));
    cout << "Booking " << id << " added.\n";
}

void updateBooking() {
    if (root == nullptr) {
        cout << "No bookings yet.\n";
        return;
    }
    Booking* b = askBooking();
    if (b == nullptr) return;
    printBooking(b);
    cout << "Update: 1. Couple name  2. Wedding day  3. Guests count\nChoice: ";
    int choice = readNumber(1, 3);
    if (inputEnded) return;
    if (choice == 1) {
        cout << "New couple name: ";
        string couple = readWord();
        if (inputEnded) return;
        b->couple = couple;
    } else if (choice == 2) {
        cout << "New wedding day (1-365): ";
        int day = readNumber(1, 365);
        if (inputEnded) return;
        b->day = day;
    } else {
        cout << "New guests count (1-" << MAX_GUESTS << "): ";
        int guests = readNumber(1, MAX_GUESTS);
        if (inputEnded) return;
        b->guests = guests;
    }
    cout << "Booking " << b->id << " updated:\n";
    printBooking(b);
}

void removeBooking() {
    if (root == nullptr) {
        cout << "No bookings yet.\n";
        return;
    }
    Booking* b = askBooking();
    if (b == nullptr) return;
    int id = b->id;
    int n = countTasksOf(id);
    if (n > 0) {
        cout << "Booking " << id << " still has " << n << " task(s). Cancel them first.\n";
        return;
    }
    int removed = removeHistory(id, 0);
    root = deleteBooking(root, id);
    cout << "Booking " << id << " deleted.\n";
    if (removed > 0)
        cout << removed << " old change record(s) of this booking"
             << " were removed from history.\n";
}

void findBooking() {
    if (root == nullptr) {
        cout << "No bookings yet.\n";
        return;
    }
    Booking* b = askBooking();
    if (b == nullptr) return;
    cout << "Found:\n";
    printBooking(b);
    displayTasksOf(b->id);
}

void showTraversals() {
    if (root == nullptr) {
        cout << "No bookings yet.\n";
        return;
    }
    cout << "Inorder:   ";
    inorder(root);
    cout << "\nPreorder:  ";
    preorder(root);
    cout << "\nPostorder: ";
    postorder(root);
    cout << "\nAll bookings (sorted by ID):\n";
    showBookings(root);
    cout << "Bookings: " << countBookings(root) << " | Tree height: " << height(root) << "\n";
}

void addTask() {
    if (root == nullptr) {
        cout << "No bookings yet. Add a booking first.\n";
        return;
    }
    if (taskCount == MAX_TASKS) {
        cout << "Task list is full (" << MAX_TASKS << " / " << MAX_TASKS << ").\n";
        return;
    }
    if (isQueueFull()) {
        cout << "Confirmation queue is full (" << QUEUE_SIZE << " / " << QUEUE_SIZE
             << "). Confirm a vendor first.\n";
        return;
    }
    Booking* b = askBooking();
    if (b == nullptr) return;
    if (countTasksOf(b->id) == MAX_BOOKING_TASKS) {
        cout << "Booking " << b->id << " already has " << MAX_BOOKING_TASKS
             << " tasks (the maximum).\n";
        return;
    }
    cout << "Task ID (1-" << MAX_ID << "): ";
    int id = readNumber(1, MAX_ID);
    if (inputEnded) return;
    if (searchNode(id) != nullptr) {
        cout << "Task ID " << id << " already exists. Duplicate IDs are not allowed.\n";
        return;
    }
    cout << "Vendor name (one word): ";
    string vendor = readWord();
    if (inputEnded) return;
    cout << "Service (one word, e.g. Catering): ";
    string service = readWord();
    if (inputEnded) return;
    if (findService(b->id, service) != nullptr) {
        cout << "Booking " << b->id << " already has a " << service << " task.\n";
        return;
    }
    insertNode(id, b->id, vendor, service, "Pending");
    enqueue(id);
    cout << "Task " << id << " added. Waiting for vendor confirmation (queue "
         << queueSize() << " / " << QUEUE_SIZE << ").\n";
}

void findTask() {
    if (head == nullptr) {
        cout << "No tasks yet.\n";
        return;
    }
    Task* t = askTask();
    if (t == nullptr) return;
    cout << "Found:\n";
    printTask(t);
}

void showTasksOfBooking() {
    if (root == nullptr) {
        cout << "No bookings yet.\n";
        return;
    }
    Booking* b = askBooking();
    if (b == nullptr) return;
    printBooking(b);
    displayTasksOf(b->id);
}

void confirmNext() {
    if (isQueueEmpty()) {
        cout << "No vendors are waiting for confirmation.\n";
        return;
    }
    Task* t = searchNode(dequeue());
    t->status = "Confirmed";
    cout << "Vendor " << t->vendor << " confirmed for task " << t->id << " (" << t->service
         << ", booking " << t->bookingId << ").\n";
    cout << "Still waiting: " << queueSize() << "\n";
}

void showFront() {
    if (isQueueEmpty()) {
        cout << "Queue is empty. No vendors are waiting.\n";
        return;
    }
    cout << "Next to confirm:\n";
    printTask(searchNode(peekQueue()));
}

bool isWaiting(Task* t) {
    if (isInQueue(t->id)) {
        cout << "Task " << t->id << " is waiting for confirmation. Confirm it first.\n";
        return true;
    }
    return false;
}

void changeVendor() {
    if (head == nullptr) {
        cout << "No tasks yet.\n";
        return;
    }
    Task* t = askTask();
    if (t == nullptr || isWaiting(t)) return;
    cout << "New vendor name (one word): ";
    string vendor = readWord();
    if (inputEnded) return;
    if (vendor == t->vendor) {
        cout << "The vendor is already " << vendor << ". Nothing changed.\n";
        return;
    }
    Change c = { "VENDOR", t->id, t->bookingId, t->vendor, t->service };
    push(c);
    cout << "Task " << t->id << ": vendor changed from " << t->vendor
         << " to " << vendor << ".\n";
    t->vendor = vendor;
}

void cancelTask() {
    if (head == nullptr) {
        cout << "No tasks yet.\n";
        return;
    }
    Task* t = askTask();
    if (t == nullptr || isWaiting(t)) return;
    Change c = { "CANCEL", t->id, t->bookingId, t->vendor, t->service };
    int removed = removeHistory(0, t->id);
    if (removed > 0)
        cout << removed << " older change record(s) of task " << t->id
             << " were removed from history.\n";
    push(c);
    deleteNode(t->id);
    cout << "Task " << c.taskId << " cancelled.\n";
}

void undoChange() {
    if (isStackEmpty()) {
        cout << "History is empty. Nothing to undo.\n";
        return;
    }
    Change c = peekStack();
    string reason = "";
    if (c.type == "VENDOR") {
        if (searchNode(c.taskId) == nullptr)
            reason = "task " + to_string(c.taskId) + " no longer exists";
    } else {
        if (searchBooking(root, c.bookingId) == nullptr)
            reason = "booking " + to_string(c.bookingId) + " was deleted";
        else if (searchNode(c.taskId) != nullptr)
            reason = "task ID " + to_string(c.taskId) + " is used again by a new task";
        else if (countTasksOf(c.bookingId) == MAX_BOOKING_TASKS)
            reason = "booking " + to_string(c.bookingId) + " already has "
                     + to_string(MAX_BOOKING_TASKS) + " tasks";
        else if (findService(c.bookingId, c.service) != nullptr)
            reason = "booking " + to_string(c.bookingId) + " already has a "
                     + c.service + " task";
        else if (taskCount == MAX_TASKS) reason = "the task list is full";
        else if (isQueueFull()) reason = "the confirmation queue is full";
    }
    pop();
    if (reason != "") {
        cout << "Undo refused: " << reason << ".\nThe change was removed from history.\n";
        return;
    }
    if (c.type == "VENDOR") {
        Task* t = searchNode(c.taskId);
        cout << "Undo: task " << t->id << " vendor is back to " << c.vendor
             << " (was " << t->vendor << ").\n";
        t->vendor = c.vendor;
    } else {
        insertNode(c.taskId, c.bookingId, c.vendor, c.service, "Pending");
        enqueue(c.taskId);
        cout << "Undo: task " << c.taskId << " restored. The vendor must confirm again (queue "
             << queueSize() << " / " << QUEUE_SIZE << ").\n";
    }
}

void showLastChange() {
    if (isStackEmpty()) {
        cout << "History is empty.\n";
        return;
    }
    cout << "Last change: ";
    printChange(peekStack());
}

void sortTasks() {
    Task* arr[MAX_TASKS];
    int n = listToArray(arr);
    if (n == 0) {
        cout << "No tasks to sort.\n";
        return;
    }
    insertionSort(arr, n);
    cout << "Tasks sorted by service (Insertion Sort):\n";
    for (int i = 0; i < n; i++) printTask(arr[i]);
}

void searchService() {
    if (head == nullptr) {
        cout << "No tasks yet.\n";
        return;
    }
    cout << "Service to search: ";
    string service = readWord();
    if (inputEnded) return;
    Task* arr[MAX_TASKS];
    int n = listToArray(arr);
    insertionSort(arr, n);
    cout << "Binary Search for " << service << " in " << n << " sorted task(s):\n";
    int index = binarySearch(arr, n, service);
    if (index == -1) cout << "No task with service " << service << ".\n";
    else showAllMatches(arr, n, index);
}

void showSummary() {
    int confirmed = 0;
    for (Task* cur = head; cur != nullptr; cur = cur->next)
        if (cur->status == "Confirmed") confirmed++;
    cout << "Summary:\n";
    cout << "  Bookings (BST):         " << countBookings(root)
         << " (height " << height(root) << ")\n";
    cout << "  Tasks (Linked List):    " << taskCount << " / " << MAX_TASKS
         << " (" << confirmed << " confirmed, " << taskCount - confirmed << " pending)\n";
    cout << "  Waiting (Queue):        " << queueSize() << " / " << QUEUE_SIZE << "\n";
    cout << "  Change history (Stack): " << stackSize() << " / " << STACK_SIZE << "\n";
}

void loadSampleData() {
    if (root != nullptr || head != nullptr || !isStackEmpty()) {
        cout << "Sample data can only be loaded when the program is empty.\n";
        return;
    }
    int ids[] = { 50, 30, 70, 20, 40, 60, 80 };
    string couples[] = { "Ahmed", "Omar", "Karim", "Youssef", "Mostafa", "Tarek", "Ziad" };
    int days[] = { 120, 45, 200, 10, 90, 150, 300 };
    int guests[] = { 300, 150, 400, 80, 220, 180, 500 };
    for (int i = 0; i < 7; i++)
        root = insertBooking(root, createBooking(ids[i], couples[i], days[i], guests[i]));
    insertNode(1, 50, "Royal", "Hall", "Confirmed");
    insertNode(2, 50, "Lens", "Photography", "Confirmed");
    insertNode(3, 30, "Taste", "Catering", "Confirmed");
    insertNode(4, 70, "Bloom", "Flowers", "Pending");
    insertNode(5, 50, "Beats", "Music", "Pending");
    insertNode(6, 30, "Melody", "Music", "Confirmed");
    enqueue(4);
    enqueue(5);
    cout << "Sample data loaded: 7 bookings, 6 tasks, 2 vendors waiting.\n";
}

void showMenu() {
    cout << "\n===== Wedding Planning Coordinator =====\n";
    cout << "--- Bookings (BST) ---\n";
    cout << " 1. Add booking\n 2. Update booking\n 3. Delete booking\n";
    cout << " 4. Search booking by ID\n 5. Show all bookings (traversals)\n";
    cout << "--- Tasks and Vendors (Linked List) ---\n";
    cout << " 6. Add task\n 7. Search task by ID\n 8. Show all tasks\n";
    cout << " 9. Show tasks of a booking\n";
    cout << "--- Vendor Confirmations (Queue) ---\n";
    cout << "10. Confirm next vendor\n11. Show next to confirm\n12. Show confirmation queue\n";
    cout << "--- Change Requests (Stack) ---\n";
    cout << "13. Change vendor of a task\n14. Cancel a task\n15. Undo last change\n";
    cout << "16. Show last change\n17. Show change history\n";
    cout << "--- Sort and Search ---\n";
    cout << "18. Sort tasks by service\n19. Search tasks by service\n";
    cout << "--- Other ---\n";
    cout << "20. Summary\n21. Load sample data\n 0. Exit\n";
    cout << "Enter your choice: ";
}

int main() {
    int choice;
    do {
        showMenu();
        choice = readNumber(0, 21);
        if (inputEnded) break;
        switch (choice) {
        case 1: addBooking(); break;
        case 2: updateBooking(); break;
        case 3: removeBooking(); break;
        case 4: findBooking(); break;
        case 5: showTraversals(); break;
        case 6: addTask(); break;
        case 7: findTask(); break;
        case 8: displayList(); break;
        case 9: showTasksOfBooking(); break;
        case 10: confirmNext(); break;
        case 11: showFront(); break;
        case 12: displayQueue(); break;
        case 13: changeVendor(); break;
        case 14: cancelTask(); break;
        case 15: undoChange(); break;
        case 16: showLastChange(); break;
        case 17: displayStack(); break;
        case 18: sortTasks(); break;
        case 19: searchService(); break;
        case 20: showSummary(); break;
        case 21: loadSampleData(); break;
        case 0: break;
        }
    } while (choice != 0 && !inputEnded);

    if (inputEnded) cout << "\nInput ended.";
    cout << "\nExiting program. Goodbye!\n";
    freeTree(root);
    freeList();
    return 0;
}
