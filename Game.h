#ifndef GAME_H
#define GAME_H

#include "Room.h"
#include "Item.h"
#include "Parser.h"
#include "Command.h"
#include <vector>

class Game
{
 public:
  Game();
  void play();
 private:
  //Class Variables
  static Parser parser;
  static CommandWords commandWords;
  static vector<const Item*> backpack;
  static bool used_greenGem;
  static bool used_blueGem;
  static bool used_purpleGem;
  static bool used_dryWood;
  static bool used_straw;
  static bool used_torch;

  
  //Private Class Methods
  static void createRooms();
  static void printWelcome();
  static bool processCommand(Command* command);
  static void printHelp();
  static void goRoom(Command* command);
  static bool quitGame(Command* command);
  static void pickupItem(Command* command);
  static bool useItem(Command* command);
  static void dropItem(Command* command);
  static void getBackpack();
  static bool commandInValidCommands(const char* commandWord);

  //Rooms
  Room* beach;
  Room* sandCastle;
  Room* jungleEntry;
  Room* jungle;
  Room* coconutRoom;
  Room* keyRoom;
  Room* purpGemRock;
  Room* hutRoom;
  Room* hut;
  Room* gemSlots;
  Room* cannonRoom;
  Room* cliff;
  Room* moreJungle;
  Room* deadWhale;
  Room* waterfall;
  Room* currentRoom;
  
  //Items
  Item* greenGem;
  Item* blueGem;
  Item* purpleGem;
  Item* pickaxe;
  Item* goldKey;
  Item* shovel;
  Item* coconut;
  Item* dryWood;
  Item* straw;
  Item* torch;

};

#endif
