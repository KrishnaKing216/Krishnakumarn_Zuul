#ifndef PARSER_H
#define PARSER_H

#include "Command_Words.h"
#include "Command.h"

using namespace std;

class Parser
{
 public:
  Parser();
  Command getCommand(char* aString);
  void showCommands();
  //vector<char*>* getValidCommands();
 private:
  CommandWords commands;
};

#endif
