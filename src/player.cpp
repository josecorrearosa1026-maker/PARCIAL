#include "player.h"

Player::Player()
{
    position.row = 1;
    position.col = 1;
    carriedItem = 0;
}

void Player::setPosition(int row, int col)
{
    position.row = row;
    position.col = col;
}

Position Player::getPosition() const
{
    return position;
}

bool Player::hasItem() const
{
    return carriedItem != 0;
}

Item* Player::getCarriedItem()
{
    return carriedItem;
}

const Item* Player::getCarriedItem() const
{
    return carriedItem;
}

void Player::pickItem(Item* item)
{
    carriedItem = item;

    if (carriedItem != 0)
    {
        carriedItem->pickUp();
    }
}

Item* Player::dropItem(int roomId)
{
    Item* item;

    item = carriedItem;

    if (item != 0)
    {
        item->dropAt(roomId, position.row, position.col);
        carriedItem = 0;
    }

    return item;
}

Item* Player::removeCarriedItem()
{
    Item* item;

    item = carriedItem;
    carriedItem = 0;

    return item;
}
