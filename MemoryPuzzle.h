#pragma once

#include <SFML/Graphics.hpp>
#include <array>
#include <random>
#include <string>
#include <algorithm>
#include <cmath>

#include "src/puzzle/Puzzle.h"

// Memory match puzzle: 7 ingredients x 2 = 14 cards.
// Use it from Room.h as spot code 6.
class MemoryPuzzle : public Puzzle
{
public:
    static constexpr int TYPES = 7;
    static constexpr int CARDS = TYPES * 2;
    static constexpr int COLS = 7;
    static constexpr int ROWS = 2;

    explicit MemoryPuzzle(const sf::Font& font)
        : m_font(font), m_rng(std::random_device{}())
    {
        static const char* kFiles[TYPES] = {
            "aloevera", "crow skull", "eye", "finger",
            "horn", "rosemary", "slime"
        };

        for (int i = 0; i < TYPES; ++i)
        {
            m_hasTex[i] = m_tex[i].loadFromFile(
                std::string("assets/props/collectables/") + kFiles[i] + ".png");

            if (m_hasTex[i])
                m_tex[i].setSmooth(true);
        }

        resetGame();
    }

    // ===== Puzzle interface (same as the other puzzles) =====

    void handleEvent(const sf::Event& e, const sf::RenderWindow& w) override
    {
        if (const auto* m = e.getIf<sf::Event::MouseMoved>())
            m_mouse = w.mapPixelToCoords(m->position);

        if (const auto* k = e.getIf<sf::Event::KeyPressed>())
        {
            if (k->code == sf::Keyboard::Key::Escape)
                m_closed = true;
        }

        if (const auto* b = e.getIf<sf::Event::MouseButtonPressed>())
        {
            if (b->button != sf::Mouse::Button::Left)
                return;

            sf::Vector2f p = w.mapPixelToCoords(b->position);
            m_mouse = p;

            // Close button
            if (p.x >= kClosePos.x && p.x <= kClosePos.x + kCloseSize &&
                p.y >= kClosePos.y && p.y <= kClosePos.y + kCloseSize)
            {
                m_closed = true;
                return;
            }

            if (m_phase != Phase::Idle)
                return;

            int idx = cardAt(p);
            if (idx < 0 || m_cards[idx].matched || m_cards[idx].faceUp)
                return;

            m_cards[idx].faceUp = true;

            if (m_first < 0)
            {
                m_first = idx;
            }
            else
            {
                m_second = idx;
                m_isMatch = (m_cards[m_first].type == m_cards[m_second].type);

                if (!m_isMatch) m_mistakes++;

                m_phase = Phase::Resolving;
                m_timer = m_isMatch ? 0.5f : 0.9f;
            }
        }
    }

    void update(float dt) override
    {
        if (m_timer > 0.f) m_timer -= dt;

        // Flip animation
        for (auto& c : m_cards)
        {
            float target = (c.faceUp || c.matched) ? 1.f : 0.f;
            float step = kFlipSpeed * dt;
            if (c.flip < target) c.flip = std::min(target, c.flip + step);
            else if (c.flip > target) c.flip = std::max(target, c.flip - step);
        }

        switch (m_phase)
        {
        case Phase::Preview:
            if (m_timer <= 0.f)
            {
                for (auto& c : m_cards) c.faceUp = false;
                m_phase = Phase::Idle;
            }
            break;

        case Phase::Idle:
            break;

        case Phase::Resolving:
            if (m_timer <= 0.f)
            {
                if (m_isMatch)
                {
                    m_cards[m_first].matched = true;
                    m_cards[m_second].matched = true;
                    m_pairs++;
                }
                else
                {
                    m_cards[m_first].faceUp = false;
                    m_cards[m_second].faceUp = false;
                }

                m_first = m_second = -1;

                if (m_pairs >= TYPES)
                {
                    m_solved = true;       // Room collects the ingredient now
                    m_phase = Phase::Won;
                    m_timer = 1.3f;
                }
                else if (m_mistakes >= kMaxMistakes)
                {
                    m_phase = Phase::Lost;
                    m_timer = 1.8f;
                }
                else
                {
                    m_phase = Phase::Idle;
                }
            }
            break;

        case Phase::Lost:
            if (m_timer <= 0.f) resetGame();
            break;

        case Phase::Won:
            if (m_timer <= 0.f) m_closed = true;   // closes itself after winning
            break;
        }
    }

    void draw(sf::RenderWindow& w) override
    {
        sf::Vector2f view = w.getView().getSize();

        const float boardW = COLS * kCardW + (COLS - 1) * kGap;
        const float boardH = ROWS * kCardH + (ROWS - 1) * kGap;
        m_origin = { (view.x - boardW) * 0.5f, (view.y - boardH) * 0.5f + 20.f };

        // Dark overlay
        sf::RectangleShape overlay(view);
        overlay.setPosition(w.getView().getCenter() - view * 0.5f);
        overlay.setFillColor(sf::Color(10, 5, 20, 235));
        w.draw(overlay);

        drawCenteredText(w, "Match the ingredients!", 38, { view.x / 2.f, 55.f },
            sf::Color(200, 255, 210));

        // Close button
        {
            sf::RectangleShape btn({ kCloseSize, kCloseSize });
            btn.setPosition(kClosePos);
            bool hover = m_mouse.x >= kClosePos.x && m_mouse.x <= kClosePos.x + kCloseSize &&
                m_mouse.y >= kClosePos.y && m_mouse.y <= kClosePos.y + kCloseSize;
            btn.setFillColor(hover ? sf::Color(140, 50, 60) : sf::Color(90, 35, 50));
            btn.setOutlineThickness(3.f);
            btn.setOutlineColor(sf::Color(230, 140, 150));
            w.draw(btn);
            drawCenteredText(w, "X", 30,
                { kClosePos.x + kCloseSize / 2.f, kClosePos.y + kCloseSize / 2.f },
                sf::Color::White);
        }

        // Status row above the board
        int mistakesLeft = kMaxMistakes - m_mistakes;
        drawCenteredText(w,
            "Pairs: " + std::to_string(m_pairs) + "/" + std::to_string(TYPES),
            28, { m_origin.x + 150.f, m_origin.y - 45.f },
            sf::Color(170, 235, 195));

        drawCenteredText(w,
            "Mistakes left: " + std::to_string(mistakesLeft),
            28, { m_origin.x + boardW - 170.f, m_origin.y - 45.f },
            mistakesLeft <= 2 ? sf::Color(255, 110, 110) : sf::Color(255, 230, 130));

        int hover = (m_phase == Phase::Idle) ? cardAt(m_mouse) : -1;

        // Cards
        const float pi = 3.14159265f;
        for (int i = 0; i < CARDS; ++i)
        {
            const Card& c = m_cards[i];

            sf::Vector2f center{
                m_origin.x + (i % COLS) * (kCardW + kGap) + kCardW / 2.f,
                m_origin.y + (i / COLS) * (kCardH + kGap) + kCardH / 2.f
            };

            float sx = std::abs(std::cos(c.flip * pi));
            bool face = c.flip >= 0.5f;

            sf::RectangleShape card({ kCardW * sx, kCardH });
            card.setOrigin({ kCardW * sx / 2.f, kCardH / 2.f });
            card.setPosition(center);
            card.setOutlineThickness(3.f);

            if (face)
            {
                if (c.matched)
                {
                    card.setFillColor(sf::Color(35, 80, 55));
                    card.setOutlineColor(sf::Color(120, 255, 160));
                }
                else
                {
                    card.setFillColor(sf::Color(75, 50, 105));
                    card.setOutlineColor(sf::Color(255, 220, 120));
                }
            }
            else
            {
                card.setFillColor(i == hover ? sf::Color(85, 55, 120)
                    : sf::Color(55, 35, 85));
                card.setOutlineColor(i == hover ? sf::Color(200, 170, 240)
                    : sf::Color(110, 85, 140));
            }

            w.draw(card);

            if (face)
                drawIcon(w, c.type, center, kCardW - 24.f, sx);
            else if (sx > 0.85f)
                drawCenteredText(w, "?", 48, center, sf::Color(150, 120, 190));
        }

        std::string hint = (m_phase == Phase::Preview)
            ? "Memorize the ingredients!"
            : "Click two cards to flip them and find the matching pairs";
        drawCenteredText(w, hint, 22,
            { view.x / 2.f, m_origin.y + boardH + 55.f },
            (m_phase == Phase::Preview) ? sf::Color(255, 230, 130)
            : sf::Color(230, 215, 250));

        if (m_phase == Phase::Won)
            drawBanner(w, "Ingredient collected!", sf::Color(120, 255, 160));
        else if (m_phase == Phase::Lost)
            drawBanner(w, "Too many mistakes! Try again...", sf::Color(255, 110, 110));
    }

    bool isSolved() const override { return m_solved; }
    bool isClosed() const override { return m_closed; }

private:
    enum class Phase { Preview, Idle, Resolving, Lost, Won };

    struct Card
    {
        int type = 0;
        bool faceUp = false;
        bool matched = false;
        float flip = 0.f;   // 0 = back, 1 = face
    };

    // ===== Difficulty =====
    static constexpr int kMaxMistakes = 8;       // wrong pairs allowed
    static constexpr float kPreviewTime = 2.5f;  // seconds all cards are shown at start

    static constexpr float kCardW = 120.f;
    static constexpr float kCardH = 160.f;
    static constexpr float kGap = 16.f;
    static constexpr float kFlipSpeed = 6.f;

    static constexpr float kCloseSize = 56.f;
    inline static const sf::Vector2f kClosePos{ 1190.f, 25.f };

    const sf::Font& m_font;
    std::mt19937 m_rng;

    std::array<sf::Texture, TYPES> m_tex;
    std::array<bool, TYPES> m_hasTex{};

    std::array<Card, CARDS> m_cards;

    Phase m_phase = Phase::Preview;
    float m_timer = 0.f;

    int m_first = -1, m_second = -1;
    bool m_isMatch = false;
    int m_pairs = 0;
    int m_mistakes = 0;

    bool m_solved = false;
    bool m_closed = false;

    sf::Vector2f m_mouse{ 0.f, 0.f };
    sf::Vector2f m_origin{ 172.f, 200.f };

    void resetGame()
    {
        std::array<int, CARDS> types;
        for (int i = 0; i < CARDS; ++i) types[i] = i / 2;
        std::shuffle(types.begin(), types.end(), m_rng);

        for (int i = 0; i < CARDS; ++i)
        {
            m_cards[i] = Card{};
            m_cards[i].type = types[i];
            m_cards[i].faceUp = true;   // shown during the preview
        }

        m_first = m_second = -1;
        m_isMatch = false;
        m_pairs = 0;
        m_mistakes = 0;

        m_phase = Phase::Preview;
        m_timer = kPreviewTime;
    }

    int cardAt(sf::Vector2f pos) const
    {
        for (int i = 0; i < CARDS; ++i)
        {
            float x = m_origin.x + (i % COLS) * (kCardW + kGap);
            float y = m_origin.y + (i / COLS) * (kCardH + kGap);

            if (pos.x >= x && pos.x <= x + kCardW &&
                pos.y >= y && pos.y <= y + kCardH)
                return i;
        }
        return -1;
    }

    void drawIcon(sf::RenderWindow& w, int type, sf::Vector2f center,
        float size, float xScale)
    {
        if (m_hasTex[type])
        {
            sf::Sprite s(m_tex[type]);
            sf::Vector2u ts = m_tex[type].getSize();
            float scale = size / static_cast<float>(std::max(ts.x, ts.y));
            s.setOrigin({ ts.x * 0.5f, ts.y * 0.5f });
            s.setScale({ scale * xScale, scale });
            s.setPosition(center);
            w.draw(s);
            return;
        }

        static const sf::Color colors[TYPES] = {
            sf::Color(60, 200, 170), sf::Color(230, 230, 240), sf::Color(250, 120, 140),
            sf::Color(150, 140, 160), sf::Color(150, 40, 70), sf::Color(90, 160, 110),
            sf::Color(70, 150, 140)
        };
        sf::CircleShape circle(size * 0.4f);
        circle.setOrigin({ size * 0.4f, size * 0.4f });
        circle.setScale({ xScale, 1.f });
        circle.setPosition(center);
        circle.setFillColor(colors[type]);
        w.draw(circle);
    }

    void drawCenteredText(sf::RenderWindow& w, const std::string& str, unsigned size,
        sf::Vector2f center, sf::Color color)
    {
        sf::Text t(m_font, str, size);
        t.setFillColor(color);
        t.setOutlineColor(sf::Color(10, 5, 20));
        t.setOutlineThickness(std::max(2.f, size / 12.f));

        sf::FloatRect b = t.getLocalBounds();
        t.setOrigin({ b.position.x + b.size.x / 2.f, b.position.y + b.size.y / 2.f });
        t.setPosition(center);
        w.draw(t);
    }

    void drawBanner(sf::RenderWindow& w, const std::string& msg, sf::Color color)
    {
        const float boardW = COLS * kCardW + (COLS - 1) * kGap;
        const float boardH = ROWS * kCardH + (ROWS - 1) * kGap;
        sf::Vector2f center{ m_origin.x + boardW / 2.f, m_origin.y + boardH / 2.f };

        sf::RectangleShape bg({ boardW, 90.f });
        bg.setOrigin({ boardW / 2.f, 45.f });
        bg.setPosition(center);
        bg.setFillColor(sf::Color(20, 10, 30, 240));
        bg.setOutlineThickness(3.f);
        bg.setOutlineColor(color);
        w.draw(bg);

        drawCenteredText(w, msg, 36, center, color);
    }
};