
#pragma once
#include <iostream>
#include <SFML/Graphics.hpp>
#include <optional>
#include <vector>
#include <cmath>

#include "VisionCone.h"
#include "src/core/AssetManager.h"

class Bat
{
public:

    explicit Bat(
        sf::Vector2f startPos,
        float verticalAmplitude = 55.f
    )
        : m_startPos(startPos),
        m_verticalAmplitude(verticalAmplitude)
    {
        m_body.setSize({ 36.f, 24.f });
        m_body.setOrigin({ 18.f, 12.f });
        m_body.setPosition(startPos);
        m_body.setFillColor(sf::Color(140, 70, 200));

        m_cone.range = 160.f;
        m_cone.fovDeg = 55.f;

        // Wing spread frame
        m_frame1Loaded = m_frame1.loadFromFile(
            "assets/enemies/bat awake.png"
        );

        // Wing folded frame
        m_frame2Loaded = m_frame2.loadFromFile(
            "assets/enemies/bat sleeping.png"
        );

        if (m_frame1Loaded && m_frame2Loaded)
        {
            m_sprite.emplace(m_frame1);
            setupSprite();
        }
        else
        {
            if (!m_frame1Loaded)
                std::cout << "Failed to load bat awake.png\n";

            if (!m_frame2Loaded)
                std::cout << "Failed to load bat sleeping.png\n";
        }

        reset();
    }

    void reset()
    {
        m_time = 0.f;

        m_animationTimer = 0.f;
        m_currentFrame = 0;

        m_body.setPosition(m_startPos);

        m_alert.reset();

        m_hitReported = false;

        if (m_sprite && m_frame1Loaded)
        {
            m_sprite->setTexture(m_frame1, true);
            setupSprite();
        }

        syncCone();
    }

    void update(
        float dt,
        const sf::FloatRect& playerBounds,
        bool playerCrouching,
        const std::vector<sf::FloatRect>& solids
    )
    {
        // Flying movement
        m_time += dt;

        float yOffset =
            std::sin(m_time * m_verticalSpeed) *
            m_verticalAmplitude;

        m_body.setPosition({
            m_startPos.x,
            m_startPos.y + yOffset
            });

        // Wing animation
        if (m_frame1Loaded && m_frame2Loaded)
        {
            m_animationTimer += dt;

            if (m_animationTimer >= 0.15f)
            {
                m_animationTimer = 0.f;

                m_currentFrame = 1 - m_currentFrame;

                if (m_currentFrame == 0)
                    m_sprite->setTexture(m_frame1, true);
                else
                    m_sprite->setTexture(m_frame2, true);

                setupSprite();
            }
        }

        syncCone();

        bool seeing = m_cone.canSee(
            playerBounds,
            solids
        );

        m_alert.update(dt, seeing);
    }

    void draw(
        sf::RenderWindow& window,
        const std::vector<sf::FloatRect>& solids
    )
    {
        sf::Color coneColor =
            m_alert.active()
            ? sf::Color(255, 60, 60, 110)
            : sf::Color(200, 160, 255, 80);

        window.draw(
            m_cone.buildMesh(solids, coneColor)
        );

        if (m_sprite)
        {
            m_sprite->setPosition(m_body.getPosition());
            window.draw(*m_sprite);
        }
        else
        {
            window.draw(m_body);
        }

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

    void setupSprite()
    {
        if (!m_sprite)
            return;

        sf::Vector2u sz = m_sprite->getTexture().getSize();

        if (sz.x == 0 || sz.y == 0)
            return;

        float scale = 55.f / static_cast<float>(sz.y);

        m_sprite->setScale({ scale, scale });

        m_sprite->setOrigin({
            sz.x * 0.5f,
            sz.y * 0.5f
            });
    }

    void syncCone()
    {
        m_cone.origin = m_body.getPosition();
        m_cone.facingDeg = 90.f;
    }

    sf::RectangleShape m_body;

    sf::Texture m_frame1;
    sf::Texture m_frame2;

    bool m_frame1Loaded = false;
    bool m_frame2Loaded = false;

    std::optional<sf::Sprite> m_sprite;

    int m_currentFrame = 0;
    float m_animationTimer = 0.f;

    vis::VisionCone m_cone;
    vis::AlertTimer m_alert;

    sf::Vector2f m_startPos;

    float m_time = 0.f;
    float m_verticalAmplitude = 55.f;
    float m_verticalSpeed = 2.0f;

    bool m_hitReported = false;
};
