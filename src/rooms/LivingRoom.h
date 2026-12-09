#pragma once
#include "../scenes/Room.h"
#include "../ui/Button.h"

class LivingRoom : public Room {
public:
    LivingRoom(GameState& s, const Font& f);
    void handleEvent(const Event& e, RenderWindow& w) override;
    void draw(RenderWindow& w) override;

protected:
    bool onInteract() override;
    std::string prompt() const override;
    void drawWorld(RenderWindow& w) override;

private:
    RectangleShape book;
    bool bookOpen = false;
    Button closeButton;
};