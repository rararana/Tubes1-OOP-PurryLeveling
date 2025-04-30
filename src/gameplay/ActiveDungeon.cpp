

// #include <iostream>
// #include <vector>
// #include <string>
// #include "ActiveDungeon.hpp"
// #include "Dungeon.hpp"
// #include "Chamber.hpp"

// using namespace std;
//     // private:
//     //     vector<Chamber> chambers;
//     //     int totalReward;
// ActiveDungeon::ActiveDungeon(string rank) : Dungeon(rank) {
//     totalReward = 0;
//     for (int i = 0; i < chamberNum-1; i++){
//         Chamber c(false, scalingFactor, mobMinLevel, mobMaxLevel);
//         chambers[i] = c;
//     }
//     Chamber c(true, scalingFactor, mobMinLevel, mobMaxLevel);
//     chambers[chamberNum-1] = c;
// }

// void ActiveDungeon::start(){
//     cout << "--- Starting Dungeon  " << rank << " ---" << endl;
//     for (int i = 0; i < chambers.size(); i++){
//         int result = chambers[i].startBattle();
//         if (result == 0){
//             totalReward += chambers[i].getReward().gold;
//             cout << "Cleared! Total Reward so far: " << totalReward << endl;
//         } else if (result == 1){
//             cout << "You Lost!" << endl;
//             int penalty = chambers[i].getPenalty();
//             totalReward = -penalty;
//         } else {
//             cout << "You fled from the dungeon! Cowaaaarddd" << endl;
//             int penalty = chambers[i].getPenalty();
//             totalReward = -penalty;
//         }
//     }
//     result();
// }
// void ActiveDungeon::result(){
//     cout << "===  You Got Out of Dungeon " << rank << " ===" << endl;
//     cout << "Total Reward Earned: " << totalReward << endl;
// }


// // Kode buat pilih aksi
// // while (true) {
// //     try {
// //         cout << "Action List:\n 1. Attack\n 2. Use Skill\n 3. Use Item\n 4.Flee" << endl;
// //         cout << "Choose Action (number): ";
// //         int action;
// //         cin >> action;
// //         switch (action) {
// //             case 1 :
// //                 target.takeDamage(attackDamage);
// //                 return;
// //             case 2 :
// //                 while (true) {
// //                     try {
// //                         cout << "=== YOUR SKILLS ===" << endl;
// //                         int i = 1;
// //                         for (Skill& skill : skills) {
// //                             cout << "[" << i << "] " << skill.getSkillName() << endl;
// //                             i++;
// //                         }
// //                         cout << "[" << i << "] Back" << endl;
// //                         cout << "Choose Option (number): ";
// //                         cin >> action;
// //                         if (action > i || action < 1) throw AttackInvalidInput();
// //                         if (action == i) break;
// //                         useSkill(skills[action-1], target);
// //                         return;
// //                     } catch (exception& e) {
// //                         cout << e.what() << endl;
// //                     }
// //                 }
// //             case 3 :
// //                 cout << "=== YOUR INVENTORY ===" << endl;
// //                 // TO DO! Print Inventory
// //                 // will check wether exist or not in inventory
// //                 // useItem(item);
// //                 return;
// //             case 4 :
// //                 cout << "You flee from the battle." << endl;
// //                 return;
// //             default :
// //                 throw AttackInvalidInput();
// //         }
// //     } catch (exception& e) {
// //         cout << e.what() << endl;
// //     }
// // }