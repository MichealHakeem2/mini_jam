
#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include <cmath>

class Button {
public:
    Button(const sf::Font& font, const std::string& text,
        sf::Vector2f pos, sf::Vector2f size)
        : label(font, text, 28)
    {
        rect.setSize(size);
        rect.setPosition(pos);
        rect.setFillColor(sf::Color(48, 25, 85));
        rect.setOutlineThickness(2.f);
        rect.setOutlineColor(sf::Color(205, 165, 90));

        // Center the text
        label.setFillColor(sf::Color(255, 230, 180));

        sf::FloatRect textBounds = label.getLocalBounds();
        label.setOrigin({
            textBounds.position.x + textBounds.size.x / 2.f,
            textBounds.position.y + textBounds.size.y / 2.f
            });

        label.setPosition({
            pos.x + size.x / 2.f,
            pos.y + size.y / 2.f
            });

        // Soft glow behind the button
        glow.setSize(size);
        glow.setPosition(pos);
        glow.setFillColor(sf::Color(150, 90, 220, 35));
        glow.setOutlineThickness(5.f);
        glow.setOutlineColor(sf::Color(170, 100, 255, 65));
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

    void update(const sf::RenderWindow& w) {
        sf::Vector2i mousePixel = sf::Mouse::getPosition(w);
        sf::Vector2f mousePos = w.mapPixelToCoords(mousePixel);

        bool hovered = rect.getGlobalBounds().contains(mousePos);

        if (hovered) {
            rect.setFillColor(sf::Color(95, 48, 145));
            rect.setOutlineColor(sf::Color(255, 215, 130));
            label.setFillColor(sf::Color::White);
            glow.setOutlineColor(sf::Color(200, 140, 255, 150));
        }
        else {
            rect.setFillColor(sf::Color(48, 25, 85));
            rect.setOutlineColor(sf::Color(205, 165, 90));
            label.setFillColor(sf::Color(255, 230, 180));
            glow.setOutlineColor(sf::Color(170, 100, 255, 65));
        }
    }

    void draw(sf::RenderWindow& w) {
        w.draw(glow);
        w.draw(rect);
        w.draw(label);
    }

private:
    sf::RectangleShape rect;
    sf::RectangleShape glow;
    sf::Text label;
};
