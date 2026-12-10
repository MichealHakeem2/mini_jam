#include "GameOverScene.h"
#include <algorithm>
#include "../core/AssetManager.h"

GameOverScene::GameOverScene(GameState& s, const Font& f)
    : state(s), text(f, "The witch caught you!", 56)
{
    text.setPosition({ 100.f, 80.f });
    text.setFillColor(sf::Color(255, 220, 200));

    const sf::Texture* bgTex = AssetManager::get("assets/ui/game over/game over.png");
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

    continueNormal = makeButton("assets/ui/game over/continue.png", { 640.f, 460.f }, 64.f);
    continueHover = makeButton("assets/ui/game over/continue shiny.png", { 640.f, 460.f }, 64.f);

    menuNormal = makeButton("assets/ui/game over/return to main menu.png", { 640.f, 580.f }, 64.f);
    menuHover = makeButton("assets/ui/game over/return to main menu shiny.png", { 640.f, 580.f }, 64.f);

    if (continueNormal) {
        sf::Vector2u size = continueNormal->getTexture().getSize();
        sf::Vector2f scale = continueNormal->getScale();
        continueBounds = FloatRect(continueNormal->getPosition(),
            { size.x * scale.x, size.y * scale.y });
    }

    if (menuNormal) {
        sf::Vector2u size = menuNormal->getTexture().getSize();
        sf::Vector2f scale = menuNormal->getScale();
        menuBounds = FloatRect(menuNormal->getPosition(),
            { size.x * scale.x, size.y * scale.y });
    }
}

std::optional<Sprite> GameOverScene::makeButton(const std::string& path,
    sf::Vector2f center, float targetHeight)
{
    const sf::Texture* t = AssetManager::get(path);
    if (t == nullptr)
        return std::nullopt;

    sf::Vector2u size = t->getSize();
    float scale = targetHeight / (float)size.y;

    std::optional<Sprite> sprite;
    sprite.emplace(*t);
    sprite->setScale({ scale, scale });
    sprite->setPosition({
        center.x - size.x * scale * 0.5f,
        center.y - size.y * scale * 0.5f
    });
    return sprite;
}

void GameOverScene::handleEvent(const Event& e, RenderWindow& w) {
    if (const auto* m = e.getIf<Event::MouseMoved>())
        mousePos = w.mapPixelToCoords(m->position);

    if (const auto* m = e.getIf<Event::MouseButtonPressed>()) {
        if (m->button == sf::Mouse::Button::Left) {
            Vector2f pos = w.mapPixelToCoords(m->position);

            if (continueNormal && continueBounds.contains(pos)) {
                state.hearts = 3;
                state.goTo(state.lastRoom);
                return;
            }

            if (menuNormal && menuBounds.contains(pos)) {
                state = GameState();
                state.goTo(SceneId::Start);
            }
        }
    }
}

void GameOverScene::update(float) {}

void GameOverScene::draw(RenderWindow& w) {
    if (bg)
        w.draw(*bg);
    else
        w.clear(sf::Color(90, 20, 20));

    w.draw(text);

    bool contHovering = continueNormal && continueBounds.contains(mousePos);
    bool menuHovering = menuNormal && menuBounds.contains(mousePos);

    if (continueNormal)
        w.draw((contHovering && continueHover) ? *continueHover : *continueNormal);
    if (menuNormal)
        w.draw((menuHovering && menuHover) ? *menuHover : *menuNormal);
}
