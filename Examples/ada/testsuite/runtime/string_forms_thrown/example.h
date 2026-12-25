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

#endif
