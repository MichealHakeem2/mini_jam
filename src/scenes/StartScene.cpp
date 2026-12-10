#include "StartScene.h"
#include <algorithm>
#include "../core/AssetManager.h"

namespace {

std::optional<sf::Sprite> loadSprite(const std::string& path)
{
    const sf::Texture* t = AssetManager::get(path);
    if (t == nullptr)
        return std::nullopt;

    std::optional<sf::Sprite> s;
    s.emplace(*t);
    return s;
}

sf::FloatRect boundsOf(const sf::Sprite& s)
{
    sf::Vector2u size = s.getTexture().getSize();
    sf::Vector2f scale = s.getScale();
    return sf::FloatRect(s.getPosition(),
        { size.x * scale.x, size.y * scale.y });
}

}

StartScene::StartScene(GameState& s, const Font&)
    : state(s)
{
    bg = loadSprite("assets/start menu/start menu.png");
    if (bg) {
        sf::Vector2u size = bg->getTexture().getSize();
        float scale = std::max(1280.f / (float)size.x,
            720.f / (float)size.y);
        bg->setScale({ scale, scale });
        bg->setPosition({
            (1280.f - size.x * scale) * 0.5f,
            (720.f - size.y * scale) * 0.5f
        });
    }

    creditsBg = loadSprite("assets/start menu/CREDIT SCENE.png");
    if (creditsBg) {
        sf::Vector2u size = creditsBg->getTexture().getSize();
        float scale = std::max(1280.f / (float)size.x,
            720.f / (float)size.y);
        creditsBg->setScale({ scale, scale });
        creditsBg->setPosition({
            (1280.f - size.x * scale) * 0.5f,
            (720.f - size.y * scale) * 0.5f
        });
    }

    auto place = [](std::optional<sf::Sprite>& s, float cx, float cy) {
        if (!s)
            return;
        sf::Vector2u size = s->getTexture().getSize();
        s->setPosition({
            cx - size.x * 0.5f,
            cy - size.y * 0.5f
        });
    };

    place(startBtn = loadSprite("assets/start menu/start.png"), 640.f, 430.f);
    place(creditsBtn = loadSprite("assets/start menu/credits.png"), 640.f, 545.f);
    place(exitBtn = loadSprite("assets/start menu/exit.png"), 640.f, 655.f);

    if (startBtn) startBounds = boundsOf(*startBtn);
    if (creditsBtn) creditsBounds = boundsOf(*creditsBtn);
    if (exitBtn) exitBounds = boundsOf(*exitBtn);
}

void StartScene::handleEvent(const Event& e, RenderWindow& w)
{
    if (const auto* m = e.getIf<Event::MouseMoved>())
        mousePos = w.mapPixelToCoords(m->position);

    if (const auto* k = e.getIf<Event::KeyPressed>()) {
        if (k->code == sf::Keyboard::Key::Escape && showCredits) {
            showCredits = false;
            return;
        }
    }

    if (showCredits) {
        if (const auto* m = e.getIf<Event::MouseButtonPressed>()) {
            if (m->button == sf::Mouse::Button::Left)
                showCredits = false;
        }
        return;
    }

    if (const auto* m = e.getIf<Event::MouseButtonPressed>()) {
        if (m->button != sf::Mouse::Button::Left)
            return;

        sf::Vector2f pos = w.mapPixelToCoords(m->position);

        if (startBtn && startBounds.contains(pos)) {
            state.goTo(SceneId::Story);
            return;
        }

        if (creditsBtn && creditsBounds.contains(pos)) {
            showCredits = true;
            return;
        }

        if (exitBtn && exitBounds.contains(pos))
            w.close();
    }
}

void StartScene::update(float) {}

void StartScene::draw(RenderWindow& w)
{
    if (showCredits) {
        if (creditsBg)
            w.draw(*creditsBg);
        else
            w.clear(sf::Color(20, 15, 30));
        return;
    }

    if (bg)
        w.draw(*bg);
    else
        w.clear(sf::Color(30, 20, 48));

    if (startBtn) w.draw(*startBtn);
    if (creditsBtn) w.draw(*creditsBtn);
    if (exitBtn) w.draw(*exitBtn);
}
