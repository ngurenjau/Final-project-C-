#include <iostream>
#include <memory>
#include <iomanip>
#include <algorithm>
#include "include/PhysicalProduct.h"
#include "include/DigitalProduct.h"
#include "include/Cart.h"
#include "include/Order.h"
#include "include/Payment.h"
#include "include/Inventory.h"
#include "include/Validation.h"

static double safeParseDouble(const std::string& s, bool& ok) {
    try {
        size_t idx = 0;
        double v = std::stod(s, &idx);
        ok = (idx == s.size());
        return v;
    } catch (...) {
        ok = false;
        return 0.0;
    }
}

void printMenu() {
    std::cout << "\n=== E-Commerce Menu ===\n";
    std::cout << "1. View Products\n";
    std::cout << "2. Add To Cart\n";
    std::cout << "3. View Cart\n";
    std::cout << "4. Checkout\n";
    std::cout << "5. Admin Mode\n";
    std::cout << "6. Exit\n";
    std::cout << "Choose an option: ";
}

std::vector<std::shared_ptr<Product>> getSortedProducts(const Inventory& inventory) {
    auto products = inventory.allProducts();
    std::sort(products.begin(), products.end(), [](const std::shared_ptr<Product>& a, const std::shared_ptr<Product>& b) {
        return a->getName() < b->getName();
    });
    return products;
}

void displayProductList(const std::vector<std::shared_ptr<Product>>& products) {
    if (products.empty()) {
        std::cout << "  (no products available)\n";
        return;
    }

    std::cout << "\nAvailable Products:\n";
    std::cout << std::left << std::setw(4) << "No." << std::setw(28) << "Name" << std::setw(14) << "Price" << "Stock\n";
    std::cout << std::string(56, '-') << "\n";
    for (size_t index = 0; index < products.size(); ++index) {
        const auto& p = products[index];
        std::cout << std::setw(4) << (index + 1)
                  << std::setw(28) << p->getName();
        std::cout << "Ksh. ";
        std::cout << std::fixed << std::setprecision(2) << std::setw(7) << p->getPrice();
        std::cout << std::resetiosflags(std::ios_base::fixed) << std::setw(8) << "";
        std::cout << p->getStock() << "\n";
    }
}

void preloadDefaultProducts(Inventory& inventory) {
    const auto products = std::vector<std::shared_ptr<Product>>{
        std::make_shared<PhysicalProduct>("P001", "Laptop", 75000.00, 10),
        std::make_shared<PhysicalProduct>("P002", "Gaming Mouse", 5000.00, 50),
        std::make_shared<PhysicalProduct>("P003", "Keyboard", 3000.00, 30),
        std::make_shared<DigitalProduct>("D001", "C++ Programming Guide", 2000.00, 100)
    };

    for (const auto& product : products) {
        inventory.registerProduct(product);
    }
}

int main() {
    Inventory inventory;
    Cart cart;

    preloadDefaultProducts(inventory);
    std::cout << "========== E-Commerce System ==========" << "\n";
    std::cout << "Default products are available for shopping.\n";

    while (true) {
        printMenu();
        int choice = 0;
        if (!safeGetInt(choice)) {
            std::cout << "Invalid input. Please enter a number between 1 and 6.\n";
            continue;
        }

        if (choice == 1) {
            auto products = getSortedProducts(inventory);
            displayProductList(products);

        } else if (choice == 2) {
            auto products = getSortedProducts(inventory);
            if (products.empty()) { std::cout << "No products available to add.\n"; continue; }
            displayProductList(products);

            std::cout << "Select product number: ";
            int productNumber = 0;
            if (!safeGetInt(productNumber) || productNumber < 1 || productNumber > static_cast<int>(products.size())) {
                std::cout << "Invalid selection.\n";
                continue;
            }

            auto product = products[productNumber - 1];
            std::cout << "Enter quantity: ";
            int qty = 0;
            if (!safeGetPositiveInt(qty, 1)) { std::cout << "Invalid quantity.\n"; continue; }

            if (!product->hasStock(qty)) { std::cout << "Requested quantity exceeds available stock.\n"; continue; }
            if (!cart.add(product, qty)) {
                std::cout << "Failed to add to cart.\n";
            } else {
                std::cout << "Added to cart.\n";
            }

        } else if (choice == 3) {
            std::cout << "Cart Contents:\n";
            const auto& items = cart.getItems();
            if (items.empty()) { std::cout << "(cart is empty)\n"; continue; }
            for (const auto& it : items) {
                std::cout << it.product->getName() << " x" << it.quantity << " - Ksh. " << std::fixed << std::setprecision(2) << (it.product->getPrice() * it.quantity) << "\n";
            }
            std::cout << std::defaultfloat << std::setprecision(6);
            std::cout << "Total: Ksh. " << std::fixed << std::setprecision(2) << cart.total() << "\n";
            std::cout << std::defaultfloat << std::setprecision(6);

        } else if (choice == 4) {
            if (cart.isEmpty()) { std::cout << "Cart is empty.\n"; continue; }

            std::cout << "\nReview your cart before checkout:\n";
            const auto& items = cart.getItems();
            for (const auto& it : items) {
                std::cout << "  " << it.product->getName() << " x" << it.quantity << " - Ksh. " << std::fixed << std::setprecision(2) << (it.product->getPrice() * it.quantity) << "\n";
            }
            std::cout << std::defaultfloat << std::setprecision(6);
            std::cout << "Total amount: Ksh. " << std::fixed << std::setprecision(2) << cart.total() << "\n";
            std::cout << std::defaultfloat << std::setprecision(6);

            Order order;
            order.createFromCart(cart);

            if (!order.validateStock()) {
                std::cout << "One or more items in your cart exceed available stock.\n";
                continue;
            }

            std::cout << "Choose payment method:\n";
            std::cout << "  1. Mobile Money\n";
            std::cout << "  2. PayPal\n";
            std::cout << "Select payment method: ";
            int pm = 0;
            if (!safeGetInt(pm) || (pm != 1 && pm != 2)) { std::cout << "Invalid payment method.\n"; continue; }

            std::unique_ptr<Payment> payment;
            if (pm == 1) {
                std::cout << "Enter phone number: ";
                std::string phone = safeGetLine();
                if (!validatePhone(phone)) { std::cout << "Invalid phone number.\n"; continue; }
                payment = std::make_unique<MobileMoney>();
            } else {
                std::cout << "Enter email: ";
                std::string email = safeGetLine();
                if (!validateEmail(email)) { std::cout << "Invalid email address.\n"; continue; }
                payment = std::make_unique<PayPal>();
            }

            double total = order.getTotal();
            if (!payment->pay(total)) {
                std::cout << "Payment failed.\n";
                continue;
            }

            if (!order.applyStockReduction()) {
                std::cout << "Error applying inventory updates after payment.\n";
                continue;
            }

            cart.clear();
            std::cout << "Order completed successfully!\n";

        } else if (choice == 5) {
            while (true) {
                std::cout << "\n=== Admin Mode ===\n";
                std::cout << "1. Add Product\n";
                std::cout << "2. Return to Main Menu\n";
                std::cout << "Select an admin option: ";

                int adminChoice = 0;
                if (!safeGetInt(adminChoice)) {
                    std::cout << "Invalid input.\n";
                    continue;
                }
                if (adminChoice == 1) {
                    std::cout << "Add Product\n";
                    std::cout << "Enter Product ID: ";
                    std::string id = safeGetLine();
                    if (id.empty()) { std::cout << "Product ID cannot be empty.\n"; continue; }

                    std::cout << "Enter Product Name: ";
                    std::string name = safeGetLine();
                    if (name.empty()) { std::cout << "Product name cannot be empty.\n"; continue; }

                    std::cout << "Enter Price: ";
                    std::string priceLine = safeGetLine();
                    bool ok = false;
                    double price = safeParseDouble(priceLine, ok);
                    if (!ok || price < 0.0) { std::cout << "Invalid price.\n"; continue; }

                    std::cout << "Enter Stock (integer): ";
                    int stock = 0;
                    if (!safeGetPositiveInt(stock, 0)) { std::cout << "Invalid stock value.\n"; continue; }

                    std::cout << "Product Type (1=Physical,2=Digital): ";
                    int ptype = 0;
                    if (!safeGetInt(ptype) || (ptype != 1 && ptype != 2)) {
                        std::cout << "Invalid product type.\n";
                        continue;
                    }

                    std::shared_ptr<Product> p;
                    if (ptype == 1)
                        p = std::make_shared<PhysicalProduct>(id, name, price, stock);
                    else
                        p = std::make_shared<DigitalProduct>(id, name, price, stock);

                    if (!inventory.registerProduct(p)) {
                        std::cout << "Cannot add product: duplicate ID or name detected.\n";
                    } else {
                        std::cout << "Product added successfully.\n";
                    }
                } else if (adminChoice == 2) {
                    break;
                } else {
                    std::cout << "Invalid admin option.\n";
                }
            }

        } else if (choice == 6) {
            std::cout << "Exiting. Goodbye.\n";
            break;

        } else {
            std::cout << "Invalid option. Please choose 1-6.\n";
        }
    }

    return 0;
}