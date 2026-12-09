/*Room Class - A location in the game. Stores a description, exits to neighboring rooms, and the items in it.
Owns its text buffers (freed in the destructor). Does not own the items or neighboring
rooms; Game deletes those. The string getters return pointers to internal buffers that
are replaced on the next call, so use the result right away and never delete it.*/

#ifndef ROOM_H
#define ROOM_H

#include <cstring>
#include <vector>
#include <map>

using namespace std;

class Item;

class Room
{
 public:
  Room(const char* descriptionStr);
  void setExit(const char* direction, Room* neighbor);
  void setItem(const Item* item);
  const char* getExitString();
  const char* getItemsString();
  void removeItem(const char* itemName);
  void doItemAction(const Item* item, Room* room=NULL);
  const char* getLongDescription();
  void changeDescription(const char* prompt);
  Room* getExit(const char* direction);
  const vector<const Item*>* getItemList();
  ~Room();
 private:
  char* description;
  char* exitsString;
  char* itemsString;
  char* longDescription;
  vector<const Item*> items;
  map<const char*, Room*> exits; //stores exits of this room and which room each exit leads to
};
#endif
