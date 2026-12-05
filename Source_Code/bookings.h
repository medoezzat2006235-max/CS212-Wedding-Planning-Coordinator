#pragma once
#include <iostream>
#include <string>
using namespace std;

struct Booking {
    int id;
    string couple;
    int day;
    int guests;
    Booking* left;
    Booking* right;
};

Booking* root = nullptr;

Booking* createBooking(int id, string couple, int day, int guests) {
    Booking* b = new Booking;
    b->id = id;
    b->couple = couple;
    b->day = day;
    b->guests = guests;
    b->left = b->right = nullptr;
    return b;
}

Booking* insertBooking(Booking* node, Booking* b) {
    if (node == nullptr) return b;
    if (b->id < node->id) node->left = insertBooking(node->left, b);
    else node->right = insertBooking(node->right, b);
    return node;
}

Booking* searchBooking(Booking* node, int id) {
    if (node == nullptr || node->id == id) return node;
    if (id < node->id) return searchBooking(node->left, id);
    return searchBooking(node->right, id);
}

Booking* findMin(Booking* node) {
    while (node->left != nullptr) node = node->left;
    return node;
}

Booking* deleteBooking(Booking* node, int id) {
    if (node == nullptr) return nullptr;
    if (id < node->id) node->left = deleteBooking(node->left, id);
    else if (id > node->id) node->right = deleteBooking(node->right, id);
    else {
        if (node->left == nullptr) {
            Booking* r = node->right;
            delete node;
            return r;
        }
        if (node->right == nullptr) {
            Booking* l = node->left;
            delete node;
            return l;
        }
        Booking* s = findMin(node->right);
        node->id = s->id;
        node->couple = s->couple;
        node->day = s->day;
        node->guests = s->guests;
        node->right = deleteBooking(node->right, s->id);
    }
    return node;
}

void printBooking(Booking* b) {
    cout << "  Booking " << b->id << ": " << b->couple << " | Day " << b->day
         << " | Guests: " << b->guests << "\n";
}

void inorder(Booking* node) {
    if (node == nullptr) return;
    inorder(node->left);
    cout << node->id << " ";
    inorder(node->right);
}

void preorder(Booking* node) {
    if (node == nullptr) return;
    cout << node->id << " ";
    preorder(node->left);
    preorder(node->right);
}

void postorder(Booking* node) {
    if (node == nullptr) return;
    postorder(node->left);
    postorder(node->right);
    cout << node->id << " ";
}

void showBookings(Booking* node) {
    if (node == nullptr) return;
    showBookings(node->left);
    printBooking(node);
    showBookings(node->right);
}

int countBookings(Booking* node) {
    if (node == nullptr) return 0;
    return 1 + countBookings(node->left) + countBookings(node->right);
}

int height(Booking* node) {
    if (node == nullptr) return 0;
    int l = height(node->left), r = height(node->right);
    return 1 + (l > r ? l : r);
}

void freeTree(Booking* node) {
    if (node == nullptr) return;
    freeTree(node->left);
    freeTree(node->right);
    delete node;
}
