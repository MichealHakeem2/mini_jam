#pragma once
#include <array>
#include <memory>
#include <SFML/Audio.hpp>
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

    sf::SoundBuffer witchSoundBuffer;
    std::unique_ptr<sf::Sound> witchSound;
    bool witchWasAlert = false;
    bool ritualWaiting = false;
    bool ritualPending = false;
    float ritualTimer = 0.f;

    std::array<bool, 7> placed{};
    bool brewing = false;
    float brewTimer = 0.f;
    const float brewTime = 3.f;

    int placedCount() const;
    int nextIngredient() const;
};