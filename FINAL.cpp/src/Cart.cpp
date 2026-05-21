#include "../include/Cart.h"

bool Cart::addItem(const std::shared_ptr<Product>& product, int quantity) {
    if (!product || quantity <= 0)
        return false;

    int existingQuantity = quantityForProduct(product->getId());
    if (!product->hasStock(existingQuantity + quantity))
        return false;

    for (auto& item : items) {
        if (item.product->getId() == product->getId()) {
            item.quantity += quantity;
            return true;
        }
    }

    items.push_back(CartItem{product, quantity});
    return true;
}

bool Cart::isEmpty() const {
    return items.empty();
}

double Cart::getTotal() const {
    double sum = 0.0;
    for (const auto& item : items) {
        sum += item.product->getPrice() * item.quantity;
    }
    return sum;
}

int Cart::quantityForProduct(const std::string& productId) const {
    for (const auto& item : items) {
        if (item.product->getId() == productId)
            return item.quantity;
    }
    return 0;
}

const std::vector<CartItem>& Cart::getItems() const {
    return items;
}

void Cart::clear() {
    items.clear();
}
