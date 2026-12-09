#include "SuccessScene.h"

SuccessScene::SuccessScene(GameState& s, const sf::Font& f)
    : state(s), text(f, "You are a child again!", 56), next(f, "Next", { 540.f, 400.f }, { 200.f, 55.f })
{
    text.setPosition({ 100.f, 150.f });
}

void SuccessScene::handleEvent(const sf::Event& e, sf::RenderWindow& w) {
    if (next.isClicked(e, w)) state.goTo(SceneId::Final);
}

void SuccessScene::update(float) {}

void SuccessScene::draw(sf::RenderWindow& w) {
    w.clear(sf::Color(30, 100, 100));
    w.draw(text);
    next.draw(w);
}