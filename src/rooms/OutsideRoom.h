dddd
#pragma once

#include "../scenes/Room.h"

class OutsideRoom : public Room {
public:
    OutsideRoom(GameState& s, const sf::Font& f);
};
