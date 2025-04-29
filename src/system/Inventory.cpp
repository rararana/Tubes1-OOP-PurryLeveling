#include "Inventory.hpp"
#include "InventoryException.hpp"
#include <iomanip>
#include "Game.hpp"

using namespace std;

Inventory::Inventory() {
    backpack = vector<vector<BackpackSlot>>(BACKPACK_ROWS, vector<BackpackSlot>(BACKPACK_COLS, {nullptr, 0, 0, 0}));
    for (int row = 0; row < BACKPACK_ROWS; ++row) {
        for (int col = 0; col < BACKPACK_COLS; ++col) {
            std::get<2>(backpack[row][col]) = row; // set row
            std::get<3>(backpack[row][col]) = col; // set col
        }
    }
}

// Getter and Setter Inventory
bool Inventory::hasItem(const BackpackSlot& slot) const {
    return get<0>(slot) != nullptr;
}
string Inventory::getItemId(const BackpackSlot& slot) const {
    return get<0>(slot) ? get<0>(slot)->getId() : throw ItemNotFoundException();
}
string Inventory::getItemName(const BackpackSlot& slot) const {
    return get<0>(slot) ? get<0>(slot)->getName() : throw ItemNotFoundException();
}
int Inventory::getItemCount(const BackpackSlot& slot) const {
    return get<1>(slot);
}
int Inventory::getItemCount(const string& idItem) {
    int cnt = 0;
    for (int i = 0; i < BACKPACK_ROWS; ++i) {
        for (int j = 0; j < BACKPACK_COLS; ++j) {
            auto& slot = backpack[i][j];
            if (get<0>(slot) && get<0>(slot)->getId() == idItem) {
                cnt += get<1>(slot);
            }
        }
    }
    return cnt;
}

bool Inventory::addItem(shared_ptr<Item> item, int count) {
    bool spaceAvailable = false;

    // Try to stack first
    for (int i = 0; i < BACKPACK_ROWS; ++i) {
        for (int j = 0; j < BACKPACK_COLS; ++j) {
            auto& slot = backpack[i][j];
            if (get<0>(slot) && get<0>(slot)->getId() == item->getId() && get<1>(slot) < MAX_STACK) {
                int space = MAX_STACK - get<1>(slot);
                int add = min(space, count);
                get<1>(slot) += add;
                count -= add;
                if (count == 0) return true;
            }
        }
    }

    // Add to empty slot
    for (int i = 0; i < BACKPACK_ROWS && count > 0; ++i) {
        for (int j = 0; j < BACKPACK_COLS && count > 0; ++j) {
            auto& slot = backpack[i][j];
            if (!get<0>(slot)) {
                get<0>(slot) = item;
                int add = min(MAX_STACK, count);
                get<1>(slot) = add;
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
            if (get<0>(slot) && get<0>(slot)->getId() == itemId) {
                // using item just decreases the count
                --get<1>(slot);
                if (get<1>(slot) <= 0) {
                    get<0>(slot) = nullptr;
                    get<1>(slot) = 0;
                }
                cout << "Item " << itemId << " used.\n";
                return;
            }
        }
    }
    throw ItemNotFoundException();
}

vector<std::vector<BackpackSlot>> Inventory::getBackpack() const {
    return backpack;
}

void Inventory::printBackpack() const {
    cout << "> BACKPACK\n";
    cout << "===================[ Inventory ]====================" << endl;
    cout << "    ";
    for (char col = 'A'; col < 'A' + BACKPACK_COLS; ++col)
        cout << col << "     ";
    cout << endl;

    int emptySlot = 0;
    for (int i = 0; i < BACKPACK_ROWS; ++i) {
        cout << setw(2) << setfill('0') << (i + 1) << " | ";
        for (int j = 0; j < BACKPACK_COLS; ++j) {
            const auto& slot = backpack[i][j];
            if (get<0>(slot))
                cout << get<0>(slot)->getId() << " (" << setw(2) << get<1>(slot) << ") | ";
            else {
                cout << "         | ";
                ++emptySlot;
            }
        }
        cout << endl;
    }
    cout << "Total empty slot " << emptySlot << endl;
}

void Inventory::printEquipped() const {
    cout << "> EQUIPPED ITEM\n";
    cout << "===================[ Equipped Item ]====================" << endl;
    cout << "Weapon : " << (equippedWeapon ? equippedWeapon->getName() : "-") << endl;
    cout << "Armor (Head) : " << (equippedArmorHead ? equippedArmorHead->getName() : "-") << endl;
    cout << "Armor (Body)  : " << (equippedArmorBody ? equippedArmorBody->getName() : "-") << endl;
    cout << "Armor (Leg)   : " << (equippedArmorLegs ? equippedArmorLegs->getName() : "-") << endl;
    cout << "Pendant        : " << (equippedPendant ? equippedPendant->getName() : "-") << endl;
}

void Inventory::equipWeapon(shared_ptr<Weapon> weapon) {
    equippedWeapon = weapon;
    removeItem(weapon->getName(),1);
}

void Inventory::equipArmor(shared_ptr<Armor> armor) {
    string type = armor->getArmorType();
    if (type == "Head")
        equippedArmorHead = armor;
    else if (type == "Body")
        equippedArmorBody = armor;
    else if (type == "Legs")
        equippedArmorLegs = armor;
    removeItem(armor->getName(),1);
}

void Inventory::equipPendant(shared_ptr<Pendant> pendant) {
    equippedPendant = pendant;
    removeItem(pendant->getName(),1);
}

// Operator Overloading: tambah item ke Inventory
Inventory& Inventory::operator+=(std::shared_ptr<Item> item) {
    int count = 1;
    bool spaceAvailable = false;

    // Try to stack first
    for (int i = 0; i < BACKPACK_ROWS; ++i) {
        for (int j = 0; j < BACKPACK_COLS; ++j) {
            auto& slot = backpack[i][j];
            if (get<0>(slot) && get<0>(slot)->getId() == item->getId() && get<1>(slot) < MAX_STACK) {
                int space = MAX_STACK - get<1>(slot);
                int add = std::min(space, count);
                get<1>(slot) += add;
                count -= add;
                if (count == 0) return *this;
            }
        }
    }

    // Add to empty slot
    for (int i = 0; i < BACKPACK_ROWS && count > 0; ++i) {
        for (int j = 0; j < BACKPACK_COLS && count > 0; ++j) {
            auto& slot = backpack[i][j];
            if (!get<0>(slot)) {
                get<0>(slot) = item;
                int add = std::min(MAX_STACK, count);
                get<1>(slot) = add;
                count -= add;
                spaceAvailable = true;
            }
        }
    }

    if (!spaceAvailable) throw InventoryFullException();
    return *this;
}

Inventory Inventory::operator+(std::shared_ptr<Item> item) const {
    Inventory result = *this;  
    result += item;          
    return result;
}

// Operator Overloading: membandingkan 2 Inventory
bool Inventory::operator==(const Inventory& other) const {
    for (int i = 0; i < BACKPACK_ROWS; ++i) {
        for (int j = 0; j < BACKPACK_COLS; ++j) {
            if (get<0>(backpack[i][j]) && get<0>(other.backpack[i][j])) {
                if (get<0>(backpack[i][j])->getId() != get<0>(other.backpack[i][j])->getId() ||
                    get<1>(backpack[i][j]) != get<1>(other.backpack[i][j]))
                    return false;
            }
            else if (get<0>(backpack[i][j]) || get<0>(other.backpack[i][j])) {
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

vector<pair<bool, string>> Inventory::getInfoEquipped() const {
    vector<pair<bool, string>> info;
    info.push_back({equippedWeapon != nullptr, equippedWeapon == nullptr ? "" : equippedWeapon->getId()});
    info.push_back({equippedArmorHead != nullptr, equippedArmorHead == nullptr ? "" : equippedArmorHead->getId()});
    info.push_back({equippedArmorBody != nullptr, equippedArmorBody == nullptr ? "" : equippedArmorBody->getId()});
    info.push_back({equippedArmorLegs != nullptr, equippedArmorLegs == nullptr ? "" : equippedArmorLegs->getId()});
    info.push_back({equippedPendant != nullptr, equippedPendant == nullptr ? "" : equippedPendant->getId()});
    return info;
}

void Inventory::insertItemAt(std::shared_ptr<Item> item, int amount, int row, int col) {
    if (!isValidSlot(row, col)) {
        throw InvalidInventorySlot();
    }

    backpack[row][col] = {item, amount, row, col};
}

bool Inventory::isValidSlot(int row, int col) const {
    return (row >= 0 && row < BACKPACK_ROWS && col >= 0 && col < BACKPACK_COLS);
}

void Inventory::showItems() const {
    cout << "List of Your Items: \n";
    cout << "No." << "ID" << setw(10) << "Item Name" << setw(25) << "Quantity" << endl;
    for (int i = 0; i < BACKPACK_ROWS; ++i) {
        for (int j = 0; j < BACKPACK_COLS; ++j) {
            const auto& slot = backpack[i][j];
            if (get<0>(slot)) { // show Item ID, item name, dan jumlahnya (yang tidak kosong)
                cout << i + 1 << ". " 
                << setw(10) << " | " << get<0>(slot)->getId() << " "
                << setw(25) << " | " << get<0>(slot)->getName() << " "
                << " | " << get<1>(slot) << ")\n";            
            }
        }
    }
}

void Inventory::removeItem(string itemId, int quantity) {
    for (int i = 0; i < BACKPACK_ROWS; ++i) {
        for (int j = 0; j < BACKPACK_COLS; ++j) {
            auto& slot = backpack[i][j];
            if (get<0>(slot) && get<0>(slot)->getId() == itemId) {
                if (get<1>(slot) >= quantity) {
                    get<1>(slot) -= quantity;
                    if (get<1>(slot) == 0) {
                        get<0>(slot) = nullptr;
                    }
                    cout << "Item " << itemId<< " is removed from inventory.\n";
                } else {
                    cout << "Too much quantity to be deleted.\n";
                }
                return;
            }
        }
    }
    throw ItemNotFoundException();
}

bool Inventory::isPotion() const {
    for (int i = 0; i < BACKPACK_ROWS; ++i) {
        for (int j = 0; j < BACKPACK_COLS; ++j) {
            const auto& slot = backpack[i][j];
            if (get<0>(slot)&& get<0>(slot)->getType() == ItemType::Potion) {
                return true;
            }
        }
    }
    return false;
}

void Inventory::showPotion() const {
    cout << "List of Your Potions:\n";
    cout << "No." << "ID" << setw(10) << "Item Name" << setw(25) << "Quantity" << endl;
    for (int i = 0; i < BACKPACK_ROWS; ++i) {
        for (int j = 0; j < BACKPACK_COLS; ++j) {
            const auto& slot = backpack[i][j];
            if (get<0>(slot) && get<0>(slot)->getType() == ItemType::Potion) { // show Item ID, item name, dan jumlahnya (yang tidak kosong)
                cout << i + 1 << ". " 
                << setw(10) << " | " << get<0>(slot)->getId() << " "
                << setw(25) << " | " << get<0>(slot)->getName() << " "
                << " | " << get<1>(slot) << ")\n";            
            }
        }
    }
}

vector<shared_ptr<Item>> Inventory::getEquipped() const {
    vector<shared_ptr<Item>> equipped;
    if (equippedWeapon != nullptr) equipped.push_back(equippedWeapon);
    if (equippedArmorHead != nullptr) equipped.push_back(equippedArmorHead);
    if (equippedArmorBody != nullptr) equipped.push_back(equippedArmorBody);
    if (equippedArmorLegs != nullptr) equipped.push_back(equippedArmorLegs);
    if (equippedPendant != nullptr) equipped.push_back(equippedPendant);
    return equipped;
}