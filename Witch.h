#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include <string>
#include <cmath>
#include <cstdint>
#include "VisionCone.h"


namespace witchAssets
{
    static const char* const kIdle = "assets/witch/witch_idle.png";
    static const char* const kAngry = "assets/witch/witch_angry.png";
    static const char* const kVfx1 = "assets/witch/witch_vfx1.png";
    static const char* const kVfx2 = "assets/witch/witch_vfx2.png";


    static const char* const kSleep = "assets/witch/witch sleep.png";
}

class Witch
{
public:

    enum class State
    {
        Awake,
        Asleep
    };

    Witch(
        sf::Vector2f startPos,
        float leftX = 480.f,
        float rightX = 1180.f,
        bool startsAsleep = false
    )
    {
        m_startPos = startPos;
        m_leftX = leftX;
        m_rightX = rightX;

        // Hitbox (used for position / cone, hidden when sprite loads)
        m_body.setSize({ 50.f, 60.f });
        m_body.setOrigin({ 25.f, 30.f });
        m_body.setPosition(startPos);
        m_body.setFillColor(sf::Color(150, 50, 180));

        m_initialState =
            startsAsleep ? State::Asleep : State::Awake;
        m_state = m_initialState;

        m_awakeDuration = 20.f;
        m_asleepDuration = 4.f;

        m_speed = 150.f;
        m_direction = -1.f;

        m_cone.range = 420.f;
        m_cone.fovDeg = 85.f;

        m_facingDeg = 180.f;

        // ===== Witch sprites =====
        m_hasTex = m_tex.loadFromFile(witchAssets::kIdle);
        m_hasAngryTex = m_angryTex.loadFromFile(witchAssets::kAngry);
        m_hasSleepTex = m_sleepTex.loadFromFile(witchAssets::kSleep);

        m_hasVfx[0] = m_vfxTex[0].loadFromFile(witchAssets::kVfx1);
        m_hasVfx[1] = m_vfxTex[1].loadFromFile(witchAssets::kVfx2);

        if (m_hasTex)      m_tex.setSmooth(true);
        if (m_hasAngryTex) m_angryTex.setSmooth(true);
        if (m_hasSleepTex) m_sleepTex.setSmooth(true);
        for (int i = 0; i < 2; ++i)
            if (m_hasVfx[i]) m_vfxTex[i].setSmooth(true);

        reset();
    }

    void reset()
    {
        m_body.setPosition(m_startPos);

        m_direction = -1.f;
        m_facingDeg = 180.f;

        m_seeTimer = 0.f;
        m_caught = false;

        m_stateTimer = 0.f;
        m_state = m_initialState;

        updateBodyColor();
        syncCone();
    }

    void update(
        float dt,
        const sf::FloatRect& playerBounds,
        bool playerCrouching,
        const std::vector<sf::FloatRect>& solids
    )
    {
        (void)playerCrouching; // not used: crouching doesn't hide you from her

        // VFX animation clock (always runs, even while she stands still)
        m_vfxTime += dt;

        // =================================
        // VISION FIRST (so she can freeze)
        // =================================

        syncCone();

        bool seeing = false;
        if (m_state == State::Awake)
        {
            seeing = m_cone.canSee(playerBounds, solids);
        }

        if (seeing)
        {
            m_seeTimer += dt;
            if (m_seeTimer >= m_catchTime)
            {
                m_seeTimer = m_catchTime;
                m_caught = true;
            }
        }
        else
        {
            // Slowly forgets you when you break line of sight
            m_seeTimer -= dt * m_forgetSpeed;
            if (m_seeTimer < 0.f) m_seeTimer = 0.f;
        }

        // =================================
        // AWAKE / ASLEEP + PATROL
        // =================================

        if (m_state == State::Awake)
        {
            // While she's alerted: stand still and don't count toward sleep
            if (isAlertActive())
                return;

            m_stateTimer += dt;

            float newX =
                m_body.getPosition().x +
                m_direction * m_speed * dt;

            if (newX >= m_rightX)
            {
                newX = m_rightX;
                m_direction = -1.f;
            }
            else if (newX <= m_leftX)
            {
                newX = m_leftX;
                m_direction = 1.f;
            }

            m_body.setPosition({ newX, m_startPos.y });
            m_facingDeg = (m_direction > 0.f) ? 0.f : 180.f;

            if (m_stateTimer >= m_awakeDuration)
            {
                m_state = State::Asleep;
                m_stateTimer = 0.f;
                m_seeTimer = 0.f;
                updateBodyColor();
            }
        }
        else
        {
            m_stateTimer += dt;

            if (m_stateTimer >= m_asleepDuration)
            {
                m_state = State::Awake;
                m_stateTimer = 0.f;
                m_seeTimer = 0.f;
                updateBodyColor();
            }
        }

        syncCone();
    }

    void draw(
        sf::RenderWindow& window,
        const std::vector<sf::FloatRect>& solids
    )
    {
        if (m_state == State::Awake)
        {
            sf::Color coneColor =
                isAlertActive()
                ? sf::Color(255, 40, 40, 110)
                : sf::Color(180, 80, 220, 65);

            window.draw(m_cone.buildMesh(solids, coneColor));
        }

        if (!m_hasTex)
        {
            window.draw(m_body);
            return;
        }

        bool asleep = (m_state == State::Asleep);
        bool angry = !asleep && isAlertActive() && m_hasAngryTex;

        // Pick the image: angry > sleep > idle
        const sf::Texture* texPtr = &m_tex;
        if (angry)
            texPtr = &m_angryTex;
        else if (asleep && m_hasSleepTex)
            texPtr = &m_sleepTex;

        const sf::Texture& tex = *texPtr;

        sf::Sprite sprite(tex);

        sf::Vector2u size = tex.getSize();

        // ONE scale for every image (based on the idle one),
        // so she doesn't change size when she gets angry.
        float scale = scaleFactor();

        // Bottom origin so her feet stay on the floor.
        // m_originX is where her body centre is inside the image (0..1).
        sprite.setOrigin({
            size.x * m_originX,
            static_cast<float>(size.y)
            });

        bool facingRight = m_direction > 0.f;
        bool flip = (facingRight != m_spriteFacesRight);
        sprite.setScale({ flip ? -scale : scale, scale });

        sf::Vector2f pos = m_body.getPosition();
        sprite.setPosition({ pos.x, pos.y + m_footOffsetY });

        if (asleep && !m_hasSleepTex)
            sprite.setColor(sf::Color(150, 150, 170));   // greyed out when asleep
        else if (isAlertActive() && !m_hasAngryTex)
            sprite.setColor(sf::Color(255, 170, 170));   // fallback: reddish if no angry image

        window.draw(sprite);

        // ===== Angry VFX on top of the staff (the skulls) =====
        if (angry)
        {
            // Staff top in image pixels
            float tx = size.x * m_staffFrac.x;
            float ty = size.y * m_staffFrac.y;

            // Same math the sprite uses: origin, scale and flip
            float sx = flip ? -scale : scale;

            sf::Vector2f staffWorld{
                pos.x + (tx - size.x * m_originX) * sx,
                (pos.y + m_footOffsetY) + (ty - static_cast<float>(size.y)) * scale
            };

            drawAngryVfx(window, staffWorld);
        }
    }

    void drawTimerBar(sf::RenderWindow& window)
    {
        sf::Vector2f pos = m_body.getPosition();
        float top = getTopY();

        // Alert (catch) bar
        if (isAlertActive())
        {
            sf::RectangleShape background({ 55.f, 7.f });
            background.setPosition({ pos.x - 27.f, top - 12.f });
            background.setFillColor(sf::Color(40, 40, 40));

            sf::RectangleShape progress({ 55.f * alertProgress(), 7.f });
            progress.setPosition(background.getPosition());
            progress.setFillColor(sf::Color::Red);

            window.draw(background);
            window.draw(progress);
        }

        // Awake / asleep timer
        float total =
            (m_state == State::Awake) ? m_awakeDuration : m_asleepDuration;

        float ratio = secondsLeft() / total;

        sf::RectangleShape background({ 55.f, 5.f });
        background.setPosition({ pos.x - 27.f, top - 21.f });
        background.setFillColor(sf::Color(40, 40, 40));

        sf::RectangleShape progress({ 55.f * ratio, 5.f });
        progress.setPosition(background.getPosition());
        progress.setFillColor(
            m_state == State::Awake
            ? sf::Color(255, 150, 40)
            : sf::Color(80, 200, 255)
        );

        window.draw(background);
        window.draw(progress);
    }

    bool caughtPlayer() const { return m_caught; }

    bool isAsleep() const { return m_state == State::Asleep; }

    sf::Vector2f getPosition() const { return m_body.getPosition(); }

    // Top of the witch on screen (for ZZZ / ! text)
    float getTopY() const
    {
        float h = 60.f;

        if (m_hasTex)
        {
            h = m_drawHeight;

            // The angry image is taller (raised staff / arms)
            bool angry =
                m_state == State::Awake && isAlertActive() && m_hasAngryTex;

            if (angry)
                h = m_angryTex.getSize().y * scaleFactor();
        }

        return m_body.getPosition().y + m_footOffsetY - h;
    }

    bool isAlertActive() const { return m_seeTimer > 0.f; }

    float alertProgress() const { return m_seeTimer / m_catchTime; }

    float secondsLeft() const
    {
        float duration =
            (m_state == State::Awake) ? m_awakeDuration : m_asleepDuration;
        return duration - m_stateTimer;
    }

private:

    float scaleFactor() const
    {
        unsigned h = m_hasTex ? m_tex.getSize().y : 0u;
        return (h > 0u) ? m_drawHeight / static_cast<float>(h) : 1.f;
    }

    // Magic effect shown on the staff while she is angry:
    // flips between the two VFX images with a pulse + wobble.
    // `center` = where the effect is centred (world position).
    void drawAngryVfx(sf::RenderWindow& window, sf::Vector2f center)
    {
        const float frameTime = 0.12f;
        int frame = static_cast<int>(m_vfxTime / frameTime) % 2;

        // If only one VFX image exists, use that one
        if (!m_hasVfx[frame])
            frame = 1 - frame;
        if (!m_hasVfx[frame])
            return;

        const sf::Texture& vt = m_vfxTex[frame];
        sf::Vector2u vs = vt.getSize();
        if (vs.x == 0 || vs.y == 0)
            return;

        sf::Sprite fx(vt);
        fx.setOrigin({ vs.x * 0.5f, vs.y * 0.5f });

        float pulse = 0.5f + 0.5f * std::sin(m_vfxTime * 14.f);

        float width = m_vfxWidth * (0.9f + 0.2f * pulse);
        float s = width / static_cast<float>(vs.x);

        fx.setScale({ (frame == 0) ? s : -s, s });
        fx.setRotation(sf::degrees(frame == 0 ? -8.f : 8.f));

        fx.setPosition(center);

        fx.setColor(sf::Color(
            255, 255, 255,
            static_cast<std::uint8_t>(170 + 85 * pulse)
        ));

        window.draw(fx);
    }

    void syncCone()
    {
        m_cone.origin = m_body.getPosition();
        m_cone.facingDeg = m_facingDeg;
    }

    void updateBodyColor()
    {
        m_body.setFillColor(
            m_state == State::Awake
            ? sf::Color(150, 50, 180)
            : sf::Color(90, 90, 120)
        );
    }

    sf::RectangleShape m_body;
    vis::VisionCone m_cone;

    // ===== Difficulty =====
    float m_catchTime = 1.2f;     // seconds she needs to see you to catch you
    float m_forgetSpeed = 0.5f;   // how fast the red bar drains when you hide

    float m_seeTimer = 0.f;
    bool m_caught = false;

    State m_state = State::Awake;
    State m_initialState = State::Awake;

    float m_stateTimer = 0.f;
    float m_awakeDuration = 20.f;
    float m_asleepDuration = 4.f;

    sf::Vector2f m_startPos{ 0.f, 0.f };
    float m_leftX = 480.f;
    float m_rightX = 1180.f;
    float m_speed = 150.f;
    float m_direction = -1.f;
    float m_facingDeg = 180.f;

    // ===== Sprites =====
    sf::Texture m_tex;        // idle (calm)
    sf::Texture m_angryTex;   // angry
    sf::Texture m_sleepTex;   // optional
    bool m_hasTex = false;
    bool m_hasAngryTex = false;
    bool m_hasSleepTex = false;

    float m_drawHeight = 200.f;        // how tall the IDLE image looks on screen
    bool m_spriteFacesRight = false;   // direction the images look in (false = left)
    float m_originX = 0.6f;            // body centre inside the image (0 = left, 1 = right)
    float m_footOffsetY = 60.f;        // where her feet are, relative to the body centre
    // (bigger = she stands lower; was 30)

// ===== Angry VFX (on the staff) =====
    sf::Texture m_vfxTex[2];
    bool m_hasVfx[2] = { false, false };
    float m_vfxTime = 0.f;
    float m_vfxWidth = 220.f;                   // effect size on screen (pixels)
    sf::Vector2f m_staffFrac{ 0.40f, 0.09f };   // skulls position inside the angry image (0..1)
};