#ifndef PARSER_H
#define PARSER_H

#include "Command_Words.h"
#include "Command.h"

using namespace std;

class Parser
{
 public:
  Parser();
  Command* getCommand();
  void showCommands();
 private:
  CommandWords commands;
};

#endif
