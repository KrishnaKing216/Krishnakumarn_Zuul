#ifndef ITEM_H
#define ITEM_H

//#include "Room.h"

class Room;

class Item
{
 public:
  Item(const char* nameStr, const char* shortDescription, Room* useRoom, const char* actionStr, Item* reaction=NULL);
  const char* getName() const;
  const char* getDescription() const;
  const Room* getUse() const;
  const char* getAction() const;
  const Item* getReactionItem() const;
  ~Item();
 private:
  char* name;
  char* description;
  Room* use;
  char* action;
  Item* reactionItem;
};

#endif
