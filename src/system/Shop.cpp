#include "Inventory.hpp"
#include "Shop.hpp"
#include "Game.hpp"
#include "Config.hpp"
#include "Item.hpp"
#include "ShopException.hpp"
#include "Factory.hpp"
#include <iostream>
#include <iomanip>

using namespace std;

std::map<std::string, ShopConfig> Shop::shopItems;

void Shop::setupShopItems() {
    shopItems = Game::getShopConfig();
}

int Shop::getShopItemsStock(string name) {
    return shopItems[name].getStock();
}

void Shop::openShopMenu() {
    while (true) {
        try {
            cout << "Choose action:\n";
            cout << " 1. Buy Item\n 2. Sell Item\n 3. Exit Shop\n";
            cout << "Your choice (num): ";
            int mainChoice;
            cin >> mainChoice;

            if (mainChoice == 3) break;

            if (mainChoice == 1) {
                // Menu beli
                cout << "Choose category you want to buy:" << endl;
                cout << " 1. Armor\n 2. Weapon\n 3. Potion\n 4. Pendant\n 5. Back\n";
                cout << "Your choice (num): ";
                int choice;
                cin >> choice;

                if (choice == 5) continue;

                ItemType selectedType;
                switch (choice) {
                    case 1: selectedType = ItemType::Armor; break;
                    case 2: selectedType = ItemType::Weapon; break;
                    case 3: selectedType = ItemType::Potion; break;
                    case 4: selectedType = ItemType::Pendant; break;
                    default:
                        throw ChoiceInvalid();
                        continue;
                }

                // Tampilkan item sesuai tipe
                const auto& shopMap = shopItems;
                const auto& itemMap = Game::getItemsConfig();

                vector<string> itemNamesOfType;
                for (const auto& [itemName, shopItem] : shopMap) {
                    string id = Item::getId(itemName);
                    auto it = itemMap.find(id);
                    if (it != itemMap.end() && it->second.getType() == selectedType) {
                        itemNamesOfType.push_back(itemName);
                    }
                }

                if (itemNamesOfType.empty()) {
                    throw ItemNotFound();
                    continue;
                }

                cout << "\nList of Items in Category:\n";
                cout << left;
                cout << setw(4) << "No"
                    << "| " << setw(18) << "Item Name"
                    << "| " << setw(6) << "Price"
                    << "| " << setw(5) << "Stock" << endl;
                cout << string(40, '-') << endl;

                for (size_t i = 0; i < itemNamesOfType.size(); ++i) {
                    const string& itemName = itemNamesOfType[i];
                    const auto& shopItem = shopMap.at(itemName);
                    cout << setw(4) << (i + 1)
                        << "| " << setw(18) << itemName
                        << "| " << setw(6) << shopItem.getBasePrice()
                        << "| " << setw(5) << shopItem.getStock() 
                        << endl;
                }

                // Tampilkan gold
                cout << "\nYour Gold: " << Game::getPlayer()->getGold() << "\n";

                cout << "Input item number you want to buy (0 for back): ";
                size_t itemNum;
                cin >> itemNum;
                if (itemNum == 0) continue;

                if (itemNum < 1 || itemNum > itemNamesOfType.size()) {
                    throw ChoiceInvalid();
                    continue;
                }

                string selectedItem = itemNamesOfType[itemNum - 1];
                cout << "Input item quantity: ";
                int qty;
                cin >> qty;

                const auto& shopItem = shopMap.at(selectedItem);
                int totalPrice = shopItem.getBasePrice() * qty;
                int playerGold = Game::getPlayer()->getGold();
                int itemStock = shopItem.getStock();

                // TO DOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO
                if (totalPrice > playerGold) {
                    throw GoldNotEnough();
                    continue;
                }
                if (qty > itemStock) {
                    throw NotEnoughStock();
                    continue;
                }

                // Berhasil membeli
                cout << "You buy " << qty << "x " << selectedItem << " with price " << totalPrice << " gold.\n";
                string itemID = Item::getId(selectedItem);
                if (itemID.empty()) {
                    throw ItemNotFound();
                    continue;
                }
                shared_ptr<Item> item = Factory::createItem(itemID);
                QuestManager& qm = Game::getQuestManager();
                for (int i = 0; i < qty; i++) {
                    qm.notifyEvent('I', item->getName());   
                }
                qm.checkComplete();
                Game::getPlayer()->getInventory().addItem(item, qty);
                Game::getPlayer()->setGold(playerGold - totalPrice);
                shopItems.at(selectedItem).minusStock(qty);

                cout << "Your remaining gold: " << Game::getPlayer()->getGold() << "\n\n";
            } else if (mainChoice == 2) {
                // Menu jual
                sellItemMenu();
            } else {
                cout << "Input is not valid.\n\n";
            }
        } catch (exception& e) {
            cout << e.what() << endl; 
        }
    }
}

void Shop::restockShop() {
    for (auto& item : shopItems) {
        item.second.setStock(Game::getShopConfig()[item.first].getStock()); // restock back to config
    }
    cout << ">> Shop successfully restocked!\n\n";
}

void Shop::sellItemMenu() {
    auto& inventory = Game::getPlayer()->getInventory();
    if (inventory.getBackpack().empty()) {
        cout << "Your inventory is empty.\n\n";
        return;
    }

    inventory.showItems();

    cout << "Input Item ID you want to sell (0 for back):  ";
    string itemId;
    cin.ignore();
    getline(cin, itemId);

    if (itemId == "0") return;

    auto item = inventory.findItem<std::shared_ptr<Item>>(itemId);
    if (!item) {
        throw ItemNotFound();
        return;
    }

    cout << "Input quantity you want to sell: ";
    int qty;
    cin >> qty;

    if (qty <= 0 || qty > inventory.getItemCount(itemId)) {
        cout << "Quantity is not valid.\n\n";
        return;
    }

    int sellPrice = (item->getPrice() * 70) / 100 * qty;

    cout << ">> You sold " << qty << "x " << itemId << " with price " << sellPrice << " gold.\n";

    inventory.removeItem(itemId, qty);
    Game::getPlayer()->addGold(sellPrice);
    addStock(item, qty);

    cout << "Your remaining gold.: " << Game::getPlayer()->getGold() << "\n\n";
}

void Shop::addStock(shared_ptr<Item> item, int amount) {
    bool found = false;
    for (auto& items : shopItems) {
        if (items.first == item->getName() && items.second.getRarity() == item->getRarity()) {
            cout << "added1 " << amount << endl;
            found = true;
            items.second.addStock(amount);
            cout << "stock cur: " << items.second.getStock() << endl;
        }
    }
    if (!found) {
        cout << "added2 " << amount << endl;
        shopItems.insert({item->getName(), ShopConfig(item->getName(), item->getRarity(), item->getPrice(), amount)});
    }
    cout << "only this" << endl;
}