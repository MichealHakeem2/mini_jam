#pragma once
#include "../scenes/Room.h"
#include "../../Witch.h"

class PotionRoom : public Room {
public:
    PotionRoom(GameState& s, const Font& f);

protected:
    bool onInteract() override;
    void onPuzzleSolved() override;
    string prompt() const override;
    void updateWorld(float dt) override;
    void drawWorld(RenderWindow& w) override;
    std::string extraHudInfo() const override;

private:
    RectangleShape cauldron;
    Witch witch;
    bool ritualWaiting = false;
    bool ritualPending = false;
    float ritualTimer = 0.f;
};
