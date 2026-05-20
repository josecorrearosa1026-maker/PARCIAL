#ifndef BOSS_SYSTEM_H
#define BOSS_SYSTEM_H

#include <SFML/Graphics.hpp>
#include "position.h"
#include "projectile_system.h"
#include "room.h"

class BossSystem
{
private:
    Position bossPosition;
    bool active;
    float moveTimer;
    float teleportTimer;
    float shootTimer;
    ProjectileSystem projectiles;

    int teleportIndex;
    int sign(int value) const;
    void teleport();
    void shootAt(Position playerPosition);

public:
    BossSystem();

    void configure(float tileSize);
    void reset();
    void update(float deltaTime, const Room* room, Position playerPosition);
    void draw(sf::RenderWindow* window, float tileSize, const sf::Texture* enemyTexture) const;
    bool touchesPlayer(Position playerPosition) const;
};

#endif
