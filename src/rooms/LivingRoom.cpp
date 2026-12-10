
#include "LivingRoom.h"

LivingRoom::LivingRoom(GameState& s, const sf::Font& f)
    : Room(s, f, "Living room", sf::Color(195, 175, 155)),
    closeButton(f, "Close", { 800.f, 140.f }, { 120.f, 45.f }),
    parrot({ 760.f, 550.f }, 620.f, 1020.f),
    spider({ { 315.f, 590.f }, { 405.f, 590.f }, { 405.f, 470.f } })
{
    setBackground("assets/backgrounds-scenes/living room.png");

    addDoor(18.f, 415.f, 75.f, 185.f, SceneId::Outside, "Outside");
    addDoor(1187.f, 415.f, 75.f, 185.f, SceneId::Kitchen, "Kitchen");

    // Hiding crates (block vision cones)
    addBox(220.f, 525.f, 75.f, 75.f);
    addBox(420.f, 525.f, 75.f, 75.f);

    // Low shelf/table for book + tutorial ingredient
    addPlatform(530.f, 435.f, 265.f);

    // High shelf + ladder for puzzle box ingredient
    addPlatform(880.f, 280.f, 215.f);
    addLadder(840.f, 280.f, 50.f, 320.f);

    // Book
    book.setSize({ 64.f, 50.f });
    book.setPosition({ 560.f, 385.f });
    book.setFillColor(sf::Color(160, 40, 40));
    book.setOutlineThickness(2.f);
    book.setOutlineColor(sf::Color(240, 210, 120));

    // Ingredients
    addSpot(720.f, 395.f, 40.f, 40.f, 0, 0);
    addSpot(955.f, 220.f, 70.f, 60.f, 1, 3);
}

void LivingRoom::handleEvent(const sf::Event& e, sf::RenderWindow& w)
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
    // Pause the entire game while reading the book
    if (bookOpen || frozen)
        return;

    parrot.update(dt, player.getBounds(), player.isStealth(), solids);
    spider.update(dt, player.getBounds());

    if (parrot.caughtPlayer() || spider.consumeHit())
    {
        state.goTo(SceneId::GameOver);
    }
}

void LivingRoom::drawWorld(sf::RenderWindow& w)
{
    w.draw(book);
    parrot.draw(w, solids);
    spider.draw(w);
}

void LivingRoom::draw(sf::RenderWindow& w)
{
    Room::draw(w);

    if (!bookOpen)
        return;

    // Book background panel
    sf::RectangleShape panel({ 600.f, 400.f });
    panel.setPosition({ 340.f, 120.f });
    panel.setFillColor(sf::Color(30, 20, 40));
    panel.setOutlineThickness(3.f);
    panel.setOutlineColor(sf::Color::White);

    w.draw(panel);

    // Header
    sf::Text head(font, "Ingredients to find", 36);
    head.setPosition({ 370.f, 140.f });
    w.draw(head);

    // Ingredients list
    for (int i = 0; i < 4; i++)
    {
        std::string line = std::to_string(i + 1) + ". " + ingredientNames[i];

        if (state.ingredients[i])
            line += "  (found)";

        sf::Text t(font, line, 30);
        t.setPosition({ 370.f, 220.f + i * 50.f });

        w.draw(t);
    }

    closeButton.draw(w);
}
