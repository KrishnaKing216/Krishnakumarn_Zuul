/* commandWords Class - This class holds an enumeration of all command words known to the game. It is used to recognize commands as
they are typed in.*/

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
 private:
  static vector<const char*> validCommands; //making a class variable so that one vector of command words is shared by all commandWords objects. We just need one list for comparisons
};

#endif
