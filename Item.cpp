#include "Item.h"

Item::Item(const char* nameStr, const char* shortDescription, Room* useRoom, const char* actionStr, Item* reaction) //Constructor puting parameters into dynamic memory cstrings using strcpy
{
  name = new char[strlen(nameStr)+1];
  strcpy(name, nameStr);
  description = new char[strlen(nameStr)+strlen(shortDescription)+3];
  strcpy(description, nameStr);
  strcat(description, ": ");
  strcat(description, shortDescription);
  use = useRoom;
  action = new char[strlen(actionStr)+1];
  strcpy(action, actionStr);
  reactionItem = reaction;
}

const char* Item::getName() const //Returns a constant pointer to the name of an item. Used in the main game class. Const is used to make it stricter OOP. The traling const ensures that a method can be called on a const Item* by "telling the compiler" that using this method will not change object data
{
  return name;
}

const char* Item::getDescription() const //Returns a constant pointer to the description of an item. Used in the main game class. Const is used to make it stricter OOP. The traling const ensures that a method can be called on a const Item* by "telling the compiler" that using this method will not change object data
{
  return description;
}

const Room* Item::getUse() const //Returns a constant pointer to the use (Room an item can be used in) of an item. Used in the main game class. Const is used to make it stricter OOP. The traling const ensures that a method can be called on a const Item* by "telling the compiler" that using this method will not change object data
{
  return use;
}

const char* Item::getAction() const //Returns a constant pointer to the action string of an item. Used in the main game class. Const is used to make it stricter OOP. The traling const ensures that a method can be called on a const Item* by "telling the compiler" that using this method will not change object data
{
  return action;
}

const Item* Item::getReactionItem() const //Returns a constant pointer to the reaction Item (Item that will be placed in a room upon usage of the current item) of an item. Used in the main game class. Const is used to make it stricter OOP. The traling const ensures that a method can be called on a const Item* by "telling the compiler" that using this method will not change object data
{
  return reactionItem;
}

Item::~Item() //Destructor to free up memory allocated for cstrings containing name, description, and action upon deletion
{
  delete[] name;
  delete[] description;
  delete[] action;
}
