#pragma once

// ============================================================
//  MazePuzzle  -  SFML 3
//  القطة تمشي جوه المتاهة المرسومة (maze.png) من الدايرة اللي تحت
//  لحد الباب البني على اليمين.
//
//  المتاهة المرسومة نفسها هي الـ collision: القطة تقدر تمشي بس على
//  البكسلات المرسومة (alpha > 128)، فمفيش grid ولا حيطان بالكود.
//
//  التصميم (مكان الفريم والميز والزرار) منقول من maze.psd
//  وكان canvas 1920x1080، واللعبة 1280x720 => scale = 2/3.
//
//  Controls: WASD / Arrows = move | R = restart | Esc or X button = close
//
//  الـ assets المطلوبة (جنب الـ exe):
//    assets/puzzles/Maze/frame.png   (mini_puzzle_s_frame.png)
//    assets/puzzles/Maze/maze.png
//    assets/puzzles/Maze/cat1.png
// ============================================================
#include <algorithm>
#include <cmath>
#include <cstdint>
#include <iostream>
#include <optional>
#include <string>
#include <vector>

#include <SFML/Graphics.hpp>

#include "src/puzzle/Puzzle.h"
#include "src/core/AssetManager.h"

class MazePuzzle : public Puzzle {
public:
    explicit MazePuzzle(const sf::Font& f)
        : font(f),
        closeRect({ CLOSE_X * S, CLOSE_Y * S }, { CLOSE_W * S, CLOSE_H * S }) {

        const sf::Texture* frameTex = AssetManager::get(FRAME_PATH);
        const sf::Texture* mazeTex = AssetManager::get(MAZE_PATH);
        const sf::Texture* catTex = AssetManager::get(CAT_PATH);

        if (frameTex) {
            frameSpr.emplace(*frameTex);
            frameSpr->setPosition({ FRAME_X * S, FRAME_Y * S });
            frameSpr->setScale({ S, S });
        }
        if (mazeTex) {
            mazeSpr.emplace(*mazeTex);
            mazeSpr->setPosition({ MAZE_X * S, MAZE_Y * S });
            mazeSpr->setScale({ S, S });
        }
        if (catTex) {
            catSpr.emplace(*catTex);
            sf::Vector2u sz = catTex->getSize();
            catSpr->setOrigin({ sz.x / 2.f, sz.y * 0.65f });  // الرجلين تقريبًا في نقطة الـ position
            float sc = (CAT_H * S) / static_cast<float>(sz.y);
            catSpr->setScale({ sc, sc });
        }

        // الـ collision mask من نفس صورة المتاهة
        sf::Image img;
        if (img.loadFromFile(MAZE_PATH)) {
            mw = static_cast<int>(img.getSize().x);
            mh = static_cast<int>(img.getSize().y);
            mask.assign(static_cast<size_t>(mw) * mh, 0);
            for (int y = 0; y < mh; y++)
                for (int x = 0; x < mw; x++)
                    mask[static_cast<size_t>(y) * mw + x] =
                    img.getPixel({ static_cast<unsigned>(x), static_cast<unsigned>(y) }).a > 128 ? 1 : 0;
            maskOk = true;
        }
        else {
            std::cerr << "MazePuzzle: failed to load " << MAZE_PATH << '\n';
        }

        reset();
    }

    void handleEvent(const sf::Event& e, const sf::RenderWindow& w) override {
        if (const auto* k = e.getIf<sf::Event::KeyPressed>()) {
            if (k->code == sf::Keyboard::Key::Escape) closed = true;
            if (k->code == sf::Keyboard::Key::R && !solved) reset();
        }
        if (const auto* m = e.getIf<sf::Event::MouseButtonPressed>()) {
            if (m->button == sf::Mouse::Button::Left) {
                sf::Vector2f p = w.mapPixelToCoords(m->position);
                if (closeRect.contains(p)) closed = true;
            }
        }
    }

    void update(float dt) override {
        if (solved) {
            solvedTimer += dt;
            if (solvedTimer > 1.3f) closed = true;  // الـ Room بيقفل البازل لما isClosed() = true
            return;
        }
        if (!maskOk) return;

        using K = sf::Keyboard::Key;
        auto down = [](K k) { return sf::Keyboard::isKeyPressed(k); };

        float dx = 0.f, dy = 0.f;
        if (down(K::A) || down(K::Left))  dx -= 1.f;
        if (down(K::D) || down(K::Right)) dx += 1.f;
        if (down(K::W) || down(K::Up))    dy -= 1.f;
        if (down(K::S) || down(K::Down))  dy += 1.f;

        if (dx == 0.f && dy == 0.f) return;

        float len = std::sqrt(dx * dx + dy * dy);
        moveBy(dx / len * SPEED * dt, dy / len * SPEED * dt);

        if (pos.x >= GOAL_X && pos.y >= GOAL_Y0 && pos.y <= GOAL_Y1)
            solved = true;
    }

    void draw(sf::RenderWindow& w) override {
        // خلفية معتمة
        sf::RectangleShape dim({ SW, SH });
        dim.setFillColor(sf::Color(0, 0, 0, 190));
        w.draw(dim);

        if (frameSpr) w.draw(*frameSpr);
        if (mazeSpr) w.draw(*mazeSpr);

        if (catSpr) {
            catSpr->setPosition({ (MAZE_X + pos.x) * S, (MAZE_Y + pos.y) * S });
            w.draw(*catSpr);
        }

        if (!maskOk || !frameSpr || !mazeSpr)
            drawText(w, "Missing maze assets (assets/puzzles/Maze/)", SW / 2.f, SH / 2.f, 26,
                sf::Color(255, 120, 120), true);

        drawText(w, "WASD / Arrows: move   |   R: restart   |   Esc: close",
            HINT_X * S, 655.f, 17, sf::Color(235, 225, 210), true);

        if (solved)
            drawText(w, "ESCAPED!", HINT_X * S, SH / 2.f - 40.f, 64, sf::Color(90, 230, 120), true);
    }

    bool isSolved() const override { return solved; }
    bool isClosed() const override { return closed; }

private:
    // ---- مكان العناصر من maze.psd (بإحداثيات الـ PSD 1920x1080) ----
    static constexpr float S = 2.f / 3.f;     // PSD -> game
    static constexpr float SW = 1280.f, SH = 720.f;

    static constexpr float FRAME_X = 197.f, FRAME_Y = 0.f;   // mini puzzle's frame
    static constexpr float MAZE_X = 470.f, MAZE_Y = 230.f;   // maze.png (1061x735)

    // زرار الـ X (الحجر اللي فوق يمين الفريم)
    static constexpr float CLOSE_X = 1526.f, CLOSE_Y = 40.f, CLOSE_W = 180.f, CLOSE_H = 210.f;

    static constexpr float HINT_X = 197.f + 1538.f / 2.f;    // نص الفريم

    // ---- إحداثيات جوه صورة maze.png نفسها (بكسل) ----
    static constexpr float START_X = 432.f, START_Y = 689.f; // الدايرة اللي تحت
    static constexpr float GOAL_X = 935.f;                   // طرف الممر اللي جنب الباب
    static constexpr float GOAL_Y0 = 95.f, GOAL_Y1 = 225.f;

    static constexpr float CAT_R = 6.f;    // نصف قطر الـ collision للقطة
    static constexpr float CAT_H = 28.f;   // ارتفاع القطة المرسومة (بكسل في صورة المتاهة)
    static constexpr float SPEED = 170.f;  // بكسل/ثانية

    static constexpr const char* FRAME_PATH = "assets/puzzles/Maze/frame.png";
    static constexpr const char* MAZE_PATH = "assets/puzzles/Maze/maze.png";
    static constexpr const char* CAT_PATH = "assets/puzzles/Maze/cat1.png";

    const sf::Font& font;
    sf::FloatRect closeRect;

    std::optional<sf::Sprite> frameSpr, mazeSpr, catSpr;

    std::vector<std::uint8_t> mask;
    int mw = 0, mh = 0;
    bool maskOk = false;

    sf::Vector2f pos{ START_X, START_Y };  // مكان القطة جوه صورة المتاهة
    float solvedTimer = 0.f;
    bool solved = false;
    bool closed = false;

    void reset() {
        pos = { START_X, START_Y };
        solved = false;
        solvedTimer = 0.f;
    }

    bool opaqueAt(float x, float y) const {
        int ix = static_cast<int>(std::floor(x)), iy = static_cast<int>(std::floor(y));
        if (ix < 0 || iy < 0 || ix >= mw || iy >= mh) return false;
        return mask[static_cast<size_t>(iy) * mw + ix] != 0;
    }

    bool canStand(float x, float y) const {
        if (!opaqueAt(x, y)) return false;
        for (int k = 0; k < 8; k++) {
            float a = k * 3.14159265f / 4.f;
            if (!opaqueAt(x + std::cos(a) * CAT_R, y + std::sin(a) * CAT_R)) return false;
        }
        return true;
    }

    // حركة بخطوات صغيرة، كل محور لوحده (عشان القطة تنزلق على الحيطة)
    void moveBy(float dx, float dy) {
        int steps = std::max(1, static_cast<int>(std::ceil(std::max(std::fabs(dx), std::fabs(dy)) / 2.f)));
        float sx = dx / steps, sy = dy / steps;
        for (int i = 0; i < steps; i++) {
            if (canStand(pos.x + sx, pos.y)) pos.x += sx;
            if (canStand(pos.x, pos.y + sy)) pos.y += sy;
        }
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