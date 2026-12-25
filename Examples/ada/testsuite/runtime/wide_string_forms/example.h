/* Strings of wide characters of C in the parameters and the results of functions. With '-thicken' each such function
   has a form beside it which takes and returns the string of Ada which is the equivalent of each: a 'Wide_String' for
   a string of 'wchar_t' and for one of 'char16_t', and a 'Wide_Wide_String' for one of 'char32_t'. */

#ifndef WIDE_STRING_FORMS_H
#define WIDE_STRING_FORMS_H

#include <cstddef>
#include <cstring>

#ifndef SWIG

/* Each block which C++ allocates in the program is counted, so that the tester sees that a form frees a result which
   its caller owns. */

#include <cstdlib>
#include <new>

inline long& blocks ()   { static long the_Count = 0;   return the_Count; }

void* operator new       (std::size_t size)                   { void* p = std::malloc (size ? size : 1);   if (!p) throw std::bad_alloc ();   blocks () += 1;   return p; }
void* operator new []    (std::size_t size)                   { return operator new (size); }
void  operator delete    (void* p) noexcept                   { if (p) blocks () -= 1;   std::free (p); }
void  operator delete [] (void* p) noexcept                   { operator delete (p); }
void  operator delete    (void* p, std::size_t) noexcept      { operator delete (p); }
void  operator delete [] (void* p, std::size_t) noexcept      { operator delete (p); }


/* The length of a string of any character, and a copy of one which lasts until the next of its character is kept. */

template <typename T> inline int      text_length (const T* text)   { int n = 0;   while (text [n]) ++n;   return n; }
template <typename T> inline const T* text_kept   (const T* text)   { static T kept [512];   int n = 0;   while (text [n] && n < 511) { kept [n] = text [n];   ++n; }   kept [n] = 0;   return kept; }

#endif

inline int live_blocks ()   { return (int) blocks (); }


/* Strings of 'wchar_t', which is of 32 bits here: a 'Wide_String', whose characters are of 16. */

inline int            wide_length   (const wchar_t* text)                { return text_length (text); }
inline int            wide_at       (const wchar_t* text, int place)     { return (int) text [place]; }
inline const wchar_t* wide_greeting ()                                   { return L"gr\u00fc\u00df dich \u20ac"; }
inline const wchar_t* wide_echo     (const wchar_t* text)                { return text_kept (text); }
inline const wchar_t* wide_nothing  ()                                   { return 0; }
inline const wchar_t* wide_empty    ()                                   { return L""; }


/* A character which is beyond those of a 'Wide_String': the form raises, and gives no other character in its place. */

inline const wchar_t* wide_beyond   ()                                   { return L"a\U0001F600b"; }


/* A 'wchar_t*' which is not constant is taken for a string which the function reads, as a 'char*' is. */

inline int            wide_count    (wchar_t* text, wchar_t sought)      { int n = 0;   for (int i = 0; text [i]; i++) if (text [i] == sought) ++n;   return n; }


/* A typedef of the pointer is the string too. */

typedef const wchar_t* wide_text;

inline int            wide_text_length (wide_text text)                  { return text_length (text); }
inline wide_text      wide_text_of     (int which)                       { return which == 1 ? L"one" : L"other"; }


/* Strings of UTF-16, each a 'Wide_String' of its units: a character beyond 16 bits is the two units of its pair. */

inline int             units_of     (const char16_t* text)               { return text_length (text); }
inline int             unit_at      (const char16_t* text, int place)    { return (int) text [place]; }
inline const char16_t* pair_16      ()                                   { return u"a\U0001F600b"; }
inline const char16_t* echo_16      (const char16_t* text)               { return text_kept (text); }


/* Strings of UTF-32, each a 'Wide_Wide_String'. */

inline int             points_of    (const char32_t* text)               { return text_length (text); }
inline int             point_at     (const char32_t* text, int place)    { return (int) text [place]; }
inline const char32_t* smile_32     ()                                   { return U"a\U0001F600b"; }
inline const char32_t* echo_32      (const char32_t* text)               { return text_kept (text); }
inline const char32_t* nothing_32   ()                                   { return 0; }


/* Strings of each kind in one function. */

inline int mixed (const char* narrow, const wchar_t* wide, const char16_t* units, const char32_t* points)
{
  return (int) std::strlen (narrow) + 10 * text_length (wide) + 100 * text_length (units) + 1000 * text_length (points);
}


/* Functions of one name. A 'String', a 'Wide_String' and a 'Wide_Wide_String' are three types, so three of these have
   forms; a string of UTF-16 is a 'Wide_String' as one of 'wchar_t' is, so the last has none, and is called by the
   pointer. */

inline int which (const char*     text)   { return 1; }
inline int which (const wchar_t*  text)   { return 2; }
inline int which (const char32_t* text)   { return 4; }
inline int which (const char16_t* text)   { return 3; }


/* Results which the caller owns. The interface says how a 'wchar_t*' is freed, and the form frees it once it is
   copied, also where the copy raises; nothing says how the 'char32_t*' is, so 'made_32' has no form. */

inline wchar_t*  wide_made        (const wchar_t* text, int times)
{
  int      length = text_length (text);
  wchar_t* made   = new wchar_t [length * times + 1];

  for (int i = 0; i < length * times; i++)   made [i] = text [i % length];

  made [length * times] = 0;
  return made;
}

inline wchar_t*  wide_made_beyond ()                    { wchar_t*  made = new wchar_t  [4];   made [0] = L'a';   made [1] = (wchar_t) 0x1F600;   made [2] = L'b';   made [3] = 0;   return made; }
inline char32_t* made_32          ()                    { char32_t* made = new char32_t [3];   made [0] = U'o';   made [1] = U'k';   made [2] = 0;   return made; }
inline void      unmake_32        (char32_t* made)      { delete [] made; }


/* A class with no virtual function. */

struct Tag16
{
  int number;

  int             measure (const char16_t* text) const   { return text_length (text) + number; }
  const char16_t* label   () const                       { return u"tag"; }
};


/* A class with virtual functions. A type of Ada is derived from it, and overrides what takes and returns a string of
   wide characters: C++ calls its functions, and so do the forms. */

class Herald
{
public:
  Herald ()            {}
  virtual ~Herald ()   {}

  virtual const wchar_t*  motto    () const                       { return L"heard"; }
  virtual int             weigh    (const wchar_t* words) const   { return text_length (words); }
  virtual const char32_t* seal     () const                       { return U"plain"; }

  int                     announce (const wchar_t* words) const   { return 10 * weigh (words); }
  const wchar_t*          repeat   (const wchar_t* words) const   { return text_kept (words); }

  static const wchar_t*   kind     ()                             { return L"herald"; }
};

inline const wchar_t*  motto_of (const Herald* the_herald)                         { return the_herald->motto (); }
inline int             weighed  (const Herald* the_herald, const wchar_t* words)   { return the_herald->weigh (words); }
inline const char32_t* seal_of  (const Herald* the_herald)                         { return the_herald->seal (); }

#endif
