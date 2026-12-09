#pragma once
#include "Scene.h"
#include "../core/GameState.h"
#include "../ui/Button.h"

class StartScene : public Scene {
public:
    StartScene(GameState& s, const Font& f);
    void handleEvent(const Event& e, RenderWindow& w) override;
    void update(float dt) override;
    void draw(RenderWindow& w) override;

private:
    GameState& state;
    Text title;
    Button play;
};