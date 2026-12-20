#include <SFML/Graphics.hpp>
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <optional>
#include <queue>
#include <random>
#include <string>
#include <vector>

enum Dir { UP = 0, RIGHT = 1, DOWN = 2, LEFT = 3 };
const int DX[4] = { 0, 1, 0, -1 };
const int DY[4] = { -1, 0, 1, 0 };

struct Tile {
    bool open[4] = { false, false, false, false };  
    bool coin = false;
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

        int extra = (w * h) / 25;
        for (int i = 0; i < extra; i++) {
            int x = rng() % w, y = rng() % h, d = rng() % 4;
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
            auto [x, y] = q.front();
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


enum class State { Playing, Won, Lost };

const float TILE = 64.f;
const float FOG_RADIUS = 4.f;

class Game {
public:
    sf::RenderWindow window;
    sf::Font font;
    bool fontOk = false;
    std::mt19937 rng{ std::random_device{}() };

    Maze maze;
    State state = State::Playing;
    int level = 1;
    int totalCoins = 0;  
    int px = 0, py = 0;  
    int sx = 0, sy = 0;  
    int ex = 0, ey = 0;  
    float timeLeft = 0.f;
    float moveCd = 0.f;
    bool fog = true;
    sf::Vector2f drawPos;  
    sf::View camera;

    Game() : window(sf::VideoMode({ 1000u, 700u }), "Bandido Maze") {
        window.setFramerateLimit(60);
        
        const char* paths[] = { "arial.ttf", "C:/Windows/Fonts/arial.ttf",
                               "/usr/share/fonts/truetype/dejavu/DejaVuSans.ttf" };
        for (auto p : paths)
            if (font.openFromFile(p)) { fontOk = true; break; }
        camera.setSize({ 1000.f, 700.f });
        startLevel();
    }

    void startLevel() {
        int size = std::min(9 + (level - 1) * 2, 31);
        maze.generate(size, size, rng);

        sx = px = size / 2;
        sy = py = size / 2;

        auto dist = maze.distancesFrom(sx, sy);
        int best = -1;
        for (int y = 0; y < size; y++)
            for (int x = 0; x < size; x++)
                if (dist[y * size + x] > best) {
                    best = dist[y * size + x];
                    ex = x;
                    ey = y;
                }

        int coinCount = size * size / 10;
        for (int i = 0; i < coinCount; i++) {
            int x = rng() % size, y = rng() % size;
            if ((x == sx && y == sy) || (x == ex && y == ey)) continue;
            maze.at(x, y).coin = true;
        }

        timeLeft = best * 0.7f + 20.f;
        state = State::Playing;
        drawPos = { (px + 0.5f) * TILE, (py + 0.5f) * TILE };
        revealAround();
    }

    void revealAround() {
        int r = (int)FOG_RADIUS + 1;
        for (int y = py - r; y <= py + r; y++)
            for (int x = px - r; x <= px + r; x++) {
                if (!maze.inside(x, y)) continue;
                float dx = (float)(x - px), dy = (float)(y - py);
                if (std::sqrt(dx * dx + dy * dy) <= FOG_RADIUS) maze.at(x, y).seen = true;
            }
    }

    void tryMove(int d) {
        if (!maze.at(px, py).open[d]) return; 
        px += DX[d];
        py += DY[d];
        revealAround();

        Tile& tile = maze.at(px, py);
        if (tile.coin) {
            tile.coin = false;
            totalCoins++;
            timeLeft += 2.f; 
        }
        if (px == ex && py == ey) state = State::Won;
    }

    void handleInput(float dt) {
        moveCd -= dt;
        if (state != State::Playing || moveCd > 0.f) return;

        using K = sf::Keyboard::Key;
        auto down = [](K k) { return sf::Keyboard::isKeyPressed(k); };
        int d = -1;
        if (down(K::W) || down(K::Up)) d = UP;
        else if (down(K::D) || down(K::Right)) d = RIGHT;
        else if (down(K::S) || down(K::Down)) d = DOWN;
        else if (down(K::A) || down(K::Left)) d = LEFT;

        if (d != -1) {
            tryMove(d);
            moveCd = 0.12f;
        }
    }

    void update(float dt) {
        sf::Vector2f target((px + 0.5f) * TILE, (py + 0.5f) * TILE);
        drawPos += (target - drawPos) * std::min(1.f, dt * 14.f);

        if (state == State::Playing) {
            timeLeft -= dt;
            if (timeLeft <= 0.f) {
                timeLeft = 0.f;
                state = State::Lost;
            }
        }
        camera.setCenter(drawPos);
    }

    void drawTile(int x, int y) {
        const Tile& tile = maze.at(x, y);
        float ox = x * TILE, oy = y * TILE;

        sf::RectangleShape r({ TILE, TILE });
        r.setPosition({ ox, oy });
        r.setFillColor(sf::Color(176, 74, 64));
        window.draw(r);

        r.setFillColor(sf::Color(130, 48, 48));
        for (int i = 0; i < 4; i++) {
            r.setSize({ TILE, TILE / 12.f });
            r.setPosition({ ox, oy + TILE * (0.1f + 0.24f * i) });
            window.draw(r);
        }

        sf::Color pathCol(18, 14, 16);
        float c = TILE * 0.40f;
        float m = (TILE - c) / 2.f;
        r.setFillColor(pathCol);
        r.setSize({ c, c });
        r.setPosition({ ox + m, oy + m });
        window.draw(r);

        if (tile.open[UP]) { r.setSize({ c, m }); r.setPosition({ ox + m, oy });         window.draw(r); }
        if (tile.open[DOWN]) { r.setSize({ c, m }); r.setPosition({ ox + m, oy + m + c }); window.draw(r); }
        if (tile.open[LEFT]) { r.setSize({ m, c }); r.setPosition({ ox, oy + m });         window.draw(r); }
        if (tile.open[RIGHT]) { r.setSize({ m, c }); r.setPosition({ ox + m + c, oy + m }); window.draw(r); }

        if (x == sx && y == sy) {
            r.setSize({ TILE * 0.7f, TILE * 0.7f });
            r.setPosition({ ox + TILE * 0.15f, oy + TILE * 0.15f });
            r.setFillColor(sf::Color(190, 190, 170));
            window.draw(r);
            r.setFillColor(sf::Color(60, 60, 60));
            for (int i = 0; i < 4; i++) {
                r.setSize({ 3.f, TILE * 0.7f });
                r.setPosition({ ox + TILE * 0.25f + i * TILE * 0.17f, oy + TILE * 0.15f });
                window.draw(r);
            }
        }

        if (x == ex && y == ey) {
            sf::CircleShape ring(TILE * 0.22f);
            ring.setOrigin({ ring.getRadius(), ring.getRadius() });
            ring.setPosition({ ox + TILE / 2, oy + TILE / 2 });
            ring.setFillColor(sf::Color(40, 170, 80));
            ring.setOutlineThickness(3.f);
            ring.setOutlineColor(sf::Color(230, 255, 230));
            window.draw(ring);
        }

        if (tile.coin) {
            sf::CircleShape coin(TILE * 0.11f);
            coin.setOrigin({ coin.getRadius(), coin.getRadius() });
            coin.setPosition({ ox + TILE / 2, oy + TILE / 2 });
            coin.setFillColor(sf::Color(250, 205, 40));
            coin.setOutlineThickness(2.f);
            coin.setOutlineColor(sf::Color(160, 110, 10));
            window.draw(coin);
        }
    }

    void drawBandit() {
        float s = TILE;
        sf::Vector2f p = drawPos;

        for (int i = 0; i < 5; i++) {
            sf::RectangleShape stripe({ s * 0.30f, s * 0.05f });
            stripe.setPosition({ p.x - s * 0.15f, p.y - s * 0.02f + i * s * 0.05f });
            stripe.setFillColor(i % 2 == 0 ? sf::Color::White : sf::Color::Black);
            window.draw(stripe);
        }
        sf::CircleShape head(s * 0.12f);
        head.setOrigin({ head.getRadius(), head.getRadius() });
        head.setPosition({ p.x, p.y - s * 0.10f });
        head.setFillColor(sf::Color(240, 225, 200));
        window.draw(head);
        sf::RectangleShape mask({ s * 0.24f, s * 0.07f });
        mask.setOrigin({ s * 0.12f, s * 0.035f });
        mask.setPosition({ p.x, p.y - s * 0.11f });
        mask.setFillColor(sf::Color::Black);
        window.draw(mask);
        sf::RectangleShape cap({ s * 0.26f, s * 0.05f });
        cap.setOrigin({ s * 0.13f, s * 0.025f });
        cap.setPosition({ p.x, p.y - s * 0.21f });
        cap.setFillColor(sf::Color(30, 30, 30));
        window.draw(cap);
    }

    void drawWorld() {
        window.setView(camera);

        float cx = drawPos.x / TILE, cy = drawPos.y / TILE;
        int rx = (int)(window.getSize().x / TILE / 2) + 2;
        int ry = (int)(window.getSize().y / TILE / 2) + 2;

        for (int y = (int)cy - ry; y <= (int)cy + ry; y++) {
            for (int x = (int)cx - rx; x <= (int)cx + rx; x++) {
                if (!maze.inside(x, y)) continue;

                float dx = x + 0.5f - cx, dy = y + 0.5f - cy;
                float d = std::sqrt(dx * dx + dy * dy);

                float alpha = 0.f;  
                if (fog) {
                    if (d <= FOG_RADIUS)
                        alpha = std::clamp((d - (FOG_RADIUS - 2.f)) / 2.f, 0.f, 1.f) * 200.f;
                    else if (maze.at(x, y).seen)
                        alpha = 200.f;  
                    else
                        continue;  
                }

                drawTile(x, y);
                if (alpha > 0.f) {
                    sf::RectangleShape shade({ TILE, TILE });
                    shade.setPosition({ x * TILE, y * TILE });
                    shade.setFillColor(sf::Color(0, 0, 0, (std::uint8_t)alpha));
                    window.draw(shade);
                }
            }
        }
        drawBandit();
    }

    void drawText(const std::string& s, float x, float y, unsigned size,
        sf::Color col = sf::Color::White, bool center = false) {
        if (!fontOk) return;
        sf::Text t(font, s, size);  
        t.setFillColor(col);
        t.setOutlineColor(sf::Color::Black);
        t.setOutlineThickness(2.f);
        if (center) t.setOrigin({ t.getLocalBounds().size.x / 2.f, 0.f });
        t.setPosition({ x, y });
        window.draw(t);
    }

    void drawHUD() {
        window.setView(window.getDefaultView());
        float W = (float)window.getSize().x, H = (float)window.getSize().y;

        sf::RectangleShape bar({ W, 44.f });
        bar.setFillColor(sf::Color(0, 0, 0, 150));
        window.draw(bar);

        drawText("Level " + std::to_string(level), 15, 8, 24);
        drawText("Coins: " + std::to_string(totalCoins), 170, 8, 24, sf::Color(250, 205, 40));
        sf::Color tc = timeLeft < 10.f ? sf::Color(255, 90, 90) : sf::Color::White;
        drawText("Time: " + std::to_string((int)std::ceil(timeLeft)), 330, 8, 24, tc);
        drawText(std::string("[F] Fog: ") + (fog ? "ON" : "OFF"), W - 170, 8, 20, sf::Color(200, 200, 200));

        if (state != State::Playing) {
            sf::RectangleShape dim({ W, H });
            dim.setFillColor(sf::Color(0, 0, 0, 170));
            window.draw(dim);
            if (state == State::Won) {
                drawText("ESCAPED!", W / 2, H / 2 - 70, 64, sf::Color(90, 230, 120), true);
                drawText("Press Enter for next level", W / 2, H / 2 + 20, 28, sf::Color::White, true);
            }
            else {
                drawText("CAUGHT! Time's up", W / 2, H / 2 - 70, 64, sf::Color(255, 90, 90), true);
                drawText("Press Enter to restart", W / 2, H / 2 + 20, 28, sf::Color::White, true);
            }
        }
    }

    void run() {
        sf::Clock clock;
        while (window.isOpen()) {
            float dt = std::min(clock.restart().asSeconds(), 0.05f);

            while (const std::optional ev = window.pollEvent()) {
                if (ev->is<sf::Event::Closed>()) {
                    window.close();
                }
                else if (const auto* rs = ev->getIf<sf::Event::Resized>()) {
                    camera.setSize({ (float)rs->size.x, (float)rs->size.y });
                }
                else if (const auto* kp = ev->getIf<sf::Event::KeyPressed>()) {
                    if (kp->code == sf::Keyboard::Key::Escape) window.close();
                    if (kp->code == sf::Keyboard::Key::F) fog = !fog;
                    if (kp->code == sf::Keyboard::Key::Enter) {
                        if (state == State::Won) { level++; startLevel(); }
                        else if (state == State::Lost) { level = 1; totalCoins = 0; startLevel(); }
                    }
                }
            }

            handleInput(dt);
            update(dt);

            window.clear(sf::Color(25, 18, 20));
            drawWorld();
            drawHUD();
            window.display();
        }
    }
};

int main() {
    Game game;
    game.run();
    return 0;
}