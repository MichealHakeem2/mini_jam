#pragma once
#include <memory>
#include <string>
#include <vector>
#include "Scene.h"
#include "../core/GameState.h"
#include "../ui/HUD.h"
#include "../puzzle/SlidingPuzzle.h"

class Room : public Scene {
public:
    Room(GameState& s, const sf::Font& f, const std::string& name, sf::Color bgColorInput)
        : state(s), font(f), bgColor(bgColorInput), title(f, name, 32),
        hint(f, "Click or press E on doors/objects | G: Game Over", 18),
        hud(f)
    {
        title.setPosition({ 20.f, 12.f });
        hint.setPosition({ 20.f, 52.f });
        floor.setSize({ 1280.f, 120.f });
        floor.setPosition({ 0.f, floorY });
        floor.setFillColor(sf::Color(0, 0, 0, 120));
    }

    void handleEvent(const sf::Event& e, sf::RenderWindow& w) override {
        if (const auto* m = e.getIf<sf::Event::MouseMoved>()) {
            mousePos = w.mapPixelToCoords(m->position);
        }
        if (puzzle) {
            puzzle->handleEvent(e, w);
            return;
        }
        if (frozen) return;

        if (const auto* m = e.getIf<sf::Event::MouseButtonPressed>()) {
            if (m->button == sf::Mouse::Button::Left) {
                mousePos = w.mapPixelToCoords(m->position);
                if (!onInteract()) {
                    if (!interactDoors()) interactSpots();
                }
            }
        }
        if (const auto* k = e.getIf<sf::Event::KeyPressed>()) {
            if (k->code == sf::Keyboard::Key::E) {
                mousePos = w.mapPixelToCoords(sf::Mouse::getPosition(w));
                if (!onInteract()) {
                    if (!interactDoors()) interactSpots();
                }
            }
        }
    }

    void update(float) override {
        if (puzzle) {
            if (puzzle->isSolved()) state.ingredients[spots[activeSpot].ingredient] = true;
            if (puzzle->isClosed()) {
                puzzle.reset();
                activeSpot = -1;
                frozen = false;
            }
        }
    }

    void draw(sf::RenderWindow& w) override {
        w.clear(bgColor);
        if (bg) {
            w.draw(*bg);
        }
        else {
            w.draw(floor);
        }

        for (int i = 0; i < doors.size(); i++) {
            w.draw(doors[i].shape);
            w.draw(doors[i].label);
        }
        for (int i = 0; i < spots.size(); i++) {
            if (!state.ingredients[spots[i].ingredient]) {
                w.draw(spots[i].shape);
            }
        }
        drawWorld(w);

        sf::RectangleShape topBar({ 1280.f, 125.f });
        topBar.setFillColor(sf::Color(15, 15, 25, 190));
        w.draw(topBar);

        w.draw(title);
        w.draw(hint);
        hud.draw(w, state, prompt());
        if (puzzle) puzzle->draw(w);
    }

protected:
    struct Spot {
        sf::RectangleShape shape;
        int ingredient;
        int grid;
    };

    struct Door {
        sf::RectangleShape shape;
        sf::Text label;
        SceneId target;
        std::string name;
    };

    void setBackground(const std::string& path) {
        if (!bgTex.loadFromFile(path)) return;
        bg = std::make_unique<sf::Sprite>(bgTex);
        float w = (float)bgTex.getSize().x;
        float h = (float)bgTex.getSize().y;
        float sx = 1280.f / w;
        float sy = 720.f / h;
        float scale = sx < sy ? sx : sy;
        bg->setScale({ scale, scale });
        bg->setPosition({ (1280.f - w * scale) / 2.f, (720.f - h * scale) / 2.f });
    }

    void addDoor(float x, float y, float width, float height, SceneId targetScene, const std::string& text) {
        sf::RectangleShape r({ width, height });
        r.setPosition({ x, y });
        r.setFillColor(sf::Color(70, 45, 30, 210));
        r.setOutlineThickness(2.f);
        r.setOutlineColor(sf::Color(220, 190, 130));

        sf::Text t(font, text, 18);
        t.setFillColor(sf::Color::White);
        t.setOutlineThickness(2.f);
        t.setOutlineColor(sf::Color::Black);
        t.setPosition({ x, y - 26.f });

        doors.push_back({ r, t, targetScene, text });
    }

    void addSpot(float x, float y, float width, float height, int ingredient, int grid) {
        Spot sp;
        sp.shape.setSize({ width, height });
        sp.shape.setPosition({ x, y });
        sp.shape.setFillColor(grid == 0 ? sf::Color(245, 215, 70) : sf::Color(165, 115, 55));
        sp.shape.setOutlineThickness(2.f);
        sp.shape.setOutlineColor(sf::Color::White);
        sp.ingredient = ingredient;
        sp.grid = grid;
        spots.push_back(sp);
    }

    bool near(const sf::RectangleShape& r, float range = 65.f) const {
        if (r.getGlobalBounds().contains(mousePos)) return true;
        sf::Vector2f b = r.getPosition() + r.getSize() / 2.f;
        float dx = mousePos.x - b.x;
        float dy = mousePos.y - b.y;
        return dx * dx + dy * dy < range * range;
    }

    bool interactDoors() {
        for (int i = 0; i < doors.size(); i++) {
            if (near(doors[i].shape)) {
                state.goTo(doors[i].target);
                return true;
            }
        }
        return false;
    }

    void interactSpots() {
        for (int i = 0; i < spots.size(); i++) {
            if (state.ingredients[spots[i].ingredient] || !near(spots[i].shape)) continue;
            if (!state.bookOpened) return;
            if (spots[i].grid == 0) {
                state.ingredients[spots[i].ingredient] = true;
            }
            else if (isOnGround) {
                puzzle = std::make_unique<SlidingPuzzle>(font, spots[i].grid);
                activeSpot = i;
                frozen = true;
            }
            return;
        }
    }

    virtual bool onInteract() { return false; }
    virtual void drawWorld(sf::RenderWindow&) {}

    virtual std::string prompt() const {
        for (int i = 0; i < doors.size(); i++) {
            if (near(doors[i].shape)) return "Click or Press E: " + doors[i].name;
        }
        for (int i = 0; i < spots.size(); i++) {
            if (state.ingredients[spots[i].ingredient] || !near(spots[i].shape)) continue;
            if (!state.bookOpened) return "Read the book first";
            return spots[i].grid == 0 ? "Click or Press E to collect" : "Click or Press E to open";
        }
        return "";
    }

    GameState& state;
    const sf::Font& font;
    sf::Color bgColor;
    sf::Text title;
    sf::Text hint;
    HUD hud;
    sf::Texture bgTex;
    std::unique_ptr<sf::Sprite> bg;
    sf::RectangleShape floor;
    std::vector<Door> doors;
    std::vector<Spot> spots;
    std::unique_ptr<SlidingPuzzle> puzzle;
    sf::Vector2f mousePos{ 0.f, 0.f };
    int activeSpot = -1;
    bool frozen = false;
    bool isOnGround = true;
    const float floorY = 600.f;
};
