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
