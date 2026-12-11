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
