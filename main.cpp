/*
Nandan Krishnakumar
Zuul - Galbraith C++/Data Structures
12/09/26 2:34 PM
Citations: @author  Michael Kolling and David J. Barnes, @author: galbraithja, Zuul from Programming Logic & Design,
https://cplusplus.com/reference/map/map/size/, https://youtu.be/aEgG4pidcKU, https://cplusplus.com/reference/vector/vector/,
https://cplusplus.com/reference/cstring/, ClaudeAI for debugging and research on the uses of static and const keywords

Notes: I learned a lot about static and const with this project because I wanted to keep stricter protections on class data, as that is the objective of object oriented programming (OOP). I did this even though it was not required and learned that any pointer can decay to a const pointer implicitly (eg when you return a pointer in a method but the return type of the method is const pointer, the pointer gets implicitly converted). I also learning that having a leading const on a pointer means you can't change the data the pointer is pointing to but a const before the variable name means you can't change the address contained withing the pointer (const char* a vs char* const a). Also, I learned that static class methods cannot access non-static class members (eg if I made processCommand static, it wouldn't be able to access non-static variables like the rooms or items. Same with every other method. That's why there is nothing in Game.h that is static even though in my Python Zuul, parser, commandWords, and the special case booleans were class variables). Additionally, I learned that to make a class variable (one shared by all instances), we use static. Very educational and fun project.
*/

#include "Game.h"

int main()
{
  Game g;
  g.play();

  return 0;
}
