
#include "KitchenRoom.h"

KitchenRoom::KitchenRoom(GameState& s, const sf::Font& f)
    : Room(
        s,
        f,
        "Kitchen",
        sf::Color(195, 185, 175),
        sf::Color(120, 130, 145),
        650.f
    ),
    bat({ 300.f, 400.f }, 70.f)
{
    setBackground("assets/backgrounds-scenes/kitchen.png");

    // Props
    addPropFit(
        "assets/props/kitchen/shelf.png",
        800.f, 240.f, 230.f, 45.f
    );

    addPropFit(
        "assets/props/kitchen/mouse door in kitchen.png",
        0.f, 415.f, 105.f, 235.f
    );

    addPropFit(
        "assets/props/kitchen/pot.png",
        700.f, 335.f, 190.f, 85.f
    );

    potHitbox = sf::FloatRect(
        { 695.f, 345.f },
        { 200.f, 72.f }
    );

    addPushableImage(
        "assets/props/kitchen/match box.png",
        300.f, 340.f, 100.f, 80.f
    );

    addPropFit(
        "assets/props/kitchen/drawer knob.png",
        470.f, 495.f, 95.f, 26.f
    );

    // Fire animation
    addAnimatedProp({
        "assets/props/kitchen/fire/1.png",
        "assets/props/kitchen/fire/2.png",
        "assets/props/kitchen/fire/3.png",
        "assets/props/kitchen/fire/4.png"
        }, 710.f, 385.f, 180.f, 55.f, 10.f);

    // Doors
    addDoor(
        0.f, 465.f, 105.f, 185.f,
        SceneId::LivingRoom,
        "Living Room"
    );

    // FIX: addDoor accepts only one optional bool argument.
    // The image path cannot be passed to this function.
    addDoor(
        780.f, 80.f, 270.f, 225.f,
        SceneId::PotionRoom,
        "Potion Room"
    );

    // Platforms
    addPlatform(0.f, 420.f, 1280.f, 16.f);

    addPlatform(780.f, 240.f, 230.f, 12.f);

    // Boxes
    addPushableBox(320.f, 575.f, 75.f, 75.f);
    addBox(540.f, 575.f, 75.f, 75.f);

    // Ingredient 2: Cursed Eye - Sliding Puzzle
    addSpot(160.f, 350.f, 70.f, 70.f, 2, 3);

    // Ingredient 3: Finger - Connect Puzzle
    addSpot(205.f, 575.f, 70.f, 70.f, 3, 4);

    // Ingredient 5: Rosemary - Direct collection
    addSpot(650.f, 135.f, 100.f, 100.f, 5, 0);

    // Ingredient 6: Slime - Direct collection
    addSpot(500.f, 360.f, 55.f, 55.f, 6, 0);
}


// =============================================
// UPDATE
// =============================================

void KitchenRoom::updateWorld(float dt)
{
    if (frozen)
        return;

    if (damageCooldown > 0.f)
        damageCooldown -= dt;

    // Bat update
    bat.update(
        dt,
        player.getBounds(),
        player.isStealth(),
        solids
    );

    // Bat damage
    if (damageCooldown <= 0.f && bat.consumeHit())
    {
        if (state.hearts > 0)
            state.hearts--;

        damageCooldown = 1.f;

        if (state.hearts <= 0)
        {
            state.goTo(SceneId::GameOver);
            return;
        }
    }

    // Pot damage
    if (
        damageCooldown <= 0.f &&
        player.getBounds().findIntersection(potHitbox).has_value()
        )
    {
        if (state.hearts > 0)
            state.hearts--;

        damageCooldown = 1.f;

        if (state.hearts <= 0)
        {
            state.goTo(SceneId::GameOver);
            return;
        }
    }
}


// =============================================
// DRAW
// =============================================

void KitchenRoom::drawWorld(sf::RenderWindow& w)
{
    bat.draw(w, solids);
}
