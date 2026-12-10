#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include "../ui/Button.h"
#include "Puzzle.h"

class SlidingPuzzle : public Puzzle {
public:
    SlidingPuzzle(const sf::Font& f, int gridSize, const sf::Texture* picture = nullptr);
    void handleEvent(const sf::Event& e, const sf::RenderWindow& w) override;
    void draw(sf::RenderWindow& w) override;
    bool isSolved() const override { return solved; }
    bool isClosed() const override { return closed; }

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