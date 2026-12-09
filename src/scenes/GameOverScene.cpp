#include "GameOverScene.h"

GameOverScene::GameOverScene(GameState& s, const sf::Font& f)
    : state(s), text(f, "The witch caught you!", 56), retry(f, "Retry", { 540.f, 400.f }, { 200.f, 55.f })
{
    text.setPosition({ 100.f, 150.f });
}

void GameOverScene::handleEvent(const sf::Event& e, sf::RenderWindow& w) {
    if (retry.isClicked(e, w)) {
        state.hearts = 3;
        state.goTo(state.lastRoom);
    }
}

void GameOverScene::update(float) {}

void GameOverScene::draw(sf::RenderWindow& w) {
    w.clear(sf::Color(90, 20, 20));
    w.draw(text);
    retry.draw(w);
}