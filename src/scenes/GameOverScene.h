#pragma once
#include <optional>
#include "Scene.h"
#include "../core/GameState.h"

class GameOverScene : public Scene {
public:
    GameOverScene(GameState& s, const Font& f);
    void handleEvent(const Event& e, RenderWindow& w) override;
    void update(float dt) override;
    void draw(RenderWindow& w) override;

private:
    std::optional<Sprite> makeButton(const std::string& path,
        sf::Vector2f center, float targetHeight);

    GameState& state;
    Text text;

    std::optional<Sprite> bg;

    std::optional<Sprite> continueNormal, continueHover;
    std::optional<Sprite> menuNormal, menuHover;

    FloatRect continueBounds, menuBounds;
    Vector2f mousePos{ 0.f, 0.f };
};
