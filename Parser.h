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
  static bool spaceInInput(char* inputLine);
  static vector<int> indexOfSpaces(char*inputLine);
  static void split(vector<char*> &vect, char* input);
  CommandWords commands;
};

#endif
