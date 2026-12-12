#include <SFML/Graphics.hpp>
#include <optional>
#include <windows.h>
#include <filesystem>
#include "core/GameState.h"
#include "scenes/SceneManager.h"

int main()
{
    wchar_t exePath[MAX_PATH];
    if (GetModuleFileNameW(nullptr, exePath, MAX_PATH) > 0)
        std::filesystem::current_path(std::filesystem::path(exePath).parent_path());

    sf::RenderWindow window(sf::VideoMode({ 1280, 720 }), "Cat Witch Game");
    window.setFramerateLimit(60);

    sf::Font font;
    if (!font.openFromFile("C:/Windows/Fonts/arial.ttf"))
        return -1;

    GameState state;
    SceneManager scenes(state, font);
    sf::Clock clock;
    bool cursorVisible = true;

    while (window.isOpen())
    {
        float dt = clock.restart().asSeconds();
        if (dt > 0.05f)
            dt = 0.05f;

        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
                window.close();
            scenes.handleEvent(*event, window);
        }

        scenes.update(dt);

        bool wantCursor = scenes.wantsMouse();

        if (wantCursor != cursorVisible)
        {
            cursorVisible = wantCursor;
            window.setMouseCursorVisible(cursorVisible);
        }

        scenes.draw(window);
        window.display();
    }

    return 0;
}
