
#include "OutsideRoom.h"

OutsideRoom::OutsideRoom(GameState& s, const sf::Font& f)
    : Room(s, f, "Outside the House", sf::Color(135, 180, 225),
        sf::Color(70, 140, 60))
{
    setBackground("assets/backgrounds-scenes/OUTDOOR-BACKGROUND.png");

    setAnimatedBackground({
        "assets/backgrounds-scenes/outdoor animation/01-outdoor-scene-frame1.png",
        "assets/backgrounds-scenes/outdoor animation/01-outdoor-scene-frame2.png",
        "assets/backgrounds-scenes/outdoor animation/01-outdoor-scene-frame3.png",
        "assets/backgrounds-scenes/outdoor animation/01-outdoor-scene-frame4.png",
        "assets/backgrounds-scenes/outdoor animation/01-outdoor-scene-frame5.png",
        "assets/backgrounds-scenes/outdoor animation/01-outdoor-scene-frame6.png"
    });

    addDoor(
        1090.f,
        430.f,
        110.f,
        170.f,
        SceneId::LivingRoom,
        "Living Room",
        true
    );
    addWall(1140.f, 150.f, 80.f, 570.f);
}
