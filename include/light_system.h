#ifndef LIGHT_SYSTEM_H
#define LIGHT_SYSTEM_H

#include <SFML/Graphics.hpp>

class LightSystem
{
private:
    float timer;
    bool orange;

public:
    LightSystem();

    void reset();
    void update(float deltaTime);
    bool isOrange() const;
    void drawOverlay(sf::RenderWindow* window, int width, int height) const;
};

#endif
