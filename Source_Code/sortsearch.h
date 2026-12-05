#pragma once
#include <iostream>
#include <string>
#include "tasks.h"
using namespace std;

int listToArray(Task* arr[]) {
    int n = 0;
    for (Task* cur = head; cur != nullptr; cur = cur->next) arr[n++] = cur;
    return n;
}

void insertionSort(Task* arr[], int n) {
    for (int i = 1; i < n; i++) {
        Task* key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j]->service > key->service) {
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = key;
    }
}

int binarySearch(Task* arr[], int n, string service) {
    int low = 0, high = n - 1, step = 1;
    while (low <= high) {
        int mid = (low + high) / 2;
        cout << "  Step " << step++ << ": low=" << low << " high=" << high
             << " mid=" << mid << " (" << arr[mid]->service << ")\n";
        if (arr[mid]->service == service) return mid;
        if (arr[mid]->service < service) low = mid + 1;
        else high = mid - 1;
    }
    return -1;
}

void showAllMatches(Task* arr[], int n, int index) {
    int first = index, last = index;
    while (first > 0 && arr[first - 1]->service == arr[index]->service) first--;
    while (last < n - 1 && arr[last + 1]->service == arr[index]->service) last++;
    cout << "Found " << (last - first + 1) << " task(s) with service "
         << arr[index]->service << ":\n";
    for (int i = first; i <= last; i++) printTask(arr[i]);
}
