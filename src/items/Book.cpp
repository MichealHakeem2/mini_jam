#include "items/Book.h"

#include <SFML/Graphics/Sprite.hpp>
#include <SFML/Graphics/Text.hpp>
#include <cmath>

Book::Book(sf::Vector2f position, sf::Vector2f size) {
    shape_.setPosition(position);
    shape_.setSize(size);
    shape_.setFillColor(sf::Color(145, 75, 45));
    shape_.setOutlineThickness(2.0f);
    shape_.setOutlineColor(sf::Color(235, 200, 120));

    panelShape_.setPosition({150.0f, 120.0f});
    panelShape_.setSize({500.0f, 320.0f});
    panelShape_.setFillColor(sf::Color(20, 20, 30, 230));
    panelShape_.setOutlineThickness(2.0f);
    panelShape_.setOutlineColor(sf::Color(200, 200, 220));

    closeButtonShape_.setPosition({340.0f, 376.0f});
    closeButtonShape_.setSize({120.0f, 44.0f});
    closeButtonShape_.setFillColor(sf::Color(70, 70, 90));
    closeButtonShape_.setOutlineThickness(2.0f);
    closeButtonShape_.setOutlineColor(sf::Color::White);
}

void Book::setFont(const sf::Font* font) {
    font_ = font;
}

void Book::setTexture(const sf::Texture* texture) {
    texture_ = texture;
}

void Book::setPages(std::vector<std::string> pages) {
    pages_ = std::move(pages);
    currentPage_ = 0;
}

void Book::open() {
    open_ = true;
}

void Book::close() {
    open_ = false;
}

void Book::toggle() {
    open_ = !open_;
}

bool Book::isOpen() const {
    return open_;
}

void Book::nextPage() {
    if (!pages_.empty() && currentPage_ + 1 < pages_.size()) {
        ++currentPage_;
    }
}

void Book::prevPage() {
    if (currentPage_ > 0) {
        --currentPage_;
    }
}

const std::string& Book::currentPageText() const {
    static const std::string kEmpty;
    if (pages_.empty() || currentPage_ >= pages_.size()) {
        return kEmpty;
    }
    return pages_[currentPage_];
}

bool Book::isNear(sf::Vector2f playerCenter, float maxDistance) const {
    const sf::Vector2f pos = shape_.getPosition();
    const sf::Vector2f size = shape_.getSize();
    const sf::Vector2f center{pos.x + size.x * 0.5f, pos.y + size.y * 0.5f};
    return std::hypot(playerCenter.x - center.x, playerCenter.y - center.y) <= maxDistance;
}

bool Book::contains(sf::Vector2f point) const {
    return shape_.getGlobalBounds().contains(point);
}

void Book::handleEvent(const sf::Event& event, const sf::RenderWindow& window) {
    if (!open_) {
        return;
    }
    if (const auto* pressed = event.getIf<sf::Event::MouseButtonPressed>()) {
        if (pressed->button == sf::Mouse::Button::Left) {
            const sf::Vector2f point = window.mapPixelToCoords(pressed->position);
            if (closeButtonShape_.getGlobalBounds().contains(point)) {
                close();
            }
        }
    } else if (const auto* key = event.getIf<sf::Event::KeyPressed>()) {
        if (key->code == sf::Keyboard::Key::Escape) {
            close();
        }
    }
}

void Book::drawWorld(sf::RenderTarget& target) const {
    if (texture_) {
        sf::Sprite sprite(*texture_);
        sprite.setPosition(shape_.getPosition());
        const sf::Vector2u texSize = texture_->getSize();
        if (texSize.x > 0 && texSize.y > 0) {
            const sf::Vector2f size = shape_.getSize();
            sprite.setScale({size.x / texSize.x, size.y / texSize.y});
        }
        target.draw(sprite);
        return;
    }
    target.draw(shape_);
}

void Book::drawOverlay(sf::RenderTarget& target) const {
    if (!open_) {
        return;
    }
    target.draw(panelShape_);
    target.draw(closeButtonShape_);

    if (font_) {
        sf::Text body(*font_, currentPageText(), 18);
        body.setPosition({panelShape_.getPosition().x + 20.0f, panelShape_.getPosition().y + 20.0f});
        body.setFillColor(sf::Color::White);
        target.draw(body);

        sf::Text closeText(*font_, "Close", 18);
        const sf::FloatRect b = closeText.getLocalBounds();
        const sf::Vector2f btnPos = closeButtonShape_.getPosition();
        const sf::Vector2f btnSize = closeButtonShape_.getSize();
        closeText.setPosition({
            btnPos.x + (btnSize.x - b.size.x) * 0.5f - b.position.x,
            btnPos.y + (btnSize.y - b.size.y) * 0.5f - b.position.y
        });
        target.draw(closeText);
    }
}
