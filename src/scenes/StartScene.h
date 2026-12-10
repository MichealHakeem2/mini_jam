#pragma once
#include <optional>
#include "Scene.h"
#include "../core/GameState.h"

class StartScene : public Scene {
public:
    StartScene(GameState& s, const Font& f);
    void handleEvent(const Event& e, RenderWindow& w) override;
    void update(float dt) override;
    void draw(RenderWindow& w) override;

private:
    GameState& state;

    std::optional<sf::Sprite> bg;
    std::optional<sf::Sprite> startBtn;
    std::optional<sf::Sprite> creditsBtn;
    std::optional<sf::Sprite> exitBtn;
    std::optional<sf::Sprite> creditsBg;

    sf::FloatRect startBounds;
    sf::FloatRect creditsBounds;
    sf::FloatRect exitBounds;

    bool showCredits = false;
    sf::Vector2f mousePos{ 0.f, 0.f };
};
