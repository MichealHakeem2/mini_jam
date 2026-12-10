#include "LivingRoom.h"
#include "../core/AssetManager.h"

#include <iostream>

namespace
{
    // ???? ???? ???? ??? X ?? ??? ?? (??? hitbox ??????? ???????? ????)
    const sf::Vector2f CLOSE_BTN_POS{ 800.f, 92.f };
    const float CLOSE_BTN_SCALE = 0.3f;
    const sf::Vector2f CLOSE_BTN_FALLBACK_SIZE{ 55.f, 58.f };

    // ??? ??? hitbox = ??? ???? ??? X × ??? scale
    sf::Vector2f closeBtnSize()
    {
        if (const sf::Texture* x = AssetManager::get("assets/ui/in game/button X.png"))
            return sf::Vector2f(x->getSize()) * CLOSE_BTN_SCALE;

        return CLOSE_BTN_FALLBACK_SIZE;
    }
}

LivingRoom::LivingRoom(GameState& s, const sf::Font& f)
    : Room(s, f, "Living room", sf::Color(195, 175, 155),
        sf::Color(130, 80, 45), 645.f),
    parrot({ 760.f, 630.f }, 620.f, 1020.f),
    spider({ { 315.f, 645.f }, { 405.f, 645.f }, { 405.f, 470.f } })

{
    setBackground("assets/backgrounds-scenes/living room.png");

    addDoor(18.f, 460.f, 75.f, 185.f, SceneId::Outside, "Outside");
    addDoor(1187.f, 460.f, 75.f, 185.f, SceneId::Kitchen, "Kitchen");

    addBox(220.f, 589.f, 75.f, 75.f);
    addBox(420.f, 589.f, 75.f, 75.f);
    addWall(-40.f, 150.f, 80.f, 570.f);
    addWall(1240.f, 150.f, 80.f, 570.f);
    addPlatform(530.f, 435.f, 265.f);
    addPlatform(880.f, 390.f, 215.f);

    // World book
    book.setSize({ 64.f, 50.f });
    book.setPosition({ 560.f, 385.f });
    book.setFillColor(sf::Color(160, 40, 40, 0));

    if (const sf::Texture* t = AssetManager::get("assets/props/interactables/book.png")) {
        sf::Vector2u sz = t->getSize();

        float scale = 100.f / static_cast<float>(sz.y);

        bookSprite.emplace(*t);
        bookSprite->setScale({ scale, scale });

        sf::Vector2f center = book.getPosition() + book.getSize() / 2.f;

        bookSprite->setPosition({
            center.x - sz.x * scale * 0.5f,
            center.y - 100.f * 0.5f
            });
    }

    // Load book UI image
    bookUIImageLoaded = bookUITexture.loadFromFile(
        "assets/ui/in game/bookkkkkkkkk.png"
    );

    if (!bookUIImageLoaded)
        std::cout << "Failed to load book UI image\n";

    if (!scribbleLoaded)
        std::cout << "Failed to load scribble image\n";

    // Ingredient 0: Aloe Vera
    addSpot(720.f, 395.f, 55.f, 55.f, 0, 3);

    // Ingredient 1: Crow Skull
    addSpot(955.f, 315.f, 70.f, 75.f, 1, 3);

    // Ingredient 4: Horn - Direct collection
    addSpot(600.f, 590.f, 55.f, 55.f, 4, 0);
}

void LivingRoom::handleEvent(const sf::Event& e, sf::RenderWindow& w)
{
    if (bookOpen)
    {
        if (const auto* m = e.getIf<sf::Event::MouseButtonPressed>())
        {
            if (m->button == sf::Mouse::Button::Left)
            {
                sf::Vector2f p = w.mapPixelToCoords(m->position);
                sf::Vector2f size = closeBtnSize();

                if (p.x >= CLOSE_BTN_POS.x &&
                    p.x <= CLOSE_BTN_POS.x + size.x &&
                    p.y >= CLOSE_BTN_POS.y &&
                    p.y <= CLOSE_BTN_POS.y + size.y)
                {
                    bookOpen = false;
                    frozen = false;
                }
            }
        }

        if (e.is<sf::Event::KeyPressed>())
        {
            const auto* key = e.getIf<sf::Event::KeyPressed>();

            if (key && key->code == sf::Keyboard::Key::Escape)
            {
                bookOpen = false;
                frozen = false;
            }
        }

        return;
    }

    Room::handleEvent(e, w);
}

bool LivingRoom::wantsMouse() const
{
    return bookOpen || Room::wantsMouse();
}

bool LivingRoom::onInteract()
{
    if (!near(book))
        return false;

    bookOpen = true;
    frozen = true;
    state.bookOpened = true;

    return true;
}

std::string LivingRoom::prompt() const
{
    if (near(book))
        return "Press E to read the book";

    return Room::prompt();
}

void LivingRoom::updateWorld(float dt)
{
    if (bookOpen || frozen)
        return;

    if (damageCooldown > 0.f)
        damageCooldown -= dt;

    parrot.update(dt, player.getBounds(), player.isStealth(), solids);
    spider.update(dt, player.getBounds());

    if (damageCooldown <= 0.f)
    {
        bool parrotHit = parrot.consumeHit();
        bool spiderHit = spider.consumeHit();

        if (parrotHit || spiderHit)
        {
            if (state.hearts > 0)
                state.hearts--;

            damageCooldown = 1.f;

            if (state.hearts <= 0)
                state.goTo(SceneId::GameOver);
        }
    }
}

void LivingRoom::drawWorld(sf::RenderWindow& w)
{
    w.draw(book);

    if (bookSprite)
        w.draw(*bookSprite);

    parrot.draw(w, solids);
    spider.draw(w);
}

void LivingRoom::draw(sf::RenderWindow& w)
{
    Room::draw(w);

    if (!bookOpen)
        return;

    // Book UI position and size
    const sf::Vector2f bookPosition(340.f, 80.f);
    const sf::Vector2f bookSize(600.f, 470.f);

    if (bookUIImageLoaded)
    {
        sf::Sprite bookUI(bookUITexture);

        sf::Vector2u imageSize = bookUITexture.getSize();

        bookUI.setScale({
            bookSize.x / static_cast<float>(imageSize.x),
            bookSize.y / static_cast<float>(imageSize.y)
            });

        bookUI.setPosition(bookPosition);

        w.draw(bookUI);
    }
    else
    {
        sf::RectangleShape panel(bookSize);
        panel.setPosition(bookPosition);
        panel.setFillColor(sf::Color(30, 20, 40));
        panel.setOutlineThickness(3.f);
        panel.setOutlineColor(sf::Color::White);

        w.draw(panel);
    }

    // Draw scribbles for collected ingredients
    if (scribbleLoaded)
    {
        sf::Vector2u textureSize = scribbleTexture.getSize();

        // Assuming the image contains 7 equal horizontal sections.
        const float sectionHeight = static_cast<float>(textureSize.y) / 7.f;

        // These positions are relative to the book UI.
        const sf::Vector2f scribblePositions[7] = {
            { 420.f, 165.f }, // Aloe Vera
            { 420.f, 207.f }, // Crow Skull
            { 420.f, 249.f }, // Eye
            { 420.f, 291.f }, // Finger
            { 420.f, 333.f }, // Horn
            { 420.f, 375.f }, // Rosemary
            { 420.f, 417.f }  // Slime
        };

        for (int i = 0; i < 7; i++)
        {
            if (!state.ingredients[i])
                continue;

            sf::Sprite scribble(scribbleTexture);

            scribble.setTextureRect(sf::IntRect(
                { 0, static_cast<int>(i * sectionHeight) },
                { static_cast<int>(textureSize.x),
                  static_cast<int>(sectionHeight) }
            ));

            scribble.setPosition(scribblePositions[i]);

            scribble.setScale({
                100.f / static_cast<float>(textureSize.x),
                35.f / sectionHeight
                });

            w.draw(scribble);
        }
    }

    // Close button
    if (const sf::Texture* x = AssetManager::get("assets/ui/in game/button X.png"))
    {
        sf::Sprite xIcon(*x);
        xIcon.setScale({ CLOSE_BTN_SCALE, CLOSE_BTN_SCALE });
        xIcon.setPosition(CLOSE_BTN_POS);

        w.draw(xIcon);
    }
}