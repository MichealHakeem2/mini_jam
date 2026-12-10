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

SceneManager::SceneManager(GameState& s, const sf::Font& f) : state(s), font(f) {
    change(SceneId::Start);
}

void SceneManager::change(SceneId id) {
    state.current = id;
    switch (id) {
    case SceneId::Start:
        current = std::make_unique<StartScene>(state, font);
        break;
    case SceneId::Story:
        current = std::make_unique<StoryScene>(state, font);
        break;
    case SceneId::Outside:
        state.lastRoom = id;
        current = std::make_unique<OutsideRoom>(state, font);
        break;
    case SceneId::LivingRoom:
        state.lastRoom = id;
        current = std::make_unique<LivingRoom>(state, font);
        break;
    case SceneId::Kitchen:
        state.lastRoom = id;
        current = std::make_unique<KitchenRoom>(state, font);
        break;
    case SceneId::PotionRoom:
        state.lastRoom = id;
        current = std::make_unique<PotionRoom>(state, font);
        break;
    case SceneId::GameOver:
        current = std::make_unique<GameOverScene>(state, font);
        break;
    case SceneId::Success:
        current = std::make_unique<SuccessScene>(state, font);
        break;
    case SceneId::Final:
        current = std::make_unique<FinalScene>(state, font);
        break;
    }
}

void SceneManager::handleEvent(const sf::Event& e, sf::RenderWindow& w) {
    if (const auto* k = e.getIf<sf::Event::KeyPressed>())
        if (k->code == sf::Keyboard::Key::G) state.goTo(SceneId::GameOver);
    current->handleEvent(e, w);
}

void SceneManager::update(float dt) {
    if (state.hasRequest) {
        state.hasRequest = false;
        change(state.requested);
    }
    current->update(dt);
}

void SceneManager::draw(sf::RenderWindow& w) { current->draw(w); }

bool SceneManager::wantsMouse() const { return current->wantsMouse(); }