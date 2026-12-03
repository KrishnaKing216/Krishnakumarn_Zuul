#ifndef COMMAND_WORDS_H
#define COMMAND_WORDS_H

#include <vector>

using namespace std;

class CommandWords
{
 public:
  CommandWords();
  bool isCommand(char* aString);
  void showAll();
  //vector<char*>* getValidCommands();
  void addCommandWord(char* word);
  void removeCommandWord(char* word);
  ~CommandWords();
 private:
  static vector<char*> validCommands;
};

#endif
