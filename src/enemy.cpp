#include "enemy.h"
#include "room.h"

Enemy::Enemy()
{
    name = "";
    symbol = '?';
    type = 0;
    roomId = -1;
    position.row = 0;
    position.col = 0;
    timeAccumulator = 0.0f;
    active = false;
}

void Enemy::configure(const std::string& enemyName, char enemySymbol, int enemyType, int startRoomId, int startRow, int startCol)
{
    name = enemyName;
    symbol = enemySymbol;
    type = enemyType;
    roomId = startRoomId;
    position.row = startRow;
    position.col = startCol;
    timeAccumulator = 0.0f;
    active = true;
}

std::string Enemy::getName() const
{
    return name;
}

char Enemy::getSymbol() const
{
    return symbol;
}

int Enemy::getType() const
{
    return type;
}

int Enemy::getRoomId() const
{
    return roomId;
}

Position Enemy::getPosition() const
{
    return position;
}

bool Enemy::isActive() const
{
    return active;
}

void Enemy::update(float deltaTime, const Room* room, Position playerPosition, int playerRoomId)
{
    int rowStep;
    int colStep;
    int nextRow;
    int nextCol;

    if (!active || room == 0 || roomId != playerRoomId)
    {
        return;
    }

    timeAccumulator = timeAccumulator + deltaTime;

    if (timeAccumulator < getMoveDelay())
    {
        return;
    }

    timeAccumulator = 0.0f;
    rowStep = sign(playerPosition.row - position.row);
    colStep = sign(playerPosition.col - position.col);
    nextRow = position.row;
    nextCol = position.col;

    if (type == 1)
    {
        if (playerPosition.col != position.col)
        {
            nextCol = position.col + colStep;
        }
        else
        {
            nextRow = position.row + rowStep;
        }
    }
    else
    {
        if (playerPosition.row != position.row)
        {
            nextRow = position.row + rowStep;
        }
        else
        {
            nextCol = position.col + colStep;
        }
    }

    if (room->isWalkable(nextRow, nextCol))
    {
        position.row = nextRow;
        position.col = nextCol;
    }
}

bool Enemy::touchesPlayer(Position playerPosition, int playerRoomId) const
{
    return active && roomId == playerRoomId && position.row == playerPosition.row && position.col == playerPosition.col;
}

int Enemy::sign(int value) const
{
    if (value > 0)
    {
        return 1;
    }

    if (value < 0)
    {
        return -1;
    }

    return 0;
}

float Enemy::getMoveDelay() const
{
    if (type == 1)
    {
        if (roomId == 3)
        {
            return 0.75f;
        }

        return 0.35f;
    }

    return 0.70f;
}
