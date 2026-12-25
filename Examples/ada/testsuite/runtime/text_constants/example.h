#ifndef TEXT_CONSTANTS_H
#define TEXT_CONSTANTS_H

#include <cstddef>


/* Macros which are strings of 'char': each is a pointer to its characters, and a 'String' of the same bytes. */

#define GREETING     "hello"
#define EMPTY        ""
#define QUOTED       "say \"hi\""
#define quoted       "a name which differs by its case alone"
#define TABBED       "a\tb"
#define LINES        "one\ntwo\n"
#define ONE_TAB      "\t"
#define BYTES        "caf\xc3\xa9"
#define UNIVERSAL    "caf\u00e9"
#define HEX          "\x41\x7f\xff"
#define JOINED       "one" " two"
#define OTHER        GREETING
#define RAW          R"(raw "quoted" \n)"
#define WITH_NUL     "ab\0cd"
#define ENTRY        "a reserved word of Ada"
#define LONG_ONE     "0123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789" \
                     "0123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789" \
                     "0123456789012345678901234567890123456789012345678901234567890123456789012345678901234567890123456789"


/* Macros which are strings of wide characters: one of 'wchar_t' and one of 'char16_t' are each a 'Wide_String', and
   one of 'char32_t' is a 'Wide_Wide_String'. A 'wchar_t' beyond 16 bits is one which a 'Wide_String' cannot hold, and
   'WIDE_SMILE' has no string of Ada, with a warning. */

#define WIDE         L"wide"
#define WIDE_EMPTY   L""
#define WIDE_EURO    L"\u20ac uro"
#define WIDE_HEX     L"\x20ac"
#define WIDE_LATIN   L"caf\u00e9"
#define WIDE_SMILE   L"\U0001F600"
#define UTF_16       u"sixteen"
#define UTF_16_PAIR  u"\U0001F600!"
#define UTF_32       U"thirty \U0001F600"


/* Constants which are pointers to the characters of a string literal, and those which are null. */

const char*     const MOTTO        = "festina lente";
constexpr const char* built        = "constexpr";
const char*     const NOTHING      = nullptr;
const wchar_t*  const WIDE_MOTTO   = L"wide motto";
const wchar_t*  const WIDE_NOTHING = nullptr;
const char16_t* const MOTTO_16     = u"motto of UTF-16";
const char32_t* const MOTTO_32     = U"motto of UTF-32";
const char32_t* const NOTHING_32   = nullptr;

typedef const char* text_t;
const text_t          typed        = "of a typedef";

namespace lib
{
  const char* const inner = "in a namespace";
}


/* Arrays of characters whose value is a string. */

const char     banner     []   = "banner";
const char     roomy      [16] = "roomy";
const wchar_t  wide_banner []  = L"wide \u20ac";
const char16_t banner_16  []   = u"\U0001F600!";
const char32_t banner_32  []   = U"\U0001F600!";

typedef char name_t [12];
const name_t   nickname        = "nickname";


/* What is no constant string: a pointer which may come to point elsewhere, an array of numbers and a pointer to
   pointers. None is in 'Text'. */

const char*              title       = "a variable";
const signed char        numbers []  = {1, 2, 3};
const char**       const no_strings  = nullptr;


/* The constants of classes: each package has a 'Text' of its own. */

struct Tag
{
  static constexpr const char*    label      = "a label";
  static constexpr const wchar_t* wide_label = L"a wide label";
  static constexpr char           code []    = "code";

  int number;
};


/* A class whose constructor takes a string has its form in 'Forge', beside 'Text'. */

struct Named
{
  Named (const char* name) : length (0)   { while (name [length])  ++length; }

  static constexpr const char* kind = "named";

  int length;
};


/* Where the name is taken, the package is 'the_Text': by a function of the class and by a constant. (The module which
   this one imports has a class of the name.) */

struct Marked
{
  const char* text () const   { return "a function of the name"; }

  static constexpr const char* mark = "marked";

  int number;
};

struct Titled
{
  static constexpr const char* TEXT = "a constant of the name";

  int number;
};

/* The constant of an instance of a template, and of a class which C++ alone makes. */

template <class T>
struct Box
{
  static constexpr const char* kind = "box";

  T held;
};

#ifndef SWIG
struct Unshown   { double weights [3]; };
#endif

struct Sealed : Unshown
{
  static constexpr const char* seal = "sealed";

  int number;
};


/* What the compiler has of each string, by its number: the tester holds each string of Ada against it. */

inline const char* compiled (int number)
{
  static const char* const all [] =
  {
    GREETING,          /*  0 */
    EMPTY,             /*  1 */
    QUOTED,            /*  2 */
    quoted,            /*  3 */
    TABBED,            /*  4 */
    LINES,             /*  5 */
    ONE_TAB,           /*  6 */
    BYTES,             /*  7 */
    UNIVERSAL,         /*  8 */
    HEX,               /*  9 */
    JOINED,            /* 10 */
    OTHER,             /* 11 */
    RAW,               /* 12 */
    WITH_NUL,          /* 13 */
    ENTRY,             /* 14 */
    LONG_ONE,          /* 15 */
    MOTTO,             /* 16 */
    built,             /* 17 */
    typed,             /* 18 */
    lib::inner,        /* 19 */
    banner,            /* 20 */
    roomy,             /* 21 */
    nickname,          /* 22 */
    Tag::label,        /* 23 */
    Tag::code,         /* 24 */
    Named::kind,       /* 25 */
    Marked::mark,      /* 26 */
    Titled::TEXT,      /* 27 */
    Box<int>::kind,    /* 28 */
    Sealed::seal       /* 29 */
  };

  return all [number];
}

inline const wchar_t* compiled_wide (int number)
{
  static const wchar_t* const all [] =
  {
    WIDE,              /* 0 */
    WIDE_EMPTY,        /* 1 */
    WIDE_EURO,         /* 2 */
    WIDE_HEX,          /* 3 */
    WIDE_LATIN,        /* 4 */
    WIDE_MOTTO,        /* 5 */
    wide_banner,       /* 6 */
    Tag::wide_label    /* 7 */
  };

  return all [number];
}

inline const char16_t* compiled_16 (int number)
{
  static const char16_t* const all [] =
  {
    UTF_16,            /* 0 */
    UTF_16_PAIR,       /* 1 */
    MOTTO_16,          /* 2 */
    banner_16          /* 3 */
  };

  return all [number];
}

inline const char32_t* compiled_32 (int number)
{
  static const char32_t* const all [] =
  {
    UTF_32,            /* 0 */
    MOTTO_32,          /* 1 */
    banner_32          /* 2 */
  };

  return all [number];
}


/* How many characters the compiler has of 'WIDE_SMILE', and the first of them. */

inline int smile_length ()   { int Count = 0;   while (WIDE_SMILE [Count])  ++Count;   return Count; }
inline int smile_first  ()   { return (int) WIDE_SMILE [0]; }

#endif
