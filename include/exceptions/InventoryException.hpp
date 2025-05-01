#ifndef INVENTORY_EXCEPTION_HPP
#define INVENTORY_EXCEPTION_HPP

#include "Exception.hpp"
using namespace std;

class FailedOpenFile : public Exception {
    const char* what() const noexcept override {
        return "Failed to open file: ";
    }
};

class InventoryFullException : public Exception {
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

#endif  // !INVENTORY_EXCEPTION_HPP