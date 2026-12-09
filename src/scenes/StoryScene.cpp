#include "StoryScene.h"

StoryScene::StoryScene(GameState& s, const sf::Font& f)
    : state(s), text(f, "The witch turned you into a cat...\nFind the book and all 4 ingredients!", 36), next(f, "Next", { 540.f, 400.f }, { 200.f, 55.f })
{
    text.setPosition({ 100.f, 150.f });
}

void StoryScene::handleEvent(const sf::Event& e, sf::RenderWindow& w) {
    if (next.isClicked(e, w)) state.goTo(SceneId::Outside);
}

void StoryScene::update(float) {}

void StoryScene::draw(sf::RenderWindow& w) {
    w.clear(sf::Color(50, 30, 60));
    w.draw(text);
    next.draw(w);
}