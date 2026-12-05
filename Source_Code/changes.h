#pragma once
#include <iostream>
#include <string>
using namespace std;

const int STACK_SIZE = 5;

struct Change {
    string type;
    int taskId;
    int bookingId;
    string vendor;
    string service;
};

Change stackArr[STACK_SIZE];
int top = -1;

bool isStackEmpty() { return top == -1; }
bool isStackFull() { return top == STACK_SIZE - 1; }
int stackSize() { return top + 1; }

void printChange(Change c) {
    if (c.type == "VENDOR")
        cout << "Vendor change of task " << c.taskId << " (booking " << c.bookingId
             << ", " << c.service << "), old vendor: " << c.vendor << "\n";
    else
        cout << "Cancel of task " << c.taskId << " (booking " << c.bookingId
             << ", " << c.service << ", vendor " << c.vendor << ")\n";
}

void push(Change c) {
    if (isStackFull()) {
        cout << "History is full. The oldest change was dropped: ";
        printChange(stackArr[0]);
        for (int i = 0; i < top; i++)
            stackArr[i] = stackArr[i + 1];
        top--;
    }
    top++;
    stackArr[top] = c;
}

Change pop() {
    Change empty = { "", 0, 0, "", "" };
    if (isStackEmpty()) {
        cout << "Stack Underflow! Nothing to undo.\n";
        return empty;
    }
    Change c = stackArr[top];
    top--;
    return c;
}

Change peekStack() {
    Change empty = { "", 0, 0, "", "" };
    if (isStackEmpty()) return empty;
    return stackArr[top];
}

int removeHistory(int bookingId, int taskId) {
    int kept = 0, removed = 0;
    for (int i = 0; i <= top; i++) {
        bool match = (bookingId != 0 && stackArr[i].bookingId == bookingId) ||
                     (taskId != 0 && stackArr[i].taskId == taskId);
        if (match) removed++;
        else stackArr[kept++] = stackArr[i];
    }
    top = kept - 1;
    return removed;
}

void displayStack() {
    if (isStackEmpty()) {
        cout << "History is empty.\n";
        return;
    }
    cout << "Change history (newest first):\n";
    for (int i = top; i >= 0; i--) {
        cout << "  " << (top - i + 1) << ". ";
        printChange(stackArr[i]);
    }
    cout << "Size: " << stackSize() << " / " << STACK_SIZE << "\n";
}
