#pragma once
#include <memory>
#include <unordered_map>
#include <SFML/Audio.hpp>
#include "Scene.h"
#include "../core/GameState.h"
#include "../ui/Button.h"

class SceneManager {
public:
    SceneManager(GameState& s, const Font& f);
    void handleEvent(const Event& e, RenderWindow& w);
    void update(float dt);
    void draw(RenderWindow& w);
    bool wantsMouse() const;

private:
    void change(SceneId id);
    void playMusicFor(SceneId id);
    void applySound();
    void setVolumeFromX(float x);

    GameState& state;
    const Font& font;

    Scene* current = nullptr;
    std::unordered_map<SceneId, std::unique_ptr<Scene>> scenes;

    sf::Music music;
    bool paused = false;
    bool inSettings = false;
    bool volumeDragging = false;

    Button continueBtn;
    Button settingsBtn;
    Button quitBtn;
    Button backBtn;
};
