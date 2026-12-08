#include "Game.h"
#include <vector>
#include <iostream>
#include <cstring>

Parser Game::parser = Parser();
CommandWords Game::commandWords = CommandWords();
vector<const Item*> Game::backpack;
bool Game::used_greenGem = false;
bool Game::used_blueGem = false;
bool Game::used_purpleGem = false;
bool Game::used_dryWood = false;
bool Game::used_straw = false;
bool Game::used_torch = false;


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

bool Game::commandInValidCommands(const char* commandWord)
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

Game::Game()
{
  createRooms();
}

void Game::play()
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

void Game::printWelcome()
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

bool Game::processCommand(Command* command)
{
  bool wantToQuit = false;

  if (command->isUnknown())
  {
    cout << "I don't know what you mean..." << endl;
    return false;
  }

  const char* commandWord = command->getCommandWord();
  //strcpy(commandWord, command->getCommandWord());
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

void Game::printHelp()
{
  cout << "You are lost. You are alone. You wander around the island." << endl;
  cout << endl;
  //cout << "Your command words are:";
  parser.showCommands();
}

void Game::goRoom(Command* command)
{
  if (!command->hasSecondWord())
  {
    cout << "Go where?" << endl;
    return;
  }

  const char* direction = command->getSecondWord();
  if (currentRoom->getExit(direction) == NULL)
  {
    cout << "There is no exit!" << endl;
  }
  else
  {
    currentRoom = currentRoom.getExit(direction);
    cout << currentRoom->getLongDescription() << endl;
    cout << currentRoom->getItemsString() << endl;
  }
}

bool Game::quitGame(Command* command)
{
  if (command->hasSecondWord())
  {
    cout << "Quit what?" << endl;
    return false;
  }
  else
  {
    return true;
  }
}

void Game::pickupItem(Command* command)
{
  if (!command->hasSecondWord())
  {
    cout << "Get what?" << endl;
    return;
  }

  bool seenThing = false;
  const char* item = command->getSecondWord();
  const vector<const Item*>* vect = currentRoom->getItemList();
  for (vector<const Item*>::const_iterator it = vect->begin(); it != vect->end(); it++)
  {
    if (strcmp((*it)->getName(), item) == 0)
    {
      backpack.push_back(*it);
      commandWords.addCommandWord((*it)->getName());
      currentRoom->removeItem(item);
      cout << "Picked up " << item << endl;
      cout << currentRoom->getItemsString() << endl;
      cout << "What now?" << endl;
      seenThing = true;
      return;
    }
  }
  if (!seenThing);
  {
    cout << "There is no " << item << " in this room!" << endl;
  }
}

bool Game::useItem(Command* command)
{
  if (!command->hasSecondWord())
  {
    cout << "Use what?" << endl;
    return false;
  }

  const char* item = command->getSecondWord();
  bool seenThing = false;
  if (!backpack.empty())
  {
    for (vector<const Item*>::iterator it = backpack.begin(); it != backpack.end(); it++)
    {
      if (strcmp(item, (*it)->getName()) == 0)
      {
	seenThing = true;
      }
      if (seenThing);
      {
	if (strcmp(item, "coconut") == 0);
	{
	  sandCastle->changeDescription("see the sandcastle is smashed by the coconut. A blueGem remains in the sand");
	  currentRoom->doItemAction((*it), sandCastle);
	  backpack.erase(it);
	  commandWords.removeCommandWord(item);
	  it = backpack.end() - 1;
	}
	else if ((*it)->getUse() == currentRoom)
	{
	  if (strcmp((*it)->getName(), "torch") != 0)
	  {
	    currentRoom->doItemAction((*it), currentRoom);
	    backpack.erase(it);
	    commandWords.removeCommandWord(item);
	  }
	  if (strcmp((*it)->getName(), "greenGem") == 0)
	  {
	    used_greenGem = true;
	  }
	  else if (strcmp((*it)->getName(), "blueGem") == 0)
	  {
	    used_blueGem = true;
	  }
	  if (strcmp((*it)->getName(), "purpleGem") == 0)
	  {
	    used_purpleGem = true;
	  }
	  if (strcmp((*it)->getName(), "dryWood") == 0)
	  {
	    used_dryWood = true;
	  }
	  if (strcmp((*it)->getName(), "straw") == 0)
	  {
	    used_straw = true;
	  }
	  if (strcmp((*it)->getName(), "torch") == 0)
	  {
	    used_torch = true;
	  }
	  it = backpack.end() - 1;
	}
	else if ((*it)->getUse() != currentRoom)
	{
	  cout << item << " has no use here!" << endl;
	  it = backpack.end() - 1;
	}
      }
      else if (!seenThing);
      {
	cout << "You don't have this item!" << endl;
      }
    }
  }
  else
  {
    cout << "No items in backpack!" << endl;
  }

  if (used_greenGem && used_blueGem && used_purpleGem)
  {
    gemSlots->setItem(torch);
    cout << "The rock rumbled and out of the top sprung a torch" << endl;
    used_greenGem = false;
    used_blueGem = false;
    used_purpleGem = false;
  }

  if (used_dryWood && used_straw && used_torch)
  {
    currentRoom->doItemAction(torch, currentRoom);
    commandWords.removeCommandWord("torch");
    for (vector<const Item*>::iterator it = backpack.begin(); it != backpack.end(); it++)
    {
      if ((*it) == torch)
      {
	backpack.erase(it);
	return true;
      }
    }
  }
  else if(!used_dryWood || !used_straw)
  {
    cout << "Not enough kindling!" << endl;
    used_torch = false;
  }

  return false;
}

