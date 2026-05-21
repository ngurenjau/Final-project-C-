#include "../include/Payment.h"
#include <iomanip>
#include <iostream>

bool MobileMoney::pay(double amount) {
    if (amount <= 0)
        return false;

    std::cout << "Processing Mobile Money payment of Ksh. " << std::fixed << std::setprecision(2) << amount << std::defaultfloat << "...\n";
    std::cout << "Payment completed via " << getMethodName() << ".\n";
    return true;
}

std::string MobileMoney::getMethodName() const {
    return "Mobile Money";
}

bool PayPal::pay(double amount) {
    if (amount <= 0)
        return false;

    std::cout << "Processing PayPal payment of Ksh. " << std::fixed << std::setprecision(2) << amount << std::defaultfloat << "...\n";
    std::cout << "Payment completed via " << getMethodName() << ".\n";
    return true;
}

std::string PayPal::getMethodName() const {
    return "PayPal";
}
