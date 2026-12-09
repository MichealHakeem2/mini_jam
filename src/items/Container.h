#pragma once

#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <string>

enum class ContainerKind {
    Drawer,
    PuzzleBox
};

class Container {
public:
    Container(std::string id,
              ContainerKind kind,
              sf::Vector2f position,
              sf::Vector2f size,
              int ingredientIndex,
              int puzzleGridSize,
              std::string puzzlePicture);

    const std::string& getId() const;
    ContainerKind getKind() const;
    int getIngredientIndex() const;
    int getPuzzleGridSize() const;
    const std::string& getPuzzlePicture() const;

    void setTexture(const sf::Texture* texture);
    void markOpened();
    bool isOpened() const;

    bool isNear(sf::Vector2f playerCenter, float maxDistance = 95.0f) const;
    bool contains(sf::Vector2f point) const;
    void draw(sf::RenderTarget& target) const;

private:
    std::string id_;
    ContainerKind kind_;
    sf::RectangleShape shape_;
    const sf::Texture* texture_ = nullptr;
    int ingredientIndex_;
    int puzzleGridSize_;
    std::string puzzlePicture_;
    bool opened_ = false;
};
