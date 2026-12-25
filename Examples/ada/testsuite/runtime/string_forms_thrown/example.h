/* Functions which take a string of C and throw. With '-thicken' and '-cpp-exceptions' the exception passes through
   the form which takes a 'String', and reaches Ada. */

#ifndef STRING_FORMS_THROWN_H
#define STRING_FORMS_THROWN_H

#include <cstring>
#include <stdexcept>
#include <string>

#ifndef SWIG

inline std::string& kept ()     { static std::string the_Text;      return the_Text;  }
inline int&         live ()     { static int         the_Count = 0; return the_Count; }

inline void release_text (char* the_Text)
{
  if (the_Text)   live () -= 1;

  delete [] the_Text;
}

#endif


class Failure : public std::runtime_error {
public:
  Failure (const char* why, int code) : std::runtime_error (why), code_ (code) {}

  int                 code  () const              { return code_; }
  virtual const char* place (const char* of)      { kept () = std::string (of) + " " + std::to_string (code_);   return kept ().c_str (); }

private:
  int code_;
};


/* Each throws a 'Failure' of the code, with the string which it is given, where the code is not zero. */

inline const char* settle (const char* text, int code)
{
  if (code != 0)   throw Failure (text, code);

  kept () = std::string ("settled ") + text;
  return kept ().c_str ();
}

inline void decline (const char* text, int code)
{
  if (code != 0)   throw Failure (text, code);
}

/* A result which its caller owns: it is made ahead of the throw, and freed by it. */

inline char* draft (const char* text, int code)
{
  char* Result = new char [std::strlen (text) + 1];

  std::strcpy (Result, text);
  live () += 1;

  if (code != 0)
  {
    release_text (Result);
    throw Failure (text, code);
  }

  return Result;
}

inline int live_drafts ()     { return live (); }


#ifndef SWIG

/* Each block which C++ allocates in the program is counted, so that the tester sees that a form leaves none: a
   string of C++ which is longer than it holds within itself has its characters in such a block. (The sanitizer does
   not always report a string which is left, as a frame which was left may still point to its characters.) */

#include <cstdlib>
#include <new>

inline long& blocks ()   { static long the_Count = 0;   return the_Count; }

void* operator new       (std::size_t size)                   { void* p = std::malloc (size ? size : 1);   if (!p) throw std::bad_alloc ();   blocks () += 1;   return p; }
void* operator new []    (std::size_t size)                   { return operator new (size); }
void  operator delete    (void* p) noexcept                   { if (p) blocks () -= 1;   std::free (p); }
void  operator delete [] (void* p) noexcept                   { operator delete (p); }
void  operator delete    (void* p, std::size_t) noexcept      { operator delete (p); }
void  operator delete [] (void* p, std::size_t) noexcept      { operator delete (p); }

#endif

inline int live_blocks ()   { return (int) blocks (); }


/* The same with strings of C++. The form makes a string of C++ of each 'String' which it is given, and has one for
   its result: each is destructed as the exception leaves the form. */

inline std::string settled (const std::string& text, int code)
{
  if (code != 0)   throw Failure (text.c_str (), code);

  return "settled " + text;
}

inline void declined (std::string text, int code)
{
  if (code != 0)   throw Failure (text.c_str (), code);
}


/* Functions which change a string of C++ in its place, and throw once they have: the form has given each a string
   of C++ of what the unbounded string of its caller holds, and gives nothing back as the exception leaves it. */

inline void amended (std::string& text, int code)
{
  text += " (amended), which is longer than a string holds within itself";

  if (code != 0)   throw Failure (text.c_str (), code);
}

inline std::string revised (std::string* text, int code)
{
  std::string old = *text;

  *text = "revised " + old;

  if (code != 0)   throw Failure (old.c_str (), code);

  return old;
}


/* A class whose constructor throws where the name which it is given begins with '!'. The form of the constructor
   which takes a 'String' has made a string of C++ by then, and C++ has built the name of the object: the exception
   leaves the form, which destructs its string, and no object is made. */

struct Fragile
{
  std::string name;

  Fragile (const std::string& the_name) : name (the_name)
  {
    if (!the_name.empty () && the_name [0] == '!')   throw Failure (the_name.c_str (), 9);
  }

  const std::string& title () const   { return name; }
};

#endif
