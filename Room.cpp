#include "Room.h"
#include <cstring>
#include <iostream>

Room::Room(const char* descriptionStr)
{
  description = new char[strlen(descriptionStr)+1];
  strcpy(description, descriptionStr);
  exitsString = NULL;
  itemsString = NULL;
  longDescription = NULL;
}

void Room::setExit(const char* direction, Room* neighbor)
{
  exits[direction] = neighbor;
}

void Room::setItem(const Item* item)
{
  items.push_back(item);
}

const char* Room::getExitString()
{
  delete[] exitsString;
  int size = 6;
  for (map<const char*, Room*>::iterator it = exits.begin(); it != exits.end(); it++)
  {
    size += 1+strlen(it->first);
  }
  exitsString = new char[size+1];
  strcpy(exitsString, "Exits:");
  for (map<const char*, Room*>::iterator it = exits.begin(); it != exits.end(); it++)
  {
    strcat(exitsString, " ");
    strcat(exitsString, it->first);
  }
  return exitsString;
}

const char* Room::getItemsString()
{
  delete[] itemsString;
  int size = 6;
  if (items.empty())
  {
    itemsString = new char[12];
    strcpy(itemsString, "No items...");
    return itemsString;
  }
  for (vector<const Item*>::iterator it = items.begin(); it != items.end(); it++)
  {
    size += 1+strlen((*it)->getName());
  }
  itemsString = new char[size+1];
  strcpy(itemsString, "Items:");
  for (vector<const Item*>::iterator it = items.begin(); it != items.end(); it++)
  {
    strcat(itemsString, " ");
    strcat(itemsString, (*it)->getName());
  }
  return itemsString;
}

void Room::removeItem(const char* itemName)
{
  for (vector<const Item*>::iterator it = items.begin(); it != items.end(); it++)
  {
    if (strcmp((*it)->getName(), itemName) == 0)
    {
      items.erase(it);
      return;
    }
  }
}

void Room::doItemAction(const Item* item, Room* room) //NEED TO REVIEW THIS
{
  cout << item->getAction() << endl;;
  if (room != NULL && item->getReactionItem() != NULL)
  {
    room->setItem(item->getReactionItem());
  }
}

const char* Room::getLongDescription() //NEED TO REVIEW THIS
{
  delete[] longDescription;
  int size = strlen(description)+11;
  size += strlen(getExitString());
  longDescription = new char[size];
  strcpy(longDescription, "You are ");
  strcat(longDescription, description);
  strcat(longDescription, ".\n");
  strcat(longDescription, getExitString());
  return longDescription;
}

void Room::changeDescription(const char* prompt)
{
  delete[] description;
  description = new char[strlen(prompt)+1];
  strcpy(description, prompt);
  
}

Room* Room::getExit(const char* direction)
{
  for (map<const char*, Room*>::iterator it = exits.begin(); it != exits.end(); it++)
  {
    if (strcmp(direction, it->first) == 0)
    {
      return it->second;
    }
    else
    {
      return NULL;
    }
  }
}

const vector<const Item*>* Room::getItemList()
{
  return &items;
}

Room::~Room()
{
  delete[] description;
  delete[] exitsString;
  delete[] itemsString;
  delete[] longDescription;
}
