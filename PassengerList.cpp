/* ============================================================
 * Project : Railway Ticket Reservation & Waiting List System
 * Team    : [TEAM NAME]
 * Section : 5
 * Members : [Member 1 Name] - [Student ID]
 *           [Member 2 Name] - [Student ID]
 *           [Member 3 Name] - [Student ID]
 *           [Member 4 Name] - [Student ID]
 *
 * File    : PassengerList.cpp
 * Owner   : Member 1
 * Purpose : Doubly linked list of passenger records (implementation)
 * ============================================================ */

#include "PassengerList.h"

#include <iomanip>
#include <iostream>

// Creates an empty list. O(1)
PassengerList::PassengerList() : head(nullptr), tail(nullptr), count(0) {}

// Deletes every node, from head to tail. O(P)
PassengerList::~PassengerList() {
    Node* current = head;
    while (current != nullptr) {
        Node* next = current->next;  // save it before deleting the node
        delete current;
        current = next;
    }
}

// Walks the list until the ID matches. O(P)
PassengerList::Node* PassengerList::findNode(int id) const {
    Node* current = head;
    while (current != nullptr) {
        if (current->data.id == id) {
            return current;
        }
        current = current->next;
    }
    return nullptr;
}

// Adds a passenger at the tail, unless the ID exists. O(P)
bool PassengerList::add(const Passenger& p) {
    if (findNode(p.id) != nullptr) {
        return false;  // duplicate ID
    }

    Node* node = new Node{p, tail, nullptr};  // prev = old tail, next = nothing
    if (tail == nullptr) {
        head = node;        // the list was empty
    } else {
        tail->next = node;  // link the old last node to the new one
    }
    tail = node;
    count++;
    return true;
}

// Returns a pointer to the stored passenger, or nullptr. O(P)
Passenger* PassengerList::find(int id) {
    Node* node = findNode(id);
    if (node == nullptr) {
        return nullptr;
    }
    return &node->data;
}

// Finds the passenger and replaces the editable fields. O(P)
bool PassengerList::update(int id, const std::string& name, int age,
                           const std::string& phone) {
    Node* node = findNode(id);
    if (node == nullptr) {
        return false;
    }
    node->data.name = name;
    node->data.age = age;
    node->data.phone = phone;
    return true;
}

// Finds the node, unlinks it from its neighbours and deletes it. O(P)
bool PassengerList::remove(int id) {
    Node* node = findNode(id);
    if (node == nullptr) {
        return false;
    }

    // Link the previous node to the next one (or move the head).
    if (node->prev == nullptr) {
        head = node->next;
    } else {
        node->prev->next = node->next;
    }

    // Link the next node back to the previous one (or move the tail).
    if (node->next == nullptr) {
        tail = node->prev;
    } else {
        node->next->prev = node->prev;
    }

    delete node;
    count--;
    return true;
}

// Prints all passengers in the order they were added. O(P)
void PassengerList::display() const {
    if (isEmpty()) {
        std::cout << "No passengers yet.\n";
        return;
    }

    std::cout << std::left << std::setw(8) << "ID" << std::setw(32) << "Name"
              << std::setw(6) << "Age" << "Phone\n";
    std::cout << std::string(61, '-') << "\n";
    for (Node* current = head; current != nullptr; current = current->next) {
        const Passenger& p = current->data;
        std::cout << std::left << std::setw(8) << p.id << std::setw(32) << p.name
                  << std::setw(6) << p.age << p.phone << "\n";
    }
    std::cout << "Total: " << count << "\n";
}

// True if there are no passengers. O(1)
bool PassengerList::isEmpty() const {
    return head == nullptr;
}

// Number of passengers. O(1)
int PassengerList::size() const {
    return count;
}
