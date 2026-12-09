
#pragma once

#include <SFML/Graphics.hpp>

class HealthSystem
{
private:

    int m_maxHealth = 3;
    int m_health = 3;

public:

    void takeDamage()
    {
        if (m_health > 0)
            m_health--;
    }

    void reset()
    {
        m_health = m_maxHealth;
    }

    bool isDead() const
    {
        return m_health <= 0;
    }

    int getHealth() const
    {
        return m_health;
    }

    void draw(sf::RenderWindow& window)
    {
        for (int i = 0; i < m_maxHealth; i++)
        {
            sf::ConvexShape heart;

            heart.setPointCount(10);

            heart.setPoint(0, { 20.f, 35.f });
            heart.setPoint(1, { 0.f, 16.f });
            heart.setPoint(2, { 0.f, 9.f });
            heart.setPoint(3, { 5.f, 2.f });
            heart.setPoint(4, { 12.f, 2.f });
            heart.setPoint(5, { 20.f, 11.f });
            heart.setPoint(6, { 28.f, 2.f });
            heart.setPoint(7, { 35.f, 2.f });
            heart.setPoint(8, { 40.f, 9.f });
            heart.setPoint(9, { 40.f, 16.f });

            heart.setPosition({
                25.f + i * 50.f,
                25.f
                });

            if (i < m_health)
                heart.setFillColor(sf::Color(230, 35, 65));
            else
                heart.setFillColor(sf::Color(65, 65, 65));

            window.draw(heart);
        }
    }
};
