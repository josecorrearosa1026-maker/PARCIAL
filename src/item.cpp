#include "item.h"

Item::Item()
{
    name = "";
    symbol = '?';
    roomId = -1;
    position.row = 0;
    position.col = 0;
    carried = false;
    active = false;
}

void Item::configure(const std::string& itemName, char itemSymbol, int startRoomId, int startRow, int startCol)
{
    name = itemName;
    symbol = itemSymbol;
    roomId = startRoomId;
    position.row = startRow;
    position.col = startCol;
    carried = false;
    active = true;
}

std::string Item::getName() const
{
    return name;
}

char Item::getSymbol() const
{
    return symbol;
}

int Item::getRoomId() const
{
    return roomId;
}

Position Item::getPosition() const
{
    return position;
}

bool Item::isCarried() const
{
    return carried;
}

bool Item::isActive() const
{
    return active;
}

void Item::pickUp()
{
    carried = true;
}

void Item::dropAt(int newRoomId, int newRow, int newCol)
{
    roomId = newRoomId;
    position.row = newRow;
    position.col = newCol;
    carried = false;
}

void Item::activateAt(int newRoomId, int newRow, int newCol)
{
    roomId = newRoomId;
    position.row = newRow;
    position.col = newCol;
    carried = false;
    active = true;
}

void Item::deactivate()
{
    active = false;
    carried = false;
}
