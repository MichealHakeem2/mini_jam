#include <iostream>
#include <SFML/Graphics.hpp>
#include <optional>
#include "core/GameState.h"
#include "scenes/SceneManager.h"
using namespace std;
using namespace sf;
int main()
{
    RenderWindow window(VideoMode({ 1280, 720 }), "Game");
    window.setFramerateLimit(60);

    Font font;
    if (!font.openFromFile("C:/Windows/Fonts/arial.ttf"))
        return -1;

    GameState state;
    SceneManager scenes(state, font);
    Clock clock;

    while (window.isOpen())
    {
        float dt = clock.restart().asSeconds();

        while (const optional event = window.pollEvent())
        {
            if (event->is<Event::Closed>())
                window.close();
            scenes.handleEvent(*event, window);
        }

        scenes.update(dt);
        scenes.draw(window);
        window.display();
    }
}
