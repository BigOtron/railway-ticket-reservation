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

#include "Utils.h"

#include <iostream>

// Character checks, written by hand. All are O(1).
static bool isSpace(char c) {
    return c == ' ' || c == '\t' || c == '\r';
}

static bool isDigit(char c) {
    return c >= '0' && c <= '9';
}

static bool isUpper(char c) {
    return c >= 'A' && c <= 'Z';
}

static bool isLetter(char c) {
    return isUpper(c) || (c >= 'a' && c <= 'z');
}

// Prints the prompt and reads one whole line, without spaces at the ends.
// Reading whole lines means bad input never stays behind in std::cin.
// Returns false when the input ends. O(L)
static bool readLine(const std::string& prompt, std::string& out) {
    std::cout << prompt;
    std::string line;
    if (!std::getline(std::cin, line)) {
        std::cout << "\n";
        return false;
    }

    std::size_t start = 0;
    std::size_t end = line.length();
    while (start < end && isSpace(line[start])) {
        start++;
    }
    while (end > start && isSpace(line[end - 1])) {
        end--;
    }
    out = line.substr(start, end - start);
    return true;
}

// True if the text is not empty and has only the digits 0-9. O(L)
static bool isAllDigits(const std::string& s) {
    if (s.empty()) {
        return false;
    }
    for (char c : s) {
        if (!isDigit(c)) {
            return false;
        }
    }
    return true;
}

// Turns text into an int. Accepts an optional minus sign.
// At most 9 digits are accepted, so the value always fits in an int. O(L)
static bool parseInt(const std::string& text, int& value) {
    bool negative = (!text.empty() && text[0] == '-');
    std::string digits = negative ? text.substr(1) : text;
    if (!isAllDigits(digits) || digits.length() > 9) {
        return false;
    }

    value = 0;
    for (char c : digits) {
        value = value * 10 + (c - '0');
    }
    if (negative) {
        value = -value;
    }
    return true;
}

// Reads a whole number between min and max. O(L) per attempt
bool readInt(const std::string& prompt, int min, int max, int& out) {
    std::string text;
    while (readLine(prompt, text)) {
        int value;
        if (parseInt(text, value) && value >= min && value <= max) {
            out = value;
            return true;
        }
        std::cout << "[ERROR] Please enter a whole number from " << min << " to "
                  << max << ".\n";
    }
    return false;
}

// Checks one name: 1 to 30 characters, allowed characters only, and at least
// one letter. O(L)
static bool isValidName(const std::string& s) {
    if (s.length() > 30) {
        return false;
    }
    bool hasLetter = false;
    for (char c : s) {
        if (isLetter(c)) {
            hasLetter = true;
        } else if (c != ' ' && c != '.' && c != '\'' && c != '-') {
            return false;
        }
    }
    return hasLetter;  // also rejects an empty name
}

// Reads a valid name. O(L) per attempt
bool readName(const std::string& prompt, std::string& out) {
    std::string text;
    while (readLine(prompt, text)) {
        if (isValidName(text)) {
            out = text;
            return true;
        }
        std::cout << "[ERROR] Use 1 to 30 English letters, spaces, dots, apostrophes "
                     "or hyphens.\n";
    }
    return false;
}

// Reads a valid phone number. O(L) per attempt
bool readPhone(const std::string& prompt, std::string& out) {
    std::string text;
    while (readLine(prompt, text)) {
        if (isAllDigits(text) && text.length() >= 7 && text.length() <= 15) {
            out = text;
            return true;
        }
        std::cout << "[ERROR] The phone number must have 7 to 15 digits only.\n";
    }
    return false;
}

// Reads y/yes or n/no. O(L) per attempt
bool readYesNo(const std::string& prompt, bool& yes) {
    std::string text;
    while (readLine(prompt, text)) {
        text = toLower(text);
        if (text == "y" || text == "yes") {
            yes = true;
            return true;
        }
        if (text == "n" || text == "no") {
            yes = false;
            return true;
        }
        std::cout << "[ERROR] Please answer y or n.\n";
    }
    return false;
}

// Returns a lower-case copy of the text. O(L)
std::string toLower(const std::string& s) {
    std::string result = s;
    for (char& c : result) {
        if (isUpper(c)) {
            c = static_cast<char>(c - 'A' + 'a');
        }
    }
    return result;
}

// Returns the status as text. O(1)
std::string statusText(Status s) {
    switch (s) {
        case Status::CONFIRMED: return "CONFIRMED";
        case Status::WAITING:   return "WAITING";
        case Status::CANCELLED: return "CANCELLED";
    }
    return "UNKNOWN";
}
