#include "Command.h"
#include <cstring>

using namespace std;

Command::Command(char* first, char* second)
{
  commandWord = first;
  secondWord = second;
}

const char* Command::getCommandWord()
{
  return commandWord;
}

const char* Command::getSecondWord()
{
  return secondWord;
}

bool Command::isUnknown()
{
  return (commandWord == NULL);
}

bool Command::hasSecondWord()
{
  return (secondWord != NULL);
}

Command::~Command()
{
  delete[] commandWord;
  delete[] secondWord;
}
