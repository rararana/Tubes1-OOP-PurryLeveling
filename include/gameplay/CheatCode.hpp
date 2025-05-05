#ifndef CHEAT_CODE_HPP
#define CHEAT_CODE_HPP

#include <string>

enum class CheatCode {
    FINISHDUNGEON,
    FINISHQUEST,
    HESOYAM,
    ADDHP,
    ADDGOLD,
    RESETEFFECTS,
    GODMODE,
    LEVELUP,
    UNLOCKSKILLPATH,
    CLEARCHAMBER
};

CheatCode stringToCheatCode(const std::string& code);

#endif 
