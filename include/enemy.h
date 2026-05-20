#ifndef ENEMY_H
#define ENEMY_H

#include <string>
#include "position.h"

class Room;

class Enemy
{
private:
    std::string name;
    char symbol;
    int type;
    int roomId;
    Position position;
    float timeAccumulator;
    bool active;

    int sign(int value) const;
    float getMoveDelay() const;

public:
    Enemy();

    void configure(const std::string& enemyName, char enemySymbol, int enemyType, int startRoomId, int startRow, int startCol);

    std::string getName() const;
    char getSymbol() const;
    int getType() const;
    int getRoomId() const;
    Position getPosition() const;
    bool isActive() const;

    void update(float deltaTime, const Room* room, Position playerPosition, int playerRoomId);
    bool touchesPlayer(Position playerPosition, int playerRoomId) const;
};

#endif
