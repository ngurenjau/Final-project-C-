#pragma once
#include <vector>
#include <memory>
#include <string>
#include "Product.h"

struct CartItem {
    std::shared_ptr<Product> product;
    int quantity;
};

class Cart {
private:
    std::vector<CartItem> items;

public:
    bool addItem(const std::shared_ptr<Product>& product, int quantity);
    bool add(const std::shared_ptr<Product>& product, int quantity) {
        return addItem(product, quantity);
    }

    bool isEmpty() const;
    double getTotal() const;
    double total() const {
        return getTotal();
    }
    int quantityForProduct(const std::string& productId) const;
    const std::vector<CartItem>& getItems() const;
    void clear();
};