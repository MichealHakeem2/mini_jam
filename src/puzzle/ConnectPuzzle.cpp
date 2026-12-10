#include "ConnectPuzzle.h"

#include <cmath>
#include <random>
#include <string>

static const unsigned P_N = 1;
static const unsigned P_E = 2;
static const unsigned P_S = 4;
static const unsigned P_W = 8;

ConnectPuzzle::ConnectPuzzle(const sf::Font& f)
    : font(f),
    closeButton(f, "Close", { 1080.f, 630.f }, { 140.f, 45.f })
{
    originX = 150.f;
    originY = 115.f;
    cellSize = 120.f;

    solved = false;
    closed = false;
    pulse = 0.f;
    solvedTimer = 0.f;
    mousePos = { 0.f, 0.f };

    for (int i = 0; i < 5; i++)
        texLoaded[i] = false;

    loadTextures();
    setupLayout();

    board.setSize({ Grid * cellSize + 24.f, Grid * cellSize + 24.f });
    board.setPosition({ originX - 12.f, originY - 12.f });
    board.setFillColor(sf::Color(25, 18, 34, 235));
    board.setOutlineThickness(2.f);
    board.setOutlineColor(sf::Color(205, 165, 90));

    scramble();
}

void ConnectPuzzle::loadTextures()
{
    const char* names[5] = { "corner", "empty", "eye", "star", "straight" };

    for (int i = 0; i < 5; i++)
    {
        std::string path = "assets/puzzles/connect/";
        path += names[i];
        path += ".png";

        texLoaded[i] = textures[i].loadFromFile(path);
        textures[i].setSmooth(true);
    }
}

void ConnectPuzzle::setupLayout()
{
    for (int i = 0; i < Grid * Grid; i++)
    {
        cells[i].kind = Empty;
        cells[i].rotation = 0;
        cells[i].fixed = true;
    }

    cells[0].kind = Eye;
    cells[0].rotation = 0;
    cells[0].fixed = true;

    cells[1].kind = Straight;
    cells[1].rotation = 0;
    cells[1].fixed = false;

    cells[2].kind = Straight;
    cells[2].rotation = 0;
    cells[2].fixed = false;

    cells[3].kind = Corner;
    cells[3].rotation = 1;
    cells[3].fixed = false;

    cells[5].kind = Corner;
    cells[5].rotation = 0;
    cells[5].fixed = false;

    cells[6].kind = Corner;
    cells[6].rotation = 1;
    cells[6].fixed = false;

    cells[7].kind = Straight;
    cells[7].rotation = 1;
    cells[7].fixed = false;

    cells[9].kind = Straight;
    cells[9].rotation = 1;
    cells[9].fixed = false;

    cells[10].kind = Corner;
    cells[10].rotation = 3;
    cells[10].fixed = false;

    cells[11].kind = Corner;
    cells[11].rotation = 2;
    cells[11].fixed = false;

    cells[13].kind = Corner;
    cells[13].rotation = 3;
    cells[13].fixed = false;

    cells[14].kind = Straight;
    cells[14].rotation = 0;
    cells[14].fixed = false;

    cells[15].kind = Star;
    cells[15].rotation = 0;
    cells[15].fixed = true;
}

void ConnectPuzzle::scramble()
{
    std::mt19937 rng(std::random_device{}());

    do
    {
        for (int i = 0; i < Grid * Grid; i++)
        {
            if (!cells[i].fixed && cells[i].kind != Empty)
                cells[i].rotation = static_cast<int>(rng() % 4);
        }
    } while (checkSolved());
}

unsigned ConnectPuzzle::basePorts(Kind k) const
{
    if (k == Straight)
        return P_W | P_E;

    if (k == Corner)
        return P_E | P_S;

    if (k == Eye)
        return P_E;

    if (k == Star)
        return P_W;

    return 0;
}

unsigned ConnectPuzzle::portsAt(int col, int row) const
{
    const Cell& c = cells[row * Grid + col];
    unsigned mask = basePorts(c.kind);

    int turns = c.rotation % 4;

    for (int i = 0; i < turns; i++)
        mask = ((mask << 1) & 0xFu) | (mask >> 3);

    return mask;
}

int ConnectPuzzle::textureIndex(Kind k) const
{
    if (k == Corner)
        return 0;

    if (k == Empty)
        return 1;

    if (k == Eye)
        return 2;

    if (k == Star)
        return 3;

    return 4;
}

bool ConnectPuzzle::hasPort(unsigned mask, int dir) const
{
    return (mask & (1u << dir)) != 0;
}

bool ConnectPuzzle::portsMatch() const
{
    for (int r = 0; r < Grid; r++)
    {
        for (int c = 0; c < Grid; c++)
        {
            unsigned m = portsAt(c, r);

            if (hasPort(m, 0))
            {
                if (r == 0)
                    return false;

                if (!hasPort(portsAt(c, r - 1), 2))
                    return false;
            }

            if (hasPort(m, 1))
            {
                if (c == Grid - 1)
                    return false;

                if (!hasPort(portsAt(c + 1, r), 3))
                    return false;
            }

            if (hasPort(m, 2))
            {
                if (r == Grid - 1)
                    return false;

                if (!hasPort(portsAt(c, r + 1), 0))
                    return false;
            }

            if (hasPort(m, 3))
            {
                if (c == 0)
                    return false;

                if (!hasPort(portsAt(c - 1, r), 1))
                    return false;
            }
        }
    }

    return true;
}

bool ConnectPuzzle::pathConnected() const
{
    int total = 0;

    for (int i = 0; i < Grid * Grid; i++)
    {
        if (cells[i].kind != Empty)
            total++;
    }

    if (total == 0)
        return false;

    if (cells[0].kind != Eye)
        return false;

    bool seen[Grid * Grid];
    int stack[Grid * Grid];

    for (int i = 0; i < Grid * Grid; i++)
        seen[i] = false;

    int top = 0;
    int visited = 0;

    seen[0] = true;
    stack[top] = 0;
    top++;

    while (top > 0)
    {
        top--;
        int idx = stack[top];
        visited++;

        int c = idx % Grid;
        int r = idx / Grid;
        unsigned m = portsAt(c, r);

        if (r > 0 && hasPort(m, 0))
        {
            int ni = (r - 1) * Grid + c;

            if (hasPort(portsAt(c, r - 1), 2) && !seen[ni])
            {
                seen[ni] = true;
                stack[top] = ni;
                top++;
            }
        }

        if (c < Grid - 1 && hasPort(m, 1))
        {
            int ni = r * Grid + c + 1;

            if (hasPort(portsAt(c + 1, r), 3) && !seen[ni])
            {
                seen[ni] = true;
                stack[top] = ni;
                top++;
            }
        }

        if (r < Grid - 1 && hasPort(m, 2))
        {
            int ni = (r + 1) * Grid + c;

            if (hasPort(portsAt(c, r + 1), 0) && !seen[ni])
            {
                seen[ni] = true;
                stack[top] = ni;
                top++;
            }
        }

        if (c > 0 && hasPort(m, 3))
        {
            int ni = r * Grid + c - 1;

            if (hasPort(portsAt(c - 1, r), 1) && !seen[ni])
            {
                seen[ni] = true;
                stack[top] = ni;
                top++;
            }
        }
    }

    return visited == total;
}

bool ConnectPuzzle::checkSolved() const
{
    if (!portsMatch())
        return false;

    return pathConnected();
}

int ConnectPuzzle::looseEnds() const
{
    int count = 0;

    for (int r = 0; r < Grid; r++)
    {
        for (int c = 0; c < Grid; c++)
        {
            unsigned m = portsAt(c, r);

            if (hasPort(m, 0))
            {
                if (r == 0 || !hasPort(portsAt(c, r - 1), 2))
                    count++;
            }

            if (hasPort(m, 1))
            {
                if (c == Grid - 1 || !hasPort(portsAt(c + 1, r), 3))
                    count++;
            }

            if (hasPort(m, 2))
            {
                if (r == Grid - 1 || !hasPort(portsAt(c, r + 1), 0))
                    count++;
            }

            if (hasPort(m, 3))
            {
                if (c == 0 || !hasPort(portsAt(c - 1, r), 1))
                    count++;
            }
        }
    }

    return count;
}

sf::Vector2f ConnectPuzzle::cellCenter(int col, int row) const
{
    return {
        originX + (col + 0.5f) * cellSize,
        originY + (row + 0.5f) * cellSize
    };
}

sf::FloatRect ConnectPuzzle::cellRect(int col, int row) const
{
    return sf::FloatRect(
        { originX + col * cellSize, originY + row * cellSize },
        { cellSize, cellSize });
}

int ConnectPuzzle::colAt(float x) const
{
    if (x < originX || x >= originX + Grid * cellSize)
        return -1;

    return static_cast<int>((x - originX) / cellSize);
}

int ConnectPuzzle::rowAt(float y) const
{
    if (y < originY || y >= originY + Grid * cellSize)
        return -1;

    return static_cast<int>((y - originY) / cellSize);
}

void ConnectPuzzle::handleEvent(const sf::Event& e, const sf::RenderWindow& w)
{
    if (closeButton.isClicked(e, w))
    {
        closed = true;
        return;
    }

    if (solved)
        return;

    if (const auto* m = e.getIf<sf::Event::MouseMoved>())
    {
        mousePos = w.mapPixelToCoords(m->position);
        return;
    }

    if (const auto* m = e.getIf<sf::Event::MouseButtonPressed>())
    {
        if (m->button != sf::Mouse::Button::Left &&
            m->button != sf::Mouse::Button::Right)
            return;

        sf::Vector2f p = w.mapPixelToCoords(m->position);

        int col = colAt(p.x);
        int row = rowAt(p.y);

        if (col < 0 || row < 0)
            return;

        Cell& c = cells[row * Grid + col];

        if (c.fixed || c.kind == Empty)
            return;

        if (m->button == sf::Mouse::Button::Left)
        {
            c.rotation++;
            if (c.rotation >= 4)
                c.rotation = 0;
        }
        else
        {
            c.rotation--;
            if (c.rotation < 0)
                c.rotation = 3;
        }

        if (checkSolved())
            solved = true;
    }
}

void ConnectPuzzle::update(float dt)
{
    pulse += dt;

    // Close automatically a moment after the puzzle is solved
    if (solved && !closed)
    {
        solvedTimer += dt;

        if (solvedTimer >= kAutoCloseDelay)
            closed = true;
    }
}

void ConnectPuzzle::drawTile(sf::RenderWindow& w, int col, int row)
{
    Cell& c = cells[row * Grid + col];
    int ti = textureIndex(c.kind);

    sf::Vector2f center = cellCenter(col, row);

    if (texLoaded[ti])
    {
        sf::Sprite s(textures[ti]);
        sf::Vector2u size = textures[ti].getSize();

        s.setOrigin({ size.x / 2.f, size.y / 2.f });
        s.setPosition(center);

        float sx = cellSize / static_cast<float>(size.x);
        float sy = cellSize / static_cast<float>(size.y);

        if (c.kind == Eye)
            sx = -sx;

        s.setScale({ sx, sy });
        s.setRotation(sf::degrees(90.f * c.rotation));

        w.draw(s);
    }
    else
    {
        sf::RectangleShape r({ cellSize - 4.f, cellSize - 4.f });
        r.setPosition({ center.x - cellSize / 2.f + 2.f, center.y - cellSize / 2.f + 2.f });

        if (c.kind == Empty)
            r.setFillColor(sf::Color(70, 62, 60));
        else
            r.setFillColor(sf::Color(120, 100, 130));

        w.draw(r);
    }
}

void ConnectPuzzle::drawLeaks(sf::RenderWindow& w)
{
    if (solved)
        return;

    sf::CircleShape dot(4.f);
    dot.setFillColor(sf::Color(235, 60, 60, 190));

    for (int r = 0; r < Grid; r++)
    {
        for (int c = 0; c < Grid; c++)
        {
            unsigned m = portsAt(c, r);

            if (m == 0)
                continue;

            sf::Vector2f center = cellCenter(c, r);
            float half = cellSize / 2.f;

            if (hasPort(m, 0) && (r == 0 || !hasPort(portsAt(c, r - 1), 2)))
            {
                dot.setPosition({ center.x - 4.f, center.y - half - 4.f });
                w.draw(dot);
            }

            if (hasPort(m, 1) && (c == Grid - 1 || !hasPort(portsAt(c + 1, r), 3)))
            {
                dot.setPosition({ center.x + half - 4.f, center.y - 4.f });
                w.draw(dot);
            }

            if (hasPort(m, 2) && (r == Grid - 1 || !hasPort(portsAt(c, r + 1), 0)))
            {
                dot.setPosition({ center.x - 4.f, center.y + half - 4.f });
                w.draw(dot);
            }

            if (hasPort(m, 3) && (c == 0 || !hasPort(portsAt(c - 1, r), 1)))
            {
                dot.setPosition({ center.x - half - 4.f, center.y - 4.f });
                w.draw(dot);
            }
        }
    }
}

void ConnectPuzzle::draw(sf::RenderWindow& w)
{
    sf::RectangleShape dim({ 1280.f, 720.f });
    dim.setFillColor(sf::Color(0, 0, 0, 175));
    w.draw(dim);

    if (solved)
        board.setOutlineColor(sf::Color(120, 240, 140));
    else
        board.setOutlineColor(sf::Color(205, 165, 90));

    w.draw(board);

    for (int r = 0; r < Grid; r++)
    {
        for (int c = 0; c < Grid; c++)
            drawTile(w, c, r);
    }

    if (!solved)
    {
        int hc = colAt(mousePos.x);
        int hr = rowAt(mousePos.y);

        if (hc >= 0 && hr >= 0)
        {
            Cell& h = cells[hr * Grid + hc];

            if (!h.fixed && h.kind != Empty)
            {
                sf::FloatRect cr = cellRect(hc, hr);

                sf::RectangleShape outline({ cr.size.x - 2.f, cr.size.y - 2.f });
                outline.setPosition({ cr.position.x + 1.f, cr.position.y + 1.f });
                outline.setFillColor(sf::Color::Transparent);
                outline.setOutlineThickness(2.f);
                outline.setOutlineColor(sf::Color(255, 225, 140, 200));
                w.draw(outline);
            }
        }
    }

    drawLeaks(w);

    sf::Text title(font, "The Witch's Thread", 32);
    title.setPosition({ 690.f, 130.f });
    title.setFillColor(sf::Color(255, 225, 180));
    w.draw(title);

    const char* lines[8] = {
        "Turn the pipes so the thread runs",
        "from the Eye to the Star.",
        "",
        "Left click  - rotate clockwise",
        "Right click - rotate anticlockwise",
        "",
        "Every pipe must join a neighbour:",
        "red marks show a loose end."
    };

    for (int i = 0; i < 8; i++)
    {
        sf::Text t(font, lines[i], 17);
        t.setPosition({ 690.f, 190.f + i * 28.f });
        t.setFillColor(sf::Color(225, 215, 230));
        w.draw(t);
    }

    int leaks = looseEnds();

    if (!solved && leaks > 0)
    {
        sf::Text status(font, "Loose ends: " + std::to_string(leaks), 17);
        status.setPosition({ 690.f, 422.f });
        status.setFillColor(sf::Color(245, 130, 120));
        w.draw(status);
    }

    if (solved)
    {
        float t = 0.5f + 0.5f * std::sin(pulse * 3.f);

        sf::Text done(font, "The thread is complete!", 22);
        done.setPosition({ 690.f, 470.f });
        done.setFillColor(sf::Color(140, 245, 150));
        w.draw(done);

        sf::Text tip(font, "Ingredient collected!", 17);
        tip.setPosition({ 690.f, 502.f });
        tip.setFillColor(sf::Color(190, 200, 195));
        w.draw(tip);

        sf::RectangleShape glow(board.getSize() + sf::Vector2f(10.f, 10.f));
        glow.setPosition(board.getPosition() - sf::Vector2f(5.f, 5.f));
        glow.setFillColor(sf::Color::Transparent);
        glow.setOutlineThickness(3.f);

        int alpha = 110 + static_cast<int>(90.f * t);
        glow.setOutlineColor(sf::Color(120, 240, 140, alpha));
        w.draw(glow);
    }
    else
    {
        sf::Text tip(font, "Close to leave the puzzle.", 17);
        tip.setPosition({ 690.f, 470.f });
        tip.setFillColor(sf::Color(190, 180, 200));
        w.draw(tip);
    }

    closeButton.draw(w);
}