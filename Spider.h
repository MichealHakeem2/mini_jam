
#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include <cmath>
#include <utility>

class Spider
{
public:

    explicit Spider(std::vector<sf::Vector2f> points)
        : m_points(std::move(points))
    {
        m_body.setSize({ 30.f, 20.f });
        m_body.setOrigin({ 15.f, 10.f });
        m_body.setFillColor(sf::Color(40, 40, 40));

        reset();
    }

    void reset()
    {
        m_touching = false;
        m_hitPending = false;

        m_forward = true;

        m_next = m_points.size() > 1 ? 1 : 0;

        if (!m_points.empty())
            m_body.setPosition(m_points[0]);
    }

    void update(
        float dt,
        const sf::FloatRect& playerBounds
    )
    {
        if (m_points.size() >= 2)
        {
            sf::Vector2f pos = m_body.getPosition();
            sf::Vector2f target = m_points[m_next];

            sf::Vector2f d = target - pos;

            float len = std::sqrt(
                d.x * d.x + d.y * d.y
            );

            float step = m_speed * dt;

            if (len <= step)
            {
                m_body.setPosition(target);
                advance();
            }
            else if (len > 0.f)
            {
                m_body.move(d / len * step);
            }
        }

        bool touching =
            m_body.getGlobalBounds()
            .findIntersection(playerBounds).has_value();

        if (touching && !m_touching)
        {
            m_hitPending = true;
        }

        m_touching = touching;
    }

    void draw(sf::RenderWindow& window)
    {
        window.draw(m_body);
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

    sf::RectangleShape m_body;

    std::vector<sf::Vector2f> m_points;

    std::size_t m_next = 0;

    float m_speed = 90.f;

    bool m_forward = true;
    bool m_touching = false;
    bool m_hitPending = false;
};
