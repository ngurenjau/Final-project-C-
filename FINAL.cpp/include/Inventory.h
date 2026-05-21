#pragma once
#include "Product.h"
#include <memory>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <mutex>
#include <vector>

// Inventory manages products and enforces uniqueness of product IDs and names.
class Inventory {
public:
    // Attempt to register a product. Returns false if a duplicate id or name exists.
    bool registerProduct(const std::shared_ptr<Product>& product) {
        if (!product) return false;
        std::lock_guard<std::mutex> lock(mutex_);
        const auto& id = product->getId();
        const auto& name = product->getName();
        if (byId_.count(id) || names_.count(name))
            return false;
        byId_[id] = product;
        names_.insert(name);
        return true;
    }

    // Unregister product (called when removing a product)
    void unregisterProduct(const std::string& id) {
        std::lock_guard<std::mutex> lock(mutex_);
        auto it = byId_.find(id);
        if (it != byId_.end()) {
            names_.erase(it->second->getName());
            byId_.erase(it);
        }
    }

    std::shared_ptr<Product> getById(const std::string& id) const {
        std::lock_guard<std::mutex> lock(mutex_);
        auto it = byId_.find(id);
        return it != byId_.end() ? it->second : nullptr;
    }

    std::vector<std::shared_ptr<Product>> allProducts() const {
        std::lock_guard<std::mutex> lock(mutex_);
        std::vector<std::shared_ptr<Product>> out;
        out.reserve(byId_.size());
        for (auto &p : byId_) out.push_back(p.second);
        return out;
    }

private:
    mutable std::mutex mutex_;
    std::unordered_map<std::string, std::shared_ptr<Product>> byId_;
    std::unordered_set<std::string> names_;
};