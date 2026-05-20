#include "projectile_system.h"

ProjectileSystem::ProjectileSystem()
{
    tileSize = 40.0f;
    clear();
}

void ProjectileSystem::configure(float newTileSize)
{
    tileSize = newTileSize;
}

void ProjectileSystem::clear()
{
    int index;

    for (index = 0; index < MAX_PROJECTILES; index++)
    {
        projectiles[index].x = 0.0f;
        projectiles[index].y = 0.0f;
        projectiles[index].velocityX = 0.0f;
        projectiles[index].velocityY = 0.0f;
        projectiles[index].active = false;
    }
}

void ProjectileSystem::shootFromCell(int row, int col, float velocityX, float velocityY)
{
    int index;

    for (index = 0; index < MAX_PROJECTILES; index++)
    {
        if (!projectiles[index].active)
        {
            projectiles[index].x = static_cast<float>(col) * tileSize + tileSize / 2.0f;
            projectiles[index].y = static_cast<float>(row) * tileSize + tileSize / 2.0f;
            projectiles[index].velocityX = velocityX;
            projectiles[index].velocityY = velocityY;
            projectiles[index].active = true;
            return;
        }
    }
}

void ProjectileSystem::update(float deltaTime, const Room* room)
{
    int index;
    int row;
    int col;

    for (index = 0; index < MAX_PROJECTILES; index++)
    {
        if (projectiles[index].active)
        {
            projectiles[index].x = projectiles[index].x + projectiles[index].velocityX * deltaTime;
            projectiles[index].y = projectiles[index].y + projectiles[index].velocityY * deltaTime;

            col = static_cast<int>(projectiles[index].x / tileSize);
            row = static_cast<int>(projectiles[index].y / tileSize);

            if (row < 0 || row >= ROOM_ROWS || col < 0 || col >= ROOM_COLS || !room->isWalkable(row, col))
            {
                projectiles[index].active = false;
            }
        }
    }
}

void ProjectileSystem::draw(sf::RenderWindow* window, sf::Color color) const
{
    int index;
    sf::CircleShape circle;

    circle.setRadius(tileSize / 7.0f);
    circle.setFillColor(color);

    for (index = 0; index < MAX_PROJECTILES; index++)
    {
        if (projectiles[index].active)
        {
            circle.setPosition(sf::Vector2f(projectiles[index].x - tileSize / 7.0f, projectiles[index].y - tileSize / 7.0f));
            window->draw(circle);
        }
    }
}

bool ProjectileSystem::touchesPlayer(Position playerPosition) const
{
    int index;
    int row;
    int col;

    for (index = 0; index < MAX_PROJECTILES; index++)
    {
        if (projectiles[index].active)
        {
            col = static_cast<int>(projectiles[index].x / tileSize);
            row = static_cast<int>(projectiles[index].y / tileSize);

            if (row == playerPosition.row && col == playerPosition.col)
            {
                return true;
            }
        }
    }

    return false;
}
