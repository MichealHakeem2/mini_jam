#include "OutsideRoom.h"

OutsideRoom::OutsideRoom(GameState& s, const sf::Font& f)
    : Room(s, f, "Outside the house (Tutorial)", sf::Color(135, 180, 225))
{
    setBackground("assets/backgrounds-scenes/OUTDOOR-BACKGROUND.png");

    // Tutorial boxes & ladder (practice walk, jump, crouch, climb)
    addBox(300.f, 525.f, 75.f, 75.f);
    addBox(470.f, 525.f, 75.f, 75.f);
    addBox(470.f, 450.f, 75.f, 75.f);

    addPlatform(690.f, 430.f, 250.f);
    addLadder(650.f, 430.f, 50.f, 170.f);

    addDoor(1090.f, 430.f, 110.f, 170.f, SceneId::LivingRoom, "Living Room");
}
