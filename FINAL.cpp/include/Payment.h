#pragma once

#include <string>

class Payment {
public:
    virtual ~Payment() = default;
    virtual bool pay(double amount) = 0;
    virtual std::string getMethodName() const = 0;
};

class MobileMoney : public Payment {
public:
    bool pay(double amount) override;
    std::string getMethodName() const override;
};

class PayPal : public Payment {
public:
    bool pay(double amount) override;
    std::string getMethodName() const override;
};