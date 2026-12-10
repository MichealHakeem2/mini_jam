
#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include <cmath>
#include <utility>
#include <optional>

class Spider
{
public:

    explicit Spider(std::vector<sf::Vector2f> points)
        : m_points(std::move(points))
    {
        m_frame1Loaded = m_frame1.loadFromFile(
            "C:/Users/Owner/Desktop/Mini Jam/mini_jam/assets/enemies/Spider copy.png"
        );

        m_frame2Loaded = m_frame2.loadFromFile(
            "C:/Users/Owner/Desktop/Mini Jam/mini_jam/assets/enemies/Spider.png"
        );

        if (m_frame1Loaded && m_frame2Loaded)
        {
            m_sprite.emplace(m_frame1);

            m_sprite->setOrigin({
                m_frame1.getSize().x / 2.f,
                m_frame1.getSize().y / 2.f
                });

            updateSpriteScale();
        }

        reset();
    }

    void reset()
    {
        m_touching = false;
        m_hitPending = false;

        m_forward = true;
        m_next = m_points.size() > 1 ? 1 : 0;

        m_animationTimer = 0.f;
        m_currentFrame = 0;

        if (!m_points.empty())
        {
            setPosition(m_points[0]);
        }

        if (m_sprite && m_frame1Loaded)
        {
            m_sprite->setTexture(m_frame1, true);
            updateSpriteScale();
        }
    }

    void update(
        float dt,
        const sf::FloatRect& playerBounds
    )
    {
        if (m_points.size() >= 2)
        {
            sf::Vector2f pos = getPosition();
            sf::Vector2f target = m_points[m_next];

            sf::Vector2f d = target - pos;

            float len = std::sqrt(
                d.x * d.x + d.y * d.y
            );

            float step = m_speed * dt;

            if (len <= step)
            {
                setPosition(target);
                advance();
            }
            else if (len > 0.f)
            {
                setPosition(pos + d / len * step);
            }

            // Animation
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

        bool touching =
            getBounds()
            .findIntersection(playerBounds).has_value();

        if (touching && !m_touching)
        {
            m_hitPending = true;
        }

        m_touching = touching;
    }

    void draw(sf::RenderWindow& window)
    {
        if (m_sprite)
            window.draw(*m_sprite);
    }

    bool consumeHit()
    {
        if (m_hitPending)
        {
            m_hitPending = false;
            return true;
        }

        return false;
    }

private:

    void advance()
    {
        if (m_forward)
        {
            if (m_next + 1 < m_points.size())
            {
                ++m_next;
            }
            else
            {
                m_forward = false;
                --m_next;
            }
        }
        else
        {
            if (m_next > 0)
            {
                --m_next;
            }
            else
            {
                m_forward = true;
                ++m_next;
            }
        }
    }

    sf::Vector2f getPosition() const
    {
        if (m_sprite)
            return m_sprite->getPosition();

        if (!m_points.empty())
            return m_points[0];

        return { 0.f, 0.f };
    }

    void setPosition(sf::Vector2f position)
    {
        if (m_sprite)
            m_sprite->setPosition(position);
    }

    sf::FloatRect getBounds() const
    {
        if (m_sprite)
            return m_sprite->getGlobalBounds();

        return sf::FloatRect();
    }

    void updateSpriteScale()
    {
        if (!m_sprite)
            return;

        sf::Vector2u size = m_sprite->getTexture().getSize();

        if (size.x == 0 || size.y == 0)
            return;

        float scaleX = 40.f / static_cast<float>(size.x);
        float scaleY = 30.f / static_cast<float>(size.y);

        m_sprite->setScale({ scaleX, scaleY });
    }

    sf::Texture m_frame1;
    sf::Texture m_frame2;

    bool m_frame1Loaded = false;
    bool m_frame2Loaded = false;

    std::optional<sf::Sprite> m_sprite;

    float m_animationTimer = 0.f;
    int m_currentFrame = 0;

    std::vector<sf::Vector2f> m_points;

    std::size_t m_next = 0;

    float m_speed = 90.f;

    bool m_forward = true;
    bool m_touching = false;
    bool m_hitPending = false;
};
