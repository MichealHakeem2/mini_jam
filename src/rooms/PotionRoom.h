#pragma once
#include "../scenes/Room.h"

class PotionRoom : public Room {
public:
    PotionRoom(GameState& s, const Font& f);

protected:
    bool onInteract() override;
    string prompt() const override;
    void drawWorld(RenderWindow& w) override;

private:
    RectangleShape cauldron;
};