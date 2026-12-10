
#include "KitchenRoom.h"

KitchenRoom::KitchenRoom(GameState& s, const sf::Font& f)
    : Room(s, f, "Kitchen", sf::Color(195, 185, 175),
        sf::Color(120, 130, 145)),
    bat({ 680.f, 380.f }, 80.f)
{
    setBackground("assets/backgrounds-scenes/kitchen.png");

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
