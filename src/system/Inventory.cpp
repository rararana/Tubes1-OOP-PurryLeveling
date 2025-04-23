#pragma once
#include "Items.hpp"
#include <vector>
#include <stdexcept>
#include <iostream>
#include <memory>
using namespace std;

template<typename T>
class Inventory {
    static const int ROWS = 8;
    static const int COLS = 4;
    static const int MAX_STACK = 64;

    vector<vector<vector<shared_ptr<T>>>> backpack;

public:
    Inventory() : backpack(ROWS, vector<vector<shared_ptr<T>>>(COLS)) {}

    void addItem(const shared_ptr<T>& item) {
        for (int i = 0; i < ROWS; ++i) {
            for (int j = 0; j < COLS; ++j) {
                if (backpack[i][j].empty()) {
                    backpack[i][j].push_back(item);
                    return;
                } else if (backpack[i][j][0]->getID() == item->getID()) {
                    if (backpack[i][j].size() < MAX_STACK) {
                        backpack[i][j].push_back(item);
                        return;
                    } else {
                        throw runtime_error("Slot penuh!");
                    }
                }
            }
        }
        throw runtime_error("Inventory penuh!");
    }

    void useItem(const string& id) {
        for (int i = 0; i < ROWS; ++i) {
            for (int j = 0; j < COLS; ++j) {
                if (!backpack[i][j].empty() && backpack[i][j][0]->getID() == id) {
                    backpack[i][j][0]->use();
                    backpack[i][j].erase(backpack[i][j].begin());
                    return;
                }
            }
        }
        throw runtime_error("Item tidak ditemukan!");
    }

    void printInventory() const {
        cout << "Backpack (8x4):\n";
        for (int i = 0; i < ROWS; ++i) {
            for (int j = 0; j < COLS; ++j) {
                if (!backpack[i][j].empty()) {
                    cout << backpack[i][j][0]->getID() << "(" << backpack[i][j].size() << ")\t";
                } else {
                    cout << "[empty]\t";
                }
            }
            cout << "\n";
        }
    }

    Inventory<T>& operator+(const shared_ptr<T>& item) {
        addItem(item);
        return *this;
    }
};
