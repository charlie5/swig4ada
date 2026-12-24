/* -----------------------------------------------------------------------------
 * This file is part of SWIG, which is licensed as a whole under version 3
 * (or any later version) of the GNU General Public License. Some additional
 * terms also apply to certain portions of SWIG. The full details of the SWIG
 * license and copyrights can be found in the LICENSE and COPYRIGHT files
 * included with the SWIG source code as distributed by the SWIG developers
 * and at https://www.swig.org/legal.html.
 *
 * scanner.c
 *
 * This file implements a general purpose C/C++ compatible lexical scanner.
 * This scanner isn't intended to be plugged directly into a parser built
 * with yacc. Rather, it contains a lot of generic code that could be used
 * to easily construct yacc-compatible scanners.
 * ----------------------------------------------------------------------------- */

#include "swig.h"
#include <ctype.h>

extern String *cparse_file;
extern int cparse_line;
extern int cparse_cplusplus;
extern int cparse_start_line;

struct Scanner {
  String *text;   /* Current token value */
  List *scanobjs; /* Objects being scanned */
  String *str;    /* Current object being scanned */
  char *idstart;  /* Optional identifier start characters */
  int nexttoken;  /* Next token to be returned */
  int start_line; /* Starting line of certain declarations */
  int line;
  int yylen;       /* Length of text pushed into text */
  String *error;   /* Last error message (if any) */
  int error_line;  /* Error line number */
  int freeze_line; /* Suspend line number updates */
  List *brackets;  /* Current level of < > brackets on each level */
  char char_prefix[4]; /* swig4ada: the prefix of the last character literal which had one ('L', 'u', 'U' or 'u8') */
  int closes_a_template; /* swig4ada: whether the last '>' closed a '<', and so is no comparison */
  char string_prefix[4]; /* swig4ada: the prefix of the string literal which the last token is, where it has one ('u', 'U' or 'u8') */
};

typedef struct Locator {
  String *filename;
  int line_number;
  struct Locator *next;
} Locator;
static int follow_locators = 0;

static void brackets_push(Scanner *, int of_a_brace);
static void brackets_clear(Scanner *);

/* -----------------------------------------------------------------------------
 * NewScanner()
 *
 * Create a new scanner object
 * ----------------------------------------------------------------------------- */

Scanner *NewScanner(void) {
  Scanner *s;
  s = (Scanner *)Malloc(sizeof(Scanner));
  s->line = 1;
  s->nexttoken = -1;
  s->start_line = 1;
  s->yylen = 0;
  s->idstart = NULL;
  s->scanobjs = NewList();
  s->text = NewStringEmpty();
  s->str = 0;
  s->error = 0;
  s->error_line = 0;
  s->freeze_line = 0;
  s->brackets = NewList();
  s->closes_a_template = 0;
  s->char_prefix[0] = 0;
  s->string_prefix[0] = 0;
  brackets_push(s, 0);
  return s;
}

/* -----------------------------------------------------------------------------
 * DelScanner()
 *
 * Delete a scanner object.
 * ----------------------------------------------------------------------------- */

void DelScanner(Scanner *s) {
  assert(s);
  Delete(s->scanobjs);
  Delete(s->brackets);
  Delete(s->text);
  Delete(s->error);
  Delete(s->str);
  Free(s->idstart);
  Free(s);
}

/* -----------------------------------------------------------------------------
 * Scanner_clear()
 *
 * Clear the contents of a scanner object.
 * ----------------------------------------------------------------------------- */

void Scanner_clear(Scanner *s) {
  assert(s);
  Delete(s->str);
  Clear(s->text);
  Clear(s->scanobjs);
  brackets_clear(s);
  Delete(s->error);
  s->str = 0;
  s->error = 0;
  s->line = 1;
  s->nexttoken = -1;
  s->start_line = 0;
  s->yylen = 0;
  /* Should these be cleared too?
  s->idstart;
  s->error_line;
  s->freeze_line;
  */
}

/* -----------------------------------------------------------------------------
 * Scanner_push()
 *
 * Push some new text into the scanner.  The scanner will start parsing this text
 * immediately before returning to the old text.
 * ----------------------------------------------------------------------------- */

void Scanner_push(Scanner *s, String *txt) {
  assert(s && txt);
  Push(s->scanobjs, txt);
  if (s->str) {
    Setline(s->str, s->line);
    Delete(s->str);
  }
  s->str = txt;
  DohIncref(s->str);
  s->line = Getline(txt);
}

/* -----------------------------------------------------------------------------
 * Scanner_pushtoken()
 *
 * Push a token into the scanner.  This token will be returned on the next
 * call to Scanner_token().
 * ----------------------------------------------------------------------------- */

void Scanner_pushtoken(Scanner *s, int nt, const_String_or_char_ptr val) {
  assert(s);
  assert((nt >= 0) && (nt < SWIG_MAXTOKENS));
  s->nexttoken = nt;
  if (Char(val) != Char(s->text)) {
    Clear(s->text);
    Append(s->text, val);
  }
}

/* -----------------------------------------------------------------------------
 * Scanner_set_location()
 *
 * Set the file and line number location of the scanner.
 * ----------------------------------------------------------------------------- */

void Scanner_set_location(Scanner *s, String *file, int line) {
  Setline(s->str, line);
  Setfile(s->str, file);
  s->line = line;
}

/* -----------------------------------------------------------------------------
 * Scanner_file()
 *
 * Get the current file.
 * ----------------------------------------------------------------------------- */

String *Scanner_file(Scanner *s) {
  return Getfile(s->str);
}

/* -----------------------------------------------------------------------------
 * Scanner_line()
 *
 * Get the current line number
 * ----------------------------------------------------------------------------- */
int Scanner_line(Scanner *s) {
  return s->line;
}

/* -----------------------------------------------------------------------------
 * Scanner_start_line()
 *
 * Get the line number on which the current token starts
 * ----------------------------------------------------------------------------- */
int Scanner_start_line(Scanner *s) {
  return s->start_line;
}

/* -----------------------------------------------------------------------------
 * Scanner_idstart()
 *
 * Change the set of additional characters that can be used to start an identifier.
 * ----------------------------------------------------------------------------- */

void Scanner_idstart(Scanner *s, const char *id) {
  Free(s->idstart);
  s->idstart = Swig_copy_string(id);
}

/* -----------------------------------------------------------------------------
 * nextchar()
 *
 * Returns the next character from the scanner or EOF if end of the string.
 * ----------------------------------------------------------------------------- */
static int nextchar(Scanner *s) {
  int nc;
  if (!s->str)
    return EOF;
  while ((nc = Getc(s->str)) == EOF) {
    Delete(s->str);
    s->str = 0;
    Delitem(s->scanobjs, 0);
    if (Len(s->scanobjs) == 0)
      return EOF;
    s->str = Getitem(s->scanobjs, 0);
    s->line = Getline(s->str);
    DohIncref(s->str);
  }
  if ((nc == '\n') && (!s->freeze_line))
    s->line++;
  Putc(nc, s->text);
  return nc;
}

/* -----------------------------------------------------------------------------
 * nextchar_of_number()
 *
 * swig4ada: the next character of a number, less a separator of its digits (C++14 and
 * C23: 1'000'000, 0x243f'6a88'85a3'08d3ULL). A single quote which a digit follows is
 * passed over, and is no part of the text of the number. Upstream ends the number at
 * the quote and takes it for the start of a character constant, which has no end
 * ("Unterminated character constant"), in every language.
 * ----------------------------------------------------------------------------- */

static void retract(Scanner *s, int n);

static int nextchar_of_number(Scanner *s, int hexadecimal) {
  int c = nextchar(s);
  if (c == '\'') {
    int after = nextchar(s);
    if (after == EOF) {
      Delitem(s->text, DOH_END);
      return EOF;
    }
    if (hexadecimal ? isxdigit(after) : isdigit(after)) {
      Delitem(s->text, DOH_END);
      Delitem(s->text, DOH_END);
      Putc(after, s->text);
      return after;
    }
    retract(s, 1);
  }
  return c;
}

/* -----------------------------------------------------------------------------
 * set_error()
 *
 * Sets error information on the scanner.
 * ----------------------------------------------------------------------------- */

static void set_error(Scanner *s, int line, const_String_or_char_ptr msg) {
  s->error_line = line;
  s->error = NewString(msg);
}

/* -----------------------------------------------------------------------------
 * Scanner_errmsg()
 * Scanner_errline()
 *
 * Returns error information (if any)
 * ----------------------------------------------------------------------------- */

String *Scanner_errmsg(Scanner *s) {
  return s->error;
}

int Scanner_errline(Scanner *s) {
  return s->error_line;
}

/* -----------------------------------------------------------------------------
 * freeze_line()
 *
 * Freezes the current line number.
 * ----------------------------------------------------------------------------- */

static void freeze_line(Scanner *s, int val) {
  s->freeze_line = val;
}

/* -----------------------------------------------------------------------------
 * brackets_count()
 *
 * Returns the number of brackets at the current depth.
 * A syntax error with unbalanced ) brackets will result in a NULL pointer return.
 * ----------------------------------------------------------------------------- */
static int *brackets_count(Scanner *s) {
  int *count;
  if (Len(s->brackets) > 0)
    count = (int *)Data(Getitem(s->brackets, 0));
  else
    count = 0;
  return count;
}

/* -----------------------------------------------------------------------------
 * brackets_clear()
 *
 * Resets the current depth and clears all brackets.
 * Usually called at the end of statements;
 * ----------------------------------------------------------------------------- */
static void brackets_clear(Scanner *s) {
  /* swig4ada: those within the braces which are open, where upstream clears them all: a ';' of a lambda's body says nothing of
     the brackets which the lambda stands in. */
  while (Len(s->brackets) > 1 && !brackets_count(s)[1])
    Delitem(s->brackets, 0);
  if (Len(s->brackets) > 0) {
    *brackets_count(s) = 0;
    return;
  }
  brackets_push(s, 0); /* base bracket count should always be created */
}

/* swig4ada: the bit of one '<' of a level, among those which begin the parameters of a template, and not arguments. */
static int brackets_bit(int count) {
  return count < 31 ? 1 << count : 0;
}

/* -----------------------------------------------------------------------------
 * brackets_increment()
 *
 * Increases the number of brackets at the current depth.
 * Usually called when a single '<' is found.
 * ----------------------------------------------------------------------------- */
static void brackets_increment(Scanner *s) {
  int *count = brackets_count(s);
  if (count) {
    (*count)++;
    count[2] &= ~brackets_bit(*count);     /* swig4ada */
  }
}

/* -----------------------------------------------------------------------------
 * brackets_decrement()
 *
 * Decreases the number of brackets at the current depth.
 * Usually called when a single '>' is found.
 * ----------------------------------------------------------------------------- */
static void brackets_decrement(Scanner *s) {
  int *count = brackets_count(s);
  s->closes_a_template = count && *count > 0;     /* swig4ada */
  if (s->closes_a_template)
    (*count)--;
}

/* -----------------------------------------------------------------------------
 * brackets_push()
 *
 * Increases the depth of brackets.
 * Usually called when '(' is found.
 * ----------------------------------------------------------------------------- */
static void brackets_push(Scanner *s, int of_a_brace) {
  int *newInt = (int *)Malloc(3 * sizeof(int));
  newInt[0] = 0;
  newInt[2] = 0;
  newInt[1] = of_a_brace;     /* swig4ada: the level is that of a '{', and not of a '('. */
  Push(s->brackets, NewVoid(newInt, Free));
}

/* -----------------------------------------------------------------------------
 * brackets_pop()
 *
 * Decreases the depth of brackets.
 * Usually called when ')' is found.
 * ----------------------------------------------------------------------------- */
static void brackets_pop(Scanner *s) {
  if (Len(s->brackets) > 1 && !brackets_count(s)[1]) /* protect against unbalanced ')' brackets */
    Delitem(s->brackets, 0);
}

/* swig4ada: the level which a '(' has opened is taken back, where the '(' is put back into the text and is read again. */
void Scanner_takes_back_a_bracket(Scanner *s) {
  brackets_pop(s);
}

/* swig4ada: a '}' closes the level of its '{', and those of a '(' within it which was not closed. Upstream sets the count to
   zero at a '{', so that the '>>' in 'A<B<C {}>>' was a shift. */
static void brackets_pop_brace(Scanner *s) {
  while (Len(s->brackets) > 1) {
    int of_a_brace = brackets_count(s)[1];
    Delitem(s->brackets, 0);
    if (of_a_brace)
      return;
  }
}

/* -----------------------------------------------------------------------------
 * brackets_allow_shift()
 *
 * Return 1 to allow shift (>>), or 0 if (>>) should be split into (> >).
 * This is for C++11 template syntax for closing templates.
 * ----------------------------------------------------------------------------- */
static int brackets_allow_shift(Scanner *s) {
  int *count = brackets_count(s);
  return !count || (*count <= 0);
}

/* -----------------------------------------------------------------------------
 * retract()
 *
 * Retract n characters
 * ----------------------------------------------------------------------------- */
/* swig4ada: what follows the 'f' of a real number, which has been read. C23 and C++23 have numbers whose suffix states a size
   ('0.5f32', '1.0f64x'), which GCC reads in every version: the digits were taken for a number of their own, a syntax error which
   ended the run. The suffix is kept, as the 'l' of a 'long double' is, and the token is that of the type which is the nearest. */
static int sized_suffix(Scanner *s) {
  static const struct {
    const char *suffix;
    int token;
  } sizes[] = { { "16", SWIG_TOKEN_FLOAT }, { "32", SWIG_TOKEN_FLOAT }, { "32x", SWIG_TOKEN_DOUBLE }, { "64", SWIG_TOKEN_DOUBLE },
		{ "64x", SWIG_TOKEN_LONGDOUBLE }, { "128", SWIG_TOKEN_LONGDOUBLE } };
  char suffix[5];
  int count = 0;
  int i;
  int c;
  while ((c = nextchar(s)) != EOF && count < 4 && (isalnum(c) || c == '_'))
    suffix[count++] = (char) c;
  suffix[count] = 0;
  if (c != EOF)
    retract(s, 1);
  for (i = 0; i < (int) (sizeof(sizes) / sizeof(sizes[0])); i++) {
    if (strcmp(suffix, sizes[i].suffix) == 0)
      return sizes[i].token;
  }
  if (count)
    retract(s, count);
  return SWIG_TOKEN_FLOAT;
}

static void retract(Scanner *s, int n) {
  int i, l;
  char *str;

  str = Char(s->text);
  l = Len(s->text);
  assert(n <= l);
  for (i = 0; i < n; i++) {
    if (str[l - 1] == '\n') {
      if (!s->freeze_line)
        s->line--;
    }
    (void)Seek(s->str, -1, SEEK_CUR);
    Delitem(s->text, DOH_END);
  }
}

/* -----------------------------------------------------------------------------
 * get_escape()
 *
 * Get escape sequence.  Called when a backslash is found in a string
 * ----------------------------------------------------------------------------- */

static void get_escape(Scanner *s) {
  int result = 0;
  int state = 0;
  int c;
  unsigned int ucn = 0;  /* swig4ada: the number of a universal character name, */
  int ucn_wanted = 0;    /* how many digits it has, */
  int ucn_count = 0;     /* how many of them are read, */
  char ucn_text[12];     /* and what is read of it, less its backslash. */

  while (1) {
    c = nextchar(s);
    if (c == EOF)
      break;
    switch (state) {
    case 0:
      if (c == 'n') {
        Delitem(s->text, DOH_END);
        Append(s->text, "\n");
        return;
      }
      if (c == 'r') {
        Delitem(s->text, DOH_END);
        Append(s->text, "\r");
        return;
      }
      if (c == 't') {
        Delitem(s->text, DOH_END);
        Append(s->text, "\t");
        return;
      }
      if (c == 'a') {
        Delitem(s->text, DOH_END);
        Append(s->text, "\a");
        return;
      }
      if (c == 'b') {
        Delitem(s->text, DOH_END);
        Append(s->text, "\b");
        return;
      }
      if (c == 'f') {
        Delitem(s->text, DOH_END);
        Append(s->text, "\f");
        return;
      }
      if (c == '\\') {
        Delitem(s->text, DOH_END);
        Append(s->text, "\\");
        return;
      }
      if (c == 'v') {
        Delitem(s->text, DOH_END);
        Append(s->text, "\v");
        return;
      }
      if (c == 'e') {
        // '\e' is a non-standard alternative to '\033' (the escape character)
        // in both C and C++, but is supported by at least GCC and clang.  MSVC
        // issues a warning and treats it as an 'e'.
        Delitem(s->text, DOH_END);
        Append(s->text, "\033");
        return;
      }
      if (c == '\'') {
        Delitem(s->text, DOH_END);
        Append(s->text, "\'");
        return;
      }
      if (c == '\"') {
        Delitem(s->text, DOH_END);
        Append(s->text, "\"");
        return;
      }
      if (c == '\n') {
        Delitem(s->text, DOH_END);
        return;
      }
      if (c == '?') {
        /* swig4ada: an escaped question mark is a question mark. Upstream leaves it as it is written, with its
         * backslash, so that the string is of one character too many. */
        Delitem(s->text, DOH_END);
        Append(s->text, "?");
        return;
      }
      if (c == 'u' || c == 'U') {
        /* swig4ada: a universal character name is made the bytes of UTF-8 which it stands for, as the compiler makes
         * it in a narrow string (state 30). Upstream leaves it as it is written, with its backslash: the string then
         * holds the text of the escape, and it cannot be told from a backslash which is itself escaped ahead of the
         * same letters ("\\u00e9"). */
        ucn_wanted = (c == 'u') ? 4 : 8;
        ucn_text[0] = (char) c;
        Delitem(s->text, DOH_END);
        state = 30;
        break;
      }
      if (isdigit(c)) {
        state = 10;
        result = (c - '0');
        Delitem(s->text, DOH_END);
      } else if (c == 'x') {
        state = 20;
        Delitem(s->text, DOH_END);
      } else {
        Delitem(s->text, DOH_END);
        Putc('\\', s->text);
        Putc((char)c, s->text);
        return;
      }
      break;
    case 10:  // Second digit of octal escape sequence
    case 11:  // Third digit of octal escape sequence
      if (c < '0' || c > '7') {
        retract(s, 1);
        Putc((char)result, s->text);
        return;
      }
      result = (result << 3) + (c - '0');
      Delitem(s->text, DOH_END);
      if (state == 11) {
        if (result > 255)
          Swig_error(Scanner_file(s), Scanner_line(s), "octal escape sequence out of range\n");
        Putc((char)result, s->text);
        return;
      }
      state = 11;
      break;
    case 20:
      if (!isxdigit(c)) {
        retract(s, 1);
        if ((unsigned int) result > 255) {
          /* swig4ada: a hexadecimal escape of a wide character may be of more than a byte ('L'\x1F600''), which
           * upstream keeps the last byte of. It is kept whole, as the universal character name of the same number,
           * which is left as it is written (below). The number is asked of as an unsigned one, and is worked out so:
           * one whose highest bit is set ('U'\xffffffff'') is negative as an 'int', and was taken for a byte. */
          Printf(s->text, "\\U%08X", (unsigned int) result);
          return;
        }
        Putc((char)result, s->text);
        return;
      }
      if (isdigit(c))
        result = (int) (((unsigned int) result << 4) + (unsigned int) (c - '0'));
      else
        result = (int) (((unsigned int) result << 4) + (unsigned int) (10 + tolower(c) - 'a'));
      Delitem(s->text, DOH_END);
      break;
    case 30:  /* swig4ada: the digits of a universal character name */
      if (!isxdigit(c)) {
        /* It is none, as it has too few digits: what is read of it is left as it is written. */
        retract(s, 1);
        ucn_text[1 + ucn_count] = 0;
        Printf(s->text, "\\%s", ucn_text);
        return;
      }
      ucn_text[1 + ucn_count] = (char) c;
      ucn_count++;
      ucn = (ucn << 4) + (unsigned int) (isdigit(c) ? c - '0' : 10 + tolower(c) - 'a');
      Delitem(s->text, DOH_END);
      if (ucn_count == ucn_wanted) {
        if (ucn < 0x80) {
          Putc((char) ucn, s->text);
        } else if (ucn < 0x800) {
          Putc((char) (0xC0 | (ucn >> 6)), s->text);
          Putc((char) (0x80 | (ucn & 0x3F)), s->text);
        } else if (ucn < 0x10000) {
          Putc((char) (0xE0 | (ucn >> 12)), s->text);
          Putc((char) (0x80 | ((ucn >> 6) & 0x3F)), s->text);
          Putc((char) (0x80 | (ucn & 0x3F)), s->text);
        } else if (ucn <= 0x10FFFF) {
          Putc((char) (0xF0 | (ucn >> 18)), s->text);
          Putc((char) (0x80 | ((ucn >> 12) & 0x3F)), s->text);
          Putc((char) (0x80 | ((ucn >> 6) & 0x3F)), s->text);
          Putc((char) (0x80 | (ucn & 0x3F)), s->text);
        } else {
          /* It is the number of no character: it is left as it is written. */
          ucn_text[1 + ucn_count] = 0;
          Printf(s->text, "\\%s", ucn_text);
        }
        return;
      }
      break;
    }
  }
  return;
}

/* -----------------------------------------------------------------------------
 * keep_string_prefix()
 *
 * swig4ada: the text which has been read is the prefix of a string literal ('u', 'U' or 'u8'), with as many
 * characters after it as 'less' says (the 'R' of a raw string). It is kept for Scanner_string_prefix(): upstream
 * drops it, so that a string of UTF-16 or of UTF-32 could not be told from a narrow one.
 * ----------------------------------------------------------------------------- */

static void keep_string_prefix(Scanner *s, int less) {
  int length = Len(s->text) - less;
  if (length < 0)
    length = 0;
  if (length > 3)
    length = 3;
  strncpy(s->string_prefix, Char(s->text), (size_t) length);
  s->string_prefix[length] = 0;
}

/* -----------------------------------------------------------------------------
 * look()
 *
 * Return the raw value of the next token.
 * ----------------------------------------------------------------------------- */

static int look(Scanner *s) {
  int state = 0;
  int c = 0;
  String *str_delimiter = 0;

  Clear(s->text);
  s->string_prefix[0] = 0;	/* swig4ada */
  s->start_line = s->line;
  Setfile(s->text, Getfile(s->str));

  while (1) {
    switch (state) {
    case 0:
      if ((c = nextchar(s)) == EOF)
        return (0);

      /* Process delimiters */

      if (c == '\n') {
        return SWIG_TOKEN_ENDLINE;
      } else if (!isspace(c)) {
        retract(s, 1);
        state = 1000;
        Clear(s->text);
        Setline(s->text, s->line);
        Setfile(s->text, Getfile(s->str));
      }
      break;

    case 1000:
      if ((c = nextchar(s)) == EOF)
        return (0);
      if (c == '%')
        state = 4; /* Possibly a SWIG directive */

      /* Look for possible identifiers or unicode/delimiter strings */
      else if ((isalpha(c)) || (c == '_') || (s->idstart && strchr(s->idstart, c))) {
        state = 7;
      }

      /* Look for single character symbols */

      else if (c == '(') {
        brackets_push(s, 0);
        return SWIG_TOKEN_LPAREN;
      } else if (c == ')') {
        brackets_pop(s);
        return SWIG_TOKEN_RPAREN;
      } else if (c == ';') {
        brackets_clear(s);
        return SWIG_TOKEN_SEMI;
      } else if (c == ',')
        return SWIG_TOKEN_COMMA;
      else if (c == '*')
        state = 220;
      else if (c == '}') {
        brackets_pop_brace(s);     /* swig4ada */
        return SWIG_TOKEN_RBRACE;
      } else if (c == '{') {
        brackets_push(s, 1);       /* swig4ada */
        return SWIG_TOKEN_LBRACE;
      } else if (c == '=')
        state = 33;
      else if (c == '+')
        state = 200;
      else if (c == '-')
        state = 210;
      else if (c == '&')
        state = 31;
      else if (c == '|')
        state = 32;
      else if (c == '^')
        state = 230;
      else if (c == '<')
        state = 60;
      else if (c == '>')
        state = 61;
      else if (c == '~')
        return SWIG_TOKEN_NOT;
      else if (c == '!')
        state = 3;
      else if (c == '\\')
        return SWIG_TOKEN_BACKSLASH;
      else if (c == '@')
        return SWIG_TOKEN_AT;
      else if (c == '$')
        state = 75;
      else if (c == '#')
        return SWIG_TOKEN_POUND;
      else if (c == '?')
        return SWIG_TOKEN_QUESTION;

      /* Look for multi-character sequences */

      else if (c == '/') {
        state = 1; /* Comment (maybe)  */
        s->start_line = s->line;
      }

      else if (c == ':')
        state = 5; /* maybe double colon */
      else if (c == '0')
        state = 83; /* Maybe a hex, octal or binary number */
      else if (c == '\"') {
        state = 2; /* A string constant */
        s->start_line = s->line;
        Clear(s->text);
      } else if (c == '\'') {
        s->start_line = s->line;
        Clear(s->text);
        state = 9; /* A character constant */
      }

      else if (c == '.')
        state = 100; /* Maybe a number, maybe ellipsis, just a period */
      else if (c == '[')
        state = 102; /* Maybe a bracket or a double bracket */
      else if (c == ']')
        state = 103; /* Maybe a bracket or a double bracket */
      else if (isdigit(c))
        state = 8; /* A numerical value */
      else
        state = 99; /* An error */
      break;

    case 1: /*  Comment block */
      if ((c = nextchar(s)) == EOF)
        return (0);
      if (c == '/') {
        state = 10; /* C++ style comment */
        Clear(s->text);
        Setline(s->text, Getline(s->str));
        Setfile(s->text, Getfile(s->str));
        Append(s->text, "//");
      } else if (c == '*') {
        state = 11; /* C style comment */
        Clear(s->text);
        Setline(s->text, Getline(s->str));
        Setfile(s->text, Getfile(s->str));
        Append(s->text, "/*");
      } else if (c == '=') {
        return SWIG_TOKEN_DIVEQUAL;
      } else {
        retract(s, 1);
        return SWIG_TOKEN_SLASH;
      }
      break;
    case 10: /* C++ style comment */
      if ((c = nextchar(s)) == EOF) {
        Swig_error(cparse_file, cparse_start_line, "Unterminated comment\n");
        return SWIG_TOKEN_ERROR;
      }
      if (c == '\n') {
        retract(s, 1);
        return SWIG_TOKEN_COMMENT;
      } else {
        state = 10;
      }
      break;
    case 11: /* C style comment block */
      if ((c = nextchar(s)) == EOF) {
        Swig_error(cparse_file, cparse_start_line, "Unterminated comment\n");
        return SWIG_TOKEN_ERROR;
      }
      if (c == '*') {
        state = 12;
      } else {
        state = 11;
      }
      break;
    case 12: /* Still in C style comment */
      if ((c = nextchar(s)) == EOF) {
        Swig_error(cparse_file, cparse_start_line, "Unterminated comment\n");
        return SWIG_TOKEN_ERROR;
      }
      if (c == '*') {
        state = 12;
      } else if (c == '/') {
        return SWIG_TOKEN_COMMENT;
      } else {
        state = 11;
      }
      break;

    case 2: /* Processing a string */
      if (!str_delimiter) {
        state = 20;
        break;
      }

      if ((c = nextchar(s)) == EOF) {
        Swig_error(cparse_file, cparse_start_line, "Unterminated string\n");
        return SWIG_TOKEN_ERROR;
      } else if (c == '(') {
        state = 20;
      } else {
        Putc((char)c, str_delimiter);
      }

      break;

    case 20: /* Inside the string */
      if ((c = nextchar(s)) == EOF) {
        Swig_error(cparse_file, cparse_start_line, "Unterminated string\n");
        return SWIG_TOKEN_ERROR;
      }

      if (!str_delimiter) { /* Ordinary string: "value" */
        if (c == '\"') {
          Delitem(s->text, DOH_END);
          return SWIG_TOKEN_STRING;
        } else if (c == '\\') {
          Delitem(s->text, DOH_END);
          get_escape(s);
        }
      } else { /* Custom delimiter string: R"XXXX(value)XXXX" */
        if (c == ')') {
          /* swig4ada: the string ends where the bracket is followed at once by the delimiter and a quote. Where it is not, all
             which was read after the bracket is given back, as another ')' may be among it ('R"(x))"'): upstream read on to the
             next quote, and gave back one character less, so that the string did not end there. A delimiter has no blank, so
             no more than the last character which is given back is the end of a line. */
          const char *delimiter = Char(str_delimiter);
          int length = Len(str_delimiter);
          int i = 0;
          while (i <= length && (c = nextchar(s)) != EOF) {
            i++;
            if (i <= length ? c != delimiter[i - 1] : c != '\"')
              break;
          }

          if (i == length + 1 && c == '\"') {
            int len = Len(s->text);
            Delslice(s->text, len - 2 - Len(str_delimiter), len); /* Delete ending )XXXX" */
            Delslice(s->text, 0, Len(str_delimiter) + 1);         /* Delete starting XXXX( */
            Delete(str_delimiter);                                /* Correct end delimiter )XXXX" occurred */
            str_delimiter = 0;
            return SWIG_TOKEN_STRING;
          } else { /* Incorrect end delimiter occurred */
            if (c == EOF) {
              Swig_error(
                cparse_file, cparse_start_line, "Unterminated raw string, started with R\"%s( is not terminated by )%s\"\n", str_delimiter, str_delimiter);
              return SWIG_TOKEN_ERROR;
            }
            retract(s, i);
          }
        }
      }

      break;

    case 3: /* Maybe a not equals */
      if ((c = nextchar(s)) == EOF)
        return SWIG_TOKEN_LNOT;
      else if (c == '=')
        return SWIG_TOKEN_NOTEQUAL;
      else {
        retract(s, 1);
        return SWIG_TOKEN_LNOT;
      }
      break;

    case 31: /* AND or Logical AND or ANDEQUAL */
      if ((c = nextchar(s)) == EOF)
        return SWIG_TOKEN_AND;
      else if (c == '&')
        return SWIG_TOKEN_LAND;
      else if (c == '=')
        return SWIG_TOKEN_ANDEQUAL;
      else {
        retract(s, 1);
        return SWIG_TOKEN_AND;
      }
      break;

    case 32: /* OR or Logical OR */
      if ((c = nextchar(s)) == EOF)
        return SWIG_TOKEN_OR;
      else if (c == '|')
        return SWIG_TOKEN_LOR;
      else if (c == '=')
        return SWIG_TOKEN_OREQUAL;
      else {
        retract(s, 1);
        return SWIG_TOKEN_OR;
      }
      break;

    case 33: /* EQUAL or EQUALTO */
      if ((c = nextchar(s)) == EOF)
        return SWIG_TOKEN_EQUAL;
      else if (c == '=')
        return SWIG_TOKEN_EQUALTO;
      else {
        retract(s, 1);
        return SWIG_TOKEN_EQUAL;
      }
      break;

    case 4: /* A wrapper generator directive (maybe) */
      if ((c = nextchar(s)) == EOF)
        return SWIG_TOKEN_PERCENT;
      if (c == '{') {
        state = 40; /* Include block */
        Clear(s->text);
        Setline(s->text, Getline(s->str));
        Setfile(s->text, Getfile(s->str));
        s->start_line = s->line;
      } else if (s->idstart && strchr(s->idstart, '%') && ((isalpha(c)) || (c == '_'))) {
        state = 7;
      } else if (c == '=') {
        return SWIG_TOKEN_MODEQUAL;
      } else if (c == '}') {
        Swig_error(cparse_file, cparse_line, "Syntax error. Extraneous '%%}'\n");
        Exit(EXIT_FAILURE);
      } else {
        retract(s, 1);
        return SWIG_TOKEN_PERCENT;
      }
      break;

    case 40: /* Process an include block */
      if ((c = nextchar(s)) == EOF) {
        Swig_error(cparse_file, cparse_start_line, "Unterminated block\n");
        return SWIG_TOKEN_ERROR;
      }
      if (c == '%')
        state = 41;
      break;
    case 41: /* Still processing include block */
      if ((c = nextchar(s)) == EOF) {
        set_error(s, s->start_line, "Unterminated code block");
        return 0;
      }
      if (c == '}') {
        Delitem(s->text, DOH_END);
        Delitem(s->text, DOH_END);
        Seek(s->text, 0, SEEK_SET);
        return SWIG_TOKEN_CODEBLOCK;
      } else {
        state = 40;
      }
      break;

    case 5: /* Maybe a double colon */

      if ((c = nextchar(s)) == EOF)
        return SWIG_TOKEN_COLON;
      if (c == ':')
        state = 50;
      else {
        retract(s, 1);
        return SWIG_TOKEN_COLON;
      }
      break;

    case 50: /* DCOLON, DCOLONSTAR */
      if ((c = nextchar(s)) == EOF)
        return SWIG_TOKEN_DCOLON;
      else if (c == '*')
        return SWIG_TOKEN_DCOLONSTAR;
      else {
        retract(s, 1);
        return SWIG_TOKEN_DCOLON;
      }
      break;

    case 60: /* shift operators */
      if ((c = nextchar(s)) == EOF) {
        brackets_increment(s);
        return SWIG_TOKEN_LESSTHAN;
      }
      if (c == '<')
        state = 240;
      else if (c == '=') {
        if ((c = nextchar(s)) == EOF) {
          return SWIG_TOKEN_LTEQUAL;
        } else if (c == '>' && cparse_cplusplus) { /* Spaceship operator */
          return SWIG_TOKEN_LTEQUALGT;
        } else {
          retract(s, 1);
          return SWIG_TOKEN_LTEQUAL;
        }
      } else {
        retract(s, 1);
        brackets_increment(s);
        return SWIG_TOKEN_LESSTHAN;
      }
      break;
    case 61:
      if ((c = nextchar(s)) == EOF) {
        brackets_decrement(s);
        return SWIG_TOKEN_GREATERTHAN;
      }
      if (c == '>' && brackets_allow_shift(s))
        state = 250;
      else if (c == '=')
        return SWIG_TOKEN_GTEQUAL;
      else {
        retract(s, 1);
        brackets_decrement(s);
        return SWIG_TOKEN_GREATERTHAN;
      }
      break;

    case 7:           /* Identifier or true/false or unicode/custom delimiter string */
      if (c == 'R') { /* Possibly CUSTOM DELIMITER string */
        state = 72;
        break;
      } else if (c == 'L') { /* Probably identifier but may be a wide string literal */
        state = 77;
        break;
      } else if (c != 'u' && c != 'U') { /* Definitely an identifier */
        state = 70;
        break;
      }

      if ((c = nextchar(s)) == EOF) {
        state = 76;
      } else if (c == '\"') { /* Definitely u, U or L string */
        retract(s, 1);
        keep_string_prefix(s, 0);	/* swig4ada */
        state = 1000;
      } else if (c == '\'') { /* Definitely u, U or L char */
        retract(s, 1);
        state = 77;
      } else if (c == 'R') { /* Possibly CUSTOM DELIMITER u, U, L string */
        state = 73;
      } else if (c == '8') { /* Possibly u8 string/char */
        state = 71;
      } else {
        retract(s, 1); /* Definitely an identifier */
        state = 70;
      }
      break;

    case 70: /* Identifier */
      if ((c = nextchar(s)) == EOF)
        state = 76;
      else if (isalnum(c) || (c == '_') || (c == '$')) {
        state = 70;
      } else {
        retract(s, 1);
        state = 76;
      }
      break;

    case 71: /* Possibly u8 string/char */
      if ((c = nextchar(s)) == EOF) {
        state = 76;
      } else if (c == '\"') {
        retract(s, 1); /* Definitely u8 string */
        keep_string_prefix(s, 0);	/* swig4ada */
        state = 1000;
      } else if (c == '\'') {
        retract(s, 1); /* Definitely u8 char */
        state = 77;
      } else if (c == 'R') {
        state = 74; /* Possibly CUSTOM DELIMITER u8 string */
      } else {
        retract(s, 2); /* Definitely an identifier. Retract 8" */
        state = 70;
      }

      break;

    case 72: /* Possibly CUSTOM DELIMITER string */
    case 73:
    case 74:
      if ((c = nextchar(s)) == EOF) {
        state = 76;
      } else if (c == '\"') {
        retract(s, 1); /* Definitely custom delimiter u, U or L string */
        keep_string_prefix(s, 1);	/* swig4ada: less the 'R'. */
        str_delimiter = NewStringEmpty();
        state = 1000;
      } else {
        if (state == 72) {
          retract(s, 1); /* Definitely an identifier. Retract ? */
        } else if (state == 73) {
          retract(s, 2); /* Definitely an identifier. Retract R? */
        } else if (state == 74) {
          retract(s, 3); /* Definitely an identifier. Retract 8R? */
        }
        state = 70;
      }

      break;

    case 75: /* Special identifier $ */
      if ((c = nextchar(s)) == EOF)
        return SWIG_TOKEN_DOLLAR;
      if (isalnum(c) || (c == '_') || (c == '*') || (c == '&')) {
        state = 70;
      } else {
        retract(s, 1);
        if (Len(s->text) == 1)
          return SWIG_TOKEN_DOLLAR;
        state = 76;
      }
      break;

    case 76: /* Identifier, true/false or alternative token */
      if (cparse_cplusplus) {
        if (Strcmp(s->text, "true") == 0)
          return SWIG_TOKEN_BOOL;
        if (Strcmp(s->text, "false") == 0)
          return SWIG_TOKEN_BOOL;

        if (Strcmp(s->text, "and") == 0)
          return SWIG_TOKEN_LAND;
        if (Strcmp(s->text, "and_eq") == 0)
          return SWIG_TOKEN_ANDEQUAL;
        if (Strcmp(s->text, "bitand") == 0)
          return SWIG_TOKEN_AND;
        if (Strcmp(s->text, "bitor") == 0)
          return SWIG_TOKEN_OR;
        if (Strcmp(s->text, "compl") == 0)
          return SWIG_TOKEN_NOT;
        if (Strcmp(s->text, "not") == 0)
          return SWIG_TOKEN_LNOT;
        if (Strcmp(s->text, "not_eq") == 0)
          return SWIG_TOKEN_NOTEQUAL;
        if (Strcmp(s->text, "or") == 0)
          return SWIG_TOKEN_LOR;
        if (Strcmp(s->text, "or_eq") == 0)
          return SWIG_TOKEN_OREQUAL;
        if (Strcmp(s->text, "xor") == 0)
          return SWIG_TOKEN_XOR;
        if (Strcmp(s->text, "xor_eq") == 0)
          return SWIG_TOKEN_XOREQUAL;
      }
      return SWIG_TOKEN_ID;

    case 77: /*identifier or wide string literal*/
      if ((c = nextchar(s)) == EOF)
        return SWIG_TOKEN_ID;
      else if (c == '\"') {
        s->start_line = s->line;
        Clear(s->text);
        state = 78;
      } else if (c == '\'') {
        {
          /* swig4ada: the prefix is kept, as it says what type the literal is of: the text is the prefix and the quote. */
          int length = Len(s->text) - 1;
          if (length < 0) length = 0;
          if (length > 3) length = 3;
          strncpy(s->char_prefix, Char(s->text), (size_t) length);
          s->char_prefix[length] = 0;
        }
        s->start_line = s->line;
        Clear(s->text);
        state = 79;
      } else if (isalnum(c) || (c == '_') || (c == '$'))
        state = 7;
      else {
        retract(s, 1);
        return SWIG_TOKEN_ID;
      }
      break;

    case 78: /* Processing a wide string literal*/
      if ((c = nextchar(s)) == EOF) {
        Swig_error(cparse_file, cparse_start_line, "Unterminated wide string\n");
        return SWIG_TOKEN_ERROR;
      }
      if (c == '\"') {
        Delitem(s->text, DOH_END);
        return SWIG_TOKEN_WSTRING;
      } else if (c == '\\') {
        Delitem(s->text, DOH_END);
        get_escape(s);
      }
      break;

    case 79: /* Processing a wide char literal */
      if ((c = nextchar(s)) == EOF) {
        Swig_error(cparse_file, cparse_start_line, "Unterminated wide character constant\n");
        return SWIG_TOKEN_ERROR;
      }
      if (c == '\'') {
        Delitem(s->text, DOH_END);
        return (SWIG_TOKEN_WCHAR);
      } else if (c == '\\') {
        Delitem(s->text, DOH_END);
        get_escape(s);
      }
      break;

    case 8: /* A numerical digit */
      if ((c = nextchar_of_number(s, 0)) == EOF)
        return SWIG_TOKEN_INT;
      if (c == '.') {
        state = 81;
      } else if ((c == 'e') || (c == 'E')) {
        state = 82;
      } else if ((c == 'f') || (c == 'F')) {
        return sized_suffix(s);     /* swig4ada */
      } else if (isdigit(c)) {
        state = 8;
      } else if ((c == 'l') || (c == 'L')) {
        state = 87;
      } else if ((c == 'u') || (c == 'U')) {
        state = 88;
      } else {
        retract(s, 1);
        return SWIG_TOKEN_INT;
      }
      break;
    case 81: /* A floating pointer number of some sort */
      if ((c = nextchar_of_number(s, 0)) == EOF)
        return SWIG_TOKEN_DOUBLE;
      if (isdigit(c))
        state = 81;
      else if ((c == 'e') || (c == 'E'))
        state = 820;
      else if ((c == 'f') || (c == 'F')) {
        return sized_suffix(s);     /* swig4ada */
      } else if ((c == 'l') || (c == 'L')) {
        /* swig4ada: the suffix is kept. Upstream takes it off ('Delitem(s->text, DOH_END);'), for the languages whose
           numbers have none: the Ada module works the value out as C does, and a 'double' in an expression with a
           'long double' ('0.1 + 1.0L') is then no longer told from one. */
        return SWIG_TOKEN_LONGDOUBLE;
      } else {
        retract(s, 1);
        return (SWIG_TOKEN_DOUBLE);
      }
      break;
    case 82:
      if ((c = nextchar(s)) == EOF) {
        Swig_error(cparse_file, cparse_start_line, "Exponent does not have any digits\n");
        return SWIG_TOKEN_ERROR;
      }
      if ((isdigit(c)) || (c == '-') || (c == '+'))
        state = 86;
      else {
        retract(s, 2);
        Swig_error(cparse_file, cparse_start_line, "Exponent does not have any digits\n");
        return SWIG_TOKEN_ERROR;
      }
      break;
    case 820:
      /* Like case 82, but we've seen a decimal point. */
      if ((c = nextchar(s)) == EOF) {
        Swig_error(cparse_file, cparse_start_line, "Exponent does not have any digits\n");
        return SWIG_TOKEN_ERROR;
      }
      if ((isdigit(c)) || (c == '-') || (c == '+'))
        state = 86;
      else {
        retract(s, 2);
        Swig_error(cparse_file, cparse_start_line, "Exponent does not have any digits\n");
        return SWIG_TOKEN_ERROR;
      }
      break;
    case 83:
      /* Might be a hexadecimal, octal or binary number */
      if ((c = nextchar_of_number(s, 0)) == EOF)
        return SWIG_TOKEN_INT;
      if (isdigit(c))
        state = 84;
      else if ((c == 'e') || (c == 'E'))
        state = 82;
      else if ((c == 'x') || (c == 'X'))
        state = 85;
      else if ((c == 'b') || (c == 'B'))
        state = 850;
      else if (c == '.')
        state = 81;
      else if ((c == 'l') || (c == 'L')) {
        state = 87;
      } else if ((c == 'u') || (c == 'U')) {
        state = 88;
      } else {
        retract(s, 1);
        return SWIG_TOKEN_INT;
      }
      break;
    case 84:
      /* This is an octal number */
      if (c == '8' || c == '9') {
        Swig_error(Scanner_file(s), Scanner_line(s), "Invalid digit '%c' in octal constant\n", c);
      }
      if ((c = nextchar_of_number(s, 0)) == EOF)
        return SWIG_TOKEN_INT;
      if (isdigit(c))
        state = 84;
      else if (c == '.')
        state = 81;
      else if ((c == 'e') || (c == 'E'))
        state = 82;
      else if ((c == 'l') || (c == 'L')) {
        state = 87;
      } else if ((c == 'u') || (c == 'U')) {
        state = 88;
      } else {
        retract(s, 1);
        return SWIG_TOKEN_INT;
      }
      break;
    case 85:
      /* This is an hex number */
      if ((c = nextchar_of_number(s, 1)) == EOF)
        return SWIG_TOKEN_INT;
      if (isxdigit(c))
        state = 85;
      else if (c == '.') /* hexadecimal float */
        state = 860;
      else if ((c == 'p') || (c == 'P')) /* hexadecimal float */
        state = 820;
      else if ((c == 'l') || (c == 'L')) {
        state = 87;
      } else if ((c == 'u') || (c == 'U')) {
        state = 88;
      } else {
        retract(s, 1);
        return SWIG_TOKEN_INT;
      }
      break;
    case 850:
      /* This is a binary number */
      if ((c = nextchar_of_number(s, 0)) == EOF)
        return SWIG_TOKEN_INT;
      if ((c == '0') || (c == '1'))
        state = 850;
      else if (isdigit(c)) {
        Swig_error(Scanner_file(s), Scanner_line(s), "Invalid digit '%c' in binary constant\n", c);
      } else if ((c == 'l') || (c == 'L')) {
        state = 87;
      } else if ((c == 'u') || (c == 'U')) {
        state = 88;
      } else {
        retract(s, 1);
        return SWIG_TOKEN_INT;
      }
      break;
    case 860:
      /* hexadecimal float */
      if ((c = nextchar_of_number(s, 1)) == EOF) {
        Swig_error(cparse_file, cparse_start_line, "Hexadecimal floating literals require an exponent\n");
        return SWIG_TOKEN_ERROR;
      }
      if (isxdigit(c))
        state = 860;
      else if ((c == 'p') || (c == 'P'))
        state = 820;
      else {
        retract(s, 2);
        Swig_error(cparse_file, cparse_start_line, "Hexadecimal floating literals require an exponent\n");
        return SWIG_TOKEN_ERROR;
      }
      break;
    case 86:
      /* Rest of floating point number */

      if ((c = nextchar_of_number(s, 0)) == EOF)
        return SWIG_TOKEN_DOUBLE;
      if (isdigit(c))
        state = 86;
      else if ((c == 'f') || (c == 'F')) {
        return sized_suffix(s);     /* swig4ada */
      } else if ((c == 'l') || (c == 'L')) {
        /* swig4ada: the suffix is kept. Upstream takes it off ('Delitem(s->text, DOH_END);'), for the languages whose
           numbers have none: the Ada module works the value out as C does, and a 'double' in an expression with a
           'long double' ('0.1 + 1.0L') is then no longer told from one. */
        return SWIG_TOKEN_LONGDOUBLE;
      } else {
        retract(s, 1);
        return SWIG_TOKEN_DOUBLE;
      }
      break;

    case 87:
      /* A long integer of some sort */
      if ((c = nextchar(s)) == EOF)
        return SWIG_TOKEN_LONG;
      if ((c == 'u') || (c == 'U')) {
        return SWIG_TOKEN_ULONG;
      } else if ((c == 'l') || (c == 'L')) {
        state = 870;
      } else {
        retract(s, 1);
        return SWIG_TOKEN_LONG;
      }
      break;

      /* A long long integer */

    case 870:
      if ((c = nextchar(s)) == EOF)
        return SWIG_TOKEN_LONGLONG;
      if ((c == 'u') || (c == 'U')) {
        return SWIG_TOKEN_ULONGLONG;
      } else {
        retract(s, 1);
        return SWIG_TOKEN_LONGLONG;
      }

      /* An unsigned number */
    case 88:

      if ((c = nextchar(s)) == EOF)
        return SWIG_TOKEN_UINT;
      if ((c == 'l') || (c == 'L')) {
        state = 880;
      } else {
        retract(s, 1);
        return SWIG_TOKEN_UINT;
      }
      break;

      /* Possibly an unsigned long long or unsigned long */
    case 880:
      if ((c = nextchar(s)) == EOF)
        return SWIG_TOKEN_ULONG;
      if ((c == 'l') || (c == 'L'))
        return SWIG_TOKEN_ULONGLONG;
      else {
        retract(s, 1);
        return SWIG_TOKEN_ULONG;
      }

      /* A character constant */
    case 9:
      if ((c = nextchar(s)) == EOF) {
        Swig_error(cparse_file, cparse_start_line, "Unterminated character constant\n");
        return SWIG_TOKEN_ERROR;
      }
      if (c == '\'') {
        Delitem(s->text, DOH_END);
        return (SWIG_TOKEN_CHAR);
      } else if (c == '\\') {
        Delitem(s->text, DOH_END);
        get_escape(s);
      }
      break;

      /* A period or an ellipsis or maybe a floating point number */

    case 100:
      if ((c = nextchar(s)) == EOF)
        return (0);
      if (isdigit(c))
        state = 81;
      else if (c == '.')
        state = 101;
      else {
        retract(s, 1);
        return SWIG_TOKEN_PERIOD;
      }
      break;

      /* An ellipsis */

    case 101:
      if ((c = nextchar(s)) == EOF)
        return (0);
      if (c == '.') {
        return SWIG_TOKEN_ELLIPSIS;
      } else {
        retract(s, 2);
        return SWIG_TOKEN_PERIOD;
      }
      break;

    /* A left bracket or a double left bracket */
    case 102:

      if ((c = nextchar(s)) == EOF) {
        return SWIG_TOKEN_LBRACKET;
      } else if (c == '[') {
        return SWIG_TOKEN_LLBRACKET;
      } else {
        retract(s, 1);
        return SWIG_TOKEN_LBRACKET;
      }
      break;

    /* a right bracket or a double right bracket */
    case 103:
      if ((c = nextchar(s)) == EOF) {
        return SWIG_TOKEN_RBRACKET;
      } else if (c == ']') {
        return SWIG_TOKEN_RRBRACKET;
      } else {
        retract(s, 1);
        return SWIG_TOKEN_RBRACKET;
      }
      break;

    case 200: /* PLUS, PLUSPLUS, PLUSEQUAL */
      if ((c = nextchar(s)) == EOF)
        return SWIG_TOKEN_PLUS;
      else if (c == '+')
        return SWIG_TOKEN_PLUSPLUS;
      else if (c == '=')
        return SWIG_TOKEN_PLUSEQUAL;
      else {
        retract(s, 1);
        return SWIG_TOKEN_PLUS;
      }
      break;

    case 210: /* MINUS, MINUSMINUS, MINUSEQUAL, ARROW */
      if ((c = nextchar(s)) == EOF)
        return SWIG_TOKEN_MINUS;
      else if (c == '-')
        return SWIG_TOKEN_MINUSMINUS;
      else if (c == '=')
        return SWIG_TOKEN_MINUSEQUAL;
      else if (c == '>')
        state = 211;
      else {
        retract(s, 1);
        return SWIG_TOKEN_MINUS;
      }
      break;

    case 211: /* ARROW, ARROWSTAR */
      if ((c = nextchar(s)) == EOF)
        return SWIG_TOKEN_ARROW;
      else if (c == '*')
        return SWIG_TOKEN_ARROWSTAR;
      else {
        retract(s, 1);
        return SWIG_TOKEN_ARROW;
      }
      break;

    case 220: /* STAR, TIMESEQUAL */
      if ((c = nextchar(s)) == EOF)
        return SWIG_TOKEN_STAR;
      else if (c == '=')
        return SWIG_TOKEN_TIMESEQUAL;
      else {
        retract(s, 1);
        return SWIG_TOKEN_STAR;
      }
      break;

    case 230: /* XOR, XOREQUAL */
      if ((c = nextchar(s)) == EOF)
        return SWIG_TOKEN_XOR;
      else if (c == '=')
        return SWIG_TOKEN_XOREQUAL;
      else {
        retract(s, 1);
        return SWIG_TOKEN_XOR;
      }
      break;

    case 240: /* LSHIFT, LSEQUAL */
      if ((c = nextchar(s)) == EOF)
        return SWIG_TOKEN_LSHIFT;
      else if (c == '=')
        return SWIG_TOKEN_LSEQUAL;
      else {
        retract(s, 1);
        return SWIG_TOKEN_LSHIFT;
      }
      break;

    case 250: /* RSHIFT, RSEQUAL */
      if ((c = nextchar(s)) == EOF)
        return SWIG_TOKEN_RSHIFT;
      else if (c == '=')
        return SWIG_TOKEN_RSEQUAL;
      else {
        retract(s, 1);
        return SWIG_TOKEN_RSHIFT;
      }
      break;

      /* An illegal character */
    default:
      return SWIG_TOKEN_ILLEGAL;
    }
  }
}

/* -----------------------------------------------------------------------------
 * Scanner_token()
 *
 * Real entry point to return the next token. Returns 0 if at end of input.
 * ----------------------------------------------------------------------------- */

int Scanner_token(Scanner *s) {
  int t;
  Delete(s->error);
  if (s->nexttoken >= 0) {
    t = s->nexttoken;
    s->nexttoken = -1;
    return t;
  }
  s->start_line = 0;
  t = look(s);
  if (!s->start_line) {
    Setline(s->text, s->line);
  } else {
    Setline(s->text, s->start_line);
  }
  return t;
}

/* -----------------------------------------------------------------------------
 * Scanner_text()
 *
 * Return the lexene associated with the last returned token.
 * ----------------------------------------------------------------------------- */

String *Scanner_text(Scanner *s) {
  return s->text;
}

/* -----------------------------------------------------------------------------
 * Scanner_char_prefix()
 *
 * swig4ada: the prefix of the last character literal which had one ("L", "u", "U" or "u8").
 * ----------------------------------------------------------------------------- */

const char *Scanner_char_prefix(Scanner *s) {
  return s->char_prefix;
}

/* -----------------------------------------------------------------------------
 * Scanner_literal_suffix()
 *
 * swig4ada: the name which stands at once after the literal that was scanned last, which is
 * passed over with it: the suffix of a literal of C++11 which a program defines ("text"_len,
 * 12_km, 10ms). Null where none does.
 * ----------------------------------------------------------------------------- */

String *Scanner_literal_suffix(Scanner *s) {
  String *suffix;
  int c;
  if (s->nexttoken >= 0 || !s->str)
    return 0;
  c = Getc(s->str);
  if (c == EOF)
    return 0;
  if (!isalpha(c) && c != '_') {
    (void)Seek(s->str, -1, SEEK_CUR);
    return 0;
  }
  suffix = NewStringEmpty();
  do {
    Putc(c, suffix);
    c = Getc(s->str);
  } while (c != EOF && (isalnum(c) || c == '_'));
  if (c != EOF)
    (void)Seek(s->str, -1, SEEK_CUR);
  return suffix;
}

/* -----------------------------------------------------------------------------
 * Scanner_is_followed_by()
 *
 * swig4ada: whether the next character which is no blank and no end of a line is the one given.
 * Nothing is taken from the input.
 * ----------------------------------------------------------------------------- */

int Scanner_is_followed_by(Scanner *s, int what) {
  long start;
  int c;
  if (s->nexttoken >= 0 || !s->str)
    return 0;
  start = Tell(s->str);
  do {
    c = Getc(s->str);
  } while (c != EOF && isspace(c));
  (void)Seek(s->str, start, SEEK_SET);
  return c == what;
}

/* -----------------------------------------------------------------------------
 * Scanner_string_prefix()
 *
 * swig4ada: the prefix of the string literal which the last token is ("u", "U" or "u8"), or "" where it has none.
 * ----------------------------------------------------------------------------- */

const char *Scanner_string_prefix(Scanner *s) {
  return s->string_prefix;
}

/* -----------------------------------------------------------------------------
 * Scanner_peek()
 *
 * swig4ada: the next character which is neither a blank nor of a comment, which is not
 * read, nor anything else of the scanner changed. It is 0 at the end of the text which
 * is being read, though more may follow in the text which that was pushed ahead of.
 * ----------------------------------------------------------------------------- */

int Scanner_peek(Scanner *s) {
  long position;
  int c;
  if (!s->str)
    return 0;
  position = Tell(s->str);
  for (;;) {
    c = Getc(s->str);
    if (c == ' ' || c == '\t' || c == '\n' || c == '\r')
      continue;
    if (c == '/') {
      int next = Getc(s->str);
      if (next == '/') {
        do {
          c = Getc(s->str);
        } while (c != EOF && c != '\n');
        continue;
      }
      if (next == '*') {
        int last = 0;
        while ((c = Getc(s->str)) != EOF && !(last == '*' && c == '/'))
          last = c;
        continue;
      }
    }
    break;
  }
  Seek(s->str, position, SEEK_SET);
  return c == EOF ? 0 : c;
}

/* -----------------------------------------------------------------------------
 * Scanner_words_end_with()
 *
 * swig4ada: whether what is yet to be read, up to the next ';', is words, blanks and
 * comments alone, of which the last word is 'word'. Nothing is read, nor anything else
 * of the scanner changed.
 * ----------------------------------------------------------------------------- */

int Scanner_words_end_with(Scanner *s, const char *word) {
  long position;
  char last[64];
  int c, length = 0, in_a_word = 0, count = 0, found = 0;
  if (!s->str)
    return 0;
  position = Tell(s->str);
  last[0] = 0;
  while (count++ < 1024) {
    c = Getc(s->str);
    if (c == ';') {
      found = strcmp(last, word) == 0;
      break;
    }
    if (c == '/') {
      int next = Getc(s->str);
      if (next == '/') {
        do {
          c = Getc(s->str);
        } while (c != EOF && c != '\n');
      } else if (next == '*') {
        int before = 0;
        while ((c = Getc(s->str)) != EOF && !(before == '*' && c == '/'))
          before = c;
      } else {
        break;
      }
      in_a_word = 0;
    } else if (c == ' ' || c == '\t' || c == '\n' || c == '\r') {
      in_a_word = 0;
    } else if (c != EOF && (isalnum(c) || c == '_') && (in_a_word ? length : 0) < (int) sizeof(last) - 1) {
      if (!in_a_word)
        length = 0;
      in_a_word = 1;
      last[length++] = (char) c;
      last[length] = 0;
    } else {
      break;		/* Anything else, a word which is too long, or the end of the text. */
    }
  }
  Seek(s->str, position, SEEK_SET);
  return found;
}

/* -----------------------------------------------------------------------------
 * Scanner_skip_line()
 *
 * Skips to the end of a line
 * ----------------------------------------------------------------------------- */

void Scanner_skip_line(Scanner *s) {
  Clear(s->text);
  Setfile(s->text, Getfile(s->str));
  Setline(s->text, s->line);
  while (1) {
    int c;
    if ((c = nextchar(s)) == EOF)
      return;
    if (c == '\\') {
      nextchar(s);
    } else if (c == '\n') {
      return;
    }
  }
}

/* -----------------------------------------------------------------------------
 * Scanner_skip_balanced()
 *
 * Skips a piece of code enclosed in begin/end symbols such as '{...}' or
 * (...).  Ignores symbols inside comments or strings.
 *
 * Returns 0 on success, -1 if no matching endchar could be found.
 * ----------------------------------------------------------------------------- */

int Scanner_skip_balanced(Scanner *s, int startchar, int endchar) {
  int beyond = 0;     /* swig4ada: the second half of a ']]' whose first ends the text, which is given back, is no part of the text. */
  int old_line = s->line;
  long position = Tell(s->str);

  int num_levels = 1;
  int starttok = 0;
  int endtok = 0;
  switch (endchar) {
  case '}':
    starttok = SWIG_TOKEN_LBRACE;
    endtok = SWIG_TOKEN_RBRACE;
    break;
  case ')':
    starttok = SWIG_TOKEN_LPAREN;
    endtok = SWIG_TOKEN_RPAREN;
    break;
  case ']':
    starttok = SWIG_TOKEN_LBRACKET;
    endtok = SWIG_TOKEN_RBRACKET;
    break;
  case '>':
    starttok = SWIG_TOKEN_LESSTHAN;
    endtok = SWIG_TOKEN_GREATERTHAN;
    break;
  default:
    assert(0);
  }

  while (1) {
    int tok = Scanner_token(s);
    if (tok == starttok) {
      num_levels++;
    } else if (tok == endtok) {
      if (--num_levels == 0)
        break;
    } else if (tok == SWIG_TOKEN_RRBRACKET && endtok == SWIG_TOKEN_RBRACKET) {
      num_levels -= 2;
      if (num_levels <= 0) {
        if (num_levels < 0) {
          Scanner_pushtoken(s, SWIG_TOKEN_RBRACKET, "]");
          beyond = 1;
        }
        break;
      }
    } else if (tok == SWIG_TOKEN_COMMENT) {
      char *loc = Char(s->text);
      if (strncmp(loc, "/*@SWIG", 7) == 0 && loc[Len(s->text) - 3] == '@') {
        Scanner_locator(s, s->text);
      }
    } else if (tok == 0) {
      return -1;
    }
  }

  Delete(s->text);
  s->text = NewStringWithSize(Char(s->str) + position - 1, Tell(s->str) - position + 1 - beyond);
  Char(s->text)[0] = startchar;
  Setfile(s->text, Getfile(s->str));
  Setline(s->text, old_line);

  return 0;
}

/* -----------------------------------------------------------------------------
 * Scanner_get_raw_text_balanced()
 *
 * Returns raw text between 2 braces, does not change scanner state in any way
 * ----------------------------------------------------------------------------- */

/* swig4ada: puts the storage class of a declaration, which has not been read yet, ahead of the rest of it, where it stands after
   a type or a qualifier: 'const unsigned static int a', 'int static b', 'void inline f ()'. C has these words in any order, and
   the grammar in one. The words are taken up to the first which is neither a name nor the arguments of a template. */
static int is_of_storage_class(String *word) {
  static const char *const words[] = { "static", "extern", "inline", "constexpr", "consteval", "thread_local", "typedef", "friend", "virtual", 0 };
  int i = 0;
  while (words[i] && !Equal(word, words[i]))
    i++;
  return words[i] != 0;
}

static int tokens_to_the_storage_class(Scanner *s) {     /* 0 where it stands first already, or where there is none. */
  Scanner *ahead = NewScanner();
  long position = Tell(s->str);
  int others = 0;
  int open = 0;
  int found = 0;
  int count;
  Scanner_push(ahead, s->str);
  for (count = 1; open >= 0; count++) {
    int tok = Scanner_token(ahead);
    if (tok == SWIG_TOKEN_LESSTHAN) {
      open++;
    } else if (tok == SWIG_TOKEN_GREATERTHAN) {
      open--;
    } else if (tok == SWIG_TOKEN_RSHIFT) {
      open -= 2;
    } else if (tok <= 0 || tok == SWIG_TOKEN_SEMI || tok == SWIG_TOKEN_LBRACE) {
      break;
    } else if (open == 0 && tok == SWIG_TOKEN_ID) {
      if (Equal(ahead->text, "template") || Equal(ahead->text, "operator") || Equal(ahead->text, "requires"))
	break;     /* A clause of a template stays ahead of its declaration ('requires C<T> constexpr int f (T);'). */
      if (!is_of_storage_class(ahead->text))
	others = 1;
      else if (others)
	found = count;
    } else if (open == 0 && tok != SWIG_TOKEN_DCOLON && tok != SWIG_TOKEN_ENDLINE && tok != SWIG_TOKEN_COMMENT) {
      break;
    }
  }
  DelScanner(ahead);
  Seek(s->str, position, SEEK_SET);
  return found;
}

void Scanner_storage_class_first(Scanner *s) {
  String *first;
  String *rest;
  int open = 0;
  int count;
  int c = s->str && s->nexttoken < 0 ? Scanner_peek(s) : 0;
  if ((!isalpha(c) && c != '_') || (count = tokens_to_the_storage_class(s)) == 0)
    return;
  first = NewStringEmpty();
  rest = NewStringEmpty();
  for (; count > 0; count--) {
    long start = Tell(s->str);
    int tok = Scanner_token(s);
    if (tok == SWIG_TOKEN_COMMENT) {
      if (strncmp(Char(s->text), "/*@SWIG", 7) == 0)
	Scanner_locator(s, s->text);
    } else if (open == 0 && tok == SWIG_TOKEN_ID && is_of_storage_class(s->text)) {
      Printf(first, "%s ", s->text);
    } else if (tok != SWIG_TOKEN_ENDLINE) {
      String *text = NewStringWithSize(Char(s->str) + start, Tell(s->str) - start);
      open += tok == SWIG_TOKEN_LESSTHAN ? 1 : tok == SWIG_TOKEN_GREATERTHAN ? -1 : tok == SWIG_TOKEN_RSHIFT ? -2 : 0;
      Append(rest, text);
      Delete(text);
    }
  }
  Replaceall(rest, "\n", " ");
  Printf(first, "%s ", rest);
  Seek(first, 0, SEEK_SET);
  Setfile(first, Getfile(s->str));
  Setline(first, s->line);
  Scanner_push(s, first);
  Delete(first);
  Delete(rest);
}

/* swig4ada: what a '<' or a '>' is, which has been read: a bracket of a template, or a comparison. The grammar cannot tell,
   and upstream has a comparison within brackets alone.

   'Scanner_closes_a_template' says whether the last '>' closes a '<' which is open. 'Scanner_opens_a_template' says whether
   one closes the '<' which was read, in what follows it, ahead of the end of the declaration, of an enumerator or of the
   brackets it stands in, and gives 2 where a name or a number follows that one: no template in a value is followed so
   ('a < 3 && b > 1'). Each '<' which is open already needs its '>' too: that of 'A<N < 4>' closes the first, and the second
   is a comparison. A '<' after a bracket, a number or a character is one in any case, and is not counted ('A<sizeof (T) < 4>').
   It gives 3 where one is closed only if another, after a name in what follows, is a comparison. 'Scanner_is_no_template' takes the '<' back from those which are open. 'Scanner_bracket_level'
   is greater within brackets, round ones or those of a template, than outside them. */
int Scanner_closes_a_template(Scanner *s) {
  return s->closes_a_template;
}

int Scanner_bracket_level(Scanner *s) {
  int *count = brackets_count(s);
  return Len(s->brackets) * 10000 + (count ? *count : 0);
}

void Scanner_is_no_template(Scanner *s) {
  int *count = brackets_count(s);
  if (count && *count > 0)
    (*count)--;
}

/* The next token in what is read ahead. The end of a line and a comment are tokens too, and say nothing here. */
static int token_ahead(Scanner *s) {
  int tok;
  do {
    tok = Scanner_token(s);
  } while (tok == SWIG_TOKEN_ENDLINE || tok == SWIG_TOKEN_COMMENT);
  return tok;
}

/* The '<' of the innermost level which are open, up to that one which begins the parameters of a template: each has its '>' ahead
   of what ends the arguments of a template. */
static int arguments_open(Scanner *s) {
  int *count = brackets_count(s);
  int n = 0;
  while (count && n < *count && !(count[2] & brackets_bit(*count - n)))
    n++;
  return n;
}

int Scanner_opens_a_template(Scanner *s) {
  Scanner *ahead;
  long position;
  int needed = arguments_open(s);     /* Those which are to be closed, this one among them. */
  int open = 1;
  int lowest = 1;
  int depth = 0;
  int perhaps = 0;      /* The '<' after a name in what follows, each of which may be a comparison. */
  int follower = 0;     /* What follows the '>' which closes this one: 1 is a name or a number, and -1 is anything else. */
  int closers = 0;
  int before = 0;
  int found;
  int tok;
  if (!s->str)
    return 1;
  if (needed < 1)
    needed = 1;
  position = Tell(s->str);
  ahead = NewScanner();
  Scanner_push(ahead, s->str);
  while (depth >= 0 && (open > 1 - needed || (lowest == 0 && !follower)) && (tok = token_ahead(ahead)) > 0) {
    if (lowest == 0 && !follower) {     /* One '>>' may close the template which this one is an argument of too, and has none. */
      follower = ((tok == SWIG_TOKEN_ID && !Equal(ahead->text, "const") && !Equal(ahead->text, "volatile"))
		  || (tok >= SWIG_TOKEN_FLOAT && tok <= SWIG_TOKEN_CHAR) || tok == SWIG_TOKEN_LONGLONG || tok == SWIG_TOKEN_ULONGLONG) ? 1 : -1;
      if (open <= 1 - needed)
	break;
    }
    if (depth == 0 && before == SWIG_TOKEN_RBRACE && tok == SWIG_TOKEN_ID)
      break;     /* The next declaration, after the body of this one. */
    if (tok == SWIG_TOKEN_LPAREN || tok == SWIG_TOKEN_LBRACKET || tok == SWIG_TOKEN_LBRACE)
      depth++;
    else if (tok == SWIG_TOKEN_RPAREN || tok == SWIG_TOKEN_RBRACKET || tok == SWIG_TOKEN_RBRACE)
      depth--;
    else if (depth == 0 && (tok == SWIG_TOKEN_SEMI || tok == SWIG_TOKEN_EQUAL))
      break;
    else if (depth == 0 && tok == SWIG_TOKEN_LESSTHAN && before == SWIG_TOKEN_ID) {
      open++;
      perhaps++;
    } else if (depth == 0 && (tok == SWIG_TOKEN_GREATERTHAN || tok == SWIG_TOKEN_RSHIFT)) {
      open -= tok == SWIG_TOKEN_RSHIFT ? 2 : 1;
      closers++;
      if (open < lowest)
	lowest = open;
    } else if (tok == SWIG_TOKEN_DCOLON && before == SWIG_TOKEN_GREATERTHAN && open >= lowest && perhaps) {
      perhaps--;     /* That one was no comparison: '< rank<U>::value'. */
    }
    before = tok;
  }
  if (open <= 1 - needed)
    found = follower == 1 ? 2 : 1;
  else     /* As many as are not closed are comparisons, and those which follow are taken for such first. */
    found = closers && perhaps >= lowest - (1 - needed) ? 3 : 0;
  DelScanner(ahead);
  Seek(s->str, position, SEEK_SET);
  return found;
}

/* swig4ada: whether what was read last stands in the arguments of a template (1), in its parameters (2), or in neither (0):
   within the innermost brackets, or in those around them where 'outside' is set, as it is for a '(' which was read. And
   whether it stands in the arguments of one at all, whatever brackets are between. */
int Scanner_stands_in_a_template(Scanner *s, int outside) {
  int *count = Len(s->brackets) > outside ? (int *)Data(Getitem(s->brackets, outside)) : 0;
  return count && *count > 0 ? ((count[2] & brackets_bit(*count)) ? 2 : 1) : 0;
}

int Scanner_stands_in_arguments(Scanner *s) {
  int i;
  for (i = 0; i < Len(s->brackets); i++) {
    if (Scanner_stands_in_a_template(s, i) == 1)
      return 1;
    if (((int *)Data(Getitem(s->brackets, i)))[1])
      return 0;
  }
  return 0;
}

/* Whether what was read last stands where a declaration does, and in no brackets but the braces of a class or a namespace. 'outside' is
   set for a '(', as above. */
int Scanner_stands_in_a_declaration(Scanner *s, int outside) {
  int *count = Len(s->brackets) > outside ? (int *)Data(Getitem(s->brackets, outside)) : 0;
  return count && *count == 0 && (count[1] || Len(s->brackets) == 1 + outside);
}

static int is_one_of(const char *word, const char **words) {
  for (; *words; words++)
    if (strcmp(word, *words) == 0)
      return 1;
  return 0;
}

static int is_a_qualifier(const char *word) {
  static const char *words[] = {"const", "volatile", "restrict", "__restrict", "__restrict__", "noexcept", 0};
  return is_one_of(word, words);
}

/* swig4ada: the words of the language which are types. */
static int is_a_word_of_a_type(const char *word) {
  static const char *words[] = {"void", "bool", "char", "short", "int", "long", "float", "double", "signed", "unsigned", "wchar_t", "char8_t",
				"char16_t", "char32_t", "auto", "__int8", "__int16", "__int32", "__int64", "_Bool", "_Complex", 0};
  return is_one_of(word, words);
}

/* Reads up to the '>' of a '<' which was read, and returns 0 where the brackets which it stands in end ahead of it. */
static int skip_the_arguments(Scanner *ahead) {
  int open = 1;
  int depth = 0;
  int tok;
  while (open > 0 && (tok = token_ahead(ahead)) > 0) {
    if (tok == SWIG_TOKEN_LPAREN || tok == SWIG_TOKEN_LBRACKET || tok == SWIG_TOKEN_LBRACE)
      depth++;
    else if (tok == SWIG_TOKEN_RPAREN || tok == SWIG_TOKEN_RBRACKET || tok == SWIG_TOKEN_RBRACE) {
      if (--depth < 0)
	return 0;
    } else if (depth > 0)
      continue;
    else if (tok == SWIG_TOKEN_SEMI)
      return 0;
    else if (tok == SWIG_TOKEN_LESSTHAN)
      open++;
    else if (tok == SWIG_TOKEN_GREATERTHAN)
      open--;
    else if (tok == SWIG_TOKEN_RSHIFT)
      open -= 2;
  }
  return open <= 0;
}

/* swig4ada: what the brackets hold of which the '(' was read, as far as it shows: values, as those of a call ('g (1, x + 2)'), a
   cast ('int (-1)') or of a variable which is given its value so ('int x (3);'), or parameters, as those of the type of a
   function ('int (int, T &)') or of its declaration. Names alone may be either: 'name' is then the one name which there is,
   with '<>' for its arguments, and is empty where there are more. 'follows' is said of these, and where the brackets are
   empty: whether an operator follows them, as it follows no type, an '...', or what belongs to the type of a function. */
int Scanner_brackets_hold(Scanner *s, String *name, int *follows) {
  static const char *of_a_value[] = {"sizeof", "alignof", "true", "false", "nullptr", "NULL", "new", "this", "static_cast", "const_cast",
				     "reinterpret_cast", "dynamic_cast", "noexcept", "typeid", "not", "compl", 0};
  static const char *of_a_class[] = {"struct", "union", "enum", "class", "typename", "template", "decltype", "register", "operator", 0};
  Scanner *ahead;
  long position;
  int holds = SWIG_BRACKETS_EMPTY;
  int depth = 1;
  int begins = 1;        /* No token of the parameter, or of the value, has been read. */
  int one_name = 1;
  int after_a_type = 0;  /* The token before is a word of the language which is a type. */
  int before = 0;
  int tok = 0;
  *follows = SWIG_BRACKETS_END;
  if (!s->str)
    return SWIG_BRACKETS_PARAMETERS;
  position = Tell(s->str);
  ahead = NewScanner();
  Scanner_push(ahead, s->str);
  while ((holds == SWIG_BRACKETS_EMPTY || holds == SWIG_BRACKETS_NAMES) && depth > 0 && (tok = token_ahead(ahead)) > 0) {
    const char *word = tok == SWIG_TOKEN_ID ? Char(ahead->text) : 0;
    int is_a_sign = before == SWIG_TOKEN_STAR || before == SWIG_TOKEN_AND || before == SWIG_TOKEN_LAND;     /* Of a pointer or a reference, or an operator. */
    if (tok == SWIG_TOKEN_RPAREN && --depth == 0) {
      if (is_a_sign || after_a_type)
	holds = SWIG_BRACKETS_PARAMETERS;
      break;
    }
    holds = SWIG_BRACKETS_NAMES;
    if (depth == 1 && after_a_type && tok != SWIG_TOKEN_LPAREN && tok != SWIG_TOKEN_LBRACE) {
      holds = SWIG_BRACKETS_PARAMETERS;
    } else if (is_a_sign && begins == 2 && (tok == SWIG_TOKEN_DCOLON || tok == SWIG_TOKEN_LPAREN || (word && !is_a_qualifier(word)))) {
      holds = SWIG_BRACKETS_VALUES;     /* '&name' and '*name': a parameter begins with its type. */
    } else if (is_a_sign && !(begins == 2 && tok == SWIG_TOKEN_STAR)
	       && (tok == SWIG_TOKEN_COMMA || tok == SWIG_TOKEN_RPAREN || tok == SWIG_TOKEN_STAR || tok == SWIG_TOKEN_AND || tok == SWIG_TOKEN_LAND
		   || tok == SWIG_TOKEN_LBRACKET || tok == SWIG_TOKEN_ELLIPSIS || (word && is_a_qualifier(word)))) {
      holds = SWIG_BRACKETS_PARAMETERS;
    } else if (word) {
      if (is_one_of(word, of_a_value))
	holds = SWIG_BRACKETS_VALUES;
      else if (is_a_qualifier(word) || is_one_of(word, of_a_class) || (depth == 1 && (before == SWIG_TOKEN_ID || before == SWIG_TOKEN_GREATERTHAN)))
	holds = SWIG_BRACKETS_PARAMETERS;     /* Two words in a row are a type and a name. */
      else if (before == SWIG_TOKEN_DCOLON || begins)
	Printf(name, "%s", word);
    } else if (tok == SWIG_TOKEN_DCOLON) {
      Printf(name, "::");
    } else if (tok == SWIG_TOKEN_LESSTHAN && before == SWIG_TOKEN_ID) {
      if (!skip_the_arguments(ahead))
	holds = SWIG_BRACKETS_VALUES;     /* It is a comparison. */
      Printf(name, "<>");
      tok = SWIG_TOKEN_GREATERTHAN;
    } else if ((tok >= SWIG_TOKEN_FLOAT && tok <= SWIG_TOKEN_PERIOD) || tok == SWIG_TOKEN_LONGLONG || tok == SWIG_TOKEN_ULONGLONG || tok == SWIG_TOKEN_STRING
	       || tok == SWIG_TOKEN_BOOL || tok == SWIG_TOKEN_WSTRING || tok == SWIG_TOKEN_WCHAR || tok == SWIG_TOKEN_QUESTION
	       || (Scanner_isoperator(tok) && tok != SWIG_TOKEN_EQUAL && tok != SWIG_TOKEN_COMMA && tok != SWIG_TOKEN_STAR && tok != SWIG_TOKEN_AND
		   && tok != SWIG_TOKEN_LAND)) {
      holds = SWIG_BRACKETS_VALUES;
    } else if (tok == SWIG_TOKEN_EQUAL || tok == SWIG_TOKEN_DCOLONSTAR || (tok == SWIG_TOKEN_ELLIPSIS && begins)) {
      holds = SWIG_BRACKETS_PARAMETERS;     /* A default, a pointer to a member, or any number of them. */
    } else if (tok == SWIG_TOKEN_LBRACE || ((tok == SWIG_TOKEN_LPAREN || tok == SWIG_TOKEN_LBRACKET) && begins && depth == 1)) {
      holds = SWIG_BRACKETS_VALUES;
    } else if (tok == SWIG_TOKEN_LPAREN) {
      depth++;
      one_name = 0;
    } else if (tok == SWIG_TOKEN_LBRACKET) {
      one_name = 0;
      if (Scanner_skip_balanced(ahead, '[', ']') < 0)
	break;
      tok = SWIG_TOKEN_RBRACKET;
    } else if (tok == SWIG_TOKEN_SEMI || tok == SWIG_TOKEN_RBRACE) {
      break;     /* The brackets are not closed. */
    } else {
      one_name = 0;
    }
    after_a_type = word && is_a_word_of_a_type(word);
    if (after_a_type)
      one_name = 0;
    begins = tok == SWIG_TOKEN_COMMA && depth == 1 ? 1 : (begins && (tok == SWIG_TOKEN_STAR || tok == SWIG_TOKEN_AND || tok == SWIG_TOKEN_LAND)) ? 2 : 0;
    before = tok;
  }
  if (holds == SWIG_BRACKETS_EMPTY || holds == SWIG_BRACKETS_NAMES) {
    tok = token_ahead(ahead);
    if (tok == SWIG_TOKEN_ELLIPSIS) {
      *follows = SWIG_BRACKETS_ELLIPSIS;
    } else if (tok == SWIG_TOKEN_AND || tok == SWIG_TOKEN_LAND) {
      tok = token_ahead(ahead);
      *follows = tok == SWIG_TOKEN_GREATERTHAN || tok == SWIG_TOKEN_RSHIFT || tok == SWIG_TOKEN_COMMA || tok == SWIG_TOKEN_RPAREN || tok == SWIG_TOKEN_ELLIPSIS
	|| (tok == SWIG_TOKEN_ID && is_a_qualifier(Char(ahead->text))) ? SWIG_BRACKETS_OF_A_TYPE : SWIG_BRACKETS_OPERATOR;
    } else if (tok == SWIG_TOKEN_ID) {
      *follows = is_a_qualifier(Char(ahead->text)) ? SWIG_BRACKETS_OF_A_TYPE : SWIG_BRACKETS_END;
    } else if (tok == SWIG_TOKEN_LPAREN || tok == SWIG_TOKEN_LBRACKET || tok == SWIG_TOKEN_QUESTION || tok == SWIG_TOKEN_COLON || tok == SWIG_TOKEN_PERIOD
	       || (Scanner_isoperator(tok) && tok != SWIG_TOKEN_COMMA && tok != SWIG_TOKEN_GREATERTHAN && tok != SWIG_TOKEN_RSHIFT && tok != SWIG_TOKEN_EQUAL)) {
      *follows = SWIG_BRACKETS_OPERATOR;
    }
  }
  if (!one_name || holds != SWIG_BRACKETS_NAMES)
    Clear(name);
  DelScanner(ahead);
  Seek(s->str, position, SEEK_SET);
  return holds;
}

/* swig4ada: reads a name, with what qualifies it, and the ')' after it: whether round brackets which were opened hold that alone.
   'begins' is the token which it begins with: a '::', or the first word of it. The dimensions of an array may follow the name where
   'of_an_array' is set. Where 'of_an_operator' is given, the name may end with an operator ('int (operator-) (const V &) const;', as
   Eigen's macros write it), and it is set where it does. */
static int skip_a_name_in_brackets(Scanner *ahead, int *begins, int of_an_array, int *of_an_operator) {
  int before = SWIG_TOKEN_DCOLON;
  int tok;
  *begins = 0;
  while ((tok = token_ahead(ahead)) > 0) {
    if (of_an_operator && *of_an_operator) {     /* The symbol of the operator, which ends the name: '-', '()', '[]', 'new[]'. */
      if (tok == SWIG_TOKEN_LPAREN || tok == SWIG_TOKEN_LBRACKET)
	tok = token_ahead(ahead) == (tok == SWIG_TOKEN_LPAREN ? SWIG_TOKEN_RPAREN : SWIG_TOKEN_RBRACKET) ? token_ahead(ahead) : 0;
      else if (tok == SWIG_TOKEN_ID && (Equal(Scanner_text(ahead), "new") || Equal(Scanner_text(ahead), "delete"))) {
	tok = token_ahead(ahead);
	if (tok == SWIG_TOKEN_LBRACKET)
	  tok = token_ahead(ahead) == SWIG_TOKEN_RBRACKET ? token_ahead(ahead) : 0;
      } else
	tok = Scanner_isoperator(tok) ? token_ahead(ahead) : 0;
      break;
    }
    if (tok == SWIG_TOKEN_LESSTHAN && before == SWIG_TOKEN_ID && skip_the_arguments(ahead))
      tok = SWIG_TOKEN_GREATERTHAN;
    else if (!((tok == SWIG_TOKEN_ID && before == SWIG_TOKEN_DCOLON && !is_a_word_of_a_type(Char(ahead->text)))
	       || (tok == SWIG_TOKEN_DCOLON && (before != SWIG_TOKEN_DCOLON || !*begins))))
      break;
    if (!*begins)
      *begins = tok;
    if (of_an_operator)
      *of_an_operator = tok == SWIG_TOKEN_ID && Equal(Scanner_text(ahead), "operator");
    before = tok;
  }
  while (of_an_array && tok == SWIG_TOKEN_LBRACKET && before != SWIG_TOKEN_DCOLON && Scanner_skip_balanced(ahead, '[', ']') >= 0)
    tok = token_ahead(ahead);
  return tok == SWIG_TOKEN_RPAREN && before != SWIG_TOKEN_DCOLON;
}

/* swig4ada: whether the brackets of which the '(' was read hold the name of what is declared: 1 where its parameters follow ('R (min)
   ()'), and 2 where nothing but the rest of a variable does ('int (a);', 'int (a) [3];'), as may follow the parameter of a constructor
   too. The brackets keep a macro 'min' from being expanded, and say nothing. Those ahead of a '::' are needed ('R (::min) ()'). So it
   is with those within the brackets of a pointer ('void (*(table [4])) (void);', 'int (*(row)) [3];'): 1. The name of an operator
   is that of a function alone ('int (operator-) (const V &) const;'), which upstream's grammar took for a constructor, with an error
   where a qualifier followed its parameters. */
int Scanner_declares_a_name_in_brackets(Scanner *s) {
  Scanner *ahead;
  long position;
  int found = 0;
  int begins;
  int of_an_operator = 0;
  if (!s->str)
    return 0;
  position = Tell(s->str);
  ahead = NewScanner();
  Scanner_push(ahead, s->str);
  if (skip_a_name_in_brackets(ahead, &begins, 1, &of_an_operator) && begins == SWIG_TOKEN_ID) {
    int tok = token_ahead(ahead);
    if (tok == SWIG_TOKEN_LPAREN)
      found = 1;
    else if (tok == SWIG_TOKEN_RPAREN)
      found = (tok = token_ahead(ahead)) == SWIG_TOKEN_LPAREN || tok == SWIG_TOKEN_LBRACKET;
    else if (of_an_operator)
      found = 0;
    else if (tok == SWIG_TOKEN_SEMI || tok == SWIG_TOKEN_LBRACKET || tok == SWIG_TOKEN_COMMA || tok == SWIG_TOKEN_EQUAL || tok == SWIG_TOKEN_COLON)
      found = 2;
  }
  DelScanner(ahead);
  Seek(s->str, position, SEEK_SET);
  return found;
}

/* swig4ada: whether the ':' which is the next character begins the bases of a class, and is no '::'. */
int Scanner_is_followed_by_bases(Scanner *s) {
  long position;
  int c;
  if (!s->str)
    return 0;
  position = Tell(s->str);
  do {
    c = Getc(s->str);
  } while (c != EOF && c != ':');
  c = Getc(s->str);
  Seek(s->str, position, SEEK_SET);
  return c != ':';
}

/* swig4ada: called where 'using' has been read: whether it makes an alias of a type which it defines ('using slot = union { int i;
   float f; };'), which the grammar has not. It is read as the typedef which it is: 'slot =' is passed over, and the name is put
   after the closing brace, where a typedef has it. */
int Scanner_alias_of_definition(Scanner *s) {
  static const char *const words[] = { "struct", "union", "class", "enum", 0 };
  Scanner *ahead;
  String *name = 0;
  long position, after_the_name = 0;
  long closing = -1;
  if (!s->str)
    return 0;
  position = Tell(s->str);
  ahead = NewScanner();
  Scanner_push(ahead, s->str);
  if (token_ahead(ahead) == SWIG_TOKEN_ID) {
    name = NewStringf(" %s", Scanner_text(ahead));
    if (token_ahead(ahead) == SWIG_TOKEN_EQUAL) {
      int i = 0;
      int tok;
      after_the_name = Tell(s->str);
      tok = token_ahead(ahead);
      while (tok == SWIG_TOKEN_ID && words[i] && !Equal(Scanner_text(ahead), words[i]))
        i++;
      if (tok == SWIG_TOKEN_ID && words[i]) {
        do {     /* Its name, and its bases or its underlying type. */
          tok = token_ahead(ahead);
        } while (tok == SWIG_TOKEN_ID || tok == SWIG_TOKEN_COLON || tok == SWIG_TOKEN_DCOLON || tok == SWIG_TOKEN_COMMA);
        if (tok == SWIG_TOKEN_LBRACE && Scanner_skip_balanced(ahead, '{', '}') >= 0)
          closing = Tell(s->str);
      }
    }
  }
  DelScanner(ahead);
  if (closing >= 0)
    Insert(s->str, (int) closing, name);
  Seek(s->str, closing >= 0 ? after_the_name : position, SEEK_SET);
  Delete(name);
  return closing >= 0;
}

/* swig4ada: passes over what is left of a declaration, up to the ';' which ends it, which is yet to be read. */
void Scanner_skip_to_semicolon(Scanner *s) {
  int depth = 0;
  int tok = token_ahead(s);
  while (tok > 0 && !(tok == SWIG_TOKEN_SEMI && depth <= 0)) {
    if (tok == SWIG_TOKEN_LPAREN || tok == SWIG_TOKEN_LBRACE)
      depth++;
    else if (tok == SWIG_TOKEN_RPAREN || tok == SWIG_TOKEN_RBRACE)
      depth--;
    tok = token_ahead(s);
  }
  if (tok == SWIG_TOKEN_SEMI)
    Scanner_pushtoken(s, tok, ";");
}

/* swig4ada: the text of what is left of a declaration, passed over likewise. */
String *Scanner_text_to_semicolon(Scanner *s) {
  String *from = s->str;
  long position = from ? Tell(from) : 0;
  Scanner_skip_to_semicolon(s);
  if (!from || s->str != from || Tell(from) <= position)
    return NewStringEmpty();
  return NewStringWithSize(Char(from) + position, (int) (Tell(from) - position - 1));
}

/* swig4ada: whether the brackets of which the '(' was read hold the name of a function, which is called: '(L::max) ()', by which a
   header keeps a macro 'max' from being expanded. Where the call has one argument it may be a cast, and is read as one. */
int Scanner_calls_a_name_in_brackets(Scanner *s) {
  Scanner *ahead;
  long position;
  int found = 0;
  int begins;
  int tok;
  if (!s->str)
    return 0;
  position = Tell(s->str);
  ahead = NewScanner();
  Scanner_push(ahead, s->str);
  if (skip_a_name_in_brackets(ahead, &begins, 0, 0)) {
    int depth = 0;
    int arguments = 0;
    while (!found && (tok = token_ahead(ahead)) > 0 && tok != SWIG_TOKEN_SEMI) {
      if (depth == 0 && tok != SWIG_TOKEN_LPAREN)
	break;     /* No call follows the brackets. */
      if (tok == SWIG_TOKEN_RPAREN && depth == 1) {
	found = !arguments;
	break;
      }
      if (depth > 0)
	arguments = 1;
      if (tok == SWIG_TOKEN_LPAREN || tok == SWIG_TOKEN_LBRACKET || tok == SWIG_TOKEN_LBRACE)
	depth++;
      else if (tok == SWIG_TOKEN_RPAREN || tok == SWIG_TOKEN_RBRACKET || tok == SWIG_TOKEN_RBRACE)
	depth--;
      else if (tok == SWIG_TOKEN_COMMA && depth == 1)
	found = 1;
    }
  }
  DelScanner(ahead);
  Seek(s->str, position, SEEK_SET);
  return found;
}

/* swig4ada: whether a '*', a '&' or a '&&' which was read, and which stands in the arguments of a template, is an operator, and
   not that of a pointer or a reference ('A<T *>'): it is where what follows it, up to the end of the argument, holds what no
   declarator has ('A<I * 2>'). What stands in square brackets, or in the arguments of another template, says nothing. It is
   too, after a name, where a name follows it ('A<Rows * Columns>'), which an argument does not give a declarator. A name
   which '::*' follows is the class of a pointer to a member. In the parameters of a template ('template <class T, T * p>'),
   of which 'Scanner_opens_parameters' tells, a declarator has a name. */
void Scanner_opens_parameters(Scanner *s) {
  int *count = brackets_count(s);
  if (count)
    count[2] |= brackets_bit(*count);
}

int Scanner_closes_parameters(Scanner *s) {     /* Whether the last '>' did. */
  int *count = brackets_count(s);
  return s->closes_a_template && count && (count[2] & brackets_bit(*count + 1));
}

static int is_followed_by_a_name(Scanner *s) {
  const char *word;
  int open = 0;
  int tok = token_ahead(s);
  word = tok == SWIG_TOKEN_ID ? Char(s->text) : "__";
  if (strncmp(word, "__", 2) == 0 || strcmp(word, "const") == 0 || strcmp(word, "volatile") == 0 || strcmp(word, "restrict") == 0)
    return 0;
  do {
    tok = token_ahead(s);
    if (tok == SWIG_TOKEN_LESSTHAN)
      open++;
    else if (tok == SWIG_TOKEN_GREATERTHAN)
      open--;
    else if (tok == SWIG_TOKEN_RSHIFT)
      open -= 2;
  } while (tok > 0 && open >= 0 && (open > 0 || tok == SWIG_TOKEN_DCOLON || tok == SWIG_TOKEN_ID || tok == SWIG_TOKEN_GREATERTHAN || tok == SWIG_TOKEN_RSHIFT));
  return tok != SWIG_TOKEN_DCOLONSTAR;
}

/* 'after' is 1 where a name stands ahead of it, and 2 where the parameters of a function do: a 'noexcept' after it is then of the
   type ('R (P...) && noexcept (false)'), and else begins an operand. */
int Scanner_is_an_operator(Scanner *s, int after) {
  int *count = brackets_count(s);
  Scanner *ahead;
  long position;
  int open = 0;
  int depth = 0;
  int squares = 0;
  int before = 0;
  int found = 0;
  int tok;
  if (!s->str || !count || *count <= 0)
    return 0;
  position = Tell(s->str);
  ahead = NewScanner();
  Scanner_push(ahead, s->str);
  if (after == 1 && !(count[2] & brackets_bit(*count))) {
    found = is_followed_by_a_name(ahead);
    Seek(s->str, position, SEEK_SET);
  } else if (after == 2) {
    if (token_ahead(ahead) == SWIG_TOKEN_ID && Equal(ahead->text, "noexcept"))
      depth = -1;
    else
      Seek(s->str, position, SEEK_SET);
  }
  while (!found && depth >= 0 && open >= 0 && (tok = token_ahead(ahead)) > 0) {
    if (tok == SWIG_TOKEN_LBRACKET)
      squares++;
    else if (tok == SWIG_TOKEN_RBRACKET)
      squares--;
    else if (squares > 0)
      continue;
    else if (tok == SWIG_TOKEN_LPAREN)
      depth++;
    else if (tok == SWIG_TOKEN_RPAREN)
      depth--;
    else if (depth > 0 && tok == SWIG_TOKEN_LESSTHAN) {     /* Within round brackets one which nothing closes there is a comparison. */
      found = before != SWIG_TOKEN_ID || !skip_the_arguments(ahead);
      tok = SWIG_TOKEN_GREATERTHAN;
    } else if (depth > 0 && (tok == SWIG_TOKEN_GREATERTHAN || tok == SWIG_TOKEN_RSHIFT))
      found = 1;
    else if (tok == SWIG_TOKEN_LESSTHAN)
      open++;
    else if (tok == SWIG_TOKEN_GREATERTHAN)
      open--;
    else if (tok == SWIG_TOKEN_RSHIFT)
      open -= 2;
    else if (tok == SWIG_TOKEN_SEMI || tok == SWIG_TOKEN_EQUAL || tok == SWIG_TOKEN_LBRACE || tok == SWIG_TOKEN_ARROW
	     || (tok == SWIG_TOKEN_COMMA && depth == 0 && open == 0))
      break;
    else if (open == 0)
      found = tok == SWIG_TOKEN_LNOT || tok == SWIG_TOKEN_EQUALTO || tok == SWIG_TOKEN_NOTEQUAL || tok == SWIG_TOKEN_LOR || tok == SWIG_TOKEN_PLUS
	|| tok == SWIG_TOKEN_MINUS || tok == SWIG_TOKEN_SLASH || tok == SWIG_TOKEN_PERCENT || tok == SWIG_TOKEN_QUESTION || tok == SWIG_TOKEN_LTEQUAL
	|| tok == SWIG_TOKEN_GTEQUAL || tok == SWIG_TOKEN_LSHIFT || tok == SWIG_TOKEN_OR || tok == SWIG_TOKEN_XOR || tok == SWIG_TOKEN_NOT
	|| (tok >= SWIG_TOKEN_INT && tok <= SWIG_TOKEN_BOOL) || tok == SWIG_TOKEN_CHAR
	|| (tok == SWIG_TOKEN_LAND && before == SWIG_TOKEN_ID);
    before = tok;
  }
  DelScanner(ahead);
  Seek(s->str, position, SEEK_SET);
  return found;
}

/* swig4ada: whether a '(' is the next token. */
int Scanner_is_followed_by_a_bracket(Scanner *s) {
  long position;
  Scanner *ahead;
  int found;
  if (!s->str)
    return 0;
  position = Tell(s->str);
  ahead = NewScanner();
  Scanner_push(ahead, s->str);
  found = token_ahead(ahead) == SWIG_TOKEN_LPAREN;
  DelScanner(ahead);
  Seek(s->str, position, SEEK_SET);
  return found;
}

/* swig4ada: whether a '[' which was read begins a lambda: a '{' follows its ']' ahead of the end of the value. A macro may have
   a value which is none ('#define __flexarr [1]'). */
int Scanner_begins_a_lambda(Scanner *s) {
  Scanner *ahead;
  long position;
  int depth = 1;
  int open = 0;
  int tok;
  if (!s->str)
    return 0;
  ahead = NewScanner();
  position = Tell(s->str);
  Scanner_push(ahead, s->str);
  while (depth >= 0 && (tok = Scanner_token(ahead)) > 0) {
    if (tok == SWIG_TOKEN_LBRACKET || tok == SWIG_TOKEN_LPAREN)
      depth++;
    else if (tok == SWIG_TOKEN_RBRACKET || tok == SWIG_TOKEN_RPAREN)
      depth--;
    else if (tok == SWIG_TOKEN_LLBRACKET || tok == SWIG_TOKEN_RRBRACKET)
      depth += tok == SWIG_TOKEN_LLBRACKET ? 2 : -2;
    else if (depth > 0)
      continue;
    else if (tok == SWIG_TOKEN_LESSTHAN || tok == SWIG_TOKEN_GREATERTHAN || tok == SWIG_TOKEN_RSHIFT)
      open += tok == SWIG_TOKEN_LESSTHAN ? 1 : tok == SWIG_TOKEN_GREATERTHAN ? -1 : -2;
    else if (tok == SWIG_TOKEN_LBRACE || tok == SWIG_TOKEN_SEMI || (tok == SWIG_TOKEN_COMMA && open <= 0))
      break;
  }
  DelScanner(ahead);
  Seek(s->str, position, SEEK_SET);
  return tok == SWIG_TOKEN_LBRACE;
}

String *Scanner_get_raw_text_balanced(Scanner *scanner, int startchar, int endchar) {
  String *result = NULL;
  int old_line = scanner->line;
  long position = Tell(scanner->str);

  /* swig4ada: another scanner reads ahead in the same text. Upstream's 4.5.1 read with this one, and left the count of the
     '<' which are open as it was at the end, so that the '>>' in 'H<A<decltype (f ())>>' was then a shift (4.6.0 has
     another scanner too). */
  Scanner *s = NewScanner();
  Scanner_push(s, scanner->str);
  s->line = old_line;

  int num_levels = 1;
  int starttok = 0;
  int endtok = 0;
  switch (endchar) {
  case '}':
    starttok = SWIG_TOKEN_LBRACE;
    endtok = SWIG_TOKEN_RBRACE;
    break;
  case ')':
    starttok = SWIG_TOKEN_LPAREN;
    endtok = SWIG_TOKEN_RPAREN;
    break;
  case ']':
    starttok = SWIG_TOKEN_LBRACKET;
    endtok = SWIG_TOKEN_RBRACKET;
    break;
  case '>':
    starttok = SWIG_TOKEN_LESSTHAN;
    endtok = SWIG_TOKEN_GREATERTHAN;
    break;
  default:
    assert(0);
  }

  while (1) {
    int tok = Scanner_token(s);
    if (tok == starttok) {
      num_levels++;
    } else if (tok == endtok) {
      if (--num_levels == 0) {
        result = NewStringWithSize(Char(s->str) + position - 1, Tell(s->str) - position + 1);
        Char(result)[0] = startchar;
        Setfile(result, Getfile(s->str));
        Setline(result, old_line);
        break;
      }
    } else if (tok == SWIG_TOKEN_COMMENT) {
      char *loc = Char(s->text);
      if (strncmp(loc, "/*@SWIG", 7) == 0 && loc[Len(s->text) - 3] == '@') {
        Scanner_locator(s, s->text);
      }
    } else if (tok == 0) {
      break;
    }
  }

  /* Reset the scanner state. */
  DelScanner(s);
  Seek(scanner->str, position, SEEK_SET);

  return result;
}

/* -----------------------------------------------------------------------------
 * Scanner_isoperator()
 *
 * Returns 0 or 1 depending on whether or not a token corresponds to a C/C++
 * operator.
 * ----------------------------------------------------------------------------- */

int Scanner_isoperator(int tokval) {
  if (tokval >= 100)
    return 1;
  return 0;
}

/* ----------------------------------------------------------------------
 * Scanner_locator()
 *
 * Support for locator strings. These are strings of the form
 * @SWIG:filename,line,id@ emitted by the SWIG preprocessor.  They
 * are primarily used for macro line number reporting.
 * We just use the locator to mark when to activate/deactivate linecounting.
 * ---------------------------------------------------------------------- */

void Scanner_locator(Scanner *s, String *loc) {
  static Locator *locs = 0;
  static int expanding_macro = 0;

  if (!follow_locators) {
    if (Equal(loc, "/*@SWIG@*/")) {
      /* End locator. */
      if (expanding_macro)
        --expanding_macro;
    } else {
      /* Begin locator. */
      ++expanding_macro;
    }
    /* Freeze line number processing in Scanner */
    freeze_line(s, expanding_macro);
  } else {
    int c;
    Locator *l;
    (void)Seek(loc, 7, SEEK_SET);
    c = Getc(loc);
    if (c == '@') {
      /* Empty locator.  We pop the last location off */
      if (locs) {
        Scanner_set_location(s, locs->filename, locs->line_number);
        cparse_file = locs->filename;
        cparse_line = locs->line_number;
        l = locs->next;
        Free(locs);
        locs = l;
      }
      return;
    }

    /* We're going to push a new location */
    l = (Locator *)Malloc(sizeof(Locator));
    l->filename = cparse_file;
    l->line_number = cparse_line;
    l->next = locs;
    locs = l;

    /* Now, parse the new location out of the locator string */
    {
      String *fn = NewStringEmpty();
      /*      Putc(c, fn); */

      while ((c = Getc(loc)) != EOF) {
        if ((c == '@') || (c == ','))
          break;
        Putc(c, fn);
      }
      cparse_file = Swig_copy_string(Char(fn));
      Clear(fn);
      cparse_line = 1;
      /* Get the line number */
      while ((c = Getc(loc)) != EOF) {
        if ((c == '@') || (c == ','))
          break;
        Putc(c, fn);
      }
      cparse_line = atoi(Char(fn));
      Clear(fn);

      /* Get the rest of it */
      while ((c = Getc(loc)) != EOF) {
        if (c == '@')
          break;
        Putc(c, fn);
      }
      /*  Swig_diagnostic(cparse_file, cparse_line, "Scanner_set_location\n"); */
      Scanner_set_location(s, cparse_file, cparse_line);
      Delete(fn);
    }
  }
}

void Swig_cparse_follow_locators(int v) {
  follow_locators = v;
}
