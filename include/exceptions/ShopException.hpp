#ifndef SHOP_EXCEPTION_HPP
#define SHOP_EXCEPTION_HPP

#include "Exception.hpp"
using namespace std;

class ChoiceInvalid : public Exception {
    public:
        const char* what() const noexcept override {
            return "Choice is invalid!";
        }
};

class ItemNotFound : public Exception {
    public:
        const char* what() const noexcept override {
            return "Item not found!";
        }
};

class GoldNotEnough : public Exception {
    public:
        const char* what() const noexcept override {
            return "Your gold is not enough!";
        }
};

class NotEnoughStock : public Exception {
    public:
        const char* what() const noexcept override {
            return "Not enough stock!";
        }
};

#endif  // !SHOP_EXCEPTION_HPP