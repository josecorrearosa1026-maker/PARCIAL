#ifndef GUARDIAN_SYSTEM_H
#define GUARDIAN_SYSTEM_H

#include <SFML/Graphics.hpp>
#include "position.h"
#include "room.h"

const int GUARDIAN_COUNT = 3;

class GuardianSystem
{
private:
    Position guardians[GUARDIAN_COUNT];
    bool active[GUARDIAN_COUNT];
    bool awakened;
    float moveTimer;

    int sign(int value) const;
    int distance(Position first, Position second) const;

public:
    GuardianSystem();

    void reset();
    void update(float deltaTime, const Room* room, Position playerPosition, Position heartPosition, bool heartCarried);
    void draw(sf::RenderWindow* window, float tileSize, const sf::Texture* enemyTexture) const;
    bool touchesPlayer(Position playerPosition) const;
};

#endif
