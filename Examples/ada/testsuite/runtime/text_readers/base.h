#ifndef TEXT_READERS_BASE_H
#define TEXT_READERS_BASE_H

#include <string>

/* A module which is imported: a variable, and a class with members, which hold strings. */

extern const char* base_title;

struct Base_person
{
  const char* name  = "of a class of the module which is imported";
  std::string label = "its label";
};

#endif
