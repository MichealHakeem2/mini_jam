#pragma once

#include <SFML/Graphics.hpp>

class Puzzle {
public:
    virtual ~Puzzle() = default;

    virtual void handleEvent(const sf::Event& e, const sf::RenderWindow& w) = 0;
    virtual void update(float dt) {}
    virtual void draw(sf::RenderWindow& w) = 0;

    virtual bool isSolved() const = 0;
    virtual bool isClosed() const = 0;
};
