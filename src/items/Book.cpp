
#include "Book.h"

#include <iostream>

Book::Book(sf::Vector2f position, sf::Vector2f size)
{
    // Book in the game world
    shape_.setPosition(position);
    shape_.setSize(size);
    shape_.setFillColor(sf::Color(90, 45, 25));

    // Book UI panel
    panelShape_.setPosition({ 150.f, 120.f });
    panelShape_.setSize({ 500.f, 320.f });
    panelShape_.setFillColor(sf::Color(25, 15, 35));
    panelShape_.setOutlineThickness(3.f);
    panelShape_.setOutlineColor(sf::Color::White);

    // Invisible close button hitbox over the top-right of the image
    closeButtonShape_.setSize({ 40.f, 40.f });
    closeButtonShape_.setPosition({
        panelShape_.getPosition().x + panelShape_.getSize().x - 50.f,
        panelShape_.getPosition().y + 10.f
        });

    // Load the book UI image
    bookUIImageLoaded = bookUITexture.loadFromFile(
        "assets/ui/in game/book ui.png"
    );

    if (bookUIImageLoaded)
    {
        std::cout << "Book UI image loaded successfully!\n";
    }
    else
    {
        std::cout << "Failed to load Book UI image!\n";
    }
}

void Book::setFont(const sf::Font& font)
{
    font_ = &font;
}

void Book::setTexture(const sf::Texture& texture)
{
    texture_ = &texture;
}

void Book::setPages(const std::vector<std::string>& pages)
{
    pages_ = pages;
    currentPage_ = 0;
}

void Book::open()
{
    open_ = true;
}

void Book::close()
{
    open_ = false;
}

void Book::toggle()
{
    open_ = !open_;
}

bool Book::isOpen() const
{
    return open_;
}

void Book::nextPage()
{
    if (currentPage_ + 1 < static_cast<int>(pages_.size()))
    {
        currentPage_++;
    }
}

void Book::prevPage()
{
    if (currentPage_ > 0)
    {
        currentPage_--;
    }
}

std::string Book::currentPageText() const
{
    if (pages_.empty())
        return "";

    if (currentPage_ < 0 ||
        currentPage_ >= static_cast<int>(pages_.size()))
    {
        return "";
    }

    return pages_[currentPage_];
}

bool Book::isNear(const sf::FloatRect& playerBounds) const
{
    return shape_.getGlobalBounds()
        .findIntersection(playerBounds).has_value();
}

bool Book::contains(sf::Vector2f point) const
{
    return shape_.getGlobalBounds().contains(point);
}

void Book::handleEvent(const sf::Event& event)
{
    if (!open_)
        return;

    // Close using the X position on the image
    if (const auto* mouse =
        event.getIf<sf::Event::MouseButtonPressed>())
    {
        if (mouse->button == sf::Mouse::Button::Left)
        {
            sf::Vector2f mousePos(
                static_cast<float>(mouse->position.x),
                static_cast<float>(mouse->position.y)
            );

            if (closeButtonShape_.getGlobalBounds().contains(mousePos))
            {
                close();
            }
        }
    }

    // Close using Escape
    if (const auto* key =
        event.getIf<sf::Event::KeyPressed>())
    {
        if (key->code == sf::Keyboard::Key::Escape)
        {
            close();
        }
    }
}

void Book::drawWorld(sf::RenderWindow& window)
{
    if (texture_)
    {
        sf::Sprite sprite(*texture_);

        sprite.setPosition(shape_.getPosition());

        sf::Vector2u textureSize = texture_->getSize();

        if (textureSize.x > 0 && textureSize.y > 0)
        {
            sprite.setScale({
                shape_.getSize().x / static_cast<float>(textureSize.x),
                shape_.getSize().y / static_cast<float>(textureSize.y)
                });
        }

        window.draw(sprite);
    }
    else
    {
        window.draw(shape_);
    }
}

void Book::drawOverlay(sf::RenderWindow& window)
{
    if (!open_)
        return;

    if (bookUIImageLoaded)
    {
        sf::Sprite bookSprite(bookUITexture);

        bookSprite.setPosition(panelShape_.getPosition());

        sf::Vector2u imageSize = bookUITexture.getSize();

        if (imageSize.x > 0 && imageSize.y > 0)
        {
            bookSprite.setScale({
                panelShape_.getSize().x / static_cast<float>(imageSize.x),
                panelShape_.getSize().y / static_cast<float>(imageSize.y)
                });
        }

        window.draw(bookSprite);
    }
    else
    {
        window.draw(panelShape_);
    }
}
