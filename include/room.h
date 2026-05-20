#ifndef ROOM_H
#define ROOM_H

#include <string>
#include "position.h"

const int ROOM_ROWS = 9;
const int ROOM_COLS = 21;
const int DIRECTION_UP = 0;
const int DIRECTION_RIGHT = 1;
const int DIRECTION_DOWN = 2;
const int DIRECTION_LEFT = 3;

class Room
{
private:
    int id;
    std::string name;
    char tiles[ROOM_ROWS][ROOM_COLS + 1];
    int exits[4];

public:
    Room();

    void configure(int roomId, const std::string& roomName);
    void setTile(int row, int col, char tile);
    void setExit(int direction, int roomId);

    int getId() const;
    std::string getName() const;
    int getExit(int direction) const;
    char getTile(int row, int col) const;

    bool isInside(int row, int col) const;
    bool isWalkable(int row, int col) const;
    bool isDoor(int row, int col, int* direction) const;
    Position getEntryPosition(int directionFromPreviousRoom) const;
};

#endif
