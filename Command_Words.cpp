#include "Command_Words.h"
#include <vector>
#include <iostream>
#include <functional>

using namespace std;

CommandWords::CommandWords()
{
  //map<const char*, function> myMap = {{"hi", function}}
  //const char[5] myThing = "hi";
  //char[5] myThing2 = "hi";
  const char go[3] = "go";
  const char quit[5] = "quit";
  const char help[5] = "help";
  const char get[4] = "get";
  const char use[4] = "use";
  const char drop[5] = "drop";
  const char backpack[9] = "backpack";
  const char roomInfo[9] = "roomInfo";
  /*
  strcpy(go, "go");
  strcpy(quit, "quit");
  strcpy(help, "help");
  strcpy(get, "get");
  strcpy(use, "use");
  strcpy(drop, "drop");
  strcpy(backpack, "backpack");
  strcpy(roomInfo, "roomInfo");
  */
  validCommands.push_back(go);
  validCommands.push_back(quit);
  validCommands.push_back(help);
  validCommands.push_back(get);
  validCommands.push_back(use);
  validCommands.push_back(drop);
  validCommands.push_back(backpack);
  validCommands.push_back(roomInfo);
}

bool CommandWords::isCommand(char* aString)
{
  for (vector<char*>::iterator it = validCommands.begin(); it != validCommands.end(); it++)
  {
    if (strcmp((*it), aString) == 0)
    {
      return true;
    }
  }
  return false;
}

void CommandWords::showAll()
{
  cout << "Your command words are:" << endl;
  for (vector<char*>::iterator it = validCommands.begin(); it != validCommands.end(); it++)
  {
    cout << (*it) << endl;
  }
}

vector<char*> CommandWords::getValidCommands()
{
  return validCommands;
}

void CommandWords::addCommand(const char* word)
{
  validCommands.push_back(word);
}

void CommandWords::removeCommand(const char* word)
{
  for (vector<char*>::iterator it = validCommands.begin(); it != validCommands.end(); it++)
  {
    if (strcmp(word, *it) == 0)
    {
      delete[] (*it);
      validCommands.erase(it);
      return;
    }
  }
}

CommandWords::~CommandWords()
{
  for (vector<char*>::iterator it = validCommands.begin(); it != validCommands.end(); it++)
  {
    delete (*it);
  }
}
