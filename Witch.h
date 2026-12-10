
#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include "VisionCone.h"

class Witch
{
public:

    enum class State
    {
        Awake,
        Asleep
    };

    // startsAsleep = false means the Witch starts Awake
    Witch(
        sf::Vector2f startPos,
        float leftX = 480.f,
        float rightX = 1180.f,
        bool startsAsleep = false
    )
    {
        m_startPos = startPos;
        m_leftX = leftX;
        m_rightX = rightX;

        m_body.setSize({ 50.f, 60.f });
        m_body.setOrigin({ 25.f, 30.f });
        m_body.setPosition(startPos);

        m_body.setFillColor(
            sf::Color(150, 50, 180)
        );

        m_initialState =
            startsAsleep ? State::Asleep : State::Awake;
        m_state = m_initialState;

        m_stateTimer = 0.f;

        m_awakeDuration = 20.f;
        m_asleepDuration = 4.f;

        m_speed = 150.f;
        m_direction = -1.f;

        m_cone.range = 420.f;
        m_cone.fovDeg = 85.f;

        m_facingDeg = 180.f;

        reset();
    }

    void reset()
    {
        m_body.setPosition(m_startPos);
        m_direction = -1.f;
        m_facingDeg = 180.f;

        m_alert.reset();

        m_stateTimer = 0.f;

        m_state =
            m_initialState;

        updateBodyColor();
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
        // AWAKE / ASLEEP CYCLE
        // =================================

        m_stateTimer += dt;

        if (m_state == State::Awake)
        {
            // Patrol left and right while awake
            float newX = m_body.getPosition().x + m_direction * m_speed * dt;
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
            m_body.setPosition({ newX, m_startPos.y });
            m_facingDeg = (m_direction > 0.f) ? 0.f : 180.f;

            if (m_stateTimer >= m_awakeDuration)
            {
                m_state = State::Asleep;
                m_stateTimer = 0.f;

                m_alert.reset();

                updateBodyColor();
            }
        }
        else
        {
            if (m_stateTimer >= m_asleepDuration)
            {
                m_state = State::Awake;
                m_stateTimer = 0.f;

                m_alert.reset();

                updateBodyColor();
            }
        }

        // =================================
        // VISION DETECTION
        // =================================

        syncCone();

        bool seeing = false;

        if (m_state == State::Awake)
        {
            // Crouching (stealth) protects the player from the Witch
            seeing = !playerCrouching && m_cone.canSee(
                playerBounds,
                solids
            );
        }

        m_alert.update(dt, seeing);
    }

    void draw(
        sf::RenderWindow& window,
        const std::vector<sf::FloatRect>& solids
    )
    {
        // Draw vision cone only when awake
        if (m_state == State::Awake)
        {
            sf::Color coneColor =
                m_alert.active()
                ? sf::Color(255, 40, 40, 110)
                : sf::Color(180, 80, 220, 65);

            window.draw(
                m_cone.buildMesh(solids, coneColor)
            );
        }

        window.draw(m_body);
    }

    void drawTimerBar(sf::RenderWindow& window)
    {
        sf::Vector2f pos = m_body.getPosition();

        // Alert bar
        if (m_alert.active())
        {
            sf::RectangleShape background({ 55.f, 7.f });

            background.setPosition({
                pos.x - 27.f,
                pos.y - 40.f
                });

            background.setFillColor(
                sf::Color(40, 40, 40)
            );

            sf::RectangleShape progress({
                55.f * m_alert.progress(),
                7.f
                });

            progress.setPosition(background.getPosition());

            progress.setFillColor(sf::Color::Red);

            window.draw(background);
            window.draw(progress);
        }

        // Awake / asleep timer
        float remaining = secondsLeft();

        float total =
            (m_state == State::Awake)
            ? m_awakeDuration
            : m_asleepDuration;

        float ratio = remaining / total;

        sf::RectangleShape background({ 55.f, 5.f });

        background.setPosition({
            pos.x - 27.f,
            pos.y - 49.f
            });

        background.setFillColor(
            sf::Color(40, 40, 40)
        );

        sf::RectangleShape progress({
            55.f * ratio,
            5.f
            });

        progress.setPosition(background.getPosition());

        progress.setFillColor(
            m_state == State::Awake
            ? sf::Color(255, 150, 40)
            : sf::Color(80, 200, 255)
        );

        window.draw(background);
        window.draw(progress);
    }

    bool caughtPlayer() const
    {
        // Witch catches the player after 2 seconds
        return m_alert.triggered;
    }

    bool isAsleep() const
    {
        return m_state == State::Asleep;
    }

    sf::Vector2f getPosition() const
    {
        return m_body.getPosition();
    }

    bool isAlertActive() const
    {
        return m_alert.active();
    }

    float secondsLeft() const
    {
        float duration =
            (m_state == State::Awake)
            ? m_awakeDuration
            : m_asleepDuration;

        return duration - m_stateTimer;
    }

private:

    void syncCone()
    {
        m_cone.origin = m_body.getPosition();
        m_cone.facingDeg = m_facingDeg;
    }

    void updateBodyColor()
    {
        if (m_state == State::Awake)
        {
            m_body.setFillColor(
                sf::Color(150, 50, 180)
            );
        }
        else
        {
            m_body.setFillColor(
                sf::Color(90, 90, 120)
            );
        }
    }

    sf::RectangleShape m_body;

    vis::VisionCone m_cone;
    vis::AlertTimer m_alert;

    State m_state = State::Awake;
    State m_initialState = State::Awake;

    float m_stateTimer = 0.f;

    float m_awakeDuration = 18.f;
    float m_asleepDuration = 8.f;

    sf::Vector2f m_startPos{ 0.f, 0.f };
    float m_leftX = 480.f;
    float m_rightX = 1180.f;
    float m_speed = 115.f;
    float m_direction = -1.f;

    float m_facingDeg = 180.f;
};
