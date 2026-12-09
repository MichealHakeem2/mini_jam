#include "items/Ingredient.h"

#include <SFML/Graphics/Sprite.hpp>
#include <cmath>

Ingredient::Ingredient(int index,
                       std::string displayName,
                       sf::Vector2f position,
                       sf::Vector2f size,
                       sf::Color color)
    : index_(index)
    , displayName_(std::move(displayName)) {
    shape_.setPosition(position);
    shape_.setSize(size);
    shape_.setFillColor(color);
    shape_.setOutlineThickness(2.0f);
    shape_.setOutlineColor(sf::Color::White);
}

int Ingredient::getIndex() const {
    return index_;
}

const std::string& Ingredient::getDisplayName() const {
    return displayName_;
}

void Ingredient::setTexture(const sf::Texture* texture) {
    texture_ = texture;
}

void Ingredient::collect() {
    collected_ = true;
}

bool Ingredient::isCollected() const {
    return collected_;
}

bool Ingredient::isNear(sf::Vector2f playerCenter, float maxDistance) const {
    if (collected_) {
        return false;
    }
    const sf::Vector2f pos = shape_.getPosition();
    const sf::Vector2f size = shape_.getSize();
    const sf::Vector2f center{pos.x + size.x * 0.5f, pos.y + size.y * 0.5f};
    return std::hypot(playerCenter.x - center.x, playerCenter.y - center.y) <= maxDistance;
}

bool Ingredient::contains(sf::Vector2f point) const {
    return !collected_ && shape_.getGlobalBounds().contains(point);
}

void Ingredient::draw(sf::RenderTarget& target) const {
    if (collected_) {
        return;
    }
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
