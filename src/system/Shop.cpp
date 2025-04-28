#include "Shop.hpp"
#include "Game.hpp"
#include <random>
#include "Item.cpp"  // untuk rarityToChar dan akses Rarity
#include "ShopException.hpp"
#include <iostream>
#include <iomanip>

using namespace std;

void Shop::openShopMenu() {
    while (true) {
        try {
            cout << "Pilih aksi:\n";
            cout << "1. Beli Item\n2. Jual Item\n3. Keluar Shop\n";
            cout << "Pilihan: ";
            int mainChoice;
            cin >> mainChoice;

            if (mainChoice == 3) break;

            if (mainChoice == 1) {
                // Menu beli
                cout << "Pilih kategori item yang ingin kamu beli:" << endl;
                cout << " 1. Armor\n 2. Weapon\n 3. Potion\n 4. Pendant\n 5. Kembali\n";
                cout << "Pilihan: ";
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
                const auto& shopMap = Game::getShopConfig();
                const auto& itemMap = Game::getItemsConfig();

                vector<string> itemNamesOfType;
                for (const auto& [itemName, shopItem] : shopMap) {
                    auto it = itemMap.find(itemName);
                    if (it != itemMap.end() && it->second.getType() == selectedType) {
                        itemNamesOfType.push_back(itemName);
                    }
                }

                if (itemNamesOfType.empty()) {
                    throw ItemNotFound();
                    continue;
                }

                cout << "\nDaftar item pada kategori:\n";
                cout << left;
                cout << setw(4) << "No"
                    << "| " << setw(18) << "Item Name"
                    << "| " << setw(6) << "Price"
                    << "| " << setw(5) << "Stock" << endl;
                cout << string(40, '-') << endl;

                for (int i = 0; i < itemNamesOfType.size(); ++i) {
                    const string& itemName = itemNamesOfType[i];
                    const auto& shopItem = shopMap.at(itemName);
                    cout << setw(4) << (i + 1)
                        << "| " << setw(18) << itemName
                        << "| " << setw(6) << shopItem.getBasePrice()
                        << "| " << setw(5) << shopItem.getStock() 
                        << endl;
                }

                // Tampilkan gold
                cout << "\nGold kamu: " << Game::getPlayer()->getGold() << "\n";

                cout << "Masukkan nomor item yang mau dibeli (0 untuk kembali): ";
                int itemNum;
                cin >> itemNum;
                if (itemNum == 0) continue;

                if (itemNum < 1 || itemNum > itemNamesOfType.size()) {
                    throw ChoiceInvalid();
                    continue;
                }

                string selectedItem = itemNamesOfType[itemNum - 1];
                cout << "Masukkan jumlah item: ";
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
                    cout << "Stok tidak cukup! Sisa stok: " << itemStock << "\n\n";
                    continue;
                }

                // Berhasil membeli
                cout << "Kamu membeli " << qty << "x " << selectedItem << " seharga " << totalPrice << " gold.\n";
                string itemID = Item::getId(selectedItem);
                if (itemID.empty()) {
                    throw ItemNotFound();
                    continue;
                }
                shared_ptr<Item> item = Item::createItem(itemID);
                Game::getPlayer()->getInventory().addItem(item, qty); // ini
                Game::getPlayer()->setGold(playerGold - totalPrice);
                Game::getShopConfig().at(selectedItem).setStock(shopItem.getStock() - qty);

                cout << "Sisa gold: " << Game::getPlayer()->getGold() << "\n\n";

            } else if (mainChoice == 2) {
                // Menu jual
                sellItemMenu();
            } else {
                cout << "Pilihan tidak valid.\n\n";
            }
        } catch (exception& e) {
            cout << e.what() << endl; 
        }
    }
}

void Shop::restockShop() {
    auto& shopMap = Game::getShopConfig();
    auto& itemMap = Game::getItemsConfig();

    random_device rd;
    mt19937 gen(rd());
    uniform_int_distribution<> rarityChance(1, 100);

    for (auto& [itemName, shopItem] : shopMap) {
        auto it = itemMap.find(itemName);
        if (it != itemMap.end()) {
            Rarity rarity = it->second.getRarity();
            int chance = rarityChance(gen);

            int maxRestock = 0;
            switch (rarity) {
                case Rarity::Common:    maxRestock = 10; break;
                case Rarity::Uncommon:  maxRestock = (chance <= 80) ? 5 : 0; break;
                case Rarity::Rare:      maxRestock = (chance <= 50) ? 3 : 0; break;
                case Rarity::Epic:      maxRestock = (chance <= 25) ? 2 : 0; break;
                case Rarity::Legendary: maxRestock = (chance <= 10) ? 1 : 0; break;
                case Rarity::Mythic:    maxRestock = (chance <= 5)  ? 1 : 0; break;
                default:                maxRestock = 0;
            }
            shopItem.setStock(maxRestock);        
        }
    }

    cout << ">> Shop berhasil di-restock!\n\n";
}

void Shop::sellItemMenu() {
    auto& inventory = Game::getPlayer()->getInventory();
    if (inventory.isEmpty()) {
        cout << "Inventory kamu kosong.\n\n";
        return;
    }

    inventory.showItems();

    cout << "Apakah ingin menjual item? \n(1 untuk jual, 0 untuk kembali): ";
    string choice;
    cin.ignore();
    getline(cin, choice);

    if (choice == "0") {
        return;
    } else if (choice == "1") {
        cout << "Masukkan ID item yang ingin dijual: ";
        string itemID;
        getline(cin, itemID);

        shared_ptr<Item> item;
        try {
            using ItemPtr = std::shared_ptr<Item>;
            item = inventory.findItem<ItemPtr>(itemID);
            cout << "Item " << itemID << " ditemukan di inventory.\n";

            cout << "Masukkan jumlah item yang ingin dijual: ";
            int qty;
            cin >> qty;

            if (qty <= 0 || qty > inventory.getItemCount(itemID)) {
                cout << "Jumlah tidak valid.\n\n";
                return;
            }

            int sellPrice = (item->getPriceFromItemName(itemID) * 70) / 100 * qty;
            cout << ">> Kamu menjual " << qty << "x " << itemID << " seharga " << sellPrice << " gold.\n";
            inventory.removeItem(itemID, qty);
            Game::getPlayer().addGold(sellPrice);
            cout << "Gold kamu sekarang: " << Game::getPlayer().getGold() << "\n\n";

        } catch (const ItemNotFoundException& e) {
            cout << "Item " << itemID << " tidak ditemukan di inventory.\n";
            return;
        }
    }
}

void Shop::addStock(string itemName, int amount) {
    Game::getShopConfig().at(itemName).addStock(amount);
}
