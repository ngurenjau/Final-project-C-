#pragma once
#include <vector>
#include <iostream>
#include "Cart.h"

class Order {
private:
    std::vector<CartItem> items;
    double totalAmount = 0;

public:
    void createFromCart(Cart& cart) {
        items = cart.getItems();
        totalAmount = cart.total();
    }

    // Validate that all items still have sufficient stock.
    bool validateStock() const {
        for (const auto& it : items) {
            if (!it.product || it.quantity <= 0) return false;
            if (!it.product->hasStock(it.quantity)) return false;
        }
        return true;
    }

    // Apply stock reduction for all items; if any reduction fails, rollback previous reductions and return false.
    bool applyStockReduction() {
        std::vector<std::pair<std::shared_ptr<Product>, int>> reduced;
        for (auto& it : items) {
            if (!it.product) continue;
            if (!it.product->reduceStock(it.quantity)) {
                // rollback previous successful reductions
                for (auto& r : reduced) r.first->increaseStock(r.second);
                return false;
            }
            reduced.emplace_back(it.product, it.quantity);
        }
        return true;
    }

    double getTotal() const {
        return totalAmount;
    }

    void display() {
        std::cout << "ORDER SUMMARY\n";
        for (auto& i : items)
            std::cout << i.product->getName() << " x" << i.quantity << "\n";

        std::cout << "TOTAL: " << totalAmount << "\n";
    }
};