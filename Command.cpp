#include "Command.h"
#include <cstring>

using namespace std;

Command::Command(char* first, char* second)
{
  commandWord = first;
  secondWord = second;
}

char* getCommandWord()
{
  return commandWord;
}

char* getSecondWord()
{
  return secondWord;
}

bool isUnknown()
{
  return (commandWord == NULL);
}

bool hasSecondWord()
{
  return (secondWord == NULL);
}
