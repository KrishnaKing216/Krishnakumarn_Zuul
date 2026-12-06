#ifndef ITEM_H
#define ITEM_H

#include "Room.h"

class Item
{
 public:
  Item(const char* nameStr, const char* shortDescription, Room* useRoom, const char* actionStr, Item* reaction=NULL);
  const char* getName();
  const char* getDescription();
  const Room* getUse();
  const char* getAction();
  const Item* getReactionItem();
  ~Item();
 private:
  char* name;
  char* description;
  Room* use;
  char* action;
  Item* reactionItem;
};

#endif
