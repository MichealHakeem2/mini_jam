#pragma once

#include <algorithm>
#include <optional>
#include <string>
#include <vector>

#include <SFML/Graphics.hpp>

#include "AssetManager.h"

class AnimatedSprite {
public: 
    AnimatedSprite() = default;

    AnimatedSprite(std::vector<std::string> framePaths, float fps = 8.f)
        : paths(framePaths), fps(fps)
    {
        for (int i = 0; i < (int)paths.size(); i++) {
            const sf::Texture* t = AssetManager::get(paths[i]);
            if (t != nullptr)
                frames.push_back(t);
        }

        if (frames.size() > 0) {
            sprite.emplace(*frames[0]);
            frameTime = 1.f / fps;
        }
    }

    bool valid() const { return sprite.has_value(); }

    void fit(float x, float y, float w, float h)
    {
        if (!sprite || frames.size() == 0)
            return;

        sf::Vector2u size = frames[0]->getSize();
        if (size.x == 0 || size.y == 0)
            return;

        float scale = std::min(w / (float)size.x, h / (float)size.y);

        sprite->setScale({ scale, scale });
        sprite->setPosition({
            x + (w - size.x * scale) * 0.5f,
            y + (h - size.y * scale) * 0.5f
        });
    }

    void update(float dt)
    {
        if (!sprite || frames.size() < 2)
            return;

        timer += dt;
        if (timer >= frameTime) {
            timer -= frameTime;
            index = (index + 1) % (int)frames.size();
            sprite->setTexture(*frames[index]);
        }
    }

    void draw(sf::RenderWindow& w)
    {
        if (sprite)
            w.draw(*sprite);
    }

private:
    std::vector<std::string> paths;
    std::vector<const sf::Texture*> frames;
    std::optional<sf::Sprite> sprite;

    float fps = 8.f;
    float frameTime = 0.125f;
    float timer = 0.f;
    int index = 0;
};
