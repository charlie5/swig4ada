/* Arrays of C whose first length is not written, and which have a value: each has the length of that value, as C
   gives it. Ada imports such an array by its symbol, a constant one too, so its bounds must be those of the object.

   'LENGTH' declares, for an array, the function which returns the number of its elements as the compiler has it,
   against which the tester holds the bounds of each. */

#ifndef VALUE_LENGTHS_C_H
#define VALUE_LENGTHS_C_H

#include <stddef.h>
#include <wchar.h>
#include <uchar.h>
#include "unseen.h"

#define LENGTH(x)  static int length_of_##x (void) { return (int) (sizeof (x) / sizeof (x [0])); }

struct point { int x;  int y; };
enum   colour { red, green, blue };

typedef int   nums_t [];
typedef int   rows_t [][2];
typedef char  letter_t;

#define LISTED  1, 2, 3     /* A macro which the tool is shown stands for its three elements. */

static int twice  (int v) { return 2 * v; }
static int thrice (int v) { return 3 * v; }

int one = 1;
int two = 2;


/* Numbers, in each form in which an element may be written. */

int            primes       [] = { 2, 3, 5 };
const int      fixed        [] = { 1, 2, 3, 4 };                    /* A constant of C has a symbol, and is imported. */
double         reals        [] = { 1.5, 2.5 };
int            trailing     [] = { 1, 2, 3, };                      /* A comma after the last. */
int            braced_each  [] = { {1}, {2} };                      /* Each in braces of its own. */
int            commented    [] = { 1, /* two, three */ 2,           // four, five
                                   3 };
int            exprs        [] = { 1 + 2, (3 + 4), sizeof (int), (int) sizeof (struct point) };
int            flags        [] = { 1 << 0, 1 << 1, 1 << 2 };
int            listed       [] = { LISTED, 4 };
double         mixed        [] = { -1.0, .5, 1e-3, 0x1p-2 };
int            compared     [] = { 1 < 2, 3 };                      /* C has no arguments of a template. */
long           longs        [] = { 1L, 2UL, 3LL };

LENGTH (primes)     LENGTH (fixed)   LENGTH (reals)    LENGTH (trailing)   LENGTH (braced_each)   LENGTH (commented)
LENGTH (exprs)      LENGTH (flags)   LENGTH (listed)   LENGTH (mixed)      LENGTH (compared)      LENGTH (longs)

static int element_of_primes (int at) { return primes [at]; }


/* Characters: a string is the whole of its array, with its nul. */

char           name         [] = "abc";
const char     label        [] = "a\tb";
unsigned char  bytes        [] = "abcd";
signed char    signed_bytes [] = "ab";
wchar_t        wide         [] = L"abc";
char16_t       utf_16       [] = u"a\U0001F600";                    /* A surrogate pair, which is two. */
char32_t       utf_32       [] = U"ab";
char           quotes       [] = { 'a', ',', '\'', '"', '{' };      /* Characters which part nothing. */
letter_t       letters      [] = "xyz";
char           no_text      [] = "";                                /* Its nul alone. */
char           with_nul     [] = "ab\0cd";

LENGTH (name)       LENGTH (label)   LENGTH (bytes)     LENGTH (signed_bytes)   LENGTH (wide)   LENGTH (utf_16)
LENGTH (utf_32)     LENGTH (quotes)  LENGTH (letters)   LENGTH (no_text)        LENGTH (with_nul)


/* Pointers, an enumeration and a structure. */

const char    *words        [] = { "a,b", "c}", "d" };              /* A comma and a brace within a string. */
const char    *ended        [] = { "a", "b", NULL };                /* The null pointer of the standard, which the tool is not shown. */
const char    *joined       [] = { "a" "b", "c" };                  /* Two literals which are one string. */
int           *addresses    [] = { &one, &two, 0 };
int          (*doers [])  (int) = { twice, thrice };
enum colour    hues         [] = { red, green };
struct point   points       [] = { {1, 2}, {3, 4} };                /* Each in braces: a whole element. */

LENGTH (words)      LENGTH (ended)   LENGTH (joined)   LENGTH (addresses)   LENGTH (doers)   LENGTH (hues)   LENGTH (points)


/* More dimensions, and typedefs of arrays. */

int            grid      [][2]    = { {1, 2}, {3, 4}, {5, 6} };
int            flat      [][2]    = { 1, 2, 3 };                    /* The braces of each row are left out: two rows. */
int            cube      [][2][2] = { 1, 2, 3, 4, 5 };              /* Two of four. */
char           names     [][4]    = { "ab", "cd", "ef" };           /* A string is a row. */
nums_t         numbers            = { 1, 2, 3 };
rows_t         rows               = { {1, 2}, {3, 4} };

typedef int    pair_t [2];
typedef char   word_t [4];

pair_t         pairs     []       = { 1, 2, 3, 4 };                 /* Each element is an array of two: two of them. */
pair_t         paired    []       = { {1, 2}, {3, 4}, {5, 6} };
word_t         worded    []       = { "ab", "cd" };                 /* A string is an element which is an array of characters. */
struct point   named     []       = { { .x = 1, .y = 2 }, { .y = 4 } };     /* A member which is named, within the braces of its element. */

LENGTH (grid)       LENGTH (flat)    LENGTH (cube)     LENGTH (names)       LENGTH (numbers) LENGTH (rows)
LENGTH (pairs)      LENGTH (paired)  LENGTH (worded)   LENGTH (named)


/* An array which is declared ahead of its value. */

extern int          later   [];
int                 later   [] = { 1, 2, 3 };

extern const char   message [];
const char          message [] = "hello";

LENGTH (later)      LENGTH (message)


/* What is not counted: each keeps no bounds, as the tool cannot see how many elements its value has. */

struct point   flat_points  []    = { 1, 2, 3, 4 };                 /* Two points: an item is a member of one. */
int            designated   []    = { [5] = 1 };                    /* Six: the item says which element it is. */
int            unseen_list  []    = { UNSEEN_LIST };                /* Three. */
int            unseen_rows  []    = { UNSEEN_ROW (1), UNSEEN_ROW (2) };     /* Four. */
int            unseen_one   []    = { UNSEEN_ONE, 6 };              /* Two, which the tool cannot know. */
char           in_braces    []    = { "abc" };                      /* Four: the string is the whole of the array. */
int            mixed_rows   [][2] = { {1, 2}, 3, 4 };               /* Two rows. */
int            placed_rows  [][2] = { [2] = { 1, 2 } };             /* Three: the row says which it is. */
struct point   literals     []    = { (struct point) { 1, 2 } };    /* One, of a compound literal, which GNU C takes here. */
extern int     elsewhere    [];                                     /* Which has its value where the tool is not shown it. */

LENGTH (flat_points)   LENGTH (designated)   LENGTH (unseen_list)   LENGTH (unseen_rows)   LENGTH (unseen_one)
LENGTH (in_braces)     LENGTH (mixed_rows)    LENGTH (placed_rows)   LENGTH (literals)

#endif
