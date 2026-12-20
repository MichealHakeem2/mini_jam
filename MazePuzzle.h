#pragma once

// ============================================================
//  MazePuzzle  -  SFML 3
//  متاهة Bandido كـ Puzzle: البانديت يبدأ من السجن (نص المتاهة)
//  ولازم يوصل للخروج الأخضر.
//
//  Controls: WASD / Arrows = move
//            F = fog on/off
//            R = new maze
//            Esc or Close button = close
// ============================================================
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <queue>
#include <random>
#include <string>
#include <utility>
#include <vector>

#include <SFML/Graphics.hpp>

#include "src/puzzle/Puzzle.h"

namespace mazepuzzle_detail {

    enum Dir { UP = 0, RIGHT = 1, DOWN = 2, LEFT = 3 };
    inline constexpr int DX[4] = { 0, 1, 0, -1 };
    inline constexpr int DY[4] = { -1, 0, 1, 0 };

    struct Tile {
        bool open[4] = { false, false, false, false };
        bool seen = false;
    };

    class Maze {
    public:
        int w = 0, h = 0;
        std::vector<Tile> t;

        Tile& at(int x, int y) { return t[y * w + x]; }
        bool inside(int x, int y) const { return x >= 0 && y >= 0 && x < w && y < h; }

        void generate(int W, int H, std::mt19937& rng) {
            w = W;
            h = H;
            t.assign(w * h, Tile());
            std::vector<char> visited(w * h, 0);
            std::vector<std::pair<int, int>> st;

            st.push_back({ w / 2, h / 2 });
            visited[(h / 2) * w + (w / 2)] = 1;

            while (!st.empty()) {
                int x = st.back().first, y = st.back().second;
                int dirs[4] = { 0, 1, 2, 3 };
                std::shuffle(dirs, dirs + 4, rng);
                bool moved = false;
                for (int d : dirs) {
                    int nx = x + DX[d], ny = y + DY[d];
                    if (!inside(nx, ny) || visited[ny * w + nx]) continue;
                    at(x, y).open[d] = true;
                    at(nx, ny).open[(d + 2) % 4] = true;
                    visited[ny * w + nx] = 1;
                    st.push_back({ nx, ny });
                    moved = true;
                    break;
                }
                if (!moved) st.pop_back();
            }

            // كام حيطة زيادة عشان يبقى فيه loops
            int extra = (w * h) / 25;
            for (int i = 0; i < extra; i++) {
                int x = (int)(rng() % w), y = (int)(rng() % h), d = (int)(rng() % 4);
                int nx = x + DX[d], ny = y + DY[d];
                if (!inside(nx, ny)) continue;
                at(x, y).open[d] = true;
                at(nx, ny).open[(d + 2) % 4] = true;
            }
        }

        std::vector<int> distancesFrom(int sx, int sy) {
            std::vector<int> dist(w * h, -1);
            std::queue<std::pair<int, int>> q;
            dist[sy * w + sx] = 0;
            q.push({ sx, sy });
            while (!q.empty()) {
                int x = q.front().first, y = q.front().second;
                q.pop();
                for (int d = 0; d < 4; d++) {
                    if (!at(x, y).open[d]) continue;
                    int nx = x + DX[d], ny = y + DY[d];
                    if (!inside(nx, ny) || dist[ny * w + nx] != -1) continue;
                    dist[ny * w + nx] = dist[y * w + x] + 1;
                    q.push({ nx, ny });
                }
            }
            return dist;
        }
    };

}  // namespace mazepuzzle_detail

// ------------------------------------------------------------
class MazePuzzle : public Puzzle {
public:
    explicit MazePuzzle(const sf::Font& f)
        : font(f), closeBtn({ PANEL_X + PANEL_W - 100.f, PANEL_Y + 10.f }, { 90.f, 30.f }) {
        generate();
    }

    void handleEvent(const sf::Event& e, const sf::RenderWindow& w) override {
        if (const auto* k = e.getIf<sf::Event::KeyPressed>()) {
            if (k->code == sf::Keyboard::Key::Escape) closed = true;
            if (k->code == sf::Keyboard::Key::F) fog = !fog;
            if (k->code == sf::Keyboard::Key::R && !solved) generate();
        }
        if (const auto* m = e.getIf<sf::Event::MouseButtonPressed>()) {
            if (m->button == sf::Mouse::Button::Left) {
                sf::Vector2f p = w.mapPixelToCoords(m->position);
                if (closeBtn.contains(p)) closed = true;
            }
        }
    }

    void update(float dt) override {
        // حركة ناعمة للبانديت
        sf::Vector2f target(px + 0.5f, py + 0.5f);
        drawPos += (target - drawPos) * std::min(1.f, dt * 14.f);

        if (solved) {
            solvedTimer += dt;
            if (solvedTimer > 1.3f) closed = true;  // الـ Room بيقفل البازل لما isClosed() = true
            return;
        }

        moveCd -= dt;
        if (moveCd > 0.f) return;

        using K = sf::Keyboard::Key;
        auto down = [](K k) { return sf::Keyboard::isKeyPressed(k); };
        int d = -1;
        if (down(K::W) || down(K::Up)) d = mazepuzzle_detail::UP;
        else if (down(K::D) || down(K::Right)) d = mazepuzzle_detail::RIGHT;
        else if (down(K::S) || down(K::Down)) d = mazepuzzle_detail::DOWN;
        else if (down(K::A) || down(K::Left)) d = mazepuzzle_detail::LEFT;

        if (d != -1) {
            tryMove(d);
            moveCd = 0.12f;
        }
    }

    void draw(sf::RenderWindow& w) override {
        // خلفية معتمة
        sf::RectangleShape dim({ SW, SH });
        dim.setFillColor(sf::Color(0, 0, 0, 190));
        w.draw(dim);

        // اللوحة
        sf::RectangleShape panel({ PANEL_W, PANEL_H });
        panel.setPosition({ PANEL_X, PANEL_Y });
        panel.setFillColor(sf::Color(30, 20, 22, 245));
        panel.setOutlineThickness(3.f);
        panel.setOutlineColor(sf::Color(220, 190, 130));
        w.draw(panel);

        drawText(w, "Help the bandit escape!", SW / 2.f, PANEL_Y + 14.f, 28,
            sf::Color(250, 205, 40), true);

        // زرار Close
        sf::RectangleShape btn(closeBtn.size);
        btn.setPosition(closeBtn.position);
        btn.setFillColor(sf::Color(120, 40, 40));
        btn.setOutlineThickness(2.f);
        btn.setOutlineColor(sf::Color::White);
        w.draw(btn);
        drawText(w, "Close", closeBtn.position.x + closeBtn.size.x / 2.f,
            closeBtn.position.y + 3.f, 20, sf::Color::White, true);

        // المتاهة
        for (int y = 0; y < MH; y++) {
            for (int x = 0; x < MW; x++) {
                float alpha = 0.f;
                if (fog) {
                    float dx = x + 0.5f - drawPos.x, dy = y + 0.5f - drawPos.y;
                    float d = std::sqrt(dx * dx + dy * dy);
                    if (d <= FOG_R)
                        alpha = std::clamp((d - (FOG_R - 1.5f)) / 1.5f, 0.f, 1.f) * 200.f;
                    else if (maze.at(x, y).seen)
                        alpha = 200.f;
                    else
                        continue;
                }
                drawTile(w, x, y);
                if (alpha > 0.f) {
                    sf::RectangleShape shade({ C, C });
                    shade.setPosition({ MAZE_X + x * C, MAZE_Y + y * C });
                    shade.setFillColor(sf::Color(0, 0, 0, (std::uint8_t)alpha));
                    w.draw(shade);
                }
            }
        }
        drawBandit(w);

        drawText(w, "WASD / Arrows: move   |   F: fog   |   R: new maze   |   Esc: close",
            SW / 2.f, PANEL_Y + PANEL_H - 36.f, 18, sf::Color(200, 200, 200), true);

        if (solved)
            drawText(w, "ESCAPED!", SW / 2.f, SH / 2.f - 40.f, 64, sf::Color(90, 230, 120), true);
    }

    bool isSolved() const override { return solved; }
    bool isClosed() const override { return closed; }

private:
    // --- layout (الشاشة 1280x720 زي باقي اللعبة) ---
    static constexpr float SW = 1280.f, SH = 720.f;
    static constexpr int MW = 11, MH = 9;
    static constexpr float C = 56.f;  // حجم الخلية
    static constexpr float MAZE_X = (SW - MW * C) / 2.f;
    static constexpr float MAZE_Y = 100.f;
    static constexpr float PANEL_X = MAZE_X - 30.f;
    static constexpr float PANEL_Y = 40.f;
    static constexpr float PANEL_W = MW * C + 60.f;
    static constexpr float PANEL_H = SH - 80.f;
    static constexpr float FOG_R = 3.5f;

    const sf::Font& font;
    sf::FloatRect closeBtn;

    std::mt19937 rng{ std::random_device{}() };
    mazepuzzle_detail::Maze maze;

    int px = 0, py = 0;  // مكان اللاعب
    int sx = 0, sy = 0;  // السجن
    int ex = 0, ey = 0;  // الخروج
    sf::Vector2f drawPos;
    float moveCd = 0.f;
    float solvedTimer = 0.f;
    bool fog = true;
    bool solved = false;
    bool closed = false;

    void generate() {
        maze.generate(MW, MH, rng);
        sx = px = MW / 2;
        sy = py = MH / 2;

        auto dist = maze.distancesFrom(sx, sy);
        int best = -1;
        for (int y = 0; y < MH; y++)
            for (int x = 0; x < MW; x++)
                if (dist[y * MW + x] > best) {
                    best = dist[y * MW + x];
                    ex = x;
                    ey = y;
                }

        drawPos = { px + 0.5f, py + 0.5f };
        solved = false;
        solvedTimer = 0.f;
        revealAround();
    }

    void revealAround() {
        int r = (int)FOG_R + 1;
        for (int y = py - r; y <= py + r; y++)
            for (int x = px - r; x <= px + r; x++) {
                if (!maze.inside(x, y)) continue;
                float dx = (float)(x - px), dy = (float)(y - py);
                if (std::sqrt(dx * dx + dy * dy) <= FOG_R) maze.at(x, y).seen = true;
            }
    }

    void tryMove(int d) {
        if (!maze.at(px, py).open[d]) return;
        px += mazepuzzle_detail::DX[d];
        py += mazepuzzle_detail::DY[d];
        revealAround();
        if (px == ex && py == ey) solved = true;
    }

    void drawTile(sf::RenderWindow& w, int x, int y) const {
        using namespace mazepuzzle_detail;
        const Tile& tile = const_cast<Maze&>(maze).at(x, y);
        float ox = MAZE_X + x * C, oy = MAZE_Y + y * C;

        sf::RectangleShape r({ C, C });
        r.setPosition({ ox, oy });
        r.setFillColor(sf::Color(176, 74, 64));
        w.draw(r);

        r.setFillColor(sf::Color(130, 48, 48));
        for (int i = 0; i < 4; i++) {
            r.setSize({ C, C / 12.f });
            r.setPosition({ ox, oy + C * (0.1f + 0.24f * i) });
            w.draw(r);
        }

        float c = C * 0.40f;
        float m = (C - c) / 2.f;
        r.setFillColor(sf::Color(18, 14, 16));
        r.setSize({ c, c });
        r.setPosition({ ox + m, oy + m });
        w.draw(r);

        if (tile.open[UP]) { r.setSize({ c, m }); r.setPosition({ ox + m, oy });         w.draw(r); }
        if (tile.open[DOWN]) { r.setSize({ c, m }); r.setPosition({ ox + m, oy + m + c }); w.draw(r); }
        if (tile.open[LEFT]) { r.setSize({ m, c }); r.setPosition({ ox, oy + m });         w.draw(r); }
        if (tile.open[RIGHT]) { r.setSize({ m, c }); r.setPosition({ ox + m + c, oy + m }); w.draw(r); }

        // السجن
        if (x == sx && y == sy) {
            r.setSize({ C * 0.7f, C * 0.7f });
            r.setPosition({ ox + C * 0.15f, oy + C * 0.15f });
            r.setFillColor(sf::Color(190, 190, 170));
            w.draw(r);
            r.setFillColor(sf::Color(60, 60, 60));
            for (int i = 0; i < 4; i++) {
                r.setSize({ 3.f, C * 0.7f });
                r.setPosition({ ox + C * 0.25f + i * C * 0.17f, oy + C * 0.15f });
                w.draw(r);
            }
        }

        // الخروج
        if (x == ex && y == ey) {
            sf::CircleShape ring(C * 0.22f);
            ring.setOrigin({ ring.getRadius(), ring.getRadius() });
            ring.setPosition({ ox + C / 2.f, oy + C / 2.f });
            ring.setFillColor(sf::Color(40, 170, 80));
            ring.setOutlineThickness(3.f);
            ring.setOutlineColor(sf::Color(230, 255, 230));
            w.draw(ring);
        }
    }

    void drawBandit(sf::RenderWindow& w) const {
        float s = C;
        sf::Vector2f p(MAZE_X + drawPos.x * C, MAZE_Y + drawPos.y * C);

        for (int i = 0; i < 5; i++) {
            sf::RectangleShape stripe({ s * 0.30f, s * 0.05f });
            stripe.setPosition({ p.x - s * 0.15f, p.y - s * 0.02f + i * s * 0.05f });
            stripe.setFillColor(i % 2 == 0 ? sf::Color::White : sf::Color::Black);
            w.draw(stripe);
        }
        sf::CircleShape head(s * 0.12f);
        head.setOrigin({ head.getRadius(), head.getRadius() });
        head.setPosition({ p.x, p.y - s * 0.10f });
        head.setFillColor(sf::Color(240, 225, 200));
        w.draw(head);

        sf::RectangleShape mask({ s * 0.24f, s * 0.07f });
        mask.setOrigin({ s * 0.12f, s * 0.035f });
        mask.setPosition({ p.x, p.y - s * 0.11f });
        mask.setFillColor(sf::Color::Black);
        w.draw(mask);

        sf::RectangleShape cap({ s * 0.26f, s * 0.05f });
        cap.setOrigin({ s * 0.13f, s * 0.025f });
        cap.setPosition({ p.x, p.y - s * 0.21f });
        cap.setFillColor(sf::Color(30, 30, 30));
        w.draw(cap);
    }

    void drawText(sf::RenderWindow& w, const std::string& s, float x, float y,
        unsigned size, sf::Color col, bool center = false) const {
        sf::Text t(font, s, size);
        t.setFillColor(col);
        t.setOutlineColor(sf::Color::Black);
        t.setOutlineThickness(2.f);
        if (center) t.setOrigin({ t.getLocalBounds().size.x / 2.f, 0.f });
        t.setPosition({ x, y });
        w.draw(t);
    }
};