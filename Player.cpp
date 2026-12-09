#include "Player.h"
#include <algorithm>

Player::Player(sf::Vector2f startPosition)
{
    reset(startPosition);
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
    climbing = false;
    falling = false;
    fallStartY = startPosition.y + normalHeight;
    fallDamagePending = false;
}

void Player::update(
    float deltaTime,
    const std::vector<sf::FloatRect>& solids,
    const std::vector<sf::FloatRect>& platforms,
    const std::vector<sf::FloatRect>& ladders)
{
    auto overlapsAny = [](const sf::FloatRect& rect, const std::vector<sf::FloatRect>& list) -> bool {
        for (const auto& item : list)
        {
            if (rect.findIntersection(item).has_value())
                return true;
        }
        return false;
    };

    auto findFirstOverlap = [](const sf::FloatRect& rect, const std::vector<sf::FloatRect>& list, sf::FloatRect& out) -> bool {
        for (const auto& item : list)
        {
            if (rect.findIntersection(item).has_value())
            {
                out = item;
                return true;
            }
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

    sf::FloatRect activeLadder;
    const bool onLadderArea = findFirstOverlap(getBounds(), ladders, activeLadder);

    // Enter climbing when touching a ladder and pressing Up (or Down while airborne)
    if (!climbing && onLadderArea && (upHeld || (downHeld && !isGrounded)))
    {
        climbing = true;
        crouching = false;
        velocity = { 0.0f, 0.0f };
        falling = false;

        if (shape.getSize().y != normalHeight)
        {
            float bottom = shape.getPosition().y + shape.getSize().y;
            shape.setSize({ normalWidth, normalHeight });
            shape.setPosition({ shape.getPosition().x, bottom - normalHeight });
        }
    }

    if (climbing && !onLadderArea)
    {
        climbing = false;
    }

    // Crouch / Stealth (disabled while climbing)
    if (!climbing)
    {
        bool wantCrouch =
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LShift) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::LControl) ||
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::C) ||
            (downHeld && !onLadderArea);

        if (wantCrouch && !crouching)
        {
            float bottom = shape.getPosition().y + shape.getSize().y;
            crouching = true;
            shape.setSize({ normalWidth, crouchHeight });
            shape.setPosition({ shape.getPosition().x, bottom - crouchHeight });
        }
        else if (!wantCrouch && crouching)
        {
            // Inset slightly so standing on a floor or brushing a wall never blocks stand-up
            float bottom = shape.getPosition().y + shape.getSize().y;
            sf::FloatRect standingCheck(
                { shape.getPosition().x + 1.0f, bottom - normalHeight },
                { normalWidth - 2.0f, normalHeight - 1.0f }
            );
            if (!overlapsAny(standingCheck, solids))
            {
                crouching = false;
                shape.setSize({ normalWidth, normalHeight });
                shape.setPosition({ shape.getPosition().x, bottom - normalHeight });
            }
        }
    }

    // Horizontal movement
    velocity.x = 0.0f;
    float activeSpeed = crouching ? crouchSpeed : (climbing ? walkSpeed * 0.7f : walkSpeed);
    if (leftHeld) velocity.x -= activeSpeed;
    if (rightHeld) velocity.x += activeSpeed;

    shape.move({ velocity.x * deltaTime, 0.0f });

    // Clamp to room width (1280)
    if (shape.getPosition().x < 0.0f)
        shape.setPosition({ 0.0f, shape.getPosition().y });
    if (shape.getPosition().x + shape.getSize().x > 1280.0f)
        shape.setPosition({ 1280.0f - shape.getSize().x, shape.getPosition().y });

    for (const auto& solid : solids)
    {
        if (getBounds().findIntersection(solid).has_value())
        {
            if (velocity.x > 0.0f)
                shape.setPosition({ solid.position.x - shape.getSize().x, shape.getPosition().y });
            else if (velocity.x < 0.0f)
                shape.setPosition({ solid.position.x + solid.size.x, shape.getPosition().y });
        }
    }

    // Vertical movement
    if (climbing)
    {
        velocity.y = 0.0f;
        if (upHeld) velocity.y -= climbSpeed;
        if (downHeld) velocity.y += climbSpeed;

        shape.move({ 0.0f, velocity.y * deltaTime });
        isGrounded = false;
        falling = false;

        // Clamp at the top of the ladder so feet stay level with the top platform
        if (findFirstOverlap(getBounds(), ladders, activeLadder))
        {
            float minTopY = activeLadder.position.y - shape.getSize().y + 2.0f;
            if (shape.getPosition().y < minTopY)
            {
                shape.setPosition({ shape.getPosition().x, minTopY });
            }
        }

        for (const auto& solid : solids)
        {
            if (getBounds().findIntersection(solid).has_value())
            {
                if (velocity.y > 0.0f)
                {
                    shape.setPosition({ shape.getPosition().x, solid.position.y - shape.getSize().y });
                    velocity.y = 0.0f;
                    isGrounded = true;
                    climbing = false;
                }
                else if (velocity.y < 0.0f)
                {
                    shape.setPosition({ shape.getPosition().x, solid.position.y + solid.size.y });
                    velocity.y = 0.0f;
                }
            }
        }

        if (!overlapsAny(getBounds(), ladders))
        {
            climbing = false;
        }
    }
    else
    {
        const bool jumpPressed =
            sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Space) ||
            (upHeld && !onLadderArea);

        if (jumpPressed && isGrounded && !crouching)
        {
            velocity.y = -jumpForce;
            isGrounded = false;
        }

        float previousBottom = shape.getPosition().y + shape.getSize().y;

        velocity.y += gravity * deltaTime;
        shape.move({ 0.0f, velocity.y * deltaTime });

        // Track fall start from the apex / moment of descent
        if (!isGrounded && velocity.y > 0.0f && !falling)
        {
            falling = true;
            fallStartY = previousBottom;
        }

        isGrounded = false;
        float currentBottom = shape.getPosition().y + shape.getSize().y;

        // Solid collisions (top and bottom)
        for (const auto& solid : solids)
        {
            if (getBounds().findIntersection(solid).has_value())
            {
                if (velocity.y >= 0.0f)
                {
                    shape.setPosition({ shape.getPosition().x, solid.position.y - shape.getSize().y });
                    currentBottom = solid.position.y;
                    velocity.y = 0.0f;
                    isGrounded = true;
                }
                else if (velocity.y < 0.0f)
                {
                    shape.setPosition({ shape.getPosition().x, solid.position.y + solid.size.y });
                    velocity.y = 0.0f;
                }
            }
        }

        // One-way platform collisions (land on top only)
        if (velocity.y >= 0.0f)
        {
            sf::FloatRect bounds = getBounds();
            float playerLeft = bounds.position.x;
            float playerRight = playerLeft + bounds.size.x;

            for (const auto& platform : platforms)
            {
                float platLeft = platform.position.x;
                float platRight = platLeft + platform.size.x;
                float platTop = platform.position.y;

                if (playerRight > platLeft && playerLeft < platRight &&
                    previousBottom <= platTop + 8.0f && currentBottom >= platTop)
                {
                    shape.setPosition({ shape.getPosition().x, platTop - shape.getSize().y });
                    currentBottom = platTop;
                    velocity.y = 0.0f;
                    isGrounded = true;
                    break;
                }
            }
        }

        // Check fall damage on landing
        if (isGrounded && falling)
        {
            float drop = currentBottom - fallStartY;
            if (drop > safeDropHeight)
            {
                fallDamagePending = true;
            }
            falling = false;
        }
    }

    // Visual state feedback
    if (climbing)
        shape.setFillColor(sf::Color(255, 200, 80));
    else if (crouching)
        shape.setFillColor(sf::Color(45, 95, 140));
    else
        shape.setFillColor(sf::Color(80, 200, 240));
}

void Player::draw(sf::RenderWindow& window)
{
    window.draw(shape);
}

sf::FloatRect Player::getBounds() const
{
    return sf::FloatRect(shape.getPosition(), shape.getSize());
}

sf::Vector2f Player::getCenter() const
{
    sf::FloatRect b = getBounds();
    return { b.position.x + b.size.x * 0.5f, b.position.y + b.size.y * 0.5f };
}

bool Player::consumeFallDamage()
{
    if (fallDamagePending)
    {
        fallDamagePending = false;
        return true;
    }
    return false;
}
