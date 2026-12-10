
#include "OutsideRoom.h"

OutsideRoom::OutsideRoom(GameState& s, const sf::Font& f)
    : Room(s, f, "Outside the House", sf::Color(135, 180, 225),
        sf::Color(70, 140, 60))
{
    setBackground("assets/backgrounds-scenes/OUTDOOR-BACKGROUND.png");

    addDoor(
        1090.f,
        430.f,
        110.f,
        170.f,
        SceneId::LivingRoom,
        "Living Room",
        true
    );
}
