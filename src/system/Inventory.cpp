#include "Inventory.hpp"
#include <iomanip>
#include "Game.hpp"
#include "Item.hpp"

using namespace std;

Inventory::Inventory() {
    backpack.resize(BACKPACK_ROWS, std::vector<BackpackSlot>(BACKPACK_COLS, {nullptr, 0}));
}

// Getter and Setter Inventory
bool Inventory::hasItem(const BackpackSlot& slot) const {
    return slot.first != nullptr;
}
string Inventory::getItemId(const BackpackSlot& slot) const {
    return slot.first ? slot.first->getId() : "";
}
string Inventory::getItemName(const BackpackSlot& slot) const {
    return slot.first ? slot.first->getName() : "";
}
int Inventory::getItemCount(const BackpackSlot& slot) const {
    return slot.second;
}

bool Inventory::addItem(shared_ptr<Item> item) {
    int count = 1;
    bool spaceAvailable = false;

    // Try to stack first
    for (int i = 0; i < BACKPACK_ROWS; ++i) {
        for (int j = 0; j < BACKPACK_COLS; ++j) {
            auto& slot = backpack[i][j];
            if (slot.first && slot.first->getId() == item->getId() && slot.second < MAX_STACK) { // whole ->getId() masih bermasalah huhuhu
                int space = MAX_STACK - slot.second;
                int add = min(space, count);
                slot.second += add;
                count -= add;
                if (count == 0) return true;
            }
        }
    }

    // Add to empty slot
    for (int i = 0; i < BACKPACK_ROWS && count > 0; ++i) {
        for (int j = 0; j < BACKPACK_COLS && count > 0; ++j) {
            auto& slot = backpack[i][j];
            if (!slot.first) {
                slot.first = item;
                int add = min(MAX_STACK, count);
                slot.second = add;
                count -= add;
                spaceAvailable = true;
            }
        }
    }

    if (!spaceAvailable) throw InventoryFullException();
    return count == 0;
}

void Inventory::useItem(const string& itemId) {
    for (int i = 0; i < BACKPACK_ROWS; ++i) {
        for (int j = 0; j < BACKPACK_COLS; ++j) {
            auto& slot = backpack[i][j];
            if (slot.first && slot.first->getId() == itemId) {
                // Assume using item just decreases the count
                --slot.second;
                if (slot.second <= 0) {
                    slot.first = nullptr;
                    slot.second = 0;
                }
                cout << "Item " << itemId << " used.\n";
                return;
            }
        }
    }
    throw ItemNotFoundException();
}

void Inventory::printBackpack() const {
    cout << "> BACKPACK\n";
    cout << "===================[ Penyimpanan ]====================" << endl;
    cout << "    ";
    for (char col = 'A'; col < 'A' + BACKPACK_COLS; ++col)
        cout << col << "     ";
    cout << endl;

    int emptySlot = 0;
    for (int i = 0; i < BACKPACK_ROWS; ++i) {
        cout << setw(2) << setfill('0') << (i + 1) << " | ";
        for (int j = 0; j < BACKPACK_COLS; ++j) {
            const auto& slot = backpack[i][j];
            if (slot.first)
                cout << slot.first->getId() << " (" << setw(2) << slot.second << ") | ";
            else {
                cout << "         | ";
                ++emptySlot;
            }
        }
        cout << endl;
    }
    cout << "Total slot kosong: " << emptySlot << endl;
}

void Inventory::printEquipped() const {
    cout << "> EQUIPPED ITEM\n";
    cout << "===================[ Equipped Item ]====================" << endl;
    cout << "Weapon : " << (equippedWeapon ? equippedWeapon->getName() : "-") << endl;
    cout << "Armor (Kepala) : " << (equippedArmorHead ? equippedArmorHead->getName() : "-") << endl;
    cout << "Armor (Badan)  : " << (equippedArmorBody ? equippedArmorBody->getName() : "-") << endl;
    cout << "Armor (Kaki)   : " << (equippedArmorLegs ? equippedArmorLegs->getName() : "-") << endl;
    cout << "Pendant        : " << (equippedPendant ? equippedPendant->getName() : "-") << endl;
}

int Inventory::getItemCount(string itemID) const {
    for (int i = 0; i < BACKPACK_ROWS; ++i) {
        for (int j = 0; j < BACKPACK_COLS; ++j) {
            const auto& slot = backpack[i][j];
            if (slot.first && slot.first->getId() == itemID) {
                return slot.second;
            }
        }
    }
    return 0;
}

void Inventory::showItems() const {
    cout << "Daftar item yang dimiliki:\n";
    cout << "No." << "ID" << setw(10) << "Item Name" << setw(25) << "Jumlah" << endl;
    for (int i = 0; i < BACKPACK_ROWS; ++i) {
        for (int j = 0; j < BACKPACK_COLS; ++j) {
            const auto& slot = backpack[i][j];
            if (slot.first) { // show Item ID, item name, dan jumlahnya (yang tidak kosong)
                cout << i + 1 << ". " 
                << setw(10) << " | " << slot.first->getId() << " "
                << setw(25) << " | " << slot.first->getName() << " "
                << " | " << slot.second << ")\n";            
            }
        }
    }
}

void Inventory::removeItem(string itemName, int quantity) {
    for (int i = 0; i < BACKPACK_ROWS; ++i) {
        for (int j = 0; j < BACKPACK_COLS; ++j) {
            auto& slot = backpack[i][j];
            if (slot.first && slot.first->getName() == itemName) {
                if (slot.second >= quantity) {
                    slot.second -= quantity;
                    if (slot.second == 0) {
                        slot.first = nullptr;
                    }
                    cout << "Item " << itemName << " berhasil dihapus dari inventory.\n";
                } else {
                    cout << "Jumlah item tidak cukup untuk dihapus.\n";
                }
                return;
            }
        }
    }
    cout << "Item tidak ditemukan di inventory.\n";
}

bool Inventory::isPotion() const {
    for (int i = 0; i < BACKPACK_ROWS; ++i) {
        for (int j = 0; j < BACKPACK_COLS; ++j) {
            const auto& slot = backpack[i][j];
            if (slot.first && slot.first->isPotion()) {
                return true;
            }
        }
    }
    return false;
}

void Inventory::showPotion() const {
    cout << "Daftar potion yang dimiliki:\n";
    cout << "No." << "ID" << setw(10) << "Item Name" << setw(25) << "Jumlah" << endl;
    for (int i = 0; i < BACKPACK_ROWS; ++i) {
        for (int j = 0; j < BACKPACK_COLS; ++j) {
            const auto& slot = backpack[i][j];
            if (slot.first && slot.first->isPotion()) { // show Item ID, item name, dan jumlahnya (yang tidak kosong)
                cout << i + 1 << ". " 
                << setw(10) << " | " << slot.first->getId() << " "
                << setw(25) << " | " << slot.first->getName() << " "
                << " | " << slot.second << ")\n";            
            }
        }
    }
}

// bool Inventory::isEmpty() const{
//     for (const auto& row : backpack) {
//         for (const auto& slot : row) {
//             if (slot.first != nullptr) {
//                 return false;
//             }
//         }
//     }
//     return true;
// }

// int Inventory::getItemCount(const std::string& itemId) const {
//     int count = 0;
//     for (const auto& row : backpack) {
//         for (const auto& slot : row) {
//             if (slot.first != nullptr && slot.first->getId() == itemId) {
//                 count += slot.second;
//             }
//         }
//     }
//     return count;
// }

// void Inventory::showItems() const {
//     cout << "Daftar item yang dimiliki:\n";
//     cout << "No." << "ID" << setw(10) << "Item Name" << setw(25) << "Jumlah" << endl;
//     for (int i = 0; i < BACKPACK_ROWS; ++i) {
//         for (int j = 0; j < BACKPACK_COLS; ++j) {
//             const auto& slot = backpack[i][j];
//             if (slot.first) { // show Item ID, item name, dan jumlahnya (yang tidak kosong)
//                 cout << i + 1 << ". " 
//                 << setw(10) << " | " << slot.first->getId() << " "
//                 << setw(25) << " | " << slot.first->getName() << " "
//                 << " | " << slot.second << ")\n";            
//             }
//         }
//     }
// }

// void Inventory::addItem(std::shared_ptr<Item> item, int qty) {
//     if (qty <= 0) {
//         cout << "Jumlah tidak valid.\n\n";
//         return;
//     }

//     string itemID = item->getId();

//     if (items.find(itemID) != items.end()) {
//         // Kalau item sudah ada, tambah quantity
//         items[itemID].second += qty;
//     } else {
//         // Kalau item belum ada, masukin baru
//         items[itemID] = {item, qty};
//     }
// }

// void Inventory::removeItem(const std::string& itemId, int qty) {
//     for (auto& row : backpack) {
//         for (auto& slot : row) {
//             if (slot.first != nullptr && slot.first->getId() == itemId) {
//                 if (slot.second > qty) {
//                     slot.second -= qty;
//                     return;
//                 } else {
//                     qty -= slot.second;
//                     slot = {nullptr, 0};
//                     if (qty == 0) return;
//                 }
//             }
//         }
//     }
//     if (qty > 0) {
//         throw ItemNotFoundException();
//     }
// }

void Inventory::equipWeapon(shared_ptr<Weapon> weapon) {
    equippedWeapon = weapon;
}

void Inventory::equipArmor(shared_ptr<Armor> armor) {
    string type = armor->getArmorType();
    if (type == "Head")
        equippedArmorHead = armor;
    else if (type == "Body")
        equippedArmorBody = armor;
    else if (type == "Legs")
        equippedArmorLegs = armor;
}

void Inventory::equipPendant(shared_ptr<Pendant> pendant) {
    equippedPendant = pendant;
}

// Operator Overloading: tambah item ke Inventory
Inventory& Inventory::operator+(const shared_ptr<Item>& item) {
    this->addItem(item);
    return *this;
}

// Operator Overloading: membandingkan 2 Inventory
bool Inventory::operator==(const Inventory& other) const {
    for (int i = 0; i < BACKPACK_ROWS; ++i) {
        for (int j = 0; j < BACKPACK_COLS; ++j) {
            if (backpack[i][j].first && other.backpack[i][j].first) {
                if (backpack[i][j].first->getId() != other.backpack[i][j].first->getId() ||
                    backpack[i][j].second != other.backpack[i][j].second)
                    return false;
            }
            else if (backpack[i][j].first || other.backpack[i][j].first) {
                return false;
            }
        }
    }
    return true;
}

// Template Generic untuk mencari item
template<typename T>
T Inventory::findItem(const std::string& id) const {
    for (const auto& row : backpack) {
        for (const auto& slot : row) {
            if (slot.first && slot.first->getId() == id) {
                return std::dynamic_pointer_cast<T::element_type>(slot.first);
            }
        }
    }
    throw ItemNotFoundException();
}

void Inventory::insertItemAt(std::shared_ptr<Item> item, int row, int col) {
    if (!isValidSlot(row, col)) {
        throw std::out_of_range("Invalid inventory slot.");
    }

    backpack[row][col] = std::make_pair(item, item->getAmount());
}

bool Inventory::isValidSlot(int row, int col) const {
    return (row >= 0 && row < BACKPACK_ROWS && col >= 0 && col < BACKPACK_COLS);
}