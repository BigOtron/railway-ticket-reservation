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

#ifndef UTILS_H
#define UTILS_H

#include <string>

#include "CancelStack.h"  // for Status

// Every read function asks again until the input is valid.
// It returns false only when the input ends (Ctrl+D), so the menus can
// close normally instead of looping forever.
// In the comments below, L = length of the typed text.

// Reads a whole number between min and max. O(L) per attempt
bool readInt(const std::string& prompt, int min, int max, int& out);

// Reads a name: letters, spaces, dot, apostrophe, hyphen. O(L) per attempt
bool readName(const std::string& prompt, std::string& out);

// Reads a phone number: 7 to 15 digits. O(L) per attempt
bool readPhone(const std::string& prompt, std::string& out);

// Reads y or n. O(L) per attempt
bool readYesNo(const std::string& prompt, bool& yes);

// Returns a lower-case copy, for case-insensitive comparison. O(L)
std::string toLower(const std::string& s);

// Returns the status as text for the tables. O(1)
std::string statusText(Status s);

#endif
