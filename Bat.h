
#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include "VisionCone.h"

class Bat
{
public:

    explicit Bat(sf::Vector2f startPos)
    {
        m_body.setSize({ 36.f, 24.f });
        m_body.setOrigin({ 18.f, 12.f });
        m_body.setPosition(startPos);
        m_body.setFillColor(sf::Color(140, 70, 200));

        // Small and narrow vision
        m_cone.range = 110.f;
        m_cone.fovDeg = 45.f;

        reset();
    }

    void reset()
    {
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
        syncCone();

        // IMPORTANT:
        // Bat can see the player even when crouching.
        // Crouching does NOT protect the player from the Bat.

        bool seeing = m_cone.canSee(playerBounds, solids);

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

    bool m_hitReported = false;
};
