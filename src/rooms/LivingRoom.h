
#pragma once

#include <optional>
#include <SFML/Graphics.hpp>

#include "../scenes/Room.h"
#include "../../Parrot.h"
#include "../../Spider.h"

class LivingRoom : public Room {
public:
    LivingRoom(GameState& s, const sf::Font& f);

    void handleEvent(const sf::Event& e, sf::RenderWindow& w) override;
    void draw(sf::RenderWindow& w) override;
    bool wantsMouse() const override;

protected:
    bool onInteract() override;
    std::string prompt() const override;
    void updateWorld(float dt) override;
    void drawWorld(sf::RenderWindow& w) override;

private:
    sf::RectangleShape book;
    std::optional<sf::Sprite> bookSprite;
    bool bookOpen = false;

    sf::Texture bookUITexture;
    bool bookUIImageLoaded = false;

    sf::Texture scribbleTexture;
    bool scribbleLoaded = false;

    Parrot parrot;
    Spider spider;

    float damageCooldown = 0.f;
};
