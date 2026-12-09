/* Parser Class - This parser reads user input and tries to interpret it as an "Adventure" command. Every time it is called it reads a line from the terminal and tries to interpret the line as a two word command. It returns the command as an object of class Command.

The parser has a set of known command words. It checks user input against the known commands, and if the input is not one of the known commands, it returns a command object that is marked as an unknown command.*/

#ifndef PARSER_H
#define PARSER_H

#include "Command_Words.h"
#include "Command.h"
#include <vector>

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
