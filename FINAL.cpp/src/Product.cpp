#include "../include/Product.h"

Product::Product(const std::string& id, const std::string& name, double price, int stock)
    : id(id), name(name), price(price), stock(stock) {}

Product::~Product() = default;

std::string Product::getId() const {
    return id;
}

std::string Product::getName() const {
    return name;
}

double Product::getPrice() const {
    return price;
}

int Product::getStock() const {
    return stock;
}

bool Product::hasStock(int amount) const {
    return amount > 0 && stock >= amount;
}

bool Product::reduceStock(int amount) {
    if (!hasStock(amount))
        return false;
    stock -= amount;
    return true;
}

bool Product::increaseStock(int amount) {
    if (amount <= 0) return false;
    stock += amount;
    return true;
}
