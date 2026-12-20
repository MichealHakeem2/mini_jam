#include "Dial_Lock_Puzzle.h"

#include <cmath>
#include <algorithm>
#include <string>

DialLockPuzzle::DialLockPuzzle(const sf::Font& f)
    : font(f),
    closeButton(f, "Close", { 980.f, 630.f }, { 150.f, 45.f }),
    statusText(f, "", 30)
{
    center = { 500.f, 360.f };

    dial.setRadius(kDialRadius);
    dial.setOrigin({ kDialRadius, kDialRadius });
    dial.setPosition(center);
    dial.setFillColor(sf::Color(30, 30, 40));
    dial.setOutlineThickness(6.f);
    dial.setOutlineColor(sf::Color(150, 150, 165));

    // Fixed center ball.
    centerBall.setRadius(25.f);
    centerBall.setOrigin({ 25.f, 25.f });
    centerBall.setPosition(center);
    centerBall.setFillColor(sf::Color(65, 65, 80));
    centerBall.setOutlineThickness(3.f);
    centerBall.setOutlineColor(sf::Color(220, 190, 120));

    // Fixed arrow at the top of the dial.
    // It points toward the number currently under the indicator.
    pointerArrow.setPointCount(3);
    pointerArrow.setPoint(0, { 0.f, 24.f });
    pointerArrow.setPoint(1, { -14.f, 0.f });
    pointerArrow.setPoint(2, { 14.f, 0.f });
    pointerArrow.setPosition({
        center.x,
        center.y - kDialRadius - 5.f
        });
    pointerArrow.setFillColor(sf::Color(255, 220, 90));
    pointerArrow.setOutlineThickness(2.f);
    pointerArrow.setOutlineColor(sf::Color::White);

    statusText.setFillColor(sf::Color(255, 230, 150));

    for (int i = 0; i < RoundCount; i++)
    {
        diamonds[i].setPointCount(4);
        diamonds[i].setPoint(0, { 0.f, -22.f });
        diamonds[i].setPoint(1, { 22.f, 0.f });
        diamonds[i].setPoint(2, { 0.f, 22.f });
        diamonds[i].setPoint(3, { -22.f, 0.f });

        diamonds[i].setPosition({
            380.f + i * 120.f,
            615.f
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

sf::Vector2f DialLockPuzzle::numberLabelPos(int value) const
{
    // Numbers increase clockwise around the ring.
    // The ring itself rotates anticlockwise.
    // This makes the values move upward beneath the fixed pointer.

    float degrees =
        -90.f + value * 3.6f + ringRotation;

    float radians = degrees * 3.14159265f / 180.f;

    // 100 shares the same position as 0, so place it slightly inward.
    float radius = (value == 100) ? 125.f : 165.f;

    return {
        center.x + std::cos(radians) * radius,
        center.y + std::sin(radians) * radius
    };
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
        // The glow dims during a small overshoot.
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

            float grabRadius = kDialRadius + 15.f;

            if (distanceSquared <= grabRadius * grabRadius)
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

            // Normalize the angle difference.
            if (difference < -180.f)
                difference += 360.f;

            if (difference > 180.f)
                difference -= 360.f;

            // Only anticlockwise dragging increases the value.
            if (difference < 0.f)
            {
                float increase = -difference / 3.6f;

                currentValue += increase;
                ringRotation -= increase * 3.6f;

                // One full rotation brings the ring back to 0.
                // It does not activate or fail the current round.
                if (currentValue >= 100.f)
                {
                    currentValue = 0.f;
                    ringRotation = 0.f;
                }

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

            // A round activates only when the player releases
            // within the allowed range.
            if (std::abs(currentValue - target) <= kActivateTolerance)
            {
                activated[currentRound] = true;
            }

            // Every release ends the attempt.
            // A successful round advances after the reset.
            // An unsuccessful round retries the same target.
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

        // Smoothstep interpolation.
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
        center.y - kDialRadius - 45.f
        });
}

void DialLockPuzzle::draw(sf::RenderWindow& w)
{
    // Dim the room behind the puzzle.
    sf::RectangleShape dim({ 1280.f, 720.f });
    dim.setFillColor(sf::Color(0, 0, 0, 170));
    w.draw(dim);

    // Circular glow around the dial.
    // Its brightness follows the current round's progress.
    int glowAlpha = static_cast<int>(
        glowBrightness * 220.f
        );

    if (glowAlpha > 0)
    {
        sf::CircleShape outerGlow(kDialRadius + 9.f);
        outerGlow.setOrigin({
            kDialRadius + 9.f,
            kDialRadius + 9.f
            });
        outerGlow.setPosition(center);
        outerGlow.setFillColor(sf::Color::Transparent);
        outerGlow.setOutlineThickness(15.f);
        outerGlow.setOutlineColor(
            sf::Color(255, 190, 35, glowAlpha)
        );

        w.draw(outerGlow);

        sf::CircleShape innerGlow(kDialRadius + 2.f);
        innerGlow.setOrigin({
            kDialRadius + 2.f,
            kDialRadius + 2.f
            });
        innerGlow.setPosition(center);
        innerGlow.setFillColor(sf::Color::Transparent);
        innerGlow.setOutlineThickness(5.f);
        innerGlow.setOutlineColor(
            sf::Color(255, 230, 100, glowAlpha)
        );

        w.draw(innerGlow);
    }

    // Static dial background.
    w.draw(dial);

    // Static circular guide inside the dial.
    sf::CircleShape innerRing(185.f);
    innerRing.setOrigin({ 185.f, 185.f });
    innerRing.setPosition(center);
    innerRing.setFillColor(sf::Color::Transparent);
    innerRing.setOutlineThickness(2.f);
    innerRing.setOutlineColor(sf::Color(90, 90, 105));
    w.draw(innerRing);

    // Draw rotating tick marks.
    for (int value = 0; value < 100; value += 10)
    {
        float degrees =
            -90.f + value * 3.6f + ringRotation;

        float radians =
            degrees * 3.14159265f / 180.f;

        sf::Vector2f position = {
            center.x + std::cos(radians) * 185.f,
            center.y + std::sin(radians) * 185.f
        };

        sf::RectangleShape tick({ 3.f, 12.f });
        tick.setOrigin({ 1.5f, 6.f });
        tick.setPosition(position);
        tick.setRotation(sf::degrees(degrees + 90.f));
        tick.setFillColor(sf::Color(210, 210, 220));

        w.draw(tick);
    }

    // Draw the rotating numbers.
    for (int value = 0; value <= 100; value += 10)
    {
        sf::Text label(font, std::to_string(value), 22);

        label.setFillColor(
            sf::Color(235, 235, 245)
        );

        sf::FloatRect bounds = label.getLocalBounds();

        label.setOrigin({
            bounds.position.x + bounds.size.x / 2.f,
            bounds.position.y + bounds.size.y / 2.f
            });

        label.setPosition(numberLabelPos(value));

        w.draw(label);
    }

    // The center ball and arrow never rotate.
    w.draw(centerBall);
    w.draw(pointerArrow);

    // Round indicators.
    for (const auto& diamond : diamonds)
        w.draw(diamond);

    w.draw(statusText);
    closeButton.draw(w);
}