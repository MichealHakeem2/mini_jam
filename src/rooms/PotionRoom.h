#pragma once
#include "../scenes/Room.h"
#include "../../Witch.h"

class PotionRoom : public Room {
public:
    PotionRoom(GameState& s, const Font& f);

protected:
    bool onInteract() override;
    string prompt() const override;
    void updateWorld(float dt) override;
    void drawWorld(RenderWindow& w) override;
    std::string extraHudInfo() const override;

private:
    RectangleShape cauldron;
    Witch witch;
};
