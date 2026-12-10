#include "Player.h"
#include <algorithm>
#include <cmath>

Player::Player(sf::Vector2f startPosition)
{
    // Change this to the folder where your PNGs are
    loadTextures("assets/player/");
    reset(startPosition);
}

void Player::loadTextures(const std::string& folder)
{
    texturesLoaded =
        idleTex.loadFromFile(folder + "idle.png") &&
        walkTex1.loadFromFile(folder + "walk.png") &&
        walkTex2.loadFromFile(folder + "walk2.png") &&
        crouchTex1.loadFromFile(folder + "crouch1.png") &&
        crouchTex2.loadFromFile(folder + "crouch2.png");
}
void Player::reset(sf::Vector2f startPosition)
{
    shape.setSize({ normalWidth, normalHeight });
    shape.setFillColor(sf::Color(80, 200, 240));
    shape.setOutlineThickness(0.0f);
    shape.setPosition(startPosition);

    velocity = { 0.0f, 0.0f };
    isGrounded = false;
    crouching = false;
    standingOnPlatform = false;
    dropTimer = 0.0f;
    facingRight = true;
    animTimer = 0.0f;
    animFrame = 0;
}

void Player::update(
    float deltaTime,
    const std::vector<sf::FloatRect>& solids,
    const std::vector<sf::FloatRect>& platforms)
{
    auto overlapsAny = [](const sf::FloatRect& rect,
        const std::vector<sf::FloatRect>& list) -> bool
        {
            for (const auto& item : list)
            {
                if (rect.findIntersection(item).has_value())
                    return true;
            }
            return false;
        };

    const bool upHeld =
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up);

    const bool downHeld =
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down);

    const bool leftHeld =
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::A) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Left);

    const bool rightHeld =
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::D) ||
        sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Right);

    {
        bool wantCrouch =
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LShift) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LControl) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::C) ||
            downHeld;

        if (wantCrouch && !crouching)
        {
            float bottom = shape.getPosition().y + shape.getSize().y;

            crouching = true;
            shape.setSize({ normalWidth, crouchHeight });

            shape.setPosition({
                shape.getPosition().x,
                bottom - crouchHeight
                });
        }
        else if (!wantCrouch && crouching)
        {
            float bottom = shape.getPosition().y + shape.getSize().y;

            sf::FloatRect standingCheck(
                { shape.getPosition().x + 1.0f, bottom - normalHeight },
                { normalWidth - 2.0f, normalHeight - 1.0f }
            );

            if (!overlapsAny(standingCheck, solids))
            {
                crouching = false;
                shape.setSize({ normalWidth, normalHeight });

                shape.setPosition({
                    shape.getPosition().x,
                    bottom - normalHeight
                    });
            }
        }
    }

    velocity.x = 0.0f;

    float activeSpeed = crouching ? crouchSpeed : walkSpeed;

    if (leftHeld)
        velocity.x -= activeSpeed;

    if (rightHeld)
        velocity.x += activeSpeed;

    // Facing direction
    if (velocity.x > 0.0f) facingRight = true;
    else if (velocity.x < 0.0f) facingRight = false;

    shape.move({ velocity.x * deltaTime, 0.0f });

    if (shape.getPosition().x < 0.0f)
        shape.setPosition({ 0.0f, shape.getPosition().y });

    if (shape.getPosition().x + shape.getSize().x > 1280.0f)
        shape.setPosition({
            1280.0f - shape.getSize().x,
            shape.getPosition().y
            });

    for (const auto& solid : solids)
    {
        if (getBounds().findIntersection(solid).has_value())
        {
            if (velocity.x > 0.0f)
            {
                shape.setPosition({
                    solid.position.x - shape.getSize().x,
                    shape.getPosition().y
                    });
            }
            else if (velocity.x < 0.0f)
            {
                shape.setPosition({
                    solid.position.x + solid.size.x,
                    shape.getPosition().y
                    });
            }
        }
    }

    {
        if (dropTimer > 0.0f)
            dropTimer -= deltaTime;

        if (downHeld && isGrounded && standingOnPlatform)
        {
            dropTimer = 0.25f;
            isGrounded = false;
            standingOnPlatform = false;
            velocity.y = 60.f;
        }

        const bool jumpPressed =
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space) ||
            upHeld;

        if (jumpPressed && isGrounded && !crouching)
        {
            velocity.y = -jumpForce;
            isGrounded = false;
        }

        float previousBottom =
            shape.getPosition().y + shape.getSize().y;

        velocity.y += gravity * deltaTime;

        shape.move({ 0.0f, velocity.y * deltaTime });

        float currentBottom =
            shape.getPosition().y + shape.getSize().y;

        isGrounded = false;

        for (const auto& solid : solids)
        {
            if (getBounds().findIntersection(solid).has_value())
            {
                if (velocity.y >= 0.0f)
                {
                    shape.setPosition({
                        shape.getPosition().x,
                        solid.position.y - shape.getSize().y
                        });

                    currentBottom = solid.position.y;
                    velocity.y = 0.0f;
                    isGrounded = true;
                    standingOnPlatform = false;
                }
                else
                {
                    shape.setPosition({
                        shape.getPosition().x,
                        solid.position.y + solid.size.y
                        });

                    velocity.y = 0.0f;
                }
            }
        }

        if (velocity.y >= 0.0f && dropTimer <= 0.0f)
        {
            sf::FloatRect bounds = getBounds();

            float playerLeft = bounds.position.x;
            float playerRight = playerLeft + bounds.size.x;

            for (const auto& platform : platforms)
            {
                float platLeft = platform.position.x;
                float platRight = platLeft + platform.size.x;
                float platTop = platform.position.y;

                if (playerRight > platLeft &&
                    playerLeft < platRight &&
                    previousBottom <= platTop + 8.0f &&
                    currentBottom >= platTop)
                {
                    shape.setPosition({
                        shape.getPosition().x,
                        platTop - shape.getSize().y
                        });

                    velocity.y = 0.0f;
                    isGrounded = true;
                    standingOnPlatform = true;
                    break;
                }
            }
        }
    }

    updateAnimation(deltaTime);

    // Fallback colors (only seen if textures fail to load)
    if (crouching)
        shape.setFillColor(sf::Color(45, 95, 140));
    else
        shape.setFillColor(sf::Color(80, 200, 240));
}

void Player::updateAnimation(float deltaTime)
{
    bool moving = velocity.x != 0.0f;

    if (moving)
    {
        animTimer += deltaTime;
        if (animTimer >= frameTime)
        {
            animTimer -= frameTime;
            animFrame = 1 - animFrame;   // toggle 0 <-> 1
        }
    }
    else
    {
        animTimer = 0.0f;
        animFrame = 0;
    }
}

const sf::Texture& Player::currentTexture() const
{
    bool moving = velocity.x != 0.0f;

    if (crouching)
    {
        if (!moving) return crouchTex1;
        return animFrame == 0 ? crouchTex1 : crouchTex2;
    }

    if (!moving) return idleTex;
    return animFrame == 0 ? walkTex1 : walkTex2;
}

void Player::draw(sf::RenderWindow& window)
{
    if (!texturesLoaded)
    {
        window.draw(shape);
        return;
    }

    const sf::Texture& tex = currentTexture();
    sf::Sprite sprite(tex);

    // Same scale for every frame, based on the idle image,
    // so the character doesn't change size between frames.
    const sf::Vector2u idleSize = idleTex.getSize();
    float scale = (idleSize.y > 0) ? drawHeight / idleSize.y : 1.0f;

    // Origin at bottom-center so the feet stay on the ground and flipping works
    const sf::Vector2u texSize = tex.getSize();
    sprite.setOrigin({ texSize.x * 0.5f, static_cast<float>(texSize.y) });

    sprite.setScale({ facingRight ? scale : -scale, scale });

    sf::FloatRect b = getBounds();
    sprite.setPosition({ b.position.x + b.size.x * 0.5f, b.position.y + b.size.y });

    window.draw(sprite);
}

sf::FloatRect Player::getBounds() const
{
    return sf::FloatRect(shape.getPosition(), shape.getSize());
}

sf::Vector2f Player::getCenter() const
{
    sf::FloatRect b = getBounds();

    return {
        b.position.x + b.size.x * 0.5f,
        b.position.y + b.size.y * 0.5f
    };
}