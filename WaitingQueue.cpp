/* ============================================================
 * Project : Railway Ticket Reservation & Waiting List System
 * Team    : Mutasaddilar
 * Section : 5
 * Members : Faxriddinov Husniddin - U2510116
 *           Karimov Shermukhammad  - U2510108
 *           Rahmatjonov Behruz - U2510058
 *           Idrisov Shohjahon - U2510137
 *
 * File    : WaitingQueue.cpp
 * Owner   : U2510116 Faxriddinov Husniddin
 * Purpose : FIFO waiting list as a linked queue (implementation)
 * ============================================================ */

#include "WaitingQueue.h"

// Creates an empty queue. O(1)
WaitingQueue::WaitingQueue() : front(nullptr), rear(nullptr), count(0) {}

// Dequeues until nothing is left, which deletes every node. O(W)
WaitingQueue::~WaitingQueue() {
    int ignored;
    while (dequeue(ignored)) {
    }
}

// Adds a ticket at the rear. O(1)
void WaitingQueue::enqueue(int ticketNo) {
    Node* node = new Node{ticketNo, nullptr};
    if (rear == nullptr) {
        front = node;       // the queue was empty
    } else {
        rear->next = node;  // link after the old last node
    }
    rear = node;
    count++;
}

// Removes the front ticket. O(1)
bool WaitingQueue::dequeue(int& ticketNo) {
    if (front == nullptr) {
        return false;  // empty queue
    }

    Node* oldFront = front;
    ticketNo = oldFront->ticketNo;
    front = front->next;
    if (front == nullptr) {
        rear = nullptr;  // we removed the only node
    }
    delete oldFront;
    count--;
    return true;
}

// Reads the front ticket without removing it. O(1)
bool WaitingQueue::peek(int& ticketNo) const {
    if (front == nullptr) {
        return false;
    }
    ticketNo = front->ticketNo;
    return true;
}

// Removes a ticket from any position. O(W)
bool WaitingQueue::remove(int ticketNo) {
    Node* previous = nullptr;
    Node* current = front;
    while (current != nullptr && current->ticketNo != ticketNo) {
        previous = current;
        current = current->next;
    }
    if (current == nullptr) {
        return false;  // not in the queue
    }

    if (previous == nullptr) {
        front = current->next;           // removing the first node
    } else {
        previous->next = current->next;  // skip over the node
    }
    if (current == rear) {
        rear = previous;                 // removing the last node
    }
    delete current;
    count--;
    return true;
}

// Counts nodes until the ticket is found. O(W)
int WaitingQueue::positionOf(int ticketNo) const {
    int position = 1;
    for (Node* current = front; current != nullptr; current = current->next) {
        if (current->ticketNo == ticketNo) {
            return position;
        }
        position++;
    }
    return 0;
}

// Copies tickets into out[], front first. O(W)
int WaitingQueue::copyTo(int out[], int max) const {
    int copied = 0;
    Node* current = front;
    while (current != nullptr && copied < max) {
        out[copied] = current->ticketNo;
        copied++;
        current = current->next;
    }
    return copied;
}

// True if nobody is waiting. O(1)
bool WaitingQueue::isEmpty() const {
    return front == nullptr;
}

// Number of waiting tickets. O(1)
int WaitingQueue::size() const {
    return count;
}
