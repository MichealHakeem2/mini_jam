#pragma once
#include <SFML/Graphics.hpp>
#include <vector>
#include <string>

class Player
{
private:
    // Hitbox (used for collision, not drawn when textures load)
    sf::RectangleShape shape;
    sf::Vector2f velocity{ 0.0f, 0.0f };

    float walkSpeed = 260.0f;
    float crouchSpeed = 120.0f;
    float jumpForce = 720.0f;
    float gravity = 1600.0f;

    float normalWidth = 50.0f;
    float normalHeight = 100.0f;
    float crouchHeight = 55.0f;

    bool isGrounded = false;
    bool crouching = false;
    bool standingOnPlatform = false;
    float dropTimer = 0.0f;

    // ===== Sprite / animation =====
    sf::Texture idleTex;
    sf::Texture walkTex1;
    sf::Texture walkTex2;
    sf::Texture crouchTex1;
    sf::Texture crouchTex2;

    bool texturesLoaded = false;
    bool facingRight = true;

    float animTimer = 0.0f;
    int animFrame = 0;          // 0 or 1
    float frameTime = 0.15f;    // seconds per frame (lower = faster)

    float drawHeight = 100.0f;  // how tall the standing sprite is drawn on screen

    void loadTextures(const std::string& folder);
    void updateAnimation(float deltaTime);
    const sf::Texture& currentTexture() const;

public:
    Player(sf::Vector2f startPosition);

    void reset(sf::Vector2f startPosition);

    void update(
        float deltaTime,
        const std::vector<sf::FloatRect>& solids,
        const std::vector<sf::FloatRect>& platforms
    );

    void draw(sf::RenderWindow& window);

    sf::FloatRect getBounds() const;
    sf::Vector2f getCenter() const;

    bool isOnGround() const { return isGrounded; }
    bool isStealth() const { return crouching; }
};