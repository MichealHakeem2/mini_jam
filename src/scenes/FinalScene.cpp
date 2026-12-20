#include "FinalScene.h"
#include <algorithm>
#include "../core/AssetManager.h"

FinalScene::FinalScene(GameState& s, const sf::Font& f)
    : state(s), text(f, "The End", 56), skip(f, "Skip", { 540.f, 640.f }, { 200.f, 55.f })
{
    text.setPosition({ 100.f, 40.f });

    const sf::Texture* tex = AssetManager::get("assets/start menu/CREDIT SCENE.png");
    if (tex != nullptr) {
        sf::Vector2u size = tex->getSize();
        float scale = std::max(1280.f / (float)size.x, 720.f / (float)size.y);
        bg.emplace(*tex);
        bg->setScale({ scale, scale });
        bg->setPosition({
            (1280.f - size.x * scale) * 0.5f,
            (720.f - size.y * scale) * 0.5f
        });
    }
}

void FinalScene::goToMenu() {
    if (done)
        return;
    done = true;
    state = GameState();
    state.goTo(SceneId::Start);
}

void FinalScene::handleEvent(const sf::Event& e, sf::RenderWindow& w) {
    if (skip.isClicked(e, w))
        goToMenu();
}

void FinalScene::update(float dt) {
    elapsed += dt;
    if (elapsed >= 5.f)
        goToMenu();
}

void FinalScene::draw(sf::RenderWindow& w) {
    if (bg)
        w.draw(*bg);
    else
        w.clear(sf::Color(20, 20, 20));

    w.draw(text);
    skip.draw(w);
}
