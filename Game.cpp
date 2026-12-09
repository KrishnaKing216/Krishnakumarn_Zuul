#include "Game.h"
#include <iostream>
#include <cstring>

void Game::createRooms()
{
  //Initializing Room Pointers
  beach = new Room("on an empty beach.\nYou could start a fire here...");
  sandCastle = new Room("in front of a sand castle on the beach");
  jungleEntry = new Room("on the outskirts of the beach.\nA jungle is starting to grow.");
  jungle = new Room("in a jungle");
  coconutRoom =  new Room("in a jungle.\nThere is a palm tree with a coconut on it");
  keyRoom= new Room(" in front of a tree with long vines.\nA gold key is attached to one of them");
  purpGemRock = new Room("in front of a bunch of boulders and rocks.\nOne of them appears to be hiding something inside.");
  hutRoom = new Room("in front of a hut.\nThere is a sand pit next to it. There is a shovel in the sand pit");
  hut = new Room("in a hut.\nThere is a chest to the left. The keyhole is gold.");
  gemSlots = new Room("in front of a rock with 3 gem shaped slots.\nSomething could be put in those slots...");
  cannonRoom = new Room("in front of a cannon on top of a cliff.\nYou could shoot something out of that...");
  cliff = new Room("on the edge of a cliff. You can see the beach from here...");
  moreJungle = new Room("in a dense jungle");
  deadWhale = new Room("on the beach in front of a dead whale. How sad...");
  waterfall = new Room("in front of a waterfall.");

  //Creating Items
  greenGem = new Item("greenGem", "a greenGem", gemSlots, "You placed the greenGem in the slot");
  blueGem = new Item("blueGem", "a blueGem", gemSlots, "You placed the blueGem in the slot");
  purpleGem = new Item("purpleGem", "a purpleGem", gemSlots, "You placed the purpleGem in the slot");
  pickaxe = new Item("pickaxe", "good for breaking rocks", purpGemRock, "You broke the rock and found a purpleGem", purpleGem);
  goldKey = new Item("goldKey", "A golden key", hut, "You opened the chest to reveal a pickaxe", pickaxe);
  shovel = new Item("shovel", "can be used to dig", hutRoom, "You dug in the sand pit and found a greenGem!", greenGem);
  coconut = new Item("coconut", "looks like a cannonball...", cannonRoom, "You shot the coconut out of the cannon", blueGem);
  dryWood = new Item("dryWood", "could be used to start a fire...", beach, "You placed the dryWood on the beach");
  straw = new Item("straw", "could be used to start a fire...", beach, "You placed the straw on the beach");
  torch = new Item("torch", "a flame torch", beach, "You lit the straw and wood on fire and attracted the attention of a cruise ship. The cruise ship came and rescued you from the island! Congratulations");

  //Initializing Room Exits
  beach->setExit("west", sandCastle);
  beach->setExit("east", deadWhale);
        
  deadWhale->setExit("west", beach);
        
  sandCastle->setExit("west", jungleEntry);
  sandCastle->setExit("east", beach);
        
  jungleEntry->setExit("east", sandCastle);
  jungleEntry->setExit("north", jungle);
        
  jungle->setExit("south", jungleEntry);
  jungle->setExit("north", purpGemRock);
  jungle->setExit("east", keyRoom);
  jungle->setExit("west", coconutRoom);
        
  coconutRoom->setExit("east", jungle);
  coconutRoom->setExit("west", waterfall);
        
  waterfall->setExit("east", coconutRoom);
        
  keyRoom->setExit("west", jungle);
  keyRoom->setExit("east", moreJungle);
        
  moreJungle->setExit("west", keyRoom);
        
  purpGemRock->setExit("south", jungle);
  purpGemRock->setExit("east", hutRoom);
        
  hutRoom->setExit("west", purpGemRock);
  hutRoom->setExit("east", cannonRoom);
  hutRoom->setExit("north", gemSlots);
  hutRoom->setExit("inHut", hut);
        
  hut->setExit("out", hutRoom);
        
  gemSlots->setExit("south", hutRoom);
        
  cannonRoom->setExit("west", hutRoom);
  cannonRoom->setExit("east", cliff);
        
  cliff->setExit("west", cannonRoom);

  //Initialize Room Items
  hutRoom->setItem(shovel);
        
  hut->setItem(straw);
        
  coconutRoom->setItem(coconut);
        
  keyRoom->setItem(goldKey);
        
  jungleEntry->setItem(dryWood);

  currentRoom = beach; //start game at beach
}

bool Game::commandInValidCommands(const char* commandWord) // boolean to check if a given command word is a valid command. Used when command word is the name of an item to return its info to the player
{
  const vector<const char*>* vect = commandWords.getValidCommands();
  for (vector<const char*>::const_iterator it = vect->begin(); it != vect->end(); it++)
  {
    if (strcmp(commandWord, (*it)) == 0)
    {
      return true;
    }
  }
  return false;
}

Game::Game() //constructor initializing rooms, items, and additional helper variables such as inventory, parser, list of command words, and bools to check win conditions
{
  createRooms();
  Parser parser;
  CommandWords commandWords;
  vector<const Item*> backpack;
  bool used_greenGem = false;
  bool used_blueGem = false;
  bool used_purpleGem = false;
  bool used_dryWood = false;
  bool used_straw = false;
  bool used_torch = false;
}

void Game::play() //Main play routine.  Loops until end of play.
{
  printWelcome();

  //Enter the main command loop. Here we repeatedly read commands and execute them until the game is over.
  
  bool finished = false;
  while (!finished)
  {
    Command* command = parser.getCommand();
    finished = processCommand(command);
    delete command;
  }
  cout << "Thank you for playing. Goodbye." << endl;
}

void Game::printWelcome() //Print out the opening message for the player.
{
  cout << endl;
  cout << "Welcome to Amazing Escape Island!" << endl;
  cout << "You got stranded on an Island while surfing and you lost your surfboard." << endl;
  cout << "Use the items on the island to help you escape." << endl;
  cout << "Type 'help' if you need help." << endl;
  cout << endl;
  cout << currentRoom->getLongDescription() << endl;
  cout << currentRoom->getItemsString() << endl;
}

bool Game::processCommand(Command* command) //Given a command, process (that is: execute) the command. If this command ends the game, true is returned, otherwise false is returned.
{
  bool wantToQuit = false;

  if (command->isUnknown())
  {
    cout << "I don't know what you mean..." << endl;
    return false;
  }

  const char* commandWord = command->getCommandWord();
  if (strcmp(commandWord, "help") == 0)
  {
    printHelp();
  }
  else if (strcmp(commandWord, "backpack") == 0)
  {
    getBackpack();
  }
  else if (strcmp(commandWord, "roomInfo") == 0)
  {
    cout << currentRoom->getLongDescription() << endl;
    cout << currentRoom->getItemsString() << endl;
  }
  else if (strcmp(commandWord, "go") == 0)
  {
    goRoom(command);
  }
  else if (strcmp(commandWord, "get") == 0)
  {
    pickupItem(command);
  }
  else if (strcmp(commandWord, "use") == 0)
  {
    wantToQuit = useItem(command);
  }
  else if (strcmp(commandWord, "drop") == 0)
  {
    dropItem(command);
  }
  else if (strcmp(commandWord, "quit") == 0)
  {
    wantToQuit = quitGame(command);
  }
  else if (commandInValidCommands(commandWord))
  {
    for (vector<const Item*>::iterator it = backpack.begin(); it != backpack.end(); it++)
    {
      if (strcmp(commandWord, (*it)->getName()) == 0)
      {
	cout << (*it)->getDescription() << endl;
	return wantToQuit;
      }
    }
  }
  
  return wantToQuit;
}

//implementations of user commands:

void Game::printHelp() //Print out some help information. Here we print some stupid, cryptic message and a list of the command words.
{
  cout << "You are lost. You are alone. You wander around the island." << endl;
  cout << endl;
  //cout << "Your command words are:";
  parser.showCommands();
}

void Game::goRoom(Command* command) //Try to go to one direction. If there is an exit, enter the new room, otherwise print an error message.
{
  if (!command->hasSecondWord())
  {
    cout << "Go where?" << endl; //if there is no second word, we don't know where to go...
    return;
  }

  const char* direction = command->getSecondWord(); //gets direction word from command object
  Room* next = currentRoom->getExit(direction); //gets the corresponding exit of the direction. Returns NULL if there is no exit in that direction
  if (next == NULL)
  {
    cout << "There is no exit!" << endl;
  }
  else
  {
    currentRoom = next;
    cout << currentRoom->getLongDescription() << endl;
    cout << currentRoom->getItemsString() << endl;
  }
}

bool Game::quitGame(Command* command) //"Quit" was entered. Check the rest of the command to see whether we really quit the game. Return true, if this command quits the game, false otherwise.
{
  if (command->hasSecondWord())
  {
    cout << "Quit what?" << endl;
    return false;
  }
  else
  {
    return true; //signal that we want to quit
  }
}

void Game::pickupItem(Command* command) //method to pick up an item using the 'get' command
{
  if (!command->hasSecondWord())
  {
    cout << "Get what?" << endl;
    return;
  }

  const char* item = command->getSecondWord();
  const vector<const Item*>* vect = currentRoom->getItemList(); //storing the list of items of the room to iterate through
  for (vector<const Item*>::const_iterator it = vect->begin(); it != vect->end(); it++) //goes through all the items in the current room inventory. If the item in question is in the room (cross-referenced using getName and strcmp), it adds it to the backpack along with the capability of using the item's name as a command word to get its info
  {
    if (strcmp((*it)->getName(), item) == 0)
    {
      backpack.push_back(*it);
      commandWords.addCommandWord((*it)->getName());
      currentRoom->removeItem(item);
      cout << "Picked up " << item << endl;
      cout << currentRoom->getItemsString() << endl;
      cout << "What now?" << endl;
      return;
    }
  }
  cout << "There is no " << item << " in this room!" << endl;
}

bool Game::useItem(Command* command)
{
  if (!command->hasSecondWord())
  {
    cout << "Use what?" << endl;
    return false;
  }

  const char* item = command->getSecondWord(); //storing the item we want to use in a variable using getter methods
  if (backpack.empty())
  {
    cout << "No items in backpack!" << endl; //if there are no items, we can't use anything
  }
  else
  {
    vector<const Item*>::iterator found = backpack.end(); //default to the end of the vector so that we can use it to make comparisons later if we donm't have the item in question. We work with saved iterators in this function to avoid segmentation faults if we have to .erase something from the backpack and breaking a loop without using 'break', which we would if everything was in one loop
    for (vector<const Item*>::iterator it = backpack.begin(); it != backpack.end(); it++)
    {
      if (strcmp(item, (*it)->getName()) == 0)
      {
        found = it;
      }
    }

    if (found == backpack.end()) //this runs if we never find the item in our inventory
    {
      cout << "You don't have this item!" << endl;
    }
    else
    {
      const Item* thing = *found; //store the item
      const char* name = thing->getName();   // item-owned, stays valid after erase

      if (strcmp(name, "coconut") == 0 && thing->getUse() == currentRoom) //special condition for the coconut item because it has to set its reaction item in a room different than the one coconut was used in
      {
        sandCastle->changeDescription("see the sandcastle is smashed by the coconut. A blueGem remains in the sand");
        currentRoom->doItemAction(thing, sandCastle);
        backpack.erase(found);
        commandWords.removeCommandWord(name);
      }
      else if (thing->getUse() == currentRoom) //#prints the item's action attribute, and removes access from the player through the inventory and the command word bank
      {
        if (strcmp(name, "torch") != 0)
        {
          currentRoom->doItemAction(thing, currentRoom);
          backpack.erase(found);
          commandWords.removeCommandWord(name);
        }
        if (strcmp(name, "greenGem") == 0) //the following 3 conditions turn these bools true for the special use case
	{
	  used_greenGem = true;
	}
        else if (strcmp(name, "blueGem") == 0)
	{
	  used_blueGem = true;
	}
        else if (strcmp(name, "purpleGem") == 0)
	{
	  used_purpleGem = true;
	}
        else if (strcmp(name, "dryWood") == 0) //the following 3 conditions turn these bools true for the win condition
	{
	  used_dryWood = true;
	}
        else if (strcmp(name, "straw") == 0)
	{
	  used_straw = true;
	}
        else if (strcmp(name, "torch") == 0)
	{
	  used_torch = true;
	}
      }
      else //user error
      {
        cout << name << " has no use here!" << endl;
      }
    }
  }

  if (used_greenGem && used_blueGem && used_purpleGem) //special use case for the user to collect the torch
  {
    gemSlots->setItem(torch);
    cout << "The rock rumbled and out of the top sprung a torch" << endl;
    used_greenGem = false;
    used_blueGem = false;
    used_purpleGem = false;
  }

  if (used_dryWood && used_straw && used_torch) //win condition and player error if win condition is not met
  {
    currentRoom->doItemAction(torch, currentRoom);
    commandWords.removeCommandWord("torch");

    vector<const Item*>::iterator torchSlot = backpack.end(); //same logic as searching through the backpack for another item. We want to avoid seg faults when we use eraseand using break
    for (vector<const Item*>::iterator it = backpack.begin(); it != backpack.end(); it++)
    {
      if (*it == torch)
      {
        torchSlot = it;
      }
    }
    if (torchSlot != backpack.end()) //avoiding an error if we .erase() on an empty vector
    {
      backpack.erase(torchSlot);
    }
    return true;
  }
  else if ((!used_dryWood || !used_straw) && used_torch)
  {
    cout << "Not enough kindling!" << endl;
    used_torch = false;
  }
  return false; //allows wantToQuit to be false and the game to continue running until the win condition is met
}

void Game::dropItem(Command* command) //method to drop items in the player inventory
{
  if (!command->hasSecondWord())
  {
    cout << "Drop what?" << endl;
    return;
  }

  bool seenThing = false;
  const char* item = command->getSecondWord();
  if (!backpack.empty()) //functions similar to Game.useItem() but the methods called within are changed to only drop items. PLayers can still acces dropped items with Game.pickupItem()
  {
    for (vector<const Item*>::iterator it = backpack.begin(); it != backpack.end(); it++)
    {
      if (strcmp((*it)->getName(), item) == 0)
      {
	seenThing = true;
      }
      if (seenThing)
      {
	currentRoom->setItem(*it);
	backpack.erase(it);
	commandWords.removeCommandWord(item);
	cout << "Dropped " << item << endl;
	return;
      }
    }
  }
}

void Game::getBackpack() //compiles player inventory into a useful string to then be displayed to the user
{
  cout << "Backpack:" << endl;
  for (vector<const Item*>::iterator it = backpack.begin(); it != backpack.end(); it++)
  {
    cout << endl << (*it)->getName();
  }
  cout << endl;
}

Game::~Game() //KILLING EVERYTHING!!! To aviod memory leaks :)
{
  delete beach;
  delete sandCastle;
  delete jungleEntry;
  delete jungle;
  delete coconutRoom;
  delete keyRoom;
  delete purpGemRock;
  delete hutRoom;
  delete hut;
  delete gemSlots;
  delete cannonRoom;
  delete cliff;
  delete moreJungle;
  delete deadWhale;
  delete waterfall;

  delete greenGem;
  delete blueGem;
  delete purpleGem;
  delete pickaxe;
  delete goldKey;
  delete shovel;
  delete coconut;
  delete dryWood;
  delete straw;
  delete torch;
}
