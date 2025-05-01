#ifndef DUNGEON_EXCEPTION_HPP
#define DUNGEON_EXCEPTION_HPP

#include "Exception.hpp"
using namespace std;

class InvalidRank : public Exception {
    public:
        const char* what() const noexcept override {
            return "Rank is invalid!";
        }
};
#endif