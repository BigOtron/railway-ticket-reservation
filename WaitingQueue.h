/* ============================================================
 * Project : Railway Ticket Reservation & Waiting List System
 * Team    : Mutasaddilar
 * Section : 4
 * Members : Faxriddinov Husniddin - U2510116
 *           Karimov Shermukhammad - U2510108
 *           Idrisov Shohjahon - U2510137
 *           Rahmatjonov Behruz - U2510058
 *
 * File    : WaitingQueue.h
 * Owner   : U2510116 Faxriddinov Husniddin
 * Purpose : FIFO waiting list as a linked queue (declaration)
 * ============================================================ */

#ifndef WAITING_QUEUE_H
#define WAITING_QUEUE_H

// FIFO queue (First In, First Out) of ticket numbers.
//
//   front -> [1011] -> [1012] -> [1013] <- rear
//   people leave here           people join here
//
// Why a linked list and not a circular array?
//  1. A waiting passenger may cancel from the middle of the queue.
//     A linked list only changes pointers; an array would shift items.
//  2. It has no fixed size limit.
//
// In the comments below, W = number of waiting tickets.
class WaitingQueue {
private:
    struct Node {
        int ticketNo;
        Node* next;
    };

    Node* front;
    Node* rear;
    int count;

public:
    // Creates an empty queue. O(1)
    WaitingQueue();

    // Deletes every node. O(W)
    ~WaitingQueue();

    // Copying is forbidden: two queues must never delete the same nodes.
    WaitingQueue(const WaitingQueue&) = delete;
    WaitingQueue& operator=(const WaitingQueue&) = delete;

    // Adds a ticket at the rear. O(1)
    void enqueue(int ticketNo);

    // Removes the front ticket and stores it in ticketNo.
    // Returns false if the queue is empty. O(1)
    bool dequeue(int& ticketNo);

    // Reads the front ticket without removing it. False if empty. O(1)
    bool peek(int& ticketNo) const;

    // Removes a ticket from any position (the passenger gave up waiting).
    // Returns false if it is not in the queue. O(W)
    bool remove(int ticketNo);

    // Position in line: 1 = next to get a seat, 0 = not found. O(W)
    int positionOf(int ticketNo) const;

    // Copies up to max tickets into out[], in queue order.
    // Returns how many were copied. O(W)
    int copyTo(int out[], int max) const;

    // True if nobody is waiting. O(1)
    bool isEmpty() const;

    // Number of waiting tickets. O(1)
    int size() const;
};

#endif
