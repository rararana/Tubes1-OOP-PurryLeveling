#ifndef INVENTORY_EXCEPTION_HPP
#define INVENTORY_EXCEPTION_HPP

#include "Exception.hpp"
using namespace std;

class InventoryFullException : public exception {
    const char* what() const noexcept override {
        return "Backpack is full!";
    }
};

class ItemNotFoundException : public Exception {
    const char* what() const noexcept override {
        return "Item not found in Inventory!";
    }
};

class InvalidInventorySlot : public Exception {
    const char* what() const noexcept override {
        return "Invalid inventory slot.";
    }
};

class ItemNumOutOfBound : public exception {
    const char* what() const noexcept override {
        return "Item Number Out Of Bound.";
    }
};

#endif  // !INVENTORY_EXCEPTION_HPP