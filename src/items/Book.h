
#pragma once

#include <SFML/Graphics.hpp>
#include <string>
#include <vector>

class Book
{
public:
    Book(sf::Vector2f position, sf::Vector2f size);

    void setFont(const sf::Font& font);
    void setTexture(const sf::Texture& texture);
    void setPages(const std::vector<std::string>& pages);

    void open();
    void close();
    void toggle();

    bool isOpen() const;

    void nextPage();
    void prevPage();

    std::string currentPageText() const;

    bool isNear(const sf::FloatRect& playerBounds) const;
    bool contains(sf::Vector2f point) const;

    void handleEvent(const sf::Event& event);

    void drawWorld(sf::RenderWindow& window);
    void drawOverlay(sf::RenderWindow& window);

private:
    sf::RectangleShape shape_;
    sf::RectangleShape panelShape_;
    sf::RectangleShape closeButtonShape_;

    const sf::Texture* texture_ = nullptr;
    const sf::Font* font_ = nullptr;

    sf::Texture bookUITexture;
    bool bookUIImageLoaded = false;

    std::vector<std::string> pages_;
    int currentPage_ = 0;

    bool open_ = false;
};
