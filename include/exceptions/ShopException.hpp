#ifndef SHOP_EXCEPTION_HPP
#define SHOP_EXCEPTION_HPP

#include <exception>
using namespace std;

class ChoiceInvalid : public exception {
    public:
        const char* what() const noexcept override {
            return "Choice is invalid!";
        }
};

class ItemNotFound : public exception {
    public:
        const char* what() const noexcept override {
            return "Item not found!";
        }
};

class GoldNotEnough : public exception {
    public:
        const char* what() const noexcept override {
            return "Your gold is not enough!";
        }
};

#endif  // !SHOP_EXCEPTION_HPP