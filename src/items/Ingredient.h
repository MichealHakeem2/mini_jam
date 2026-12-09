#pragma once

#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <string>

class Ingredient {
public:
    Ingredient(int index,
               std::string displayName,
               sf::Vector2f position = {0.0f, 0.0f},
               sf::Vector2f size = {36.0f, 36.0f},
               sf::Color color = sf::Color(110, 190, 120));

    int getIndex() const;
    const std::string& getDisplayName() const;

    void setTexture(const sf::Texture* texture);
    void collect();
    bool isCollected() const;

    bool isNear(sf::Vector2f playerCenter, float maxDistance = 85.0f) const;
    bool contains(sf::Vector2f point) const;
    void draw(sf::RenderTarget& target) const;

private:
    int index_;
    std::string displayName_;
    sf::RectangleShape shape_;
    const sf::Texture* texture_ = nullptr;
    bool collected_ = false;
};
