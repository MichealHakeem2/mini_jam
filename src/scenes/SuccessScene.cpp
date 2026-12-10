#include "SuccessScene.h"
#include <algorithm>
#include "../core/AssetManager.h"

SuccessScene::SuccessScene(GameState& s, const sf::Font& f)
    : state(s), text(f, "You are a child again!", 56), next(f, "Next", { 540.f, 400.f }, { 200.f, 55.f })
{
    text.setPosition({ 100.f, 150.f });

    const sf::Texture* bgTex = AssetManager::get("assets/backgrounds-scenes/CURSE-BROKEN-OUTRO-IMAGE.png");
    if (bgTex != nullptr) {
        sf::Vector2u size = bgTex->getSize();
        float scale = std::max(1280.f / (float)size.x, 720.f / (float)size.y);
        bg.emplace(*bgTex);
        bg->setScale({ scale, scale });
        bg->setPosition({
            (1280.f - size.x * scale) * 0.5f,
            (720.f - size.y * scale) * 0.5f
        });
    }
}

void SuccessScene::handleEvent(const sf::Event& e, sf::RenderWindow& w) {
    if (next.isClicked(e, w)) state.goTo(SceneId::Final);
}

void SuccessScene::update(float) {}

void SuccessScene::draw(sf::RenderWindow& w) {
    if (bg)
        w.draw(*bg);
    else
        w.clear(sf::Color(30, 100, 100));

    w.draw(text);
    next.draw(w);
}