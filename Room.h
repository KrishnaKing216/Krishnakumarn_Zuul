#ifndef ROOM_H
#define ROOM_H

#include "Item.h"
#include <vector>
#include <map>

using namespace std;

class Room
{
 public:
  Room(const char* descriptionStr);
  void setExit(const char* direction, Room* neighbor);
  void setItem(Item* item);
  const char* getExitString();
  const char* getItemsString();
  void removeItem(const char* itemName);
  void doItemAction(Item* item, Room* room=NULL);
  const char* getLongDescription();
  void changeDescription(const char* prompt);
  Room* getExit(const char* direction);
  const vector<Item*>* getItemList();
  ~Room();
 private:
  char* description;
  vector<Item*> items;
  map<const char*, Room*> exits;
};
