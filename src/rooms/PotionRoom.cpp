#include "PotionRoom.h"

PotionRoom::PotionRoom(GameState& s, const sf::Font& f)
    : Room(s, f, "Potion room", sf::Color(65, 35, 90))
{
    addDoor(18.f, 465.f, 75.f, 185.f, SceneId::Kitchen, "Kitchen");

    cauldron.setSize({ 120.f, 100.f });
    cauldron.setPosition({ 580.f, 500.f });
    cauldron.setFillColor(sf::Color(50, 130, 90));
    cauldron.setOutlineThickness(2.f);
    cauldron.setOutlineColor(sf::Color(170, 235, 195));
}

bool PotionRoom::onInteract() {
    if (!near(cauldron)) return false;
    if (state.hasAll()) state.goTo(SceneId::Success);
    return true;
}

std::string PotionRoom::prompt() const {
    if (near(cauldron)) {
        if (state.hasAll()) return "Click or Press E to brew the potion";
        int count = 0;
        for (bool b : state.ingredients) {
            if (b) count++;
        }
        return "Need all 4 ingredients (" + std::to_string(count) + "/4)";
    }
    return Room::prompt();
}

void PotionRoom::drawWorld(sf::RenderWindow& w) {
    w.draw(cauldron);
}
