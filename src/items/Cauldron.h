#pragma once

#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/Graphics/Texture.hpp>

class Cauldron {
public:
    Cauldron(sf::Vector2f position = {340.0f, 360.0f}, sf::Vector2f size = {120.0f, 110.0f});

    void setTexture(const sf::Texture* texture);
    void brew();
    bool isBrewed() const;

    bool isNear(sf::Vector2f playerCenter, float maxDistance = 110.0f) const;
    bool contains(sf::Vector2f point) const;
    void draw(sf::RenderTarget& target) const;

private:
    sf::RectangleShape shape_;
    const sf::Texture* texture_ = nullptr;
    bool brewed_ = false;
};
