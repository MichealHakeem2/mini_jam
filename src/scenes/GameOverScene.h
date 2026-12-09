#pragma once
#include "Scene.h"
#include "../core/GameState.h"
#include "../ui/Button.h"

class GameOverScene : public Scene {
public:
    GameOverScene(GameState& s, const Font& f);
    void handleEvent(const Event& e, RenderWindow& w) override;
    void update(float dt) override;
    void draw(RenderWindow& w) override;

private:
    GameState& state;
    Text text;
    Button retry;
};