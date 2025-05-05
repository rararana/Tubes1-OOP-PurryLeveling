#include "CheatCode.hpp"

CheatCode stringToCheatCode(const std::string& code) {
    if (code == "FINISHDUNGEON") return CheatCode::FINISHDUNGEON;
    if (code == "FINISHQUEST") return CheatCode::FINISHQUEST;
    if (code == "HESOYAM") return CheatCode::HESOYAM;
    if (code == "ADDHP") return CheatCode::ADDHP;
    if (code == "ADDGOLD") return CheatCode::ADDGOLD;
    if (code == "RESETEFFECTS") return CheatCode::RESETEFFECTS;
    if (code == "GODMODE") return CheatCode::GODMODE;
    if (code == "LEVELUP") return CheatCode::LEVELUP;
    if (code == "UNLOCKSKILLPATH") return CheatCode::UNLOCKSKILLPATH;
    if (code == "CLEARCHAMBER") return CheatCode::CLEARCHAMBER;
    return static_cast<CheatCode>(-1); // invalid
}