
#include "StartScene.h"

StartScene::StartScene(GameState& s, const sf::Font& f)
    : state(s),
    title(f, "Cat Witch Game", 56),
    play(f, "PLAY", { 540.f, 400.f }, { 200.f, 65.f })
{
    // Center title horizontally and vertically
    sf::FloatRect bounds = title.getLocalBounds();

    title.setOrigin({
        bounds.position.x + bounds.size.x / 2.f,
        bounds.position.y + bounds.size.y / 2.f
        });

    title.setPosition({ 640.f, 200.f });
    title.setFillColor(sf::Color(255, 225, 180));
}

void StartScene::handleEvent(const sf::Event& e, sf::RenderWindow& w)
{
    if (play.isClicked(e, w))
        state.goTo(SceneId::Story);
}

void StartScene::update(float dt)
{
}

void StartScene::draw(sf::RenderWindow& w)
{
    w.clear(sf::Color(30, 20, 48));

    play.update(w);

    w.draw(title);
    play.draw(w);
}
