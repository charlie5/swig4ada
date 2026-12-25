#ifndef TEXT_READERS_H
#define TEXT_READERS_H

#include <cstring>
#include <cwchar>
#include <string>
#include <string_view>

/* Variables and members which hold a string. Each is read as a string of Ada by a function of its name, in the
   package 'Text' within the package which declares it: the variable or the member itself is as it is without the
   option. */

typedef const char*  text_t;
typedef char         name_t [16];
typedef std::string  label_t;
typedef char         byte_t;
typedef char16_t     unit_t;


/* Variables which are pointers to the characters of a string of C. */

const char*      title       = "a title";
char*            buffer      = nullptr;                     /* Null: the string of no characters. */
const wchar_t*   wide_title  = L"wide \u20AC";
const char16_t*  title_16    = u"sixteen \U0001F600";       /* A surrogate pair. */
const char32_t*  title_32    = U"thirty-two \U0001F600";
const wchar_t*   wide_null   = nullptr;
const wchar_t*   beyond      = L"\U0001F600";               /* No 'Wide_String' holds it. */
text_t           typed       = "of a typedef";
const char* volatile shifting = "volatile";

namespace lib { const char* inner = "in a namespace"; }


/* A constant whose value is no literal, which Ada imports. */

inline const char* pick () { return "picked"; }

const char* const made = pick ();


/* Arrays of characters: one which is longer than its string, one which its string fills, with no nul, one with
   bytes above 127, one of a typedef, one whose length is not shown, and two of a typedef of their character, each
   an array type of the module. */

char      name_buffer [16] = "buffer";
char      full [4]         = {'f', 'u', 'l', 'l'};
char      bytes [8]        = "\xE2\x82\xAC";
name_t    nickname         = "nick";
wchar_t   wide_buffer [8]  = L"wide";
wchar_t   wide_full [2]    = {L'h', L'i'};
wchar_t   wide_beyond [4]  = L"\U0001F600";
char16_t  units [8]        = u"units";
char32_t  points [12]      = U"points \U0001F600";

byte_t    word [8]         = "word";
unit_t    typed_units [4]  = {u'u', u'n', u'i', u't'};

extern const char version [];

#ifndef SWIG
const char version [] = "1.2.3";
#endif


/* Strings of C++. */

std::string       greeting      = "hello";
std::wstring      wide_greeting = L"wide hello";
std::string_view  viewed        = "viewed";
label_t           labelled      = "of a typedef of a string";


/* What holds no string: a number, an array of pointers, an array of numbers, an array of two dimensions and a
   pointer to a string of C++. */

int            count       = 3;
const char*    names [2]   = {"a", "b"};
unsigned char  raw [4]     = {1, 2, 3, 4};
char           grid [2][4] = {"ab", "cd"};
std::string*   pointed     = &greeting;


/* Each is changed, so that what is read is seen to be what the variable holds then. */

inline void change ()
{
  static char the_buffer [] = "a buffer";

  title      = "another title";
  buffer     = the_buffer;
  wide_title = L"another wide title";
  title_32   = nullptr;

  std::strcpy (name_buffer, "changed");
  std::memcpy (full, "FULL", 4);
  std::wcscpy (wide_buffer, L"changed");

  greeting      = "a changed greeting, which is longer than the string which it was";
  wide_greeting = L"a changed wide greeting";
  viewed        = std::string_view ("a view with\0a nul", 17);
}


/* A structure with members of each kind. C++ constructs it, as it holds strings of C++. */

struct Person
{
  const char*       name          = "ann";
  char*             nick          = nullptr;
  const wchar_t*    wide_name     = L"wide ann";
  const char32_t*   name_32       = U"ann \U0001F600";
  text_t            typed         = "ann, of a typedef";
  char              code [8]      = "A1";
  char              full [4]      = {'f', 'u', 'l', 'l'};
  name_t            nickname      = "annie";
  wchar_t           wide_code [4] = L"W1";
  char16_t          units [4]     = {u'u', u'n', u'i', u't'};
  unit_t            typed_units [8] = u"typed";
  std::string       label         = "a label";
  std::wstring      wide_label    = L"a wide label";
  std::string_view  view          = "a view";
  label_t           labelled      = "ann, labelled";

  const char*       aliases [2]   = {"a", "b"};       /* These hold no string. */
  std::string*      other         = nullptr;
  int               age           = 33;

  static const char* kind;                             /* A static member is a variable of the package of its class. */
  static std::string motto;
};

#ifndef SWIG
const char* Person::kind  = "a person";
std::string Person::motto = "festina lente";
#endif

inline void rename (Person* the_Person)
{
  static char the_nick [] = "annie";

  the_Person->name  = "bob";
  the_Person->nick  = the_nick;
  the_Person->label = "another label";

  std::memcpy (the_Person->code, "B2345678", 8);      /* It fills its array. */
}


/* A structure of C, which Ada makes. */

struct Plain
{
  const char*  name;
  char         code [8];
  int          number;
};


/* A class with virtual functions, whose type is tagged: its functions take an object of the class or of one which
   is derived from it, in C++ or in Ada. */

class Named
{
public:
  Named () {}
  virtual ~Named () {}

  virtual int weight () const { return 1; }

  const char*  name     = "a named one";
  std::string  label    = "its label";
  char         code [4] = "N1";
};


/* A class which is derived from it. Its record has no component for what it adds, which functions of the wrapper
   reach: each has its form beside it, as any function has, and none in 'Text'. */

class Pupil : public Named
{
public:
  Pupil () {}

  virtual int weight () const { return 2; }

  const char*  school = "a school";
  std::string  motto  = "a motto";
};


/* A union, and a structure with a part which has no name. */

union Either
{
  const char*  line;
  char         code [8];
  int          number;
};

struct Outer
{
  const char* name = "outer";

  struct { const char* inner = "inner"; } part;
};


/* A structure which is packed: its pointers and its arrays of wide characters are not where their types are
   aligned, and each such array is of a type of its own in the record. */

#pragma pack (push, 1)

struct Packed
{
  char            kind      = 'k';
  const char*     name      = "packed";
  const wchar_t*  wide_name = L"wide packed";
  char            code [5]  = "P1";
  wchar_t         wide [3]  = {L'w', L'i', L'd'};
  char16_t        units [2] = {u'u', 0};
  long            count     = 7;
};

#pragma pack (pop)


/* Members whose functions cannot have their names: one which differs by its case alone from a constant of the
   class, which 'Text' has as a constant; one of the name of the package of strings; and one of the name of a
   package which a spec names by. Each is prefixed. */

struct Clashing
{
  static constexpr const char* KIND = "a constant";

  const char*  kind = "a member";
  const char*  text = "its text";
  const char*  swig = "of the name of a package";
};

#endif
