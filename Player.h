#pragma once
#include <SFML/Graphics.hpp>
#include <vector>

class Player
{
private:
    sf::RectangleShape shape;
    sf::Vector2f velocity{ 0.0f, 0.0f };

    float walkSpeed = 260.0f;
    float crouchSpeed = 120.0f;
    float climbSpeed = 200.0f;
    float jumpForce = 560.0f;
    float gravity = 1600.0f;

    float normalWidth = 50.0f;
    float normalHeight = 100.0f;
    float crouchHeight = 55.0f;

    bool isGrounded = false;
    bool crouching = false;
    bool climbing = false;

    bool falling = false;
    float fallStartY = 0.0f;
    bool fallDamagePending = false;
    float safeDropHeight = 140.0f;

public:
    Player(sf::Vector2f startPosition);

    void reset(sf::Vector2f startPosition);
    void update(
        float deltaTime,
        const std::vector<sf::FloatRect>& solids,
        const std::vector<sf::FloatRect>& platforms,
        const std::vector<sf::FloatRect>& ladders
    );
    void draw(sf::RenderWindow& window);

    sf::FloatRect getBounds() const;
    sf::Vector2f getCenter() const;
    bool isOnGround() const { return isGrounded; }
    bool isClimbing() const { return climbing; }
    bool isStealth() const { return crouching && !climbing; }
    bool consumeFallDamage();
};
