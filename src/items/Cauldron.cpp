#include "items/Cauldron.h"

#include <SFML/Graphics/Sprite.hpp>
#include <cmath>

Cauldron::Cauldron(sf::Vector2f position, sf::Vector2f size) {
    shape_.setPosition(position);
    shape_.setSize(size);
    shape_.setFillColor(sf::Color(55, 55, 70));
    shape_.setOutlineThickness(2.0f);
    shape_.setOutlineColor(sf::Color(150, 220, 180));
}

void Cauldron::setTexture(const sf::Texture* texture) {
    texture_ = texture;
}

void Cauldron::brew() {
    brewed_ = true;
    shape_.setFillColor(sf::Color(90, 185, 145));
}

bool Cauldron::isBrewed() const {
    return brewed_;
}

bool Cauldron::isNear(sf::Vector2f playerCenter, float maxDistance) const {
    const sf::Vector2f pos = shape_.getPosition();
    const sf::Vector2f size = shape_.getSize();
    const sf::Vector2f center{pos.x + size.x * 0.5f, pos.y + size.y * 0.5f};
    return std::hypot(playerCenter.x - center.x, playerCenter.y - center.y) <= maxDistance;
}

bool Cauldron::contains(sf::Vector2f point) const {
    return shape_.getGlobalBounds().contains(point);
}

void Cauldron::draw(sf::RenderTarget& target) const {
    if (texture_) {
        sf::Sprite sprite(*texture_);
        sprite.setPosition(shape_.getPosition());
        const sf::Vector2u texSize = texture_->getSize();
        if (texSize.x > 0 && texSize.y > 0) {
            const sf::Vector2f size = shape_.getSize();
            sprite.setScale({size.x / texSize.x, size.y / texSize.y});
        }
        target.draw(sprite);
        return;
    }
    target.draw(shape_);
}
