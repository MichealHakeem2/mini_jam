#pragma once

#include <SFML/Graphics.hpp>

#include "Puzzle.h"
#include "../ui/Button.h"

class ConnectPuzzle : public Puzzle {
public:
    ConnectPuzzle(const sf::Font& f);

    void handleEvent(const sf::Event& e, const sf::RenderWindow& w) override;
    void update(float dt) override;
    void draw(sf::RenderWindow& w) override;
    bool isSolved() const override { return solved; }
    bool isClosed() const override { return closed; }

private:
    enum Kind { Empty, Straight, Corner, Eye, Star };

    struct Cell {
        Kind kind;
        int rotation;
        bool fixed;
    };

    static const int Grid = 4;

    // Seconds to wait after solving before the puzzle closes itself.
    // Set to 0.f to close instantly.
    static constexpr float kAutoCloseDelay = 0.8f;

    void loadTextures();
    void setupLayout();
    void scramble();

    unsigned basePorts(Kind k) const;
    unsigned portsAt(int col, int row) const;
    int textureIndex(Kind k) const;

    bool hasPort(unsigned mask, int dir) const;
    bool portsMatch() const;
    bool pathConnected() const;
    bool checkSolved() const;
    int looseEnds() const;

    sf::Vector2f cellCenter(int col, int row) const;
    sf::FloatRect cellRect(int col, int row) const;
    int colAt(float x) const;
    int rowAt(float y) const;

    void drawTile(sf::RenderWindow& w, int col, int row);
    void drawLeaks(sf::RenderWindow& w);

    const sf::Font& font;

    Cell cells[Grid * Grid];
    sf::Texture textures[5];
    bool texLoaded[5];

    sf::RectangleShape board;
    Button closeButton;

    float originX;
    float originY;
    float cellSize;

    sf::Vector2f mousePos;

    bool solved;
    bool closed;
    float pulse;
    float solvedTimer = 0.f;
};