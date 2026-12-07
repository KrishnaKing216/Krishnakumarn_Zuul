#include "Parser.h"
#include <iostream>
#include <cstring>
#include <cctype>
#include <vector>

bool Parser::spaceInInput(char* inputLine)
{
  for (int i = 0; i < strlen(inputLine); i++)
  {
    if (isspace(inputLine[i]))
    {
      return true;
    }
  }
  return false;
}

vector<int> Parser::indexOfSpaces(char* inputLine)
{
  vector<int> indexArr;
  for (int i = 0; i < (strlen(inputLine)+1); i++)
  {
    if ((isspace(inputLine[i])) || (inputLine[i] == '\0'))
    {
      indexArr.push_back(i);
    }
  }

  return indexArr;
}

void Parser::split(vector<char*> &vect, char* input)
{
  if (input[0] == '\0')
  {
    return;
  }
  else if (!spaceInInput(input))
  {
    char* slot1 = new char[strlen(input)+1];
    strcpy(slot1, input);
    vect.push_back(slot1);
  }
  else if (spaceInInput(input))
  {
    vector<int> indexes = indexOfSpaces(input);
    char* slot1 = new char[indexes.at(0)+1];
    char* slot2 = new char[(indexes.at(1)-indexes.at(0))];
    strncpy(slot1, input, indexes.at(0));
    slot1[indexes.at(0)] = '\0';
    strncpy(slot2, input+(indexes.at(0)+1), (indexes.at(1)-indexes.at(0)-1));
    slot2[indexes.at(1)-indexes.at(0)-1] = '\0';
    vect.push_back(slot1);
    vect.push_back(slot2);
  }
}

Parser::Parser()
{
  commands = CommandWords();
}

Command* Parser::getCommand()
{
  char inputLine[51] = "";
  char* word1 = NULL;
  char* word2 = NULL;

  cout << "> " << endl;
  cin.getline(inputLine, 51);
  if (cin.fail())
  {
    cin.clear();
    cin.ignore(1000, '\n');
  }

  vector<char*> tokenizer;
  split(tokenizer, inputLine);

  if (tokenizer.size() > 0)
  {
    word1 = new char[strlen(tokenizer.at(0))+1];
    strcpy(word1, tokenizer.at(0));
  }
  else
  {
    word1 = NULL;
  }
  if (tokenizer.size() > 1)
  {
    word2 = new char[strlen(tokenizer.at(1))+1];
    strcpy(word2, tokenizer.at(1));
  }
  else
  {
    word2 = NULL;
  }

  for (vector<char*>::iterator it = tokenizer.begin(); it != tokenizer.end(); it++)
  {
    delete[] (*it);
  }
  
  if (commands.isCommand(word1))
  {
    return new Command(word1, word2);
  }
  else
  {
    delete[] word1;
    return new Command(NULL, word2);
  }
}

void Parser::showCommands()
{
  commands.showAll();
}
