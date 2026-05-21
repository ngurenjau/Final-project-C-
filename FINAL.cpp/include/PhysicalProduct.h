#pragma once

#include "Product.h"

class PhysicalProduct : public Product {
public:
    PhysicalProduct(const std::string& id, const std::string& name, double price, int stock);

    void display() const override;
    std::string getType() const override;
};