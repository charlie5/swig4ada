#ifndef TEXT_SETTERS_H
#define TEXT_SETTERS_H

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#include <string>
#include <string_view>
#include <type_traits>

/* The variables and the members which hold the characters of a string themselves: an array of characters, and a
   string of C++. With '-thicken' each is set to a string of Ada by a procedure 'set_<name>': one of the package
   'Text', beside the function which reads it, for a variable and for a member which is a component of the record
   of its class; and one beside the function which reaches it, for a member which the record has no component for.
   A pointer to characters and a view hold none of their own, and a constant is none to set: each is read, and has
   no such procedure. */

typedef char          name_t      [8];
typedef wchar_t       wide_name_t [6];
typedef char16_t      unit_t;
typedef std::string   label_t;
typedef const char    fixed_name_t [8];


/* The blocks which C++ allocates are counted, so that a string which is assigned to is seen to free what it held. */

#ifndef SWIG

inline long& blocks ()   { static long the_Count = 0;   return the_Count; }

void* operator new       (std::size_t size)                   { void* p = std::malloc (size ? size : 1);   if (!p) throw std::bad_alloc ();   blocks () += 1;   return p; }
void* operator new []    (std::size_t size)                   { return operator new (size); }
void  operator delete    (void* p) noexcept                   { if (p) blocks () -= 1;   std::free (p); }
void  operator delete [] (void* p) noexcept                   { operator delete (p); }
void  operator delete    (void* p, std::size_t) noexcept      { operator delete (p); }
void  operator delete [] (void* p, std::size_t) noexcept      { operator delete (p); }

#endif

inline int live_blocks ()   { return (int) blocks (); }


/* Variables which are arrays of characters, of each kind of character, of a typedef of the array and of a typedef
   of the character; strings of C++ of each kind; and one of each in a namespace. */

char            code [8]       = "C1";
name_t          nickname       = "nick";
wchar_t         wide_code [4]  = L"w1";
char16_t        code_16 [4]    = u"u1";
char32_t        code_32 [4]    = U"U1";
unit_t          units [6]      = u"units";

std::string     label          = "a label";
std::wstring    wide_label     = L"a wide label";
std::u16string  label_16       = u"sixteen";
std::u32string  label_32       = U"thirty-two";
label_t         typed_label    = "of a typedef";

namespace lib
{
  char          inner [8]      = "inner";
  std::string   inner_label    = "an inner label";
}


/* A variable of the name which the procedure of another would have: that procedure is prefixed. */

char            mark [4]       = "m";
char            set_mark [8]   = "sm";


/* What is read and not set: pointers, a view, variables which the interface marks '%immutable', constants whose
   values the interface is not shown, as written and through a typedef, and an array of no known length. */

const char*        title       = "a title";
char*              buffer      = nullptr;
const wchar_t*     wide_title  = L"a wide title";
std::string_view   viewed      = "viewed";
char               locked [8]  = "locked";
std::string        kept        = "kept";

extern const char  fixed [8];
extern fixed_name_t typed_fixed;
extern char        version [];

#ifndef SWIG
const char    fixed [8]   = "fixed";
fixed_name_t  typed_fixed = "typed";
char          version []  = "1.2.3";
#endif


/* What C++ has of an array or of a string, shown as a string of C++: each element of an array to its end, and each
   character of a string as they are counted; a nul as a dot, and a character above 127 by its number, in brackets
   ('K9......', 'w<20AC>..'). */

#ifndef SWIG

template <typename Character>
std::string shown (const Character* the_First, std::size_t the_Length)
{
  std::string the_Text;

  for (std::size_t i = 0;  i < the_Length;  i++)
  {
    const unsigned long the_Number = (unsigned long) (typename std::make_unsigned <Character>::type) the_First [i];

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

template <typename Character, std::size_t Length>
std::string shown (const Character (&the_Array) [Length])               { return shown (the_Array, Length); }

template <typename Character>
std::string shown (const std::basic_string <Character>& the_String)     { return shown (the_String.data (), the_String.size ()); }

#endif


/* What C++ has of each variable. */

inline std::string  code_now      ()   { return shown (code); }
inline std::string  nickname_now  ()   { return shown (nickname); }
inline std::string  wide_code_now ()   { return shown (wide_code); }
inline std::string  code_16_now   ()   { return shown (code_16); }
inline std::string  code_32_now   ()   { return shown (code_32); }
inline std::string  units_now     ()   { return shown (units); }
inline std::string  inner_now     ()   { return shown (lib::inner); }
inline std::string  mark_now      ()   { return shown (mark); }
inline std::string  set_mark_now  ()   { return shown (set_mark); }

inline std::string  label_now       ()   { return shown (label); }
inline std::string  wide_label_now  ()   { return shown (wide_label); }
inline std::string  label_16_now    ()   { return shown (label_16); }
inline std::string  label_32_now    ()   { return shown (label_32); }
inline std::string  typed_label_now ()   { return shown (typed_label); }
inline std::string  inner_label_now ()   { return shown (lib::inner_label); }


/* A structure with members of each kind. C++ constructs it, as it holds strings of C++. An array which its string
   may fill is followed by a character which is no nul: a procedure which wrote on would change it. */

struct Person
{
  char               code [8]       = "A1";
  char               full [4]       = {'f', 'u', 'l', 'l'};
  char               after          = 'X';
  name_t             nickname       = "annie";
  wchar_t            wide_code [4]  = L"W1";
  wchar_t            wide_after     = L'X';
  char16_t           code_16 [4]    = u"u1";
  char16_t           after_16       = u'X';
  char32_t           code_32 [4]    = U"U1";
  char32_t           after_32       = U'X';
  unit_t             units [6]      = u"units";
  wide_name_t        wide_nick      = L"wnick";

  std::string        label          = "a label";
  label_t            typed_label    = "a label of a typedef";
  std::wstring       wide_label     = L"a wide label";
  std::u16string     label_16       = u"sixteen";
  std::u32string     label_32       = U"thirty-two";

  /* What is read and not set. */

  const char*        name           = "ann";
  std::string_view   view           = "a view";
  const char         fixed_code [4] = {'f', 'i', 'x', 0};
  fixed_name_t       fixed_nick     = "fixed";
  const std::string  fixed_label    = "a fixed label";
  char               locked [8]     = "locked";

  static char         shared [8];           /* A static member is a variable of the package of its class. */
  static std::string  motto;
  static const char   fixed_shared [8];
};

#ifndef SWIG
char         Person::shared [8]       = "shared";
std::string  Person::motto            = "festina lente";
const char   Person::fixed_shared [8] = "fixed";
#endif

inline std::string  code_of        (const Person& the_Person)   { return shown (the_Person.code); }
inline std::string  full_of        (const Person& the_Person)   { return shown (the_Person.full); }
inline std::string  nickname_of    (const Person& the_Person)   { return shown (the_Person.nickname); }
inline std::string  wide_code_of   (const Person& the_Person)   { return shown (the_Person.wide_code); }
inline std::string  code_16_of     (const Person& the_Person)   { return shown (the_Person.code_16); }
inline std::string  code_32_of     (const Person& the_Person)   { return shown (the_Person.code_32); }
inline std::string  units_of       (const Person& the_Person)   { return shown (the_Person.units); }
inline std::string  wide_nick_of   (const Person& the_Person)   { return shown (the_Person.wide_nick); }
inline std::string  label_of       (const Person& the_Person)   { return shown (the_Person.label); }
inline std::string  typed_label_of (const Person& the_Person)   { return shown (the_Person.typed_label); }
inline std::string  wide_label_of  (const Person& the_Person)   { return shown (the_Person.wide_label); }
inline std::string  label_16_of    (const Person& the_Person)   { return shown (the_Person.label_16); }
inline std::string  label_32_of    (const Person& the_Person)   { return shown (the_Person.label_32); }

inline bool afters_are_kept (const Person& the_Person)
{
  return    the_Person.after    ==  'X'   &&   the_Person.wide_after == L'X'
         && the_Person.after_16 == u'X'   &&   the_Person.after_32   == U'X';
}

inline std::string  shared_now ()   { return shown (Person::shared); }
inline std::string  motto_now  ()   { return shown (Person::motto); }


/* A structure of C, which Ada makes. */

struct Plain
{
  char     code [8];
  wchar_t  wide_code [4];
  int      number;
};

inline std::string  plain_code_of (const Plain& the_Plain)   { return shown (the_Plain.code); }


/* A class with virtual functions, whose type is tagged: its procedures take an object of the class or of one which
   is derived from it, in C++ or in Ada. */

class Named
{
public:
  Named () {}
  virtual ~Named () {}

  virtual int weight () const { return 1; }

  char         code [4] = "N1";
  std::string  label    = "its label";
};

inline std::string  named_code_of  (const Named& the_Named)   { return shown (the_Named.code); }
inline std::string  named_label_of (const Named& the_Named)   { return shown (the_Named.label); }


/* A class which is derived from it. Its record has no component for what it adds, which functions of the wrapper
   reach: the procedure which sets each is beside its function, and none is in 'Text'. */

class Pupil : public Named
{
public:
  Pupil () {}

  virtual int weight () const { return 2; }

  char         grade [4] = "g1";
  std::string  motto     = "a motto";
};

inline std::string  grade_of       (const Pupil& the_Pupil)   { return shown (the_Pupil.grade); }
inline std::string  pupil_motto_of (const Pupil& the_Pupil)   { return shown (the_Pupil.motto); }


/* A union, and a structure with a part which has no name. */

union Either
{
  char    code [8];
  long    number;
};

struct Outer
{
  int kind = 0;

  struct { char inner [8] = "inner"; } part;
};

inline std::string  either_code_of (const Either& the_Either)   { return shown (the_Either.code); }
inline std::string  inner_of       (const Outer&  the_Outer)    { return shown (the_Outer.part.inner); }


/* A structure which is packed: its arrays of wide characters are not where their types are aligned, and each is of
   a type of its own in the record. */

#pragma pack (push, 1)

struct Packed
{
  char      kind      = 'k';
  char      code [5]  = "P1";
  wchar_t   wide [3]  = {L'w', L'i', L'd'};
  char16_t  units [2] = {u'u', 0};
  long      count     = 7;
};

#pragma pack (pop)

inline std::string  packed_code_of  (const Packed& the_Packed)   { return shown (the_Packed.code); }
inline std::string  packed_wide_of  (const Packed& the_Packed)   { wchar_t  the_Copy [3];   std::memcpy (the_Copy, &the_Packed.wide,  sizeof the_Copy);   return shown (the_Copy); }
inline std::string  packed_units_of (const Packed& the_Packed)   { char16_t the_Copy [2];   std::memcpy (the_Copy, &the_Packed.units, sizeof the_Copy);   return shown (the_Copy); }
inline long            packed_count_of (const Packed& the_Packed)   { return the_Packed.count; }


/* A class which C++ alone makes, as the interface does not show its base: each member is reached by a function
   which returns a pointer to it, or to the first of its elements, and is set by a procedure beside that function. */

#ifndef SWIG
struct Unshown   { double weights [3] = {1.0, 2.0, 3.0}; };
#endif

struct Sealed : Unshown
{
  char               code [8]       = "S1";
  char               full [4]       = {'f', 'u', 'l', 'l'};
  char               after          = 'X';
  name_t             nickname       = "nick";
  wchar_t            wide_code [4]  = L"W1";
  wchar_t            wide_after     = L'X';
  char16_t           code_16 [4]    = u"u1";
  char16_t           after_16       = u'X';
  char32_t           code_32 [4]    = U"U1";
  char32_t           after_32       = U'X';
  unit_t             units [6]      = u"units";
  wide_name_t        wide_nick      = L"wnick";

  std::string        label          = "a label";
  label_t            typed_label    = "a label of a typedef";
  std::wstring       wide_label     = L"a wide label";
  std::u16string     label_16       = u"sixteen";
  std::u32string     label_32       = U"thirty-two";

  /* What is read and not set, and what holds no one string. */

  const char*        name           = "sealed";
  std::string_view   view           = "a view";
  const char         fixed_code [4] = {'f', 'i', 'x', 0};
  const std::string  fixed_label    = "a fixed label";
  char               locked [8]     = "locked";
  char               grid [2][4]    = {"ab", "cd"};

  /* A member whose procedure cannot have its name, which a function of the class has: it is prefixed. */

  char               tag [4]        = "t1";

  void set_tag (int the_Number)   { number = the_Number; }

  int                number         = 0;
};

inline std::string  sealed_code_of        (const Sealed* the_Sealed)   { return shown (the_Sealed->code); }
inline std::string  sealed_full_of        (const Sealed* the_Sealed)   { return shown (the_Sealed->full); }
inline std::string  sealed_nickname_of    (const Sealed* the_Sealed)   { return shown (the_Sealed->nickname); }
inline std::string  sealed_wide_code_of   (const Sealed* the_Sealed)   { return shown (the_Sealed->wide_code); }
inline std::string  sealed_code_16_of     (const Sealed* the_Sealed)   { return shown (the_Sealed->code_16); }
inline std::string  sealed_code_32_of     (const Sealed* the_Sealed)   { return shown (the_Sealed->code_32); }
inline std::string  sealed_units_of       (const Sealed* the_Sealed)   { return shown (the_Sealed->units); }
inline std::string  sealed_wide_nick_of   (const Sealed* the_Sealed)   { return shown (the_Sealed->wide_nick); }
inline std::string  sealed_tag_of         (const Sealed* the_Sealed)   { return shown (the_Sealed->tag); }
inline std::string  sealed_label_of       (const Sealed* the_Sealed)   { return shown (the_Sealed->label); }
inline std::string  sealed_typed_label_of (const Sealed* the_Sealed)   { return shown (the_Sealed->typed_label); }
inline std::string  sealed_wide_label_of  (const Sealed* the_Sealed)   { return shown (the_Sealed->wide_label); }
inline std::string  sealed_label_16_of    (const Sealed* the_Sealed)   { return shown (the_Sealed->label_16); }
inline std::string  sealed_label_32_of    (const Sealed* the_Sealed)   { return shown (the_Sealed->label_32); }

inline bool sealed_afters_are_kept (const Sealed* the_Sealed)
{
  return    the_Sealed->after    ==  'X'   &&   the_Sealed->wide_after == L'X'
         && the_Sealed->after_16 == u'X'   &&   the_Sealed->after_32   == U'X';
}

inline long hidden_Sum (const Sealed* the_Sealed)   { return (long) (the_Sealed->weights [0] + the_Sealed->weights [1] + the_Sealed->weights [2]); }


/* A class with members which are private. Each is a component of its record, as the record must be laid out, and is no
   part of what the class offers: it has no function and no procedure in 'Text', as what it holds follows rules which
   the class alone knows (the array 'pin' has no nul, and 'pass_key' points to characters which are counted). What is
   protected is offered to a class which is derived from this one, and has both. */

class Guarded
{
public:
  Guarded () {}

  char         heading [8] = "shown";

  std::string  heading_now  () const   { return shown (heading);  }
  std::string  stamp_now    () const   { return shown (stamp);    }
  std::string  pin_now      () const   { return shown (pin);      }
  std::string  secret_now   () const   { return shown (secret);   }
  std::string  wide_pin_now () const   { return shown (wide_pin); }

protected:
  char         stamp [4]    = "s1";

private:
  const char*  pass_key     = "a key, of which three characters are meant";
  int          pass_count   = 3;
  char         pin [4]      = {'1', '2', '3', '4'};
  std::string  secret       = "a secret";
  wchar_t      wide_pin [4] = L"w1";
};

#endif
