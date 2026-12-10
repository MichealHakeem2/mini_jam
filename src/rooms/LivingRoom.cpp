
#include "LivingRoom.h"
#include "../core/AssetManager.h"

LivingRoom::LivingRoom(GameState& s, const sf::Font& f)
    : Room(s, f, "Living room", sf::Color(195, 175, 155),
        sf::Color(130, 80, 45)),
    closeButton(f, "Close", { 800.f, 140.f }, { 120.f, 45.f }),
    parrot({ 760.f, 550.f }, 620.f, 1020.f),
    spider({ { 315.f, 590.f }, { 405.f, 590.f }, { 405.f, 470.f } })
{
    setBackground("assets/backgrounds-scenes/living room.png");

    addDoor(18.f, 415.f, 75.f, 185.f, SceneId::Outside, "Outside");
    addDoor(1187.f, 415.f, 75.f, 185.f, SceneId::Kitchen, "Kitchen");

    addBox(220.f, 525.f, 75.f, 75.f);
    addBox(420.f, 525.f, 75.f, 75.f);

    addPlatform(530.f, 435.f, 265.f);
    addPlatform(880.f, 390.f, 215.f);

    book.setSize({ 64.f, 50.f });
    book.setPosition({ 560.f, 385.f });
    book.setFillColor(sf::Color(160, 40, 40, 0));
    if (const sf::Texture* t = AssetManager::get("assets/props/interactables/book.png")) {
        sf::Vector2u sz = t->getSize();
        float s = 100.f / static_cast<float>(sz.y);
        bookSprite.emplace(*t);
        bookSprite->setScale({ s, s });
        sf::Vector2f c = book.getPosition() + book.getSize() / 2.f;
        bookSprite->setPosition({ c.x - sz.x * s * 0.5f, c.y - 100.f * 0.5f });
    }

    // Ingredient 0: Aloe Vera - Sliding Puzzle
    addSpot(720.f, 395.f, 55.f, 55.f, 0, 3);

    // Ingredient 1: Crow Skull - Sliding Puzzle
    addSpot(955.f, 315.f, 70.f, 75.f, 1, 3);

    // Ingredient 4: Horn - Direct collection
    addSpot(600.f, 520.f, 55.f, 55.f, 4, 0);
}

void LivingRoom::handleEvent(
    const sf::Event& e,
    sf::RenderWindow& w)
{
    if (bookOpen)
    {
        if (closeButton.isClicked(e, w))
        {
            bookOpen = false;
            frozen = false;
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

    parrot.update(
        dt,
        player.getBounds(),
        player.isStealth(),
        solids
    );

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

    sf::RectangleShape panel({ 600.f, 470.f });
    panel.setPosition({ 340.f, 80.f });
    panel.setFillColor(sf::Color(30, 20, 40));
    panel.setOutlineThickness(3.f);
    panel.setOutlineColor(sf::Color::White);

    w.draw(panel);

    sf::Text head(font, "Ingredients to find", 36);
    head.setPosition({ 370.f, 100.f });
    w.draw(head);

    if (const sf::Texture* icon = AssetManager::get("assets/ui/in game/book ui1.png")) {
        sf::Sprite bookIcon(*icon);
        bookIcon.setScale({ 0.5f, 0.5f });
        bookIcon.setPosition({ 855.f, 102.f });
        w.draw(bookIcon);
    }

    for (int i = 0; i < 7; i++)
    {
        std::string line =
            std::to_string(i + 1) + ". " + ingredientNames[i];

        if (state.ingredients[i])
            line += "  (found)";

        sf::Text t(font, line, 25);
        t.setPosition({ 370.f, 165.f + i * 42.f });

        w.draw(t);
    }

    closeButton.draw(w);

    if (const sf::Texture* x = AssetManager::get("assets/ui/in game/button X.png")) {
        sf::Sprite xIcon(*x);
        xIcon.setScale({ 0.3f, 0.3f });
        xIcon.setPosition({ 866.f, 146.f });
        w.draw(xIcon);
    }
}
