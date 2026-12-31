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
 * SWIG tokenizer.  This file is a wrapper around the generic C scanner
 * found in Swig/scanner.c.   Extra logic is added both to accommodate the
 * bison-based grammar and certain peculiarities of C++ parsing (e.g.,
 * operator overloading, typedef resolution, etc.).  This code also splits
 * C identifiers up into keywords and SWIG directives.
 * ----------------------------------------------------------------------------- */

#include "cparse.h"
#include "parser.h"
#include <string.h>
#include <ctype.h>
#include <errno.h>

/* Scanner object */
static Scanner *scan = 0;

/* Global string containing C code. Used by the parser to grab code blocks */
String *scanner_ccode = 0;

/* The main file being parsed */
static String *main_input_file = 0;

/* Error reporting/location information */
int cparse_line = 1;
String *cparse_file = 0;
int cparse_start_line = 0;

/* C++ mode */
int cparse_cplusplus = 0;

/* Generate C++ compatible code when wrapping C code */
int cparse_cplusplusout = 0;

/* To allow better error reporting */
String *cparse_unknown_directive = 0;

// Default-initialised instances of token types to avoid uninitialised fields.
// The compiler will initialise all fields to zero or NULL for us.

static const struct Define default_dtype;

/* Private vars */
static int scan_init = 0;
static int num_brace = 0;
static int num_paren = 0;     /* swig4ada: the round brackets which are open, less those which are passed over. */
static int last_id = 0;
static int rename_active = 0;

/* Doxygen comments scanning */
int scan_doxygen_comments = 0;

static int swig4ada_closing_brace;     /* swig4ada: defined below, with the plain comments ('cparse_plain_comments'). */

static int isStructuralDoxygen(String *s) {
  static const char *const structuralTags[] = {
    "addtogroup", "callgraph", "callergraph",   "category", "def",     "defgroup", "dir",      "example", "file",        "headerfile",      "internal",
    "mainpage",   "name",      "nosubgrouping", "overload", "package", "page",     "protocol", "relates", "relatesalso", "showinitializer", "weakgroup",
  };

  unsigned n;
  char *slashPointer = Strchr(s, '\\');
  char *atPointer = Strchr(s, '@');
  if (slashPointer == NULL && atPointer == NULL)
    return 0;
  else if (slashPointer == NULL)
    slashPointer = atPointer;

  slashPointer++; /* skip backslash or at sign */

  for (n = 0; n < sizeof(structuralTags) / sizeof(structuralTags[0]); n++) {
    const size_t len = strlen(structuralTags[n]);
    if (strncmp(slashPointer, structuralTags[n], len) == 0) {
      /* Take care to avoid false positives with prefixes of other tags. */
      if (slashPointer[len] == '\0' || isspace((int)slashPointer[len]))
        return 1;
    }
  }

  return 0;
}

/* -----------------------------------------------------------------------------
 * Swig_cparse_cplusplus()
 * ----------------------------------------------------------------------------- */

void Swig_cparse_cplusplus(int v) {
  cparse_cplusplus = v;
}

/* -----------------------------------------------------------------------------
 * Swig_cparse_cplusplusout()
 * ----------------------------------------------------------------------------- */

void Swig_cparse_cplusplusout(int v) {
  cparse_cplusplusout = v;
}

/* ----------------------------------------------------------------------------
 * scanner_init()
 *
 * Initialize buffers
 * ------------------------------------------------------------------------- */

static void scanner_init(void) {
  scan = NewScanner();
  Scanner_idstart(scan, "%");
  scan_init = 1;
  scanner_ccode = NewStringEmpty();
}

/* ----------------------------------------------------------------------------
 * scanner_file(DOHFile *f)
 *
 * Start reading from new file
 * ------------------------------------------------------------------------- */
void scanner_file(DOHFile *f) {
  if (!scan_init)
    scanner_init();
  Scanner_clear(scan);
  Scanner_push(scan, f);
}

/* ----------------------------------------------------------------------------
 * scanner_start_inline(String *text, int line)
 *
 * Take a chunk of text and recursively feed it back into the scanner.  Used
 * by the %inline directive.
 * ------------------------------------------------------------------------- */

void scanner_start_inline(String *text, int line) {
  String *stext = Copy(text);

  Seek(stext, 0, SEEK_SET);
  Setfile(stext, cparse_file);
  Setline(stext, line);
  Scanner_push(scan, stext);
  Delete(stext);
}

/* -----------------------------------------------------------------------------
 * skip_balanced()
 *
 * Skips a piece of code enclosed in begin/end symbols such as '{...}' or
 * (...).  Ignores symbols inside comments or strings.
 *
 * Returns 0 if successfully skipped, -1 if EOF found first.
 * ----------------------------------------------------------------------------- */

int skip_balanced(int startchar, int endchar) {
  int start_line = Scanner_line(scan);
  Clear(scanner_ccode);

  if (Scanner_skip_balanced(scan, startchar, endchar) < 0) {
    Swig_error(cparse_file, start_line, "Missing '%c'. Reached end of input.\n", endchar);
    return -1;
  }

  cparse_line = Scanner_line(scan);
  cparse_file = Scanner_file(scan);

  Append(scanner_ccode, Scanner_text(scan));
  if (endchar == '}') {
    num_brace--;
    cparse_inline(2);     /* swig4ada: the body of a function, or the value of a variable. */
    if (Scanner_line(scan) != start_line)
      swig4ada_closing_brace = 1;     /* swig4ada: a comment after it on its line names what is closed (see 'cparse_plain_comments'). */
  } else if (endchar == ')') {
    num_paren--;     /* swig4ada */
  }
  return 0;
}

/* swig4ada: 'skip_to_bracket_depth' passes over the rest of a group in round brackets, however deep within it the parser has
   met what it cannot read, and nothing where the group has been closed. 'depth' is what 'bracket_depth' was once the first
   bracket was read. (After upstream's function of that name, of 4.6.0. Its 4.5.1 passed over the brackets after the next
   closing one, which was the last of the group already, or stood within another, and so over what followed the group.) */
int bracket_depth(void) {
  return num_paren;
}

/* swig4ada: whether the last DECLTYPE was written as a 'typeof' ('typeof', '__typeof__', '__typeof': 1), or as one of C which
   takes the qualifiers off ('typeof_unqual', '__typeof_unqual__', '__typeof_unqual': 2), and not as 'decltype' (0). The two
   first differ from 'decltype' where what is in the brackets is an expression: 'typeof' gives no reference ('__typeof__ (*p)' is
   an 'int', where 'decltype (*p)' is an 'int &'), and G++ takes '__typeof__' of a type too. It is 3 for GCC's '__underlying_type'
   of C++, the type of the integers of an enumeration, which the compiler alone knows: it is kept as it is written. */
static int typeof_written = 0;

int swig4ada_typeof_written(void) {
  return typeof_written;
}

int skip_to_bracket_depth(int depth) {
  while (num_paren >= depth) {
    if (skip_balanced('(', ')') < 0)
      return -1;
  }
  num_paren = depth - 1;
  Clear(scanner_ccode);
  return 0;
}

/* -----------------------------------------------------------------------------
 * get_raw_text_balanced()
 *
 * Returns raw text between 2 braces
 * ----------------------------------------------------------------------------- */

String *get_raw_text_balanced(int startchar, int endchar) {
  return Scanner_get_raw_text_balanced(scan, startchar, endchar);
}

/* ----------------------------------------------------------------------------
 * void skip_decl(void)
 *
 * This tries to skip over an entire declaration.   For example
 *
 *  friend ostream& operator<<(ostream&, const char *s);
 *
 * or
 *  friend ostream& operator<<(ostream&, const char *s) { }
 * ------------------------------------------------------------------------- */

void skip_decl(void) {
  int tok;
  int done = 0;
  int start_line = Scanner_line(scan);

  while (!done) {
    tok = Scanner_token(scan);
    if (tok == 0) {
      if (!Swig_error_count()) {
        Swig_error(cparse_file, start_line, "Missing semicolon (';'). Reached end of input.\n");
      }
      return;
    }
    if (tok == SWIG_TOKEN_LBRACE) {
      if (Scanner_skip_balanced(scan, '{', '}') < 0) {
        Swig_error(cparse_file, start_line, "Missing closing brace ('}'). Reached end of input.\n");
      }
      if (Scanner_line(scan) != start_line)
        swig4ada_closing_brace = 1;     /* swig4ada: as in 'skip_balanced'. */
      break;
    }
    if (tok == SWIG_TOKEN_SEMI) {
      done = 1;
    }
  }
  cparse_file = Scanner_file(scan);
  cparse_line = Scanner_line(scan);
  cparse_inline(0);     /* swig4ada */
}

/* ----------------------------------------------------------------------------
 * static Node *parse_one_requirement(String *text)
 *
 * Build a single "requirement" Node from one body substring (already split at
 * the top level ';' by the caller).  text is mutated in place: leading and
 * trailing whitespace are stripped, and the leading kind keyword (if any) is
 * removed before the remainder is stored on the node.  Returns NULL if the
 * substring is empty.
 *
 * The leading non whitespace word selects the requirement kind:
 *
 *   typename ...  -> kind="type",     type    = the rest of the text
 *   requires ...  -> kind="nested",   value   = the rest of the text
 *   { ...         -> kind="compound", value   = expression inside the braces,
 *                                     noexcept flag if 'noexcept' follows,
 *                                     firstChild = atomic concept-id constraint
 *                                                  for the optional
 *                                                  return-type-requirement (-> Concept)
 *   anything else -> kind="simple",   value   = the rest of the text
 *
 * The body of compound and nested requirements is captured opaquely as text,
 * mirroring how the scanner level requires_body skipper has always treated
 * them.  A future enhancement could parse nested requirements into a real
 * constraint subtree, but this would require retokenising the captured text
 * since the parser is non-reentrant.
 * ------------------------------------------------------------------------- */

/* Like Strncmp(s, word, strlen(word)) == 0, but only accepts a match at a word
 * boundary - the next character must not extend the identifier.  No DOH or
 * codebase equivalent exists; the closest is match_identifier_end in DOH/string.c
 * but that helper is internal to the Replace machinery. */
static int starts_with_word(String *s, const char *word) {
  int wlen = (int)strlen(word);
  int slen = Len(s);
  const char *c;
  if (wlen > slen)
    return 0;
  if (Strncmp(s, word, wlen) != 0)
    return 0;
  if (wlen == slen)
    return 1;
  c = Char(s);
  return !(isalnum((unsigned char)c[wlen]) || c[wlen] == '_');
}

static void strip_leading_whitespace(String *s) {
  const char *c = Char(s);
  int n = Len(s);
  int i = 0;
  while (i < n && isspace((unsigned char)c[i]))
    i++;
  if (i > 0)
    Delslice(s, 0, i);
}

/* Consume a leading 'word' from s plus any whitespace that follows it.  Caller
 * has already verified starts_with_word(s, word). */
static void consume_keyword(String *s, const char *word) {
  Delslice(s, 0, (int)strlen(word));
  strip_leading_whitespace(s);
}

static Node *parse_one_requirement(String *text) {
  Node *n;
  const char *c;
  int len;

  if (!text)
    return 0;
  Chop(text);
  strip_leading_whitespace(text);
  if (Len(text) == 0)
    return 0;

  if (starts_with_word(text, "typename")) {
    consume_keyword(text, "typename");
    Chop(text);
    n = Constraint_new_requirement("type");
    if (Len(text) > 0)
      Setattr(n, "type", text);
    return n;
  }

  if (starts_with_word(text, "requires")) {
    consume_keyword(text, "requires");
    Chop(text);
    n = Constraint_new_requirement("nested");
    if (Len(text) > 0)
      Setattr(n, "value", text);
    return n;
  }

  c = Char(text);
  len = Len(text);

  if (c[0] == '{') {
    /* Compound requirement: '{ expr } [noexcept] [-> Concept]'.  Walk the bytes
     * to find the matching '}' (no DOH brace balancer is exposed); slice the
     * body and the post brace tail into separate Strings for keyword/concept
     * extraction. */
    int depth = 1;
    int j = 1;
    int body_end = -1;
    while (j < len && depth > 0) {
      if (c[j] == '{')
        depth++;
      else if (c[j] == '}') {
        depth--;
        if (depth == 0) {
          body_end = j;
          break;
        }
      }
      j++;
    }
    if (body_end < 0)
      return 0;
    n = Constraint_new_requirement("compound");
    {
      String *body = NewStringWithSize(c + 1, body_end - 1);
      Chop(body);
      strip_leading_whitespace(body);
      if (Len(body) > 0)
        Setattr(n, "value", body);
      Delete(body);
    }
    if (j + 1 < len) {
      String *tail = NewStringWithSize(c + j + 1, len - j - 1);
      strip_leading_whitespace(tail);
      if (starts_with_word(tail, "noexcept")) {
        Setattr(n, "noexcept", "1");
        consume_keyword(tail, "noexcept");
      }
      if (Len(tail) >= 2) {
        const char *t = Char(tail);
        if (t[0] == '-' && t[1] == '>') {
          Delslice(tail, 0, 2);
          strip_leading_whitespace(tail);
          Chop(tail);
          if (Len(tail) > 0) {
            /* The return-type-requirement is a SwigType encoded concept-id - hold it on a "type" attribute. */
            Node *ret_atom = Constraint_new_atom("concept-id");
            Setattr(ret_atom, "type", tail);
            appendChild(n, ret_atom);
          }
        }
      }
      Delete(tail);
    }
    return n;
  }

  /* Simple requirement: arbitrary expression text. */
  n = Constraint_new_requirement("simple");
  Setattr(n, "value", text);
  return n;
}

/* ----------------------------------------------------------------------------
 * Node *parse_requirement_seq(String *body_text)
 *
 * Walk the captured text of a requires-expression body (as recorded into
 * scanner_ccode by skip_balanced('{', '}'), so including the outer braces)
 * and return a chain of "requirement" Nodes joined via nextSibling.
 *
 * Requirements are separated by ';' at top level - while walking, the depth
 * of '(', '[' and '{' is tracked so that a ';' inside a balanced subspan
 * does not split the requirement.  An empty body produces a NULL chain.
 * ------------------------------------------------------------------------- */

Node *parse_requirement_seq(String *body_text) {
  Node *head = 0;
  Node *tail = 0;
  const char *s;
  int len;
  int start;
  int paren = 0;
  int bracket = 0;
  int brace = 0;
  int i;

  if (!body_text)
    return 0;
  s = Char(body_text);
  len = Len(body_text);

  /* Strip outer braces: scanner_ccode for skip_balanced('{', '}') always
   * has '{' at index 0 and '}' at len-1. */
  if (len >= 2 && s[0] == '{' && s[len - 1] == '}') {
    s++;
    len -= 2;
  }

  start = 0;
  for (i = 0; i < len; i++) {
    char c = s[i];
    if (c == '(')
      paren++;
    else if (c == ')')
      paren--;
    else if (c == '[')
      bracket++;
    else if (c == ']')
      bracket--;
    else if (c == '{')
      brace++;
    else if (c == '}')
      brace--;
    else if (c == ';' && paren == 0 && bracket == 0 && brace == 0) {
      String *fragment = NewStringWithSize(s + start, i - start);
      Node *r = parse_one_requirement(fragment);
      Delete(fragment);
      if (r) {
        if (!head)
          head = r;
        else
          set_nextSibling(tail, r);
        tail = r;
      }
      start = i + 1;
    }
  }
  /* No trailing ';' is permitted in well-formed C++20, but tolerate text
   * after the last ';' just in case. */
  if (start < len) {
    String *fragment = NewStringWithSize(s + start, len - start);
    Node *r = parse_one_requirement(fragment);
    Delete(fragment);
    if (r) {
      if (!head)
        head = r;
      else
        set_nextSibling(tail, r);
    }
  }
  return head;
}

static void swig4ada_standard_attributes(List *held);     /* swig4ada: below. */

/* swig4ada: a literal with a suffix which a program, or the C++ library, defines ('"text"_len', '12_km', '10ms') is a token of its
   own, USER_LITERAL, whose value is its text: it is the call of a function, of a type and a value which are not known here. The
   suffix was a name which followed the literal, a syntax error, and no such declaration was read. */
static int swig4ada_literal(int token) {
  String *suffix = cparse_cplusplus ? Scanner_literal_suffix(scan) : 0;
  String *literal = 0;
  if (!suffix)
    return token;
  switch (token) {
  case STRING: {
    String *prefix = Getmeta(yylval.str, "prefix");
    literal = NewStringf("%s\"%(escape)s\"%s", prefix ? Char(prefix) : "", yylval.str, suffix);
    break;
  }
  case WSTRING:
    literal = NewStringf("L\"%(escape)s\"%s", yylval.str, suffix);
    break;
  case CHARCONST:
    literal = NewStringf("'%(escape)s'%s", yylval.str, suffix);
    break;
  case WCHARCONST: {
    String *prefix = Getmeta(yylval.str, "prefix");
    literal = NewStringf("%s'%(escape)s'%s", prefix && Len(prefix) ? Char(prefix) : "L", yylval.str, suffix);
    break;
  }
  default:
    literal = NewStringf("%s%s", Scanner_text(scan), suffix);
    break;
  }
  Delete(suffix);
  yylval.str = literal;
  return USER_LITERAL;
}

/* swig4ada: called where what stood in braces after a declarator has been passed over: whether a comma follows, and so another
   declarator ('int a {1}, b {2};'). The parser is told by a token of its own, so that it need not read the one which follows the
   body of a function to know that the declaration is at its end. */
void cparse_end_of_braces(void) {
  scanner_next_token(Scanner_is_followed_by(scan, ',') ? BRACES_AND_MORE : END_OF_BRACES);
}

/* swig4ada: the comments which Doxygen does not read (a plain block comment, and one of two slashes), where a module asks
   for them too ('cparse_plain_comments', which the Ada module sets for '-comments'; no header declares it, so the tool's
   binding to the core has none of it). Nothing in such a comment says what it is of, so its place does:

     - one which begins on the line of the token before it follows what that token ends, and is its comment
       ('int a;  // of a'). But not where a closing brace begins that line, or the body of a function which is of several
       lines ends on it ('};  // class X', '}  // namespace n'): that one names what is closed, and is dropped;
     - those which stand together, each beginning on the line after the one before it, or on its line, are one comment,
       and are of the declaration which begins on the line after them, or on their last line;
     - where a blank line follows them instead, and they begin on the line after the token before them, they are of
       what that token ends, with what follows it on its line ('int f (void);' and its comment below it, as zlib has
       each function): never after a line which a closing brace begins;
     - any other is of nothing (one with a blank line on both sides: a heading, a notice), and so is one which follows
       a directive that read a file, on its line.

   A line of the preprocessor is a blank line here, as the preprocessor leaves one in its place.

   Each is made a comment of one of the two kinds which the grammar has, the one ahead of its declaration (DOXYGENSTRING)
   or the one after it (DOXYGENPOSTSTRING), once the token which follows has been read ('swig4ada_settle_plain_comments'),
   and is put aside with those, so that the parser is offered it only where it takes one ('swig4ada_put_aside'). A
   declaration which has a comment that Doxygen reads on the same side keeps that one alone.

   The marks of a group of members which are written as plain comments ('//@{', '//@}') are of no declaration, and
   part what stands on their two sides as a comment which Doxygen reads does.

   And a notice of copyright or of a licence which leads its file is the comment of no declaration, in either form
   ('swig4ada_is_a_notice'): one ahead of the first token of the file which has one of the words of such a notice.
   Nor is a comment of a file of the library, in either form, which says what that file does for the tool. */
int cparse_plain_comments = 0;
extern int Swig_file_is_of_library(const_String_or_char_ptr file);     /* Of 'Modules/main.cxx', which knows the folder of the library. */

static int swig4ada_last_token;           /* The token which the parser was handed last: defined below, with what notes it. */

static int swig4ada_lines_passed = 0;     /* The line ends since the last token or comment. */
static int swig4ada_token_was_given = 1;  /* A token has been given since they were counted, so the count begins anew. */
static int swig4ada_closing_brace = 0;    /* A closing brace begins the line of the last token, or the body of several lines of a function ends on it. */

static struct {
  String *after;       /* What follows the last token on its line. */
  String *below;       /* Those which began on the line after that, and which a blank line ended. */
  String *group;       /* Those which stand together since. */
  int group_is_below;  /* They began on the line after the last token, or after what follows it on its line. */
  int last;            /* What the last comment was added to: 1 'after', 2 'group', and 0 nothing (there is none yet, it was dropped, or it is one which Doxygen reads). */
  int count;           /* The comments since the last token, of either form. */
} swig4ada_plain = {0, 0, 0, 0, 0, 0};

static int swig4ada_leads_its_file(void) {
  return swig4ada_last_token == 0 || swig4ada_last_token == BEGINFILE;
}

/* Whether the text is a notice of copyright or of a licence, by its words, whatever their case. */
static int swig4ada_is_a_notice(String *text) {
  static const char *const words[] = {"copyright", "licence", "license", "licensing", "all rights reserved", "public domain"};
  const char *c = Char(text);
  int length = Len(text);
  char *lower = (char *) Malloc(length + 1);
  int found = 0;
  unsigned n;
  int i;
  for (i = 0; i < length; i++)
    lower[i] = (char) tolower((unsigned char) c[i]);
  lower[length] = 0;
  for (n = 0; n < sizeof(words) / sizeof(words[0]) && !found; n++)
    found = strstr(lower, words[n]) != 0;
  Free(lower);
  return found;
}

/* A plain comment less what marks it as one: what opens and closes a block, or the slashes which begin the line. */
static String *swig4ada_plain_text(String *comment) {
  const char *c = Char(comment);
  int length = Len(comment);
  int first = 2;
  if (c[1] == '/') {
    while (first < length && c[first] == '/')
      first++;
  } else if (length >= 4 && c[length - 1] == '/' && c[length - 2] == '*') {
    length -= 2;
  }
  {
    /* It says that it is a plain one, and where it begins: the parser gives one which follows the last parameter of
       a function on its line to that parameter ('set_comment_after' of 'parser.y'). */
    String *text = NewStringWithSize(c + first, length - first);
    Setmeta(text, "ada:plain", "1");
    Setfile(text, Scanner_file(scan));
    Setline(text, Scanner_start_line(scan));
    return text;
  }
}

static void swig4ada_plain_add(String **to, String *text) {
  if (*to) {
    Append(*to, "\n");
    Append(*to, text);
    Delete(text);
  } else {
    *to = text;
  }
}

/* Those which stand together are at their end: a blank line follows them, or a comment which Doxygen reads. */
static void swig4ada_plain_end_group(int by_a_blank_line) {
  if (swig4ada_plain.group && by_a_blank_line && swig4ada_plain.group_is_below)
    swig4ada_plain.below = swig4ada_plain.group;
  else
    Delete(swig4ada_plain.group);
  swig4ada_plain.group = 0;
  swig4ada_plain.group_is_below = 0;
}

/* A comment which is no plain one of a declaration stands here (one which Doxygen reads, the mark of a group, one of
   a file of the library): no plain one is of a declaration across it. So a row below the last token is dropped here
   also where a blank line parts it from this comment, though it is that token's where a plain comment or a declaration
   follows the blank line. That is meant: a header whose next declaration has a comment which Doxygen reads is written
   for Doxygen, and a plain comment below a declaration of such a header is seldom of it. (Tried on 2026-12-26 over the
   headers of '/usr/include': what keeping the row wrote was '@endcond', 'clang-format on', notes of what is to be
   done and headings, in all but a few.) */
static void swig4ada_plain_parted(void) {
  swig4ada_plain_end_group(0);
  swig4ada_plain.last = 0;
  swig4ada_plain.count++;
}

/* Whether the text does no more than open or close a group of members, as Doxygen has them ('//@{', '//@}'): it is
   written as a plain comment too, and is of no declaration. */
static int swig4ada_is_a_group_mark(String *text) {
  const char *c = Char(text);
  int length = Len(text);
  while (length > 0 && isspace((unsigned char) c[length - 1]))
    length--;
  while (length > 0 && isspace((unsigned char) *c)) {
    c++;
    length--;
  }
  return length == 2 && (c[0] == '@' || c[0] == '\\') && (c[1] == '{' || c[1] == '}');
}

/* A plain comment has been read, 'swig4ada_lines_passed' line ends after the token or the comment before it. */
static void swig4ada_plain_comment(String *comment) {
  String *text = swig4ada_plain_text(comment);
  int follows_a_token = swig4ada_plain.count == 0 && swig4ada_last_token != 0 && swig4ada_last_token != BEGINFILE && swig4ada_last_token != ENDOFFILE;
  int follows_what_is_after = swig4ada_plain.count > 0 && swig4ada_plain.last == 1;
  int follows_a_file = swig4ada_plain.count == 0 && swig4ada_last_token == ENDOFFILE;
  if (swig4ada_is_a_group_mark(text)) {     /* It parts what is on its two sides, as a comment which Doxygen reads does. */
    Delete(text);
    swig4ada_plain_parted();
    return;
  }
  swig4ada_plain.count++;
  if (swig4ada_lines_passed == 0 && follows_a_token && swig4ada_closing_brace) {     /* It names what is closed. */
    Delete(text);
    swig4ada_plain.last = 0;
    return;
  }
  if (swig4ada_lines_passed == 0 && follows_a_file) {     /* It follows a directive which read a file, on its line, and is of that directive ('%import "a.h"  // its types'): it begins no row. */
    Delete(text);
    swig4ada_plain.last = 0;
    return;
  }
  if (swig4ada_lines_passed == 0 && (follows_a_token || follows_what_is_after)) {
    swig4ada_plain_add(&swig4ada_plain.after, text);
    swig4ada_plain.last = 1;
    return;
  }
  if (swig4ada_plain.last != 2 || swig4ada_lines_passed > 1) {
    swig4ada_plain_end_group(swig4ada_plain.last == 2);
    swig4ada_plain.group_is_below = swig4ada_lines_passed == 1 && ((follows_a_token && !swig4ada_closing_brace) || follows_what_is_after);
  }
  swig4ada_plain_add(&swig4ada_plain.group, text);
  swig4ada_plain.last = 2;
}


/* ----------------------------------------------------------------------------
 * int yylook()
 *
 * Lexical scanner.
 * ------------------------------------------------------------------------- */

static int yylook(void) {

  int tok = 0;

  if (swig4ada_token_was_given) {     /* swig4ada: the line ends are counted from the token which was given last. */
    swig4ada_lines_passed = 0;
    swig4ada_token_was_given = 0;
  }

  while (1) {
    if ((tok = Scanner_token(scan)) == 0)
      return 0;
    if (tok == SWIG_TOKEN_ERROR)
      return 0;
    cparse_start_line = Scanner_start_line(scan);
    cparse_line = Scanner_line(scan);
    cparse_file = Scanner_file(scan);

    switch (tok) {
    case SWIG_TOKEN_ID:
      return ID;
    case SWIG_TOKEN_LPAREN:
      num_paren++;     /* swig4ada */
      return LPAREN;
    case SWIG_TOKEN_RPAREN:
      num_paren--;     /* swig4ada */
      return RPAREN;
    case SWIG_TOKEN_SEMI:
      return SEMI;
    case SWIG_TOKEN_COMMA:
      return COMMA;
    case SWIG_TOKEN_STAR:
      return STAR;
    case SWIG_TOKEN_ARROWSTAR:
      return ARROWSTAR;
    /* swig4ada: an operator which changes its operand. Upstream ends the run at one ("Unexpected token '+='."), though it may stand in
       an expression which is not worked out, as that of a 'decltype'. */
    case SWIG_TOKEN_PLUSPLUS:
    case SWIG_TOKEN_MINUSMINUS:
      yylval.id = Swig_copy_string(Char(Scanner_text(scan)));
      return INCREMENT;
    case SWIG_TOKEN_PLUSEQUAL:
    case SWIG_TOKEN_MINUSEQUAL:
    case SWIG_TOKEN_TIMESEQUAL:
    case SWIG_TOKEN_DIVEQUAL:
    case SWIG_TOKEN_MODEQUAL:
    case SWIG_TOKEN_ANDEQUAL:
    case SWIG_TOKEN_OREQUAL:
    case SWIG_TOKEN_XOREQUAL:
    case SWIG_TOKEN_LSEQUAL:
    case SWIG_TOKEN_RSEQUAL:
      yylval.id = Swig_copy_string(Char(Scanner_text(scan)));
      return ASSIGNMENT;
    case SWIG_TOKEN_RBRACE:
      num_brace--;
      if (num_brace < 0) {
        Swig_error(cparse_file, cparse_line, "Syntax error. Extraneous closing brace ('}')\n");
        num_brace = 0;
      } else {
        return RBRACE;
      }
      break;
    case SWIG_TOKEN_LBRACE:
      num_brace++;
      return LBRACE;
    case SWIG_TOKEN_EQUAL:
      return EQUAL;
    case SWIG_TOKEN_EQUALTO:
      return EQUALTO;
    case SWIG_TOKEN_PLUS:
      return PLUS;
    case SWIG_TOKEN_MINUS:
      return MINUS;
    case SWIG_TOKEN_SLASH:
      return SLASH;
    case SWIG_TOKEN_AND:
      return AND;
    case SWIG_TOKEN_LAND:
      return LAND;
    case SWIG_TOKEN_OR:
      return OR;
    case SWIG_TOKEN_LOR:
      return LOR;
    case SWIG_TOKEN_XOR:
      return XOR;
    case SWIG_TOKEN_NOT:
      return NOT;
    case SWIG_TOKEN_LNOT:
      return LNOT;
    case SWIG_TOKEN_NOTEQUAL:
      return NOTEQUALTO;
    case SWIG_TOKEN_LBRACKET:
      return LBRACKET;
    case SWIG_TOKEN_RBRACKET:
      return RBRACKET;
    case SWIG_TOKEN_QUESTION:
      return QUESTIONMARK;
    case SWIG_TOKEN_LESSTHAN:
      return LESSTHAN;
    case SWIG_TOKEN_LTEQUAL:
      return LESSTHANOREQUALTO;
    case SWIG_TOKEN_LSHIFT:
      return LSHIFT;
    case SWIG_TOKEN_GREATERTHAN:
      return GREATERTHAN;
    case SWIG_TOKEN_GTEQUAL:
      return GREATERTHANOREQUALTO;
    case SWIG_TOKEN_RSHIFT:
      return RSHIFT;
    case SWIG_TOKEN_ARROW:
      return ARROW;
    case SWIG_TOKEN_PERIOD:
      return PERIOD;
    case SWIG_TOKEN_PERCENT:
      return MODULO;
    case SWIG_TOKEN_COLON:
      return COLON;
    case SWIG_TOKEN_DCOLONSTAR:
      return DSTAR;
    case SWIG_TOKEN_LTEQUALGT:
      return LESSEQUALGREATER;

    case SWIG_TOKEN_DCOLON:
      {
        int nexttok = Scanner_token(scan);
        while (nexttok == SWIG_TOKEN_ENDLINE)     /* swig4ada: 'X::' may end a line, and '~X ()' begin the next. */
          nexttok = Scanner_token(scan);
        if (nexttok == SWIG_TOKEN_STAR) {
          return DSTAR;
        } else if (nexttok == SWIG_TOKEN_NOT) {
          return DCNOT;
        } else {
          Scanner_pushtoken(scan, nexttok, Scanner_text(scan));
          if (!last_id) {
            scanner_next_token(DCOLON);
            return NONID;
          } else {
            return DCOLON;
          }
        }
      }
      break;

    case SWIG_TOKEN_ELLIPSIS:
      return ELLIPSIS;

    case SWIG_TOKEN_LLBRACKET:
      {
	List *held = NewList();	/* swig4ada: what the brackets hold, token by token (upstream passes over it). */
	do {
	  tok = Scanner_token(scan);
	  if (tok != SWIG_TOKEN_RRBRACKET && tok > 0 && tok != SWIG_TOKEN_COMMENT) {
	    String *text = Copy(Scanner_text(scan));	/* The scanner has one string for the text of every token. */
	    Append(held, text);
	    Delete(text);
	  }
	} while ((tok != SWIG_TOKEN_RRBRACKET) && (tok > 0));
	if (tok <= 0) {
	  Swig_error(cparse_file, cparse_line, "Unbalanced double brackets, missing closing (']]'). Reached end of input.\n");
	} else {
	  swig4ada_standard_attributes(held);
	}
	Delete(held);
      }
      break;

    case SWIG_TOKEN_RRBRACKET:
      /* Turn an unmatched ]] back into two ] - e.g. `a[a[0]]` */
      scanner_next_token(RBRACKET);
      return RBRACKET;

      /* Look for multi-character sequences */

    case SWIG_TOKEN_STRING:
      yylval.str = NewString(Scanner_text(scan));
      {
        /* swig4ada: a string of UTF-16 or of UTF-32 is given its prefix ('u' or 'U'), which the parser notes on
           a constant whose type is taken from its value. Upstream drops it, and such a string is a narrow one. */
        const char *prefix = Scanner_string_prefix(scan);
        if (strcmp(prefix, "u") == 0 || strcmp(prefix, "U") == 0) {
          String *kept = NewString(prefix);
          Setmeta(yylval.str, "prefix", kept);
          Delete(kept);
        }
      }
      return swig4ada_literal(STRING);

    case SWIG_TOKEN_WSTRING:
      yylval.str = NewString(Scanner_text(scan));
      return swig4ada_literal(WSTRING);

    case SWIG_TOKEN_CHAR:
      yylval.str = NewString(Scanner_text(scan));
      if (Len(yylval.str) == 0) {
        Swig_error(cparse_file, cparse_line, "Empty character constant\n");
      }
      return swig4ada_literal(CHARCONST);

    case SWIG_TOKEN_WCHAR:
      yylval.str = NewString(Scanner_text(scan));
      if (Len(yylval.str) == 0) {
        Swig_error(cparse_file, cparse_line, "Empty character constant\n");
      }
      {
        /* swig4ada: the literal is given its prefix, which the parser writes it with. */
        String *prefix = NewString(Scanner_char_prefix(scan));
        Setmeta(yylval.str, "prefix", prefix);
        Delete(prefix);
      }
      return swig4ada_literal(WCHARCONST);

      /* Numbers */

    case SWIG_TOKEN_INT:
      return swig4ada_literal(NUM_INT);

    case SWIG_TOKEN_UINT:
      return swig4ada_literal(NUM_UNSIGNED);

    case SWIG_TOKEN_LONG:
      return swig4ada_literal(NUM_LONG);

    case SWIG_TOKEN_ULONG:
      return swig4ada_literal(NUM_ULONG);

    case SWIG_TOKEN_LONGLONG:
      return swig4ada_literal(NUM_LONGLONG);

    case SWIG_TOKEN_ULONGLONG:
      return swig4ada_literal(NUM_ULONGLONG);

    case SWIG_TOKEN_DOUBLE:
      return swig4ada_literal(NUM_DOUBLE);

    case SWIG_TOKEN_FLOAT:
      return swig4ada_literal(NUM_FLOAT);

    case SWIG_TOKEN_LONGDOUBLE:
      return swig4ada_literal(NUM_LONGDOUBLE);

    case SWIG_TOKEN_BOOL:
      return NUM_BOOL;

    case SWIG_TOKEN_POUND:
      Scanner_skip_line(scan);
      swig4ada_lines_passed++;     /* swig4ada: its line end is passed over with it. */
      yylval.id = Swig_copy_string(Char(Scanner_text(scan)));
      {
        /* swig4ada: a '#pragma pack(...)' is one which the preprocessor has handed on for the Ada module, with
           what its brackets hold less the blanks (upstream's hands no pragma on). Its packing is noted here, as
           the line is passed over: the parser is given no token of it, so the pragma may stand wherever a line
           may. */
        const char *line = yylval.id;
        const char *last = line ? strchr(line, ')') : 0;
        if (last && strncmp(line, "pragma pack(", 12) == 0) {
          String *packing = NewStringWithSize(line + 12, (int) (last - line) - 12);
          cparse_pack(packing);
          Delete(packing);
        }
      }
      return POUND;

    case SWIG_TOKEN_CODEBLOCK:
      yylval.str = NewString(Scanner_text(scan));
      return HBLOCK;

    case SWIG_TOKEN_COMMENT:
      {
        typedef enum { DOX_COMMENT_PRE = -1, DOX_COMMENT_NONE, DOX_COMMENT_POST } comment_kind_t;
        comment_kind_t existing_comment = DOX_COMMENT_NONE;
        int in_structural_block = 0; /* True when a @file (or similar) block is being skipped */

        /* Concatenate or skip all consecutive comments at once. */
        do {
          String *cmt = Scanner_text(scan);
          String *cmt_modified = 0;
          char *loc = Char(cmt);
          int read_by_doxygen = 0;     /* swig4ada */
          int names_a_place = 0;       /* swig4ada: it is the core's own, of a file and a line. */
          int of_the_library;          /* swig4ada: it is of a file of the library, and says what that file does for the tool: the comment of no declaration. */
          if ((strncmp(loc, "/*@SWIG", 7) == 0) && (loc[Len(cmt) - 3] == '@')) {
            Scanner_locator(scan, cmt);
            names_a_place = 1;
          }
          of_the_library = (scan_doxygen_comments || cparse_plain_comments) && Swig_file_is_of_library(Scanner_file(scan));
          if (scan_doxygen_comments && !of_the_library) { /* else just skip this node, to avoid crashes in parser module*/

            int slashStyle = 0; /* Flag for "///" style doxygen comments */
            if (strncmp(loc, "///", 3) == 0) {
              slashStyle = 1;
              if (Len(cmt) == 3) {
                /* Modify to make length=4 to ensure that the empty comment does
                   get processed to preserve the newlines in the original comments. */
                cmt_modified = NewStringf("%s ", cmt);
                cmt = cmt_modified;
                loc = Char(cmt);
              }
            }

            /* Check for all possible Doxygen comment start markers while ignoring
               comments starting with a row of asterisks or slashes just as
               Doxygen itself does.  Also skip empty comment (slash-star-star-slash),
               which causes a crash due to begin > end. */
            if (Len(cmt) > 3 && loc[0] == '/' &&
                ((loc[1] == '/' && ((loc[2] == '/' && loc[3] != '/') || loc[2] == '!')) ||
                 (loc[1] == '*' && ((loc[2] == '*' && loc[3] != '*' && loc[3] != '/') || loc[2] == '!')))) {
              comment_kind_t this_comment = loc[3] == '<' ? DOX_COMMENT_POST : DOX_COMMENT_PRE;
              if (existing_comment != DOX_COMMENT_NONE && this_comment != existing_comment) {
                /* We can't concatenate together Doxygen pre- and post-comments. */
                break;
              }
              read_by_doxygen = 1;     /* swig4ada */

              if (this_comment == DOX_COMMENT_PRE && existing_comment == DOX_COMMENT_NONE && isStructuralDoxygen(loc)) {
                /* @file and similar page-level commands mark the whole block as file-scope
                   documentation.  Set a flag; if a blank line follows, the accumulated
                   content will be discarded so it does not bleed into the next declaration's
                   docstring.  If no blank line follows (e.g. @name/@{), the content is
                   returned as usual - only the structural line itself is not accumulated. */
                in_structural_block = 1;
              } else if (this_comment == DOX_COMMENT_POST || !isStructuralDoxygen(loc)) {
                String *str;

                int begin = this_comment == DOX_COMMENT_POST ? 4 : 3;
                int end = Len(cmt);
                if (loc[end - 1] == '/' && loc[end - 2] == '*') {
                  end -= 2;
                }

                str = NewStringWithSize(loc + begin, end - begin);

                if (existing_comment == DOX_COMMENT_NONE) {
                  yylval.str = str;
                  Setline(yylval.str, Scanner_start_line(scan));
                  Setfile(yylval.str, Scanner_file(scan));
                } else {
                  if (slashStyle) {
                    /* Add a newline to the end of each doxygen "///" comment,
                       since they are processed individually, unlike the
                       slash-star style, which gets processed as a block with
                       newlines included. */
                    Append(yylval.str, "\n");
                  }
                  Append(yylval.str, str);
                }

                existing_comment = this_comment;
              }
            }
          }

          /* swig4ada: a plain comment is noted with its place, where a module asks for those too (see
             'cparse_plain_comments'), and one which Doxygen reads parts those on its two sides. */
          if (cparse_plain_comments && !names_a_place) {
            if (read_by_doxygen || of_the_library)
              swig4ada_plain_parted();
            else
              swig4ada_plain_comment(cmt);
          }

          int endlines = 0;
          for (;;) {
            tok = Scanner_token(scan);
            if (tok != SWIG_TOKEN_ENDLINE)
              break;

            endlines++;
          }
          swig4ada_lines_passed = endlines;     /* swig4ada: those since this comment. */

          /* swig4ada: a notice of copyright or of a licence which leads its file is the comment of no declaration. What
             has been gathered is asked at its end, and at a blank line, so that a comment which a blank line parts
             from the notice is kept. */
          if (existing_comment == DOX_COMMENT_PRE && swig4ada_leads_its_file() && (endlines >= 2 || tok != SWIG_TOKEN_COMMENT)
              && swig4ada_is_a_notice(yylval.str)) {
            Delete(yylval.str);
            yylval.str = 0;
            existing_comment = DOX_COMMENT_NONE;
          }

          if (scan_doxygen_comments) {
            Delete(cmt_modified);
            /* A blank line (2+ newlines) after a structural block (@file, @page, ...) means
               all accumulated content is file-scope and must be discarded, so that the next
               declaration's own doc comment is not polluted. */
            if (in_structural_block && endlines >= 2) {
              if (existing_comment != DOX_COMMENT_NONE) {
                Delete(yylval.str);
                yylval.str = 0;
                existing_comment = DOX_COMMENT_NONE;
              }
              break;
            }
          }
        } while (tok == SWIG_TOKEN_COMMENT);

        Scanner_pushtoken(scan, tok, Scanner_text(scan));

        switch (existing_comment) {
        case DOX_COMMENT_PRE:
          return DOXYGENSTRING;
        case DOX_COMMENT_NONE:
          break;
        case DOX_COMMENT_POST:
          return DOXYGENPOSTSTRING;
        }
      }
      break;
    case SWIG_TOKEN_ENDLINE:
      swig4ada_lines_passed++;     /* swig4ada */
      break;
    case SWIG_TOKEN_BACKSLASH:
      break;
    default:
      Swig_error(cparse_file, cparse_line, "Unexpected token '%s'.\n", Scanner_text(scan));
      Exit(EXIT_FAILURE);
    }
  }
}

void scanner_set_location(String *file, int line) {
  Scanner_set_location(scan, file, line - 1);
}

void scanner_last_id(int x) {
  last_id = x;
}

void scanner_clear_rename(void) {
  rename_active = 0;
}

/* Used to push a fictitious token into the scanner */
static int next_token = 0;
static int yylex_of_upstream(void);     /* swig4ada */

/* swig4ada: the comments which Doxygen reads, where a module asks for them ('scan_doxygen_comments'). Upstream's
   scanner makes a token of each, and its grammar takes one in some places alone (ahead of a declaration, a member, a
   parameter or an enumerator, and after one): anywhere else it is a syntax error, which ends the run
   ('enum { A, B, <a comment> };' of Assimp, of an enumerator which the header hides; 'int a, <a comment> b;').
   And a token of a comment is one more token to whatever notes the token before ('swig4ada_last_token'), so a
   declaration was read otherwise after a comment than after none.

   So a comment is no token to any of that. It is put aside as it is read ('swig4ada_put_aside', called by
   'yylex_of_upstream'), and what reads on reads the token which follows, as it does where no comment is asked for.
   The 'yylex' which the parser calls, at the end of this file, then offers the parser the comments which stand
   ahead of that token, and hands on those which the parser takes where it stands, as its tables say
   ('cparse_takes_tokens' of 'parser.y'); the others are dropped, as any other comment is. Whatever is read is thus
   read with the option as it is without it, and no header is refused for a comment.

   What is defined as 'yylex' below, around upstream's, and what upstream's own code calls by that name for the
   token after a word which it passes over, is 'swig4ada_noted_token': the name is defined so up to the 'yylex' of
   the parser, so that no line of upstream's need name it otherwise. */
#define SWIG4ADA_COMMENTS 4     /* Those of one kind in a row are one already, so more than two stand between two tokens only where the kinds take turns. */
static struct {
  int token;
  String *text;
} swig4ada_comments[SWIG4ADA_COMMENTS];
static int swig4ada_comments_count = 0;

static void swig4ada_put_aside(int token, String *text) {
  if (swig4ada_comments_count == SWIG4ADA_COMMENTS) {     /* The earliest gives way. */
    int i;
    Delete(swig4ada_comments[0].text);
    for (i = 1; i < SWIG4ADA_COMMENTS; i++)
      swig4ada_comments[i - 1] = swig4ada_comments[i];
    swig4ada_comments_count--;
  }
  swig4ada_comments[swig4ada_comments_count].token = token;
  swig4ada_comments[swig4ada_comments_count].text = text;
  swig4ada_comments_count++;
}

/* swig4ada: the plain comments which have been read since the last token are settled, now that the token which
   follows them has been read, 'swig4ada_lines_passed' line ends after the last of them (see 'cparse_plain_comments'):
   what follows the last token, with what stands below it, is put aside as a comment after its declaration, ahead of
   the others, and those which stand above the token which was read as one ahead of its declaration, after the others.
   Neither is, where one which Doxygen reads is put aside as that already. */
static int swig4ada_is_put_aside(int token) {
  int i;
  for (i = 0; i < swig4ada_comments_count; i++) {
    if (swig4ada_comments[i].token == token)
      return 1;
  }
  return 0;
}

static void swig4ada_settle_plain_comments(void) {
  String *ahead = 0;
  if (swig4ada_plain.group && swig4ada_lines_passed <= 1) {
    ahead = swig4ada_plain.group;
    swig4ada_plain.group = 0;
  } else {
    swig4ada_plain_end_group(1);
  }
  if (swig4ada_plain.below)
    swig4ada_plain_add(&swig4ada_plain.after, swig4ada_plain.below);
  if (ahead && swig4ada_leads_its_file() && swig4ada_is_a_notice(ahead)) {
    Delete(ahead);
    ahead = 0;
  }
  if (swig4ada_plain.after) {
    if (swig4ada_is_put_aside(DOXYGENPOSTSTRING) || swig4ada_comments_count == SWIG4ADA_COMMENTS) {
      Delete(swig4ada_plain.after);
    } else {
      int i;
      for (i = swig4ada_comments_count; i > 0; i--)
	swig4ada_comments[i] = swig4ada_comments[i - 1];
      swig4ada_comments[0].token = DOXYGENPOSTSTRING;
      swig4ada_comments[0].text = swig4ada_plain.after;
      swig4ada_comments_count++;
    }
  }
  if (ahead) {
    if (swig4ada_is_put_aside(DOXYGENSTRING))
      Delete(ahead);
    else
      swig4ada_put_aside(DOXYGENSTRING, ahead);
  }
  memset(&swig4ada_plain, 0, sizeof(swig4ada_plain));
}

static int swig4ada_noted_token(void);
#define yylex swig4ada_noted_token
void scanner_next_token(int tok) {
  next_token = tok;
}

void scanner_set_main_input_file(String *file) {
  main_input_file = file;
}

String *scanner_get_main_input_file(void) {
  return main_input_file;
}

/* ----------------------------------------------------------------------------
 * int yylex()
 *
 * Gets the lexene and returns tokens.
 * ------------------------------------------------------------------------- */

/* swig4ada: the attributes which double square brackets hold ('[[gnu::packed, gnu::aligned (8)]]', the form of
   C++11 and of C23), of which the parser is told what they say of the layout of a class, as it is of
   '__attribute__ ((...))': each attribute of GNU ('gnu::', '__gnu__::', and every one after 'using gnu:') is handed
   on in the form of GNU C, and so is 'no_unique_address', of whichever namespace, by which a member may have no
   place of its own. An attribute of another kind says nothing of the layout, and is passed over as upstream passes
   over them all. (Until 2026-12-18 each was: 'struct [[gnu::packed]] G { char c; long l; };' was laid out as a
   class which is not packed, and failed its check of layout.) */
static void swig4ada_standard_attributes(List *held) {
  String *taken = NewString("((");
  int count = Len(held);
  int all_of_gnu = 0;
  int any = 0;
  int i = 0;
#define SWIG4ADA_IS(at, word) ((at) < count && strcmp(Char(Getitem(held, (at))), (word)) == 0)

  if (SWIG4ADA_IS(0, "using") && SWIG4ADA_IS(2, ":")) {
    all_of_gnu = SWIG4ADA_IS(1, "gnu") || SWIG4ADA_IS(1, "__gnu__");
    i = 3;
  }
  while (i < count) {
    int of_gnu = all_of_gnu;
    int depth = 0;
    if (SWIG4ADA_IS(i + 1, "::")) {
      of_gnu = SWIG4ADA_IS(i, "gnu") || SWIG4ADA_IS(i, "__gnu__");
      i += 2;
    }
    if (SWIG4ADA_IS(i, "no_unique_address") || SWIG4ADA_IS(i, "__no_unique_address__"))
      of_gnu = 1;
    for (; i < count; i++) {
      const char *text = Char(Getitem(held, i));
      if (strcmp(text, "(") == 0) {
	depth++;
      } else if (strcmp(text, ")") == 0) {
	depth--;
      } else if (strcmp(text, ",") == 0 && depth == 0) {
	i++;
	break;
      }
      if (of_gnu) {
	Printf(taken, "%s ", text);
	any = 1;
      }
    }
    if (of_gnu)
      Append(taken, ", ");
  }
#undef SWIG4ADA_IS
  Append(taken, "))");
  if (any)
    cparse_attribute(taken, 2);
  Delete(taken);
}

/* swig4ada: what follows a keyword in brackets ('((packed))' of '__attribute__ ((packed))'), which is passed over
   with its brackets, or null where no bracket follows. */
static String *swig4ada_bracketed(void) {
  int tok = Scanner_token(scan);
  while (tok == SWIG_TOKEN_COMMENT)
    tok = Scanner_token(scan);
  if (tok != SWIG_TOKEN_LPAREN) {
    if (tok > 0)
      Scanner_pushtoken(scan, tok, Scanner_text(scan));
    return 0;
  }
  if (Scanner_skip_balanced(scan, '(', ')') < 0)
    return 0;
  return Copy(Scanner_text(scan));
}

/* swig4ada: the size of a variable or a member which is named with no brackets ('char base [SIZE - sizeof type - sizeof
   names [0]];', of ICU), whose 'sizeof' has been read: a syntax error to upstream's grammar, which has the brackets alone. The
   name, with what it selects, is read here and handed on as 'sizeof(name)'. It returns 1 where one follows; what else does is
   given back. So is one behind an operator of one operand, with brackets of its own or not ('sizeof *rows [0]', 'sizeof *(p)'). */
static int swig4ada_size_of_a_name(void) {
  static const char *const no_names[] = {"sizeof", "alignof", "_Alignof", "__alignof__", "noexcept", "static_cast", "dynamic_cast", "const_cast",
					 "reinterpret_cast", "typeid", "new", "delete", "defined", "this", "true", "false", "nullptr", 0};
  String *operand = 0;
  String *operators = NewStringEmpty();
  int tok = Scanner_token(scan);
  while (tok == SWIG_TOKEN_STAR || tok == SWIG_TOKEN_AND || tok == SWIG_TOKEN_LNOT || tok == SWIG_TOKEN_NOT) {
    Append(operators, Scanner_text(scan));
    tok = Scanner_token(scan);
  }
  while (tok == SWIG_TOKEN_ID || (operand && (tok == SWIG_TOKEN_PERIOD || tok == SWIG_TOKEN_ARROW || tok == SWIG_TOKEN_DCOLON))
	 || (operand && tok == SWIG_TOKEN_LBRACKET && Scanner_skip_balanced(scan, '[', ']') >= 0)
	 || ((operand || Len(operators)) && tok == SWIG_TOKEN_LPAREN && Scanner_skip_balanced(scan, '(', ')') >= 0)) {
    int is_a_name = tok == SWIG_TOKEN_ID;
    if (!operand) {     /* A word of C begins an expression, which the grammar reads ('sizeof sizeof (x)'). */
      int i;
      for (i = 0; no_names[i] && !Equal(Scanner_text(scan), no_names[i]); i++) {
      }
      if (no_names[i])
	break;
    }
    if (!operand)
      operand = NewStringf("sizeof(%s", operators);
    Append(operand, Scanner_text(scan));
    tok = Scanner_token(scan);
    if (is_a_name && tok == SWIG_TOKEN_ID)
      break;
  }
  if (!operand && Len(operators))     /* What is behind the operator is not read: a syntax error, as it was. */
    Scanner_pushtoken(scan, SWIG_TOKEN_STAR, "*");
  else if (tok > 0)
    Scanner_pushtoken(scan, tok, Scanner_text(scan));
  Delete(operators);
  if (!operand)
    return 0;
  Append(operand, ")");
  yylval.dtype = default_dtype;
  yylval.dtype.type = T_ULONG;
  yylval.dtype.val = operand;
  return 1;
}

/* swig4ada: what is selected of an operand in brackets, whose size the grammar has read, is a part of that operand, and was a
   syntax error: of 'sizeof (table) [0]' it has 'sizeof(table)', which becomes 'sizeof((table)[0])'. */
void swig4ada_add_what_it_selects(String *size) {
  String *selected = NewStringEmpty();
  int wants_name = 0;
  int tok = Scanner_token(scan);
  while (tok == SWIG_TOKEN_PERIOD || tok == SWIG_TOKEN_ARROW || (wants_name && tok == SWIG_TOKEN_ID)
	 || (tok == SWIG_TOKEN_LBRACKET && Scanner_skip_balanced(scan, '[', ']') >= 0)) {
    wants_name = tok == SWIG_TOKEN_PERIOD || tok == SWIG_TOKEN_ARROW;
    Append(selected, Scanner_text(scan));
    tok = Scanner_token(scan);
  }
  if (tok > 0)
    Scanner_pushtoken(scan, tok, Scanner_text(scan));
  if (Len(selected)) {
    Insert(size, 6, "(");
    Printf(size, "%s)", selected);
  }
  Delete(selected);
}

/* swig4ada: gives back the word which was read last, ahead of the one before it ('word'): C has the words of a declaration
   in any order, and the grammar in one. */
static void swig4ada_swap(const char *word) {
  String *both = NewStringf("%s %s ", Scanner_text(scan), word);
  Seek(both, 0, SEEK_SET);
  Setfile(both, cparse_file);
  Setline(both, cparse_line);
  Scanner_push(scan, both);
  Delete(both);
}

/* swig4ada: 'signed' or 'unsigned', which has been read. Ahead of '__int128' it is one name with it, of a type
   which the grammar has no word for ('unsigned __int128' was a syntax error, where '__int128' alone is a name
   to the grammar): the name of a type which is not known, as '__int128' is, so that what is declared with it is
   left out and the rest of the header is read. Otherwise it is the keyword, as upstream returns it. The text of
   the scanner is that of the token which follows once this returns, so the caller must not read the word again. */
static int swig4ada_signedness(int is_unsigned) {
  int tok = Scanner_token(scan);
  if (tok == SWIG_TOKEN_ID && strcmp(Char(Scanner_text(scan)), "__int128") == 0) {
    yylval.id = Swig_copy_string(is_unsigned ? "unsigned __int128" : "__int128");
    last_id = 1;
    return ID;
  }
  if (tok == SWIG_TOKEN_ID && (Equal(Scanner_text(scan), "const") || Equal(Scanner_text(scan), "volatile"))) {
    swig4ada_swap(is_unsigned ? "unsigned" : "signed");     /* 'unsigned const char' */
    return yylex_of_upstream();
  }
  if (tok > 0)
    Scanner_pushtoken(scan, tok, Scanner_text(scan));
  yylval.type = NewSwigType(is_unsigned ? T_UINT : T_INT);
  return is_unsigned ? TYPE_UNSIGNED : TYPE_SIGNED;
}

/* swig4ada: 'const' or 'volatile', which has been read. Beside the definition of a class or an enumeration it is
   a syntax error to upstream's grammar: ahead of the keyword ('typedef const struct _field { ... } field_t;'), or
   after the closing brace ('typedef struct _g { ... } const g_t;'). There it is passed over, with the qualifiers
   which follow it, and the parser is told ('cparse_qualifier' of 'parser.y'). It returns 1 where the word is passed
   over.

   That a definition follows is seen by reading ahead: more qualifiers, the keyword, a name, and then the brace,
   which is looked at and not read ('Scanner_peek'), as the parser takes the text of the body from the place of the
   brace. Where the word which follows is none of these it is given back as the token which it is. Otherwise what
   was read, which is identifiers alone, is given back as text, to be read again. The text of the scanner is that
   of what follows once this returns, so the caller must not read the word again.

   It is read ahead only where a declaration may begin, or go on with its specifiers, by the token which the
   parser was handed last ('swig4ada_last_token'): elsewhere the same words are no definition ('%typemap (in)
   const struct X { ... }' and '%apply const struct X { ... }', whose brace opens code or a list, and 'auto f () ->
   const struct X { ... }', whose brace opens a body), and there nothing differs. */
static int swig4ada_last_token = 0;

static int swig4ada_begins_a_name(int c) {
  return isalpha(c) || c == '_';
}

static int swig4ada_qualifier(int is_const) {
  String *seen;
  String *held;
  const char *word;
  int tok;
  int of_a_class = 0;
  int found = 0;

  if (cparse_qualifier(is_const, 0))
    return 1;     /* It follows the closing brace of a definition. */

  switch (swig4ada_last_token) {
  case 0:
  case SEMI:
  case LBRACE:
  case RBRACE:
  case COLON:
  case TYPEDEF:
  case STATIC:
  case EXTERN:
  case CONSTEXPR:
  case CONSTEVAL:
  case THREAD_LOCAL:
  case HBLOCK:
  case BEGINFILE:
  case ENDOFFILE:
    break;
  default:
    return 0;
  }

  tok = Scanner_token(scan);
  word = tok == SWIG_TOKEN_ID ? Char(Scanner_text(scan)) : "";
  if (strcmp(word, "const") != 0 && strcmp(word, "volatile") != 0 && strcmp(word, "struct") != 0
      && strcmp(word, "union") != 0 && strcmp(word, "class") != 0 && strcmp(word, "enum") != 0) {
    if (tok > 0)
      Scanner_pushtoken(scan, tok, Scanner_text(scan));
    return 0;
  }

  seen = NewStringEmpty();     /* All that was read. */
  held = NewStringEmpty();     /* The keyword and the name, which are read again where a definition follows. */
  for (;;) {
    Printf(seen, "%s ", word);
    if (strcmp(word, "const") == 0 || strcmp(word, "volatile") == 0) {
      if (strcmp(word, "const") == 0)
        is_const = 1;
      if (!swig4ada_begins_a_name(Scanner_peek(scan)))
        break;
      tok = Scanner_token(scan);
      word = Char(Scanner_text(scan));
      if (tok == SWIG_TOKEN_ID)
        continue;
      Printf(seen, "%s ", word);     /* A literal with a prefix, which no declaration has here. */
      break;
    }
    if (strcmp(word, "struct") == 0 || strcmp(word, "union") == 0 || strcmp(word, "class") == 0 || strcmp(word, "enum") == 0) {
      int c = Scanner_peek(scan);
      of_a_class = strcmp(word, "enum") != 0;
      Printf(held, "%s ", word);
      if (c == '{' || (c == ':' && Scanner_is_followed_by_bases(scan))) {     /* 'const class : public base { ... } one;' */
        found = 1;
      } else if (swig4ada_begins_a_name(c)) {
        tok = Scanner_token(scan);
        Printf(seen, "%s ", Scanner_text(scan));
        Printf(held, "%s ", Scanner_text(scan));
        c = Scanner_peek(scan);
        found = tok == SWIG_TOKEN_ID && (c == '{' || (c == ':' && Scanner_is_followed_by_bases(scan)));
      }
    }
    break;
  }

  if (found) {
    Delete(seen);
    seen = held;
  } else {
    Delete(held);
  }
  Seek(seen, 0, SEEK_SET);
  Setfile(seen, cparse_file);
  Setline(seen, Scanner_line(scan));
  Scanner_push(scan, seen);
  Delete(seen);

  if (found)
    cparse_qualifier(is_const, of_a_class ? 1 : 2);
  return found;
}

/* swig4ada: the keywords of GNU C and of C11 which upstream's scanner does not know, each of which was a syntax
   error that ended the run. It returns the token which the word stands for, -1 where the word, with what
   belongs to it, is passed over, and 0 where it is no such word. '__attribute__', 'alignas' and '_Pragma' are
   read for what they say of the layout of a class, which is noted for the Ada module ('cparse_attribute' and
   'cparse_pragma' of 'parser.y'); the text itself is left as it is, as it may be code which the wrapper is given. */
static int swig4ada_keyword(const char *word) {
  String *text;

  if (strcmp(word, "asm") == 0 && Scanner_peek(scan) == '(')
    word = "__asm__";     /* A label, 'extern char buf [] asm ("symbol")', or a statement. */

  if (word[0] != '_') {
    if (cparse_cplusplus && Scanner_peek(scan) == '<'
	&& (strcmp(word, "static_cast") == 0 || strcmp(word, "const_cast") == 0 || strcmp(word, "dynamic_cast") == 0
	    || strcmp(word, "reinterpret_cast") == 0)) {
      yylval.id = Swig_copy_string(word);
      return NAMED_CAST;
    }
    if (strcmp(word, "unsigned") == 0)
      return swig4ada_signedness(1);
    if (strcmp(word, "signed") == 0)
      return swig4ada_signedness(0);
    if (strcmp(word, "alignas") == 0) {
      if ((text = swig4ada_bracketed())) {
        cparse_attribute(text, 1);
        Delete(text);
      }
      return -1;
    }
    if (!cparse_cplusplus) {
      /* Keywords of C23, which a header has by the macros of <assert.h> and <threads.h> too. */
      if (strcmp(word, "typeof") == 0 || strcmp(word, "typeof_unqual") == 0) {
        typeof_written = strcmp(word, "typeof") == 0 ? 1 : 2;
        return DECLTYPE;
      }
      if (strcmp(word, "static_assert") == 0)
        return STATIC_ASSERT;
      if (strcmp(word, "thread_local") == 0)
        return THREAD_LOCAL;
      if (strcmp(word, "alignof") == 0)
        return ALIGNOF;
    }
    return 0;
  }

  if (word[1] == '_') {
    /* The spellings of GNU. */
    if (strcmp(word, "__inline") == 0 || strcmp(word, "__inline__") == 0) {
      cparse_inline(1);
      return -1;
    }
    if (strcmp(word, "__restrict") == 0 || strcmp(word, "__restrict__") == 0)
      return -1;
    if (strcmp(word, "__extension__") == 0)
      return -1;
    if (strcmp(word, "__volatile") == 0 || strcmp(word, "__volatile__") == 0)
      return VOLATILE;
    if (strcmp(word, "__const") == 0 || strcmp(word, "__const__") == 0)
      return CONST_QUAL;
    if (strcmp(word, "__signed") == 0 || strcmp(word, "__signed__") == 0)
      return swig4ada_signedness(0);
    if (strcmp(word, "__typeof") == 0 || strcmp(word, "__typeof__") == 0) {
      typeof_written = 1;
      return DECLTYPE;
    }
    if (!cparse_cplusplus && (strcmp(word, "__typeof_unqual") == 0 || strcmp(word, "__typeof_unqual__") == 0)) {
      typeof_written = 2;     /* Of GCC's C alone, in every standard. */
      return DECLTYPE;
    }
    if (cparse_cplusplus && strcmp(word, "__underlying_type") == 0) {
      typeof_written = 3;     /* 'typedef __underlying_type (T) type;', of libstdc++ and of libcudacxx, was a syntax error. */
      return DECLTYPE;
    }
    if (strcmp(word, "__alignof") == 0 || strcmp(word, "__alignof__") == 0)
      return ALIGNOF;
    if (strcmp(word, "__thread") == 0)
      return THREAD_LOCAL;
    if (strcmp(word, "__asm") == 0 || strcmp(word, "__asm__") == 0) {
      /* The name which the linker is given: a function is called through the wrapper, which has it from the header.
         One which follows a declarator is noted for what that declares, as the Ada module imports a variable by its
         symbol; one which stands alone is a statement of the assembler. */
      if ((text = swig4ada_bracketed())) {
        if (swig4ada_last_token == ID || swig4ada_last_token == RPAREN || swig4ada_last_token == RBRACKET)
          cparse_asm_label(text);
        Delete(text);
      }
      return -1;
    }
    if (strcmp(word, "__attribute") == 0 || strcmp(word, "__attribute__") == 0) {
      if ((text = swig4ada_bracketed())) {
        cparse_attribute(text, 0);
        Delete(text);
      }
      return -1;
    }
    if (strcmp(word, "__pragma") == 0) {
      /* That of Microsoft's compiler: '__pragma (pack (push, 1))'. */
      if ((text = swig4ada_bracketed())) {
        Delitem(text, 0);
        Delitem(text, DOH_END);
        cparse_pragma(text);
        Delete(text);
      }
      return -1;
    }
    return 0;
  }

  /* The keywords of C11. */
  if (strcmp(word, "_Noreturn") == 0)
    return -1;
  if (strcmp(word, "_Thread_local") == 0)
    return THREAD_LOCAL;
  if (strcmp(word, "_Static_assert") == 0)
    return STATIC_ASSERT;
  if (strcmp(word, "_Alignof") == 0)
    return ALIGNOF;
  if (strcmp(word, "_Alignas") == 0) {
    if ((text = swig4ada_bracketed())) {
      cparse_attribute(text, 1);
      Delete(text);
    }
    return -1;
  }
  if (strcmp(word, "_Atomic") == 0) {
    /* A qualifier, which is passed over, or a specifier, '_Atomic (long)', of which the type in its brackets
       is read in its place. The parser is told of it, and whether it is of a declaration and not of a parameter:
       GCC aligns an atomic structure otherwise than the structure, and a pointer to an atomic type is no pointer
       to the type. */
    cparse_atomic(swig4ada_last_token != LPAREN && swig4ada_last_token != COMMA);
    if ((text = swig4ada_bracketed())) {
      Delitem(text, 0);
      Delitem(text, DOH_END);
      Seek(text, 0, SEEK_SET);
      Setfile(text, cparse_file);
      Setline(text, cparse_line);
      Scanner_push(scan, text);
      Delete(text);
    }
    return -1;
  }
  if (strcmp(word, "_Pragma") == 0) {
    /* '_Pragma ("pack (push, 1)")', which a macro stands for where a directive cannot. */
    if ((text = swig4ada_bracketed())) {
      char *first = strchr(Char(text), '"');
      char *last = strrchr(Char(text), '"');
      if (first && last > first) {
        String *pragma = NewStringWithSize(first + 1, (int) (last - first) - 1);
        cparse_pragma(pragma);
        Delete(pragma);
      }
      Delete(text);
    }
    return -1;
  }
  return 0;
}

/* swig4ada: the name which was read last, with those which qualify it ('ns::X<>::value', less the arguments of a template), and the
   token ahead of it. The names outside the arguments of a template are kept while those are read. */
typedef struct {
  char text[256];
  int before;         /* The token ahead of the whole. */
  int after_a_type;   /* A type, or what may be one, is ahead of it in its declaration. */
  int is_template;    /* The keyword 'template' stands ahead of its last part. */
  int names_a_parameter;     /* It names a parameter of the template which is being declared: its first part is one, or an argument. */
  int is_dependent;          /* Its scope does, so its last part is no template where no 'template' says that it is. */
} swig4ada_name;

static swig4ada_name swig4ada_last_name;
static swig4ada_name swig4ada_outer_names[32];
static int swig4ada_depth_of_names = 0;
static int swig4ada_after_a_colon = 0;     /* A ':' has been read in this declaration: 1 where the members which a constructor initialises
                                              follow, and 2 where the base classes of a class do, or the width of a bit-field. */
static int swig4ada_after_a_type = 0;      /* As 'after_a_type', of what follows. */

static void swig4ada_append(const char *part) {
  char *text = swig4ada_last_name.text;
  if (strlen(text) + strlen(part) < sizeof(swig4ada_last_name.text))
    strcat(text, part);
  else
    *text = 0;     /* It is not known. */
}

static int swig4ada_is_a_type_word(int token) {
  switch (token) {
  case TYPE_INT: case TYPE_UNSIGNED: case TYPE_SHORT: case TYPE_LONG: case TYPE_FLOAT: case TYPE_DOUBLE: case TYPE_CHAR: case TYPE_WCHAR:
  case TYPE_SIGNED: case TYPE_BOOL: case TYPE_VOID: case TYPE_COMPLEX: case TYPE_NON_ISO_INT8: case TYPE_NON_ISO_INT16: case TYPE_NON_ISO_INT32:
  case TYPE_NON_ISO_INT64:
    return 1;
  }
  return 0;
}

/* Is told of each token, with the two ahead of it. */
static void swig4ada_note_the_name(int token, int before, int before_that) {
  if (token == ID) {
    int is_a_parameter = cparse_cplusplus && cparse_is_a_template_parameter(yylval.id);
    if (before == DCOLON || (before == TEMPLATE && before_that == DCOLON)) {
      swig4ada_append("::");
      swig4ada_last_name.is_dependent = swig4ada_last_name.names_a_parameter;
    } else {
      *swig4ada_last_name.text = 0;
      swig4ada_last_name.before = before;
      swig4ada_last_name.after_a_type = swig4ada_after_a_type;
      swig4ada_last_name.names_a_parameter = is_a_parameter;
      swig4ada_last_name.is_dependent = 0;
      swig4ada_after_a_type = 1;
    }
    if (is_a_parameter) {     /* Each name whose arguments are open names it too. */
      int each;
      for (each = 0; each < swig4ada_depth_of_names && each < 32; each++)
	swig4ada_outer_names[each].names_a_parameter = 1;
    }
    swig4ada_last_name.is_template = before == TEMPLATE;
    swig4ada_append(yylval.id);
  } else if (token == NONID || token == NAMED_CAST) {
    *swig4ada_last_name.text = 0;
    swig4ada_last_name.names_a_parameter = 0;
    swig4ada_last_name.is_dependent = 0;
    swig4ada_last_name.before = before;
    swig4ada_last_name.after_a_type = swig4ada_after_a_type;
    swig4ada_after_a_type = 1;
  } else if (token == LESSTHAN) {
    if (swig4ada_depth_of_names < 32)
      swig4ada_outer_names[swig4ada_depth_of_names] = swig4ada_last_name;
    swig4ada_depth_of_names++;
  } else if (token == GREATERTHAN && swig4ada_depth_of_names > 0) {
    if (--swig4ada_depth_of_names < 32) {
      swig4ada_last_name = swig4ada_outer_names[swig4ada_depth_of_names];
      swig4ada_append("<>");
    }
  } else if (token == LBRACE && swig4ada_after_a_colon == 1 && (before == ID || before == GREATERTHAN)) {
    ;     /* A member which a constructor initialises with braces (': v {1, 2}, k (3)'), and not the body. */
  } else if (token == SEMI || token == LBRACE || token == RBRACE
	     || (token == COLON && (before == PUBLIC || before == PRIVATE || before == PROTECTED))) {
    swig4ada_depth_of_names = 0;
    swig4ada_after_a_colon = 0;
    swig4ada_after_a_type = 0;
  } else if (token == COLON) {
    swig4ada_after_a_colon = before == ID || before == GREATERTHAN || before == FINAL ? 2 : 1;
  } else if (swig4ada_is_a_type_word(token) || token == AUTO || token == DECLTYPE) {
    swig4ada_after_a_type = 1;
  }
}

/* swig4ada: what the name which was read last is ('swig4ada_kind_of'), and nothing where a point or an arrow selects it
   ('D ().MaxLanes ()', 'p->size ()'): the name of a member is of the class of what stands ahead of it, which the scanner does not know,
   and not of the scope, where another declaration may have the name. (Until 2027-01-01 it was sought in the scope: with a function
   'MaxLanes (D)' beside it, as Highway has, the '(' of 'Vec128<T, Repartition<T, D> ().MaxLanes ()>' was that of a call of that
   function, which no rule takes after a member, and its 'ops/x86_128-inl.h' ended at a syntax error.) */
static int swig4ada_kind_of_the_last_name(void) {
  if (swig4ada_last_name.before == PERIOD || swig4ada_last_name.before == ARROW)
    return 0;
  return swig4ada_kind_of(swig4ada_last_name.text);
}

/* swig4ada: whether a '<' is a comparison, by the token ahead of it: after a value it is, and after a name it is where that names a
   value and no template, or where no '>' closes it, or, within a value, where a name or a number follows that '>'. After a member of
   what names a parameter of the template which is being declared it is too, where no 'template' stands ahead of the member and it is
   not known for a template ('std::numeric_limits<Integer>::digits10 <', as C++ has it), and after the '>' which closes arguments. A group in
   brackets may have been passed over, and its '(' then is the last token. */
static int swig4ada_in_a_value = 0;     /* 1 after the '=' of a value, and -1 where a '=' has a type after it. */

static int swig4ada_is_less_than(int before) {
  int opens, kind;
  switch (before) {
  case LPAREN: case CALL_LPAREN: case NAME_LPAREN: case VALUE_LPAREN: case RPAREN: case CHARCONST: case NUM_INT: case NUM_UNSIGNED: case NUM_LONG: case NUM_ULONG: case NUM_LONGLONG:
  case NUM_ULONGLONG: case NUM_FLOAT: case NUM_DOUBLE: case NUM_LONGDOUBLE: case NUM_BOOL:
    return 1;
  case GREATERTHAN:     /* After the '>' which closes the arguments of a template, which no '<' may open again ('decimal_val_v<T> < 128', of
			   Boost's decimal, since 2026-12-23). */
    return 1;
  case ID:
    if (swig4ada_last_name.is_template)
      return 0;
    kind = (swig4ada_in_a_value > 0 || Scanner_stands_in_arguments(scan)) ? swig4ada_kind_of_the_last_name() : 0;
    if (kind & SWIG4ADA_TEMPLATE)
      return 0;
    if (kind == SWIG4ADA_VALUE)
      return 1;
    if (swig4ada_last_name.is_dependent)     /* A member of what names a parameter of the template, of which nothing says that it is one. */
      return 1;
    opens = Scanner_opens_a_template(scan);
    return opens == 0 || (opens >= 2 && swig4ada_in_a_value > 0);
  }
  return 0;
}

/* swig4ada: whether a '(' after a name or a word which is a type, in the arguments of a template, is that of a call or of a cast
   ('A<g (1) || x>', 'A<int (-1)>'), and not of the type of a function ('A<int (T)>'). The grammar, which has the parameters
   of a type ahead there, cannot tell. What stands in the brackets says so most often, or the operator which follows them, and
   else what the names are. */
static int swig4ada_is_a_call(int before) {
  String *name;
  int holds, follows, kind, callee = SWIG4ADA_TYPE;
  if (Scanner_stands_in_a_template(scan, 1) != 1)
    return 0;
  if (before == ID && (swig4ada_last_name.before == PERIOD || swig4ada_last_name.before == ARROW))
    return 0;     /* After the name of a member it is that of a call, which the grammar has as one by itself ('exprmem LPAREN'). */
  if (before == ID || before == GREATERTHAN)
    callee = swig4ada_kind_of_the_last_name();
  else if (!swig4ada_is_a_type_word(before))
    return 0;
  name = NewStringEmpty();
  holds = Scanner_brackets_hold(scan, name, &follows);
  kind = Len(name) ? swig4ada_kind_of(Char(name)) : 0;
  Delete(name);
  if (holds == SWIG_BRACKETS_VALUES || holds == SWIG_BRACKETS_PARAMETERS)
    return holds == SWIG_BRACKETS_VALUES;
  if (follows == SWIG_BRACKETS_OPERATOR || follows == SWIG_BRACKETS_OF_A_TYPE)
    return follows == SWIG_BRACKETS_OPERATOR;
  if ((callee & (SWIG4ADA_FUNCTION | SWIG4ADA_VALUE)) || (kind & SWIG4ADA_VALUE))
    return 1;
  return follows == SWIG_BRACKETS_ELLIPSIS && !(callee & SWIG4ADA_TYPE);
}

/* swig4ada: whether a '(' after the name of a declaration is that of its value ('const int size (10);', 'T x ((y));'), and not
   of parameters. Nor is it that of a member which a constructor initialises (': a (0), b (0)'), which upstream reads. */
static int swig4ada_is_of_a_value(int before) {
  String *name;
  int holds, follows, found;
  if (before != ID || swig4ada_in_a_value > 0 || swig4ada_after_a_colon || !swig4ada_last_name.after_a_type || !Scanner_stands_in_a_declaration(scan, 1))
    return 0;
  switch (swig4ada_last_name.before) {
  case ID: case GREATERTHAN: case STAR: case AND: case LAND: case CONST_QUAL: case VOLATILE: case AUTO: case RPAREN: case COMMA:
    break;
  default:
    if (!swig4ada_is_a_type_word(swig4ada_last_name.before))
      return 0;
  }
  name = NewStringEmpty();
  holds = Scanner_brackets_hold(scan, name, &follows);
  found = holds == SWIG_BRACKETS_VALUES || (Len(name) && swig4ada_kind_of(Char(name)) == SWIG4ADA_VALUE);
  Delete(name);
  return found;
}

/* swig4ada: whether a '(' begins the name of a function in brackets which is called ('(L::max) ()'): where a value stands. */
static int swig4ada_calls_a_name(int before) {
  int in_a_value = swig4ada_in_a_value > 0 || Scanner_stands_in_arguments(scan);
  switch (before) {
  case EQUAL: case LESSTHANOREQUALTO: case GREATERTHANOREQUALTO: case EQUALTO: case NOTEQUALTO: case LESSTHAN_OPERATOR: case GREATERTHAN_OPERATOR:
  case LAND_OPERATOR: case AND_OPERATOR: case STAR_OPERATOR: case PLUS: case MINUS: case SLASH: case MODULO: case LOR: case LNOT: case NOT:
  case OR: case XOR: case LSHIFT: case RSHIFT: case QUESTIONMARK: case LBRACKET: case LESSEQUALGREATER:
    break;
  case LPAREN: case LAND: case AND: case STAR: case COMMA: case LESSTHAN: case COLON: case CALL_LPAREN: case VALUE_LPAREN:
    if (in_a_value)
      break;
    return 0;
  default:
    return 0;
  }
  return Scanner_calls_a_name_in_brackets(scan);
}

/* swig4ada: whether a '(' begins the name of what is declared, in brackets ('R (min) ();', and '(C) ();' of a constructor). Where no
   parameters follow them the name of a class ahead may be that of a constructor ('C (D);'), and what cannot be one tells. */
static int swig4ada_declares_a_name(int before, int after_a_decltype) {
  int of_a_constructor = 0;
  int found;
  switch (before) {
  case 0: case SEMI: case LBRACE: case RBRACE: case COLON: case HBLOCK: case COMMA: case ID: case GREATERTHAN: case STATIC: case EXTERN:
  case INLINE: case VIRTUAL: case EXPLICIT: case FRIEND: case CONSTEXPR: case CONSTEVAL: case TYPEDEF: case THREAD_LOCAL:
    of_a_constructor = 1;
    break;
  case STAR: case AND: case LAND: case CONST_QUAL: case VOLATILE: case AUTO:
    break;
  default:
    if (!swig4ada_is_a_type_word(before) && !after_a_decltype)
      return 0;
  }
  if (swig4ada_in_a_value > 0 || swig4ada_after_a_colon)
    return 0;     /* Those of a name may stand within those of its pointer ('void (*(table [4])) (void);'). */
  if (!Scanner_stands_in_a_declaration(scan, 1) && !(before == STAR && Scanner_stands_in_a_declaration(scan, 2)))
    return 0;
  if (before == ID && swig4ada_last_name.after_a_type)     /* It is declared itself ('extern int ARCH (getcontext) (context *);'). */
    return 0;
  found = Scanner_declares_a_name_in_brackets(scan);
  return found == 1 || (found == 2 && !of_a_constructor);
}

/* swig4ada: a lambda which stands in a value, and whose '[' has been read, is read as one token, with the whole of its text, as
   the grammar has no statements. It returns 0 where its end is missing. The lambda which an 'auto' variable has is left to
   the grammar, which passes over the variable. */
static char *swig4ada_lambda(void) {
  String *text = NewStringEmpty();
  char *id = 0;
  int start = '[';
  int tok = SWIG_TOKEN_LBRACKET;
  while (tok > 0 && tok != SWIG_TOKEN_SEMI) {
    if (start) {
      if (Scanner_skip_balanced(scan, start, start == '(' ? ')' : start + 2) < 0)
	break;
    }
    if (tok != SWIG_TOKEN_COMMENT)
      Printf(text, "%s ", Scanner_text(scan));
    if (start == '{') {
      id = Swig_copy_string(Char(text));
      cparse_inline(2);
      break;
    }
    tok = Scanner_token(scan);
    start = tok == SWIG_TOKEN_LPAREN ? '(' : tok == SWIG_TOKEN_LESSTHAN ? '<' : tok == SWIG_TOKEN_LBRACKET ? '[' : tok == SWIG_TOKEN_LBRACE ? '{' : 0;
  }
  Delete(text);
  return id;
}

/* swig4ada: the text up to the ';' which ends the declaration, which is the next token. */
String *swig4ada_text_to_semicolon(void) {
  return Scanner_text_to_semicolon(scan);
}

/* swig4ada: the scanner is upstream's, 'yylex_of_upstream', which was 'yylex'. The parser is told of each token
   which it is handed, so that it knows which class an attribute that the scanner passes over belongs to (see
   'cparse_attribute' of 'parser.y'). */
int yylex(void) {
  static int before_that = 0;
  static int of_the_parameter = 0;     /* How much of a parameter of a template has been read: 1 nothing, 2 its keyword and 3 its name. */
  static int level_of_the_value = 0;
  static int level_of_an_auto = 0;
  static int after_parameters = 0;     /* Those of a template, which begin its declaration. */
  static int level_passed_over = 0;    /* That of the brackets around the name of a declaration, which are passed over. */
  static int opened_after[64];         /* The token ahead of each '(' which is open, by the level of its brackets. */
  static int closed_after = 0;         /* That of the '(' of the last ')'. */
  static int closes_a_type = 0;        /* Whether that ')' may end the type of a cast, as its '(' calls nothing. */
  static int of_a_decltype = 0;        /* Its level, while its brackets are read, or are passed over. */
  static unsigned handed_on = 0;       /* How many tokens have been. */
  unsigned handed_before = handed_on;
  int before = swig4ada_last_token;
  int token;
  if (next_token == END_OF_BRACES || next_token == BRACES_AND_MORE || next_token == TYPE_NAMED)     /* Of no text: it tells the parser alone, and nothing is noted of it. */
    return yylex_of_upstream();
  if (after_parameters || before == 0 || before == SEMI || before == LBRACE || before == RBRACE || before == COLON || before == HBLOCK
      || before == BEGINFILE || before == ENDOFFILE)
    Scanner_storage_class_first(scan);
  token = yylex_of_upstream();
  if (handed_on != handed_before)     /* A word was passed over, and the token after it has been through here ('__attribute__ ((x)) T (&f ()) [3];'). */
    return token;
  if (token == LPAREN
      && swig4ada_declares_a_name(before, of_a_decltype && before != DECLTYPE && Scanner_bracket_level(scan) / 10000 == of_a_decltype)) {
    level_passed_over = Scanner_bracket_level(scan);
    token = yylex_of_upstream();
  } else if (token == RPAREN && level_passed_over && Scanner_bracket_level(scan) < level_passed_over) {
    level_passed_over = 0;
    token = yylex_of_upstream();
  }
  /* An explicit instantiation of a template, of which nothing is kept, in any form ('extern template const char *f (T);'). */
  if (token == TEMPLATE && before != DCOLON && Scanner_peek(scan) != '<' && Scanner_stands_in_a_declaration(scan, 0)) {
    Scanner_skip_to_semicolon(scan);
    token = TEMPLATE_INSTANCE;
  }
  /* The braces of '(T) {1, 2}' ('#define NOW ((stamp) {0U, 1U})', as a default argument) are read as one token, with their text. */
  if (token == LBRACE && before == RPAREN && closes_a_type && swig4ada_in_a_value > 0) {
    if (Scanner_skip_balanced(scan, '{', '}') < 0)
      return 0;
    yylval.id = Swig_copy_string(Char(Scanner_text(scan)));
    token = VALUE_IN_BRACES;
  }
  after_parameters = token == GREATERTHAN && Scanner_closes_parameters(scan);
  if (token == LESSTHAN && swig4ada_is_less_than(before)) {
    Scanner_is_no_template(scan);
    token = LESSTHAN_OPERATOR;
  } else if (token == GREATERTHAN && !Scanner_closes_a_template(scan)) {
    token = GREATERTHAN_OPERATOR;
  } else if ((token == LAND || ((token == STAR || token == AND) && (before == ID || before == GREATERTHAN)))
	     && before != CONST_QUAL && before != VOLATILE
	     && (Scanner_is_an_operator(scan, before == ID || before == GREATERTHAN ? 1 : before == RPAREN && closed_after ? 2 : 0)
		 || (before == ID && swig4ada_last_name.before != TYPENAME && Scanner_is_followed_by_a_bracket(scan)
		     && Scanner_stands_in_a_template(scan, 0) == 1 && swig4ada_kind_of_the_last_name() == SWIG4ADA_VALUE))) {
    token = token == LAND ? LAND_OPERATOR : token == STAR ? STAR_OPERATOR : AND_OPERATOR;
  } else if (token == LESSTHAN && before == TEMPLATE) {
    Scanner_opens_parameters(scan);
  } else if (token == LPAREN && cparse_cplusplus) {
    if (swig4ada_is_a_call(before))
      token = CALL_LPAREN;
    else if (swig4ada_is_of_a_value(before))
      token = VALUE_LPAREN;
    else if (swig4ada_calls_a_name(before))
      token = NAME_LPAREN;
  } else if (token == EQUAL && cparse_cplusplus && Scanner_bracket_level(scan) % 10000 == 0 && Scanner_bracket_level(scan) / 10000 < 64
	     && opened_after[Scanner_bracket_level(scan) / 10000] == NOEXCEPT) {     /* 'noexcept (a = b)' */
    yylval.id = Swig_copy_string("=");
    token = ASSIGNMENT;
  }
  if (token == DECLTYPE)
    of_a_decltype = Scanner_bracket_level(scan) / 10000 + 1;
  else if (before != DECLTYPE && Scanner_bracket_level(scan) / 10000 < of_a_decltype && token != RPAREN)
    of_a_decltype = 0;
  if (Scanner_bracket_level(scan) / 10000 < 63) {
    int level = Scanner_bracket_level(scan) / 10000;
    if (token == LPAREN) {
      opened_after[level] = before;
    } else if (token == CALL_LPAREN || token == VALUE_LPAREN || token == NAME_LPAREN || token == LBRACE) {
      opened_after[level] = 0;
    } else if (token == RPAREN) {     /* Those which may hold parameters follow a type, or the brackets of a declarator. */
      int opener = opened_after[level + 1];
      closes_a_type = opener == EQUAL || opener == LPAREN || opener == COMMA || opener == QUESTIONMARK || opener == COLON;
      closed_after = opener == ID || opener == GREATERTHAN || opener == STAR || opener == AND || opener == LAND || opener == RPAREN
	|| opener == CONST_QUAL || opener == VOLATILE || opener == AUTO || swig4ada_is_a_type_word(opener);
    }
  }
  /* The '=' of a parameter which is a type has a type after it, of any form ('template <class T, class P = T *>'). */
  if (Scanner_stands_in_a_template(scan, 0) == 2 && (token == COMMA || (token == LESSTHAN && before == TEMPLATE)))
    of_the_parameter = 1;
  else if (token == EQUAL && of_the_parameter >= 2)
    token = TYPE_EQUAL;
  else if (of_the_parameter == 1 && (token == CLASS || token == TYPENAME))
    of_the_parameter = 2;
  else if (!(of_the_parameter == 2 && token == ELLIPSIS))
    of_the_parameter = of_the_parameter == 2 && token == ID ? 3 : 0;
  if (token == AUTO) {
    level_of_an_auto = Scanner_bracket_level(scan);
  } else if (token == SEMI || token == LBRACE || token == RBRACE) {
    level_of_an_auto = 0;
  } else if (token == LBRACKET && swig4ada_in_a_value > 0 && !(before == EQUAL && level_of_an_auto == Scanner_bracket_level(scan))
	     && (before == EQUAL || before == LPAREN || before == COMMA || before == PLUS || before == MINUS || before == LNOT
		 || before == QUESTIONMARK || before == COLON || before == LOR || before == LAND || before == EQUALTO)
	     && Scanner_begins_a_lambda(scan)) {
    if (!(yylval.id = swig4ada_lambda()))
      return 0;
    token = LAMBDA;
  }
  if (token == USING || token == TYPEMAP) {
    swig4ada_in_a_value = -1;     /* A type follows the '='. */
  } else if (token == SEMI || token == LBRACE || token == RBRACE || token == HBLOCK) {
    swig4ada_in_a_value = 0;
  } else if ((token == EQUAL || token == VALUE_LPAREN) && swig4ada_in_a_value == 0) {
    swig4ada_in_a_value = 1;
    level_of_the_value = Scanner_bracket_level(scan);
  } else if (swig4ada_in_a_value > 0) {     /* Which the brackets that it stands in end, the next of a list, or a lambda. */
    int level = Scanner_bracket_level(scan);
    if (level < level_of_the_value || (token == COMMA && level == level_of_the_value)
	|| (token == LBRACKET && before != ID && before != RPAREN && before != RBRACKET && before != GREATERTHAN))
      swig4ada_in_a_value = 0;
  }
  if (token == SEMI || token == LBRACE || token == RBRACE)
    cparse_forget_the_parameters();
  swig4ada_note_the_name(token, before, before_that);
  if (after_parameters)
    swig4ada_after_a_type = 0;
  before_that = before;
  handed_on++;
  swig4ada_last_token = token;
  /* 'register' is told of where it is of a declaration, and not of a parameter. 'using' is told of as 'typedef'
     is: an alias is a typedef, and an attribute of one states its alignment. */
  cparse_token_seen((token == STRUCT || token == UNION || token == CLASS) ? 1 : (token == ENUM) ? 2 : (token == TYPEDEF || token == USING) ? 3 : (token == SEMI) ? 4 : (token == COMMA) ? 5
		    : (token == REGISTER && before != LPAREN && before != COMMA) ? 6 : (token == LBRACE && before == RPAREN) ? 7 : (token == NAMESPACE) ? 8 : 0);
  return token;
}

static int yylex_of_upstream(void) {

  int l;
  char *yytext;

  if (!scan_init) {
    scanner_init();
  }

  Delete(cparse_unknown_directive);
  cparse_unknown_directive = NULL;

  if (next_token) {
    l = next_token;
    next_token = 0;
    return l;
  }

  l = yylook();

  while (l == DOXYGENSTRING || l == DOXYGENPOSTSTRING) {     /* swig4ada: a comment is put aside for the parser, and is no token here (see 'swig4ada_put_aside'). */
    swig4ada_put_aside(l, yylval.str);
    l = yylook();
  }

  if (l != POUND) {     /* swig4ada: a token has been read, and ends what is counted and gathered since the one before it (see 'cparse_plain_comments'). */
    if (cparse_plain_comments)
      swig4ada_settle_plain_comments();
    if (swig4ada_lines_passed > 0)
      swig4ada_closing_brace = l == RBRACE;
    swig4ada_token_was_given = 1;
  }

  /*   Swig_diagnostic(cparse_file, cparse_line, ":::%d: '%s'\n", l, Scanner_text(scan)); */

  if (l == NONID) {
    last_id = 1;
  } else {
    last_id = 0;
  }

  /* We got some sort of non-white space object.  We set the start_line
     variable unless it has already been set */

  if (!cparse_start_line) {
    cparse_start_line = cparse_line;
  }

  /* Copy the lexene */

  switch (l) {

  case NUM_INT:
    yylval.dtype = default_dtype;
    yylval.dtype.type = T_INT;
    goto num_common;
  case NUM_DOUBLE:
    yylval.dtype = default_dtype;
    yylval.dtype.type = T_DOUBLE;
    goto num_common;
  case NUM_FLOAT:
    yylval.dtype = default_dtype;
    yylval.dtype.type = T_FLOAT;
    goto num_common;
  case NUM_LONGDOUBLE:
    yylval.dtype = default_dtype;
    yylval.dtype.type = T_LONGDOUBLE;
    goto num_common;
  case NUM_ULONG:
    yylval.dtype = default_dtype;
    yylval.dtype.type = T_ULONG;
    goto num_common;
  case NUM_LONG:
    yylval.dtype = default_dtype;
    yylval.dtype.type = T_LONG;
    goto num_common;
  case NUM_UNSIGNED:
    yylval.dtype = default_dtype;
    yylval.dtype.type = T_UINT;
    goto num_common;
  case NUM_LONGLONG:
    yylval.dtype = default_dtype;
    yylval.dtype.type = T_LONGLONG;
    goto num_common;
  case NUM_ULONGLONG:
    yylval.dtype = default_dtype;
    yylval.dtype.type = T_ULONGLONG;
    goto num_common;
num_common:
    {
      yylval.dtype.val = NewString(Scanner_text(scan));
      const char *c = Char(yylval.dtype.val);
      if (c[0] == '0') {
        // Convert to base 10 using strtoull().
        unsigned long long value;
        char *e;
        errno = 0;
        if (c[1] == 'b' || c[1] == 'B') {
          /* strtoull() doesn't handle binary literal prefixes so skip the prefix
           * and specify base 2 explicitly. */
          value = strtoull(c + 2, &e, 2);
        } else {
          value = strtoull(c, &e, 0);
        }
        if (errno != ERANGE) {
          while (*e && strchr("ULul", *e))
            ++e;
        }
        if (errno != ERANGE && *e == '\0') {
          yylval.dtype.numval = NewStringf("%llu", value);
        } else {
          // Our unsigned long long isn't wide enough or this isn't an integer.
        }
      } else {
        const char *e = c;
        while (isdigit((unsigned char)*e))
          ++e;
        int len = (int)(e - c);
        while (*e && strchr("ULul", *e))
          ++e;
        if (*e == '\0') {
          yylval.dtype.numval = NewStringWithSize(c, len);
        }
      }
      return (l);
    }
  case NUM_BOOL:
    yylval.dtype = default_dtype;
    yylval.dtype.type = T_BOOL;
    yylval.dtype.val = NewString(Scanner_text(scan));
    yylval.dtype.numval = NewString(Equal(yylval.dtype.val, "false") ? "0" : "1");
    return (l);

  case ID:
    yytext = Char(Scanner_text(scan));
    if (yytext[0] != '%') {
      {
        /* swig4ada: the keywords of GNU C and of C11. */
        int keyword = swig4ada_keyword(yytext);
        if (keyword < 0)
          return yylex();
        if (keyword > 0)
          return keyword;
      }
      /* Look for keywords now */

      if (strcmp(yytext, "int") == 0) {
        yylval.type = NewSwigType(T_INT);
        return (TYPE_INT);
      }
      if (strcmp(yytext, "double") == 0) {
        yylval.type = NewSwigType(T_DOUBLE);
        return (TYPE_DOUBLE);
      }
      if (strcmp(yytext, "void") == 0) {
        yylval.type = NewSwigType(T_VOID);
        return (TYPE_VOID);
      }
      if (strcmp(yytext, "char") == 0) {
        yylval.type = NewSwigType(T_CHAR);
        return (TYPE_CHAR);
      }
      if (strcmp(yytext, "wchar_t") == 0) {
        yylval.type = NewSwigType(T_WCHAR);
        return (TYPE_WCHAR);
      }
      if (strcmp(yytext, "short") == 0) {
        yylval.type = NewSwigType(T_SHORT);
        return (TYPE_SHORT);
      }
      if (strcmp(yytext, "long") == 0) {
        yylval.type = NewSwigType(T_LONG);
        return (TYPE_LONG);
      }
      if (strcmp(yytext, "float") == 0) {
        yylval.type = NewSwigType(T_FLOAT);
        return (TYPE_FLOAT);
      }
      if (strcmp(yytext, "signed") == 0) {
        yylval.type = NewSwigType(T_INT);
        return (TYPE_SIGNED);
      }
      if (strcmp(yytext, "unsigned") == 0) {
        yylval.type = NewSwigType(T_UINT);
        return (TYPE_UNSIGNED);
      }
      if (strcmp(yytext, "bool") == 0) {
        yylval.type = NewSwigType(T_BOOL);
        return (TYPE_BOOL);
      }

      /* Non ISO (Windows) C extensions */
      if (strcmp(yytext, "__int8") == 0) {
        yylval.type = NewString(yytext);
        return (TYPE_NON_ISO_INT8);
      }
      if (strcmp(yytext, "__int16") == 0) {
        yylval.type = NewString(yytext);
        return (TYPE_NON_ISO_INT16);
      }
      if (strcmp(yytext, "__int32") == 0) {
        yylval.type = NewString(yytext);
        return (TYPE_NON_ISO_INT32);
      }
      if (strcmp(yytext, "__int64") == 0) {
        yylval.type = NewString(yytext);
        return (TYPE_NON_ISO_INT64);
      }

      /* C++ keywords */
      if (cparse_cplusplus) {
        if (strcmp(yytext, "class") == 0)
          return (CLASS);
        if (strcmp(yytext, "private") == 0)
          return (PRIVATE);
        if (strcmp(yytext, "public") == 0)
          return (PUBLIC);
        if (strcmp(yytext, "protected") == 0)
          return (PROTECTED);
        if (strcmp(yytext, "friend") == 0)
          return (FRIEND);
        if (strcmp(yytext, "constexpr") == 0)
          return (CONSTEXPR);
        if (strcmp(yytext, "consteval") == 0)     /* swig4ada: of C++20. */
          return (CONSTEVAL);
        if (strcmp(yytext, "constinit") == 0)     /* swig4ada: it says of a variable that it is ready when the program starts. */
          return yylex_of_upstream();
        if (strcmp(yytext, "thread_local") == 0)
          return (THREAD_LOCAL);
        if (strcmp(yytext, "decltype") == 0) {
          typeof_written = 0;     /* swig4ada */
          return (DECLTYPE);
        }
        if (strcmp(yytext, "virtual") == 0)
          return (VIRTUAL);
        if (strcmp(yytext, "static_assert") == 0)
          return (STATIC_ASSERT);
        if (strcmp(yytext, "operator") == 0) {
          int nexttok;
          String *s = NewString("operator ");

          /* If we have an operator, we have to collect the operator symbol and attach it to
             the operator identifier.   To do this, we need to scan ahead by several tokens.
             Cases include:

             (1) If the next token is an operator as determined by Scanner_isoperator(),
                 it means that the operator applies to one of the standard C++ mathematical,
                 assignment, or logical operator symbols (e.g., '+','<=','==','&', etc.)
                 In this case, we merely append the symbol text to the operator string above.

             (2) If the next token is (, we look for ).  This is operator ().
             (3) If the next token is [, we look for ].  This is operator [].
             (4) If the next token is an identifier.  The operator is possibly a conversion operator.
                      (a) Must check for special case new[] and delete[]

             Error handling is somewhat tricky here.  We'll try to back out gracefully if we can.

          */

          do {
            nexttok = Scanner_token(scan);
          } while (nexttok == SWIG_TOKEN_ENDLINE || nexttok == SWIG_TOKEN_COMMENT);

          if (Scanner_isoperator(nexttok)) {
            /* One of the standard C/C++ symbolic operators */
            if (nexttok == SWIG_TOKEN_LESSTHAN)
              Scanner_is_no_template(scan);     /* swig4ada */
            Append(s, Scanner_text(scan));
            yylval.str = s;
            return OPERATOR;
          } else if (nexttok == SWIG_TOKEN_LPAREN) {
            /* Function call operator.  The next token MUST be a RPAREN */
            nexttok = Scanner_token(scan);
            if (nexttok != SWIG_TOKEN_RPAREN) {
              Swig_error(Scanner_file(scan), Scanner_line(scan), "Syntax error. Bad operator name.\n");
            } else {
              Append(s, "()");
              yylval.str = s;
              return OPERATOR;
            }
          } else if (nexttok == SWIG_TOKEN_LBRACKET) {
            /* Array access operator.  The next token MUST be a RBRACKET */
            nexttok = Scanner_token(scan);
            if (nexttok != SWIG_TOKEN_RBRACKET) {
              Swig_error(Scanner_file(scan), Scanner_line(scan), "Syntax error. Bad operator name.\n");
            } else {
              Append(s, "[]");
              yylval.str = s;
              return OPERATOR;
            }
          } else if (nexttok == SWIG_TOKEN_STRING) {
            /* Operator "" or user-defined string literal ""_suffix */
            Append(s, "\"\"");
            yylval.str = s;
            return OPERATOR;
          } else if (nexttok == SWIG_TOKEN_ID || nexttok == SWIG_TOKEN_DCOLON) {
            /* We have an identifier.  It could be "new" or "delete",
             * potentially followed by "[]", or it could be a conversion
             * operator (it can't be "and_eq" or similar as those are returned
             * as SWIG_TOKEN_ANDEQUAL, etc by Scanner_token()).  To deal with
             * this we read tokens until we encounter a suitable terminating
             * token.  Some care is needed for formatting. */
            /* swig4ada: the type of a conversion operator may be written from the outermost scope
               ('operator ::FLAC__StreamDecoderState () const', of FLAC++), and then begins with '::' and no
               identifier. Upstream took no such operator for one: the declaration was read as a function which is
               named as the type is, of a type '::', and its wrapper did not compile. No space follows the '::'. */
            int needspace = (nexttok == SWIG_TOKEN_ID);
            int termtoken = 0;
            const char *termvalue = 0;
            /* swig4ada: the bracket after 'decltype' is of the type, and not the one which the parameters begin with
               ('operator decltype (f) * ()', 'operator own<decltype (f)> ()'). As upstream has it since 4.6.0. */
            int after_decltype = Equal(Scanner_text(scan), "decltype");
            /* swig4ada: the name of an operator which is not declared here ends where its type does, with no '(' of parameters:
               at the ';' of 'using n::Base::operator bool;', and in 'test<int, &U::operator new>' and 'f (&U::operator bool)' at
               a '>', a ',' or a ')' which closes nothing that the type has opened. It is an operator like any other, whose type
               is not read again: upstream reads one such alone, by a rule for 'using Base::operator bool;'. */
            int open = 0;
            int is_declared = 0;

            Append(s, Scanner_text(scan));
            while (1) {

              nexttok = Scanner_token(scan);
              if (nexttok <= 0) {
                Swig_error(Scanner_file(scan), Scanner_line(scan), "Syntax error. Bad operator name.\n");
                break;     /* swig4ada: upstream goes on for ever. */
              }
              if (nexttok == SWIG_TOKEN_LPAREN && (after_decltype || open > 0)) {     /* Or of a function ('operator Once<R (Args...)> ()'). */
                if (Scanner_skip_balanced(scan, '(', ')') < 0)
                  continue;
                Append(s, Scanner_text(scan));
                needspace = 1;
                after_decltype = 0;
                continue;
              }
              if (!open && (nexttok == SWIG_TOKEN_GREATERTHAN || nexttok == SWIG_TOKEN_RSHIFT || nexttok == SWIG_TOKEN_COMMA
                            || nexttok == SWIG_TOKEN_RPAREN || nexttok == SWIG_TOKEN_ELLIPSIS)) {     /* swig4ada */
                termtoken = nexttok;
                termvalue = Swig_copy_string(Char(Scanner_text(scan)));
                break;
              }
              open += nexttok == SWIG_TOKEN_LESSTHAN ? 1 : nexttok == SWIG_TOKEN_GREATERTHAN ? -1 : nexttok == SWIG_TOKEN_RSHIFT ? -2 : 0;
              if (nexttok == SWIG_TOKEN_LPAREN) {
                is_declared = 1;     /* swig4ada */
                termtoken = SWIG_TOKEN_LPAREN;
                termvalue = "(";
                break;
              } else if (nexttok == SWIG_TOKEN_CODEBLOCK) {
                termtoken = SWIG_TOKEN_CODEBLOCK;
                termvalue = Char(Scanner_text(scan));
                break;
              } else if (nexttok == SWIG_TOKEN_LBRACE) {
                termtoken = SWIG_TOKEN_LBRACE;
                termvalue = "{";
                break;
              } else if (nexttok == SWIG_TOKEN_SEMI) {
                termtoken = SWIG_TOKEN_SEMI;
                termvalue = ";";
                break;
              } else if (nexttok == SWIG_TOKEN_STRING) {
                termtoken = SWIG_TOKEN_STRING;
                termvalue = Swig_copy_string(Char(Scanner_text(scan)));
                break;
              } else if (nexttok == SWIG_TOKEN_ID) {
                if (needspace) {
                  Append(s, " ");
                }
                after_decltype = Equal(Scanner_text(scan), "decltype");     /* swig4ada */
                Append(s, Scanner_text(scan));
              } else if (nexttok == SWIG_TOKEN_ENDLINE) {
              } else if (nexttok == SWIG_TOKEN_COMMENT) {
              } else {
                Append(s, Scanner_text(scan));
                needspace = 0;
              }
            }
            yylval.str = s;
            if (!rename_active && is_declared) {
              String *cs;
              char *t = Char(s) + 9;
              if (!((strcmp(t, "new") == 0) || (strcmp(t, "delete") == 0) || (strcmp(t, "new[]") == 0) || (strcmp(t, "delete[]") == 0))) {
                /*              retract(strlen(t)); */

                /* The operator is a conversion operator.   In order to deal with this, we need to feed the
                   type information back into the parser.  For now this is a hack.  Needs to be cleaned up later. */
                cs = NewString(t);
                if (termtoken)
                  Append(cs, termvalue);
                Seek(cs, 0, SEEK_SET);
                Setline(cs, cparse_line);
                Setfile(cs, cparse_file);
                Scanner_push(scan, cs);
                Delete(cs);
                Scanner_takes_back_a_bracket(scan);     /* swig4ada: the '(' is read again, and was counted twice: the '>' of
                                                           'V<decltype (a.operator int & ())>' was then a comparison. */
                return CONVERSIONOPERATOR;
              }
            }
            if (termtoken)
              Scanner_pushtoken(scan, termtoken, termvalue);
            return (OPERATOR);
          }
        }
        if (strcmp(yytext, "throw") == 0)
          return (THROW);
        if (strcmp(yytext, "noexcept") == 0)
          return (NOEXCEPT);
        if (strcmp(yytext, "try") == 0)
          return (yylex());
        if (strcmp(yytext, "catch") == 0)
          return (CATCH);
        if (strcmp(yytext, "inline") == 0) {
          cparse_inline(1);     /* swig4ada */
          return (yylex());
        }
        if (strcmp(yytext, "mutable") == 0)
          return (yylex());
        if (strcmp(yytext, "explicit") == 0)
          return (EXPLICIT);
        if (strcmp(yytext, "auto") == 0)
          return (AUTO);
        if (strcmp(yytext, "export") == 0)
          return (yylex());
        if (strcmp(yytext, "typename") == 0)
          return (TYPENAME);
        if (strcmp(yytext, "template") == 0) {
          yylval.intvalue = cparse_line;
          return (TEMPLATE);
        }
        if (strcmp(yytext, "delete") == 0)
          return (DELETE_KW);
        if (strcmp(yytext, "default") == 0)
          return (DEFAULT);
        if (strcmp(yytext, "using") == 0)
          return Scanner_alias_of_definition(scan) ? TYPEDEF : USING;     /* swig4ada */
        if (strcmp(yytext, "namespace") == 0)
          return (NAMESPACE);
        if (strcmp(yytext, "alignof") == 0)
          return (ALIGNOF);
        if (strcmp(yytext, "override") == 0) {
          last_id = 1;
          return (OVERRIDE);
        }
        if (strcmp(yytext, "final") == 0) {
          last_id = 1;
          return (FINAL);
        }
        if (strcmp(yytext, "concept") == 0) {
          last_id = 1;
          return (CONCEPT);
        }
        if (strcmp(yytext, "requires") == 0) {
          last_id = 1;
          return (REQUIRES);
        }
      } else {
        if (strcmp(yytext, "class") == 0) {
          Swig_warning(WARN_PARSE_CLASS_KEYWORD, cparse_file, cparse_line, "class keyword used, but not in C++ mode.\n");
        }
        if (strcmp(yytext, "_Bool") == 0) {
          /* C99 boolean type. */
          yylval.type = NewSwigType(T_BOOL);
          return (TYPE_BOOL);
        }
        if (strcmp(yytext, "restrict") == 0)
          return (yylex());
      }
      /* swig4ada: in C++ too, as GNU C++ has it ('extern double _Complex cacos (double _Complex);' of the C library, and the
         typedefs of OpenBLAS). It was a syntax error there, which ends the run. */
      if (strcmp(yytext, "_Complex") == 0) {
        yylval.type = NewSwigType(T_COMPLEX);
        return (TYPE_COMPLEX);
      }

      /* Misc keywords */

      if (strcmp(yytext, "extern") == 0)
        return (EXTERN);
      if (strcmp(yytext, "const") == 0) {
        if (swig4ada_qualifier(1))     /* swig4ada: beside the definition of a class or an enumeration. */
          return yylex();
        return (CONST_QUAL);
      }
      if (strcmp(yytext, "static") == 0)
        return (STATIC);
      if (strcmp(yytext, "struct") == 0)
        return (STRUCT);
      if (strcmp(yytext, "union") == 0)
        return (UNION);
      if (strcmp(yytext, "enum") == 0)
        return (ENUM);
      if (strcmp(yytext, "sizeof") == 0)
        return swig4ada_size_of_a_name() ? NUM_ULONG : SIZEOF;     /* swig4ada */

      if (strcmp(yytext, "typedef") == 0) {
        /* swig4ada: the typedef by which C declares 'wchar_t' ('typedef int wchar_t;', of the compiler's <stddef.h>)
           is passed over. The name is a type of the language to this parser, in C too, so the declaration was one
           of a type 'int wchar_t' and of no name: a syntax error, which ended the run, in every language. */
        /* So is that of a real number which C names by its size ('typedef float _Float32;', by which the C library gives it to a
           compiler which is not GCC): each is a type of its own to G++, which a pointer to a 'float' is none to. */
        if ((!cparse_cplusplus && Scanner_words_end_with(scan, "wchar_t")) || Scanner_words_end_with(scan, "_Float32")
            || Scanner_words_end_with(scan, "_Float64") || Scanner_words_end_with(scan, "_Float32x") || Scanner_words_end_with(scan, "_Float64x")) {
          int tok;
          do {
            tok = Scanner_token(scan);
          } while (tok > 0 && tok != SWIG_TOKEN_SEMI);
          return yylex();
        }
        return (TYPEDEF);
      }

      /* Ignored keywords */

      if (strcmp(yytext, "volatile") == 0) {
        if (swig4ada_qualifier(0))     /* swig4ada: likewise. */
          return yylex();
        return (VOLATILE);
      }
      if (strcmp(yytext, "register") == 0)
        return (REGISTER);
      if (strcmp(yytext, "inline") == 0) {
        cparse_inline(1);     /* swig4ada */
        return (yylex());
      }

    } else {
      /* SWIG directives */
      String *stext = 0;
      if (strcmp(yytext, "%module") == 0)
        return (MODULE);
      if (strcmp(yytext, "%insert") == 0)
        return (INSERT);
      if (strcmp(yytext, "%rename") == 0) {
        rename_active = 1;
        return (RENAME);
      }
      if (strcmp(yytext, "%namewarn") == 0) {
        rename_active = 1;
        return (NAMEWARN);
      }
      if (strcmp(yytext, "%includefile") == 0)
        return (INCLUDE);
      if (strcmp(yytext, "%beginfile") == 0)
        return (BEGINFILE);
      if (strcmp(yytext, "%endoffile") == 0)
        return (ENDOFFILE);
      if (strcmp(yytext, "%constant") == 0)
        return (CONSTANT);
      if (strcmp(yytext, "%typedef") == 0) {
        Swig_warning(WARN_DEPRECATED_TYPEDEF, cparse_file, cparse_line, "%%typedef directive is deprecated, use plain typedef instead\n");
        return (TYPEDEF);
      }
      if (strcmp(yytext, "%native") == 0)
        return (NATIVE);
      if (strcmp(yytext, "%pragma") == 0)
        return (PRAGMA);
      if (strcmp(yytext, "%extend") == 0)
        return (EXTEND);
      if (strcmp(yytext, "%fragment") == 0)
        return (FRAGMENT);
      if (strcmp(yytext, "%inline") == 0)
        return (INLINE);
      if (strcmp(yytext, "%typemap") == 0)
        return (TYPEMAP);
      if (strcmp(yytext, "%feature") == 0) {
        /* The rename_active indicates we don't need the information of the
         * following function's return type. This applied for %rename, so do
         * %feature.
         */
        rename_active = 1;
        return (FEATURE);
      }
      if (strcmp(yytext, "%importfile") == 0)
        return (IMPORT);
      if (strcmp(yytext, "%echo") == 0)
        return (ECHO);
      if (strcmp(yytext, "%apply") == 0)
        return (APPLY);
      if (strcmp(yytext, "%clear") == 0)
        return (CLEAR);
      if (strcmp(yytext, "%types") == 0)
        return (TYPES);
      if (strcmp(yytext, "%parms") == 0)
        return (PARMS);
      if (strcmp(yytext, "%varargs") == 0)
        return (VARARGS);
      if (strcmp(yytext, "%template") == 0) {
        return (SWIGTEMPLATE);
      }
      if (strcmp(yytext, "%warn") == 0)
        return (WARN);

      /* Note down the apparently unknown directive for error reporting - if
       * we end up reporting a generic syntax error we'll instead report an
       * error for this as an unknown directive.  Then we treat it as MODULO
       * (`%`) followed by an identifier and if that parses OK then
       * `cparse_unknown_directive` doesn't get used.
       *
       * This allows `a%b` to be handled in expressions without a space after
       * the operator.
       */
      cparse_unknown_directive = NewString(yytext);
      stext = NewString(yytext + 1);
      Seek(stext, 0, SEEK_SET);
      Setfile(stext, cparse_file);
      Setline(stext, cparse_line);
      Scanner_push(scan, stext);
      Delete(stext);
      return (MODULO);
    }

    yylval.id = Swig_copy_string(yytext);
    last_id = 1;
    return (ID);
  case POUND:
    return yylex();
  default:
    return (l);
  }
}

#undef yylex

/* swig4ada: the scanner of the parser. It hands on the token which 'swig4ada_noted_token' gives, and ahead of it those
   of the comments which were put aside on the way to it that the parser takes there ('swig4ada_put_aside'): of the
   sets of them, the first which the parser takes with that token after it, the fuller ahead of the less full, and
   of two which are as full the one with the earlier comment, which stands nearer to what it follows (a parameter
   with a comment after it, and then one which nothing follows, keeps its own). A comment which is in none is dropped.

   The token which follows has been read by then, as it is where the scanner makes no token of a comment. Its value
   is kept and given with it. */
int yylex(void) {
  static struct {
    int token;
    YYSTYPE value;
  } handed[SWIG4ADA_COMMENTS + 1];
  static int count = 0;
  static int next = 0;
  int tokens[SWIG4ADA_COMMENTS + 1];
  int taken = 0;     /* A bit for each comment which is handed on. */
  int token;
  int size;
  int set;
  int i;

  if (next < count) {
    yylval = handed[next].value;
    return handed[next++].token;
  }
  token = swig4ada_noted_token();
  if (swig4ada_comments_count == 0)
    return token;

  for (size = swig4ada_comments_count; size > 0 && !taken; size--) {
    for (set = 1; set < (1 << swig4ada_comments_count) && !taken; set++) {
      int length = 0;
      for (i = 0; i < swig4ada_comments_count; i++) {
	if (set & (1 << i))
	  tokens[length++] = swig4ada_comments[i].token;
      }
      if (length != size)
	continue;
      tokens[length++] = token;
      if (cparse_takes_tokens(tokens, length))
	taken = set;
    }
  }

  count = 0;
  for (i = 0; i < swig4ada_comments_count; i++) {
    if (taken & (1 << i)) {
      memset(&handed[count].value, 0, sizeof(YYSTYPE));
      handed[count].value.str = swig4ada_comments[i].text;
      handed[count].token = swig4ada_comments[i].token;
      count++;
    } else {
      Delete(swig4ada_comments[i].text);
    }
  }
  swig4ada_comments_count = 0;
  handed[count].value = yylval;
  handed[count].token = token;
  count++;

  next = 1;
  yylval = handed[0].value;
  return handed[0].token;
}
