#pragma once
#include <optional>
#include "Scene.h"
#include "../core/GameState.h"
#include "../ui/Button.h"

class SuccessScene : public Scene {
public:
    SuccessScene(GameState& s, const sf::Font& f);
    void handleEvent(const sf::Event& e, sf::RenderWindow& w) override;
    void update(float dt) override;
    void draw(sf::RenderWindow& w) override;

private:
    GameState& state;
    sf::Text text;
    Button next;
    std::optional<sf::Sprite> bg;
};