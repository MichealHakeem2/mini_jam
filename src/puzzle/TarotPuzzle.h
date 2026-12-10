#pragma once

#include <array>
#include <string>

#include <SFML/Graphics.hpp>

#include "Puzzle.h"
#include "../ui/Button.h"

class TarotPuzzle : public Puzzle {
public:
    explicit TarotPuzzle(const sf::Font& f);

    void handleEvent(const sf::Event& e, const sf::RenderWindow& w) override;
    void update(float dt) override;
    void draw(sf::RenderWindow& w) override;

    bool isSolved() const override { return solved; }
    bool isClosed() const override { return closed; }

private:
    static constexpr int CardCount = 9;
    static constexpr int SlotCount = 3;

    // Seconds to wait after solving before the puzzle closes itself.
    // Set to 0.f to close instantly.
    static constexpr float kAutoCloseDelay = 1.2f;

    void loadTextures();
    void setupGeometry();

    float handCardX(int cardIndex) const;
    sf::FloatRect handRect(int value) const;
    sf::FloatRect slotRect(int slotIndex) const;

    int handCardAt(sf::Vector2f p) const;
    int slotAt(sf::Vector2f p) const;

    void placeSelectedInSlot(int slotIndex);
    void cast();

    void drawCard(sf::RenderWindow& w, int value,
        const sf::FloatRect& rect) const;
    void drawSlot(sf::RenderWindow& w, int slotIndex) const;
    void drawHand(sf::RenderWindow& w) const;
    void drawClues(sf::RenderWindow& w) const;

    const sf::Font& font;

    std::array<sf::Texture, CardCount> textures;
    std::array<bool, CardCount> texLoaded{};

    std::array<int, SlotCount> slots{ 0, 0, 0 };
    std::array<bool, CardCount + 1> inHand{};

    int selected = 0;
    int hoveredHand = 0;
    int hoveredSlot = -1;

    sf::Vector2f mousePos{ 0.f, 0.f };

    float baseW = 104.f;
    float baseH = 145.f;

    float handScale = 1.0f;
    float handStartX = 116.f;
    float handY = 446.f;
    float handGap = 14.f;

    float slotScale = 1.25f;
    float slotStartX = 405.f;
    float slotY = 152.f;
    float slotGap = 40.f;

    Button castButton;
    Button closeButton;

    std::string status;
    float statusTimer = 0.f;

    bool solved = false;
    bool closed = false;
    float solvedTimer = 0.f;
};