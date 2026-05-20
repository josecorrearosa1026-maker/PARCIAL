#ifndef PROJECTILE_SYSTEM_H
#define PROJECTILE_SYSTEM_H

#include <SFML/Graphics.hpp>
#include "position.h"
#include "room.h"

const int MAX_PROJECTILES = 12;

struct Projectile
{
    float x;
    float y;
    float velocityX;
    float velocityY;
    bool active;
};

class ProjectileSystem
{
private:
    Projectile projectiles[MAX_PROJECTILES];
    float tileSize;

public:
    ProjectileSystem();

    void configure(float newTileSize);
    void clear();
    void shootFromCell(int row, int col, float velocityX, float velocityY);
    void update(float deltaTime, const Room* room);
    void draw(sf::RenderWindow* window, sf::Color color) const;
    bool touchesPlayer(Position playerPosition) const;
};

#endif
