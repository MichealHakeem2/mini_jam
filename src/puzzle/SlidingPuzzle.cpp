#include "SlidingPuzzle.h"
#include <random>
#include <string>
#include <cstdlib>
#include <utility>

SlidingPuzzle::SlidingPuzzle(const sf::Font& f, int gridSize, const sf::Texture* picture)
    : font(f),
    n(gridSize),
    texture(picture),
    boardSize(480.f),
    cell(480.f / gridSize),
    origin({ 400.f, 120.f }),
    closeButton(f, "Close", { 880.f, 60.f }, { 120.f, 45.f })
{
    board.setSize({ boardSize, boardSize });
    board.setPosition(origin);
    board.setFillColor(sf::Color(20, 20, 20));

    tiles.resize(n * n);

    for (int i = 0; i < n * n; i++)
        tiles[i] = i + 1;

    tiles.back() = 0;

    shuffle();
}

bool SlidingPuzzle::checkSolved() const
{
    for (int i = 0; i < n * n - 1; i++)
    {
        if (tiles[i] != i + 1)
            return false;
    }

    return tiles.back() == 0;
}

void SlidingPuzzle::shuffle()
{
    std::mt19937 rng(std::random_device{}());

    int empty = n * n - 1;

    // NOTE: only 5 random moves = a very easy puzzle.
    // Increase this number (e.g. 60) to make it harder.
    for (int step = 0; step < 5; step++)
    {
        int row = empty / n;
        int col = empty % n;

        std::vector<int> options;

        if (row > 0)
            options.push_back(empty - n);

        if (row < n - 1)
            options.push_back(empty + n);

        if (col > 0)
            options.push_back(empty - 1);

        if (col < n - 1)
            options.push_back(empty + 1);

        int pick = options[rng() % options.size()];

        std::swap(tiles[empty], tiles[pick]);

        empty = pick;
    }

    if (checkSolved())
        shuffle();
}

void SlidingPuzzle::handleEvent(const sf::Event& e, const sf::RenderWindow& w)
{
    if (closeButton.isClicked(e, w))
    {
        closed = true;
        return;
    }

    if (solved)
        return;

    if (const auto* m = e.getIf<sf::Event::MouseButtonPressed>())
    {
        if (m->button != sf::Mouse::Button::Left)
            return;

        sf::Vector2f p = w.mapPixelToCoords(m->position);

        if (p.x < origin.x || p.y < origin.y ||
            p.x >= origin.x + boardSize ||
            p.y >= origin.y + boardSize)
            return;

        int col = static_cast<int>((p.x - origin.x) / cell);
        int row = static_cast<int>((p.y - origin.y) / cell);

        int index = row * n + col;

        int empty = 0;

        for (int i = 0; i < n * n; i++)
        {
            if (tiles[i] == 0)
            {
                empty = i;
                break;
            }
        }

        int er = empty / n;
        int ec = empty % n;

        if (std::abs(er - row) + std::abs(ec - col) == 1)
        {
            std::swap(tiles[index], tiles[empty]);

            solved = checkSolved();
        }
    }
}

void SlidingPuzzle::update(float dt)
{
    // Close automatically a moment after the puzzle is solved
    if (solved && !closed)
    {
        solvedTimer += dt;

        if (solvedTimer >= kAutoCloseDelay)
            closed = true;
    }
}

void SlidingPuzzle::draw(sf::RenderWindow& w)
{
    sf::RectangleShape dim({ 1280.f, 720.f });
    dim.setFillColor(sf::Color(0, 0, 0, 170));
    w.draw(dim);

    w.draw(board);

    for (int i = 0; i < n * n; i++)
    {
        int v = tiles[i];

        if (v == 0)
            continue;

        float x = origin.x + (i % n) * cell;
        float y = origin.y + (i / n) * cell;

        if (texture)
        {
            int tw = static_cast<int>(texture->getSize().x) / n;
            int th = static_cast<int>(texture->getSize().y) / n;

            int sx = ((v - 1) % n) * tw;
            int sy = ((v - 1) / n) * th;

            sf::Sprite s(*texture);

            s.setTextureRect(sf::IntRect({ sx, sy }, { tw, th }));
            s.setScale({
                (cell - 4.f) / tw,
                (cell - 4.f) / th
                });

            s.setPosition({ x + 2.f, y + 2.f });

            w.draw(s);
        }
        else
        {
            sf::RectangleShape r({ cell - 4.f, cell - 4.f });

            r.setPosition({ x + 2.f, y + 2.f });
            r.setFillColor(sf::Color(120, 90, 160));

            w.draw(r);

            sf::Text t(font, std::to_string(v), 60);

            sf::FloatRect bounds = t.getLocalBounds();

            t.setOrigin({
                bounds.position.x + bounds.size.x / 2.f,
                bounds.position.y + bounds.size.y / 2.f
                });

            t.setPosition({
                x + cell / 2.f,
                y + cell / 2.f
                });

            w.draw(t);
        }
    }

    if (solved)
    {
        sf::Text t(font, "Solved!", 48);
        t.setFillColor(sf::Color::Yellow);
        t.setPosition({ 500.f, 50.f });
        w.draw(t);
    }

    closeButton.draw(w);
}