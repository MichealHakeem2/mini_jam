
#pragma once

#include "../scenes/Room.h"
#include "../../Bat.h"

class KitchenRoom : public Room
{
public:
    KitchenRoom(GameState& s, const Font& f);

protected:
    void updateWorld(float dt) override;
    void drawWorld(RenderWindow& w) override;

private:
    Bat bat;

    sf::FloatRect potHitbox{};

    float damageCooldown = 0.f;
};
