/* Unions, bit-fields and structures within structures, whose layout Ada must match. */

#include <stddef.h>

union Value {
  int    as_int;
  float  as_float;
  char   as_bytes [4];
};

struct Flags {
  unsigned ready   : 1;
  unsigned mode    : 3;
  unsigned level   : 4;
  int      offset  : 6;          /* Signed. */
  unsigned         : 2;          /* Padding with no name. */
  unsigned wide    : 16;
  int      after;
};

/* Bit-fields which do not simply follow one another. */
enum Shade { Dark, Medium, Light };

struct Cross {
  char     x;
  unsigned a : 28;               /* Does not fit in what is left of its unit, so it begins the next. */
  unsigned b : 10;               /* Nor does this. */
  char     c;                    /* A member which is not a bit-field, among them. */
  unsigned d : 3;
  unsigned   : 0;                /* Ends the unit. */
  unsigned e : 5;
  bool     on    : 1;
  Shade    shade : 2;
  short    s;
};

struct Inner  { char tag;  double amount; };

/* Bit-fields which follow a structure, and in a class with virtual functions. */
struct Labelled {
  Inner    inner;
  unsigned low  : 4;
  unsigned high : 4;
  char     end_mark;
};

class Device {
public:
  unsigned enabled : 1;
  unsigned channel : 7;
  int      rate;
  Device () : enabled (1), channel (100), rate (9600)   {}
  virtual ~Device ()             {}
  virtual int describe ()        { return (int) (enabled * 1000 + channel); }
};

struct Outer {
  char        first;
  Inner       inner;
  short       middle;
  Value       value;
  Inner       pair [2];
  Inner*      link;
  char        last;
};

struct Mixed {
  char        c;
  long long   big;
  bool        flag;
  float       f;
  short       s;
  long double wide;
  void*       any;
  size_t      size;
};

/* Members whose types are nested and have no name, and an anonymous union. */
struct Variant {
  int kind;
  union  { long l;  double d;  char c; }  val;
  struct { short a;  short b; }           pair, pairs [2], *link;
  union  { int i;  float f; };                    /* Its members are members of the structure, in C++. */
  struct { int depth;  union { char tag;  int code; } inner; }  deep;
  int last;
};

inline void   fill_variant (Variant* v)          { v->kind = 1;  v->val.d = 2.5;  v->pair.a = 3;  v->pair.b = 4;  v->pairs [1].b = 5;  v->link = &v->pair;
                                                   v->i = 6;  v->deep.depth = 7;  v->deep.inner.code = 8;  v->last = 9; }
inline double variant_sum  (const Variant& v)    { return v.kind + v.val.d + v.pair.a + v.pair.b + v.pairs [1].b + v.i + v.deep.depth + v.deep.inner.code + v.last; }
inline int    size_of_variant ()                 { return (int) sizeof (Variant); }

inline int    value_int    (Value v)             { return v.as_int; }
inline Value  make_value   (int i)               { Value v;  v.as_int = i;  return v; }
inline void   set_float    (Value* v, float f)   { v->as_float = f; }

inline void   fill_flags   (Flags* f)            { f->ready = 1;  f->mode = 5;  f->level = 9;  f->offset = -7;  f->wide = 40000;  f->after = 123; }
inline int    flags_sum    (const Flags& f)      { return f.ready + f.mode + f.level + f.offset + f.wide + f.after; }

inline void   fill_outer   (Outer* o)            { o->first = 'a';  o->inner.tag = 'b';  o->inner.amount = 1.5;  o->middle = 7;  o->value.as_int = 9;
                                                   o->pair [0].amount = 2.5;  o->pair [1].tag = 'p';  o->pair [1].amount = 3.5;  o->link = &o->inner;  o->last = 'z'; }
inline double outer_sum    (const Outer& o)      { return o.inner.amount + o.middle + o.value.as_int + o.pair [0].amount + o.pair [1].amount + (o.last == 'y' ? 100 : 0); }

inline void   fill_mixed   (Mixed* m)            { m->c = 'm';  m->big = 5000000000LL;  m->flag = true;  m->f = 0.5f;  m->s = -3;  m->wide = 2.25L;  m->any = m;  m->size = 77; }
inline double mixed_sum    (const Mixed& m)      { return (double) m.big + m.f + m.s + (double) m.wide + (double) m.size + (m.flag ? 1 : 0); }

inline void   fill_cross   (Cross* c)            { c->x = 'x';  c->a = 0xABCDEF1;  c->b = 1000;  c->c = 'c';  c->d = 5;  c->e = 21;  c->on = true;  c->shade = Light;  c->s = -12; }
inline long   cross_sum    (const Cross& c)      { return (long) c.a + c.b + c.d + c.e + (c.on ? 1 : 0) + (int) c.shade + c.s + (c.c == 'k' ? 1000 : 0); }

inline void   fill_labelled  (Labelled* t)           { t->inner.amount = 4.5;  t->low = 9;  t->high = 6;  t->end_mark = 'e'; }
inline int    labelled_sum   (const Labelled& t)     { return (int) t.inner.amount + t.low + t.high + (t.end_mark == 'f' ? 100 : 0); }

inline int    describe     (Device* d)           { return d->describe () + d->rate; }

inline int    size_of_cross  ()                  { return (int) sizeof (Cross); }
inline int    size_of_labelled ()                  { return (int) sizeof (Labelled); }
inline int    size_of_device ()                  { return (int) sizeof (Device); }
inline int    size_of_flags ()                   { return (int) sizeof (Flags); }
inline int    size_of_outer ()                   { return (int) sizeof (Outer); }
inline int    size_of_mixed ()                   { return (int) sizeof (Mixed); }
inline int    size_of_value ()                   { return (int) sizeof (Value); }


/* Members which are declared on one line of the source: by a macro, or in a structure which is written on one line.
   Those which the core does not hand on (a bit-field with no name, a member which is ignored, a nested class with no
   name) are placed among the others in the order of their declaration, which their lines do not tell. */

struct Register { unsigned low : 3; unsigned : 5; unsigned high : 8; };

#define KEPT_APART  char apart_1; double apart_2; char apart_3;

struct Sensor { int keep; KEPT_APART int tail; };                     /* The three of the macro are ignored. */

struct Packed { int first; unsigned : 3; char unseen; unsigned : 5; int last; };     /* 'unseen' is ignored. */

struct Lined { char a; union { int i; float f; }; char c; struct { short s; } inner; char z; unsigned : 3; unsigned w : 5; };

struct Paired { char one, two;  double d;  char three, four;  int last; };     /* 'one', 'three' and 'four' are ignored. */

inline void fill_register (Register* r)   { r->low = 5;  r->high = 0xA7; }
inline int  register_high (Register* r)   { return r->high; }

inline void fill_sensor   (Sensor* s)     { s->keep = 1;  s->apart_1 = 'x';  s->apart_2 = 2.5;  s->apart_3 = 'y';  s->tail = 9; }
inline int  sensor_tail   (Sensor* s)     { return s->tail; }

inline void fill_packed   (Packed* p)     { p->first = 1;  p->unseen = 'u';  p->last = 3; }
inline int  packed_last   (Packed* p)     { return p->last; }

inline void fill_lined    (Lined* l)      { l->a = 'a';  l->i = 2;  l->c = 'c';  l->inner.s = 4;  l->z = 'z';  l->w = 21; }
inline int  lined_sum     (Lined* l)      { return l->i + l->inner.s + l->w; }

inline void fill_paired   (Paired* p)     { p->one = '1';  p->two = '2';  p->d = 0.5;  p->three = '3';  p->four = '4';  p->last = 6; }
inline int  paired_last   (Paired* p)     { return p->last; }

inline int  size_of_register ()           { return sizeof (Register); }
inline int  size_of_sensor   ()           { return sizeof (Sensor); }
inline int  size_of_packed   ()           { return sizeof (Packed); }
inline int  size_of_lined    ()           { return sizeof (Lined); }
inline int  size_of_paired   ()           { return sizeof (Paired); }


/* A class with no name which holds another ahead of a member of its own: the members of each are in the order of their
   declaration. (Until 2026-12-17 the nested ones came after the member variables, whatever their places: the 'k' of
   's' was ahead of its anonymous union, which the check of the wrapper refused, and the 's' of 'inner' ahead of 'u',
   which is within an anonymous union, has no name by which the wrapper could check it, and was read from the wrong
   place with nothing said.) */

struct Ordered { struct { union { int i;  float f; };  int k; } s;   union { struct { union { char c;  int i; } u;  short s; } inner;  long whole; };   char mark; };

inline void fill_ordered    (Ordered* o)   { o->s.i = 1;  o->s.k = 2;  o->inner.u.i = 3;  o->inner.s = 4;  o->mark = 'm'; }
inline int  ordered_sum     (Ordered* o)   { return o->s.i + o->s.k + o->inner.u.i + o->inner.s; }
inline int  size_of_ordered ()             { return sizeof (Ordered); }


/* A member which is an array of pointers to its own structure has an array type of its own, ahead of the record:
   one named 'item' or 'pointer' would give that type the name of an array type which the structure has, and one
   of no length ends the structure. */

struct Chain  { Chain*  item [2];     int links; };
struct Hook   { Hook*   pointer [3];  int hooks; };
struct Tail   { int length;  Tail* more []; };

inline void join_chain (Chain* c, Chain* next)   { c->item [0] = next;  c->item [1] = c;  c->links = 2; }
inline int  chain_next_links (Chain* c)          { return c->item [0]->links; }
inline int  hook_count (Hook* h)                 { return (h->pointer [0] == h) + (h->pointer [1] == 0) + (h->pointer [2] == h) + h->hooks; }
inline int  size_of_chain ()                     { return sizeof (Chain); }
inline int  size_of_hook  ()                     { return sizeof (Hook); }
inline int  size_of_tail  ()                     { return sizeof (Tail); }


/* Members of types which the tool is not shown, and whose sizes it knows all the same: a container of the standard
   library takes the same room whatever it holds, and a pointer or a reference one address. Each keeps its storage
   in the record, so that the record is of the size of its class, an object which Ada declares is one which C++ can
   construct, and the members after it are in their places. A pointer to a class which is declared stays a pointer. */

#include <vector>
#include <deque>
#include <list>
#include <forward_list>
#include <set>
#include <map>
#include <unordered_map>
#include <unordered_set>
#include <stack>
#include <queue>
#include <string>
#include <functional>

struct Unshown;

struct Shelf
{
  char                              first;
  std::vector<Unshown*>             items;
  int                               between;
  std::vector<bool>                 flags;
  std::deque<double>                waiting;
  std::list<long>                   chain;
  std::forward_list<int>            single;
  std::set<int>                     ordered;
  std::multimap<int, std::string>   index;
  std::unordered_map<int, double>   lookup;
  std::unordered_set<int>           members;
  std::stack<int>                   pile;
  std::priority_queue<int>          urgent;
  int                               last;

  Shelf () : first ('f'), between (11), last (99) {}
};

inline int size_of_shelf ()   { return (int) sizeof (Shelf); }

inline int fill_shelf (Shelf* s)          // Which has each container hold something, and gives the sum of what they hold.
{
  s->items.push_back (0);     s->flags.push_back (true);   s->waiting.push_back (1.5);   s->chain.push_back (2);
  s->single.push_front (3);   s->ordered.insert (4);       s->index.insert (std::make_pair (5, std::string ("five")));
  s->lookup [6] = 6.5;        s->members.insert (7);       s->pile.push (8);             s->urgent.push (9);

  return   (int) s->items.size () + (int) s->flags.size () + (int) s->waiting.size () + (int) s->chain.size ()
         + (int) s->ordered.size () + (int) s->index.size () + (int) s->lookup.size () + (int) s->members.size ()
         + (int) s->pile.size ()    + (int) s->urgent.size () + s->between + s->last;
}

typedef std::vector<std::string> Lines;

struct Page                               // A container through a typedef.
{
  Lines lines;
  int   number;

  Page () : number (3) {}
};

inline int size_of_page ()            { return (int) sizeof (Page); }
inline int lines_and_number (Page* p) { p->lines.push_back ("one");   return (int) p->lines.size () + p->number; }

struct Pointing
{
  char                                first;
  const std::map<std::string, int>*   names;       // A pointer to a type which is not shown.
  Unshown*                            unshown;     // And one to a class which is declared, which stays a pointer.
  int                                 last;
};

inline int size_of_pointing ()            { return (int) sizeof (Pointing); }
inline int last_of_pointing (Pointing* p) { return p->last + (p->names == 0 ? 0 : 1); }

struct Referring
{
  char                first;
  std::vector<int>&   shared;                      // A reference to a type which is not shown.
  int                 last;

  Referring (std::vector<int>& s) : first ('r'), shared (s), last (55) {}
};

inline int        size_of_referring ()   { return (int) sizeof (Referring); }
inline Referring* the_referring     ()   { static std::vector<int> shared;   static Referring held (shared);   return &held; }

struct Sorted                                      // An order of the program's own may hold a member: its set is not known.
{
  std::set<int, std::function<bool (int, int)> >   ordered;
  int                                              last;
};


/* A class with a member of a type which the tool is not shown, and whose size it cannot know (a mutex, whose size
   is the machine's): its layout is not known, so C++ alone makes an object of it, as it does of a class which holds
   one. Ada has a pointer to the object: it can declare none, and has no array of them, and none of the members. */

#include <mutex>

struct Locked
{
  char         first;
  std::mutex   lock;
  int          level;

  Locked ()            : first ('l'), level (1)     {}
  Locked (int level)   : first ('l'), level (level) {}

  int doubled () const   { return level * 2; }
};

struct Keeping
{
  Locked   held;
  int      after;

  Keeping () : after (9) {}
};

inline int    size_of_locked ()                    { return (int) sizeof (Locked); }
inline int    level_of       (const Locked& l)     { return l.level; }
inline int    after_of       (Keeping* k)          { return k->after + k->held.level; }
inline Locked make_locked    (int level)           { return Locked (level); }

/* A member whose function would take a name which the package of its class has: that of a type which the class
   declares, but for its case, of a type which the package of every class declares ('Item', 'Pointer'), or of the
   module, which it would hide. The function is prefixed, as a member function is. (Until 2026-12-18 it was not: the
   spec of the class did not compile.) */

struct Nm_taken
{
  enum Nm_mode { Nm_slow = 3, Nm_fast = 5 };

  Locked    held;               /* So C++ alone makes an object of it, and each member is reached by a function. */
  Nm_mode   nm_mode;
  long      Item;
  int       pointer;
  long      layouts;
  int       plain;

  Nm_taken () : nm_mode (Nm_fast), Item (11), pointer (12), layouts (13), plain (14) {}
};

inline long   nm_sum (const Nm_taken& n)           { return (long) n.nm_mode + n.Item + n.pointer + n.layouts + n.plain; }

/* A derived class which C++ alone makes. Each member which it adds has the functions which the core gives a member of
   a type extension, and no other. (Until 2026-12-18 it had a second, which returned a pointer to the member and was
   named after its component: 'level_storage (Object)'.) */

struct Nm_base { virtual ~Nm_base () {}   int base_level;   Nm_base () : base_level (2) {} };

#pragma pack (push, 1)          /* So C++ alone makes an object of it: its members are not where a record of Ada has them. */

struct Nm_derived : Nm_base
{
  char      mark;
  int       level;
  long      wide;

  Nm_derived () : mark ('m'), level (21), wide (22) {}
};

#pragma pack (pop)

inline long   nm_derived_sum (const Nm_derived& d) { return (long) d.base_level + d.level + d.wide; }

static Locked the_locked;                          // A variable of the class, which is left out.


/* Bit-fields of types of a fixed width, and of others than 'int' and 'unsigned'. (FLAC's 'format.h' has 'uint32_t
   type : 1;', and the spec of its structure did not compile: the range of such a member was written as a power of
   two, which needs the operators of its type.) */

#include <stdint.h>

struct Marked
{
  uint32_t         kind     : 1;
  uint32_t         emphasis : 1;
  uint16_t         level    : 5;
  unsigned short   grade    : 3;
  int64_t          wide     : 40;
  int              after;
};

inline void mark           (Marked* m)   { m->kind = 1;   m->emphasis = 0;   m->level = 21;   m->grade = 6;   m->wide = -5;   m->after = 9; }
inline int  marked_sum     (const Marked* m)   { return (int) m->kind + (int) m->level + (int) m->grade + (int) m->wide + m->after; }
inline int  size_of_marked ()            { return (int) sizeof (Marked); }


/* Members of nested types with no name, whose own types are named as two classes each name one: a typedef and an
   enumeration of 'Reel', of the names of those of 'Spool'. Each is of the type which its name stands for in 'Reel'.
   (The module reads the type of such a member as it is written, and took the type which it knew by that name alone,
   the one of 'Spool': a 'double' was bound as an 'int', in a union with no warning.) */

struct Spool { typedef int Length;   enum Wind { Clockwise = 7 };   Length length;   Wind wind; };

struct Reel
{
  typedef double Length;
  enum Wind { Anticlockwise = 9 };

  union  { Length span;   long turns; }                         either;
  struct { Length low;   Length high; }                         both;
  struct { Wind wind;   Length* at_high;   Length pair [2]; }   more;
  struct { Spool::Length whole;   Spool::Wind first; }          rest;
};

inline void   fill_reel (Reel* r)          { r->either.span = 1.5;   r->both.low = 2.5;   r->both.high = 3.5;   r->more.wind = Reel::Anticlockwise;
                                             r->more.at_high = &r->both.high;   r->more.pair [0] = 4.5;   r->more.pair [1] = 5.5;
                                             r->rest.whole = 6;   r->rest.first = Spool::Clockwise; }
inline double reel_sum  (const Reel* r)    { return r->either.span + r->both.low + r->both.high + r->more.pair [0] + r->more.pair [1] + r->rest.whole; }
inline int    size_of_reel ()              { return (int) sizeof (Reel); }


/* A class whose members are of typedefs of its own enumeration: one which names the enumeration by its keyword, one by
   its name, and one which is a typedef of the first. Each is a subtype of the enumeration, declared ahead of the record
   whose members are of it. (A typedef which names an enumeration by its keyword was made nowhere, and what named it was
   given the enumeration; a typedef of such a typedef was a structure which is declared and not defined, and so was the
   first, so that a function which took either took an address.) */

struct Dial
{
  enum Turn { Leftward = 1, Rightward = 2 };

  typedef Turn        way;
  typedef enum Turn   sense;
  typedef sense       bearing;

  way a;   sense b;   bearing c;   int after;
};

inline void        fill_dial    (Dial* d)           { d->a = Dial::Rightward;   d->b = Dial::Leftward;   d->c = Dial::Rightward;   d->after = 9; }
inline int         size_of_dial ()                  { return (int) sizeof (Dial); }
inline Dial::sense turned       (Dial::bearing b)   { return b == Dial::Leftward ? Dial::Rightward : Dial::Leftward; }


/* Handles, in C++: 'casing' is a pointer to a structure which is named by its keyword and which the tool is never
   shown, and 'lining_s' is named so by a member alone. Each is declared by that, as C++ declares it, and a class with
   such members is one which Ada declares. (The first was an address, of a class whose size is not known, so that
   'Fitted' lost its layout; the second was a type which is not known, and a function which took it was left out.) */

typedef struct casing_s *casing;

struct Fitted { casing shell;   int width;   struct lining_s *inner;   char tag; };

#ifndef SWIG
struct casing_s { int thick; };
struct lining_s { int soft; };
#endif

inline casing           the_casing     ()                     { static casing_s c = { 2 };   return &c; }
inline struct lining_s* the_lining     ()                     { static lining_s l = { 8 };   return &l; }
inline void             fill_fitted    (Fitted* f)            { f->shell = the_casing ();   f->width = 5;   f->inner = the_lining ();   f->tag = 't'; }
inline int              size_of_fitted ()                     { return (int) sizeof (Fitted); }
inline int              casing_thick   (casing c)             { return c->thick; }
inline int              lining_soft    (struct lining_s* l)   { return l->soft; }


/* The integers of the size of an address, in classes whose layout the tool works out: as bit-fields, in a class which
   is derived from one with virtual functions, and in one whose base has a tail which it uses. (Until 2026-12-11 the
   size of 'intptr_t' and of 'uintptr_t' was not known where a layout is worked out, and each of these was a class
   which C++ alone makes.) */

struct Reach
{
  uintptr_t   low   : 4;
  intptr_t    mid   : 5;
  uintptr_t   high  : 40;
  int         after;
};

inline void  fill_reach    (Reach* r)         { r->low = 15;   r->mid = -16;   r->high = 0xFFFFFFFFFFull;   r->after = 9; }
inline long  reach_sum     (const Reach* r)   { return (long) r->low + (long) r->mid + (long) (r->high >> 36) + r->after; }
inline int   size_of_reach ()                 { return (int) sizeof (Reach); }

struct Rooted              { virtual ~Rooted () {}   virtual int depth () const   { return 1; }   int base; };
struct Spanning : Rooted   { intptr_t back;   char c;   uintptr_t forth;   char d;   Spanning () : back (-3), c ('c'), forth (4), d ('d')   {} };

struct Tailed              { Tailed () : at (7), c ('a')   {}   uintptr_t at;   char c; };
struct Trailing : Tailed   { char d;   intptr_t behind;   Trailing () : d ('d'), behind (-9)   {} };

inline int   size_of_spanning ()                     { return (int) sizeof (Spanning); }
inline int   size_of_trailing ()                     { return (int) sizeof (Trailing); }
inline long  spanning_sum     (const Spanning* s)    { return (long) s->back + (long) s->forth + s->c + s->d; }
inline long  trailing_sum     (const Trailing* t)    { return (long) t->at + (long) t->behind + t->c + t->d; }


/* A member of each number of C and of its library, in a class whose layout the tool works out (its base has a tail,
   which it uses). The tool knows the size of each by a table of its own, which the check of the layout in the wrapper
   holds against the compiler here: a number which the table has not, or has wrongly, fails this case. */

#include <cstddef>

struct Every : Tailed
{
  bool                b;
  short               s;
  char                c;
  int                 i;
  signed char         sc;
  long                l;
  unsigned char       uc;
  long long           ll;
  wchar_t             w;
  char16_t            c16;
  char32_t            c32;
  unsigned short      us;
  unsigned            u;
  unsigned long       ul;
  unsigned long long  ull;
  float               f;
  double              d;
  long double         ld;
  int8_t              i8;
  size_t              z;
  int16_t             i16;
  ptrdiff_t           p;
  int32_t             i32;
  int64_t             i64;
  uint8_t             u8;
  uint64_t            u64;
  uint16_t            u16;
  intptr_t            ip;
  uint32_t            u32;
  uintptr_t           up;
  __int128            i128;
  unsigned __int128   u128;
  char                last;

  Every () : b (true), s (2), c ('c'), i (4), sc (5), l (6), uc (7), ll (8), w (L'w'), c16 (u'x'), c32 (U'y'), us (12), u (13),
             ul (14), ull (15), f (1.5f), d (2.5), ld (3.5L), i8 (-8), z (20), i16 (-16), p (-22), i32 (-32), i64 (-64),
             u8 (8), u64 (64), u16 (16), ip (-28), u32 (32), up (30), i128 (-1280), u128 (1281), last ('z')   {}
};

inline int   size_of_every ()                  { return (int) sizeof (Every); }
inline long  every_sum     (const Every* e)    { return (long) e->s + e->i + e->sc + e->l + e->uc + (long) e->ll + e->us + e->u + (long) e->ul + (long) e->ull
                                                      + e->i8 + (long) e->z + e->i16 + (long) e->p + e->i32 + (long) e->i64 + e->u8 + (long) e->u64 + e->u16
                                                      + (long) e->ip + e->u32 + (long) e->up + (long) e->i128 + (long) e->u128; }


/* Bit-fields of the character types, and of a typedef of one. A character has no number in Ada, so each holds the
   characters of the positions which its bits allow, and its bits are those of C. (Until 2026-12-11 such a member was
   written with no range, and its record did not compile, as its clause gave it fewer bits than its type has.) */

typedef char letter_t;

struct Lettered
{
  char       flag  : 1;
  char       kind  : 3;
  wchar_t    wide  : 5;
  char16_t   unit  : 4;
  char32_t   point : 21;
  letter_t   mark  : 2;
  int        after;
};

inline void  fill_lettered    (Lettered* l, int kind, int mark)   { l->flag = 1;   l->kind = (char) kind;   l->wide = 9;   l->unit = 12;   l->point = 0x10FFFF;
                                                                    l->mark = (letter_t) mark;   l->after = 9; }
inline long  lettered_sum     (const Lettered* l)                 { return (l->flag & 1) + (l->kind & 7) + (l->wide & 31) + l->unit + (long) l->point + (l->mark & 3) + l->after; }
inline int   size_of_lettered ()                                  { return (int) sizeof (Lettered); }


/* Members of typedefs of numbers whose types of Ada are of another size than the types which those are subtypes of
   to the tool, in a class whose layout it works out: a 'char16_t', a 'long double' and the wide characters. (Until
   2026-12-11 a typedef of 'char16_t' was taken to be of 32 bits there, and one of 'long double' of 64, and the check
   of the wrapper refused the class.) */

typedef char16_t     unit16_t;
typedef unit16_t     again16_t;
typedef long double  big_t;
typedef wchar_t      wide_t;
typedef char32_t     point_t;

struct Renamed : Tailed
{
  char       a;
  unit16_t   u;
  char       b;
  again16_t  v [2];
  char       k;
  big_t      big;
  char       d;
  wide_t     w;
  char       e;
  point_t    p;
  letter_t   l;

  Renamed () : a ('a'), u (u'u'), b ('b'), v { u'v', u'w' }, k ('k'), big (2.5L), d ('d'), w (L'w'), e ('e'), p (U'p'), l ('l')   {}
};

struct Units
{
  unit16_t   a : 4;
  unit16_t   b : 10;
  unit16_t   c : 5;          /* Does not fit the unit of its type, of sixteen bits, and begins the next. */
  int        after;
};

inline void  fill_units      (Units* u)            { u->a = 9;   u->b = 600;   u->c = 21;   u->after = 5; }
inline long  units_sum       (const Units* u)      { return (long) u->a + u->b + u->c + u->after; }
inline int   size_of_units   ()                    { return (int) sizeof (Units); }

inline int   size_of_renamed ()                    { return (int) sizeof (Renamed); }
inline long  renamed_sum     (const Renamed* r)    { return (long) r->u + r->v [0] + r->v [1] + (long) (r->big * 2) + (long) r->w + (long) r->p + r->l; }


/* A class with a member which is a constant, and which the class gives no value, has no default constructor: C++
   deletes the one which it would make, as it does for a member which is a reference. So it is with an array of
   constants, of any length and of none, and with a constant by a typedef. (Until 2026-12-18 the tool saw a constant
   with no declarator alone, and by the text of its type: the wrapper of each of the first seven classes below called
   the default constructor, and did not compile. And a typedef of a constant type which a class declares, and a
   constant with a value in braces, were each taken for such a member, so that 'Braced' and 'Scoped' had no
   constructor. Found by the swig4ada GUI in upb, whose 'upb_SizePrefixString' ends in 'const char data [];' and
   stopped 64 drafts.) */

#include <cstdlib>
#include <cstring>

typedef struct             { size_t size;   const char data []; } Prefixed;                  /* As upb has it: an array of no length. */
struct Sealed              { const int k [3];   int v; };                                     /* One with a length, */
struct Gridded             { const short g [2][2];   char after; };                           /* and of two dimensions. */
typedef const int          fixed_t;
struct By_typedef          { fixed_t t;   fixed_t row [2];   int v; };                        /* A constant by a typedef, */
typedef const char         label_t [4];
struct By_array_typedef    { label_t label;   int v; };                                       /* and an array of constants by one. */
enum Tone                  { dull = 1, vivid = 6 };
struct Toned               { const Tone tones [2];   Tone last; };                            /* Constants of an enumeration, */
struct Titled              { const char* const titles [2];   int count; };                    /* and constant pointers. */

struct Braced              { const int j {5};   const int k [2] = { 6, 7 };   int v = 8; };   /* Each constant has a value: C++ makes the constructor. */
struct Scoped              { typedef const int ci;   int v = 9; };                            /* A typedef is no member, */
struct Aimed               { const char* names [2];   int count = 2; };                       /* and a pointer to a constant is no constant. */

inline const Prefixed*   prefixed_made    (const char* text)
{
  size_t    length = strlen (text);
  Prefixed* made   = (Prefixed*) malloc (sizeof (Prefixed) + length + 1);

  made->size = length;
  memcpy ((char*) made->data, text, length + 1);
  return made;
}

inline void              prefixed_freed   (const Prefixed* p)             { free ((void*) p); }
inline int               prefixed_char    (const Prefixed* p, int at)     { return p->data [at]; }
inline int               prefixed_place   ()                              { return (int) offsetof (Prefixed, data); }

inline Sealed            sealed_made      (int from)                      { return Sealed { { from, from + 1, from + 2 }, from + 3 }; }
inline int               sealed_sum       (const Sealed* s)               { return s->k [0] + s->k [1] + s->k [2] + s->v; }
inline int               sealed_taken     (Sealed s)                      { return sealed_sum (&s); }
inline Gridded           gridded_made     ()                              { return Gridded { { { 1, 2 }, { 3, 4 } }, 'g' }; }
inline By_typedef        typedef_made     ()                              { return By_typedef { 11, { 12, 13 }, 14 }; }
inline By_array_typedef  labelled_made    ()                              { return By_array_typedef { { 'a', 'b', 'c', 0 }, 15 }; }
inline Toned             toned_made       ()                              { return Toned { { dull, vivid }, vivid }; }
inline Titled            titled_made      ()                              { return Titled { { "one", "two" }, 2 }; }
inline int               titled_length    (const Titled* t)               { return (int) (strlen (t->titles [0]) + strlen (t->titles [1])) + t->count; }

inline int               size_of_constant (int which)
{
  switch (which)
  {
    case 1:  return (int) sizeof (Prefixed);
    case 2:  return (int) sizeof (Sealed);
    case 3:  return (int) sizeof (Gridded);
    case 4:  return (int) sizeof (By_typedef);
    case 5:  return (int) sizeof (By_array_typedef);
    case 6:  return (int) sizeof (Toned);
    default: return (int) sizeof (Titled);
  }
}


/* A class which holds an object of a class that cannot be made with no argument, or which is derived from one, has no
   default constructor either: C++ deletes the one which it would make, for the class and for each which holds it or
   is derived from it in turn. (Until 2026-12-18 the core asked the base classes alone, and of those only what they
   declare, and the tool asked the members for a constant or a reference alone: each class of the first group below
   was given a default constructor, which the wrapper called, and a result and an argument of one by value were held
   in an object which was made with none. None of that compiled, in upstream too.) */

#include <array>

struct Needing             { Needing (int v) : held (v) {}   int held; };                    /* Its one constructor takes an argument, */
struct Refused             { Refused () = delete;   int d; };                                /* and the default one of this class is deleted. */
class  Guarded             { protected: Guarded () : g (4) {}   public: int g; };            /* A protected one serves a class below alone. */
template <class T> struct Kept_in   { T item;   int count; };
template <class T> struct Taking_in { Taking_in (T v) : item (v) {}   T item; };             /* Of which the interface names no instance. */

struct Holding             { Needing n;   int after; };                                      /* Holds one, */
struct Holding_two         { Needing pair [2]; };                                            /* an array of them, */
typedef Needing            needing_t;
struct Holding_typedef     { needing_t n; };                                                 /* one by a typedef, */
struct Holding_refused     { Refused r;   int v; };                                          /* one whose constructor is deleted, */
struct Holding_sealed      { Sealed s;   int n; };                                           /* one which holds a constant, */
struct Holding_guarded     { Guarded g; };                                                   /* one whose constructor it cannot use, */
struct Holding_instance    { Kept_in<Needing> k; };                                          /* an instance of a template which holds one, named after it, */
struct Holding_taking      { Taking_in<int> t; };                                            /* one of a template whose constructor takes an argument, */
struct Holding_array       { std::array<Needing, 2> a; };                                    /* and a 'std::array', which is its elements. */
struct Below_sealed : Sealed       { int m; };                                               /* Derived from a class which has none, */
struct Holding_deep        { Holding h;   int z; };                                          /* holding a class which holds one, */
struct Below_deep : Holding_deep   { int y; };                                               /* and derived from that. */
struct Left_to_compiler    { Left_to_compiler () = default;   Needing n; };                  /* One which is left to the compiler is deleted as the implicit one is. */
struct Left_below : Left_to_compiler { int x; };
struct Holding_anonymous   { union { Needing n;   int i; };   int z; };                      /* One in an anonymous union, whose members are those of the class, */
struct Holding_unnamed     { struct { Needing n;   int j; } s;   int z; };                   /* and one in a structure with no name. */

struct Valued              { Needing n {5};   Needing m = Needing (6);   int v = 7; };       /* Each member has a value: C++ makes the constructor. */
struct Its_own             { Needing n;   Its_own () : n (8) {} };                           /* The class makes its member itself. */
struct Below_its_own : Its_own     { int z = 9; };                                           /* Derived from that class, */
struct Holding_its_own     { Its_own o;   int w = 10; };                                     /* and holding it. */
struct Below_guarded : Guarded     { int q = 11; };                                          /* A protected constructor serves a class below. */
struct Pointing_to         { Needing* p = nullptr;   int v = 12; };                          /* A pointer holds no object. */
struct Defaulted           { Defaulted (int a = 13, int b = 1) : sum (a + b) {}   int sum; };   /* Each argument has a default. */
struct Holding_defaulted   { Defaulted d; };
struct Left_plain          { Left_plain () = default;   int n = 15; };                       /* Left to the compiler, which makes it. */
struct Holding_kept        { Kept_in<int> k {};   int v = 16; };
struct Any_taking          { Any_taking (...) : a (17) {}   int a; };                        /* Takes any arguments, and so none. */
struct Holding_any         { Any_taking t;   int v = 18; };
struct Holding_plain       { union { int a;   float f; };   struct { int u; } s;   int v = 19; };   /* Nothing which it holds needs an argument. */

inline Holding           holding_made      (int from)                     { return Holding { Needing (from), from + 1 }; }
inline int               holding_sum       (const Holding* h)             { return h->n.held * 10 + h->after; }
inline int               holding_taken     (Holding h)                    { return holding_sum (&h); }
inline Holding_two       two_made          ()                             { return Holding_two { { Needing (21), Needing (22) } }; }
inline Holding_refused*  refused_made      ()                             { Holding_refused* made = (Holding_refused*) malloc (sizeof (Holding_refused));   made->r.d = 31;   made->v = 32;   return made; }
inline void              refused_freed     (Holding_refused* r)           { free (r); }
inline Holding_sealed    sealed_held       ()                             { return Holding_sealed { { { 41, 42, 43 }, 44 }, 45 }; }
inline Below_sealed      sealed_below      ()                             { return Below_sealed { { { 51, 52, 53 }, 54 }, 55 }; }
inline Below_deep        deep_made         (int from)                     { return Below_deep { { { Needing (from), from + 1 }, from + 2 }, from + 3 }; }
inline int               deep_sum          (const Below_deep* b)          { return b->h.n.held * 1000 + b->h.after * 100 + b->z * 10 + b->y; }
inline int               deep_taken        (Below_deep b)                 { return deep_sum (&b); }
inline Holding_instance  instance_made     ()                             { return Holding_instance { { Needing (61), 62 } }; }
inline Holding_array     array_made        ()                             { return Holding_array { { { Needing (71), Needing (72) } } }; }
inline int               array_taken       (Holding_array h)              { return h.a [0].held * 100 + h.a [1].held; }
inline Holding_anonymous anonymous_made    ()                             { return Holding_anonymous { Needing (81), 82 }; }
inline Holding_unnamed   unnamed_made      ()                             { return Holding_unnamed { { Needing (91), 92 }, 93 }; }

inline int               size_of_holding   (int which)
{
  switch (which)
  {
    case 1:  return (int) sizeof (Holding);
    case 2:  return (int) sizeof (Holding_two);
    case 3:  return (int) sizeof (Holding_refused);
    case 4:  return (int) sizeof (Holding_sealed);
    case 5:  return (int) sizeof (Below_sealed);
    case 6:  return (int) sizeof (Below_deep);
    case 7:  return (int) sizeof (Holding_instance);
    default: return (int) sizeof (Holding_array);
  }
}


/* A union is made as none of its members is, so C++ deletes its default constructor where a member is an object whose
   own default constructor is not trivial: one which its class declares, or which an initial value, a base or a
   member of that class keeps from doing nothing. It does not where a member of the union has an initial value, by
   which the union is made. So it is with the members of an anonymous union of a class. (Until 2026-12-18 a union was
   asked of as a structure is, whether each member can be made with no argument: each class of the first group below
   was given a default constructor, which the wrapper called, and the wrapper did not compile, in upstream too.) */

struct Starting            { Starting () : s (8) {}   int s; };                              /* Its default constructor is its own, */
struct Preset              { int p = 4; };                                                   /* that of this class gives a member its value, */
struct Bare                { int b; };                                                       /* and that of this one does nothing. */
struct Lower : Starting    { int m; };
struct Having              { Starting s; };

union  Either_start        { Starting s;   int i; };                                         /* A member whose constructor is not trivial, */
union  Either_preset       { Preset p;   int i; };                                           /* by an initial value, */
union  Either_two          { Starting two [2];   int i; };                                   /* an array of them, */
union  Either_lower        { Lower l;   int i; };                                            /* a class which is derived from one, */
union  Either_having       { Having h;   int i; };                                           /* one which holds one, */
union  Either_unnamed      { struct { Starting s; } u;   int i; };                           /* and a structure with no name which does. */
struct Tinted_by           { union { Starting rgb;   float c [3]; };   int z; };             /* An anonymous union of a class, */
struct Held_union          { union { Starting s;   int i; } u;   int z; };                   /* a union with no name which a member declares, */
struct Holding_either      { Either_start e;   int z; };                                     /* and a class which holds such a union. */

union  Either_bare         { Bare b;   int i; };                                             /* These keep their constructor: nothing is to be done, */
union  Either_valued       { Starting s;   int i = 3; };                                     /* a member has an initial value, */
union  Either_declared     { Starting s;   int i;   Either_declared () : i (2) {} };         /* the union declares its own, */
union  Either_pointer      { Starting* p;   long l; };                                       /* a pointer holds no object, */
union  Either_plain        { Bare two [2];   std::array<int, 2> a;   struct { int x;   int y; } s; };   /* and arrays and a structure of numbers do nothing. */
struct Tinted_plain        { union { Bare b;   int i; };   Starting s; };                    /* An anonymous union of such members, in a class which makes its other member. */

inline Either_start      start_made        ()                             { return Either_start { Starting () }; }
inline int               start_taken       (Either_start e)               { return e.s.s; }
inline void              start_set         (Either_start* e, int to)      { e->i = to; }
inline Either_two        two_started       ()                             { return Either_two { { Starting (), Starting () } }; }
inline Tinted_by         tinted_made       ()                             { return Tinted_by { Starting (), 5 }; }
inline int               tinted_sum        (const Tinted_by* t)           { return t->rgb.s * 10 + t->z; }
inline Held_union        held_made         ()                             { return Held_union { { Starting () }, 7 }; }
inline Holding_either    either_held       ()                             { return Holding_either { { Starting () }, 6 }; }
inline int               size_of_either    (int which)
{
  switch (which)
  {
    case 1:  return (int) sizeof (Either_start);
    case 2:  return (int) sizeof (Either_preset);
    case 3:  return (int) sizeof (Either_two);
    case 4:  return (int) sizeof (Either_lower);
    case 5:  return (int) sizeof (Either_having);
    case 6:  return (int) sizeof (Either_unnamed);
    case 7:  return (int) sizeof (Tinted_by);
    case 8:  return (int) sizeof (Held_union);
    default: return (int) sizeof (Holding_either);
  }
}


/* A union which C++ constructs: one which declares a destructor or a copy constructor, or holds an object of a class
   which does. C++ passes and returns it through a hidden pointer, as it does such a structure, and no record of Ada
   is such a union (an unchecked union has a discriminant, which a type of convention CPP may not have), so C++ alone
   makes an object of it, and of a class which holds one. (Until 2026-12-18 a union was never asked whether C++
   constructs it: one which holds such an object was an unchecked union with a limited member, whose spec did not
   compile, and one which declares a destructor was passed and returned as a union of C is.)

   Where such a union leaves its destructor to the compiler, C++ deletes it, as the compiler cannot know which member
   is to be destroyed, and so that of each class which holds an object of the union: none of these has 'delete' or
   'destruct'. (Until then each was given both, and the wrapper did not compile, in upstream too.) */

#include <new>

inline int&              closings          ()                             { static int count = 0;   return count; }   /* What the destructors below have counted. */
inline int               closed            ()                             { return closings (); }

struct Closing             { Closing () : d (4) {}   ~Closing () { closings () += 1; }   int d; };

union  Told                { Closing c;   int i;   Told () : i (7) {}   ~Told () { closings () += 10; }   int doubled () const { return i * 2; } };   /* It declares its destructor. */
union  Texted              { std::string word;   int count;   Texted () { new (&word) std::string ("held"); }   ~Texted () { word.~basic_string ();   closings () += 1000; }   int length () const { return (int) word.size (); } };
struct Kinded              { union { Closing c;   double d; };   int kind;   Kinded () : d (1.5), kind (2) {}   ~Kinded () { closings () += 100; }   double number () const { return d; } };   /* The members of an anonymous union, of which one has a destructor. */
struct Holding_told        { Told t;   int z;   Holding_told () : z (9) {} };                 /* It holds such a union, whose destructor is the union's own. */

union  Untold              { Closing c;   int i; };                                          /* C++ deletes its destructor, */
union  Untold_two          { Closing two [2];   int i; };                                    /* for an array of such objects, */
union  Untold_text         { std::string s;   int i; };                                      /* for a string of the standard library, */
struct Untold_within       { union { Closing c;   int i; };   int z; };                      /* for a member of an anonymous union, */
struct Holding_untold      { Untold u;   int z; };                                           /* for a member whose destructor is deleted, */
struct Below_untold : Untold_within { int m; };                                              /* and for such a base. */
struct Refusing            { ~Refusing () = delete;   int r; };
struct Holding_refusing    { Refusing r;   int z; };                                         /* So it is with a member whose destructor is declared so. */

union  Told_default        { Closing* p;   int i;   ~Told_default () = default; };           /* These keep their destructor: nothing is to be destroyed, */
struct Closing_within      { union { int a;   float f; };   Closing c; };                    /* and the object with a destructor is no member of the union. */

inline Told              told_made         ()                             { return Told (); }
inline int               told_taken        (Told t)                       { return t.i; }
inline int               told_read         (const Told& t)                { return t.i; }
inline Untold*           untold_at         ()                             { alignas (Untold) static unsigned char room [sizeof (Untold)];   return new (room) Untold { Closing () }; }
inline int               untold_read       (const Untold* u)              { return u->c.d; }


/* What a class which C++ alone makes shows of its members is reached by functions, each of which returns a pointer to
   its member. The members of an anonymous union or structure are those of the class, for C++, and so are reached
   from it, to any depth; and a member whose class the binding cannot construct, which is storage alone in a record,
   is reached so too. (Until 2026-12-18 neither was reached: the class of an anonymous union has no name of C++, so
   it had a pointer and nothing else, and a member which is storage alone was passed over.) One of an anonymous union
   which is not public is not reached, as no wrapper can name it where access is not opened. */

struct Shaped
{
  struct { int w;   int h; };
  union  { struct { short a;   short b; };   long l; };
  Told   t;
  int    tag;

  Shaped () : l (0), tag (6)   { w = 3;   h = 4;   a = 1;   b = 2; }

  int area () const            { return w * h; }
  int pair () const            { return a * 10 + b; }
};

class Veiled
{
  union { int secret;   char c; };
  Told  t;
public:
  int   shown;

  Veiled () : secret (8), shown (4) {}
  int told () const            { return secret; }
};

class Barred               { Barred () : weight (2.5) {}   friend struct Vault;   public: ~Barred () {}   double weight; };   /* The binding cannot construct it, */
struct Vault               { char label;   Barred held;   Told t;   int coins;   Vault () : label ('v'), coins (7) {}   double weight () const { return held.weight; } };   /* so this member of it is storage alone. */


/* A class of the standard library is made as the standard has it: a 'std::reference_wrapper' has no default
   constructor, and a 'std::pair' and a 'std::tuple' are made with no argument where each of their arguments is, so
   C++ deletes the default constructor of a class which holds one that cannot be, or is derived from one. (Until
   2026-12-18 a 'std::array' alone was asked of, as its elements: each class of the first group below was given a
   constructor, which the wrapper called, and the wrapper did not compile, in upstream too.) */

#include <functional>
#include <utility>
#include <tuple>

struct Wrapping            { std::reference_wrapper<int> r;   int v; };
struct Paired_needing      { std::pair<int, Needing> p;   int v; };
struct Tupled_needing      { std::tuple<char, Needing> t;   int v;   ~Tupled_needing () {} };   /* (It says itself that C++ constructs it: whether a tuple is so is the library's choice.) */
struct Paired_deep         { std::pair<int, std::pair<char, Needing> > p;   int v; };
struct Below_paired : std::pair<int, Needing> { int z; };
struct Holding_wrapping    { Wrapping w;    int z; };

struct Paired_plain        { std::pair<int, int> p;   int v = 5; };                          /* These keep their constructor. */
struct Pointing_wrapping   { std::reference_wrapper<int>* p = nullptr;   int v = 6; };

inline Wrapping*         wrapping_at       ()                             { static int held = 4;   static Wrapping the { held, 3 };    return &the; }
inline int               wrapping_read     (const Wrapping* w)            { return w->r.get () * 10 + w->v; }
inline int               paired_read       (const Paired_plain* p)        { return p->p.first + p->p.second + p->v; }


/* A class which is named a friend may make an object of a class whose constructor is not public, and so may a class
   which is nested in the friend: C++ gives each of them its default constructor. (Until 2026-12-18 the parser kept no
   friend, and the tool took a class whose constructor is not public for one which no class that holds it can make:
   none of the five below was given a constructor, with nothing said.) A class which is no friend has none. */

struct Plainly;

class Befriended
{
  Befriended () : v (4) {}

  friend struct Friendly;      /* With the key of a class, */
  friend Plainly;              /* and with none, as C++11 has it. */
  friend struct Encloser;
  friend struct Racked;

public:
  int v;
};

struct Friendly            { Befriended b;   int after = 6; };
struct Plainly             { Befriended b;   int after = 7; };
struct Encloser            { struct Inside { Befriended b;   int after = 8; };   Inside held;   int z = 9; };     /* 'Inside' is within a friend. */
struct Racked              { Befriended many [2];   int after = 10; };
struct Holding_friendly    { Friendly f;   int z = 11; };

struct Estranged           { Befriended b;   int after; };                                    /* It is no friend, and has no constructor. */

inline int               friendly_sum      (const Friendly* f)            { return f->b.v * 10 + f->after; }
inline int               racked_sum        (const Racked* r)              { return r->many [0].v + r->many [1].v + r->after; }


/* A friend which is a parameter of a template ('friend T;') is the class which the instance gives for it: that class
   may make the object, and C++ gives it its default constructor. So it is for a template whose instance the interface
   file names ('Keyed<Key_holder>', with '%template'), and for one which it does not ('Keyed<Key_alone>', whose holder
   C++ alone makes). A class which the instance does not name is no friend. (Until 2026-12-18 such a friend was taken
   for the name of a class, which no class has, and neither holder was given a constructor.) */

template <class T> class Keyed
{
  Keyed () : key (4) {}
  friend T;

public:
  int key;
};

struct Key_holder          { Keyed<Key_holder> keyed;   int after = 6; };
struct Key_alone           { Keyed<Key_alone>  keyed;   int after = 7; };
struct Key_stranger        { Keyed<Key_holder> keyed;   int after; };                         /* It is no friend, and has no constructor. */

inline int               key_sum           (const Key_holder* h)          { return h->keyed.key * 10 + h->after; }
inline int               key_alone_sum     (const Key_alone*  a)          { return a->keyed.key * 10 + a->after; }


/* So with a class which is derived from a class that names it a friend: it may use the constructor and the destructor
   of that base which are private, and has those which C++ gives it, or which it declares. (Until 2026-12-18 the core,
   which keeps no friend and says whether a class below a base has a constructor, gave 'Descended' none, and so none
   to 'Further' and to 'Holding_descended'; and 'Scion', below a base whose destructor is private, was taken for a
   class which cannot be made, whatever it declares.) A class which is no friend has neither. */

class Founding
{
  Founding () : f (3) {}
  ~Founding () {}

  friend class  Descended;
  friend struct Scion;

public:
  int f;
};

class  Descended : public Founding { public: int d = 5; };                                  /* It declares neither. */
struct Scion     : Founding        { Scion () : s (6) {}   ~Scion () { closings () += 100; }   int s; };     /* It declares both. */
struct Further   : Descended       { int further = 7; };                                    /* Below a friend: it is made as 'Descended' is. */
struct Holding_descended           { Descended held;   int z = 8; };
struct Unrelated : Founding        { int u; };                                              /* No friend: C++ gives it neither. */

inline int               descended_sum     (const Descended* d)           { return d->f * 10 + d->d; }
inline int               scion_sum         (const Scion* s)               { return s->f * 10 + s->s; }
inline int               further_sum       (const Further* f)             { return f->f * 100 + f->d * 10 + f->further; }


/* Classes which are packed ('#pragma pack'). The preprocessor hands the pragma on to the parser, which notes on each
   class the packing that holds at its closing brace, and the record is laid out as GCC packs the class: no member,
   base class or pointer to a table is aligned to more than the packing. A class with a pointer to a table which is
   packed to less than a pointer is not aligned as a tagged type is, and is made by C++ alone. (Until 2026-12-18 the
   core handed no such pragma on, and the record of each class below was laid out as that of a class which is not
   packed: the check of the wrapper refused it. Found by the swig4ada GUI, in the records of CUPTI's activities.) */

struct Roomy  { long l;   char t; };                                     // A plain structure: of 16 bytes, aligned to 8.
struct Ending { Ending () : l (0), t (0) {}   long l;   char t; };       // Its tail is used by a class which is derived from it.

template <class T> struct Loose_slot { char c;   T value; };             // Not packed, wherever it is made an instance of.

#pragma pack(push, 1)

struct Squeezed                                                          // Of 13 bytes.
{
  char kind;   long start;   int id;

  long sum     () const   { return kind + start + id; }
  void advance (int by)   { start += by; }
};

struct On_plain : Roomy    { char c; };                                  // Of 17: its base is not aligned as its type is.
struct On_tail  : Ending   { char c;   int i; };                         // Of 14: 'c' is in the tail of its base.
struct Onward   : Squeezed { char after; };                              // Of 14: its base is packed itself.

template <class T> struct Slot { char c;   T value; };                   // Packed, wherever it is made an instance of.

struct Nesting                                                           // Classes within a packed class are packed too.
{
  char c;
  struct Deep { char d;   long m; }   deep;
  struct      { char e;   int  n; }   nameless;
  long k;
};

struct Worded { char c;   std::string word;   int n; };                  // A member of a class which C++ constructs, out of its alignment.

struct Tabled                                                            // Of 17 bytes, where a tagged type is aligned as a pointer is.
{
  virtual ~Tabled () {}
  virtual int weight () const   { return c + (int) l; }

  char c = 3;
  long l = 4;
};

struct Has_tabled { char c = 'h';   Tabled held; };                      // Which holds one.

#pragma pack(pop)


#pragma pack(push, 8)

struct Tabled_8                                                          // As it is with no packing.
{
  virtual ~Tabled_8 () {}
  virtual int weight () const   { return c + (int) l; }

  char c = 5;
  long l = 6;
};

struct Under_8 { Loose_slot<int> held;   char after; };                  // An instance which is made here is not packed.

#pragma pack(pop)


inline Squeezed squeezed_made   (char kind, long start, int id)    { Squeezed s;   s.kind = kind;   s.start = start;   s.id = id;   return s; }
inline long     squeezed_taken  (Squeezed s)                       { return s.sum (); }
inline long     squeezed_read   (const Squeezed& s)                { return s.sum (); }
inline void     on_plain_fill   (On_plain& o)                      { o.l = 1000;   o.t = 't';   o.c = 'c'; }
inline long     on_plain_sum    (const On_plain& o)                { return o.l + o.t + o.c; }
inline void     on_tail_fill    (On_tail& o)                       { o.l = 2000;   o.t = 't';   o.c = 'c';   o.i = 20; }
inline long     on_tail_sum     (const On_tail& o)                 { return o.l + o.t + o.c + o.i; }
inline void     onward_fill     (Onward& o)                        { o.kind = 'k';   o.start = 3000;   o.id = 30;   o.after = 'a'; }
inline long     onward_sum      (const Onward& o)                  { return o.sum () + o.after; }
inline void     nesting_fill    (Nesting& n)                       { n.c = 'c';   n.deep.d = 'd';   n.deep.m = 4000;   n.nameless.e = 'e';   n.nameless.n = 40;   n.k = 5000; }
inline long     nesting_sum     (const Nesting& n)                 { return n.c + n.deep.d + n.deep.m + n.nameless.e + n.nameless.n + n.k; }
inline int      worded_length   (const Worded& w)                  { return (int) w.word.size () + w.c + w.n; }
inline int      tabled_weighed  (const Tabled& t)                  { return t.weight (); }
inline int      held_weighed    (const Has_tabled& h)              { return h.c + h.held.weight (); }
inline int      tabled_8_weighed (const Tabled_8& t)               { return t.weight (); }

inline int      size_of_squeezed (int which)
{
  switch (which)
  {
    case  1: return (int) sizeof (Squeezed);
    case  2: return (int) sizeof (On_plain);
    case  3: return (int) sizeof (On_tail);
    case  4: return (int) sizeof (Onward);
    case  5: return (int) sizeof (Slot<int>);
    case  6: return (int) sizeof (Slot<double>);
    case  7: return (int) sizeof (Loose_slot<int>);
    case  8: return (int) sizeof (Nesting);
    case  9: return (int) sizeof (Worded);
    case 10: return (int) sizeof (Tabled);
    case 11: return (int) sizeof (Tabled_8);
    default: return (int) sizeof (Under_8);
  }
}


// The layout which an attribute states (2026-12-18): 'packed', and 'aligned' or 'alignas'. Until then neither was read.
// 'packed' is of the members of a class alone: G++ packs neither its base classes, nor a member which is a class that
// is no plain structure ('ignoring packed attribute because of unpacked non-POD field'), nor a reference.

struct At_plain    { long l;   char t; };                                                 // A plain structure,
struct At_made     { long l = 1;   char t = 2;   At_made () {} };                          // and a class which is none.

struct At_packed   { char c;   long l;   int i; } __attribute__ ((packed));              // Of 13.
struct __attribute__ ((packed)) At_leading { char c;   double d;   long sum () const   { return c + (long) d; } };

class __attribute__ ((packed)) At_class                                                   // Which C++ constructs: of 9.
{
public:
  At_class () : c ('c'), l (9) {}

  char c;
  long l;
};

struct alignas (16) At_aligned   { char c;   int i; };                                    // Of 16,
struct              At_aligned_8 { char c; } __attribute__ ((aligned (8)));               // of 8,
struct alignas (8) __attribute__ ((packed)) At_both { char c;   long l;   int i; };      // and of 16, with 'l' at 1.

struct At_derived  : At_made  { char d;   int i; } __attribute__ ((packed));             // Of 16: its base is not packed, and 'd' is in the tail of it.
struct At_on_plain : At_plain { char d;   int i; } __attribute__ ((packed));             // Of 24: 'd' follows the whole of a plain base.
struct At_on       : At_packed { char after; };                                           // Of 14: its base is packed.

struct At_holds    { char c;   At_plain p;   At_made m;   char e;   long after; } __attribute__ ((packed));     // 'p' is packed, 'm' is not.
struct At_text     { char c;   std::string text;   char e;   long after; } __attribute__ ((packed));            // Nor is a string.
struct At_holder   { char c;   At_packed p;   At_aligned a;   char d; };                  // Not packed: of 48, and aligned to 16.

template <class T> struct __attribute__ ((packed)) At_slot { char c;   T value; };

struct At_tabled                                                                          // Its pointer to the table is packed too: it is
{                                                                                         // of 17 bytes, and C++ alone makes it.
  virtual ~At_tabled () {}
  virtual int weight () const   { return c + (int) l; }

  char c = 3;
  long l = 4;
} __attribute__ ((packed));

struct At_refers                                                                          // G++ packs no reference: C++ alone makes it.
{
  At_refers (int& to) : c ('c'), r (to), e ('e') {}

  char c;
  int& r;
  char e;
} __attribute__ ((packed));

struct At_member   { char c;   alignas (8) char d;   char e; };                           // An alignment of a member, which is followed.

inline void   at_packed_fill   (At_packed& p)             { p.c = 'c';   p.l = 5000000000L;   p.i = 55; }
inline long   at_packed_sum    (const At_packed& p)       { return p.c + p.l + p.i; }
inline void   at_both_fill     (At_both& b)               { b.c = 'c';   b.l = 7000000000L;   b.i = 77; }
inline void   at_derived_fill  (At_derived& d)            { d.l = 1000;   d.t = 't';   d.d = 'd';   d.i = 10; }
inline long   at_derived_sum   (const At_derived& d)      { return d.l + d.t + d.d + d.i; }
inline void   at_on_plain_fill (At_on_plain& o)           { o.l = 2000;   o.t = 't';   o.d = 'd';   o.i = 20; }
inline void   at_on_fill       (At_on& o)                 { at_packed_fill (o);   o.after = 'a'; }
inline void   at_holds_fill    (At_holds& h)              { h.c = 'c';   h.p.l = 3000;   h.p.t = 'p';   h.m.l = 4000;   h.m.t = 'm';   h.e = 'e';   h.after = 5000; }
inline long   at_holds_sum     (const At_holds& h)        { return h.c + h.p.l + h.p.t + h.m.l + h.m.t + h.e + h.after; }
inline void   at_text_fill     (At_text& t)               { t.c = 'c';   t.text = "text";   t.e = 'e';   t.after = 6000; }
inline long   at_text_sum      (const At_text& t)         { return t.c + (long) t.text.size () + t.e + t.after; }
inline void   at_holder_fill   (At_holder& h)             { h.c = 'c';   at_packed_fill (h.p);   h.a.c = 'a';   h.a.i = 16;   h.d = 'd'; }
inline int    at_tabled_weight (const At_tabled& t)       { return t.weight (); }
inline int    at_refers_sum    (const At_refers& r)       { return r.c + r.r + r.e; }
inline void   at_member_fill   (At_member& m)             { m.c = 'c';   m.d = 'd';   m.e = 'e'; }

inline int at_size_of (int which)
{
  switch (which)
  {
    case  1: return (int) sizeof (At_packed);
    case  2: return (int) sizeof (At_leading);
    case  3: return (int) sizeof (At_class);
    case  4: return (int) sizeof (At_aligned);
    case  5: return (int) sizeof (At_aligned_8);
    case  6: return (int) sizeof (At_both);
    case  7: return (int) sizeof (At_derived);
    case  8: return (int) sizeof (At_on_plain);
    case  9: return (int) sizeof (At_on);
    case 10: return (int) sizeof (At_holds);
    case 11: return (int) sizeof (At_text);
    case 12: return (int) sizeof (At_holder);
    case 13: return (int) sizeof (At_slot<double>);
    default: return (int) sizeof (At_tabled);
  }
}

inline int at_alignment_of (int which)
{
  switch (which)
  {
    case  1: return (int) alignof (At_packed);
    case  4: return (int) alignof (At_aligned);
    case  5: return (int) alignof (At_aligned_8);
    case  6: return (int) alignof (At_both);
    case  7: return (int) alignof (At_derived);
    case 10: return (int) alignof (At_holds);
    default: return (int) alignof (At_holder);
  }
}


// The same attributes in the form of the standard, of C++11 and of C23 ('[[gnu::packed]]'). (Until 2026-12-18 the
// scanner passed over what double square brackets hold, as upstream does: each class below which an attribute lays
// out was bound as one with none, and failed its check of layout.) An attribute of another kind says nothing of the
// layout, and one which is of a member, or which lets a member have no place of its own, leaves the class to C++.

struct [[gnu::packed]] Std_packed                    { char c;   long l;   int i; };            // Of 13.
struct [[gnu::packed, gnu::aligned (4)]] Std_both    { char c;   long l; };                     // Of 12.
struct [[using gnu: packed, aligned (2)]] Std_using  { char c;   long l; };                     // Of 10.
struct [[gnu::aligned (16)]] Std_aligned             { char c;   int i; };                      // Of 16.
struct [[maybe_unused]] [[gnu::packed]] Std_second   { char c;   double d; };                   // Of 9: the second pair of brackets.
struct [[maybe_unused]] Std_plain                    { char c;   long l; };                     // Of 16: it says nothing of the layout.

class [[gnu::packed]] Std_class                                                                 // Which C++ constructs: of 9.
{
public:
  Std_class () : c ('s'), l (7) {}
  long sum () const   { return c + l; }

  char c;
  long l;
};

struct Std_empty                                     {};
struct Std_unplaced                                  { [[no_unique_address]] Std_empty e;   int i = 6; };     // Of 4: 'e' has no place of its own.
struct Std_member                                    { char c = 'c';   [[gnu::aligned (8)]] char d = 'd'; };  // An alignment of a member, followed.

inline void   std_packed_fill   (Std_packed& p)            { p.c = 'c';   p.l = 5000000000L;   p.i = 55; }
inline long   std_packed_sum    (const Std_packed& p)      { return p.c + p.l + p.i; }
inline long   std_both_sum      (const Std_both& b)        { return b.c + b.l; }
inline long   std_using_sum     (const Std_using& u)       { return u.c + u.l; }
inline double std_second_sum    (const Std_second& s)      { return s.c + s.d; }
inline int    std_unplaced_read (const Std_unplaced* u)    { return u->i; }
inline int    std_member_read   (const Std_member* m)      { return m->c + m->d; }

inline int std_size_of (int which)
{
  switch (which)
  {
    case  1: return (int) sizeof (Std_packed);
    case  2: return (int) sizeof (Std_both);
    case  3: return (int) sizeof (Std_using);
    case  4: return (int) sizeof (Std_aligned);
    case  5: return (int) sizeof (Std_second);
    case  6: return (int) sizeof (Std_plain);
    case  7: return (int) sizeof (Std_class);
    case  8: return (int) sizeof (Std_unplaced);
    default: return (int) sizeof (Std_member);
  }
}

inline int std_alignment_of (int which)
{
  switch (which)
  {
    case  1: return (int) alignof (Std_packed);
    case  2: return (int) alignof (Std_both);
    case  3: return (int) alignof (Std_using);
    default: return (int) alignof (Std_aligned);
  }
}


// An enumeration which an attribute packs is of the smallest integer type which holds its literals. One with a scope,
// or with an underlying type which is stated, is of that type whatever the attribute says. (Until 2026-12-18 the
// attribute was not read of an enumeration, which was of the size of an 'int': the wrapper of a class which held one
// did not compile, and one whose attribute stood within a class left that class to C++.)

enum Pk_small { PK_LOW, PK_HIGH = 200 } __attribute__ ((packed));                               // Of one byte.
enum [[gnu::packed]] Pk_standard { PK_FIRST = -2, PK_SECOND = 90 };                             // Of one, with a sign.
enum class __attribute__ ((packed)) Pk_scoped { pk_dim, pk_bright = 7 };                        // Of four: an 'int' is its type.
enum __attribute__ ((packed)) Pk_based : short { PK_SHORT_A, PK_SHORT_B = 5 };                  // Of two: its type is stated.
namespace pk_space { enum Pk_spaced { PK_NEAR, PK_FAR = 300 } __attribute__ ((packed)); }       // Of two.

struct Pk_holder
{
  enum Kind { PK_PLAIN, PK_FANCY = 3 } __attribute__ ((packed));                                // Of one byte, and of the class.

  char                c;
  Pk_small            s;
  Pk_standard         t;
  Pk_scoped           scoped;
  Pk_based            based;
  pk_space::Pk_spaced spaced;
  Kind                kind;
  char                last;
};

struct Pk_switch { enum { PK_OFF, PK_ON } __attribute__ ((packed)) state;   char after; };      // Of two bytes: its attribute is of the enumeration.

inline void pk_holder_fill (Pk_holder& h)
{
  h.c = 'c';   h.s = PK_HIGH;   h.t = PK_FIRST;   h.scoped = Pk_scoped::pk_bright;   h.based = PK_SHORT_B;   h.spaced = pk_space::PK_FAR;
  h.kind = Pk_holder::PK_FANCY;   h.last = 'l';
}

inline long pk_holder_sum (const Pk_holder& h)
{
  return h.c + (long) h.s + (long) h.t + (long) h.scoped + (long) h.based + (long) h.spaced + (long) h.kind + h.last;
}

inline Pk_holder::Kind pk_kind_next     (Pk_holder::Kind k)      { return k == Pk_holder::PK_PLAIN ? Pk_holder::PK_FANCY : Pk_holder::PK_PLAIN; }
inline Pk_standard     pk_standard_next (Pk_standard t)          { return t == PK_FIRST ? PK_SECOND : PK_FIRST; }
inline int             pk_switch_sum    (const Pk_switch& s)     { return (int) s.state * 100 + s.after; }

inline int pk_size_of (int which)
{
  switch (which)
  {
    case  1: return (int) sizeof (Pk_small);
    case  2: return (int) sizeof (Pk_standard);
    case  3: return (int) sizeof (Pk_scoped);
    case  4: return (int) sizeof (Pk_based);
    case  5: return (int) sizeof (pk_space::Pk_spaced);
    case  6: return (int) sizeof (Pk_holder::Kind);
    case  7: return (int) sizeof (Pk_holder);
    default: return (int) sizeof (Pk_switch);
  }
}


// A typedef which states an alignment makes a type of that alignment, and a member of it is placed so. (Until
// 2026-12-18 nothing was read of the attribute of a typedef: a class with such a member failed its check of layout,
// and one within which the typedef stood was left to C++.)

typedef long  Ta_loose   __attribute__ ((aligned (1)));                                         // Of eight bytes, aligned as a byte is.
typedef float Ta_vec [4] __attribute__ ((aligned (16)));                                        // An array which is aligned to sixteen.

struct Ta_scoped { typedef long Inner __attribute__ ((aligned (1)));   char c;   Inner l;   char d; };      // Of 10: the typedef is of the class.

struct Ta_made                                                                                  // Which C++ constructs: of 10.
{
  Ta_made () : c ('m'), l (5), d ('e') {}
  long sum () const   { return c + l + d; }

  char     c;
  Ta_loose l;
  char     d;
};

union  Ta_either { char c;   Ta_vec v; };                                                       // Of 16, aligned to sixteen.

#pragma pack (push, 1)
struct Ta_packed { char c;   Ta_vec v;   Ta_loose l;   char d; };                               // Of 26: the packing places each.
#pragma pack (pop)

inline void   ta_scoped_fill (Ta_scoped& s)            { s.c = 'c';   s.l = 5000000000L;   s.d = 'd'; }
inline long   ta_scoped_sum  (const Ta_scoped& s)      { return s.c + s.l + s.d; }
inline double ta_either_sum  (const Ta_either& e)      { return (double) e.v [0] + e.v [1] + e.v [2] + e.v [3]; }
inline void   ta_packed_fill (Ta_packed& p)            { p.c = 'c';   p.v [0] = 0.5f;   p.v [1] = 1.5f;   p.v [2] = 2.5f;   p.v [3] = 3.5f;   p.l = 77;   p.d = 'd'; }
inline double ta_packed_sum  (const Ta_packed& p)      { return p.c + (double) p.v [0] + p.v [1] + p.v [2] + p.v [3] + p.l + p.d; }

inline int ta_size_of (int which)
{
  switch (which)
  {
    case  1: return (int) sizeof (Ta_scoped);
    case  2: return (int) sizeof (Ta_made);
    case  3: return (int) sizeof (Ta_either);
    default: return (int) sizeof (Ta_packed);
  }
}


// The structure of a typedef which states an alignment after its name is of a size which need be no multiple of that
// alignment, and C++ alone makes it. G++ 16 compiles no 'new' of such a type from C++20 ("size of array element is not
// a multiple of its alignment"), so the wrapper has the compiler say whether the size is such a one, and asks its
// storage then as that 'new' would ask it. (Until 2026-12-30 the wrapper wrote 'new T ()' of each, and did not
// compile: that of '<pthread.h>' did not, for its '__pthread_unwind_buf_t'.)

typedef struct { long kept [13]; }     Tu_unwound __attribute__ ((__aligned__));          // Of 104 bytes, aligned to sixteen.
typedef struct { long kept [14]; }     Tu_whole   __attribute__ ((__aligned__));          // Of 112, a multiple: 'new' makes it.
typedef struct { char c;   int i; }    Tu_small   __attribute__ ((aligned (16)));         // Of 8, aligned to sixteen.
typedef struct { char c;   int i; }    Tu_wide    __attribute__ ((aligned (64)));         // Of 8, aligned to sixty-four: to more than 'new' gives by itself.

inline long tu_unwound_sum   (const Tu_unwound *u)     { long sum = 0;   for (int i = 0; i < 13; i++)   sum += u->kept [i];   return sum; }
inline long tu_whole_sum     (const Tu_whole   *w)     { long sum = 0;   for (int i = 0; i < 14; i++)   sum += w->kept [i];   return sum; }
inline int  tu_small_sum     (const Tu_small   *s)     { return s->c + s->i; }
inline int  tu_wide_sum      (const Tu_wide    *w)     { return w->c + w->i; }

inline int  tu_unwound_aside (const Tu_unwound *u)     { return (int) ((unsigned long) u % alignof (Tu_unwound)); }     // How far it is from a place of its alignment.
inline int  tu_whole_aside   (const Tu_whole   *w)     { return (int) ((unsigned long) w % alignof (Tu_whole)); }
inline int  tu_small_aside   (const Tu_small   *s)     { return (int) ((unsigned long) s % alignof (Tu_small)); }
inline int  tu_wide_aside    (const Tu_wide    *w)     { return (int) ((unsigned long) w % alignof (Tu_wide)); }

inline int tu_size_of (int which)
{
  switch (which)
  {
    case  1: return (int) sizeof (Tu_unwound);
    case  2: return (int) sizeof (Tu_whole);
    case  3: return (int) sizeof (Tu_small);
    default: return (int) sizeof (Tu_wide);
  }
}

inline int tu_alignment_of (int which)
{
  switch (which)
  {
    case  1: return (int) alignof (Tu_unwound);
    case  2: return (int) alignof (Tu_whole);
    case  3: return (int) alignof (Tu_small);
    default: return (int) alignof (Tu_wide);
  }
}


// Members whose names differ by their case alone, which are one name of Ada: the later of two is prefixed, as is a
// member of the name of a base class of its record. (Until 2026-12-18 each was declared by its name, and the spec did
// not compile.)

struct Cased_root                 { int r; };
struct Cased_leaf : Cased_root    { int cased_root;   int Cased_Root;   int leaf;   int Leaf; };     // The base is a component of the record.
struct Cased_made                 { Cased_made () : x (1), X (2) {}   int x;   int X; };

#pragma pack (push, 1)
struct Cased_tabled               { virtual ~Cased_tabled () {}   char c = 'c';   long reach = 3;   long Reach = 4; };     // C++ alone makes it: a function reaches each member.
#pragma pack (pop)

struct Cased_base                 { virtual ~Cased_base () {}   int val = 1; };
struct Cased_derived : Cased_base { int Val = 2;   int other = 3;   int Other = 4; };                // A type extension, whose members are functions.

inline void cased_leaf_fill   (Cased_leaf& l)            { l.r = 1;   l.cased_root = 2;   l.Cased_Root = 3;   l.leaf = 4;   l.Leaf = 5; }
inline int  cased_leaf_sum    (const Cased_leaf& l)      { return l.r * 10000 + l.cased_root * 1000 + l.Cased_Root * 100 + l.leaf * 10 + l.Leaf; }
inline int  cased_made_sum    (const Cased_made& m)      { return m.x * 10 + m.X; }
inline long cased_tabled_sum  (const Cased_tabled& t)    { return t.reach * 10 + t.Reach; }
inline int  cased_derived_sum (const Cased_derived& d)   { return d.val * 1000 + d.Val * 100 + d.other * 10 + d.Other; }


/* A pointer to a member which is constant ('int Mp_target::* const'), with a name: as a member, as a parameter and as
   the result of a function. The class is laid out as with one which is not constant, and the parameter and the result
   are the pointer. (Until 2026-12-18 each was a syntax error, which ended the run, in upstream too: the parser had
   the qualifier where the declarator has no name, and within brackets, alone.) */

struct Mp_target { int first;   int second;   int * link;   int twice () const   { return 2 * first; } };

struct Mp_holder
{
  char                       lead;
  int Mp_target::*           free_one;                    // One which is not constant, beside them.
  int Mp_target::* const     fixed_one;
  int * Mp_target::* const   fixed_link;                  // A constant pointer to a member which is a pointer.
  int (Mp_target::* const    fixed_call) () const;        // A constant pointer to a member function, which was read.
  int                        after;

  Mp_holder () : lead ('m'), free_one (&Mp_target::first), fixed_one (&Mp_target::second), fixed_link (&Mp_target::link),
                 fixed_call (&Mp_target::twice), after (9)   {}
};

inline int                    mp_size_of_holder ()                                               { return sizeof (Mp_holder); }
inline int                    mp_read           (const Mp_target& t, const Mp_holder& h)         { return t.*(h.free_one) + 10 * t.*(h.fixed_one) + 100 * (t.*(h.fixed_call)) () + 1000 * h.after + 10000 * *(t.*(h.fixed_link)); }
inline int                    mp_read_by        (const Mp_target& t, int Mp_target::* const by)  { return t.*by; }
inline int Mp_target::* const mp_which          ()                                               { return &Mp_target::second; }


// An alias states an alignment as a typedef does, after its type or after its name, and one which is no number is
// worked out. (Until 2026-12-18 nothing was read of the attribute of an alias: each class here failed its check of
// layout, so the wrapper did not compile, and a class within which the alias stood was left to C++.)
constexpr int ua_four = 4;
using Ua_loose  = long __attribute__ ((aligned (1)));                                           // Of eight bytes, aligned as a byte is.
using Ua_early  __attribute__ ((aligned (2))) = long;                                           // The attribute follows the name.
using Ua_worked = double __attribute__ ((aligned (ua_four / 2)));                               // Worked out: two.
using Ua_plain  = long;                                                                         // One which states none, after those which do.
template <class T> using Ua_any = T __attribute__ ((aligned (1)));                              // Which G++ does not apply.
using Ua_after  = long;                                                                         // Nor does it reach the alias which follows.
struct Ua_short { short s; };
using Ua_asked  = long __attribute__ ((aligned (alignof (Ua_short))));                          // That of a class, which is not worked out.
using Ua_known  = long __attribute__ ((aligned (alignof (short))));                             // That of a number, which is.

struct Ua_holds   { char c;   Ua_loose l;   char d;   Ua_early e;   Ua_worked w;   Ua_plain p;   Ua_after a; };     // Of 48.
struct Ua_scoped  { using Within = long __attribute__ ((aligned (2)));   using Whole = long;   char c;   Within i;   Whole p; };     // Of 24.
struct Ua_base    { int n;   int twice () const { return 2 * n; } };
struct Ua_derived : Ua_base                                                                     // Of 16: a using declaration is no alias.
{
  using Ua_base::twice;
  using Wide = short __attribute__ ((aligned (8)));

  char c;
  Wide w;
};
struct Ua_unknown { char c;   Ua_asked v; };                                                    // Of 10: C++ makes it.
struct Ua_numbers { char c;   Ua_known v; };                                                    // Of 10.

inline void   ua_holds_fill   (Ua_holds& h)            { h.c = 'c';   h.l = 5000000000L;   h.d = 'd';   h.e = 6;   h.w = 2.5;   h.p = 7;   h.a = 8; }
inline double ua_holds_sum    (const Ua_holds& h)      { return h.c + h.l + h.d + h.e + h.w + h.p + h.a; }
inline long   ua_scoped_sum   (const Ua_scoped& s)     { return s.c + s.i + s.p; }
inline long   ua_derived_sum  (const Ua_derived& d)    { return d.n + d.c + d.w; }
inline void   ua_unknown_fill (Ua_unknown& u)          { u.c = 'c';   u.v = 41; }
inline long   ua_unknown_sum  (const Ua_unknown& u)    { return u.c + u.v; }
inline long   ua_numbers_sum  (const Ua_numbers& u)    { return u.c + u.v; }

inline int ua_size_of (int which)
{
  switch (which)
  {
    case 1:  return (int) sizeof (Ua_holds);
    case 2:  return (int) sizeof (Ua_scoped);
    case 3:  return (int) sizeof (Ua_derived);
    case 5:  return (int) sizeof (Ua_numbers);
    default: return (int) sizeof (Ua_unknown);
  }
}


// An enumeration whose underlying type is not known is of a size which is not known: a class which holds one is
// made by C++. (Until 2026-12-18 it was laid out as an 'int' is, and its class failed its check of layout, so the
// wrapper did not compile.)
#ifndef SWIG
typedef unsigned char eu_unseen_t;                                                              // Which the interface does not show.
#endif
enum class Eu_hidden : eu_unseen_t { first, second };                                           // Of one byte.
enum class Eu_shown  : unsigned char { first, second };                                         // Of one byte too, as Ada knows.

struct Eu_holds { char c;   Eu_hidden e;   short s;   int n; };                                  // Of 8, and of 16 were the enumeration an 'int'.
struct Eu_knows { char c;   Eu_shown  e;   short s;   int n; };                                  // Of 8: a record.

inline void eu_holds_fill (Eu_holds& h)            { h.c = 'c';   h.e = Eu_hidden::second;   h.s = 300;   h.n = 70000; }
inline bool eu_is_second  (const Eu_holds& h)      { return h.e == Eu_hidden::second; }
inline long eu_holds_sum  (const Eu_holds& h)      { return h.c + (int) h.e + h.s + h.n; }
inline long eu_knows_sum  (const Eu_knows& k)      { return k.c + (int) k.e + k.s + k.n; }
inline int  eu_size_of    (int which)              { return which == 1 ? (int) sizeof (Eu_holds) : (int) sizeof (Eu_knows); }


// An object of an enumeration whose size is not known is one which Ada does not reach: the type of Ada is of the size
// of an 'int', and this enumeration is of one byte. A variable of it, and what takes or returns a pointer or a
// reference to one, are left out, each with a warning, and a member which is a pointer to one only reserves its
// storage. A virtual function which returns or takes one by value is called through its function of the wrapper,
// which converts the value: it is no primitive of its type, and a place holder has its place. (Until 2026-12-18 each
// was bound, Ada read and wrote four bytes of the object, and a dispatching call passed the value as Ada has it.)
struct Eu_keeps
{
   static inline Eu_hidden shared = Eu_hidden::second;

   char       c;
   Eu_hidden* where;
   int        n;

   Eu_keeps ()             : c ('k'), where (&shared), n (40) {}
   Eu_keeps (Eu_hidden* p) : c ('k'), where (p),       n (41) {}

   void      point_at (Eu_hidden& r)      { where = &r; }
   Eu_hidden held     () const            { return *where; }
   int       number   (Eu_hidden v) const { return (int) v + n; }
};

struct Eu_shape
{
   virtual ~Eu_shape () {}

   virtual Eu_hidden kind  () const             { return Eu_hidden::first; }
   virtual int       weigh (Eu_hidden v) const  { return 10 + (int) v; }
   virtual int       reach (const Eu_hidden* p) { return (int) *p; }
   virtual int       sides () const             { return 0; }
};

struct Eu_round : Eu_shape
{
   Eu_hidden kind  () const override            { return Eu_hidden::second; }
   int       weigh (Eu_hidden v) const override { return 20 + (int) v; }
   int       sides () const override            { return 1; }
};

inline Eu_shape* eu_new_round  ()                  { return new Eu_round; }
inline int       eu_kind_of    (const Eu_shape& s) { return (int) s.kind (); }
inline int       eu_keeps_size ()                  { return (int) sizeof (Eu_keeps); }


// A class with an array of pointers to itself, of a typedef which it declares, and a structure nested in it which has one
// of that typedef too: the class holds the structure, so the structure sees the class through a limited view. (Until
// 2026-12-19 neither spec compiled, as that of an array of two dimensions did not.)
//
class Ow_crew
{
public:
   typedef Ow_crew* crews_t [2];

   struct Ow_shift
   {
      crews_t  on;
      Ow_crew* by_day [2][2];
   };

   int      number;
   crews_t  mates;
   Ow_crew* rows [2][2];
   Ow_shift shift;
};

inline Ow_crew* ow_crew_at (int which)
{
   static Ow_crew crews [3];

   for (int i = 0; i < 3; i++)   crews [i].number = i + 1;

   crews [0].mates        [1]    = &crews [1];
   crews [0].rows         [0][1] = &crews [2];
   crews [0].shift.on     [0]    = &crews [1];
   crews [0].shift.by_day [1][0] = &crews [2];

   return &crews [which];
}

inline int ow_crew_size  ()                   { return (int) sizeof (Ow_crew); }
inline int ow_crew_shift ()                   { return (int) offsetof (Ow_crew, shift); }
inline int ow_on_shift   (const Ow_crew& c)   { return c.shift.on [1]->number + 10 * c.mates [0]->number; }

// One of a class with virtual functions, whose pointer types are declared apart from its others: the array of such arrays,
// which each typedef of an array is given, was declared ahead of the typedef until then, with a member of it or with none.
//
class Ow_link
{
public:
   typedef Ow_link* links_t [2];

   Ow_link (int weight) : own_weight (weight), links () {}
   virtual ~Ow_link () {}

   virtual int weight () const   { return own_weight; }

   int     own_weight;
   links_t links;
};

inline Ow_link* ow_new_link    (int weight)              { return new Ow_link (weight); }
inline int      ow_links_weigh (Ow_link::links_t links)  { return links [0]->weight () + 10 * links [1]->weight (); }
inline int      ow_next_weight (const Ow_link& link)     { return link.links [1]->weight (); }

// A pointer and a reference to a typedef of an array of no length, which a class declares, and one of a template: each is a
// pointer to the first element of the array. (Until 2026-12-19 a member was an access to an array with no bounds, of two
// addresses, so that the record was not laid out as the class is, and the specs of the functions did not compile.)
//
class Pn_strip
{
public:
   typedef int cells_t [];

   Pn_strip (int first);
   virtual ~Pn_strip () {}

   virtual cells_t* given  ()                               { return cells; }
   virtual int      second (const cells_t& of) const        { return of [1]; }
   cells_t&         same   (cells_t& of)                    { return of; }

   int      own [3];
   cells_t* cells;
   int      after;
};

inline Pn_strip::Pn_strip (int first) : own {first, first + 1, first + 2}, cells (reinterpret_cast <cells_t*> (&own)), after (first * 2) {}

template <class T> struct Pn_box
{
   typedef T items_t [];

   char     tag;
   items_t* items;
   int      after;

   int last (int count) const   { return static_cast <int> ((*items) [count - 1]); }
};

inline int pn_strip_size  ()                     { return (int) sizeof (Pn_strip); }
inline int pn_strip_after ()                     { return (int) offsetof (Pn_strip, after); }
inline int pn_box_size    ()                     { return (int) sizeof (Pn_box <short>); }
inline int pn_box_after   ()                     { return (int) offsetof (Pn_box <short>, after); }
inline int pn_strip_cell  (const Pn_strip& s)    { return (*s.cells) [2] + 100 * s.after; }

#ifdef SWIG
%template (Pn_box_short) Pn_box <short>;
#endif


//  A typedef of an enumeration which names its underlying type where it is declared, ahead of its definition. (Until
//  2026-12-19 it was taken for a class which is never defined: the class which has one was made by C++ alone, and one whose
//  typedef has its own name lost its literals.)
//
enum Fw_grade : short;
typedef enum Fw_grade Fw_grade;
enum Fw_grade : short { fw_poor = -2, fw_good = 300 };

enum class Fw_reach : long long;
typedef Fw_reach Fw_reach_t;
enum class Fw_reach : long long { fw_near = 1, fw_far = 5000000000 };

class Fw_report
{
public:
   enum Kind : unsigned char;
   typedef enum Kind Kind_t;
   enum Kind : unsigned char { fw_draft = 1, fw_final = 200 };

   char       c     = 'c';
   Fw_grade   grade = fw_good;
   Kind_t     kind  = fw_final;
   Fw_reach_t reach = Fw_reach::fw_far;
   short      after = 6;

   Fw_report () {}
   virtual ~Fw_report () {}
   virtual Fw_grade   graded  (Fw_grade given)              { Fw_grade was = grade;   grade = given;   return was; }
   virtual Fw_reach_t reached (const Fw_reach_t& given)     { return given == reach ? Fw_reach::fw_near : reach; }
   Kind_t             other   (Kind given) const            { return given == fw_draft ? fw_final : fw_draft; }
};

inline int fw_report_size  ()                       { return (int) sizeof   (Fw_report); }
inline int fw_report_place (int which)              { return (int) (which == 1 ? offsetof (Fw_report, grade) : which == 2 ? offsetof (Fw_report, kind) : which == 3 ? offsetof (Fw_report, reach) : offsetof (Fw_report, after)); }
inline int fw_report_sum   (const Fw_report& r)     { return (int) r.grade + 1000 * (int) r.kind + 1000000 * (int) r.reach + r.after; }


/* Empty classes, of which a class holds two or more: no two have one address, so C++ moves what would be where another is. */

struct Uncopied                              {};
struct Uncopied_part  : Uncopied             { int n = 7; };
struct Uncopied_whole : Uncopied             { Uncopied_part part;   int m = 8; };
struct Uncopied_row   : Uncopied             { Uncopied_part parts [2];   short s = 9; };
struct Uncopied_after : Uncopied_part        { Uncopied own;   char c = 'c'; };
struct Uncopied_left  : Uncopied             {};
struct Uncopied_right : Uncopied             {};
struct Uncopied_both  : Uncopied_left, Uncopied_right { char c = 'b'; };
struct Uncopied_table : Uncopied             { virtual ~Uncopied_table () {}   virtual int kind () { return 3; }   int n = 5; };
struct Uncopied_owner : Uncopied             { Uncopied_table table;   int m = 6; };

inline int uncopied_place (int which)
{
   switch (which)
   {
      case 1: return (int) offsetof (Uncopied_whole, part);
      case 2: return (int) offsetof (Uncopied_whole, m);
      case 3: return (int) offsetof (Uncopied_row,   parts);
      case 4: return (int) offsetof (Uncopied_row,   s);
      case 5: return (int) offsetof (Uncopied_after, own);
      case 6: return (int) offsetof (Uncopied_after, c);
      case 7: return (int) offsetof (Uncopied_both,  c);
      case 8: return (int) offsetof (Uncopied_owner, table);
      case 9: return (int) offsetof (Uncopied_owner, m);
   }
   return -1;
}

inline int uncopied_size (int which)
{
   return (int) (which == 1 ? sizeof (Uncopied_whole) : which == 2 ? sizeof (Uncopied_row)  : which == 3 ? sizeof (Uncopied_after)
                                                      : which == 4 ? sizeof (Uncopied_both) : sizeof (Uncopied_owner));
}

inline int uncopied_sum (const Uncopied_whole &w, const Uncopied_row &r)   { return w.part.n + 10 * w.m + 100 * r.parts [1].n + 1000 * r.s; }


/* Constructors which are left to the compiler: whether a derived class begins in the tail of its base depends on the standard of C++. */

struct Left_both     { Left_both () = default;   Left_both (const Left_both &) = default;   int n;   char c; };
struct Left_copy     { Left_copy (const Left_copy &) = default;   int n;   char c; };
struct Left_explicit { explicit Left_explicit () = default;   int n;   char c; };
struct Left_template { template <class T> Left_template (T t) : n ((int) t), c ('t') {}   int n;   char c; };

struct On_left_both     : Left_both      { char d = 'd'; };
struct On_left_copy     : Left_copy      { char d = 'd'; };
struct On_left_explicit : Left_explicit  { char d = 'd'; };
struct On_left_template : Left_template  { char d = 'd';   On_left_template () : Left_template (5) {} };

inline int on_left_size (int which)
{
   return (int) (which == 1 ? sizeof (On_left_both) : which == 2 ? sizeof (On_left_copy) : which == 3 ? sizeof (On_left_explicit) : sizeof (On_left_template));
}


/* Bit-fields of an enumeration which is defined with them: each has its width, and so has one with no name which follows. */

struct Be_many  { enum Colour { be_red, be_green, be_blue, be_grey } first : 2, : 3, second : 3, : 0, third : 2;   int after; };
struct Be_mixed { char c;   enum Size { be_small, be_large } s : 1, t;   unsigned u : 4;   short end; };
struct Be_deep  { struct { enum Level { be_low, be_mid, be_high } l : 2, : 3, m : 2;   unsigned n : 6; } in;   int end; };

inline int be_many_sum  (const Be_many  &b)   { return (int) b.first + 10 * (int) b.second + 100 * (int) b.third + 1000 * b.after; }
inline int be_mixed_sum (const Be_mixed &b)   { return (int) b.s + 10 * (int) b.t + 100 * (int) b.u + 10000 * b.end; }
inline int be_deep_sum  (const Be_deep  &b)   { return (int) b.in.l + 10 * (int) b.in.m + 100 * (int) b.in.n + 10000 * b.end; }
inline int be_size      (int which)           { return (int) (which == 1 ? sizeof (Be_many) : which == 2 ? sizeof (Be_mixed) : sizeof (Be_deep)); }


/* Members of a class which C++ alone makes which are arrays, and bit-fields, which have no address. */

struct Br_spot { int x, y; };

typedef const unsigned br_fixed_t;
typedef char           br_flag_t;

class Br_reached
{
public:
   std::mutex     lock;
   int            counts [4];
   char           name   [16];
   const char    *words  [2];
   double         grid   [2][3];
   Br_spot        spots  [2];
   unsigned       low  : 3;
   signed         high : 5;
   bool           on   : 1;
   br_fixed_t     firm : 4;
   enum Shade { br_dark, br_light = 3 } shade : 2, : 3, other : 2;
   unsigned long  big  : 40;
   union { int whole;   struct { unsigned part : 8;   unsigned rest : 24; }; };
   br_flag_t      flag  = 'f';
   const char   **texts = words;                   // For which Ada has no pointer type to point with.
   Br_spot      **places;
   int    **const kept  = nullptr;

   void set_high (int to)   { high = to + 1; }     // Which has the name that the function of a bit-field would be given.

   Br_reached () : counts {1, 2, 3, 4}, name ("held"), words {"one", "two"}, grid {{1, 2, 3}, {4, 5, 6}}, spots {{7, 8}, {9, 10}},
                   low (5), high (-6), on (true), firm (9), shade (br_light), other (br_dark), big (0xFFFFFFFFFFul), whole (0x0102) {}
protected:
   int            shy  : 2;
};

inline long br_value (const Br_reached &r, int which)
{
   switch (which)
   {
      case 1:  return r.counts [0] + 10 * r.counts [1] + 100 * r.counts [2] + 1000 * r.counts [3];
      case 2:  return (long) r.grid [1][2];
      case 3:  return r.spots [1].x * 100 + r.spots [1].y;
      case 4:  return r.low;
      case 5:  return r.high;
      case 6:  return r.on;
      case 7:  return r.shade * 10 + r.other;
      case 8:  return (long) r.big;
      case 9:  return r.whole;
      default: return -1;
   }
}


/* Members and literals which a file gives that is included within the braces of a class or an enumeration. (Until 2026-12-21 such a file
   was not read, as no other that is included is, and the members were left out, with nothing said but by the check of the layout. Found by
   Clang's 'DiagnosticOptions'.) */

#include "options_base.h"

struct In_parts
{
#define OPT(Name, Bits)   unsigned Name : Bits;
#include "options.def"
#undef OPT

   int level;

   enum Which
   {
#define OPT(Name, Bits)   which_##Name,
#include "options.def"
#undef OPT
      which_none
   };

   union
   {
#define OPT(Name, Bits)   int in_##Name;
#include "options.def"
#undef OPT
   };
};

/* One whose macro no file that is read defines is passed over, with a warning, and what follows it is bound. (The parser would end the
   run at it. Found by Clang's 'Options.h'.) */

#ifndef SWIG
#define MADE_ELSEWHERE(Name)         Name
#define SAID_ELSEWHERE(Type)
#endif

enum By_a_macro
{
   by_first = 10,
#define OPT(Name, Bits)   MADE_ELSEWHERE (by_##Name),
#include "options.def"
#undef OPT
   by_last  = 20
};

class In_two_parts
{
public:
   int first;
   int sum () const   { return first + hidden_quiet + hidden_depth + hidden_width; }
private:
   static const int hidden_base = 1;
#define OPT(Name, Bits)   SAID_ELSEWHERE (bool) static const int hidden_##Name = Bits;
#include "options.def"
#undef OPT
};

inline int by_value (By_a_macro it)   { return it; }

inline int in_parts_value (const In_parts &p, int which)
{
   switch (which)
   {
      case 1:  return p.quiet;
      case 2:  return p.depth;
      case 3:  return p.width;
      case 4:  return p.level;
      case 5:  return p.in_width;
      default: return In_parts::which_none;
   }
}


/* A class whose layout is not known, as a member of it is of a type which the tool is not shown, and which nothing
   says C++ constructs: it is taken for a plain structure, as it is to C++, which copies it as its bytes. A function which
   returns one by value gives it in an object which C++ made, through a function of the wrapper which calls the one that
   returns it, as for a class which C++ constructs. (Until 2026-12-22 such a function was left out: MLIR's
   'Region::op_begin', which returns an 'OpIterator' of iterators of llvm's lists, of the GUI's eleventh round.) */

#ifndef SWIG
struct Unseen_place { const int *at;   int depth; };
#endif

class Walk_cursor
{
  Unseen_place   place;
  int            index;

public:
  Walk_cursor ()            : place (), index (-1)    {}
  Walk_cursor (int index)   : place (), index (index) { place.depth = index * 2; }

  int position () const   { return index * 100 + place.depth; }
};

struct Walked
{
  int   start;

  Walk_cursor        first     ()            const   { return Walk_cursor (start); }
  Walk_cursor        offset_by (int offset)  const   { return Walk_cursor (start + offset); }
  static Walk_cursor origin    ()                    { return Walk_cursor (0); }
};

inline Walk_cursor cursor_at   (int index)       { return Walk_cursor (index); }
inline int         position_of (Walk_cursor c)   { return c.position (); }


/* Members whose alignment an attribute states, or 'alignas': each is aligned so at least, and its class with it. A class
   with a pointer to a table which has one is made by C++ alone, and so is one derived from it, as a tagged type of Ada
   can be given neither the size nor the alignment of its class. (Until 2026-12-22 C++ alone made each class with such
   a member.) */

struct Aligned_member   { char c;   alignas (16) int x;   char d; };                               // Of 32, aligned to 16: 'x' at 16.
struct Aligned_derived : Aligned_member { char e; };                                               // Of 48: 'e' at 32.
struct Aligned_made     { char c;   int x __attribute__ ((aligned (32)));   Aligned_made () : c (1), x (2) {} };   // Which C++ constructs.
template <class T> struct Aligned_slot { char c;   T value __attribute__ ((aligned (16))); };      // Of an instance: 'value' at 16.
struct Aligned_either   { char c;   union { alignas (8) char k;   int i; };   char last; };         // An anonymous union, at 8.
struct Aligned_virtual  { virtual ~Aligned_virtual () {}   char c;   alignas (32) int x; };         // Made by C++ alone,
struct Aligned_extended : Aligned_virtual { char e; };                                              // and so is this.
struct Aligned_page     { char c;   alignas (4096) unsigned char page [100]; };                    // Of 8192, aligned to a page.

inline int  aligned_member_sum   (const Aligned_member& a)   { return a.c + a.x + a.d; }
inline int  aligned_derived_sum  (const Aligned_derived& a)  { return aligned_member_sum (a) + a.e; }
inline int  aligned_made_x       (const Aligned_made& a)     { return a.x; }
inline int  aligned_either_sum   (const Aligned_either& a)   { return a.c + a.k + a.last; }
inline bool aligned_page_placed  (const Aligned_page& p)     { return (unsigned long) &p.page % 4096 == 0; }

inline int aligned_size_of (int which)
{
  switch (which)
  {
    case 1:  return (int) sizeof (Aligned_member);
    case 2:  return (int) sizeof (Aligned_derived);
    case 3:  return (int) sizeof (Aligned_made);
    case 4:  return (int) sizeof (Aligned_slot<double>);
    case 5:  return (int) sizeof (Aligned_either);
    case 6:  return (int) sizeof (Aligned_virtual);
    case 7:  return (int) sizeof (Aligned_extended);
    default: return (int) sizeof (Aligned_page);
  }
}

inline int aligned_alignment_of (int which)
{
  switch (which)
  {
    case 1:  return (int) alignof (Aligned_member);
    case 2:  return (int) alignof (Aligned_derived);
    case 3:  return (int) alignof (Aligned_made);
    case 4:  return (int) alignof (Aligned_slot<double>);
    case 5:  return (int) alignof (Aligned_either);
    default: return (int) alignof (Aligned_page);
  }
}

inline int aligned_offset_of (int which)
{
  switch (which)
  {
    case 1:  return (int) offsetof (Aligned_member, x);
    case 2:  return (int) offsetof (Aligned_member, d);
    case 3:  return (int) offsetof (Aligned_derived, e);
    case 4:  return (int) offsetof (Aligned_slot<double>, value);
    case 5:  return (int) offsetof (Aligned_either, k);
    case 6:  return (int) offsetof (Aligned_either, last);
    default: return (int) offsetof (Aligned_page, page);
  }
}


/* Members which are references, of a class whose layout is not known (2026-12-23): each is reached by a function which returns the
   pointer to what it refers to, by which that is read and written. (Until then no function reached one, with nothing said.) */

inline int refs_twice (int n)   { return 2 * n; }

struct Refs
{
  Locked         held;     /* Which makes its layout one which C++ alone knows. */
  int           &num;
  const double  &fixed;
  int          (&row) [3];
  Locked        &other;
  int          (&fun) (int);
  int          &&moved;

  Refs (int &n, const double &d, int (&r) [3], Locked &o, int &&m)
    : num (n), fixed (d), row (r), other (o), fun (refs_twice), moved (static_cast<int &&> (m)) {}
};

inline Refs *refs_made ()
{
  static int     n = 3;
  static double  d = 2.5;
  static int     r [3] = {4, 5, 6};
  static Locked  o (8);
  static int     m = 7;
  static Refs    refs (n, d, r, o, static_cast<int &&> (m));
  return &refs;
}

inline int refs_num ()   { return refs_made ()->num; }


//  An enumeration which is declared alone, with no literal, ahead of a structure 'nil' (2026-12-24). Ada has no enumeration
//  with no literal, so the tool gives it one, 'nil', which the source generator wrote, and which no rule of names saw: the
//  package of the structure was 'layouts.nil' beside it, and its spec did not compile. The literal gives way to the names of
//  the interface now ('the_nil'), and the package keeps its name.
//
enum class Ln_size : unsigned long;

struct nil { int x;   Ln_size size; };

inline int ln_value    (Ln_size s)          { return (int) s; }
inline int ln_nil_sum  (const nil& n)       { return n.x * 10 + (int) n.size; }
inline int ln_nil_size ()                   { return (int) sizeof (nil); }


//  A structure of nothing but an array of no length has no size in C++ too (2026-12-27; an extension of GNU's). A
//  member of one which no clause placed GNAT put after the others (at 8 of 'Zs_bits', where C++ has it at 4), and an
//  array of them takes no room, where GNAT gives each element of its array as much as its type is aligned to: the
//  record of 'Zs_rows' was of 20 bytes where its class is of 8, with nothing said. Such a class is made by C++ alone.
//
struct Zs_flex   { int data [0]; };
struct Zs_bits   { unsigned low : 3;   Zs_flex f;   unsigned high : 5;   char c; };
struct Zs_rows   { char c;   Zs_flex many [3];   int n; };

inline int  zs_place     (int which)          { return (int) (which == 1 ? offsetof (Zs_bits, f) : offsetof (Zs_bits, c)); }
inline int  zs_size      (int which)          { return (int) (which == 1 ? sizeof (Zs_flex) : which == 2 ? sizeof (Zs_bits) : sizeof (Zs_rows)); }
inline void zs_bits_fill (Zs_bits* b)         { b->low = 6;   b->high = 19;   b->c = 'q'; }
inline void zs_rows_fill (Zs_rows* r)         { r->c = 'z';   r->n = 2468; }
inline int  zs_rows_n    (const Zs_rows* r)   { return r->n; }
