#include "Room.h"
#include <cstring>

Room::Room(const char* descriptionStr)
{
  description = new char[strlen(descriptionStr)+1];
  strcpy(description, descriptionStr);
}

void Room::setExit(const char* description, Room* neighbor)
{
  exits[description] = neighbor;
}

void Room::setItem(Item* item)
{
  items.push_back(item);
}

const char* getExitString()
{
  for (map<const char*, Room*>::iterator it = exits.begin(); it != exits.end(); it++);
  {
    
  }
}
