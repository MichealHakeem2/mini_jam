#include "Dial_Lock_Puzzle.h"

#include <cmath>
#include <cstdint>
#include <algorithm>
#include <stdexcept>
#include <string>
#include <iostream>

namespace {

    void loadTex(sf::Texture& t, const std::string& path)
    {
        if (!t.loadFromFile(path))
            throw std::runtime_error("Missing texture: " + path);

        t.setSmooth(true);
    }

    sf::Vector2f canvasCenter(const sf::Texture& tex)
    {
        return sf::Vector2f(tex.getSize()) / 2.f;
    }

    // anchor: the visual centre of the artwork in source-texture pixels.
    // Using the canvas centre instead would misalign textures that have
    // padding or uneven ornaments on one side (dial.png, outter_decor.png).
    sf::Sprite makeSprite(const sf::Texture& tex, sf::Vector2f anchor,
        sf::Vector2f pos, float targetWidth)
    {
        sf::Sprite s(tex);
        float scale = targetWidth / static_cast<float>(tex.getSize().x);

        s.setOrigin(anchor);
        s.setPosition(pos);
        s.setScale({ scale, scale });

        return s;
    }

}

DialLockPuzzle::DialLockPuzzle(const sf::Font& f)
    : font(f),
    // Close button: bottom-right corner
    closeButton(f, "Close", { 1080.f, 640.f }, { 150.f, 45.f }),
    statusText(f, "", 30)
{
    // Dial in the middle of the 1280x720 window
    center = { 640.f, 345.f };

    const std::string dir = "assets/puzzles/dial/";

    loadTex(bgTex, dir + "bg.png");
    loadTex(dialTex, dir + "dial.png");
    loadTex(decorTex, dir + "outter_decor.png");
    loadTex(knobTex, dir + "rotary_knob.png");
    loadTex(eyeTex, dir + "eye_dim.png");

    // dial.png is 306x351 but the dial artwork itself spans y = 6..308,
    // so its true centre is (153, 157), 18.5 px above the canvas centre.
    // Rotating around the canvas centre made the dial orbit instead of spin.
    const sf::Vector2f dialAnchor{ 153.f, 157.f };

    // outter_decor.png is 549x525, but the circular opening is centred
    // at (262.5, 269), not at the canvas centre (274.5, 262.5).
    const sf::Vector2f decorAnchor{ 262.5f, 269.f };

    bgSpr = makeSprite(bgTex, canvasCenter(bgTex), center, kDialDiameter);
    dialSpr = makeSprite(dialTex, dialAnchor, center, kDialDiameter);
    decorSpr = makeSprite(decorTex, decorAnchor, center, kDecorDiameter);
    knobSpr = makeSprite(knobTex, canvasCenter(knobTex), center, kDialDiameter * 0.53f);
    eyeSpr = makeSprite(eyeTex, canvasCenter(eyeTex), center, kDialDiameter * 0.24f);

    statusText.setFillColor(sf::Color(255, 230, 150));

    for (int i = 0; i < RoundCount; i++)
    {
        diamonds[i].setPointCount(4);
        diamonds[i].setPoint(0, { 0.f, -22.f });
        diamonds[i].setPoint(1, { 22.f, 0.f });
        diamonds[i].setPoint(2, { 0.f, 22.f });
        diamonds[i].setPoint(3, { -22.f, 0.f });

        // Centered under the dial
        diamonds[i].setPosition({
            center.x + (i - (RoundCount - 1) / 2.f) * 120.f,
            665.f
            });

        diamonds[i].setFillColor(sf::Color(40, 40, 50));
        diamonds[i].setOutlineThickness(2.f);
        diamonds[i].setOutlineColor(sf::Color::White);
    }

    updateDiamonds();
    updateGlow();
}

float DialLockPuzzle::getMouseAngle(sf::Vector2f position) const
{
    float dx = position.x - center.x;
    float dy = position.y - center.y;

    return std::atan2(dy, dx) * 180.f / 3.14159265f;
}

void DialLockPuzzle::updateRound()
{
    currentRound = -1;

    for (int i = 0; i < RoundCount; i++)
    {
        if (!activated[i])
        {
            currentRound = i;
            break;
        }
    }
}

bool DialLockPuzzle::allActivated() const
{
    for (int i = 0; i < RoundCount; i++)
    {
        if (!activated[i])
            return false;
    }

    return true;
}

void DialLockPuzzle::updateGlow()
{
    glowBrightness = 0.f;

    if (currentRound < 0 || resetting || solved)
        return;

    float target = targetValues[currentRound];
    float distance = target - currentValue;

    if (distance >= kGlowStart)
    {
        glowBrightness = 0.f;
    }
    else if (distance >= 0.f)
    {
        glowBrightness =
            (kGlowStart - distance) / kGlowStart;
    }
    else
    {
        glowBrightness =
            std::max(0.f, 1.f + distance / kActivateTolerance);
    }

    glowBrightness = std::clamp(glowBrightness, 0.f, 1.f);
}

void DialLockPuzzle::updateDiamonds()
{
    for (int i = 0; i < RoundCount; i++)
    {
        if (activated[i])
        {
            diamonds[i].setFillColor(
                sf::Color(255, 220, 40)
            );

            diamonds[i].setOutlineColor(
                sf::Color(255, 245, 150)
            );

            diamonds[i].setOutlineThickness(3.f);
        }
        else if (i == currentRound && !resetting)
        {
            float brightness = glowBrightness;

            int color = static_cast<int>(
                brightness * 255.f
                );

            diamonds[i].setFillColor(
                sf::Color(color, color, 0)
            );

            diamonds[i].setOutlineColor(
                sf::Color(220, 220, 220)
            );

            diamonds[i].setOutlineThickness(2.f);
        }
        else
        {
            diamonds[i].setFillColor(
                sf::Color(40, 40, 50)
            );

            diamonds[i].setOutlineColor(
                sf::Color::White
            );

            diamonds[i].setOutlineThickness(2.f);
        }
    }
}

void DialLockPuzzle::beginReset()
{
    resetting = true;
    resetTimer = 0.f;
    resetFrom = currentValue;
    dragging = false;
}

void DialLockPuzzle::handleEvent(
    const sf::Event& e,
    const sf::RenderWindow& w)
{
    if (closed)
        return;

    if (closeButton.isClicked(e, w))
    {
        closed = true;
        return;
    }

    if (solved || resetting || currentRound < 0)
        return;

    if (const auto* pressed =
        e.getIf<sf::Event::MouseButtonPressed>())
    {
        if (pressed->button == sf::Mouse::Button::Left)
        {
            sf::Vector2f mouse =
                w.mapPixelToCoords(pressed->position);

            float dx = mouse.x - center.x;
            float dy = mouse.y - center.y;

            float distanceSquared = dx * dx + dy * dy;

            if (distanceSquared <= kGrabRadius * kGrabRadius)
            {
                dragging = true;
                previousMousePosition = mouse;
            }
        }
    }

    if (const auto* moved =
        e.getIf<sf::Event::MouseMoved>())
    {
        if (dragging)
        {
            sf::Vector2f mouse =
                w.mapPixelToCoords(moved->position);

            float previousAngle =
                getMouseAngle(previousMousePosition);

            float currentAngle =
                getMouseAngle(mouse);

            float difference = currentAngle - previousAngle;

            if (difference < -180.f)
                difference += 360.f;

            if (difference > 180.f)
                difference -= 360.f;

            if (difference < 0.f)
            {
                float increase = -difference / 3.6f;

                currentValue += increase;

                if (currentValue >= 100.f)
                    currentValue -= 100.f;

                // Keep rotation derived from the value so the ring can
                // never drift out of sync with the number under the pointer.
                ringRotation = -currentValue * 3.6f;

                updateGlow();
                updateDiamonds();
            }

            previousMousePosition = mouse;
        }
    }

    if (const auto* released =
        e.getIf<sf::Event::MouseButtonReleased>())
    {
        if (released->button == sf::Mouse::Button::Left && dragging)
        {
            dragging = false;

            float target = targetValues[currentRound];

            if (std::abs(currentValue - target) <= kActivateTolerance)
            {
                activated[currentRound] = true;
            }

            beginReset();

            updateDiamonds();
            updateGlow();
        }
    }
}

void DialLockPuzzle::update(float dt)
{
    if (resetting)
    {
        resetTimer += dt;

        float t = std::min(
            1.f,
            resetTimer / kResetDuration
        );

        float eased = t * t * (3.f - 2.f * t);

        currentValue = resetFrom * (1.f - eased);
        ringRotation = -currentValue * 3.6f;

        if (t >= 1.f)
        {
            currentValue = 0.f;
            ringRotation = 0.f;

            resetting = false;

            updateRound();

            if (allActivated())
            {
                solved = true;
                solvedTimer = 0.f;
            }
        }

        updateGlow();
        updateDiamonds();
    }
    else if (solved && !closed)
    {
        solvedTimer += dt;

        if (solvedTimer >= kAutoCloseDelay)
            closed = true;
    }

    if (solved)
        statusText.setString("Solved!");
    else
        statusText.setString("");

    sf::FloatRect bounds = statusText.getLocalBounds();

    statusText.setOrigin({
        bounds.position.x + bounds.size.x / 2.f,
        bounds.position.y + bounds.size.y / 2.f
        });

    statusText.setPosition({
        center.x,
        center.y - kDecorDiameter / 2.f - 25.f
        });
}

void DialLockPuzzle::draw(sf::RenderWindow& w)
{
    // Darker overlay so the room's HUD text doesn't show through
    sf::RectangleShape dim({ 1280.f, 720.f });
    dim.setFillColor(sf::Color(0, 0, 0, 235));
    w.draw(dim);

    w.draw(*bgSpr);

    dialSpr->setRotation(sf::degrees(kArtZeroOffset + ringRotation));
    w.draw(*dialSpr);

    w.draw(*decorSpr);
    w.draw(*knobSpr);

    float b = solved ? 1.f : glowBrightness;
    auto v = static_cast<std::uint8_t>(80.f + b * 175.f);
    eyeSpr->setColor(sf::Color(v, v, v));
    w.draw(*eyeSpr);

    int glowAlpha = static_cast<int>(glowBrightness * 220.f);

    if (glowAlpha > 0)
    {
        sf::CircleShape g(kRingRadius);
        g.setOrigin({ kRingRadius, kRingRadius });
        g.setPosition(center);
        g.setFillColor(sf::Color::Transparent);
        g.setOutlineThickness(10.f);
        g.setOutlineColor(sf::Color(255, 190, 35, glowAlpha));
        w.draw(g, sf::BlendAdd);
    }

    for (const auto& d : diamonds)
        w.draw(d);

    w.draw(statusText);
    closeButton.draw(w);
}