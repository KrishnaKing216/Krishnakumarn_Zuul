#include <cstring>

Item::Item(const char* nameStr, const char* shortDescription, Room* useRoom, const char* actionStr, Item* reaction)
{
  name = new char[strlen(namestr)+1];
  strcpy(name, nameStr);
  description = new char[strlen(nameStr)+strlen(shortDescription)+3];
  strcat(elongatedDescription, nameStr);
  strcat(elongatedDescription, ": ");
  strcat(elongatedDescription, description);
  use = useRoom;
  action = new char[strlen(actionStr)+1];
  strcpy(action, actionStr);
  reactionItem = reaction
}

const char* Item::getName()
{
  return (const char*)name;
}

const char* Item::getDescription()
{
  return (const char*)description;
}

const Room* Item::getUse()
{
  return (const Room*)use;
}

const char* Item::getAction()
{
  return (const char*)action;
}

const Item* Item::getReactionItem()
{
  return (const Item*)reactionItem;
}

Item::~Item()
{
  delete[] name;
  delete[] description;
  delete[] action;
}
