#include "Command_Words.h"
#include <vector>
#include <iostream>

using namespace std;

CommandWords::CommandWords()
{
  char* go = new char[3];
  char* quit = new char[5];
  char* help = new char[5];
  char* get = new char[4];
  char* use = new char[4];
  char* drop = new char[5];
  char* backpack = new char[9];
  char* roomInfo = new char[9];
  strcpy(go, "go");
  strcpy(quit, "quit");
  strcpy(help, "help");
  strcpy(get, "get");
  strcpy(use, "use");
  strcpy(drop, "drop");
  strcpy(backpack, "backpack");
  strcpy(roomInfo, "roomInfo");
  validCommands.push_back(go);
  validCommands.push_back(quit);
  validCommands.push_back(help);
  validCommands.push_back(get);
  validCommands.push_back(use);
  validCommands.push_back(drop);
  validCommands.push_back(backpack);
  validCommands.push_back(roomInfo);
  delete[] go;
  delete[] quit;
  delete[] help;
  delete[] get;
  delete[] use;
  delete[] drop;
  delete[] backpack;
  delete[] roomInfo;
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
    cout << (**it) << endl;
  }
}

CommandWords::~CommandWords()
{
  for (vector<char*>::iterator it = validCommands.begin(); it != validCommands.end(); it++)
  {
    delete (*it);
  }
}
