#include "Command.h"
#include <cstring>

Command::Command(char* first, char* second) //Create a command object. First and second word must be supplied, but either one (or both) can be null. The command word should be null to indicate that this was a command that is not recognized by this game.
{
  commandWord = first;
  secondWord = second;
}

const char* Command::getCommandWord() //Return the command word (the first word) of this command. If the command was not understood, the result is null. Const is used to prevent the main class from altering the words in a command. Makes it more strict OOP.
{
  return commandWord;
}

const char* Command::getSecondWord() //Return the second word of this command. Returns null if there was no second word. Const is used to prevent the main class from altering the words in a command. Makes it more strict OOP.
{
  return secondWord;
}

bool Command::isUnknown() //Return true if this command was not understood.
{
  return (commandWord == NULL);
}

bool Command::hasSecondWord() //Return true if the command has a second word.
{
  return (secondWord != NULL);
}

Command::~Command() //Destructor to free up memory allocated by every command object before deletion
{
  delete[] commandWord;
  delete[] secondWord;
}
