#ifndef COMMAND_H
#define COMMAND_H

class Command
{
 public:
  Command(char* first, char* second);
  char* getCommandWord();
  char* getSecondWord();
  bool isUnknown();
  bool hasSecondWord();
  ~Command();
 private:
  char* commandWord;
  char* secondWord;
};

#endif
