# Test cases

**Result: all 54 edge cases passed.** The extra checks at the end passed too.

## How to read the table

- **Input** is what you type, in order. A comma means "press Enter". Each test starts with a fresh program.
- **FULL** is short for: load demo data, then book passengers 101 to 110. All 10 seats are taken by tickets 1001 to 1010. Keys: `9`, then `2, 101`, `2, 102`, ... `2, 110`.
- **FULL+2** is FULL, then book 111 and 112. They wait in the queue with tickets 1011 and 1012. Keys: FULL, then `2, 111`, `2, 112`.
- **Expected** is text that must appear. **Actual** shows the real line the program printed. Extra spaces are removed.

## Edge cases

| # | Test | Input | Expected | Actual | Result |
|---|---|---|---|---|---|
| 1 | Show passengers, empty list | `1, 4, 0, 0` | No passengers yet. | No passengers yet. | Pass |
| 2 | Update in empty list | `1, 2, 5, 0, 0` | Passenger 5 not found. | [ERROR] Passenger 5 not found. | Pass |
| 3 | Delete in empty list | `1, 3, 5, 0, 0` | Passenger 5 not found. | [ERROR] Passenger 5 not found. | Pass |
| 4 | Book with no passengers | `2, 0` | Add a passenger first. | [ERROR] Add a passenger first. | Pass |
| 5 | Cancel with no bookings | `3, 1001, 0` | Ticket 1001 not found. | [ERROR] Ticket 1001 not found. | Pass |
| 6 | Empty waiting list | `4, 0` | The waiting list is empty. | The waiting list is empty. | Pass |
| 7 | Empty history, view all | `5, 1, 0, 0` | No cancellations yet. | No cancellations yet. | Pass |
| 8 | Empty history, last | `5, 2, 0, 0` | No cancellations yet. | No cancellations yet. | Pass |
| 9 | Search passenger, no bookings | `6, 1, 101, 0, 0` | No bookings found for passenger 101. | [ERROR] No bookings found for passenger 101. | Pass |
| 10 | Search ticket, no bookings | `6, 2, 1001, 0, 0` | Ticket 1001 not found. | [ERROR] Ticket 1001 not found. | Pass |
| 11 | Sort, no bookings | `7, 1, 2, 3, 4, 0, 0` | No bookings yet. | No bookings yet. | Pass |
| 12 | Seat map, empty train | `8, 0` | Taken: 0 \| Free: 10 \| Waiting: 0 | Taken: 0 \| Free: 10 \| Waiting: 0 | Pass |
| 13 | Letters in menu | `abc, 0` | whole number from 0 to 9; Goodbye! | [ERROR] Please enter a whole number from 0 to 9.; Goodbye! | Pass |
| 14 | Menu out of range | `99, -1, 0` | whole number from 0 to 9; Goodbye! | [ERROR] Please enter a whole number from 0 to 9.; Goodbye! | Pass |
| 15 | Blank, decimal, mixed, special | `(blank), 1.5, 3x, @, 0` | whole number from 0 to 9; Goodbye! | [ERROR] Please enter a whole number from 0 to 9.; Goodbye! | Pass |
| 16 | Huge number | `99999999999999999999, 0` | whole number from 0 to 9; Goodbye! | [ERROR] Please enter a whole number from 0 to 9.; Goodbye! | Pass |
| 17 | Spaces around number | `  8  , 0` | Taken: 0 | Taken: 0 \| Free: 10 \| Waiting: 0 | Pass |
| 18 | Add passenger | `1, 1, 7, Ann Lee, 20, 0901234567, 4, 0, 0` | Passenger 7 added.; Ann Lee; Total: 1 | [OK] Passenger 7 added.; 7 Ann Lee 20 0901234567; Total: 1 | Pass |
| 19 | Duplicate ID | `9, 1, 1, 101, 0, 0` | Passenger ID 101 already exists. | [ERROR] Passenger ID 101 already exists. | Pass |
| 20 | Negative ID | `1, 1, -5, 0, 0, 0` | whole number from 0 to 999999 | [ERROR] Please enter a whole number from 0 to 999999. | Pass |
| 21 | Empty/digit name | `1, 1, 7, (blank), 4nn, ..., Ann, 20, 0901234567, 0, 0` | 1 to 30 English letters; Passenger 7 added. | [ERROR] Use 1 to 30 English letters, spaces, dots, apostrophes or hyphens.; [OK] Passenger 7 added. | Pass |
| 22 | Name over 30 chars | `1, 1, 7, (31 letters), (30 letters), 20, 0901234567, 0, 0` | 1 to 30 English letters; Passenger 7 added. | [ERROR] Use 1 to 30 English letters, spaces, dots, apostrophes or hyphens.; [OK] Passenger 7 added. | Pass |
| 23 | Age letters, 0, 121 | `1, 1, 7, Ann, abc, 0, 121, 120, 0901234567, 0, 0` | whole number from 1 to 120; Passenger 7 added. | [ERROR] Please enter a whole number from 1 to 120.; [OK] Passenger 7 added. | Pass |
| 24 | Bad phone | `1, 1, 7, Ann, 20, 09-12a, 123456, 1234567890123456, 1234567, 0, 0` | 7 to 15 digits only; Passenger 7 added. | [ERROR] The phone number must have 7 to 15 digits only.; [OK] Passenger 7 added. | Pass |
| 25 | Update passenger with booking | `9, 2, 101, 1, 2, 101, New Name, 40, 0901234567, 0, 6, 1, 101, 0, 0` | Passenger 101 updated.; New Name | [OK] Passenger 101 updated.; 1001 101 New Name 1 CONFIRMED | Pass |
| 26 | Book unknown passenger | `9, 2, 999, 0` | Passenger 999 not found. | [ERROR] Passenger 999 not found. | Pass |
| 27 | Second active booking | `9, 2, 101, 2, 101, 0` | already has active ticket 1001. | [ERROR] Passenger 101 already has active ticket 1001. | Pass |
| 28 | Second booking while waiting | `FULL+2, 2, 111, 0` | already has active ticket 1011. | [ERROR] Passenger 111 already has active ticket 1011. | Pass |
| 29 | Fill train | `FULL, 8, 0` | Seat 10.; Taken: 10 \| Free: 0 | [OK] Ticket 1010 confirmed. Seat 10.; Taken: 10 \| Free: 0 \| Waiting: 0 | Pass |
| 30 | 11th and 12th go to queue | `FULL+2, 4, 0` | position 1.; position 2.; Waiting: 2 | [OK] The train is full. Ticket 1011 is on the waiting list, position 1.; [OK] The train is full. Ticket 1012 is on the waiting list, position 2.; Waiting: 2 (position 1 gets the next free seat) | Pass |
| 31 | Cancel seat, queue non-empty | `FULL+2, 3, 1003, 8, 4, 0` | Ticket 1003 cancelled.; ticket 1011 (Lina Haddad) now has seat 3; [  3: 1011 ]; Waiting: 1 | [OK] Ticket 1003 cancelled.; [OK] Waiting list: ticket 1011 (Lina Haddad) now has seat 3.; [ 1: 1001 ] [ 2: 1002 ] [ 3: 1011 ] [ 4: 1004 ] [ 5: 1005 ]; Waiting: 1 (position 1 gets the next free seat) | Pass |
| 32 | Cancel last seat (10), queue non-empty | `FULL+2, 3, 1010, 8, 0` | ticket 1011 (Lina Haddad) now has seat 10; [ 10: 1011 ] | [OK] Waiting list: ticket 1011 (Lina Haddad) now has seat 10.; [ 6: 1006 ] [ 7: 1007 ] [ 8: 1008 ] [ 9: 1009 ] [ 10: 1011 ] | Pass |
| 33 | FIFO order, two cancels | `FULL+2, 3, 1005, 3, 1001, 0` | 1011 (Lina Haddad) now has seat 5; 1012 (Kenji Sato) now has seat 1 | [OK] Waiting list: ticket 1011 (Lina Haddad) now has seat 5.; [OK] Waiting list: ticket 1012 (Kenji Sato) now has seat 1. | Pass |
| 34 | Cancel, queue empty | `FULL, 3, 1004, 8, 0` | Ticket 1004 cancelled.; [  4: free ]; Taken: 9 \| Free: 1 | [OK] Ticket 1004 cancelled.; [ 1: 1001 ] [ 2: 1002 ] [ 3: 1003 ] [ 4: free ] [ 5: 1005 ]; Taken: 9 \| Free: 1 \| Waiting: 0 | Pass |
| 35 | Freed seat reused, new ticket no. | `FULL, 3, 1004, 2, 111, 0` | Ticket 1011 confirmed. Seat 4. | [OK] Ticket 1011 confirmed. Seat 4. | Pass |
| 36 | Waiting passenger cancels | `FULL+2, 3, 1011, 4, 8, 0` | Ticket 1011 cancelled.; Waiting: 1; Taken: 10 | [OK] Ticket 1011 cancelled.; Taken: 10 \| Free: 0 \| Waiting: 1 | Pass |
| 37 | Last in queue cancels, then new one joins | `FULL+2, 3, 1012, 2, 112, 4, 0` | 1013 is on the waiting list, position 2; Waiting: 2 | [OK] The train is full. Ticket 1013 is on the waiting list, position 2.; Waiting: 2 (position 1 gets the next free seat) | Pass |
| 38 | Cancel twice | `FULL, 3, 1001, 3, 1001, 0` | already cancelled. | [ERROR] Ticket 1001 is already cancelled. | Pass |
| 39 | Cancel unknown ticket | `FULL, 3, 5555, 0` | Ticket 5555 not found. | [ERROR] Ticket 5555 not found. | Pass |
| 40 | Cancel with letters | `FULL, 3, abc, 0, 0` | whole number from 0 to 999999 | [ERROR] Please enter a whole number from 0 to 999999. | Pass |
| 41 | Rebook after cancel | `9, 2, 101, 3, 1001, 2, 101, 6, 1, 101, 0, 0` | Ticket 1002 confirmed. Seat 1.; CANCELLED; CONFIRMED | [OK] Ticket 1002 confirmed. Seat 1.; 1001 101 Omar Aziz - CANCELLED; 1002 101 Omar Aziz 1 CONFIRMED | Pass |
| 42 | Delete confirmed passenger, queue non-empty | `FULL+2, 1, 3, 102, y, 0, 8, 0` | active ticket 1002 will be cancelled; Passenger 102 deleted.; 1011 (Lina Haddad) now has seat 2 | Note: active ticket 1002 will be cancelled.; [OK] Passenger 102 deleted.; [OK] Waiting list: ticket 1011 (Lina Haddad) now has seat 2. | Pass |
| 43 | Delete waiting passenger | `FULL+2, 1, 3, 111, y, 0, 4, 0` | Ticket 1011 cancelled.; Passenger 111 deleted.; Waiting: 1 | [OK] Ticket 1011 cancelled.; [OK] Passenger 111 deleted.; Waiting: 1 (position 1 gets the next free seat) | Pass |
| 44 | Delete, answer n / bad answer | `9, 1, 3, 101, maybe, n, 4, 0, 0` | Please answer y or n.; Nothing was deleted.; Total: 12 | [ERROR] Please answer y or n.; Nothing was deleted.; Total: 12 | Pass |
| 45 | Delete head, tail, middle | `9, 1, 3, 101, y, 3, 112, y, 3, 106, y, 4, 0, 0` | Total: 9 | Total: 9 | Pass |
| 46 | Delete the only passenger | `1, 1, 7, Ann, 20, 0901234567, 3, 7, y, 4, 0, 0` | No passengers yet. | No passengers yet. | Pass |
| 47 | Reuse ID with history | `9, 2, 101, 1, 3, 101, y, 1, 101, 0, 0` | belongs to a deleted passenger | [ERROR] ID 101 belongs to a deleted passenger with old bookings. Use a new ID. | Pass |
| 48 | Reuse ID without history | `9, 1, 3, 101, y, 1, 101, Ann, 20, 0901234567, 0, 0` | Passenger 101 added. | [OK] Passenger 101 added. | Pass |
| 49 | History order and last | `FULL+2, 3, 1003, 3, 1012, 5, 1, 2, 0, 0` | Total: 2 (most recent first); Last cancellation: ticket 1012, Kenji Sato (ID 112), was WAITING. | Total: 2 (most recent first); Last cancellation: ticket 1012, Kenji Sato (ID 112), was WAITING. | Pass |
| 50 | History keeps deleted passenger | `9, 2, 101, 1, 3, 101, y, 0, 5, 2, 0, 0` | ticket 1001, Omar Aziz (ID 101), was CONFIRMED in seat 1. | Last cancellation: ticket 1001, Omar Aziz (ID 101), was CONFIRMED in seat 1. | Pass |
| 51 | Binary search first/mid/last/missing | `FULL+2, 6, 2, 1001, 2, 1006, 2, 1012, 2, 1000, 2, 1013, 0, 0` | Omar Aziz; david Okafor; Kenji Sato; Ticket 1000 not found.; Ticket 1013 not found. | 1001 101 Omar Aziz 1 CONFIRMED; 1006 106 david Okafor 6 CONFIRMED; 1012 112 Kenji Sato - WAITING; [ERROR] Ticket 1000 not found.; [ERROR] Ticket 1013 not found. | Pass |
| 52 | Sort one booking | `9, 2, 101, 7, 1, 2, 3, 4, 0, 0` | Total: 1 \| Comparisons made: 0 | Total: 1 \| Comparisons made: 0 | Pass |
| 53 | Load demo data twice | `9, 9, 0` | 12 passengers added, 0 skipped; 0 passengers added, 12 skipped | [OK] Demo data: 12 passengers added, 0 skipped (ID already used).; [OK] Demo data: 0 passengers added, 12 skipped (ID already used). | Pass |
| 54 | Input ends early | `1, 1, 7, Ann` | Goodbye! | Goodbye! | Pass |

## Extra checks

| Check | Expected | Actual | Result |
|---|---|---|---|
| Compile with `g++ -std=c++17 -Wall -Wextra` (Apple clang 21) | 0 warnings | 0 warnings | Pass |
| Memory leaks, full session (`leaks --atExit`) | 0 leaks | 0 leaks | Pass |
| All edge cases with AddressSanitizer and UBSan (tools that catch memory errors and undefined behaviour) | 0 errors | 0 errors | Pass |
| List, queue and stack tested alone, including empty queue and empty stack | 42 checks pass | 42 passed | Pass |
| Input ends (Ctrl+D) at 55 different points of one session | Always exits normally | Always exited normally | Pass |
| Book and cancel until all 500 records are used, then book again | "No room for more booking records (limit 500)" | Same message | Pass |
| Sort 12 bookings by name and by ticket, with both algorithms | Same order as Python's sort | Same order | Pass |
| Equal names ("Zara Khan", "zara khan") in both name sorts | Keep ticket order | Kept ticket order | Pass |
| 150 random sessions compared with a Python copy of the rules (seats, queue, history, passenger count) | 0 differences | 0 differences | Pass |
