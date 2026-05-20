#ifndef PORTAL_SYSTEM_H
#define PORTAL_SYSTEM_H

#include <SFML/Graphics.hpp>
#include "position.h"
#include "room.h"

const int PORTAL_COUNT = 4;

struct Portal
{
    Position position;
    bool correct;
};

class PortalSystem
{
private:
    Portal portals[PORTAL_COUNT];
    float cooldown;
    bool hunterActive;
    Position hunterPosition;
    float hunterMoveTimer;

    int sign(int value) const;

public:
    PortalSystem();

    void reset();
    void update(float deltaTime, const Room* room, Position playerPosition);
    bool tryUsePortal(Position* playerPosition);
    void draw(sf::RenderWindow* window, float tileSize, const sf::Texture* enemyTexture, const sf::Texture* portalTexture) const;
    bool touchesPlayer(Position playerPosition) const;
};

#endif
