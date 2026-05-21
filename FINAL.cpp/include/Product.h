#pragma once

#include <string>

class Product {
protected:
    std::string id;
    std::string name;
    double price;
    int stock;

public:
    Product(const std::string& id, const std::string& name, double price, int stock);
    virtual ~Product();

    std::string getId() const;
    std::string getName() const;
    double getPrice() const;
    int getStock() const;

    bool hasStock(int amount) const;
    bool reduceStock(int amount);
    // Increase stock by amount (amount must be positive). Returns true on success.
    bool increaseStock(int amount);

    virtual void display() const = 0;
    virtual std::string getType() const = 0;
};