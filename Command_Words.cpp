#include "Command_Words.h"
#include <iostream>
#include <cstring>

using namespace std;

vector<const char*> CommandWords::validCommands; //a constant vector that holds all valid command words

CommandWords::CommandWords() //pushing back basic commands into the vector
{
  if (validCommands.empty())
  {
    validCommands.push_back("go");
    validCommands.push_back("quit");
    validCommands.push_back("help");
    validCommands.push_back("get");
    validCommands.push_back("use");
    validCommands.push_back("drop");
    validCommands.push_back("backpack");
    validCommands.push_back("roomInfo");
  }
}

bool CommandWords::isCommand(const char* aString) //Check whether a given String is a valid command word. Return true if it is, false if it isn't.
{
  if (aString != NULL)
  {
    for (vector<const char*>::iterator it = validCommands.begin(); it != validCommands.end(); it++)
    {
      if (strcmp((*it), aString) == 0)
      {
	return true;
      }
    }
  }
  return false;
}

void CommandWords::showAll() //Print all valid commands
{
  cout << "Your command words are:" << endl;
  for (vector<const char*>::iterator it = validCommands.begin(); it != validCommands.end(); it++)
  {
    cout << (*it) << endl;
  }
}

const vector<const char*>* CommandWords::getValidCommands() //returns a read-only version of the vector of command words for comparison purposes
{
  return &validCommands;
}

void CommandWords::addCommandWord(const char* word) //method to add a command word to the list. Useful in the case of picking up items.
{
  validCommands.push_back(word);
}

void CommandWords::removeCommandWord(const char* word) //method to remove a word from the command words list. Useful in the case of using or dropping an item. A user can no longer get info on an item they don't have in their inventory
{
  for (vector<const char*>::iterator it = validCommands.begin(); it != validCommands.end(); it++)
  {
    if (strcmp(word, *it) == 0)
    {
      validCommands.erase(it);
      return;
    }
  }
}
