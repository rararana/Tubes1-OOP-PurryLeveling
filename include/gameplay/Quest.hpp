// 001 "Clear 1 Rank E Dungeon" D E:3 100 100 0
// 002 "Kill 1 Goblin" M Goblin:1 100 100 0

#include <string>
#include <utility>

class Quest
{
private:
    bool isCompleted;
    std::string type;
    std::string target;
    std::string desc;
    int counter;
    int goldReward;
    int expReward;
public:
    Quest();
    void setCompleted();
    std::pair<int,int> getReward();
    
};

Quest::Quest(/* args */)
{
}

Quest::~Quest()
{
}
