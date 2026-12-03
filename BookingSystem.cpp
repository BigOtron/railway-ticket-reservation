/* ============================================================
 * Project : Railway Ticket Reservation & Waiting List System
 * Team    : [Mutasaddilar]
 * Section : 4
 * Members : [Rahmatjonov Behruz] - [U2510058]
 *           [Karimov Shermukhammad] - [U2510108]
 *           [Idrisov Shohjahon] - [U2510137]
 *           [Faxriddinov Husniddin] - [U2510116]
 *
 * File    : BookingSystem.cpp
 * Owner   : Behruz Rahmatjonov
 * Purpose : Seats, booking, cancelling, searching, sorting (implementation)
 * ============================================================ */

#include "BookingSystem.h"

#include <iomanip>
#include <iostream>

#include "Utils.h"

// Prints n bookings as a table. O(n)
void printBookings(const Booking arr[], int n) {
    std::cout << std::left << std::setw(9) << "Ticket" << std::setw(9) << "Pass.ID"
              << std::setw(32) << "Name" << std::setw(7) << "Seat" << "Status\n";
    std::cout << std::string(66, '-') << "\n";
    for (int i = 0; i < n; i++) {
        std::string seat = (arr[i].seatNo == 0) ? "-" : std::to_string(arr[i].seatNo);
        std::cout << std::left << std::setw(9) << arr[i].ticketNo << std::setw(9)
                  << arr[i].passengerId << std::setw(32) << arr[i].passengerName
                  << std::setw(7) << seat << statusText(arr[i].status) << "\n";
    }
}

// Starts with all seats free. O(C + MAX_BOOKINGS), done only once
BookingSystem::BookingSystem(PassengerList& list)
    : passengers(list), bookingCount(0), nextTicket(FIRST_TICKET) {
    for (int i = 0; i < CAPACITY; i++) {
        seats[i].occupied = false;
        seats[i].ticketNo = 0;
    }
}

// ---------------------------------------------------------------
// Private lookups
// ---------------------------------------------------------------

// Linear search for a ticket. O(N)
int BookingSystem::findIndex(int ticketNo) const {
    for (int i = 0; i < bookingCount; i++) {
        if (bookings[i].ticketNo == ticketNo) {
            return i;
        }
    }
    return -1;
}

// Linear search for a passenger's booking that is not cancelled. O(N)
int BookingSystem::findActive(int passengerId) const {
    for (int i = 0; i < bookingCount; i++) {
        if (bookings[i].passengerId == passengerId &&
            bookings[i].status != Status::CANCELLED) {
            return i;
        }
    }
    return -1;
}

// Finds the lowest free seat. O(C)
int BookingSystem::findFreeSeat() const {
    for (int i = 0; i < CAPACITY; i++) {
        if (!seats[i].occupied) {
            return i;
        }
    }
    return -1;
}

// Takes the first waiting ticket and gives it the free seat. O(N)
int BookingSystem::promoteNext(int seatIndex) {
    int ticketNo;
    if (!waiting.dequeue(ticketNo)) {
        return 0;  // nobody is waiting, the seat stays free
    }

    int index = findIndex(ticketNo);
    bookings[index].status = Status::CONFIRMED;
    bookings[index].seatNo = seatIndex + 1;
    seats[seatIndex].occupied = true;
    seats[seatIndex].ticketNo = ticketNo;
    return ticketNo;
}

// ---------------------------------------------------------------
// Booking and cancelling
// ---------------------------------------------------------------

// Books a seat or joins the waiting queue. O(P + N + C)
BookResult BookingSystem::book(int passengerId, int& ticketNo) {
    Passenger* passenger = passengers.find(passengerId);  // O(P)
    if (passenger == nullptr) {
        return BookResult::NO_PASSENGER;
    }
    if (findActive(passengerId) != -1) {                  // O(N)
        return BookResult::ALREADY_ACTIVE;
    }
    if (bookingCount == MAX_BOOKINGS) {
        return BookResult::RECORDS_FULL;
    }

    ticketNo = nextTicket;
    nextTicket++;

    // Fill in the next unused record.
    Booking& b = bookings[bookingCount];
    bookingCount++;
    b.ticketNo = ticketNo;
    b.passengerId = passengerId;
    b.passengerName = passenger->name;

    int seatIndex = findFreeSeat();                       // O(C)
    if (seatIndex == -1) {
        // The train is full: go to the end of the line.
        b.seatNo = 0;
        b.status = Status::WAITING;
        waiting.enqueue(ticketNo);                        // O(1)
        return BookResult::WAITING;
    }

    b.seatNo = seatIndex + 1;
    b.status = Status::CONFIRMED;
    seats[seatIndex].occupied = true;
    seats[seatIndex].ticketNo = ticketNo;
    return BookResult::CONFIRMED;
}

// Cancels a ticket and promotes the next waiting passenger. O(N + W)
CancelResult BookingSystem::cancel(int ticketNo, int& promotedTicket) {
    promotedTicket = 0;
    int index = findIndex(ticketNo);  // O(N)
    if (index == -1) {
        return CancelResult::NOT_FOUND;
    }

    Booking& b = bookings[index];
    if (b.status == Status::CANCELLED) {
        return CancelResult::ALREADY_CANCELLED;
    }

    // Save it in the history before changing the booking.
    history.push(CancelRecord{b.ticketNo, b.passengerId, b.passengerName, b.seatNo,
                              b.status});  // O(1)

    Status oldStatus = b.status;
    int oldSeat = b.seatNo;
    b.status = Status::CANCELLED;
    b.seatNo = 0;

    if (oldStatus == Status::WAITING) {
        waiting.remove(ticketNo);  // O(W), no seat was freed
        return CancelResult::CANCELLED;
    }

    // Free the seat, then offer it to the first person in the queue.
    int seatIndex = oldSeat - 1;
    seats[seatIndex].occupied = false;
    seats[seatIndex].ticketNo = 0;
    promotedTicket = promoteNext(seatIndex);  // O(N)
    return CancelResult::CANCELLED;
}

// Cancels the active ticket (if any), then deletes the passenger. O(P + N + W)
bool BookingSystem::deletePassenger(int id, int& promotedTicket) {
    promotedTicket = 0;
    if (passengers.find(id) == nullptr) {
        return false;
    }

    int index = findActive(id);
    if (index != -1) {
        cancel(bookings[index].ticketNo, promotedTicket);
    }
    return passengers.remove(id);
}

// Copies a changed name to the active booking. Cancelled records keep the
// name that was used at the time. O(N)
void BookingSystem::syncName(int id, const std::string& name) {
    int index = findActive(id);
    if (index != -1) {
        bookings[index].passengerName = name;
    }
}

// True if this passenger ID was ever used in a booking. O(N)
bool BookingSystem::hasHistory(int id) const {
    for (int i = 0; i < bookingCount; i++) {
        if (bookings[i].passengerId == id) {
            return true;
        }
    }
    return false;
}

// Ticket number of the active booking, or 0. O(N)
int BookingSystem::activeTicketOf(int passengerId) const {
    int index = findActive(passengerId);
    if (index == -1) {
        return 0;
    }
    return bookings[index].ticketNo;
}

// Position in the waiting queue, 0 = not waiting. O(W)
int BookingSystem::waitingPosition(int ticketNo) const {
    return waiting.positionOf(ticketNo);
}

// ---------------------------------------------------------------
// Searching
// ---------------------------------------------------------------

// LINEAR SEARCH: checks every record, because one passenger can have several
// old bookings and the array is not sorted by passenger ID. O(N)
int BookingSystem::linearSearchByPassenger(int id, Booking out[]) const {
    int found = 0;
    for (int i = 0; i < bookingCount; i++) {
        if (bookings[i].passengerId == id) {
            out[found] = bookings[i];
            found++;
        }
    }
    return found;
}

// BINARY SEARCH: each step halves the part that is still possible.
// It needs sorted data, so we sort a copy first.
// Copy O(N) + merge sort O(N log N) + search O(log N) = O(N log N)
//
// Note: our records are already in ticket order, because ticket numbers only
// go up. We still sort the copy, so the search stays correct even if the order
// of the records changes one day.
bool BookingSystem::binarySearchByTicket(int ticketNo, Booking& out) const {
    if (bookingCount == 0) {
        return false;
    }

    Booking* sorted = copyBookings();
    Booking* temp = new Booking[bookingCount];
    long comparisons = 0;  // needed by mergeSort, not shown here
    mergeSort(sorted, temp, 0, bookingCount - 1, SortKey::TICKET, comparisons);

    bool found = false;
    int low = 0;
    int high = bookingCount - 1;
    while (low <= high && !found) {
        int mid = low + (high - low) / 2;
        if (sorted[mid].ticketNo == ticketNo) {
            out = sorted[mid];
            found = true;
        } else if (sorted[mid].ticketNo < ticketNo) {
            low = mid + 1;   // look in the right half
        } else {
            high = mid - 1;  // look in the left half
        }
    }

    delete[] temp;
    delete[] sorted;
    return found;
}

// ---------------------------------------------------------------
// Sorting
// ---------------------------------------------------------------

// Returns a new copy of all bookings. The caller must delete[] it. O(N)
Booking* BookingSystem::copyBookings() const {
    Booking* copy = new Booking[bookingCount];
    for (int i = 0; i < bookingCount; i++) {
        copy[i] = bookings[i];
    }
    return copy;
}

// Compares two bookings. Names ignore upper and lower case. O(1) for tickets
bool BookingSystem::comesBefore(const Booking& a, const Booking& b, SortKey key,
                                long& comparisons) {
    comparisons++;
    if (key == SortKey::NAME) {
        return toLower(a.passengerName) < toLower(b.passengerName);
    }
    return a.ticketNo < b.ticketNo;
}

// MERGE SORT: split in half, sort each half, merge the halves.
// log N levels of splitting, and N work per level = O(N log N) in every case.
void BookingSystem::mergeSort(Booking arr[], Booking temp[], int left, int right,
                              SortKey key, long& comparisons) {
    if (left >= right) {
        return;  // 0 or 1 items are already sorted
    }
    int mid = left + (right - left) / 2;
    mergeSort(arr, temp, left, mid, key, comparisons);
    mergeSort(arr, temp, mid + 1, right, key, comparisons);
    merge(arr, temp, left, mid, right, key, comparisons);
}

// Merges two sorted halves using temp[]. O(right - left + 1)
void BookingSystem::merge(Booking arr[], Booking temp[], int left, int mid, int right,
                          SortKey key, long& comparisons) {
    int i = left;     // next item of the left half
    int j = mid + 1;  // next item of the right half
    int k = left;     // next place in temp

    while (i <= mid && j <= right) {
        // Take the right item only if it is strictly smaller. On a tie we take
        // the left one, so equal names keep their order (a stable sort).
        if (comesBefore(arr[j], arr[i], key, comparisons)) {
            temp[k] = arr[j];
            j++;
        } else {
            temp[k] = arr[i];
            i++;
        }
        k++;
    }
    while (i <= mid) {    // leftovers of the left half
        temp[k] = arr[i];
        i++;
        k++;
    }
    while (j <= right) {  // leftovers of the right half
        temp[k] = arr[j];
        j++;
        k++;
    }
    for (k = left; k <= right; k++) {
        arr[k] = temp[k];
    }
}

// INSERTION SORT: take each item and move it left to its correct place.
// Worst and average O(N^2). Best O(N), when the data is already sorted.
void BookingSystem::insertionSort(Booking arr[], int n, SortKey key,
                                  long& comparisons) {
    for (int i = 1; i < n; i++) {
        Booking item = arr[i];
        int j = i - 1;
        while (j >= 0 && comesBefore(item, arr[j], key, comparisons)) {
            arr[j + 1] = arr[j];  // shift the bigger item to the right
            j--;
        }
        arr[j + 1] = item;
    }
}

// Sorts a copy and prints it. O(N log N) with merge, O(N^2) with insertion
void BookingSystem::showSorted(SortKey key, SortAlgo algo) const {
    if (bookingCount == 0) {
        std::cout << "No bookings yet.\n";
        return;
    }

    Booking* sorted = copyBookings();
    long comparisons = 0;
    if (algo == SortAlgo::MERGE) {
        Booking* temp = new Booking[bookingCount];
        mergeSort(sorted, temp, 0, bookingCount - 1, key, comparisons);
        delete[] temp;
    } else {
        insertionSort(sorted, bookingCount, key, comparisons);
    }

    printBookings(sorted, bookingCount);
    std::cout << "Total: " << bookingCount << " | Comparisons made: " << comparisons
              << "\n";
    delete[] sorted;
}

// ---------------------------------------------------------------
// Display
// ---------------------------------------------------------------

// Prints every seat and its ticket, 5 seats per row. O(C)
void BookingSystem::showSeatMap() const {
    int taken = 0;
    for (int i = 0; i < CAPACITY; i++) {
        std::cout << "[" << std::right << std::setw(3) << (i + 1) << ": ";
        if (seats[i].occupied) {
            std::cout << std::left << std::setw(5) << seats[i].ticketNo;
            taken++;
        } else {
            std::cout << std::left << std::setw(5) << "free";
        }
        std::cout << "] ";
        if ((i + 1) % 5 == 0 || i == CAPACITY - 1) {
            std::cout << "\n";
        }
    }
    std::cout << "Taken: " << taken << " | Free: " << (CAPACITY - taken)
              << " | Waiting: " << waiting.size() << "\n";
}

// Prints the queue in order. O(W * N): one lookup per waiting ticket
void BookingSystem::showWaitingList() const {
    if (waiting.isEmpty()) {
        std::cout << "The waiting list is empty.\n";
        return;
    }

    int tickets[MAX_BOOKINGS];
    int n = waiting.copyTo(tickets, MAX_BOOKINGS);
    std::cout << std::left << std::setw(6) << "Pos." << std::setw(9) << "Ticket"
              << std::setw(9) << "Pass.ID" << "Name\n";
    std::cout << std::string(54, '-') << "\n";
    for (int i = 0; i < n; i++) {
        const Booking& b = bookings[findIndex(tickets[i])];
        std::cout << std::left << std::setw(6) << (i + 1) << std::setw(9) << b.ticketNo
                  << std::setw(9) << b.passengerId << b.passengerName << "\n";
    }
    std::cout << "Waiting: " << n << " (position 1 gets the next free seat)\n";
}

// Prints the cancellation history, newest first. O(H)
void BookingSystem::showHistory() const {
    history.display();
}

// Prints the top of the stack. O(1)
void BookingSystem::showLastCancelled() const {
    CancelRecord r;
    if (!history.peek(r)) {
        std::cout << "No cancellations yet.\n";
        return;
    }
    std::cout << "Last cancellation: ticket " << r.ticketNo << ", " << r.passengerName
              << " (ID " << r.passengerId << "), was " << statusText(r.oldStatus);
    if (r.seatNo != 0) {
        std::cout << " in seat " << r.seatNo;
    }
    std::cout << ".\n";
}
