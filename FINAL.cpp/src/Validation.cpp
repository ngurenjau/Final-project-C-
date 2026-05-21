#include "../include/Validation.h"
#include <iostream>
#include <regex>

std::string safeGetLine(std::istream& in) {
    std::string line;
    // Clear any error state that might prevent getline from working
    if (!in.good()) {
        in.clear();
    }
    std::getline(in, line);
    return line;
}

bool safeGetInt(int& out, std::istream& in) {
    std::string line = safeGetLine(in);
    try {
        size_t idx = 0;
        long long val = std::stoll(line, &idx);
        if (idx != line.size()) return false;
        out = static_cast<int>(val);
        return true;
    } catch (...) {
        return false;
    }
}

bool safeGetPositiveInt(int& out, int minValue, std::istream& in) {
    if (!safeGetInt(out, in)) return false;
    return out >= minValue;
}

bool validateEmail(const std::string& email) {
    if (email.empty() || email.size() > 254) return false;
    static const std::regex re(R"(^[A-Za-z0-9._%+-]+@[A-Za-z0-9.-]+\.[A-Za-z]{2,}$)");
    return std::regex_match(email, re);
}

bool validatePhone(const std::string& phone) {
    if (phone.size() != 10) return false;
    if (phone.rfind("07", 0) != 0 && phone.rfind("01", 0) != 0) return false;
    for (char c : phone) {
        if (!std::isdigit(static_cast<unsigned char>(c))) return false;
    }
    return true;
}
