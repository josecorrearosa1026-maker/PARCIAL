#ifndef DYNAMIC_MAZE_H
#define DYNAMIC_MAZE_H

#include <SFML/Graphics.hpp>
#include "position.h"
#include "room.h"

class DynamicMaze
{
private:
    float roomTimer;
    float shuffleTimer;
    float moveTimer;
    int pattern;
    bool hunterActive;
    Position hunterPosition;

    void applyPattern(Room* room, Position playerPosition);
    int sign(int value) const;

public:
    DynamicMaze();

    void reset(Room* room, Position playerPosition);
    void activateHunter();
    bool isHunterActive() const;
    void update(float deltaTime, Room* room, Position playerPosition);
    void draw(sf::RenderWindow* window, float tileSize, const sf::Texture* enemyTexture) const;
    bool touchesPlayer(Position playerPosition) const;
};

#endif
