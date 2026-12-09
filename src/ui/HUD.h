#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include "../core/GameState.h"

class HUD {
public:
    HUD(const sf::Font& f) : font(f) {}

    void draw(sf::RenderWindow& w, const GameState& s, const std::string& prompt) {
        for (int i = 0; i < 4; i++) {
            sf::RectangleShape slot({ 50.f, 50.f });
            slot.setPosition({ 900.f + i * 60.f, 16.f });
            slot.setFillColor(s.ingredients[i] ? sf::Color::Yellow : sf::Color(40, 40, 40));
            slot.setOutlineThickness(2.f);
            slot.setOutlineColor(sf::Color::White);
            w.draw(slot);
        }
        for (int i = 0; i < s.hearts; i++) {
            sf::RectangleShape heart({ 24.f, 24.f });
            heart.setPosition({ 900.f + i * 34.f, 80.f });
            heart.setFillColor(sf::Color::Red);
            w.draw(heart);
        }
        if (s.bookOpened) {
            std::string list = "Recipe: ";
            for (int i = 0; i < 4; i++) {
                if (i > 0) list += " | ";
                list += s.ingredients[i] ? "[x] " : "[ ] ";
                list += ingredientNames[i];
            }
            sf::Text listText(font, list, 16);
            listText.setFillColor(sf::Color(240, 225, 175));
            listText.setPosition({ 20.f, 92.f });
            w.draw(listText);
        }
        if (!prompt.empty()) {
            sf::RectangleShape box({ 440.f, 44.f });
            box.setPosition({ 420.f, 650.f });
            box.setFillColor(sf::Color(15, 15, 25, 210));
            box.setOutlineThickness(2.f);
            box.setOutlineColor(sf::Color::White);
            w.draw(box);

            sf::Text t(font, prompt, 24);
            t.setPosition({ 440.f, 657.f });
            w.draw(t);
        }
    }

private:
    const sf::Font& font;
};
