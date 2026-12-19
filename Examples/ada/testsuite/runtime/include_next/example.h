/* A header which includes one that three folders of the search path have. The first of them includes the next of
   its name, and that the third, as a header which stands ahead of one of a library does ('# include_next <stdint.h>',
   of the compiler's own <stdint.h>, and its <limits.h>). (Until 2026-12-18 the directive was one which the
   preprocessor does not know, an error which ended the run, in upstream too.) */

#include <level.h>

static int levels (void)         { return first_level (); }


/* A list which is included several times, each time with another macro, and where no declaration may stand: within an
   enumeration, a structure, an initialiser and the brackets of a function. (Until 2026-12-20 it was read the first time alone,
   as each file was, and an '#include' within a body was a syntax error.) */

#define NAMED(name, number)   name ## _NUMBER = number,
enum Numbers
{
#include <numbers.def>
   LAST_NUMBER
};
#undef NAMED

#define NAMED(name, number)   int name ## _member;
struct holds
{
   int before;
#include <numbers.def>
   int after;
};
#undef NAMED

#define NAMED(name, number)   static int name ## _times (int n)   { return n * number; }
#include <numbers.def>
#undef NAMED

#define NAMED(name, number)   number,
static const int number_table [] = {
#include <numbers.def>
   0 };
#undef NAMED

#define NAMED(name, number)   int name,
static int weighed (
#include <numbers.def>
   int each)                          { return (APPLE + PEAR) * each; }
#undef NAMED

#include <guarded.h>
#include <guarded.h>
#include <once.h>
#include <once.h>

static int held_of (const struct guarded *g, const struct read_once *o)   { return g->held + o->held; }


/* An array with comments among its elements, and one whose elements stand on lines of their own. */

static const int commented [] = {1, /* two, } */ 2, // three
                                 3};
static const int on_lines  [2][2] =
{
	{ 1, 2 },
	{
		3,
		4
	}
};
static const char with_marks [] = {
	'/', '*', '"',
	'\'', '\\', '\t' };


/* And one after a comment which names a namespace, whose braces would be no body. */

#define NAMED(name, number)   name ## _AGAIN = number + 10,
enum Again     // namespace of none
{
#include <numbers.def>
   LAST_AGAIN
};
#undef NAMED
