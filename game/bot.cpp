#include "bot.h"
#include "faction.h"
#include "heal.h"
#include "teleport.h"
#include <cstdlib>

Bot::Bot(Position position, Faction faction_value, bool give_ability)
    : Robot(100, 25, 50, 100, faction_value, 8, position) {

    if (give_ability) {
        if (std::rand() % 2 == 0) {
            add_ability(new Heal(20, 10));
        }
        else {
            add_ability(new Teleport(10));
        }
    }
}
