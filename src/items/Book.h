#pragma once

#include <SFML/Graphics/Color.hpp>
#include <SFML/Graphics/Font.hpp>
#include <SFML/Graphics/RectangleShape.hpp>
#include <SFML/Graphics/RenderTarget.hpp>
#include <SFML/Graphics/RenderWindow.hpp>
#include <SFML/Graphics/Texture.hpp>
#include <SFML/Window/Event.hpp>
#include <string>
#include <vector>

class Book {
public:
    Book(sf::Vector2f position = {0.0f, 0.0f}, sf::Vector2f size = {48.0f, 56.0f});

    void setFont(const sf::Font* font);
    void setTexture(const sf::Texture* texture);
    void setPages(std::vector<std::string> pages);

    void open();
    void close();
    void toggle();
    bool isOpen() const;

    void nextPage();
    void prevPage();
    const std::string& currentPageText() const;

    bool isNear(sf::Vector2f playerCenter, float maxDistance = 90.0f) const;
    bool contains(sf::Vector2f point) const;

    void handleEvent(const sf::Event& event, const sf::RenderWindow& window);
    void drawWorld(sf::RenderTarget& target) const;
    void drawOverlay(sf::RenderTarget& target) const;

private:
    sf::RectangleShape shape_;
    sf::RectangleShape panelShape_;
    sf::RectangleShape closeButtonShape_;
    const sf::Texture* texture_ = nullptr;
    const sf::Font* font_ = nullptr;
    std::vector<std::string> pages_;
    std::size_t currentPage_ = 0;
    bool open_ = false;
};
