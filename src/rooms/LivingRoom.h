
#pragma once
#include <optional>
#include "../scenes/Room.h"
#include "../ui/Button.h"
#include "../../Parrot.h"
#include "../../Spider.h"

class LivingRoom : public Room {
public:
    LivingRoom(GameState& s, const Font& f);

    void handleEvent(const Event& e, RenderWindow& w) override;
    void draw(RenderWindow& w) override;
    bool wantsMouse() const override;

protected:
    bool onInteract() override;
    std::string prompt() const override;
    void updateWorld(float dt) override;
    void drawWorld(RenderWindow& w) override;

private:
    RectangleShape book;
    std::optional<Sprite> bookSprite;
    bool bookOpen = false;

    Button closeButton;
    Parrot parrot;
    Spider spider;

    float damageCooldown = 0.f;
};
