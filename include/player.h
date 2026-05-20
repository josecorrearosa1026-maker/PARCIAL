#ifndef PLAYER_H
#define PLAYER_H

#include "item.h"
#include "position.h"

class Player
{
private:
    Position position;
    Item* carriedItem;

public:
    Player();

    void setPosition(int row, int col);
    Position getPosition() const;

    bool hasItem() const;
    Item* getCarriedItem();
    const Item* getCarriedItem() const;
    void pickItem(Item* item);
    Item* dropItem(int roomId);
    Item* removeCarriedItem();
};

#endif
