#include "StoryScene.h"

StoryScene::StoryScene(GameState& s, const Font&)
    : state(s), sprite(textures[0])
{
    const char* paths[COUNT] = {
        "assets/ui/cutscene/cutscene-01.png",
        "assets/ui/cutscene/cutscene-02.png",
        "assets/ui/cutscene/cutsceene-03.png",  
        "assets/ui/cutscene/cutscene-04.png",
        "assets/ui/cutscene/cutscene-05.png"
    };

    for (std::size_t i = 0; i < COUNT; ++i)
        if (!textures[i].loadFromFile(paths[i]))
            throw std::runtime_error(std::string("Failed to load ") + paths[i]);

    durations = { 3.f,  3.f,  0.15f, 3.f,  4.f };

    showImage(0);
}

void StoryScene::showImage(std::size_t i) {
    index = i;
    timer = 0.f;
    sprite.setTexture(textures[i], true);
}

void StoryScene::nextImage() {
    if (index + 1 >= COUNT) state.goTo(SceneId::Outside);
    else showImage(index + 1);
}

void StoryScene::handleEvent(const Event& e, RenderWindow&) {
    if (e.is<Event::MouseButtonPressed>() || e.is<Event::KeyPressed>())
        nextImage();
}

void StoryScene::update(float dt) {
    timer += dt;
    if (timer >= durations[index]) nextImage();
}

void StoryScene::draw(RenderWindow& w) {
    w.clear(Color::Black);

    const View& view = w.getView();
    Vector2f viewSize = view.getSize();
    Vector2u tex = textures[index].getSize();

    float scale = std::min(viewSize.x / tex.x, viewSize.y / tex.y);
    sprite.setOrigin({ tex.x / 2.f, tex.y / 2.f });
    sprite.setScale({ scale, scale });
    sprite.setPosition(view.getCenter());

    float fade = 0.4f;
    float a = (index == 3) ? 1.f : std::min(timer / fade, 1.f);
    sprite.setColor(Color(255, 255, 255, static_cast<std::uint8_t>(a * 255)));

    w.draw(sprite);
}