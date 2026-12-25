/* Strings of wide characters of C++ in the parameters and the results of functions. With '-thicken' each such
   function has a form beside it which takes and returns a 'Wide_String' of Ada, or a 'Wide_Wide_String' for a string
   of UTF-32, where the function reads what it is given (a string by value, or by a reference to a constant) and
   returns a string by value or by a reference. */

#ifndef STANDARD_WIDE_STRING_FORMS_H
#define STANDARD_WIDE_STRING_FORMS_H

#include <string>
#include <cstring>
#include <cwchar>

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


/* Functions which take a string of 'wchar_t' by value and by a reference to a constant, and return one by value and
   by a reference. What 'longer' returns is one of its arguments. 'beyond' returns a character which is beyond the 16
   bits of a 'Wide_Character', in a string which is too long to be held within the string itself. */

inline std::wstring        greet      (const std::wstring& name)                        { return L"hello " + name; }
inline int                 length_of  (std::wstring text)                               { return (int) text.size (); }
inline const std::wstring& longer     (const std::wstring& a, const std::wstring& b)    { return a.size () >= b.size () ? a : b; }
inline std::wstring        repeated   (const std::wstring& text, int times)             { std::wstring r;  for (int i = 0; i < times; i++) r += text;  return r; }
inline std::wstring        joined     (std::wstring left, const std::wstring& right)    { return left + L"+" + right; }
inline int                 unit_at    (const std::wstring& text, int place)             { return (int) text [place]; }
inline std::wstring        beyond     ()                                                { return L"a face, \U0001F600, which no 'Wide_String' holds"; }


/* What a function may change, or keep the address of, is a pointer in its form too. */

inline void                append_to  (std::wstring& text, const std::wstring& more)    { text += more; }
inline void                clear_it   (std::wstring* text)                              { text->clear (); }
inline int                 size_at    (const std::wstring* text)                        { return text ? (int) text->size () : -1; }


/* A string which the library holds: a reference to it gives its text, and a pointer the string itself. */

inline std::wstring&       title      ()                                                { static std::wstring the_title = L"untitled";  return the_title; }
inline std::wstring*       title_at   ()                                                { return &title (); }
inline void                entitle    (const std::wstring& to)                          { title () = to; }


/* Strings of UTF-16, each a 'Wide_String' unit for unit, and of UTF-32, each a 'Wide_Wide_String'. */

inline std::u16string        greet_16   (const std::u16string& name)                          { return u"hello " + name; }
inline int                   units_of   (std::u16string text)                                 { return (int) text.size (); }
inline const std::u16string& longer_16  (const std::u16string& a, const std::u16string& b)    { return a.size () >= b.size () ? a : b; }
inline int                   unit_16_at (const std::u16string& text, int place)               { return (int) text [place]; }
inline std::u16string        face_16    ()                                                    { return u"\U0001F600"; }

inline std::u32string        greet_32   (const std::u32string& name)                          { return U"hello " + name; }
inline int                   points_of  (std::u32string text)                                 { return (int) text.size (); }
inline const std::u32string& longer_32  (const std::u32string& a, const std::u32string& b)    { return a.size () >= b.size () ? a : b; }
inline int                   point_at   (const std::u32string& text, int place)               { return (int) text [place]; }
inline std::u32string        face_32    ()                                                    { return U"\U0001F600"; }


/* Strings of each kind in one function, of C and of C++. */

inline int measured (const char* a, const std::string& b, const wchar_t* c, const std::wstring& d, const std::u16string& e, const std::u32string& f)
{
  return (int) (std::strlen (a) + 10 * b.size () + 100 * std::wcslen (c) + 1000 * d.size () + 10000 * e.size () + 100000 * f.size ());
}

inline std::wstring        between    (const wchar_t* left, const std::wstring& right, wchar_t mark)   { return std::wstring (left) + mark + right; }
inline const wchar_t*      kept       (const std::wstring& text)                        { static std::wstring the_kept;  the_kept = text;  return the_kept.c_str (); }


/* The string by its other names: a using declaration, a typedef, a typedef of a reference, and the outermost scope. */

using std::wstring;

typedef std::wstring        Label;
typedef const std::wstring& read_text;

inline wstring             shout      (const wstring& text)                             { return text + L"!"; }
inline Label               labelled   (const Label& name, int number)                   { return name + L" " + std::to_wstring (number); }
inline int                 counted    (read_text text)                                  { return (int) text.size (); }
inline ::std::wstring      outermost  (const ::std::wstring& text)                      { return L"::" + text; }


/* Functions of one name. A 'String', a 'Wide_String' and a 'Wide_Wide_String' are three types, so the first three
   have a form each; a string of UTF-16 is a 'Wide_String' as one of 'wchar_t' is, so the fourth has none, and is
   called by the string itself. One which differs in more has its own. */

inline int                 which      (const char* text)                                { return text ? 1 : 0; }
inline int                 which      (const std::wstring& text)                        { return text.empty () ? 0 : 2; }
inline int                 which      (const std::u32string& text)                      { return text.empty () ? 0 : 3; }
inline int                 which      (const std::u16string& text)                      { return text.empty () ? 0 : 4; }
inline int                 which      (const std::wstring& text, int more)              { return (text.empty () ? 0 : 5) + more; }


/* A class with no virtual function. */

class Tag
{
public:
  Tag (const std::wstring& name)   : my_name (name)   {}

  std::wstring        name      () const                               { return my_name; }
  const std::wstring& name_kept () const                               { return my_name; }
  void                rename    (const std::wstring& to)               { my_name = to; }
  void                take      (std::wstring from)                    { my_name = from; }

  static std::wstring kind      ()                                     { return L"tag"; }
  static int          count_in  (const std::wstring& text, wchar_t of) { int n = 0;  for (std::wstring::size_type i = 0; i < text.size (); i++) n += (text [i] == of);  return n; }

private:
  std::wstring my_name;
};


/* A class with virtual functions, and one which is derived from it. A type of Ada is derived from the first, and
   overrides what takes and returns a string by a reference: C++ calls its functions, and so do the forms. */

class Speaker
{
public:
  Speaker ()   : my_heard (L"nothing")   {}
  virtual ~Speaker ()   {}

  virtual const std::wstring& motto () const                           { static const std::wstring the_motto = L"plain";  return the_motto; }
  virtual void                hear  (const std::wstring& words)        { my_heard = words; }
  virtual int                 weigh (const std::wstring& words) const  { return (int) words.size (); }
  virtual std::wstring        speak (const std::wstring& to) const     { return L"hello " + to; }

  std::wstring                heard () const                           { return my_heard; }

private:
  std::wstring my_heard;
};

class Shouter : public Speaker
{
public:
  virtual const std::wstring& motto () const                           { static const std::wstring the_motto = L"LOUD";  return the_motto; }
  virtual std::wstring        speak (const std::wstring& to) const     { return L"HELLO " + to + L"!"; }
};

inline std::wstring motto_of (const Speaker& whom)                                   { return whom.motto (); }
inline void         tell     (Speaker& whom, const std::wstring& words)              { whom.hear (words); }
inline int          weighed  (const Speaker& by, const std::wstring& words)          { return by.weigh (words); }
inline std::wstring spoken   (const Speaker& by, const std::wstring& to)             { return by.speak (to); }


/* References to new strings, which the caller owns. That of 'minted_beyond' has a character which no 'Wide_String'
   holds. */

inline std::wstring& minted        (const std::wstring& metal)   { return *new std::wstring (L"minted of " + metal); }
inline std::wstring& minted_beyond ()                            { return *new std::wstring (L"minted of \U0001F600, which no 'Wide_String' holds"); }
inline std::wstring& coined        (const std::wstring& metal)   { return *new std::wstring (L"coined of " + metal); }
inline void          uncoined      (std::wstring* coin)          { delete coin; }

#endif
