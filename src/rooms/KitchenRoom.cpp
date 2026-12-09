#include "KitchenRoom.h"

KitchenRoom::KitchenRoom(GameState& s, const sf::Font& f)
    : Room(s, f, "Kitchen", sf::Color(195, 185, 175)),
    bat({ 680.f, 380.f }, 80.f)
{
    setBackground("assets/backgrounds-scenes/kitchen.png");
    addDoor(18.f, 415.f, 75.f, 185.f, SceneId::LivingRoom, "Living Room");
    addDoor(1187.f, 415.f, 75.f, 185.f, SceneId::PotionRoom, "Potion Room");

    // High counter + ladder for high drawer, plus hiding crates
    addPlatform(175.f, 390.f, 225.f);
    addLadder(390.f, 390.f, 50.f, 210.f);
    addBox(540.f, 525.f, 75.f, 75.f);
    addBox(860.f, 525.f, 75.f, 75.f);

    // High drawer & low drawer
    addSpot(205.f, 315.f, 110.f, 75.f, 2, 3);
    addSpot(205.f, 525.f, 110.f, 75.f, 3, 4);
}

void KitchenRoom::updateWorld(float dt) {
    bat.update(dt, player.getBounds(), player.isStealth(), solids);
    if (bat.caughtPlayer()) {
        state.goTo(SceneId::GameOver);
    }
}

void KitchenRoom::drawWorld(sf::RenderWindow& w) {
    bat.draw(w, solids);
}
