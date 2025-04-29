#ifndef INVENTORY_EXCEPTION_HPP
#define INVENTORY_EXCEPTION_HPP

#include <exception>
using namespace std;

class FailedOpenFile : public exception {
    const char* what() const noexcept override {
        return "Failed to open file: ";
    }
};

class InventoryFullException : public exception {
    const char* what() const noexcept override {
        return "Backpack is full!";
    }
};

class ItemNotFoundException : public exception {
    const char* what() const noexcept override {
        return "Item not found in Inventory!";
    }
};

class InvalidInventorySlot : public exception {
    const char* what() const noexcept override {
        return "Invalid inventory slot.";
    }
};

#endif  // !INVENTORY_EXCEPTION_HPP