/*Item Class - Holds information information about each item in the game

Attributes include the item name, its description, and the use

Use is the room assigned to each item that it can be used in

action is a string that will be printed to the console, saying what happened when the item was used

reaction items are assigned to items if the item leads to another item being revealed

get methods added for most of the attributes

items = [coconut, DryWood, gemRock, shovel, straw,
goldKey, pickaxe, torch, purpleGem, greenGem, blueGem, gemSlots]*/

#ifndef ITEM_H
#define ITEM_H

#include <cstring>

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
