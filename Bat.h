
#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include <cmath>
#include "VisionCone.h"

class Bat
{
public:

    explicit Bat(sf::Vector2f startPos, float verticalAmplitude = 55.f)
        : m_startPos(startPos), m_verticalAmplitude(verticalAmplitude)
    {
        m_body.setSize({ 36.f, 24.f });
        m_body.setOrigin({ 18.f, 12.f });
        m_body.setPosition(startPos);
        m_body.setFillColor(sf::Color(140, 70, 200));

        // Small and narrow vision
        m_cone.range = 160.f;
        m_cone.fovDeg = 55.f;

        reset();
    }

    void reset()
    {
        m_time = 0.f;
        m_body.setPosition(m_startPos);
        m_alert.reset();
        m_hitReported = false;
        syncCone();
    }

    void update(
        float dt,
        const sf::FloatRect& playerBounds,
        bool playerCrouching,
        const std::vector<sf::FloatRect>& solids)
    {
        // Up and down flight pattern
        m_time += dt;
        float yOffset = std::sin(m_time * m_verticalSpeed) * m_verticalAmplitude;
        m_body.setPosition({ m_startPos.x, m_startPos.y + yOffset });

        syncCone();

        // Crouching (stealth) hides the player from the Bat's vision cone
        bool seeing = !playerCrouching && m_cone.canSee(playerBounds, solids);

        m_alert.update(dt, seeing);
    }

    void draw(
        sf::RenderWindow& window,
        const std::vector<sf::FloatRect>& solids)
    {
        sf::Color coneColor =
            m_alert.active()
            ? sf::Color(255, 60, 60, 110)
            : sf::Color(200, 160, 255, 80);

        window.draw(m_cone.buildMesh(solids, coneColor));

        window.draw(m_body);

        // Alert progress bar
        if (m_alert.active())
        {
            sf::Vector2f p = m_body.getPosition();

            sf::RectangleShape bg({ 40.f, 6.f });

            bg.setPosition({
                p.x - 20.f,
                p.y - 30.f
                });

            bg.setFillColor(sf::Color(40, 40, 40));

            sf::RectangleShape fill({
                40.f * m_alert.progress(),
                6.f
                });

            fill.setPosition(bg.getPosition());
            fill.setFillColor(sf::Color::Red);

            window.draw(bg);
            window.draw(fill);
        }
    }

    bool consumeHit()
    {
        if (m_alert.triggered && !m_hitReported)
        {
            m_hitReported = true;
            return true;
        }

        if (!m_alert.triggered)
        {
            m_hitReported = false;
        }

        return false;
    }

    bool caughtPlayer() const
    {
        return m_alert.triggered;
    }

private:

    void syncCone()
    {
        m_cone.origin = m_body.getPosition();

        // Bat looks downward
        m_cone.facingDeg = 90.f;
    }

    sf::RectangleShape m_body;

    vis::VisionCone m_cone;
    vis::AlertTimer m_alert;

    sf::Vector2f m_startPos;
    float m_time = 0.f;
    float m_verticalAmplitude = 55.f;
    float m_verticalSpeed = 2.0f;

    bool m_hitReported = false;
};
