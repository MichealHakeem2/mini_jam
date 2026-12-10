#include "AssetManager.h"

std::unordered_map<std::string, std::unique_ptr<sf::Texture>> AssetManager::cache;

const sf::Texture* AssetManager::get(const std::string& path)
{
    if (cache.find(path) != cache.end())
        return cache[path].get();

    std::unique_ptr<sf::Texture> tex = std::make_unique<sf::Texture>();

    if (!tex->loadFromFile(path)) {
        cache[path] = nullptr;
        return nullptr;
    }

    const sf::Texture* ptr = tex.get();
    cache[path] = std::move(tex);
    return ptr;
}
