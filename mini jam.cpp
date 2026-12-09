
#include <SFML/Graphics.hpp>
#include <optional>
#include "core/GameState.h"
#include "scenes/SceneManager.h"
using namespace std;
using namespace sf;
int main()
{
    RenderWindow window(VideoMode({ 1280, 720 }), "Game");
    window.setFramerateLimit(60);

    Font font;
    if (!font.openFromFile("C:/Windows/Fonts/arial.ttf"))
        return -1;

    GameState state;
    SceneManager scenes(state, font);
    Clock clock;

    while (window.isOpen())
    {
        float dt = clock.restart().asSeconds();

        while (const optional event = window.pollEvent())
#include <vector>

#include "Parrot.h"
#include "Bat.h"
#include "Spider.h"
#include "Witch.h"
#include "HealthSystem.h"

int main()
{
    // =========================================
    // WINDOW
    // =========================================

    sf::RenderWindow window(
        sf::VideoMode({ 1000u, 600u }),
        "Stealth Game - Enemy AI Test"
    );

    window.setFramerateLimit(60);

    // =========================================
    // FLOOR
    // =========================================

    sf::RectangleShape floor({ 1000.f, 40.f });

    floor.setPosition({ 0.f, 520.f });
    floor.setFillColor(sf::Color(90, 70, 50));

    // =========================================
    // PLATFORMS
    // =========================================

    std::vector<sf::FloatRect> platforms;
    std::vector<sf::RectangleShape> platformShapes;

    auto addPlatform = [&](float x, float y, float width)
        {
            sf::FloatRect rect(
                { x, y },
                { width, 18.f }
            );

            platforms.push_back(rect);

            sf::RectangleShape shape(rect.size);

            shape.setPosition(rect.position);
            shape.setFillColor(sf::Color(155, 105, 65));

            shape.setOutlineThickness(2.f);
            shape.setOutlineColor(sf::Color(95, 65, 40));

            platformShapes.push_back(shape);
        };

    // Ascending platforms

    addPlatform(360.f, 460.f, 100.f);
    addPlatform(435.f, 410.f, 100.f);
    addPlatform(510.f, 360.f, 100.f);
    addPlatform(585.f, 310.f, 100.f);

    // =========================================
    // SOLID OBJECTS
    // =========================================

    std::vector<sf::FloatRect> solids = platforms;

    // Crate

    sf::FloatRect crate(
        { 130.f, 440.f },
        { 70.f, 80.f }
    );

    solids.push_back(crate);

    sf::RectangleShape crateShape(crate.size);

    crateShape.setPosition(crate.position);
    crateShape.setFillColor(sf::Color(150, 110, 60));

    // =========================================
    // PLAYER
    // =========================================

    const sf::Vector2f playerStart(80.f, 480.f);

    sf::RectangleShape player({ 30.f, 40.f });

    player.setPosition(playerStart);
    player.setFillColor(sf::Color(80, 160, 255));

    const float normalHeight = 40.f;
    const float crouchHeight = 20.f;

    float playerSpeed = 180.f;
    float crouchSpeed = 80.f;

    float gravity = 900.f;
    float jumpForce = -430.f;

    float velocityY = 0.f;

    bool grounded = false;
    bool crouching = false;

    // =========================================
    // HEALTH
    // =========================================

    HealthSystem health;

    bool gameOver = false;

    // =========================================
    // ENEMIES
    // =========================================

    Parrot parrot(
        { 800.f, 480.f },
        700.f,
        920.f
    );

    // Bat above the platforms
    Bat bat({ 635.f, 170.f });

    Spider spider({
        {250.f, 505.f},
        {330.f, 505.f},
        {330.f, 400.f}
        });

    Witch witch(
        { 950.f, 480.f },
        false
    );

    // =========================================
    // RESET GAME
    // =========================================

    auto resetGame = [&]()
        {
            health.reset();

            parrot.reset();
            bat.reset();
            spider.reset();
            witch.reset();

            player.setPosition(playerStart);
            player.setSize({ 30.f, normalHeight });

            velocityY = 0.f;

            grounded = false;
            crouching = false;

            gameOver = false;

            window.setTitle(
                "Stealth Game - Enemy AI Test"
            );
        };

    // =========================================
    // CLOCK
    // =========================================

    sf::Clock clock;

    // =========================================
    // GAME LOOP
    // =========================================

    while (window.isOpen())
    {
        // =====================================
        // EVENTS
        // =====================================

        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            scenes.handleEvent(*event, window);
        }

        scenes.update(dt);
        scenes.draw(window);
        window.display();
    }
            }

            if (const auto* key =
                event->getIf<sf::Event::KeyPressed>())
            {
                // Restart
                if (gameOver &&
                    key->code == sf::Keyboard::Key::R)
                {
                    resetGame();
                }

                // Jump
                if (!gameOver &&
                    grounded &&
                    !crouching &&
                    (key->code == sf::Keyboard::Key::Space ||
                        key->code == sf::Keyboard::Key::W ||
                        key->code == sf::Keyboard::Key::Up))
                {
                    velocityY = jumpForce;
                    grounded = false;
                }
            }
        }

        float dt = clock.restart().asSeconds();

        if (dt > 0.05f)
            dt = 0.05f;

        // =====================================
        // UPDATE
        // =====================================

        if (!gameOver)
        {
            // =================================
            // CROUCH
            // =================================

            bool wantCrouch =
                sf::Keyboard::isKeyPressed(
                    sf::Keyboard::Key::LShift
                );

            if (wantCrouch != crouching)
            {
                crouching = wantCrouch;

                // Keep player's bottom in the same position
                float bottom =
                    player.getPosition().y +
                    player.getSize().y;

                float newHeight =
                    crouching ? crouchHeight : normalHeight;

                player.setSize({ 30.f, newHeight });

                player.setPosition({
                    player.getPosition().x,
                    bottom - newHeight
                    });
            }

            // =================================
            // HORIZONTAL MOVEMENT
            // =================================

            float speed =
                crouching ? crouchSpeed : playerSpeed;

            if (sf::Keyboard::isKeyPressed(
                sf::Keyboard::Key::A) ||
                sf::Keyboard::isKeyPressed(
                    sf::Keyboard::Key::Left))
            {
                player.move({ -speed * dt, 0.f });
            }

            if (sf::Keyboard::isKeyPressed(
                sf::Keyboard::Key::D) ||
                sf::Keyboard::isKeyPressed(
                    sf::Keyboard::Key::Right))
            {
                player.move({ speed * dt, 0.f });
            }

            // Keep player inside the room

            sf::Vector2f playerPosition =
                player.getPosition();

            if (playerPosition.x < 0.f)
            {
                player.setPosition({
                    0.f,
                    playerPosition.y
                    });
            }

            if (playerPosition.x + player.getSize().x > 1000.f)
            {
                player.setPosition({
                    1000.f - player.getSize().x,
                    playerPosition.y
                    });
            }

            // =================================
            // GRAVITY AND JUMP
            // =================================

            float previousBottom =
                player.getPosition().y +
                player.getSize().y;

            velocityY += gravity * dt;

            player.move({ 0.f, velocityY * dt });

            grounded = false;

            float currentBottom =
                player.getPosition().y +
                player.getSize().y;

            // ---------------------------------
            // FLOOR COLLISION
            // ---------------------------------

            if (velocityY >= 0.f &&
                previousBottom <= 520.f &&
                currentBottom >= 520.f)
            {
                player.setPosition({
                    player.getPosition().x,
                    520.f - player.getSize().y
                    });

                velocityY = 0.f;
                grounded = true;

                currentBottom = 520.f;
            }

            // ---------------------------------
            // PLATFORM COLLISION
            // ---------------------------------

            for (const auto& platform : platforms)
            {
                sf::FloatRect playerBounds =
                    player.getGlobalBounds();

                float playerLeft =
                    playerBounds.position.x;

                float playerRight =
                    playerLeft + playerBounds.size.x;

                float platformLeft =
                    platform.position.x;

                float platformRight =
                    platformLeft + platform.size.x;

                bool horizontalOverlap =
                    playerRight > platformLeft &&
                    playerLeft < platformRight;

                float platformTop =
                    platform.position.y;

                // Land only when falling onto a platform
                if (velocityY >= 0.f &&
                    previousBottom <= platformTop &&
                    currentBottom >= platformTop &&
                    horizontalOverlap)
                {
                    player.setPosition({
                        player.getPosition().x,
                        platformTop - player.getSize().y
                        });

                    velocityY = 0.f;
                    grounded = true;

                    currentBottom = platformTop;
                }
            }

            // =================================
            // PLAYER BOUNDS
            // =================================

            sf::FloatRect playerBounds =
                player.getGlobalBounds();

            // =================================
            // UPDATE ENEMIES
            // =================================

            // Parrot keeps moving while detecting the player.
            parrot.update(
                dt,
                playerBounds,
                crouching,
                solids
            );

            bat.update(
                dt,
                playerBounds,
                crouching,
                solids
            );

            spider.update(
                dt,
                playerBounds
            );

            witch.update(
                dt,
                playerBounds,
                crouching,
                solids
            );

            // =================================
            // ENEMY DAMAGE
            // =================================

            // Parrot: one heart every 2 seconds
            // while the player remains visible.
            if (parrot.consumeHit())
            {
                health.takeDamage();
            }

            // Bat: one heart per detection encounter.
            if (bat.consumeHit())
            {
                health.takeDamage();
            }

            // Spider: one heart per touch encounter.
            if (spider.consumeHit())
            {
                health.takeDamage();
            }

            // =================================
            // WITCH
            // =================================

            // Witch causes instant Game Over
            // after her 2-second alert finishes.
            if (witch.caughtPlayer())
            {
                gameOver = true;
            }

            // =================================
            // HEALTH CHECK
            // =================================

            if (health.isDead())
            {
                gameOver = true;
            }

            // =================================
            // GAME OVER
            // =================================

            if (gameOver)
            {
                window.setTitle(
                    "GAME OVER - Press R to Retry"
                );
            }
        }

        // =====================================
        // DRAW
        // =====================================

        window.clear(sf::Color(30, 30, 40));

        // Floor
        window.draw(floor);

        // Crate
        window.draw(crateShape);

        // Platforms
        for (auto& platform : platformShapes)
        {
            window.draw(platform);
        }

        // =====================================
        // DRAW ENEMIES
        // =====================================

        parrot.draw(window, solids);

        bat.draw(window, solids);

        spider.draw(window);

        witch.draw(window, solids);
        witch.drawTimerBar(window);

        // =====================================
        // DRAW PLAYER
        // =====================================

        window.draw(player);

        // =====================================
        // DRAW HEALTH
        // =====================================

        health.draw(window);

        // =====================================
        // GAME OVER OVERLAY
        // =====================================

        if (gameOver)
        {
            sf::RectangleShape overlay({
                1000.f,
                600.f
                });

            overlay.setFillColor(
                sf::Color(0, 0, 0, 175)
            );

            window.draw(overlay);
        }

        window.display();
    }

    return 0;
}
