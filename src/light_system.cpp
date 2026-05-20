#include "light_system.h"

LightSystem::LightSystem()
{
    timer = 0.0f;
    orange = false;
}

void LightSystem::reset()
{
    timer = 0.0f;
    orange = false;
}

void LightSystem::update(float deltaTime)
{
    timer = timer + deltaTime;

    if (timer > 5.0f)
    {
        timer = 0.0f;
        orange = !orange;
    }
}

bool LightSystem::isOrange() const
{
    return orange;
}

void LightSystem::drawOverlay(sf::RenderWindow* window, int width, int height) const
{
    sf::RectangleShape rectangle;

    rectangle.setSize(sf::Vector2f(static_cast<float>(width), static_cast<float>(height)));
    rectangle.setPosition(sf::Vector2f(0.0f, 0.0f));

    if (orange)
    {
        rectangle.setFillColor(sf::Color(255, 135, 20, 55));
    }
    else
    {
        rectangle.setFillColor(sf::Color(60, 220, 100, 35));
    }

    window->draw(rectangle);
}
