#include "Inventory.hpp"
#include "InventoryException.hpp"
#include <iomanip>
#include "Game.hpp"
#include "Styling.hpp"

using namespace std;

static string convertRaritytoString(Rarity rarity) {
    switch (rarity) {
        case Rarity::Common     : return "E";
        case Rarity::Uncommon   : return "D";
        case Rarity::Rare       : return "C";
        case Rarity::Epic       : return "B";
        case Rarity::Legendary  : return "A";
        case Rarity::Mythic     : return "S";
        default                 : return "E";
    }
}

Inventory::Inventory() {
    backpack = vector<vector<BackpackSlot>>(8, vector<BackpackSlot>(4, {nullptr, 0, 0, 0}));
    for (int row = 0; row < 8; ++row) {
        for (int col = 0; col < 4; ++col) {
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
    for (int i = 0; i < 8; ++i) {
        for (int j = 0; j < 4; ++j) {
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
    for (int i = 0; i < 8; ++i) {
        for (int j = 0; j < 4; ++j) {
            auto& slot = backpack[i][j];
            if (get<0>(slot) && get<0>(slot)->getId() == item->getId() && get<1>(slot) < 64) {
                int space = 64 - get<1>(slot);
                int add = min(space, count);
                get<1>(slot) += add;
                count -= add;
                if (count == 0) return true;
            }
        }
    }

    // Add to empty slot
    for (int i = 0; i < 8 && count > 0; ++i) {
        for (int j = 0; j < 4 && count > 0; ++j) {
            auto& slot = backpack[i][j];
            if (!get<0>(slot)) {
                get<0>(slot) = item;
                int add = min(64, count); //MAX STACK = 64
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
    for (int i = 0; i < 8; ++i) {
        for (int j = 0; j < 4; ++j) {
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

int Inventory::countPotion() const {
    int count = 0;
    for (int i = 0; i < 8; ++i) {
        for (int j = 0; j < 4; ++j) {
            auto& slot = backpack[i][j];
            if (get<0>(slot) && get<0>(slot)->getType() == ItemType::Potion) {
                count += get<1>(slot);
            }
        }
    }
    return count;
}

void Inventory::printBackpack() const {
    cout << Styling::BackpackHeader;
    cout << "=======================[ Inventory ]=======================" << endl;

    // Column headers
    cout << "   |";
    for (char col = 'A'; col < 'A' + 4; ++col)
        cout << "      " << col << "      |";
    cout << endl;

    cout << "----------------------------------------------------------" << endl;

    int emptySlot = 0;
    for (int i = 0; i < 8; ++i) {
        cout << setw(2) << (i + 1) << " |";
        for (int j = 0; j < 4; ++j) {
            const auto& slot = backpack[i][j];
            if (get<0>(slot)) {
                cout << " " << get<0>(slot)->getId() << "    " << "(" << setw(2) << get<1>(slot) << ") |";
            } else {
                cout << "             |";
                ++emptySlot;
            }
        }
        cout << endl;
    }

    cout << "Total empty slots: " << emptySlot << endl;
    cout << endl;
}

void Inventory::menuEquipment() {
    while (true) {
        cout << "Menu options:\n 1. See backpack details\n 2. See equipment\n 3. Use Equipment\n 4. Remove equipment\n 5. Back to home\n";
        cout << "Your input (number): ";
        int input;
        cin >> input;
        switch (input) {
            case 1:
                showItems();
                break;
            case 2:
                printEquipped();
                break;
            case 3:
                useEquipmentOption();
                break;
            case 4:
                removeEquipmentOption();
                break;
            case 5:
                return;
            default:
                cout << "Input must be between 1-5." << endl;
        }
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

void Inventory::removeEquipmentOption() {
    printEquipped();
    cout << endl;
    while (true) {
        cout << "Choose equipment to unequip:\n 1. Weapon\n 2. Armor (Head)\n 3. Armor (Body)\n 4. Armor (Leg)\n 5. Pendant\n 6. Back\n";
        cout << "Your choice (number): ";
        int input;
        cin >> input;
        cout << endl;
        switch (input) {
            case 1:
                handleRemoveEquipped("Weapon");
                return;
            case 2:
                handleRemoveEquipped("Armor Head");
                return;
            case 3:
                handleRemoveEquipped("Armor Body");
                return;
            case 4:
                handleRemoveEquipped("Armor Foot");
                return;
            case 5:
                handleRemoveEquipped("Pendant");
                return;
            case 6:
                return;
            default:
                cout << "Input must be between 1 - 6" << endl;                
        }
        cin.clear();
        cin.ignore(1000, '\n');
    }
}

void Inventory::handleRemoveEquipped(string type) {
    bool isEquipped = false;
    shared_ptr<Item> item;
    if (type == "Weapon" && equippedWeapon) {
        isEquipped = true;
        item = equippedWeapon; equippedWeapon = nullptr;
    } else if (type == "Armor Head" && equippedArmorHead) {
        isEquipped = true;
        item = equippedArmorHead; equippedArmorHead = nullptr;
    } else if (type == "Armor Body" && equippedArmorBody) {
        isEquipped = true;
        item = equippedArmorBody; equippedArmorBody = nullptr;
    } else if (type == "Armor Foot" && equippedArmorLegs) {
        isEquipped = true;
        item = equippedArmorLegs; equippedArmorLegs = nullptr;
    } else if (type == "Pendant" && equippedPendant) {
        isEquipped = true;
        item = equippedPendant; equippedPendant = nullptr;
    }

    if (isEquipped) {
        if (addItem(item, 1)) {
            cout << item->getName() << " has been unequipped as " << type << endl;    
            cout << item->getName() << " has been added in inventory " << endl;   
        }
    } else {
        cout << "You have not equipped " << type << endl;
    }
}

pair<int,int> Inventory::getRowCol(string id) {
    int foundRow = -1;
    int foundCol = -1;

    for (const auto& row : backpack) {
        for (const auto& slot : row) {
            const ItemPtr& item = std::get<0>(slot);
            if (item != nullptr) {
                string idItem = item->getId();
                if (id == idItem) {
                    foundRow = get<2>(slot);
                    foundCol = get<3>(slot);
                    return {foundRow, foundCol};
                }
            }
        }
    }
    return {-1,-1};
}

void Inventory::useEquipmentOption() {
    printEquipped();
    cout << endl;
    showItems();
    cout << endl;

    while (true) {
        try{
            int inputType;
            string itemId;
            char input;

            cout << "Part to equip:\n 1. Armor Head\n 2. Armor Body\n 3. Armor Foot\n 4. Weapon\n 5. Pendant\n 6. Back" << endl;
            cout << "Choose part (number): ";
            cin >> inputType;

            while (true) {
                cout << "Choose item (id): ";
                cin >> itemId;
                if (getItemCount(itemId) > 0) {
                    break;
                }
                while (true) {
                    cout << "Input is not valid. Want to go back? (y/n)" << endl;
                    cin >> input;
                    if (input == 'y') {
                        return;
                    } if (input == 'n') {
                        break;
                    } else {
                        cout << "Input must be y/n." << endl;
                    }
                }
            }

            pair<int, int> pos = getRowCol(itemId);

            if (get<0>(pos) == -1 && get<1>(pos) == -1) {
                throw ItemNumOutOfBound();
            }

            int row = get<0>(pos);
            int col = get<1>(pos);

            cout << "row: " << row << "col: " << col << endl;
                
            switch (inputType) {
                case 1:
                    handleEquip("Armor Head", ItemType::Armor, getItemFromBackpack(row,col));
                    break;
                case 2:
                    handleEquip("Armor Body", ItemType::Armor, getItemFromBackpack(row,col));
                    break;
                case 3:
                    handleEquip("Armor Foot", ItemType::Armor, getItemFromBackpack(row,col));
                    break;
                case 4:
                    handleEquip("Weapon", ItemType::Weapon, getItemFromBackpack(row,col));
                    break;
                case 5:
                    handleEquip("Pendant", ItemType::Pendant, getItemFromBackpack(row,col));
                    break;
                case 6:
                    return;
                default:
                    cout << "Input must be between 1 - 6" << endl;
            } 
        }catch (const exception& e) {
            cerr << "Error inventory: " << e.what() << endl;
        }
        return;
    }
}

int Inventory::slotFilled() {
    int filledSlots = 0;
    for (const auto& row : backpack) {
        for (const auto& slot : row) {
            if (std::get<0>(slot)) {
                ++filledSlots;
            }
        }
    }
    return filledSlots;
}

shared_ptr<Item> Inventory::getItemFromBackpack(int row, int col) {
    for (int i = 0; i < 8; ++i) {
        for (int j = 0; j < 4; ++j) {
            if (i == row && j == col) {
                auto& slot = backpack[i][j];
                if (get<0>(slot)) {
                    cout << "get item from backpack: " << get<0>(slot)->getName() << endl;
                    return get<0>(slot);
                }
            }
        }
    }
    return nullptr;
}

void Inventory::handleEquip(string type, ItemType typeChosen, shared_ptr<Item> item) {
    if (typeChosen != item->getType()) {
        cout << "The item chosen cannot be equipped to the dedicated part." << endl;
        return;
    }
    cout << "Item info: " << item->getName() << endl;

    bool partEquipped = false;
    shared_ptr<Item> wornItem;
    if (type == "Armor Head" && equippedArmorHead) { partEquipped = true; wornItem = equippedArmorHead;}
    else if (type == "Armor Body" && equippedArmorBody) { partEquipped = true; wornItem = equippedArmorBody;}
    else if (type == "Armor Foot" && equippedArmorLegs) { partEquipped = true; wornItem = equippedArmorLegs;}
    else if (type == "Weapon" && equippedWeapon) { partEquipped = true; wornItem = equippedWeapon;}
    else if (type == "Pendant" && equippedPendant) { partEquipped = true; wornItem = equippedPendant;}

    if (partEquipped) {
        while (true) {
            cout << "You have already equipped " << type << "Want to switch (y/n)?";
            char input;
            cin >> input;
            if (input == 'y') {
                break;
            } else if (input == 'n') {
                return;
            } else {
                cout << "Input must be y/n.";
            }
        }
    }

    if (partEquipped) {
        if (addItem(wornItem, 1)) {
            cout << item->getName() << " has been unequipped as " << type << endl;   
        }
    } 

    if (type == "Armor Head" || type == "Armor Body" || type == "Armor Foot") {
        shared_ptr<Armor> armor = dynamic_pointer_cast<Armor>(item);
        if (type == "Armor Head") {
            equipArmor(armor, "Head");
        } else if (type == "Armor Body") {
            equipArmor(armor, "Body");
        } else {
            equipArmor(armor, "Foot");
        }
    } else if (type == "Weapon") {
        shared_ptr<Weapon> weapon = dynamic_pointer_cast<Weapon>(item);
        equipWeapon(weapon);
    } else if (type == "Pendant") {
        shared_ptr<Pendant> pendant = dynamic_pointer_cast<Pendant>(item);
        equipPendant(pendant);
    }
    
    Game::getPlayer()->addEquipment(item);
    cout << item->getName() << " has been equipped!" << endl;

}

void Inventory::printEquipped() const {
    cout << endl;
    cout << "===================[ Equipped Item ]====================" << endl;
    cout << "Weapon        : " << (equippedWeapon ? equippedWeapon->getName() : "-") << endl;
    cout << "Armor (Head)  : " << (equippedArmorHead ? equippedArmorHead->getName() : "-") << endl;
    cout << "Armor (Body)  : " << (equippedArmorBody ? equippedArmorBody->getName() : "-") << endl;
    cout << "Armor (Leg)   : " << (equippedArmorLegs ? equippedArmorLegs->getName() : "-") << endl;
    cout << "Pendant       : " << (equippedPendant ? equippedPendant->getName() : "-") << endl;
}

void Inventory::equipWeapon(shared_ptr<Weapon> weapon) {
    equippedWeapon = weapon;
    removeItem(weapon->getId(), 1);
}

void Inventory::equipArmor(shared_ptr<Armor> armor, string type) {
    if (type == "Head"){
        armor->setArmorType("Head");
        equippedArmorHead = armor;
    } else if (type == "Body"){
        armor->setArmorType("Body");
        equippedArmorBody = armor;
    } else if (type == "Foot"){
        armor->setArmorType("Foot");
        equippedArmorLegs = armor;
    }
    removeItem(armor->getId(),1);
}

void Inventory::equipPendant(shared_ptr<Pendant> pendant) {
    equippedPendant = pendant;
    removeItem(pendant->getId(),1);
}

// Operator Overloading: tambah item ke Inventory
Inventory& Inventory::operator+=(std::shared_ptr<Item> item) {
    int count = 1;
    bool spaceAvailable = false;

    // Try to stack first
    for (int i = 0; i < 8; ++i) {
        for (int j = 0; j < 4; ++j) {
            auto& slot = backpack[i][j];
            if (get<0>(slot) && get<0>(slot)->getId() == item->getId() && get<1>(slot) < 64) {
                int space = 64 - get<1>(slot);
                int add = std::min(space, count);
                get<1>(slot) += add;
                count -= add;
                if (count == 0) return *this;
            }
        }
    }

    // Add to empty slot
    for (int i = 0; i < 8 && count > 0; ++i) {
        for (int j = 0; j < 4 && count > 0; ++j) {
            auto& slot = backpack[i][j];
            if (!get<0>(slot)) {
                get<0>(slot) = item;
                int add = std::min(64, count);
                get<1>(slot) = add;
                count -= add;
                spaceAvailable = true;
            }
        }
    }

    if (!spaceAvailable) throw InventoryFullException();
    return *this;
}

// Inventory Inventory::operator+(std::shared_ptr<Item> item) const {
//     Inventory result = *this;  
//     result += item;          
//     return result;
// }

// Operator Overloading: membandingkan 2 Inventory
bool Inventory::operator==(const Inventory& other) const {
    for (int i = 0; i < 8; ++i) {
        for (int j = 0; j < 4; ++j) {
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

vector<tuple<bool, string, string>> Inventory::getInfoEquipped() const {
    vector<tuple<bool, string, string>> info;
    info.push_back({equippedWeapon != nullptr, equippedWeapon == nullptr ? "" : equippedWeapon->getId(), equippedWeapon == nullptr ? "" : convertRaritytoString(equippedWeapon->getRarity())});
    info.push_back({equippedArmorHead != nullptr, equippedArmorHead == nullptr ? "" : equippedArmorHead->getId(), equippedArmorHead == nullptr ? "" : convertRaritytoString(equippedArmorHead->getRarity())});
    info.push_back({equippedArmorBody != nullptr, equippedArmorBody == nullptr ? "" : equippedArmorBody->getId(), equippedArmorBody == nullptr ? "" : convertRaritytoString(equippedArmorBody->getRarity())});
    info.push_back({equippedArmorLegs != nullptr, equippedArmorLegs == nullptr ? "" : equippedArmorLegs->getId(), equippedArmorLegs == nullptr ? "" : convertRaritytoString(equippedArmorLegs->getRarity())});
    info.push_back({equippedPendant != nullptr, equippedPendant == nullptr ? "" : equippedPendant->getId(), equippedPendant == nullptr ? "" : convertRaritytoString(equippedPendant->getRarity())});
    return info;
}

void Inventory::insertItemAt(std::shared_ptr<Item> item, int amount, int row, int col) {
    if (!isValidSlot(row, col)) {
        throw InvalidInventorySlot();
    }

    backpack[row][col] = {item, amount, row, col};
}

bool Inventory::isValidSlot(int row, int col) const {
    return (row >= 0 && row < 8 && col >= 0 && col < 4);
}

void Inventory::showItems() const {
    cout << endl;
    cout << "===================[   Your Item   ]====================" << endl;
    cout << left << setw(5) << "No."
         << setw(10) << "ID"
         << setw(25) << "Item Name"
         << setw(10) << "Quantity" << endl;

    int count = 1;
    for (int i = 0; i < 8; ++i) {
        for (int j = 0; j < 4; ++j) {
            const auto& slot = backpack[i][j];
            if (get<0>(slot)) {
                cout << left << setw(5) << count++
                     << setw(10) << get<0>(slot)->getId()
                     << setw(25) << get<0>(slot)->getName()
                     << setw(10) << get<1>(slot) << endl;
            }
        }
    }
}

void Inventory::removeItem(string itemId, int quantity) {
    for (int i = 0; i < 8; ++i) {
        for (int j = 0; j < 4; ++j) {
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
    for (int i = 0; i < 8; ++i) {
        for (int j = 0; j < 4; ++j) {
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
    for (int i = 0; i < 8; ++i) {
        for (int j = 0; j < 4; ++j) {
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

void Inventory::setArmorHead(std::shared_ptr<Armor> item) {
    equippedArmorHead = item;
}
void Inventory::setArmorBody(std::shared_ptr<Armor> item) {
    equippedArmorBody = item;
}
void Inventory::setArmorFoot(std::shared_ptr<Armor> item) {
    equippedArmorLegs = item;
}
void Inventory::setPendant(std::shared_ptr<Pendant> item) {
    equippedPendant = item;
}
void Inventory::setWeapon(std::shared_ptr<Weapon> item) {
    equippedWeapon= item;
}