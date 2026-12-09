#include "items/Container.h"

#include <SFML/Graphics/Sprite.hpp>
#include <cmath>

Container::Container(std::string id,
                     ContainerKind kind,
                     sf::Vector2f position,
                     sf::Vector2f size,
                     int ingredientIndex,
                     int puzzleGridSize,
                     std::string puzzlePicture)
    : id_(std::move(id))
    , kind_(kind)
    , ingredientIndex_(ingredientIndex)
    , puzzleGridSize_(puzzleGridSize)
    , puzzlePicture_(std::move(puzzlePicture)) {
    shape_.setPosition(position);
    shape_.setSize(size);
    shape_.setFillColor(kind_ == ContainerKind::PuzzleBox ? sf::Color(135, 95, 50)
                                                          : sf::Color(95, 70, 55));
    shape_.setOutlineThickness(2.0f);
    shape_.setOutlineColor(sf::Color(220, 180, 75));
}

const std::string& Container::getId() const {
    return id_;
}

ContainerKind Container::getKind() const {
    return kind_;
}

int Container::getIngredientIndex() const {
    return ingredientIndex_;
}

int Container::getPuzzleGridSize() const {
    return puzzleGridSize_;
}

const std::string& Container::getPuzzlePicture() const {
    return puzzlePicture_;
}

void Container::setTexture(const sf::Texture* texture) {
    texture_ = texture;
}

void Container::markOpened() {
    opened_ = true;
    shape_.setFillColor(sf::Color(60, 55, 50));
    shape_.setOutlineColor(sf::Color(120, 180, 120));
}

bool Container::isOpened() const {
    return opened_;
}

bool Container::isNear(sf::Vector2f playerCenter, float maxDistance) const {
    const sf::Vector2f pos = shape_.getPosition();
    const sf::Vector2f size = shape_.getSize();
    const sf::Vector2f center{pos.x + size.x * 0.5f, pos.y + size.y * 0.5f};
    return std::hypot(playerCenter.x - center.x, playerCenter.y - center.y) <= maxDistance;
}

bool Container::contains(sf::Vector2f point) const {
    return shape_.getGlobalBounds().contains(point);
}

void Container::draw(sf::RenderTarget& target) const {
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
