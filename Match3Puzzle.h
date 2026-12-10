#pragma once
#include <SFML/Graphics.hpp>
#include <array>
#include <random>
#include <string>
#include <algorithm>
#include <cmath>
#include <cstdint>

class Match3Puzzle
{
public:
    static constexpr int N = 8;        
    static constexpr int TYPES = 7;    

    explicit Match3Puzzle(const sf::Font& font)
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


    bool isSolved() const { return m_phase == Phase::Won && m_timer <= 0.f; }

    void update(float dt, const sf::RenderWindow& window)
    {
        if (m_timer > 0.f) m_timer -= dt;
        if (m_flash > 0.f) m_flash -= dt;

        bool down = sf::Mouse::isButtonPressed(sf::Mouse::Button::Left);
        bool clicked = down && !m_prevDown;
        m_prevDown = down;

        switch (m_phase)
        {
        case Phase::Idle:
            if (clicked)
                onClick(window.mapPixelToCoords(sf::Mouse::getPosition(window)));
            break;

        case Phase::Clearing:
            if (m_timer <= 0.f)
            {
                clearMatches();
                m_phase = Phase::Falling;
                m_timer = kStep;
            }
            break;

        case Phase::Falling:
            if (m_timer <= 0.f)
            {
                applyGravity();
                if (anyMatches())
                {
                    m_phase = Phase::Clearing;   
                    m_timer = kStep;
                }
                else
                {
                    settle();
                }
            }
            break;

        case Phase::Lost:
            if (m_timer <= 0.f) resetGame();
            break;

        case Phase::Won:
            break;
        }
    }

    void draw(sf::RenderWindow& w)
    {
        sf::Vector2f view = w.getView().getSize();
        m_origin = { (view.x - N * kCell) * 0.5f, 110.f };

        const float boardW = N * kCell;
        const float sideW = std::max(200.f, m_origin.x - 60.f);


        sf::RectangleShape overlay(view);
        overlay.setPosition(w.getView().getCenter() - view * 0.5f);
        overlay.setFillColor(sf::Color(10, 5, 20, 235));
        w.draw(overlay);

    
        drawCenteredText(w, "Brew the potion!", 38, { view.x / 2.f, 38.f },
            sf::Color(200, 255, 210));

  
        {
            sf::Vector2f pos{ 30.f, m_origin.y };
            drawPanel(w, pos, { sideW, 170.f });

            drawCenteredText(w, "MOVES LEFT", 24,
                { pos.x + sideW / 2.f, pos.y + 35.f },
                sf::Color(230, 215, 250));

            drawCenteredText(w, std::to_string(m_moves), 72,
                { pos.x + sideW / 2.f, pos.y + 105.f },
                m_moves <= 5 ? sf::Color(255, 110, 110)
                : sf::Color(255, 230, 130));
        }


        {
            sf::Vector2f pos{ m_origin.x + boardW + 30.f, m_origin.y };
            drawPanel(w, pos, { sideW, 250.f });

            float cx = pos.x + sideW / 2.f;

            drawCenteredText(w, "HOW TO PLAY", 24, { cx, pos.y + 35.f },
                sf::Color(230, 215, 250));

            sf::Color txt(255, 255, 255);
            drawCenteredText(w, "1. Click an ingredient", 20, { cx, pos.y + 85.f }, txt);
            drawCenteredText(w, "2. Click a neighbour", 20, { cx, pos.y + 120.f }, txt);
            drawCenteredText(w, "    to swap them", 20, { cx, pos.y + 148.f }, txt);
            drawCenteredText(w, "3. Line up 3 or more", 20, { cx, pos.y + 183.f }, txt);
            drawCenteredText(w,
                "4. Collect " + std::to_string(kGoal) + " of each",
                20, { cx, pos.y + 218.f }, sf::Color(170, 235, 195));
        }

        sf::RectangleShape panel({ boardW + 12.f, boardW + 12.f });
        panel.setPosition({ m_origin.x - 6.f, m_origin.y - 6.f });
        panel.setFillColor(sf::Color(40, 25, 60));
        panel.setOutlineThickness(3.f);
        panel.setOutlineColor(sf::Color(170, 235, 195));
        w.draw(panel);

 
        int hoverR = -1, hoverC = -1;
        if (m_phase == Phase::Idle)
        {
            sf::Vector2f mp =
                w.mapPixelToCoords(sf::Mouse::getPosition(w));

            int c = static_cast<int>(std::floor((mp.x - m_origin.x) / kCell));
            int r = static_cast<int>(std::floor((mp.y - m_origin.y) / kCell));

            if (r >= 0 && r < N && c >= 0 && c < N)
            {
                hoverR = r;
                hoverC = c;
            }
        }

        for (int r = 0; r < N; ++r)
        {
            for (int c = 0; c < N; ++c)
            {
                sf::Vector2f p = cellPos(r, c);

                sf::RectangleShape cell({ kCell - 4.f, kCell - 4.f });
                cell.setPosition({ p.x + 2.f, p.y + 2.f });

                bool hovered = (r == hoverR && c == hoverC);
                cell.setFillColor(
                    hovered ? sf::Color(100, 70, 135)
                    : sf::Color(65, 40, 90));

                if (r == m_selR && c == m_selC)
                {
                    cell.setFillColor(sf::Color(110, 85, 50));
                    cell.setOutlineThickness(3.f);
                    cell.setOutlineColor(sf::Color(255, 220, 120));
                }
                else if (m_flash > 0.f && ((r == m_badR1 && c == m_badC1) ||
                    (r == m_badR2 && c == m_badC2)))
                {
                    cell.setOutlineThickness(3.f);
                    cell.setOutlineColor(sf::Color(255, 70, 70));
                }
                else if (hovered)
                {
                    cell.setOutlineThickness(2.f);
                    cell.setOutlineColor(sf::Color(200, 170, 240));
                }

                w.draw(cell);

                int t = m_grid[r][c];
                if (t >= 0)
                    drawIcon(w, t, { p.x + kCell / 2.f, p.y + kCell / 2.f }, kCell - 8.f);
            }
        }


        float startX = view.x / 2.f - (TYPES - 1) * 60.f;
        float iconY = m_origin.y + boardW + 40.f;

        for (int i = 0; i < TYPES; ++i)
        {
            float cx = startX + i * 120.f;

            int got = std::min(m_collected[i], kGoal);
            bool done = got >= kGoal;

            sf::RectangleShape card({ 100.f, 82.f });
            card.setOrigin({ 50.f, 28.f });
            card.setPosition({ cx, iconY });
            card.setFillColor(done ? sf::Color(35, 80, 55, 230)
                : sf::Color(40, 25, 60, 230));
            card.setOutlineThickness(2.f);
            card.setOutlineColor(done ? sf::Color(120, 255, 160)
                : sf::Color(110, 85, 140));
            w.draw(card);

            drawIcon(w, i, { cx, iconY }, 44.f);

            drawCenteredText(w,
                std::to_string(got) + "/" + std::to_string(kGoal),
                22, { cx, iconY + 40.f },
                done ? sf::Color(120, 255, 160) : sf::Color::White);
        }


        if (m_phase == Phase::Won)
            drawBanner(w, "Potion complete!", sf::Color(120, 255, 160));
        else if (m_phase == Phase::Lost)
            drawBanner(w, "Out of moves! Try again...", sf::Color(255, 110, 110));
    }

private:
    enum class Phase { Idle, Clearing, Falling, Lost, Won };
    using Marks = std::array<std::array<bool, N>, N>;

    static constexpr int kGoal = 5;      
    static constexpr int kMoves = 25;    
    static constexpr float kStep = 0.22f; 
    static constexpr float kCell = 62.f;  

    const sf::Font& m_font;
    std::mt19937 m_rng;

    std::array<sf::Texture, TYPES> m_tex;
    std::array<bool, TYPES> m_hasTex{};

    std::array<std::array<int, N>, N> m_grid{};
    std::array<int, TYPES> m_collected{};

    Phase m_phase = Phase::Idle;
    float m_timer = 0.f;
    int m_moves = kMoves;

    int m_selR = -1, m_selC = -1;
    int m_badR1 = -1, m_badC1 = -1, m_badR2 = -1, m_badC2 = -1;
    float m_flash = 0.f;
    bool m_prevDown = true;   

    sf::Vector2f m_origin{ 392.f, 110.f };



    int randomType() { return std::uniform_int_distribution<int>(0, TYPES - 1)(m_rng); }

    void resetGame()
    {
        m_moves = kMoves;
        m_collected.fill(0);
        m_selR = m_selC = -1;
        m_phase = Phase::Idle;
        m_timer = 0.f;
        fillBoard();
    }


    void fillBoard()
    {
        do
        {
            for (int r = 0; r < N; ++r)
                for (int c = 0; c < N; ++c)
                {
                    int t;
                    do
                    {
                        t = randomType();
                    } while ((c >= 2 && m_grid[r][c - 1] == t && m_grid[r][c - 2] == t) ||
                        (r >= 2 && m_grid[r - 1][c] == t && m_grid[r - 2][c] == t));
                    m_grid[r][c] = t;
                }
        } while (!hasPossibleMove());
    }

    bool findMatches(Marks& mark) const
    {
        for (auto& row : mark) row.fill(false);
        bool any = false;

  
        for (int r = 0; r < N; ++r)
        {
            int c = 0;
            while (c < N)
            {
                int t = m_grid[r][c];
                int len = 1;
                while (c + len < N && t >= 0 && m_grid[r][c + len] == t) len++;
                if (t >= 0 && len >= 3)
                {
                    for (int k = 0; k < len; ++k) mark[r][c + k] = true;
                    any = true;
                }
                c += len;
            }
        }

        for (int c = 0; c < N; ++c)
        {
            int r = 0;
            while (r < N)
            {
                int t = m_grid[r][c];
                int len = 1;
                while (r + len < N && t >= 0 && m_grid[r + len][c] == t) len++;
                if (t >= 0 && len >= 3)
                {
                    for (int k = 0; k < len; ++k) mark[r + k][c] = true;
                    any = true;
                }
                r += len;
            }
        }

        return any;
    }

    bool anyMatches() const
    {
        Marks m;
        return findMatches(m);
    }

    bool hasPossibleMove()
    {
        for (int r = 0; r < N; ++r)
            for (int c = 0; c < N; ++c)
            {
                if (c + 1 < N)
                {
                    std::swap(m_grid[r][c], m_grid[r][c + 1]);
                    bool ok = anyMatches();
                    std::swap(m_grid[r][c], m_grid[r][c + 1]);
                    if (ok) return true;
                }
                if (r + 1 < N)
                {
                    std::swap(m_grid[r][c], m_grid[r + 1][c]);
                    bool ok = anyMatches();
                    std::swap(m_grid[r][c], m_grid[r + 1][c]);
                    if (ok) return true;
                }
            }
        return false;
    }

    void clearMatches()
    {
        Marks m;
        findMatches(m);
        for (int r = 0; r < N; ++r)
            for (int c = 0; c < N; ++c)
                if (m[r][c])
                {
                    m_collected[m_grid[r][c]]++;
                    m_grid[r][c] = -1;
                }
    }

    void applyGravity()
    {
        for (int c = 0; c < N; ++c)
        {
            int write = N - 1;
            for (int r = N - 1; r >= 0; --r)
            {
                if (m_grid[r][c] >= 0)
                {
                    m_grid[write][c] = m_grid[r][c];
                    if (write != r) m_grid[r][c] = -1;
                    write--;
                }
            }
            for (int r = write; r >= 0; --r)
                m_grid[r][c] = randomType();
        }
    }

    bool allCollected() const
    {
        for (int v : m_collected)
            if (v < kGoal) return false;
        return true;
    }

    void settle()
    {
        if (allCollected())
        {
            m_phase = Phase::Won;
            m_timer = 1.3f;
        }
        else if (m_moves <= 0)
        {
            m_phase = Phase::Lost;
            m_timer = 1.8f;
        }
        else
        {
            if (!hasPossibleMove()) fillBoard();   
            m_phase = Phase::Idle;
        }
    }

    void onClick(sf::Vector2f pos)
    {
        if (pos.x < m_origin.x || pos.y < m_origin.y)
        {
            m_selR = m_selC = -1;
            return;
        }

        int c = static_cast<int>((pos.x - m_origin.x) / kCell);
        int r = static_cast<int>((pos.y - m_origin.y) / kCell);
        if (r < 0 || r >= N || c < 0 || c >= N)
        {
            m_selR = m_selC = -1;
            return;
        }

        if (m_selR < 0)
        {
            m_selR = r;
            m_selC = c;
            return;
        }

        if (r == m_selR && c == m_selC)
        {
            m_selR = m_selC = -1;
            return;
        }

        bool adjacent = std::abs(r - m_selR) + std::abs(c - m_selC) == 1;
        if (!adjacent)
        {
            m_selR = r;
            m_selC = c;
            return;
        }

        std::swap(m_grid[r][c], m_grid[m_selR][m_selC]);

        if (anyMatches())
        {
            m_moves--;
            m_phase = Phase::Clearing;
            m_timer = kStep;
        }
        else
        {

            std::swap(m_grid[r][c], m_grid[m_selR][m_selC]);
            m_badR1 = r; m_badC1 = c;
            m_badR2 = m_selR; m_badC2 = m_selC;
            m_flash = 0.35f;
        }

        m_selR = m_selC = -1;
    }


    sf::Vector2f cellPos(int r, int c) const
    {
        return { m_origin.x + c * kCell, m_origin.y + r * kCell };
    }

    void drawIcon(sf::RenderWindow& w, int type, sf::Vector2f center, float size)
    {
        if (m_hasTex[type])
        {
            sf::Sprite s(m_tex[type]);
            sf::Vector2u ts = m_tex[type].getSize();
            float scale = size / static_cast<float>(std::max(ts.x, ts.y));
            s.setOrigin({ ts.x * 0.5f, ts.y * 0.5f });
            s.setScale({ scale, scale });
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
        circle.setPosition(center);
        circle.setFillColor(colors[type]);
        w.draw(circle);
    }

    void drawPanel(sf::RenderWindow& w, sf::Vector2f pos, sf::Vector2f size)
    {
        sf::RectangleShape p(size);
        p.setPosition(pos);
        p.setFillColor(sf::Color(40, 25, 60, 235));
        p.setOutlineThickness(3.f);
        p.setOutlineColor(sf::Color(110, 85, 140));
        w.draw(p);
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
        sf::Vector2f center{ m_origin.x + N * kCell / 2.f, m_origin.y + N * kCell / 2.f };

        sf::RectangleShape bg({ N * kCell, 90.f });
        bg.setOrigin({ N * kCell / 2.f, 45.f });
        bg.setPosition(center);
        bg.setFillColor(sf::Color(20, 10, 30, 240));
        bg.setOutlineThickness(3.f);
        bg.setOutlineColor(color);
        w.draw(bg);

        drawCenteredText(w, msg, 36, center, color);
    }
};