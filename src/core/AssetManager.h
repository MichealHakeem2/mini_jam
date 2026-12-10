#pragma once

#include <SFML/Graphics.hpp>
#include <memory>
#include <string>
#include <unordered_map>

class AssetManager {
public:
    static const sf::Texture* get(const std::string& path);

private:
    static std::unordered_map<std::string, std::unique_ptr<sf::Texture>> cache;
};
