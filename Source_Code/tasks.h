#pragma once
#include <iostream>
#include <string>
using namespace std;

const int MAX_TASKS = 10;
const int MAX_BOOKING_TASKS = 4;

struct Task {
    int id;
    int bookingId;
    string vendor;
    string service;
    string status;
    Task* next;
};

Task* head = nullptr;
int taskCount = 0;

void insertNode(int id, int bookingId, string vendor, string service, string status) {
    Task* t = new Task;
    t->id = id;
    t->bookingId = bookingId;
    t->vendor = vendor;
    t->service = service;
    t->status = status;
    t->next = nullptr;
    if (head == nullptr) head = t;
    else {
        Task* cur = head;
        while (cur->next != nullptr) cur = cur->next;
        cur->next = t;
    }
    taskCount++;
}

bool deleteNode(int id) {
    Task* cur = head;
    Task* prev = nullptr;
    while (cur != nullptr && cur->id != id) {
        prev = cur;
        cur = cur->next;
    }
    if (cur == nullptr) return false;
    if (prev == nullptr) head = cur->next;
    else prev->next = cur->next;
    delete cur;
    taskCount--;
    return true;
}

Task* searchNode(int id) {
    for (Task* cur = head; cur != nullptr; cur = cur->next)
        if (cur->id == id) return cur;
    return nullptr;
}

int countTasksOf(int bookingId) {
    int n = 0;
    for (Task* cur = head; cur != nullptr; cur = cur->next)
        if (cur->bookingId == bookingId) n++;
    return n;
}

Task* findService(int bookingId, string service) {
    for (Task* cur = head; cur != nullptr; cur = cur->next)
        if (cur->bookingId == bookingId && cur->service == service) return cur;
    return nullptr;
}

void printTask(Task* t) {
    cout << "  Task " << t->id << " | Booking " << t->bookingId << " | " << t->service
         << " | Vendor: " << t->vendor << " | " << t->status << "\n";
}

void displayList() {
    if (head == nullptr) {
        cout << "No tasks yet.\n";
        return;
    }
    cout << "All tasks (in the order they were added):\n";
    for (Task* cur = head; cur != nullptr; cur = cur->next) printTask(cur);
    cout << "Tasks: " << taskCount << " / " << MAX_TASKS << "\n";
}

void displayTasksOf(int bookingId) {
    int n = 0;
    for (Task* cur = head; cur != nullptr; cur = cur->next)
        if (cur->bookingId == bookingId) {
            printTask(cur);
            n++;
        }
    if (n == 0) cout << "  No tasks for this booking.\n";
    else cout << "  Tasks: " << n << " / " << MAX_BOOKING_TASKS << "\n";
}

void freeList() {
    while (head != nullptr) {
        Task* t = head;
        head = head->next;
        delete t;
    }
    taskCount = 0;
}
