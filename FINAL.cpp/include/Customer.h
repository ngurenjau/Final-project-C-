#pragma once
#include <string>

class Customer {
private:
    std::string id, name, email;

public:
    Customer(std::string id, std::string name, std::string email)
        : id(id), name(name), email(email) {}

    std::string getId() const { return id; }
    std::string getName() const { return name; }
    std::string getEmail() const { return email; }
};
