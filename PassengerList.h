/* ============================================================
 * Project : Railway Ticket Reservation & Waiting List System
 * Team    : [TEAM NAME]
 * Section : 5
 * Members : [Member 1 Name] - [Student ID]
 *           [Member 2 Name] - [Student ID]
 *           [Member 3 Name] - [Student ID]
 *           [Member 4 Name] - [Student ID]
 *
 * File    : PassengerList.h
 * Owner   : Member 1
 * Purpose : Doubly linked list of passenger records (declaration)
 * ============================================================ */

#ifndef PASSENGER_LIST_H
#define PASSENGER_LIST_H

#include <string>

// One passenger record.
struct Passenger {
    int id;             // unique
    std::string name;
    int age;
    std::string phone;  // digits only
};

// Doubly linked list. Each node knows the node before it and after it,
// so a node can be unlinked in O(1) once we have found it.
//
//   head -> [A] <-> [B] <-> [C] <- tail
//
// In the comments below, P = number of passengers.
class PassengerList {
private:
    struct Node {
        Passenger data;
        Node* prev;
        Node* next;
    };

    Node* head;
    Node* tail;
    int count;

    // Returns the node with this ID, or nullptr. O(P)
    Node* findNode(int id) const;

public:
    // Creates an empty list. O(1)
    PassengerList();

    // Deletes every node. O(P)
    ~PassengerList();

    // Copying is forbidden: two lists must never delete the same nodes.
    PassengerList(const PassengerList&) = delete;
    PassengerList& operator=(const PassengerList&) = delete;

    // Adds a passenger at the tail. Returns false if the ID already exists.
    // O(P) because of the duplicate check (the linking itself is O(1)).
    bool add(const Passenger& p);

    // Returns a pointer to the passenger, or nullptr if not found. O(P)
    Passenger* find(int id);

    // Changes the name, age and phone. Returns false if not found. O(P)
    bool update(int id, const std::string& name, int age, const std::string& phone);

    // Removes a passenger. Returns false if not found.
    // O(P) to find the node, O(1) to unlink it.
    bool remove(int id);

    // Prints all passengers as a table. O(P)
    void display() const;

    // True if there are no passengers. O(1)
    bool isEmpty() const;

    // Number of passengers. O(1)
    int size() const;
};

#endif
