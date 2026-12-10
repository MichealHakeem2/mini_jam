#pragma once
#include "Scene.h"
#include "../core/GameState.h"
#include <array>

class StoryScene : public Scene {
public:
    StoryScene(GameState& s, const Font& f);
    void handleEvent(const Event& e, RenderWindow& w) override;
    void update(float dt) override;
    void draw(RenderWindow& w) override;

private:
    static constexpr std::size_t COUNT = 5;

    GameState& state;
    std::array<Texture, COUNT> textures;
    Sprite sprite;                       // لازم تتعمل بعد textures
    std::array<float, COUNT> durations;  // مدة كل صورة بالثواني
    std::size_t index = 0;
    float timer = 0.f;

    void showImage(std::size_t i);
    void nextImage();
};