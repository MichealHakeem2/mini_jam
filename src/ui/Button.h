#pragma once
#include <SFML/Graphics.hpp>
#include <string>

class Button {
public:
    Button(const sf::Font& font, const std::string& text, sf::Vector2f pos, sf::Vector2f size)
        : label(font, text, 28)
    {
        rect.setSize(size);
        rect.setPosition(pos);
        rect.setFillColor(sf::Color(70, 70, 120));
        label.setPosition({ pos.x + 20.f, pos.y + 8.f });
    }

    bool isClicked(const sf::Event& e, const sf::RenderWindow& w) const {
        if (const auto* m = e.getIf<sf::Event::MouseButtonPressed>()) {
            if (m->button == sf::Mouse::Button::Left) {
                sf::Vector2f pos = w.mapPixelToCoords(m->position);
                return rect.getGlobalBounds().contains(pos);
            }
        }
        return false;
    }

    void draw(sf::RenderWindow& w) {
        w.draw(rect);
        w.draw(label);
    }

private:
    sf::RectangleShape rect;
    sf::Text label;
};
