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

#include "CancelStack.h"

#include <iomanip>
#include <iostream>

#include "Utils.h"

// Creates an empty stack. O(1)
CancelStack::CancelStack() : top(nullptr), count(0) {}

// Pops until nothing is left, which deletes every node. O(H)
CancelStack::~CancelStack() {
    CancelRecord ignored;
    while (pop(ignored)) {
    }
}

// Puts a record on top. O(1)
void CancelStack::push(const CancelRecord& r) {
    top = new Node{r, top};  // the new node points down to the old top
    count++;
}

// Removes the top record. O(1)
bool CancelStack::pop(CancelRecord& r) {
    if (top == nullptr) {
        return false;  // empty stack
    }

    Node* oldTop = top;
    r = oldTop->data;
    top = top->next;
    delete oldTop;
    count--;
    return true;
}

// Reads the top record without removing it. O(1)
bool CancelStack::peek(CancelRecord& r) const {
    if (top == nullptr) {
        return false;
    }
    r = top->data;
    return true;
}

// Prints from top to bottom, so the newest comes first. O(H)
void CancelStack::display() const {
    if (isEmpty()) {
        std::cout << "No cancellations yet.\n";
        return;
    }

    std::cout << std::left << std::setw(6) << "No." << std::setw(9) << "Ticket"
              << std::setw(9) << "Pass.ID" << std::setw(32) << "Name"
              << std::setw(7) << "Seat" << "Was\n";
    std::cout << std::string(72, '-') << "\n";
    int number = 1;
    for (Node* current = top; current != nullptr; current = current->next) {
        const CancelRecord& r = current->data;
        std::string seat = (r.seatNo == 0) ? "-" : std::to_string(r.seatNo);
        std::cout << std::left << std::setw(6) << number << std::setw(9) << r.ticketNo
                  << std::setw(9) << r.passengerId << std::setw(32) << r.passengerName
                  << std::setw(7) << seat << statusText(r.oldStatus) << "\n";
        number++;
    }
    std::cout << "Total: " << count << " (most recent first)\n";
}

// True if there are no cancellations. O(1)
bool CancelStack::isEmpty() const {
    return top == nullptr;
}

// Number of cancellations. O(1)
int CancelStack::size() const {
    return count;
}
