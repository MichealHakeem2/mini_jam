#include "FinalScene.h"

FinalScene::FinalScene(GameState& s, const sf::Font& f)
    : state(s), text(f, "The End\nYou brewed the potion!", 44), back(f, "Menu", { 540.f, 420.f }, { 200.f, 55.f })
{
    text.setPosition({ 100.f, 150.f });
}

void FinalScene::handleEvent(const sf::Event& e, sf::RenderWindow& w) {
    if (back.isClicked(e, w)) {
        state = GameState();
        state.goTo(SceneId::Start);
    }
}

void FinalScene::update(float) {}

void FinalScene::draw(sf::RenderWindow& w) {
    w.clear(sf::Color(20, 20, 20));
    w.draw(text);
    back.draw(w);
}