#include "portal_system.h"

PortalSystem::PortalSystem()
{
    reset();
}

void PortalSystem::reset()
{
    portals[0].position.row = 2;
    portals[0].position.col = 4;
    portals[0].correct = false;

    portals[1].position.row = 6;
    portals[1].position.col = 5;
    portals[1].correct = false;

    portals[2].position.row = 2;
    portals[2].position.col = 16;
    portals[2].correct = true;

    portals[3].position.row = 6;
    portals[3].position.col = 16;
    portals[3].correct = false;

    cooldown = 0.0f;
    hunterActive = false;
    hunterPosition.row = 6;
    hunterPosition.col = 2;
    hunterMoveTimer = 0.0f;
}

void PortalSystem::update(float deltaTime, const Room* room, Position playerPosition)
{
    int rowStep;
    int colStep;
    int nextRow;
    int nextCol;

    if (cooldown > 0.0f)
    {
        cooldown = cooldown - deltaTime;
    }

    hunterMoveTimer = hunterMoveTimer + deltaTime;

    if (hunterActive && hunterMoveTimer > 0.75f)
    {
        hunterMoveTimer = 0.0f;
        rowStep = sign(playerPosition.row - hunterPosition.row);
        colStep = sign(playerPosition.col - hunterPosition.col);
        nextRow = hunterPosition.row;
        nextCol = hunterPosition.col;

        if (playerPosition.row != hunterPosition.row)
        {
            nextRow = hunterPosition.row + rowStep;
        }
        else
        {
            nextCol = hunterPosition.col + colStep;
        }

        if (room->isWalkable(nextRow, nextCol))
        {
            hunterPosition.row = nextRow;
            hunterPosition.col = nextCol;
        }
    }
}

bool PortalSystem::tryUsePortal(Position* playerPosition)
{
    int index;

    if (cooldown > 0.0f)
    {
        return false;
    }

    for (index = 0; index < PORTAL_COUNT; index++)
    {
        if (playerPosition->row == portals[index].position.row && playerPosition->col == portals[index].position.col)
        {
            cooldown = 0.5f;

            if (portals[index].correct)
            {
                playerPosition->row = 4;
                playerPosition->col = ROOM_COLS - 2;
            }
            else
            {
                playerPosition->row = ROOM_ROWS / 2;
                playerPosition->col = 1;
                hunterActive = true;
            }

            return true;
        }
    }

    return false;
}

void PortalSystem::draw(sf::RenderWindow* window, float tileSize, const sf::Texture* enemyTexture, const sf::Texture* portalTexture) const
{
    int index;
    sf::CircleShape portal;
    sf::RectangleShape portalImage;
    sf::RectangleShape hunter;

    portal.setRadius(tileSize / 3.0f);
    portalImage.setSize(sf::Vector2f(tileSize, tileSize));
    portalImage.setTexture(portalTexture);

    for (index = 0; index < PORTAL_COUNT; index++)
    {
        if (portalTexture != 0)
        {
            portalImage.setPosition(sf::Vector2f(static_cast<float>(portals[index].position.col) * tileSize, static_cast<float>(portals[index].position.row) * tileSize));
            window->draw(portalImage);
        }
        else
        {
            if (portals[index].correct)
            {
                portal.setFillColor(sf::Color(245, 210, 70));
            }
            else
            {
                portal.setFillColor(sf::Color(150, 70, 210));
            }

            portal.setPosition(sf::Vector2f(static_cast<float>(portals[index].position.col) * tileSize + tileSize / 6.0f, static_cast<float>(portals[index].position.row) * tileSize + tileSize / 6.0f));
            window->draw(portal);
        }
    }

    if (hunterActive)
    {
        hunter.setSize(sf::Vector2f(tileSize - 4.0f, tileSize - 4.0f));
        hunter.setPosition(sf::Vector2f(static_cast<float>(hunterPosition.col) * tileSize + 2.0f, static_cast<float>(hunterPosition.row) * tileSize + 2.0f));
        hunter.setFillColor(sf::Color(220, 40, 55));
        hunter.setTexture(enemyTexture);
        window->draw(hunter);
    }
}

bool PortalSystem::touchesPlayer(Position playerPosition) const
{
    return hunterActive && hunterPosition.row == playerPosition.row && hunterPosition.col == playerPosition.col;
}

int PortalSystem::sign(int value) const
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
