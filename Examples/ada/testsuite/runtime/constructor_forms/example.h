/* Constructors which take a string of C or of C++. With '-thicken' each has a form which takes a string of Ada, in a
   package 'Forge' within the package of its class: a function of Ada, which gives an object its first value as the
   constructor does. The object must be built where its caller has it, and by the constructor, so each class which
   C++ constructs keeps its own address ('is_here'), and each construction is counted. */

#ifndef CONSTRUCTOR_FORMS_H
#define CONSTRUCTOR_FORMS_H

#include <string>
#include <string_view>
#include <cstring>
#include <cstddef>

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

/* The objects which are constructed and not yet destructed, and the constructions so far. */

inline int& objects ()   { static int the_Count = 0;   return the_Count; }
inline int& made    ()   { static int the_Count = 0;   return the_Count; }

inline void count_one ()   { objects ()++;   made ()++; }

#endif

inline int live_blocks   ()   { return (int) blocks (); }
inline int live_objects  ()   { return objects (); }
inline int constructions ()   { return made (); }


/* A structure with a constructor, which C++ passes and returns as any structure: its record is not limited. */

struct Label
{
  char text [16];
  int  length;

  Label (const char* the_text)   { std::strncpy (text, the_text, 15);   text [15] = 0;   length = (int) std::strlen (text); }
};

inline int first_of (const Label& the_label)   { return the_label.text [0]; }


/* A class which C++ constructs, with no virtual function and no default constructor. */

struct Plain
{
  std::string  name;
  const Plain* self;

  Plain (const char* the_name) : name (the_name), self (this)   { count_one (); }
 ~Plain ()                                                      { objects ()--; }

  const std::string& title   () const   { return name; }
  bool               is_here () const   { return self == this; }
};


/* One with a default constructor, which no form may call ahead of its own, with several strings in one constructor
   and with a default argument. */

struct Counted
{
  std::string    name;
  int            times;
  const Counted* self;

  Counted ()                                              : name ("nobody"),                    times (0),         self (this)   { count_one (); }
  Counted (const std::string& the_name, int the_times = 1) : name (the_name),                    times (the_times), self (this)   { count_one (); }
  Counted (const char* first, const std::string& second)  : name (std::string (first) + second), times (2),         self (this)   { count_one (); }
 ~Counted ()                                                                                                                      { objects ()--; }

  const std::string& title   () const   { return name; }
  bool               is_here () const   { return self == this; }
};


/* A class with virtual functions, and one which is derived from it. */

struct Named
{
  std::string  name;
  const Named* self;

  Named (const char* the_name) : name (the_name), self (this)   { count_one (); }
  virtual ~Named ()                                             { objects ()--; }

  virtual int                weight  () const   { return 1; }
          const std::string& title   () const   { return name; }
          bool               is_here () const   { return self == this; }
};

struct Person : Named
{
  int age;

  Person (const char* the_name, int the_age) : Named (the_name),          age (the_age)   {}
  Person (const std::string& the_name)       : Named (the_name.c_str ()), age (0)         {}

  virtual int weight () const   { return 2; }
};

inline int weigh (const Named* who)   { return who->weight (); }     /* C++ calls the function of the object. */


/* A class with virtual functions and a default constructor. */

struct Ranked
{
  std::string   name;
  int           level;
  const Ranked* self;

  Ranked ()                                       : name ("unranked"), level (0),         self (this)   { count_one (); }
  Ranked (const std::string& the_name, int level) : name (the_name),   level (level),     self (this)   { count_one (); }
  virtual ~Ranked ()                                                                                    { objects ()--; }

  virtual int                rank    () const   { return level; }
          const std::string& title   () const   { return name; }
          bool               is_here () const   { return self == this; }
};

inline int rank_of (const Ranked* who)   { return who->rank (); }


/* An abstract class: no function may return one, so its constructor has no form. */

struct Shape
{
  std::string name;

  Shape (const char* the_name) : name (the_name)   {}
  virtual ~Shape ()                                {}

  virtual double area () const = 0;
};


/* Strings of wide characters, of C and of C++. */

struct Wide
{
  std::u32string text;
  const Wide*    self;

  Wide (const wchar_t* the_text)               : self (this)   { for (const wchar_t* Each = the_text;   *Each;   Each++)   text += (char32_t) *Each;   count_one (); }
  Wide (const std::u32string& the_text)        : text (the_text), self (this)                                                                         { count_one (); }
  Wide (const char16_t* the_text, int times)   : self (this)
  {
    for (int Time = 0;   Time < times;   Time++)
      for (const char16_t* Each = the_text;   *Each;   Each++)   text += (char32_t) *Each;

    count_one ();
  }
 ~Wide ()   { objects ()--; }

  int      length  ()          const   { return (int) text.size (); }
  unsigned code_at (int index) const   { return (unsigned) text [index]; }
  bool     is_here ()          const   { return self == this; }
};


/* A view of a string, of which the class keeps a copy. */

struct Viewed
{
  std::string   text;
  const Viewed* self;

  Viewed (std::string_view the_text)                    : text (the_text), self (this)   { count_one (); }
  Viewed (const std::string_view& the_text, int times)  : self (this)                    { for (int Time = 0;   Time < times;   Time++)   text += the_text;   count_one (); }
 ~Viewed ()                                                                              { objects ()--; }

  int  length  ()          const   { return (int) text.size (); }
  int  code_at (int index) const   { return (unsigned char) text [index]; }
  bool is_here ()          const   { return self == this; }
};


/* Two constructors whose forms would be one declaration of Ada: the later has none. */

struct Twice
{
  std::string name;
  int         which;

  Twice (const char* the_name)          : name (the_name), which (1)   { count_one (); }
  Twice (const std::string& the_name)   : name (the_name), which (2)   { count_one (); }
 ~Twice ()                                                             { objects ()--; }

  const std::string& title () const   { return name; }
};


/* A class with a function of the name which the package of the forms would have: that package is 'the_Forge'. */

struct Smith
{
  std::string name;

  Smith (const char* the_name) : name (the_name)   { count_one (); }
 ~Smith ()                                         { objects ()--; }

  int                forge () const   { return (int) name.size (); }
  const std::string& title () const   { return name; }
};


/* A class with a literal of that name, which its package has by a renaming: that package is 'the_Forge' too. And a
   class with a class of that name within it, whose package is beside that of the outer class and not within it:
   the package of the forms of the outer class is 'Forge'. */

struct Bellows
{
  enum Place { Hearth, Forge };

  std::string name;
  Place       place;

  Bellows (const char* the_name, Place the_place = Forge) : name (the_name), place (the_place)   { count_one (); }
 ~Bellows ()                                                                                      { objects ()--; }

  const std::string& title () const   { return name; }
};

struct Anvil
{
  struct Forge
  {
    std::string name;

    Forge (const char* the_name) : name (the_name)   { count_one (); }
   ~Forge ()                                         { objects ()--; }

    const std::string& title () const   { return name; }
  };

  std::string name;

  Anvil (const char* the_name) : name (the_name)   { count_one (); }
 ~Anvil ()                                         { objects ()--; }

  const std::string& title () const   { return name; }
};


/* Parameters of the names which the body of a form declares, and of the packages which it names. */

struct Odd
{
  std::string text;

  Odd (const char* Result, const char* Shell, const char* Object, const char* the_Shell) : text (std::string (Result) + Shell + Object + the_Shell)   { count_one (); }
  Odd (const char* interfaces, int standard)                                             : text (std::string (interfaces) + std::to_string (standard))  { count_one (); }
 ~Odd ()                                                                                                                                               { objects ()--; }

  const std::string& title () const   { return text; }
};


/* A class which is derived from one that the interface does not show: C++ alone makes it, by 'new_Item', which is a
   function like any other and has its form beside it. */

#ifndef SWIG
struct Unshown   { double weights [3]; };
#endif

struct Sealed : Unshown
{
  std::string name;

  Sealed (const char* the_name) : name (the_name)   { count_one (); }
 ~Sealed ()                                         { objects ()--; }

  const std::string& title () const   { return name; }
};

#endif
