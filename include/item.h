#ifndef ITEM_H
#define ITEM_H

#include <string>
#include "position.h"

class Item
{
private:
    std::string name;
    char symbol;
    int roomId;
    Position position;
    bool carried;
    bool active;

public:
    Item();

    void configure(const std::string& itemName, char itemSymbol, int startRoomId, int startRow, int startCol);

    std::string getName() const;
    char getSymbol() const;
    int getRoomId() const;
    Position getPosition() const;
    bool isCarried() const;
    bool isActive() const;

    void pickUp();
    void dropAt(int newRoomId, int newRow, int newCol);
    void activateAt(int newRoomId, int newRow, int newCol);
    void deactivate();
};

#endif
