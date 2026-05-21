#include "../include/DigitalProduct.h"
#include <iostream>

DigitalProduct::DigitalProduct(const std::string& id, const std::string& name, double price, int stock)
    : Product(id, name, price, stock) {}

void DigitalProduct::display() const {
    std::cout << "[DIGITAL] " << name << " - Ksh. " << price << " (available: " << stock << ")\n";
}

std::string DigitalProduct::getType() const {
    return "Digital";
}
