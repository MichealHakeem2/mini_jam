#include "SceneManager.h"
#include "StartScene.h"
#include "StoryScene.h"
#include "GameOverScene.h"
#include "SuccessScene.h"
#include "FinalScene.h"
#include "../rooms/OutsideRoom.h"
#include "../rooms/LivingRoom.h"
#include "../rooms/KitchenRoom.h"
#include "../rooms/PotionRoom.h"

SceneManager::SceneManager(GameState& s, const Font& f)
    : state(s),
    font(f),
    continueBtn(f, "Continue", { 440.f, 300.f }, { 400.f, 55.f }),
    settingsBtn(f, "Settings", { 440.f, 375.f }, { 400.f, 55.f }),
    quitBtn(f, "Quit", { 440.f, 450.f }, { 400.f, 55.f })
{
    change(SceneId::Start);
}

void SceneManager::change(SceneId id) {
    state.current = id;

    if (id == SceneId::Start)
        scenes.clear();

    if (scenes.find(id) == scenes.end()) {
        switch (id) {
        case SceneId::Start:
            scenes[id] = std::make_unique<StartScene>(state, font);
            break;
        case SceneId::Story:
            scenes[id] = std::make_unique<StoryScene>(state, font);
            break;
        case SceneId::Outside:
            state.lastRoom = id;
            scenes[id] = std::make_unique<OutsideRoom>(state, font);
            break;
        case SceneId::LivingRoom:
            state.lastRoom = id;
            scenes[id] = std::make_unique<LivingRoom>(state, font);
            break;
        case SceneId::Kitchen:
            state.lastRoom = id;
            scenes[id] = std::make_unique<KitchenRoom>(state, font);
            break;
        case SceneId::PotionRoom:
            state.lastRoom = id;
            scenes[id] = std::make_unique<PotionRoom>(state, font);
            break;
        case SceneId::GameOver:
            scenes[id] = std::make_unique<GameOverScene>(state, font);
            break;
        case SceneId::Success:
            scenes[id] = std::make_unique<SuccessScene>(state, font);
            break;
        case SceneId::Final:
            scenes[id] = std::make_unique<FinalScene>(state, font);
            break;
        }
    }
    else if (id == SceneId::Outside || id == SceneId::LivingRoom ||
        id == SceneId::Kitchen || id == SceneId::PotionRoom) {
        state.lastRoom = id;
    }

    current = scenes[id].get();
    playMusicFor(id);
}

void SceneManager::playMusicFor(SceneId id) {
    music.stop();

    std::string path = "assets/audio/in game music.mp3";

    if (id == SceneId::Start || id == SceneId::Story)
        path = "assets/audio/start menu music -maybe-.mp3";
    else if (id == SceneId::Outside)
        path = "assets/audio/outdoor animation music -maybe-.mp3";
    else if (id == SceneId::GameOver)
        path = "assets/audio/game over music -maybe-.mp3";

    if (music.openFromFile(path)) {
        music.setLooping(true);
        applySound();
        music.play();
    }
}

void SceneManager::applySound() {
    music.setVolume(state.soundOn ? 70.f : 0.f);
}

void SceneManager::handleEvent(const Event& e, RenderWindow& w) {
    if (paused) {
        if (continueBtn.isClicked(e, w)) {
            paused = false;
        }
        else if (settingsBtn.isClicked(e, w)) {
            state.soundOn = !state.soundOn;
            applySound();
        }
        else if (quitBtn.isClicked(e, w)) {
            w.close();
        }
        return;
    }

    if (const auto* k = e.getIf<Event::KeyPressed>()) {
        if (k->code == sf::Keyboard::Key::Escape) {
            paused = true;
            return;
        }
        if (k->code == sf::Keyboard::Key::G) state.goTo(SceneId::GameOver);
    }

    current->handleEvent(e, w);
}

void SceneManager::update(float dt) {
    if (paused)
        return;

    if (state.hasRequest) {
        state.hasRequest = false;
        change(state.requested);
    }

    current->update(dt);
}

void SceneManager::draw(RenderWindow& w) {
    current->draw(w);

    if (!paused)
        return;

    sf::RectangleShape dim({ 1280.f, 720.f });
    dim.setFillColor(sf::Color(0, 0, 0, 150));
    w.draw(dim);

    sf::Text title(font, "PAUSED", 48);
    title.setFillColor(sf::Color::White);
    title.setPosition({ 570.f, 190.f });
    w.draw(title);

    continueBtn.update(w);
    settingsBtn.update(w);
    quitBtn.update(w);

    continueBtn.draw(w);
    settingsBtn.draw(w);
    quitBtn.draw(w);
}

bool SceneManager::wantsMouse() const {
    return paused || current->wantsMouse();
}
