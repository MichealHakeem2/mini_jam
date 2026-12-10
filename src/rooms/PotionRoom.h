#pragma once
#include <array>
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

    // Ingredients added to the cauldron one by one
    std::array<bool, 4> placed{};
    bool brewing = false;
    float brewTimer = 0.f;
    const float brewTime = 3.f;   // seconds per ingredient

    int placedCount() const;
    int nextIngredient() const;
};