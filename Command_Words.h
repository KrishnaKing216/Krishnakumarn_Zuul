#ifndef COMMAND_WORDS_H
#define COMMAND_WORDS_H

#include <vector>

using namespace std;

class CommandWords
{
 public:
  CommandWords();
  bool isCommand(const char* aString);
  void showAll();
  const vector<const char*>* getValidCommands();
  void addCommandWord(const char* word);
  void removeCommandWord(const char* word);
  //~CommandWords();
 private:
  static vector<const char*> validCommands;
};

#endif
