#include "room.h"

Room::Room()
{
    configure(-1, "");
}

void Room::configure(int roomId, const std::string& roomName)
{
    int row;
    int col;

    id = roomId;
    name = roomName;

    for (row = 0; row < 4; row++)
    {
        exits[row] = -1;
    }

    for (row = 0; row < ROOM_ROWS; row++)
    {
        for (col = 0; col < ROOM_COLS; col++)
        {
            if (row == 0 || row == ROOM_ROWS - 1 || col == 0 || col == ROOM_COLS - 1)
            {
                tiles[row][col] = '#';
            }
            else
            {
                tiles[row][col] = '.';
            }
        }

        tiles[row][ROOM_COLS] = '\0';
    }

    tiles[0][ROOM_COLS / 2] = '+';
    tiles[ROOM_ROWS - 1][ROOM_COLS / 2] = '+';
    tiles[ROOM_ROWS / 2][0] = '+';
    tiles[ROOM_ROWS / 2][ROOM_COLS - 1] = '+';
}

void Room::setTile(int row, int col, char tile)
{
    if (isInside(row, col))
    {
        tiles[row][col] = tile;
    }
}

void Room::setExit(int direction, int exitRoomId)
{
    if (direction >= 0 && direction < 4)
    {
        exits[direction] = exitRoomId;
    }
}

int Room::getId() const
{
    return id;
}

std::string Room::getName() const
{
    return name;
}

int Room::getExit(int direction) const
{
    if (direction >= 0 && direction < 4)
    {
        return exits[direction];
    }

    return -1;
}

char Room::getTile(int row, int col) const
{
    if (isInside(row, col))
    {
        return tiles[row][col];
    }

    return '#';
}

bool Room::isInside(int row, int col) const
{
    return row >= 0 && row < ROOM_ROWS && col >= 0 && col < ROOM_COLS;
}

bool Room::isWalkable(int row, int col) const
{
    char tile;

    if (!isInside(row, col))
    {
        return false;
    }

    tile = tiles[row][col];
    return tile == '.' || tile == '+' || tile == 'E';
}

bool Room::isDoor(int row, int col, int* direction) const
{
    if (row == 0 && col == ROOM_COLS / 2)
    {
        *direction = DIRECTION_UP;
        return true;
    }

    if (row == ROOM_ROWS - 1 && col == ROOM_COLS / 2)
    {
        *direction = DIRECTION_DOWN;
        return true;
    }

    if (row == ROOM_ROWS / 2 && col == 0)
    {
        *direction = DIRECTION_LEFT;
        return true;
    }

    if (row == ROOM_ROWS / 2 && col == ROOM_COLS - 1)
    {
        *direction = DIRECTION_RIGHT;
        return true;
    }

    return false;
}

Position Room::getEntryPosition(int directionFromPreviousRoom) const
{
    Position entry;

    entry.row = ROOM_ROWS / 2;
    entry.col = ROOM_COLS / 2;

    if (directionFromPreviousRoom == DIRECTION_UP)
    {
        entry.row = ROOM_ROWS - 2;
        entry.col = ROOM_COLS / 2;
    }
    else if (directionFromPreviousRoom == DIRECTION_DOWN)
    {
        entry.row = 1;
        entry.col = ROOM_COLS / 2;
    }
    else if (directionFromPreviousRoom == DIRECTION_LEFT)
    {
        entry.row = ROOM_ROWS / 2;
        entry.col = ROOM_COLS - 2;
    }
    else if (directionFromPreviousRoom == DIRECTION_RIGHT)
    {
        entry.row = ROOM_ROWS / 2;
        entry.col = 1;
    }

    return entry;
}
