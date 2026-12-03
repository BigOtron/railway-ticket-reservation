/* ============================================================
 * Project : Railway Ticket Reservation & Waiting List System
 * Team    : [Mutasaddilar]
 * Section : 4
 * Members : [Rahmatjonov Behruz] - [U2510058]
 *           [Karimov Shermukhammad] - [U2510108]
 *           [Idrisov Shohjahon] - [U2510137]
 *           [Faxriddinov Husniddin] - [U2510116]
 *
 * File    : BookingSystem.h
 * Owner   : Rahmatjonov Behruz
 * Purpose : Seats, booking, cancelling, searching, sorting (declaration)
 * ============================================================ */

#ifndef BOOKING_SYSTEM_H
#define BOOKING_SYSTEM_H

#include <string>

#include "CancelStack.h"
#include "PassengerList.h"
#include "WaitingQueue.h"

const int CAPACITY = 10;         // seats on the train
const int MAX_BOOKINGS = 500;    // most booking records in one run
const int FIRST_TICKET = 1001;   // number of the first ticket

// One booking record (a ticket).
struct Booking {
    int ticketNo;               // unique, never reused
    int passengerId;
    std::string passengerName;  // a copy, so old records survive a passenger delete
    int seatNo;                 // 1..CAPACITY, or 0 if there is no seat
    Status status;
};

// One seat. Seat number s is stored at index s - 1.
struct Seat {
    bool occupied;
    int ticketNo;  // 0 when the seat is free
};

enum class BookResult { CONFIRMED, WAITING, NO_PASSENGER, ALREADY_ACTIVE, RECORDS_FULL };
enum class CancelResult { CANCELLED, NOT_FOUND, ALREADY_CANCELLED };
enum class SortKey { NAME, TICKET };
enum class SortAlgo { MERGE, INSERTION };

// Prints n bookings as a table. O(n)
void printBookings(const Booking arr[], int n);

// Holds the seat array, the booking array, the waiting queue and the cancel
// stack, and applies the booking rules.
//
// Letters used in the time complexities:
//   C = seats, N = booking records, P = passengers,
//   W = waiting tickets, H = cancellations
class BookingSystem {
private:
    PassengerList& passengers;       // owned by main()
    Seat seats[CAPACITY];            // array: the seat map
    Booking bookings[MAX_BOOKINGS];  // array: every ticket ever made
    int bookingCount;                // how many records are in use
    int nextTicket;                  // only goes up, so numbers are never reused
    WaitingQueue waiting;            // queue: who gets the next free seat
    CancelStack history;             // stack: cancelled tickets

    // Index of a ticket in bookings[], or -1. Linear search. O(N)
    int findIndex(int ticketNo) const;

    // Index of the passenger's CONFIRMED or WAITING booking, or -1. O(N)
    int findActive(int passengerId) const;

    // Index of the first free seat, or -1 if the train is full. O(C)
    int findFreeSeat() const;

    // Gives a free seat to the first waiting ticket.
    // Returns that ticket number, or 0 if nobody is waiting. O(N)
    int promoteNext(int seatIndex);

    // Returns a new copy of all bookings. The caller must delete[] it. O(N)
    Booking* copyBookings() const;

    // True if a must come before b. Adds 1 to comparisons. O(1) for tickets;
    // for names it depends only on the (short) name length.
    static bool comesBefore(const Booking& a, const Booking& b, SortKey key,
                            long& comparisons);

    // Merge sort of arr[left..right]. Time O(N log N), extra memory O(N)
    static void mergeSort(Booking arr[], Booking temp[], int left, int right,
                          SortKey key, long& comparisons);

    // Merges sorted arr[left..mid] and arr[mid+1..right]. O(right - left + 1)
    static void merge(Booking arr[], Booking temp[], int left, int mid, int right,
                      SortKey key, long& comparisons);

    // Insertion sort. Worst and average O(N^2), best (already sorted) O(N)
    static void insertionSort(Booking arr[], int n, SortKey key, long& comparisons);

public:
    // Starts with all seats free. O(C + MAX_BOOKINGS), done only once
    explicit BookingSystem(PassengerList& list);

    // Copying is forbidden (the queue and stack cannot be copied either).
    BookingSystem(const BookingSystem&) = delete;
    BookingSystem& operator=(const BookingSystem&) = delete;

    // Books a seat, or joins the waiting queue if the train is full.
    // ticketNo receives the new ticket number. O(P + N + C)
    BookResult book(int passengerId, int& ticketNo);

    // Cancels a ticket and promotes the next waiting passenger.
    // promotedTicket receives the promoted ticket, or 0. O(N + W)
    CancelResult cancel(int ticketNo, int& promotedTicket);

    // Cancels the passenger's active ticket (if any), then deletes the passenger.
    // Returns false if the passenger does not exist. O(P + N + W)
    bool deletePassenger(int id, int& promotedTicket);

    // Copies a changed passenger name to the active booking. O(N)
    void syncName(int id, const std::string& name);

    // True if this passenger ID was ever used in a booking. O(N)
    bool hasHistory(int id) const;

    // Ticket number of the passenger's active booking, or 0. O(N)
    int activeTicketOf(int passengerId) const;

    // Position of a ticket in the waiting queue, 0 = not waiting. O(W)
    int waitingPosition(int ticketNo) const;

    // LINEAR SEARCH: copies all bookings of one passenger into out[], which
    // must have room for MAX_BOOKINGS. Returns how many were found. O(N)
    int linearSearchByPassenger(int id, Booking out[]) const;

    // BINARY SEARCH on a copy sorted by ticket number. Returns false if the
    // ticket does not exist. O(N log N) in total: the sort costs O(N log N),
    // the search itself only O(log N).
    bool binarySearchByTicket(int ticketNo, Booking& out) const;

    // Sorts a copy of the bookings and prints it.
    // O(N log N) with merge sort, O(N^2) with insertion sort
    void showSorted(SortKey key, SortAlgo algo) const;

    // Prints every seat and its ticket. O(C)
    void showSeatMap() const;

    // Prints the queue in order. O(W * N): one lookup per waiting ticket
    void showWaitingList() const;

    // Prints the cancellation history, newest first. O(H)
    void showHistory() const;

    // Prints the last cancellation. O(1)
    void showLastCancelled() const;
};

#endif
