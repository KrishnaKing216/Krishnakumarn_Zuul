#include "Parser.h"
#include <iostream>
#include <cstring>
#include <cctype>

using namespace std;

bool Parser::spaceInInput(char* inputLine) //walks through the input line parameter and checks in any whitespace is given. Used to get a count of the number of whitespaces as well as the index of each whitespace within the input line in the subsequent method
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

vector<int> Parser::indexOfSpaces(char* inputLine) //returns a list of ints containing the indexes of the whitespace in the inputline. Used to split the input line parameter by whitespace in the subsequent function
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

void Parser::split(vector<char*> &vect, char* input) //splits the input parameter by whitespace and appends each word (char array) that was separated into a local vector (passed by reference)
{
  if (input[0] == '\0') //if the inputline is just an empty string then do nothing
  {
    return;
  }
  else if (!spaceInInput(input)) //if there is no space in the input, there is nothing to split
  {
    char* slot1 = new char[strlen(input)+1];
    strcpy(slot1, input);
    vect.push_back(slot1);
  }
  else if (spaceInInput(input)) //only if there is space in the input do we split it
  {
    vector<int> indexes = indexOfSpaces(input); //getting where all the space are.
    char* slot1 = new char[indexes.at(0)+1]; //initializing the two words to be passed into creating commands for the game to process. We basically ignore everything after the first 2 spaces so the rest of the input gets discarded
    char* slot2 = new char[(indexes.at(1)-indexes.at(0))];
    strncpy(slot1, input, indexes.at(0)); //copying the characters from the beginning to the first space (excluding space
    slot1[indexes.at(0)] = '\0'; //ADDING NULL CHARACTER BECAUSE CSTRINGS SUCK!!!!!!!!!
    strncpy(slot2, input+(indexes.at(0)+1), (indexes.at(1)-indexes.at(0)-1)); // copying the characters from the first space + 1 to to the second space (not including space. Now we have our two words that will be stored into a command object and passed to the main class to process
    slot2[indexes.at(1)-indexes.at(0)-1] = '\0' ; //ADDING NULL CHARACTER BECAUSE CSTRINGS SUCK!!!!!!!!!
    vect.push_back(slot1);
    vect.push_back(slot2); //Push_backs to make sure that we can have out words to pass in the getCommand() function
  }
}

Parser::Parser()
{
  commands = CommandWords();
}

Command* Parser::getCommand()
{
  char inputLine[51] = ""; //will hold the input line from the user
  char* word1 = NULL;
  char* word2 = NULL;

  cout << "> " << endl; //print prompt
  cin.getline(inputLine, 51);
  if (cin.fail()) //resets buffer for future inputs
  {
    cin.clear();
    cin.ignore(1000, '\n');
  }

  vector<char*> tokenizer;
  split(tokenizer, inputLine); //splits the input line word by word into a vector of words saved by the tokeizer. Splits by presence of whitespace

  if (tokenizer.size() > 0) //gets first word
  {
    word1 = new char[strlen(tokenizer.at(0))+1];
    strcpy(word1, tokenizer.at(0));
  }
  else
  {
    word1 = NULL;
  }
  if (tokenizer.size() > 1) //gets second word
  {
    word2 = new char[strlen(tokenizer.at(1))+1];
    strcpy(word2, tokenizer.at(1));
  }
  else
  {
    word2 = NULL;
  }

  for (vector<char*>::iterator it = tokenizer.begin(); it != tokenizer.end(); it++) //deleting memory allocated for new words in the tokeizer
  {
    delete[] (*it);
  }

  /*Now check whether this word is known. If so, create a command
    with it. If not, create a "null" command (for unknown command).*/
  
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

void Parser::showCommands() //Print out a list of valid command words.
{
  commands.showAll();
}
