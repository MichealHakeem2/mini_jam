
#include "KitchenRoom.h"

KitchenRoom::KitchenRoom(GameState& s, const sf::Font& f)
    : Room(s, f, "Kitchen", sf::Color(195, 185, 175),
        sf::Color(120, 130, 145)),
    bat({ 300.f, 400.f }, 70.f)
{
    setBackground("assets/backgrounds-scenes/kitchen.png");

    addPropFit("assets/props/kitchen/vent.png", 890.f, 50.f, 270.f, 225.f);
    addPropFit("assets/props/kitchen/shelf.png", 920.f, 200.f, 230.f, 45.f);
    addPropFit("assets/props/kitchen/mouse door in kitchen.png", 0.f, 370.f, 105.f, 235.f);

    addPropFit("assets/props/kitchen/pot.png", 780.f, 310.f, 190.f, 85.f);
    potHitbox = sf::FloatRect({ 745.f, 315.f }, { 200.f, 80.f });
    addPushableImage("assets/props/kitchen/match box.png",
        300.f, 320.f, 100.f, 80.f);
    addPropFit("assets/props/kitchen/drawer knob.png", 470.f, 495.f, 95.f, 26.f);

    addAnimatedProp({
        "assets/props/kitchen/fire/1.png",
        "assets/props/kitchen/fire/2.png",
        "assets/props/kitchen/fire/3.png",
        "assets/props/kitchen/fire/4.png"
    }, 790.f, 350.f, 180.f, 55.f, 10.f);

    addDoor(0.f, 415.f, 105.f, 185.f,
        SceneId::LivingRoom, "Living Room");

    addDoor(1187.f, 415.f, 75.f, 185.f,
        SceneId::PotionRoom, "Potion Room");

    addPlatform(0.f, 400.f, 1280.f, 16.f,
        sf::Color(70, 150, 140, 230));

    // The shelf itself is standable
    addPlatform(900.f, 200.f, 230.f, 12.f);

    addPushableBox(320.f, 525.f, 75.f, 75.f);
    addBox(540.f, 525.f, 75.f, 75.f);

    // Ingredient 2: Cursed Eye - Sliding Puzzle
    addSpot(205.f, 330.f, 70.f, 70.f, 2, 3);

    // Ingredient 3: Finger - Connect Puzzle
    addSpot(205.f, 525.f, 70.f, 70.f, 3, 4);

    // Ingredient 5: Rosemary - Direct collection
    addSpot(800.f, 125.f, 55.f, 55.f, 5, 0);

    // Ingredient 6: Slime - Direct collection
    addSpot(500.f, 345.f, 55.f, 55.f, 6, 0);
}

void KitchenRoom::updateWorld(float dt)
{
    if (frozen)
        return;

    if (damageCooldown > 0.f)
        damageCooldown -= dt;

    bat.update(
        dt,
        player.getBounds(),
        player.isStealth(),
        solids
    );

    if (damageCooldown <= 0.f && bat.consumeHit())
    {
        if (state.hearts > 0)
            state.hearts--;

        damageCooldown = 1.f;

        if (state.hearts <= 0)
            state.goTo(SceneId::GameOver);
    }

    if (damageCooldown <= 0.f &&
        player.getBounds().findIntersection(potHitbox).has_value())
    {
        if (state.hearts > 0)
            state.hearts--;

        damageCooldown = 1.f;

        if (state.hearts <= 0)
            state.goTo(SceneId::GameOver);
    }
}

void KitchenRoom::drawWorld(sf::RenderWindow& w)
{
    bat.draw(w, solids);
}
