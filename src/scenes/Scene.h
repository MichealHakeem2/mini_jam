#pragma once
#include <SFML/Graphics.hpp>
using namespace sf;
using namespace std;
class Scene {
public:
    virtual ~Scene() = default;
    virtual void handleEvent(const sf::Event& e, sf::RenderWindow& w) = 0;
    virtual void update(float dt) = 0;
    virtual void draw(sf::RenderWindow& w) = 0;
    virtual bool wantsMouse() const { return true; }
};