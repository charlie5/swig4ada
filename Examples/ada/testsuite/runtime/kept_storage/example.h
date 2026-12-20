#ifndef KEPT_STORAGE_H
#define KEPT_STORAGE_H

#include <atomic>
#include <cstddef>
#include <cstdint>
#include <string_view>
#include <system_error>
#include <typeindex>


/* Small values of the standard library, which take one address or two. */

struct Coded
{
   int             before;
   std::error_code code;
   short           after;
};

struct Viewed
{
   std::string_view             text;
   char                         letter;
   std::basic_string_view<char> more;
   std::wstring_view            wide;
   int                          after;
};

typedef std::error_condition Condition;

struct Named_so { Condition when_so;   int after; };

struct Indexed
{
   std::type_index which;
   int             after;

   Indexed () : which (typeid (int)), after (22) {}
};

inline Coded    coded_of  (int n)                { return Coded  {n, std::error_code (), (short) (n + 1)}; }
inline int      coded_sum (const Coded &c)       { return c.before + c.after; }
inline Viewed   viewed_of (char c)               { return Viewed {"text", c, "more", L"wide", 5}; }
inline int      viewed_sum (const Viewed &v)     { return (int) (v.text.size () + v.more.size () + v.wide.size ()) + v.after; }


/* The size of one, as the length of a member. Boost's 'error_code' is laid out so. */

struct Stored
{
   union
   {
      void         *address;
      unsigned char bytes [sizeof (std::error_code)];
   };

   unsigned long flags;
};

inline Stored        stored_of (unsigned long flags)   { Stored s = {};   s.bytes [15] = 9;   s.flags = flags;   return s; }
inline unsigned long flags_of  (const Stored &s)       { return s.flags + s.bytes [15]; }


/* One within a union, which takes two addresses there too. */

struct Room
{
   union
   {
      std::string_view text;
      int              number;
   };

   int last;

   Room () : number (3), last (8) {}
};

inline int last_of (const Room *r)   { return r->last; }


/* Atomic numbers, each of which takes what its number does. */

enum       Plain          { A, B };
enum class Small  : short { C };
enum class Scoped         { D };
typedef unsigned char octet;

struct Counted
{
   char                  first;
   std::atomic<unsigned> count;
   char                  second;
   std::atomic<bool>     is_set;
   std::atomic_flag      flag;
   short                 last;

   Counted () : first (1), count (2), second (3), is_set (true), last (4) {}
};

struct Various
{
   std::atomic<short>         a;
   std::atomic<octet>         b;
   std::atomic<double>        c;
   std::atomic<int *>         d;
   std::atomic<Plain>         e;
   std::atomic<Small>         f;
   std::atomic<Scoped>        g;
   std::atomic_int_least32_t  h;
   std::atomic_uint_fast16_t  i;
   std::atomic_wchar_t        j;
   std::atomic<std::uint16_t> k;
   std::atomic_size_t         l;
   int                        last;

   Various () : last (5) {}
};

class Shared                                    /* What counts its references, as a great many classes do. */
{
   mutable std::atomic_int_least32_t refs;

public:
   int tail;

   Shared () : refs (1), tail (6) {}
   virtual ~Shared () {}

   void        retain    () const   { refs++; }
   int         use_count () const   { return refs.load (); }
   virtual int kind      () const   { return 1; }
};

class Sharer : public Shared
{
public:
   int more;

   Sharer () : more (7) {}
   int kind () const override       { return more; }
};

inline int last_of_counted (const Counted *c)   { return c->last; }
inline int last_of_various (const Various *v)   { return v->last; }


/* The length of a member of a union with no name, which a constant of the class gives. One of that name is declared outside the class
   too. */

const int        many  = 3;
static const int other = 5;

class Category
{
   static constexpr std::size_t room = 4 * sizeof (void const *);

   union
   {
      unsigned char bytes [room];
      unsigned      number;
   };

public:
   int after;

   Category () : number (1), after (12) {}
};

struct Hider
{
   static const int many = 7;

   union  { char s [many];       char t [other];               short u; };
   struct { char v [many + 1];   struct { char w [many]; } in;          } held;
   int    last;
};

inline int after_of      (const Category *c)   { return c->after; }
inline int size_of_hider ()                    { return sizeof (Hider); }


/* An array of pointers to a structure which a keyword alone names, and which nothing has named before, as the 'locale_t' of the C
   library has it; and members of the type of the null pointer. */

struct Locale
{
   struct Locale_data *locales [13];
   const char         *names   [2][3];
   struct Locale_more **more   [2];
   int                 last;
};

inline int last_of_locale (const Locale *l)   { return l->last; }
inline int size_of_locale ()                  { return sizeof (Locale); }

typedef decltype (nullptr) null_t;

struct Nothing
{
   null_t              none;
   char                letter;
   decltype (nullptr)  more;
   int                 last;

   Nothing () : none (nullptr), letter ('n'), more (nullptr), last (9) {}
};

inline int last_of_nothing (const Nothing *n)       { return n->last; }
inline int takes_null      (decltype (nullptr) n)   { return n == nullptr ? 1 : 0; }


/* A length which is an alignment. */

struct Aligned
{
   char pad  [alignof (double)];
   char more [alignof (void *) + alignof (short)];
   int  last;
};

inline int size_of_aligned ()   { return sizeof (Aligned); }


/* Classes which 'new' does not make: each is constructed where it is, and one whose layout is not known has no function which makes it. */

template <class T> struct On_the_Stack
{
   static void *operator new    (std::size_t) = delete;
   static void  operator delete (void *)      {}
};

struct Wrappable : On_the_Stack<Wrappable>      /* Whose base no '%template' names. */
{
   int n;
   Wrappable () : n (3) {}
   int get () const   { return n; }
};

struct Own
{
   int n;
   void *operator new (std::size_t) = delete;
   Own ()      : n (4) {}
   Own (int a) : n (a) {}
};

struct Below : Own                              { int m;   Below () : Own (14), m (2) {} };

struct Hidden_new
{
   int n;
   Hidden_new () : n (5) {}
private:
   void *operator new (std::size_t);
};

struct Placed                                   /* Whose own operator hides the global one. */
{
   int n;
   static void *operator new (std::size_t, void *p)   { return p; }
   Placed () : n (6) {}
};

struct With_a_table
{
   void *operator new    (std::size_t) = delete;
   void  operator delete (void *)      {}
   With_a_table () {}
   virtual ~With_a_table () {}
   virtual int f () const   { return 31; }
};

#endif
