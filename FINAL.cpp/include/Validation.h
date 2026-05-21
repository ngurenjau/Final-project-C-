#pragma once

#include <string>
#include <istream>
#include <iostream>

// Read a whole line safely from the input stream, clears error flags if needed.
std::string safeGetLine(std::istream& in = std::cin);

// Parse an integer from input safely. Returns true on success.
bool safeGetInt(int& out, std::istream& in = std::cin);

// Parse a positive integer (>= minValue) from input safely.
bool safeGetPositiveInt(int& out, int minValue = 1, std::istream& in = std::cin);

// Validate a simple email address. Uses a conservative regex to avoid false negatives.
bool validateEmail(const std::string& email);

// Validate phone number (digits, optional +, spaces or dashes). Ensures reasonable length.
bool validatePhone(const std::string& phone);
