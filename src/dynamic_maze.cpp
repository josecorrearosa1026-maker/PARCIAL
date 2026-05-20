#include "dynamic_maze.h"

DynamicMaze::DynamicMaze()
{
    roomTimer = 0.0f;
    shuffleTimer = 0.0f;
    moveTimer = 0.0f;
    pattern = 0;
    hunterActive = false;
    hunterPosition.row = 6;
    hunterPosition.col = 2;
}

void DynamicMaze::reset(Room* room, Position playerPosition)
{
    roomTimer = 0.0f;
    shuffleTimer = 0.0f;
    moveTimer = 0.0f;
    pattern = 0;
    hunterActive = false;
    hunterPosition.row = 6;
    hunterPosition.col = 2;
    applyPattern(room, playerPosition);
}

void DynamicMaze::activateHunter()
{
    hunterActive = true;
}

bool DynamicMaze::isHunterActive() const
{
    return hunterActive;
}

void DynamicMaze::update(float deltaTime, Room* room, Position playerPosition)
{
    int rowStep;
    int colStep;
    int nextRow;
    int nextCol;

    roomTimer = roomTimer + deltaTime;
    shuffleTimer = shuffleTimer + deltaTime;
    moveTimer = moveTimer + deltaTime;

    if (roomTimer > 4.0f)
    {
        hunterActive = true;
    }

    if (shuffleTimer > 3.0f)
    {
        shuffleTimer = 0.0f;
        pattern = 1 - pattern;
        applyPattern(room, playerPosition);
    }

    if (hunterActive && moveTimer > 0.30f)
    {
        moveTimer = 0.0f;
        rowStep = sign(playerPosition.row - hunterPosition.row);
        colStep = sign(playerPosition.col - hunterPosition.col);
        nextRow = hunterPosition.row;
        nextCol = hunterPosition.col;

        if (playerPosition.col != hunterPosition.col)
        {
            nextCol = hunterPosition.col + colStep;
        }
        else
        {
            nextRow = hunterPosition.row + rowStep;
        }

        if (room->isWalkable(nextRow, nextCol))
        {
            hunterPosition.row = nextRow;
            hunterPosition.col = nextCol;
        }
    }
}

void DynamicMaze::draw(sf::RenderWindow* window, float tileSize, const sf::Texture* enemyTexture) const
{
    sf::RectangleShape rectangle;
    float size;

    if (!hunterActive)
    {
        return;
    }

    size = tileSize - 4.0f;
    rectangle.setSize(sf::Vector2f(size, size));
    rectangle.setPosition(sf::Vector2f(static_cast<float>(hunterPosition.col) * tileSize + 2.0f, static_cast<float>(hunterPosition.row) * tileSize + 2.0f));
    rectangle.setFillColor(sf::Color(220, 40, 55));
    rectangle.setTexture(enemyTexture);
    window->draw(rectangle);
}

bool DynamicMaze::touchesPlayer(Position playerPosition) const
{
    return hunterActive && hunterPosition.row == playerPosition.row && hunterPosition.col == playerPosition.col;
}

void DynamicMaze::applyPattern(Room* room, Position playerPosition)
{
    int row;
    int col;

    for (row = 1; row < ROOM_ROWS - 1; row++)
    {
        for (col = 1; col < ROOM_COLS - 1; col++)
        {
            room->setTile(row, col, '.');
        }
    }

    if (pattern == 0)
    {
        for (row = 2; row < ROOM_ROWS - 2; row++)
        {
            if (row != 4)
            {
                room->setTile(row, 6, '#');
            }
        }

        for (col = 8; col < 18; col++)
        {
            if (col != 14)
            {
                room->setTile(3, col, '#');
            }
        }
    }
    else
    {
        for (row = 1; row < ROOM_ROWS - 2; row++)
        {
            if (row != 6)
            {
                room->setTile(row, 13, '#');
            }
        }

        for (col = 3; col < 12; col++)
        {
            if (col != 7)
            {
                room->setTile(5, col, '#');
            }
        }
    }

    room->setTile(playerPosition.row, playerPosition.col, '.');
    room->setTile(2, 17, '.');
}

int DynamicMaze::sign(int value) const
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
