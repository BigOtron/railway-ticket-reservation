/* ============================================================
 * Project : Railway Ticket Reservation & Waiting List System
 * Team    : Mutasaddilar
 * Section : 5
 * Members : Faxriddinov Husniddin - U2510116
 *           Karimov Shermukhammad  - U2510108
 *           Rahmatjonov Behruz - U2510058
 *           Idrisov Shohjahon - U2510137
 *
 * File    : main.cpp
 * Owner   : U2510116 Faxriddinov Husniddin
 * Purpose : Menus, messages and demo data
 * ============================================================ */

#include <iostream>
#include <string>

#include "BookingSystem.h"
#include "PassengerList.h"
#include "Utils.h"

const int MAX_ID = 999999;  // largest passenger ID

// Prints a section title. O(1)
static void title(const std::string& text) {
    std::cout << "\n=== " << text << " ===\n";
}

// Tells the user who got the free seat after a cancellation. O(N log N)
static void reportPromotion(const BookingSystem& system, int promotedTicket) {
    Booking b;
    if (promotedTicket != 0 && system.binarySearchByTicket(promotedTicket, b)) {
        std::cout << "[OK] Waiting list: ticket " << b.ticketNo << " ("
                  << b.passengerName << ") now has seat " << b.seatNo << ".\n";
    }
}

// ---------------------------------------------------------------
// Passenger management
// ---------------------------------------------------------------

// Reads and adds a new passenger. O(P + N)
static void addPassenger(PassengerList& passengers, const BookingSystem& system) {
    Passenger p;
    if (!readInt("Passenger ID (1-999999, 0 = back): ", 0, MAX_ID, p.id) || p.id == 0) {
        return;
    }
    // Check the ID first, so the user does not type everything for nothing.
    if (passengers.find(p.id) != nullptr) {
        std::cout << "[ERROR] Passenger ID " << p.id << " already exists.\n";
        return;
    }
    if (system.hasHistory(p.id)) {
        std::cout << "[ERROR] ID " << p.id << " belongs to a deleted passenger with old "
                  << "bookings. Use a new ID.\n";
        return;
    }
    if (!readName("Name: ", p.name) || !readInt("Age (1-120): ", 1, 120, p.age) ||
        !readPhone("Phone (7-15 digits): ", p.phone)) {
        return;
    }
    passengers.add(p);
    std::cout << "[OK] Passenger " << p.id << " added.\n";
}

// Changes a passenger's name, age and phone. O(P + N)
static void updatePassenger(PassengerList& passengers, BookingSystem& system) {
    int id;
    if (!readInt("Passenger ID to update (0 = back): ", 0, MAX_ID, id) || id == 0) {
        return;
    }
    Passenger* current = passengers.find(id);
    if (current == nullptr) {
        std::cout << "[ERROR] Passenger " << id << " not found.\n";
        return;
    }
    std::cout << "Current: " << current->name << ", age " << current->age << ", phone "
              << current->phone << "\n";

    std::string name;
    std::string phone;
    int age;
    if (!readName("New name: ", name) || !readInt("New age (1-120): ", 1, 120, age) ||
        !readPhone("New phone (7-15 digits): ", phone)) {
        return;
    }
    passengers.update(id, name, age, phone);
    system.syncName(id, name);
    std::cout << "[OK] Passenger " << id << " updated.\n";
}

// Deletes a passenger after asking for confirmation.
// The delete is O(P + N + W); reporting a promotion adds O(N log N).
static void deletePassenger(PassengerList& passengers, BookingSystem& system) {
    int id;
    if (!readInt("Passenger ID to delete (0 = back): ", 0, MAX_ID, id) || id == 0) {
        return;
    }
    Passenger* p = passengers.find(id);
    if (p == nullptr) {
        std::cout << "[ERROR] Passenger " << id << " not found.\n";
        return;
    }

    int ticketNo = system.activeTicketOf(id);
    if (ticketNo != 0) {
        std::cout << "Note: active ticket " << ticketNo << " will be cancelled.\n";
    }
    bool yes;
    if (!readYesNo("Delete " + p->name + "? (y/n): ", yes)) {
        return;
    }
    if (!yes) {
        std::cout << "Nothing was deleted.\n";
        return;
    }

    int promotedTicket;
    system.deletePassenger(id, promotedTicket);
    if (ticketNo != 0) {
        std::cout << "[OK] Ticket " << ticketNo << " cancelled.\n";
    }
    std::cout << "[OK] Passenger " << id << " deleted.\n";
    reportPromotion(system, promotedTicket);
}

// Passenger submenu. Each loop costs as much as the chosen action.
static void passengerMenu(PassengerList& passengers, BookingSystem& system) {
    int choice;
    do {
        title("Passenger management");
        std::cout << "1. Add passenger\n2. Update passenger\n3. Delete passenger\n"
                     "4. Show all passengers\n0. Back\n";
        if (!readInt("Choice: ", 0, 4, choice)) {
            return;
        }
        switch (choice) {
            case 1: addPassenger(passengers, system); break;
            case 2: updatePassenger(passengers, system); break;
            case 3: deletePassenger(passengers, system); break;
            case 4: passengers.display(); break;
            default: break;  // 0 = back
        }
    } while (choice != 0);
}

// ---------------------------------------------------------------
// Booking and cancelling
// ---------------------------------------------------------------

// Books a ticket. The booking is O(P + N + C); looking up the seat number
// for the message adds O(N log N).
static void bookTicket(PassengerList& passengers, BookingSystem& system) {
    title("Book a ticket");
    if (passengers.isEmpty()) {
        std::cout << "[ERROR] Add a passenger first.\n";
        return;
    }
    int id;
    if (!readInt("Passenger ID (0 = back): ", 0, MAX_ID, id) || id == 0) {
        return;
    }

    int ticketNo = 0;
    Booking b;
    switch (system.book(id, ticketNo)) {
        case BookResult::CONFIRMED:
            system.binarySearchByTicket(ticketNo, b);
            std::cout << "[OK] Ticket " << ticketNo << " confirmed. Seat " << b.seatNo
                      << ".\n";
            break;
        case BookResult::WAITING:
            std::cout << "[OK] The train is full. Ticket " << ticketNo
                      << " is on the waiting list, position "
                      << system.waitingPosition(ticketNo) << ".\n";
            break;
        case BookResult::NO_PASSENGER:
            std::cout << "[ERROR] Passenger " << id << " not found.\n";
            break;
        case BookResult::ALREADY_ACTIVE:
            std::cout << "[ERROR] Passenger " << id << " already has active ticket "
                      << system.activeTicketOf(id) << ".\n";
            break;
        case BookResult::RECORDS_FULL:
            std::cout << "[ERROR] No room for more booking records (limit "
                      << MAX_BOOKINGS << ").\n";
            break;
    }
}

// Cancels a confirmed or waiting ticket. The cancel is O(N + W); reporting a
// promotion adds O(N log N).
static void cancelTicket(BookingSystem& system) {
    title("Cancel a ticket");
    int ticketNo;
    if (!readInt("Ticket number (0 = back): ", 0, MAX_ID, ticketNo) || ticketNo == 0) {
        return;
    }

    int promotedTicket;
    switch (system.cancel(ticketNo, promotedTicket)) {
        case CancelResult::CANCELLED:
            std::cout << "[OK] Ticket " << ticketNo << " cancelled.\n";
            reportPromotion(system, promotedTicket);
            break;
        case CancelResult::NOT_FOUND:
            std::cout << "[ERROR] Ticket " << ticketNo << " not found.\n";
            break;
        case CancelResult::ALREADY_CANCELLED:
            std::cout << "[ERROR] Ticket " << ticketNo << " is already cancelled.\n";
            break;
    }
}

// Cancellation history submenu. View all O(H), last one O(1)
static void historyMenu(const BookingSystem& system) {
    int choice;
    do {
        title("Cancellation history");
        std::cout << "1. View all (most recent first)\n2. Show last cancellation\n"
                     "0. Back\n";
        if (!readInt("Choice: ", 0, 2, choice)) {
            return;
        }
        if (choice == 1) {
            system.showHistory();
        } else if (choice == 2) {
            system.showLastCancelled();
        }
    } while (choice != 0);
}

// ---------------------------------------------------------------
// Searching and sorting
// ---------------------------------------------------------------

// Finds all bookings of one passenger with linear search. O(N)
static void searchByPassenger(const BookingSystem& system) {
    int id;
    if (!readInt("Passenger ID (0 = back): ", 0, MAX_ID, id) || id == 0) {
        return;
    }
    Booking found[MAX_BOOKINGS];
    int n = system.linearSearchByPassenger(id, found);
    if (n == 0) {
        std::cout << "[ERROR] No bookings found for passenger " << id << ".\n";
    } else {
        printBookings(found, n);
    }
}

// Finds one ticket with binary search. O(N log N), because it sorts first
static void searchByTicket(const BookingSystem& system) {
    int ticketNo;
    if (!readInt("Ticket number (0 = back): ", 0, MAX_ID, ticketNo) || ticketNo == 0) {
        return;
    }
    Booking b;
    if (system.binarySearchByTicket(ticketNo, b)) {
        printBookings(&b, 1);
    } else {
        std::cout << "[ERROR] Ticket " << ticketNo << " not found.\n";
    }
}

// Search submenu. Each loop costs as much as the chosen search.
static void searchMenu(const BookingSystem& system) {
    int choice;
    do {
        title("Search bookings");
        std::cout << "1. By passenger ID (linear search)\n"
                     "2. By ticket number (binary search)\n0. Back\n";
        if (!readInt("Choice: ", 0, 2, choice)) {
            return;
        }
        if (choice == 1) {
            searchByPassenger(system);
        } else if (choice == 2) {
            searchByTicket(system);
        }
    } while (choice != 0);
}

// Sort submenu. Merge sort O(N log N), insertion sort O(N^2)
static void sortMenu(const BookingSystem& system) {
    int choice;
    do {
        title("Sort & display bookings");
        std::cout << "1. By name   (merge sort)\n2. By name   (insertion sort)\n"
                     "3. By ticket (merge sort)\n4. By ticket (insertion sort)\n"
                     "0. Back\n";
        if (!readInt("Choice: ", 0, 4, choice)) {
            return;
        }
        switch (choice) {
            case 1: system.showSorted(SortKey::NAME, SortAlgo::MERGE); break;
            case 2: system.showSorted(SortKey::NAME, SortAlgo::INSERTION); break;
            case 3: system.showSorted(SortKey::TICKET, SortAlgo::MERGE); break;
            case 4: system.showSorted(SortKey::TICKET, SortAlgo::INSERTION); break;
            default: break;  // 0 = back
        }
    } while (choice != 0);
}

// ---------------------------------------------------------------
// Demo data and main menu
// ---------------------------------------------------------------

// Adds 12 sample passengers and skips IDs that are already used.
// O(D * (P + N)) for D demo passengers
static void loadDemoData(PassengerList& passengers, const BookingSystem& system) {
    const int DEMO_COUNT = 12;
    // The names are out of order and mix upper and lower case on purpose,
    // so sorting has something to show.
    const Passenger demo[DEMO_COUNT] = {
        {101, "Omar Aziz", 34, "0901000101"},   {102, "bella Novak", 22, "0901000102"},
        {103, "Chen Wei", 45, "0901000103"},    {104, "Anna Schmidt", 29, "0901000104"},
        {105, "Zara Khan", 31, "0901000105"},   {106, "david Okafor", 52, "0901000106"},
        {107, "Maria Lopez", 27, "0901000107"}, {108, "Ivan Petrov", 60, "0901000108"},
        {109, "Grace O'Neil", 19, "0901000109"}, {110, "Tom Baker", 38, "0901000110"},
        {111, "Lina Haddad", 25, "0901000111"}, {112, "Kenji Sato", 41, "0901000112"}};

    int added = 0;
    for (int i = 0; i < DEMO_COUNT; i++) {
        if (!system.hasHistory(demo[i].id) && passengers.add(demo[i])) {
            added++;
        }
    }
    std::cout << "[OK] Demo data: " << added << " passengers added, "
              << (DEMO_COUNT - added) << " skipped (ID already used).\n";
}

// Prints the main menu. O(1)
static void showMainMenu() {
    title("Railway Ticket Reservation");
    std::cout << "1. Passenger management\n2. Book a ticket\n3. Cancel a ticket\n"
                 "4. Waiting list\n5. Cancellation history\n6. Search bookings\n"
                 "7. Sort & display bookings\n8. Seat map\n9. Load demo data\n"
                 "0. Exit\n";
}

// Runs the main menu until the user exits. The list is created before the
// booking system, so it is destroyed after it. Destructors free all nodes.
int main() {
    PassengerList passengers;
    BookingSystem system(passengers);

    int choice = -1;
    while (choice != 0) {
        showMainMenu();
        if (!readInt("Choice: ", 0, 9, choice)) {
            break;  // input ended
        }
        switch (choice) {
            case 1: passengerMenu(passengers, system); break;
            case 2: bookTicket(passengers, system); break;
            case 3: cancelTicket(system); break;
            case 4:
                title("Waiting list");
                system.showWaitingList();
                break;
            case 5: historyMenu(system); break;
            case 6: searchMenu(system); break;
            case 7: sortMenu(system); break;
            case 8:
                title("Seat map");
                system.showSeatMap();
                break;
            case 9: loadDemoData(passengers, system); break;
            default: break;  // 0 = exit
        }
    }
    std::cout << "Goodbye!\n";
    return 0;
}
