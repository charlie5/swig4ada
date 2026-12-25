/* The members of a class which C++ alone makes, each reached by a function of the wrapper which returns a pointer
   to it: with '-thicken' the function of a member which holds a string has a form which returns that string, as
   one of Ada. */

#include <string>
#include <string_view>

typedef const char*     text_t;
typedef const wchar_t*  wide_text_t;
typedef char            name_t      [8];
typedef wchar_t         wide_name_t [6];
typedef char16_t        unit_t;
typedef std::string     label_t;

/* The interface does not show the base of the class, so the layout of the class is not known. */

#ifndef SWIG
struct Unshown   { double weights [3] = {1.0, 2.0, 3.0}; };
#endif

struct Sealed : Unshown
{
  /* Pointers to the characters of a string of C. */

  const char*       name        = "sealed";
  char*             nick        = nullptr;
  text_t            typed       = "of a typedef";
  const char* const fixed       = "fixed";
  const wchar_t*    wide_name   = L"wide \u20AC";
  const char16_t*   name_16     = u"sixteen \U0001F600";
  const char32_t*   name_32     = U"thirty-two \U0001F600";
  wide_text_t       wide_typed  = L"wide, of a typedef";
  const wchar_t*    wide_null   = nullptr;

  /* Arrays of characters. Each of those which their string fills is followed by a character which is no nul: a
     form which read on to a nul would give it. */

  char              code [8]      = "C1";
  char              full [4]      = {'f', 'u', 'l', 'l'};
  char              after         = 'X';
  name_t            nickname      = "nick";
  name_t            full_nickname = {'n', 'i', 'c', 'k', 'n', 'a', 'm', 'e'};
  char              after_it      = 'Y';
  wchar_t           wide_code [4] = {L'w', L'i', L'd', L'e'};
  wchar_t           wide_after    = L'X';
  char16_t          code_16 [6]   = u"u16";
  char32_t          code_32 [6]   = U"u32";
  unit_t            units [4]     = {u'u', u'n', u'i', u't'};
  unit_t            unit_after    = u'X';
  wide_name_t       wide_nick     = L"wnick";

  /* What holds no one string, whose function has no form. */

  char              grid [2][4]   = {"ab", "cd"};
  const char*       aliases [2]   = {"one", "two"};
  signed char       bytes [4]     = {1, 2, 3, 4};
  std::string*      other         = nullptr;
  int               age           = 7;

  /* Strings of C++, and a view, whose characters are counted: a nul is one of them. */

  std::string       label         = "a label";
  label_t           typed_label   = "a label of a typedef";
  std::wstring      wide_label    = L"a wide label \u20AC";
  std::string_view  view          = std::string_view ("a view\0of twelve", 16);

  /* Members whose names the package of the class has for its types: the function of each is prefixed, and so is
     its form. */

  char              Item [4]      = "it";
  const char*       Pointer       = "pointed to";

  /* The members of a union with no name are those of the class. */

  union
  {
    const char*     in_union      = "in the union";
    long            number;
  };
};

/* What C++ does to an object, which the forms then read. */

inline void rename (Sealed* the_Sealed)
{
  static char the_Nick [] = "a nick";

  the_Sealed->name        = "renamed";
  the_Sealed->nick        = the_Nick;
  the_Sealed->typed       = nullptr;
  the_Sealed->wide_name   = L"";
  the_Sealed->wide_null   = L"no longer null";
  the_Sealed->code [0]    = 'D';
  the_Sealed->full [0]    = 0;
  the_Sealed->units [2]   = 0;
  the_Sealed->label       = "a label which is far too long to be held within the object of its string";
  the_Sealed->wide_label  = L"";
  the_Sealed->view        = std::string_view ();
  the_Sealed->in_union    = nullptr;
}

inline void widen (Sealed* the_Sealed)
{
  the_Sealed->wide_code [1] = (wchar_t) 0x1F600;     /* A character which a 'Wide_String' cannot hold. */
}

inline char after_full  (const Sealed* the_Sealed)   { return the_Sealed->after; }
inline long hidden_Sum  (const Sealed* the_Sealed)   { return (long) (the_Sealed->weights [0] + the_Sealed->weights [1] + the_Sealed->weights [2]); }
