#include "boss_system.h"

BossSystem::BossSystem()
{
    active = true;
    bossPosition.row = 2;
    bossPosition.col = 16;
    moveTimer = 0.0f;
    teleportTimer = 0.0f;
    shootTimer = 0.0f;
    teleportIndex = 0;
}

void BossSystem::configure(float tileSize)
{
    projectiles.configure(tileSize);
}

void BossSystem::reset()
{
    active = true;
    bossPosition.row = 2;
    bossPosition.col = 16;
    moveTimer = 0.0f;
    teleportTimer = 0.0f;
    shootTimer = 0.0f;
    teleportIndex = 0;
    projectiles.clear();
}

void BossSystem::update(float deltaTime, const Room* room, Position playerPosition)
{
    int rowStep;
    int colStep;
    int nextRow;
    int nextCol;

    if (!active)
    {
        return;
    }

    moveTimer = moveTimer + deltaTime;
    teleportTimer = teleportTimer + deltaTime;
    shootTimer = shootTimer + deltaTime;

    if (teleportTimer > 4.0f)
    {
        teleportTimer = 0.0f;
        teleport();
    }

    if (shootTimer > 1.3f)
    {
        shootTimer = 0.0f;
        shootAt(playerPosition);
    }

    if (moveTimer > 0.50f)
    {
        moveTimer = 0.0f;
        rowStep = sign(playerPosition.row - bossPosition.row);
        colStep = sign(playerPosition.col - bossPosition.col);
        nextRow = bossPosition.row;
        nextCol = bossPosition.col;

        if (playerPosition.row != bossPosition.row)
        {
            nextRow = bossPosition.row + rowStep;
        }
        else
        {
            nextCol = bossPosition.col + colStep;
        }

        if (room->isWalkable(nextRow, nextCol))
        {
            bossPosition.row = nextRow;
            bossPosition.col = nextCol;
        }
    }

    projectiles.update(deltaTime, room);
}

void BossSystem::draw(sf::RenderWindow* window, float tileSize, const sf::Texture* enemyTexture) const
{
    sf::RectangleShape boss;

    if (active)
    {
        boss.setSize(sf::Vector2f(tileSize - 2.0f, tileSize - 2.0f));
        boss.setPosition(sf::Vector2f(static_cast<float>(bossPosition.col) * tileSize + 1.0f, static_cast<float>(bossPosition.row) * tileSize + 1.0f));
        boss.setFillColor(sf::Color(210, 30, 55));
        boss.setTexture(enemyTexture);
        window->draw(boss);
    }

    projectiles.draw(window, sf::Color(170, 80, 245));
}

bool BossSystem::touchesPlayer(Position playerPosition) const
{
    if (active && bossPosition.row == playerPosition.row && bossPosition.col == playerPosition.col)
    {
        return true;
    }

    return projectiles.touchesPlayer(playerPosition);
}

int BossSystem::sign(int value) const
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

void BossSystem::teleport()
{
    Position spots[4];

    spots[0].row = 1;
    spots[0].col = 15;
    spots[1].row = 6;
    spots[1].col = 15;
    spots[2].row = 1;
    spots[2].col = 5;
    spots[3].row = 6;
    spots[3].col = 5;

    bossPosition = spots[teleportIndex];
    teleportIndex++;

    if (teleportIndex >= 4)
    {
        teleportIndex = 0;
    }
}

void BossSystem::shootAt(Position playerPosition)
{
    int rowDistance;
    int colDistance;
    float speed;

    rowDistance = playerPosition.row - bossPosition.row;
    colDistance = playerPosition.col - bossPosition.col;
    speed = 220.0f;

    if (colDistance < 0)
    {
        projectiles.shootFromCell(bossPosition.row, bossPosition.col, -speed, 0.0f);
    }
    else if (colDistance > 0)
    {
        projectiles.shootFromCell(bossPosition.row, bossPosition.col, speed, 0.0f);
    }
    else if (rowDistance < 0)
    {
        projectiles.shootFromCell(bossPosition.row, bossPosition.col, 0.0f, -speed);
    }
    else
    {
        projectiles.shootFromCell(bossPosition.row, bossPosition.col, 0.0f, speed);
    }
}
