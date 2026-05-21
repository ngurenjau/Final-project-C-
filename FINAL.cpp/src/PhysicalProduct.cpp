#include "../include/PhysicalProduct.h"
#include <iostream>

PhysicalProduct::PhysicalProduct(const std::string& id, const std::string& name, double price, int stock)
    : Product(id, name, price, stock) {}

void PhysicalProduct::display() const {
    std::cout << "[PHYSICAL] " << name << " - Ksh. " << price << " (stock: " << stock << ")\n";
}

std::string PhysicalProduct::getType() const {
    return "Physical";
}
