
#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include <optional>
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

        m_leftX = leftX;
        m_rightX = rightX;

        m_speed = 70.f;
        m_direction = 1.f;

        m_cone.range = 280.f;
        m_cone.fovDeg = 60.f;

        m_frame1Loaded = m_frame1.loadFromFile(
            "C:/Users/Owner/Desktop/Mini Jam/mini_jam/assets/enemies/Worm squish.png"
        );

        m_frame2Loaded = m_frame2.loadFromFile(
            "C:/Users/Owner/Desktop/Mini Jam/mini_jam/assets/enemies/Worm-stretch_.png"
        );

        if (m_frame1Loaded && m_frame2Loaded)
        {
            m_sprite.emplace(m_frame1);

            m_sprite->setOrigin({
                m_frame1.getSize().x / 2.f,
                m_frame1.getSize().y / 2.f
                });

            m_sprite->setPosition({
                startPos.x,
                startPos.y + 10.f
                });

            updateSpriteScale();
        }

        reset();
    }

    void reset()
    {
        m_direction = 1.f;
        m_animationTimer = 0.f;
        m_currentFrame = 0;

        if (m_sprite)
        {
            m_sprite->setTexture(m_frame1, true);

            m_sprite->setPosition({
                m_startPos.x,
                m_startPos.y + 10.f
                });

            updateSpriteScale();
        }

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
        if (!m_alert.active() && !m_alert.triggered)
        {
            float newX =
                getPosition().x +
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

            setPosition({
                newX,
                m_startPos.y + 10.f
                });

            m_animationTimer += dt;

            if (m_animationTimer >= 0.2f)
            {
                m_animationTimer = 0.f;
                m_currentFrame = 1 - m_currentFrame;

                if (m_sprite)
                {
                    if (m_currentFrame == 0)
                        m_sprite->setTexture(m_frame1, true);
                    else
                        m_sprite->setTexture(m_frame2, true);

                    updateSpriteScale();
                }
            }
        }

        syncSpriteDirection();
        syncCone();

        bool seeing = m_cone.canSee(playerBounds, solids);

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

        if (m_sprite)
            window.draw(*m_sprite);

        if (m_alert.active())
        {
            sf::Vector2f pos = getPosition();

            sf::RectangleShape background({ 45.f, 6.f });

            background.setPosition({
                pos.x - 22.f,
                pos.y - 35.f
                });

            background.setFillColor(sf::Color(40, 40, 40));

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

    sf::Vector2f getPosition() const
    {
        if (m_sprite)
            return m_sprite->getPosition();

        return {
            m_startPos.x,
            m_startPos.y + 10.f
        };
    }

    void setPosition(sf::Vector2f position)
    {
        if (m_sprite)
            m_sprite->setPosition(position);
    }

    void updateSpriteScale()
    {
        if (!m_sprite)
            return;

        sf::Vector2u size = m_sprite->getTexture().getSize();

        if (size.y == 0)
            return;

        float scale = 55.f / static_cast<float>(size.y);

        m_sprite->setScale({
            -scale * m_direction,
            scale
            });
    }

    void syncSpriteDirection()
    {
        updateSpriteScale();
    }

    void syncCone()
    {
        m_cone.origin = getPosition();

        // اتجاه الـ Vision Cone ناحية رأس الدودة
        m_cone.facingDeg =
            (m_direction > 0.f) ? 0.f : 180.f;
    }

    sf::Texture m_frame1;
    sf::Texture m_frame2;

    bool m_frame1Loaded = false;
    bool m_frame2Loaded = false;

    std::optional<sf::Sprite> m_sprite;

    float m_animationTimer = 0.f;
    int m_currentFrame = 0;

    vis::VisionCone m_cone;
    vis::AlertTimer m_alert;

    sf::Vector2f m_startPos;

    float m_leftX = 0.f;
    float m_rightX = 0.f;

    float m_speed = 70.f;
    float m_direction = 1.f;
};
