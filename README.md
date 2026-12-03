# Railway Ticket Reservation & Waiting List Management System

**Team:** Mutasaddilar | **Section:** 5

| Member | Student ID |
|---|---|
| Karimov Shermukhammad | U2510108 |
| Rahmatjonov Behruz | U2510058 |
| Idrisov Shohjahon | U2510137 |
| Faxriddinov Husniddin | U2510116 |

A C++17 console program that books train tickets. The train has 10 seats. When it is full, new passengers wait in a queue. When someone cancels, the first person in the queue gets the seat.

## Compile and run

```bash
g++ -std=c++17 -Wall -Wextra *.cpp -o railway
```

```bash
./railway
```

Data is kept in memory only. It is gone when you exit.

To change the number of seats, edit `CAPACITY` in `BookingSystem.h`.

## Features

- Add, update, delete and show passengers.
- Book and cancel tickets.
- Join a waiting list automatically when the train is full.
- Give a freed seat to the first waiting passenger automatically.
- Let a waiting passenger cancel too.
- Show the cancellation history, newest first, or only the last one.
- Search by passenger ID or ticket number.
- Sort by name or ticket number, with merge sort or insertion sort. The program shows how many comparisons each one made.
- Show a seat map.
- Load 12 sample passengers for a quick demo.
- Check all input, so bad input never crashes the program.

## Rules

- You choose passenger IDs (1 to 999999). Each must be unique.
- If a deleted passenger ever had a booking, that ID cannot be used again.
- A passenger can have only one active booking (CONFIRMED or WAITING).
- Ticket numbers start at 1001, go up by 1 and are never reused.
- A waiting passenger keeps the same ticket number when they get a seat.
- Deleting a passenger first cancels their active booking.
- Cancelled records keep the passenger's name from that time, even if it changes later.
- One run can hold 500 booking records, including cancelled ones.

## Data structures and what they do

| Structure | Where | Job | Why this one? |
|---|---|---|---|
| Array | `seats[]` and `bookings[]` in `BookingSystem` | Seat map and all booking records | The size is fixed, and going to any index is O(1) |
| Doubly linked list | `PassengerList` | Passenger records | Grows freely; once a node is found, unlinking it is O(1) |
| Queue (linked list) | `WaitingQueue` | Waiting list | FIFO is fair: first to wait, first to get a seat. People can also leave from the middle without shifting items |
| Stack (linked list) | `CancelStack` | Cancellation history | LIFO: the newest cancellation is always on top |

| Algorithm | Used for | Why this one? |
|---|---|---|
| Linear search | Bookings of one passenger | Works on unsorted data and finds every match |
| Binary search | One ticket number | Fast on sorted data |
| Merge sort | Sort by name or ticket | Always O(N log N), and stable (equal names keep their order) |
| Insertion sort | Same jobs, to compare | Very simple, and fast when data is already sorted |

## Time complexity

**P** = passengers, **N** = booking records, **C** = seats, **W** = waiting tickets, **H** = cancellations.

| Operation | Time | Why |
|---|---|---|
| Add a passenger to the list | O(P) | Must check for a duplicate ID; the linking is O(1) |
| Find, update or remove a passenger in the list | O(P) | Must walk the list |
| Show all passengers | O(P) | Visits every node |
| Book a ticket | O(P + N + C) | Find the passenger, check for an active booking, find a free seat |
| Join the waiting queue (enqueue) | O(1) | We keep a rear pointer |
| Take the next from the queue (dequeue) | O(1) | We keep a front pointer |
| Leave the middle of the queue | O(W) | Must find the node first |
| Cancel a confirmed ticket, with promotion | O(N) | Find the cancelled ticket, then find the promoted one |
| Cancel a waiting ticket | O(N + W) | Find the record, then find the queue node |
| Delete a passenger and cancel their ticket | O(P + N + W) | Find the passenger, then cancel |
| Push, pop or peek on the stack | O(1) | Only the top changes |
| Show the cancellation history | O(H) | Visits every node |
| Show the last cancellation | O(1) | Reads the top |
| Linear search by passenger ID | O(N) | Checks every record |
| Binary search step alone | O(log N) | Halves the data each time |
| Search by ticket in total | O(N log N) | Copies and sorts first, then searches |
| Merge sort | O(N log N) in every case | log N levels, N work on each |
| Insertion sort | Best O(N), average and worst O(N²) | Best case is data that is already sorted |
| Show the seat map | O(C) | Visits every seat |
| Show the waiting list | O(W × N) | Looks up each waiting ticket in the records |

Extra memory: merge sort uses O(N), insertion sort uses O(1). Sorting and binary search also work on a copy of the records, which is O(N).

The menu also looks up the ticket to show the seat number after a booking or promotion. It uses the ticket search, so this message adds O(N log N).

## Questions you may get in the viva

**Why sort before binary search if tickets are already in order?**
Binary search only works on sorted data. Sorting a copy keeps it correct even if the order of the records changes one day. The cost is that the total becomes O(N log N), which is slower than one linear search, O(N).

**Can insertion sort beat merge sort here?**
Yes, when sorting by ticket. The data is already in order, so insertion sort is in its best case. With 12 bookings it made 11 comparisons, and merge sort made 24. Sorting 12 demo bookings by name, merge sort won: 31 against 35.

**Why not quick sort?**
Its worst case is O(N²). If it always picks the last item as the pivot, already sorted data causes that worst case. Our records are in ticket order.

**Why is booking not O(1)?**
Adding to the array or queue is O(1), but first we must find the passenger and check their old bookings.

**How do you avoid memory leaks?**
Each list, queue and stack deletes all its nodes in its destructor. Temporary arrays are freed with `delete[]`. Copying these classes is forbidden, so no node is deleted twice.

## Who owns what

| Member | Module | Topic to explain |
|---|---|---|
| Shermukhammad | `PassengerList.h/.cpp` | Doubly linked list |
| Behruz | `BookingSystem.h/.cpp` | Arrays, booking rules, search and sort |
| Husniddin | `WaitingQueue.h/.cpp` and (suggested) `main.cpp` | Queue and menus |
| Shohjahon | `CancelStack.h/.cpp` and (suggested) `Utils.h/.cpp` | Stack and input checks |

Everyone must be able to explain every module.

## Quick demo

1. `9` loads the sample passengers.
2. `2` books passengers 101 to 110, one at a time. The train is now full.
3. `2` books 111 and 112. They join the waiting list.
4. `4` shows the waiting list.
5. `3`, then `1003`, cancels a ticket. Passenger 111 gets seat 3.
6. `8` shows the seat map.
7. `5`, then `1`, shows the history.
8. `6` searches and `7` sorts.

Test results are in [TEST_CASES.md](TEST_CASES.md).
