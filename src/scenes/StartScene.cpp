#include "StartScene.h"

StartScene::StartScene(GameState& s, const sf::Font& f)
    : state(s), title(f, "Cat Witch Game", 56), play(f, "Play", { 540.f, 400.f }, { 200.f, 55.f })
{
    title.setPosition({ 100.f, 150.f });
}

void StartScene::handleEvent(const sf::Event& e, sf::RenderWindow& w) {
    if (play.isClicked(e, w)) state.goTo(SceneId::Story);
}

void StartScene::update(float) {}

void StartScene::draw(sf::RenderWindow& w) {
    w.clear(sf::Color(30, 30, 50));
    w.draw(title);
    play.draw(w);
}