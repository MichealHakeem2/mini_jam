#pragma once

#include <SFML/Graphics.hpp>
#include <array>

#include "Puzzle.h"
#include "../ui/Button.h"

class DialLockPuzzle : public Puzzle {
public:
    DialLockPuzzle(const sf::Font& f);

    void handleEvent(const sf::Event& e, const sf::RenderWindow& w) override;
    void update(float dt) override;
    void draw(sf::RenderWindow& w) override;

    bool isSolved() const override { return solved; }
    bool isClosed() const override { return closed; }

private:
    static constexpr int RoundCount = 3;

    static constexpr float kAutoCloseDelay = 0.8f;
    static constexpr float kResetDuration = 0.45f;
    static constexpr float kActivateTolerance = 2.f;
    static constexpr float kGlowStart = 10.f;
    static constexpr float kDialRadius = 200.f;

    float getMouseAngle(sf::Vector2f position) const;
    sf::Vector2f numberLabelPos(int value) const;

    void updateDiamonds();
    void updateGlow();
    void updateRound();
    void beginReset();
    bool allActivated() const;

    const sf::Font& font;
    Button closeButton;

    sf::CircleShape dial;
    sf::CircleShape centerBall;
    sf::ConvexShape pointerArrow;

    std::array<sf::ConvexShape, RoundCount> diamonds;

    std::array<float, RoundCount> targetValues = {
        25.f, 60.f, 90.f
    };

    std::array<bool, RoundCount> activated = {
        false, false, false
    };

    sf::Text statusText;

    sf::Vector2f center;
    sf::Vector2f previousMousePosition;

    // Current progress in the active round.
    float currentValue = 0.f;

    // Negative rotation means anticlockwise.
    float ringRotation = 0.f;

    // Current hidden round.
    int currentRound = 0;

    // Circular glow intensity, from 0 to 1.
    float glowBrightness = 0.f;

    bool dragging = false;
    bool resetting = false;
    bool solved = false;
    bool closed = false;

    float resetTimer = 0.f;
    float resetFrom = 0.f;
    float solvedTimer = 0.f;
};