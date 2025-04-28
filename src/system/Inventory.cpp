#include "Inventory.hpp"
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
    return get<0>(slot) ? get<0>(slot)->getId() : "";
}
string Inventory::getItemName(const BackpackSlot& slot) const {
    return get<0>(slot) ? get<0>(slot)->getName() : "";
}
int Inventory::getItemCount(const BackpackSlot& slot) const {
    return get<1>(slot);
}

bool Inventory::addItem(shared_ptr<Item> item) {
    int count = 1;
    bool spaceAvailable = false;

    // Try to stack first
    for (int i = 0; i < BACKPACK_ROWS; ++i) {
        for (int j = 0; j < BACKPACK_COLS; ++j) {
            auto& slot = backpack[i][j];
            if (get<0>(slot) && get<0>(slot)->getId() == item->getId() && get<1>(slot) < MAX_STACK) { // whole ->getId() masih bermasalah huhuhu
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
                // Assume using item just decreases the count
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
            if (get<0>(slot))
                cout << get<0>(slot)->getId() << " (" << setw(2) << get<1>(slot) << ") | ";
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

vector<pair<bool, string>> Inventory::getInfoEquipped() {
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
        throw std::out_of_range("Invalid inventory slot.");
    }

    backpack[row][col] = {item, amount, row, col};
}

bool Inventory::isValidSlot(int row, int col) const {
    return (row >= 0 && row < BACKPACK_ROWS && col >= 0 && col < BACKPACK_COLS);
}