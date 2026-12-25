/* Strings of C++ in the parameters and the results of functions. With '-thicken' each such function has a form
   beside it which takes and returns a 'String' of Ada, where the function reads what it is given (a string by value,
   or by a reference to a constant) and returns a string by value or by a reference. */

#ifndef STANDARD_STRING_FORMS_H
#define STANDARD_STRING_FORMS_H

#include <string>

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


/* Functions which take a string by value and by a reference to a constant, and return one by value and by a
   reference. What 'longer' returns is one of its arguments. */

inline std::string        greet      (const std::string& name)                        { return "hello " + name; }
inline int                length_of  (std::string text)                               { return (int) text.size (); }
inline const std::string& longer     (const std::string& a, const std::string& b)     { return a.size () >= b.size () ? a : b; }
inline std::string        repeated   (const std::string& text, int times)             { std::string r;  for (int i = 0; i < times; i++) r += text;  return r; }
inline std::string        joined     (std::string left, const std::string& right)     { return left + "+" + right; }
inline int                byte_at    (const std::string& text, int place)             { return (unsigned char) text [place]; }


/* What a function may change, or keep the address of, is a pointer in its form too. */

inline void               append_to  (std::string& text, const std::string& more)     { text += more; }
inline void               clear_it   (std::string* text)                              { text->clear (); }
inline int                size_at    (const std::string* text)                        { return text ? (int) text->size () : -1; }


/* A string which the library holds: a reference to it gives its text, and a pointer the string itself. */

inline std::string&       title      ()                                               { static std::string the_title = "untitled";  return the_title; }
inline std::string*       title_at   ()                                               { return &title (); }
inline void               entitle    (const std::string& to)                          { title () = to; }


/* Strings of C and of C++ in one function. */

inline std::string        between    (const char* left, const std::string& right, char mark)   { return std::string (left) + mark + right; }
inline const char*        kept       (const std::string& text)                        { static std::string the_kept;  the_kept = text;  return the_kept.c_str (); }


/* The string by its other names: a using declaration, a typedef, a typedef of a reference, and the outermost scope. */

using std::string;

typedef std::string        Label;
typedef const std::string& read_text;

inline string             shout      (const string& text)                             { return text + "!"; }
inline Label              labelled   (const Label& name, int number)                  { return name + " " + std::to_string (number); }
inline int                measured   (read_text text)                                 { return (int) text.size (); }
inline ::std::string      outermost  (const ::std::string& text)                      { return "::" + text; }


/* Functions of one name whose forms would be one declaration to Ada, as a string of C and one of C++ are each a
   'String': the first has the form, and the later is called by the string itself. One which differs in more has its
   own. */

inline int                which      (const char* text)                               { return text ? 1 : 0; }
inline int                which      (const std::string& text)                        { return text.empty () ? 0 : 2; }
inline int                which      (const std::string& text, int more)              { return (text.empty () ? 0 : 3) + more; }


/* A class with no virtual function. */

class Tag
{
public:
  Tag (const std::string& name)   : my_name (name)   {}

  std::string        name      () const                               { return my_name; }
  const std::string& name_kept () const                               { return my_name; }
  void               rename    (const std::string& to)                { my_name = to; }
  void               take      (std::string from)                     { my_name = from; }

  static std::string kind      ()                                     { return "tag"; }
  static int         count_in  (const std::string& text, char of)     { int n = 0;  for (std::string::size_type i = 0; i < text.size (); i++) n += (text [i] == of);  return n; }

private:
  std::string my_name;
};


/* A class with virtual functions, and one which is derived from it. A type of Ada is derived from the first, and
   overrides what takes and returns a string by a reference: C++ calls its functions, and so do the forms. */

class Speaker
{
public:
  Speaker ()   : my_heard ("nothing")   {}
  virtual ~Speaker ()   {}

  virtual const std::string& motto () const                           { static const std::string the_motto = "plain";  return the_motto; }
  virtual void               hear  (const std::string& words)         { my_heard = words; }
  virtual int                weigh (const std::string& words) const   { return (int) words.size (); }
  virtual std::string        speak (const std::string& to) const      { return "hello " + to; }

  std::string                heard () const                           { return my_heard; }

private:
  std::string my_heard;
};

class Shouter : public Speaker
{
public:
  virtual const std::string& motto () const                           { static const std::string the_motto = "LOUD";  return the_motto; }
  virtual std::string        speak (const std::string& to) const      { return "HELLO " + to + "!"; }
};

inline std::string motto_of (const Speaker& whom)                                   { return whom.motto (); }
inline void        tell     (Speaker& whom, const std::string& words)               { whom.hear (words); }
inline int         weighed  (const Speaker& by, const std::string& words)           { return by.weigh (words); }
inline std::string spoken   (const Speaker& by, const std::string& to)              { return by.speak (to); }

/* References to new strings, which the caller owns. */

inline std::string& minted   (const std::string& metal)   { return *new std::string ("minted of " + metal); }
inline std::string& coined   (const std::string& metal)   { return *new std::string ("coined of " + metal); }
inline void         uncoined (std::string* coin)          { delete coin; }

#endif
