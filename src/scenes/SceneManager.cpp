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
    quitBtn(f, "Quit", { 440.f, 450.f }, { 400.f, 55.f }),
    backBtn(f, "Back", { 540.f, 470.f }, { 200.f, 45.f })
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
        path = "assets/audio/game over music - maybe.mp3";

    if (music.openFromFile(path)) {
        music.setLooping(true);
        applySound();
        music.play();
    }
}

void SceneManager::applySound() {
    music.setVolume(state.soundOn ? (float)state.soundVolume : 0.f);
}

void SceneManager::setVolumeFromX(float x) {
    float ratio = (x - 610.f) / 180.f;

    if (ratio < 0.f) ratio = 0.f;
    if (ratio > 1.f) ratio = 1.f;

    state.soundVolume = (int)(ratio * 100.f + 0.5f);
    applySound();
}

void SceneManager::handleEvent(const Event& e, RenderWindow& w) {
    if (const auto* k = e.getIf<Event::KeyPressed>()) {
        if (k->code == sf::Keyboard::Key::Escape) {
            if (!paused) {
                paused = true;
                inSettings = false;
            }
            else if (inSettings) {
                inSettings = false;
            }
            else {
                paused = false;
            }
            return;
        }

        if (!paused && k->code == sf::Keyboard::Key::G)
            state.goTo(SceneId::GameOver);
    }

    if (paused) {
        if (inSettings) {
            if (backBtn.isClicked(e, w)) {
                inSettings = false;
                return;
            }

            if (const auto* m = e.getIf<Event::MouseButtonPressed>()) {
                if (m->button == sf::Mouse::Button::Left) {
                    Vector2f pos = w.mapPixelToCoords(m->position);

                    if (pos.x >= 660.f && pos.x <= 800.f &&
                        pos.y >= 312.f && pos.y <= 357.f) {
                        state.soundOn = !state.soundOn;
                        applySound();
                        return;
                    }

                    if (pos.x >= 610.f && pos.x <= 790.f &&
                        pos.y >= 390.f && pos.y <= 410.f) {
                        setVolumeFromX(pos.x);
                        volumeDragging = true;
                    }
                }
            }

            if (const auto* m = e.getIf<Event::MouseMoved>()) {
                if (volumeDragging)
                    setVolumeFromX(w.mapPixelToCoords(m->position).x);
            }

            if (const auto* m = e.getIf<Event::MouseButtonReleased>()) {
                if (m->button == sf::Mouse::Button::Left)
                    volumeDragging = false;
            }

            return;
        }

        if (continueBtn.isClicked(e, w)) {
            paused = false;
            inSettings = false;
        }
        else if (settingsBtn.isClicked(e, w)) {
            inSettings = true;
        }
        else if (quitBtn.isClicked(e, w)) {
            w.close();
        }
        return;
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

    if (inSettings) {
        sf::RectangleShape panel({ 320.f, 320.f });
        panel.setPosition({ 480.f, 230.f });
        panel.setFillColor(sf::Color(25, 20, 40));
        panel.setOutlineThickness(3.f);
        panel.setOutlineColor(sf::Color::White);
        w.draw(panel);

        sf::Text title(font, "SETTINGS", 34);
        title.setFillColor(sf::Color::White);
        title.setPosition({ 575.f, 255.f });
        w.draw(title);

        sf::Text soundLabel(font, "Sound", 24);
        soundLabel.setFillColor(sf::Color(240, 225, 175));
        soundLabel.setPosition({ 510.f, 325.f });
        w.draw(soundLabel);

        sf::RectangleShape soundBox({ 140.f, 45.f });
        soundBox.setPosition({ 660.f, 312.f });
        soundBox.setFillColor(sf::Color(48, 25, 85));
        soundBox.setOutlineThickness(2.f);
        soundBox.setOutlineColor(sf::Color(205, 165, 90));
        w.draw(soundBox);

        sf::Text soundValue(font, state.soundOn ? "ON" : "OFF", 24);
        soundValue.setFillColor(sf::Color(255, 230, 180));
        soundValue.setPosition({ 712.f, 320.f });
        w.draw(soundValue);

        sf::Text volumeLabel(font, "Volume", 24);
        volumeLabel.setFillColor(sf::Color(240, 225, 175));
        volumeLabel.setPosition({ 510.f, 390.f });
        w.draw(volumeLabel);

        sf::RectangleShape track({ 180.f, 20.f });
        track.setPosition({ 610.f, 390.f });
        track.setFillColor(sf::Color(40, 40, 50));
        track.setOutlineThickness(1.f);
        track.setOutlineColor(sf::Color(120, 120, 130));
        w.draw(track);

        float fillW = 180.f * state.soundVolume / 100.f;
        sf::RectangleShape fill({ fillW, 20.f });
        fill.setPosition({ 610.f, 390.f });
        fill.setFillColor(sf::Color(120, 220, 140));
        w.draw(fill);

        sf::RectangleShape handle({ 12.f, 28.f });
        handle.setPosition({ 610.f + fillW - 6.f, 386.f });
        handle.setFillColor(sf::Color::White);
        w.draw(handle);

        backBtn.update(w);
        backBtn.draw(w);

        return;
    }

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
