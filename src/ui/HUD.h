#pragma once
#include <SFML/Graphics.hpp>
#include <string>
#include "../core/GameState.h"
#include "../core/AssetManager.h"

class HUD {
public:
    HUD(const sf::Font& f) : font(f) {}

    void draw(
        sf::RenderWindow& w,
        const GameState& s,
        const std::string& prompt,
        bool isStealth = false,
        const std::string& extraInfo = "")
    {
        for (int i = 0; i < 7; i++) {
            sf::RectangleShape slot({ 42.f, 42.f });
            slot.setPosition({ 945.f + i * 46.f, 8.f });
            slot.setFillColor(s.ingredients[i] ? sf::Color::Yellow : sf::Color(40, 40, 40));
            slot.setOutlineThickness(2.f);
            slot.setOutlineColor(sf::Color::White);
            w.draw(slot);
        }
        if (const sf::Texture* barTex = AssetManager::get("assets/ui/in game/health bar.png")) {
            sf::Sprite bar(*barTex);
            bar.setPosition({ 880.f, 55.f });
            bar.setScale({ 300.f / 432.f, 90.f / 131.f });
            w.draw(bar);
        }

        if (const sf::Texture* heartTex = AssetManager::get("assets/ui/in game/healthhbarheart.png")) {
            for (int i = 0; i < s.hearts; i++) {
                sf::Sprite heart(*heartTex);
                heart.setPosition({ 895.f + i * 38.f, 68.f });
                heart.setScale({ 30.f / 44.f, 27.f / 39.f });
                w.draw(heart);
            }
        }
        else {
            for (int i = 0; i < s.hearts; i++) {
                sf::RectangleShape heart({ 24.f, 24.f });
                heart.setPosition({ 900.f + i * 34.f, 80.f });
                heart.setFillColor(sf::Color::Red);
                w.draw(heart);
            }
        }

        sf::RectangleShape stealthBox({ 145.f, 30.f });
        stealthBox.setPosition({ 730.f, 16.f });
        stealthBox.setFillColor(isStealth ? sf::Color(35, 110, 150) : sf::Color(45, 45, 55));
        stealthBox.setOutlineThickness(2.f);
        stealthBox.setOutlineColor(isStealth ? sf::Color::Cyan : sf::Color(120, 120, 130));
        w.draw(stealthBox);

        sf::Text stealthText(font, isStealth ? "STEALTH: ON" : "STEALTH: OFF", 16);
        stealthText.setFillColor(isStealth ? sf::Color::Cyan : sf::Color(180, 180, 190));
        stealthText.setPosition({ 740.f, 21.f });
        w.draw(stealthText);

        if (!extraInfo.empty()) {
            sf::Text extraText(font, extraInfo, 18);
            extraText.setFillColor(sf::Color(255, 210, 120));
            extraText.setPosition({ 560.f, 84.f });
            w.draw(extraText);
        }

        if (s.bookOpened) {
            std::string list = "Recipe: ";
            for (int i = 0; i < 7; i++) {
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
            sf::RectangleShape box({ 520.f, 44.f });
            box.setPosition({ 380.f, 650.f });
            box.setFillColor(sf::Color(15, 15, 25, 210));
            box.setOutlineThickness(2.f);
            box.setOutlineColor(sf::Color::White);
            w.draw(box);

            sf::Text t(font, prompt, 22);
            t.setPosition({ 400.f, 658.f });
            w.draw(t);
        }
    }

private:
    const sf::Font& font;
};
