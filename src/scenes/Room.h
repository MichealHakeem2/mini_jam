#pragma once

#include <algorithm>
#include <array>
#include <cstdint>
#include <iostream>
#include <memory>
#include <optional>
#include <string>
#include <vector>

#include <SFML/Graphics.hpp>

#include "Scene.h"
#include "../core/AssetManager.h"
#include "../core/AnimatedSprite.h"
#include "../core/GameState.h"
#include "../ui/HUD.h"
#include "../puzzle/SlidingPuzzle.h"
#include "../puzzle/ConnectPuzzle.h"
#include "../puzzle/TarotPuzzle.h"
#include "../puzzle/Dial_Lock_Puzzle.h"
#include "../MemoryPuzzle.h"
#include "../props/PushableBox.h"
#include "../../Player.h"
#include "../MazePuzzle.h"

// Spot "grid" codes:
//   0  = direct collection (press E)
//   3  = sliding puzzle 3x3
//   4  = connect puzzle
//   5  = tarot puzzle
//   6  = dial lock puzzle
class Room : public Scene {
public:

    Room(GameState& s, const sf::Font& f,
        const std::string& name,
        sf::Color bgColorInput,
        sf::Color groundColor = sf::Color(95, 145, 70),
        float floorTop = 600.f)
        : state(s),
        font(f),
        bgColor(bgColorInput),
        title(f, name, 32),
        hint(f, "A/D: Walk | Space: Jump | Shift/C: Stealth | Walk into crates to push | E: Interact", 17),
        hud(f),
        player({ 100.f, 500.f })
    {
        title.setPosition({ 20.f, 12.f });
        hint.setPosition({ 20.f, 52.f });

        floor.setSize({ 1280.f, 140.f });
        floor.setPosition({ 0.f, floorTop });
        floor.setFillColor(groundColor);

        floorEdge.setSize({ 1280.f, 6.f });
        floorEdge.setPosition({ 0.f, floorTop });
        floorEdge.setFillColor(lighten(groundColor, 45));

        solids.push_back(floor.getGlobalBounds());
        staticSolids.push_back(floor.getGlobalBounds());

        // Load the seven ingredient images
        const std::array<std::string, 7> paths = {
            "assets/props/collectables/aloevera.png",
            "assets/props/collectables/crow skull.png",
            "assets/props/collectables/eye.png",
            "assets/props/collectables/finger.png",
            "assets/props/collectables/horn.png",
            "assets/props/collectables/rosemary.png",
            "assets/props/collectables/slime.png"
        };

        for (int i = 0; i < 7; i++)
        {
            if (ingredientTextures[i].loadFromFile(paths[i]))
            {
                ingredientTextureLoaded[i] = true;
            }
            else
            {
                std::cout << "Failed to load ingredient image: "
                    << paths[i] << '\n';
            }
        }
    }

    void handleEvent(const sf::Event& e, sf::RenderWindow& w) override {

        if (const auto* m = e.getIf<sf::Event::MouseMoved>()) {
            mousePos = w.mapPixelToCoords(m->position);
        }

        if (puzzle) {
            puzzle->handleEvent(e, w);
            return;
        }

        if (frozen)
            return;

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

        if (bgAnim)
            bgAnim->update(dt);

        for (auto& a : decorAnim)
            a.update(dt);

        if (!frozen)
            updatePushables(dt);

        rebuildSolids();

        if (!frozen) {
            player.update(dt, solids, platforms);
            isOnGround = player.isOnGround();
        }

        updateWorld(dt);

        if (puzzle) {

            puzzle->update(dt);

            if (!puzzleResolved && puzzle->isSolved()) {

                puzzleResolved = true;

                if (activeDoor >= 0) {

                    doors[activeDoor].puzzleSolved = true;

                    pendingDoorTarget = doors[activeDoor].target;
                    pendingDoorTransition = true;
                }

                else if (activeSpot >= 0) {

                    const int ing = spots[activeSpot].ingredient;

                    if (ing >= 0 && ing < 7) {
                        state.ingredientPuzzlesSolved[ing] = true;
                        state.ingredients[ing] = true;
                    }
                }

                else {
                    onPuzzleSolved();
                }
            }

            // The puzzle closes itself shortly after being solved
            // (or when the player presses Close)
            if (puzzle->isClosed()) {

                puzzle.reset();

                activeSpot = -1;
                activeDoor = -1;

                frozen = false;
                puzzleResolved = false;

                if (pendingDoorTransition) {

                    pendingDoorTransition = false;

                    SceneId target = pendingDoorTarget;
                    state.goTo(target);

                    return;
                }
            }
        }
    }

    void draw(sf::RenderWindow& w) override {

        w.clear(bgColor);

        if (bg)
            w.draw(*bg);

        if (bgAnim)
            bgAnim->draw(w);

        for (const auto& p : platformShapes)
            w.draw(p);

        for (const auto& d : decor)
            w.draw(d);

        for (auto& a : decorAnim)
            a.draw(w);

        for (const auto& b : boxShapes)
            w.draw(b);

        for (const auto& b : pushables)
            b.draw(w);

        for (const auto& d : doors)
            if (d.sprite)
                w.draw(*d.sprite);

        // Draw ingredient images
        for (int i = 0; i < static_cast<int>(spots.size()); i++) {

            int index = spots[i].ingredient;

            if (index < 0 || index >= 7)
                continue;

            if (state.ingredients[index])
                continue;

            if (ingredientTextureLoaded[index]) {

                sf::Sprite sprite(ingredientTextures[index]);

                sprite.setPosition(spots[i].shape.getPosition());

                sf::Vector2u textureSize =
                    ingredientTextures[index].getSize();

                sf::Vector2f spotSize =
                    spots[i].shape.getSize();

                if (textureSize.x > 0 && textureSize.y > 0) {

                    sprite.setScale({
                        spotSize.x / static_cast<float>(textureSize.x),
                        spotSize.y / static_cast<float>(textureSize.y)
                        });
                }

                w.draw(sprite);
            }
            else {
                w.draw(spots[i].shape);
            }
        }

        drawWorld(w);

        player.draw(w);

        for (const auto& d : doors)
            if (near(d.shape))
                w.draw(d.label);
        // Bigger transparent top bar
        sf::RectangleShape topBar({ 1280.f, 165.f });
        topBar.setPosition({ 0.f, 0.f });
        topBar.setFillColor(sf::Color(15, 15, 25, 145));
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

    static sf::Color lighten(sf::Color c, int amount) {

        auto bump = [amount](std::uint8_t v) {
            int n = static_cast<int>(v) + amount;

            return static_cast<std::uint8_t>(
                n > 255 ? 255 : n
                );
            };

        return sf::Color(
            bump(c.r),
            bump(c.g),
            bump(c.b),
            c.a
        );
    }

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

        std::optional<sf::Sprite> sprite;
    };

    void setBackground(const std::string& path) {

        if (!bgTex.loadFromFile(path))
            return;

        bg = std::make_unique<sf::Sprite>(bgTex);

        float width = static_cast<float>(bgTex.getSize().x);
        float height = static_cast<float>(bgTex.getSize().y);

        float sx = 1280.f / width;
        float sy = 720.f / height;

        float scale = sx < sy ? sx : sy;

        bg->setScale({ scale, scale });

        bg->setPosition({
            (1280.f - width * scale) / 2.f,
            (720.f - height * scale) / 2.f
            });
    }

    void setAnimatedBackground(std::vector<std::string> frames) {
        bgAnim = std::make_unique<AnimatedSprite>(std::move(frames), 6.f);
        if (bgAnim->valid())
            bgAnim->fit(0.f, 0.f, 1280.f, 720.f);
        else
            bgAnim.reset();
    }

    void addProp(const std::string& path, float x, float y, float scale = 1.f) {
        const sf::Texture* t = AssetManager::get(path);
        if (!t) return;

        sf::Sprite s(*t);
        s.setPosition({ x, y });
        s.setScale({ scale, scale });
        decor.push_back(s);
    }

    void addPropFit(const std::string& path, float x, float y, float w, float h) {
        const sf::Texture* t = AssetManager::get(path);
        if (!t) return;

        sf::Vector2u size = t->getSize();
        if (size.x == 0 || size.y == 0) return;

        float s = std::min(w / static_cast<float>(size.x),
            h / static_cast<float>(size.y));

        sf::Sprite sp(*t);
        sp.setScale({ s, s });
        sp.setPosition({
            x + (w - size.x * s) * 0.5f,
            y + (h - size.y * s) * 0.5f
            });
        decor.push_back(sp);
    }

    void addAnimatedProp(std::vector<std::string> frames,
        float x, float y, float w, float h, float fps = 8.f) {
        AnimatedSprite a(std::move(frames), fps);
        if (!a.valid()) return;
        a.fit(x, y, w, h);
        decorAnim.push_back(std::move(a));
    }

    void addBox(float x, float y, float width, float height,
        sf::Color color = sf::Color(145, 100, 55, 225)) {

        sf::RectangleShape r({ width, height });

        r.setPosition({ x, y });
        r.setFillColor(color);
        r.setOutlineThickness(2.f);
        r.setOutlineColor(sf::Color(70, 45, 25));

        boxShapes.push_back(r);

        staticSolids.push_back(
            sf::FloatRect(r.getPosition(), r.getSize())
        );

        rebuildSolids();
    }

    void addWall(float x, float y, float width, float height) {

        staticSolids.push_back(
            sf::FloatRect({ x, y }, { width, height })
        );

        rebuildSolids();
    }

    void addPlatform(float x, float y, float width,
        float height = 16.f,
        sf::Color color = sf::Color(165, 115, 70, 230)) {

        sf::RectangleShape r({ width, height });

        r.setPosition({ x, y });
        r.setFillColor(sf::Color(color.r, color.g, color.b, 60));
        r.setOutlineThickness(2.f);
        r.setOutlineColor(sf::Color(85, 55, 30, 120));

        platformShapes.push_back(r);

        platforms.push_back(
            sf::FloatRect(r.getPosition(), r.getSize())
        );
    }

    void addPushableBox(float x, float y, float width, float height) {

        pushables.push_back(
            PushableBox(x, y, width, height)
        );

        rebuildSolids();
    }
    void addPushableImage(const std::string& path, float x, float y, float width, float height) {

        const sf::Texture* t = AssetManager::get(path);
        if (!t)
            return;

        PushableBox box(x, y, width, height);
        box.setTexture(t);
        pushables.push_back(std::move(box));

        rebuildSolids();
    }

    void rebuildSolids() {

        solids.clear();

        for (int i = 0; i < static_cast<int>(staticSolids.size()); i++)
            solids.push_back(staticSolids[i]);

        for (int i = 0; i < static_cast<int>(pushables.size()); i++)
            solids.push_back(pushables[i].getBounds());
    }

    void updatePushables(float dt) {

        if (!player.isOnGround())
            return;

        float dir = 0.f;

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left))
            dir -= 1.f;

        if (sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right))
            dir += 1.f;

        if (dir == 0.f)
            return;

        sf::FloatRect pb = player.getBounds();

        for (int i = 0; i < static_cast<int>(pushables.size()); i++) {

            sf::FloatRect bb = pushables[i].getBounds();

            float overlapY =
                std::min(
                    pb.position.y + pb.size.y,
                    bb.position.y + bb.size.y
                ) -
                std::max(
                    pb.position.y,
                    bb.position.y
                );

            if (overlapY < 20.f)
                continue;

            float playerLeft = pb.position.x;
            float playerRight = playerLeft + pb.size.x;

            float boxLeft = bb.position.x;
            float boxRight = boxLeft + bb.size.x;

            bool touching = false;

            if (dir > 0.f)
                touching = playerRight >= boxLeft - 6.f &&
                playerRight <= boxLeft + 12.f;
            else
                touching = playerLeft <= boxRight + 6.f &&
                playerLeft >= boxRight - 12.f;

            if (!touching)
                continue;

            pushables[i].moveBox(
                dir * 165.f * dt,
                staticSolids,
                pushables,
                1280.f
            );

            break;
        }
    }

    void addDoor(float x, float y, float width, float height,
        SceneId targetScene, const std::string& text,
        bool needsPuzzle = false,
        const std::string& texPath = "") {

        sf::RectangleShape r({ width, height });

        r.setPosition({ x, y });
        r.setFillColor(sf::Color(70, 45, 30, 60));
        r.setOutlineThickness(2.f);
        r.setOutlineColor(sf::Color(220, 190, 130, 120));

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

        if (!texPath.empty()) {
            const sf::Texture* tex = AssetManager::get(texPath);
            if (tex != nullptr) {
                sf::Vector2u sz = tex->getSize();
                float s = std::min(
                    width / static_cast<float>(sz.x),
                    height / static_cast<float>(sz.y));

                sf::Sprite sp(*tex);
                sp.setScale({ s, s });
                sp.setPosition({
                    x + (width - sz.x * s) * 0.5f,
                    y + (height - sz.y * s) * 0.5f
                    });
                doors.back().sprite = sp;
            }
        }
    }

    void addSpot(float x, float y, float width, float height,
        int ingredient, int grid) {

        if (ingredient < 0 || ingredient >= 7)
            return;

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

        if (state.ingredientPuzzlesSolved[ingredient]) {
            sp.shape.setOutlineColor(sf::Color(120, 240, 140));
            sp.shape.setOutlineThickness(3.f);
        }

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

        return expanded.findIntersection(
            player.getBounds()
        ).has_value();
    }

    bool interactDoors() {

        for (int i = 0; i < static_cast<int>(doors.size()); i++) {

            if (!near(doors[i].shape))
                continue;

            if (doors[i].requiresPuzzle &&
                !doors[i].puzzleSolved) {

                puzzle = std::make_unique<SlidingPuzzle>(font, 3);

                activeDoor = i;
                activeSpot = -1;

                frozen = true;

                return true;
            }

            state.goTo(doors[i].target);

            return true;
        }

        return false;
    }

    void interactSpots() {

        for (int i = 0; i < static_cast<int>(spots.size()); i++) {

            int ingredient = spots[i].ingredient;

            if (ingredient < 0 || ingredient >= 7)
                continue;

            if (state.ingredients[ingredient] ||
                !near(spots[i].shape))
                continue;

            if (!state.bookOpened)
                return;

            // Direct collection for grid 0
            if (spots[i].grid == 0 ||
                state.ingredientPuzzlesSolved[ingredient]) {

                state.ingredients[ingredient] = true;
            }
            else if (player.isOnGround()) {

                if (spots[i].grid == 6) {

                    // Memory puzzle
                    puzzle = std::make_unique<MemoryPuzzle>(font);
                }
                else if (spots[i].grid == 5) {

                    // Tarot puzzle
                    puzzle = std::make_unique<TarotPuzzle>(font);
                }
                else if (spots[i].grid == 4) {

                    // Connect puzzle
                    puzzle = std::make_unique<ConnectPuzzle>(font);
                }
                else if (spots[i].grid == 8) {

                    // Dial lock puzzle
                    puzzle = std::make_unique<DialLockPuzzle>(font);
                }
                else if (spots[i].grid == 7) {

                    // Maze puzzle
                    puzzle = std::make_unique<MazePuzzle>(font);
                }
                else {

                    // Sliding puzzle (grid = size)
                    puzzle = std::make_unique<SlidingPuzzle>(
                        font,
                        spots[i].grid
                    );
                }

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

    virtual void onPuzzleSolved() {}

    bool wantsMouse() const override {
        return puzzle != nullptr;
    }

    virtual void updateWorld(float) {}

    virtual void drawWorld(sf::RenderWindow&) {}

    virtual std::string extraHudInfo() const {
        return "";
    }

    virtual std::string prompt() const {

        for (int i = 0; i < static_cast<int>(doors.size()); i++) {

            if (near(doors[i].shape)) {

                if (doors[i].requiresPuzzle &&
                    !doors[i].puzzleSolved) {

                    return "Press E: Solve puzzle to enter " +
                        doors[i].name;
                }

                return "Press E: Go to " + doors[i].name;
            }
        }

        for (int i = 0; i < static_cast<int>(spots.size()); i++) {

            int ingredient = spots[i].ingredient;

            if (ingredient < 0 || ingredient >= 7)
                continue;

            if (state.ingredients[ingredient] ||
                !near(spots[i].shape))
                continue;

            if (!state.bookOpened)
                return "Read the book first!";

            if (spots[i].grid == 0 ||
                state.ingredientPuzzlesSolved[ingredient])
                return "Press E to collect ingredient";

            if (!player.isOnGround())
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
    std::unique_ptr<AnimatedSprite> bgAnim;

    std::vector<sf::Sprite> decor;
    std::vector<AnimatedSprite> decorAnim;

    // Ingredient textures must stay alive while sprites use them
    std::array<sf::Texture, 7> ingredientTextures;

    bool ingredientTextureLoaded[7] = {
        false, false, false, false, false, false, false
    };

    sf::RectangleShape floor;
    sf::RectangleShape floorEdge;

    Player player;

    std::vector<sf::FloatRect> solids;
    std::vector<sf::FloatRect> staticSolids;
    std::vector<sf::FloatRect> platforms;

    std::vector<sf::RectangleShape> boxShapes;
    std::vector<sf::RectangleShape> platformShapes;

    std::vector<PushableBox> pushables;

    std::vector<Door> doors;
    std::vector<Spot> spots;

    std::unique_ptr<Puzzle> puzzle;

    sf::Vector2f mousePos{ 0.f, 0.f };

    int activeSpot = -1;
    int activeDoor = -1;

    bool frozen = false;
    bool isOnGround = true;

    bool puzzleResolved = false;

    bool pendingDoorTransition = false;
    SceneId pendingDoorTarget = SceneId::Start;
};
