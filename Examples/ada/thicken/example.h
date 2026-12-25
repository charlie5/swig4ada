/* File : example.h */

#include <cctype>
#include <cstring>
#include <string>
#include <string_view>


/* A constant which is a string of C. With '-thicken' the package 'Text' has it as a 'String' too. */

#define MOTTO "strings of Ada, to and from C and C++"


/* Strings of C. With '-thicken' each function has a second form, of its name, which takes and returns a 'String'. */

inline const char*
planet ()
{
  return "Earth";
}


inline int
vowels_in (const char* text)
{
  int count = 0;

  for (;  *text;  ++text)
    if (std::strchr ("aeiouAEIOU", *text))
      ++count;

  return count;
}


/* A string of C++, taken by a reference to a constant and returned by value. */

inline std::string
greeting (const std::string& name)
{
  return "Hello " + name + ", and welcome to a string which is returned by value.";
}


/* A string which the function changes in its place: in the form, an unbounded string of mode 'in out'. */

inline void
shout (std::string& text)
{
  for (char& each : text)
    each = (char) std::toupper ((unsigned char) each);

  text += "!";
}


/* A string of C++ is its characters and their number, so a nul may be among them. */

inline std::string
reversed (const std::string& bytes)
{
  return std::string (bytes.rbegin (), bytes.rend ());
}


/* A string of wide characters: a 'Wide_String' in the form. */

inline std::wstring
framed (const std::wstring& text)
{
  return L"[" + text + L"]";
}


/* A view of a string, which is counted, and is a 'String' in the form too. */

inline std::string_view
first_word (std::string_view text)
{
  return text.substr (0, text.find (' '));
}


/* A variable which holds a string: 'Text.title' reads it, and 'Text.set_title' sets it. */

std::string title = "untitled";


inline int
title_length ()
{
  return (int) title.size ();
}


/* A class whose constructor takes a string, and whose members hold strings. */

class Pet
{
public:
   std::string   name;
   char          tag [8];
   int           age;

   Pet (const std::string& name, int age) : name (name), age (age)
   {
     std::strcpy (tag, "none");
   }

   std::string
   describe () const
   {
     return name + " (" + tag + "), aged " + std::to_string (age);
   }
};
