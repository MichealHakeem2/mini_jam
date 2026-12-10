
#include "KitchenRoom.h"

KitchenRoom::KitchenRoom(GameState& s, const sf::Font& f)
    : Room(s, f, "Kitchen", sf::Color(195, 185, 175),
        sf::Color(120, 130, 145)),
    bat({ 680.f, 380.f }, 80.f)
{
    setBackground("assets/backgrounds-scenes/kitchen bg empty.png");

    addPropFit("assets/props/kitchen/shelf.png", 330.f, 150.f, 300.f, 60.f);
    addPropFit("assets/props/kitchen/vent.png", 920.f, 80.f, 320.f, 270.f);
    addPropFit("assets/props/kitchen/mouse door in kitchen.png", 1040.f, 320.f, 120.f, 260.f);

    addPropFit("assets/props/kitchen/pot.png", 680.f, 505.f, 220.f, 95.f);
    addPropFit("assets/props/kitchen/match box.png", 230.f, 555.f, 100.f, 40.f);
    addPropFit("assets/props/kitchen/drawer knob.png", 528.f, 540.f, 100.f, 30.f);

    addAnimatedProp({
        "assets/props/kitchen/fire/1.png",
        "assets/props/kitchen/fire/2.png",
        "assets/props/kitchen/fire/3.png",
        "assets/props/kitchen/fire/4.png"
    }, 745.f, 540.f, 150.f, 58.f, 10.f);

    addDoor(18.f, 415.f, 75.f, 185.f,
        SceneId::LivingRoom, "Living Room");

    addDoor(1187.f, 415.f, 75.f, 185.f,
        SceneId::PotionRoom, "Potion Room");

    addPlatform(175.f, 390.f, 225.f);

    addPushableBox(320.f, 525.f, 75.f, 75.f);
    addBox(540.f, 525.f, 75.f, 75.f);
    addBox(860.f, 525.f, 75.f, 75.f);

    // Ingredient 2: Cursed Eye - Sliding Puzzle
    addSpot(205.f, 315.f, 70.f, 70.f, 2, 3);

    // Ingredient 3: Finger - Connect Puzzle
    addSpot(205.f, 525.f, 70.f, 70.f, 3, 4);

    // Ingredient 5: Rosemary - Direct collection
    addSpot(650.f, 450.f, 55.f, 55.f, 5, 0);

    // Ingredient 6: Slime - Direct collection
    addSpot(950.f, 450.f, 55.f, 55.f, 6, 0);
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
}

void KitchenRoom::drawWorld(sf::RenderWindow& w)
{
    bat.draw(w, solids);
}
