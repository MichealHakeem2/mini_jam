#pragma once

#include <vector>

#include <SFML/Graphics.hpp>

class PushableBox {
public:
    PushableBox(float x, float y, float width, float height)
    {
        shape.setSize({ width, height });
        shape.setPosition({ x, y });
        shape.setFillColor(sf::Color(150, 105, 60, 235));
        shape.setOutlineThickness(2.f);
        shape.setOutlineColor(sf::Color(75, 48, 26));
    }

    sf::FloatRect getBounds() const
    {
        return sf::FloatRect(shape.getPosition(), shape.getSize());
    }

    void setTexture(const sf::Texture* t)
    {
        tex = t;
    }

    void draw(sf::RenderWindow& window) const
    {
        if (tex != nullptr)
        {
            sf::Sprite s(*tex);
            sf::FloatRect b = getBounds();
            sf::Vector2u ts = tex->getSize();
            s.setPosition(b.position);
            s.setScale({
                b.size.x / static_cast<float>(ts.x),
                b.size.y / static_cast<float>(ts.y)
            });
            window.draw(s);
            return;
        }

        window.draw(shape);

        sf::FloatRect b = getBounds();

        sf::RectangleShape plank({ b.size.x - 12.f, 2.f });
        plank.setFillColor(sf::Color(105, 68, 36, 220));

        plank.setPosition({ b.position.x + 6.f, b.position.y + b.size.y * 0.34f });
        window.draw(plank);

        plank.setPosition({ b.position.x + 6.f, b.position.y + b.size.y * 0.68f });
        window.draw(plank);

        sf::RectangleShape lip({ b.size.x - 4.f, 3.f });
        lip.setPosition({ b.position.x + 2.f, b.position.y + 1.f });
        lip.setFillColor(sf::Color(205, 165, 105, 200));
        window.draw(lip);
    }

    void moveBox(float dx,
        const std::vector<sf::FloatRect>& staticSolids,
        const std::vector<PushableBox>& others,
        float roomWidth)
    {
        if (dx == 0.f)
            return;

        sf::FloatRect me = getBounds();
        float allowed = dx;

        if (dx > 0.f)
        {
            float wall = roomWidth - (me.position.x + me.size.x);

            if (wall < allowed)
                allowed = wall;
        }
        else
        {
            float wall = -me.position.x;

            if (wall > allowed)
                allowed = wall;
        }

        for (int i = 0; i < static_cast<int>(staticSolids.size()); i++)
            allowed = limit(staticSolids[i], dx, allowed);

        for (int i = 0; i < static_cast<int>(others.size()); i++)
        {
            if (&others[i] == this)
                continue;

            allowed = limit(others[i].getBounds(), dx, allowed);
        }

        if (allowed > -0.001f && allowed < 0.001f)
            return;

        shape.move({ allowed, 0.f });
    }

private:
    float limit(const sf::FloatRect& other, float dx, float allowed) const
    {
        sf::FloatRect me = getBounds();

        float top = me.position.y;
        float bottom = me.position.y + me.size.y;

        if (other.position.y > top)
            top = other.position.y;

        if (other.position.y + other.size.y < bottom)
            bottom = other.position.y + other.size.y;

        if (bottom <= top + 0.5f)
            return allowed;

        if (dx > 0.f)
        {
            float gap = other.position.x - (me.position.x + me.size.x);

            if (gap >= -0.5f && gap < allowed)
            {
                allowed = gap;

                if (allowed < 0.f)
                    allowed = 0.f;
            }
        }
        else
        {
            float gap = (other.position.x + other.size.x) - me.position.x;

            if (gap <= 0.5f && gap > allowed)
                allowed = gap;
        }

        return allowed;
    }

    sf::RectangleShape shape;
    const sf::Texture* tex = nullptr;
};
