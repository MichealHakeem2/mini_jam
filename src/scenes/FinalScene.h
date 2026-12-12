#pragma once
#include <optional>
#include "Scene.h"
#include "../core/GameState.h"
#include "../ui/Button.h"

class FinalScene : public Scene {
public:
    FinalScene(GameState& s, const sf::Font& f);
    void handleEvent(const sf::Event& e, sf::RenderWindow& w) override;
    void update(float dt) override;
    void draw(sf::RenderWindow& w) override;

private:
    GameState& state;
    sf::Text text;
    Button skip;
    std::optional<sf::Sprite> bg;
    float elapsed = 0.f;
    bool done = false;

    void goToMenu();
};
