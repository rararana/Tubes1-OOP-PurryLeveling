#include <vector>
#include <stdexcept>
#include <iostream>
#include <memory>
#include "Item.hpp"

template<typename T>
class Inventory {
    static const int ROWS = 8;
    static const int COLS = 4;
    static const int MAX_STACK = 64;

    std::vector<std::vector<std::vector<std::shared_ptr<T>>>> backpack;

public:
    Inventory() : backpack(ROWS, std::vector<std::vector<std::shared_ptr<T>>>(COLS)) {}

    void addItem(const std::shared_ptr<T>& item) {
        for (auto& row : backpack) {
            for (auto& slot : row) {
                if (!slot.empty() && *(slot[0]) == *item && slot.size() < MAX_STACK) {
                    slot.push_back(item);
                    return;
                }
            }
        }

        for (auto& row : backpack) {
            for (auto& slot : row) {
                if (slot.empty()) {
                    slot.push_back(item);
                    return;
                }
            }
        }

        throw std::runtime_error("Inventory penuh!");
    }

    void printInventory() const {
        std::cout << "Backpack (8x4):\n";
        for (int i = 0; i < ROWS; ++i) {
            for (int j = 0; j < COLS; ++j) {
                if (!backpack[i][j].empty()) {
                    std::cout << backpack[i][j][0]->getID() << "(" << backpack[i][j].size() << ")\t";
                } else {
                    std::cout << "[empty]\t";
                }
            }
            std::cout << "\n";
        }
    }

    Inventory<T>& operator+(const std::shared_ptr<T>& item) {
        addItem(item);
        return *this;
    }
};