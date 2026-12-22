#pragma once

#include <SFML/Graphics.hpp>
#include <array>
#include <optional>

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

    static constexpr float kDialDiameter = 300.f;
    static constexpr float kDecorDiameter = kDialDiameter * 1.79f;
    static constexpr float kRingRadius = kDialDiameter * 0.64f;
    static constexpr float kGrabRadius = kDialDiameter * 0.65f;
    static constexpr float kArtZeroOffset = 162.f;

    float getMouseAngle(sf::Vector2f position) const;

    void updateDiamonds();
    void updateGlow();
    void updateRound();
    void beginReset();
    bool allActivated() const;

    const sf::Font& font;
    Button closeButton;

    sf::Texture bgTex;
    sf::Texture dialTex;
    sf::Texture decorTex;
    sf::Texture knobTex;
    sf::Texture eyeTex;

    std::optional<sf::Sprite> bgSpr;
    std::optional<sf::Sprite> dialSpr;
    std::optional<sf::Sprite> decorSpr;
    std::optional<sf::Sprite> knobSpr;
    std::optional<sf::Sprite> eyeSpr;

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

    float currentValue = 0.f;
    float ringRotation = 0.f;

    int currentRound = 0;

    float glowBrightness = 0.f;

    bool dragging = false;
    bool resetting = false;
    bool solved = false;
    bool closed = false;

    float resetTimer = 0.f;
    float resetFrom = 0.f;
    float solvedTimer = 0.f;
};