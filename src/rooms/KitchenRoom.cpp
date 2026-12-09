#include "KitchenRoom.h"

KitchenRoom::KitchenRoom(GameState& s, const sf::Font& f)
    : Room(s, f, "Kitchen", sf::Color(195, 185, 175))
{
    setBackground("assets/backgrounds-scenes/kitchen.png");
    addDoor(18.f, 465.f, 75.f, 185.f, SceneId::LivingRoom, "Living Room");
    addDoor(1187.f, 465.f, 75.f, 185.f, SceneId::PotionRoom, "Potion Room");

    addSpot(205.f, 455.f, 110.f, 75.f, 2, 3);
    addSpot(205.f, 590.f, 110.f, 75.f, 3, 4);
}
