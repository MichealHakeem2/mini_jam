#pragma once
#include <memory>
#include "Scene.h"
#include "../core/GameState.h"

class SceneManager {
public:
    SceneManager(GameState& s, const Font& f);
    void handleEvent(const Event& e, RenderWindow& w);
    void update(float dt);
    void draw(RenderWindow& w);
    bool wantsMouse() const;

private:
    void change(SceneId id);
    GameState& state;
    const Font& font;
    unique_ptr<Scene> current;
};