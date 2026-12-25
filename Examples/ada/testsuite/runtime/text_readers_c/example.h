#ifndef TEXT_READERS_C_H
#define TEXT_READERS_C_H

#include <stddef.h>
#include <string.h>
#include <wchar.h>

/* Variables and members of C which hold a string. Each is read as a string of Ada by a function of its name, in the
   package 'Text' within the package which declares it. */

typedef const char*  text_t;
typedef char         name_t [16];


/* Variables. */

const char*     title           = "a title";
char*           buffer          = NULL;                  /* Null: the string of no characters. */
const wchar_t*  wide_title      = L"wide \u20AC";
text_t          typed           = "of a typedef";

char            name_buffer [16] = "buffer";
char            filled [3]       = "abc";                /* C lets a string fill its array, which then has no nul. */
name_t          nickname         = "nick";
wchar_t         wide_buffer [8]  = L"wide";

extern const char version [];

#ifndef SWIG
const char version [] = "1.2.3";
#endif

int             count           = 3;                     /* These hold no string. */
const char*     names [2]       = {"a", "b"};


static inline void change (void)
{
  static char the_buffer [] = "a buffer";

  title  = "another title";
  buffer = the_buffer;

  strcpy (name_buffer, "changed");
  memcpy (filled, "ABC", 3);
}


/* A structure, with a part and a union which have no name. */

struct person
{
  const char*     name;
  char*           nick;
  const wchar_t*  wide_name;
  text_t          typed;
  char            code [8];
  name_t          nickname;
  wchar_t         wide_code [4];

  const char*     aliases [2];                           /* These hold no string. */
  int             age;

  struct { const char* inner;  char tag [4]; } part;
  union  { const char* line;   int  number;  };
};

static inline void fill (struct person* the_person)
{
  the_person->name      = "ann";
  the_person->nick      = NULL;
  the_person->wide_name = L"wide ann";
  the_person->typed     = "ann, of a typedef";
  the_person->age       = 33;

  strcpy (the_person->code,      "A1");
  strcpy (the_person->nickname,  "annie");
  wcscpy (the_person->wide_code, L"W1");

  the_person->aliases [0] = "a";
  the_person->aliases [1] = "b";

  the_person->part.inner = "inner";
  memcpy (the_person->part.tag, "TAGS", 4);              /* It fills its array. */

  the_person->line = "a line";
}


/* A structure which a typedef alone names, and one which holds others. */

typedef struct
{
  const char*  label;
  char         mark [4];
} marked_t;

struct holder
{
  struct person  owner;
  marked_t       marked;
  const char*    note;
};

#endif
