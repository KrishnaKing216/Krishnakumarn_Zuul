#ifndef COMMAND_WORDS_H
#define COMMAND_WORDS_H

#include <vector>

using namespace std;

class CommandWords
{
 public:
  CommandWords();
  char* getName();
  bool isCommand(char* aString);
  void showAll();
  void addCommandWord();
  void removeCommandWord();
 private:
  static vector<char*> validCommands;
};

#endif
