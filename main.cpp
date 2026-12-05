#include <iostream>
#include <cstring>
#include <vector>
#include "Parser.h"

using namespace std;

int main()
{
  Parser parser = Parser();
  Command* command = parser.getCommand();

  cout << command->getCommandWord() << endl;
  cout << command->getSecondWord() << endl;

  return 0;
}
