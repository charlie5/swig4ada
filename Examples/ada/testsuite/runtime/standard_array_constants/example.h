#include <array>
#include <cstddef>
#include <cstring>


//  A 'std::array' is a structure whose one member is its array. So the value of a constant one may be written with
//  a pair of braces for the structure and another for the array, and either pair may be left out, as the braces of
//  any aggregate within another may.

namespace lib
{
   typedef std::array<double, 3>                triple;
   typedef std::array<std::array<short, 3>, 2>  grid;
   typedef triple                               rows [2];
   typedef std::array<triple, 2>                pair_of;

   enum hue { red, green = 5, blue };
}

struct colour
{
   using raw = std::array<double, 4>;
};


//  Whether what Ada has of a constant is what the compiler has of it: as many bytes, and the same.

#define HELD(name)                                                              \
   inline int name##_is (const void* from, size_t size)                         \
   {                                                                            \
      return size == sizeof (name)  &&  std::memcmp (from, &name, size) == 0;   \
   }


//  Of one dimension.

const std::array<int, 2>       single       = {10, 20};                   //  The braces of the array are left out,
const std::array<int, 2>       doubled      = {{10, 20}};                 //  both pairs are written,
const std::array<int, 3>       partly       = {{10}};                     //  with fewer elements than the array has,
const std::array<int, 2>       empty_within = {{}};                       //  with none,
const std::array<int, 2>       empty        = {};                         //  and with none and one pair.
const std::array<int, 2>       worked_out   = {{1 << 4, 7 / 2}};          //  Each element is worked out,
const std::array<char, 4>      letters      = {{'a', 'b', 'c', 0}};       //  be it a character,
const std::array<bool, 2>      truths       = {{true, false}};            //  a truth value,
const std::array<lib::hue, 2>  hues         = {{lib::green, lib::blue}};  //  or a literal of an enumeration.
constexpr std::array<int, 2>   fixed        = {{70, 80}};
const lib::triple              reals        = {{1.5, 2.5, 3.5}};          //  By a typedef,
const colour::raw              parts        = {{0.25, 0.5, 0.75, 1.0}};   //  and by one of a class.

HELD (single)   HELD (doubled)   HELD (partly)   HELD (empty_within)   HELD (empty)   HELD (worked_out)
HELD (letters)  HELD (truths)    HELD (hues)     HELD (fixed)          HELD (reals)   HELD (parts)

namespace lib
{
   const triple  origin = {{1.0, 2.0, 3.0}};

   HELD (origin)
}


//  A number may be in braces of its own.

const std::array<int, 3>  braced_numbers   = {{ {5}, {}, 7 }};
const int                 braced_numbers_c [2] = { {1}, {2} };

HELD (braced_numbers)   HELD (braced_numbers_c)


//  Of two dimensions: an instance of instances.

const std::array<std::array<short, 3>, 2>  full        = {{ {{1, 2, 3}}, {{4, 5, 6}} }};     //  Every pair is written,
const std::array<std::array<short, 3>, 2>  by_rows     = {{ {1, 2, 3}, {4, 5, 6} }};         //  each row has one pair,
const std::array<std::array<short, 3>, 2>  flat_within = {{1, 2, 3, 4, 5, 6}};               //  the rows have none,
const std::array<std::array<short, 3>, 2>  flat        = {1, 2, 3, 4, 5, 6};                 //  nor has the array,
const std::array<std::array<short, 3>, 2>  one_row     = {{ {{1, 2, 3}} }};                  //  the second row is not given,
const std::array<std::array<short, 3>, 2>  part_rows   = {{ {1}, {4, 5} }};                  //  neither row is whole,
const std::array<std::array<short, 3>, 2>  mixed       = {{ 1, 2, 3, {4, 5, 6} }};           //  the first row has no braces,
const std::array<std::array<short, 3>, 2>  first_alone = { {1, 2, 3} };                      //  and the array is in braces, with its first row alone.
const lib::grid                            a_grid      = {{ {{7, 8, 9}}, {{10, 11, 12}} }};  //  By a typedef.

HELD (full)      HELD (by_rows)   HELD (flat_within)   HELD (flat)     HELD (one_row)
HELD (part_rows) HELD (mixed)     HELD (first_alone)   HELD (a_grid)


//  Of three.

const std::array<std::array<std::array<int, 2>, 2>, 2>  cube = {{ {{ {{1, 2}}, {{3, 4}} }}, {{ {{5, 6}}, {{7, 8}} }} }};

HELD (cube)


//  An array of C whose elements are instances, each of which may have the braces of its structure.

const std::array<int, 2>  c_full [2] = { {{1, 2}}, {{3, 4}} };
const std::array<int, 2>  c_rows [2] = { {1, 2}, {3, 4} };
const std::array<int, 2>  c_flat [2] = {1, 2, 3, 4};
const std::array<int, 2>  c_open []  = { {{1, 2}}, {{3, 4}}, {{5, 6}} };             //  Its length is that of its value.
const lib::rows           some_rows  = { {{1.5, 2.5, 3.5}}, {{4.5, 5.5, 6.5}} };     //  By a typedef.

HELD (c_full)   HELD (c_rows)   HELD (c_flat)   HELD (c_open)   HELD (some_rows)


//  An instance whose elements are of a typedef of one.

const lib::pair_of               a_pair       = {{ {{1.5, 2.5, 3.5}}, {{4.5, 5.5, 6.5}} }};
const std::array<lib::triple, 2> a_pair_as_written = {{ {1.5, 2.5, 3.5}, {4.5, 5.5, 6.5} }};

HELD (a_pair)   HELD (a_pair_as_written)


//  One which is written with no equals sign. (Until 2026-12-20 the core kept no value of it, and it was left out.)

const std::array<int, 2>   with_no_equals {{30, 40}};
const std::array<int, 2>   with_one_pair  {50, 60};

HELD (with_no_equals)   HELD (with_one_pair)


//  Left out, with a warning: one whose value holds a string.

const std::array<char, 4>  word = {"abc"};
