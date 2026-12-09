#include "Room.h"
#include "Item.h"
#include <iostream>

Room::Room(const char* descriptionStr) //Create a room described "description". Initially, it has no exits. "description" is something like "in a kitchen" or "in an open court yard".
{
  description = new char[strlen(descriptionStr)+1];
  strcpy(description, descriptionStr);
  exitsString = NULL; //intializing these variable to NULL because we change them later
  itemsString = NULL;
  longDescription = NULL;
}

void Room::setExit(const char* direction, Room* neighbor) //Define an exit from this room.
{
  exits[direction] = neighbor;
}

void Room::setItem(const Item* item) //method to add an item into a room
{
  items.push_back(item);
}

const char* Room::getExitString() //Return a string describing the room's exits, for example "Exits: north west".
{
  delete[] exitsString; //deleting a previous exitstring, since we remake it every time in this method
  int size = 6;
  for (map<const char*, Room*>::iterator it = exits.begin(); it != exits.end(); it++) //first we calculate the size the returnString should be set to. 6 for 'Exits', then 1 + the length of each direction there is an exit for " north west..."
  {
    size += 1+strlen(it->first);
  }
  exitsString = new char[size+1];
  strcpy(exitsString, "Exits:");
  for (map<const char*, Room*>::iterator it = exits.begin(); it != exits.end(); it++) //copying into cstring
  {
    strcat(exitsString, " ");
    strcat(exitsString, it->first);
  }
  return exitsString;
}

const char* Room::getItemsString() //similar to getExitString, compiles all the items in self.items into a useful string to be printed out to the console to inform users about the items in each room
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

void Room::removeItem(const char* itemName) //method to remove items from rooms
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

void Room::doItemAction(const Item* item, Room* room) //method that will print the action attribute of an item used in a room and set the reactionItem to the desired room the creators choice
{
  cout << item->getAction() << endl;;
  if (room != NULL && item->getReactionItem() != NULL)
  {
    room->setItem(item->getReactionItem());
  }
}

const char* Room::getLongDescription() //Return a long description of this room, in the form: \
        You are in the kitchen.\
        Exits: north west. Used in roomInfo in Game.
{
  delete[] longDescription; //Can't just return once every time because we can change descriptions, seen in the case of the smashed sand castle in sandCastle room
  int size = strlen(description)+11;
  size += strlen(getExitString());
  longDescription = new char[size];
  strcpy(longDescription, "You are ");
  strcat(longDescription, description);
  strcat(longDescription, ".\n");
  strcat(longDescription, getExitString());
  return longDescription;
}

void Room::changeDescription(const char* prompt) //method to change the description of a room
{
  delete[] description;
  description = new char[strlen(prompt)+1];
  strcpy(description, prompt);
  
}

Room* Room::getExit(const char* direction) //Return the room that is reached if we go from this room in direction "direction". If there is no room in that direction, return None.
{
  for (map<const char*, Room*>::iterator it = exits.begin(); it != exits.end(); it++)
  {
    if (strcmp(direction, it->first) == 0)
    {
      return it->second;
    }
  }
  return NULL;
}

const vector<const Item*>* Room::getItemList() //Returns a read only pointer to the items list of a room for comparison purposes
{
  return &items;
}

Room::~Room() //Destructor to free up memory allocated for cstrings upon deletion
{
  delete[] description;
  delete[] exitsString;
  delete[] itemsString;
  delete[] longDescription;
}
