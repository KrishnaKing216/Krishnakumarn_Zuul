#include "Command_Words.h"
#include <vector>
#include <iostream>
#include <cstring>

using namespace std;

vector<const char*> CommandWords::validCommands;

CommandWords::CommandWords()
{
  //map<const char*, function> myMap = {{"hi", function}}
  //const char[5] myThing = "hi";
  //char[5] myThing2 = "hi";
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

bool CommandWords::isCommand(const char* aString)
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

void CommandWords::showAll()
{
  cout << "Your command words are:" << endl;
  for (vector<const char*>::iterator it = validCommands.begin(); it != validCommands.end(); it++)
  {
    cout << (*it) << endl;
  }
}

const vector<const char*>* CommandWords::getValidCommands()
{
  return &validCommands;
}

void CommandWords::addCommandWord(const char* word)
{
  validCommands.push_back(word);
}

void CommandWords::removeCommandWord(const char* word)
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

/*

CommandWords::~CommandWords()
{
  for (vector<char*>::iterator it = validCommands.begin(); it != validCommands.end(); it++)
  {
    delete (*it);
  }
}
*/
