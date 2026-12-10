
#pragma once

#include <memory>
#include <string>
#include <vector>

#include "Scene.h"
#include "../core/GameState.h"
#include "../ui/HUD.h"
#include "../puzzle/SlidingPuzzle.h"
#include "../../Player.h"

class Room : public Scene {
public:

    Room(GameState& s, const sf::Font& f,
        const std::string& name, sf::Color bgColorInput)
        : state(s),
        font(f),
        bgColor(bgColorInput),
        title(f, name, 32),
        hint(f, "A/D: Walk | Space: Jump | Shift/C: Stealth | W/S: Climb | E: Interact", 17),
        hud(f),
        player({ 100.f, 500.f })
    {
        title.setPosition({ 20.f, 12.f });
        hint.setPosition({ 20.f, 52.f });

        floor.setSize({ 1280.f, 120.f });
        floor.setPosition({ 0.f, floorY });
        floor.setFillColor(sf::Color(0, 0, 0, 120));

        solids.push_back(floor.getGlobalBounds());
    }

    void handleEvent(const sf::Event& e, sf::RenderWindow& w) override {

        if (const auto* m = e.getIf<sf::Event::MouseMoved>()) {
            mousePos = w.mapPixelToCoords(m->position);
        }

        // Puzzle receives events while open
        if (puzzle) {
            puzzle->handleEvent(e, w);
            return;
        }

        if (frozen) return;

        if (const auto* m = e.getIf<sf::Event::MouseButtonPressed>()) {
            if (m->button == sf::Mouse::Button::Left) {
                mousePos = w.mapPixelToCoords(m->position);

                if (!onInteract()) {
                    if (!interactDoors())
                        interactSpots();
                }
            }
        }

        if (const auto* k = e.getIf<sf::Event::KeyPressed>()) {
            if (k->code == sf::Keyboard::Key::E) {

                if (!onInteract()) {
                    if (!interactDoors())
                        interactSpots();
                }
            }
        }
    }

    void update(float dt) override {

        if (!frozen) {

            player.update(dt, solids, platforms, ladders);

            isOnGround = player.isOnGround();

            if (player.consumeFallDamage()) {

                if (state.hearts > 0)
                    state.hearts--;

                if (state.hearts <= 0) {
                    state.goTo(SceneId::GameOver);
                    return;
                }
            }
        }

        updateWorld(dt);

        if (puzzle) {

            if (puzzle->isSolved()) {

                // Puzzle belongs to a door
                if (activeDoor >= 0) {

                    doors[activeDoor].puzzleSolved = true;

                    SceneId target = doors[activeDoor].target;

                    puzzle.reset();

                    activeDoor = -1;
                    activeSpot = -1;
                    frozen = false;

                    state.goTo(target);
                    return;
                }

                // Puzzle belongs to an ingredient
                if (activeSpot >= 0) {
                    state.ingredients[spots[activeSpot].ingredient] = true;
                }
            }

            // Player closed puzzle without solving
            if (puzzle && puzzle->isClosed()) {

                puzzle.reset();

                activeSpot = -1;
                activeDoor = -1;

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

        for (const auto& l : ladderShapes)
            w.draw(l);

        for (const auto& p : platformShapes)
            w.draw(p);

        for (const auto& b : boxShapes)
            w.draw(b);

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

        player.draw(w);

        sf::RectangleShape topBar({ 1280.f, 125.f });
        topBar.setFillColor(sf::Color(15, 15, 25, 190));

        w.draw(topBar);

        w.draw(title);
        w.draw(hint);

        hud.draw(
            w,
            state,
            prompt(),
            player.isStealth(),
            extraHudInfo()
        );

        if (puzzle)
            puzzle->draw(w);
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

        bool requiresPuzzle = false;
        bool puzzleSolved = false;
    };

    void setBackground(const std::string& path) {

        if (!bgTex.loadFromFile(path))
            return;

        bg = std::make_unique<sf::Sprite>(bgTex);

        float w = (float)bgTex.getSize().x;
        float h = (float)bgTex.getSize().y;

        float sx = 1280.f / w;
        float sy = 720.f / h;

        float scale = sx < sy ? sx : sy;

        bg->setScale({ scale, scale });

        bg->setPosition({
            (1280.f - w * scale) / 2.f,
            (720.f - h * scale) / 2.f
            });
    }

    void addBox(float x, float y, float width, float height,
        sf::Color color = sf::Color(145, 100, 55, 225)) {

        sf::RectangleShape r({ width, height });

        r.setPosition({ x, y });
        r.setFillColor(color);
        r.setOutlineThickness(2.f);
        r.setOutlineColor(sf::Color(70, 45, 25));

        boxShapes.push_back(r);

        solids.push_back(sf::FloatRect(r.getPosition(), r.getSize()));
    }

    void addPlatform(float x, float y, float width,
        float height = 16.f,
        sf::Color color = sf::Color(165, 115, 70, 230)) {

        sf::RectangleShape r({ width, height });

        r.setPosition({ x, y });
        r.setFillColor(color);
        r.setOutlineThickness(2.f);
        r.setOutlineColor(sf::Color(85, 55, 30));

        platformShapes.push_back(r);

        platforms.push_back(sf::FloatRect(r.getPosition(), r.getSize()));
    }

    void addLadder(float x, float y, float width, float height,
        sf::Color color = sf::Color(180, 145, 80, 175)) {

        sf::RectangleShape r({ width, height });

        r.setPosition({ x, y });
        r.setFillColor(color);
        r.setOutlineThickness(2.f);
        r.setOutlineColor(sf::Color(220, 190, 115));

        ladderShapes.push_back(r);

        ladders.push_back(sf::FloatRect(r.getPosition(), r.getSize()));
    }

    void addDoor(float x, float y, float width, float height,
        SceneId targetScene, const std::string& text,
        bool needsPuzzle = false) {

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

        doors.push_back({
            r,
            t,
            targetScene,
            text,
            needsPuzzle,
            false
            });
    }

    void addSpot(float x, float y, float width, float height,
        int ingredient, int grid) {

        Spot sp;

        sp.shape.setSize({ width, height });
        sp.shape.setPosition({ x, y });

        sp.shape.setFillColor(
            grid == 0
            ? sf::Color(245, 215, 70)
            : sf::Color(165, 115, 55)
        );

        sp.shape.setOutlineThickness(2.f);
        sp.shape.setOutlineColor(sf::Color::White);

        sp.ingredient = ingredient;
        sp.grid = grid;

        spots.push_back(sp);
    }

    bool near(const sf::RectangleShape& r, float padding = 45.f) const {

        sf::FloatRect target = r.getGlobalBounds();

        sf::FloatRect expanded(
            {
                target.position.x - padding,
                target.position.y - padding
            },
            {
                target.size.x + padding * 2.f,
                target.size.y + padding * 2.f
            }
        );

        return expanded.findIntersection(player.getBounds()).has_value();
    }

    bool interactDoors() {

        for (int i = 0; i < doors.size(); i++) {

            if (!near(doors[i].shape))
                continue;

            // Door requires puzzle
            if (doors[i].requiresPuzzle && !doors[i].puzzleSolved) {

                puzzle = std::make_unique<SlidingPuzzle>(font, 3);

                activeDoor = i;
                activeSpot = -1;

                frozen = true;

                return true;
            }

            // Enter door
            state.goTo(doors[i].target);

            return true;
        }

        return false;
    }

    void interactSpots() {

        for (int i = 0; i < spots.size(); i++) {

            if (state.ingredients[spots[i].ingredient] ||
                !near(spots[i].shape))
                continue;

            if (!state.bookOpened)
                return;

            if (spots[i].grid == 0) {

                state.ingredients[spots[i].ingredient] = true;
            }
            else if (player.isOnGround() && !player.isClimbing()) {

                puzzle = std::make_unique<SlidingPuzzle>(
                    font,
                    spots[i].grid
                );

                activeSpot = i;
                activeDoor = -1;

                frozen = true;
            }

            return;
        }
    }

    virtual bool onInteract() {
        return false;
    }

    virtual void updateWorld(float) {}

    virtual void drawWorld(sf::RenderWindow&) {}

    virtual std::string extraHudInfo() const {
        return "";
    }

    virtual std::string prompt() const {

        for (int i = 0; i < doors.size(); i++) {

            if (near(doors[i].shape)) {

                if (doors[i].requiresPuzzle &&
                    !doors[i].puzzleSolved) {

                    return "Press E: Solve puzzle to enter " +
                        doors[i].name;
                }

                return "Press E: Go to " + doors[i].name;
            }
        }

        for (int i = 0; i < spots.size(); i++) {

            if (state.ingredients[spots[i].ingredient] ||
                !near(spots[i].shape))
                continue;

            if (!state.bookOpened)
                return "Read the book first!";

            if (spots[i].grid == 0)
                return "Press E to collect ingredient";

            if (!player.isOnGround() || player.isClimbing())
                return "Stand on ground to open puzzle";

            return "Press E to open puzzle";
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

    Player player;

    std::vector<sf::FloatRect> solids;
    std::vector<sf::FloatRect> platforms;
    std::vector<sf::FloatRect> ladders;

    std::vector<sf::RectangleShape> boxShapes;
    std::vector<sf::RectangleShape> platformShapes;
    std::vector<sf::RectangleShape> ladderShapes;

    std::vector<Door> doors;
    std::vector<Spot> spots;

    std::unique_ptr<SlidingPuzzle> puzzle;

    sf::Vector2f mousePos{ 0.f, 0.f };

    int activeSpot = -1;
    int activeDoor = -1;

    bool frozen = false;
    bool isOnGround = true;

    const float floorY = 600.f;
};
