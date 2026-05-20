#include "guardian_system.h"

GuardianSystem::GuardianSystem()
{
    reset();
}

void GuardianSystem::reset()
{
    int index;

    guardians[0].row = 1;
    guardians[0].col = 1;
    guardians[1].row = 1;
    guardians[1].col = ROOM_COLS - 2;
    guardians[2].row = ROOM_ROWS - 2;
    guardians[2].col = 1;

    for (index = 0; index < GUARDIAN_COUNT; index++)
    {
        active[index] = false;
    }

    awakened = false;
    moveTimer = 0.0f;
}

void GuardianSystem::update(float deltaTime, const Room* room, Position playerPosition, Position heartPosition, bool heartCarried)
{
    int index;
    int rowStep;
    int colStep;
    int nextRow;
    int nextCol;

    if (!awakened && (heartCarried || distance(playerPosition, heartPosition) <= 3))
    {
        awakened = true;

        for (index = 0; index < GUARDIAN_COUNT; index++)
        {
            active[index] = true;
        }
    }

    moveTimer = moveTimer + deltaTime;

    if (!awakened || moveTimer < 0.45f)
    {
        return;
    }

    moveTimer = 0.0f;

    for (index = 0; index < GUARDIAN_COUNT; index++)
    {
        if (active[index])
        {
            rowStep = sign(playerPosition.row - guardians[index].row);
            colStep = sign(playerPosition.col - guardians[index].col);
            nextRow = guardians[index].row;
            nextCol = guardians[index].col;

            if (playerPosition.col != guardians[index].col)
            {
                nextCol = guardians[index].col + colStep;
            }
            else
            {
                nextRow = guardians[index].row + rowStep;
            }

            if (room->isWalkable(nextRow, nextCol))
            {
                guardians[index].row = nextRow;
                guardians[index].col = nextCol;
            }
        }
    }
}

void GuardianSystem::draw(sf::RenderWindow* window, float tileSize, const sf::Texture* enemyTexture) const
{
    int index;
    sf::RectangleShape rectangle;

    rectangle.setSize(sf::Vector2f(tileSize - 6.0f, tileSize - 6.0f));
    rectangle.setFillColor(sf::Color(210, 45, 70));
    rectangle.setTexture(enemyTexture);

    for (index = 0; index < GUARDIAN_COUNT; index++)
    {
        if (active[index])
        {
            rectangle.setPosition(sf::Vector2f(static_cast<float>(guardians[index].col) * tileSize + 3.0f, static_cast<float>(guardians[index].row) * tileSize + 3.0f));
            window->draw(rectangle);
        }
    }
}

bool GuardianSystem::touchesPlayer(Position playerPosition) const
{
    int index;

    for (index = 0; index < GUARDIAN_COUNT; index++)
    {
        if (active[index] && guardians[index].row == playerPosition.row && guardians[index].col == playerPosition.col)
        {
            return true;
        }
    }

    return false;
}

int GuardianSystem::sign(int value) const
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

int GuardianSystem::distance(Position first, Position second) const
{
    int rowDistance;
    int colDistance;

    rowDistance = first.row - second.row;
    colDistance = first.col - second.col;

    if (rowDistance < 0)
    {
        rowDistance = rowDistance * -1;
    }

    if (colDistance < 0)
    {
        colDistance = colDistance * -1;
    }

    return rowDistance + colDistance;
}
