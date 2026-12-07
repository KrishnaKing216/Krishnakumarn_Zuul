#include "Item.h"
#include <cstring>

Item::Item(const char* nameStr, const char* shortDescription, Room* useRoom, const char* actionStr, Item* reaction)
{
  name = new char[strlen(nameStr)+1];
  strcpy(name, nameStr);
  description = new char[strlen(nameStr)+strlen(shortDescription)+3];
  strcpy(description, nameStr);
  strcat(description, ": ");
  strcat(description, shortDescription);
  use = useRoom;
  action = new char[strlen(actionStr)+1];
  strcpy(action, actionStr);
  reactionItem = reaction;
}

const char* Item::getName() const
{
  return name;
}

const char* Item::getDescription() const
{
  return description;
}

const Room* Item::getUse() const
{
  return use;
}

const char* Item::getAction() const
{
  return action;
}

const Item* Item::getReactionItem() const
{
  return reactionItem;
}

Item::~Item()
{
  delete[] name;
  delete[] description;
  delete[] action;
}
