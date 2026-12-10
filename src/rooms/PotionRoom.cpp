#include "PotionRoom.h"

#include <cmath>
#include <cstdint>
#include <algorithm>

// =============================================
// VENT / BARREL OUTLINE SHADER
// =============================================

static const char* kOutlineShader = R"(
uniform sampler2D texture;
uniform vec2 texel;
uniform float radius;
uniform float threshold;
uniform vec4 color;

void main()
{
    vec2 uv = gl_TexCoord[0].xy;
    float a = texture2D(texture, uv).a;

    if (a > threshold)
    {
        gl_FragColor = vec4(0.0);
        return;
    }

    float maxA = 0.0;

    for (int x = -4; x <= 4; x++)
    {
        for (int y = -4; y <= 4; y++)
        {
            vec2 off =
                vec2(float(x), float(y)) / 4.0
                * radius * texel;

            maxA = max(
                maxA,
                texture2D(texture, uv + off).a
            );
        }
    }

    gl_FragColor =
        (maxA > threshold) ? color : vec4(0.0);
}
)";

// Barrel body inside barrel.png (fractions of the image size).
// The image has a soft shadow on the right/bottom that must not count as "barrel".
// If the barrel floats or the blocker is off, tweak these 3 numbers.
static constexpr float kBarrelL = 0.035f;
static constexpr float kBarrelR = 0.565f;
static constexpr float kBarrelB = 0.78f;


// =============================================
// CONSTRUCTOR
// =============================================

PotionRoom::PotionRoom(GameState& s, const Font& f)
    : Room(
        s,
        f,
        "Potion room",
        sf::Color(65, 35, 90),
        sf::Color(95, 60, 125)
    ),
    witch({ 960.f, 560.f }, 440.f, 1180.f, false)
{
    setBackground(
        "assets/backgrounds-scenes/potion room bg empty.png"
    );

    // =========================================
    // VENT
    // =========================================

    const std::string ventPath =
        "assets/props/potion room/vent potion room.png";

    addPropFit(
        ventPath,
        ventRect.position.x,
        ventRect.position.y,
        ventRect.size.x,
        ventRect.size.y
    );

    // =========================================
    // SHELF
    // =========================================

    addPropFit(
        "assets/props/potion room/shef.png",
        120.f, 280.f, 250.f, 50.f
    );

    // =========================================
    // BARREL (sits on the floor)
    // =========================================

    {
        const std::string barrelPath =
            "assets/props/potion room/barrel.png";

        const float floorY = 600.f;   // same floor as cauldron/stairs
        const float barrelLeft = 160.f;
        const float barrelTop = 455.f;   // top of the barrel body (higher number = shorter barrel)

        sf::Image img;
        float tw = 400.f, th = 410.f;

        const bool imgOk = img.loadFromFile(barrelPath);
        if (imgOk)
        {
            tw = static_cast<float>(img.getSize().x);
            th = static_cast<float>(img.getSize().y);
        }

        const float bodyH = floorY - barrelTop;
        barrelScale = bodyH / (th * kBarrelB);
        const float bodyW = tw * (kBarrelR - kBarrelL) * barrelScale;

        // The whole image (with shadow) positioned so the BODY touches the floor
        sf::Vector2f spritePos{
            barrelLeft - tw * kBarrelL * barrelScale,
            barrelTop
        };

        addPropFit(
            barrelPath,
            spritePos.x, spritePos.y,
            tw * barrelScale, th * barrelScale
        );

        // Platform on top of the barrel (so you can climb to the shelf)
        platforms.push_back(
            sf::FloatRect(
                { barrelLeft + 4.f, barrelTop },
                { bodyW - 8.f, 10.f }
            )
        );

        // Vision blocker: full body, all the way down to the floor
        barrelVisionBlocker = sf::FloatRect(
            { barrelLeft, barrelTop },
            { bodyW, bodyH }
        );

        // Outline texture with transparent padding
        // (otherwise the highlight gets clipped at the image edges)
        if (imgOk)
        {
            const unsigned pad =
                static_cast<unsigned>(barrelOutlinePad);

            sf::Image padded(
                sf::Vector2u(
                    img.getSize().x + pad * 2,
                    img.getSize().y + pad * 2
                ),
                sf::Color::Transparent
            );

            (void)padded.copy(img, sf::Vector2u(pad, pad));

            barrelOutlineOk =
                sf::Shader::isAvailable() &&
                barrelOutlineTex.loadFromImage(padded);

            barrelOutlinePos = {
                spritePos.x - barrelOutlinePad * barrelScale,
                spritePos.y - barrelOutlinePad * barrelScale
            };
        }
    }

    addPropFit(
        "assets/props/potion room/ladel holder.png",
        430.f, 235.f, 190.f, 365.f
    );

    addPropFit(
        "assets/props/potion room/stairs.png",
        1030.f, 40.f, 220.f, 560.f
    );

    addPropFit(
        "assets/props/potion room/cauldron no fire.png",
        545.f, 345.f, 220.f, 255.f
    );

    addAnimatedProp({
          "assets/props/potion room/fire/1.png",
          "assets/props/potion room/fire/2.png",
          "assets/props/potion room/fire/3.png",
          "assets/props/potion room/fire/4.png"
        }, 585.f, 550.f, 125.f, 52.f, 10.f);

    platforms.push_back(
        sf::FloatRect(
            { 120.f, 295.f },
            { 250.f, 10.f }
        )
    );

    // Room obstacles + the invisible barrel blocker (vision only).
    // Must come AFTER the barrel block above.
    visionSolids = solids;
    visionSolids.push_back(barrelVisionBlocker);

    // =========================================
    // VENT SHAPE
    // =========================================

    ventShape.setSize(ventRect.size);
    ventShape.setPosition(ventRect.position);
    ventShape.setFillColor(sf::Color::Transparent);

    // =========================================
    // CAULDRON
    // =========================================

    cauldron.setSize({ 220.f, 250.f });
    cauldron.setPosition({ 545.f, 350.f });
    cauldron.setFillColor(sf::Color(50, 130, 90, 0));
    cauldron.setOutlineThickness(0.f);

    // =========================================
    // VENT OUTLINE
    // =========================================

    ventOutlineOk =
        sf::Shader::isAvailable() &&
        ventTex.loadFromFile(ventPath) &&
        outlineShader.loadFromMemory(
            kOutlineShader,
            sf::Shader::Type::Fragment
        );

    // =========================================
    // WITCH SOUND
    // =========================================

    witchSoundBuffer.loadFromFile(
        "assets/audio/witch attack.mp3"
    );

    witchSound =
        std::make_unique<sf::Sound>(witchSoundBuffer);
}


// =============================================
// INGREDIENT HELPERS
// =============================================

int PotionRoom::placedCount() const
{
    int count = 0;

    for (bool b : placed)
    {
        if (b)
            count++;
    }

    return count;
}


int PotionRoom::nextIngredient() const
{
    for (int i = 0; i < 7; i++)
    {
        if (state.ingredients[i] && !placed[i])
            return i;
    }

    return -1;
}


// =============================================
// INTERACTION
// =============================================

bool PotionRoom::onInteract()
{
    // Finale is playing: ignore input
    if (endPhase != EndPhase::None)
        return true;

    // =========================================
    // VENT
    // =========================================

    if (near(ventShape) && !match3 && !puzzle)
    {
        state.goTo(SceneId::Kitchen);
        return true;
    }

    // =========================================
    // CAULDRON
    // =========================================

    if (!near(cauldron))
        return false;

    if (
        placedCount() == 7 &&
        !needRelease &&
        !match3 &&
        !puzzle
        )
    {
        // Remember where the player stands (the jump starts from here)
        savedPlayerPos = player.getBounds().position;

        match3 = std::make_unique<Match3Puzzle>(font);

        activeSpot = -1;
        activeDoor = -1;

        frozen = true;
    }

    return true;
}


// =============================================
// PUZZLE (unused now - the tarot puzzle was removed)
// =============================================

void PotionRoom::onPuzzleSolved()
{
}


// =============================================
// PROMPT
// =============================================

std::string PotionRoom::prompt() const
{
    if (endPhase != EndPhase::None || match3)
        return "";

    if (near(ventShape))
        return "Press E to crawl into the vent (Kitchen)";

    if (near(cauldron))
    {
        int count = placedCount();

        if (brewing)
        {
            return "Keep holding E... (" +
                std::to_string(count) + "/7)";
        }

        if (count == 7)
            return "Press E to brew the potion";

        if (nextIngredient() != -1)
        {
            return "Hold E to add an ingredient (" +
                std::to_string(count) + "/7)";
        }

        return "Find more ingredients (" +
            std::to_string(count) + "/7 added)";
    }

    return Room::prompt();
}


// =============================================
// HUD
// =============================================

std::string PotionRoom::extraHudInfo() const
{
    int sec = static_cast<int>(witch.secondsLeft()) + 1;

    if (witch.isAsleep())
    {
        return "Witch: ASLEEP (" +
            std::to_string(sec) + "s)";
    }

    return "Witch: AWAKE! (" +
        std::to_string(sec) + "s)";
}


// =============================================
// WORLD UPDATE
// =============================================

void PotionRoom::updateWorld(float dt)
{
    ventGlow += dt;

    // =========================================
    // SPAWN ON SHELF
    // (skipped during the puzzle / finale, because the player
    //  is moved on purpose then)
    // =========================================

    if (!match3 && endPhase == EndPhase::None)
    {
        sf::Vector2f pp = player.getBounds().position;

        bool teleported =
            !hasLastPos ||
            std::abs(pp.x - lastPlayerPos.x) > 150.f ||
            std::abs(pp.y - lastPlayerPos.y) > 150.f;

        if (teleported)
        {
            player.reset(shelfSpawn);
            pp = shelfSpawn;
        }

        lastPlayerPos = pp;
        hasLastPos = true;
    }

    // =========================================
    // MATCH-3 PUZZLE
    // =========================================

    if (match3)
    {
        // Hide the player and show the mouse while the puzzle is open
        player.reset(hiddenPos);

        if (windowPtr)
        {
            windowPtr->setMouseCursorVisible(true);
            match3->update(dt, *windowPtr);
        }

        if (match3->isSolved())
        {
            match3.reset();

            if (windowPtr)
                windowPtr->setMouseCursorVisible(false);

            // Bring the player back at the cauldron and start the jump
            player.reset(savedPlayerPos);

            sf::Vector2f psize = player.getBounds().size;
            sf::Vector2f cp = cauldron.getPosition();
            sf::Vector2f cs = cauldron.getSize();

            jumpStart = savedPlayerPos;

            // Land on the cauldron rim (feet at the rim, centred)
            jumpEnd = {
                cp.x + cs.x / 2.f - psize.x / 2.f,
                cp.y + 25.f - psize.y
            };

            jumpT = 0.f;
            endPhase = EndPhase::Jumping;

            lastPlayerPos = savedPlayerPos;
            hasLastPos = true;
        }

        return;
    }

    // =========================================
    // FINALE: JUMP INTO THE POTION
    // =========================================

    if (endPhase == EndPhase::Jumping)
    {
        jumpT += dt / jumpDuration;

        float t = std::min(jumpT, 1.f);

        sf::Vector2f pos{
            jumpStart.x + (jumpEnd.x - jumpStart.x) * t,
            jumpStart.y + (jumpEnd.y - jumpStart.y) * t
                - 4.f * jumpHeight * t * (1.f - t)
        };

        player.reset(pos);

        if (jumpT >= 1.f)
        {
            // Player is "inside" the potion now: hide him, splash!
            player.reset(hiddenPos);
            endPhase = EndPhase::Splash;
            splashT = splashTime;
        }

        return;
    }

    if (endPhase == EndPhase::Splash)
    {
        player.reset(hiddenPos);

        splashT -= dt;

        // TODO: when the cutscenes are ready, go to them here
        //       instead of the Success scene.
        if (splashT <= 0.f)
            state.goTo(SceneId::Success);

        return;
    }

    if (frozen)
        return;

    // =========================================
    // HOLD E TO BREW
    // =========================================

    bool holdingE =
        sf::Keyboard::isKeyPressed(
            sf::Keyboard::Key::E
        );

    if (!holdingE)
        needRelease = false;

    int next = nextIngredient();

    if (
        holdingE &&
        !needRelease &&
        near(cauldron) &&
        next != -1
        )
    {
        brewing = true;
        brewProgress += dt;

        if (brewProgress >= brewTime)
        {
            placed[next] = true;

            brewProgress = 0.f;
            brewing = false;

            needRelease = true;
        }
    }
    else
    {
        brewing = false;
        brewProgress = 0.f;
    }

    // =========================================
    // WITCH VISION
    // =========================================

    // Uses the member visionSolids (room solids + barrel blocker),
    // built once in the constructor.

    witch.update(
        dt,
        player.getBounds(),
        player.isStealth(),
        visionSolids
    );

    // =========================================
    // WITCH ALERT SOUND
    // =========================================

    bool alert = witch.isAlertActive();

    if (
        alert &&
        !witchWasAlert &&
        state.soundOn &&
        witchSound
        )
    {
        witchSound->play();
    }

    witchWasAlert = alert;

    // =========================================
    // GAME OVER
    // =========================================

    if (witch.caughtPlayer())
    {
        state.goTo(SceneId::GameOver);
    }
}


// =============================================
// WORLD DRAW
// =============================================

void PotionRoom::drawWorld(sf::RenderWindow& w)
{
    windowPtr = &w;

    float pulse =
        0.5f + 0.5f * std::sin(ventGlow * 4.f);

    auto alpha =
        static_cast<std::uint8_t>(110 + 145 * pulse);

    // =========================================
    // VENT OUTLINE
    // =========================================

    if (ventOutlineOk)
    {
        sf::Sprite vent(ventTex);

        sf::Vector2u ts = ventTex.getSize();

        float sx = ventRect.size.x / ts.x;
        float sy = ventRect.size.y / ts.y;

        vent.setScale({ sx, sy });
        vent.setPosition(ventRect.position);

        float thicknessPx = 4.f;

        outlineShader.setUniform(
            "texture",
            sf::Shader::CurrentTexture
        );

        outlineShader.setUniform(
            "texel",
            sf::Glsl::Vec2(
                1.f / ts.x,
                1.f / ts.y
            )
        );

        outlineShader.setUniform(
            "radius",
            thicknessPx / std::min(sx, sy)
        );

        outlineShader.setUniform(
            "threshold",
            0.8f
        );

        outlineShader.setUniform(
            "color",
            sf::Glsl::Vec4(
                1.f,
                0.86f,
                0.47f,
                alpha / 255.f
            )
        );

        w.draw(vent, &outlineShader);
    }

    // =========================================
    // BARREL OUTLINE
    // =========================================

    if (ventOutlineOk && barrelOutlineOk)
    {
        sf::Sprite barrel(barrelOutlineTex);

        sf::Vector2u bts = barrelOutlineTex.getSize();

        barrel.setScale({ barrelScale, barrelScale });
        barrel.setPosition(barrelOutlinePos);

        float thicknessPx = 4.f;

        outlineShader.setUniform(
            "texture",
            sf::Shader::CurrentTexture
        );

        outlineShader.setUniform(
            "texel",
            sf::Glsl::Vec2(1.f / bts.x, 1.f / bts.y)
        );

        outlineShader.setUniform(
            "radius",
            thicknessPx / barrelScale
        );

        outlineShader.setUniform("threshold", 0.8f);

        outlineShader.setUniform(
            "color",
            sf::Glsl::Vec4(1.f, 0.86f, 0.47f, alpha / 255.f)
        );

        w.draw(barrel, &outlineShader);
    }

    // =========================================
    // VENT LABEL
    // =========================================

    sf::Text label(font, "Kitchen", 18);

    label.setFillColor(
        sf::Color(255, 220, 120, alpha)
    );

    label.setPosition({
        ventRect.position.x +
            ventRect.size.x / 2.f - 32.f,
        ventRect.position.y - 26.f
        });

    w.draw(label);

    // =========================================
    // CAULDRON
    // =========================================

    w.draw(cauldron);

    sf::Vector2f cp = cauldron.getPosition();
    sf::Vector2f cs = cauldron.getSize();

    sf::Text countText(
        font,
        std::to_string(placedCount()) + "/7",
        20
    );

    countText.setFillColor(
        sf::Color(170, 235, 195)
    );

    countText.setPosition({
        cp.x + cs.x / 2.f - 15.f,
        cp.y - 50.f
        });

    w.draw(countText);

    // =========================================
    // BREWING PROGRESS
    // =========================================

    if (brewing)
    {
        sf::RectangleShape bg({ cs.x, 8.f });

        bg.setPosition({
            cp.x,
            cp.y - 20.f
            });

        bg.setFillColor(
            sf::Color(40, 40, 40)
        );

        float ratio = brewProgress / brewTime;

        sf::RectangleShape fill({
            cs.x * ratio,
            8.f
            });

        fill.setPosition(bg.getPosition());

        fill.setFillColor(
            sf::Color(120, 255, 160)
        );

        w.draw(bg);
        w.draw(fill);
    }

    // =========================================
    // SPLASH (after the player jumps in)
    // =========================================

    if (endPhase == EndPhase::Splash)
    {
        float k = 1.f - splashT / splashTime;   // 0..1
        k = std::clamp(k, 0.f, 1.f);

        sf::Vector2f mouth{
            cp.x + cs.x / 2.f,
            cp.y + 25.f
        };

        for (int i = 0; i < 9; ++i)
        {
            float ox = (static_cast<float>(i) - 4.f) * 13.f;
            float rise = k * (50.f + static_cast<float>(i % 3) * 30.f);
            float r = 5.f + static_cast<float>(i % 4) * 2.f;

            sf::CircleShape bubble(r);
            bubble.setOrigin({ r, r });
            bubble.setPosition({
                mouth.x + ox + std::sin(k * 9.f + static_cast<float>(i)) * 6.f,
                mouth.y - rise
                });

            bubble.setFillColor(sf::Color(
                120, 255, 160,
                static_cast<std::uint8_t>(220.f * (1.f - k))
            ));

            w.draw(bubble);
        }
    }

    // =========================================
    // WITCH
    // =========================================

    witch.draw(w, visionSolids);
    witch.drawTimerBar(w);

    sf::Vector2f wp = witch.getPosition();
    float top = witch.getTopY();

    if (witch.isAsleep())
    {
        sf::Text zzz(font, "ZZZ", 22);

        zzz.setFillColor(
            sf::Color(120, 220, 255)
        );

        zzz.setPosition({
            wp.x - 18.f,
            top - 50.f
            });

        w.draw(zzz);
    }
    else if (witch.isAlertActive())
    {
        sf::Text alert(font, "!", 28);

        alert.setFillColor(sf::Color::Red);

        alert.setPosition({
            wp.x - 5.f,
            top - 54.f
            });

        w.draw(alert);
    }

    // =========================================
    // MATCH-3 OVERLAY
    // =========================================

    if (match3)
        match3->draw(w);
}