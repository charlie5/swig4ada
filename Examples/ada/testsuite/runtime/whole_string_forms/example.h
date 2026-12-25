/* Strings of C++ with a nul among their characters. A string of C++ is its characters and their number, and need
   end at no nul: with '-thicken' a form gives a function every character of a string of Ada, and gives its caller
   every character of what the function returns or leaves; a variable and a member are read and set so too. */

#ifndef WHOLE_STRING_FORMS_H
#define WHOLE_STRING_FORMS_H

#include <string>
#include <algorithm>
#include <cstdio>
#include <type_traits>

#ifndef SWIG

/* Each block which C++ allocates in the program is counted, so that the tester sees that a form leaves none. */

#include <cstdlib>
#include <new>

inline long& blocks ()   { static long the_Count = 0;   return the_Count; }

void* operator new       (std::size_t size)                   { void* p = std::malloc (size ? size : 1);   if (!p) throw std::bad_alloc ();   blocks () += 1;   return p; }
void* operator new []    (std::size_t size)                   { return operator new (size); }
void  operator delete    (void* p) noexcept                   { if (p) blocks () -= 1;   std::free (p); }
void  operator delete [] (void* p) noexcept                   { operator delete (p); }
void  operator delete    (void* p, std::size_t) noexcept      { operator delete (p); }
void  operator delete [] (void* p, std::size_t) noexcept      { operator delete (p); }


/* What C++ has of a string, shown as a string of C++: each character as they are counted; a nul as a dot, and a
   character above 127 by its number, in brackets ('ab.cd', 'w<20AC>.'). */

template <typename Character>
std::string shown (const std::basic_string <Character>& the_String)
{
  std::string the_Text;

  for (const Character the_Character : the_String)
  {
    const unsigned long the_Number = (unsigned long) (typename std::make_unsigned <Character>::type) the_Character;

    if      (the_Number == 0)    the_Text += '.';
    else if (the_Number  < 128)  the_Text += (char) the_Number;
    else
    {
      char the_Digits [24];

      std::snprintf (the_Digits, sizeof the_Digits, "<%lX>", the_Number);
      the_Text += the_Digits;
    }
  }

  return the_Text;
}

#endif

inline int live_blocks ()   { return (int) blocks (); }


/* What C++ has of a string which it is given, by value and by a reference to a constant, and its length. */

inline std::string         seen         (std::string text)                    { return shown (text); }
inline std::string         seen_by      (const std::string& text)             { return shown (text); }
inline int                 length_of    (std::string text)                    { return (int) text.size (); }
inline std::string         seen_both    (const std::string& one, std::string other)   { return shown (one) + "+" + shown (other); }


/* Strings which C++ makes: every byte from zero, a string which is given, one of a nul alone, one which begins with
   a nul and one which ends in two, by value; a reference to one which is kept; and a reference to a new one, which
   the form frees. */

inline std::string         bytes        (int count)                           { std::string s;  for (int i = 0;  i < count;  i++)  s += char (i);  return s; }
inline std::string         echoed       (const std::string& text)             { return text; }
inline std::string         nul_alone    ()                                    { return std::string (1, '\0'); }
inline std::string         begun        ()                                    { return std::string ("\0begun", 6); }
inline std::string         ended        ()                                    { return std::string ("ended\0\0", 7); }
inline const std::string&  kept         ()                                    { static const std::string the_Kept ("kept\0whole", 10);  return the_Kept; }
inline std::string&        minted       (int count)                           { return *new std::string (std::string::size_type (count), '\0'); }


/* Strings which a function changes in their place: each is given whole, and what is left is given back whole. */

inline void                reversed     (std::string& text)                   { std::reverse (text.begin (), text.end ()); }
inline void                padded       (std::string* text, int count)        { text->append (std::string::size_type (count), '\0'); }
inline int                 stripped     (std::string& text)
{
  const std::string::size_type before = text.size ();

  text.erase (std::remove (text.begin (), text.end (), '\0'), text.end ());

  return (int) (before - text.size ());
}


/* The same of a string of 'wchar_t' and of one of UTF-32. 'wide_face' has a character beyond 16 bits after a nul,
   which no 'Wide_String' holds. (The string which is kept is one which the object holds within itself, so that no
   block is counted for it.) */

inline std::string          wide_seen     (std::wstring text)                 { return shown (text); }
inline std::string          wide_seen_by  (const std::wstring& text)          { return shown (text); }
inline std::wstring         wide_echoed   (const std::wstring& text)          { return text; }
inline std::wstring         wide_made     ()                                  { return std::wstring (L"wi\0de", 5); }
inline std::wstring         wide_face     ()                                  { return std::wstring (L"a\0\U0001F600", 3); }
inline const std::wstring&  wide_kept     ()                                  { static const std::wstring the_Kept (L"k\0w", 3);  return the_Kept; }
inline std::wstring&        wide_minted   (int count)                         { return *new std::wstring (std::wstring::size_type (count), L'\0'); }
inline void                 wide_reversed (std::wstring& text)                { std::reverse (text.begin (), text.end ()); }

inline std::string          seen_32       (std::u32string text)               { return shown (text); }
inline std::u32string       echoed_32     (const std::u32string& text)        { return text; }
inline std::u32string       made_32       ()                                  { return std::u32string (U"th\0ree", 6); }
inline void                 reversed_32   (std::u32string* text)              { std::reverse (text->begin (), text->end ()); }


/* A string of UTF-16, of whose class the interface ignores whatever is given a count: it is made and read up to a
   nul. */

inline std::string          seen_16       (std::u16string text)               { return shown (text); }
inline std::u16string       made_16       ()                                  { return std::u16string (u"si\0xteen", 8); }
inline void                 reversed_16   (std::u16string& text)              { std::reverse (text.begin (), text.end ()); }


/* Variables which are strings, each read and set as a string of Ada, and what C++ has of each. */

std::string     label      = std::string    ("la\0bel", 6);
std::wstring    wide_label = std::wstring   (L"wi\0de", 5);
std::u32string  label_32   = std::u32string (U"th\0ree", 6);
std::u16string  label_16   = std::u16string (u"si\0x", 4);

inline std::string  label_now      ()   { return shown (label); }
inline std::string  wide_label_now ()   { return shown (wide_label); }
inline std::string  label_32_now   ()   { return shown (label_32); }
inline std::string  label_16_now   ()   { return shown (label_16); }


/* A structure whose record has a component for each member. */

struct Named
{
  std::string   name      = std::string  ("na\0me", 5);
  std::wstring  wide_name = std::wstring (L"wn\0am", 5);
  int           rank      = 0;
};

inline std::string  name_of      (const Named& the_Named)   { return shown (the_Named.name); }
inline std::string  wide_name_of (const Named& the_Named)   { return shown (the_Named.wide_name); }


/* A class which is derived from one with virtual functions: its record has no component for what it adds, and the
   core's functions read and set each member. */

class Base
{
public:
  Base () {}
  virtual ~Base () {}

  virtual int weight () const { return 1; }
};

class Pupil : public Base
{
public:
  Pupil () {}

  virtual int weight () const { return 2; }

  std::string   motto      = std::string  ("mo\0tto", 6);
  std::wstring  wide_motto = std::wstring (L"wm\0ot", 5);
};

inline std::string  motto_of      (const Pupil& the_Pupil)   { return shown (the_Pupil.motto); }
inline std::string  wide_motto_of (const Pupil& the_Pupil)   { return shown (the_Pupil.wide_motto); }


/* A class which C++ alone makes, as the interface is not shown its base: a function reaches each member. */

#ifndef SWIG
struct Unshown { int hidden = 0; };
#endif

class Sealed : public Unshown
{
public:
  std::string   title      = std::string  ("ti\0tle", 6);
  std::wstring  wide_title = std::wstring (L"wt\0it", 5);
};

inline std::string  title_of      (const Sealed& the_Sealed)   { return shown (the_Sealed.title); }
inline std::string  wide_title_of (const Sealed& the_Sealed)   { return shown (the_Sealed.wide_title); }


/* A class whose constructors take a string. */

class Titled
{
public:
  Titled (const std::string& title)                : my_title (title),          my_wide_length (-1)                    {}
  Titled (std::wstring title, int)                 : my_title (shown (title)),  my_wide_length ((int) title.size ())   {}

  std::string  title       () const   { return shown (my_title); }
  int          wide_length () const   { return my_wide_length; }

private:
  std::string  my_title;
  int          my_wide_length;
};

#endif
