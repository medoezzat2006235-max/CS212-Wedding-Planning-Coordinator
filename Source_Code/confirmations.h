#pragma once
#include <iostream>
using namespace std;

const int QUEUE_SIZE = 5;

int queueArr[QUEUE_SIZE];
int front = -1;
int rear = -1;

bool isQueueEmpty() { return front == -1; }
bool isQueueFull() { return (rear + 1) % QUEUE_SIZE == front; }

int queueSize() {
    if (isQueueEmpty()) return 0;
    if (rear >= front) return rear - front + 1;
    return QUEUE_SIZE - front + rear + 1;
}

void enqueue(int taskId) {
    if (isQueueFull()) {
        cout << "Queue Overflow! The queue is full.\n";
        return;
    }
    if (isQueueEmpty()) front = 0;
    rear = (rear + 1) % QUEUE_SIZE;
    queueArr[rear] = taskId;
}

int dequeue() {
    if (isQueueEmpty()) {
        cout << "Queue Underflow! No vendors are waiting.\n";
        return -1;
    }
    int taskId = queueArr[front];
    if (front == rear) front = rear = -1;
    else front = (front + 1) % QUEUE_SIZE;
    return taskId;
}

int peekQueue() {
    if (isQueueEmpty()) return -1;
    return queueArr[front];
}

bool isInQueue(int taskId) {
    if (isQueueEmpty()) return false;
    int i = front;
    while (true) {
        if (queueArr[i] == taskId) return true;
        if (i == rear) return false;
        i = (i + 1) % QUEUE_SIZE;
    }
}

void displayQueue() {
    if (isQueueEmpty()) {
        cout << "Queue is empty. No vendors are waiting.\n";
        return;
    }
    cout << "Front -> ";
    int i = front;
    while (true) {
        cout << "[Task " << queueArr[i] << "] ";
        if (i == rear) break;
        i = (i + 1) % QUEUE_SIZE;
    }
    cout << "<- Rear\nSize: " << queueSize() << " / " << QUEUE_SIZE
         << " (front index " << front << ", rear index " << rear << ")\n";
}
