
#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include "VisionCone.h"

class Parrot
{
public:

    Parrot(
        sf::Vector2f startPos,
        float leftX,
        float rightX
    )
    {
        m_startPos = startPos;

        m_body.setSize({ 40.f, 40.f });
        m_body.setOrigin({ 20.f, 20.f });
        m_body.setPosition(startPos);
        m_body.setFillColor(sf::Color(255, 180, 50));

        m_leftX = leftX;
        m_rightX = rightX;

        m_speed = 70.f;
        m_direction = 1.f;

        m_cone.range = 280.f;
        m_cone.fovDeg = 60.f;

        reset();
    }

    void reset()
    {
        m_body.setPosition(m_startPos);

        m_direction = 1.f;

        m_alert.reset();

        syncCone();
    }

    void update(
        float dt,
        const sf::FloatRect& playerBounds,
        bool playerCrouching,
        const std::vector<sf::FloatRect>& solids
    )
    {
        // =================================
        // VISION CHECK
        // =================================

        syncCone();

        // Crouching (stealth) hides the player from the Parrot's vision cone
        bool seeing = !playerCrouching && m_cone.canSee(playerBounds, solids);

        // =================================
        // PATROL MOVEMENT
        // =================================

        // Move only while the alert is counting.
        // Once the 2 seconds finish, movement resumes.
        if (!m_alert.active() && !m_alert.triggered)
        {
            float newX =
                m_body.getPosition().x +
                m_direction * m_speed * dt;

            if (newX >= m_rightX)
            {
                newX = m_rightX;
                m_direction = -1.f;
            }
            else if (newX <= m_leftX)
            {
                newX = m_leftX;
                m_direction = 1.f;
            }

            m_body.setPosition({
                newX,
                m_startPos.y
                });
        }

        // Update cone after movement
        syncCone();

        // Recheck visibility from the new position
        seeing = !playerCrouching && m_cone.canSee(playerBounds, solids);

        m_alert.update(dt, seeing);
    }

    void draw(
        sf::RenderWindow& window,
        const std::vector<sf::FloatRect>& solids
    )
    {
        sf::Color coneColor =
            m_alert.active()
            ? sf::Color(255, 50, 50, 110)
            : sf::Color(255, 200, 80, 75);

        window.draw(
            m_cone.buildMesh(solids, coneColor)
        );

        window.draw(m_body);

        // Alert bar
        if (m_alert.active())
        {
            sf::Vector2f pos = m_body.getPosition();

            sf::RectangleShape background({ 45.f, 6.f });

            background.setPosition({
                pos.x - 22.f,
                pos.y - 30.f
                });

            background.setFillColor(
                sf::Color(40, 40, 40)
            );

            sf::RectangleShape progress({
                45.f * m_alert.progress(),
                6.f
                });

            progress.setPosition(background.getPosition());
            progress.setFillColor(sf::Color::Red);

            window.draw(background);
            window.draw(progress);
        }
    }

    bool consumeHit()
    {
        if (m_alert.triggered)
        {
            // Start a fresh alert cycle immediately.
            // The next update can start counting again
            // if the player is still visible.
            m_alert.reset();

            return true;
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

        m_cone.facingDeg =
            (m_direction > 0.f) ? 0.f : 180.f;
    }

    sf::RectangleShape m_body;

    vis::VisionCone m_cone;
    vis::AlertTimer m_alert;

    sf::Vector2f m_startPos;

    float m_leftX = 0.f;
    float m_rightX = 0.f;

    float m_speed = 70.f;
    float m_direction = 1.f;
};
