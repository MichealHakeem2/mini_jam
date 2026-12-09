#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "../ui/Button.h"

class SlidingPuzzle {
public:
    SlidingPuzzle(const sf::Font& f, int gridSize, const sf::Texture* picture = nullptr);
    void handleEvent(const sf::Event& e, const sf::RenderWindow& w);
    void draw(sf::RenderWindow& w);
    bool isSolved() const { return solved; }
    bool isClosed() const { return closed; }

private:
    void shuffle();
    bool checkSolved() const;

    const sf::Font& font;
    int n;
    const sf::Texture* texture;
    float boardSize;
    float cell;
    sf::Vector2f origin;
    std::vector<int> tiles;
    bool solved = false;
    bool closed = false;
    sf::RectangleShape board;
    Button closeButton;
};