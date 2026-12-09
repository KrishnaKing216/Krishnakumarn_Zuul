/*Game Class - This class is the main class of the Zuul game. Zuul is a very simple, text based adventure game.  Users can walk around some scenery.

To play this game, create an instance of this class and call the "play" method.

This main class creates and initialises all the others: it creates all rooms, creates the parser and starts the game.  It also evaluates and executes the commands that the parser returns.*/

#ifndef GAME_H
#define GAME_H

#include "Room.h"
#include "Item.h"
#include "Parser.h"

class Game
{
 public:
  Game();
  void play();
  ~Game();
 private:
  //Class Variables
  Parser parser;
  CommandWords commandWords;
  vector<const Item*> backpack;
  bool used_greenGem;
  bool used_blueGem;
  bool used_purpleGem;
  bool used_dryWood;
  bool used_straw;
  bool used_torch;

  
  //Private Class Methods
  void createRooms();
  void printWelcome();
  bool processCommand(Command* command);
  void printHelp();
  void goRoom(Command* command);
  bool quitGame(Command* command);
  void pickupItem(Command* command);
  bool useItem(Command* command);
  void dropItem(Command* command);
  void getBackpack();
  bool commandInValidCommands(const char* commandWord);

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
