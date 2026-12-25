#ifndef TEXT_DERIVED_H
#define TEXT_DERIVED_H

#include <array>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <new>
#include <string>
#include <string_view>
#include <type_traits>

/* The members which a class adds to its base, where its type of Ada is a type extension: its record has no
   component for one, and the core gives each a function which reads it and one which sets it. So it is with a
   member which a smart pointer reaches, of the class which it points to. With '-thicken' the string which such a
   member holds is read and set from the member, as that of a component is: the form of the function which reads an
   array reads as many elements as the array has, and a member which holds its characters itself is set by a
   procedure 'set_<name>' which takes the string as 'to', in place of a form of the core's function, which would cut
   a longer string and read beyond a shorter one. */

typedef char          name_t      [8];
typedef wchar_t       wide_name_t [6];
typedef char16_t      unit_t;
typedef std::string   label_t;
typedef int           triple_t    [3];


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

template <typename Character, std::size_t Length>
std::string shown (const std::array <Character, Length>& the_Array)     { return shown (the_Array.data (), Length); }

template <typename Character>
std::string shown (const std::basic_string <Character>& the_String)     { return shown (the_String.data (), the_String.size ()); }

#endif


/* A class with virtual functions, whose record has a component for each of its members. */

class Named
{
public:
  Named () {}
  virtual ~Named () {}

  virtual int weight () const { return 1; }

  char  code [4] = "N1";
};


/* A class which is derived from it. Each array which a string may fill is followed by a character which is no nul:
   a form which read on would give it, and a procedure which wrote on would change it. */

class Pupil : public Named
{
public:
  Pupil () {}

  virtual int weight () const { return 2; }

  char                  grade [4]          = "g1";
  char                  full [4]           = {'f', 'u', 'l', 'l'};
  char                  after              = 'X';
  name_t                nickname           = "nick";
  name_t                full_nickname      = {'n', 'i', 'c', 'k', 'n', 'a', 'm', 'e'};
  char                  after_nickname     = 'X';
  wchar_t               wide [4]           = L"w1";
  wchar_t               full_wide [4]      = {L'w', L'i', L'd', L'e'};
  wchar_t               after_wide         = L'X';
  char16_t              code_16 [4]        = u"u1";
  char32_t              code_32 [4]        = U"U1";
  unit_t                units [4]          = {u'u', u'n', u'i', u't'};
  unit_t                after_units        = u'X';
  wide_name_t           wide_nick          = L"wnick";
  std::array <char, 8>  boxed              = {'b', 'o', 'x'};

  std::string           motto              = "a motto";
  label_t               label              = "a label of a typedef";
  std::wstring          wide_motto         = L"a wide motto";
  std::u16string        motto_16           = u"sixteen";
  std::u32string        motto_32           = U"thirty-two";

  /* What is read and not set. */

  std::string_view      view               = "a view";
  const char            fixed [4]          = {'f', 'i', 'x', 0};
  char                  locked [4]         = "loc";
  std::string           kept               = "kept";

  /* A pointer to characters holds none of its own: it is read and set by the forms of its functions, which take and
     return the pointer itself. */

  const char*           school             = "a school";

  /* What holds no one string: neither function of any of them has a form. */

  char                  grid [2][4]        = {"ab", "cd"};
  char                  letter             = 'l';
  triple_t              triple             = {4, 5, 6};
  int                   number             = 5;
};

inline std::string  grade_of         (const Pupil& the_Pupil)   { return shown (the_Pupil.grade); }
inline std::string  full_of          (const Pupil& the_Pupil)   { return shown (the_Pupil.full); }
inline std::string  nickname_of      (const Pupil& the_Pupil)   { return shown (the_Pupil.nickname); }
inline std::string  full_nickname_of (const Pupil& the_Pupil)   { return shown (the_Pupil.full_nickname); }
inline std::string  wide_of          (const Pupil& the_Pupil)   { return shown (the_Pupil.wide); }
inline std::string  full_wide_of     (const Pupil& the_Pupil)   { return shown (the_Pupil.full_wide); }
inline std::string  code_16_of       (const Pupil& the_Pupil)   { return shown (the_Pupil.code_16); }
inline std::string  code_32_of       (const Pupil& the_Pupil)   { return shown (the_Pupil.code_32); }
inline std::string  units_of         (const Pupil& the_Pupil)   { return shown (the_Pupil.units); }
inline std::string  wide_nick_of     (const Pupil& the_Pupil)   { return shown (the_Pupil.wide_nick); }
inline std::string  boxed_of         (const Pupil& the_Pupil)   { return shown (the_Pupil.boxed); }
inline std::string  motto_of         (const Pupil& the_Pupil)   { return shown (the_Pupil.motto); }
inline std::string  label_of         (const Pupil& the_Pupil)   { return shown (the_Pupil.label); }
inline std::string  wide_motto_of    (const Pupil& the_Pupil)   { return shown (the_Pupil.wide_motto); }
inline std::string  motto_16_of      (const Pupil& the_Pupil)   { return shown (the_Pupil.motto_16); }
inline std::string  motto_32_of      (const Pupil& the_Pupil)   { return shown (the_Pupil.motto_32); }

inline bool afters_are_kept (const Pupil& the_Pupil)
{
  return    the_Pupil.after      ==  'X'   &&   the_Pupil.after_nickname ==  'X'
         && the_Pupil.after_wide == L'X'   &&   the_Pupil.after_units    == u'X';
}

inline void fill_the_grade (Pupil& the_Pupil)   { std::memcpy (the_Pupil.grade, "FULL", 4); }     /* With no nul. */


/* A class which is derived from that one: it adds members of its own, and has those of its base by the functions
   of that class, which take an object of any class that is derived from it. */

class Graduate : public Pupil
{
public:
  Graduate () {}

  virtual int weight () const { return 3; }

  char         thesis [8] = "thesis";
  std::string  title      = "a title";
};

inline std::string  thesis_of (const Graduate& the_Graduate)   { return shown (the_Graduate.thesis); }
inline std::string  title_of  (const Graduate& the_Graduate)   { return shown (the_Graduate.title); }


/* A class which has a function of the name which the procedure that sets its member would have: the procedure is
   prefixed. */

class Marked : public Named
{
public:
  Marked () {}

  void set_mark (int the_Number)   { number = the_Number; }

  char  mark [4] = "m1";
  int   number   = 0;
};

inline std::string  mark_of (const Marked& the_Marked)   { return shown (the_Marked.mark); }


/* A class which has a virtual base beside the base which its type extends: what it adds is read and set by the same
   functions. */

class Extra
{
public:
  Extra () {}
  virtual ~Extra () {}

  int  extra = 9;
};

class Shared : public Named, public virtual Extra
{
public:
  Shared () {}

  char         tag [4] = "s1";
  std::string  note    = "a note";
};

inline std::string  tag_of  (const Shared& the_Shared)   { return shown (the_Shared.tag); }
inline std::string  note_of (const Shared& the_Shared)   { return shown (the_Shared.note); }


/* A smart pointer, and the structure which it points to: each member of the structure is read and set through the
   smart pointer too, by functions of the wrapper. The first smart pointer is declared ahead of what it points to. */

struct Thing;

struct Early
{
  Thing*  the_Thing = nullptr;

  Thing* operator-> ()   { return the_Thing; }
};

struct Thing
{
  char          code [4]       = "c1";
  char          full [4]       = {'f', 'u', 'l', 'l'};
  char          after          = 'X';
  name_t        nickname       = "nick";
  wchar_t       wide [4]       = L"w1";
  wchar_t       after_wide     = L'X';
  std::string   label          = "a label";
  std::wstring  wide_label     = L"a wide label";
  const char*   title          = "a title";
  const char    fixed [4]      = {'f', 'i', 'x', 0};
  char          grid [2][4]    = {"ab", "cd"};
  int           number         = 3;
};

struct Handle
{
  Thing  held;

  Thing* operator-> ()   { return &held; }
};

inline std::string  thing_code_of       (const Thing& the_Thing)   { return shown (the_Thing.code); }
inline std::string  thing_full_of       (const Thing& the_Thing)   { return shown (the_Thing.full); }
inline std::string  thing_nickname_of   (const Thing& the_Thing)   { return shown (the_Thing.nickname); }
inline std::string  thing_wide_of       (const Thing& the_Thing)   { return shown (the_Thing.wide); }
inline std::string  thing_label_of      (const Thing& the_Thing)   { return shown (the_Thing.label); }
inline std::string  thing_wide_label_of (const Thing& the_Thing)   { return shown (the_Thing.wide_label); }

inline bool thing_afters_are_kept (const Thing& the_Thing)   { return the_Thing.after == 'X'   &&   the_Thing.after_wide == L'X'; }

inline Thing* held_by   (Handle& the_Handle)                    { return &the_Handle.held; }
inline void   point_to  (Early& the_Early, Thing* the_Thing)    { the_Early.the_Thing = the_Thing; }


/* A smart pointer with a virtual function, whose type is tagged: its forms and procedures take an object of the
   class or of one which is derived from it. */

class Guide
{
public:
  Guide () {}
  virtual ~Guide () {}

  virtual int steps () const   { return 4; }

  Thing* operator-> ()   { return &held; }

  Thing  held;
};

inline Thing* guided_by (Guide& the_Guide)   { return &the_Guide.held; }


/* A smart pointer to a class which is derived: it reaches what that class adds, and what its base has. */

struct Tutor
{
  Pupil  the_Pupil;

  Pupil* operator-> ()   { return &the_Pupil; }
};

inline Pupil* pupil_of (Tutor& the_Tutor)   { return &the_Tutor.the_Pupil; }

#endif
