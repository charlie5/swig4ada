/* -----------------------------------------------------------------------------
 * This file is part of SWIG, which is licensed as a whole under version 3
 * (or any later version) of the GNU General Public License. Some additional
 * terms also apply to certain portions of SWIG. The full details of the SWIG
 * license and copyrights can be found in the LICENSE and COPYRIGHT files
 * included with the SWIG source code as distributed by the SWIG developers
 * and at https://www.swig.org/legal.html.
 *
 * cpp.c
 *
 * An implementation of a C preprocessor plus some support for additional
 * SWIG directives.
 *
 * - SWIG directives such as %include and %import are handled
 * - A new macro %define ... %enddef can be used for multiline macros
 * - No preprocessing is performed in %{ ... %} blocks
 * - Lines beginning with %# are stripped down to #... and passed through.
 * ----------------------------------------------------------------------------- */

#include "swig.h"
#include "preprocessor.h"
#include <ctype.h>

static Hash *cpp = 0;       /* C preprocessor data */
static int include_all = 0; /* Follow all includes */
static int ignore_missing = 0;
static int import_all = 0;     /* Follow all includes, but as %import statements */
static int imported_depth = 0; /* Depth of %imported files */
static int single_include = 1; /* Only include each file once */
static Hash *included_files = 0;
static List *dependencies = 0;
static Scanner *id_scan = 0;
static int error_as_warning = 0; /* Understand the cpp #error directive as a special #warning */
static int expand_defined_operator = 0;
static int macro_level = 0;
static int c_macro_level = 0;     /* swig4ada: likewise, of the macros of C alone: see 'lines_to_make_up'. */
static int macro_start_line = 0;
static const String *macro_start_file = 0;

/* Test a character to see if it starts an identifier */
#define isidentifier(c) ((isalpha(c)) || (c == '_') || (c == '$'))

/* Test a character to see if it valid in an identifier (after the first letter) */
#define isidchar(c)     ((isalnum(c)) || (c == '_') || (c == '$'))

static DOH *Preprocessor_replace(DOH *, DOH *);

/* Skip whitespace */
static void skip_whitespace(String *s, String *out) {
  int c;
  while ((c = Getc(s)) != EOF) {
    if (!isspace(c)) {
      Ungetc(c, s);
      break;
    } else if (out)
      Putc(c, out);
  }
}

/* Skip to a specified character taking line breaks into account */
/* swig4ada: whether a single quote is a separator of the digits of a number (C++14 and C23: 1'000'000,
   0x243f'6a88'85a3'08d3ULL), and so no start of a character constant: it stands in a run of letters, digits,
   points and such quotes which begins with a digit, and a letter or a digit follows it. Upstream takes each
   for the start of a character constant, which has no end ("Unterminated character constant"), or which ends at
   the next separator with what stands between them passed over, in every language. 'start' is where the text
   begins which the quote stands in, and 'next' the character after the quote. */
static int is_digit_separator(const char *start, const char *quote, int next) {
  const char *c = quote;
  if (next == EOF || !isalnum(next) || quote == start || !isalnum((int) quote[-1]))
    return 0;
  while (c > start && (isalnum((int) c[-1]) || c[-1] == '_' || c[-1] == '.' || c[-1] == '\''))
    c--;
  return isdigit((int) *c) || (*c == '.' && isdigit((int) c[1]));
}

/* swig4ada: likewise, of the quote which was the last character to be put into 'text', read from 's'. */
static int ends_in_a_digit_separator(String *text, String *s) {
  const char *start = Char(text);
  int next = Getc(s);
  if (next != EOF)
    Ungetc(next, s);
  return Len(text) > 0 && is_digit_separator(start, start + Len(text) - 1, next);
}

/* swig4ada: takes the blanks off the end of the value of a directive, and each '\\' there which goes on to a line that
   held nothing but a comment. Upstream takes the blanks alone off, so that '#define TEN 10 \\' with such a line below
   it was '10 \\', whose string, where one is made of it, has no end. */
static void chop_value(String *value) {
  char *c = Char(value);
  int len = Len(value);
  while (len > 0 && (isspace((unsigned char)c[len - 1]) || (c[len - 1] == '\\' && c[len] == '\n')))
    len--;
  Delslice(value, len, DOH_END);
}

/* swig4ada: a raw string literal of C++ ('R"(a "quoted" word)"', 'u8R"x(...)x"'), in which neither a quote nor a '\\' is
   anything but itself. Upstream's preprocessor ends the string at the first quote within it, so that the quotes after
   that are out of step and what stands between two strings, or in a comment, is taken for one.

   'raw_string_end' is the quote which ends the string, of which 'text' is what follows the first quote, or null where
   that is no raw string. 'begins_a_raw_string' says whether what stands ahead of that quote makes it one. */
static char *raw_string_end(char *text) {
  char *open = text + strcspn(text, "( )\\\t\n\"");
  char *c;
  if (*open != '(' || open - text > 16)
    return 0;
  for (c = strchr(open, ')'); c; c = strchr(c + 1, ')')) {
    if (strncmp(c + 1, text, open - text) == 0 && c[1 + (open - text)] == '"')
      return c + 1 + (open - text);
  }
  return 0;
}

static int begins_a_raw_string(const char *start, const char *quote) {
  const char *c = quote;
  while (c > start && isidchar((unsigned char)c[-1]))
    c--;
  return (quote - c == 1 && *c == 'R') || (quote - c == 2 && strchr("uUL", *c) && c[1] == 'R') || (quote - c == 3 && strncmp(c, "u8R", 3) == 0);
}

/* Puts a raw string, the first quote of which was the last character to be put into 'out', there too, read from 's'. */
static int skip_raw_string(String *s, String *out) {
  char *end = 0;
  long count;
  if (out && Len(out) && begins_a_raw_string(Char(out), Char(out) + Len(out) - 1))
    end = raw_string_end(Char(s) + Tell(s));
  if (!end)
    return 0;
  for (count = end - (Char(s) + Tell(s)) + 1; count > 0; count--)
    Putc(Getc(s), out);
  return 1;
}

static int skip_tochar(String *s, int ch, String *out) {
  int c;
  if (ch == '\"' && skip_raw_string(s, out))
    return 0;
  while ((c = Getc(s)) != EOF) {
    if (out)
      Putc(c, out);
    if (c == ch)
      break;
    if (c == '\\') {
      c = Getc(s);
      if ((c != EOF) && (out))
        Putc(c, out);
    }
  }
  if (c == EOF)
    return -1;
  return 0;
}

/* Skip to a specified character or the end of the line */
static int skip_tochar_or_eol(String *s, int ch, String *out) {
  int c;
  if (ch == '\"' && skip_raw_string(s, out))     /* swig4ada */
    return 0;
  while ((c = Getc(s)) != EOF) {
    if (c == '\n') {
      Ungetc(c, s);
      break;
    }
    if (out)
      Putc(c, out);
    if (c == ch)
      break;
    if (c == '\\') {
      c = Getc(s);
      if ((c != EOF) && (out))
        Putc(c, out);
    }
  }
  if (c == EOF)
    return -1;
  return 0;
}

static void copy_location(const DOH *s1, DOH *s2) {
  Setfile(s2, Getfile((DOH *)s1));
  Setline(s2, Getline((DOH *)s1));
}

/* swig4ada: the file which has an '#include_next' that is being read, and null otherwise: the file which the directive
   names is then sought in the directories which follow the one of that file (see Swig_include_next()). */

extern String *Swig_include_next(const_String_or_char_ptr name, const_String_or_char_ptr current);
static String *include_next_of = 0;

/* swig4ada: a header which is included twice is read twice, as C reads it ('-includeall'), unless it is guarded against that.
   Upstream reads each file once, so a list which a program includes with another macro each time ('#define X(a) ...', '#include
   "list.def"') gave what it gives the first time alone, and nothing was said. A file which the interface itself names ('%include')
   is read once, as ever, whichever way it is named again.

   'guard_of_a_header' gives the macro by which the text guards itself ('#ifndef X', or '#if !defined (X)', ahead of all else, whose
   '#endif' is the last of the text), "" for one which is read once whatever is defined ('#pragma once'), and null for one which has
   no guard. A header whose guard is of another form is read again, and gives nothing. */

static String *kpp_symbols;                       /* Which is made below. */
static int takes_the_attributes_away(String *name, List *args, const_String_or_char_ptr file);     /* swig4ada: below. */
static int is_included = 0;                       /* An '#include' is being followed, and no '%include'. */
static int include_depth = 0;                     /* How many files deep it is. */
#define DEEPEST_INCLUDE 200                       /* As GCC has it. */

static const char *end_of_a_line(const char *c, String *line) {     /* The next line, less its comments and joined to what goes on it. */
  for (; *c && *c != '\n'; c++) {
    if (c[0] == '\\' && c[1] == '\n') {
      c++;
    } else if (c[0] == '/' && c[1] == '*') {
      const char *end = strstr(c + 2, "*/");
      if (!end)
        return c + strlen(c);
      c = end + 1;
      Putc(' ', line);
    } else if (c[0] == '/' && c[1] == '/') {
      while (c[1] && c[1] != '\n')
        c++;
    } else if (*c == '"' || *c == '\'') {
      char quote = *c;
      Putc(*c, line);
      while (c[1] && c[1] != '\n' && c[1] != quote) {
        if (c[1] == '\\' && c[2] && c[2] != '\n')
          c++;
        c++;
      }
      if (c[1] == quote)
        c++;
    } else {
      Putc(*c, line);
    }
  }
  return *c ? c + 1 : c;
}

static String *guard_of_a_header(const String *text) {
  const char *c = Char(text);
  String *guard = 0;
  int depth = 0;
  int is_ended = 0;     /* The '#endif' of the guard is passed. */
  int is_first = 1;

  while (*c) {
    String *line = NewStringEmpty();
    char word[16], name[256], rest[4];
    const char *l;
    c = end_of_a_line(c, line);
    for (l = Char(line); isspace((int)*l); l++)
      ;
    if (*l && is_ended) {     /* Something follows the guard. */
      Delete(line);
      Delete(guard);
      return 0;
    }
    if (*l == '#' && sscanf(l + 1, " %15[a-z]", word) == 1) {
      if (strcmp(word, "pragma") == 0 && sscanf(l + 1, " pragma %255s", name) == 1 && strcmp(name, "once") == 0 && depth == (guard ? 1 : 0)) {
        Delete(line);
        Delete(guard);
        return NewStringEmpty();
      }
      if (is_first
          && (sscanf(l + 1, " ifndef %255[A-Za-z0-9_$] %3s", name, rest) == 1 || sscanf(l + 1, " if ! defined ( %255[A-Za-z0-9_$] ) %3s", name, rest) == 1
              || sscanf(l + 1, " if ! defined %255[A-Za-z0-9_$] %3s", name, rest) == 1)) {
        guard = NewString(name);
      }
      if (strncmp(word, "if", 2) == 0) {
        depth++;
      } else if (strcmp(word, "endif") == 0) {
        depth--;
        is_ended = guard && depth == 0;
      } else if (strncmp(word, "el", 2) == 0 && depth == 1 && guard) {
        Delete(line);
        Delete(guard);
        return 0;
      }
    }
    if (*l)
      is_first = 0;
    Delete(line);
  }
  if (!is_ended) {
    Delete(guard);
    guard = 0;
  }
  return guard;
}

static String *cpp_include(const_String_or_char_ptr fn, int sysfile) {
  String *s = include_next_of ? Swig_include_next(fn, include_next_of) : sysfile ? Swig_include_sys(fn) : Swig_include(fn);	/* swig4ada */
  int is_read_again = 0;                                                                                                  	/* swig4ada */
  if (s && single_include) {
    String *file = Getfile(s);
    Hash *known = Getattr(included_files, file);
    if (known) {
      String *guard = Getattr(known, "guard");
      if (!is_included || GetFlag(known, "named") || (guard && (!Len(guard) || Getattr(Getattr(cpp, kpp_symbols), guard)))) {
        Delete(s);
        return 0;
      }
      if (include_depth >= DEEPEST_INCLUDE) {
        Swig_warning(WARN_PP_MISSING_FILE, Getfile(fn), Getline(fn), "The file '%s' is not read again, as files include each other %d deep.\n", fn, DEEPEST_INCLUDE);
        Delete(s);
        return 0;
      }
      is_read_again = 1;
    } else {
      known = NewHash();
      if (is_included) {
        String *guard = guard_of_a_header(s);
        if (guard)
          Setattr(known, "guard", guard);
        Delete(guard);
      } else {
        SetFlag(known, "named");
      }
      Setattr(included_files, file, known);
      Delete(known);
    }
  }
  if (!s) {
    if (ignore_missing) {
      Swig_warning(WARN_PP_MISSING_FILE, Getfile(fn), Getline(fn), "Unable to find '%s'\n", fn);
    } else {
      Swig_error(Getfile(fn), Getline(fn), "Unable to find '%s'\n", fn);
    }
  } else {
    String *lf;
    Seek(s, 0, SEEK_SET);
    if (!dependencies) {
      dependencies = NewList();
    }
    if (!is_read_again) {
      lf = Copy(Swig_last_file());
      Append(dependencies, lf);
      Delete(lf);
    }
  }
  return s;
}

static int is_digits(const String *str) {
  const char *s = Char(str);
  int isdigits = (*s != 0);
  while (*s) {
    if (!isdigit((int)*s)) {
      isdigits = 0;
      break;
    }
    s++;
  }
  return isdigits;
}

List *Preprocessor_depend(void) {
  return dependencies;
}

/* -----------------------------------------------------------------------------
 * void Preprocessor_cpp_init() - Initialize the preprocessor
 * ----------------------------------------------------------------------------- */
static String *kpp_args = 0;
static String *kpp_define = 0;
static String *kpp_defined = 0;
static String *kpp_elif = 0;
static String *kpp_else = 0;
static String *kpp_endif = 0;
static String *kpp_expanded = 0;
static String *kpp_if = 0;
static String *kpp_ifdef = 0;
static String *kpp_ifndef = 0;
static String *kpp_name = 0;
static String *kpp_swigmacro = 0;
static String *kpp_symbols = 0;
static String *kpp_undef = 0;
static String *kpp_value = 0;
static String *kpp_varargs = 0;
static String *kpp_error = 0;
static String *kpp_warning = 0;
static String *kpp_line = 0;
static String *kpp_include = 0;
static String *kpp_include_next = 0;	/* swig4ada */
static String *kpp_pragma = 0;
static String *kpp_level = 0;

static String *kpp_dline = 0;
static String *kpp_ddefine = 0;
static String *kpp_dinclude = 0;
static String *kpp_dimport = 0;
static String *kpp_dbeginfile = 0;

static String *kpp_LINE = 0;
static String *kpp_FILE = 0;

static String *kpp_hash_if = 0;
static String *kpp_hash_elif = 0;

void Preprocessor_init(void) {
  Hash *s;

  kpp_args = NewString("args");
  kpp_define = NewString("define");
  kpp_defined = NewString("defined");
  kpp_else = NewString("else");
  kpp_elif = NewString("elif");
  kpp_endif = NewString("endif");
  kpp_expanded = NewString("*expanded*");
  kpp_if = NewString("if");
  kpp_ifdef = NewString("ifdef");
  kpp_ifndef = NewString("ifndef");
  kpp_name = NewString("name");
  kpp_swigmacro = NewString("swigmacro");
  kpp_symbols = NewString("symbols");
  kpp_undef = NewString("undef");
  kpp_value = NewString("value");
  kpp_error = NewString("error");
  kpp_warning = NewString("warning");
  kpp_pragma = NewString("pragma");
  kpp_level = NewString("level");
  kpp_line = NewString("line");
  kpp_include = NewString("include");
  kpp_include_next = NewString("include_next");	/* swig4ada */
  kpp_varargs = NewString("varargs");

  kpp_dinclude = NewString("%include");
  kpp_dimport = NewString("%import");
  kpp_dbeginfile = NewString("%beginfile");
  kpp_ddefine = NewString("%define");
  kpp_dline = NewString("%line");

  kpp_LINE = NewString("__LINE__");
  kpp_FILE = NewString("__FILE__");

  kpp_hash_if = NewString("#if");
  kpp_hash_elif = NewString("#elif");

  cpp = NewHash();
  s = NewHash();
  Setattr(cpp, kpp_symbols, s);
  Delete(s);
  Preprocessor_expr_init(); /* Initialize the expression evaluator */
  included_files = NewHash();

  id_scan = NewScanner();
}

void Preprocessor_delete(void) {
  Delete(kpp_args);
  Delete(kpp_define);
  Delete(kpp_defined);
  Delete(kpp_else);
  Delete(kpp_elif);
  Delete(kpp_endif);
  Delete(kpp_expanded);
  Delete(kpp_if);
  Delete(kpp_ifdef);
  Delete(kpp_ifndef);
  Delete(kpp_name);
  Delete(kpp_swigmacro);
  Delete(kpp_symbols);
  Delete(kpp_undef);
  Delete(kpp_value);
  Delete(kpp_error);
  Delete(kpp_warning);
  Delete(kpp_pragma);
  Delete(kpp_level);
  Delete(kpp_line);
  Delete(kpp_include);
  Delete(kpp_include_next);
  Delete(kpp_varargs);

  Delete(kpp_dinclude);
  Delete(kpp_dimport);
  Delete(kpp_dbeginfile);
  Delete(kpp_ddefine);
  Delete(kpp_dline);

  Delete(kpp_LINE);
  Delete(kpp_FILE);

  Delete(kpp_hash_if);
  Delete(kpp_hash_elif);

  Delete(cpp);
  Delete(included_files);
  Preprocessor_expr_delete();
  DelScanner(id_scan);

  Delete(dependencies);

  Delete(Swig_add_directory(0));
}

/* -----------------------------------------------------------------------------
 * void Preprocessor_include_all() - Instruct preprocessor to include all files
 * ----------------------------------------------------------------------------- */
void Preprocessor_include_all(int a) {
  include_all = a;
}

void Preprocessor_import_all(int a) {
  import_all = a;
}

void Preprocessor_ignore_missing(int a) {
  ignore_missing = a;
}

void Preprocessor_error_as_warning(int a) {
  error_as_warning = a;
}

/* -----------------------------------------------------------------------------
 * Preprocessor_define()
 *
 * Defines a new C preprocessor symbol.   swigmacro specifies whether or not the macro has
 * SWIG macro semantics.
 * ----------------------------------------------------------------------------- */

/* swig4ada: whether two definitions of a macro are one: of the same value, as upstream asks it, and of the same
   parameters ('#define F(a, b) a' is not '#define F(b, a) a', nor '#define F a'). */
static int defined_alike(Hash *one, Hash *other) {
  List *these = Getattr(one, kpp_args);
  List *those = Getattr(other, kpp_args);
  int i;
  if (!Checkattr(one, kpp_value, Getattr(other, kpp_value)) || !these != !those)
    return 0;
  if (these && Len(these) != Len(those))
    return 0;
  for (i = 0; these && i < Len(these); i++) {
    if (!Equal(Getitem(these, i), Getitem(those, i)))
      return 0;
  }
  return 1;
}

static String *Macro_vararg_name(const_String_or_char_ptr str, const_String_or_char_ptr line) {
  String *varargname;
  char *s, *dots;

  s = Char(str);
  dots = strchr(s, '.');
  if (!dots) {
    return NULL;
  }

  if (strcmp(dots, "...") != 0) {
    Swig_error(Getfile(line), Getline(line), "Illegal macro argument name '%s'\n", str);
    return NULL;
  }
  if (dots == s) {
    varargname = NewString("__VA_ARGS__");
  } else {
    varargname = NewStringWithSize(s, (int)(dots - s));
  }
  return varargname;
}

Hash *Preprocessor_define(const_String_or_char_ptr _str, int swigmacro) {
  String *macroname = 0, *argstr = 0, *macrovalue = 0, *file = 0, *s = 0;
  Hash *macro = 0, *symbols = 0, *m1;
  List *arglist = 0;
  int c, line;
  int varargs = 0;
  String *str;

  assert(cpp);
  assert(_str);

  /* First make sure that string is actually a string */
  if (DohCheck(_str)) {
    s = Copy(_str);
    copy_location(_str, s);
    str = s;
  } else {
    str = NewString((char *)_str);
  }
  Seek(str, 0, SEEK_SET);
  line = Getline(str);
  file = Getfile(str);

  /* Skip over any leading whitespace */
  skip_whitespace(str, 0);

  /* Now look for a macro name */
  macroname = NewStringEmpty();
  copy_location(str, macroname);
  while ((c = Getc(str)) != EOF) {
    if (c == '(') {
      argstr = NewStringEmpty();
      copy_location(str, argstr);
      /* It is a macro.  Go extract its argument string */
      while ((c = Getc(str)) != EOF) {
        if (c == ')')
          break;
        else
          Putc(c, argstr);
      }
      if (c != ')') {
        Swig_error(Getfile(argstr), Getline(argstr), "Missing \')\' in macro parameters\n");
        goto macro_error;
      }
      break;
    } else if (isidchar(c) || (c == '%')) {
      Putc(c, macroname);
    } else if (isspace(c)) {
      break;
    } else if (c == '\\') {
      c = Getc(str);
      if (c != '\n') {
        Ungetc(c, str);
        Ungetc('\\', str);
        break;
      }
    } else {
      Ungetc(c, str);
      break;
    }
  }
  if (!swigmacro)
    skip_whitespace(str, 0);
  macrovalue = NewStringEmpty();
  copy_location(str, macrovalue);
  while ((c = Getc(str)) != EOF) {
    Putc(c, macrovalue);
  }

  /* If there are any macro arguments, convert into a list */
  if (argstr) {
    String *argname, *varargname;
    arglist = NewList();
    Seek(argstr, 0, SEEK_SET);
    argname = NewStringEmpty();
    while ((c = Getc(argstr)) != EOF) {
      if (c == ',') {
        varargname = Macro_vararg_name(argname, argstr);
        if (varargname) {
          Delete(varargname);
          Swig_error(Getfile(argstr), Getline(argstr), "Variable length macro argument must be last parameter\n");
        } else {
          Append(arglist, argname);
        }
        Delete(argname);
        argname = NewStringEmpty();
      } else if (isidchar(c) || (c == '.')) {
        Putc(c, argname);
      } else if (!(isspace(c) || (c == '\\'))) {
        Delete(argname);
        Swig_error(Getfile(argstr), Getline(argstr), "Illegal character in macro argument name\n");
        goto macro_error;
      }
    }
    if (Len(argname)) {
      /* Check for varargs */
      varargname = Macro_vararg_name(argname, argstr);
      if (varargname) {
        Append(arglist, varargname);
        Delete(varargname);
        varargs = 1;
      } else {
        Append(arglist, argname);
      }
    }
    Delete(argname);
  }

  if (!swigmacro && takes_the_attributes_away(macroname, arglist, file))     /* swig4ada */
    goto macro_error;

  if (!swigmacro) {
    Replace(macrovalue, "\\\n", " ", DOH_REPLACE_NOQUOTE);
    while (isspace((unsigned char)*Char(macrovalue)))     /* swig4ada: the value of one may begin on the next line. */
      Delslice(macrovalue, 0, 1);
  }

  /* Look for special # substitutions.   We only consider # that appears
     outside of quotes and comments */

  {
    int state = 0;
    char *cc = Char(macrovalue);
    while (*cc) {
      switch (state) {
      case 0:
        if (*cc == '#')
          *cc = '\001';
        else if (*cc == '/')
          state = 10;
        else if (*cc == '\'' && !is_digit_separator(Char(macrovalue), cc, cc[1]))     /* swig4ada */
          state = 20;
        else if (*cc == '\"') {
          char *raw = begins_a_raw_string(Char(macrovalue), cc) ? raw_string_end(cc + 1) : 0;     /* swig4ada */
          if (raw)
            cc = raw;
          else
            state = 30;
        }
        break;
      case 10:
        if (*cc == '*')
          state = 11;
        else if (*cc == '/')
          state = 15;
        else {
          state = 0;
          cc--;
        }
        break;
      case 11:
        if (*cc == '*')
          state = 12;
        break;
      case 12:
        if (*cc == '/')
          state = 0;
        else if (*cc != '*')
          state = 11;
        break;
      case 15:
        if (*cc == '\n')
          state = 0;
        break;
      case 20:
        if (*cc == '\'')
          state = 0;
        if (*cc == '\\')
          state = 21;
        break;
      case 21:
        state = 20;
        break;
      case 30:
        if (*cc == '\"')
          state = 0;
        if (*cc == '\\')
          state = 31;
        break;
      case 31:
        state = 30;
        break;
      default:
        break;
      }
      cc++;
    }
  }

  /* Get rid of whitespace surrounding # */
  /*  Replace(macrovalue,"#","\001",DOH_REPLACE_NOQUOTE); */
  while (Replace(macrovalue, "\001 ", "\001", DOH_REPLACE_ANY) > 0) {
  }
  while (Replace(macrovalue, " \001", "\001", DOH_REPLACE_ANY) > 0) {
  }
  /* Replace '##' with a special token */
  Replace(macrovalue, "\001\001", "\002", DOH_REPLACE_ANY);
  /* Replace '#@' with a special token */
  Replace(macrovalue, "\001@", "\004", DOH_REPLACE_ANY);
  /* Replace '##@' with a special token */
  Replace(macrovalue, "\002@", "\005", DOH_REPLACE_ANY);
  if (varargs) {
    /* Replace '__VA_OPT__' with a special token */
    Replace(macrovalue, "__VA_OPT__", "\006", DOH_REPLACE_ID | DOH_REPLACE_ANY);
  }

  /* Go create the macro */
  macro = NewHash();
  Setattr(macro, kpp_name, macroname);

  if (arglist) {
    Setattr(macro, kpp_args, arglist);
    Delete(arglist);
    if (varargs) {
      Setattr(macro, kpp_varargs, "1");
    }
  }
  Setattr(macro, kpp_value, macrovalue);
  Setline(macro, line);
  Setfile(macro, file);
  if (swigmacro) {
    Setattr(macro, kpp_swigmacro, "1");
  }
  symbols = Getattr(cpp, kpp_symbols);
  if ((m1 = Getattr(symbols, macroname)) && defined_alike(m1, macro)) {
    /* The earlier definition stands, as upstream has it. */
  } else {
    if (m1 && !GetFlag(m1, "ada:platform")) {
      /* swig4ada: a macro which is defined again, otherwise than it was, is defined anew, with a warning, as a
         compiler has it ('#define LIMIT 10', '#define LIMIT 20': the later holds). Upstream takes it for an error,
         in the same words, which ends the run, and keeps the earlier. One which the Ada module defined of itself,
         for the platform ("ada:platform"), gives way to a header's own with no warning: the C library's <stdint.h>
         and <limits.h> define their limits in other words than the compiler's. */
      Swig_warning(WARN_PP_MACRO_REDEFINED, Getfile(macroname), Getline(macroname), "Macro '%s' redefined,\n", macroname);
      Swig_warning(WARN_PP_MACRO_REDEFINED, Getfile(m1), Getline(m1), "previous definition of '%s'.\n", macroname);
    }
    Setattr(symbols, macroname, macro);
    Delete(macro);
  }

  Delete(macroname);
  Delete(macrovalue);

  Delete(str);
  Delete(argstr);
  return macro;

macro_error:
  Delete(str);
  Delete(argstr);
  Delete(arglist);
  Delete(macroname);
  Delete(macrovalue);
  return 0;
}

/* -----------------------------------------------------------------------------
 * swig4ada: the constant of a macro is that of its last definition.
 *
 * A '#define' of a value is handed on to the parser as a constant, where it stands. A macro which is defined again
 * ('#define LIMIT 10', '#undef LIMIT', '#define LIMIT 20', or with no '#undef', which is a warning) is so handed on
 * twice, and the parser keeps the first of two constants of one name: upstream binds the constant with the value
 * which the macro had first, 10, where a program which includes the header has 20. The preprocessor therefore
 * notes the place of each constant which a later definition of its macro takes the place of, and the parser, which
 * runs once the whole of the input is preprocessed, asks of each constant whether it is one of those
 * ('Preprocessor_superseded'), and makes none of it.
 *
 * 'note_the_constant_of_a_macro' is told of each definition which is read: the constant which it writes, or none
 * (a macro with parameters, one of no value, one whose value is no constant). A definition which writes what the
 * one before it wrote is itself the one which is not made, so that the constant stays where it was. A file which
 * is read twice gives one place twice, of which nothing is noted.
 * ----------------------------------------------------------------------------- */

static Hash *last_constants = 0;        /* By the name of a macro: the place of the constant of its last definition, */
static Hash *last_values = 0;           /* and what that constant was written as.                                    */
static Hash *superseded_constants = 0;  /* The places of the constants which are not to be made.                     */

static String *place_of_a_constant(const_String_or_char_ptr name, const_String_or_char_ptr file, int line) {
  return NewStringf("%s\n%s\n%d", name, file, line);
}

static void note_the_constant_of_a_macro(const_String_or_char_ptr name, const_String_or_char_ptr file, int line, String *written) {
  String *place = place_of_a_constant(name, file, line);
  String *earlier;
  if (!last_constants) {
    last_constants = NewHash();
    last_values = NewHash();
    superseded_constants = NewHash();
  }
  earlier = Getattr(last_constants, name);
  if (earlier && Equal(earlier, place)) {
    /* The file is read again: as upstream has it. */
  } else if (earlier && written && Equal(Getattr(last_values, name), written)) {
    Setattr(superseded_constants, place, "1");
  } else {
    if (earlier)
      Setattr(superseded_constants, earlier, "1");
    if (written) {
      Setattr(last_constants, name, place);
      Setattr(last_values, name, written);
    } else if (earlier) {
      Delattr(last_constants, name);
      Delattr(last_values, name);
    }
  }
  Delete(place);
}

int Preprocessor_superseded(const_String_or_char_ptr name, const_String_or_char_ptr file, int line) {
  String *place;
  int superseded;
  if (!superseded_constants)
    return 0;
  place = place_of_a_constant(name, file, line);
  superseded = Getattr(superseded_constants, place) != 0;
  Delete(place);
  return superseded;
}

/* -----------------------------------------------------------------------------
 * Preprocessor_undef()
 *
 * Undefines a macro.
 * ----------------------------------------------------------------------------- */
static Hash *undone_operators = 0;	/* swig4ada: the operators which ask the compiler what it has, and which '#undef' took away */

void Preprocessor_undef(const_String_or_char_ptr str) {
  Hash *symbols;
  assert(cpp);
  symbols = Getattr(cpp, kpp_symbols);
  Delattr(symbols, str);
  if (strncmp(Char(str), "__has_", 6) == 0) {	/* swig4ada: as GCC takes one away (query_operator()) */
    if (!undone_operators)
      undone_operators = NewHash();
    SetFlag(undone_operators, Char(str));	/* Of its own key: a String which is given is kept as the key itself. */
  }
}

/* -----------------------------------------------------------------------------
 * Preprocessor_defined()
 *
 * Check if a macro is defined.
 * ----------------------------------------------------------------------------- */
int Preprocessor_defined(const_String_or_char_ptr str) {
  Hash *symbols;
  assert(cpp);
  symbols = Getattr(cpp, kpp_symbols);
  return Getattr(symbols, str) != NULL;
}

/* swig4ada: whether there is a macro of the name which takes arguments: a function of that name is not what a call of it
   reaches in the wrapper, which includes the header ('#define H5Aread_async(...) H5Aread_async (__FILE__, ...)', of HDF5).
   It is declared where it is called, in the Ada module, and in no header, as the tool's own binding is made from those. */
int swig4ada_is_a_macro_with_arguments(const_String_or_char_ptr str) {
  Hash *macro = Getattr(Getattr(cpp, kpp_symbols), str);
  return macro && Getattr(macro, kpp_args);
}

/* swig4ada: whether there is a macro of the name which takes no arguments, and whose value is no name alone: a type cannot be
   named where it is defined ('#define enc_info (get_enc_info ())'), where one that gives another name may be meant to rename
   the type ('#define stat stat64'). */
int swig4ada_is_a_macro_of_no_name(const_String_or_char_ptr str) {
  Hash *macro = Getattr(Getattr(cpp, kpp_symbols), str);
  const char *c;
  if (!macro || Getattr(macro, kpp_args))
    return 0;
  for (c = Char(Getattr(macro, kpp_value)); isspace((unsigned char) *c); c++);
  if (!isalpha((unsigned char) *c) && *c != '_')
    return 1;
  while (isalnum((unsigned char) *c) || *c == '_') c++;
  while (isspace((unsigned char) *c)) c++;
  return *c != 0;
}

/* swig4ada: whether a definition takes the attributes of GNU C away ('#define __attribute__(x)', which the C library, and many
   another, has for a compiler which is not GCC). The compiler of the wrapper has them, and a structure which one packs is laid out
   by it, so a header does not define the macro for the Ada module. An interface file does, and the command line. */
static int takes_the_attributes_away(String *name, List *args, const_String_or_char_ptr file) {
  const char *dot = file ? strrchr(Char(file), '.') : 0;
  return args && Equal(name, "__attribute__") && file && Len(file) && Getattr(Getattr(cpp, kpp_symbols), "SWIGADA")
	 && !(dot && (strcmp(dot, ".i") == 0 || strcmp(dot, ".swg") == 0 || strcmp(dot, ".swig") == 0));
}

/* -----------------------------------------------------------------------------
 * find_args()
 *
 * Isolates macro arguments and returns them in a list.   For each argument,
 * leading and trailing whitespace is stripped (ala K&R, pg. 230).
 * ----------------------------------------------------------------------------- */
static List *find_args(String *s, int ismacro, String *macro_name) {
  List *args;
  String *str;
  int c, level;
  long pos;

  /* Create a new list */
  args = NewList();
  copy_location(s, args);

  /* First look for a '(' */
  pos = Tell(s);
  skip_whitespace(s, 0);

  /* Now see if the next character is a '(' */
  c = Getc(s);
  while (c == '/') {     /* swig4ada: a comment is as a blank there too, which upstream takes for what follows a name that is no call. */
    char *comment = Char(s) + Tell(s);
    char *end = *comment == '*' ? strstr(comment + 1, "*/") : *comment == '/' ? strchr(comment, '\n') : 0;
    if (!end)
      break;
    for (end += *comment == '*' ? 2 : 1; Char(s) + Tell(s) < end;)
      (void)Getc(s);
    skip_whitespace(s, 0);
    c = Getc(s);
  }
  if (c != '(') {
    /* Not a macro, bail out now! */
    assert(pos != -1);
    (void)Seek(s, pos, SEEK_SET);
    Delete(args);
    return 0;
  }
  c = Getc(s);
  /* Okay.  This appears to be a macro so we will start isolating arguments */
  while (c != EOF) {
    if (isspace(c)) {
      skip_whitespace(s, 0); /* Skip leading whitespace */
      c = Getc(s);
    }
    str = NewStringEmpty();
    copy_location(s, str);
    level = 0;
    while (c != EOF) {
      if (c == '\"') {
        Putc(c, str);
        skip_tochar(s, '\"', str);
        c = Getc(s);
        continue;
      } else if (c == '\'') {
        Putc(c, str);
        if (!ends_in_a_digit_separator(str, s))     /* swig4ada */
          skip_tochar(s, '\'', str);
        c = Getc(s);
        continue;
      } else if (c == '/') {
        /* Ensure comments are ignored by eating up the characters */
        c = Getc(s);
        /* Handle / * ... * / type comments (multi-line) */
        if (c == '*') {
          while ((c = Getc(s)) != EOF) {
            if (c == '*') {
another_star:
              c = Getc(s);
              if (c == '/' || c == EOF)
                break;
              if (c == '*')
                goto another_star;
            }
          }
          c = Getc(s);
          continue;
        }
        /* Handle // ... type comments (single-line) */
        if (c == '/') {
          while ((c = Getc(s)) != EOF) {
            if (c == '\n') {
              break;
            }
          }
          c = Getc(s);
          continue;
        }
        /* ensure char is available in the stream as this was not a comment*/
        Ungetc(c, s);
        c = '/';
      }
      if ((c == ',') && (level == 0))
        break;
      if ((c == ')') && (level == 0))
        break;
      Putc(c, str);
      if (c == '(')
        level++;
      if (c == ')')
        level--;
      c = Getc(s);
    }
    if (level > 0) {
      goto unterm;
    }
    Chop(str);
    Append(args, str);
    Delete(str);
    if (c == ')')
      return args;
    c = Getc(s);
  }
unterm:
  if (ismacro && c_macro_level > 0) {
    /* swig4ada: within the expansion of a macro: what follows that macro may hold the rest of the call ('#define OPEN f (', 'OPEN 3)'),
       which is then made there ('call_the_macro_at_the_end'). */
    (void)Seek(s, pos, SEEK_SET);
    Delete(args);
    return 0;
  }
  if (ismacro)
    Swig_error(Getfile(args), Getline(args), "Unterminated call invoking macro '%s'\n", macro_name);
  else
    Swig_error(Getfile(args), Getline(args), "Unterminated call to '%s'\n", macro_name);
  return args;
}

/* -----------------------------------------------------------------------------
 * DOH *get_filename()
 *
 * Read a filename from str.   A filename can be enclosed in quotes, angle brackets,
 * or bare.
 * ----------------------------------------------------------------------------- */

static String *get_filename(String *str, int *sysfile) {
  String *fn;
  int c;

  fn = NewStringEmpty();
  copy_location(str, fn);
  c = Getc(str);
  *sysfile = 0;
  if (c == '\"') {
    while (((c = Getc(str)) != EOF) && (c != '\"'))
      Putc(c, fn);
  } else if (c == '<') {
    *sysfile = 1;
    while (((c = Getc(str)) != EOF) && (c != '>'))
      Putc(c, fn);
  } else {
    String *preprocessed_str;
    Putc(c, fn);
    while (((c = Getc(str)) != EOF) && (!isspace(c)))
      Putc(c, fn);
    if (isspace(c))
      Ungetc(c, str);
    preprocessed_str = Preprocessor_replace(fn, NULL);
    Seek(preprocessed_str, 0, SEEK_SET);
    Delete(fn);

    fn = NewStringEmpty();
    copy_location(preprocessed_str, fn);
    c = Getc(preprocessed_str);
    if (c == '\"') {
      while (((c = Getc(preprocessed_str)) != EOF) && (c != '\"'))
        Putc(c, fn);
    } else if (c == '<') {
      *sysfile = 1;
      while (((c = Getc(preprocessed_str)) != EOF) && (c != '>'))
        Putc(c, fn);
    } else {
      fn = Copy(preprocessed_str);
    }
    Delete(preprocessed_str);
  }
  Swig_filename_unescape(fn);
  Swig_filename_correct(fn);
  Seek(fn, 0, SEEK_SET);
  return fn;
}

/* swig4ada: the operators by which a header asks the compiler what it has (2026-12-23; parser-and-preprocessor-3.md,
   section 29): '__has_include (<x.h>)', '__has_include_next', '__has_cpp_attribute (nodiscard)' and '__has_c_attribute',
   which the standards have, and GCC's own, '__has_attribute', '__has_builtin', '__has_feature' and '__has_extension'.
   Upstream knows none of them: '#ifdef __has_include' is false to it, and a conditional which uses one is refused (202),
   so a header took the branch of a compiler which has not the operator, where the compiler of the wrapper took the other.
   Each is worked out within a conditional, where 'defined' is, and is defined there, to '#ifdef' and 'defined': those of
   the standards always, as GCC has each in every standard of C and C++, and GCC's own where '__GNUC__' is defined
   ('-compiler-macros'), as a header is read as one of GCC only where that is asked for. A macro of the name of one is
   taken in its place, and '#undef' takes one away, as GCC does.

   A file is sought as '#include' and '#include_next' seek it (Swig_include_found()). What else is asked is answered as
   GCC answers it, from a table which GCC was asked (compiler_queries.h, made by make_compiler_queries.py), by the language
   and the standard which '__cplusplus' and '__STDC_VERSION__' give; a name which the table has not is 0. A macro in what
   an operator is given is expanded, as GCC does; the spelling '__x__' of an attribute or of a feature is 'x', and the
   scope '__gnu__' is 'gnu'. What is not of the form which the operator takes is 0, with warning 202, where GCC has an
   error. '__has_embed' is not known, as '#embed' is not read. */

typedef enum {
  SWIG4ADA_ATTRIBUTE, SWIG4ADA_ATTRIBUTE_GNU, SWIG4ADA_CPP_ATTRIBUTE, SWIG4ADA_CPP_ATTRIBUTE_GNU, SWIG4ADA_C_ATTRIBUTE,
  SWIG4ADA_C_ATTRIBUTE_GNU, SWIG4ADA_BUILTIN, SWIG4ADA_FEATURE, SWIG4ADA_EXTENSION, SWIG4ADA_INCLUDE, SWIG4ADA_INCLUDE_NEXT
} swig4ada_query_kind;     /* Each kind of attribute is followed by that of the scope 'gnu'. */

typedef struct {
  const char *name;
  swig4ada_query_kind kind;
  long c_since;     /* The least '__STDC_VERSION__' from which C gives the answer: 0 for every standard, -1 for none. */
  long c_value;
  long cpp_since;   /* Likewise of '__cplusplus'. */
  long cpp_value;
} swig4ada_query;

#include "compiler_queries.h"

static const struct {
  const char *name;
  swig4ada_query_kind kind;
  int of_gcc;     /* Of GCC alone, where the others are of the standards. */
} swig4ada_query_operators[] = {
  {"__has_include", SWIG4ADA_INCLUDE, 0},
  {"__has_include_next", SWIG4ADA_INCLUDE_NEXT, 0},
  {"__has_cpp_attribute", SWIG4ADA_CPP_ATTRIBUTE, 0},
  {"__has_c_attribute", SWIG4ADA_C_ATTRIBUTE, 0},
  {"__has_attribute", SWIG4ADA_ATTRIBUTE, 1},
  {"__has_builtin", SWIG4ADA_BUILTIN, 1},
  {"__has_feature", SWIG4ADA_FEATURE, 1},
  {"__has_extension", SWIG4ADA_EXTENSION, 1}
};

extern int Swig_include_found(const_String_or_char_ptr name, int sysfile, const_String_or_char_ptr current);

/* The index of the operator which the name is, where there is that operator here; -1 for any other name. */
static int query_operator(const_String_or_char_ptr name) {
  size_t i;
  if (undone_operators && GetFlag(undone_operators, name))
    return -1;
  for (i = 0; i < sizeof(swig4ada_query_operators) / sizeof(swig4ada_query_operators[0]); i++) {
    if (strcmp(Char(name), swig4ada_query_operators[i].name) == 0)
      return !swig4ada_query_operators[i].of_gcc || Getattr(Getattr(cpp, kpp_symbols), "__GNUC__") ? (int)i : -1;
  }
  return -1;
}

static long number_of_the_macro(const char *name) {
  Hash *macro = Getattr(Getattr(cpp, kpp_symbols), name);
  String *value = macro ? Getattr(macro, kpp_value) : 0;
  return value ? strtol(Char(value), 0, 10) : 0;
}

static int compare_query_names(const void *name, const void *entry) {
  return strcmp((const char *)name, ((const swig4ada_query *)entry)->name);
}

/* What the table has GCC answer of the name, in the language and the standard of the text. */
static long answer_of_the_table(swig4ada_query_kind kind, const char *name) {
  size_t count = sizeof(swig4ada_queries) / sizeof(swig4ada_queries[0]);
  int in_cpp = Getattr(Getattr(cpp, kpp_symbols), "__cplusplus") != 0;
  long version = number_of_the_macro(in_cpp ? "__cplusplus" : "__STDC_VERSION__");
  const swig4ada_query *each = (const swig4ada_query *)bsearch(name, swig4ada_queries, count, sizeof(swig4ada_queries[0]), compare_query_names);
  if (!each)
    return 0;
  while (each > swig4ada_queries && strcmp(each[-1].name, name) == 0)
    each--;
  for (; each < swig4ada_queries + count && strcmp(each->name, name) == 0; each++) {
    if (each->kind == kind) {
      long since = in_cpp ? each->cpp_since : each->c_since;
      return since >= 0 && version >= since ? (in_cpp ? each->cpp_value : each->c_value) : 0;
    }
  }
  return 0;
}

/* Reads an identifier into the string, passing over the blanks and the marks of an expansion (characters below a blank)
   around it; 0 where there is none. */
static int read_an_identifier(const char **text, String *into) {
  while (**text && (unsigned char)**text <= ' ')
    (*text)++;
  if (!(isalpha((unsigned char)**text) || **text == '_'))
    return 0;
  while (isalnum((unsigned char)**text) || **text == '_')
    Putc(*(*text)++, into);
  while (**text && (unsigned char)**text <= ' ')
    (*text)++;
  return 1;
}

/* The spelling of a name less the underscores of '__x__'. */
static String *plain_spelling(String *name) {
  const char *text = Char(name);
  int length = Len(name);
  return length > 4 && strncmp(text, "__", 2) == 0 && strcmp(text + length - 2, "__") == 0 ? NewStringWithSize(text + 2, length - 4) : Copy(name);
}

/* swig4ada: the macros by which GCC's C++ library says what it has ('__cpp_lib_optional', '__cpp_lib_ranges', ...;
   2026-12-30; parser-and-preprocessor-4.md, section 46). G++ predefines none of them: each header of the library
   defines those of what it declares, and '<version>' all of them, so that a header asks of one once it has included
   what defines it ('#include <chrono>', '#ifdef __cpp_lib_chrono'). The tool is not given the compiler's own folders,
   so it had none, whatever the standard: with '-compiler-macros' a header took the compiler for one of its standard
   whose library has nothing of it, the fallback which the header then declares was bound, and the wrapper, in which
   G++ reads the other branch, did not compile.

   Where GCC is said to compile the text ('__GNUC__', of '-compiler-macros') and it is of C++, an '#include' of a
   header of that library which the tool does not read defines the macros which G++ has once it has read that header
   alone, at the standard of '__cplusplus', from a table which G++ was asked (library_macros.h, made by
   make_library_macros.py). They are defined where the directive stands and never from the start, as a header which
   asks ahead of its '#include' is answered no by G++ too. One which is defined already is left as it is, and each is
   marked as the tool's own, so that a header's definition takes its place with nothing said. The tool reads the
   header itself where it follows the directive and finds the file. Where it finds a file of the name and does not
   follow the directive, the macros are defined only where that file is of the library (is_in_the_library()): a file
   of the name in another folder is the one which G++ would read, and nothing is known of it. '__has_include' takes a
   header of the table for one which is there, as an '#include' of it now gives what G++'s gives; '__has_include_next'
   is as it was. And '#pragma SWIG included=<new>' says that the wrapper has included a header where the pragma
   stands, in code which the preprocessor is not shown: 'Lib/ada/adahead.swg' says so what every wrapper includes
   ahead of the code of the interface file, as G++ has the macros of that too when it comes to a header there.

   The library's own macros are defined in the same way and at the same places ('__GLIBCXX__', '_GLIBCXX_RELEASE',
   '_GLIBCXX_USE_CXX11_ABI', '_GLIBCXX_VISIBILITY(V)', and the guard of each header, '_GLIBCXX_VECTOR'; 2026-12-30),
   by which a header knows that the library is GCC's, and of which version and configuration: with none of them a
   header took the library for another, or for none (147 headers of this system name one, 44 of them Boost's). Some have
   parameters, which the table has as G++ writes them. The set of a header at a standard has a macro only where G++
   has it there however the wrapper is compiled: in the GNU mode of the standard and with the options which do not
   change the language ('-O2', '-fno-exceptions', '-fsanitize=address', ...; the script names them), so
   '_GLIBCXX_ASSERTIONS', which follows '-O2', is never defined. These macros are those of one build of the library
   (its date, and what its 'configure' found), where those above are of a version: they are defined only where the
   library of the compiler which built the tool is that build (Swig_library_is_that_of_the_table() of
   Modules/main.cxx, by library_stamp.h, which is made with the table). */

typedef struct {
  const char *name;
  const char *parameters;   /* As G++ writes them ('(a,b)'), and null for a macro which has none. */
  const char *texts[6];     /* What it stands for at each standard of C++, from C++98 to C++23, and null where no header defines it. */
} swig4ada_library_macro;

typedef struct {
  const char *name;         /* As an '#include' gives it. */
  short sets[6];            /* The number of the set of its macros, at each standard. */
} swig4ada_library_header;

#include "library_macros.h"

/* The table is of the library of one version of GCC, and the library of another has other macros: a later one more,
   an earlier one less. It is asked only where the compiler of this file is GCC of that version, as the G++ which
   compiles a wrapper on the machine where the tool is built is then of it too (the two are one package). A tool
   which another version builds defines none of these macros, as none did until 2026-12-30, and the table is to be
   made again with that compiler for it to do so. */
#if defined(__GNUC__) && !defined(__clang__) && __GNUC__ == SWIG4ADA_LIBRARY_OF_GCC
#define SWIG4ADA_LIBRARY_IS_KNOWN 1
#else
#define SWIG4ADA_LIBRARY_IS_KNOWN 0
#endif

extern String *Swig_include_place(const_String_or_char_ptr name, int sysfile, const_String_or_char_ptr current);
extern String *Swig_include_place_given(const_String_or_char_ptr name);
extern int Swig_file_is_there(const_String_or_char_ptr path);
extern int Swig_library_is_that_of_the_table(void);     /* Of 'Modules/main.cxx', which is of C++, and so has read the library. */

static int compare_library_names(const void *name, const void *entry) {
  return strcmp((const char *)name, ((const swig4ada_library_header *)entry)->name);
}

/* The standard of C++ of the text, from 0 (C++98) to 5 (C++23), where the library of the compiler is told of: the text
   is of C++, GCC is said to compile it, and the table is of the library of the compiler which built the tool. -1
   otherwise. */
static int standard_of_the_library(void) {
  Hash *symbols = Getattr(cpp, kpp_symbols);
  long version;
  if (!SWIG4ADA_LIBRARY_IS_KNOWN || !Getattr(symbols, "__cplusplus") || !Getattr(symbols, "__GNUC__"))
    return -1;
  version = number_of_the_macro("__cplusplus");
  return version >= 202302L ? 5 : version >= 202002L ? 4 : version >= 201703L ? 3 : version >= 201402L ? 2 : version >= 201103L ? 1 : 0;
}

/* The header of the library which the name is, where the library is told of, and null for any other name. */
static const swig4ada_library_header *header_of_the_library(const_String_or_char_ptr name) {
  if (standard_of_the_library() < 0)
    return 0;
  return (const swig4ada_library_header *)bsearch(Char(name), swig4ada_library_headers, sizeof(swig4ada_library_headers) / sizeof(swig4ada_library_headers[0]),
                                                  sizeof(swig4ada_library_headers[0]), compare_library_names);
}

/* Whether the file which was found by the name is in a folder of GCC's C++ library: the folder in which the name was
   sought holds the file by which such a folder is known, of the library's headers, of those of its target, or of its
   older ones (the three which make_library_macros.py finds the folders of the table by). */
static int is_in_the_library(String *place, const_String_or_char_ptr name) {
  static const char *const markers[] = {"bits/stl_algobase.h", "bits/c++config.h", "backward_warning.h"};
  int kept = Len(place) - Len(name);
  int found = 0;
  size_t i;
  if (kept < 0 || strcmp(Char(place) + kept, Char(name)) != 0)
    return 0;
  for (i = 0; i < sizeof(markers) / sizeof(markers[0]) && !found; i++) {
    String *marker = NewStringWithSize(Char(place), kept);
    Append(marker, markers[i]);
    found = Swig_file_is_there(marker);
    Delete(marker);
  }
  return found;
}

/* Whether the macro is one by which the library says what it has ('__cpp_lib_optional'), which are of a version of
   GCC: any other of the table is the library's own, of one build of it. */
static int says_what_the_library_has(const char *name) {
  return strncmp(name, "__cpp_lib_", 10) == 0;
}

/* Defines each macro which G++ has once it has read the header, at the standard of the text, and which is not defined:
   one of the library's own only where the library is the build which the table is of. */
static void define_the_macros_of(const swig4ada_library_header *header) {
  static int is_the_build = -1;
  int standard = standard_of_the_library();
  const char *set = swig4ada_library_sets[header->sets[standard]];
  Hash *symbols = Getattr(cpp, kpp_symbols);
  size_t digit;
  if (is_the_build < 0)
    is_the_build = Swig_library_is_that_of_the_table();
  for (digit = 0; set[digit]; digit++) {
    int four = set[digit] <= '9' ? set[digit] - '0' : set[digit] - 'a' + 10;
    int bit;
    for (bit = 0; bit < 4; bit++) {
      const swig4ada_library_macro *macro = swig4ada_library_macros + digit * 4 + bit;
      if ((four & (1 << bit)) && macro->texts[standard] && (is_the_build || says_what_the_library_has(macro->name)) && !Getattr(symbols, macro->name)) {
        String *definition = NewStringf("%s%s %s", macro->name, macro->parameters ? macro->parameters : "", macro->texts[standard]);
        Hash *defined = Preprocessor_define(definition, 0);
        if (defined)
          Setattr(defined, "ada:platform", "1");
        Delete(definition);
      }
    }
  }
}

/* The name of an '#include' which is not followed, a new string, read with nothing said and nothing replaced: one
   which is written out ('<optional>', "optional"), or which is the whole value of a macro with no parameters
   ('#define HEADER <optional>', '#include HEADER'). Null for any other, of which nothing is defined: get_filename()
   replaces the macros of the text, and a call which is not well formed is then an error, where an '#include' which
   is passed over has always said nothing. */
static String *name_of_an_include(String *value, int *sysfile) {
  const char *text = Char(value);
  const char *end;
  while (*text == ' ' || *text == '\t')
    text++;
  if (*text != '"' && *text != '<') {
    const char *after = text;
    String *word;
    Hash *macro;
    String *its_value;
    while (isalnum((unsigned char)*after) || *after == '_')
      after++;
    end = after;
    while (*after == ' ' || *after == '\t' || *after == '\n' || *after == '\r')
      after++;
    if (end == text || *after)
      return 0;
    word = NewStringWithSize(text, (int)(end - text));
    macro = Getattr(Getattr(cpp, kpp_symbols), word);
    Delete(word);
    its_value = macro && !Getattr(macro, kpp_args) ? Getattr(macro, kpp_value) : 0;
    if (!its_value)
      return 0;
    text = Char(its_value);
    while (*text == ' ' || *text == '\t')
      text++;
    if (*text != '"' && *text != '<')
      return 0;
  }
  *sysfile = *text == '<';
  end = strchr(text + 1, *text == '<' ? '>' : '"');
  return end && end > text + 1 ? NewStringWithSize(text + 1, (int)(end - text - 1)) : 0;
}

/* An '#include' of the name stands here, in text which is read: where the name is of a header of the library which
   the tool does not read, its macros are defined. 'followed' says that the tool reads the file where it finds one.
   The file of a name in angle brackets is sought as a compiler seeks it, in the folders which the tool is given
   alone: one which the core finds only beside a file which is being read is not what G++ reads for the directive,
   which is the header of its library. */
static void the_library_is_included(String *name, int sysfile, const_String_or_char_ptr next_of, int followed) {
  const swig4ada_library_header *header = header_of_the_library(name);
  String *place;
  if (!header)
    return;
  place = sysfile && !next_of ? Swig_include_place_given(name) : Swig_include_place(name, sysfile, next_of);
  if (!place || (!followed && is_in_the_library(place, name)))
    define_the_macros_of(header);
  Delete(place);
}

/* What the operator gives for what its brackets hold, read from the text which follows its name, as the text of a number.
   Null, with the text as it was, where no bracket follows. */
static String *query_answer(int op, String *name, String *s) {
  swig4ada_query_kind kind = swig4ada_query_operators[op].kind;
  List *args = find_args(s, 0, name);
  String *operand;
  long answer = 0;
  int taken = 1;
  int i;

  if (!args)
    return 0;
  operand = NewStringEmpty();
  for (i = 0; i < Len(args); i++) {
    if (i)
      Putc(',', operand);
    Append(operand, Getitem(args, i));
  }
  Seek(operand, 0, SEEK_SET);
  if (kind == SWIG4ADA_INCLUDE || kind == SWIG4ADA_INCLUDE_NEXT) {
    int sysfile = 0;
    String *file = Len(operand) ? get_filename(operand, &sysfile) : 0;
    taken = file && Len(file);
    if (taken)
      answer = Swig_include_found(file, sysfile, kind == SWIG4ADA_INCLUDE_NEXT ? Getfile(s) : 0);
    if (taken && !answer && kind == SWIG4ADA_INCLUDE && header_of_the_library(file))     /* The compiler has it, in a folder of its own. */
      answer = 1;
    Delete(file);
  } else {
    String *expanded = Preprocessor_replace(operand, NULL);
    String *first = NewStringEmpty();
    String *second = NewStringEmpty();
    const char *text = Char(expanded);
    taken = read_an_identifier(&text, first);
    if (taken && text[0] == ':' && text[1] == ':') {
      text += 2;
      taken = read_an_identifier(&text, second);
    }
    taken = taken && !*text && (!Len(second) || kind <= SWIG4ADA_C_ATTRIBUTE_GNU);
    if (taken) {
      String *scope = Len(second) ? plain_spelling(first) : 0;
      String *plain = kind == SWIG4ADA_BUILTIN ? Copy(Len(second) ? second : first) : plain_spelling(Len(second) ? second : first);
      if (!scope || Equal(scope, "gnu"))
        answer = answer_of_the_table((swig4ada_query_kind)(kind + (scope ? 1 : 0)), Char(plain));
      Delete(scope);
      Delete(plain);
    }
    Delete(first);
    Delete(second);
    Delete(expanded);
  }
  if (!taken)
    Swig_warning(WARN_PP_EVALUATION, Getfile(s), Getline(s), "'%s' is not given what it takes ('%s'), and is 0.\n", name, operand);
  Delete(operand);
  Delete(args);
  return NewStringf("%ld", answer);
}

static String *get_options(String *str) {
  int c;
  c = Getc(str);
  if (c == '(') {
    String *opt;
    int level = 1;
    opt = NewString("(");
    while (((c = Getc(str)) != EOF)) {
      Putc(c, opt);
      switch (c) {
      case ')':
        level--;
        if (!level)
          return opt;
        break;
      case '(':
        level++;
        break;
      case '"':
        /* Skip over quoted strings */
        while (1) {
          c = Getc(str);
          if (c == EOF)
            goto bad;
          Putc(c, opt);
          if (c == '"')
            break;
          if (c == '\\') {
            c = Getc(str);
            if (c == EOF)
              goto bad;
            Putc(c, opt);
          }
        }
        break;
      }
    }
bad:
    Delete(opt);
    return 0;
  } else {
    Ungetc(c, str);
    return 0;
  }
}

/* -----------------------------------------------------------------------------
 * swig4ada: the arguments of a macro are put in all at once.
 *
 * Upstream replaces the parameters one after another, each in the text which the arguments before it are in by then, so
 * that a parameter is replaced within an earlier argument: with '#define F(a, b) ((a) + (b))', 'F (b, 1)' was '((1) +
 * (1))', with nothing said. Now each parameter is replaced by a mark, which holds the place of its argument among
 * those which are put in ('mark_for'), and the marks are filled once there is one for every parameter ('fill_marks').
 *
 * A parameter which stands within a string or a character constant is not replaced, as C has it ('put_marks'). It is in
 * a macro which C has not, being made by '%define' or of a name which begins with a '%' ('#define %adaenum(approach)
 * %feature ("ada:enum", "approach")'): SWIG's library counts on it.
 * ----------------------------------------------------------------------------- */

static String *mark_for(List *inserted, String *argument) {
  String *text = Copy(argument);
  Append(inserted, text);
  Delete(text);
  return NewStringf("\016%d\017", Len(inserted) - 1);
}

static void put_marks(String *ns, String *name, String *mark) {
  String *out = NewStringEmpty();
  char *start = Char(ns);
  char *c = start;
  int len = Len(name);
  while (*c) {
    char *end = c + 1;     /* Of what is passed over as it is. */
    if (*c == '\"' || (*c == '\'' && !is_digit_separator(start, c, c[1]))) {
      char *q = (*c == '\"' && begins_a_raw_string(start, c)) ? raw_string_end(c + 1) : 0;
      if (!q) {
        q = c + 1;
        while (*q && *q != *c)
          q += (*q == '\\' && q[1]) ? 2 : 1;
      }
      if (*q)
        end = q + 1;       /* One which is not closed is a character as any other. */
    } else if (*c == '/' && c[1] == '*') {
      end = strstr(c + 2, "*/");
      end = end ? end + 2 : c + strlen(c);
    } else if (isidchar((unsigned char)*c)) {
      while (isidchar((unsigned char)*end))
        end++;
      if (end - c == len && strncmp(c, Char(name), len) == 0) {
        Append(out, mark);
        c = end;
        continue;
      }
    }
    Write(out, c, (int)(end - c));
    c = end;
  }
  Clear(ns);
  Append(ns, out);
  Delete(out);
}

static String *fill_marks(String *s, List *inserted) {
  String *out = NewStringEmpty();
  char *c = Char(s);
  copy_location(s, out);
  while (*c) {
    if (*c == '\016') {
      Append(out, Getitem(inserted, (int)strtol(c + 1, &c, 10)));
      c++;
    } else {
      Putc(*c++, out);
    }
  }
  return out;
}

/* swig4ada: see 'call_the_macro_at_the_end'. */
#define NOT_A_MACRO '\020'

static void take_the_marks_off(String *s) {
  if (s && strchr(Char(s), NOT_A_MACRO))
    Replaceall(s, "\020", "");
}

/* swig4ada: the argument of a macro which '##' joins to another word, in the place of 'place' (where it stands among the marks of
   '##'). The word which is made is a new one, as C has it, and is a macro where one has its name, whether or not what it is made of
   may be one: the mark is taken off the first word of the argument where that is joined, and off the last where that is. (Boost's
   'BOOST_PP_REPEAT', within another, asks by 'CHECK_ ## REPEAT_1 (...)' whether REPEAT_1 is in use, and was told nothing.) */
static void put_what_is_joined(String *ns, List *inserted, String *arg, const char *place, int first, int last) {
  String *text, *mark, *joined;
  char *c;
  if (!strstr(Char(ns), place))
    return;
  text = Copy(arg);
  c = Char(text);
  if (first) {
    char *end = c;
    while (isspace((unsigned char)*end))
      end++;
    while (isidchar((unsigned char)*end))
      end++;
    if (*end == NOT_A_MACRO)
      Delitem(text, (int)(end - c));
  }
  if (last) {
    char *end;
    c = Char(text);
    end = c + Len(text);
    while (end > c && isspace((unsigned char)end[-1]))
      end--;
    if (end > c && end[-1] == NOT_A_MACRO)
      Delitem(text, (int)(end - 1 - c));
  }
  mark = mark_for(inserted, text);
  joined = NewStringf("%s%s%s", first ? "\002" : "", mark, last ? "\002" : "");
  Replace(ns, place, joined, DOH_REPLACE_ANY);
  Delete(joined);
  Delete(mark);
  Delete(text);
}

/* swig4ada: how many line ends are to follow the expansion 'e' of a macro of C, whose arguments went on for 'lines' lines, so that
   the lines which follow keep their numbers. The expansion holds those which stood within an argument, as often as the macro
   has the argument: where they are too many they are made blanks. A macro within another makes up none, as the outermost counts
   each line. (Upstream gives each call all the lines again, at each level, and leaves those of the argument too: a warning after
   'Q (int\n a;)' named the line after its own, and the calls by which Boost's preprocessor goes through a sequence, each
   within another, doubled the lines at each level, so that one of twenty elements on lines of their own never ended.) */
static int lines_to_make_up(String *e, int lines) {
  char *c;
  int held = 0;
  if (c_macro_level > 0)
    return 0;
  if (lines == 0 || !e || strstr(Char(e), "/*@SWIG"))     /* One of SWIG's macros says the lines itself. */
    return lines;
  for (c = Char(e); *c; c++)
    held += *c == '\n';
  if (held <= lines)
    return lines - held;
  held = 0;
  for (c = Char(e); *c; c++) {
    if (*c == '"' || *c == '\'') {
      char *end = *c == '"' && begins_a_raw_string(Char(e), c) ? raw_string_end(c + 1) : 0;
      char quote = *c;
      if (!end)
        for (end = c + 1; *end && *end != quote; end++)
          if (*end == '\\' && end[1])
            end++;
      for (; *c && c < end; c++)
        held += *c == '\n';
      if (!*c)
        break;
    } else if (*c == '\n')
      *c = ' ';
  }
  return held < lines ? lines - held : 0;
}

/* swig4ada: the text of an argument which '#' makes a string: what stands between two tokens is one blank there, a line end or not.
   (Upstream keeps a line end, and the string which was made of 'STR (a\n b)' was two lines long.) */
static String *on_one_line(String *arg) {
  String *text = NewStringEmpty();
  String *literal = NewStringEmpty();
  Seek(arg, 0, SEEK_SET);
  for (;;) {
    int c = Getc(arg);
    if (c == EOF)
      break;
    if (isspace(c)) {
      while ((c = Getc(arg)) != EOF && isspace(c)) {
      }
      Putc(' ', text);
      if (c == EOF)
        break;
    }
    if (c == '"' || (c == '\'' && !ends_in_a_digit_separator(text, arg))) {
      /* A quote and a backslash of a literal have a backslash ahead of each ('STR ("a")' is '"\"a\""'), which upstream leaves out. */
      char *each;
      Clear(literal);
      Putc(c, literal);
      skip_tochar(arg, c, literal);
      for (each = Char(literal); *each; each++) {
        if (*each == '"' || *each == '\\')
          Putc('\\', text);
        Putc(*each, text);
      }
    } else
      Putc(c, text);
  }
  Delete(literal);
  return text;
}

/* -----------------------------------------------------------------------------
 * expand_macro()
 *
 * Perform macro expansion and return a new string.  Returns NULL if some sort
 * of error occurred.
 * name - name of the macro
 * args - arguments passed to the macro
 * line_file - global context, used for line/file name when reporting errors
 * ----------------------------------------------------------------------------- */

static String *expand_macro(String *name, List *args, String *line_file) {
  int of_c;     /* swig4ada: the macro is none of SWIG's. */
  String *ns;
  DOH *symbols, *macro, *margs, *mvalue, *temp, *tempa, *e;
  int i, l;
  int isvarargs = 0;
  List *inserted;
  String *filled;

  symbols = Getattr(cpp, kpp_symbols);
  if (!symbols)
    return 0;

  /* See if the name is actually defined */
  macro = Getattr(symbols, name);
  if (!macro)
    return 0;

  if (macro_level == 0) {
    /* Store the start of the macro should the macro contain __LINE__ and __FILE__ for expansion */
    macro_start_line = Getline(args ? args : line_file);
    macro_start_file = Getfile(args ? args : line_file);
  }
  macro_level++;

  if (Getattr(macro, kpp_expanded)) {
    ns = NewStringEmpty();
    Append(ns, name);
    Putc(NOT_A_MACRO, ns);     /* swig4ada */
    if (args) {
      int lenargs = Len(args);
      if (lenargs)
        Putc('(', ns);
      for (i = 0; i < lenargs; i++) {
        Append(ns, Getitem(args, i));
        if (i < (lenargs - 1))
          Putc(',', ns);
      }
      if (i)
        Putc(')', ns);
    }
    macro_level--;
    return ns;
  }

  /* Get macro arguments and value */
  mvalue = Getattr(macro, kpp_value);
  assert(mvalue);
  margs = Getattr(macro, kpp_args);

  if (args && Getattr(macro, kpp_varargs)) {
    isvarargs = 1;
    /* Variable length argument macro.  We need to collect all of the extra arguments into a single argument */
    if (Len(args) >= (Len(margs) - 1)) {
      int i;
      int vi, na;
      String *vararg = NewStringEmpty();
      vi = Len(margs) - 1;
      na = Len(args);
      for (i = vi; i < na; i++) {
        Append(vararg, Getitem(args, i));
        if ((i + 1) < na) {
          Append(vararg, ",");
        }
      }
      /* Remove arguments */
      for (i = vi; i < na; i++) {
        Delitem(args, vi);
      }
      Append(args, vararg);
      Delete(vararg);
    }
  }

  if (args && margs && Len(margs) == 0 && Len(args) == 1 && Len(Getitem(args, 0)) == 0) {
    /* FOO() can invoke a macro defined as FOO(X) as well as one defined FOO().
     *
     * Handle this by removing the only argument if it's empty and the macro
     * expects no arguments.
     *
     * We don't need to worry about varargs here - a varargs macro will always have
     * Len(margs) >= 1, since the varargs are put in the final macro argument.
     */
    Delitem(args, 0);
  }

  /* If there are arguments, see if they match what we were given */
  if (args && (!margs || Len(margs) != Len(args))) {
    if (margs && Len(margs) > (1 + isvarargs))
      Swig_error(macro_start_file, macro_start_line, "Macro '%s' expects %d arguments\n", name, Len(margs) - isvarargs);
    else if (margs && Len(margs) == (1 + isvarargs))
      Swig_error(macro_start_file, macro_start_line, "Macro '%s' expects 1 argument\n", name);
    else
      Swig_error(macro_start_file, macro_start_line, "Macro '%s' expects no arguments\n", name);
    macro_level--;
    return 0;
  }

  /* If the macro expects arguments, but none were supplied, we leave it in place */
  if (!args && margs) {
    macro_level--;
    return NewString(name);
  }

  /* Copy the macro value */
  ns = Copy(mvalue);
  copy_location(mvalue, ns);

  /* Tag the macro as being expanded.   This is to avoid recursion in
     macro expansion */

  temp = NewStringEmpty();
  tempa = NewStringEmpty();
  inserted = NewList();     /* swig4ada: see 'mark_for'. */
  of_c = !Getattr(macro, kpp_swigmacro) && *Char(name) != '%';     /* swig4ada */
  if (args && margs) {
    l = Len(margs);
    for (i = 0; i < l; i++) {
      DOH *arg, *aname;
      String *reparg, *mark;
      arg = Getitem(args, i); /* Get an argument value */
      c_macro_level += of_c;     /* swig4ada */
      reparg = Preprocessor_replace(arg, NULL);
      c_macro_level -= of_c;
      aname = Getitem(margs, i); /* Get macro argument name */
      if (strchr(Char(ns), '\001')) {
        /* Try to replace a quoted version of the argument */
        Clear(temp);
        Clear(tempa);
        Printf(temp, "\001%s", aname);
        {
          String *text = of_c ? on_one_line(arg) : Copy(arg);     /* swig4ada */
          Printf(tempa, "\"%s\"", text);
          Delete(text);
        }
        mark = mark_for(inserted, tempa);
        Replace(ns, temp, mark, DOH_REPLACE_ID_END);
        Delete(mark);
      }
      if (isvarargs && i == l - 1) {
        char *s = Char(ns);
        char *a = s;
        while ((a = strchr(a, '\006')) != NULL) {
          *a = ' ';
          while (isspace((unsigned char)*++a)) {
          }
          if (*a == '(') {
            char *e = a;
            int depth = 1;
            while (*++e) {
              if (*e == ')') {
                if (--depth == 0)
                  break;
              } else if (*e == '(') {
                ++depth;
              }
            }
            if (*e) {
              if (Len(arg) == 0) {
                // Empty varargs so replace ( and ) and everything between with
                // spaces.
                memset(a, ' ', e - a + 1);
              } else {
                // Non-empty varargs so replace ( and ) with spaces.
                *a = ' ';
                *e = ' ';
              }
            }
            a = e + 1;
          }
        }
      }

      if (strchr(Char(ns), '\002')) {
        /* Look for concatenation tokens */
        Clear(temp);
        Clear(tempa);
        Printf(temp, "\002%s", aname);
        Append(tempa, "\002\003");
        Replace(ns, temp, tempa, DOH_REPLACE_ID_END);
        if (isvarargs && i == l - 1 && Len(arg) == 0) {
          // ## followed by a zero length varargs macro argument - if preceded
          // by a comma (possibly with whitespace in between) we nuke the
          // comma.
          char *s = Char(ns);
          char *a = s + 1;
          while ((a = strstr(a, "\002\003")) != NULL) {
            char *t = a;
            while (--t >= s) {
              if (!isspace((unsigned char)*t)) {
                if (*t == ',')
                  *t = ' ';
                break;
              }
            }
            // Advance 3 since we're only interested in \002\003 when it could
            // be preceded by a comma.
            a += 3;
          }
        }

        Clear(temp);
        Clear(tempa);
        Printf(temp, "%s\002", aname);
        Append(tempa, "\003\002");
        Replace(ns, temp, tempa, DOH_REPLACE_ID_BEGIN);
      }

      /* Non-standard macro expansion.   The value `x` is replaced by a quoted
         version of the argument except that if the argument is already quoted
         nothing happens */

      if (strchr(Char(ns), '`')) {
        String *rep;
        char *c;
        Clear(temp);
        Printf(temp, "`%s`", aname);
        c = Char(arg);
        if (*c == '"') {
          rep = arg;
        } else {
          Clear(tempa);
          Printf(tempa, "\"%s\"", arg);
          rep = tempa;
        }
        mark = mark_for(inserted, rep);
        Replace(ns, temp, mark, DOH_REPLACE_ANY);
        Delete(mark);
      }

      /* Non-standard mangle expansions.
         The #@Name is replaced by mangle_arg(Name). */
      if (strchr(Char(ns), '\004')) {
        String *marg = Swig_name_mangle_string(arg);
        Clear(temp);
        Printf(temp, "\004%s", aname);
        mark = mark_for(inserted, marg);
        Replace(ns, temp, mark, DOH_REPLACE_ID_END);
        Delete(mark);
        Delete(marg);
      }
      if (strchr(Char(ns), '\005')) {
        String *marg = Swig_name_mangle_string(arg);
        Clear(temp);
        Clear(tempa);
        Printf(temp, "\005%s", aname);
        Printf(tempa, "\"%s\"", marg);
        mark = mark_for(inserted, tempa);
        Replace(ns, temp, mark, DOH_REPLACE_ID_END);
        Delete(mark);
        Delete(marg);
      }

      /*      Replace(ns, aname, arg, DOH_REPLACE_ID); */
      mark = mark_for(inserted, reparg);
      if (Getattr(macro, kpp_swigmacro) || *Char(name) == '%')
        Replace(ns, aname, mark, DOH_REPLACE_ID); /* Replace expanded args */
      else
        put_marks(ns, aname, mark);
      Delete(mark);
      if (strchr(Char(arg), NOT_A_MACRO) && strchr(Char(ns), '\003')) {     /* swig4ada */
        put_what_is_joined(ns, inserted, arg, "\002\003\002", 1, 1);
        put_what_is_joined(ns, inserted, arg, "\002\003", 1, 0);
        put_what_is_joined(ns, inserted, arg, "\003\002", 0, 1);
      }
      mark = mark_for(inserted, arg);
      Replace(ns, "\003", mark, DOH_REPLACE_ANY);  /* Replace unexpanded arg */
      Delete(mark);
      Delete(reparg);
    }
  }
  Replace(ns, "\002", "", DOH_REPLACE_ANY);   /* Get rid of concatenation tokens */
  Replace(ns, "\001", "#", DOH_REPLACE_ANY);  /* Put # back (non-standard C) */
  Replace(ns, "\004", "#@", DOH_REPLACE_ANY); /* Put # back (non-standard C) */

  filled = fill_marks(ns, inserted);     /* swig4ada */
  Delete(ns);
  Delete(inserted);
  ns = filled;

  /* Expand this macro even further */
  Setattr(macro, kpp_expanded, "1");

  c_macro_level += of_c;     /* swig4ada */
  e = Preprocessor_replace(ns, line_file);
  c_macro_level -= of_c;

  Delattr(macro, kpp_expanded);
  Delete(ns);

  if (Getattr(macro, kpp_swigmacro)) {
    String *g;
    String *f = NewStringEmpty();
    take_the_marks_off(e);     /* swig4ada */
    Seek(e, 0, SEEK_SET);
    copy_location(macro, e);
    {
      int level = c_macro_level;     /* swig4ada: what it makes is a text of its own. */
      c_macro_level = 0;
      g = Preprocessor_parse(e);
      c_macro_level = level;
    }

#if 0
    /* Drop the macro in place, but with a marker around it */
    Printf(f, "/*@%s,%d,%s@*/%s/*@@*/", Getfile(macro), Getline(macro), name, g);
#else
    /* Use simplified around markers to properly count lines in cscanner.c */
    if (strchr(Char(g), '\n')) {
      Printf(f, "/*@SWIG:%s,%d,%s@*/%s/*@SWIG@*/", Getfile(macro), Getline(macro), name, g);
#if 0
      Printf(f, "/*@SWIG:%s@*/%s/*@SWIG@*/", name, g);
#endif
    } else {
      Append(f, g);
    }
#endif

    Delete(g);
    Delete(e);
    e = f;
  }
  macro_level--;
  Delete(temp);
  Delete(tempa);
  return e;
}

/* -----------------------------------------------------------------------------
 * swig4ada: a macro whose expansion ends in the name of a macro with parameters is a call of that, where what follows it
 * is the arguments ('#define PICK XID (NODE)', 'PICK (x)', where 'XID (NODE)' is 'NODE').
 *
 * Upstream seeks the arguments only where the name is the last word of a macro's own text, and leaves it where another
 * macro gives it. 'e' is the expansion of the macro 'name', which was met in 's', of which the rest is what follows.
 * What 'e' is then is returned. 'lines' counts those which the arguments go on for, which the caller makes up.
 *
 * The lines which the arguments of a macro within 'e' went on for have been made up at its end, so the blanks and the
 * lines after the name are passed over, and stand after what the call gives ('IIF (ONE (s\n), X) (p)' gives 'X\n').
 *
 * The name of a macro which is met within its own expansion is not that macro, then or later, as C has it: it is given
 * the mark NOT_A_MACRO, which is taken off once the outermost macro is expanded. (Upstream expands it again where it is
 * in the argument of another macro: with '#define A (1 + A)', 'XID (A)' was '(1 + (1 + A))'.)
 * ----------------------------------------------------------------------------- */

static char *call_which_is_open(String *text) {     /* The name of the outermost call of a macro of C which 'text' does not close, or null. */
  char *open[64];
  char *start = Char(text);
  char *c;
  int count = 0;
  int i;
  for (c = start; *c; c++) {
    if (*c == '"' || (*c == '\'' && !is_digit_separator(start, c, c[1]))) {
      char quote = *c;
      for (c++; *c && *c != quote; c++)
        if (*c == '\\' && c[1])
          c++;
      if (!*c)
        break;
    } else if (*c == '(') {
      if (count < 64)
        open[count] = c;
      count++;
    } else if (*c == ')' && count > 0) {
      count--;
    }
  }
  for (i = 0; i < count && i < 64; i++) {
    char *end = open[i];
    char *begin;
    String *name;
    Hash *m;
    while (end > start && isspace((unsigned char)end[-1]))
      end--;
    for (begin = end; begin > start && isidchar((unsigned char)begin[-1]); begin--)
      ;
    if (begin == end)
      continue;
    name = NewStringWithSize(begin, (int)(end - begin));
    m = Getattr(Getattr(cpp, kpp_symbols), name);
    Delete(name);
    if (m && Getattr(m, kpp_args) && !Getattr(m, kpp_expanded) && !Getattr(m, kpp_swigmacro))
      return begin;
  }
  return 0;
}

/* The same of a macro whose expansion begins a call which it does not end: '#define OPEN f (', 'OPEN 3)' (Boost's 'BOOST_MPL_PP_IS_SEQ'
   tells by one whether its argument is in brackets). The arguments are what stands after the bracket, and what follows the macro. */
static String *call_the_macro_which_is_open(String *e, DOH *s, int *lines) {
  char *c;
  while (e && strchr(Char(e), '(') && (c = call_which_is_open(e))) {
    int at = (int)(c - Char(e));
    int line = Getline(s);
    int held, passed;
    String *name, *text, *called;
    List *args;
    while (isidchar((unsigned char)*c))
      c++;
    name = NewStringWithSize(Char(e) + at, (int)(c - Char(e)) - at);
    text = NewString(c);
    held = Len(text);
    Append(text, Char(s) + Tell(s));
    copy_location(s, text);
    Seek(text, 0, SEEK_SET);
    args = find_args(text, 1, name);
    if (!args) {
      Delete(text);
      Delete(name);
      break;
    }
    for (passed = (int)Tell(text) - held; passed > 0; passed--)
      (void)Getc(s);
    *lines += Getline(s) - line;
    called = expand_macro(name, args, s);
    Delslice(e, at, DOH_END);
    if (called)
      Append(e, called);
    Delete(called);
    Delete(args);
    Delete(text);
    Delete(name);
  }
  return e;
}

static String *call_the_macro_at_the_end(String *e, String *name, DOH *s, int *lines) {
  Hash *symbols = Getattr(cpp, kpp_symbols);
  Hash *m = Getattr(symbols, name);
  /* A macro of SWIG's own ('%define') whose expansion is of several lines is a text of its own, which 'expand_macro' marks
     so for the scanner (by a comment which begins '@SWIG:'), and what follows it is no part of a call within it. One of a line is as a
     '#define' is ('%define ATTR ATTR_FN %enddef', 'ATTR (f, 1)'), since 2026-12-23: until then it was not called with the
     arguments which follow it, as upstream does not call it. */
  if (m && Getattr(m, kpp_swigmacro) && strchr(Char(e), '\n'))
    return e;
  e = call_the_macro_which_is_open(e, s, lines);
  while (e && Len(e)) {
    char *start = Char(e);
    char *c = start + Len(e);
    char *end;
    String *last, *called, *blanks;
    List *args;
    int line = Getline(s);
    while (c > start && isspace((unsigned char)c[-1]))
      c--;
    end = c;
    while (c > start && isidchar((unsigned char)c[-1]))
      c--;
    if (c == end || !isidentifier((unsigned char)*c))
      break;
    last = NewStringWithSize(c, (int)(end - c));
    m = Getattr(symbols, last);
    if (!m && expand_defined_operator && query_operator(last) >= 0) {
      /* swig4ada: an operator which asks the compiler what it has, whose brackets follow ('#define HAS __has_include',
         of googletest, and 'HAS (<version>)'), as GCC takes it. */
      String *answer = query_answer(query_operator(last), last, s);
      if (answer) {
        *lines += Getline(s) - line;
        blanks = NewString(end);
        Delslice(e, (int)(c - start), DOH_END);
        Append(e, answer);
        Append(e, blanks);
        Delete(blanks);
        Delete(answer);
      }
      Delete(last);
      break;
    }
    if (!m || !Getattr(m, kpp_args) || Getattr(m, kpp_expanded) || Getattr(m, kpp_swigmacro) || !(args = find_args(s, 1, last))) {
      Delete(last);
      break;
    }
    *lines += Getline(s) - line;
    blanks = NewString(end);
    called = expand_macro(last, args, s);
    Delslice(e, (int)(c - start), DOH_END);
    if (called)
      Append(e, called);
    Append(e, blanks);
    Delete(blanks);
    Delete(called);
    Delete(last);
    Delete(args);
  }
  return e;
}

/* -----------------------------------------------------------------------------
 * DOH *Preprocessor_replace(DOH *s, DOH *line_file)
 *
 * Performs a macro substitution on a string s.  Returns a new string with
 * substitutions applied.   This function works by walking down s and looking
 * for identifiers.   When found, a check is made to see if they are macros
 * which are then expanded.
 * ----------------------------------------------------------------------------- */

/* #define SWIG_PUT_BUFF  */

static DOH *Preprocessor_replace(DOH *s, DOH *line_file) {
  DOH *ns, *symbols, *m;
  int c, i, state = 0;
  int number_last = 0, number_length = 0, number_is_hex = 0;	/* swig4ada: of the number which is being read (state 5) */
  String *id = NewStringEmpty();
  int query = -1;	/* swig4ada: the operator which asks the compiler what it has, of the identifier (query_operator()) */
  String *answer = 0;

  assert(cpp);
  symbols = Getattr(cpp, kpp_symbols);

  ns = NewStringEmpty();
  copy_location(s, ns);
  Seek(s, 0, SEEK_SET);

  /* Try to locate identifiers in s and replace them with macro replacements */
  while ((c = Getc(s)) != EOF) {
    switch (state) {
    case 0:
      if (isidentifier(c)) {
        Clear(id);
        Putc(c, id);
        state = 4;
      } else if (c == '%') {
        Clear(id);
        Putc(c, id);
        state = 2;
      } else if (c == '#') {
        Clear(id);
        Putc(c, id);
        state = 4;
      } else if (c == '\"') {
        Putc(c, ns);
        skip_tochar(s, '\"', ns);
      } else if (c == '\'') {
        Putc(c, ns);
        skip_tochar(s, '\'', ns);
      } else if (c == '/') {
        Putc(c, ns);
        state = 10;
      } else if (c == '\\') {
        Putc(c, ns);
        c = Getc(s);
        if (c == '\n') {
          Putc(c, ns);
        } else {
          Ungetc(c, s);
        }
      } else if (c == '\n') {
        Putc(c, ns);
        expand_defined_operator = 0;
      } else if (isdigit(c)) {
        /* swig4ada: a number is one token, with whatever letters it holds (the mark of its base, its exponent, its
           suffix), and none of them is a name which a macro may stand for. Upstream takes the letters after the
           digits for an identifier, so that '#define UL 42UL' is 4242UL, and after '#define E 2' the number 1E5
           is 125: a number which holds the name of a macro is given that macro within it. */
        Putc(c, ns);
        number_last = c;
        number_length = 1;
        number_is_hex = 0;
        state = 5;
      } else {
        Putc(c, ns);
      }
      break;
    case 5:
      /* swig4ada: in a number. A sign is of it after the mark of an exponent: 'e' of a decimal number, 'p' of a
         hexadecimal one. A single quote which a letter or a digit follows is a separator of its digits (1'000). */
      if (c == '\'') {
        int next = Getc(s);
        if (next != EOF)
          Ungetc(next, s);
        if (next != EOF && isalnum(next)) {
          Putc(c, ns);
          number_last = c;
          number_length++;
          break;
        }
      }
      if (isidchar(c) || (c == '.')
          || (((c == '+') || (c == '-'))
              && (number_is_hex ? ((number_last == 'p') || (number_last == 'P'))
                                : ((number_last == 'e') || (number_last == 'E'))))) {
        if ((number_length == 1) && (number_last == '0') && ((c == 'x') || (c == 'X')))
          number_is_hex = 1;
        Putc(c, ns);
        number_last = c;
        number_length++;
      } else {
        Ungetc(c, s);
        state = 0;
      }
      break;
    case 2:
      /* Found '%#' */
      if (c == '#') {
        Putc(c, id);
        state = 4;
      } else {
        Ungetc(c, s);
        state = 4;
      }
      break;
    case 4: /* An identifier */
      if (isidchar(c)) {
        Putc(c, id);
        state = 4;
      } else {
        /* We found the end of a valid identifier */
        if (c == NOT_A_MACRO) {     /* swig4ada */
          Append(ns, id);
          Putc(c, ns);
          state = 0;
          break;
        }
        Ungetc(c, s);
        /* See if this is the special "defined" operator */
        if (Equal(kpp_defined, id)) {
          if (expand_defined_operator) {
            int lenargs = 0;
            DOH *args = 0;
            /* See whether or not a parenthesis has been used */
            skip_whitespace(s, 0);
            c = Getc(s);
            if (c == '(') {
              Ungetc(c, s);
              args = find_args(s, 0, kpp_defined);
            } else if (isidchar(c)) {
              DOH *arg = NewStringEmpty();
              args = NewList();
              Putc(c, arg);
              while (((c = Getc(s)) != EOF)) {
                if (!isidchar(c)) {
                  Ungetc(c, s);
                  break;
                }
                Putc(c, arg);
              }
              if (Len(arg))
                Append(args, arg);
              Delete(arg);
            } else {
              Seek(s, -1, SEEK_CUR);
            }
            lenargs = Len(args);
            if ((!args) || (!lenargs)) {
              /* This is not a defined() operator. */
              Append(ns, id);
              state = 0;
              break;
            }
            for (i = 0; i < lenargs; i++) {
              DOH *o = Getitem(args, i);
              if (!Getattr(symbols, o) && query_operator(o) < 0) {     /* swig4ada */
                break;
              }
            }
            if (i < lenargs)
              Putc('0', ns);
            else
              Putc('1', ns);
            Delete(args);
          } else {
            Append(ns, id);
          }
          state = 0;
          break;
        } else if (Equal(kpp_LINE, id)) {
          Printf(ns, "%d", macro_level > 0 ? macro_start_line : Getline(s));
          state = 0;
          break;
        } else if (Equal(kpp_FILE, id)) {
          String *fn = Copy(macro_level > 0 ? macro_start_file : Getfile(s));
          Replaceall(fn, "\\", "\\\\");
          Printf(ns, "\"%s\"", fn);
          Delete(fn);
          state = 0;
          break;
        } else if (Equal(kpp_hash_if, id) || Equal(kpp_hash_elif, id)) {
          expand_defined_operator = 1;
          Append(ns, id);
        } else if (Equal("#ifdef", id) || Equal("#ifndef", id)) {
          /* Evaluate the defined-ness check and substitute `#if 0` or `#if 1`. */
          int allow = 0;
          skip_whitespace(s, 0);
          c = Getc(s);
          if (isidchar(c)) {
            DOH *arg = NewStringEmpty();
            Putc(c, arg);
            while (((c = Getc(s)) != EOF)) {
              if (!isidchar(c)) {
                Ungetc(c, s);
                break;
              }
              Putc(c, arg);
            }
            if (Equal("#ifdef", id)) {
              if (Getattr(symbols, arg) || query_operator(arg) >= 0)     /* swig4ada */
                allow = 1;
            } else {
              if (!Getattr(symbols, arg) && query_operator(arg) < 0)
                allow = 1;
            }
            Delete(arg);
          } else {
            Ungetc(c, s);
            Swig_error(Getfile(s), Getline(s), "Missing identifier for %s.\n", id);
          }
          if (allow) {
            Append(ns, "#if 1");
          } else {
            Append(ns, "#if 0");
          }
        } else if (expand_defined_operator && !Getattr(symbols, id) && (query = query_operator(id)) >= 0 && (answer = query_answer(query, id, s))) {
          Append(ns, answer);     /* swig4ada */
          Delete(answer);
        } else if ((m = Getattr(symbols, id))) {
          /* See if the macro is defined in the preprocessor symbol table */
          DOH *args = 0;
          DOH *e;
          int macro_additional_lines = 0;
          /* See if the macro expects arguments */
          /* swig4ada: the name of one within its own expansion is no call, and what follows it is expanded as any other
             text is. Upstream takes the arguments, and leaves them as they are written. */
          if (Getattr(m, kpp_args) && !Getattr(m, kpp_expanded)) {
            /* Yep.  We need to go find the arguments and do a substitution */
            int line = Getline(s);
            args = find_args(s, 1, id);
            macro_additional_lines = Getline(s) - line;
            assert(macro_additional_lines >= 0);
          } else {
            args = 0;
          }
          e = expand_macro(id, args, s);
          e = call_the_macro_at_the_end(e, id, s, &macro_additional_lines);     /* swig4ada */
          if (!Getattr(m, kpp_swigmacro))
            macro_additional_lines = lines_to_make_up(e, macro_additional_lines);
          if (macro_level == 0)
            take_the_marks_off(e);
          if (e) {
            Append(ns, e);
          }
          while (macro_additional_lines--) {
            Putc('\n', ns);
          }
          Delete(e);
          Delete(args);
        } else {
          Append(ns, id);
        }
        state = 0;
      }
      break;
    case 10:
      if (c == '/')
        state = 11;
      else if (c == '*')
        state = 12;
      else {
        Ungetc(c, s);
        state = 0;
        break;
      }
      Putc(c, ns);
      break;
    case 11:
      /* in C++ comment */
      Putc(c, ns);
      if (c == '\n') {
        expand_defined_operator = 0;
        state = 0;
      }
      break;
    case 12:
      /* in C comment */
      Putc(c, ns);
      if (c == '*')
        state = 13;
      break;
    case 13:
      Putc(c, ns);
      if (c == '/')
        state = 0;
      else if (c != '*')
        state = 12;
      break;
    default:
      state = 0;
      break;
    }
  }

  /* Identifier at the end */
  if (state == 2 || state == 4) {
    /* See if this is the special "defined" operator */
    if (Equal(kpp_defined, id)) {
      if (expand_defined_operator)     /* swig4ada: elsewhere it is a word as any other ('KEYWORD (defined)'). */
        Swig_error(Getfile(s), Getline(s), "No arguments given to defined()\n");
      else
        Append(ns, id);
    } else if (Equal(kpp_LINE, id)) {
      Printf(ns, "%d", macro_level > 0 ? macro_start_line : Getline(s));
    } else if (Equal(kpp_FILE, id)) {
      String *fn = Copy(macro_level > 0 ? macro_start_file : Getfile(s));
      Replaceall(fn, "\\", "\\\\");
      Printf(ns, "\"%s\"", fn);
      Delete(fn);
    } else if ((m = Getattr(symbols, id))) {
      /* Yes.  There is a macro here */
      /* swig4ada: if it expects arguments, they are in what follows the macro whose text this is, and are found there
         once this is expanded ('call_the_macro_at_the_end'). Upstream takes them from `line_file` here, where that
         macro is not expanded within them. */
      DOH *e = expand_macro(id, 0, s);
      if (macro_level == 0)
        take_the_marks_off(e);
      if (e) {
        Append(ns, e);
      }
      Delete(e);
    } else {
      Append(ns, id);
    }
  }
  Delete(id);
  return ns;
}

/* swig4ada: what a '#pragma pack (...)' holds between its brackets, less its blanks ('push,1' of '#pragma pack (push, 1)',
   and nothing of '#pragma pack ()'), or null where the pragma is no such one, or is not of that form ('#pragma pack 8',
   which GCC ignores too). The pragma is handed on with that for the Ada module, which lays a record out as its
   class is packed. */
static String *packing_of_a_pragma(String *value) {
  const char *c = Char(value);
  String *packing;
  if (strncmp(c, "pack", 4) != 0)
    return 0;
  c += 4;
  while (*c == ' ' || *c == '\t')
    c++;
  if (*c != '(')
    return 0;
  packing = NewStringEmpty();
  for (c++; *c && *c != ')'; c++) {
    if (isalnum((int) *c) || *c == '_' || *c == ',') {
      Putc(*c, packing);
    } else if (*c != ' ' && *c != '\t') {
      Delete(packing);
      return 0;
    }
  }
  if (*c == ')') {
    for (c++; *c == ' ' || *c == '\t'; c++) {
    }
  }
  if (*c) {     /* It has no closing bracket, or something follows that. */
    Delete(packing);
    return 0;
  }
  return packing;
}

/* -----------------------------------------------------------------------------
 * int checkpp_id(DOH *s)
 *
 * Checks the string s to see if it contains any unresolved identifiers.  This
 * function contains the heuristic that determines whether or not a macro
 * definition passes through the preprocessor as a constant declaration.
 * ----------------------------------------------------------------------------- */
/* swig4ada: whether a word is one of a standard type of C, which may be the type of a cast within a constant. A
   'wchar_t' is one ('#define MARK ((wchar_t) L'a')'), which the parser has for a keyword: the character types of
   Unicode it has for names, and a cast to one is handed on as an expression of names (below). So are the sized
   integers of Microsoft's compilers ('#define WIDE_ONE ((__int64) 1)'), which the parser has for keywords too, and
   which are no names to what follows, as each begins as a name of the compiler's own does. */
static int is_cast_type_word(String *word) {
  static const char *const words[] = { "float", "double", "char", "short", "int", "long", "unsigned", "signed", "bool", "_Bool", "wchar_t",
                                       "__int8", "__int16", "__int32", "__int64", 0 };
  int i;
  for (i = 0; words[i]; i++)
    if (Equal(word, words[i]))
      return 1;
  return 0;
}

/* swig4ada: whether a token is a value by itself: a number, a character, with a prefix ('L'a'', 'u'a'') or without,
   or a truth value ('true', which is a token of C++ alone). */
static int is_a_value_token(int c) {
  return (c >= SWIG_TOKEN_FLOAT && c <= SWIG_TOKEN_CHAR) || (c == SWIG_TOKEN_LONGLONG) || (c == SWIG_TOKEN_ULONGLONG)
      || (c == SWIG_TOKEN_WCHAR) || (c == SWIG_TOKEN_BOOL);
}

/* swig4ada: whether a token begins the operand of a cast. */
static int begins_an_operand(int c) {
  return (c == SWIG_TOKEN_LPAREN) || (c == SWIG_TOKEN_MINUS) || (c == SWIG_TOKEN_PLUS)
      || (c == SWIG_TOKEN_NOT) || (c == SWIG_TOKEN_LNOT) || is_a_value_token(c);
}

/* swig4ada: where the tokens from 'at' are a size, the place of the last of them, and otherwise 0: 'sizeof' of what stands
   in brackets, a type or an expression, which the parser takes whatever it is, or of a name or a literal with none
   ('sizeof buffer'), with the indices and the members which follow either ('sizeof (points) [0]', 'sizeof pair.first') and
   the operators of one operand ahead of it ('sizeof *rows [0]'): 'sizes_in_brackets' puts those in brackets with it. (Until
   2026-12-20 only what reads as a type was taken, within brackets, and a macro with any other size was dropped, with no
   warning.) */
static int is_of_one_operand(int c) {
  return c == SWIG_TOKEN_STAR || c == SWIG_TOKEN_AND || c == SWIG_TOKEN_LNOT || c == SWIG_TOKEN_NOT;
}

static int ends_a_size(int *tokens, String **texts, int count, int at) {
  int j = at + 1;
  if (!(j < count && tokens[at] == SWIG_TOKEN_ID && Equal(texts[at], "sizeof")))
    return 0;
  while (j < count && is_of_one_operand(tokens[j]))
    j++;
  if (j >= count)
    return 0;
  if (tokens[j] == SWIG_TOKEN_LPAREN) {
    int depth = 0;
    if (j + 1 < count && tokens[j + 1] == SWIG_TOKEN_RPAREN)
      return 0;
    for (; j < count; j++) {
      if (tokens[j] == SWIG_TOKEN_LPAREN)
        depth++;
      else if (tokens[j] == SWIG_TOKEN_RPAREN && --depth == 0)
        break;
    }
  } else if ((tokens[j] == SWIG_TOKEN_ID && Equal(texts[j], "sizeof")) || (tokens[j] != SWIG_TOKEN_ID && tokens[j] != SWIG_TOKEN_STRING && !is_a_value_token(tokens[j]))) {
    return 0;
  }
  while (j < count) {
    if (j + 1 < count && tokens[j + 1] == SWIG_TOKEN_LBRACKET) {
      int depth = 0;
      for (j++; j < count; j++) {
        if (tokens[j] == SWIG_TOKEN_LBRACKET)
          depth++;
        else if (tokens[j] == SWIG_TOKEN_RBRACKET && --depth == 0)
          break;
      }
    } else if (j + 2 < count && (tokens[j + 1] == SWIG_TOKEN_PERIOD || tokens[j + 1] == SWIG_TOKEN_ARROW) && tokens[j + 2] == SWIG_TOKEN_ID) {
      j += 2;
    } else {
      break;
    }
  }
  if (j >= count)
    return 0;
  if (j + 1 < count && (tokens[j + 1] == SWIG_TOKEN_ID || tokens[j + 1] == SWIG_TOKEN_LPAREN
                        || tokens[j + 1] == SWIG_TOKEN_PERIOD || tokens[j + 1] == SWIG_TOKEN_ARROW || tokens[j + 1] == SWIG_TOKEN_DCOLON))
    return 0;
  return j;
}

static int checkpp_id(DOH *s) {
  int c;
  int hastok = 0;
  Scanner *scan = id_scan;
  /* swig4ada: the tokens, so that a cast to a standard type ('(float) 1.0 / 7', '(unsigned long) -1') is no
     unresolved identifier, and the macro is a constant, as it is in C. Any other identifier still keeps it out
     (a macro which names a type, '#define INT unsigned int', among them), as does a cast with nothing after it. */
  enum { max_tokens = 256 };
  int tokens[max_tokens];
  String *texts[max_tokens];
  int count = 0;
  int i;
  int result = 0;
  int for_ada = Getattr(Getattr(cpp, kpp_symbols), "SWIGADA") != 0;

  Seek(s, 0, SEEK_SET);

  Scanner_clear(scan);
  s = Copy(s);
  Seek(s, SEEK_SET, 0);
  Scanner_push(scan, s);
  while ((c = Scanner_token(scan))) {
    hastok = 1;
    /* swig4ada: nor is a '#', which the definition marks (an illegal character) as it does the operator of a macro with parameters
       ('#define FUSION_HASH #', of boost fusion): upstream handed the mark on as the value of a constant, and the parser ended the run
       ("Unexpected token ''."). */
    if ((c == SWIG_TOKEN_LBRACE) || (c == SWIG_TOKEN_RBRACE) || (c == SWIG_TOKEN_ID && count == max_tokens) || c == SWIG_TOKEN_ILLEGAL
	|| c == SWIG_TOKEN_POUND) {
      result = 1;
      break;
    }
    if (count < max_tokens) {
      tokens[count] = c;
      texts[count] = (c == SWIG_TOKEN_ID) ? Copy(Scanner_text(scan)) : 0;
      count++;
    }
  }
  if (!hastok)
    result = 1;

  for (i = 0; i < count && !result; i++) {
    if (tokens[i] == SWIG_TOKEN_LPAREN) {
      int j = i + 1;
      while (j < count && tokens[j] == SWIG_TOKEN_ID && is_cast_type_word(texts[j]))
        j++;
      if (j > i + 1 && j + 1 < count && tokens[j] == SWIG_TOKEN_RPAREN
          && (begins_an_operand(tokens[j + 1]) || (for_ada && ends_a_size(tokens, texts, count, j + 1))))
        i = j;          /* The cast, which is passed over. */
    } else if (tokens[i] == SWIG_TOKEN_ID) {
      /* swig4ada: a size is no unresolved identifier ('#define MAXCONDLEN_1 (MAXCONDLEN - sizeof(char*))',
         of hunspell): the macro is a constant, as it is in C, which the Ada module works out where it knows the size,
         and leaves out, with a warning, where it does not. Upstream drops each such macro, with no warning. It is so
         for the Ada module alone, which defines 'SWIGADA'. */
      int end = for_ada ? ends_a_size(tokens, texts, count, i) : 0;
      if (end)
        i = end;
      else
        result = 1;
    }
  }

  for (i = 0; i < count; i++)
    Delete(texts[i]);
  return result;
}

/* -----------------------------------------------------------------------------
 * int is_an_expression_of_names(DOH *s, String *own_name)
 *
 * swig4ada: whether the value of a macro is an expression of names and numbers alone ('THIRD', '(FIRST | SECOND)',
 * 'LIMIT - 1'): operands which are identifiers or numbers, the operators of arithmetic between them, and brackets.
 * checkpp_id keeps out every macro which holds an identifier, as the preprocessor cannot know what the identifier is;
 * the Ada module can, of the literals of an enumeration and of the constants which it has bound, so such a macro is
 * handed on to it. So is one with a cast to a type which is named ('(XML_Bool) 1'), which the module tells from one to
 * a pointer. A call, a type and two operands side by side are no such expression, nor is a macro which
 * names itself ('#define NAME NAME', beside a literal of that name), nor one which holds a reserved word of C or of
 * C++ ('#define FORCE_INLINE inline'), which the parser would refuse, or a name of the compiler's own. The character
 * types of Unicode ('char8_t', 'char16_t', 'char32_t') are names to the parser, and none of those words: a cast to one
 * ('#define MARK ((char16_t) u'a')') is handed on as a cast to any type which is named is.
 * ----------------------------------------------------------------------------- */
static int is_a_reserved_word(String *word) {
  static const char *const words[] = {
    "alignas", "alignof", "and", "and_eq", "asm", "auto", "bitand", "bitor", "bool", "break", "case", "catch", "char",
    "class", "compl", "concept", "const", "consteval", "constexpr", "constinit", "const_cast", "continue",
    "co_await", "co_return", "co_yield", "decltype", "default", "delete", "do", "double", "dynamic_cast", "else", "enum", "explicit",
    "export", "extern", "false", "final", "float", "for", "friend", "goto", "if", "inline", "int", "long", "mutable", "namespace",
    "new", "noexcept", "not", "not_eq", "nullptr", "operator", "or", "or_eq", "override", "private", "protected", "public",
    "register", "reinterpret_cast", "requires", "restrict", "return", "short", "signed", "sizeof", "static", "static_assert",
    "static_cast", "struct", "switch", "template", "this", "thread_local", "throw", "true", "try", "typedef", "typeid", "typename",
    "union", "unsigned", "using", "virtual", "void", "volatile", "wchar_t", "while", "xor", "xor_eq",
    "_Alignas", "_Alignof", "_Atomic", "_Bool", "_Complex", "_Noreturn", "_Static_assert", "_Thread_local", 0 };
  int i;
  if (Len(word) > 1 && Char(word)[0] == '_' && Char(word)[1] == '_')
    return 1;     /* '__attribute__', '__inline', '__declspec' and the like. */
  for (i = 0; words[i]; i++)
    if (Equal(word, words[i]))
      return 1;
  return 0;
}

/* swig4ada: whether a word names an integer of 128 bits of GCC, which the parser has for a name: '__int128', and the
   typedefs of it which no header declares. */
static int is_a_wide_integer(String *word) {
  return Equal(word, "__int128") || Equal(word, "__int128_t") || Equal(word, "__uint128_t");
}

static int is_an_expression_of_names(DOH *s, String *own_name) {
  Scanner *scan = id_scan;
  String *text = Copy(s);
  int c;
  int depth = 0;
  int wants_operand = 1;
  int names = 0;
  int ok = 1;
  int wants_part = 0;				/* After the '::' of a name with a scope. */
  int before = 0, before_that = 0, last = 0;	/* The three tokens ahead of this one. */

  Scanner_clear(scan);
  Seek(text, 0, SEEK_SET);
  Scanner_push(scan, text);
  while (ok && (c = Scanner_token(scan))) {
    if (c == SWIG_TOKEN_COMMENT || c == SWIG_TOKEN_ENDLINE)
      continue;
    /* swig4ada: a name alone in brackets, with an operand after it, is the type of a cast ('((XML_Bool) 1)' of expat,
       '((size_t) (-1))' of libpng): what follows it is its operand. The Ada module makes a constant of such a macro
       where the name is a type of numbers, and none where it is a pointer ('SQLITE_TRANSIENT'). A sign after the
       brackets is taken for an operator, as it may be one, and the module tells which it is by what the name is. */
    if (!wants_operand && before_that == SWIG_TOKEN_LPAREN && before == SWIG_TOKEN_ID && last == SWIG_TOKEN_RPAREN
        && (c == SWIG_TOKEN_ID || c == SWIG_TOKEN_LPAREN || is_a_value_token(c)))
      wants_operand = 1;
    /* swig4ada: a name with its scope ('Colour::Red', 'paint::finish::gloss') is one name: after a name, '::' asks
       for the next part of it. (Until 2026-12-18 '::' was no part of such an expression, and '#define FAVOURITE
       Colour::Red' was dropped, with no warning.) One which begins with '::' is left as it was. */
    if (!wants_operand && !wants_part && last == SWIG_TOKEN_ID && c == SWIG_TOKEN_DCOLON) {
      wants_part = 1;
      before_that = before;
      before = last;
      last = c;
      continue;
    }
    if (wants_part) {
      if (c != SWIG_TOKEN_ID || is_a_reserved_word(Scanner_text(scan)))
        ok = 0;
      wants_part = 0;
      before_that = SWIG_TOKEN_DCOLON;     /* So that a name with a scope in brackets is no cast: the module tells a cast by one name. */
      before = SWIG_TOKEN_DCOLON;
      last = c;
      continue;
    }
    before_that = before;
    before = last;
    last = c;
    /* swig4ada: the size of what stands in brackets is an operand ('(COUNT * sizeof (int))'). */
    if (wants_operand && c == SWIG_TOKEN_ID && Equal(Scanner_text(scan), "sizeof")) {
      int within = 0;
      do {
        c = Scanner_token(scan);
        if (c == SWIG_TOKEN_LPAREN)
          within++;
        else if (c == SWIG_TOKEN_RPAREN)
          within--;
      } while (c && within > 0);
      if (c != SWIG_TOKEN_RPAREN)
        ok = 0;
      wants_operand = 0;
      before_that = before = SWIG_TOKEN_DCOLON;
      last = c;
      continue;
    }
    if (wants_operand) {
      if (c == SWIG_TOKEN_ID) {
        /* swig4ada: an integer of 128 bits of GCC within brackets is the type of a cast ('((__int128) 1)',
           '((unsigned __int128) -1)', '((__uint128_t) 2)'), which the Ada module types: the core has no kind for
           one, as it has for a sized integer of Microsoft's compilers ('is_cast_type_word'), so the macro is handed
           on as one of names. 'signed' or 'unsigned' ahead of '__int128' is one name with it, as the parser's
           scanner has it. Until 2026-12-24 each such macro was dropped, with nothing said, as the name begins as
           one of the compiler's own does. */
        const int in_brackets = before == SWIG_TOKEN_LPAREN;
        if (in_brackets && (Equal(Scanner_text(scan), "signed") || Equal(Scanner_text(scan), "unsigned"))) {
          if (Scanner_token(scan) != SWIG_TOKEN_ID || !Equal(Scanner_text(scan), "__int128"))
            ok = 0;
        } else if (Equal(Scanner_text(scan), own_name)
                   || (is_a_reserved_word(Scanner_text(scan)) && !(in_brackets && is_a_wide_integer(Scanner_text(scan))))) {
          ok = 0;
        }
        names++;
        wants_operand = 0;
      } else if (is_a_value_token(c)) {
        wants_operand = 0;
      } else if (c == SWIG_TOKEN_LPAREN) {
        depth++;
      } else if (c != SWIG_TOKEN_MINUS && c != SWIG_TOKEN_PLUS && c != SWIG_TOKEN_NOT && c != SWIG_TOKEN_LNOT) {
        ok = 0;
      }
    } else {
      if (c == SWIG_TOKEN_RPAREN) {
        if (--depth < 0)
          ok = 0;
      } else if (c == SWIG_TOKEN_STAR || c == SWIG_TOKEN_SLASH || c == SWIG_TOKEN_PERCENT || c == SWIG_TOKEN_PLUS || c == SWIG_TOKEN_MINUS
                 || c == SWIG_TOKEN_AND || c == SWIG_TOKEN_OR || c == SWIG_TOKEN_XOR || c == SWIG_TOKEN_LSHIFT || c == SWIG_TOKEN_RSHIFT) {
        wants_operand = 1;
      } else {
        ok = 0;
      }
    }
  }
  Scanner_clear(scan);
  Delete(text);
  return ok && !wants_operand && !wants_part && depth == 0 && names > 0;
}

/* addline().  Utility function for adding lines to a chunk */
static void addline(DOH *s1, DOH *s2, int allow) {
  if (allow) {
    Append(s1, s2);
  } else {
    int len = Len(s2);
    for (int i = 0; i < len; ++i) {
      if (Char(s2)[i] == '\n')
        Putc('\n', s1);
    }
  }
}

static void add_chunk(DOH *ns, DOH *chunk, int allow) {
  DOH *echunk;
  Seek(chunk, 0, SEEK_SET);
  if (allow) {
    echunk = Preprocessor_replace(chunk, NULL);
    addline(ns, echunk, allow);
    Delete(echunk);
  } else {
    addline(ns, chunk, 0);
  }
  Clear(chunk);
}

/*
  push/pop_imported(): helper functions for defining and undefining
  SWIGIMPORTED (when %importing a file).
 */
static void push_imported(void) {
  if (imported_depth == 0) {
    Preprocessor_define("SWIGIMPORTED 1", 0);
  }
  ++imported_depth;
}

static void pop_imported(void) {
  --imported_depth;
  if (imported_depth == 0) {
    Preprocessor_undef("SWIGIMPORTED");
  }
}

/* -----------------------------------------------------------------------------
 * swig4ada: the constant of a macro has the value which the macro has at the end of the input.
 *
 * A '#define' of a value is handed on to the parser as a constant, where it stands, and upstream works its value
 * out there, with the macros of that place. A program which includes the header has the macro replaced where it
 * uses it, after the whole of the header, so a value which names a macro that is defined later, or again, was
 * another than the program's, with nothing said: '#define BASE 1', '#define NEXT (BASE + 1)', '#undef BASE',
 * '#define BASE 5' gave 'NEXT' the value 2, where a program has 6, and '#define ALL (FIRST | SECOND)' ahead of the
 * definitions of 'FIRST' and 'SECOND' gave no constant at all.
 *
 * Each such definition therefore writes a mark in the place of its constant ('defer_the_constant'), on the line
 * which the constant has, and the outermost parse puts the constant there once the whole of its input is read
 * ('write_the_deferred_constants'). Where the macro stands as it was defined, its value is replaced again, and
 * where that gives a constant of numbers alone which is another than its place gave, that is the constant. In
 * every other case the constant is what its place gave, as upstream has it: a macro which is taken away or defined
 * again later, and one whose value names a macro which is taken away later ('#define MASK (1 << SHIFT)', '#undef
 * SHIFT'), which no program can use after the header.
 * ----------------------------------------------------------------------------- */

static List *deferred_constants = 0;   /* Of each: the macro as it was defined, and what its place gave. */
static int deferred_first = 0;         /* The number of the first of those.                             */
static int parse_depth = 0;

static const char *deferred_mark = "__swig4ada_deferred_constant_";

/* The place after the brackets which open at 'c', which hold no text in quotes with a bracket of its own, or null. */

static const char *after_the_brackets(const char *c) {
  int depth = 0;
  for (; *c; c++) {
    if (*c == '(' || *c == '[')
      depth++;
    else if ((*c == ')' || *c == ']') && --depth == 0)
      return c + 1;
  }
  return 0;
}

/* The place after the indices and the members which follow an operand at 'c', or 'c' where there are none. */

static const char *after_what_it_selects(const char *c) {
  const char *end = c;
  for (;;) {
    while (isspace((unsigned char) *c)) c++;
    if (*c == '[') {
      c = after_the_brackets(c);
      if (!c)
        return end;
    } else if ((*c == '.' && !isdigit((unsigned char) c[1])) || (*c == '-' && c[1] == '>')) {
      c += *c == '.' ? 1 : 2;
      while (isspace((unsigned char) *c)) c++;
      if (!isalpha((unsigned char) *c) && *c != '_')
        return end;
      while (isalnum((unsigned char) *c) || *c == '_') c++;
    } else {
      return end;
    }
    end = c;
  }
}

/* The value with the whole operand of each 'sizeof' within brackets, which the evaluator wants ('sizeof buffer', 'sizeof
   *rows [0]', and 'sizeof (points) [0]', which is the size of an element). A string is left as it is. */

static String *sizes_in_brackets(String *value) {
  String *result = NewStringEmpty();
  const char *c = Char(value);
  const char *start = c;
  while (*c) {
    const char *name;
    if (*c == '"' || *c == '\'') {
      const char quote = *c;
      do {
        if (*c == '\\' && c[1])
          Putc(*c++, result);
        Putc(*c++, result);
      } while (*c && *c != quote);
      if (*c)
        Putc(*c++, result);
      continue;
    }
    if (strncmp(c, "sizeof", 6) || (c > start && (isalnum((unsigned char) c[-1]) || c[-1] == '_'))
        || (!isspace((unsigned char) c[6]) && !strchr("(*&!~", c[6]))) {
      Putc(*c++, result);
      continue;
    }
    Append(result, "sizeof ");
    for (c += 6; isspace((unsigned char) *c); c++);
    name = c;
    while (*c && strchr("*&!~", *c))
      for (c++; isspace((unsigned char) *c); c++);
    if (*c == '(') {
      const char *operand = after_the_brackets(c);
      const char *end = operand ? after_what_it_selects(operand) : 0;
      if (end && (end != operand || c != name)) {
        Printf(result, "(%.*s)", (int) (end - name), name);
        c = end;
      } else {
        c = name;
      }
      continue;
    }
    if (!isalpha((unsigned char) *c) && *c != '_') {
      c = name;
      continue;
    }
    while (isalnum((unsigned char) *c) || *c == '_')
      c++;
    c = after_what_it_selects(c);
    Printf(result, "(%.*s)", (int) (c - name), name);
  }
  return result;
}

/* The line by which the value of a macro is handed on to the parser, less its end, or null where the value is no
   constant; 'of_numbers' says whether it is one of numbers alone, and no expression of names. */

static String *constant_of_a_macro(const_String_or_char_ptr name, String *replaced, String *comment, int *of_numbers) {
  const int for_ada = Getattr(Getattr(cpp, kpp_symbols), "SWIGADA") != 0;
  String *value = for_ada ? sizes_in_brackets(replaced) : Copy(replaced);
  String *line = 0;
  *of_numbers = 0;
  if (!checkpp_id(replaced)) {
    line = Len(comment) == 0 ? NewStringf("%%constant %s = %s;", name, value)
			     : NewStringf("%%constant %s = %s; /*%s*/", name, value, comment);
    *of_numbers = 1;
  } else if (for_ada && is_an_expression_of_names(value, (String *) name)) {
    /* swig4ada: a macro whose value is an expression of names ('#define CURLVERSION_NOW
       CURLVERSION_TWELFTH', of libcurl) is handed on to the Ada module, as a constant of a type which
       is no type: the module makes a constant of it where it knows what the names are, and nothing
       otherwise. Upstream drops each such macro, with no warning. It is written for the Ada module
       alone, which defines 'SWIGADA'. */
    line = NewStringf("%%constant swig_ada_named_define %s = %s;", name, value);
  }
  Delete(value);
  return line;
}

static void defer_the_constant(String *ns, const_String_or_char_ptr name, String *replaced, String *line, String *comment, String *place) {
  Hash *deferred = NewHash();
  String *its_comment = Copy(comment);     /* Which the parse uses again. */
  if (!deferred_constants)
    deferred_constants = NewList();
  Setattr(deferred, "name", name);
  Setattr(deferred, "macro", Getattr(Getattr(cpp, kpp_symbols), name));     /* That which stands, where this definition is one with it. */
  Setattr(deferred, "replaced", replaced);
  Setattr(deferred, "comment", its_comment);
  Setattr(deferred, "place", place);
  Delete(its_comment);
  if (line)
    Setattr(deferred, "line", line);
  Printf(ns, "%s%d__\n", deferred_mark, deferred_first + Len(deferred_constants));
  Append(deferred_constants, deferred);
  Delete(deferred);
}

/* The mark of a definition which stands between a closing brace and the name of what the braces declare

     struct method_struct { ... }
     #define MAXMETHODS 9
     method [MAXMETHODS + 1];

   (the 'cholmod_common' of SuiteSparse) is put after the declaration, which its constant would part: a syntax error. A '}' and a name
   which a ';', a ',', a '[' or a '=' follows are parts of one declaration, whatever stands between the two. */

static const char *after_the_mark(const char *mark) {
  for (mark += strlen(deferred_mark); isdigit((unsigned char) *mark); mark++);
  return strncmp(mark, "__", 2) == 0 ? mark + 2 : mark;
}

static const char *after_the_declaration(const char *c) {     /* Or null, where no such name is next. */
  int open = 0;
  for (;;) {
    if (isspace((unsigned char) *c) || *c == '*') {
      c++;
    } else if (strncmp(c, deferred_mark, strlen(deferred_mark)) == 0) {
      c = after_the_mark(c);
    } else if (strncmp(c, "/*", 2) == 0 || strncmp(c, "//", 2) == 0) {
      c = strstr(c + 2, c[1] == '*' ? "*/" : "\n");
      if (!c)
        return 0;
      c += *c == '*' ? 2 : 1;
    } else {
      break;
    }
  }
  if (!isalpha((unsigned char) *c) && *c != '_')
    return 0;
  for (; isalnum((unsigned char) *c) || *c == '_'; c++);
  for (; isspace((unsigned char) *c); c++);
  if (!*c || !strchr(";,[=", *c))
    return 0;
  for (; *c; c++) {
    if (*c == ';' && open == 0)
      return c + 1;
    open += strchr("([{", *c) != 0;
    open -= strchr(")]}", *c) != 0;
    if (open < 0)
      return 0;
  }
  return 0;
}

static void keep_the_declarations_whole(String *ns) {
  String *written = NewStringEmpty();
  String *held = NewStringEmpty();
  const char *from = Char(ns);
  const char *until = 0;     /* The end of the declaration which the marks that are held stand in. */
  const char *mark;
  int moved = 0;
  while ((mark = strstr(from, deferred_mark)) != 0) {
    const char *end = after_the_mark(mark);
    if (until && mark >= until) {
      Write(written, from, (int) (until - from));
      Append(written, held);
      Clear(held);
      from = until;
      until = 0;
    }
    Write(written, from, (int) (mark - from));
    if (!until) {
      const char *text = Char(written);
      int last = Len(written) - 1;
      while (last >= 0 && isspace((unsigned char) text[last]))
        last--;
      until = last >= 0 && text[last] == '}' ? after_the_declaration(end) : 0;
    }
    if (until)
      Printf(held, " %.*s", (int) (end - mark), mark);
    else
      Write(written, mark, (int) (end - mark));
    moved |= until != 0;
    from = end;
  }
  if (until) {
    Write(written, from, (int) (until - from));
    Append(written, held);
    from = until;
  }
  if (moved) {
    Append(written, from);
    Clear(ns);
    Append(ns, written);
  }
  Delete(held);
  Delete(written);
}

static void write_the_deferred_constants(String *ns) {
  List *lines;
  String *written;
  const char *from, *mark;
  int i;
  if (!deferred_constants || Len(deferred_constants) == 0)
    return;
  keep_the_declarations_whole(ns);

  /* What each writes. */
  lines = NewList();
  for (i = 0; i < Len(deferred_constants); i++) {
    Hash *deferred = Getitem(deferred_constants, i);
    String *name = Getattr(deferred, "name");
    Hash *macro = Getattr(Getattr(cpp, kpp_symbols), name);
    String *line = 0;
    if (macro && macro == Getattr(deferred, "macro")) {
      String *value = Copy(Getattr(macro, kpp_value));
      String *replaced;
      copy_location(macro, value);
      Swig_error_silent(1);
      replaced = Preprocessor_replace(value, NULL);
      Swig_error_silent(0);
      if (!Equal(replaced, Getattr(deferred, "replaced"))) {
        int of_numbers = 0;
        String *anew = constant_of_a_macro(name, replaced, Getattr(deferred, "comment"), &of_numbers);
        if (anew && of_numbers) {
          line = anew;
          if (!Getattr(deferred, "line") || Equal(Getattr(last_constants, name), Getattr(deferred, "place"))) {
            Setattr(last_constants, name, Getattr(deferred, "place"));     /* It is the constant of the last definition of its macro. */
            Setattr(last_values, name, replaced);
          }
        } else {
          Delete(anew);
        }
      }
      Delete(replaced);
      Delete(value);
    }
    if (!line)
      line = Getattr(deferred, "line") ? Copy(Getattr(deferred, "line")) : NewStringEmpty();
    Append(lines, line);
    Delete(line);
  }

  /* Each in the place of its mark, in one pass over the text; and again where a line which was put there holds a
     mark itself (the value of a macro which calls a macro of SWIG that defines one). */
  for (i = 0; i < 8; i++) {
    int put = 0;
    written = NewStringEmpty();
    from = Char(ns);
    while ((mark = strstr(from, deferred_mark)) != 0) {
      char *end = 0;
      long number = strtol(mark + strlen(deferred_mark), &end, 10);
      Write(written, from, (int) (mark - from));
      if (end && end[0] == '_' && end[1] == '_' && number >= deferred_first && number < deferred_first + Len(lines)) {
        Append(written, Getitem(lines, (int) (number - deferred_first)));
        from = end + 2;
        put = 1;
      } else {     /* Not one of these: as it stands. */
        Write(written, mark, (int) strlen(deferred_mark));
        from = mark + strlen(deferred_mark);
      }
    }
    Append(written, from);
    Clear(ns);
    Append(ns, written);
    Delete(written);
    if (!put)
      break;
  }
  Delete(lines);

  deferred_first += Len(deferred_constants);
  Delete(deferred_constants);
  deferred_constants = 0;
}

/* -----------------------------------------------------------------------------
 * Preprocessor_parse()
 *
 * Parses the string s.  Returns a new string containing the preprocessed version.
 *
 * Parsing rules :
 *       1.  Lines starting with # are C preprocessor directives
 *       2.  Macro expansion inside strings is not allowed
 *       3.  All code inside false conditionals is changed to blank lines
 *       4.  Code in %{, %} is not parsed because it may need to be
 *           included inline (with all preprocessor directives included).
 * ----------------------------------------------------------------------------- */

/* swig4ada: the brackets which are open in a text. An '#include' is handed on as '%includefile "x" %beginfile ... %endoffile', which the
   grammar takes only where a declaration may stand: a list which is included within an enumeration, a structure, an initialiser or
   the brackets of a call ('enum ops { #include "ops.def" };', as LLVM has it) was a syntax error, which ended the run, in upstream
   too. Where the '#include' stands within such a body, and where the file does not close what it opens (one which begins a
   namespace, beside another which ends it), its text is put in its place, as C has it, between the marks of a place which a macro
   has too ('@SWIG'): a warning of it names the line of the '#include'.

   A text is read on from where it was read to before, as it is only ever added to. */

#define DEEPEST_BRACKET 256

typedef struct {
  int read;                          /* How much of the text is read. */
  int begun;                         /* Where what stands ahead of the next bracket begins: a '{' belongs to what is said there. */
  int depth;
  int is_closed_too_often;
  char is_a_body[DEEPEST_BRACKET];   /* And not the braces of a namespace or of an 'extern "C"'. */
  char is_a_type[DEEPEST_BRACKET];   /* Those of a class, a structure or a union (OF_A_CLASS), or of an enumeration. */
} Brackets;

static int opens_a_scope(const char *from, const char *brace) {
  const char *c;
  int is_extern = 0;
  for (c = from; c < brace; c++) {
    if (c[0] == '/' && (c[1] == '/' || c[1] == '*')) {     /* '} // namespace one' says nothing of the braces after it. */
      const char *closed = c[1] == '/' ? strchr(c, '\n') : strstr(c + 2, "*/");
      if (!closed)
        return is_extern;
      c = c[1] == '/' ? closed : closed + 1;
      continue;
    }
    if (*c == '(')
      return 0;
    if (isalpha((int)*c) || *c == '_') {
      const char *word = c;
      while (c < brace && (isalnum((int)*c) || *c == '_'))
        c++;
      if (c - word == 9 && strncmp(word, "namespace", 9) == 0)
        return 1;
      if (c - word == 6 && strncmp(word, "extern", 6) == 0)
        is_extern = 1;
      c--;
    }
  }
  return is_extern;
}

/* Whether a brace is that of a class, a structure, a union or an enumeration: one of those words stands ahead of it, outside any
   brackets ('template <class T> void f () {'), and neither the parameters of a function ('struct S f (int) {') nor an '=' ('struct S
   s = {') follow it. What follows a ':' is a list of bases, or an underlying type. */
#define OF_A_CLASS 1
#define OF_AN_ENUMERATION 2

static int opens_a_type(const char *from, const char *brace) {
  const char *c;
  int is_type = 0;
  int nested = 0;
  int is_attribute = 0;
  for (c = from; c < brace; c++) {
    if (c[0] == '/' && (c[1] == '/' || c[1] == '*')) {
      const char *closed = c[1] == '/' ? strchr(c, '\n') : strstr(c + 2, "*/");
      if (!closed || closed >= brace)
        return 0;
      c = c[1] == '/' ? closed : closed + 1;
    } else if (*c == '<' || *c == '(' || *c == '[') {
      if (*c == '(' && !nested && is_type && !is_attribute)
        return 0;
      nested++;
    } else if (*c == '>' || *c == ')' || *c == ']') {
      nested--;
    } else if (*c == ':' && c[1] == ':') {
      c++;
    } else if (*c == ':' && !nested && is_type) {
      return is_type;
    } else if (*c == '=' && !nested) {
      return 0;
    } else if (isalpha((int)*c) || *c == '_') {
      const char *word = c;
      int length;
      while (c < brace && (isalnum((int)*c) || *c == '_'))
        c++;
      length = (int)(c - word);
      c--;
      if (nested)
        continue;
      is_attribute = (length == 13 && strncmp(word, "__attribute__", 13) == 0) || (length == 7 && strncmp(word, "alignas", 7) == 0) ||
                     (length == 10 && strncmp(word, "__declspec", 10) == 0);
      if (length == 4 && strncmp(word, "enum", 4) == 0)
        is_type = OF_AN_ENUMERATION;
      else if (!is_type && ((length == 5 && strncmp(word, "class", 5) == 0) || (length == 6 && strncmp(word, "struct", 6) == 0) ||
                            (length == 5 && strncmp(word, "union", 5) == 0)))
        is_type = OF_A_CLASS;
    }
  }
  return is_type;
}

static void read_the_brackets(Brackets *b, const String *text) {
  const char *start = Char(text);
  const char *end = start + Len(text);
  const char *c;
  for (c = start + b->read; c < end; c++) {
    if (c[0] == '/' && c[1] == '/') {
      while (c < end && *c != '\n')
        c++;
    } else if (c[0] == '/' && c[1] == '*') {
      const char *closed = strstr(c + 2, "*/");
      c = closed ? closed + 1 : end;
    } else if (c[0] == '"' && c > start && c[-1] == 'R') {     /* A raw string. */
      const char *open = strchr(c, '(');
      if (open && open - c <= 17) {
        String *closing = NewStringf(")%.*s\"", (int)(open - c - 1), c + 1);
        const char *closed = strstr(open, Char(closing));
        c = closed ? closed + Len(closing) - 1 : end;
        Delete(closing);
      }
    } else if (c[0] == '"' || (c[0] == '\'' && !(c > start && isdigit((int)c[-1]) && !(c > start + 1 && c[-1] == '8' && c[-2] == 'u')))) {
      char quote = *c;
      for (c++; c < end && *c != quote && *c != '\n'; c++)
        if (*c == '\\')
          c++;
    } else if (*c == '{' || *c == '(') {
      if (b->depth < DEEPEST_BRACKET) {
        b->is_a_body[b->depth] = *c == '(' || !opens_a_scope(start + b->begun, c);
        b->is_a_type[b->depth] = *c == '{' ? opens_a_type(start + b->begun, c) : 0;
      }
      b->depth++;
      if (*c == '{')
        b->begun = (int)(c + 1 - start);
    } else if (*c == '}' || *c == ')') {
      if (b->depth > 0)
        b->depth--;
      else
        b->is_closed_too_often = 1;
      if (*c == '}')
        b->begun = (int)(c + 1 - start);
    } else if (*c == ';') {
      b->begun = (int)(c + 1 - start);
    }
  }
  b->read = (int)(end - start);
}

static int are_those_of_a_body(const Brackets *b) {
  int i;
  for (i = 0; i < b->depth && i < DEEPEST_BRACKET; i++)
    if (b->is_a_body[i])
      return 1;
  return 0;
}

/* Whether what is read next stands within the braces of a class, and in no function: a list of its members, or of the literals of an
   enumeration, may be in a file of its own ('#define OPT(Name, Bits) unsigned Name : Bits;' and '#include "Options.def"', as clang's
   DiagnosticOptions has it). The file is a part of the declaration, so it is read for the Ada module without '-includeall' too:
   upstream passes it over, and the class has not those members. */
static int are_those_of_a_type(const Brackets *b) {
  int i;
  for (i = 0; i < b->depth && i < DEEPEST_BRACKET; i++)
    if (b->is_a_body[i] && !b->is_a_type[i])
      return 0;
  return b->depth > 0 && b->depth <= DEEPEST_BRACKET ? b->is_a_type[b->depth - 1] : 0;
}

/* The name of a macro which what is read for a class still holds, as no file which is read defines it, or 0: a literal of an enumeration
   which brackets follow ('LLVM_MAKE_OPT_ID(prefix, name),'), or a name in capitals which has brackets and then a word ahead of a member
   ('LLVM_PREFERRED_TYPE(bool) unsigned quiet : 1;'). The parser would end the run at it, and the file was passed over until it was
   read for the class, so it still is, with a warning. */
static String *macro_which_is_not_known(const String *text, int of_what) {
  const char *c = Char(text);
  int begins = 1;
  int nested = 0;
  for (; *c; c++) {
    if (c[0] == '/' && c[1] == '/') {
      c = strchr(c, '\n');
    } else if (c[0] == '/' && c[1] == '*') {
      c = strstr(c + 2, "*/");
      if (c)
        c++;
    } else if (*c == '"' || *c == '\'') {
      const char quote = *c;
      for (c++; *c && *c != quote; c++)
        if (*c == '\\' && c[1])
          c++;
      begins = 0;
    } else if (*c == '(' || *c == '{' || *c == '[') {
      nested++;
      begins = 0;
    } else if (*c == ')' || *c == '}' || *c == ']') {
      nested--;
      begins = *c == '}' && !nested;
    } else if (!nested && (*c == ';' || *c == (of_what == OF_AN_ENUMERATION ? ',' : ':'))) {
      begins = 1;
    } else if (isalpha((int)*c) || *c == '_') {
      const char *word = c;
      const char *rest;
      int is_in_capitals = 1;
      for (; isalnum((int)*c) || *c == '_'; c++)
        is_in_capitals = is_in_capitals && !islower((int)*c);
      for (rest = c; isspace((int)*rest); rest++);
      if (begins && !nested && *rest == '(' && (of_what == OF_AN_ENUMERATION || is_in_capitals)) {
        int depth = 0;
        for (; *rest && (depth || *rest == '('); rest++)
          depth += *rest == '(' ? 1 : *rest == ')' ? -1 : 0;
        while (isspace((int)*rest))
          rest++;
        if (of_what == OF_AN_ENUMERATION || isalpha((int)*rest) || *rest == '_')
          return NewStringWithSize(word, (int)(c - word));
      }
      begins = 0;
      c--;
    } else if (!isspace((int)*c)) {
      begins = 0;
    }
    if (!c || !*c)
      break;
  }
  return 0;
}

static int included_in_a_type = 0;     /* What is being read is included within a class, which alone asks for it: of which kind. */
static int included_in_a_body = 0;     /* What is being read is included within a body, however deep. */

String *Preprocessor_parse(String *s) {
  String *ns; /* New string containing the preprocessed text */
  String *chunk, *decl;
  Hash *symbols;
  String *id = 0, *value = 0, *comment = 0;
  int i, state, e, c;
  int start_line = 0;
  int allow = 1;
  int level = 0;
  int dlevel = 0;
  int filelevel = 0;
  int mask = 0;
  int start_level = 0;
  int cpp_lines = 0;
  int cond_lines[256];
  Brackets brackets = {0};     /* swig4ada: of 'ns'. */

  /* Blow away all carriage returns */
  Replace(s, "\015", "", DOH_REPLACE_ANY);

  parse_depth++;     /* swig4ada */

  ns = NewStringEmpty(); /* Return result */

  decl = NewStringEmpty();
  id = NewStringEmpty();
  value = NewStringEmpty();
  comment = NewStringEmpty();
  chunk = NewStringEmpty();
  copy_location(s, chunk);
  copy_location(s, ns);
  symbols = Getattr(cpp, kpp_symbols);

  state = 0;
  while ((c = Getc(s)) != EOF) {
    switch (state) {
    case 0: /* Initial state - in first column */
      /* Look for C preprocessor directives.   Otherwise, go directly to state 1 */
      if (c == '#') {
        copy_location(s, chunk);
        add_chunk(ns, chunk, allow);
        cpp_lines = 1;
        state = 40;
      } else if (isspace(c)) {
        Putc(c, chunk);
        skip_whitespace(s, chunk);
      } else {
        state = 1;
        Ungetc(c, s);
      }
      break;
    case 1:
      { /* Non-preprocessor directive */
        /* Look for SWIG directives */
state1:
        if (c == '%') {
          state = 100;
          break;
        }
        Putc(c, chunk);
        if (c == '\n')
          state = 0;
        else if (c == '\"') {
          start_line = Getline(s);
          if (skip_tochar(s, '\"', chunk) < 0) {
            Swig_error(Getfile(s), start_line, "Unterminated string constant\n");
          }
        } else if (c == '\'' && ends_in_a_digit_separator(chunk, s)) {
          /* swig4ada: a separator of the digits of a number, and no character constant. */
        } else if (c == '\'') {
          start_line = Getline(s);
          if (skip_tochar(s, '\'', chunk) < 0) {
            Swig_error(Getfile(s), start_line, "Unterminated character constant\n");
          }
        } else if (c == '/')
          state = 30; /* Comment */
        break;
      }

    case 30: /* Possibly a comment string of some sort */
      start_line = Getline(s);
      if (c == '/')
        state = 31;
      else if (c == '*')
        state = 32;
      else {
        state = 1;
        goto state1; /* Process this character the same as if it wasn't preceded by a `/`. */
      }
      Putc(c, chunk);
      break;
    case 31:
      Putc(c, chunk);
      if (c == '\n')
        state = 0;
      break;
    case 32:
      Putc(c, chunk);
      if (c == '*')
        state = 33;
      break;
    case 33:
      Putc(c, chunk);
      if (c == '/')
        state = 1;
      else if (c != '*')
        state = 32;
      break;

    case 40: /* Start of a C preprocessor directive */
      if (c == '\n') {
        Putc('\n', chunk);
        state = 0;
      } else if (isspace(c)) {
        state = 40;
      } else {
        /* Got the start of a preprocessor directive */
        Ungetc(c, s);
        Clear(id);
        copy_location(s, id);
        state = 41;
      }
      break;

    case 41: /* Build up the name of the preprocessor directive */
      if ((isspace(c) || (!isidchar(c)))) {
        Clear(value);
        Clear(comment);
        if (c == '\n') {
          Ungetc(c, s);
          state = 50;
        } else {
          state = 42;
          if (!isspace(c)) {
            Ungetc(c, s);
          }
        }

        copy_location(s, value);
        break;
      }
      Putc(c, id);
      break;

    case 42: /* Strip any leading space after the preprocessor directive (before preprocessor value) */
      if (isspace(c)) {
        if (c == '\n') {
          Ungetc(c, s);
          state = 50;
        }
        break;
      }
      state = 43;
      /* FALL THRU */

    case 43:
      /* Get preprocessor value */
      if (c == '\n') {
        Ungetc(c, s);
        state = 50;
      } else if (c == '/') {
        state = 45;
      } else if (c == '\"') {
        Putc(c, value);
        skip_tochar_or_eol(s, '\"', value);
      } else if (c == '\'') {
        Putc(c, value);
        if (!ends_in_a_digit_separator(value, s))     /* swig4ada */
          skip_tochar_or_eol(s, '\'', value);
      } else {
        Putc(c, value);
        if (c == '\\')
          state = 44;
      }
      break;

    case 44:
      if (c == '\n') {
        Putc(c, value);
        cpp_lines++;
      } else {
        Ungetc(c, s);
      }
      state = 43;
      break;

      /* States 45-48 are used to remove, but retain comments from macro values.  The comments
         will be placed in the output in an alternative form */

    case 45:
      if (c == '/')
        state = 46;
      else if (c == '*')
        state = 47;
      else if (c == '\n') {
        Putc('/', value);
        Ungetc(c, s);
        state = 50;
      } else {
        Putc('/', value);
        Putc(c, value);
        state = 43;
      }
      break;
    case 46: /* in C++ comment */
      if (c == '\n') {
        Ungetc(c, s);
        state = 50;
      } else
        Putc(c, comment);
      break;
    case 47: /* in C comment */
      if (c == '*')
        state = 48;
      else
        Putc(c, comment);
      break;
    case 48:
      if (c == '/')
        state = 43;
      else if (c == '*')
        Putc(c, comment);
      else {
        Putc('*', comment);
        Putc(c, comment);
        state = 47;
      }
      break;
    case 50:
      /* Check for various preprocessor directives */
      chop_value(value);     /* swig4ada */
      if (Equal(id, kpp_define)) {
        if (allow) {
          DOH *m, *v, *v1;
          Seek(value, 0, SEEK_SET);
          String *written = 0;     /* swig4ada: the constant which the definition writes. */
          m = Preprocessor_define(value, 0);
          if ((m) && !(Getattr(m, kpp_args))) {
            v = Copy(Getattr(m, kpp_value));
            copy_location(m, v);
            if (Len(v)) {
              /* swig4ada: the constant is written once the whole of the input is read, in the place of a mark
                 (see 'defer_the_constant'), where upstream writes it here. */
              int of_numbers = 0;
              String *line, *place;
              Swig_error_silent(1);
              v1 = Preprocessor_replace(v, NULL);
              Swig_error_silent(0);
              /*              Printf(stdout,"checking '%s'\n", v1); */
              line = constant_of_a_macro(Getattr(m, kpp_name), v1, comment, &of_numbers);
              place = place_of_a_constant(Getattr(m, kpp_name), Getfile(s), Getline(id));
              defer_the_constant(ns, Getattr(m, kpp_name), v1, line, comment, place);
              cpp_lines--;
              if (line)
                written = Copy(v1);
              Delete(place);
              Delete(line);
              Delete(v1);
            }
            Delete(v);
          }
          if (m) {
            note_the_constant_of_a_macro(Getattr(m, kpp_name), Getfile(s), Getline(id), written);
          }
          Delete(written);
        }
      } else if (Equal(id, kpp_undef)) {
        if (allow)
          Preprocessor_undef(value);
      } else if (Equal(id, kpp_ifdef)) {
        cond_lines[level] = Getline(id);
        level++;
        if (allow) {
          start_level = level;
          if (Len(value) > 0) {
            /* See if the identifier is in the hash table */
            if (!Getattr(symbols, value) && query_operator(value) < 0)     /* swig4ada: or is an operator which is there */
              allow = 0;
          } else {
            Swig_error(Getfile(s), Getline(id), "Missing identifier for #ifdef.\n");
            allow = 0;
          }
          mask = 1;
        }
      } else if (Equal(id, kpp_ifndef)) {
        cond_lines[level] = Getline(id);
        level++;
        if (allow) {
          start_level = level;
          if (Len(value) > 0) {
            /* See if the identifier is in the hash table */
            if (Getattr(symbols, value) || query_operator(value) >= 0)     /* swig4ada */
              allow = 0;
          } else {
            Swig_error(Getfile(s), Getline(id), "Missing identifier for #ifndef.\n");
            allow = 0;
          }
          mask = 1;
        }
      } else if (Equal(id, kpp_else)) {
        if (level <= 0) {
          Swig_error(Getfile(s), Getline(id), "Misplaced #else.\n");
        } else {
          cond_lines[level - 1] = Getline(id);
          if (Len(value) != 0)
            Swig_warning(WARN_PP_UNEXPECTED_TOKENS, Getfile(s), Getline(id), "Unexpected tokens after #else directive.\n");
          if (allow) {
            allow = 0;
            mask = 0;
          } else if (level == start_level) {
            allow = 1 * mask;
          }
        }
      } else if (Equal(id, kpp_endif)) {
        level--;
        if (level < 0) {
          Swig_error(Getfile(id), Getline(id), "Extraneous #endif.\n");
          level = 0;
        } else {
          if (level < start_level) {
            if (Len(value) != 0)
              Swig_warning(WARN_PP_UNEXPECTED_TOKENS, Getfile(s), Getline(id), "Unexpected tokens after #endif directive.\n");
            allow = 1;
            start_level--;
          }
        }
      } else if (Equal(id, kpp_if)) {
        cond_lines[level] = Getline(id);
        level++;
        if (allow) {
          int val;
          String *sval;
          expand_defined_operator = 1;
          sval = Preprocessor_replace(value, NULL);
          start_level = level;
          Seek(sval, 0, SEEK_SET);
          /*      Printf(stdout,"Evaluating '%s'\n", sval); */
          if (Len(sval) > 0) {
            val = Preprocessor_expr(sval, &e);
            if (e) {
              const char *msg = Preprocessor_expr_error();
              Seek(value, 0, SEEK_SET);
              Swig_warning(WARN_PP_EVALUATION, Getfile(value), Getline(value), "Could not evaluate expression '%s'\n", value);
              if (msg)
                Swig_warning(WARN_PP_EVALUATION, Getfile(value), Getline(value), "%s\n", msg);
              allow = 0;
            } else {
              if (val == 0)
                allow = 0;
            }
          } else {
            Swig_error(Getfile(s), Getline(id), "Missing expression for #if.\n");
            allow = 0;
          }
          expand_defined_operator = 0;
          mask = 1;
        }
      } else if (Equal(id, kpp_elif)) {
        if (level == 0) {
          Swig_error(Getfile(s), Getline(id), "Misplaced #elif.\n");
        } else {
          cond_lines[level - 1] = Getline(id);
          if (allow) {
            allow = 0;
            mask = 0;
          } else if (level == start_level) {
            int val;
            String *sval;
            expand_defined_operator = 1;
            sval = Preprocessor_replace(value, NULL);
            Seek(sval, 0, SEEK_SET);
            if (Len(sval) > 0) {
              val = Preprocessor_expr(sval, &e);
              if (e) {
                const char *msg = Preprocessor_expr_error();
                Seek(value, 0, SEEK_SET);
                Swig_warning(WARN_PP_EVALUATION, Getfile(value), Getline(value), "Could not evaluate expression '%s'\n", value);
                if (msg)
                  Swig_warning(WARN_PP_EVALUATION, Getfile(value), Getline(value), "%s\n", msg);
                allow = 0;
              } else {
                if (val)
                  allow = 1 * mask;
                else
                  allow = 0;
              }
            } else {
              Swig_error(Getfile(s), Getline(id), "Missing expression for #elif.\n");
              allow = 0;
            }
            expand_defined_operator = 0;
          }
        }
      } else if (Equal(id, kpp_warning)) {
        if (allow) {
          Swig_warning(WARN_PP_CPP_WARNING, Getfile(s), Getline(id), "CPP #warning, \"%s\".\n", value);
        }
      } else if (Equal(id, kpp_error)) {
        if (allow) {
          if (error_as_warning) {
            Swig_warning(WARN_PP_CPP_ERROR, Getfile(s), Getline(id), "CPP #error \"%s\".\n", value);
          } else {
            Swig_error(Getfile(s), Getline(id), "CPP #error \"%s\". Use the -cpperraswarn option to continue swig processing.\n", value);
          }
        }
      } else if (Equal(id, kpp_line)) {
      } else if (Equal(id, kpp_include) || Equal(id, kpp_include_next)) {	/* swig4ada: '#include_next', of GNU C, which upstream does not know. */
        int is_in_a_type = 0;     /* swig4ada */
        if (allow && !include_all && !import_all && Getattr(Getattr(cpp, kpp_symbols), "SWIGADA")) {
          read_the_brackets(&brackets, ns);
          is_in_a_type = are_those_of_a_type(&brackets);
          if (!is_in_a_type)
            is_in_a_type = included_in_a_type;
        }
        if (allow && !(include_all || import_all || is_in_a_type) && standard_of_the_library() >= 0) {
          /* swig4ada: the directive is not followed: the macros of a header of the compiler's C++ library. */
          int of_the_system = 0;
          String *named = name_of_an_include(value, &of_the_system);
          if (named)
            the_library_is_included(named, of_the_system, Equal(id, kpp_include_next) ? Getfile(s) : 0, 0);
          Delete(named);
        }
        if (((include_all) || (import_all) || is_in_a_type) && (allow)) {
          String *s1, *s2, *fn;
          String *dirname;
          int sysfile = 0;
          if (include_all && import_all) {
            Swig_warning(WARN_PP_INCLUDEALL_IMPORTALL, Getfile(s), Getline(id), "Both includeall and importall are defined: using includeall.\n");
            import_all = 0;
          }
          Seek(value, 0, SEEK_SET);
          fn = get_filename(value, &sysfile);
          include_next_of = Equal(id, kpp_include_next) ? Getfile(s) : 0;	/* swig4ada */
          the_library_is_included(fn, sysfile, include_next_of, 1);     /* swig4ada: the macros of a header of the compiler's C++ library, where no file is read for it. */
          is_included = 1;
          if (is_in_a_type) {     /* swig4ada: one which is not found is warned of, as it was passed over. */
            int was_missed = ignore_missing;
            ignore_missing = 1;
            s1 = cpp_include(fn, sysfile);
            ignore_missing = was_missed;
            if (s1 && included_in_a_type) {     /* A header which such a file includes in its turn, and which is guarded, was read before the class. */
              String *guard = guard_of_a_header(s1);
              Seek(s1, 0, SEEK_SET);
              if (guard) {
                Delete(guard);
                Delete(s1);
                s1 = 0;
              }
            }
          } else {
            s1 = cpp_include(fn, sysfile);
          }
          is_included = 0;
          include_next_of = 0;
          if (s1) {
            String *its_file = Swig_filename_escape(Swig_last_file());     /* swig4ada: the text is put in once it is read. */
            int is_in_a_body;
            int was_in_a_type = included_in_a_type;
            read_the_brackets(&brackets, ns);
            is_in_a_body = included_in_a_body || are_those_of_a_body(&brackets);
            if (!include_all && import_all)
              push_imported();

            /* See if the filename has a directory component */
            dirname = Swig_file_dirname(Swig_last_file());
            /* swig4ada: a file which is included with '<...>' has a folder too, in which what it includes with quotes is
               sought first, as C has it ('#include "prop.h"' in <sasl/sasl.h>). Upstream left it out, and the second file was
               not found. One which is included with '<...>' is sought in the search path ahead of it. */
            if (!Len(dirname)) {
              Delete(dirname);
              dirname = 0;
            }
            if (dirname) {
              int len = Len(dirname);
              Delslice(dirname, len - 1, len); /* Kill trailing directory delimiter */
              Swig_push_directory(dirname);
            }
            include_depth++;
            included_in_a_body += is_in_a_body;
            included_in_a_type = is_in_a_type;
            s2 = Preprocessor_parse(s1);
            included_in_a_type = was_in_a_type;
            if (is_in_a_type) {
              String *macro = macro_which_is_not_known(s2, is_in_a_type);
              if (macro) {
                Swig_warning(WARN_PP_MISSING_FILE, Getfile(s), Getline(id), "'%s' is not read for the %s which includes it, as the macro '%s' is not known: %s.\n",
                             fn, is_in_a_type == OF_AN_ENUMERATION ? "enumeration" : "class", macro,
                             is_in_a_type == OF_AN_ENUMERATION ? "the literals which follow it may have other values" : "the class has not its members");
                Clear(s2);
                Delete(macro);
              }
            }
            included_in_a_body -= is_in_a_body;
            include_depth--;
            if (!is_in_a_body) {
              Brackets its_own = {0};
              read_the_brackets(&its_own, s2);
              is_in_a_body = its_own.depth != 0 || its_own.is_closed_too_often;
            }
            if (is_in_a_body) {
              Printf(ns, "/*@SWIG:%s,1,include@*/", its_file);
              addline(ns, s2, allow);
              Append(ns, "/*@SWIG@*/");
            } else {
              Printf(ns, include_all ? "%%includefile \"%s\" %%beginfile\n" : "%%importfile \"%s\" %%beginfile\n", its_file);
              addline(ns, s2, allow);
              Append(ns, "%endoffile");
            }
            Delete(its_file);
            if (dirname) {
              Swig_pop_directory();
            }
            if (import_all) {
              pop_imported();
            }
            Delete(s2);
            Delete(dirname);
            Delete(s1);
          }
          Delete(fn);
        }
      } else if (Equal(id, kpp_pragma)) {
        if (Strncmp(value, "SWIG ", 5) == 0) {
          char *c = Char(value) + 5;
          while (*c && (isspace((int)*c)))
            c++;
          if (*c) {
            if (strncmp(c, "nowarn=", 7) == 0) {
              String *val = NewString(c + 7);
              String *nowarn = Preprocessor_replace(val, NULL);
              Swig_warnfilter(nowarn, 1);
              Delete(nowarn);
              Delete(val);
            } else if (strncmp(c, "cpperraswarn=", 13) == 0) {
              error_as_warning = atoi(c + 13);
            } else if (strncmp(c, "included=", 9) == 0) {
              /* swig4ada: the wrapper has included the header where the pragma stands, in code which is not shown here:
                 the macros of a header of the compiler's C++ library are defined (the_library_is_included(), above). */
              if (allow && standard_of_the_library() >= 0) {
                String *text = NewString(c + 9);
                int of_the_system = 0;
                String *named = name_of_an_include(text, &of_the_system);
                const swig4ada_library_header *header = named ? header_of_the_library(named) : 0;
                if (header)
                  define_the_macros_of(header);
                Delete(named);
                Delete(text);
              }
            } else {
              Swig_error(Getfile(s), Getline(id), "Unknown SWIG pragma: %s\n", c);
            }
          }
        } else if (allow && Getattr(Getattr(cpp, kpp_symbols), "SWIGADA")) {
          /* swig4ada: '#pragma pack (push, 1)' is handed on, as '#pragma pack(push,1)' on a line of its own,
             which the scanner of the parser takes for itself (see 'yylook' of 'cscanner.c', and 'cparse_pack' of
             'parser.y', which notes the packing of each class that follows). Upstream drops every pragma which is
             not its own, so that a packed structure was laid out as one which is not. It is handed on as the
             pragma itself, and not as a directive, as the text may be code which the wrapper is given too (the
             body of a function of '%extend', a typemap, '%inline' with braces), where it packs what the module
             has taken for packed. It is written for the Ada module alone, which defines 'SWIGADA'. */
          String *packing = packing_of_a_pragma(value);
          if (packing) {
            Printf(ns, "#pragma pack(%s)\n", packing);
            cpp_lines--;
            Delete(packing);
          }
        }
      } else if (Equal(id, kpp_level)) {
        Swig_error(Getfile(s), Getline(id), "cpp debug: level = %d, startlevel = %d\n", level, start_level);
      } else if (Equal(id, "")) {
        /* Null directive */
      } else if (is_digits(id)) {
        /* A gcc linemarker of the form '# linenum filename flags' (resulting from running gcc -E) */
      } else {
        /* Ignore unknown preprocessor directives which are inside an inactive
         * conditional (github issue #394). */
        if (allow)
          Swig_error(
            Getfile(s), Getline(id), "Unknown SWIG preprocessor directive: %s (if this is a block of target language code, delimit it with %%{ and %%})\n", id);
      }
      for (i = 0; i < cpp_lines; i++)
        Putc('\n', ns);
      state = 0;
      break;

      /* SWIG directives  */
    case 100:
      /* %{,%} block  */
      if (c == '{') {
        start_line = Getline(s);
        copy_location(s, chunk);
        add_chunk(ns, chunk, allow);
        Putc('%', chunk);
        Putc(c, chunk);
        state = 105;
      }
      /* %#cpp -  an embedded C preprocessor directive (we strip off the %)  */
      else if (c == '#') {
        add_chunk(ns, chunk, allow);
        Putc(c, chunk);
        state = 107;
      } else if (isidentifier(c)) {
        Clear(decl);
        Putc('%', decl);
        Putc(c, decl);
        state = 110;
      } else {
        Putc('%', chunk);
        Putc(c, chunk);
        state = 1;
      }
      break;

    case 105:
      Putc(c, chunk);
      if (c == '%')
        state = 106;
      break;

    case 106:
      Putc(c, chunk);
      if (c == '}') {
        state = 1;
        addline(ns, chunk, allow);
        Clear(chunk);
        copy_location(s, chunk);
      } else {
        state = 105;
      }
      break;

    case 107:
      Putc(c, chunk);
      if (c == '\n') {
        addline(ns, chunk, allow);
        Clear(chunk);
        state = 0;
      } else if (c == '\\') {
        state = 108;
      }
      break;

    case 108:
      Putc(c, chunk);
      state = 107;
      break;

    case 110:
      if (!isidchar(c)) {
        Ungetc(c, s);
        /* Look for common SWIG directives  */
        if (Equal(decl, kpp_dinclude) || Equal(decl, kpp_dimport)) {
          /* Got some kind of file inclusion directive, eg: %import(option1="value1") "filename" */
          if (allow) {
            DOH *s1, *s2, *fn, *opt;
            String *options_whitespace = NewStringEmpty();
            String *filename_whitespace = NewStringEmpty();
            int sysfile = 0;

            skip_whitespace(s, options_whitespace);
            opt = get_options(s);

            skip_whitespace(s, filename_whitespace);
            fn = get_filename(s, &sysfile);
            s1 = cpp_include(fn, sysfile);
            if (s1) {
              String *dirname;
              copy_location(s, chunk);
              add_chunk(ns, chunk, allow);
              Printf(ns, "%sfile%s%s%s\"%s\" %%beginfile\n", decl, options_whitespace, opt, filename_whitespace, Swig_filename_escape(Swig_last_file()));
              if (Equal(decl, kpp_dimport)) {
                push_imported();
              }
              dirname = Swig_file_dirname(Swig_last_file());
              if (!Len(dirname)) {     /* swig4ada: as above. */
                Delete(dirname);
                dirname = 0;
              }
              if (dirname) {
                int len = Len(dirname);
                Delslice(dirname, len - 1, len); /* Kill trailing directory delimiter */
                Swig_push_directory(dirname);
              }
              s2 = Preprocessor_parse(s1);
              if (dirname) {
                Swig_pop_directory();
              }
              if (Equal(decl, kpp_dimport)) {
                pop_imported();
              }
              addline(ns, s2, allow);
              Append(ns, "%endoffile");
              Delete(s2);
              Delete(dirname);
              Delete(s1);
            }
            Delete(fn);
            Delete(filename_whitespace);
            Delete(options_whitespace);
          }
          state = 1;
        } else if (Equal(decl, kpp_dbeginfile)) {
          /* Got an internal directive marking the beginning of an included file: %beginfile ... %endoffile */
          filelevel++;
          start_line = Getline(s);
          copy_location(s, chunk);
          add_chunk(ns, chunk, allow);
          Append(chunk, decl);
          state = 120;
        } else if (Equal(decl, kpp_dline)) {
          /* Got a line directive  */
          state = 1;
        } else if (Equal(decl, kpp_ddefine)) {
          /* Got a define directive  */
          dlevel++;
          copy_location(s, chunk);
          add_chunk(ns, chunk, allow);
          Clear(value);
          copy_location(s, value);
          state = 150;
        } else {
          Append(chunk, decl);
          state = 1;
        }
      } else {
        Putc(c, decl);
      }
      break;

      /* Searching for the end of a %beginfile block */
    case 120:
      Putc(c, chunk);
      if (c == '%') {
        const char *bf = "beginfile";
        const char *ef = "endoffile";
        char statement[10];
        int i = 0;
        for (i = 0; i < 9;) {
          c = Getc(s);
          Putc(c, chunk);
          statement[i++] = (char)c;
          if (strncmp(statement, bf, i) && strncmp(statement, ef, i))
            break;
        }
        c = Getc(s);
        Ungetc(c, s);
        if ((i == 9) && (isspace(c))) {
          if (strncmp(statement, bf, i) == 0) {
            ++filelevel;
          } else if (strncmp(statement, ef, i) == 0) {
            --filelevel;
            if (!filelevel) {
              /* Reached end of included file */
              addline(ns, chunk, allow);
              Clear(chunk);
              copy_location(s, chunk);
              state = 1;
            }
          }
        }
      }
      break;

      /* Searching for the end of a %define statement  */
    case 150:
      Putc(c, value);
      if (c == '%') {
        const char *ed = "enddef";
        const char *df = "define";
        char statement[7];
        int i = 0;
        for (i = 0; i < 6;) {
          c = Getc(s);
          Putc(c, value);
          statement[i++] = (char)c;
          if (strncmp(statement, ed, i) && strncmp(statement, df, i))
            break;
        }
        c = Getc(s);
        Ungetc(c, s);
        if ((i == 6) && (isspace(c))) {
          if (strncmp(statement, df, i) == 0) {
            ++dlevel;
          } else {
            if (strncmp(statement, ed, i) == 0) {
              --dlevel;
              if (!dlevel) {
                /* Got the macro  */
                for (i = 0; i < 7; i++) {
                  Delitem(value, DOH_END);
                }
                if (allow) {
                  Seek(value, 0, SEEK_SET);
                  Preprocessor_define(value, 1);
                }
                addline(ns, value, 0);
                state = 0;
              }
            }
          }
        }
      }
      break;
    default:
      Printf(stderr, "cpp: Invalid parser state %d\n", state);
      Exit(EXIT_FAILURE);
    }
  }
  while (level > 0) {
    Swig_error(Getfile(s), cond_lines[level - 1], "Missing #endif for conditional starting here\n");
    level--;
  }
  if (state == 120) {
    Swig_error(Getfile(s), start_line, "Missing %%endoffile for file inclusion block starting here\n");
  }
  if (state == 150) {
    Seek(value, 0, SEEK_SET);
    Swig_error(Getfile(s), Getline(value), "Missing %%enddef for macro starting here\n", Getline(value));
  }
  if ((state >= 105) && (state < 107)) {
    Swig_error(Getfile(s), start_line, "Unterminated %%{ ... %%} block\n");
  }
  if ((state >= 30) && (state < 40)) {
    Swig_error(Getfile(s), start_line, "Unterminated comment\n");
  }

  copy_location(s, chunk);
  add_chunk(ns, chunk, allow);

  /* swig4ada: the constants of the macros, once the whole of the input is read. It is done while this parse is
     still the outermost, as a value may call a macro of SWIG, which is parsed in its turn where it is replaced. */
  if (parse_depth == 1)
    write_the_deferred_constants(ns);
  parse_depth--;

  /*  DelScope(scp); */
  Delete(decl);
  Delete(id);
  Delete(value);
  Delete(comment);
  Delete(chunk);

  return ns;
}
