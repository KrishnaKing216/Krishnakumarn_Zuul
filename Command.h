#ifndef COMMAND_H
#define COMMAND_H

class Command
{
 public:
  Command(char* first, char* second);
  const char* getCommandWord();
  const char* getSecondWord();
  bool isUnknown();
  bool hasSecondWord();
  ~Command();
 private:
  const char* commandWord;
  const char* secondWord;
};

#endif
