/* ============================================================
* Project : Railway Ticket Reservation & Waiting List System
 * Team    : Mutasaddilar
 * Section : 4
 * Members : Karimov Shermukhammad - U2510108
 *           Rahmatjonov Behruz    - U2510058
 *           Idrisov Shohjahon     - U2510137
 *           Faxriddinov Husniddin - U2510116
 *
 * File    : CancelStack.h
 * Owner   : Idrisov Shohjahon
 * Purpose : LIFO cancelled-ticket history as a linked stack (declaration)
 * ============================================================ */

#ifndef CANCEL_STACK_H
#define CANCEL_STACK_H

#include <string>

// State of a ticket. It lives here because both the stack and the
// booking system need it.
enum class Status { CONFIRMED, WAITING, CANCELLED };

// One cancelled ticket.
struct CancelRecord {
    int ticketNo;
    int passengerId;
    std::string passengerName;  // a copy, in case the passenger is deleted later
    int seatNo;                 // seat given up, 0 if there was none
    Status oldStatus;           // CONFIRMED or WAITING
};

// LIFO stack (Last In, First Out) of cancelled tickets.
//
//   top -> [newest] -> [older] -> [oldest]
//
// The top is the head of a singly linked list, so push, pop and peek are O(1).
// In the comments below, H = number of cancellations in the history.
class CancelStack {
private:
    struct Node {
        CancelRecord data;
        Node* next;  // the node below this one
    };

    Node* top;
    int count;

public:
    // Creates an empty stack. O(1)
    CancelStack();

    // Deletes every node. O(H)
    ~CancelStack();

    // Copying is forbidden: two stacks must never delete the same nodes.
    CancelStack(const CancelStack&) = delete;
    CancelStack& operator=(const CancelStack&) = delete;

    // Puts a record on top. O(1)
    void push(const CancelRecord& r);

    // Removes the top record and stores it in r. False if empty. O(1)
    // The history is never erased by the user; the destructor uses this.
    bool pop(CancelRecord& r);

    // Reads the top record (the last cancellation). False if empty. O(1)
    bool peek(CancelRecord& r) const;

    // Prints all records, most recent first. O(H)
    void display() const;

    // True if there are no cancellations. O(1)
    bool isEmpty() const;

    // Number of cancellations. O(1)
    int size() const;
};

#endif
