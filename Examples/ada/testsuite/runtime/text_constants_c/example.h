#ifndef TEXT_CONSTANTS_C_H
#define TEXT_CONSTANTS_C_H

#include <stddef.h>
#include <wchar.h>


/* Macros. */

#define GREETING     "hello"
#define TABBED       "a\tb"
#define WIDE         L"wide \u20ac"


/* A constant of C which is not 'static' has a symbol, and Ada imports it: the pointer is a variable to Ada, and its
   string is a constant all the same, as C cannot change it. */

const char*    const SHOWN        = "has a symbol";
const wchar_t* const WIDE_SHOWN   = L"wide, with a symbol";

static const char* const MOTTO    = "festina lente";


/* The null pointers of C. */

static const char* const NOTHING   = 0;
static const char* const NOTHING_2 = NULL;
static const char* const NOTHING_3 = (void*) 0;


/* Arrays: C lets a string fill its array, which then has no nul. */

static const char banner []  = "banner";
static const char filled [3] = "abc";


/* What is no constant string. */

const char* title = "a variable";


/* A member of a structure is no constant. */

struct tag
{
  const char* text;
};


/* What the compiler has of each. */

static const char* compiled (int number)
{
  static const char* const all [] =
  {
    GREETING,          /* 0 */
    TABBED,            /* 1 */
    "has a symbol",    /* 2 */
    "festina lente",   /* 3 */
    "banner"           /* 4 */
  };

  return all [number];
}

static const wchar_t* compiled_wide (int number)
{
  static const wchar_t* const all [] =
  {
    WIDE,                      /* 0 */
    L"wide, with a symbol"     /* 1 */
  };

  return all [number];
}

static size_t filled_size (void)   { return sizeof (filled); }

#endif
