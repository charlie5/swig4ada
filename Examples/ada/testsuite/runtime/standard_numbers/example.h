/* The numbers of the C library as a header of C++ names them, in the namespace 'std' ('std::size_t', 'std::int32_t'),
   and the integers of the size of an address. Each is the number itself, which a function takes and returns by
   value: in a function of no class, a member, a constructor, through a typedef, and in a virtual function which Ada
   overrides. */

#include <cstddef>
#include <cstdint>
#include <ctime>


/* For each type of the C library which is named in 'std': a function which takes one and returns the next, and one
   which takes two, of which the second is constant. */

#define TAKEN(type)                                                                                  \
   inline std::type  next_##type (std::type n)                      { return (std::type) (n + 1); }  \
   inline std::type  sum_##type  (std::type a, const std::type b)   { return (std::type) (a + b); }

TAKEN (size_t)
TAKEN (ptrdiff_t)

TAKEN (int8_t)
TAKEN (int16_t)
TAKEN (int32_t)
TAKEN (int64_t)

TAKEN (uint8_t)
TAKEN (uint16_t)
TAKEN (uint32_t)
TAKEN (uint64_t)

TAKEN (intptr_t)
TAKEN (uintptr_t)


/* The integers of the size of an address by their names of C, which hold an address whole. */

inline intptr_t        address_of     (const int* what)             { return (intptr_t) what; }
inline int             read_at        (intptr_t at)                 { return *(const int*) at; }
inline intptr_t        moved_by       (intptr_t at, intptr_t by)    { return at + by; }
inline uintptr_t       masked         (uintptr_t at, uintptr_t by)  { return at & by; }


/* A name which is written from the outermost scope, and a type of the C library which a file of the tool's library
   declares by a typedef ('sys_types.i'). */

inline ::size_t        rounded        (::size_t n)                  { return (n + 7) / 8 * 8; }
inline std::time_t     a_day_after    (std::time_t when)            { return when + 86400; }


/* Typedefs of them: of the interface, one of another, and in a namespace, which has the name of one by a using
   declaration too. */

typedef std::size_t    count_t;
typedef std::int32_t   level_t;
typedef level_t        depth_t;

inline count_t         doubled        (count_t n)                   { return 2 * n; }
inline depth_t         deeper         (depth_t depth, level_t by)   { return depth + by; }

namespace lib
{
   using std::size_t;

   typedef std::uint16_t   port_t;
   typedef std::intptr_t   handle_t;

   inline size_t       padded         (size_t n)                         { return (n + 3) / 4 * 4; }
   inline port_t       next_port      (port_t port)                      { return (port_t) (port + 1); }
   inline handle_t     offset         (handle_t from, std::ptrdiff_t by) { return from + by; }
}


/* One which is constant, a default, and two forms which differ in the type alone. */

inline std::size_t     clamped        (const std::size_t n, std::size_t most = 10)   { return n < most ? n : most; }

inline int             bits           (std::int16_t)                { return 16; }
inline int             bits           (std::int64_t)                { return 64; }


/* A reference, a pointer and an array of them, which are an address to the wrapper and to Ada. */

inline void                 bump      (std::size_t& n)                        { n += 1; }
inline std::size_t          read      (const std::size_t& n)                  { return n; }
inline std::int32_t*        larger    (std::int32_t* a, std::int32_t* b)      { return *a > *b ? a : b; }
inline const std::int64_t&  held      ()                                      { static const std::int64_t the = -5000000000LL;  return the; }

inline std::size_t          total     (const std::size_t values [], std::size_t count)
{
   std::size_t  sum = 0;

   for (std::size_t i = 0;  i < count;  i++)   sum += values [i];

   return sum;
}


/* A pointer to a function which takes and returns one: C++ calls a function of Ada with the number itself. */

typedef std::size_t (*sizer) (std::size_t);

inline std::size_t     sized          (sizer with, std::size_t n)   { return with (n); }


/* Constants of them. */

const std::size_t      most_pages   = 4096;
const std::int64_t     far_above    = 5000000000LL;
const std::int64_t     far_below    = -5000000000LL;     /* Whose sign is an operator which the spec does not see. */
const std::intptr_t    just_before  = -1;
const std::uint8_t     top_bit      = 0x80;


/* A class whose constructor and functions take them: a member, a constant one, a static one, and two virtual ones
   which a type of Ada overrides, and which C++ then calls. */

struct counter
{
   std::size_t    count;
   std::int16_t   step;
   std::intptr_t  mark;

   counter (std::size_t from, std::int16_t by = 1) : count (from), step (by), mark (0)   {}
   virtual ~counter ()   {}

   std::size_t            add     (std::size_t more)                       { count += more;  return count; }
   std::size_t            ahead   (std::uint8_t steps) const               { return count + steps * step; }
   void                   mark_at (std::intptr_t at)                       { mark = at; }

   static std::uint32_t   packed  (std::uint16_t high, std::uint16_t low)  { return (std::uint32_t) high << 16 | low; }

   virtual std::size_t    scaled  (std::size_t by)                         { return count * by; }
   virtual std::int64_t   placed  (std::int64_t from, intptr_t at) const   { return from + at; }

   std::size_t            through (std::size_t by)                         { return scaled (by); }
   std::int64_t           along   (std::int64_t from, intptr_t at) const   { return placed (from, at); }
};


/* The same types named from the outermost scope ('::std::size_t'), as the headers of some libraries write every name:
   each is the type itself, wherever it is named. (Until 2026-12-11 none was known so. What named one was left out,
   with a warning; an enumeration over one was of the size of an 'int'; a typedef of one which nothing had named
   ahead of it was a structure which is declared and not defined, with nothing said, as was a typedef of '::size_t';
   and a cast to one within the value of a constant left the value as it was.) */

#define TAKEN_FROM_OUTERMOST(type)                                                                                 \
   inline ::std::type  outer_next_##type (::std::type n)                        { return (::std::type) (n + 1); }  \
   inline ::std::type  outer_sum_##type  (::std::type a, const ::std::type b)   { return (::std::type) (a + b); }

TAKEN_FROM_OUTERMOST (size_t)      TAKEN_FROM_OUTERMOST (ptrdiff_t)
TAKEN_FROM_OUTERMOST (int8_t)      TAKEN_FROM_OUTERMOST (int16_t)     TAKEN_FROM_OUTERMOST (int32_t)     TAKEN_FROM_OUTERMOST (int64_t)
TAKEN_FROM_OUTERMOST (uint8_t)     TAKEN_FROM_OUTERMOST (uint16_t)    TAKEN_FROM_OUTERMOST (uint32_t)    TAKEN_FROM_OUTERMOST (uint64_t)
TAKEN_FROM_OUTERMOST (intptr_t)    TAKEN_FROM_OUTERMOST (uintptr_t)

inline void             outer_bump     (::std::size_t& n)                            { n += 2; }
inline ::std::size_t    outer_read     (const ::std::size_t& n)                      { return n; }
inline ::std::int32_t*  outer_larger   (::std::int32_t* a, ::std::int32_t* b)        { return *a > *b ? a : b; }
inline ::std::size_t    outer_clamped  (const ::std::size_t n, ::std::size_t most = 10)   { return n < most ? n : most; }

inline ::std::size_t    outer_total    (const ::std::size_t values [], ::std::size_t count)
{
   ::std::size_t  sum = 0;

   for (::std::size_t i = 0;  i < count;  i++)   sum += values [i];

   return sum;
}

typedef ::std::uint16_t   outer_port_t;         /* Which nothing names ahead of it. */
typedef ::std::size_t     outer_count_t;
typedef ::size_t          outer_plain_t;
typedef outer_port_t      outer_door_t;

inline outer_port_t     outer_next_port  (outer_port_t port)     { return (outer_port_t) (port + 1); }
inline outer_count_t    outer_doubled    (outer_count_t n)       { return 2 * n; }
inline outer_plain_t    outer_halved     (outer_plain_t n)       { return n / 2; }
inline outer_door_t     outer_next_door  (outer_door_t door)     { return (outer_door_t) (door + 2); }

enum class outer_small : ::std::uint8_t    { small_low = 1, small_high = 200 };
enum       outer_wide  : ::std::uint64_t   { wide_low  = 1, wide_high  = 5000000000 };

inline int              size_of_outer_small ()                 { return (int) sizeof (outer_small); }
inline int              size_of_outer_wide  ()                 { return (int) sizeof (outer_wide); }
inline outer_small      other_small         (outer_small s)    { return s == outer_small::small_low ? outer_small::small_high : outer_small::small_low; }
inline outer_wide       other_wide          (outer_wide w)     { return w == wide_low ? wide_high : wide_low; }

const ::std::size_t     outer_pages   = 4096;
const ::std::int64_t    outer_below   = -5000000000LL;
const ::std::size_t     outer_twice   = outer_pages * 2;
const int               outer_cast    = (int) (::std::uint8_t) 300;                   /* 44, and not 300. */
const int               outer_static  = (int) static_cast< ::std::uint8_t> (300);     /* 44. */
const long long         outer_size    = sizeof (::std::int16_t);                      /* 2. */
const outer_port_t      outer_port    = 8080;

inline int              value_of_outer_cast   ()   { return outer_cast; }
inline int              value_of_outer_static ()   { return outer_static; }

struct outer_record
{
   ::std::size_t     count;
   ::std::uint8_t    flag;
   ::std::int32_t    level;
   ::std::size_t     marks [3];
   ::std::size_t*    link;
   outer_small       small;
   outer_port_t      port;
};

inline void             outer_fill    (outer_record& r)
{
   r.count = 5000000000u;   r.flag  = 200;                       r.level = -7;
   r.marks [0] = 1;         r.marks [1] = 2;                     r.marks [2] = 3;
   r.link  = &r.count;      r.small = outer_small::small_high;   r.port  = 443;
}

inline ::std::size_t    outer_linked         (const outer_record& r)   { return *r.link; }
inline int              size_of_outer_record ()                        { return (int) sizeof (outer_record); }


/* The byte of C++17 ('std::byte', an enumeration of no literal whose values are those of an 'unsigned char') is that
   number in Ada: by value, as a member, in an array, through a pointer and a reference, and through a typedef.
   (Until 2026-12-18 it was a type which is not known: a function which took or returned one was left out, and a
   class with a member of one lost its layout.) */

struct byte_record { std::byte first;  std::byte rest [3];  int count;  std::byte* held; };

typedef std::byte octet_t;

inline std::byte        byte_bumped          (std::byte b)             { return std::byte ((int) b + 1); }
inline int              byte_first           (const byte_record& r)    { return (int) r.first; }
inline int              byte_rest            (const byte_record& r)    { return (int) r.rest [0] + (int) r.rest [1] + (int) r.rest [2]; }
inline int              byte_held            (const byte_record& r)    { return (int) *r.held; }
inline int              byte_sum             (const std::byte* b, int n)   { int s = 0;  for (int i = 0; i < n; ++i) s += (int) b [i];  return s; }
inline void             byte_fill            (std::byte* b, int n, std::byte with)   { for (int i = 0; i < n; ++i) b [i] = with; }
inline const std::byte& byte_widest          (const std::byte& a, const std::byte& b)   { return a < b ? b : a; }
inline octet_t          octet_halved         (octet_t o)               { return octet_t ((int) o / 2); }
inline int              size_of_byte_record  ()                        { return (int) sizeof (byte_record); }


/* The type of the null pointer ('std::nullptr_t', of the same header) is an address in Ada, and C++ is given
   'nullptr' whatever the address: as a parameter, of a constructor too, as a result and as a member. (Until 2026-12-18
   it was a type which is not known, and what took one was left out.) */

struct null_arg    { int kind;   null_arg () : kind (0) {}   null_arg (std::nullptr_t) : kind (1) {}   null_arg (int) : kind (2) {} };
struct null_record { char tag;   std::nullptr_t nothing;   int count; };

inline int              null_taken           (std::nullptr_t p)        { return p == nullptr ? 7 : 0; }
inline std::nullptr_t   null_given           ()                        { return nullptr; }
inline int              null_count           (const null_record& r)    { return r.count; }
inline int              size_of_null_record  ()                        { return (int) sizeof (null_record); }


/* A name which a 'using' declaration brings into a namespace is the type which it names in 'std', also where the
   core knows no symbol of it (this case has no library file of the string): a number, the byte, the type of the null
   pointer and the string, and a typedef, a pointer and a member of each. (Until 2026-12-18 the core left such a name
   as it is written, 'string', which names nothing outside its namespace: the wrapper did not compile, and what was
   declared with the string, the byte or the null pointer was left out, with a warning.) */

#include <string>

namespace brought
{
  using std::byte;
  using std::nullptr_t;
  using std::string;
  using std::uint8_t;
  using std::int64_t;

  typedef uint8_t   octet;
  typedef string    text;

  inline byte       low_bits     (byte b)               { return b & byte (0x0f); }
  inline int        of_null      (nullptr_t)            { return 7; }
  inline string     greeting     ()                     { return "hello"; }
  inline int        length_of    (const string& s)      { return (int) s.size (); }
  inline octet      next_octet   (octet o)              { return (octet) (o + 1); }
  inline uint8_t*   skipped      (uint8_t* p, int by)   { return p + by; }
  inline int64_t    twice_over   (int64_t n)            { return 2 * n; }

  struct Packet
  {
    byte      flags;
    uint8_t   kind;
    octet     hops;
    int64_t   stamp;
    text      label;

    const string&   name () const   { return label; }
  };

  inline int    size_of_packet ()            { return (int) sizeof (Packet); }
  inline void   label_packet   (Packet* p)   { p->label = "pkt";   p->stamp = 99;   p->hops = 3; }
}


/* The real numbers which C names by their size, and which have the form of a real number that Ada has ('_Float32',
   '_Float64', '_Float32x' and '_Float64x', of C23, each a type of its own to G++): each is the number of C which it
   is laid out and passed as, 'float', 'double', 'double' and 'long double'. So are a typedef, a pointer, a
   reference, an array and a member of each, and a constant of one, and a macro which casts to one, has its value.
   (Until 2026-12-18 they were types which are not known: what named one was left out, with a warning, and a class
   with a member of one was made by C++ alone.) */

namespace sized_reals
{
  typedef _Float32    single_t;
  using   broad_t   = _Float64;

  inline _Float32     half_of_32      (_Float32  x)                     { return x / 2; }
  inline _Float64     half_of_64      (_Float64  x)                     { return x / 2; }
  inline _Float32x    half_of_32x     (_Float32x x)                     { return x / 2; }
  inline _Float64x    half_of_64x     (_Float64x x)                     { return x / 2; }
  inline broad_t      broadened       (single_t  x)                     { return x; }
  inline _Float64     sum_of_reals    (const _Float64* values, int n)   { _Float64 sum = 0;   for (int i = 0; i < n; i++) sum += values [i];   return sum; }
  inline void         halve_a_real    (_Float32& value)                 { value /= 2; }
  inline _Float64     one_more_real   (const _Float64& x)               { return x + 1; }

  struct Gauge { char tag;   _Float32 level;   char mark;   _Float64 extent;   char note;   _Float64x reach;   _Float32x span;   _Float64 row [3]; };

  inline int      size_of_gauge   ()                 { return (int) sizeof (Gauge); }
  inline void     fill_gauge      (Gauge* g)         { g->tag = 'g';   g->level = 1.5f;   g->mark = 'm';   g->extent = 2.5;   g->note = 'n';   g->reach = 3.5L;   g->span = 4.5;   g->row [0] = 1;   g->row [1] = 2;   g->row [2] = 3; }
  inline double   sum_of_gauge    (const Gauge* g)   { return g->level + g->extent + (double) g->reach + g->span + g->row [0] + g->row [1] + g->row [2]; }

  struct Dial
  {
    Dial (_Float32 start) : level (start) {}
    virtual ~Dial () {}

    virtual _Float64    raised         (const _Float64& by) const   { return level + by; }
    _Float32x           eased          (_Float32 by = 0.5f) const   { return level + by; }
    static  _Float64x   twice_as_far   (_Float64x distance)         { return distance * 2; }

    static constexpr _Float64   half = 0.5;

    _Float32   level;
  };

  constexpr _Float64   a_tenth = 0.1;

  inline _Float64   tenth_as_compiled ()   { return a_tenth; }
}

#define A_HALF    ((_Float64) 0.5)
#define A_THIRD   ((_Float32x) 1 / 3)

inline double   half_as_compiled  ()   { return A_HALF; }
inline double   third_as_compiled ()   { return A_THIRD; }


/* The two numbers which a string of the standard library, or a view of one, names within itself are 'std::size_t' and
   'std::ptrdiff_t', as the standard has them ('std::string::size_type', 'std::wstring_view::difference_type'): each
   is the number itself, by value, through a typedef and the alias of a class, from the outermost scope and through
   a 'using' declaration, as a member, a static member and a variable, by a reference, a pointer and an array, in a
   pointer to a function, under an enumeration, in a virtual function which Ada overrides, and in the value of a
   constant. (Until 2026-12-27 each was a type which nothing defines: a function which named one was left out, and
   an alias of one was an address, as that of Glib's 'ustring' was, 'using size_type = std::string::size_type;',
   whose functions took and returned their counts in an address, whose class lost its layout for a member of one,
   and of which the tool warned.) */

#include <string_view>

namespace counted
{
  inline std::string::size_type               counted_in    (const std::string& text)                    { return text.size (); }
  inline std::string::difference_type         apart         (std::string::size_type from, std::string::size_type to)
                                                                                                         { return (std::string::difference_type) to - (std::string::difference_type) from; }

  inline std::wstring::size_type              wide_next     (std::wstring::size_type n)                  { return n + 1; }
  inline std::u16string::size_type            next_16       (std::u16string::size_type n)                { return n + 16; }
  inline std::u32string::difference_type      back_32       (std::u32string::difference_type n)          { return n - 32; }
  inline std::string_view::size_type          view_next     (std::string_view::size_type n)              { return n + 2; }
  inline std::wstring_view::difference_type   wide_back     (std::wstring_view::difference_type n)       { return n - 3; }
  inline ::std::string::size_type             outer_next    (::std::string::size_type n)                 { return n + 4; }

  typedef std::string::size_type   place_t;
  using   gap_t                  = std::string::difference_type;

  inline place_t                   after         (place_t place)                                        { return place + 1; }
  inline gap_t                     wider         (gap_t gap)                                            { return gap * 2; }

  inline void                      advance       (std::string::size_type& place)                        { place += 5; }
  inline std::string::size_type    place_at      (const std::string::size_type* place)                  { return *place; }
  inline std::string::size_type    places        (const std::string::size_type values [], int count)
  {
    std::string::size_type  sum = 0;

    for (int i = 0;  i < count;  i++)   sum += values [i];

    return sum;
  }

  typedef std::string::size_type (*placer) (std::string::size_type);

  inline std::string::size_type    placed_by     (placer with, std::string::size_type place)            { return with (place); }

  enum class Reach : std::string::size_type   { near_by = 1, far_off = 5000000000 };

  inline int                       size_of_reach ()                                                     { return (int) sizeof (Reach); }
  inline Reach                     other_reach   (Reach reach)                                          { return reach == Reach::near_by ? Reach::far_off : Reach::near_by; }

  const std::string::size_type     the_limit     = 4096;
  const std::string::size_type     the_greatest  = static_cast<std::string::size_type> (-1);            /* A cast to one of a value below zero, which is its greatest. */
  const int                        the_width     = sizeof (std::string::size_type);
  const int                        top_bit_of_it = (int) (static_cast<std::wstring::size_type> (-1) >> 63);     /* 1, where a cast which left the value as it is would give -1. */

  inline std::string::size_type    greatest_as_compiled ()   { return the_greatest; }
  inline int                       width_as_compiled    ()   { return the_width; }
  inline int                       top_bit_as_compiled  ()   { return top_bit_of_it; }

  std::string::size_type           the_place     = 77;     /* A variable, whose symbol has no tag of a string. */

  inline std::string::size_type    place_as_compiled ()      { return the_place; }


  /* A class which has the two as its own, as Glib's 'ustring' has them. */

  class Passage
  {
  public:
    using size_type       = std::string::size_type;
    using difference_type = std::string::difference_type;

    static const size_type   npos = std::string::npos;     /* The greatest of them, by the value of its declaration. */
    static size_type         made;                         /* How many were made: a static member with a symbol of its own. */

    size_type         length;
    char              mark;
    difference_type   shift;

    explicit Passage (size_type length = 0) : length (length), mark ('t'), shift (0)   { ++made; }
    virtual ~Passage ()   {}

    size_type           size     () const                                { return length; }
    size_type           found    (char what, size_type from = 0) const   { return what == mark ? from : size_type (npos); }
    void                resize   (size_type count)                       { length = count; }
    difference_type     moved    (difference_type by)                    { shift += by;  return shift; }

    virtual size_type   clipped  (size_type most) const                  { return length < most ? length : most; }
    size_type           through  (size_type most) const                  { return clipped (most); }
  };

  Passage::size_type Passage::made = 0;

  inline int                   size_of_passage  ()                    { return (int) sizeof (Passage); }
  inline Passage::size_type    npos_as_compiled ()                    { return Passage::npos; }
  inline Passage::size_type    made_as_compiled ()                    { return Passage::made; }
  inline void                  fill_passage     (Passage* passage)    { passage->shift = -5000000000LL;   passage->length = 5000000000u;   passage->mark = 'm'; }
}
