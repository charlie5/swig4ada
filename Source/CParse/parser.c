/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison implementation for Yacc-like parsers in C

   Copyright (C) 1984, 1989-1990, 2000-2015, 2018-2021 Free Software Foundation,
   Inc.

   This program is free software: you can redistribute it and/or modify
   it under the terms of the GNU General Public License as published by
   the Free Software Foundation, either version 3 of the License, or
   (at your option) any later version.

   This program is distributed in the hope that it will be useful,
   but WITHOUT ANY WARRANTY; without even the implied warranty of
   MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
   GNU General Public License for more details.

   You should have received a copy of the GNU General Public License
   along with this program.  If not, see <https://www.gnu.org/licenses/>.  */

/* As a special exception, you may create a larger work that contains
   part or all of the Bison parser skeleton and distribute that work
   under terms of your choice, so long as that work isn't itself a
   parser generator using the skeleton or a modified version thereof
   as a parser skeleton.  Alternatively, if you modify or redistribute
   the parser skeleton itself, you may (at your option) remove this
   special exception, which will cause the skeleton and the resulting
   Bison output files to be licensed under the GNU General Public
   License without this special exception.

   This special exception was added by the Free Software Foundation in
   version 2.2 of Bison.  */

/* C LALR(1) parser skeleton written by Richard Stallman, by
   simplifying the original so-called "semantic" parser.  */

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

/* All symbols defined below should begin with yy or YY, to avoid
   infringing on user name space.  This should be done even for local
   variables, as they might otherwise be expanded by user macros.
   There are some unavoidable exceptions within include files to
   define necessary library symbols; they are noted "INFRINGES ON
   USER NAME SPACE" below.  */

/* Identify Bison output, and Bison version.  */
#define YYBISON 30802

/* Bison version string.  */
#define YYBISON_VERSION "3.8.2"

/* Skeleton name.  */
#define YYSKELETON_NAME "yacc.c"

/* Pure parsers.  */
#define YYPURE 0

/* Push parsers.  */
#define YYPUSH 0

/* Pull parsers.  */
#define YYPULL 1




/* First part of user prologue.  */
#line 33 "CParse/parser.y"

/* doh.h uses #pragma GCC poison with GCC to prevent direct calls to certain
 * standard C library functions being introduced, but those cause errors due
 * to checks like `#if defined YYMALLOC || defined malloc` in the bison
 * template code.  We can't easily arrange to include headers after that
 * template code, so instead we disable the problematic poisoning for this
 * file.
 */
#define DOH_NO_POISON_MALLOC_FREE

/* Include stdint.h so that PTRDIFF_MAX is defined before the bison template code picks a type for YYPTRDIFF_T - it
 * otherwise falls back to long, which is 32 bits on 64 bit Windows and gives an MSVC C4244 warning. */
#include <stdint.h>

#include "swig.h"
#include "cparse.h"
#include "preprocessor.h"
#include <ctype.h>

#define YYMALLOC Malloc
#define YYFREE Free

/* -----------------------------------------------------------------------------
 *                               Externals
 * ----------------------------------------------------------------------------- */

int  yyparse(void);

/* NEW Variables */

static void    *top = 0;      /* Top of the generated parse tree */
static int      unnamed = 0;  /* Unnamed datatype counter */
static Hash    *classes = 0;        /* Hash table of classes */
static Hash    *classes_typedefs = 0; /* Hash table of typedef classes: typedef struct X {...} Y; */
static Symtab  *prev_symtab = 0;
static Node    *current_class = 0;
String  *ModuleName = 0;
static Node    *module_node = 0;
static String  *Classprefix = 0;  
static String  *Namespaceprefix = 0;
static int      inclass = 0;
static Node    *currentOuterClass = 0; /* for nested classes */

/* swig4ada: a class is told the name of each class which it declares its friend ('friend struct Keeper;', 'friend
   Keeper;'), in the list 'ada:friends' of its node, where upstream passes over the declaration and keeps nothing: a
   friend may make an object of a class whose constructor is not public, which the Ada module asks of. */

static void note_a_friend(String *name) {
  if (currentOuterClass && name) {
    List *friends = Getattr(currentOuterClass, "ada:friends");
    if (!friends) {
      friends = NewList();
      Setattr(currentOuterClass, "ada:friends", friends);
      Delete(friends);
      friends = Getattr(currentOuterClass, "ada:friends");
    }
    Append(friends, name);
  }
}

/* swig4ada: a base class which is inherited virtually, or a member whose type is a nested class with no name,
   changes the layout of its class in a way which a language module cannot see from the parse tree. Each is
   noted on the node of the class ("has_virtual_base", "has_unnamed_member"). */
static int      virtual_base_seen = 0;
/* swig4ada: which of the bases is inherited virtually, as their places in the object depend on it: each such base
   is noted on its specifier ("virtual"), and the list of their names on the node of the class ("virtualbaselist"),
   beside "baselist". */
static int      this_base_virtual = 0;
/* swig4ada: a 'constexpr' which follows the type of a declaration ('inline Matrix33<T> constexpr operator* (...)',
   of Imath's 'ImathMatrix.h'), which the rule of the type takes, for the rule of the declaration to note. */
static int      constexpr_after_type = 0;
static String  *last_cpptype = 0;
static int      inherit_list = 0;
static Parm    *template_parameters = 0;
static int      parsing_template_declaration = 0;
static int      extendmode   = 0;
static int      compact_default_args = 0;
static int      template_reduce = 0;
static int      cparse_externc = 0;
int		ignore_nested_classes = 0;
int		kwargs_supported = 0;

/* swig4ada: a language module which binds a nested class with no name itself (see below) sets this, so that it is
   kept for the module where nested classes are flattened for it by default, as where they are ignored. */
int		cparse_keep_unnamed_nested = 0;

/* swig4ada: a language module which binds a private nested class for its shape alone (so that a member of the outer
   class whose type it is takes its place in the layout) sets this, so that such a class is kept as a protected one is,
   to be flattened and ignored by the core as any nested class which is not public is. */
int		cparse_keep_private_nested = 0;

/* swig4ada: the members of a class are numbered in the order of their declaration ("ada:member" of each node, the
   declarators of one declaration alike). A bit-field with no name and a nested class with no name are not handed
   on in the tree, and were known to a language module by their lines alone, which do not place them among members
   that are declared on one line (in a macro, or in a structure which is written on one line): each is given the
   number of its place too. The number of the next member is kept on the node of the class which is being read
   ("ada:members"). */
static int swig4ada_next_member(void) {
  return currentOuterClass ? GetInt(currentOuterClass, "ada:members") : 0;
}

static void swig4ada_number_member(Node *member) {
  if (currentOuterClass) {
    int number = swig4ada_next_member();
    Node *n;
    for (n = member; n; n = nextSibling(n)) {
      SetInt(n, "ada:member", number);
    }
    SetInt(currentOuterClass, "ada:members", number + 1);
  }
}

/* swig4ada: the packing of a class. The preprocessor hands '#pragma pack (push, 1)' on for the Ada module, as
   '#pragma pack(push,1)' on a line of its own, which the scanner gives to 'cparse_pack' as it passes it over. The
   packing is kept here as GCC keeps it: the one which holds, in bytes (0 is none), those which were pushed, each
   with the name which it was pushed by, and the one which holds again once nothing is pushed. A class is given the
   packing which holds at its closing brace ("ada:pack"), which is the one that GCC lays it out by: it is noted by
   an action which follows the brace at once, ahead of the token after it, as the scanner may have changed the
   packing by then. A pragma which GCC ignores, as it is not of its form, changes nothing. */
static int swig4ada_packing = 0;
static int swig4ada_packing_at_rest = 0;
static List *swig4ada_pushed_packings = 0;
static List *swig4ada_pushed_names = 0;

static int swig4ada_is_a_packing(const char *word, int *packing) {
  char *end = 0;
  long number;
  if (!isdigit((int) *word))
    return 0;
  number = strtol(word, &end, 0);
  if (*end || !(number == 0 || number == 1 || number == 2 || number == 4 || number == 8 || number == 16))
    return 0;
  *packing = (int) number;
  return 1;
}

void cparse_pack(String *value) {
  char text[128];
  char *words[3] = { 0, 0, 0 };
  char *c;
  int count = 0;
  int packing = -1;     /* None is given. */
  const char *name = 0;
  int depth;

  if (!value || Len(value) >= (int) sizeof(text))
    return;
  strcpy(text, Char(value));
  words[count++] = text;
  for (c = text; *c; c++) {
    if (*c == ',') {
      if (count == 3)
	return;
      *c = 0;
      words[count++] = c + 1;
    }
  }
  if (!swig4ada_pushed_packings) {
    swig4ada_pushed_packings = NewList();
    swig4ada_pushed_names = NewList();
  }
  depth = Len(swig4ada_pushed_packings);

  if (strcmp(words[0], "push") == 0) {
    /* '(push)', '(push, n)', '(push, name)' and '(push, name, n)'. */
    if (count >= 2 && !swig4ada_is_a_packing(words[1], &packing)) {
      if (isdigit((int) *words[1]) || !*words[1])
	return;
      name = words[1];
      if (count == 3 && !swig4ada_is_a_packing(words[2], &packing))
	return;
    } else if (count == 3) {
      return;
    }
    if (depth == 0)
      swig4ada_packing_at_rest = swig4ada_packing;
    if (packing >= 0)
      swig4ada_packing = packing;
    {
      String *pushed = NewStringf("%d", swig4ada_packing);
      String *pushed_name = NewString(name ? name : "");
      Append(swig4ada_pushed_packings, pushed);
      Append(swig4ada_pushed_names, pushed_name);
      Delete(pushed);
      Delete(pushed_name);
    }

  } else if (strcmp(words[0], "pop") == 0) {
    /* '(pop)' and '(pop, name)', which takes off each which was pushed after that name too. */
    if (count == 3 || (count == 2 && (isdigit((int) *words[1]) || !*words[1])) || depth == 0)
      return;
    if (count == 2) {
      int each;
      for (each = depth - 1; each >= 0; each--) {
	if (Strcmp(Getitem(swig4ada_pushed_names, each), words[1]) == 0)
	  break;
      }
      for (; each >= 0 && depth - 1 > each; depth--) {
	Delitem(swig4ada_pushed_packings, depth - 1);
	Delitem(swig4ada_pushed_names, depth - 1);
      }
    }
    Delitem(swig4ada_pushed_packings, depth - 1);
    Delitem(swig4ada_pushed_names, depth - 1);
    depth--;
    swig4ada_packing = depth ? atoi(Char(Getitem(swig4ada_pushed_packings, depth - 1))) : swig4ada_packing_at_rest;

  } else if (count == 1 && (!*words[0] || swig4ada_is_a_packing(words[0], &packing))) {
    /* '()' and '(n)': the packing which holds, in the place of the last which was pushed. */
    swig4ada_packing = packing >= 0 ? packing : 0;
    if (depth == 0) {
      swig4ada_packing_at_rest = swig4ada_packing;
    } else {
      String *pushed = NewStringf("%d", swig4ada_packing);
      Setitem(swig4ada_pushed_packings, depth - 1, pushed);
      Delete(pushed);
    }
  }
}

/* swig4ada: '_Pragma ("pack (push, 1)")' and '__pragma (pack (push, 1))', which the scanner passes over: the
   text of the pragma, of which a packing is noted as that of a directive is. */
void cparse_pragma(String *text) {
  const char *c = Char(text);
  String *packing;
  while (isspace((int) *c))
    c++;
  if (strncmp(c, "pack", 4) != 0)
    return;
  for (c += 4; isspace((int) *c); c++) {
  }
  if (*c != '(')
    return;
  packing = NewStringEmpty();
  for (c++; *c && *c != ')'; c++) {
    if (isalnum((int) *c) || *c == '_' || *c == ',') {
      Putc(*c, packing);
    } else if (!isspace((int) *c)) {
      Delete(packing);
      return;
    }
  }
  if (*c == ')')
    cparse_pack(packing);
  Delete(packing);
}

/* swig4ada: what an attribute of GCC, or 'alignas', says of the layout of a class. The scanner passes such a
   word over with its brackets, wherever it stands, and gives the text here ('cparse_attribute'), where three
   things are read from it, and nothing else: 'packed', by which the members of a class are aligned as a byte is
   (the class alone, and not those within it); 'aligned (n)', by which the class is aligned to n bytes at
   least; and an alignment which is not read here, as it is no number. Which class it is of, the place of the
   attribute says, and the scanner tells of each token which it hands on, so that the place is known
   ('cparse_token_seen'):

     - after the closing brace of a class, with no token between, it is of that class ('swig4ada_closed_class',
       set by the action which follows the brace);
     - after 'struct', 'union' or 'class', with no token between, it is of the class which that keyword opens,
       and is kept until its opening brace ('swig4ada_leading_...', taken by 'swig4ada_open_class');
     - elsewhere within the braces of a class it is of a member, whose place it changes: the class is noted as
       one whose layout is not followed ("ada:unfollowed"), and the Ada module has C alone make it;
     - anywhere else it is of a variable, a function or a typedef, and nothing is noted.

   A class is given "ada:packed", "ada:align" (in bytes) and "ada:unfollowed". The Ada module alone reads them.
   'packed' is kept apart from the packing of a pragma ("ada:pack"), as GCC applies the attribute to the members
   of the class alone: not to its base classes, nor to a member which is a class that is no plain structure.

   An enumeration is given "ada:packed" likewise, by which GCC makes it of the smallest integer type that holds
   its literals ('enum small { A, B } __attribute__ ((packed));' is of one byte): after its closing brace
   ('swig4ada_closed_enum', set by the rule 'enum_closed') and after 'enum' ('swig4ada_after_enum_key'), with no
   token between. It is kept ('swig4ada_enum_packed') until the action which makes the node of the enumeration
   takes it ('swig4ada_take_enum_packing'). (Until 2026-12-18 nothing was noted of one, which was bound as of the
   size of an 'int'.)

   A typedef is given "ada:align" too, by which GCC makes a type of that alignment, which may be less than that
   of the type which it names ('typedef long loose __attribute__ ((aligned (1)));'): wherever the attribute stands
   between 'typedef' and its semicolon, outside the braces of a class which the typedef declares
   ('swig4ada_typedef_open', and 'swig4ada_typedef_depth', the classes which were open at 'typedef'). One which a
   comma or the semicolon follows is of the name before it alone ('typedef short a __attribute__ ((aligned (8))),
   b;' aligns 'a'), and any other is of each name which the typedef declares: the token after the attribute says
   which ('swig4ada_typedef_pending'), and the rule of a further declarator counts the names
   ('swig4ada_typedef_name'). They are kept ('swig4ada_typedef_own', 'swig4ada_typedef_all') until the action of
   the declaration takes them ('swig4ada_take_typedef_alignment'). (Until 2026-12-18 nothing was noted of one,
   and a structure with a member of such a type failed its check of layout.) */
#define SWIG4ADA_TYPEDEF_NAMES 16
static int swig4ada_typedef_open = 0;
static int swig4ada_typedef_depth = 0;
static int swig4ada_typedef_pending = 0;
static int swig4ada_typedef_all = 0;
static int swig4ada_typedef_own[SWIG4ADA_TYPEDEF_NAMES];
static int swig4ada_typedef_name = 0;

static void swig4ada_forget_typedef_alignment(void) {
  int i;
  swig4ada_typedef_pending = 0;
  swig4ada_typedef_all = 0;
  swig4ada_typedef_name = 0;
  for (i = 0; i < SWIG4ADA_TYPEDEF_NAMES; i++)
    swig4ada_typedef_own[i] = 0;
}
static Node *swig4ada_closed_class = 0;
static int swig4ada_closed_enum = 0;

/* swig4ada: a '#define' which stands within the braces of an enumeration. The preprocessor hands it on where it
   stands, as a '%constant'. Upstream takes one which stands between two enumerators, and drops its node, with
   nothing said, though its symbol is entered: the constant is lost, and an enumerator of its name would clash with
   it. One which stands between the '=' and the value of an enumerator was a syntax error, which ended the run:

     enum { FP_NAN =
     # define FP_NAN 0
       FP_NAN, ... };          (of the C library's <math.h>, and so its <fenv.h>)

   So a constant which is met while the braces of an enumeration are open ('swig4ada_in_enum_body', set by the rule
   'enum_opened' and taken back by 'enum_closed') is given no symbol, and is kept until the enumeration is read
   ('swig4ada_add_constant'). One which has the name of an enumerator of it is then dropped, as the enumerator is
   that constant; any other is handed on after the enumeration, in the scope which the enumeration is declared in
   ('swig4ada_take_enum_body_constants'). */
static int   swig4ada_in_enum_body = 0;
static List *swig4ada_enum_body_constants = 0;

static void add_symbols(Node *n);

static void swig4ada_add_constant(Node *n) {
  if (swig4ada_in_enum_body) {
    if (!swig4ada_enum_body_constants)
      swig4ada_enum_body_constants = NewList();
    Append(swig4ada_enum_body_constants, n);
  } else {
    add_symbols(n);
  }
}

static void swig4ada_take_enum_body_constants(Node *n, Node *enumlist) {
  Node *last = n;
  int i;
  if (!swig4ada_enum_body_constants)
    return;
  while (nextSibling(last))
    last = nextSibling(last);
  for (i = 0; i < Len(swig4ada_enum_body_constants); i++) {
    Node *constant = Getitem(swig4ada_enum_body_constants, i);
    String *name = Getattr(constant, "name");
    Node *enumerator = enumlist;
    while (enumerator && !Equal(Getattr(enumerator, "name"), name))
      enumerator = nextSibling(enumerator);
    if (!enumerator) {
      add_symbols(constant);
      set_nextSibling(last, constant);
      set_previousSibling(constant, last);
      last = constant;
    }
  }
  Delete(swig4ada_enum_body_constants);
  swig4ada_enum_body_constants = 0;
}
static int swig4ada_after_enum_key = 0;
static int swig4ada_enum_packed = 0;
static int swig4ada_after_class_key = 0;
static int swig4ada_leading_packed = 0;
static int swig4ada_leading_aligned = 0;
static int swig4ada_leading_unfollowed = 0;
static List *swig4ada_open_bodies = 0;

void cparse_token_seen(int is_class_key) {
  /* 1 is the keyword of a class, 2 is 'enum', 3 is 'typedef', 4 is a semicolon and 5 a comma. In 'enum class E' the
     keyword of a class is of the enumeration. */
  int of_an_enum = is_class_key == 2 || (is_class_key == 1 && swig4ada_after_enum_key);
  int open_classes = swig4ada_open_bodies ? Len(swig4ada_open_bodies) : 0;
  if (swig4ada_typedef_pending) {
    /* The token after an attribute of a typedef: a comma or the semicolon, and it was of the name before it. */
    if (is_class_key == 4 || is_class_key == 5) {
      if (swig4ada_typedef_name < SWIG4ADA_TYPEDEF_NAMES)
	swig4ada_typedef_own[swig4ada_typedef_name] = swig4ada_typedef_pending;
    } else {
      swig4ada_typedef_all = swig4ada_typedef_pending;
    }
    swig4ada_typedef_pending = 0;
  }
  if (is_class_key == 3) {
    swig4ada_typedef_open = 1;
    swig4ada_typedef_depth = open_classes;
    swig4ada_forget_typedef_alignment();
  } else if (is_class_key == 4) {
    if (swig4ada_typedef_open && open_classes == swig4ada_typedef_depth)
      swig4ada_typedef_open = 0;     /* What it stated is kept for the action of its declaration. */
  }
  if (is_class_key > 2)
    is_class_key = 0;
  swig4ada_closed_class = 0;
  swig4ada_closed_enum = 0;
  swig4ada_after_enum_key = of_an_enum;
  if (of_an_enum)
    is_class_key = 0;
  swig4ada_after_class_key = is_class_key;
  if (is_class_key) {
    swig4ada_leading_packed = 0;
    swig4ada_leading_aligned = 0;
    swig4ada_leading_unfollowed = 0;
  }
}

/* The alignment which the text from 'from' up to 'to' states, in bytes, or -1 where it is no number which is a
   power of two (an expression, or a type). */
static int swig4ada_alignment(const char *from, const char *to) {
  char number[32];
  char *end = 0;
  long value;
  while (from < to && isspace((int) *from))
    from++;
  while (to > from && isspace((int) to[-1]))
    to--;
  if (from == to || (size_t) (to - from) >= sizeof(number) || !isdigit((int) *from))
    return -1;
  memcpy(number, from, (size_t) (to - from));
  number[to - from] = 0;
  value = strtol(number, &end, 0);
  while (*end == 'u' || *end == 'U' || *end == 'l' || *end == 'L')
    end++;
  if (*end || value <= 0 || value > 4096 || (value & (value - 1)))
    return -1;
  return (int) value;
}

void cparse_attribute(String *text, int is_alignas) {
  const char *c = Char(text);
  int packed = 0;
  int aligned = 0;
  int unfollowed = 0;

  if (is_alignas == 1) {
    /* '(16)', or '(double)'. */
    const char *last = strrchr(c, ')');
    int alignment = (*c == '(' && last) ? swig4ada_alignment(c + 1, last) : -1;
    if (alignment > 0)
      aligned = alignment;
    else
      unfollowed = 1;
  } else {
    /* '((packed, aligned (8)))': the names which stand within the two brackets, each with its arguments or without. */
    int depth = 0;
    while (*c) {
      if (*c == '(') {
        depth++;
        c++;
      } else if (*c == ')') {
        depth--;
        c++;
      } else if (*c == '"') {
        for (c++; *c && *c != '"'; c++) {
          if (*c == '\\' && c[1])
            c++;
        }
        if (*c)
          c++;
      } else if (depth == 2 && (isalpha((int) *c) || *c == '_')) {
        const char *word = c;
        size_t length;
        while (isalnum((int) *c) || *c == '_')
          c++;
        length = (size_t) (c - word);
        if ((length == 6 && strncmp(word, "packed", 6) == 0) || (length == 10 && strncmp(word, "__packed__", 10) == 0)) {
          packed = 1;
        } else if ((length == 7 && strncmp(word, "aligned", 7) == 0) || (length == 11 && strncmp(word, "__aligned__", 11) == 0)) {
          const char *open = c;
          while (isspace((int) *open))
            open++;
          if (*open == '(') {
            const char *close = open + 1;
            int within = 1;
            int alignment;
            for (; *close; close++) {
              if (*close == '(')
                within++;
              else if (*close == ')' && --within == 0)
                break;
            }
            alignment = swig4ada_alignment(open + 1, close);
            if (alignment > aligned)
              aligned = alignment;
            else if (alignment < 0)
              unfollowed = 1;
            c = *close ? close + 1 : close;
          } else if (aligned < 16) {
            aligned = 16;     /* With no number: the greatest alignment which the target has for a type. */
          }
        } else if ((length == 9 && strncmp(word, "ms_struct", 9) == 0) || (length == 13 && strncmp(word, "__ms_struct__", 13) == 0)
                   || (length == 20 && strncmp(word, "scalar_storage_order", 20) == 0)
                   || (length == 17 && strncmp(word, "no_unique_address", 17) == 0) || (length == 21 && strncmp(word, "__no_unique_address__", 21) == 0)) {
          unfollowed = 1;     /* Another layout, or another order of the bytes, than the module works out. */
        }
      } else {
        c++;
      }
    }
  }

  if (!packed && !aligned && !unfollowed)
    return;

  /* Of an enumeration: that it is packed is noted for it. An alignment of one is not followed, and is taken as
     that of a member is, below. One in the form of the standard is of an enumeration after its keyword alone. */
  if ((swig4ada_closed_enum && is_alignas != 2) || swig4ada_after_enum_key) {
    if (packed)
      swig4ada_enum_packed = 1;
    if (!aligned && !unfollowed)
      return;
  }

  /* One in the form of the standard ('[[gnu::packed]]', 2) is of a class where it follows its keyword alone: after the
     closing brace it is of what the class declares there. */
  if (swig4ada_closed_class && is_alignas != 2) {
    if (packed)
      SetFlag(swig4ada_closed_class, "ada:packed");
    if (aligned > GetInt(swig4ada_closed_class, "ada:align"))
      SetInt(swig4ada_closed_class, "ada:align", aligned);
    if (unfollowed)
      SetFlag(swig4ada_closed_class, "ada:unfollowed");
  } else if (swig4ada_after_class_key) {
    if (packed)
      swig4ada_leading_packed = 1;
    if (aligned > swig4ada_leading_aligned)
      swig4ada_leading_aligned = aligned;
    if (unfollowed)
      swig4ada_leading_unfollowed = 1;
  } else if (swig4ada_typedef_open && is_alignas != 1
	     && (swig4ada_open_bodies ? Len(swig4ada_open_bodies) : 0) == swig4ada_typedef_depth) {
    /* Of a typedef, which GCC aligns as it says. That it is packed says nothing of a typedef. */
    if (aligned)
      swig4ada_typedef_pending = aligned;
  } else if (swig4ada_open_bodies && Len(swig4ada_open_bodies)) {
    SetFlag(Getitem(swig4ada_open_bodies, Len(swig4ada_open_bodies) - 1), "ada:unfollowed");
  }
}

/* Called where a class ends, with what it declares: an alignment which an attribute of a typedef states of the
   name which the typedef gives the class ('typedef struct { ... } T __attribute__ ((aligned (16)));') makes a type
   which is aligned so and is of the size of the class, as a class which states its own alignment is not. The Ada
   module does not lay such a type out: the class is noted as one whose layout is not followed. */
static void swig4ada_take_typedef_alignment_of_class(Node *the_class) {
  int i;
  int stated = swig4ada_typedef_all;
  for (i = 0; i < SWIG4ADA_TYPEDEF_NAMES; i++)
    stated = stated || swig4ada_typedef_own[i];
  if (stated && the_class)
    SetFlag(the_class, "ada:unfollowed");
  swig4ada_forget_typedef_alignment();
}

/* Called by the action of a declaration: each name which a typedef declares takes the alignment which an attribute
   of the typedef stated. */
static void swig4ada_take_typedef_alignment(Node *first, String *storage) {
  if (first && storage && Strstr(storage, "typedef")) {
    Node *each;
    int name = 0;
    for (each = first; each; each = nextSibling(each), name++) {
      int own = name < SWIG4ADA_TYPEDEF_NAMES ? swig4ada_typedef_own[name] : 0;
      if (own)
	SetInt(each, "ada:align", own);
      else if (swig4ada_typedef_all)
	SetInt(each, "ada:align", swig4ada_typedef_all);
    }
  }
  swig4ada_forget_typedef_alignment();
}

/* Called where the node of an enumeration is made: it takes what an attribute said of it, and that a qualifier
   stood beside its definition ('swig4ada_enum_const', which is defined below, with 'cparse_qualifier'). */
static int swig4ada_enum_const;

static void swig4ada_take_enum_packing(Node *the_enum) {
  if (swig4ada_enum_packed && the_enum)
    SetFlag(the_enum, "ada:packed");
  if (swig4ada_enum_const && the_enum)
    SetFlag(the_enum, "ada:const");
  swig4ada_enum_packed = 0;
  swig4ada_enum_const = 0;
}

/* swig4ada: a parameter which is a function, with its name in brackets ('int (callback_fn) (void *detail)', of
   libcap). The grammar reads the brackets with the name as a function which takes a 'callback_fn', there being no
   telling a name from a type there, and the parameters which follow then make a function which returns that
   function, which neither C nor C++ has: so the one identifier is the name of the declarator. Upstream leaves it,
   and the parameter was of a type which no wrapper can declare ('declared as function returning a function'), in
   every language. This is asked of a declarator with no name which parameters follow: it returns the name where
   the declarator is a function of one parameter which is one identifier and no more, and null otherwise. */
static char *swig4ada_name_in_brackets(char *id, SwigType *type, ParmList *parms) {
  SwigType *taken;
  SwigType *alone;
  char *c;
  int same;

  if (id || !type || !parms || nextSibling(parms) || Getattr(parms, "name") || Getattr(parms, "value"))
    return 0;
  taken = Getattr(parms, "type");
  if (!taken || SwigType_type(taken) != T_USER)
    return 0;     /* 'int (int) (void *)': a type of the language is no name. */
  for (c = Char(taken); *c; c++) {
    if (!isalnum((unsigned char) *c) && *c != '_')
      return 0;     /* More than a name: 'struct X', 'ns::X', 'X<int>', a pointer. */
  }
  alone = NewStringEmpty();
  SwigType_add_function(alone, parms);
  same = Equal(alone, type);
  Delete(alone);
  return same ? Swig_copy_string(Char(taken)) : 0;
}

/* swig4ada: a qualifier beside the definition of a class or an enumeration, which upstream's grammar has no place
   for: ahead of the keyword ('typedef const struct _field { ... } field_t;', of S-Lang, and 'static const struct {
   ... } table [] = { ... };'), or after the closing brace ('typedef struct _g { ... } const g_t;'). Each was a syntax
   error, which ended the run, in every language. The scanner passes the word over ('swig4ada_qualifier' of
   'cscanner.c') and tells of it here: 'ahead' is 1 where it has seen, by reading ahead, that the definition of a
   class follows, and 2 for that of an enumeration; with 0 it asks whether the word follows the closing brace of a
   definition, which is so where this returns 1.

   What a definition with a tag declares so is of the constant type: the rule of the class, and of the enumeration,
   puts 'const' on the type of its declarators. One with no tag is named by what a typedef declares, so that name is
   of a constant type, and C has no name for the type less its qualifier: its node keeps the flag "ada:const", by
   which a module knows that no object of the type can be declared and then assigned. The Ada module alone reads it. */
static int swig4ada_const_ahead = 0;
static int swig4ada_enum_const = 0;

int cparse_qualifier(int is_const, int ahead) {
  if (ahead) {
    if (is_const && ahead == 1)
      swig4ada_const_ahead = 1;
    if (is_const && ahead == 2)
      swig4ada_enum_const = 1;
    return 1;
  }
  if (swig4ada_closed_class) {
    if (is_const)
      SetFlag(swig4ada_closed_class, "ada:const");
    return 1;
  }
  if (swig4ada_closed_enum && is_const)
    swig4ada_enum_const = 1;
  return swig4ada_closed_enum;
}

/* Called where a class opens, once its node is made: it takes what stood after its keyword. */
static void swig4ada_open_class(Node *the_class) {
  if (swig4ada_const_ahead)
    SetFlag(the_class, "ada:const");
  swig4ada_const_ahead = 0;
  if (swig4ada_leading_packed)
    SetFlag(the_class, "ada:packed");
  if (swig4ada_leading_aligned)
    SetInt(the_class, "ada:align", swig4ada_leading_aligned);
  if (swig4ada_leading_unfollowed)
    SetFlag(the_class, "ada:unfollowed");
  swig4ada_leading_packed = 0;
  swig4ada_leading_aligned = 0;
  swig4ada_leading_unfollowed = 0;
  if (!swig4ada_open_bodies)
    swig4ada_open_bodies = NewList();
  Append(swig4ada_open_bodies, the_class);
}

/* Called at the closing brace of a class: the packing which holds there is its own, and what the scanner passes
   over next is of the class. */
static void swig4ada_close_class(void) {
  if (!currentOuterClass)
    return;
  if (swig4ada_packing)
    SetInt(currentOuterClass, "ada:pack", swig4ada_packing);
  if (swig4ada_open_bodies && Len(swig4ada_open_bodies))
    Delitem(swig4ada_open_bodies, DOH_END);
  swig4ada_closed_class = currentOuterClass;
}

/* swig4ada: a nested class with no name is numbered among those of its outer class, in the order of their declaration
   ("unnamed_nested:number"), whether it is kept for the language module or left to the core, which names one of C
   that a member declares: a module names one which no member declares by its number, and the number is then the
   same in C as in C++, where each of them is kept. */
static int swig4ada_next_unnamed(void) {
  int number = GetInt(currentOuterClass, "ada:unnamed") + 1;
  SetInt(currentOuterClass, "ada:unnamed", number);
  return number;
}

/* swig4ada: in C, a structure or a union with no name which a member declares ('struct { short lo, hi; } parts;') is
   left in the tree with its declarators after it, for the core to name. One which is among the members of a class
   that is kept for the language module ('union { struct { short lo, hi; } parts; int whole; };', with no name and no
   member which declares it, see below) is not in the tree, so the core does not come to name it: it is kept on the
   node of that class in its turn, in the form which C++ has it in ("unnamed_nested", with the names and declarators
   of its members, its line and its place), in the order of the declarations, and those within it likewise. An
   enumeration which is declared within such a structure is of no scope in C: it is moved to the class which keeps the
   structure, from which 'swig4ada_enumerations_of' takes it. */
static void swig4ada_keep_unnamed_members(Node *outer) {
  Node *c = firstChild(outer);
  while (c) {
    Node *next = nextSibling(c);
    if (Equal(nodeType(c), "class") && Getattr(c, "nested:unnamed")) {
      List *kept = Getattr(outer, "unnamed_nested");
      List *declared = NewList();
      String *line = NewStringf("%d", Getline(c));
      int place = GetInt(c, "ada:member");
      int at = 0;
      if (!kept) {
	kept = NewList();
	Setattr(outer, "unnamed_nested", kept);
	Delete(kept);
	kept = Getattr(outer, "unnamed_nested");
      }
      while (next && Getattr(next, "nested:unnamedtype") == c) {
	Node *d = next;
	String *decl = Getattr(d, "decl");
	String *member = decl ? NewStringf("%s|%s", Getattr(d, "name"), decl) : NewStringf("%s|", Getattr(d, "name"));
	Append(declared, member);
	Delete(member);
	next = nextSibling(d);
	removeNode(d);
      }
      Setattr(c, "unnamed_nested:members", declared);
      Setattr(c, "unnamed_nested:line", line);
      SetInt(c, "unnamed_nested:member", place);
      Delattr(c, "nested:unnamed");
      Delete(declared);
      Delete(line);
      removeNode(c);
      swig4ada_keep_unnamed_members(c);
      {
	Node *e = firstChild(c);
	while (e) {
	  Node *after = nextSibling(e);
	  if (Equal(nodeType(e), "enum")) {
	    removeNode(e);
	    appendChild(outer, e);
	  }
	  e = after;
	}
      }
      while (at < Len(kept) && GetInt(Getitem(kept, at), "unnamed_nested:member") < place) {
	at++;
      }
      Insert(kept, at, c);
    }
    c = next;
  }
}

/* swig4ada: the enumerations which are declared within a class of C that is kept for the language module, taken out
   of it, as a list of siblings: they are handed to the outer class, as its members were, so that the core and the
   module meet them as they do one which is declared within a structure that has a name. */
static Node *swig4ada_enumerations_of(Node *kept) {
  Node *first = 0;
  Node *last = 0;
  Node *c = firstChild(kept);
  while (c) {
    Node *next = nextSibling(c);
    if (Equal(nodeType(c), "enum")) {
      removeNode(c);
      Delattr(c, "sym:name");      /* It is entered again, in the scope of the outer class, where a member of its type seeks it. */
      Delattr(c, "sym:symtab");
      if (last) {
	set_nextSibling(last, c);
	set_previousSibling(c, last);
      } else {
	first = c;
      }
      last = c;
    }
    c = next;
  }
  return first;
}

/* -----------------------------------------------------------------------------
 *                            Doxygen Comment Globals
 * ----------------------------------------------------------------------------- */
static String *currentDeclComment = NULL; /* Comment of C/C++ declaration. */

/* -----------------------------------------------------------------------------
 *                            Assist Functions
 * ----------------------------------------------------------------------------- */


 
/* Called by the parser (yyparse) when an error is found.*/
static void yyerror (const char *e) {
  (void)e;
}

static Node *new_node(const_String_or_char_ptr tag) {
  Node *n = Swig_cparse_new_node(tag);
  return n;
}

/* Copies a node.  Does not copy tree links or symbol table data (except for
   sym:name) */

static Node *copy_node(Node *n) {
  Node *nn;
  Iterator k;
  nn = NewHash();
  Setfile(nn,Getfile(n));
  Setline(nn,Getline(n));
  for (k = First(n); k.key; k = Next(k)) {
    String *ci;
    String *key = k.key;
    char *ckey = Char(key);
    if ((strcmp(ckey,"nextSibling") == 0) ||
	(strcmp(ckey,"previousSibling") == 0) ||
	(strcmp(ckey,"parentNode") == 0) ||
	(strcmp(ckey,"lastChild") == 0)) {
      continue;
    }
    if (Strncmp(key,"csym:",5) == 0) continue;
    /* We do copy sym:name.  For templates */
    if ((strcmp(ckey,"sym:name") == 0) || 
	(strcmp(ckey,"sym:weak") == 0) ||
	(strcmp(ckey,"sym:typename") == 0)) {
      String *ci = Copy(k.item);
      Setattr(nn,key, ci);
      Delete(ci);
      continue;
    }
    if (strcmp(ckey,"sym:symtab") == 0) {
      Setattr(nn,"sym:needs_symtab", "1");
    }
    /* We don't copy any other symbol table attributes */
    if (strncmp(ckey,"sym:",4) == 0) {
      continue;
    }
    /* If children.  We copy them recursively using this function */
    if (strcmp(ckey,"firstChild") == 0) {
      /* Copy children */
      Node *cn = k.item;
      while (cn) {
	Node *copy = copy_node(cn);
	appendChild(nn,copy);
	Delete(copy);
	cn = nextSibling(cn);
      }
      continue;
    }
    /* We don't copy the symbol table.  But we drop an attribute 
       requires_symtab so that functions know it needs to be built */

    if (strcmp(ckey,"symtab") == 0) {
      /* Node defined a symbol table. */
      Setattr(nn,"requires_symtab","1");
      continue;
    }
    /* Can't copy nodes */
    if (strcmp(ckey,"node") == 0) {
      continue;
    }
    if ((strcmp(ckey,"parms") == 0) || (strcmp(ckey,"pattern") == 0) || (strcmp(ckey,"throws") == 0)
	|| (strcmp(ckey,"kwargs") == 0)) {
      ParmList *pl = CopyParmList(k.item);
      Setattr(nn,key,pl);
      Delete(pl);
      continue;
    }
    if (strcmp(ckey,"nested:outer") == 0) { /* don't copy outer classes links, they will be updated later */
      Setattr(nn, key, k.item);
      continue;
    }
    /* defaultargs will be patched back in later in update_defaultargs() */
    if (strcmp(ckey,"defaultargs") == 0) {
      Setattr(nn, "needs_defaultargs", "1");
      continue;
    }
    /* C++20 constraint subtree must be deep copied: cparse_template_expand patches the subtree
       in place, so a shallow Copy() (which only duplicates the root hash) would alias the inner
       atom and requires-expression / requirement nodes between the primary and every instantiation,
       leaking the first instantiation's substitutions into all subsequent ones. */
    if (strcmp(ckey,"constraint") == 0) {
      Node *cs = copy_node((Node *)k.item);
      Setattr(nn, key, cs);
      Delete(cs);
      continue;
    }
    /* same for abstracts, which contains pointers to the source node children, and so will need to be patch too */
    if (strcmp(ckey,"abstracts") == 0) {
      SetFlag(nn, "needs_abstracts");
      continue;
    }
    /* Looks okay.  Just copy the data using Copy */
    ci = Copy(k.item);
    Setattr(nn, key, ci);
    Delete(ci);
  }
  return nn;
}

static void set_comment(Node *n, String *comment) {
  String *name;
  Parm *p;
  if (!n || !comment)
    return;

  if (Getattr(n, "doxygen"))
    Append(Getattr(n, "doxygen"), comment);
  else {
    Setattr(n, "doxygen", comment);
    /* This is the first comment, populate it with @params, if any */
    p = Getattr(n, "parms");
    while (p) {
      if (Getattr(p, "doxygen"))
	Printv(comment, "\n@param ", Getattr(p, "name"), Getattr(p, "doxygen"), NIL);
      p=nextSibling(p);
    }
  }
  
  /* Append same comment to every generated overload */
  name = Getattr(n, "name");
  if (!name)
    return;
  n = nextSibling(n);
  while (n && Getattr(n, "name") && Strcmp(Getattr(n, "name"), name) == 0) {
    Setattr(n, "doxygen", comment);
    n = nextSibling(n);
  }
}

/* -----------------------------------------------------------------------------
 *                              Variables
 * ----------------------------------------------------------------------------- */

static int cplus_mode  = 0;

/* C++ modes */

#define  CPLUS_PUBLIC    1
#define  CPLUS_PRIVATE   2
#define  CPLUS_PROTECTED 3

/* storage classes */

#define SWIG_STORAGE_CLASS_EXTERNC	0x0001
#define SWIG_STORAGE_CLASS_EXTERNCPP	0x0002
#define SWIG_STORAGE_CLASS_EXTERN	0x0004
#define SWIG_STORAGE_CLASS_STATIC	0x0008
#define SWIG_STORAGE_CLASS_TYPEDEF	0x0010
#define SWIG_STORAGE_CLASS_VIRTUAL	0x0020
#define SWIG_STORAGE_CLASS_FRIEND	0x0040
#define SWIG_STORAGE_CLASS_EXPLICIT	0x0080
#define SWIG_STORAGE_CLASS_CONSTEXPR	0x0100
#define SWIG_STORAGE_CLASS_THREAD_LOCAL	0x0200

/* Test if multiple bits are set in x. */
static int multiple_bits_set(unsigned x) { return (x & (x - 1)) != 0; }

static const char* storage_class_string(int c) {
  switch (c) {
    case SWIG_STORAGE_CLASS_EXTERNC:
      return "extern \"C\"";
    case SWIG_STORAGE_CLASS_EXTERNCPP:
      return "extern \"C++\"";
    case SWIG_STORAGE_CLASS_EXTERN:
      return "extern";
    case SWIG_STORAGE_CLASS_STATIC:
      return "static";
    case SWIG_STORAGE_CLASS_TYPEDEF:
      return "typedef";
    case SWIG_STORAGE_CLASS_VIRTUAL:
      return "virtual";
    case SWIG_STORAGE_CLASS_FRIEND:
      return "friend";
    case SWIG_STORAGE_CLASS_EXPLICIT:
      return "explicit";
    case SWIG_STORAGE_CLASS_CONSTEXPR:
      return "constexpr";
    case SWIG_STORAGE_CLASS_THREAD_LOCAL:
      return "thread_local";
  }
  assert(0);
  return "<unknown>";
}

/* include types */
static int   import_mode = 0;

void SWIG_cparse_set_compact_default_args(int defargs) {
  compact_default_args = defargs;
}

int SWIG_cparse_template_reduce(int treduce) {
  template_reduce = treduce;
  return treduce;  
}

/* -----------------------------------------------------------------------------
 *                           Assist functions
 * ----------------------------------------------------------------------------- */

static int promote_type(int t) {
  if (t <= T_UCHAR || t == T_CHAR || t == T_WCHAR) return T_INT;
  return t;
}

/* Perform type-promotion for binary operators */
static int promote(int t1, int t2) {
  t1 = promote_type(t1);
  t2 = promote_type(t2);
  return t1 > t2 ? t1 : t2;
}

static String *yyrename = 0;

/* Forward renaming operator */

static String *resolve_create_node_scope(String *cname, int is_class_definition, int *errored);


Hash *Swig_cparse_features(void) {
  static Hash   *features_hash = 0;
  if (!features_hash) features_hash = NewHash();
  return features_hash;
}

/* -----------------------------------------------------------------------------
 * feature_identifier_fix()
 *
 * If a template, return template with all template parameters fully resolved.
 *
 * This is a copy and modification of typemap_identifier_fix.
 * ----------------------------------------------------------------------------- */

static String *feature_identifier_fix(String *s) {
  String *tp = SwigType_istemplate_templateprefix(s);
  if (tp) {
    String *ts, *ta, *tq;
    ts = SwigType_templatesuffix(s);
    ta = SwigType_templateargs(s);
    tq = Swig_symbol_type_qualify(ta,0);
    Append(tp,tq);
    Append(tp,ts);
    Delete(ts);
    Delete(ta);
    Delete(tq);
    return tp;
  } else {
    return NewString(s);
  }
}

static void set_access_mode(Node *n) {
  if (cplus_mode == CPLUS_PUBLIC)
    Setattr(n, "access", "public");
  else if (cplus_mode == CPLUS_PROTECTED)
    Setattr(n, "access", "protected");
  else
    Setattr(n, "access", "private");
}

static void restore_access_mode(Node *n) {
  String *mode = Getattr(n, "access");
  if (Strcmp(mode, "private") == 0)
    cplus_mode = CPLUS_PRIVATE;
  else if (Strcmp(mode, "protected") == 0)
    cplus_mode = CPLUS_PROTECTED;
  else
    cplus_mode = CPLUS_PUBLIC;
}

/* Generate the symbol table name for an object */
/* This is a bit of a mess. Need to clean up */
static String *add_oldname = 0;



static String *make_name(Node *n, String *name,SwigType *decl) {
  String *made_name = 0;
  int destructor = name && (*(Char(name)) == '~');

  if (yyrename) {
    String *s = NewString(yyrename);
    Delete(yyrename);
    yyrename = 0;
    if (destructor  && (*(Char(s)) != '~')) {
      Insert(s,0,"~");
    }
    return s;
  }

  if (!name) return 0;

  if (parsing_template_declaration)
    SetFlag(n, "parsing_template_declaration");
  made_name = Swig_name_make(n, Namespaceprefix, name, decl, add_oldname);
  Delattr(n, "parsing_template_declaration");

  return made_name;
}

/* Generate an unnamed identifier */
static String *make_unnamed(void) {
  unnamed++;
  return NewStringf("$unnamed%d$",unnamed);
}

static int is_operator(String *name) {
  return Strncmp(name,"operator ", 9) == 0;
}

/* Classifier for the 'type' attribute of a parm reaching the templateparameter
 * 'parm' fallback with a name set.  Distinguishes a C++20 type-constraint
 * ('template<Numeric T>' / 'template<Printable... Ts>' / 'template<Pair<int> T>')
 * from a real non-type template parameter and from an undeclared identifier.
 * The "candidate concept-id" test (below) accepts a possibly variadic prefixed
 * scope qualified identifier (with or without template arguments) that names
 * neither a built in primitive nor an enum and carries no SwigType decoration (where
 * 'type' contains the template parameters in the examples below):
 *
 *   TPC_REMAP    candidate and the symbol resolves to a concept (for a
 *                template-id like 'Pair<int>' the bare prefix 'Pair' is the
 *                symbol that must resolve to a concept)
 *                -> rewrite the parm to 'typename T' (or 'v.typename Ts...')
 *                   and attach a concept-id constraint atom carrying the full
 *                   (possibly template-id) concept-id string
 *                Examples:
 *                  template<Numeric T>                  T cube(T x);
 *                  template<nest::Integral T>           T half(T x);
 *                  template<Numeric... Ts>              int count(Ts...);
 *                  template<std::convertible_to<int> T> T as_int(T x);    // template-id is a concept (and SWIG has parsed the concept definition)
 *                  template<Pair<int> T>                T first_int(T x); // template-id is a concept (not a class)
 *   TPC_KEEP     not a candidate, or the symbol resolves to a type (non-concept)
 *                (typedef, class, enum) -> leave as a non-type parameter
 *                Examples:
 *                  template<int N>                 int times_n(int x);  // primitive
 *                  template<unsigned long N>       int times_n(int x);  // multi word primitive
 *                  template<size_t N>              int times_n(int x);  // typedef'd alias
 *                  template<Color C>               int as_int();        // enum
 *                  template<MyClass *P>            void deref();        // decorated
 *                  template<std::convertible_to<int> T> T as_int(T x);  // template-id is a concept (and SWIG has NOT parsed the concept definition)
 *                  template<std::array<int,4> A>   int sum_array();     // template-id naming a class (not a concept)
 *   TPC_UNKNOWN  candidate but the symbol is not declared in the current
 *                scope -> the user almost certainly meant a concept that
 *                hasn't been made visible to SWIG - the action remaps anyway but should warn later.
 *                Examples:
 *                  template<Numeric T>                  T cube(T x);   // 'Numeric' not declared
 *                  template<MisspeltConcept T>          T f(T);        // typo
 *                  template<UndeclaredConcept<int> T>   T g(T);        // template-id, prefix unknown
 */
enum {
  TPC_KEEP = 0,
  TPC_REMAP = 1,
  TPC_UNKNOWN = 2
};
static int classify_template_param_type(const SwigType *type) {
  SwigType *probe;
  Node *n;
  String *templatetype;
  int verdict;
  if (!type || Len(type) == 0) return TPC_KEEP;
  /* Strip the variadic prefix - 'v.' is the only decoration we look past.  Any other
   * SwigType decoration (pointer, reference, array, qualifier, function, member pointer)
   * makes SwigType_issimple() false and falls into TPC_KEEP below. */
  probe = SwigType_isvariadic(type) ? SwigType_del_variadic(Copy(type)) : Copy(type);
  /* SwigType_type() maps every recognised primitive (including multi word forms like
   * 'unsigned int' / 'long long' and resolvable typedefs such as 'size_t') to a
   * non-T_USER code; T_USER means SWIG has no record of this name, which is exactly
   * the population we want to consider for a type-constraint remap.  Enums are
   * T_INT in SwigType_type, so SwigType_isenum() rejects them separately. */
  if (SwigType_type(probe) != T_USER ||
      SwigType_isenum(probe) ||
      !SwigType_issimple(probe)) {
    Delete(probe);
    return TPC_KEEP;
  }
  /* For a template-id concept-id like 'Pair<(int)>' or 'std::convertible_to<(int)>'
   * the concept declaration is registered under the bare template prefix.  Look that
   * up; for a probe that is not a template-id the prefix is the probe itself. */
  if (SwigType_istemplate(probe)) {
    String *prefix = SwigType_templateprefix(probe);
    n = Swig_symbol_clookup(prefix, 0);
    Delete(prefix);
  } else {
    n = Swig_symbol_clookup(probe, 0);
  }
  templatetype = n ? Getattr(n, "templatetype") : 0;
  if (templatetype && Equal(templatetype, "concept")) {
    verdict = TPC_REMAP;
  } else if (!n) {
    verdict = TPC_UNKNOWN;
  } else {
    verdict = TPC_KEEP;
  }
  Delete(probe);
  return verdict;
}

/* If the cdecl 'n' has any parameter whose type is 'auto' or 'Concept auto' (a C++20 abbreviated function template) replace
 * each such parm with an invented type template parameter (named '__dummy_auto_<N>__') and convert 'n' to a template node
 * carrying those typenames as templateparms.  When a concept type-constraint is present, attach it as a 'constraint' attribute
 * on the invented template parm. This lets the existing %template machinery work for abbreviated function templates.
 * Detection uses SwigType_isauto, which looks through any decoration prefix and recognises both the bare 'auto' base form and
 * the C++20 'auto.c(<id>)' constrained form.  The concept-id (if any) is read via SwigType_concept_name.
 * Returns 1 if a transformation happened, 0 otherwise. */
static int promote_abbreviated_template(Node *n) {
  ParmList *parms = Getattr(n, "parms");
  Parm *p;
  int auto_count = 0;
  ParmList *templateparms = 0;
  Parm *last_invented = 0;
  static int auto_cnt = 0;

  if (!parms)
    return 0;

  for (p = parms; p; p = nextSibling(p)) {
    SwigType *ty = Getattr(p, "type");
    if (SwigType_isauto(ty))
      auto_count++;
  }

  if (auto_count == 0)
    return 0;

  for (p = parms; p; p = nextSibling(p)) {
    SwigType *ty = Getattr(p, "type");
    String *concept_name;
    if (!ty || !SwigType_isauto(ty))
      continue;
    {
      String *invented_name = NewStringf("__dummy_auto_%d__", auto_cnt++);
      Parm *tp = NewParmWithoutFileLineInfo(NewString("typename"), invented_name);
      Setfile(tp, Getfile(n));
      Setline(tp, Getline(n));
      SetFlag(tp, "abbreviated_auto");
      concept_name = SwigType_concept_name(ty);
      if (concept_name) {
        Node *atom = Constraint_new_atom("concept-id");
        Setattr(atom, "type", concept_name);
        Setattr(tp, "constraint", atom);
      }
      /* Replace the 'auto' placeholder (and any 'c(<id>)' base) with the invented name,
       * preserving outer decoration so 'r.auto' -> 'r.__dummy_auto_N__',
       * 'r.q(const).auto.c(Numeric)' -> 'r.q(const).__dummy_auto_N__', etc. */
      Setattr(p, "type", SwigType_replace_auto_base(ty, invented_name));
      if (last_invented) {
        set_nextSibling(last_invented, tp);
      } else {
        templateparms = tp;
      }
      last_invented = tp;
      Delete(invented_name);
      Delete(concept_name);
    }
  }

  Setattr(n, "templatetype", nodeType(n));
  set_nodeType(n, "template");
  Setattr(n, "templateparms", templateparms);
  Setattr(n, "sym:typename", "1");
  return 1;
}

/* Return 1 if 'unqualified_id' is the terminal name of a base class of class 'cls', following
 * typedefs to the base class' own name (as Swig_make_inherit_list does).  A using declaration whose
 * unqualified-id names a base class this way could be an inheriting constructor, even when the
 * nested-name-specifier names the base through a typedef, eg 'using Alias::Base;' where Alias is a
 * typedef for the base Base. */
static int inheriting_ctor_base_match(Node *cls, String *unqualified_id) {
  static const char *baselists[3] = {"baselist", "protectedbaselist", "privatebaselist"};
  int i;
  for (i = 0; i < 3; i++) {
    List *bases = Getattr(cls, baselists[i]);
    int len = bases ? Len(bases) : 0;
    int j;
    for (j = 0; j < len; j++) {
      Node *s = Swig_symbol_clookup_resolve_typedef(Getitem(bases, j), 0);
      if (s && (Strcmp(nodeType(s), "class") == 0 || Strcmp(nodeType(s), "template") == 0)) {
	String *terminal = Swig_scopename_last(Getattr(s, "name"));
	String *base_terminal = SwigType_istemplate(terminal) ? SwigType_templateprefix(terminal) : terminal;
	int match = Equal(unqualified_id, base_terminal);
	if (base_terminal != terminal)
	  Delete(base_terminal);
	Delete(terminal);
	if (match)
	  return 1;
      }
    }
  }
  return 0;
}

/* Add declaration list to symbol table */
static int  add_only_one = 0;

static void add_symbols(Node *n) {
  String *decl;
  String *wrn = 0;

  while (n) {
    String *symname = 0;
    String *old_prefix = 0;
    Symtab *old_scope = 0;
    int isfriend = inclass && Strstr(Getattr(n, "storage"), "friend") != NULL;
    int iscdecl = Cmp(nodeType(n),"cdecl") == 0;
    int only_csymbol = 0;
    
    if (inclass) {
      String *name = Getattr(n, "name");
      if (isfriend) {
	/* Friends methods in a class are declared in the namespace enclosing the class (outer most class if a nested class) */
	String *prefix = name ? Swig_scopename_prefix(name) : 0;
	Node *outer = currentOuterClass;
	Symtab *namespace_symtab;
	old_prefix = Namespaceprefix;
	old_scope = Swig_symbol_current();

	assert(outer);
	while (Getattr(outer, "nested:outer")) {
	  outer = Getattr(outer, "nested:outer");
	}
	namespace_symtab = Getattr(outer, "sym:symtab");
	if (!namespace_symtab)
	  namespace_symtab = Getattr(outer, "unofficial:symtab");
	Swig_symbol_setscope(namespace_symtab);
	Namespaceprefix = Swig_symbol_qualifiedscopename(0);

	if (!prefix) {
	  /* To check - this should probably apply to operators too */
	  if (name && !is_operator(name) && Namespaceprefix) {
	    String *friendusing = NewStringf("using namespace %s;", Namespaceprefix);
	    Setattr(n, "friendusing", friendusing);
	    Delete(friendusing);
	  }
	} else {
	  /* Qualified friend declarations should not be possible as they are ignored in the parse tree */
	  assert(0);
	}
      } else if (Equal(nodeType(n), "using")) {
	String *uname = Getattr(n, "uname");
	String *nested_name_specifier = 0;
	String *unqualified_id = 0;
	Swig_scopename_split(uname, &nested_name_specifier, &unqualified_id);
        /* A note regarding C++ standards terminology when given a fully-qualified member W::X::Y::Z
         *   W::X::Y is the nested-name-specifier
         *   Y is the terminal name (c++23) or last component of the nested-name-specifier (pre c++23)
         *   Z is the unqualified-id
         *
         * Recognise a using declaration that could be an inheriting constructor, ie one that names a
	 * constructor of a base class. It is a candidate when either:
	 *  (a) the terminal name of the nested-name-specifier is the same as the unqualified-id, eg
	 *      using Base::Base;   using C<A>::C;   using base_type::base_type;
	 *  (b) the unqualified-id is the terminal name of a base class of the enclosing class, eg
	 *      using Alias::Base;   where Alias is a typedef for the base Base.
	 * Both are only candidates - whether the nested-name-specifier really names an immediate base class
	 * cannot be decided here as base classes are not resolved into nodes until Typepass::usingDeclaration,
         * which verifies the candidate as an inheriting constructor. */
	if (nested_name_specifier && currentOuterClass) {
	  String *terminal = Swig_scopename_last(nested_name_specifier);
	  String *terminal_name = SwigType_istemplate(terminal) ? SwigType_templateprefix(terminal) : Copy(terminal);
	  if (Equal(terminal_name, unqualified_id) || inheriting_ctor_base_match(currentOuterClass, unqualified_id)) {
	    /* Rename the node to the enclosing class so the symbol table registers it as a constructor of this
	     * class (reverted in typepass stage if inheriting constructor verification fails). */
	    Symtab *stab = Swig_symbol_current();
	    Setattr(n, "name", Getattr(stab, "name"));
	    SetFlag(n, "usingctor");
	  }
	  Delete(terminal_name);
	  Delete(terminal);
	}
      } else {
	/* for member functions, we need to remove the redundant
	   class scope if provided, as in
	   
	   struct Foo {
	   int Foo::method(int a);
	   };
	   
	*/
	String *prefix = name ? Swig_scopename_prefix(name) : 0;
	if (prefix) {
	  if (Classprefix && (Equal(prefix,Classprefix))) {
	    String *base = Swig_scopename_last(name);
	    Setattr(n,"name",base);
	    Delete(base);
	  }
	  Delete(prefix);
	}
      }
    }

    if (!isfriend && (inclass || extendmode)) {
      Setattr(n,"ismember","1");
    }

    if (extendmode) {
      if (!Getattr(n, "template"))
        SetFlag(n,"isextendmember");
    }

    if (!isfriend && inclass) {
      if ((cplus_mode != CPLUS_PUBLIC)) {
	only_csymbol = 1;
	if (cplus_mode == CPLUS_PROTECTED) {
	  Setattr(n,"access", "protected");
	  only_csymbol = !Swig_need_protected(n);
	} else {
	  Setattr(n,"access", "private");
	  /* private are needed only when they are pure virtuals - why? */
	  if ((Cmp(Getattr(n,"storage"),"virtual") == 0) && (Cmp(Getattr(n,"value"),"0") == 0)) {
	    only_csymbol = 0;
	  }
	  if (Cmp(nodeType(n),"destructor") == 0) {
	    /* Needed for "unref" feature */
	    only_csymbol = 0;
	  }
	}
      } else {
	Setattr(n, "access", "public");
      }
      /* swig4ada: a using declaration which names the constructors of a base class ('using Base::Base;') is taken as
	 public wherever it is written: C++ takes no account of its access, and each constructor which is inherited has
	 the access which it has in the base. Upstream gives one in a private part no symbol, so that no constructor is
	 inherited ('class XmpValue : public Value { using Value::Value; public: ...', of Exiv2), and a class which
	 inherits those in turn is warned of wrongly (329). */
      if (GetFlag(n, "usingctor")) {
	Setattr(n, "access", "public");
	only_csymbol = 0;
      }
    } else if (extendmode && !inclass) {
      Setattr(n, "access", "public");
    }

    if (Getattr(n,"sym:name")) {
      n = nextSibling(n);
      continue;
    }
    decl = Getattr(n,"decl");
    if (!SwigType_isfunction(decl)) {
      String *name = Getattr(n,"name");
      String *makename = Getattr(n,"parser:makename");
      if (iscdecl) {	
	String *storage = Getattr(n, "storage");
	if (Cmp(storage,"typedef") == 0) {
	  Setattr(n,"kind","typedef");
	} else {
	  SwigType *type = Getattr(n,"type");
	  String *value = Getattr(n,"value");
	  Setattr(n,"kind","variable");
	  if (value && Len(value)) {
	    Setattr(n,"hasvalue","1");
	  }
	  if (type) {
	    SwigType *ty;
	    SwigType *tmp = 0;
	    if (decl) {
	      ty = tmp = Copy(type);
	      SwigType_push(ty,decl);
	    } else {
	      ty = type;
	    }
	    if (storage && (Strstr(storage, "constexpr") || (Strstr(storage, "static") && !SwigType_ismutable(ty)))) {
	      SetFlag(n, "hasconsttype");
	    }
	    Delete(tmp);
	  }
	  if (!type) {
	    Printf(stderr,"notype name %s\n", name);
	  }
	}
      }
      Swig_features_get(Swig_cparse_features(), Namespaceprefix, name, 0, n);
      if (makename) {
	symname = make_name(n, makename,0);
        Delattr(n,"parser:makename"); /* temporary information, don't leave it hanging around */
      } else {
        makename = name;
	symname = make_name(n, makename,0);
      }
      
      if (!symname) {
	symname = Copy(Getattr(n,"unnamed"));
      }
      if (symname) {
	if (parsing_template_declaration)
	  SetFlag(n, "parsing_template_declaration");
	wrn = Swig_name_warning(n, Namespaceprefix, symname,0);
	Delattr(n, "parsing_template_declaration");
      }
    } else {
      String *name = Getattr(n,"name");
      SwigType *fdecl = Copy(decl);
      SwigType *fun = SwigType_pop_function(fdecl);
      if (iscdecl) {	
	Setattr(n,"kind","function");
      }
      
      Swig_features_get(Swig_cparse_features(),Namespaceprefix,name,fun,n);

      symname = make_name(n, name,fun);
      if (parsing_template_declaration)
	SetFlag(n, "parsing_template_declaration");
      wrn = Swig_name_warning(n, Namespaceprefix,symname,fun);
      Delattr(n, "parsing_template_declaration");
      
      Delete(fdecl);
      Delete(fun);
      
    }
    if (!symname) {
      n = nextSibling(n);
      continue;
    }

    if (GetFlag(n, "valueignored")) {
      SWIG_WARN_NODE_BEGIN(n);
      Swig_warning(WARN_PARSE_ASSIGNED_VALUE, Getfile(n), Getline(n), "Value assigned to %s not used due to limited parsing implementation.\n", SwigType_namestr(Getattr(n, "name")));
      SWIG_WARN_NODE_END(n);
    }

    if (cparse_cplusplus) {
      String *value = Getattr(n, "value");
      if (value && Strcmp(value, "delete") == 0) {
	/* C++11 deleted definition / deleted function */
        SetFlag(n,"deleted");
        SetFlag(n,"feature:ignore");
      }
      if (SwigType_isrvalue_reference(Getattr(n, "refqualifier"))) {
	/* Ignore rvalue ref-qualifiers by default
	 * Use Getattr instead of GetFlag to handle explicit ignore and explicit not ignore */
	if (!(Getattr(n, "feature:ignore") || Strncmp(symname, "$ignore", 7) == 0)) {
	  SWIG_WARN_NODE_BEGIN(n);
	  Swig_warning(WARN_TYPE_RVALUE_REF_QUALIFIER_IGNORED, Getfile(n), Getline(n),
	      "Method with rvalue ref-qualifier %s ignored.\n", Swig_name_decl(n));
	  SWIG_WARN_NODE_END(n);
	  SetFlag(n, "feature:ignore");
	}
      }
      if (Equal(Getattr(n, "type"), "auto")) {
	/* Ignore functions with an auto return type and no trailing return type
	 * Use Getattr instead of GetFlag to handle explicit ignore and explicit not ignore */
	if (!(Getattr(n, "feature:ignore") || Strncmp(symname, "$ignore", 7) == 0)) {
	  SWIG_WARN_NODE_BEGIN(n);
	  if (SwigType_isfunction(Getattr(n, "decl")))
	    Swig_warning(WARN_CPP14_AUTO, Getfile(n), Getline(n), "Unable to deduce auto return type for '%s' (ignored).\n", Swig_name_decl(n));
	  else
	    Swig_warning(WARN_CPP11_AUTO, Getfile(n), Getline(n), "Unable to deduce auto type for variable '%s' (ignored).\n", Swig_name_decl(n));
	  SWIG_WARN_NODE_END(n);
	  SetFlag(n, "feature:ignore");
	}
      }
    }
    if (only_csymbol || GetFlag(n, "feature:ignore") || Strncmp(symname, "$ignore", 7) == 0) {
      /* Only add to C symbol table and continue */
      Swig_symbol_add(0, n);
      if (!only_csymbol && !GetFlag(n, "feature:ignore")) {
	/* Print the warning attached to $ignore name, if any */
        char *c = Char(symname) + 7;
	if (strlen(c)) {
	  SWIG_WARN_NODE_BEGIN(n);
	  Swig_warning(0,Getfile(n), Getline(n), "%s\n",c+1);
	  SWIG_WARN_NODE_END(n);
	}
	/* If the symbol was ignored via "rename" and is visible, set also feature:ignore*/
	SetFlag(n, "feature:ignore");
      }
      if (!GetFlag(n, "feature:ignore") && Strcmp(symname,"$ignore") == 0) {
	/* Add feature:ignore if the symbol was explicitly ignored, regardless of visibility */
	SetFlag(n, "feature:ignore");
      }
    } else {
      Node *c;
      if ((wrn) && (Len(wrn))) {
	String *metaname = symname;
	if (!Getmeta(metaname,"already_warned")) {
	  SWIG_WARN_NODE_BEGIN(n);
	  Swig_warning(0,Getfile(n),Getline(n), "%s\n", wrn);
	  SWIG_WARN_NODE_END(n);
	  Setmeta(metaname,"already_warned","1");
	}
      }
      c = Swig_symbol_add(symname,n);

      if (c != n) {
	/* symbol conflict attempting to add in the new symbol */
	if (Getattr(n,"sym:weak")) {
	  Setattr(n,"sym:name",symname);
	} else {
	  Swig_symbol_conflict_warn(n, c, symname, inclass);
        }
      }
    }
    /* restore the class scope if needed */
    if (isfriend) {
      Swig_symbol_setscope(old_scope);
      if (old_prefix) {
	Delete(Namespaceprefix);
	Namespaceprefix = old_prefix;
      }
    }
    Delete(symname);

    if (add_only_one) return;
    n = nextSibling(n);
  }
}


/* add symbols a parse tree node copy */

static void add_symbols_copy(Node *n) {
  int    emode = 0;
  while (n) {
    if (Equal(nodeType(n), "access")) {
      String *kind = Getattr(n,"kind");
      if (Strcmp(kind,"public") == 0) {
	cplus_mode = CPLUS_PUBLIC;
      } else if (Strcmp(kind,"private") == 0) {
	cplus_mode = CPLUS_PRIVATE;
      } else if (Strcmp(kind,"protected") == 0) {
	cplus_mode = CPLUS_PROTECTED;
      }
      n = nextSibling(n);
      continue;
    }

    add_oldname = Getattr(n,"sym:name");
    if ((add_oldname) || (Getattr(n,"sym:needs_symtab"))) {
      int old_inclass = -1;
      int old_cplus_mode = cplus_mode;   /* swig4ada: restored after a nested class, whose default access is its own. */
      Node *oldCurrentOuterClass = 0;
      if (add_oldname) {
	DohIncref(add_oldname);
	/*  Disable this, it prevents %rename to work with templates */
	/* If already renamed, we used that name  */
	/*
	if (Strcmp(add_oldname, Getattr(n,"name")) != 0) {
	  Delete(yyrename);
	  yyrename = Copy(add_oldname);
	}
	*/
      }
      Delattr(n,"sym:needs_symtab");
      Delattr(n,"sym:name");

      add_only_one = 1;
      add_symbols(n);

      if (Getattr(n,"partialargs")) {
	Swig_symbol_cadd(Getattr(n,"partialargs"),n);
      }
      add_only_one = 0;
      if (Equal(nodeType(n), "class")) {
	/* add_symbols() above sets "sym:symtab", so "unofficial:symtab" is not required */
	old_inclass = inclass;
	oldCurrentOuterClass = currentOuterClass;
	inclass = 1;
	currentOuterClass = n;
	if (Strcmp(Getattr(n,"kind"),"class") == 0) {
	  cplus_mode = CPLUS_PRIVATE;
	} else {
	  cplus_mode = CPLUS_PUBLIC;
	}
      }
      if (Equal(nodeType(n), "extend")) {
	emode = cplus_mode;
	cplus_mode = CPLUS_PUBLIC;
      }

      if (Getattr(n, "requires_symtab")) {
	Swig_symbol_newscope();
	Swig_symbol_setscopename(Getattr(n, "name"));
	Delete(Namespaceprefix);
	Namespaceprefix = Swig_symbol_qualifiedscopename(0);
      }

      add_symbols_copy(firstChild(n));

      if (Equal(nodeType(n), "extend")) {
	cplus_mode = emode;
      }
      if (Getattr(n,"requires_symtab")) {
	Setattr(n,"symtab", Swig_symbol_popscope());
	Delattr(n,"requires_symtab");
	Delete(Namespaceprefix);
	Namespaceprefix = Swig_symbol_qualifiedscopename(0);
      }
      if (add_oldname) {
	Delete(add_oldname);
	add_oldname = 0;
      }
      if (Equal(nodeType(n), "class")) {
	inclass = old_inclass;
	currentOuterClass = oldCurrentOuterClass;
	/* swig4ada: the members of the class which hold this one keep the access which they were declared with (a
	   member of a template instance after a private nested structure was taken to be public, and given a wrapper). */
	cplus_mode = old_cplus_mode;
      }
    } else {
      if (Equal(nodeType(n), "extend")) {
	emode = cplus_mode;
	cplus_mode = CPLUS_PUBLIC;
      }
      add_symbols_copy(firstChild(n));
      if (Equal(nodeType(n), "extend")) {
	cplus_mode = emode;
      }
    }
    n = nextSibling(n);
  }
}

/* Add in the "defaultargs" attribute for functions in instantiated templates.
 * n should be any instantiated template (class or start of linked list of functions). */
static void update_defaultargs(Node *n) {
  if (n) {
    Node *firstdefaultargs = n;
    update_defaultargs(firstChild(n));
    n = nextSibling(n);
    /* recursively loop through nodes of all types, but all we really need are the overloaded functions */
    while (n) {
      update_defaultargs(firstChild(n));
      if (!Getattr(n, "defaultargs")) {
	if (Getattr(n, "needs_defaultargs")) {
	  Setattr(n, "defaultargs", firstdefaultargs);
	  Delattr(n, "needs_defaultargs");
	} else {
	  firstdefaultargs = n;
	}
      } else {
	/* Functions added in with %extend (for specialized template classes) will already have default args patched up */
	assert(Getattr(n, "defaultargs") == firstdefaultargs);
      }
      n = nextSibling(n);
    }
  }
}

/* Check a set of declarations to see if any are pure-abstract */

static List *pure_abstracts(Node *n) {
  List *abstracts = 0;
  while (n) {
    if (Cmp(nodeType(n),"cdecl") == 0) {
      String *decl = Getattr(n,"decl");
      if (SwigType_isfunction(decl)) {
	String *init = Getattr(n,"value");
	if (Cmp(init,"0") == 0) {
	  /* swig4ada: a form of fewer arguments, which is made for a default argument, is no function of C++, and is
	     not listed: a class which defines the function of all its arguments was taken for an abstract one. */
	  if (!Getattr(n,"defaultargs") && !Getattr(n,"needs_defaultargs")) {
	    if (!abstracts) {
	      abstracts = NewList();
	    }
	    Append(abstracts,n);
	  }
	  SetFlag(n,"abstract");
	}
      }
    } else if (Cmp(nodeType(n),"destructor") == 0) {
      if (Cmp(Getattr(n,"value"),"0") == 0) {
	if (!abstracts) {
	  abstracts = NewList();
	}
	Append(abstracts,n);
	SetFlag(n,"abstract");
      }
    }
    n = nextSibling(n);
  }
  return abstracts;
}

/* Recompute the "abstracts" attribute for the classes in instantiated templates, similarly to update_defaultargs() above. */
static void update_abstracts(Node *n) {
  for (; n; n = nextSibling(n)) {
    Node* const child = firstChild(n);
    if (!child)
      continue;

    update_abstracts(child);

    if (Getattr(n, "needs_abstracts")) {
      Setattr(n, "abstracts", pure_abstracts(child));
      Delattr(n, "needs_abstracts");
    }
  }
}

/* Make a classname */

static String *make_class_name(String *name) {
  String *nname = 0;
  String *prefix;
  if (Namespaceprefix) {
    nname= NewStringf("%s::%s", Namespaceprefix, name);
  } else {
    nname = NewString(name);
  }
  prefix = SwigType_istemplate_templateprefix(nname);
  if (prefix) {
    String *args, *qargs;
    args   = SwigType_templateargs(nname);
    qargs  = Swig_symbol_type_qualify(args,0);
    Append(prefix,qargs);
    Delete(nname);
    Delete(args);
    Delete(qargs);
    nname = prefix;
  }
  return nname;
}

/* Use typedef name as class name */

static void add_typedef_name(Node *n, Node *declnode, String *oldName, Symtab *cscope, String *scpname) {
  String *class_rename = 0;
  SwigType *decl = Getattr(declnode, "decl");
  if (!decl || !Len(decl)) {
    String *cname;
    String *tdscopename;
    String *class_scope = Swig_symbol_qualifiedscopename(cscope);
    String *name = Getattr(declnode, "name");
    cname = Copy(name);
    Setattr(n, "tdname", cname);
    tdscopename = class_scope ? NewStringf("%s::%s", class_scope, name) : Copy(name);
    class_rename = Getattr(n, "class_rename");
    if (class_rename && (Strcmp(class_rename, oldName) == 0))
      Setattr(n, "class_rename", NewString(name));
    if (!classes_typedefs) classes_typedefs = NewHash();
    if (!Equal(scpname, tdscopename) && !Getattr(classes_typedefs, tdscopename)) {
      Setattr(classes_typedefs, tdscopename, n);
    }
    Setattr(n, "decl", decl);
    Delete(class_scope);
    Delete(cname);
    Delete(tdscopename);
  }
}

/* If the class name is qualified.  We need to create or lookup namespace entries */

static Symtab *set_scope_to_global(void) {
  Symtab *symtab = Swig_symbol_global_scope();
  Swig_symbol_setscope(symtab);
  return symtab;
}
 
/* Remove the block braces, { and }, if the 'noblock' attribute is set.
 * Node *kw can be either a Hash or Parmlist. */
static String *remove_block(Node *kw, const String *inputcode) {
  String *modified_code = 0;
  while (kw) {
   String *name = Getattr(kw,"name");
   if (name && (Cmp(name,"noblock") == 0)) {
     char *cstr = Char(inputcode);
     int len = Len(inputcode);
     if (len && cstr[0] == '{') {
       --len; ++cstr; 
       if (len && cstr[len - 1] == '}') { --len; }
       /* we now remove the extra spaces */
       while (len && isspace((int)cstr[0])) { --len; ++cstr; }
       while (len && isspace((int)cstr[len - 1])) { --len; }
       modified_code = NewStringWithSize(cstr, len);
       break;
     }
   }
   kw = nextSibling(kw);
  }
  return modified_code;
}

/*
#define RESOLVE_DEBUG 1
*/
static Node *nscope = 0;
static Node *nscope_inner = 0;

/* Remove the scope prefix from cname and return the base name without the prefix.
 * The scopes required for the symbol name are resolved and/or created, if required.
 * For example AA::BB::CC as input returns CC and creates the namespace AA then inner 
 * namespace BB in the current scope. */
static String *resolve_create_node_scope(String *cname_in, int is_class_definition, int *errored) {
  Symtab *gscope = 0;
  Node *cname_node = 0;
  String *cname = cname_in;
  String *last = Swig_scopename_last(cname);
  nscope = 0;
  nscope_inner = 0;  
  *errored = 0;

  if (Strncmp(cname, "::", 2) == 0) {
    if (is_class_definition) {
      Swig_error(cparse_file, cparse_line, "Using the unary scope operator :: in class definition '%s' is invalid.\n", SwigType_namestr(cname));
      *errored = 1;
      return last;
    }
    cname = NewString(Char(cname) + 2);
  }
  if (is_class_definition) {
    /* Only lookup symbols which are in scope via a using declaration but not via a using directive.
       For example find y via 'using x::y' but not y via a 'using namespace x'. */
    cname_node = Swig_symbol_clookup_no_inherit(cname, 0);
    if (!cname_node) {
      Node *full_lookup_node = Swig_symbol_clookup(cname, 0);
      if (full_lookup_node) {
       /* This finds a symbol brought into scope via both a using directive and a using declaration. */
	Node *last_node = Swig_symbol_clookup_no_inherit(last, 0);
	if (last_node == full_lookup_node)
	  cname_node = last_node;
      }
    }
  } else {
    /* For %template, the template needs to be in scope via any means. */
    cname_node = Swig_symbol_clookup(cname, 0);
  }
#if RESOLVE_DEBUG
  if (!cname_node)
    Printf(stdout, "symbol does not yet exist (%d): [%s]\n", is_class_definition, cname_in);
  else
    Printf(stdout, "symbol does exist (%d): [%s]\n", is_class_definition, cname_in);
#endif

  if (cname_node) {
    /* The symbol has been defined already or is in another scope.
       If it is a weak symbol, it needs replacing and if it was brought into the current scope,
       the scope needs adjusting appropriately for the new symbol.
       Similarly for defined templates. */
    Symtab *symtab = Getattr(cname_node, "sym:symtab");
    Node *sym_weak = Getattr(cname_node, "sym:weak");
    if ((symtab && sym_weak) || Equal(nodeType(cname_node), "template")) {
      /* Check if the scope is the current scope */
      String *current_scopename = Swig_symbol_qualifiedscopename(0);
      String *found_scopename = Swig_symbol_qualifiedscopename(symtab);
      if (!current_scopename)
	current_scopename = NewString("");
      if (!found_scopename)
	found_scopename = NewString("");

      {
	int fail = 1;
	List *current_scopes = Swig_scopename_tolist(current_scopename);
	List *found_scopes = Swig_scopename_tolist(found_scopename);
        Iterator cit = First(current_scopes);
	Iterator fit = First(found_scopes);
#if RESOLVE_DEBUG
Printf(stdout, "comparing current: [%s] found: [%s]\n", current_scopename, found_scopename);
#endif
	for (; fit.item && cit.item; fit = Next(fit), cit = Next(cit)) {
	  String *current = cit.item;
	  String *found = fit.item;
#if RESOLVE_DEBUG
	  Printf(stdout, "  looping %s %s\n", current, found);
#endif
	  if (Strcmp(current, found) != 0)
	    break;
	}

	if (!cit.item) {
	  String *subscope = NewString("");
	  for (; fit.item; fit = Next(fit)) {
	    if (Len(subscope) > 0)
	      Append(subscope, "::");
	    Append(subscope, fit.item);
	  }
	  if (Len(subscope) > 0)
	    cname = NewStringf("%s::%s", subscope, last);
	  else
	    cname = Copy(last);
#if RESOLVE_DEBUG
	  Printf(stdout, "subscope to create: [%s] cname: [%s]\n", subscope, cname);
#endif
	  fail = 0;
	  Delete(subscope);
	} else {
	  if (is_class_definition) {
	    if (!fit.item) {
	      /* It is valid to define a new class with the same name as one forward declared in a parent scope */
	      fail = 0;
	    } else if (Swig_scopename_check(cname)) {
	      /* Classes defined with scope qualifiers must have a matching forward declaration in matching scope */
	      fail = 1;
	    } else {
	      /* This may let through some invalid cases */
	      fail = 0;
	    }
#if RESOLVE_DEBUG
	    Printf(stdout, "scope for class definition, fail: %d\n", fail);
#endif
	  } else {
#if RESOLVE_DEBUG
	    Printf(stdout, "no matching base scope for template\n");
#endif
	    fail = 1;
	  }
	}

	Delete(found_scopes);
	Delete(current_scopes);

	if (fail) {
	  String *cname_resolved = NewStringf("%s::%s", found_scopename, last);
	  Swig_error(cparse_file, cparse_line, "'%s' resolves to '%s' and was incorrectly instantiated in scope '%s' instead of within scope '%s'.\n",
	    SwigType_namestr(cname_in), SwigType_namestr(cname_resolved), SwigType_namestr(current_scopename), SwigType_namestr(found_scopename));
	  *errored = 1;
	  Delete(cname_resolved);
	}
      }

      Delete(current_scopename);
      Delete(found_scopename);
    }
  } else if (!is_class_definition) {
    /* A template instantiation requires a template to be found in scope */
    Swig_error(cparse_file, cparse_line, "Template '%s' undefined.\n", SwigType_namestr(cname_in));
    *errored = 1;
  }

  if (*errored)
    return last;

  if (Swig_scopename_check(cname) && !*errored) {
    Node   *ns;
    String *prefix = Swig_scopename_prefix(cname);
    if (Len(prefix) == 0) {
      String *base = Copy(last);
      /* Use the global scope, but we need to add a 'global' namespace.  */
      if (!gscope) gscope = set_scope_to_global();
      /* note that this namespace is not the "unnamed" one,
	 and we don't use Setattr(nscope,"name", ""),
	 because the unnamed namespace is private */
      nscope = new_node("namespace");
      Setattr(nscope,"symtab", gscope);;
      nscope_inner = nscope;
      Delete(last);
      return base;
    }
    /* Try to locate the scope */
    ns = Swig_symbol_clookup(prefix,0);
    if (!ns) {
      Swig_error(cparse_file, cparse_line, "Undefined scope '%s'\n", SwigType_namestr(prefix));
      *errored = 1;
    } else {
      Symtab *nstab = Getattr(ns,"symtab");
      if (!nstab) {
	Swig_error(cparse_file, cparse_line, "'%s' is not defined as a valid scope.\n", SwigType_namestr(prefix));
	*errored = 1;
	ns = 0;
      } else {
	/* Check if the node scope is the current scope */
	String *tname = Swig_symbol_qualifiedscopename(0);
	String *nname = Swig_symbol_qualifiedscopename(nstab);
	if (tname && (Strcmp(tname,nname) == 0)) {
	  ns = 0;
	  cname = Copy(last);
	}
	Delete(tname);
	Delete(nname);
      }
      if (ns) {
	/* we will try to create a new node using the namespaces we
	   can find in the scope name */
	List *scopes = Swig_scopename_tolist(prefix);
	String *sname;
	Iterator si;

	for (si = First(scopes); si.item; si = Next(si)) {
	  Node *ns1,*ns2;
	  sname = si.item;
	  ns1 = Swig_symbol_clookup(sname,0);
	  assert(ns1);
	  if (Strcmp(nodeType(ns1),"namespace") == 0) {
	    if (Getattr(ns1,"alias")) {
	      ns1 = Getattr(ns1,"namespace");
	    }
	  } else {
	    /* now this last part is a class */
	    si = Next(si);
	    /*  or a nested class tree, which is unrolled here */
	    for (; si.item; si = Next(si)) {
	      if (si.item) {
		Printf(sname,"::%s",si.item);
	      }
	    }
	    /* we get the 'inner' class */
	    nscope_inner = Swig_symbol_clookup(sname,0);
	    /* set the scope to the inner class */
	    Swig_symbol_setscope(Getattr(nscope_inner,"symtab"));
	    /* save the last namespace prefix */
	    Delete(Namespaceprefix);
	    Namespaceprefix = Swig_symbol_qualifiedscopename(0);
	    /* and return the node name, including the inner class prefix */
	    break;
	  }
	  /* here we just populate the namespace tree as usual */
	  ns2 = new_node("namespace");
	  Setattr(ns2,"name",sname);
	  Setattr(ns2,"symtab", Getattr(ns1,"symtab"));
	  add_symbols(ns2);
	  Swig_symbol_setscope(Getattr(ns1,"symtab"));
	  Delete(Namespaceprefix);
	  Namespaceprefix = Swig_symbol_qualifiedscopename(0);
	  if (nscope_inner) {
	    if (Getattr(nscope_inner,"symtab") != Getattr(ns2,"symtab")) {
	      appendChild(nscope_inner,ns2);
	      Delete(ns2);
	    }
	  }
	  nscope_inner = ns2;
	  if (!nscope) nscope = ns2;
	}
	cname = Copy(last);
	Delete(scopes);
      }
    }
    Delete(prefix);
  }
  Delete(last);

  return cname;
}
 
/* look for simple typedef name in typedef list */
static String *try_to_find_a_name_for_unnamed_structure(const String *storage, Node *decls) {
  String *name = 0;
  Node *n = decls;
  if (storage && Equal(storage, "typedef")) {
    for (; n; n = nextSibling(n)) {
      if (!Len(Getattr(n, "decl"))) {
	name = Copy(Getattr(n, "name"));
	break;
      }
    }
  }
  return name;
}

/* swig4ada: the name which a typedef gives an enumeration: that of the first declarator which declares the enumeration
   itself, and not a pointer to one or an array of them ('typedef enum { A, B } *Kind_ptr, Kind;' is 'Kind'), or null.
   Upstream takes the first declarator, whatever it declares, so that a pointer was bound as the enumeration. The
   string is a new one. */

static String *swig4ada_name_of_a_typedef_enum(const String *storage, const char *first_name, SwigType *first_decl, Node *more) {
  Node *n = more;
  if (!storage || !Equal(storage, "typedef"))
    return 0;
  if (first_name && !Len(first_decl))
    return NewString(first_name);
  for (; n; n = nextSibling(n)) {
    if (Getattr(n, "name") && !Len(Getattr(n, "decl")))
      return Copy(Getattr(n, "name"));
  }
  return 0;
}

/* traverse copied tree segment, and update outer class links*/
static void update_nested_classes(Node *n)
{
  Node *c = firstChild(n);
  while (c) {
    if (Getattr(c, "nested:outer"))
      Setattr(c, "nested:outer", n);
    update_nested_classes(c);
    c = nextSibling(c);
  }
}

/* -----------------------------------------------------------------------------
 * mark_nested_ignore()
 *
 * Mark the type definitions nested inside an ignored nested class (such as a nested
 * enum or class) to be ignored too, so that the target languages treat references to
 * them the same as when the nested class was a forward declaration. Function and
 * variable declarations (cdecl) are left alone, so that, for example, a method brought
 * into a derived class by a using declaration is still wrapped.
 * ----------------------------------------------------------------------------- */

static void mark_nested_ignore(Node *n, int set_nested_ignore) {
  Node *c;
  for (c = firstChild(n); c; c = nextSibling(c)) {
    if (!Equal(nodeType(c), "cdecl")) {
      SetFlag(c, "feature:ignore");
      if (set_nested_ignore)
        SetFlag(c, "nested:ignore");
    }
    mark_nested_ignore(c, set_nested_ignore);
  }
}

/* -----------------------------------------------------------------------------
 * nested_forward_declaration()
 *
 * Nested struct handling for C++ code if the nested classes are disabled.
 * Create the nested class/struct/union as a forward declaration.
 * ----------------------------------------------------------------------------- */

static Node *nested_forward_declaration(const String *storage, const String *kind, String *sname, String *name, Node *cpp_opt_declarators) {
  Node *nn = 0;

  if (sname) {
    /* Add forward declaration of the nested type */
    Node *n = new_node("classforward");
    Setattr(n, "kind", kind);
    Setattr(n, "name", sname);
    Setattr(n, "storage", storage);
    Setattr(n, "sym:weak", "1");
    SetFlag(n, "nested:forward");
    add_symbols(n);
    nn = n;
  }

  /* Add any variable instances. Also add in any further typedefs of the nested type.
     Note that anonymous typedefs (eg typedef struct {...} a, b;) are treated as class forward declarations */
  if (cpp_opt_declarators) {
    int storage_typedef = (storage && Equal(storage, "typedef"));
    int variable_of_anonymous_type = !sname && !storage_typedef;
    if (!variable_of_anonymous_type) {
      int anonymous_typedef = !sname && storage_typedef;
      Node *n = cpp_opt_declarators;
      SwigType *type = name;
      while (n) {
	Setattr(n, "type", type);
	Setattr(n, "storage", storage);
	if (anonymous_typedef) {
	  Setattr(n, "nodeType", "classforward");
	  Setattr(n, "sym:weak", "1");
	}
	n = nextSibling(n);
      }
      add_symbols(cpp_opt_declarators);

      if (nn) {
	set_nextSibling(nn, cpp_opt_declarators);
      } else {
	nn = cpp_opt_declarators;
      }
    }
  }

  if (!currentOuterClass || !GetFlag(currentOuterClass, "nested")) {
    if (nn && Equal(nodeType(nn), "classforward")) {
      Node *n = nn;
      if (!GetFlag(n, "feature:ignore")) {
	SWIG_WARN_NODE_BEGIN(n);
	Swig_warning(WARN_PARSE_NAMED_NESTED_CLASS, cparse_file, cparse_line, "Nested %s not currently supported (%s ignored)\n", kind, SwigType_namestr(sname ? sname : name));
	SWIG_WARN_NODE_END(n);
      }
    } else {
      Swig_warning(WARN_PARSE_UNNAMED_NESTED_CLASS, cparse_file, cparse_line, "Nested %s not currently supported (ignored).\n", kind);
      if (currentOuterClass)
	SetFlag(currentOuterClass, "has_unnamed_member");
    }
  }

  return nn;
}


Node *Swig_cparse(File *f) {
  scanner_file(f);
  top = 0;
  if (yyparse() == 2) {
    Swig_error(cparse_file, cparse_line, "Parser exceeded stack depth or ran out of memory\n");
    Exit(EXIT_FAILURE);
  }
  return (Node *)top;
}

static void single_new_feature(const char *featurename, String *val, Hash *featureattribs, char *declaratorid, SwigType *type, ParmList *declaratorparms, String *qualifier) {
  String *fname;
  String *name;
  String *fixname;
  SwigType *t = Copy(type);

  /* Printf(stdout, "single_new_feature: [%s] [%s] [%s] [%s] [%s] [%s]\n", featurename, val, declaratorid, t, ParmList_str_defaultargs(declaratorparms), qualifier); */

  fname = NewStringf("feature:%s",featurename);
  if (declaratorid) {
    fixname = feature_identifier_fix(declaratorid);
  } else {
    fixname = NewStringEmpty();
  }
  if (Namespaceprefix) {
    name = NewStringf("%s::%s",Namespaceprefix, fixname);
  } else {
    name = fixname;
  }

  if (declaratorparms) Setmeta(val,"parms",declaratorparms);
  if (!Len(t)) t = 0;
  if (t) {
    if (qualifier) SwigType_push(t,qualifier);
    if (SwigType_isfunction(t)) {
      SwigType *decl = SwigType_pop_function(t);
      if (SwigType_ispointer(t)) {
	String *nname = NewStringf("*%s",name);
	Swig_feature_set(Swig_cparse_features(), nname, decl, fname, val, featureattribs);
	Delete(nname);
      } else {
	Swig_feature_set(Swig_cparse_features(), name, decl, fname, val, featureattribs);
      }
      Delete(decl);
    } else if (SwigType_ispointer(t)) {
      String *nname = NewStringf("*%s",name);
      Swig_feature_set(Swig_cparse_features(),nname,0,fname,val, featureattribs);
      Delete(nname);
    }
  } else {
    /* Global feature, that is, feature not associated with any particular symbol */
    Swig_feature_set(Swig_cparse_features(),name,0,fname,val, featureattribs);
  }
  Delete(fname);
  Delete(name);
}

/* Add a new feature to the Hash. Additional features are added if the feature has a parameter list (declaratorparms)
 * and one or more of the parameters have a default argument. An extra feature is added for each defaulted parameter,
 * simulating the equivalent overloaded method. */
static void new_feature(const char *featurename, String *val, Hash *featureattribs, char *declaratorid, SwigType *type, ParmList *declaratorparms, String *qualifier) {

  ParmList *declparms = declaratorparms;

  /* remove the { and } braces if the noblock attribute is set */
  String *newval = remove_block(featureattribs, val);
  val = newval ? newval : val;

  /* Add the feature */
  single_new_feature(featurename, val, featureattribs, declaratorid, type, declaratorparms, qualifier);

  /* Add extra features if there are default parameters in the parameter list */
  if (type) {
    while (declparms) {
      if (ParmList_has_defaultargs(declparms)) {

        /* Create a parameter list for the new feature by copying all
           but the last (defaulted) parameter */
        ParmList* newparms = CopyParmListMax(declparms, ParmList_len(declparms)-1);

        /* Create new declaration - with the last parameter removed */
        SwigType *newtype = Copy(type);
        Delete(SwigType_pop_function(newtype)); /* remove the old parameter list from newtype */
        SwigType_add_function(newtype,newparms);

        single_new_feature(featurename, Copy(val), featureattribs, declaratorid, newtype, newparms, qualifier);
        declparms = newparms;
      } else {
        declparms = 0;
      }
    }
  }
}

/* check if a function declaration is a plain C object */
static int is_cfunction(Node *n) {
  if (!cparse_cplusplus || cparse_externc)
    return 1;
  if (Swig_storage_isexternc(n)) {
    return 1;
  }
  return 0;
}

/* If the Node is a function with parameters, check to see if any of the parameters
 * have default arguments. If so create a new function for each defaulted argument. 
 * The additional functions form a linked list of nodes with the head being the original Node n. */
static void default_arguments(Node *n) {
  Node *function = n;

  if (function) {
    ParmList *varargs = Getattr(function,"feature:varargs");
    if (varargs) {
      /* Handles the %varargs directive by looking for "feature:varargs" and 
       * substituting ... with an alternative set of arguments.  */
      Parm     *p = Getattr(function,"parms");
      Parm     *pp = 0;
      while (p) {
	SwigType *t = Getattr(p,"type");
	if (Strcmp(t,"v(...)") == 0) {
	  if (pp) {
	    ParmList *cv = Copy(varargs);
	    set_nextSibling(pp,cv);
	    Delete(cv);
	  } else {
	    ParmList *cv =  Copy(varargs);
	    Setattr(function,"parms", cv);
	    Delete(cv);
	  }
	  break;
	}
	pp = p;
	p = nextSibling(p);
      }
    }

    /* Do not add in functions if kwargs is being used or if user wants old default argument wrapping
       (one wrapped method per function irrespective of number of default arguments) */
    if (compact_default_args 
	|| is_cfunction(function) 
	|| GetFlag(function,"feature:compactdefaultargs") 
	|| (GetFlag(function,"feature:kwargs") && kwargs_supported)) {
      ParmList *p = Getattr(function,"parms");
      if (p) 
        Setattr(p,"compactdefargs", "1"); /* mark parameters for special handling */
      function = 0; /* don't add in extra methods */
    }
  }

  while (function) {
    ParmList *parms = Getattr(function,"parms");
    if (ParmList_has_defaultargs(parms)) {

      /* Create a parameter list for the new function by copying all
         but the last (defaulted) parameter */
      ParmList* newparms = CopyParmListMax(parms,ParmList_len(parms)-1);

      /* Create new function and add to symbol table */
      {
	SwigType *ntype = Copy(nodeType(function));
	char *cntype = Char(ntype);
        Node *new_function = new_node(ntype);
        SwigType *decl = Copy(Getattr(function,"decl"));
        int constqualifier = SwigType_isconst(decl);
	String *ccode = Copy(Getattr(function,"code"));
	String *cstorage = Copy(Getattr(function,"storage"));
	String *cvalue = Copy(Getattr(function,"value"));
	SwigType *ctype = Copy(Getattr(function,"type"));
	String *cthrow = Copy(Getattr(function,"throw"));

        Delete(SwigType_pop_function(decl)); /* remove the old parameter list from decl */
        SwigType_add_function(decl,newparms);
        if (constqualifier)
          SwigType_add_qualifier(decl,"const");

        Setattr(new_function,"name", Getattr(function,"name"));
        Setattr(new_function,"code", ccode);
        Setattr(new_function,"decl", decl);
        Setattr(new_function,"parms", newparms);
        Setattr(new_function,"storage", cstorage);
        Setattr(new_function,"value", cvalue);
        Setattr(new_function,"type", ctype);
        Setattr(new_function,"throw", cthrow);

	Delete(ccode);
	Delete(cstorage);
	Delete(cvalue);
	Delete(ctype);
	Delete(cthrow);
	Delete(decl);

        {
          Node *throws = Getattr(function,"throws");
	  ParmList *pl = CopyParmList(throws);
          if (throws) Setattr(new_function,"throws",pl);
	  Delete(pl);
        }

        /* copy specific attributes for global (or in a namespace) template functions - these are not class template methods */
        if (strcmp(cntype,"template") == 0) {
          Node *templatetype = Getattr(function,"templatetype");
          Node *symtypename = Getattr(function,"sym:typename");
          Parm *templateparms = Getattr(function,"templateparms");
          if (templatetype) {
	    Node *tmp = Copy(templatetype);
	    Setattr(new_function,"templatetype",tmp);
	    Delete(tmp);
	  }
          if (symtypename) {
	    Node *tmp = Copy(symtypename);
	    Setattr(new_function,"sym:typename",tmp);
	    Delete(tmp);
	  }
          if (templateparms) {
	    Parm *tmp = CopyParmList(templateparms);
	    Setattr(new_function,"templateparms",tmp);
	    Delete(tmp);
	  }
        } else if (strcmp(cntype,"constructor") == 0) {
          /* only copied for constructors as this is not a user defined feature - it is hard coded in the parser */
          if (GetFlag(function,"feature:new")) SetFlag(new_function,"feature:new");
        }

        add_symbols(new_function);
        /* mark added functions as ones with overloaded parameters and point to the parsed method */
        Setattr(new_function,"defaultargs", n);

        /* Point to the new function, extending the linked list */
        set_nextSibling(function, new_function);
	Delete(new_function);
        function = new_function;
	
	Delete(ntype);
      }
    } else {
      function = 0;
    }
  }
}

/* -----------------------------------------------------------------------------
 * mark_nodes_as_extend()
 *
 * Used by the %extend to mark subtypes with "feature:extend".
 * template instances declared within %extend are skipped
 * ----------------------------------------------------------------------------- */

static void mark_nodes_as_extend(Node *n) {
  for (; n; n = nextSibling(n)) {
    if (Getattr(n, "template") && Strcmp(nodeType(n), "class") == 0)
      continue;
    /* Fix me: extend is not a feature. Replace with isextendmember? */
    Setattr(n, "feature:extend", "1");
    mark_nodes_as_extend(firstChild(n));
  }
}

/* -----------------------------------------------------------------------------
 * add_qualifier_to_declarator()
 *
 * Normally the qualifier is pushed on to the front of the type.
 * Adding a qualifier to a pointer to member function is a special case.
 * For example       : typedef double (Cls::*pmf)(void) const;
 * The qualifier is  : q(const).
 * The declarator is : m(Cls).f(void).
 * We need           : m(Cls).q(const).f(void).
 * ----------------------------------------------------------------------------- */

static String *add_qualifier_to_declarator(SwigType *type, SwigType *qualifier) {
  int is_pointer_to_member_function = 0;
  String *decl = Copy(type);
  String *poppedtype = NewString("");
  assert(qualifier);

  while (decl) {
    if (SwigType_ismemberpointer(decl)) {
      String *memberptr = SwigType_pop(decl);
      if (SwigType_isfunction(decl)) {
	is_pointer_to_member_function = 1;
	SwigType_push(decl, qualifier);
	SwigType_push(decl, memberptr);
	Insert(decl, 0, poppedtype);
	Delete(memberptr);
	break;
      } else {
	Append(poppedtype, memberptr);
      }
      Delete(memberptr);
    } else {
      String *popped = SwigType_pop(decl);
      if (!popped)
	break;
      Append(poppedtype, popped);
      Delete(popped);
    }
  }

  if (!is_pointer_to_member_function) {
    Delete(decl);
    decl = Copy(type);
    SwigType_push(decl, qualifier);
  }

  Delete(poppedtype);
  return decl;
}


#line 2627 "CParse/parser.c"

# ifndef YY_CAST
#  ifdef __cplusplus
#   define YY_CAST(Type, Val) static_cast<Type> (Val)
#   define YY_REINTERPRET_CAST(Type, Val) reinterpret_cast<Type> (Val)
#  else
#   define YY_CAST(Type, Val) ((Type) (Val))
#   define YY_REINTERPRET_CAST(Type, Val) ((Type) (Val))
#  endif
# endif
# ifndef YY_NULLPTR
#  if defined __cplusplus
#   if 201103L <= __cplusplus
#    define YY_NULLPTR nullptr
#   else
#    define YY_NULLPTR 0
#   endif
#  else
#   define YY_NULLPTR ((void*)0)
#  endif
# endif

#include "parser.h"
/* Symbol kind.  */
enum yysymbol_kind_t
{
  YYSYMBOL_YYEMPTY = -2,
  YYSYMBOL_YYEOF = 0,                      /* END  */
  YYSYMBOL_YYerror = 1,                    /* error  */
  YYSYMBOL_YYUNDEF = 2,                    /* "invalid token"  */
  YYSYMBOL_ID = 3,                         /* ID  */
  YYSYMBOL_HBLOCK = 4,                     /* HBLOCK  */
  YYSYMBOL_POUND = 5,                      /* POUND  */
  YYSYMBOL_STRING = 6,                     /* STRING  */
  YYSYMBOL_WSTRING = 7,                    /* WSTRING  */
  YYSYMBOL_INCLUDE = 8,                    /* INCLUDE  */
  YYSYMBOL_IMPORT = 9,                     /* IMPORT  */
  YYSYMBOL_INSERT = 10,                    /* INSERT  */
  YYSYMBOL_CHARCONST = 11,                 /* CHARCONST  */
  YYSYMBOL_WCHARCONST = 12,                /* WCHARCONST  */
  YYSYMBOL_NUM_INT = 13,                   /* NUM_INT  */
  YYSYMBOL_NUM_DOUBLE = 14,                /* NUM_DOUBLE  */
  YYSYMBOL_NUM_FLOAT = 15,                 /* NUM_FLOAT  */
  YYSYMBOL_NUM_LONGDOUBLE = 16,            /* NUM_LONGDOUBLE  */
  YYSYMBOL_NUM_UNSIGNED = 17,              /* NUM_UNSIGNED  */
  YYSYMBOL_NUM_LONG = 18,                  /* NUM_LONG  */
  YYSYMBOL_NUM_ULONG = 19,                 /* NUM_ULONG  */
  YYSYMBOL_NUM_LONGLONG = 20,              /* NUM_LONGLONG  */
  YYSYMBOL_NUM_ULONGLONG = 21,             /* NUM_ULONGLONG  */
  YYSYMBOL_NUM_BOOL = 22,                  /* NUM_BOOL  */
  YYSYMBOL_TYPEDEF = 23,                   /* TYPEDEF  */
  YYSYMBOL_TYPE_INT = 24,                  /* TYPE_INT  */
  YYSYMBOL_TYPE_UNSIGNED = 25,             /* TYPE_UNSIGNED  */
  YYSYMBOL_TYPE_SHORT = 26,                /* TYPE_SHORT  */
  YYSYMBOL_TYPE_LONG = 27,                 /* TYPE_LONG  */
  YYSYMBOL_TYPE_FLOAT = 28,                /* TYPE_FLOAT  */
  YYSYMBOL_TYPE_DOUBLE = 29,               /* TYPE_DOUBLE  */
  YYSYMBOL_TYPE_CHAR = 30,                 /* TYPE_CHAR  */
  YYSYMBOL_TYPE_WCHAR = 31,                /* TYPE_WCHAR  */
  YYSYMBOL_TYPE_VOID = 32,                 /* TYPE_VOID  */
  YYSYMBOL_TYPE_SIGNED = 33,               /* TYPE_SIGNED  */
  YYSYMBOL_TYPE_BOOL = 34,                 /* TYPE_BOOL  */
  YYSYMBOL_TYPE_COMPLEX = 35,              /* TYPE_COMPLEX  */
  YYSYMBOL_TYPE_NON_ISO_INT8 = 36,         /* TYPE_NON_ISO_INT8  */
  YYSYMBOL_TYPE_NON_ISO_INT16 = 37,        /* TYPE_NON_ISO_INT16  */
  YYSYMBOL_TYPE_NON_ISO_INT32 = 38,        /* TYPE_NON_ISO_INT32  */
  YYSYMBOL_TYPE_NON_ISO_INT64 = 39,        /* TYPE_NON_ISO_INT64  */
  YYSYMBOL_LPAREN = 40,                    /* LPAREN  */
  YYSYMBOL_RPAREN = 41,                    /* RPAREN  */
  YYSYMBOL_COMMA = 42,                     /* COMMA  */
  YYSYMBOL_SEMI = 43,                      /* SEMI  */
  YYSYMBOL_EXTERN = 44,                    /* EXTERN  */
  YYSYMBOL_LBRACE = 45,                    /* LBRACE  */
  YYSYMBOL_RBRACE = 46,                    /* RBRACE  */
  YYSYMBOL_PERIOD = 47,                    /* PERIOD  */
  YYSYMBOL_ELLIPSIS = 48,                  /* ELLIPSIS  */
  YYSYMBOL_CONST_QUAL = 49,                /* CONST_QUAL  */
  YYSYMBOL_VOLATILE = 50,                  /* VOLATILE  */
  YYSYMBOL_REGISTER = 51,                  /* REGISTER  */
  YYSYMBOL_STRUCT = 52,                    /* STRUCT  */
  YYSYMBOL_UNION = 53,                     /* UNION  */
  YYSYMBOL_EQUAL = 54,                     /* EQUAL  */
  YYSYMBOL_SIZEOF = 55,                    /* SIZEOF  */
  YYSYMBOL_ALIGNOF = 56,                   /* ALIGNOF  */
  YYSYMBOL_MODULE = 57,                    /* MODULE  */
  YYSYMBOL_LBRACKET = 58,                  /* LBRACKET  */
  YYSYMBOL_RBRACKET = 59,                  /* RBRACKET  */
  YYSYMBOL_BEGINFILE = 60,                 /* BEGINFILE  */
  YYSYMBOL_ENDOFFILE = 61,                 /* ENDOFFILE  */
  YYSYMBOL_CONSTANT = 62,                  /* CONSTANT  */
  YYSYMBOL_RENAME = 63,                    /* RENAME  */
  YYSYMBOL_NAMEWARN = 64,                  /* NAMEWARN  */
  YYSYMBOL_EXTEND = 65,                    /* EXTEND  */
  YYSYMBOL_PRAGMA = 66,                    /* PRAGMA  */
  YYSYMBOL_FEATURE = 67,                   /* FEATURE  */
  YYSYMBOL_VARARGS = 68,                   /* VARARGS  */
  YYSYMBOL_ENUM = 69,                      /* ENUM  */
  YYSYMBOL_CLASS = 70,                     /* CLASS  */
  YYSYMBOL_TYPENAME = 71,                  /* TYPENAME  */
  YYSYMBOL_PRIVATE = 72,                   /* PRIVATE  */
  YYSYMBOL_PUBLIC = 73,                    /* PUBLIC  */
  YYSYMBOL_PROTECTED = 74,                 /* PROTECTED  */
  YYSYMBOL_COLON = 75,                     /* COLON  */
  YYSYMBOL_STATIC = 76,                    /* STATIC  */
  YYSYMBOL_VIRTUAL = 77,                   /* VIRTUAL  */
  YYSYMBOL_FRIEND = 78,                    /* FRIEND  */
  YYSYMBOL_THROW = 79,                     /* THROW  */
  YYSYMBOL_CATCH = 80,                     /* CATCH  */
  YYSYMBOL_EXPLICIT = 81,                  /* EXPLICIT  */
  YYSYMBOL_STATIC_ASSERT = 82,             /* STATIC_ASSERT  */
  YYSYMBOL_CONSTEXPR = 83,                 /* CONSTEXPR  */
  YYSYMBOL_THREAD_LOCAL = 84,              /* THREAD_LOCAL  */
  YYSYMBOL_DECLTYPE = 85,                  /* DECLTYPE  */
  YYSYMBOL_AUTO = 86,                      /* AUTO  */
  YYSYMBOL_NOEXCEPT = 87,                  /* NOEXCEPT  */
  YYSYMBOL_OVERRIDE = 88,                  /* OVERRIDE  */
  YYSYMBOL_FINAL = 89,                     /* FINAL  */
  YYSYMBOL_CONCEPT = 90,                   /* CONCEPT  */
  YYSYMBOL_REQUIRES = 91,                  /* REQUIRES  */
  YYSYMBOL_USING = 92,                     /* USING  */
  YYSYMBOL_NAMESPACE = 93,                 /* NAMESPACE  */
  YYSYMBOL_NATIVE = 94,                    /* NATIVE  */
  YYSYMBOL_INLINE = 95,                    /* INLINE  */
  YYSYMBOL_TYPEMAP = 96,                   /* TYPEMAP  */
  YYSYMBOL_ECHO = 97,                      /* ECHO  */
  YYSYMBOL_APPLY = 98,                     /* APPLY  */
  YYSYMBOL_CLEAR = 99,                     /* CLEAR  */
  YYSYMBOL_SWIGTEMPLATE = 100,             /* SWIGTEMPLATE  */
  YYSYMBOL_FRAGMENT = 101,                 /* FRAGMENT  */
  YYSYMBOL_WARN = 102,                     /* WARN  */
  YYSYMBOL_LESSTHAN = 103,                 /* LESSTHAN  */
  YYSYMBOL_GREATERTHAN = 104,              /* GREATERTHAN  */
  YYSYMBOL_DELETE_KW = 105,                /* DELETE_KW  */
  YYSYMBOL_DEFAULT = 106,                  /* DEFAULT  */
  YYSYMBOL_LESSTHANOREQUALTO = 107,        /* LESSTHANOREQUALTO  */
  YYSYMBOL_GREATERTHANOREQUALTO = 108,     /* GREATERTHANOREQUALTO  */
  YYSYMBOL_EQUALTO = 109,                  /* EQUALTO  */
  YYSYMBOL_NOTEQUALTO = 110,               /* NOTEQUALTO  */
  YYSYMBOL_LESSEQUALGREATER = 111,         /* LESSEQUALGREATER  */
  YYSYMBOL_ARROW = 112,                    /* ARROW  */
  YYSYMBOL_QUESTIONMARK = 113,             /* QUESTIONMARK  */
  YYSYMBOL_TYPES = 114,                    /* TYPES  */
  YYSYMBOL_PARMS = 115,                    /* PARMS  */
  YYSYMBOL_NONID = 116,                    /* NONID  */
  YYSYMBOL_DSTAR = 117,                    /* DSTAR  */
  YYSYMBOL_DCNOT = 118,                    /* DCNOT  */
  YYSYMBOL_TEMPLATE = 119,                 /* TEMPLATE  */
  YYSYMBOL_OPERATOR = 120,                 /* OPERATOR  */
  YYSYMBOL_CONVERSIONOPERATOR = 121,       /* CONVERSIONOPERATOR  */
  YYSYMBOL_PARSETYPE = 122,                /* PARSETYPE  */
  YYSYMBOL_PARSEPARM = 123,                /* PARSEPARM  */
  YYSYMBOL_PARSEPARMS = 124,               /* PARSEPARMS  */
  YYSYMBOL_DOXYGENSTRING = 125,            /* DOXYGENSTRING  */
  YYSYMBOL_DOXYGENPOSTSTRING = 126,        /* DOXYGENPOSTSTRING  */
  YYSYMBOL_LOR = 127,                      /* LOR  */
  YYSYMBOL_LAND = 128,                     /* LAND  */
  YYSYMBOL_OR = 129,                       /* OR  */
  YYSYMBOL_XOR = 130,                      /* XOR  */
  YYSYMBOL_AND = 131,                      /* AND  */
  YYSYMBOL_LSHIFT = 132,                   /* LSHIFT  */
  YYSYMBOL_RSHIFT = 133,                   /* RSHIFT  */
  YYSYMBOL_PLUS = 134,                     /* PLUS  */
  YYSYMBOL_MINUS = 135,                    /* MINUS  */
  YYSYMBOL_STAR = 136,                     /* STAR  */
  YYSYMBOL_SLASH = 137,                    /* SLASH  */
  YYSYMBOL_MODULO = 138,                   /* MODULO  */
  YYSYMBOL_UMINUS = 139,                   /* UMINUS  */
  YYSYMBOL_NOT = 140,                      /* NOT  */
  YYSYMBOL_LNOT = 141,                     /* LNOT  */
  YYSYMBOL_CAST = 142,                     /* CAST  */
  YYSYMBOL_DCOLON = 143,                   /* DCOLON  */
  YYSYMBOL_YYACCEPT = 144,                 /* $accept  */
  YYSYMBOL_program = 145,                  /* program  */
  YYSYMBOL_interface = 146,                /* interface  */
  YYSYMBOL_declaration = 147,              /* declaration  */
  YYSYMBOL_swig_directive = 148,           /* swig_directive  */
  YYSYMBOL_extend_directive = 149,         /* extend_directive  */
  YYSYMBOL_150_1 = 150,                    /* $@1  */
  YYSYMBOL_apply_directive = 151,          /* apply_directive  */
  YYSYMBOL_clear_directive = 152,          /* clear_directive  */
  YYSYMBOL_constant_directive = 153,       /* constant_directive  */
  YYSYMBOL_echo_directive = 154,           /* echo_directive  */
  YYSYMBOL_stringtype = 155,               /* stringtype  */
  YYSYMBOL_fname = 156,                    /* fname  */
  YYSYMBOL_fragment_directive = 157,       /* fragment_directive  */
  YYSYMBOL_include_directive = 158,        /* include_directive  */
  YYSYMBOL_159_2 = 159,                    /* @2  */
  YYSYMBOL_includetype = 160,              /* includetype  */
  YYSYMBOL_inline_directive = 161,         /* inline_directive  */
  YYSYMBOL_insert_directive = 162,         /* insert_directive  */
  YYSYMBOL_module_directive = 163,         /* module_directive  */
  YYSYMBOL_native_directive = 164,         /* native_directive  */
  YYSYMBOL_pragma_directive = 165,         /* pragma_directive  */
  YYSYMBOL_pragma_arg = 166,               /* pragma_arg  */
  YYSYMBOL_pragma_lang = 167,              /* pragma_lang  */
  YYSYMBOL_rename_directive = 168,         /* rename_directive  */
  YYSYMBOL_rename_namewarn = 169,          /* rename_namewarn  */
  YYSYMBOL_feature_directive = 170,        /* feature_directive  */
  YYSYMBOL_stringbracesemi = 171,          /* stringbracesemi  */
  YYSYMBOL_featattr = 172,                 /* featattr  */
  YYSYMBOL_varargs_directive = 173,        /* varargs_directive  */
  YYSYMBOL_varargs_parms = 174,            /* varargs_parms  */
  YYSYMBOL_typemap_directive = 175,        /* typemap_directive  */
  YYSYMBOL_typemap_type = 176,             /* typemap_type  */
  YYSYMBOL_tm_list = 177,                  /* tm_list  */
  YYSYMBOL_tm_list_builder = 178,          /* tm_list_builder  */
  YYSYMBOL_typemap_parm = 179,             /* typemap_parm  */
  YYSYMBOL_types_directive = 180,          /* types_directive  */
  YYSYMBOL_template_directive = 181,       /* template_directive  */
  YYSYMBOL_warn_directive = 182,           /* warn_directive  */
  YYSYMBOL_c_declaration = 183,            /* c_declaration  */
  YYSYMBOL_184_3 = 184,                    /* $@3  */
  YYSYMBOL_c_decl = 185,                   /* c_decl  */
  YYSYMBOL_c_decl_tail = 186,              /* c_decl_tail  */
  YYSYMBOL_187_4 = 187,                    /* $@4  */
  YYSYMBOL_initializer = 188,              /* initializer  */
  YYSYMBOL_cpp_alternate_rettype = 189,    /* cpp_alternate_rettype  */
  YYSYMBOL_cpp_lambda_decl = 190,          /* cpp_lambda_decl  */
  YYSYMBOL_lambda_introducer = 191,        /* lambda_introducer  */
  YYSYMBOL_lambda_template = 192,          /* lambda_template  */
  YYSYMBOL_lambda_body = 193,              /* lambda_body  */
  YYSYMBOL_lambda_tail = 194,              /* lambda_tail  */
  YYSYMBOL_195_5 = 195,                    /* $@5  */
  YYSYMBOL_c_enum_key = 196,               /* c_enum_key  */
  YYSYMBOL_c_enum_inherit = 197,           /* c_enum_inherit  */
  YYSYMBOL_c_enum_forward_decl = 198,      /* c_enum_forward_decl  */
  YYSYMBOL_enum_closed = 199,              /* enum_closed  */
  YYSYMBOL_enum_opened = 200,              /* enum_opened  */
  YYSYMBOL_c_enum_decl = 201,              /* c_enum_decl  */
  YYSYMBOL_c_constructor_decl = 202,       /* c_constructor_decl  */
  YYSYMBOL_deduction_guide = 203,          /* deduction_guide  */
  YYSYMBOL_cpp_declaration = 204,          /* cpp_declaration  */
  YYSYMBOL_cpp_class_decl = 205,           /* cpp_class_decl  */
  YYSYMBOL_206_6 = 206,                    /* @6  */
  YYSYMBOL_207_7 = 207,                    /* $@7  */
  YYSYMBOL_208_8 = 208,                    /* @8  */
  YYSYMBOL_209_9 = 209,                    /* $@9  */
  YYSYMBOL_cpp_opt_declarators = 210,      /* cpp_opt_declarators  */
  YYSYMBOL_cpp_forward_class_decl = 211,   /* cpp_forward_class_decl  */
  YYSYMBOL_cpp_template_decl = 212,        /* cpp_template_decl  */
  YYSYMBOL_213_10 = 213,                   /* $@10  */
  YYSYMBOL_cpp_template_possible = 214,    /* cpp_template_possible  */
  YYSYMBOL_cpp_concept_decl = 215,         /* cpp_concept_decl  */
  YYSYMBOL_template_parms = 216,           /* template_parms  */
  YYSYMBOL_template_parms_builder = 217,   /* template_parms_builder  */
  YYSYMBOL_templateparameter = 218,        /* templateparameter  */
  YYSYMBOL_cpp_using_decl = 219,           /* cpp_using_decl  */
  YYSYMBOL_using_conversion = 220,         /* using_conversion  */
  YYSYMBOL_using_scope = 221,              /* using_scope  */
  YYSYMBOL_cpp_namespace_decl = 222,       /* cpp_namespace_decl  */
  YYSYMBOL_223_11 = 223,                   /* @11  */
  YYSYMBOL_224_12 = 224,                   /* @12  */
  YYSYMBOL_cpp_members = 225,              /* cpp_members  */
  YYSYMBOL_cpp_members_builder = 226,      /* cpp_members_builder  */
  YYSYMBOL_cpp_member_no_dox = 227,        /* cpp_member_no_dox  */
  YYSYMBOL_cpp_member = 228,               /* cpp_member  */
  YYSYMBOL_229_13 = 229,                   /* $@13  */
  YYSYMBOL_cpp_constructor_decl = 230,     /* cpp_constructor_decl  */
  YYSYMBOL_cpp_destructor_decl = 231,      /* cpp_destructor_decl  */
  YYSYMBOL_cpp_conversion_operator = 232,  /* cpp_conversion_operator  */
  YYSYMBOL_cpp_catch_decl = 233,           /* cpp_catch_decl  */
  YYSYMBOL_cpp_static_assert = 234,        /* cpp_static_assert  */
  YYSYMBOL_cpp_protection_decl = 235,      /* cpp_protection_decl  */
  YYSYMBOL_cpp_swig_directive = 236,       /* cpp_swig_directive  */
  YYSYMBOL_cpp_vend = 237,                 /* cpp_vend  */
  YYSYMBOL_anonymous_bitfield = 238,       /* anonymous_bitfield  */
  YYSYMBOL_anon_bitfield_type = 239,       /* anon_bitfield_type  */
  YYSYMBOL_storage_class = 240,            /* storage_class  */
  YYSYMBOL_storage_class_list = 241,       /* storage_class_list  */
  YYSYMBOL_storage_class_raw = 242,        /* storage_class_raw  */
  YYSYMBOL_parms = 243,                    /* parms  */
  YYSYMBOL_rawparms = 244,                 /* rawparms  */
  YYSYMBOL_parm_no_dox = 245,              /* parm_no_dox  */
  YYSYMBOL_parm = 246,                     /* parm  */
  YYSYMBOL_valparms = 247,                 /* valparms  */
  YYSYMBOL_valparms_builder = 248,         /* valparms_builder  */
  YYSYMBOL_valparm = 249,                  /* valparm  */
  YYSYMBOL_def_args = 250,                 /* def_args  */
  YYSYMBOL_parameter_declarator = 251,     /* parameter_declarator  */
  YYSYMBOL_plain_declarator = 252,         /* plain_declarator  */
  YYSYMBOL_declarator = 253,               /* declarator  */
  YYSYMBOL_notso_direct_declarator = 254,  /* notso_direct_declarator  */
  YYSYMBOL_direct_declarator = 255,        /* direct_declarator  */
  YYSYMBOL_abstract_declarator = 256,      /* abstract_declarator  */
  YYSYMBOL_direct_abstract_declarator = 257, /* direct_abstract_declarator  */
  YYSYMBOL_pointer = 258,                  /* pointer  */
  YYSYMBOL_cv_ref_qualifier = 259,         /* cv_ref_qualifier  */
  YYSYMBOL_ref_qualifier = 260,            /* ref_qualifier  */
  YYSYMBOL_type_qualifier = 261,           /* type_qualifier  */
  YYSYMBOL_type_qualifier_raw = 262,       /* type_qualifier_raw  */
  YYSYMBOL_type = 263,                     /* type  */
  YYSYMBOL_rawtype = 264,                  /* rawtype  */
  YYSYMBOL_type_right = 265,               /* type_right  */
  YYSYMBOL_decltype = 266,                 /* decltype  */
  YYSYMBOL_267_14 = 267,                   /* @14  */
  YYSYMBOL_decltypeexpr = 268,             /* decltypeexpr  */
  YYSYMBOL_primitive_type = 269,           /* primitive_type  */
  YYSYMBOL_primitive_type_list = 270,      /* primitive_type_list  */
  YYSYMBOL_type_specifier = 271,           /* type_specifier  */
  YYSYMBOL_definetype = 272,               /* definetype  */
  YYSYMBOL_default_delete = 273,           /* default_delete  */
  YYSYMBOL_deleted_definition = 274,       /* deleted_definition  */
  YYSYMBOL_explicit_default = 275,         /* explicit_default  */
  YYSYMBOL_ename = 276,                    /* ename  */
  YYSYMBOL_constant_directives = 277,      /* constant_directives  */
  YYSYMBOL_optional_ignored_defines = 278, /* optional_ignored_defines  */
  YYSYMBOL_optional_enum_value_defines = 279, /* optional_enum_value_defines  */
  YYSYMBOL_enumlist = 280,                 /* enumlist  */
  YYSYMBOL_enumlist_item = 281,            /* enumlist_item  */
  YYSYMBOL_edecl_with_dox = 282,           /* edecl_with_dox  */
  YYSYMBOL_edecl = 283,                    /* edecl  */
  YYSYMBOL_etype = 284,                    /* etype  */
  YYSYMBOL_expr = 285,                     /* expr  */
  YYSYMBOL_exprmem = 286,                  /* exprmem  */
  YYSYMBOL_constraint = 287,               /* constraint  */
  YYSYMBOL_constraint_or = 288,            /* constraint_or  */
  YYSYMBOL_constraint_and = 289,           /* constraint_and  */
  YYSYMBOL_constraint_primary = 290,       /* constraint_primary  */
  YYSYMBOL_291_15 = 291,                   /* @15  */
  YYSYMBOL_requires_expression = 292,      /* requires_expression  */
  YYSYMBOL_requirement_parameter_list_opt = 293, /* requirement_parameter_list_opt  */
  YYSYMBOL_requirement_body = 294,         /* requirement_body  */
  YYSYMBOL_exprsimple = 295,               /* exprsimple  */
  YYSYMBOL_valexpr = 296,                  /* valexpr  */
  YYSYMBOL_exprnum = 297,                  /* exprnum  */
  YYSYMBOL_exprcompound = 298,             /* exprcompound  */
  YYSYMBOL_variadic_opt = 299,             /* variadic_opt  */
  YYSYMBOL_inherit = 300,                  /* inherit  */
  YYSYMBOL_raw_inherit = 301,              /* raw_inherit  */
  YYSYMBOL_302_16 = 302,                   /* $@16  */
  YYSYMBOL_base_list = 303,                /* base_list  */
  YYSYMBOL_base_specifier = 304,           /* base_specifier  */
  YYSYMBOL_305_17 = 305,                   /* @17  */
  YYSYMBOL_306_18 = 306,                   /* @18  */
  YYSYMBOL_access_specifier = 307,         /* access_specifier  */
  YYSYMBOL_templcpptype = 308,             /* templcpptype  */
  YYSYMBOL_cpptype = 309,                  /* cpptype  */
  YYSYMBOL_classkey = 310,                 /* classkey  */
  YYSYMBOL_classkeyopt = 311,              /* classkeyopt  */
  YYSYMBOL_opt_virtual = 312,              /* opt_virtual  */
  YYSYMBOL_virt_specifier_seq = 313,       /* virt_specifier_seq  */
  YYSYMBOL_virt_specifier_seq_opt = 314,   /* virt_specifier_seq_opt  */
  YYSYMBOL_requires_clause_opt = 315,      /* requires_clause_opt  */
  YYSYMBOL_class_virt_specifier_opt = 316, /* class_virt_specifier_opt  */
  YYSYMBOL_exception_specification = 317,  /* exception_specification  */
  YYSYMBOL_qualifiers_exception_specification = 318, /* qualifiers_exception_specification  */
  YYSYMBOL_cpp_const = 319,                /* cpp_const  */
  YYSYMBOL_ctor_end = 320,                 /* ctor_end  */
  YYSYMBOL_ctor_initializer = 321,         /* ctor_initializer  */
  YYSYMBOL_mem_initializer_list = 322,     /* mem_initializer_list  */
  YYSYMBOL_mem_initializer = 323,          /* mem_initializer  */
  YYSYMBOL_less_valparms_greater = 324,    /* less_valparms_greater  */
  YYSYMBOL_identifier = 325,               /* identifier  */
  YYSYMBOL_idstring = 326,                 /* idstring  */
  YYSYMBOL_idstringopt = 327,              /* idstringopt  */
  YYSYMBOL_idcolon = 328,                  /* idcolon  */
  YYSYMBOL_idcolontail = 329,              /* idcolontail  */
  YYSYMBOL_idtemplate = 330,               /* idtemplate  */
  YYSYMBOL_idtemplatetemplate = 331,       /* idtemplatetemplate  */
  YYSYMBOL_idcolonnt = 332,                /* idcolonnt  */
  YYSYMBOL_idcolontailnt = 333,            /* idcolontailnt  */
  YYSYMBOL_string = 334,                   /* string  */
  YYSYMBOL_wstring = 335,                  /* wstring  */
  YYSYMBOL_stringbrace = 336,              /* stringbrace  */
  YYSYMBOL_options = 337,                  /* options  */
  YYSYMBOL_kwargs = 338,                   /* kwargs  */
  YYSYMBOL_kwargs_builder = 339,           /* kwargs_builder  */
  YYSYMBOL_stringnum = 340                 /* stringnum  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;


/* Second part of user prologue.  */
#line 2881 "CParse/parser.y"


// Default-initialised instances of token types to avoid uninitialised fields.
// The compiler will initialise all fields to zero or NULL for us.

static const struct Decl default_decl;
static const struct Define default_dtype;

/* C++ decltype/auto type deduction. */
static SwigType *deduce_type(const struct Define *dtype) {
  Node *n;
  if (!dtype->val) return NULL;
  n = Swig_symbol_clookup(dtype->val, 0);
  if (n) {
    if (Strcmp(nodeType(n),"enumitem") == 0) {
      /* For an enumitem, the "type" attribute gives us the underlying integer
       * type - we want the "type" attribute from the enum itself, which is
       * "parentNode".
       */
      n = Getattr(n, "parentNode");
    }
    return Getattr(n, "type");
  } else if (dtype->type != T_AUTO && dtype->type != T_UNKNOWN) {
    /* Try to deduce the type from the T_* type code. */
    String *deduced_type = NewSwigType(dtype->type);
    if (Len(deduced_type) > 0) return deduced_type;
    Delete(deduced_type);
  }
  return NULL;
}

// Append scanner_ccode to expr.  Some cleaning up of the code may be done.
static void append_expr_from_scanner(String *expr) {
  if (Strchr(scanner_ccode, '"') == NULL) {
    // Append scanner_ccode, changing any whitespace character to a space.
    int len = Len(scanner_ccode);
    for (int i = 0; i < len; ++i) {
      char ch = Char(scanner_ccode)[i];
      if (isspace((unsigned char)ch)) ch = ' ';
      Putc(ch, expr);
    }
  } else {
    // The code contains a double quote so leave it be as changing a
    // backslash-escaped linefeed character (i.e. `\` followed by byte 0x0a)
    // in a string literal into a space will insert a space into the string
    // literal's value.  An expression containing a double quote won't work if
    // used in a context where a swig_type_info is generated as the typename
    // gets substituted into a string literal without any escaping which will
    // result in invalid code due to the double quotes.
    Append(expr, scanner_ccode);
  }
  Clear(scanner_ccode);
}

static Node *new_enum_node(SwigType *enum_base_type) {
  Node *n = new_node("enum");
  if (enum_base_type) {
    switch (SwigType_type(enum_base_type)) {
      case T_USER:
	// We get T_USER if the underlying type is a typedef.  Unfortunately we
	// aren't able to resolve a typedef at this point, so we have to assume
	// it's a typedef to an integral or boolean type.
	break;
      case T_BOOL:
      case T_SCHAR:
      case T_UCHAR:
      case T_SHORT:
      case T_USHORT:
      case T_INT:
      case T_UINT:
      case T_LONG:
      case T_ULONG:
      case T_LONGLONG:
      case T_ULONGLONG:
      case T_CHAR:
      case T_WCHAR:
	break;
      default:
	Swig_error(cparse_file, cparse_line, "Underlying type of enum must be an integral type\n");
    }
    Setattr(n, "enumbase", enum_base_type);
  }
  return n;
}


#line 3088 "CParse/parser.c"


#ifdef short
# undef short
#endif

/* On compilers that do not define __PTRDIFF_MAX__ etc., make sure
   <limits.h> and (if available) <stdint.h> are included
   so that the code can choose integer types of a good width.  */

#ifndef __PTRDIFF_MAX__
# include <limits.h> /* INFRINGES ON USER NAME SPACE */
# if defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stdint.h> /* INFRINGES ON USER NAME SPACE */
#  define YY_STDINT_H
# endif
#endif

/* Narrow types that promote to a signed type and that can represent a
   signed or unsigned integer of at least N bits.  In tables they can
   save space and decrease cache pressure.  Promoting to a signed type
   helps avoid bugs in integer arithmetic.  */

#ifdef __INT_LEAST8_MAX__
typedef __INT_LEAST8_TYPE__ yytype_int8;
#elif defined YY_STDINT_H
typedef int_least8_t yytype_int8;
#else
typedef signed char yytype_int8;
#endif

#ifdef __INT_LEAST16_MAX__
typedef __INT_LEAST16_TYPE__ yytype_int16;
#elif defined YY_STDINT_H
typedef int_least16_t yytype_int16;
#else
typedef short yytype_int16;
#endif

/* Work around bug in HP-UX 11.23, which defines these macros
   incorrectly for preprocessor constants.  This workaround can likely
   be removed in 2023, as HPE has promised support for HP-UX 11.23
   (aka HP-UX 11i v2) only through the end of 2022; see Table 2 of
   <https://h20195.www2.hpe.com/V2/getpdf.aspx/4AA4-7673ENW.pdf>.  */
#ifdef __hpux
# undef UINT_LEAST8_MAX
# undef UINT_LEAST16_MAX
# define UINT_LEAST8_MAX 255
# define UINT_LEAST16_MAX 65535
#endif

#if defined __UINT_LEAST8_MAX__ && __UINT_LEAST8_MAX__ <= __INT_MAX__
typedef __UINT_LEAST8_TYPE__ yytype_uint8;
#elif (!defined __UINT_LEAST8_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST8_MAX <= INT_MAX)
typedef uint_least8_t yytype_uint8;
#elif !defined __UINT_LEAST8_MAX__ && UCHAR_MAX <= INT_MAX
typedef unsigned char yytype_uint8;
#else
typedef short yytype_uint8;
#endif

#if defined __UINT_LEAST16_MAX__ && __UINT_LEAST16_MAX__ <= __INT_MAX__
typedef __UINT_LEAST16_TYPE__ yytype_uint16;
#elif (!defined __UINT_LEAST16_MAX__ && defined YY_STDINT_H \
       && UINT_LEAST16_MAX <= INT_MAX)
typedef uint_least16_t yytype_uint16;
#elif !defined __UINT_LEAST16_MAX__ && USHRT_MAX <= INT_MAX
typedef unsigned short yytype_uint16;
#else
typedef int yytype_uint16;
#endif

#ifndef YYPTRDIFF_T
# if defined __PTRDIFF_TYPE__ && defined __PTRDIFF_MAX__
#  define YYPTRDIFF_T __PTRDIFF_TYPE__
#  define YYPTRDIFF_MAXIMUM __PTRDIFF_MAX__
# elif defined PTRDIFF_MAX
#  ifndef ptrdiff_t
#   include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  endif
#  define YYPTRDIFF_T ptrdiff_t
#  define YYPTRDIFF_MAXIMUM PTRDIFF_MAX
# else
#  define YYPTRDIFF_T long
#  define YYPTRDIFF_MAXIMUM LONG_MAX
# endif
#endif

#ifndef YYSIZE_T
# ifdef __SIZE_TYPE__
#  define YYSIZE_T __SIZE_TYPE__
# elif defined size_t
#  define YYSIZE_T size_t
# elif defined __STDC_VERSION__ && 199901 <= __STDC_VERSION__
#  include <stddef.h> /* INFRINGES ON USER NAME SPACE */
#  define YYSIZE_T size_t
# else
#  define YYSIZE_T unsigned
# endif
#endif

#define YYSIZE_MAXIMUM                                  \
  YY_CAST (YYPTRDIFF_T,                                 \
           (YYPTRDIFF_MAXIMUM < YY_CAST (YYSIZE_T, -1)  \
            ? YYPTRDIFF_MAXIMUM                         \
            : YY_CAST (YYSIZE_T, -1)))

#define YYSIZEOF(X) YY_CAST (YYPTRDIFF_T, sizeof (X))


/* Stored state numbers (used for stacks). */
typedef yytype_int16 yy_state_t;

/* State numbers in computations.  */
typedef int yy_state_fast_t;

#ifndef YY_
# if defined YYENABLE_NLS && YYENABLE_NLS
#  if ENABLE_NLS
#   include <libintl.h> /* INFRINGES ON USER NAME SPACE */
#   define YY_(Msgid) dgettext ("bison-runtime", Msgid)
#  endif
# endif
# ifndef YY_
#  define YY_(Msgid) Msgid
# endif
#endif


#ifndef YY_ATTRIBUTE_PURE
# if defined __GNUC__ && 2 < __GNUC__ + (96 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_PURE __attribute__ ((__pure__))
# else
#  define YY_ATTRIBUTE_PURE
# endif
#endif

#ifndef YY_ATTRIBUTE_UNUSED
# if defined __GNUC__ && 2 < __GNUC__ + (7 <= __GNUC_MINOR__)
#  define YY_ATTRIBUTE_UNUSED __attribute__ ((__unused__))
# else
#  define YY_ATTRIBUTE_UNUSED
# endif
#endif

/* Suppress unused-variable warnings by "using" E.  */
#if ! defined lint || defined __GNUC__
# define YY_USE(E) ((void) (E))
#else
# define YY_USE(E) /* empty */
#endif

/* Suppress an incorrect diagnostic about yylval being uninitialized.  */
#if defined __GNUC__ && ! defined __ICC && 406 <= __GNUC__ * 100 + __GNUC_MINOR__
# if __GNUC__ * 100 + __GNUC_MINOR__ < 407
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")
# else
#  define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN                           \
    _Pragma ("GCC diagnostic push")                                     \
    _Pragma ("GCC diagnostic ignored \"-Wuninitialized\"")              \
    _Pragma ("GCC diagnostic ignored \"-Wmaybe-uninitialized\"")
# endif
# define YY_IGNORE_MAYBE_UNINITIALIZED_END      \
    _Pragma ("GCC diagnostic pop")
#else
# define YY_INITIAL_VALUE(Value) Value
#endif
#ifndef YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
# define YY_IGNORE_MAYBE_UNINITIALIZED_END
#endif
#ifndef YY_INITIAL_VALUE
# define YY_INITIAL_VALUE(Value) /* Nothing. */
#endif

#if defined __cplusplus && defined __GNUC__ && ! defined __ICC && 6 <= __GNUC__
# define YY_IGNORE_USELESS_CAST_BEGIN                          \
    _Pragma ("GCC diagnostic push")                            \
    _Pragma ("GCC diagnostic ignored \"-Wuseless-cast\"")
# define YY_IGNORE_USELESS_CAST_END            \
    _Pragma ("GCC diagnostic pop")
#endif
#ifndef YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_BEGIN
# define YY_IGNORE_USELESS_CAST_END
#endif


#define YY_ASSERT(E) ((void) (0 && (E)))

#if !defined yyoverflow

/* The parser invokes alloca or malloc; define the necessary symbols.  */

# ifdef YYSTACK_USE_ALLOCA
#  if YYSTACK_USE_ALLOCA
#   ifdef __GNUC__
#    define YYSTACK_ALLOC __builtin_alloca
#   elif defined __BUILTIN_VA_ARG_INCR
#    include <alloca.h> /* INFRINGES ON USER NAME SPACE */
#   elif defined _AIX
#    define YYSTACK_ALLOC __alloca
#   elif defined _MSC_VER
#    include <malloc.h> /* INFRINGES ON USER NAME SPACE */
#    define alloca _alloca
#   else
#    define YYSTACK_ALLOC alloca
#    if ! defined _ALLOCA_H && ! defined EXIT_SUCCESS
#     include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
      /* Use EXIT_SUCCESS as a witness for stdlib.h.  */
#     ifndef EXIT_SUCCESS
#      define EXIT_SUCCESS 0
#     endif
#    endif
#   endif
#  endif
# endif

# ifdef YYSTACK_ALLOC
   /* Pacify GCC's 'empty if-body' warning.  */
#  define YYSTACK_FREE(Ptr) do { /* empty */; } while (0)
#  ifndef YYSTACK_ALLOC_MAXIMUM
    /* The OS might guarantee only one guard page at the bottom of the stack,
       and a page size can be as small as 4096 bytes.  So we cannot safely
       invoke alloca (N) if N exceeds 4096.  Use a slightly smaller number
       to allow for a few compiler-allocated temporary stack slots.  */
#   define YYSTACK_ALLOC_MAXIMUM 4032 /* reasonable circa 2006 */
#  endif
# else
#  define YYSTACK_ALLOC YYMALLOC
#  define YYSTACK_FREE YYFREE
#  ifndef YYSTACK_ALLOC_MAXIMUM
#   define YYSTACK_ALLOC_MAXIMUM YYSIZE_MAXIMUM
#  endif
#  if (defined __cplusplus && ! defined EXIT_SUCCESS \
       && ! ((defined YYMALLOC || defined malloc) \
             && (defined YYFREE || defined free)))
#   include <stdlib.h> /* INFRINGES ON USER NAME SPACE */
#   ifndef EXIT_SUCCESS
#    define EXIT_SUCCESS 0
#   endif
#  endif
#  ifndef YYMALLOC
#   define YYMALLOC malloc
#   if ! defined malloc && ! defined EXIT_SUCCESS
void *malloc (YYSIZE_T); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
#  ifndef YYFREE
#   define YYFREE free
#   if ! defined free && ! defined EXIT_SUCCESS
void free (void *); /* INFRINGES ON USER NAME SPACE */
#   endif
#  endif
# endif
#endif /* !defined yyoverflow */

#if (! defined yyoverflow \
     && (! defined __cplusplus \
         || (defined YYSTYPE_IS_TRIVIAL && YYSTYPE_IS_TRIVIAL)))

/* A type that is properly aligned for any stack member.  */
union yyalloc
{
  yy_state_t yyss_alloc;
  YYSTYPE yyvs_alloc;
};

/* The size of the maximum gap between one aligned stack and the next.  */
# define YYSTACK_GAP_MAXIMUM (YYSIZEOF (union yyalloc) - 1)

/* The size of an array large to enough to hold all stacks, each with
   N elements.  */
# define YYSTACK_BYTES(N) \
     ((N) * (YYSIZEOF (yy_state_t) + YYSIZEOF (YYSTYPE)) \
      + YYSTACK_GAP_MAXIMUM)

# define YYCOPY_NEEDED 1

/* Relocate STACK from its old location to the new one.  The
   local variables YYSIZE and YYSTACKSIZE give the old and new number of
   elements in the stack, and YYPTR gives the new location of the
   stack.  Advance YYPTR to a properly aligned location for the next
   stack.  */
# define YYSTACK_RELOCATE(Stack_alloc, Stack)                           \
    do                                                                  \
      {                                                                 \
        YYPTRDIFF_T yynewbytes;                                         \
        YYCOPY (&yyptr->Stack_alloc, Stack, yysize);                    \
        Stack = &yyptr->Stack_alloc;                                    \
        yynewbytes = yystacksize * YYSIZEOF (*Stack) + YYSTACK_GAP_MAXIMUM; \
        yyptr += yynewbytes / YYSIZEOF (*yyptr);                        \
      }                                                                 \
    while (0)

#endif

#if defined YYCOPY_NEEDED && YYCOPY_NEEDED
/* Copy COUNT objects from SRC to DST.  The source and destination do
   not overlap.  */
# ifndef YYCOPY
#  if defined __GNUC__ && 1 < __GNUC__
#   define YYCOPY(Dst, Src, Count) \
      __builtin_memcpy (Dst, Src, YY_CAST (YYSIZE_T, (Count)) * sizeof (*(Src)))
#  else
#   define YYCOPY(Dst, Src, Count)              \
      do                                        \
        {                                       \
          YYPTRDIFF_T yyi;                      \
          for (yyi = 0; yyi < (Count); yyi++)   \
            (Dst)[yyi] = (Src)[yyi];            \
        }                                       \
      while (0)
#  endif
# endif
#endif /* !YYCOPY_NEEDED */

/* YYFINAL -- State number of the termination state.  */
#define YYFINAL  60
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   10018

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  144
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  197
/* YYNRULES -- Number of rules.  */
#define YYNRULES  682
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  1253

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   398


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX) YY_CAST (yysymbol_kind_t, YYX)

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,  2977,  2977,  2989,  2993,  2996,  2999,  3002,  3005,  3010,
    3019,  3024,  3033,  3038,  3039,  3040,  3041,  3042,  3051,  3067,
    3078,  3079,  3080,  3081,  3082,  3083,  3084,  3085,  3086,  3087,
    3088,  3089,  3090,  3091,  3092,  3093,  3094,  3095,  3096,  3103,
    3103,  3185,  3195,  3209,  3236,  3261,  3279,  3283,  3294,  3303,
    3316,  3323,  3327,  3338,  3348,  3363,  3376,  3376,  3437,  3438,
    3445,  3463,  3497,  3502,  3512,  3518,  3536,  3579,  3586,  3613,
    3619,  3626,  3627,  3630,  3631,  3638,  3684,  3730,  3741,  3744,
    3771,  3777,  3785,  3791,  3799,  3800,  3801,  3804,  3810,  3817,
    3853,  3854,  3888,  3907,  3917,  3932,  3954,  3959,  3962,  3973,
    3984,  3989,  4002,  4014,  4296,  4306,  4313,  4314,  4315,  4319,
    4319,  4356,  4362,  4380,  4394,  4401,  4496,  4547,  4611,  4678,
    4724,  4771,  4813,  4855,  4872,  4887,  4891,  4891,  4920,  4924,
    4935,  4936,  4942,  4943,  4944,  4945,  4949,  4950,  4954,  4958,
    4963,  4968,  4979,  4985,  4991,  4999,  5004,  5007,  5010,  5014,
    5015,  5015,  5027,  5030,  5033,  5042,  5045,  5052,  5072,  5079,
    5090,  5121,  5250,  5309,  5319,  5320,  5321,  5322,  5323,  5324,
    5333,  5430,  5333,  5622,  5669,  5622,  5842,  5843,  5855,  5875,
    5875,  6108,  6117,  6121,  6127,  6134,  6138,  6144,  6145,  6146,
    6147,  6150,  6151,  6152,  6153,  6163,  6171,  6174,  6179,  6182,
    6193,  6201,  6209,  6217,  6286,  6297,  6308,  6320,  6330,  6342,
    6377,  6387,  6393,  6393,  6451,  6451,  6473,  6500,  6503,  6508,
    6511,  6516,  6522,  6526,  6557,  6558,  6575,  6576,  6577,  6578,
    6579,  6580,  6581,  6586,  6587,  6588,  6589,  6590,  6591,  6592,
    6593,  6594,  6595,  6597,  6598,  6602,  6606,  6606,  6625,  6665,
    6706,  6727,  6750,  6774,  6799,  6824,  6832,  6839,  6846,  6854,
    6862,  6865,  6867,  6868,  6869,  6870,  6871,  6872,  6873,  6874,
    6877,  6881,  6886,  6893,  6913,  6914,  6915,  6917,  6923,  6965,
    6968,  6969,  6977,  6978,  6988,  6989,  6990,  6991,  6992,  6993,
    6994,  7001,  7013,  7014,  7018,  7023,  7029,  7036,  7043,  7048,
    7060,  7075,  7090,  7106,  7122,  7130,  7131,  7137,  7145,  7150,
    7153,  7164,  7192,  7202,  7205,  7213,  7219,  7225,  7231,  7237,
    7245,  7268,  7285,  7304,  7323,  7328,  7336,  7345,  7354,  7358,
    7367,  7378,  7389,  7404,  7416,  7429,  7439,  7453,  7462,  7472,
    7482,  7492,  7504,  7516,  7529,  7540,  7551,  7563,  7577,  7582,
    7588,  7600,  7608,  7619,  7630,  7641,  7660,  7666,  7679,  7691,
    7700,  7707,  7714,  7725,  7737,  7748,  7760,  7771,  7782,  7804,
    7817,  7822,  7828,  7834,  7840,  7849,  7858,  7859,  7868,  7877,
    7883,  7889,  7894,  7900,  7908,  7919,  7930,  7941,  7946,  7951,
    7954,  7983,  8001,  8011,  8016,  8020,  8025,  8032,  8035,  8040,
    8047,  8051,  8057,  8061,  8067,  8068,  8069,  8075,  8081,  8085,
    8086,  8090,  8097,  8102,  8108,  8109,  8110,  8111,  8113,  8116,
    8119,  8122,  8122,  8139,  8142,  8155,  8181,  8182,  8236,  8240,
    8244,  8248,  8252,  8256,  8260,  8264,  8268,  8272,  8276,  8280,
    8284,  8288,  8294,  8295,  8298,  8299,  8303,  8311,  8320,  8321,
    8324,  8325,  8329,  8330,  8335,  8336,  8346,  8350,  8355,  8361,
    8371,  8382,  8393,  8398,  8403,  8404,  8410,  8418,  8437,  8455,
    8456,  8490,  8494,  8498,  8502,  8506,  8511,  8559,  8562,  8563,
    8568,  8569,  8574,  8580,  8580,  8597,  8603,  8620,  8623,  8628,
    8635,  8636,  8637,  8643,  8649,  8662,  8677,  8685,  8693,  8700,
    8710,  8717,  8718,  8728,  8736,  8747,  8786,  8796,  8806,  8816,
    8827,  8838,  8859,  8882,  8883,  8884,  8885,  8886,  8887,  8888,
    8889,  8890,  8891,  8894,  8905,  8916,  8921,  8926,  8931,  8936,
    8941,  8946,  8951,  8956,  8961,  8966,  8971,  8980,  8991,  8996,
    9001,  9018,  9023,  9028,  9033,  9038,  9043,  9048,  9053,  9058,
    9063,  9068,  9073,  9078,  9083,  9092,  9102,  9107,  9112,  9118,
    9133,  9140,  9166,  9177,  9182,  9189,  9192,  9197,  9200,  9200,
    9201,  9204,  9226,  9237,  9237,  9260,  9260,  9283,  9284,  9285,
    9288,  9293,  9300,  9301,  9305,  9311,  9314,  9317,  9322,  9323,
    9326,  9327,  9330,  9333,  9336,  9339,  9344,  9345,  9357,  9360,
    9365,  9368,  9373,  9378,  9382,  9386,  9392,  9397,  9403,  9408,
    9411,  9418,  9419,  9423,  9427,  9432,  9443,  9454,  9460,  9466,
    9472,  9486,  9487,  9490,  9491,  9492,  9493,  9496,  9508,  9514,
    9523,  9524,  9525,  9528,  9529,  9530,  9533,  9534,  9537,  9541,
    9545,  9548,  9551,  9554,  9559,  9565,  9569,  9572,  9576,  9582,
    9585,  9592,  9593,  9601,  9605,  9609,  9612,  9615,  9618,  9624,
    9628,  9631,  9635,  9641,  9646,  9648,  9654,  9660,  9666,  9669,
    9670,  9674,  9677,  9690,  9694,  9699,  9706,  9715,  9720,  9727,
    9732,  9741,  9742
};
#endif

/** Accessing symbol of state STATE.  */
#define YY_ACCESSING_SYMBOL(State) YY_CAST (yysymbol_kind_t, yystos[State])

#if YYDEBUG || 0
/* The user-facing name of the symbol whose (internal) number is
   YYSYMBOL.  No bounds checking.  */
static const char *yysymbol_name (yysymbol_kind_t yysymbol) YY_ATTRIBUTE_UNUSED;

/* YYTNAME[SYMBOL-NUM] -- String name of the symbol SYMBOL-NUM.
   First, the terminals, then, starting at YYNTOKENS, nonterminals.  */
static const char *const yytname[] =
{
  "END", "error", "\"invalid token\"", "ID", "HBLOCK", "POUND", "STRING",
  "WSTRING", "INCLUDE", "IMPORT", "INSERT", "CHARCONST", "WCHARCONST",
  "NUM_INT", "NUM_DOUBLE", "NUM_FLOAT", "NUM_LONGDOUBLE", "NUM_UNSIGNED",
  "NUM_LONG", "NUM_ULONG", "NUM_LONGLONG", "NUM_ULONGLONG", "NUM_BOOL",
  "TYPEDEF", "TYPE_INT", "TYPE_UNSIGNED", "TYPE_SHORT", "TYPE_LONG",
  "TYPE_FLOAT", "TYPE_DOUBLE", "TYPE_CHAR", "TYPE_WCHAR", "TYPE_VOID",
  "TYPE_SIGNED", "TYPE_BOOL", "TYPE_COMPLEX", "TYPE_NON_ISO_INT8",
  "TYPE_NON_ISO_INT16", "TYPE_NON_ISO_INT32", "TYPE_NON_ISO_INT64",
  "LPAREN", "RPAREN", "COMMA", "SEMI", "EXTERN", "LBRACE", "RBRACE",
  "PERIOD", "ELLIPSIS", "CONST_QUAL", "VOLATILE", "REGISTER", "STRUCT",
  "UNION", "EQUAL", "SIZEOF", "ALIGNOF", "MODULE", "LBRACKET", "RBRACKET",
  "BEGINFILE", "ENDOFFILE", "CONSTANT", "RENAME", "NAMEWARN", "EXTEND",
  "PRAGMA", "FEATURE", "VARARGS", "ENUM", "CLASS", "TYPENAME", "PRIVATE",
  "PUBLIC", "PROTECTED", "COLON", "STATIC", "VIRTUAL", "FRIEND", "THROW",
  "CATCH", "EXPLICIT", "STATIC_ASSERT", "CONSTEXPR", "THREAD_LOCAL",
  "DECLTYPE", "AUTO", "NOEXCEPT", "OVERRIDE", "FINAL", "CONCEPT",
  "REQUIRES", "USING", "NAMESPACE", "NATIVE", "INLINE", "TYPEMAP", "ECHO",
  "APPLY", "CLEAR", "SWIGTEMPLATE", "FRAGMENT", "WARN", "LESSTHAN",
  "GREATERTHAN", "DELETE_KW", "DEFAULT", "LESSTHANOREQUALTO",
  "GREATERTHANOREQUALTO", "EQUALTO", "NOTEQUALTO", "LESSEQUALGREATER",
  "ARROW", "QUESTIONMARK", "TYPES", "PARMS", "NONID", "DSTAR", "DCNOT",
  "TEMPLATE", "OPERATOR", "CONVERSIONOPERATOR", "PARSETYPE", "PARSEPARM",
  "PARSEPARMS", "DOXYGENSTRING", "DOXYGENPOSTSTRING", "LOR", "LAND", "OR",
  "XOR", "AND", "LSHIFT", "RSHIFT", "PLUS", "MINUS", "STAR", "SLASH",
  "MODULO", "UMINUS", "NOT", "LNOT", "CAST", "DCOLON", "$accept",
  "program", "interface", "declaration", "swig_directive",
  "extend_directive", "$@1", "apply_directive", "clear_directive",
  "constant_directive", "echo_directive", "stringtype", "fname",
  "fragment_directive", "include_directive", "@2", "includetype",
  "inline_directive", "insert_directive", "module_directive",
  "native_directive", "pragma_directive", "pragma_arg", "pragma_lang",
  "rename_directive", "rename_namewarn", "feature_directive",
  "stringbracesemi", "featattr", "varargs_directive", "varargs_parms",
  "typemap_directive", "typemap_type", "tm_list", "tm_list_builder",
  "typemap_parm", "types_directive", "template_directive",
  "warn_directive", "c_declaration", "$@3", "c_decl", "c_decl_tail", "$@4",
  "initializer", "cpp_alternate_rettype", "cpp_lambda_decl",
  "lambda_introducer", "lambda_template", "lambda_body", "lambda_tail",
  "$@5", "c_enum_key", "c_enum_inherit", "c_enum_forward_decl",
  "enum_closed", "enum_opened", "c_enum_decl", "c_constructor_decl",
  "deduction_guide", "cpp_declaration", "cpp_class_decl", "@6", "$@7",
  "@8", "$@9", "cpp_opt_declarators", "cpp_forward_class_decl",
  "cpp_template_decl", "$@10", "cpp_template_possible", "cpp_concept_decl",
  "template_parms", "template_parms_builder", "templateparameter",
  "cpp_using_decl", "using_conversion", "using_scope",
  "cpp_namespace_decl", "@11", "@12", "cpp_members", "cpp_members_builder",
  "cpp_member_no_dox", "cpp_member", "$@13", "cpp_constructor_decl",
  "cpp_destructor_decl", "cpp_conversion_operator", "cpp_catch_decl",
  "cpp_static_assert", "cpp_protection_decl", "cpp_swig_directive",
  "cpp_vend", "anonymous_bitfield", "anon_bitfield_type", "storage_class",
  "storage_class_list", "storage_class_raw", "parms", "rawparms",
  "parm_no_dox", "parm", "valparms", "valparms_builder", "valparm",
  "def_args", "parameter_declarator", "plain_declarator", "declarator",
  "notso_direct_declarator", "direct_declarator", "abstract_declarator",
  "direct_abstract_declarator", "pointer", "cv_ref_qualifier",
  "ref_qualifier", "type_qualifier", "type_qualifier_raw", "type",
  "rawtype", "type_right", "decltype", "@14", "decltypeexpr",
  "primitive_type", "primitive_type_list", "type_specifier", "definetype",
  "default_delete", "deleted_definition", "explicit_default", "ename",
  "constant_directives", "optional_ignored_defines",
  "optional_enum_value_defines", "enumlist", "enumlist_item",
  "edecl_with_dox", "edecl", "etype", "expr", "exprmem", "constraint",
  "constraint_or", "constraint_and", "constraint_primary", "@15",
  "requires_expression", "requirement_parameter_list_opt",
  "requirement_body", "exprsimple", "valexpr", "exprnum", "exprcompound",
  "variadic_opt", "inherit", "raw_inherit", "$@16", "base_list",
  "base_specifier", "@17", "@18", "access_specifier", "templcpptype",
  "cpptype", "classkey", "classkeyopt", "opt_virtual",
  "virt_specifier_seq", "virt_specifier_seq_opt", "requires_clause_opt",
  "class_virt_specifier_opt", "exception_specification",
  "qualifiers_exception_specification", "cpp_const", "ctor_end",
  "ctor_initializer", "mem_initializer_list", "mem_initializer",
  "less_valparms_greater", "identifier", "idstring", "idstringopt",
  "idcolon", "idcolontail", "idtemplate", "idtemplatetemplate",
  "idcolonnt", "idcolontailnt", "string", "wstring", "stringbrace",
  "options", "kwargs", "kwargs_builder", "stringnum", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-1116)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-650)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
     322,  8091,  8193,   267,   269,  7532, -1116, -1116, -1116, -1116,
   -1116, -1116, -1116, -1116, -1116, -1116, -1116, -1116, -1116, -1116,
   -1116, -1116, -1116, -1116, -1116, -1116, -1116, -1116, -1116, -1116,
     218,    57,    57,   249,  1891, -1116, -1116,   -21,   180,  9025,
     382, -1116,   344,  9097, -1116,  1291,   230, -1116, -1116, -1116,
    4631, -1116,   382,   180,   332,   -22, -1116,   408, -1116,  8603,
   -1116,   313, -1116, -1116, -1116,   447, -1116, -1116,    53,   459,
    8769, -1116, -1116,   459,   492,   496,   503, -1116, -1116, -1116,
     516, -1116,   531, -1116, -1116,   121,   274,   545,   122,   549,
     575,  9169,  9169,   580,   598,   636,   610,  9382, -1116, -1116,
   -1116, -1116, -1116, -1116, -1116, -1116, -1116, -1116, -1116,   459,
   -1116, -1116, -1116, -1116, -1116, -1116,  1901, -1116, -1116, -1116,
   -1116, -1116, -1116, -1116, -1116, -1116, -1116, -1116, -1116, -1116,
   -1116, -1116, -1116, -1116, -1116, -1116, -1116, -1116,  9241,  1790,
   -1116, -1116, -1116, -1116, -1116, -1116, -1116,  7190,  3067,  3747,
      66,   446,  1098,   729,   382, -1116, -1116,   607,   435,   607,
     437,  2132,   539,   291,  3203, -1116, -1116, -1116, -1116,  1891,
   -1116,   729,   587, -1116, -1116, -1116,   729, -1116, -1116, -1116,
    1891,    59,   395, -1116, -1116,   637, -1116,    28, -1116,   124,
   -1116,  9576,   311,   124,   124,    93,  9313,  2787,   633,    37,
   -1116,   522,    59,    59,   124,  8399,  8603, -1116,   382,   382,
     643,   569,   547,   314, -1116,   173,   669,    59, -1116, -1116,
     124, -1116,   719,  8603,   684,  7017,   688,   694, -1116,   124,
     636,   719,  8603, -1116, -1116,   382,  8501,   382,   382, -1116,
   -1116,   382,   243,   636,  1531,   175,   707,   124,   479,   551,
     624,  2787,   382,  3445,   289,   657,   636, -1116,  2817,  7304,
    1584,  1584,   726,   727,  2230,    80, -1116, -1116, -1116, -1116,
   -1116, -1116, -1116, -1116, -1116, -1116, -1116, -1116, -1116,  6739,
   -1116,  8952,   720,   731,   735, -1116, -1116,  6739,  6739,  6739,
    6739,  6739,  6739,   736,   724, -1116, -1116, -1116,  2510,    31,
   -1116, -1116, -1116, -1116, -1116,    38,   606,   700, -1116,  6870,
     744,  7304,  1335,   382,   493,   437, -1116, -1116,  1335,   493,
     437, -1116,   729, -1116, -1116,  8603,  3883, -1116,  8603,  4019,
    1335,  1650,  1792,   729,   493,   437, -1116,   668,  1590,    59,
   -1116, -1116,   -22, -1116,   683,   750, -1116,  1268,  2510,    70,
      78, -1116,   729,  1891, -1116, -1116, -1116,   -22,   794,  8295,
   -1116,   755, -1116, -1116,   758,   719,   382,   382, -1116, -1116,
     746,   761,   772, -1116, -1116, -1116,   253,   607,   509,  3339,
   -1116, -1116, -1116, -1116,   382,   775,   763,   787,   790,   797,
   -1116,   798,   255,   800, -1116,  9313, -1116,   805,  9313,   395,
   -1116,   382, -1116,   808,   810, -1116,   813,  9169, -1116, -1116,
     518, -1116, -1116,  9169, -1116,   814, -1116,   704,   406,   817,
     378,   738,   760,   820, -1116, -1116,   178,   826, -1116, -1116,
   -1116, -1116,   123,  1974,  1974,   971,   362,   759,   839,   271,
    1335,  1335,   841,  8603,  1335,  1341,  2067,   777,  1590,   975,
      21,   825,   150,  7418,   975, -1116,   847, -1116,   325,  2787,
     719,   862, -1116,  3714,   449,   449,  2896,   310,   583, -1116,
     586, -1116, -1116,   449,   449,   653,   793,   380,  3171,   819,
   -1116,   871,   736, -1116, -1116, -1116,  8603,   868,  4399, -1116,
   -1116, -1116, -1116, -1116, -1116, -1116,  4155,  4291,  4427,  4563,
    6739,  6739,  4699,  4835,  4971,  5107,  5243,  5379,  5515,  5651,
    5787,  5923,  6059,  6195, -1116,   917,   925,   927,   929, -1116,
   -1116, -1116, -1116,  8603,  2259,    22,   493, -1116,  8603,  6331,
     493,   895, -1116,  9767,   904, -1116,  9848,   493,  1335,   493,
     437, -1116,  1335,   493,   437, -1116,   729,  1455,  1335,   903,
    2129,   493,   198,   180, -1116, -1116,  3203, -1116, -1116, -1116,
    8603, -1116,  8603,   302,   912, -1116, -1116,  2314, -1116,   124,
     914,  8603,   915,   923, -1116,   599,  2653,   934,  8603,  2787,
     928, -1116,   940, -1116, -1116, -1116,  7017,  7646,   941, -1116,
    1790,  9169,   949,   946,  8603, -1116,   608,   959,   124,  8603,
     415, -1116, -1116,  8501,   902,  8501, -1116,  8603, -1116,   380,
    1175,  1569,    48, -1116,   966,  1335,  1335,  1729,   198,   970,
     196,   924,   935,   542, -1116, -1116,   860, -1116,   950, -1116,
   -1116,   937,    90,  2397,  9645,   343,   979,   342,   407,   955,
   -1116, -1116, -1116,   958,   975, -1116, -1116,   793,   729, -1116,
   -1116, -1116,   968,   529,   993,   994,   380,  7011,  6467,  3475,
    3611,  6875,    63,  6603,    59,   998, -1116, -1116, -1116,  1353,
   -1116,  1353, -1116,  2372, -1116,  2372,  1149,  3033, -1116,  3304,
   -1116,  4256, -1116,  4392, -1116,  4264, -1116,  4399, -1116,   938,
   -1116,   938, -1116,   675, -1116,   675, -1116, -1116, -1116, -1116,
   -1116, -1116, -1116, -1116, -1116, -1116,   999,   677,   793, -1116,
     198,  1000, -1116,  9880,  1936, -1116,   950, -1116,   493,   493,
    1335,   996,  2256,   493,   437,   198,   493,  1335,  1335,   493,
     493, -1116, -1116, -1116, -1116, -1116, -1116,   719,  8603,  7760,
   -1116, -1116,   406, -1116,   988, -1116,  1006, -1116, -1116, -1116,
   -1116,   719,  1003,   200,  1010,  2042, -1116,   975, -1116, -1116,
    1015, -1116, -1116,  7874,  9313,   486,  8603, -1116,  1020,   926,
   -1116,   338,   964, -1116,  1029,  1033, -1116, -1116, -1116,  1042,
   -1116,   719, -1116,   984,   542,   997, -1116,  1049, -1116,   380,
     975,   254,  1335, -1116,  8603,  6739, -1116, -1116, -1116, -1116,
   -1116,   965,   976, -1116, -1116, -1116, -1116, -1116,   542, -1116,
   -1116,  9714,  1050, -1116,   995,  1053, -1116, -1116, -1116,  7067,
    2545,  6739,   381, -1116, -1116,  1057, -1116,   932,  2937,  1060,
     283,   729, -1116, -1116, -1116,  1067,  1068, -1116,  1069,  3850,
    6739,  6739,  9313,  6739,  1073,  1074,  1076,  3986,  1082, -1116,
    6739, -1116, -1116,   681, -1116, -1116, -1116, -1116,   493,  1335,
    1335,   493,   493,   493,   493,  1085, -1116,  2314,   950,  2937,
    2314,   124,  1087, -1116,   975,  1089, -1116, -1116,  2787,    34,
   -1116,  9169, -1116,  1092,   950,   213,    59,   352, -1116,  3203,
     286, -1116,  8603,   565, -1116,   382,  1720,   222,  7988,  1091,
   -1116,  1094,  4122, -1116,   542,   542, -1116,   662, -1116, -1116,
     902, -1116,  1077,  8603,  3339,  9313,  1086,  1055, -1116,  1101,
    2510, -1116, -1116, -1116, -1116, -1116,   955, -1116, -1116, -1116,
     382, -1116, -1116, -1116,  1096,  1070,  1072,  1079,  9765, -1116,
   -1116, -1116, -1116, -1116, -1116, -1116, -1116, -1116, -1116, -1116,
   -1116, -1116, -1116, -1116, -1116, -1116, -1116, -1116, -1116,  1119,
    8667,  1044, -1116, -1116, -1116, -1116, -1116, -1116, -1116, -1116,
    2115, -1116, -1116, -1116,  9714, -1116, -1116, -1116, -1116, -1116,
   -1116, -1116,  6739,  6739, -1116, -1116, -1116,  2646, -1116,   493,
     493,   602, -1116, -1116,   607,  1128,   719,  1010,  7050,   415,
   -1116,  1132, -1116,  1133, -1116, -1116, -1116,   338, -1116, -1116,
     338,  1075, -1116, -1116,  1150,   464,  1136,    53,   382,  9479,
   -1116, -1116, -1116, -1116, -1116, -1116, -1116, -1116, -1116,  8841,
   -1116,  1139, -1116, -1116,   662, -1116,   976, -1116, -1116,   463,
     502,  1077, -1116,    71,  1146,    92,  1152,  1151,   902,   648,
     382,   589, -1116,  2787, -1116,    57,   955, -1116, -1116, -1116,
   -1116, -1116, -1116,  9846, -1116, -1116,  1121,  1130,  9313,    59,
    1134,  3581,  1135,   250,  2937,   662, -1116, -1116, -1116,  1164,
    1165, -1116, -1116, -1116,   975, -1116, -1116, -1116, -1116, -1116,
    1168,  1169, -1116,   607,  9313,  1166,  8501,  2787, -1116, -1116,
     381,  8603, -1116,   483, -1116,    59,  1077, -1116,  1170, -1116,
      55, -1116,  1177,   621, -1116,  1180,  1182,  1185,  1181,   533,
   -1116, -1116,   975, -1116,   382,  2937,  7052,   131,  1188,  6739,
    7418, -1116,  1184,   463, -1116, -1116,  1191, -1116, -1116, -1116,
    7017,   542,  1131,    32, -1116,  1195, -1116, -1116, -1116, -1116,
   -1116,  1077,  7071,  1077, -1116,  1077, -1116, -1116, -1116, -1116,
     382, -1116, -1116, -1116,   463,    57,  1193, -1116, -1116,   975,
    8603,  1197,  1200,    88,  8603,  2362,  1202, -1116,   381, -1116,
    1205,  1207,   902,  2681,   975,  1211, -1116,  6739, -1116,   975,
   -1116, -1116,  1213,   381, -1116, -1116,   463,  1212,  8603,  8603,
    8603,  1215,  1216, -1116,  7067,  7052, -1116, -1116, -1116, -1116,
      45, -1116, -1116,  2510,   463, -1116, -1116,   381,   975,  1217,
    1221,  1226,  8603,   975, -1116, -1116,  9313,   483,   381, -1116,
   -1116,   614,   975,   975,   975,  1228, -1116,   902, -1116, -1116,
   -1116, -1116,  3339, -1116, -1116, -1116,   975,  1227,  1230, -1116,
     483, -1116, -1116
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int16 yydefact[] =
{
      12,     0,     0,     0,     0,     0,     4,   630,   428,   436,
     429,   430,   433,   434,   431,   432,   416,   435,   415,   437,
     438,   439,   440,   441,   304,   404,   405,   406,   583,   584,
     152,   566,   566,     0,   316,   631,   632,     0,   642,     0,
       0,   305,     0,     0,   402,   316,   409,   420,   414,   425,
     426,   582,     0,   649,   418,   640,     6,     0,     8,   298,
       1,    17,    62,    58,    59,     0,   285,    16,   282,   673,
       0,    78,    79,   673,    74,     0,     0,   284,   286,   287,
       0,   288,     0,   289,   290,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    10,    11,
       9,    13,    20,    21,    22,    23,    24,    25,    26,   673,
      27,    28,    29,    30,    31,    32,     0,    33,    34,    35,
      36,    37,    38,    14,   105,   111,   107,   106,    18,   108,
      15,   164,   165,   166,   167,   168,   169,   114,     0,   278,
     280,   154,   153,   565,   580,   581,   421,   298,     0,     0,
     642,   566,   566,   396,     0,   319,   300,   316,   328,   316,
     376,   566,   356,     0,   308,   643,   306,   417,     3,   316,
     403,   408,   418,   413,   299,   411,   410,   427,   419,   650,
     316,     0,     0,   638,     5,     0,   291,   292,    19,     0,
     664,     0,   283,     0,     0,     0,     0,     0,   407,   649,
     418,   589,     0,     0,     0,   298,   298,   256,     0,     0,
       0,     0,     0,   640,   214,   649,     0,     0,    60,    61,
       0,    48,    49,   298,     0,   324,     0,    96,    97,   637,
       0,   104,   298,   134,   133,     0,   197,     0,     0,   141,
     132,     0,   136,     0,     0,     0,     0,     0,   328,     0,
     356,     0,   449,     0,   570,   418,   282,   281,     0,   298,
     566,   566,     0,     0,   566,   418,   668,   494,   495,   513,
     514,   515,   516,   517,   518,   519,   520,   521,   522,     0,
     315,     0,     0,     0,   488,   446,   447,     0,     0,     0,
       0,     0,     0,   470,   313,   443,   444,   445,   442,   491,
     503,   501,   469,   490,   502,   418,   492,   493,   387,     0,
       0,   298,   565,     0,   330,   378,   380,   348,   565,   329,
     377,   379,   395,   357,   317,   298,     0,   318,   298,     0,
     565,   566,   566,   394,   325,   371,   370,   348,   381,     0,
     644,   651,   641,   311,     0,   307,   309,   407,     0,   469,
     418,   302,   412,   316,   301,   648,   647,   646,     0,   298,
     294,   293,   634,   633,     0,   635,     0,     0,   663,   109,
     677,     0,   674,    66,    47,    46,     0,   316,   328,     0,
     586,   587,   585,   588,     0,     0,    70,    88,     0,     0,
      90,     0,     0,     0,   205,     0,   204,     0,     0,   211,
      12,     0,   212,     0,     0,    95,     0,     0,    99,   321,
     328,   322,    42,     0,   636,     0,    52,     0,    51,     0,
       0,     0,     0,   196,   198,   203,   582,     0,   135,   181,
     138,   137,     0,     0,     0,     0,   633,     0,     0,     0,
       0,     0,     0,   298,     0,     0,     0,   348,     0,   614,
     356,   156,   649,   298,   614,   568,     0,   567,   419,     0,
     283,     0,   422,     0,   566,   566,   566,   418,     0,   356,
       0,   392,   389,   566,   566,     0,   356,   381,     0,   501,
     496,     0,     0,   500,   497,   498,   298,     0,   511,   562,
     561,   512,   563,   564,   476,   314,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   475,     0,     0,     0,     0,   667,
     666,   665,   388,   298,   566,   418,   341,   349,   298,     0,
     340,     0,   366,     0,     0,   385,     0,   337,   565,   327,
     375,   373,   565,   326,   374,   372,   393,   383,     0,     0,
       0,   331,   382,     0,   639,   629,     0,   303,   645,     7,
     298,   295,   298,     0,     0,   184,    12,     0,   672,     0,
       0,   298,     0,     0,    73,     0,     0,     0,     0,     0,
       0,   207,     0,   209,   210,   206,   324,     0,     0,    12,
     279,     0,   100,     0,   298,    98,     0,     0,     0,     0,
       0,   140,   139,   197,   599,     0,   200,   298,    56,     0,
       0,     0,     0,    75,     0,     0,     0,     0,     0,     0,
     603,   592,   593,     0,   401,   400,   608,   399,   397,   604,
     609,   611,     0,     0,     0,     0,     0,   418,   316,   591,
     173,   178,   600,   570,   614,   424,   423,     0,   381,   361,
     360,   358,     0,   383,     0,     0,   382,   504,     0,     0,
       0,   396,     0,     0,     0,     0,   489,   486,   558,   540,
     557,   539,   553,   535,   554,   536,   559,     0,   552,   534,
     551,   533,   547,   529,   548,   530,   546,   528,   549,   531,
     550,   532,   541,   523,   542,   524,   543,   525,   544,   526,
     545,   527,   474,   472,   473,   471,     0,     0,   348,   350,
     381,     0,   353,     0,   368,   367,   390,   386,   339,   338,
       0,     0,     0,   332,   384,     0,   342,     0,     0,   336,
     333,   652,   310,   297,   296,    64,    65,    63,   298,     0,
     679,   682,   681,   675,   678,    44,     0,    43,    39,    72,
      69,    71,     0,   681,    88,     0,    91,   614,   255,   208,
       0,   215,   216,     0,     0,     0,   298,    41,     0,     0,
     657,   655,     0,    55,     0,     0,   671,    85,   670,     0,
     102,   669,    84,     0,     0,   179,   199,     0,    12,     0,
     614,     0,     0,   368,   298,     0,   606,   595,   594,   483,
     613,   477,   478,   480,   485,   482,   610,   398,     0,   121,
     119,     0,     0,   145,   147,     0,   155,   157,   159,   614,
       0,     0,     0,   130,   590,   569,   571,   573,     0,     0,
       0,   382,   359,   362,   364,     0,     0,   505,     0,     0,
       0,     0,   395,     0,     0,     0,     0,     0,     0,   487,
       0,   369,   351,     0,   355,   354,   320,   391,   343,     0,
       0,   335,   334,   347,   346,     0,   110,     0,   368,     0,
       0,     0,     0,    82,   614,     0,   112,   213,     0,   649,
      93,     0,    92,     0,   368,     0,     0,     0,   653,   308,
       0,    50,   298,     0,   598,     0,   279,     0,     0,     0,
      77,     0,     0,   484,     0,     0,   612,   597,   124,   146,
     599,   123,   453,   298,     0,     0,   609,   622,   162,     0,
     131,   129,   126,   125,   128,   115,   591,   578,   577,   579,
       0,   575,   221,   242,     0,     0,     0,     0,   279,   267,
     268,   261,   269,   240,   236,   265,   260,   262,   263,   264,
     266,   241,   237,   238,   224,   231,   230,   234,   233,     0,
     279,   243,   222,   225,   226,   229,   235,   227,   228,   239,
       0,   170,   122,   120,     0,   363,   365,   555,   537,   508,
     507,   506,     0,     0,   556,   538,   499,   560,   352,   345,
     344,     0,   680,   676,   316,     0,   681,    88,     0,     0,
      89,     0,    67,     0,   101,   323,   658,   656,   662,   661,
     660,     0,    53,    54,     0,   316,     0,   282,     0,     0,
     187,   194,   188,   191,   190,   180,   193,   189,   192,     0,
     182,     0,    57,    76,   602,   607,   479,   481,   596,   316,
       0,   450,   452,   462,     0,   456,     0,     0,   599,     0,
       0,     0,   116,     0,   572,   566,   591,   246,   258,   257,
     259,   244,   174,   279,   223,   245,   416,   415,     0,     0,
       0,     0,   414,   418,     0,   597,   510,   509,   185,     0,
       0,    40,    87,    83,   614,    80,    68,    94,   654,   659,
       0,     0,   202,   316,     0,     0,   197,     0,   183,   605,
       0,   298,   148,     0,   451,     0,   453,   464,   466,   158,
     453,   458,   457,     0,   619,     0,     0,   621,   623,     0,
     615,   616,   614,   574,     0,     0,     0,     0,     0,     0,
     298,   232,     0,   316,   186,    45,     0,   103,    86,   201,
     324,     0,     0,   356,   118,     0,   150,   149,   144,   465,
     463,   455,     0,   453,   459,   453,   617,   618,   163,   620,
       0,   625,   627,   628,   316,   566,     0,   176,   175,   614,
     298,     0,     0,     0,   298,     0,     0,   171,     0,    81,
       0,     0,   599,     0,   614,     0,   454,     0,   160,   614,
     461,   460,   624,     0,   576,   247,   316,     0,   298,   298,
     298,     0,     0,   273,   614,     0,   117,   113,   195,   179,
       0,   151,   467,   468,   316,   626,   127,     0,   614,     0,
       0,     0,   298,   614,   248,   172,     0,     0,     0,   177,
     254,     0,   614,   614,   614,     0,   249,   599,   142,   161,
     270,   272,     0,   252,   251,   250,   614,     0,     0,   253,
       0,   271,   143
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
   -1116, -1116,  -363, -1116, -1116, -1116, -1116,     1,     9,    96,
      20,  -528, -1116,    27,    62, -1116, -1116, -1116,    67, -1116,
   -1116,    68, -1116, -1116,    82, -1116,    83,  -703,  -697,    87,
   -1116,    89, -1116,  -346, -1116,   -61,    97,    98,   105,   114,
   -1116,   383, -1017, -1116,  -975,  -183, -1116, -1116, -1116, -1115,
    -726, -1116,   -84, -1116, -1116, -1116, -1116, -1116, -1116,   396,
   -1116,    23, -1116, -1116, -1116, -1116,    72,    35,    42, -1116,
   -1116, -1116,  -593, -1116,   671,   118, -1116, -1116, -1116, -1116,
   -1116,  -813, -1116,  -878,   333, -1116,   402, -1116,   403,   139,
   -1116, -1116, -1116,  -534, -1116, -1116,    10, -1116,  1161,   -50,
   -1116,  1262,    16,   413, -1116,   751,   -78,     8,  -575,   412,
    1664,   -18,  -143,  1210,    86,  -640,   685,    -1,  1209,   -41,
    1141,    -9,   -73, -1116, -1116,   -77,  1264, -1116,  -266,  -145,
   -1116, -1116, -1116,  -976,   212, -1116,  -718, -1116, -1116,   214,
   -1116,  1462, -1116,  -765, -1116,   416,   419, -1116,  -600, -1116,
   -1116,  -170,  -157,  -521, -1116,   -10,   687, -1116, -1116, -1116,
     411, -1116, -1116, -1116,  -201,   -85, -1116, -1116,   276,  -584,
     265,  -862, -1116,  -621,   628,   370,   144, -1116, -1116,   183,
      -5,  1189,  -163, -1116,   718,  -242,   -83,  1187, -1116,  -330,
    1326, -1116,   588,   292,  -176, -1116,  -527
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
       0,     4,     5,   100,   101,   102,   869,   939,   940,   941,
     942,   416,   417,   943,   944,   788,   109,   110,   945,   112,
     113,   946,   750,   203,   947,   116,   948,   780,   577,   949,
     389,   950,   404,   226,   227,   228,   951,   952,   953,   954,
     566,   124,   925,  1053,   822,   237,   125,   814,   910,  1103,
    1148,  1185,    40,   635,   126,  1152,   912,   127,   128,   129,
     130,   955,  1074,  1205,   828,  1126,  1168,   956,   957,   896,
    1025,  1026,   422,   423,   424,   958,   210,   211,   135,   589,
     400,   959,   960,   961,   962,  1125,   963,   964,   965,   966,
     137,   967,   968,  1230,   969,  1070,   970,   139,   140,   262,
     186,    41,   187,   344,   345,   346,   155,   174,   408,   157,
     314,   248,   159,   160,   249,   626,   627,   196,    44,   293,
     198,    46,    47,   258,   462,    48,    49,    50,   294,   362,
     296,   297,   451,  1042,  1043,  1187,  1044,  1045,  1106,  1107,
    1212,   298,   299,   800,   801,   802,   803,   903,   300,   487,
     667,   301,   302,   303,   304,   336,   456,   457,   639,   825,
     826,   930,  1056,   931,    51,    52,   383,   384,   827,   629,
    1039,   785,   643,   630,   631,  1231,   918,  1051,  1117,  1118,
     179,    53,   370,   415,   305,   183,    55,   357,   772,   888,
     306,   307,   782,   194,   371,   372,   743
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      43,    43,   213,   295,   263,   806,   103,   349,   366,   185,
     783,   760,   241,   238,   104,   138,   158,    42,    57,   894,
     240,   144,   145,   804,   239,   106,   364,   158,   131,   197,
     224,   373,   107,   165,   171,   426,   796,   587,    43,   740,
     132,   387,   156,   906,   405,   176,   741,   133,  1040,   754,
     225,   225,   873,   254,   252,   741,   995,   872,    43,   190,
    1061,   593,     7,   709,  1100,  1104,   414,   108,   438,   310,
     359,   514,   111,   114,     7,   633,   857,  1002,   515,   324,
     341,   327,   411,  1144,   442,   517,  1183,   115,   117,   709,
    1102,   379,   118,   374,   119,  1227,   181,   253,   355,   341,
     554,   105,   120,   121,   843,   143,   367,   238,   180,   479,
     122,   483,  -312,   572,   240,   558,   263,    70,   239,   123,
     161,   182,   163,   134,     7,   517,   218,     7,  1200,   368,
     190,   161,  1250,   809,  1110,   810,   375,   164,   448,   710,
     164,   316,   321,   516,   136,   165,    43,    35,    36,   448,
     518,   158,   322,   360,   361,   390,   391,  1226,  1178,    35,
      36,  1206,   158,    43,   180,   792,   180,   219,   263,   164,
     352,  1170,   191,   406,  -312,  1186,  1216,   351,     7,   378,
     343,  1153,   419,   608,   804,  1061,  1115,   171,   354,  1193,
     518,   844,   208,  -448,   845,  -448,  1105,   477,   916,   333,
    1229,     7,   811,   739,    43,    43,   368,   410,   804,    35,
      36,  1239,    35,    36,   209,   439,     7,  1111,  1112,  1201,
    -316,  1217,    43,   440,   333,  -448,   763,   401,   994,   285,
     286,    43,   148,   264,   295,    43,   795,    37,   439,  1228,
     482,    38,   468,   470,  1005,   765,   475,    25,    26,    27,
     316,   321,   425,   164,  -635,   161,     7,  1031,    43,  1171,
     368,  1132,  1172,    35,    36,  1030,   161,   153,    58,    60,
     141,    25,    26,    27,     7,   531,   164,     7,   534,    25,
      26,    27,  -316,   164,   621,   622,    35,    36,   142,   146,
    1012,    37,     7,  1131,     7,    38,  1085,   900,   581,   570,
    1082,    35,    36,   582,   804,   804,   735,    59,   190,   561,
      43,   161,  1166,   175,    37,   313,   341,   368,    38,   214,
    1209,   541,   545,  1038,    43,  -277,   972,    43,   973,   158,
     435,  1013,   546,  1006,   655,   158,   459,   552,   313,   992,
     993,    35,    36,   997,   168,   466,   741,   736,   606,   741,
     624,  1079,   595,   625,   584,     7,   369,   586,    43,    35,
      36,   557,    35,    36,   455,   201,   225,   815,   641,    37,
    -601,   430,   225,    38,   431,  1247,  1181,    35,    36,    35,
      36,   433,   921,     7,   434,     7,   817,    37,   818,   153,
      37,    38,  1154,   614,    38,   974,   180,   524,     7,   349,
    -601,   243,   426,   636,   426,    37,   744,   153,   184,    38,
     339,   340,   368,   752,   642,   468,   470,   475,   180,   776,
     147,   190,   774,   922,   923,   898,   924,   648,   180,    25,
      26,    27,   181,   161,   188,  1190,   665,  1191,   149,   161,
      35,    36,    43,   411,     1,     2,     3,   618,   628,     7,
    1099,   599,    43,   628,   316,   321,   886,   399,   777,   609,
     778,   820,   435,   541,   545,   164,   655,     7,    35,    36,
      35,    36,  1009,   706,   652,   325,   656,   328,   711,  -649,
    -649,   887,   821,    35,    36,    43,   311,   189,   295,   259,
     776,  1038,   190,   326,   312,   329,    37,   143,    37,   193,
     150,  1238,    38,  1142,   149,  -649,   601,   149,   151,   602,
     733,   152,   734,   836,   339,   356,   153,   148,   148,   443,
     154,   746,    43,  1146,  1252,   611,  1147,    43,   247,   880,
     779,   778,   202,   528,    35,    36,   204,   326,   821,   435,
     881,   804,  1101,   205,   768,     7,   725,  1102,   731,   571,
     225,   529,    35,    36,     7,    43,   206,   787,   594,    43,
     823,    43,    37,   161,   662,  1180,    38,   326,   410,   259,
      43,   207,   343,  1162,   380,   381,   326,    43,  1163,   221,
      37,   190,   799,   916,    38,   217,   313,   149,   103,   220,
     396,   439,   382,    43,   756,   397,   104,   138,    43,   444,
     764,   398,    43,   749,    43,   190,    43,   106,   789,   377,
     131,     7,   368,   519,   107,   775,   725,    28,    29,   425,
     229,   425,   132,   443,   649,   816,   443,   650,   907,   133,
      35,    36,  1120,   284,  1121,    31,    32,   409,   230,    35,
      36,   326,   190,   628,   326,  1078,   836,   831,  1047,   108,
     232,    25,    26,    27,   111,   114,   338,  1240,    37,  1241,
     842,   148,    38,   449,  1156,   454,  1157,    37,  1242,   115,
     117,    38,   161,   353,   118,   295,   119,  1088,   358,   445,
    1089,   173,   446,   105,   120,   121,   394,   333,   865,  1236,
     395,   313,   122,   443,   651,   161,    35,    36,  1243,  1244,
    1245,   123,    25,    26,    27,   134,   520,   521,   752,   831,
       7,   326,  1249,   628,   402,   628,   883,   528,   852,    54,
      54,   528,   988,   878,   769,   368,   136,   238,   770,   407,
     624,   412,   349,   625,   240,   529,   413,    43,   239,   529,
     103,   448,   161,   459,   901,   597,   598,   439,   104,   138,
     621,   622,   162,   285,   286,   441,   628,    54,   167,   106,
     484,   172,   131,   162,   103,    43,   107,   471,   472,   295,
     178,   485,   104,   138,   132,   486,   494,    54,    25,    26,
      27,   133,   495,   106,   523,   547,   131,   555,   200,   628,
     107,  1075,   556,    43,   559,    35,    36,   562,   132,   563,
     567,   108,   568,   212,   216,   133,   111,   114,  1015,   200,
     200,   511,   512,   513,   569,   242,   574,   575,   628,   632,
    1003,   115,   117,    37,   638,   108,   118,    38,   119,   576,
     111,   114,   578,   171,   250,   105,   120,   121,   579,   580,
     225,   603,  1014,   583,   122,   115,   117,   313,   585,   590,
     118,   591,   119,   123,   592,   596,   255,   134,   600,   105,
     120,   121,   605,  1046,   604,   265,   607,   628,   122,   317,
     317,   644,   323,   628,  1048,   161,   609,   123,   136,   337,
     610,   134,   350,   628,   613,   254,   252,   162,    43,   654,
     238,    43,   640,  1072,   617,   426,   628,   240,   162,   103,
     634,   239,   136,   645,  1116,   343,  1029,   104,   138,   242,
     653,   664,    43,   666,   200,   250,  1080,   815,   106,  1022,
     702,   131,   663,    54,    54,   107,   392,   393,   703,  1071,
     704,  1023,   705,   132,   241,   238,   714,  1092,  1024,   619,
     133,    54,   240,   162,   254,   716,   239,   620,   621,   622,
      54,   727,   738,   420,    54,   427,   428,   745,   747,   429,
     108,   823,   437,   317,   317,   111,   114,   447,   748,   450,
     167,   250,   458,   758,     7,   755,  1248,   467,   469,   469,
     115,   117,   476,   759,   762,   118,  1128,   119,  1071,   766,
     628,   757,   767,   784,   105,   120,   121,   411,   409,    25,
      26,    27,   773,   122,   927,   928,   929,   793,  1041,   832,
     794,   376,   123,   797,   830,  1139,   134,    25,    26,    27,
     819,   654,   790,   798,    25,    26,    27,  1127,   808,   525,
     317,   527,   824,   455,   833,   834,   317,   136,   295,   849,
     851,   854,   867,    54,   859,  1123,    54,   868,   317,   317,
     317,  1145,   871,  1140,   619,   823,   317,   870,   876,    35,
      36,   884,   620,   621,   622,   162,   623,   889,   835,   885,
     890,   162,   509,   510,   511,   512,   513,    54,   624,   891,
    1176,   625,   892,   628,   564,   565,   823,    37,   893,   895,
     897,   150,   904,   908,   437,    43,   911,   295,   909,   926,
      43,     7,   573,   624,   905,   971,   625,   333,   975,   976,
     977,   154,   425,   200,   982,   983,   200,   984,   823,   588,
    1197,   628,   410,   986,  1202,   200,   991,   875,   998,    43,
    1050,   200,  1000,  1004,  1033,  1034,   823,  1041,   311,    70,
    1049,  1057,    45,    45,  1052,  1058,   318,  1059,  1219,  1220,
    1221,   469,   469,   469,  1060,  1194,   149,   612,   317,   317,
     899,    54,   317,   317,   317,  1062,   317,   874,   628,    43,
    1065,   637,  1235,    43,  1081,  1086,  1087,   250,     7,  1090,
      45,   190,  1098,   628,   647,  1237,    35,    36,   628,   917,
    1094,  1091,  1109,  1113,  1114,   162,  -276,    43,    43,    43,
      45,   835,  1041,   628,    54,  -275,  1041,  1134,  1135,  1129,
    -274,  1137,  1138,  1173,    37,   376,   435,   628,    38,  1155,
    1141,    43,   628,  1158,  1151,  1159,   161,  1160,  1174,  1161,
    1177,   628,   628,   628,  1179,  1182,  1184,  1198,   313,  1195,
    1199,    54,   708,  1204,   999,   628,    54,  1041,  1207,  1041,
    1208,  1041,   170,  1218,  1211,  1222,   317,  1223,  1232,   199,
     317,  1215,  1233,    35,    36,   317,   317,  1234,   317,  1246,
     317,     7,  1102,  1251,   350,   215,   786,  1225,    54,  1020,
      54,   507,   508,   509,   510,   511,   512,   513,    45,    54,
    1001,    37,  1021,  1064,     7,   150,    54,   250,  1027,  1028,
     257,   166,  1011,   245,   162,   347,   246,   732,   147,   200,
    -316,   153,    54,   807,   177,   154,   173,    54,  1150,  1149,
    1036,    54,   148,    54,  1037,    54,   149,   162,   250,   317,
     829,   147,  1124,   317,   317,   317,   317,  1054,     7,   173,
    1133,   805,   856,  1192,     7,   148,    45,    45,  1224,   149,
     342,     0,   200,   882,     0,     0,    35,    36,     0,     0,
       0,   315,   320,     0,    45,     0,     0,     0,     0,     0,
       0,   335,  -316,    45,   162,   439,     0,    45,   363,    35,
      36,   439,   363,   363,    37,   170,     0,     0,   150,   615,
       0,   385,   386,   363,   192,     0,   151,     0,     0,   152,
      45,     0,     0,     0,   153,   170,   403,    37,   154,   363,
    1084,   150,     0,     0,     0,     0,   222,     0,   363,   151,
       0,   231,   152,    35,    36,     0,     0,   153,   317,    35,
      36,   154,     0,   436,     0,     0,   363,     0,   317,     0,
     317,   452,     0,   317,     0,   317,   317,     0,     0,     0,
       0,    37,    45,     0,  1136,    38,    54,    37,     7,     0,
       0,    38,     0,     0,   500,  1122,    45,     0,     0,    45,
     315,   320,     0,   250,   335,   313,     0,     0,     0,     0,
       0,   313,   200,   454,    54,   507,   508,   509,   510,   511,
     512,   513,  1164,     0,     0,   311,     0,     0,     0,     0,
      45,     0,   805,   720,    25,    26,    27,   162,     0,   449,
     317,     0,    54,   149,     0,   365,     0,     0,     0,   365,
     365,     0,     0,     0,     0,     0,   805,     0,   553,   242,
     365,   170,     0,     0,     7,     0,     0,   190,  1169,  1196,
       0,   540,   544,    35,    36,     0,   365,     0,     0,     0,
       0,     0,   409,     0,  1210,   365,   418,     0,     0,  1214,
     200,   170,     0,     0,  1189,     0,     0,     0,     0,   432,
     365,    37,     7,   365,   917,    38,     0,   317,   317,     0,
       0,     0,   460,   721,    45,     0,   722,     7,     0,     0,
       0,     0,     0,     7,    45,   313,   250,     0,     0,   200,
       0,     0,     0,     0,     0,     0,     0,   350,     0,   439,
      54,   309,     0,  1016,     0,     0,     0,  1169,     0,    35,
      36,     0,   805,   805,   147,     0,   348,    45,     0,     0,
     439,    54,   143,   200,     0,     0,   285,   286,   548,    25,
      26,    27,   149,     0,     0,     0,     0,    37,  1055,     0,
       0,    38,     0,     7,     0,     0,     0,    35,    36,   433,
       0,     0,   434,     0,    45,     0,     0,   153,     0,    45,
       0,     0,    35,    36,   315,   320,   335,     0,    35,    36,
       0,     0,     0,   540,   544,    37,     0,     0,  1073,    38,
     311,     0,   242,     0,     0,     0,     0,   347,   538,     0,
      37,    45,     0,    45,   150,   333,    37,     0,   149,   313,
      38,     0,    45,     0,     0,     0,   250,     0,   549,    45,
     463,   550,     0,     0,   154,     0,     0,     0,     0,     0,
     313,     0,     7,  1093,   335,    45,  1095,   242,    35,    36,
      45,   478,     0,    66,    45,     0,    45,   255,    45,   488,
     489,   490,   491,   492,   493,   170,     0,   724,   363,     0,
       0,   170,     0,     0,  1017,   363,    37,     0,  1119,   439,
      38,   250,     0,     0,     0,     0,     0,   720,    25,    26,
      27,     0,     0,     0,     0,   771,   200,   363,   533,   250,
     313,   536,     0,     0,     0,     7,    77,    78,    79,     0,
       0,    81,     0,    83,    84,     0,     0,     0,     0,     0,
    1018,     0,   200,    66,    54,  1143,   319,    35,    36,    54,
       0,     0,     0,     0,     0,   334,     0,   170,     0,     0,
       0,     0,   311,     0,   256,     0,     0,   170,     0,  1019,
     542,     0,  1165,     0,   250,    37,     0,     0,   637,    38,
     149,     0,     0,   848,     0,     0,     0,   721,   162,   805,
     722,   170,     0,   724,     0,   170,    77,    78,    79,   313,
     250,    81,     0,    83,    84,     0,     0,     0,  1119,    45,
      35,    36,     0,     0,     0,     0,     0,     0,    54,   737,
       0,     0,    54,   742,     7,   365,     0,     0,     0,     0,
       0,   751,   753,     0,     7,     0,     0,    45,    37,     0,
     319,     0,    38,   334,     0,     0,    54,    54,    54,     0,
       0,     0,     0,   250,   365,     0,   781,     0,     0,     0,
       0,   147,   313,     0,   170,    45,   791,     0,     0,     0,
      54,   244,     0,     0,   200,   148,     0,     0,     0,   149,
       0,     0,     0,   879,     0,     0,     0,     0,   669,   671,
     673,   675,   676,   677,   679,   681,   683,   685,   687,   689,
     691,   693,   695,   697,   699,   701,   526,     7,     0,    35,
      36,     0,   530,     0,     0,    25,    26,    27,     0,    35,
      36,   713,     0,     0,   537,   539,   543,     0,   170,     0,
       0,     0,   551,     0,     0,     0,     0,    37,     0,     0,
       0,   150,     0,     0,   376,   619,     0,    37,   348,   151,
       0,   150,   152,   620,   621,   622,     0,   153,     0,   245,
     347,   154,   246,    45,     0,     0,     0,   153,     0,     0,
     170,   154,     0,     0,     0,     7,   776,     0,   190,     0,
       0,   170,     0,     0,    45,     0,     0,     0,     0,     0,
     363,     0,    35,    36,   624,     0,     0,   625,     0,     0,
       7,     0,     0,     0,  1007,  1008,  1010,     0,     0,     0,
       0,   781,   376,     0,     0,   777,     0,   778,     0,     0,
      37,   781,     0,     0,   150,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   526,   530,     0,   439,   537,   539,
     543,     0,   551,     0,   154,   616,     0,     0,     7,   837,
     839,   681,   687,   697,     0,   847,     0,     0,     0,     0,
      35,    36,     7,     0,     0,     7,     0,     0,     0,     8,
       9,    10,    11,    12,    13,    14,    15,  1066,    17,  1067,
      19,    20,    21,    22,    23,    35,    36,   779,    37,     0,
       0,     0,   150,     0,    25,    26,    27,    28,    29,   439,
     245,     0,   311,   246,     0,     0,     0,   728,   153,     0,
     330,     0,   154,    37,    30,    31,    32,    38,   707,     0,
     149,     0,     0,   742,     0,     0,   996,   365,     0,     0,
      33,   251,   718,    35,    36,     0,   719,   313,     0,     0,
       0,   723,   726,     0,   729,     0,   730,    35,    36,     0,
      35,    36,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    37,  1108,     7,     0,    38,  1068,    45,     0,     0,
       0,     0,    45,     0,     0,    37,     0,     0,    37,    38,
       0,     0,    38,     0,     0,  1069,     0,   902,     0,     7,
     331,     0,     7,   332,     0,     0,     0,     0,   333,   313,
     147,    45,   313,     0,     0,   707,     0,     0,   143,   718,
     719,   723,   730,   920,     0,     0,     0,     0,   149,     0,
       0,     0,     0,     0,  1108,     0,   439,     0,     0,   311,
       0,     0,   979,   980,   860,   981,     0,   143,     0,     0,
       0,    45,   987,     0,     0,    45,     0,   149,    35,    36,
     190,     0,     0,     0,     0,   781,     0,   269,   270,   271,
     272,   273,   274,   275,   276,   277,   278,     0,     0,    45,
      45,    45,     0,   460,    35,    36,    37,    35,    36,     0,
     150,   348,     0,     0,     0,     0,     0,     0,   473,     0,
       0,   474,     0,    45,     0,     0,   333,     0,     0,     0,
     154,     0,    37,     0,   853,    37,    38,     0,     0,    38,
       0,     0,     0,     0,   858,     0,   861,   473,     0,   862,
     474,   863,   864,     0,     0,   333,   313,     0,   812,   313,
       7,     0,     0,   190,   266,  1203,     0,     0,   267,   268,
     269,   270,   271,   272,   273,   274,   275,   276,   277,   278,
       0,     8,     9,    10,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,    23,   279,     0,     0,
       0,     0,     0,     0,  1076,  1077,    25,    26,    27,    28,
      29,     0,   281,   282,     0,   813,   853,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    30,    31,    32,   496,
     497,   498,   499,   500,     0,   501,     0,     0,     0,   496,
     497,     0,    33,   500,   283,    35,    36,     0,   284,   502,
     503,   504,   505,   506,   507,   508,   509,   510,   511,   512,
     513,     0,   285,   286,   507,   508,   509,   510,   511,   512,
     513,     0,     0,    37,     0,     0,     0,    38,     0,     0,
       0,     0,     0,   989,   990,     0,     0,     0,   287,     0,
       0,   288,   289,   290,     0,     0,     0,   291,   292,     0,
       0,     0,     0,     0,     0,     0,   919,     0,     7,     0,
       0,   190,   266,     0,     0,     0,   267,   268,   269,   270,
     271,   272,   273,   274,   275,   276,   277,   278,     0,     8,
       9,    10,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,   279,     0,     0,     0,     0,
     280,  1175,     0,     0,    25,    26,    27,    28,    29,     0,
     281,   282,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    30,    31,    32,   496,   497,   498,
     499,   500,     0,   501,     0,     0,     0,     0,     0,     0,
      33,     0,   283,    35,    36,     0,   284,   502,   503,   504,
     505,   506,   507,   508,   509,   510,   511,   512,   513,  1213,
     285,   286,     0,     0,     0,     0,     7,     0,     0,   190,
       0,    37,     0,     0,     0,    38,   269,   270,   271,   272,
     273,   274,   275,   276,   277,   278,   287,     0,     0,   288,
     289,   290,   812,     0,     7,   291,   292,   190,   266,     0,
       0,     0,   267,   268,   269,   270,   271,   272,   273,   274,
     275,   276,   277,   278,     0,     8,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      23,   279,     0,     0,     0,     0,     0,     0,     0,     0,
      25,    26,    27,    28,    29,     0,   281,   282,     0,     0,
       0,    35,    36,     0,     0,     0,     0,     0,     0,     0,
      30,    31,    32,   496,   497,   498,   499,   500,   285,   286,
       0,     0,     0,     0,     0,     0,    33,     0,   283,    35,
      36,     0,   284,   502,   503,   504,   505,   506,   507,   508,
     509,   510,   511,   512,   513,     0,   285,   286,     0,     0,
       7,     0,     0,     0,     0,     0,     0,    37,     0,     0,
       0,    38,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   287,     0,     0,   288,   289,   290,   461,     0,
       7,   291,   292,   190,   266,     0,     0,   376,   267,   268,
     269,   270,   271,   272,   273,   274,   275,   276,   277,   278,
       0,     8,     9,    10,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,    23,   279,     0,     0,
       0,     0,     0,     0,     0,     0,    25,    26,    27,    28,
      29,     0,   281,   282,     0,    35,    36,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    30,    31,    32,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     7,
       0,     0,    33,    37,   283,    35,    36,   150,   284,     0,
       0,     0,     0,     0,     0,   245,     0,     0,   246,     0,
       0,     0,     0,   153,     0,     0,     0,   154,     0,     0,
       0,     0,     0,    37,     0,     0,   259,    38,   932,     0,
    -279,    62,     0,     0,   143,    63,    64,    65,   287,     0,
       0,   288,   289,   290,   149,     0,     0,   291,   292,     0,
      66,  -279,  -279,  -279,  -279,  -279,  -279,  -279,  -279,  -279,
    -279,  -279,  -279,  -279,  -279,  -279,  -279,     0,     0,     0,
     933,    68,     0,  -219,    35,    36,  -279,  -279,  -279,  -279,
    -279,     0,     0,     0,     0,     0,     0,     0,     0,    70,
      71,    72,   934,    74,    75,    76,  -279,  -279,  -279,   935,
     936,   937,    37,    77,    78,    79,    38,    80,    81,    82,
      83,    84,  -279,  -279,   473,  -279,  -279,   474,     0,    85,
       0,     0,   333,    89,    90,    91,    92,    93,    94,    95,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    96,     0,  -279,     0,     0,    97,  -279,  -279,     0,
       0,     0,   938,     0,     0,     0,     0,     0,     0,     0,
       7,     0,     0,   190,   266,     0,     0,  -279,   267,   268,
     269,   270,   271,   272,   273,   274,   275,   276,   277,   278,
       0,     8,     9,    10,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,    23,   279,   850,     0,
       0,     0,   280,     0,     0,     0,    25,    26,    27,    28,
      29,     0,   281,   282,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    30,    31,    32,     0,
     496,   497,   498,   499,   500,     0,   501,     0,     0,     0,
       0,     0,    33,     0,   283,    35,    36,     0,   284,     0,
     502,   503,   504,   505,   506,   507,   508,   509,   510,   511,
     512,   513,   285,   286,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    37,     0,     0,     0,    38,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   287,     0,
       0,   288,   289,   290,     0,     0,     7,   291,   292,   190,
     266,     0,   657,     0,   267,   268,   269,   270,   271,   272,
     273,   274,   275,   276,   277,   278,     0,     8,     9,    10,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    23,   279,     0,     0,     0,     0,     0,     0,
       0,    24,    25,    26,    27,    28,    29,     0,   281,   282,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    30,    31,    32,   658,     0,     0,   496,   497,
     498,   499,   500,     0,   501,     0,     0,     0,    33,    34,
     283,    35,    36,     0,   284,     0,     0,     0,   502,   659,
     504,   505,   660,   507,   508,   509,   510,   661,   512,   513,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    37,
       0,     0,     0,    38,     0,     0,     0,     0,    39,     0,
       0,     0,     0,     0,   287,     0,     0,   288,   289,   290,
       0,     0,     7,   291,   292,   190,   266,     0,     0,     0,
     267,   268,   269,   270,   271,   272,   273,   274,   275,   276,
     277,   278,     0,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,   279,
       0,     0,     0,     0,     0,     0,     0,     0,    25,    26,
      27,    28,    29,     0,   281,   282,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    30,    31,
      32,   496,   497,   498,   499,   500,     0,     0,     0,     0,
       0,     0,     0,     0,    33,     0,   283,    35,    36,     0,
     284,     0,   503,   504,   505,   506,   507,   508,   509,   510,
     511,   512,   513,     0,   285,   286,     0,     0,     7,     0,
       0,     0,     0,     0,     0,    37,     0,     0,     0,    38,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     287,     0,     0,   288,   289,   290,     0,     0,     7,   291,
     292,   190,   266,     0,     0,   453,   267,   268,   269,   270,
     271,   272,   273,   274,   275,   276,   277,   278,     0,     8,
       9,    10,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,   279,   840,     0,     0,     0,
       0,     0,     0,   680,    25,    26,    27,    28,    29,     0,
     281,   282,     0,    35,    36,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    30,    31,    32,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      33,    37,   283,    35,    36,   150,   284,     0,     0,     0,
       0,     0,     0,   245,     0,     0,   246,     0,     0,     0,
       0,   153,     0,     0,     7,   154,     0,     0,     0,     0,
       0,    37,     0,     0,     0,    38,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   287,     0,     0,   288,
     289,   290,     0,     0,     7,   291,   292,   190,   266,     0,
       0,  1130,   267,   268,   269,   270,   271,   272,   273,   274,
     275,   276,   277,   278,     0,     8,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      23,   279,   841,     0,     0,     0,     0,     0,     0,   686,
      25,    26,    27,    28,    29,     0,   281,   282,     0,    35,
      36,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      30,    31,    32,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    33,    37,   283,    35,
      36,   150,   284,     0,     0,     0,     0,     0,     0,   245,
       0,     0,   246,     0,     0,     0,     0,   153,     0,     0,
       0,   154,     0,     0,     0,     0,     0,    37,     0,     0,
       0,    38,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   287,     0,     0,   288,   289,   290,     0,     0,
       7,   291,   292,   190,   266,   646,     0,     0,   267,   268,
     269,   270,   271,   272,   273,   274,   275,   276,   277,   278,
       0,     8,     9,    10,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,    23,   279,     0,     0,
       0,     0,     0,     0,     0,     0,    25,    26,    27,    28,
      29,     0,   281,   282,     0,     0,   308,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    30,    31,    32,     0,
       0,   496,   497,   498,   499,   500,     0,   501,     0,     0,
       0,     0,    33,     0,   283,    35,    36,     0,   284,     0,
       0,   502,   503,   504,   505,   506,   507,   508,   509,   510,
     511,   512,   513,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    37,     0,     0,     0,    38,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   287,     0,
       0,   288,   289,   290,     0,     0,     7,   291,   292,   190,
     266,   978,     0,     0,   267,   268,   269,   270,   271,   272,
     273,   274,   275,   276,   277,   278,     0,     8,     9,    10,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    23,   279,     0,     0,     0,     0,     0,     0,
       0,     0,    25,    26,    27,    28,    29,     0,   281,   282,
       0,     0,   532,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    30,    31,    32,     0,     0,   496,   497,   498,
     499,   500,     0,   501,     0,     0,     0,     0,    33,     0,
     283,    35,    36,     0,   284,     0,     0,   502,   503,   504,
     505,   506,   507,   508,   509,   510,   511,   512,   513,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    37,
       0,     0,     0,    38,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   287,     0,     0,   288,   289,   290,
       0,     0,     7,   291,   292,   190,   266,   985,     0,     0,
     267,   268,   269,   270,   271,   272,   273,   274,   275,   276,
     277,   278,     0,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,   279,
       0,     0,     0,     0,     0,     0,     0,     0,    25,    26,
      27,    28,    29,     0,   281,   282,     0,     0,   535,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    30,    31,
      32,     0,     0,   496,   497,   498,   499,   500,     0,   501,
       0,     0,     0,     0,    33,     0,   283,    35,    36,     0,
     284,     0,     0,   502,   503,   504,   505,   506,   507,   508,
     509,   510,   511,   512,   513,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    37,     0,     0,     0,    38,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     287,     0,     0,   288,   289,   290,     0,     0,     7,   291,
     292,   190,   266,  1035,     0,     0,   267,   268,   269,   270,
     271,   272,   273,   274,   275,   276,   277,   278,     0,     8,
       9,    10,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,   279,     0,     0,     0,     0,
       0,     0,     0,   668,    25,    26,    27,    28,    29,     0,
     281,   282,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    30,    31,    32,     0,     0,   496,
     497,   498,   499,   500,     0,   501,     0,     0,     0,     0,
      33,     0,   283,    35,    36,     0,   284,     0,     0,   502,
     503,   504,   505,   506,   507,   508,   509,   510,   511,   512,
     513,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    37,     0,     0,     0,    38,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   287,     0,     0,   288,
     289,   290,     0,     0,     7,   291,   292,   190,   266,     0,
       0,     0,   267,   268,   269,   270,   271,   272,   273,   274,
     275,   276,   277,   278,     0,     8,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      23,   279,     0,     0,     0,     0,     0,     0,     0,   670,
      25,    26,    27,    28,    29,     0,   281,   282,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      30,    31,    32,   496,   497,   498,   499,   500,     0,     0,
       0,   496,   497,   498,   499,   500,    33,     0,   283,    35,
      36,     0,   284,     0,     0,   504,   505,   506,   507,   508,
     509,   510,   511,   512,   513,   506,   507,   508,   509,   510,
     511,   512,   513,     0,     0,     0,     0,    37,     0,     0,
       0,    38,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   287,     0,     0,   288,   289,   290,     0,     0,
       7,   291,   292,   190,   266,     0,     0,     0,   267,   268,
     269,   270,   271,   272,   273,   274,   275,   276,   277,   278,
       0,     8,     9,    10,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,    23,   279,     0,     0,
       0,     0,     0,     0,     0,   672,    25,    26,    27,    28,
      29,     0,   281,   282,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    30,    31,    32,   496,
     497,   498,   499,   500,     0,     0,   496,   497,   498,   499,
     500,     0,    33,     0,   283,    35,    36,     0,   284,     0,
       0,     0,   505,   506,   507,   508,   509,   510,   511,   512,
     513,   507,   508,   509,   510,   511,   512,   513,     0,     0,
       0,     0,     0,    37,     0,     0,     0,    38,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   287,     0,
       0,   288,   289,   290,     0,     0,     7,   291,   292,   190,
     266,     0,     0,     0,   267,   268,   269,   270,   271,   272,
     273,   274,   275,   276,   277,   278,     0,     8,     9,    10,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    23,   279,     0,     0,     0,     0,     0,     0,
       0,   674,    25,    26,    27,    28,    29,     0,   281,   282,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    30,    31,    32,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    33,     0,
     283,    35,    36,     0,   284,     8,     9,    10,    11,    12,
      13,    14,    15,     0,    17,     0,    19,    20,    21,    22,
      23,     0,     0,     0,     0,     0,     0,     0,     0,    37,
       0,     0,     0,    38,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   287,     0,     0,   288,   289,   290,
       0,     0,     7,   291,   292,   190,   266,     0,     0,     0,
     267,   268,   269,   270,   271,   272,   273,   274,   275,   276,
     277,   278,     0,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,   279,
       0,     0,     0,     0,     0,     0,     0,   678,    25,    26,
      27,    28,    29,     0,   281,   282,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    30,    31,
      32,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    33,     0,   283,    35,    36,     0,
     284,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    37,     0,     0,     0,    38,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     287,     0,     0,   288,   289,   290,     0,     0,     7,   291,
     292,   190,   266,     0,     0,     0,   267,   268,   269,   270,
     271,   272,   273,   274,   275,   276,   277,   278,     0,     8,
       9,    10,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,   279,     0,     0,     0,     0,
       0,     0,     0,   680,    25,    26,    27,    28,    29,     0,
     281,   282,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    30,    31,    32,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      33,     0,   283,    35,    36,     0,   284,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    37,     0,     0,     0,    38,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   287,     0,     0,   288,
     289,   290,     0,     0,     7,   291,   292,   190,   266,     0,
       0,     0,   267,   268,   269,   270,   271,   272,   273,   274,
     275,   276,   277,   278,     0,     8,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      23,   279,     0,     0,     0,     0,     0,     0,     0,   682,
      25,    26,    27,    28,    29,     0,   281,   282,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      30,    31,    32,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    33,     0,   283,    35,
      36,     0,   284,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    37,     0,     0,
       0,    38,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   287,     0,     0,   288,   289,   290,     0,     0,
       7,   291,   292,   190,   266,     0,     0,     0,   267,   268,
     269,   270,   271,   272,   273,   274,   275,   276,   277,   278,
       0,     8,     9,    10,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,    23,   279,     0,     0,
       0,     0,     0,     0,     0,   684,    25,    26,    27,    28,
      29,     0,   281,   282,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    30,    31,    32,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    33,     0,   283,    35,    36,     0,   284,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    37,     0,     0,     0,    38,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   287,     0,
       0,   288,   289,   290,     0,     0,     7,   291,   292,   190,
     266,     0,     0,     0,   267,   268,   269,   270,   271,   272,
     273,   274,   275,   276,   277,   278,     0,     8,     9,    10,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    23,   279,     0,     0,     0,     0,     0,     0,
       0,   686,    25,    26,    27,    28,    29,     0,   281,   282,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    30,    31,    32,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    33,     0,
     283,    35,    36,     0,   284,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    37,
       0,     0,     0,    38,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   287,     0,     0,   288,   289,   290,
       0,     0,     7,   291,   292,   190,   266,     0,     0,     0,
     267,   268,   269,   270,   271,   272,   273,   274,   275,   276,
     277,   278,     0,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,   279,
       0,     0,     0,     0,     0,     0,     0,   688,    25,    26,
      27,    28,    29,     0,   281,   282,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    30,    31,
      32,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    33,     0,   283,    35,    36,     0,
     284,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    37,     0,     0,     0,    38,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     287,     0,     0,   288,   289,   290,     0,     0,     7,   291,
     292,   190,   266,     0,     0,     0,   267,   268,   269,   270,
     271,   272,   273,   274,   275,   276,   277,   278,     0,     8,
       9,    10,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,   279,     0,     0,     0,     0,
       0,     0,     0,   690,    25,    26,    27,    28,    29,     0,
     281,   282,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    30,    31,    32,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      33,     0,   283,    35,    36,     0,   284,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    37,     0,     0,     0,    38,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   287,     0,     0,   288,
     289,   290,     0,     0,     7,   291,   292,   190,   266,     0,
       0,     0,   267,   268,   269,   270,   271,   272,   273,   274,
     275,   276,   277,   278,     0,     8,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      23,   279,     0,     0,     0,     0,     0,     0,     0,   692,
      25,    26,    27,    28,    29,     0,   281,   282,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      30,    31,    32,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    33,     0,   283,    35,
      36,     0,   284,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    37,     0,     0,
       0,    38,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   287,     0,     0,   288,   289,   290,     0,     0,
       7,   291,   292,   190,   266,     0,     0,     0,   267,   268,
     269,   270,   271,   272,   273,   274,   275,   276,   277,   278,
       0,     8,     9,    10,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,    23,   279,     0,     0,
       0,     0,     0,     0,     0,   694,    25,    26,    27,    28,
      29,     0,   281,   282,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    30,    31,    32,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    33,     0,   283,    35,    36,     0,   284,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    37,     0,     0,     0,    38,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   287,     0,
       0,   288,   289,   290,     0,     0,     7,   291,   292,   190,
     266,     0,     0,     0,   267,   268,   269,   270,   271,   272,
     273,   274,   275,   276,   277,   278,     0,     8,     9,    10,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    23,   279,     0,     0,     0,     0,     0,     0,
       0,   696,    25,    26,    27,    28,    29,     0,   281,   282,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    30,    31,    32,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    33,     0,
     283,    35,    36,     0,   284,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    37,
       0,     0,     0,    38,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   287,     0,     0,   288,   289,   290,
       0,     0,     7,   291,   292,   190,   266,     0,     0,     0,
     267,   268,   269,   270,   271,   272,   273,   274,   275,   276,
     277,   278,     0,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,   279,
       0,     0,     0,     0,     0,     0,     0,   698,    25,    26,
      27,    28,    29,     0,   281,   282,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    30,    31,
      32,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    33,     0,   283,    35,    36,     0,
     284,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    37,     0,     0,     0,    38,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     287,     0,     0,   288,   289,   290,     0,     0,     7,   291,
     292,   190,   266,     0,     0,     0,   267,   268,   269,   270,
     271,   272,   273,   274,   275,   276,   277,   278,     0,     8,
       9,    10,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,   279,     0,     0,     0,     0,
       0,     0,     0,   700,    25,    26,    27,    28,    29,     0,
     281,   282,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    30,    31,    32,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      33,     0,   283,    35,    36,     0,   284,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    37,     0,     0,     0,    38,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   287,     0,     0,   288,
     289,   290,     0,     0,     7,   291,   292,   190,   266,     0,
       0,     0,   267,   268,   269,   270,   271,   272,   273,   274,
     275,   276,   277,   278,     0,     8,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      23,   279,     0,     0,     0,     0,     0,     0,     0,     0,
      25,    26,    27,    28,    29,     0,   281,   282,     0,     0,
     712,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      30,    31,    32,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    33,     0,   283,    35,
      36,     0,   284,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    37,     0,     0,
       0,    38,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   287,     0,     0,   288,   289,   290,     0,     0,
       7,   291,   292,   190,   266,     0,     0,     0,   267,   268,
     269,   270,   271,   272,   273,   274,   275,   276,   277,   278,
       0,     8,     9,    10,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,    23,   279,     0,     0,
       0,     0,     0,     0,     0,   838,    25,    26,    27,    28,
      29,     0,   281,   282,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    30,    31,    32,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    33,     0,   283,    35,    36,     0,   284,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    37,     0,     0,     0,    38,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   287,     0,
       0,   288,   289,   290,     0,     0,     7,   291,   292,   190,
     266,     0,     0,     0,   267,   268,   269,   270,   271,   272,
     273,   274,   275,   276,   277,   278,     0,     8,     9,    10,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    23,   279,     0,     0,     0,     0,     0,     0,
       0,   846,    25,    26,    27,    28,    29,     0,   281,   282,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    30,    31,    32,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    33,     0,
     283,    35,    36,     0,   284,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    37,
       0,     0,     0,    38,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   287,     0,     0,   288,   289,   290,
       0,     0,     7,   291,   292,   190,   266,     0,     0,     0,
     267,   268,   269,   270,   271,   272,   273,   274,   275,   276,
     277,   278,     0,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,   279,
       0,     0,     0,     0,     0,     0,     0,     0,    25,    26,
      27,    28,    29,     0,   281,   282,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    30,    31,
      32,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    33,     0,   283,    35,    36,     0,
     284,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    37,     0,     0,     0,    38,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     287,     0,     0,   288,   289,   290,     0,     0,     7,   291,
     292,   190,   266,     0,     0,     0,   267,   268,   269,   270,
     271,   272,   273,   274,   275,   276,   277,   278,     0,     8,
       9,    10,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,   279,     0,     0,     0,     0,
       0,     0,     0,   696,    25,    26,    27,    28,    29,   522,
     281,   282,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    30,    31,    32,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      33,     0,   283,    35,    36,     0,   284,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   496,   497,   498,
     499,   500,     0,   501,     0,     0,     0,     0,     0,     0,
       0,    37,     0,     0,     0,    38,     0,   502,   503,   504,
     505,   506,   507,   508,   509,   510,   511,   512,   513,   288,
     289,     0,     0,     0,     7,   291,   292,   190,   266,     0,
       7,     0,   267,   268,   269,   270,   271,   272,   273,   274,
     275,   276,   277,   278,     0,     8,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      23,   279,     0,     7,     0,     7,     0,   147,     0,     0,
      25,    26,    27,    28,    29,     0,   281,   282,     0,     0,
       0,     0,     0,     0,     7,   149,     0,     0,     0,     0,
      30,    31,    32,     0,     0,     0,     0,     0,     0,     0,
     376,     0,   376,  1083,     0,  1167,    33,     0,   283,    35,
      36,     0,   284,     0,     0,    35,    36,   913,     0,     0,
       0,   376,     0,     0,  1188,     0,    25,    26,    27,     0,
       0,   914,     0,     0,     0,     0,     0,    37,     0,     0,
       0,    38,     0,    37,     0,     0,     0,   150,    35,    36,
      35,    36,     0,     0,     0,   151,   619,     0,   152,     0,
       0,   291,   292,   153,   620,   621,   622,   154,   623,    35,
      36,     0,     0,     0,     0,     0,    37,     0,    37,     0,
     150,     0,   150,     0,     0,     0,     0,     0,   245,   915,
     245,   246,     0,   246,     0,     0,   153,    37,   153,     0,
     154,   150,   154,     7,     0,   624,     0,     0,   625,   245,
       0,     0,   246,     0,     0,     0,     0,   153,     0,     0,
       0,   154,     0,     0,     8,     9,    10,    11,    12,    13,
      14,    15,    16,    17,    18,    19,    20,    21,    22,    23,
     259,     0,     0,     0,     0,     0,     0,     0,    24,    25,
      26,    27,    28,    29,     0,     0,     0,     0,   149,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    30,
      31,    32,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    33,    34,     0,    35,    36,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    37,     7,     0,     0,
      38,     0,     0,     0,     0,    39,     0,     0,   260,     0,
       0,   261,     0,     0,     0,     0,   153,     0,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,   259,     0,     0,     0,     0,     0,
       0,     0,    24,    25,    26,    27,    28,    29,     0,     0,
       0,     0,   149,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    30,    31,    32,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    33,
      34,     0,    35,    36,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      37,     7,     0,     0,    38,     0,     0,     0,     0,    39,
       0,     0,   464,     0,     0,   465,     0,     0,     0,     0,
     153,     0,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    23,     0,     0,
       0,     0,     0,     0,     0,     0,    24,    25,    26,    27,
      28,    29,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    30,    31,    32,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    33,    34,     0,    35,    36,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    -2,    61,    37,  -279,    62,     0,    38,     0,
      63,    64,    65,    39,     0,     0,   433,     0,     0,   434,
       0,     0,     0,     0,   153,    66,  -279,  -279,  -279,  -279,
    -279,  -279,  -279,  -279,  -279,  -279,  -279,  -279,  -279,  -279,
    -279,  -279,     0,     0,     0,    67,    68,     0,     0,     0,
       0,  -279,  -279,  -279,  -279,  -279,     0,     0,     0,    69,
       0,     0,     0,     0,    70,    71,    72,    73,    74,    75,
      76,  -279,  -279,  -279,     0,     0,     0,     0,    77,    78,
      79,     0,    80,    81,    82,    83,    84,  -279,  -279,     0,
    -279,  -279,     0,     0,    85,    86,    87,    88,    89,    90,
      91,    92,    93,    94,    95,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    96,    61,  -279,  -279,
      62,    97,  -279,     0,    63,    64,    65,    98,    99,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    66,
    -279,  -279,  -279,  -279,  -279,  -279,  -279,  -279,  -279,  -279,
    -279,  -279,  -279,  -279,  -279,  -279,     0,     0,     0,    67,
      68,     0,   761,     0,     0,  -279,  -279,  -279,  -279,  -279,
       0,     0,     0,    69,     0,     0,     0,     0,    70,    71,
      72,    73,    74,    75,    76,  -279,  -279,  -279,     0,     0,
       0,     0,    77,    78,    79,     0,    80,    81,    82,    83,
      84,  -279,  -279,     0,  -279,  -279,     0,     0,    85,    86,
      87,    88,    89,    90,    91,    92,    93,    94,    95,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      96,    61,  -279,  -279,    62,    97,  -279,     0,    63,    64,
      65,    98,    99,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    66,  -279,  -279,  -279,  -279,  -279,  -279,
    -279,  -279,  -279,  -279,  -279,  -279,  -279,  -279,  -279,  -279,
       0,     0,     0,    67,    68,     0,   866,     0,     0,  -279,
    -279,  -279,  -279,  -279,     0,     0,     0,    69,     0,     0,
       0,     0,    70,    71,    72,    73,    74,    75,    76,  -279,
    -279,  -279,     0,     0,     0,     0,    77,    78,    79,     0,
      80,    81,    82,    83,    84,  -279,  -279,     0,  -279,  -279,
       0,     0,    85,    86,    87,    88,    89,    90,    91,    92,
      93,    94,    95,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    96,    61,  -279,  -279,    62,    97,
    -279,     0,    63,    64,    65,    98,    99,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    66,  -279,  -279,
    -279,  -279,  -279,  -279,  -279,  -279,  -279,  -279,  -279,  -279,
    -279,  -279,  -279,  -279,     0,     0,     0,    67,    68,     0,
     877,     0,     0,  -279,  -279,  -279,  -279,  -279,     0,     0,
       0,    69,     0,     0,     0,     0,    70,    71,    72,    73,
      74,    75,    76,  -279,  -279,  -279,     0,     0,     0,     0,
      77,    78,    79,     0,    80,    81,    82,    83,    84,  -279,
    -279,     0,  -279,  -279,     0,     0,    85,    86,    87,    88,
      89,    90,    91,    92,    93,    94,    95,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    96,    61,
    -279,  -279,    62,    97,  -279,     0,    63,    64,    65,    98,
      99,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    66,  -279,  -279,  -279,  -279,  -279,  -279,  -279,  -279,
    -279,  -279,  -279,  -279,  -279,  -279,  -279,  -279,     0,     0,
       0,    67,    68,     0,     0,     0,     0,  -279,  -279,  -279,
    -279,  -279,     0,     0,     0,    69,     0,     0,     0,  1032,
      70,    71,    72,    73,    74,    75,    76,  -279,  -279,  -279,
       0,     0,     0,     0,    77,    78,    79,     0,    80,    81,
      82,    83,    84,  -279,  -279,     0,  -279,  -279,     0,     0,
      85,    86,    87,    88,    89,    90,    91,    92,    93,    94,
      95,     0,     6,     0,     7,     0,     0,     0,     0,     0,
       0,     0,    96,     0,  -279,     0,     0,    97,  -279,     0,
       0,     0,     0,    98,    99,     8,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      23,     0,     0,     0,     0,     0,     0,     0,     0,    24,
      25,    26,    27,    28,    29,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      30,    31,    32,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    33,    34,     0,    35,
      36,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    56,     0,     7,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    37,     0,     0,
       0,    38,     0,     0,     0,     0,    39,     8,     9,    10,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    23,     0,     0,     0,     0,     0,     0,     0,
       0,    24,    25,    26,    27,    28,    29,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    30,    31,    32,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    33,    34,
       0,    35,    36,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     7,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    37,
       0,     0,     0,    38,     0,     0,     0,     0,    39,     8,
       9,    10,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,     0,     0,     0,     0,     0,
       0,     0,     0,    24,    25,    26,    27,    28,    29,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    30,    31,    32,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      33,    34,     0,    35,    36,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     7,     0,     0,     0,     0,     0,     0,     0,
       0,    37,   388,     0,     0,    38,     0,     0,     0,     0,
      39,   560,     0,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,     0,
       0,     0,     0,     0,     0,     0,     0,    24,    25,    26,
      27,    28,    29,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    30,    31,
      32,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    33,    34,     0,    35,    36,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     7,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    37,     0,     0,     0,    38,
       0,     0,     0,     0,    39,     8,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      23,     0,     0,     0,     0,     0,     0,     0,     0,    24,
      25,    26,    27,    28,    29,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      30,    31,    32,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    33,    34,     0,    35,
      36,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     7,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    37,     0,     0,
     421,    38,     0,     0,     0,     0,    39,     8,     9,    10,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    23,     0,     0,     0,     0,     0,     0,     0,
       0,    24,    25,    26,    27,    28,    29,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    62,    30,    31,    32,    63,    64,    65,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    33,    34,
      66,    35,    36,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     933,    68,     0,  -217,     0,     0,     0,     0,     0,    37,
       0,     0,     0,    38,     0,     0,     0,     0,    39,    70,
      71,    72,   934,    74,    75,    76,     0,     0,     0,   935,
     936,   937,     0,    77,    78,    79,     0,    80,    81,    82,
      83,    84,     0,     0,     0,     0,     0,     0,     0,    85,
       0,     0,     0,    89,    90,    91,    92,    93,    94,    95,
     195,     0,     7,     0,     0,     0,     0,     0,     0,     0,
       0,    96,     0,     0,     0,     0,    97,     0,     0,     0,
       0,     0,  1063,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    25,    26,
      27,    28,    29,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    30,    31,
      32,     0,     0,     0,     7,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    33,     0,     0,    35,    36,     0,
       0,     0,     0,     0,     0,     8,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      23,     0,     0,     0,     0,    37,     0,     0,     0,    38,
      25,    26,    27,    28,    29,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      30,    31,    32,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    33,  1097,     0,    35,
      36,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     7,     0,    37,   190,   266,
       0,    38,  1068,   267,   268,   269,   270,   271,   272,   273,
     274,   275,   276,   277,   278,     0,     8,     9,    10,    11,
      12,    13,    14,    15,    16,    17,    18,    19,    20,    21,
      22,    23,   480,     0,     0,     0,     0,     0,     0,     0,
     481,    25,    26,    27,    28,    29,     0,   281,   282,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    30,    31,    32,     0,     0,     0,     0,     7,     0,
       0,     0,     0,     0,     0,     0,     0,    33,     0,   283,
      35,    36,     0,     0,     0,     0,     0,     0,     0,     8,
       9,    10,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,     0,     0,     0,    37,     0,
       0,     0,    38,    24,    25,    26,    27,    28,    29,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    30,    31,    32,     0,     0,     0,
       7,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      33,    34,     0,    35,    36,     0,     0,     0,     0,     0,
       0,     8,     9,    10,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,    23,     0,     0,     0,
       0,    37,     0,     0,     0,    38,    25,    26,    27,    28,
      29,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    30,    31,    32,     0,
       0,     0,     7,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    33,   169,     0,    35,    36,     0,     0,     0,
       0,     0,     0,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,   223,
       0,     0,     0,    37,     0,     0,     0,    38,    25,    26,
      27,    28,    29,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    30,    31,
      32,     0,     0,     0,     7,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    33,     0,     0,    35,    36,     0,
       0,     0,     0,     0,     0,     8,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      23,     0,     0,     0,     0,    37,     0,     0,     0,    38,
      25,    26,    27,    28,    29,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      30,    31,    32,     0,     0,     0,     7,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    33,   251,     0,    35,
      36,     0,     0,     0,     0,     0,     0,     8,     9,    10,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    23,     0,     0,     0,     0,    37,     0,     0,
       0,    38,    25,    26,    27,    28,    29,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    30,    31,    32,     7,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    33,     0,
       0,    35,    36,     0,     0,     0,     8,     9,    10,    11,
      12,    13,    14,    15,   233,    17,   234,    19,    20,    21,
      22,    23,     0,     0,     0,     0,     0,     0,     0,    37,
       0,   235,     0,    38,    28,    29,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    30,    31,    32,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    33,     0,     0,
      35,    36,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     7,     0,     0,   236,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    37,     0,
       0,     0,    38,     8,     9,    10,    11,    12,    13,    14,
      15,   233,    17,   234,    19,    20,    21,    22,    23,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   235,     0,
       0,    28,    29,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    30,    31,
      32,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    33,     0,     0,    35,    36,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     7,
       0,     0,  1096,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    37,     0,     0,     0,    38,
       8,     9,    10,    11,    12,    13,    14,    15,   233,    17,
     234,    19,    20,    21,    22,    23,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   235,     0,     0,    28,    29,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    30,    31,    32,     7,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    33,     0,     0,    35,    36,     0,     0,     0,     8,
       9,    10,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,     0,     0,     0,     0,     0,
       0,     0,    37,     0,     0,     0,    38,    28,    29,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    30,    31,    32,     7,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      33,     0,     0,    35,    36,     0,     0,     0,     8,     9,
      10,    11,    12,    13,    14,    15,   233,    17,   234,    19,
      20,    21,    22,    23,     0,     0,     0,     0,     0,     0,
       0,    37,     0,   235,     0,    38,     0,     0,     0,    62,
       0,     0,     0,    63,    64,    65,     0,     0,     0,     0,
       0,     0,     0,    30,     0,     0,     0,     0,    66,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    33,
       0,     0,    35,    36,     0,     0,     0,     0,   933,    68,
       0,  -220,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   715,    70,    71,    72,
      37,    74,    75,    76,    38,     0,     0,   935,   936,   937,
       0,    77,    78,    79,     0,    80,    81,    82,    83,    84,
      62,     0,     0,     0,    63,    64,    65,    85,     0,     0,
       0,    89,    90,    91,    92,    93,    94,    95,     0,    66,
       0,     0,     0,     0,   496,   497,   498,   499,   500,    96,
     501,     0,     0,     0,    97,     0,     0,     0,     0,   933,
      68,     0,  -218,     0,   502,   503,   504,   505,   506,   507,
     508,   509,   510,   511,   512,   513,     0,   717,    70,    71,
      72,     0,    74,    75,    76,     0,     0,     0,   935,   936,
     937,     0,    77,    78,    79,     0,    80,    81,    82,    83,
      84,     0,     0,     0,     0,     0,     0,     0,    85,   855,
       0,     0,    89,    90,    91,    92,    93,    94,    95,     0,
       0,     0,     0,     0,     0,   496,   497,   498,   499,   500,
      96,   501,     0,     0,     0,    97,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   502,   503,   504,   505,   506,
     507,   508,   509,   510,   511,   512,   513,   496,   497,   498,
     499,   500,     0,   501,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   502,   503,   504,
     505,   506,   507,   508,   509,   510,   511,   512,   513
};

static const yytype_int16 yycheck[] =
{
       1,     2,    85,   148,   147,   626,     5,   164,   191,    59,
     603,   586,    97,    97,     5,     5,    34,     1,     2,   784,
      97,    31,    32,   623,    97,     5,   189,    45,     5,    70,
      91,   194,     5,    38,    43,   236,   620,   400,    39,   567,
       5,   204,    34,   808,   220,    46,   567,     5,   910,   576,
      91,    92,   755,   138,   138,   576,   869,   754,    59,     6,
     938,   407,     3,    41,  1039,  1041,   229,     5,   244,     3,
      42,    40,     5,     5,     3,    54,   716,    43,    47,   157,
     163,   159,   225,  1100,   247,    47,    54,     5,     5,    41,
      45,    54,     5,     0,     5,  1210,   118,   138,   181,   182,
     342,     5,     5,     5,    41,    48,   191,   191,    86,   279,
       5,   281,    42,   379,   191,   357,   259,    62,   191,     5,
      34,   143,   143,     5,     3,    47,     4,     3,    40,     6,
       6,    45,  1247,    43,    42,    45,    43,   103,   117,   117,
     103,   151,   152,   112,     5,   150,   147,    88,    89,   117,
     112,   169,   153,   125,   126,   205,   206,   112,  1133,    88,
      89,  1178,   180,   164,    86,   117,    86,    45,   311,   103,
     171,    40,   119,   223,   104,  1151,  1193,   169,     3,   197,
     164,   126,   232,    60,   784,  1063,  1048,   196,   180,  1164,
     112,   128,    71,    43,   131,    45,   125,   117,   819,   136,
    1217,     3,   112,   566,   205,   206,     6,   225,   808,    88,
      89,  1228,    88,    89,    93,    40,     3,   125,   126,   131,
      42,  1196,   223,    48,   136,    75,   589,    54,   868,   105,
     106,   232,    54,   147,   379,   236,    40,   116,    40,  1214,
     281,   120,   260,   261,   884,   591,   264,    49,    50,    51,
     260,   261,   236,   103,    54,   169,     3,   897,   259,   128,
       6,  1074,   131,    88,    89,    43,   180,   136,     1,     0,
      52,    49,    50,    51,     3,   325,   103,     3,   328,    49,
      50,    51,   104,   103,    88,    89,    88,    89,    70,    40,
       4,   116,     3,    43,     3,   120,   999,    43,    43,   377,
     997,    88,    89,    48,   904,   905,     4,    40,     6,   359,
     311,   225,  1125,    83,   116,   140,   399,     6,   120,    45,
    1182,   331,   332,   907,   325,    75,    43,   328,    45,   347,
     244,    45,   333,   120,   477,   353,    86,   338,   140,   867,
     867,    88,    89,   870,     0,   259,   867,    45,   426,   870,
     128,   991,   413,   131,   395,     3,    45,   398,   359,    88,
      89,   353,    88,    89,    75,    73,   407,   633,    43,   116,
      45,   128,   413,   120,   131,  1237,  1141,    88,    89,    88,
      89,   128,     1,     3,   131,     3,    43,   116,    45,   136,
     116,   120,  1110,   443,   120,   112,    86,   311,     3,   556,
      75,   109,   603,   453,   605,   116,   569,   136,     0,   120,
     119,   120,     6,   576,    89,   433,   434,   435,    86,     4,
      40,     6,   598,    42,    43,   788,    45,   117,    86,    49,
      50,    51,   118,   347,   121,  1153,   486,  1155,    58,   353,
      88,    89,   443,   586,   122,   123,   124,   448,   449,     3,
    1034,    45,   453,   454,   464,   465,   118,   143,    43,   117,
      45,    54,   376,   473,   474,   103,   609,     3,    88,    89,
      88,    89,   120,   523,   475,    40,   477,    40,   528,   117,
     118,   143,    75,    88,    89,   486,    40,    40,   633,    40,
       4,  1075,     6,    58,    48,    58,   116,    48,   116,    40,
     120,  1227,   120,  1096,    58,   143,   128,    58,   128,   131,
     560,   131,   562,   656,   119,   120,   136,    54,    54,    40,
     140,   571,   523,    40,  1250,   439,    43,   528,   116,    43,
     115,    45,    40,    40,    88,    89,    40,    58,    75,   453,
      54,  1141,    40,    40,   594,     3,   547,    45,   553,    40,
     591,    58,    88,    89,     3,   556,    40,   607,    40,   560,
     638,   562,   116,   477,   478,  1140,   120,    58,   586,    40,
     571,    40,   556,    40,    52,    53,    58,   578,    45,     4,
     116,     6,    40,  1204,   120,    40,   140,    58,   587,    40,
      43,    40,    70,   594,   578,    48,   587,   587,   599,    48,
     590,    54,   603,     4,   605,     6,   607,   587,   609,   197,
     587,     3,     6,     7,   587,   599,   617,    52,    53,   603,
      40,   605,   587,    40,    41,   634,    40,    41,   811,   587,
      88,    89,    43,    91,    45,    70,    71,   225,    40,    88,
      89,    58,     6,   644,    58,    43,   789,   648,   914,   587,
      40,    49,    50,    51,   587,   587,   117,    43,   116,    45,
     661,    54,   120,   251,    43,   253,    45,   116,    54,   587,
     587,   120,   586,    86,   587,   820,   587,  1007,    41,   128,
    1010,    48,   131,   587,   587,   587,    43,   136,   738,  1223,
     121,   140,   587,    40,    41,   609,    88,    89,  1232,  1233,
    1234,   587,    49,    50,    51,   587,     6,     7,   871,   710,
       3,    58,  1246,   714,    45,   716,   766,    40,    41,     1,
       2,    40,    41,   764,   116,     6,   587,   811,   120,    45,
     128,    43,   889,   131,   811,    58,    42,   738,   811,    58,
     739,   117,   656,    86,   794,    41,    42,    40,   739,   739,
      88,    89,    34,   105,   106,    48,   757,    39,    40,   739,
      40,    43,   739,    45,   763,   766,   739,    41,    41,   914,
      52,    40,   763,   763,   739,    40,    40,    59,    49,    50,
      51,   739,    58,   763,    40,   117,   763,   104,    70,   790,
     763,   974,    42,   794,     0,    88,    89,    42,   763,    41,
      54,   739,    41,    85,    86,   763,   739,   739,   893,    91,
      92,   136,   137,   138,    42,    97,    41,    54,   819,   449,
     881,   739,   739,   116,   454,   763,   739,   120,   739,    42,
     763,   763,    42,   842,   116,   739,   739,   739,    41,    41,
     881,   103,   892,    43,   739,   763,   763,   140,    43,    41,
     763,    41,   763,   739,    41,    41,   138,   739,    41,   763,
     763,   763,    42,   913,   104,   147,    40,   868,   763,   151,
     152,   459,   154,   874,   915,   789,   117,   763,   739,   161,
      41,   763,   164,   884,    43,   970,   970,   169,   889,   477,
     974,   892,    45,   970,   117,  1096,   897,   974,   180,   898,
      75,   974,   763,    41,  1049,   889,   896,   898,   898,   191,
     117,    40,   913,    45,   196,   197,   994,  1183,   898,   896,
       3,   898,   103,   205,   206,   898,   208,   209,     3,   970,
       3,   896,     3,   898,  1019,  1019,    41,  1015,   896,    79,
     898,   223,  1019,   225,  1029,    41,  1019,    87,    88,    89,
     232,    48,    40,   235,   236,   237,   238,    43,    43,   241,
     898,  1039,   244,   245,   246,   898,   898,   249,    45,   251,
     252,   253,   254,    45,     3,    41,  1242,   259,   260,   261,
     898,   898,   264,    43,    43,   898,  1069,   898,  1029,    40,
     991,   579,    46,    91,   898,   898,   898,  1140,   586,    49,
      50,    51,    43,   898,    72,    73,    74,    41,   912,    41,
      40,    40,   898,    89,   644,  1093,   898,    49,    50,    51,
      41,   609,   610,    88,    49,    50,    51,  1068,    91,   311,
     312,   313,    77,    75,    41,    41,   318,   898,  1183,    41,
      41,    41,    54,   325,    48,  1055,   328,    41,   330,   331,
     332,  1101,    42,  1094,    79,  1133,   338,    54,    43,    88,
      89,    41,    87,    88,    89,   347,    91,   103,   656,   143,
      41,   353,   134,   135,   136,   137,   138,   359,   128,    46,
    1130,   131,    40,  1084,   366,   367,  1164,   116,   104,    92,
      41,   120,   127,    43,   376,  1096,    43,  1242,   103,    42,
    1101,     3,   384,   128,   128,    45,   131,   136,    41,    41,
      41,   140,  1096,   395,    41,    41,   398,    41,  1196,   401,
    1170,  1122,  1140,    41,  1174,   407,    41,   757,    41,  1130,
      75,   413,    43,    41,    43,    41,  1214,  1041,    40,    62,
      54,    45,     1,     2,    43,    75,    48,    75,  1198,  1199,
    1200,   433,   434,   435,    75,  1165,    58,   439,   440,   441,
     790,   443,   444,   445,   446,    46,   448,   755,  1169,  1170,
     126,   453,  1222,  1174,    46,    43,    43,   459,     3,   104,
      39,     6,    43,  1184,   466,  1226,    88,    89,  1189,   819,
      54,    41,    46,    41,    43,   477,    75,  1198,  1199,  1200,
      59,   789,  1106,  1204,   486,    75,  1110,    43,    43,    75,
      75,    43,    43,  1127,   116,    40,  1130,  1218,   120,    42,
      54,  1222,  1223,    43,    54,    43,  1140,    42,    40,    48,
      46,  1232,  1233,  1234,    43,   104,    41,    40,   140,    46,
      40,   523,   524,    41,   874,  1246,   528,  1151,    43,  1153,
      43,  1155,    43,    41,    43,    40,   538,    41,    41,    70,
     542,    48,    41,    88,    89,   547,   548,    41,   550,    41,
     552,     3,    45,    43,   556,    86,   605,  1205,   560,   896,
     562,   132,   133,   134,   135,   136,   137,   138,   147,   571,
     878,   116,   896,   960,     3,   120,   578,   579,   896,   896,
     139,    39,   889,   128,   586,   164,   131,   556,    40,   591,
      42,   136,   594,   628,    50,   140,    48,   599,  1106,  1105,
     904,   603,    54,   605,   905,   607,    58,   609,   610,   611,
     643,    40,  1056,   615,   616,   617,   618,   926,     3,    48,
    1075,   623,   714,  1160,     3,    54,   205,   206,  1204,    58,
     163,    -1,   634,   765,    -1,    -1,    88,    89,    -1,    -1,
      -1,   151,   152,    -1,   223,    -1,    -1,    -1,    -1,    -1,
      -1,   161,   104,   232,   656,    40,    -1,   236,   189,    88,
      89,    40,   193,   194,   116,   176,    -1,    -1,   120,    48,
      -1,   202,   203,   204,    68,    -1,   128,    -1,    -1,   131,
     259,    -1,    -1,    -1,   136,   196,   217,   116,   140,   220,
     998,   120,    -1,    -1,    -1,    -1,    90,    -1,   229,   128,
      -1,    95,   131,    88,    89,    -1,    -1,   136,   710,    88,
      89,   140,    -1,   244,    -1,    -1,   247,    -1,   720,    -1,
     722,   252,    -1,   725,    -1,   727,   728,    -1,    -1,    -1,
      -1,   116,   311,    -1,  1084,   120,   738,   116,     3,    -1,
      -1,   120,    -1,    -1,   111,  1053,   325,    -1,    -1,   328,
     260,   261,    -1,   755,   264,   140,    -1,    -1,    -1,    -1,
      -1,   140,   764,  1071,   766,   132,   133,   134,   135,   136,
     137,   138,  1122,    -1,    -1,    40,    -1,    -1,    -1,    -1,
     359,    -1,   784,    48,    49,    50,    51,   789,    -1,  1097,
     792,    -1,   794,    58,    -1,   189,    -1,    -1,    -1,   193,
     194,    -1,    -1,    -1,    -1,    -1,   808,    -1,   339,   811,
     204,   322,    -1,    -1,     3,    -1,    -1,     6,  1126,  1169,
      -1,   331,   332,    88,    89,    -1,   220,    -1,    -1,    -1,
      -1,    -1,  1140,    -1,  1184,   229,   230,    -1,    -1,  1189,
     842,   352,    -1,    -1,  1152,    -1,    -1,    -1,    -1,   243,
     244,   116,     3,   247,  1204,   120,    -1,   859,   860,    -1,
      -1,    -1,   256,   128,   443,    -1,   131,     3,    -1,    -1,
      -1,    -1,    -1,     3,   453,   140,   878,    -1,    -1,   881,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   889,    -1,    40,
     892,   149,    -1,   895,    -1,    -1,    -1,  1205,    -1,    88,
      89,    -1,   904,   905,    40,    -1,   164,   486,    -1,    -1,
      40,   913,    48,   915,    -1,    -1,   105,   106,    48,    49,
      50,    51,    58,    -1,    -1,    -1,    -1,   116,   930,    -1,
      -1,   120,    -1,     3,    -1,    -1,    -1,    88,    89,   128,
      -1,    -1,   131,    -1,   523,    -1,    -1,   136,    -1,   528,
      -1,    -1,    88,    89,   464,   465,   466,    -1,    88,    89,
      -1,    -1,    -1,   473,   474,   116,    -1,    -1,   970,   120,
      40,    -1,   974,    -1,    -1,    -1,    -1,   556,    48,    -1,
     116,   560,    -1,   562,   120,   136,   116,    -1,    58,   140,
     120,    -1,   571,    -1,    -1,    -1,   998,    -1,   128,   578,
     258,   131,    -1,    -1,   140,    -1,    -1,    -1,    -1,    -1,
     140,    -1,     3,  1015,   524,   594,  1018,  1019,    88,    89,
     599,   279,    -1,    23,   603,    -1,   605,  1029,   607,   287,
     288,   289,   290,   291,   292,   546,    -1,   547,   569,    -1,
      -1,   552,    -1,    -1,    44,   576,   116,    -1,  1050,    40,
     120,  1053,    -1,    -1,    -1,    -1,    -1,    48,    49,    50,
      51,    -1,    -1,    -1,    -1,   596,  1068,   598,   326,  1071,
     140,   329,    -1,    -1,    -1,     3,    76,    77,    78,    -1,
      -1,    81,    -1,    83,    84,    -1,    -1,    -1,    -1,    -1,
      90,    -1,  1094,    23,  1096,  1097,   152,    88,    89,  1101,
      -1,    -1,    -1,    -1,    -1,   161,    -1,   618,    -1,    -1,
      -1,    -1,    40,    -1,    44,    -1,    -1,   628,    -1,   119,
      48,    -1,  1124,    -1,  1126,   116,    -1,    -1,  1130,   120,
      58,    -1,    -1,   664,    -1,    -1,    -1,   128,  1140,  1141,
     131,   652,    -1,   653,    -1,   656,    76,    77,    78,   140,
    1152,    81,    -1,    83,    84,    -1,    -1,    -1,  1160,   738,
      88,    89,    -1,    -1,    -1,    -1,    -1,    -1,  1170,   563,
      -1,    -1,  1174,   567,     3,   569,    -1,    -1,    -1,    -1,
      -1,   575,   576,    -1,     3,    -1,    -1,   766,   116,    -1,
     246,    -1,   120,   249,    -1,    -1,  1198,  1199,  1200,    -1,
      -1,    -1,    -1,  1205,   598,    -1,   600,    -1,    -1,    -1,
      -1,    40,   140,    -1,   725,   794,   610,    -1,    -1,    -1,
    1222,    40,    -1,    -1,  1226,    54,    -1,    -1,    -1,    58,
      -1,    -1,    -1,   764,    -1,    -1,    -1,    -1,   496,   497,
     498,   499,   500,   501,   502,   503,   504,   505,   506,   507,
     508,   509,   510,   511,   512,   513,   312,     3,    -1,    88,
      89,    -1,   318,    -1,    -1,    49,    50,    51,    -1,    88,
      89,   529,    -1,    -1,   330,   331,   332,    -1,   789,    -1,
      -1,    -1,   338,    -1,    -1,    -1,    -1,   116,    -1,    -1,
      -1,   120,    -1,    -1,    40,    79,    -1,   116,   556,   128,
      -1,   120,   131,    87,    88,    89,    -1,   136,    -1,   128,
     889,   140,   131,   892,    -1,    -1,    -1,   136,    -1,    -1,
     831,   140,    -1,    -1,    -1,     3,     4,    -1,     6,    -1,
      -1,   842,    -1,    -1,   913,    -1,    -1,    -1,    -1,    -1,
     871,    -1,    88,    89,   128,    -1,    -1,   131,    -1,    -1,
       3,    -1,    -1,    -1,   885,   886,   887,    -1,    -1,    -1,
      -1,   755,    40,    -1,    -1,    43,    -1,    45,    -1,    -1,
     116,   765,    -1,    -1,   120,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   440,   441,    -1,    40,   444,   445,
     446,    -1,   448,    -1,   140,    48,    -1,    -1,     3,   657,
     658,   659,   660,   661,    -1,   663,    -1,    -1,    -1,    -1,
      88,    89,     3,    -1,    -1,     3,    -1,    -1,    -1,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    88,    89,   115,   116,    -1,
      -1,    -1,   120,    -1,    49,    50,    51,    52,    53,    40,
     128,    -1,    40,   131,    -1,    -1,    -1,    48,   136,    -1,
      48,    -1,   140,   116,    69,    70,    71,   120,   524,    -1,
      58,    -1,    -1,   867,    -1,    -1,   870,   871,    -1,    -1,
      85,    86,   538,    88,    89,    -1,   542,   140,    -1,    -1,
      -1,   547,   548,    -1,   550,    -1,   552,    88,    89,    -1,
      88,    89,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   116,  1043,     3,    -1,   120,   121,  1096,    -1,    -1,
      -1,    -1,  1101,    -1,    -1,   116,    -1,    -1,   116,   120,
      -1,    -1,   120,    -1,    -1,   140,    -1,   795,    -1,     3,
     128,    -1,     3,   131,    -1,    -1,    -1,    -1,   136,   140,
      40,  1130,   140,    -1,    -1,   611,    -1,    -1,    48,   615,
     616,   617,   618,   821,    -1,    -1,    -1,    -1,    58,    -1,
      -1,    -1,    -1,    -1,  1105,    -1,    40,    -1,    -1,    40,
      -1,    -1,   840,   841,    48,   843,    -1,    48,    -1,    -1,
      -1,  1170,   850,    -1,    -1,  1174,    -1,    58,    88,    89,
       6,    -1,    -1,    -1,    -1,   999,    -1,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    -1,    -1,  1198,
    1199,  1200,    -1,  1017,    88,    89,   116,    88,    89,    -1,
     120,   889,    -1,    -1,    -1,    -1,    -1,    -1,   128,    -1,
      -1,   131,    -1,  1222,    -1,    -1,   136,    -1,    -1,    -1,
     140,    -1,   116,    -1,   710,   116,   120,    -1,    -1,   120,
      -1,    -1,    -1,    -1,   720,    -1,   722,   128,    -1,   725,
     131,   727,   728,    -1,    -1,   136,   140,    -1,     1,   140,
       3,    -1,    -1,     6,     7,    43,    -1,    -1,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      -1,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    -1,    -1,
      -1,    -1,    -1,    -1,   982,   983,    49,    50,    51,    52,
      53,    -1,    55,    56,    -1,    58,   792,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    69,    70,    71,   107,
     108,   109,   110,   111,    -1,   113,    -1,    -1,    -1,   107,
     108,    -1,    85,   111,    87,    88,    89,    -1,    91,   127,
     128,   129,   130,   131,   132,   133,   134,   135,   136,   137,
     138,    -1,   105,   106,   132,   133,   134,   135,   136,   137,
     138,    -1,    -1,   116,    -1,    -1,    -1,   120,    -1,    -1,
      -1,    -1,    -1,   859,   860,    -1,    -1,    -1,   131,    -1,
      -1,   134,   135,   136,    -1,    -1,    -1,   140,   141,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,     1,    -1,     3,    -1,
      -1,     6,     7,    -1,    -1,    -1,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    -1,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    -1,    -1,    -1,    -1,
      45,  1129,    -1,    -1,    49,    50,    51,    52,    53,    -1,
      55,    56,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    69,    70,    71,   107,   108,   109,
     110,   111,    -1,   113,    -1,    -1,    -1,    -1,    -1,    -1,
      85,    -1,    87,    88,    89,    -1,    91,   127,   128,   129,
     130,   131,   132,   133,   134,   135,   136,   137,   138,  1187,
     105,   106,    -1,    -1,    -1,    -1,     3,    -1,    -1,     6,
      -1,   116,    -1,    -1,    -1,   120,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,   131,    -1,    -1,   134,
     135,   136,     1,    -1,     3,   140,   141,     6,     7,    -1,
      -1,    -1,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    -1,    24,    25,    26,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      49,    50,    51,    52,    53,    -1,    55,    56,    -1,    -1,
      -1,    88,    89,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      69,    70,    71,   107,   108,   109,   110,   111,   105,   106,
      -1,    -1,    -1,    -1,    -1,    -1,    85,    -1,    87,    88,
      89,    -1,    91,   127,   128,   129,   130,   131,   132,   133,
     134,   135,   136,   137,   138,    -1,   105,   106,    -1,    -1,
       3,    -1,    -1,    -1,    -1,    -1,    -1,   116,    -1,    -1,
      -1,   120,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   131,    -1,    -1,   134,   135,   136,     1,    -1,
       3,   140,   141,     6,     7,    -1,    -1,    40,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      -1,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    49,    50,    51,    52,
      53,    -1,    55,    56,    -1,    88,    89,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    69,    70,    71,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     3,
      -1,    -1,    85,   116,    87,    88,    89,   120,    91,    -1,
      -1,    -1,    -1,    -1,    -1,   128,    -1,    -1,   131,    -1,
      -1,    -1,    -1,   136,    -1,    -1,    -1,   140,    -1,    -1,
      -1,    -1,    -1,   116,    -1,    -1,    40,   120,     1,    -1,
       3,     4,    -1,    -1,    48,     8,     9,    10,   131,    -1,
      -1,   134,   135,   136,    58,    -1,    -1,   140,   141,    -1,
      23,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    -1,    -1,    -1,
      43,    44,    -1,    46,    88,    89,    49,    50,    51,    52,
      53,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    62,
      63,    64,    65,    66,    67,    68,    69,    70,    71,    72,
      73,    74,   116,    76,    77,    78,   120,    80,    81,    82,
      83,    84,    85,    86,   128,    88,    89,   131,    -1,    92,
      -1,    -1,   136,    96,    97,    98,    99,   100,   101,   102,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   114,    -1,   116,    -1,    -1,   119,   120,   121,    -1,
      -1,    -1,   125,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
       3,    -1,    -1,     6,     7,    -1,    -1,   140,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      -1,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    75,    -1,
      -1,    -1,    45,    -1,    -1,    -1,    49,    50,    51,    52,
      53,    -1,    55,    56,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    69,    70,    71,    -1,
     107,   108,   109,   110,   111,    -1,   113,    -1,    -1,    -1,
      -1,    -1,    85,    -1,    87,    88,    89,    -1,    91,    -1,
     127,   128,   129,   130,   131,   132,   133,   134,   135,   136,
     137,   138,   105,   106,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   116,    -1,    -1,    -1,   120,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   131,    -1,
      -1,   134,   135,   136,    -1,    -1,     3,   140,   141,     6,
       7,    -1,    41,    -1,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,    -1,    24,    25,    26,
      27,    28,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    40,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    48,    49,    50,    51,    52,    53,    -1,    55,    56,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    69,    70,    71,   104,    -1,    -1,   107,   108,
     109,   110,   111,    -1,   113,    -1,    -1,    -1,    85,    86,
      87,    88,    89,    -1,    91,    -1,    -1,    -1,   127,   128,
     129,   130,   131,   132,   133,   134,   135,   136,   137,   138,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   116,
      -1,    -1,    -1,   120,    -1,    -1,    -1,    -1,   125,    -1,
      -1,    -1,    -1,    -1,   131,    -1,    -1,   134,   135,   136,
      -1,    -1,     3,   140,   141,     6,     7,    -1,    -1,    -1,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    -1,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    49,    50,
      51,    52,    53,    -1,    55,    56,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    69,    70,
      71,   107,   108,   109,   110,   111,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    85,    -1,    87,    88,    89,    -1,
      91,    -1,   128,   129,   130,   131,   132,   133,   134,   135,
     136,   137,   138,    -1,   105,   106,    -1,    -1,     3,    -1,
      -1,    -1,    -1,    -1,    -1,   116,    -1,    -1,    -1,   120,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     131,    -1,    -1,   134,   135,   136,    -1,    -1,     3,   140,
     141,     6,     7,    -1,    -1,    40,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    -1,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    -1,    -1,    -1,
      -1,    -1,    -1,    48,    49,    50,    51,    52,    53,    -1,
      55,    56,    -1,    88,    89,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    69,    70,    71,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      85,   116,    87,    88,    89,   120,    91,    -1,    -1,    -1,
      -1,    -1,    -1,   128,    -1,    -1,   131,    -1,    -1,    -1,
      -1,   136,    -1,    -1,     3,   140,    -1,    -1,    -1,    -1,
      -1,   116,    -1,    -1,    -1,   120,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   131,    -1,    -1,   134,
     135,   136,    -1,    -1,     3,   140,   141,     6,     7,    -1,
      -1,    40,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    -1,    24,    25,    26,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    -1,    -1,    -1,    -1,    -1,    -1,    48,
      49,    50,    51,    52,    53,    -1,    55,    56,    -1,    88,
      89,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      69,    70,    71,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    85,   116,    87,    88,
      89,   120,    91,    -1,    -1,    -1,    -1,    -1,    -1,   128,
      -1,    -1,   131,    -1,    -1,    -1,    -1,   136,    -1,    -1,
      -1,   140,    -1,    -1,    -1,    -1,    -1,   116,    -1,    -1,
      -1,   120,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   131,    -1,    -1,   134,   135,   136,    -1,    -1,
       3,   140,   141,     6,     7,    41,    -1,    -1,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      -1,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    49,    50,    51,    52,
      53,    -1,    55,    56,    -1,    -1,    59,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    69,    70,    71,    -1,
      -1,   107,   108,   109,   110,   111,    -1,   113,    -1,    -1,
      -1,    -1,    85,    -1,    87,    88,    89,    -1,    91,    -1,
      -1,   127,   128,   129,   130,   131,   132,   133,   134,   135,
     136,   137,   138,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   116,    -1,    -1,    -1,   120,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   131,    -1,
      -1,   134,   135,   136,    -1,    -1,     3,   140,   141,     6,
       7,    41,    -1,    -1,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,    -1,    24,    25,    26,
      27,    28,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    40,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    49,    50,    51,    52,    53,    -1,    55,    56,
      -1,    -1,    59,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    69,    70,    71,    -1,    -1,   107,   108,   109,
     110,   111,    -1,   113,    -1,    -1,    -1,    -1,    85,    -1,
      87,    88,    89,    -1,    91,    -1,    -1,   127,   128,   129,
     130,   131,   132,   133,   134,   135,   136,   137,   138,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   116,
      -1,    -1,    -1,   120,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   131,    -1,    -1,   134,   135,   136,
      -1,    -1,     3,   140,   141,     6,     7,    41,    -1,    -1,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    -1,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    49,    50,
      51,    52,    53,    -1,    55,    56,    -1,    -1,    59,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    69,    70,
      71,    -1,    -1,   107,   108,   109,   110,   111,    -1,   113,
      -1,    -1,    -1,    -1,    85,    -1,    87,    88,    89,    -1,
      91,    -1,    -1,   127,   128,   129,   130,   131,   132,   133,
     134,   135,   136,   137,   138,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   116,    -1,    -1,    -1,   120,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     131,    -1,    -1,   134,   135,   136,    -1,    -1,     3,   140,
     141,     6,     7,    41,    -1,    -1,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    -1,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    48,    49,    50,    51,    52,    53,    -1,
      55,    56,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    69,    70,    71,    -1,    -1,   107,
     108,   109,   110,   111,    -1,   113,    -1,    -1,    -1,    -1,
      85,    -1,    87,    88,    89,    -1,    91,    -1,    -1,   127,
     128,   129,   130,   131,   132,   133,   134,   135,   136,   137,
     138,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   116,    -1,    -1,    -1,   120,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   131,    -1,    -1,   134,
     135,   136,    -1,    -1,     3,   140,   141,     6,     7,    -1,
      -1,    -1,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    -1,    24,    25,    26,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    48,
      49,    50,    51,    52,    53,    -1,    55,    56,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      69,    70,    71,   107,   108,   109,   110,   111,    -1,    -1,
      -1,   107,   108,   109,   110,   111,    85,    -1,    87,    88,
      89,    -1,    91,    -1,    -1,   129,   130,   131,   132,   133,
     134,   135,   136,   137,   138,   131,   132,   133,   134,   135,
     136,   137,   138,    -1,    -1,    -1,    -1,   116,    -1,    -1,
      -1,   120,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   131,    -1,    -1,   134,   135,   136,    -1,    -1,
       3,   140,   141,     6,     7,    -1,    -1,    -1,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      -1,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    48,    49,    50,    51,    52,
      53,    -1,    55,    56,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    69,    70,    71,   107,
     108,   109,   110,   111,    -1,    -1,   107,   108,   109,   110,
     111,    -1,    85,    -1,    87,    88,    89,    -1,    91,    -1,
      -1,    -1,   130,   131,   132,   133,   134,   135,   136,   137,
     138,   132,   133,   134,   135,   136,   137,   138,    -1,    -1,
      -1,    -1,    -1,   116,    -1,    -1,    -1,   120,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   131,    -1,
      -1,   134,   135,   136,    -1,    -1,     3,   140,   141,     6,
       7,    -1,    -1,    -1,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,    -1,    24,    25,    26,
      27,    28,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    40,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    48,    49,    50,    51,    52,    53,    -1,    55,    56,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    69,    70,    71,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    85,    -1,
      87,    88,    89,    -1,    91,    24,    25,    26,    27,    28,
      29,    30,    31,    -1,    33,    -1,    35,    36,    37,    38,
      39,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   116,
      -1,    -1,    -1,   120,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   131,    -1,    -1,   134,   135,   136,
      -1,    -1,     3,   140,   141,     6,     7,    -1,    -1,    -1,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    -1,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    48,    49,    50,
      51,    52,    53,    -1,    55,    56,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    69,    70,
      71,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    85,    -1,    87,    88,    89,    -1,
      91,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   116,    -1,    -1,    -1,   120,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     131,    -1,    -1,   134,   135,   136,    -1,    -1,     3,   140,
     141,     6,     7,    -1,    -1,    -1,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    -1,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    48,    49,    50,    51,    52,    53,    -1,
      55,    56,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    69,    70,    71,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      85,    -1,    87,    88,    89,    -1,    91,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   116,    -1,    -1,    -1,   120,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   131,    -1,    -1,   134,
     135,   136,    -1,    -1,     3,   140,   141,     6,     7,    -1,
      -1,    -1,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    -1,    24,    25,    26,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    48,
      49,    50,    51,    52,    53,    -1,    55,    56,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      69,    70,    71,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    85,    -1,    87,    88,
      89,    -1,    91,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   116,    -1,    -1,
      -1,   120,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   131,    -1,    -1,   134,   135,   136,    -1,    -1,
       3,   140,   141,     6,     7,    -1,    -1,    -1,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      -1,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    48,    49,    50,    51,    52,
      53,    -1,    55,    56,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    69,    70,    71,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    85,    -1,    87,    88,    89,    -1,    91,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   116,    -1,    -1,    -1,   120,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   131,    -1,
      -1,   134,   135,   136,    -1,    -1,     3,   140,   141,     6,
       7,    -1,    -1,    -1,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,    -1,    24,    25,    26,
      27,    28,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    40,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    48,    49,    50,    51,    52,    53,    -1,    55,    56,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    69,    70,    71,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    85,    -1,
      87,    88,    89,    -1,    91,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   116,
      -1,    -1,    -1,   120,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   131,    -1,    -1,   134,   135,   136,
      -1,    -1,     3,   140,   141,     6,     7,    -1,    -1,    -1,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    -1,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    48,    49,    50,
      51,    52,    53,    -1,    55,    56,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    69,    70,
      71,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    85,    -1,    87,    88,    89,    -1,
      91,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   116,    -1,    -1,    -1,   120,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     131,    -1,    -1,   134,   135,   136,    -1,    -1,     3,   140,
     141,     6,     7,    -1,    -1,    -1,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    -1,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    48,    49,    50,    51,    52,    53,    -1,
      55,    56,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    69,    70,    71,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      85,    -1,    87,    88,    89,    -1,    91,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   116,    -1,    -1,    -1,   120,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   131,    -1,    -1,   134,
     135,   136,    -1,    -1,     3,   140,   141,     6,     7,    -1,
      -1,    -1,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    -1,    24,    25,    26,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    48,
      49,    50,    51,    52,    53,    -1,    55,    56,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      69,    70,    71,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    85,    -1,    87,    88,
      89,    -1,    91,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   116,    -1,    -1,
      -1,   120,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   131,    -1,    -1,   134,   135,   136,    -1,    -1,
       3,   140,   141,     6,     7,    -1,    -1,    -1,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      -1,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    48,    49,    50,    51,    52,
      53,    -1,    55,    56,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    69,    70,    71,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    85,    -1,    87,    88,    89,    -1,    91,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   116,    -1,    -1,    -1,   120,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   131,    -1,
      -1,   134,   135,   136,    -1,    -1,     3,   140,   141,     6,
       7,    -1,    -1,    -1,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,    -1,    24,    25,    26,
      27,    28,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    40,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    48,    49,    50,    51,    52,    53,    -1,    55,    56,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    69,    70,    71,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    85,    -1,
      87,    88,    89,    -1,    91,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   116,
      -1,    -1,    -1,   120,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   131,    -1,    -1,   134,   135,   136,
      -1,    -1,     3,   140,   141,     6,     7,    -1,    -1,    -1,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    -1,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    48,    49,    50,
      51,    52,    53,    -1,    55,    56,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    69,    70,
      71,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    85,    -1,    87,    88,    89,    -1,
      91,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   116,    -1,    -1,    -1,   120,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     131,    -1,    -1,   134,   135,   136,    -1,    -1,     3,   140,
     141,     6,     7,    -1,    -1,    -1,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    -1,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    48,    49,    50,    51,    52,    53,    -1,
      55,    56,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    69,    70,    71,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      85,    -1,    87,    88,    89,    -1,    91,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   116,    -1,    -1,    -1,   120,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   131,    -1,    -1,   134,
     135,   136,    -1,    -1,     3,   140,   141,     6,     7,    -1,
      -1,    -1,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    -1,    24,    25,    26,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      49,    50,    51,    52,    53,    -1,    55,    56,    -1,    -1,
      59,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      69,    70,    71,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    85,    -1,    87,    88,
      89,    -1,    91,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   116,    -1,    -1,
      -1,   120,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   131,    -1,    -1,   134,   135,   136,    -1,    -1,
       3,   140,   141,     6,     7,    -1,    -1,    -1,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      -1,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    48,    49,    50,    51,    52,
      53,    -1,    55,    56,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    69,    70,    71,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    85,    -1,    87,    88,    89,    -1,    91,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   116,    -1,    -1,    -1,   120,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   131,    -1,
      -1,   134,   135,   136,    -1,    -1,     3,   140,   141,     6,
       7,    -1,    -1,    -1,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,    -1,    24,    25,    26,
      27,    28,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    40,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    48,    49,    50,    51,    52,    53,    -1,    55,    56,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    69,    70,    71,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    85,    -1,
      87,    88,    89,    -1,    91,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   116,
      -1,    -1,    -1,   120,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   131,    -1,    -1,   134,   135,   136,
      -1,    -1,     3,   140,   141,     6,     7,    -1,    -1,    -1,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    -1,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    49,    50,
      51,    52,    53,    -1,    55,    56,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    69,    70,
      71,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    85,    -1,    87,    88,    89,    -1,
      91,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   116,    -1,    -1,    -1,   120,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     131,    -1,    -1,   134,   135,   136,    -1,    -1,     3,   140,
     141,     6,     7,    -1,    -1,    -1,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    -1,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    48,    49,    50,    51,    52,    53,    59,
      55,    56,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    69,    70,    71,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      85,    -1,    87,    88,    89,    -1,    91,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   107,   108,   109,
     110,   111,    -1,   113,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   116,    -1,    -1,    -1,   120,    -1,   127,   128,   129,
     130,   131,   132,   133,   134,   135,   136,   137,   138,   134,
     135,    -1,    -1,    -1,     3,   140,   141,     6,     7,    -1,
       3,    -1,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    -1,    24,    25,    26,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    -1,     3,    -1,     3,    -1,    40,    -1,    -1,
      49,    50,    51,    52,    53,    -1,    55,    56,    -1,    -1,
      -1,    -1,    -1,    -1,     3,    58,    -1,    -1,    -1,    -1,
      69,    70,    71,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      40,    -1,    40,    43,    -1,    43,    85,    -1,    87,    88,
      89,    -1,    91,    -1,    -1,    88,    89,    40,    -1,    -1,
      -1,    40,    -1,    -1,    43,    -1,    49,    50,    51,    -1,
      -1,    54,    -1,    -1,    -1,    -1,    -1,   116,    -1,    -1,
      -1,   120,    -1,   116,    -1,    -1,    -1,   120,    88,    89,
      88,    89,    -1,    -1,    -1,   128,    79,    -1,   131,    -1,
      -1,   140,   141,   136,    87,    88,    89,   140,    91,    88,
      89,    -1,    -1,    -1,    -1,    -1,   116,    -1,   116,    -1,
     120,    -1,   120,    -1,    -1,    -1,    -1,    -1,   128,   112,
     128,   131,    -1,   131,    -1,    -1,   136,   116,   136,    -1,
     140,   120,   140,     3,    -1,   128,    -1,    -1,   131,   128,
      -1,    -1,   131,    -1,    -1,    -1,    -1,   136,    -1,    -1,
      -1,   140,    -1,    -1,    24,    25,    26,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    48,    49,
      50,    51,    52,    53,    -1,    -1,    -1,    -1,    58,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    69,
      70,    71,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    85,    86,    -1,    88,    89,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   116,     3,    -1,    -1,
     120,    -1,    -1,    -1,    -1,   125,    -1,    -1,   128,    -1,
      -1,   131,    -1,    -1,    -1,    -1,   136,    -1,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    48,    49,    50,    51,    52,    53,    -1,    -1,
      -1,    -1,    58,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    69,    70,    71,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    85,
      86,    -1,    88,    89,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     116,     3,    -1,    -1,   120,    -1,    -1,    -1,    -1,   125,
      -1,    -1,   128,    -1,    -1,   131,    -1,    -1,    -1,    -1,
     136,    -1,    24,    25,    26,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    48,    49,    50,    51,
      52,    53,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    69,    70,    71,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    85,    86,    -1,    88,    89,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,     0,     1,   116,     3,     4,    -1,   120,    -1,
       8,     9,    10,   125,    -1,    -1,   128,    -1,    -1,   131,
      -1,    -1,    -1,    -1,   136,    23,    24,    25,    26,    27,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    -1,    -1,    -1,    43,    44,    -1,    -1,    -1,
      -1,    49,    50,    51,    52,    53,    -1,    -1,    -1,    57,
      -1,    -1,    -1,    -1,    62,    63,    64,    65,    66,    67,
      68,    69,    70,    71,    -1,    -1,    -1,    -1,    76,    77,
      78,    -1,    80,    81,    82,    83,    84,    85,    86,    -1,
      88,    89,    -1,    -1,    92,    93,    94,    95,    96,    97,
      98,    99,   100,   101,   102,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   114,     1,   116,     3,
       4,   119,   120,    -1,     8,     9,    10,   125,   126,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    23,
      24,    25,    26,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    -1,    -1,    -1,    43,
      44,    -1,    46,    -1,    -1,    49,    50,    51,    52,    53,
      -1,    -1,    -1,    57,    -1,    -1,    -1,    -1,    62,    63,
      64,    65,    66,    67,    68,    69,    70,    71,    -1,    -1,
      -1,    -1,    76,    77,    78,    -1,    80,    81,    82,    83,
      84,    85,    86,    -1,    88,    89,    -1,    -1,    92,    93,
      94,    95,    96,    97,    98,    99,   100,   101,   102,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     114,     1,   116,     3,     4,   119,   120,    -1,     8,     9,
      10,   125,   126,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    23,    24,    25,    26,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      -1,    -1,    -1,    43,    44,    -1,    46,    -1,    -1,    49,
      50,    51,    52,    53,    -1,    -1,    -1,    57,    -1,    -1,
      -1,    -1,    62,    63,    64,    65,    66,    67,    68,    69,
      70,    71,    -1,    -1,    -1,    -1,    76,    77,    78,    -1,
      80,    81,    82,    83,    84,    85,    86,    -1,    88,    89,
      -1,    -1,    92,    93,    94,    95,    96,    97,    98,    99,
     100,   101,   102,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   114,     1,   116,     3,     4,   119,
     120,    -1,     8,     9,    10,   125,   126,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    23,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    -1,    -1,    -1,    43,    44,    -1,
      46,    -1,    -1,    49,    50,    51,    52,    53,    -1,    -1,
      -1,    57,    -1,    -1,    -1,    -1,    62,    63,    64,    65,
      66,    67,    68,    69,    70,    71,    -1,    -1,    -1,    -1,
      76,    77,    78,    -1,    80,    81,    82,    83,    84,    85,
      86,    -1,    88,    89,    -1,    -1,    92,    93,    94,    95,
      96,    97,    98,    99,   100,   101,   102,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   114,     1,
     116,     3,     4,   119,   120,    -1,     8,     9,    10,   125,
     126,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    23,    24,    25,    26,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    -1,    -1,
      -1,    43,    44,    -1,    -1,    -1,    -1,    49,    50,    51,
      52,    53,    -1,    -1,    -1,    57,    -1,    -1,    -1,    61,
      62,    63,    64,    65,    66,    67,    68,    69,    70,    71,
      -1,    -1,    -1,    -1,    76,    77,    78,    -1,    80,    81,
      82,    83,    84,    85,    86,    -1,    88,    89,    -1,    -1,
      92,    93,    94,    95,    96,    97,    98,    99,   100,   101,
     102,    -1,     1,    -1,     3,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   114,    -1,   116,    -1,    -1,   119,   120,    -1,
      -1,    -1,    -1,   125,   126,    24,    25,    26,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    48,
      49,    50,    51,    52,    53,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      69,    70,    71,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    85,    86,    -1,    88,
      89,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,     1,    -1,     3,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   116,    -1,    -1,
      -1,   120,    -1,    -1,    -1,    -1,   125,    24,    25,    26,
      27,    28,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    48,    49,    50,    51,    52,    53,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    69,    70,    71,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    85,    86,
      -1,    88,    89,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     3,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   116,
      -1,    -1,    -1,   120,    -1,    -1,    -1,    -1,   125,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    48,    49,    50,    51,    52,    53,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    69,    70,    71,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      85,    86,    -1,    88,    89,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,     3,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   116,    13,    -1,    -1,   120,    -1,    -1,    -1,    -1,
     125,   126,    -1,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    48,    49,    50,
      51,    52,    53,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    69,    70,
      71,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    85,    86,    -1,    88,    89,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,     3,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   116,    -1,    -1,    -1,   120,
      -1,    -1,    -1,    -1,   125,    24,    25,    26,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    48,
      49,    50,    51,    52,    53,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      69,    70,    71,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    85,    86,    -1,    88,
      89,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,     3,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   116,    -1,    -1,
     119,   120,    -1,    -1,    -1,    -1,   125,    24,    25,    26,
      27,    28,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    48,    49,    50,    51,    52,    53,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,     4,    69,    70,    71,     8,     9,    10,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    85,    86,
      23,    88,    89,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      43,    44,    -1,    46,    -1,    -1,    -1,    -1,    -1,   116,
      -1,    -1,    -1,   120,    -1,    -1,    -1,    -1,   125,    62,
      63,    64,    65,    66,    67,    68,    -1,    -1,    -1,    72,
      73,    74,    -1,    76,    77,    78,    -1,    80,    81,    82,
      83,    84,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    92,
      -1,    -1,    -1,    96,    97,    98,    99,   100,   101,   102,
       1,    -1,     3,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   114,    -1,    -1,    -1,    -1,   119,    -1,    -1,    -1,
      -1,    -1,   125,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    49,    50,
      51,    52,    53,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    69,    70,
      71,    -1,    -1,    -1,     3,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    85,    -1,    -1,    88,    89,    -1,
      -1,    -1,    -1,    -1,    -1,    24,    25,    26,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    -1,    -1,    -1,    -1,   116,    -1,    -1,    -1,   120,
      49,    50,    51,    52,    53,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      69,    70,    71,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    85,    86,    -1,    88,
      89,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,     3,    -1,   116,     6,     7,
      -1,   120,   121,    11,    12,    13,    14,    15,    16,    17,
      18,    19,    20,    21,    22,    -1,    24,    25,    26,    27,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      48,    49,    50,    51,    52,    53,    -1,    55,    56,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    69,    70,    71,    -1,    -1,    -1,    -1,     3,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    85,    -1,    87,
      88,    89,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    -1,    -1,    -1,   116,    -1,
      -1,    -1,   120,    48,    49,    50,    51,    52,    53,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    69,    70,    71,    -1,    -1,    -1,
       3,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      85,    86,    -1,    88,    89,    -1,    -1,    -1,    -1,    -1,
      -1,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    -1,    -1,    -1,
      -1,   116,    -1,    -1,    -1,   120,    49,    50,    51,    52,
      53,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    69,    70,    71,    -1,
      -1,    -1,     3,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    85,    86,    -1,    88,    89,    -1,    -1,    -1,
      -1,    -1,    -1,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      -1,    -1,    -1,   116,    -1,    -1,    -1,   120,    49,    50,
      51,    52,    53,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    69,    70,
      71,    -1,    -1,    -1,     3,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    85,    -1,    -1,    88,    89,    -1,
      -1,    -1,    -1,    -1,    -1,    24,    25,    26,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    -1,    -1,    -1,    -1,   116,    -1,    -1,    -1,   120,
      49,    50,    51,    52,    53,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      69,    70,    71,    -1,    -1,    -1,     3,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    85,    86,    -1,    88,
      89,    -1,    -1,    -1,    -1,    -1,    -1,    24,    25,    26,
      27,    28,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    -1,    -1,    -1,    -1,   116,    -1,    -1,
      -1,   120,    49,    50,    51,    52,    53,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    69,    70,    71,     3,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    85,    -1,
      -1,    88,    89,    -1,    -1,    -1,    24,    25,    26,    27,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   116,
      -1,    49,    -1,   120,    52,    53,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    69,    70,    71,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    85,    -1,    -1,
      88,    89,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,     3,    -1,    -1,   103,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   116,    -1,
      -1,    -1,   120,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    49,    -1,
      -1,    52,    53,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    69,    70,
      71,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    85,    -1,    -1,    88,    89,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     3,
      -1,    -1,   103,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   116,    -1,    -1,    -1,   120,
      24,    25,    26,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    49,    -1,    -1,    52,    53,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    69,    70,    71,     3,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    85,    -1,    -1,    88,    89,    -1,    -1,    -1,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   116,    -1,    -1,    -1,   120,    52,    53,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    69,    70,    71,     3,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      85,    -1,    -1,    88,    89,    -1,    -1,    -1,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   116,    -1,    49,    -1,   120,    -1,    -1,    -1,     4,
      -1,    -1,    -1,     8,     9,    10,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    69,    -1,    -1,    -1,    -1,    23,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    85,
      -1,    -1,    88,    89,    -1,    -1,    -1,    -1,    43,    44,
      -1,    46,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    59,    62,    63,    64,
     116,    66,    67,    68,   120,    -1,    -1,    72,    73,    74,
      -1,    76,    77,    78,    -1,    80,    81,    82,    83,    84,
       4,    -1,    -1,    -1,     8,     9,    10,    92,    -1,    -1,
      -1,    96,    97,    98,    99,   100,   101,   102,    -1,    23,
      -1,    -1,    -1,    -1,   107,   108,   109,   110,   111,   114,
     113,    -1,    -1,    -1,   119,    -1,    -1,    -1,    -1,    43,
      44,    -1,    46,    -1,   127,   128,   129,   130,   131,   132,
     133,   134,   135,   136,   137,   138,    -1,    59,    62,    63,
      64,    -1,    66,    67,    68,    -1,    -1,    -1,    72,    73,
      74,    -1,    76,    77,    78,    -1,    80,    81,    82,    83,
      84,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    92,    59,
      -1,    -1,    96,    97,    98,    99,   100,   101,   102,    -1,
      -1,    -1,    -1,    -1,    -1,   107,   108,   109,   110,   111,
     114,   113,    -1,    -1,    -1,   119,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   127,   128,   129,   130,   131,
     132,   133,   134,   135,   136,   137,   138,   107,   108,   109,
     110,   111,    -1,   113,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   127,   128,   129,
     130,   131,   132,   133,   134,   135,   136,   137,   138
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int16 yystos[] =
{
       0,   122,   123,   124,   145,   146,     1,     3,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    48,    49,    50,    51,    52,    53,
      69,    70,    71,    85,    86,    88,    89,   116,   120,   125,
     196,   245,   246,   261,   262,   264,   265,   266,   269,   270,
     271,   308,   309,   325,   328,   330,     1,   246,     1,    40,
       0,     1,     4,     8,     9,    10,    23,    43,    44,    57,
      62,    63,    64,    65,    66,    67,    68,    76,    77,    78,
      80,    81,    82,    83,    84,    92,    93,    94,    95,    96,
      97,    98,    99,   100,   101,   102,   114,   119,   125,   126,
     147,   148,   149,   151,   152,   153,   154,   157,   158,   160,
     161,   162,   163,   164,   165,   168,   169,   170,   173,   175,
     180,   181,   182,   183,   185,   190,   198,   201,   202,   203,
     204,   205,   211,   212,   219,   222,   233,   234,   240,   241,
     242,    52,    70,    48,   299,   299,    40,    40,    54,    58,
     120,   128,   131,   136,   140,   250,   251,   253,   255,   256,
     257,   258,   328,   143,   103,   324,   245,   328,     0,    86,
     262,   265,   328,    48,   251,    83,   261,   270,   328,   324,
      86,   118,   143,   329,     0,   243,   244,   246,   121,    40,
       6,   119,   334,    40,   337,     1,   261,   263,   264,   325,
     328,   337,    40,   167,    40,    40,    40,    40,    71,    93,
     220,   221,   328,   330,    45,   325,   328,    40,     4,    45,
      40,     4,   334,    40,   179,   263,   177,   178,   179,    40,
      40,   334,    40,    32,    34,    49,   103,   189,   196,   266,
     269,   309,   328,   337,    40,   128,   131,   253,   255,   258,
     328,    86,   196,   263,   309,   328,    44,   242,   267,    40,
     128,   131,   243,   256,   258,   328,     7,    11,    12,    13,
      14,    15,    16,    17,    18,    19,    20,    21,    22,    40,
      45,    55,    56,    87,    91,   105,   106,   131,   134,   135,
     136,   140,   141,   263,   272,   273,   274,   275,   285,   286,
     292,   295,   296,   297,   298,   328,   334,   335,    59,   285,
       3,    40,    48,   140,   254,   257,   299,   328,    48,   254,
     257,   299,   261,   328,   250,    40,    58,   250,    40,    58,
      48,   128,   131,   136,   254,   257,   299,   328,   117,   119,
     120,   330,   331,   246,   247,   248,   249,   264,   285,   296,
     328,   251,   261,    86,   251,   330,   120,   331,    41,    42,
     125,   126,   273,   325,   326,   334,   189,   309,     6,    45,
     326,   338,   339,   326,     0,    43,    40,   253,   255,    54,
      52,    53,    70,   310,   311,   325,   325,   326,    13,   174,
     243,   243,   328,   328,    43,   121,    43,    48,    54,   143,
     224,    54,    45,   325,   176,   338,   243,    45,   252,   253,
     255,   256,    43,    42,   326,   327,   155,   156,   334,   243,
     328,   119,   216,   217,   218,   246,   308,   328,   328,   328,
     128,   131,   334,   128,   131,   258,   325,   328,   338,    40,
      48,    48,   326,    40,    48,   128,   131,   328,   117,   253,
     328,   276,   325,    40,   253,    75,   300,   301,   328,    86,
     334,     1,   268,   285,   128,   131,   258,   328,   255,   328,
     255,    41,    41,   128,   131,   255,   328,   117,   285,   295,
      40,    48,   263,   295,    40,    40,    40,   293,   285,   285,
     285,   285,   285,   285,    40,    58,   107,   108,   109,   110,
     111,   113,   127,   128,   129,   130,   131,   132,   133,   134,
     135,   136,   137,   138,    40,    47,   112,    47,   112,     7,
       6,     7,    59,    40,   258,   328,   254,   328,    40,    58,
     254,   243,    59,   285,   243,    59,   285,   254,    48,   254,
     257,   299,    48,   254,   257,   299,   261,   117,    48,   128,
     131,   254,   261,   325,   329,   104,    42,   251,   329,     0,
     126,   243,    42,    41,   328,   328,   184,    54,    41,    42,
     250,    40,   272,   328,    41,    54,    42,   172,    42,    41,
      41,    43,    48,    43,   263,    43,   263,   146,   328,   223,
      41,    41,    41,   177,    40,   179,    41,    41,    42,    45,
      41,   128,   131,   103,   104,    42,   250,    40,    60,   117,
      41,   258,   328,    43,   243,    48,    48,   117,   261,    79,
      87,    88,    89,    91,   128,   131,   259,   260,   261,   313,
     317,   318,   319,    54,    75,   197,   243,   328,   319,   302,
      45,    43,    89,   316,   253,    41,    41,   328,   117,    41,
      41,    41,   261,   117,   253,   256,   261,    41,   104,   128,
     131,   136,   258,   103,    40,   243,    45,   294,    48,   285,
      48,   285,    48,   285,    48,   285,   285,   285,    48,   285,
      48,   285,    48,   285,    48,   285,    48,   285,    48,   285,
      48,   285,    48,   285,    48,   285,    48,   285,    48,   285,
      48,   285,     3,     3,     3,     3,   243,   254,   328,    41,
     117,   243,    59,   285,    41,    59,    41,    59,   254,   254,
      48,   128,   131,   254,   257,   261,   254,    48,    48,   254,
     254,   324,   249,   243,   243,     4,    45,   334,    40,   146,
     155,   297,   334,   340,   326,    43,   243,    43,    45,     4,
     166,   334,   326,   334,   340,    41,   246,   253,    45,    43,
     252,    46,    43,   146,   240,   177,    40,    46,   243,   116,
     120,   325,   332,    43,   338,   246,     4,    43,    45,   115,
     171,   334,   336,   216,    91,   315,   218,   243,   159,   261,
     253,   334,   117,    41,    40,    40,   313,    89,    88,    40,
     287,   288,   289,   290,   292,   328,   317,   260,    91,    43,
      45,   112,     1,    58,   191,   272,   265,    43,    45,    41,
      54,    75,   188,   250,    77,   303,   304,   312,   208,   300,
     319,   261,    41,    41,    41,   253,   256,   285,    48,   285,
      41,    41,   261,    41,   128,   131,    48,   285,   325,    41,
      75,    41,    41,   254,    41,    59,   318,   259,   254,    48,
      48,   254,   254,   254,   254,   243,    46,    54,    41,   150,
      54,    42,   172,   171,   253,   319,    43,    46,   263,   325,
      43,    54,   336,   243,    41,   143,   118,   143,   333,   103,
      41,    46,    40,   104,   287,    92,   213,    41,   146,   319,
      43,   243,   285,   291,   127,   128,   287,   189,    43,   103,
     192,    43,   200,    40,    54,   112,   317,   319,   320,     1,
     285,     1,    42,    43,    45,   186,    42,    72,    73,    74,
     305,   307,     1,    43,    65,    72,    73,    74,   125,   151,
     152,   153,   154,   157,   158,   162,   165,   168,   170,   173,
     175,   180,   181,   182,   183,   205,   211,   212,   219,   225,
     226,   227,   228,   230,   231,   232,   233,   235,   236,   238,
     240,    45,    43,    45,   112,    41,    41,    41,    41,   285,
     285,   285,    41,    41,    41,    41,    41,   285,    41,   254,
     254,    41,   155,   340,   259,   225,   334,   340,    41,   319,
      43,   253,    43,   179,    41,   259,   120,   325,   325,   120,
     325,   247,     4,    45,   243,   309,   328,    44,    90,   119,
     185,   203,   205,   211,   212,   214,   215,   230,   232,   240,
      43,   259,    61,    43,    41,    41,   289,   290,   313,   314,
     315,   153,   277,   278,   280,   281,   243,   272,   263,    54,
      75,   321,    43,   187,   304,   328,   306,    45,    75,    75,
      75,   227,    46,   125,   228,   126,    32,    34,   121,   140,
     239,   263,   269,   328,   206,   189,   285,   285,    43,   259,
     250,    46,   172,    43,   253,   171,    43,    43,   333,   333,
     104,    41,   250,   328,    54,   328,   103,    86,    43,   313,
     188,    40,    45,   193,   277,   125,   282,   283,   325,    46,
      42,   125,   126,    41,    43,   315,   273,   322,   323,   328,
      43,    45,   253,   299,   312,   229,   209,   263,   330,    75,
      40,    43,   225,   314,    43,    43,   319,    43,    43,   250,
     263,    54,   216,   328,   186,   243,    40,    43,   194,   283,
     278,    54,   199,   126,   280,    42,    43,    45,    43,    43,
      42,    48,    40,    45,   319,   328,   225,    43,   210,   253,
      40,   128,   131,   258,    40,   285,   243,    46,   188,    43,
     252,   287,   104,    54,    41,   195,   277,   279,    43,   253,
     280,   280,   323,   188,   299,    46,   319,   243,    40,    40,
      40,   131,   243,    43,    41,   207,   186,    43,    43,   315,
     319,    43,   284,   285,   319,    48,   186,   188,    41,   243,
     243,   243,    40,    41,   320,   210,   112,   193,   188,   186,
     237,   319,    41,    41,    41,   243,   237,   263,   194,   186,
      43,    45,    54,   237,   237,   237,    41,   315,   272,   237,
     193,    43,   194
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int16 yyr1[] =
{
       0,   144,   145,   145,   145,   145,   145,   145,   145,   146,
     146,   146,   146,   147,   147,   147,   147,   147,   147,   147,
     148,   148,   148,   148,   148,   148,   148,   148,   148,   148,
     148,   148,   148,   148,   148,   148,   148,   148,   148,   150,
     149,   151,   152,   153,   153,   153,   153,   153,   154,   154,
     155,   156,   156,   157,   157,   157,   159,   158,   160,   160,
     161,   161,   162,   162,   162,   162,   163,   164,   164,   165,
     165,   166,   166,   167,   167,   168,   168,   168,   169,   169,
     170,   170,   170,   170,   171,   171,   171,   172,   172,   173,
     174,   174,   175,   175,   175,   176,   177,   178,   178,   179,
     179,   179,   180,   181,   182,   183,   183,   183,   183,   184,
     183,   183,   183,   183,   183,   185,   185,   185,   185,   185,
     185,   185,   185,   185,   185,   186,   187,   186,   186,   186,
     188,   188,   189,   189,   189,   189,   189,   189,   189,   189,
     189,   189,   190,   190,   190,   191,   192,   192,   193,   194,
     195,   194,   196,   196,   196,   197,   197,   198,   199,   200,
     201,   201,   202,   203,   204,   204,   204,   204,   204,   204,
     206,   207,   205,   208,   209,   205,   210,   210,   211,   213,
     212,   212,   212,   212,   212,   212,   212,   214,   214,   214,
     214,   214,   214,   214,   214,   215,   216,   216,   217,   217,
     218,   218,   218,   218,   219,   219,   219,   219,   219,   219,
     220,   221,   223,   222,   224,   222,   222,   225,   225,   225,
     225,   225,   226,   226,   227,   227,   227,   227,   227,   227,
     227,   227,   227,   227,   227,   227,   227,   227,   227,   227,
     227,   227,   227,   228,   228,   228,   229,   228,   230,   231,
     232,   232,   232,   232,   232,   233,   234,   235,   235,   235,
     236,   236,   236,   236,   236,   236,   236,   236,   236,   236,
     237,   237,   237,   238,   239,   239,   239,   239,   240,   240,
     241,   241,   242,   242,   242,   242,   242,   242,   242,   242,
     242,   243,   244,   244,   244,   244,   244,   244,   244,   245,
     245,   245,   245,   245,   245,   246,   246,   247,   247,   248,
     248,   249,   249,   250,   250,   250,   250,   251,   251,   251,
     251,   252,   252,   252,   252,   253,   253,   253,   253,   253,
     253,   253,   253,   253,   253,   253,   253,   253,   253,   253,
     253,   253,   253,   253,   253,   253,   253,   253,   254,   254,
     254,   254,   254,   254,   254,   254,   255,   255,   255,   255,
     255,   255,   255,   255,   255,   255,   255,   255,   255,   255,
     256,   256,   256,   256,   256,   256,   256,   256,   256,   256,
     256,   256,   256,   256,   256,   257,   257,   257,   257,   257,
     257,   257,   257,   258,   258,   258,   258,   259,   259,   259,
     260,   260,   261,   261,   262,   262,   262,   263,   264,   264,
     264,   264,   264,   264,   265,   265,   265,   265,   265,   265,
     265,   267,   266,   268,   268,   269,   270,   270,   271,   271,
     271,   271,   271,   271,   271,   271,   271,   271,   271,   271,
     271,   271,   272,   272,   273,   273,   274,   275,   276,   276,
     277,   277,   278,   278,   279,   279,   280,   280,   280,   280,
     280,   280,   280,   281,   282,   282,   283,   283,   284,   285,
     285,   286,   286,   286,   286,   286,   286,   287,   288,   288,
     289,   289,   290,   291,   290,   290,   292,   293,   293,   294,
     295,   295,   295,   295,   295,   295,   295,   295,   295,   295,
     295,   296,   296,   296,   296,   296,   296,   296,   296,   296,
     296,   296,   296,   297,   297,   297,   297,   297,   297,   297,
     297,   297,   297,   298,   298,   298,   298,   298,   298,   298,
     298,   298,   298,   298,   298,   298,   298,   298,   298,   298,
     298,   298,   298,   298,   298,   298,   298,   298,   298,   298,
     298,   298,   298,   298,   298,   298,   298,   298,   298,   298,
     298,   298,   298,   298,   298,   299,   299,   300,   302,   301,
     301,   303,   303,   305,   304,   306,   304,   307,   307,   307,
     308,   308,   309,   309,   309,   310,   310,   310,   311,   311,
     312,   312,   313,   313,   313,   313,   314,   314,   315,   315,
     316,   316,   317,   317,   317,   317,   317,   317,   318,   318,
     318,   319,   319,   319,   319,   320,   320,   320,   320,   320,
     320,   321,   321,   322,   322,   322,   322,   323,   323,   324,
     325,   325,   325,   326,   326,   326,   327,   327,   328,   328,
     328,   328,   328,   328,   328,   329,   329,   329,   329,   330,
     330,   331,   331,   332,   332,   332,   332,   332,   332,   333,
     333,   333,   333,   334,   334,   335,   335,   335,   335,   336,
     336,   336,   337,   337,   338,   339,   339,   339,   339,   339,
     339,   340,   340
};

/* YYR2[RULE-NUM] -- Number of symbols on the right-hand side of rule RULE-NUM.  */
static const yytype_int8 yyr2[] =
{
       0,     2,     1,     3,     2,     3,     2,     5,     2,     2,
       2,     2,     0,     1,     1,     1,     1,     1,     1,     2,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     0,
       8,     5,     3,     5,     5,     9,     3,     3,     2,     2,
       4,     1,     1,     7,     7,     5,     0,     7,     1,     1,
       2,     2,     1,     5,     5,     5,     3,     7,     8,     5,
       3,     1,     1,     3,     0,     4,     7,     6,     1,     1,
       8,    10,     6,     8,     1,     1,     5,     5,     0,     7,
       1,     3,     6,     6,     8,     1,     1,     1,     3,     2,
       3,     6,     5,     9,     2,     1,     1,     1,     1,     0,
       6,     1,     6,    11,     1,     6,     7,    10,     9,     5,
       6,     5,     6,     6,     6,     1,     0,     6,     1,     1,
       1,     2,     1,     1,     1,     2,     1,     2,     2,     3,
       3,     1,    13,    16,     9,     1,     1,     0,     1,     1,
       0,     3,     1,     2,     2,     2,     0,     5,     0,     0,
      10,    13,     6,     9,     1,     1,     1,     1,     1,     1,
       0,     0,    11,     0,     0,     9,     1,     4,     4,     0,
       7,     3,     7,     8,     4,     8,     9,     1,     1,     1,
       1,     1,     1,     1,     1,     5,     1,     0,     1,     3,
       2,     7,     6,     1,     3,     3,     4,     4,     5,     4,
       3,     2,     0,     6,     0,     5,     5,     1,     2,     0,
       1,     1,     1,     2,     1,     1,     1,     1,     1,     1,
       1,     1,     3,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     2,     2,     0,     5,     6,     7,
       8,     8,     8,     9,     7,     5,     2,     2,     2,     2,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       2,     4,     2,     5,     1,     1,     1,     1,     1,     0,
       1,     2,     1,     2,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     2,     2,     3,     4,     4,     0,     2,
       2,     3,     3,     4,     1,     1,     2,     1,     0,     1,
       3,     1,     1,     2,     3,     2,     0,     2,     2,     1,
       5,     1,     1,     5,     0,     2,     3,     3,     1,     2,
       2,     3,     4,     4,     5,     5,     4,     3,     4,     4,
       3,     3,     4,     5,     6,     6,     5,     5,     1,     2,
       3,     4,     5,     3,     4,     4,     1,     2,     4,     5,
       4,     4,     5,     6,     5,     6,     3,     4,     4,     5,
       2,     2,     3,     3,     3,     3,     1,     2,     2,     2,
       2,     2,     3,     3,     4,     3,     4,     2,     3,     3,
       4,     5,     3,     3,     2,     2,     1,     1,     2,     1,
       1,     1,     1,     2,     1,     1,     1,     1,     2,     1,
       2,     2,     3,     2,     1,     1,     1,     2,     1,     2,
       1,     0,     4,     2,     2,     1,     1,     2,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     0,
       1,     2,     1,     0,     1,     0,     1,     2,     2,     3,
       4,     4,     1,     3,     1,     2,     1,     4,     1,     1,
       1,     3,     3,     3,     3,     2,     2,     1,     1,     3,
       1,     3,     1,     0,     2,     1,     3,     3,     0,     1,
       1,     1,     1,     1,     1,     1,     2,     2,     2,     5,
       2,     1,     1,     1,     3,     4,     5,     5,     5,     6,
       6,     2,     2,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     5,     5,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     5,     5,     3,     3,     3,
       5,     2,     2,     2,     2,     1,     0,     1,     0,     3,
       0,     1,     3,     0,     4,     0,     6,     1,     1,     1,
       2,     2,     1,     1,     1,     1,     1,     1,     1,     0,
       1,     0,     1,     1,     2,     2,     1,     0,     2,     0,
       1,     0,     4,     1,     1,     5,     2,     4,     1,     1,
       2,     1,     3,     2,     0,     3,     3,     4,     4,     3,
       4,     2,     0,     1,     3,     2,     4,     2,     2,     3,
       1,     1,     1,     1,     1,     1,     1,     0,     2,     4,
       1,     3,     1,     2,     3,     3,     2,     2,     2,     1,
       2,     1,     3,     2,     4,     1,     3,     1,     3,     3,
       2,     2,     2,     2,     1,     2,     2,     2,     1,     1,
       1,     1,     3,     0,     1,     3,     5,     1,     3,     3,
       5,     1,     1
};


enum { YYENOMEM = -2 };

#define yyerrok         (yyerrstatus = 0)
#define yyclearin       (yychar = YYEMPTY)

#define YYACCEPT        goto yyacceptlab
#define YYABORT         goto yyabortlab
#define YYERROR         goto yyerrorlab
#define YYNOMEM         goto yyexhaustedlab


#define YYRECOVERING()  (!!yyerrstatus)

#define YYBACKUP(Token, Value)                                    \
  do                                                              \
    if (yychar == YYEMPTY)                                        \
      {                                                           \
        yychar = (Token);                                         \
        yylval = (Value);                                         \
        YYPOPSTACK (yylen);                                       \
        yystate = *yyssp;                                         \
        goto yybackup;                                            \
      }                                                           \
    else                                                          \
      {                                                           \
        yyerror (YY_("syntax error: cannot back up")); \
        YYERROR;                                                  \
      }                                                           \
  while (0)

/* Backward compatibility with an undocumented macro.
   Use YYerror or YYUNDEF. */
#define YYERRCODE YYUNDEF


/* Enable debugging if requested.  */
#if YYDEBUG

# ifndef YYFPRINTF
#  include <stdio.h> /* INFRINGES ON USER NAME SPACE */
#  define YYFPRINTF fprintf
# endif

# define YYDPRINTF(Args)                        \
do {                                            \
  if (yydebug)                                  \
    YYFPRINTF Args;                             \
} while (0)




# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)                    \
do {                                                                      \
  if (yydebug)                                                            \
    {                                                                     \
      YYFPRINTF (stderr, "%s ", Title);                                   \
      yy_symbol_print (stderr,                                            \
                  Kind, Value); \
      YYFPRINTF (stderr, "\n");                                           \
    }                                                                     \
} while (0)


/*-----------------------------------.
| Print this symbol's value on YYO.  |
`-----------------------------------*/

static void
yy_symbol_value_print (FILE *yyo,
                       yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  FILE *yyoutput = yyo;
  YY_USE (yyoutput);
  if (!yyvaluep)
    return;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/*---------------------------.
| Print this symbol on YYO.  |
`---------------------------*/

static void
yy_symbol_print (FILE *yyo,
                 yysymbol_kind_t yykind, YYSTYPE const * const yyvaluep)
{
  YYFPRINTF (yyo, "%s %s (",
             yykind < YYNTOKENS ? "token" : "nterm", yysymbol_name (yykind));

  yy_symbol_value_print (yyo, yykind, yyvaluep);
  YYFPRINTF (yyo, ")");
}

/*------------------------------------------------------------------.
| yy_stack_print -- Print the state stack from its BOTTOM up to its |
| TOP (included).                                                   |
`------------------------------------------------------------------*/

static void
yy_stack_print (yy_state_t *yybottom, yy_state_t *yytop)
{
  YYFPRINTF (stderr, "Stack now");
  for (; yybottom <= yytop; yybottom++)
    {
      int yybot = *yybottom;
      YYFPRINTF (stderr, " %d", yybot);
    }
  YYFPRINTF (stderr, "\n");
}

# define YY_STACK_PRINT(Bottom, Top)                            \
do {                                                            \
  if (yydebug)                                                  \
    yy_stack_print ((Bottom), (Top));                           \
} while (0)


/*------------------------------------------------.
| Report that the YYRULE is going to be reduced.  |
`------------------------------------------------*/

static void
yy_reduce_print (yy_state_t *yyssp, YYSTYPE *yyvsp,
                 int yyrule)
{
  int yylno = yyrline[yyrule];
  int yynrhs = yyr2[yyrule];
  int yyi;
  YYFPRINTF (stderr, "Reducing stack by rule %d (line %d):\n",
             yyrule - 1, yylno);
  /* The symbols being reduced.  */
  for (yyi = 0; yyi < yynrhs; yyi++)
    {
      YYFPRINTF (stderr, "   $%d = ", yyi + 1);
      yy_symbol_print (stderr,
                       YY_ACCESSING_SYMBOL (+yyssp[yyi + 1 - yynrhs]),
                       &yyvsp[(yyi + 1) - (yynrhs)]);
      YYFPRINTF (stderr, "\n");
    }
}

# define YY_REDUCE_PRINT(Rule)          \
do {                                    \
  if (yydebug)                          \
    yy_reduce_print (yyssp, yyvsp, Rule); \
} while (0)

/* Nonzero means print parse trace.  It is left uninitialized so that
   multiple parsers can coexist.  */
int yydebug;
#else /* !YYDEBUG */
# define YYDPRINTF(Args) ((void) 0)
# define YY_SYMBOL_PRINT(Title, Kind, Value, Location)
# define YY_STACK_PRINT(Bottom, Top)
# define YY_REDUCE_PRINT(Rule)
#endif /* !YYDEBUG */


/* YYINITDEPTH -- initial size of the parser's stacks.  */
#ifndef YYINITDEPTH
# define YYINITDEPTH 200
#endif

/* YYMAXDEPTH -- maximum size the stacks can grow to (effective only
   if the built-in stack extension method is used).

   Do not make this value too large; the results are undefined if
   YYSTACK_ALLOC_MAXIMUM < YYSTACK_BYTES (YYMAXDEPTH)
   evaluated with infinite-precision integer arithmetic.  */

#ifndef YYMAXDEPTH
# define YYMAXDEPTH 10000
#endif






/*-----------------------------------------------.
| Release the memory associated to this symbol.  |
`-----------------------------------------------*/

static void
yydestruct (const char *yymsg,
            yysymbol_kind_t yykind, YYSTYPE *yyvaluep)
{
  YY_USE (yyvaluep);
  if (!yymsg)
    yymsg = "Deleting";
  YY_SYMBOL_PRINT (yymsg, yykind, yyvaluep, yylocationp);

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  YY_USE (yykind);
  YY_IGNORE_MAYBE_UNINITIALIZED_END
}


/* Lookahead token kind.  */
int yychar;

/* The semantic value of the lookahead symbol.  */
YYSTYPE yylval;
/* Number of syntax errors so far.  */
int yynerrs;




/*----------.
| yyparse.  |
`----------*/

int
yyparse (void)
{
    yy_state_fast_t yystate = 0;
    /* Number of tokens to shift before error messages enabled.  */
    int yyerrstatus = 0;

    /* Refer to the stacks through separate pointers, to allow yyoverflow
       to reallocate them elsewhere.  */

    /* Their size.  */
    YYPTRDIFF_T yystacksize = YYINITDEPTH;

    /* The state stack: array, bottom, top.  */
    yy_state_t yyssa[YYINITDEPTH];
    yy_state_t *yyss = yyssa;
    yy_state_t *yyssp = yyss;

    /* The semantic value stack: array, bottom, top.  */
    YYSTYPE yyvsa[YYINITDEPTH];
    YYSTYPE *yyvs = yyvsa;
    YYSTYPE *yyvsp = yyvs;

  int yyn;
  /* The return value of yyparse.  */
  int yyresult;
  /* Lookahead symbol kind.  */
  yysymbol_kind_t yytoken = YYSYMBOL_YYEMPTY;
  /* The variables used to return semantic value and location from the
     action routines.  */
  YYSTYPE yyval;



#define YYPOPSTACK(N)   (yyvsp -= (N), yyssp -= (N))

  /* The number of symbols on the RHS of the reduced rule.
     Keep to zero when no symbol should be popped.  */
  int yylen = 0;

  YYDPRINTF ((stderr, "Starting parse\n"));

  yychar = YYEMPTY; /* Cause a token to be read.  */

  goto yysetstate;


/*------------------------------------------------------------.
| yynewstate -- push a new state, which is found in yystate.  |
`------------------------------------------------------------*/
yynewstate:
  /* In all cases, when you get here, the value and location stacks
     have just been pushed.  So pushing a state here evens the stacks.  */
  yyssp++;


/*--------------------------------------------------------------------.
| yysetstate -- set current state (the top of the stack) to yystate.  |
`--------------------------------------------------------------------*/
yysetstate:
  YYDPRINTF ((stderr, "Entering state %d\n", yystate));
  YY_ASSERT (0 <= yystate && yystate < YYNSTATES);
  YY_IGNORE_USELESS_CAST_BEGIN
  *yyssp = YY_CAST (yy_state_t, yystate);
  YY_IGNORE_USELESS_CAST_END
  YY_STACK_PRINT (yyss, yyssp);

  if (yyss + yystacksize - 1 <= yyssp)
#if !defined yyoverflow && !defined YYSTACK_RELOCATE
    YYNOMEM;
#else
    {
      /* Get the current used size of the three stacks, in elements.  */
      YYPTRDIFF_T yysize = yyssp - yyss + 1;

# if defined yyoverflow
      {
        /* Give user a chance to reallocate the stack.  Use copies of
           these so that the &'s don't force the real ones into
           memory.  */
        yy_state_t *yyss1 = yyss;
        YYSTYPE *yyvs1 = yyvs;

        /* Each stack pointer address is followed by the size of the
           data in use in that stack, in bytes.  This used to be a
           conditional around just the two extra args, but that might
           be undefined if yyoverflow is a macro.  */
        yyoverflow (YY_("memory exhausted"),
                    &yyss1, yysize * YYSIZEOF (*yyssp),
                    &yyvs1, yysize * YYSIZEOF (*yyvsp),
                    &yystacksize);
        yyss = yyss1;
        yyvs = yyvs1;
      }
# else /* defined YYSTACK_RELOCATE */
      /* Extend the stack our own way.  */
      if (YYMAXDEPTH <= yystacksize)
        YYNOMEM;
      yystacksize *= 2;
      if (YYMAXDEPTH < yystacksize)
        yystacksize = YYMAXDEPTH;

      {
        yy_state_t *yyss1 = yyss;
        union yyalloc *yyptr =
          YY_CAST (union yyalloc *,
                   YYSTACK_ALLOC (YY_CAST (YYSIZE_T, YYSTACK_BYTES (yystacksize))));
        if (! yyptr)
          YYNOMEM;
        YYSTACK_RELOCATE (yyss_alloc, yyss);
        YYSTACK_RELOCATE (yyvs_alloc, yyvs);
#  undef YYSTACK_RELOCATE
        if (yyss1 != yyssa)
          YYSTACK_FREE (yyss1);
      }
# endif

      yyssp = yyss + yysize - 1;
      yyvsp = yyvs + yysize - 1;

      YY_IGNORE_USELESS_CAST_BEGIN
      YYDPRINTF ((stderr, "Stack size increased to %ld\n",
                  YY_CAST (long, yystacksize)));
      YY_IGNORE_USELESS_CAST_END

      if (yyss + yystacksize - 1 <= yyssp)
        YYABORT;
    }
#endif /* !defined yyoverflow && !defined YYSTACK_RELOCATE */


  if (yystate == YYFINAL)
    YYACCEPT;

  goto yybackup;


/*-----------.
| yybackup.  |
`-----------*/
yybackup:
  /* Do appropriate processing given the current state.  Read a
     lookahead token if we need one and don't already have one.  */

  /* First try to decide what to do without reference to lookahead token.  */
  yyn = yypact[yystate];
  if (yypact_value_is_default (yyn))
    goto yydefault;

  /* Not known => get a lookahead token if don't already have one.  */

  /* YYCHAR is either empty, or end-of-input, or a valid lookahead.  */
  if (yychar == YYEMPTY)
    {
      YYDPRINTF ((stderr, "Reading a token\n"));
      yychar = yylex ();
    }

  if (yychar <= END)
    {
      yychar = END;
      yytoken = YYSYMBOL_YYEOF;
      YYDPRINTF ((stderr, "Now at end of input.\n"));
    }
  else if (yychar == YYerror)
    {
      /* The scanner already issued an error message, process directly
         to error recovery.  But do not keep the error token as
         lookahead, it is too special and may lead us to an endless
         loop in error recovery. */
      yychar = YYUNDEF;
      yytoken = YYSYMBOL_YYerror;
      goto yyerrlab1;
    }
  else
    {
      yytoken = YYTRANSLATE (yychar);
      YY_SYMBOL_PRINT ("Next token is", yytoken, &yylval, &yylloc);
    }

  /* If the proper action on seeing token YYTOKEN is to reduce or to
     detect an error, take that action.  */
  yyn += yytoken;
  if (yyn < 0 || YYLAST < yyn || yycheck[yyn] != yytoken)
    goto yydefault;
  yyn = yytable[yyn];
  if (yyn <= 0)
    {
      if (yytable_value_is_error (yyn))
        goto yyerrlab;
      yyn = -yyn;
      goto yyreduce;
    }

  /* Count tokens shifted since error; after three, turn off error
     status.  */
  if (yyerrstatus)
    yyerrstatus--;

  /* Shift the lookahead token.  */
  YY_SYMBOL_PRINT ("Shifting", yytoken, &yylval, &yylloc);
  yystate = yyn;
  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END

  /* Discard the shifted token.  */
  yychar = YYEMPTY;
  goto yynewstate;


/*-----------------------------------------------------------.
| yydefault -- do the default action for the current state.  |
`-----------------------------------------------------------*/
yydefault:
  yyn = yydefact[yystate];
  if (yyn == 0)
    goto yyerrlab;
  goto yyreduce;


/*-----------------------------.
| yyreduce -- do a reduction.  |
`-----------------------------*/
yyreduce:
  /* yyn is the number of a rule to reduce with.  */
  yylen = yyr2[yyn];

  /* If YYLEN is nonzero, implement the default value of the action:
     '$$ = $1'.

     Otherwise, the following line sets YYVAL to garbage.
     This behavior is undocumented and Bison
     users should not rely upon it.  Assigning to YYVAL
     unconditionally makes the parser a bit smaller, and it avoids a
     GCC warning that YYVAL may be used uninitialized.  */
  yyval = yyvsp[1-yylen];


  YY_REDUCE_PRINT (yyn);
  switch (yyn)
    {
  case 2: /* program: interface  */
#line 2977 "CParse/parser.y"
                            {
                   if (!classes) classes = NewHash();
		   Setattr((yyvsp[0].node),"classes",classes); 
		   Setattr((yyvsp[0].node),"name",ModuleName);
		   
		   if ((!module_node) && ModuleName) {
		     module_node = new_node("module");
		     Setattr(module_node,"name",ModuleName);
		   }
		   Setattr((yyvsp[0].node),"module",module_node);
	           top = (yyvsp[0].node);
               }
#line 6698 "CParse/parser.c"
    break;

  case 3: /* program: PARSETYPE parm END  */
#line 2989 "CParse/parser.y"
                                    {
                 top = Copy(Getattr((yyvsp[-1].p),"type"));
		 Delete((yyvsp[-1].p));
               }
#line 6707 "CParse/parser.c"
    break;

  case 4: /* program: PARSETYPE error  */
#line 2993 "CParse/parser.y"
                                 {
                 top = 0;
               }
#line 6715 "CParse/parser.c"
    break;

  case 5: /* program: PARSEPARM parm END  */
#line 2996 "CParse/parser.y"
                                    {
                 top = (yyvsp[-1].p);
               }
#line 6723 "CParse/parser.c"
    break;

  case 6: /* program: PARSEPARM error  */
#line 2999 "CParse/parser.y"
                                 {
                 top = 0;
               }
#line 6731 "CParse/parser.c"
    break;

  case 7: /* program: PARSEPARMS LPAREN parms RPAREN END  */
#line 3002 "CParse/parser.y"
                                                    {
                 top = (yyvsp[-2].pl);
               }
#line 6739 "CParse/parser.c"
    break;

  case 8: /* program: PARSEPARMS error  */
#line 3005 "CParse/parser.y"
                                  {
                 top = 0;
               }
#line 6747 "CParse/parser.c"
    break;

  case 9: /* interface: interface declaration  */
#line 3010 "CParse/parser.y"
                                           {  
                   /* add declaration to end of linked list (the declaration isn't always a single declaration, sometimes it is a linked list itself) */
                   if (currentDeclComment != NULL) {
		     set_comment((yyvsp[0].node), currentDeclComment);
		     currentDeclComment = NULL;
                   }                                      
                   appendChild((yyvsp[-1].node),(yyvsp[0].node));
                   (yyval.node) = (yyvsp[-1].node);
               }
#line 6761 "CParse/parser.c"
    break;

  case 10: /* interface: interface DOXYGENSTRING  */
#line 3019 "CParse/parser.y"
                                             {
		   Delete(currentDeclComment);
                   currentDeclComment = (yyvsp[0].str); 
                   (yyval.node) = (yyvsp[-1].node);
               }
#line 6771 "CParse/parser.c"
    break;

  case 11: /* interface: interface DOXYGENPOSTSTRING  */
#line 3024 "CParse/parser.y"
                                                 {
                   Node *node = lastChild((yyvsp[-1].node));
                   if (node) {
                     set_comment(node, (yyvsp[0].str));
		   } else {
		     Delete((yyvsp[0].str));
		   }
                   (yyval.node) = (yyvsp[-1].node);
               }
#line 6785 "CParse/parser.c"
    break;

  case 12: /* interface: %empty  */
#line 3033 "CParse/parser.y"
                        {
                   (yyval.node) = new_node("top");
               }
#line 6793 "CParse/parser.c"
    break;

  case 16: /* declaration: SEMI  */
#line 3041 "CParse/parser.y"
                      { (yyval.node) = 0; }
#line 6799 "CParse/parser.c"
    break;

  case 17: /* declaration: error  */
#line 3042 "CParse/parser.y"
                       {
		  if (cparse_unknown_directive) {
		      Swig_error(cparse_file, cparse_line, "Unknown directive '%s'.\n", cparse_unknown_directive);
		  } else {
		      Swig_error(cparse_file, cparse_line, "Syntax error in input(1).\n");
		  }
		  Exit(EXIT_FAILURE);
               }
#line 6812 "CParse/parser.c"
    break;

  case 18: /* declaration: c_constructor_decl  */
#line 3051 "CParse/parser.y"
                                    { 
                  if ((yyval.node)) {
   		      add_symbols((yyval.node));
                  }
                  (yyval.node) = (yyvsp[0].node); 
	       }
#line 6823 "CParse/parser.c"
    break;

  case 19: /* declaration: error CONVERSIONOPERATOR  */
#line 3067 "CParse/parser.y"
                                          {
                  (yyval.node) = 0;
		  Delete((yyvsp[0].str));
                  skip_decl();
               }
#line 6833 "CParse/parser.c"
    break;

  case 39: /* $@1: %empty  */
#line 3103 "CParse/parser.y"
                                                             {
               Node *cls;
	       String *clsname;
	       extendmode = 1;
	       cplus_mode = CPLUS_PUBLIC;
	       if (!classes) classes = NewHash();
	       if (!classes_typedefs) classes_typedefs = NewHash();
	       clsname = make_class_name((yyvsp[-1].str));
	       cls = Getattr(classes,clsname);
	       if (!cls) {
	         cls = Getattr(classes_typedefs, clsname);
		 if (!cls) {
		   /* No previous definition. Create a new scope */
		   Node *am = Getattr(Swig_extend_hash(),clsname);
		   if (!am) {
		     Swig_symbol_newscope();
		     Swig_symbol_setscopename((yyvsp[-1].str));
		     prev_symtab = 0;
		   } else {
		     prev_symtab = Swig_symbol_setscope(Getattr(am,"symtab"));
		   }
		   current_class = 0;
		 } else {
		   /* Previous typedef class definition.  Use its symbol table.
		      Deprecated, just the real name should be used. 
		      Note that %extend before the class typedef never worked, only %extend after the class typedef. */
		   prev_symtab = Swig_symbol_setscope(Getattr(cls, "symtab"));
		   current_class = cls;
		   SWIG_WARN_NODE_BEGIN(cls);
		   Swig_warning(WARN_PARSE_EXTEND_NAME, cparse_file, cparse_line, "Deprecated %%extend name used - the %s name '%s' should be used instead of the typedef name '%s'.\n", Getattr(cls, "kind"), SwigType_namestr(Getattr(cls, "name")), (yyvsp[-1].str));
		   SWIG_WARN_NODE_END(cls);
		 }
	       } else {
		 /* Previous class definition.  Use its symbol table */
		 prev_symtab = Swig_symbol_setscope(Getattr(cls,"symtab"));
		 current_class = cls;
	       }
	       Classprefix = NewString((yyvsp[-1].str));
	       Namespaceprefix= Swig_symbol_qualifiedscopename(0);
	       Delete(clsname);
	     }
#line 6879 "CParse/parser.c"
    break;

  case 40: /* extend_directive: EXTEND options classkeyopt idcolon LBRACE $@1 cpp_members RBRACE  */
#line 3143 "CParse/parser.y"
                                  {
               String *clsname;
	       extendmode = 0;
               (yyval.node) = new_node("extend");
	       Setattr((yyval.node),"symtab",Swig_symbol_popscope());
	       if (prev_symtab) {
		 Swig_symbol_setscope(prev_symtab);
	       }
	       Namespaceprefix = Swig_symbol_qualifiedscopename(0);
               clsname = make_class_name((yyvsp[-4].str));
	       Setattr((yyval.node),"name",clsname);

	       mark_nodes_as_extend((yyvsp[-1].node));
	       if (current_class) {
		 /* We add the extension to the previously defined class */
		 appendChild((yyval.node), (yyvsp[-1].node));
		 appendChild(current_class,(yyval.node));
	       } else {
		 /* We store the extensions in the extensions hash */
		 Node *am = Getattr(Swig_extend_hash(),clsname);
		 if (am) {
		   /* Append the members to the previous extend methods */
		   appendChild(am, (yyvsp[-1].node));
		 } else {
		   appendChild((yyval.node), (yyvsp[-1].node));
		   Setattr(Swig_extend_hash(),clsname,(yyval.node));
		 }
	       }
	       current_class = 0;
	       Delete(Classprefix);
	       Delete(clsname);
	       Classprefix = 0;
	       prev_symtab = 0;
	       (yyval.node) = 0;

	     }
#line 6920 "CParse/parser.c"
    break;

  case 41: /* apply_directive: APPLY typemap_parm LBRACE tm_list RBRACE  */
#line 3185 "CParse/parser.y"
                                                           {
                    (yyval.node) = new_node("apply");
                    Setattr((yyval.node),"pattern",Getattr((yyvsp[-3].p),"pattern"));
		    appendChild((yyval.node),(yyvsp[-1].p));
               }
#line 6930 "CParse/parser.c"
    break;

  case 42: /* clear_directive: CLEAR tm_list SEMI  */
#line 3195 "CParse/parser.y"
                                     {
		 (yyval.node) = new_node("clear");
		 appendChild((yyval.node),(yyvsp[-1].p));
               }
#line 6939 "CParse/parser.c"
    break;

  case 43: /* constant_directive: CONSTANT identifier EQUAL definetype SEMI  */
#line 3209 "CParse/parser.y"
                                                                {
		 SwigType *type = NewSwigType((yyvsp[-1].dtype).type);
		 if (Preprocessor_superseded((yyvsp[-3].id), cparse_file, cparse_line)) {
		   /* swig4ada: the constant of a '#define' whose macro is defined again later ('#define LIMIT 10',
		      '#undef LIMIT', '#define LIMIT 20') is not made: the constant of a macro is that of its last
		      definition, which a program that includes the header has. Upstream keeps the first, and warns
		      of the later (302). */
		   Delete(type);
		   (yyval.node) = 0;
		 } else if (Len(type) > 0) {
		   (yyval.node) = new_node("constant");
		   Setattr((yyval.node), "name", (yyvsp[-3].id));
		   Setattr((yyval.node), "type", type);
		   Setattr((yyval.node), "value", (yyvsp[-1].dtype).val);
		   if ((yyvsp[-1].dtype).stringval) Setattr((yyval.node), "stringval", (yyvsp[-1].dtype).stringval);
		   if ((yyvsp[-1].dtype).numval) Setattr((yyval.node), "numval", (yyvsp[-1].dtype).numval);
		   Setattr((yyval.node), "storage", "%constant");
		   SetFlag((yyval.node), "feature:immutable");
		   SetFlag((yyval.node), "typefromvalue");     /* swig4ada: the type is the one which the core makes of the value (a '#define', or a
						        '%constant' with no type), which need not be the type which C gives the value. */
		   swig4ada_add_constant((yyval.node));     /* swig4ada: 'add_symbols', but within the braces of an enumeration. */
		   Delete(type);
		 } else {
		   Swig_warning(WARN_PARSE_UNSUPPORTED_VALUE, cparse_file, cparse_line, "Unsupported constant value (ignored)\n");
		   (yyval.node) = 0;
		 }
	       }
#line 6971 "CParse/parser.c"
    break;

  case 44: /* constant_directive: CONSTANT type declarator def_args SEMI  */
#line 3236 "CParse/parser.y"
                                                        {
		 if (Preprocessor_superseded((yyvsp[-2].decl).id, cparse_file, cparse_line)) {
		   (yyval.node) = 0;     /* swig4ada: likewise, of a macro whose value is an expression of names. */
		 } else {
		 SwigType_push((yyvsp[-3].type), (yyvsp[-2].decl).type);
		 /* Sneaky callback function trick */
		 if (SwigType_isfunction((yyvsp[-3].type))) {
		   SwigType_add_pointer((yyvsp[-3].type));
		 }
		 (yyval.node) = new_node("constant");
		 Setattr((yyval.node), "name", (yyvsp[-2].decl).id);
		 Setattr((yyval.node), "type", (yyvsp[-3].type));
		 Setattr((yyval.node), "value", (yyvsp[-1].dtype).val);
		 if ((yyvsp[-1].dtype).stringval) Setattr((yyval.node), "stringval", (yyvsp[-1].dtype).stringval);
		 if ((yyvsp[-1].dtype).numval) Setattr((yyval.node), "numval", (yyvsp[-1].dtype).numval);
		 Setattr((yyval.node), "storage", "%constant");
		 SetFlag((yyval.node), "feature:immutable");
		 /* swig4ada: the parameters of a constant which is a function are kept, for their names, which the type
		    has not: the Ada module binds the function by them where the interface declares it nowhere else. */
		 if ((yyvsp[-2].decl).have_parms && (yyvsp[-2].decl).parms) Setattr((yyval.node), "ada:parms", (yyvsp[-2].decl).parms);
		 swig4ada_add_constant((yyval.node));     /* swig4ada: 'add_symbols', but within the braces of an enumeration. */
		 }
               }
#line 6999 "CParse/parser.c"
    break;

  case 45: /* constant_directive: CONSTANT type direct_declarator LPAREN parms RPAREN cv_ref_qualifier def_args SEMI  */
#line 3261 "CParse/parser.y"
                                                                                                    {
		 SwigType_add_function((yyvsp[-7].type), (yyvsp[-4].pl));
		 SwigType_push((yyvsp[-7].type), (yyvsp[-2].dtype).qualifier);
		 SwigType_push((yyvsp[-7].type), (yyvsp[-6].decl).type);
		 /* Sneaky callback function trick */
		 if (SwigType_isfunction((yyvsp[-7].type))) {
		   SwigType_add_pointer((yyvsp[-7].type));
		 }
		 (yyval.node) = new_node("constant");
		 Setattr((yyval.node), "name", (yyvsp[-6].decl).id);
		 Setattr((yyval.node), "type", (yyvsp[-7].type));
		 Setattr((yyval.node), "value", (yyvsp[-1].dtype).val);
		 if ((yyvsp[-1].dtype).stringval) Setattr((yyval.node), "stringval", (yyvsp[-1].dtype).stringval);
		 if ((yyvsp[-1].dtype).numval) Setattr((yyval.node), "numval", (yyvsp[-1].dtype).numval);
		 Setattr((yyval.node), "storage", "%constant");
		 SetFlag((yyval.node), "feature:immutable");
		 add_symbols((yyval.node));
	       }
#line 7022 "CParse/parser.c"
    break;

  case 46: /* constant_directive: CONSTANT error SEMI  */
#line 3279 "CParse/parser.y"
                                     {
		 Swig_warning(WARN_PARSE_BAD_VALUE,cparse_file,cparse_line,"Bad constant value (ignored).\n");
		 (yyval.node) = 0;
	       }
#line 7031 "CParse/parser.c"
    break;

  case 47: /* constant_directive: CONSTANT error END  */
#line 3283 "CParse/parser.y"
                                    {
		 Swig_error(cparse_file,cparse_line,"Missing semicolon (';') after %%constant.\n");
		 Exit(EXIT_FAILURE);
	       }
#line 7040 "CParse/parser.c"
    break;

  case 48: /* echo_directive: ECHO HBLOCK  */
#line 3294 "CParse/parser.y"
                             {
		 char temp[64];
		 Replace((yyvsp[0].str),"$file",cparse_file, DOH_REPLACE_ANY);
		 snprintf(temp, sizeof(temp),"%d", cparse_line);
		 Replace((yyvsp[0].str),"$line",temp,DOH_REPLACE_ANY);
		 Printf(stderr,"%s\n", (yyvsp[0].str));
		 Delete((yyvsp[0].str));
                 (yyval.node) = 0;
	       }
#line 7054 "CParse/parser.c"
    break;

  case 49: /* echo_directive: ECHO string  */
#line 3303 "CParse/parser.y"
                             {
		 char temp[64];
		 String *s = (yyvsp[0].str);
		 Replace(s,"$file",cparse_file, DOH_REPLACE_ANY);
		 snprintf(temp, sizeof(temp),"%d", cparse_line);
		 Replace(s,"$line",temp,DOH_REPLACE_ANY);
		 Printf(stderr,"%s\n", s);
		 Delete(s);
                 (yyval.node) = 0;
               }
#line 7069 "CParse/parser.c"
    break;

  case 50: /* stringtype: string LBRACE parm RBRACE  */
#line 3316 "CParse/parser.y"
                                          {		 
                 (yyval.node) = NewHash();
                 Setattr((yyval.node),"value",(yyvsp[-3].str));
		 Setattr((yyval.node),"type",Getattr((yyvsp[-1].p),"type"));
               }
#line 7079 "CParse/parser.c"
    break;

  case 51: /* fname: string  */
#line 3323 "CParse/parser.y"
                       {
                 (yyval.node) = NewHash();
                 Setattr((yyval.node),"value",(yyvsp[0].str));
              }
#line 7088 "CParse/parser.c"
    break;

  case 53: /* fragment_directive: FRAGMENT LPAREN fname COMMA kwargs RPAREN HBLOCK  */
#line 3338 "CParse/parser.y"
                                                                     {
                   Hash *p = (yyvsp[-2].node);
		   (yyval.node) = new_node("fragment");
		   Setattr((yyval.node),"value",Getattr((yyvsp[-4].node),"value"));
		   Setattr((yyval.node),"type",Getattr((yyvsp[-4].node),"type"));
		   Setattr((yyval.node),"section",Getattr(p,"name"));
		   Setattr((yyval.node),"kwargs",nextSibling(p));
		   Setattr((yyval.node),"code",(yyvsp[0].str));
		   Delete((yyvsp[0].str));
                 }
#line 7103 "CParse/parser.c"
    break;

  case 54: /* fragment_directive: FRAGMENT LPAREN fname COMMA kwargs RPAREN LBRACE  */
#line 3348 "CParse/parser.y"
                                                                    {
		   Hash *p = (yyvsp[-2].node);
		   String *code;
		   if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
		   (yyval.node) = new_node("fragment");
		   Setattr((yyval.node),"value",Getattr((yyvsp[-4].node),"value"));
		   Setattr((yyval.node),"type",Getattr((yyvsp[-4].node),"type"));
		   Setattr((yyval.node),"section",Getattr(p,"name"));
		   Setattr((yyval.node),"kwargs",nextSibling(p));
		   Delitem(scanner_ccode,0);
		   Delitem(scanner_ccode,DOH_END);
		   code = Copy(scanner_ccode);
		   Setattr((yyval.node),"code",code);
		   Delete(code);
                 }
#line 7123 "CParse/parser.c"
    break;

  case 55: /* fragment_directive: FRAGMENT LPAREN fname RPAREN SEMI  */
#line 3363 "CParse/parser.y"
                                                     {
		   (yyval.node) = new_node("fragment");
		   Setattr((yyval.node),"value",Getattr((yyvsp[-2].node),"value"));
		   Setattr((yyval.node),"type",Getattr((yyvsp[-2].node),"type"));
		   Setattr((yyval.node),"emitonly","1");
		 }
#line 7134 "CParse/parser.c"
    break;

  case 56: /* @2: %empty  */
#line 3376 "CParse/parser.y"
                                                             {
		     (yyval.loc).filename = Copy(cparse_file);
		     (yyval.loc).line = cparse_line;
		     scanner_set_location((yyvsp[-1].str),1);
                     if ((yyvsp[-2].node)) { 
		       String *maininput = Getattr((yyvsp[-2].node), "maininput");
		       if (maininput)
		         scanner_set_main_input_file(NewString(maininput));
		     }
               }
#line 7149 "CParse/parser.c"
    break;

  case 57: /* include_directive: includetype options string BEGINFILE @2 interface ENDOFFILE  */
#line 3385 "CParse/parser.y"
                                          {
                     String *mname = 0;
                     (yyval.node) = (yyvsp[-1].node);
		     scanner_set_location((yyvsp[-2].loc).filename, (yyvsp[-2].loc).line + 1);
		     Delete((yyvsp[-2].loc).filename);
		     switch ((yyvsp[-6].includetype)) {
		       case INCLUDE_INCLUDE:
			 set_nodeType((yyval.node), "include");
			 break;
		       case INCLUDE_IMPORT:
			 mname = (yyvsp[-5].node) ? Getattr((yyvsp[-5].node), "module") : 0;
			 set_nodeType((yyval.node), "import");
			 if (import_mode) --import_mode;
			 break;
		     }
		     
		     Setattr((yyval.node),"name",(yyvsp[-4].str));
		     /* Search for the module (if any) */
		     {
			 Node *n = firstChild((yyval.node));
			 while (n) {
			     if (Strcmp(nodeType(n),"module") == 0) {
			         if (mname) {
				   Setattr(n,"name", mname);
				   mname = 0;
				 }
				 Setattr((yyval.node),"module",Getattr(n,"name"));
				 break;
			     }
			     n = nextSibling(n);
			 }
			 if (mname) {
			   /* There is no module node in the import
			      node, ie, you imported a .h file
			      directly.  We are forced then to create
			      a new import node with a module node.
			   */			      
			   Node *nint = new_node("import");
			   Node *mnode = new_node("module");
			   Setattr(mnode,"name", mname);
                           Setattr(mnode,"options",(yyvsp[-5].node));
			   appendChild(nint,mnode);
			   Delete(mnode);
			   appendChild(nint,firstChild((yyval.node)));
			   (yyval.node) = nint;
			   Setattr((yyval.node),"module",mname);
			 }
		     }
		     Setattr((yyval.node),"options",(yyvsp[-5].node));
               }
#line 7204 "CParse/parser.c"
    break;

  case 58: /* includetype: INCLUDE  */
#line 3437 "CParse/parser.y"
                         { (yyval.includetype) = INCLUDE_INCLUDE; }
#line 7210 "CParse/parser.c"
    break;

  case 59: /* includetype: IMPORT  */
#line 3438 "CParse/parser.y"
                         { (yyval.includetype) = INCLUDE_IMPORT; ++import_mode;}
#line 7216 "CParse/parser.c"
    break;

  case 60: /* inline_directive: INLINE HBLOCK  */
#line 3445 "CParse/parser.y"
                                 {
                 String *cpps;
		 if (Namespaceprefix) {
		   Swig_error(cparse_file, cparse_start_line, "%%inline directive inside a namespace is disallowed.\n");
		   (yyval.node) = 0;
		 } else {
		   (yyval.node) = new_node("insert");
		   Setattr((yyval.node),"code",(yyvsp[0].str));
		   /* Need to run through the preprocessor */
		   Seek((yyvsp[0].str),0,SEEK_SET);
		   Setline((yyvsp[0].str),cparse_start_line);
		   Setfile((yyvsp[0].str),cparse_file);
		   cpps = Preprocessor_parse((yyvsp[0].str));
		   scanner_start_inline(cpps, cparse_start_line);
		   Delete(cpps);
		 }
		 Delete((yyvsp[0].str));
	       }
#line 7239 "CParse/parser.c"
    break;

  case 61: /* inline_directive: INLINE LBRACE  */
#line 3463 "CParse/parser.y"
                               {
                 String *cpps;
		 int start_line = cparse_line;
		 if (Namespaceprefix) {
		   Swig_error(cparse_file, cparse_start_line, "%%inline directive inside a namespace is disallowed.\n");
		 }
		 if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
		 if (Namespaceprefix) {
		   (yyval.node) = 0;
		 } else {
		   String *code;
                   (yyval.node) = new_node("insert");
		   Delitem(scanner_ccode,0);
		   Delitem(scanner_ccode,DOH_END);
		   code = Copy(scanner_ccode);
		   Setattr((yyval.node),"code", code);
		   Delete(code);		   
		   cpps=Copy(scanner_ccode);
		   scanner_start_inline(cpps, start_line);
		   Delete(cpps);
		 }
               }
#line 7266 "CParse/parser.c"
    break;

  case 62: /* insert_directive: HBLOCK  */
#line 3497 "CParse/parser.y"
                          {
                 (yyval.node) = new_node("insert");
		 Setattr((yyval.node),"code",(yyvsp[0].str));
		 Delete((yyvsp[0].str));
	       }
#line 7276 "CParse/parser.c"
    break;

  case 63: /* insert_directive: INSERT LPAREN idstring RPAREN string  */
#line 3502 "CParse/parser.y"
                                                      {
		 String *code = NewStringEmpty();
		 (yyval.node) = new_node("insert");
		 Setattr((yyval.node),"section",(yyvsp[-2].id));
		 Setattr((yyval.node),"code",code);
		 if (Swig_insert_file((yyvsp[0].str),code) < 0) {
		   Swig_error(cparse_file, cparse_line, "Couldn't find '%s'.\n", (yyvsp[0].str));
		   (yyval.node) = 0;
		 } 
               }
#line 7291 "CParse/parser.c"
    break;

  case 64: /* insert_directive: INSERT LPAREN idstring RPAREN HBLOCK  */
#line 3512 "CParse/parser.y"
                                                      {
		 (yyval.node) = new_node("insert");
		 Setattr((yyval.node),"section",(yyvsp[-2].id));
		 Setattr((yyval.node),"code",(yyvsp[0].str));
		 Delete((yyvsp[0].str));
               }
#line 7302 "CParse/parser.c"
    break;

  case 65: /* insert_directive: INSERT LPAREN idstring RPAREN LBRACE  */
#line 3518 "CParse/parser.y"
                                                      {
		 String *code;
		 if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
		 (yyval.node) = new_node("insert");
		 Setattr((yyval.node),"section",(yyvsp[-2].id));
		 Delitem(scanner_ccode,0);
		 Delitem(scanner_ccode,DOH_END);
		 code = Copy(scanner_ccode);
		 Setattr((yyval.node),"code", code);
		 Delete(code);
	       }
#line 7318 "CParse/parser.c"
    break;

  case 66: /* module_directive: MODULE options idstring  */
#line 3536 "CParse/parser.y"
                                          {
                 (yyval.node) = new_node("module");
		 if ((yyvsp[-1].node)) {
		   Setattr((yyval.node),"options",(yyvsp[-1].node));
		   if (Getattr((yyvsp[-1].node),"directors")) {
		     Wrapper_director_mode_set(1);
		     if (!cparse_cplusplus) {
		       Swig_error(cparse_file, cparse_line, "Directors are not supported for C code and require the -c++ option\n");
		     }
		   } 
		   if (Getattr((yyvsp[-1].node),"dirprot")) {
		     Wrapper_director_protected_mode_set(1);
		   } 
		   if (Getattr((yyvsp[-1].node),"allprotected")) {
		     Wrapper_all_protected_mode_set(1);
		   } 
		   if (Getattr((yyvsp[-1].node),"templatereduce")) {
		     template_reduce = 1;
		   }
		   if (Getattr((yyvsp[-1].node),"notemplatereduce")) {
		     template_reduce = 0;
		   }
		 }
		 if (!ModuleName) ModuleName = NewString((yyvsp[0].id));
		 if (!import_mode) {
		   /* first module included, we apply global
		      ModuleName, which can be modify by -module */
		   String *mname = Copy(ModuleName);
		   Setattr((yyval.node),"name",mname);
		   Delete(mname);
		 } else { 
		   /* import mode, we just pass the idstring */
		   Setattr((yyval.node),"name",(yyvsp[0].id));   
		 }		 
		 if (!module_node) module_node = (yyval.node);
	       }
#line 7359 "CParse/parser.c"
    break;

  case 67: /* native_directive: NATIVE LPAREN identifier RPAREN storage_class identifier SEMI  */
#line 3579 "CParse/parser.y"
                                                                                                  {
                 (yyval.node) = new_node("native");
		 Setattr((yyval.node),"name",(yyvsp[-4].id));
		 Setattr((yyval.node),"wrap:name",(yyvsp[-1].id));
		 Delete((yyvsp[-2].str));
	         add_symbols((yyval.node));
	       }
#line 7371 "CParse/parser.c"
    break;

  case 68: /* native_directive: NATIVE LPAREN identifier RPAREN storage_class type declarator SEMI  */
#line 3586 "CParse/parser.y"
                                                                                    {
		 if (!SwigType_isfunction((yyvsp[-1].decl).type)) {
		   Swig_error(cparse_file,cparse_line,"%%native declaration '%s' is not a function.\n", (yyvsp[-1].decl).id);
		   (yyval.node) = 0;
		 } else {
		     Delete(SwigType_pop_function((yyvsp[-1].decl).type));
		     /* Need check for function here */
		     SwigType_push((yyvsp[-2].type),(yyvsp[-1].decl).type);
		     (yyval.node) = new_node("native");
	             Setattr((yyval.node),"name",(yyvsp[-5].id));
		     Setattr((yyval.node),"wrap:name",(yyvsp[-1].decl).id);
		     Setattr((yyval.node),"type",(yyvsp[-2].type));
		     Setattr((yyval.node),"parms",(yyvsp[-1].decl).parms);
		     Setattr((yyval.node),"decl",(yyvsp[-1].decl).type);
		 }
		 Delete((yyvsp[-3].str));
	         add_symbols((yyval.node));
	       }
#line 7394 "CParse/parser.c"
    break;

  case 69: /* pragma_directive: PRAGMA pragma_lang identifier EQUAL pragma_arg  */
#line 3613 "CParse/parser.y"
                                                                  {
                 (yyval.node) = new_node("pragma");
		 Setattr((yyval.node),"lang",(yyvsp[-3].id));
		 Setattr((yyval.node),"name",(yyvsp[-2].id));
		 Setattr((yyval.node),"value",(yyvsp[0].str));
	       }
#line 7405 "CParse/parser.c"
    break;

  case 70: /* pragma_directive: PRAGMA pragma_lang identifier  */
#line 3619 "CParse/parser.y"
                                              {
		(yyval.node) = new_node("pragma");
		Setattr((yyval.node),"lang",(yyvsp[-1].id));
		Setattr((yyval.node),"name",(yyvsp[0].id));
	      }
#line 7415 "CParse/parser.c"
    break;

  case 73: /* pragma_lang: LPAREN identifier RPAREN  */
#line 3630 "CParse/parser.y"
                                         { (yyval.id) = (yyvsp[-1].id); }
#line 7421 "CParse/parser.c"
    break;

  case 74: /* pragma_lang: %empty  */
#line 3631 "CParse/parser.y"
                       { (yyval.id) = "swig"; }
#line 7427 "CParse/parser.c"
    break;

  case 75: /* rename_directive: rename_namewarn declarator idstring SEMI  */
#line 3638 "CParse/parser.y"
                                                            {
                SwigType *t = (yyvsp[-2].decl).type;
		Hash *kws = NewHash();
		String *fixname;
		fixname = feature_identifier_fix((yyvsp[-2].decl).id);
		Setattr(kws,"name",(yyvsp[-1].id));
		if (!Len(t)) t = 0;
		/* Special declarator check */
		if (t) {
		  if (SwigType_isfunction(t)) {
		    SwigType *decl = SwigType_pop_function(t);
		    if (SwigType_ispointer(t)) {
		      String *nname = NewStringf("*%s",fixname);
		      if ((yyvsp[-3].intvalue)) {
			Swig_name_rename_add(Namespaceprefix, nname,decl,kws,(yyvsp[-2].decl).parms);
		      } else {
			Swig_name_namewarn_add(Namespaceprefix,nname,decl,kws);
		      }
		      Delete(nname);
		    } else {
		      if ((yyvsp[-3].intvalue)) {
			Swig_name_rename_add(Namespaceprefix,(fixname),decl,kws,(yyvsp[-2].decl).parms);
		      } else {
			Swig_name_namewarn_add(Namespaceprefix,(fixname),decl,kws);
		      }
		    }
		    Delete(decl);
		  } else if (SwigType_ispointer(t)) {
		    String *nname = NewStringf("*%s",fixname);
		    if ((yyvsp[-3].intvalue)) {
		      Swig_name_rename_add(Namespaceprefix,(nname),0,kws,(yyvsp[-2].decl).parms);
		    } else {
		      Swig_name_namewarn_add(Namespaceprefix,(nname),0,kws);
		    }
		    Delete(nname);
		  }
		} else {
		  if ((yyvsp[-3].intvalue)) {
		    Swig_name_rename_add(Namespaceprefix,(fixname),0,kws,(yyvsp[-2].decl).parms);
		  } else {
		    Swig_name_namewarn_add(Namespaceprefix,(fixname),0,kws);
		  }
		}
                (yyval.node) = 0;
		scanner_clear_rename();
              }
#line 7478 "CParse/parser.c"
    break;

  case 76: /* rename_directive: rename_namewarn LPAREN kwargs RPAREN declarator cpp_const SEMI  */
#line 3684 "CParse/parser.y"
                                                                               {
		String *fixname;
		Hash *kws = (yyvsp[-4].node);
		SwigType *t = (yyvsp[-2].decl).type;
		fixname = feature_identifier_fix((yyvsp[-2].decl).id);
		if (!Len(t)) t = 0;
		/* Special declarator check */
		if (t) {
		  if ((yyvsp[-1].dtype).qualifier) SwigType_push(t,(yyvsp[-1].dtype).qualifier);
		  if (SwigType_isfunction(t)) {
		    SwigType *decl = SwigType_pop_function(t);
		    if (SwigType_ispointer(t)) {
		      String *nname = NewStringf("*%s",fixname);
		      if ((yyvsp[-6].intvalue)) {
			Swig_name_rename_add(Namespaceprefix, nname,decl,kws,(yyvsp[-2].decl).parms);
		      } else {
			Swig_name_namewarn_add(Namespaceprefix,nname,decl,kws);
		      }
		      Delete(nname);
		    } else {
		      if ((yyvsp[-6].intvalue)) {
			Swig_name_rename_add(Namespaceprefix,(fixname),decl,kws,(yyvsp[-2].decl).parms);
		      } else {
			Swig_name_namewarn_add(Namespaceprefix,(fixname),decl,kws);
		      }
		    }
		    Delete(decl);
		  } else if (SwigType_ispointer(t)) {
		    String *nname = NewStringf("*%s",fixname);
		    if ((yyvsp[-6].intvalue)) {
		      Swig_name_rename_add(Namespaceprefix,(nname),0,kws,(yyvsp[-2].decl).parms);
		    } else {
		      Swig_name_namewarn_add(Namespaceprefix,(nname),0,kws);
		    }
		    Delete(nname);
		  }
		} else {
		  if ((yyvsp[-6].intvalue)) {
		    Swig_name_rename_add(Namespaceprefix,(fixname),0,kws,(yyvsp[-2].decl).parms);
		  } else {
		    Swig_name_namewarn_add(Namespaceprefix,(fixname),0,kws);
		  }
		}
                (yyval.node) = 0;
		scanner_clear_rename();
              }
#line 7529 "CParse/parser.c"
    break;

  case 77: /* rename_directive: rename_namewarn LPAREN kwargs RPAREN string SEMI  */
#line 3730 "CParse/parser.y"
                                                                 {
		if ((yyvsp[-5].intvalue)) {
		  Swig_name_rename_add(Namespaceprefix,(yyvsp[-1].str),0,(yyvsp[-3].node),0);
		} else {
		  Swig_name_namewarn_add(Namespaceprefix,(yyvsp[-1].str),0,(yyvsp[-3].node));
		}
		(yyval.node) = 0;
		scanner_clear_rename();
              }
#line 7543 "CParse/parser.c"
    break;

  case 78: /* rename_namewarn: RENAME  */
#line 3741 "CParse/parser.y"
                         {
		    (yyval.intvalue) = 1;
                }
#line 7551 "CParse/parser.c"
    break;

  case 79: /* rename_namewarn: NAMEWARN  */
#line 3744 "CParse/parser.y"
                           {
                    (yyval.intvalue) = 0;
                }
#line 7559 "CParse/parser.c"
    break;

  case 80: /* feature_directive: FEATURE LPAREN idstring featattr RPAREN declarator cpp_const stringbracesemi  */
#line 3771 "CParse/parser.y"
                                                                                                 {
                    String *val = (yyvsp[0].str) ? NewString((yyvsp[0].str)) : NewString("1");
                    new_feature((yyvsp[-5].id), val, (yyvsp[-4].node), (yyvsp[-2].decl).id, (yyvsp[-2].decl).type, (yyvsp[-2].decl).parms, (yyvsp[-1].dtype).qualifier);
                    (yyval.node) = 0;
                    scanner_clear_rename();
                  }
#line 7570 "CParse/parser.c"
    break;

  case 81: /* feature_directive: FEATURE LPAREN idstring COMMA stringnum featattr RPAREN declarator cpp_const SEMI  */
#line 3777 "CParse/parser.y"
                                                                                                      {
                    String *val = Len((yyvsp[-5].str)) ? (yyvsp[-5].str) : 0;
                    new_feature((yyvsp[-7].id), val, (yyvsp[-4].node), (yyvsp[-2].decl).id, (yyvsp[-2].decl).type, (yyvsp[-2].decl).parms, (yyvsp[-1].dtype).qualifier);
                    (yyval.node) = 0;
                    scanner_clear_rename();
                  }
#line 7581 "CParse/parser.c"
    break;

  case 82: /* feature_directive: FEATURE LPAREN idstring featattr RPAREN stringbracesemi  */
#line 3785 "CParse/parser.y"
                                                                            {
                    String *val = (yyvsp[0].str) ? NewString((yyvsp[0].str)) : NewString("1");
                    new_feature((yyvsp[-3].id), val, (yyvsp[-2].node), 0, 0, 0, 0);
                    (yyval.node) = 0;
                    scanner_clear_rename();
                  }
#line 7592 "CParse/parser.c"
    break;

  case 83: /* feature_directive: FEATURE LPAREN idstring COMMA stringnum featattr RPAREN SEMI  */
#line 3791 "CParse/parser.y"
                                                                                 {
                    String *val = Len((yyvsp[-3].str)) ? (yyvsp[-3].str) : 0;
                    new_feature((yyvsp[-5].id), val, (yyvsp[-2].node), 0, 0, 0, 0);
                    (yyval.node) = 0;
                    scanner_clear_rename();
                  }
#line 7603 "CParse/parser.c"
    break;

  case 85: /* stringbracesemi: SEMI  */
#line 3800 "CParse/parser.y"
                       { (yyval.str) = 0; }
#line 7609 "CParse/parser.c"
    break;

  case 86: /* stringbracesemi: PARMS LPAREN parms RPAREN SEMI  */
#line 3801 "CParse/parser.y"
                                                 { (yyval.str) = (yyvsp[-2].pl); }
#line 7615 "CParse/parser.c"
    break;

  case 87: /* featattr: COMMA idstring EQUAL stringnum featattr  */
#line 3804 "CParse/parser.y"
                                                              {
		  (yyval.node) = NewHash();
		  Setattr((yyval.node),"name",(yyvsp[-3].id));
		  Setattr((yyval.node),"value",(yyvsp[-1].str));
		  if ((yyvsp[0].node)) set_nextSibling((yyval.node), (yyvsp[0].node));
		}
#line 7626 "CParse/parser.c"
    break;

  case 88: /* featattr: %empty  */
#line 3810 "CParse/parser.y"
                         {
		  (yyval.node) = 0;
		}
#line 7634 "CParse/parser.c"
    break;

  case 89: /* varargs_directive: VARARGS LPAREN varargs_parms RPAREN declarator cpp_const SEMI  */
#line 3817 "CParse/parser.y"
                                                                                  {
                 Parm *val;
		 String *name;
		 SwigType *t;
		 if (Namespaceprefix) name = NewStringf("%s::%s", Namespaceprefix, (yyvsp[-2].decl).id);
		 else name = NewString((yyvsp[-2].decl).id);
		 val = (yyvsp[-4].pl);
		 if ((yyvsp[-2].decl).parms) {
		   Setmeta(val,"parms",(yyvsp[-2].decl).parms);
		 }
		 t = (yyvsp[-2].decl).type;
		 if (!Len(t)) t = 0;
		 if (t) {
		   if ((yyvsp[-1].dtype).qualifier) SwigType_push(t,(yyvsp[-1].dtype).qualifier);
		   if (SwigType_isfunction(t)) {
		     SwigType *decl = SwigType_pop_function(t);
		     if (SwigType_ispointer(t)) {
		       String *nname = NewStringf("*%s",name);
		       Swig_feature_set(Swig_cparse_features(), nname, decl, "feature:varargs", val, 0);
		       Delete(nname);
		     } else {
		       Swig_feature_set(Swig_cparse_features(), name, decl, "feature:varargs", val, 0);
		     }
		     Delete(decl);
		   } else if (SwigType_ispointer(t)) {
		     String *nname = NewStringf("*%s",name);
		     Swig_feature_set(Swig_cparse_features(),nname,0,"feature:varargs",val, 0);
		     Delete(nname);
		   }
		 } else {
		   Swig_feature_set(Swig_cparse_features(),name,0,"feature:varargs",val, 0);
		 }
		 Delete(name);
		 (yyval.node) = 0;
              }
#line 7674 "CParse/parser.c"
    break;

  case 91: /* varargs_parms: NUM_INT COMMA parm  */
#line 3854 "CParse/parser.y"
                                     { 
		  int i;
		  int n;
		  Parm *p;
		  n = atoi(Char((yyvsp[-2].dtype).val));
		  if (n <= 0) {
		    Swig_error(cparse_file, cparse_line,"Argument count in %%varargs must be positive.\n");
		    (yyval.pl) = 0;
		  } else {
		    String *name = Getattr((yyvsp[0].p), "name");
		    (yyval.pl) = Copy((yyvsp[0].p));
		    if (name)
		      Setattr((yyval.pl), "name", NewStringf("%s%d", name, n));
		    for (i = 1; i < n; i++) {
		      p = Copy((yyvsp[0].p));
		      name = Getattr(p, "name");
		      if (name)
		        Setattr(p, "name", NewStringf("%s%d", name, n-i));
		      set_nextSibling(p,(yyval.pl));
		      Delete((yyval.pl));
		      (yyval.pl) = p;
		    }
		  }
                }
#line 7703 "CParse/parser.c"
    break;

  case 92: /* typemap_directive: TYPEMAP LPAREN typemap_type RPAREN tm_list stringbrace  */
#line 3888 "CParse/parser.y"
                                                                            {
		   (yyval.node) = 0;
		   if ((yyvsp[-3].tmap).method) {
		     String *code = 0;
		     (yyval.node) = new_node("typemap");
		     Setattr((yyval.node),"method",(yyvsp[-3].tmap).method);
		     if ((yyvsp[-3].tmap).kwargs) {
		       ParmList *kw = (yyvsp[-3].tmap).kwargs;
                       code = remove_block(kw, (yyvsp[0].str));
		       Setattr((yyval.node),"kwargs", (yyvsp[-3].tmap).kwargs);
		     }
		     code = code ? code : NewString((yyvsp[0].str));
		     Setattr((yyval.node),"code", code);
		     Delete(code);
		     appendChild((yyval.node),(yyvsp[-1].p));
		     Delete((yyvsp[-3].tmap).kwargs);
		     Delete((yyvsp[-3].tmap).method);
		   }
	       }
#line 7727 "CParse/parser.c"
    break;

  case 93: /* typemap_directive: TYPEMAP LPAREN typemap_type RPAREN tm_list SEMI  */
#line 3907 "CParse/parser.y"
                                                                 {
		 (yyval.node) = 0;
		 if ((yyvsp[-3].tmap).method) {
		   (yyval.node) = new_node("typemap");
		   Setattr((yyval.node),"method",(yyvsp[-3].tmap).method);
		   appendChild((yyval.node),(yyvsp[-1].p));
		   Delete((yyvsp[-3].tmap).method);
		 }
		 Delete((yyvsp[-3].tmap).kwargs);
	       }
#line 7742 "CParse/parser.c"
    break;

  case 94: /* typemap_directive: TYPEMAP LPAREN typemap_type RPAREN tm_list EQUAL typemap_parm SEMI  */
#line 3917 "CParse/parser.y"
                                                                                    {
		   (yyval.node) = 0;
		   if ((yyvsp[-5].tmap).method) {
		     (yyval.node) = new_node("typemapcopy");
		     Setattr((yyval.node),"method",(yyvsp[-5].tmap).method);
		     Setattr((yyval.node),"pattern", Getattr((yyvsp[-1].p),"pattern"));
		     appendChild((yyval.node),(yyvsp[-3].p));
		     Delete((yyvsp[-5].tmap).method);
		   }
		   Delete((yyvsp[-5].tmap).kwargs);
	       }
#line 7758 "CParse/parser.c"
    break;

  case 95: /* typemap_type: kwargs  */
#line 3932 "CParse/parser.y"
                        {
		 String *name = Getattr((yyvsp[0].node), "name");
		 Hash *p = nextSibling((yyvsp[0].node));
		 (yyval.tmap).method = name;
		 (yyval.tmap).kwargs = p;
		 if (Getattr((yyvsp[0].node), "value")) {
		   Swig_error(cparse_file, cparse_line,
			      "%%typemap method shouldn't have a value specified.\n");
		 }
		 while (p) {
		   if (!Getattr(p, "value")) {
		     Swig_error(cparse_file, cparse_line,
				"%%typemap attribute '%s' is missing its value.  If this is specifying the target language, that's no longer supported: use #ifdef SWIG<LANG> instead.\n",
				Getattr(p, "name"));
		     /* Set to empty value to avoid segfaults later. */
		     Setattr(p, "value", NewStringEmpty());
		   }
		   p = nextSibling(p);
		 }
                }
#line 7783 "CParse/parser.c"
    break;

  case 96: /* tm_list: tm_list_builder  */
#line 3954 "CParse/parser.y"
                                 {
		 (yyval.p) = (yyvsp[0].pbuilder).parms;
	       }
#line 7791 "CParse/parser.c"
    break;

  case 97: /* tm_list_builder: typemap_parm  */
#line 3959 "CParse/parser.y"
                              {
                 (yyval.pbuilder).parms = (yyval.pbuilder).last = (yyvsp[0].p);
	       }
#line 7799 "CParse/parser.c"
    break;

  case 98: /* tm_list_builder: tm_list_builder COMMA typemap_parm  */
#line 3962 "CParse/parser.y"
                                                        {
		 // Build a linked list in the order specified, but avoiding
		 // a right recursion rule because "Right recursion uses up
		 // space on the Bison stack in proportion to the number of
		 // elements in the sequence".
		 set_nextSibling((yyvsp[-2].pbuilder).last, (yyvsp[0].p));
		 (yyval.pbuilder).parms = (yyvsp[-2].pbuilder).parms;
		 (yyval.pbuilder).last = (yyvsp[0].p);
	       }
#line 7813 "CParse/parser.c"
    break;

  case 99: /* typemap_parm: type plain_declarator  */
#line 3973 "CParse/parser.y"
                                       {
                  Parm *parm;
		  SwigType_push((yyvsp[-1].type),(yyvsp[0].decl).type);
		  (yyval.p) = new_node("typemapitem");
		  parm = NewParmWithoutFileLineInfo((yyvsp[-1].type),(yyvsp[0].decl).id);
		  Setattr((yyval.p),"pattern",parm);
		  Setattr((yyval.p),"parms", (yyvsp[0].decl).parms);
		  Delete(parm);
		  /*		  $$ = NewParmWithoutFileLineInfo($type,$plain_declarator.id);
				  Setattr($$,"parms",$plain_declarator.parms); */
                }
#line 7829 "CParse/parser.c"
    break;

  case 100: /* typemap_parm: LPAREN parms RPAREN  */
#line 3984 "CParse/parser.y"
                                     {
                  (yyval.p) = new_node("typemapitem");
		  Setattr((yyval.p),"pattern",(yyvsp[-1].pl));
		  /*		  Setattr($$,"multitype",$parms); */
               }
#line 7839 "CParse/parser.c"
    break;

  case 101: /* typemap_parm: LPAREN parms RPAREN LPAREN parms RPAREN  */
#line 3989 "CParse/parser.y"
                                                                      {
		 (yyval.p) = new_node("typemapitem");
		 Setattr((yyval.p),"pattern", (yyvsp[-4].pl));
		 /*                 Setattr($$,"multitype",$in); */
		 Setattr((yyval.p),"parms",(yyvsp[-1].pl));
               }
#line 7850 "CParse/parser.c"
    break;

  case 102: /* types_directive: TYPES LPAREN parms RPAREN stringbracesemi  */
#line 4002 "CParse/parser.y"
                                                            {
                   (yyval.node) = new_node("types");
		   Setattr((yyval.node),"parms",(yyvsp[-2].pl));
                   if ((yyvsp[0].str))
		     Setattr((yyval.node),"convcode",NewString((yyvsp[0].str)));
               }
#line 7861 "CParse/parser.c"
    break;

  case 103: /* template_directive: SWIGTEMPLATE LPAREN idstringopt RPAREN idcolonnt LESSTHAN valparms GREATERTHAN SEMI  */
#line 4014 "CParse/parser.y"
                                                                                                        {
                  Parm *p;
		  Node *n = 0;
		  Node *outer_class = currentOuterClass;
		  Symtab *tscope = 0;
		  String *symname = (yyvsp[-6].id) ? NewString((yyvsp[-6].id)) : 0;
		  int errored_flag = 0;
		  String *idcolonnt;

		  (yyval.node) = 0;

		  tscope = Swig_symbol_current();          /* Get the current scope */

		  /* If the class name is qualified, we need to create or lookup namespace entries */
		  idcolonnt = resolve_create_node_scope((yyvsp[-4].str), 0, &errored_flag);

		  if (!errored_flag) {
		    if (nscope_inner && Strcmp(nodeType(nscope_inner), "class") == 0)
		      outer_class = nscope_inner;

		    /*
		      We use the new namespace entry 'nscope' only to
		      emit the template node. The template parameters are
		      resolved in the current 'tscope'.

		      This is closer to the C++ (typedef) behavior.
		    */
		    n = Swig_cparse_template_locate(idcolonnt, (yyvsp[-2].p), symname, tscope);
		  }

		  /* Patch the argument types to respect namespaces */
		  p = (yyvsp[-2].p);
		  while (p) {
		    SwigType *value = Getattr(p,"value");
		    if (!value) {
		      SwigType *ty = Getattr(p,"type");
		      if (ty) {
			SwigType *rty = 0;
			int reduce = template_reduce;
			if (reduce || !SwigType_ispointer(ty)) {
			  rty = Swig_symbol_typedef_reduce(ty,tscope);
			  if (!reduce) reduce = SwigType_ispointer(rty);
			}
			ty = reduce ? Swig_symbol_type_qualify(rty,tscope) : Swig_symbol_type_qualify(ty,tscope);
			Setattr(p,"type",ty);
			Delete(ty);
			Delete(rty);
		      }
		    } else {
		      value = Swig_symbol_type_qualify(value,tscope);
		      Setattr(p,"value",value);
		      Delete(value);
		    }

		    p = nextSibling(p);
		  }

		  /* Look for the template */
		  {
                    Node *nn = n;
                    Node *linklistend = 0;
                    Node *linkliststart = 0;
                    while (nn) {
                      Node *templnode = 0;
                      if (GetFlag(nn, "instantiate")) {
			Delattr(nn, "instantiate");
			{
			  int nnisclass = (Strcmp(Getattr(nn, "templatetype"), "class") == 0); /* class template not a classforward nor function template */
			  Parm *tparms = Getattr(nn, "templateparms");
			  int specialized = !tparms; /* fully specialized (an explicit specialization) */
			  String *tname = Copy(idcolonnt);
			  Node *primary_template = Swig_symbol_clookup(tname, 0);

			  /* Expand the template */
			  ParmList *temparms = Swig_cparse_template_parms_expand((yyvsp[-2].p), primary_template, nn);

                          templnode = copy_node(nn);
			  update_nested_classes(templnode); /* update classes nested within template */
                          /* We need to set the node name based on name used to instantiate */
                          Setattr(templnode,"name",tname);
			  Delete(tname);
                          if (!specialized) {
                            Delattr(templnode,"sym:typename");
                          } else {
                            Setattr(templnode,"sym:typename","1");
                          }
			  /* for now, nested %template is allowed only in the same scope as the template declaration */
                          if (symname && !(nnisclass && ((outer_class && (outer_class != Getattr(nn, "nested:outer")))
			    ||(extendmode && current_class && (current_class != Getattr(nn, "nested:outer")))))) {
			    /*
			       Comment this out for 1.3.28. We need to
			       re-enable it later but first we need to
			       move %ignore from using %rename to use
			       %feature(ignore).

			       String *symname = Swig_name_make(templnode, 0, symname, 0, 0);
			    */
                            Swig_cparse_template_expand(templnode, symname, temparms, tscope);
                            Setattr(templnode, "sym:name", symname);
                          } else {
                            static int cnt = 0;
                            String *nname = NewStringf("__dummy_%d__", cnt++);
                            Swig_cparse_template_expand(templnode,nname,temparms,tscope);
                            Setattr(templnode,"sym:name",nname);
                            SetFlag(templnode,"hidden");
			    Delete(nname);
                            Setattr(templnode,"feature:onlychildren", "typemap,typemapitem,typemapcopy,typedef,types,fragment,apply");
			    if (symname) {
			      Swig_warning(WARN_PARSE_NESTED_TEMPLATE, cparse_file, cparse_line, "Named nested template instantiations not supported. Processing as if no name was given to %%template().\n");
			    }
                          }
                          Delattr(templnode,"templatetype");
                          Setattr(templnode,"template",nn);
                          Setfile(templnode,cparse_file);
                          Setline(templnode,cparse_line);
                          Delete(temparms);
			  if (outer_class && nnisclass) {
			    SetFlag(templnode, "nested");
			    Setattr(templnode, "nested:outer", outer_class);
			  }
                          add_symbols_copy(templnode);

                          /* Warning 332 (WARN_PARSE_TEMPLATE_TYPE_CONSTRAINT_UNDEF) for any C++20 type-constraint in the
                           * template whose concept-id SWIG could not resolve during earlier parsing is intentionally
                           * disabled below.  SWIG's template substitution machinery (templ.c) is name based: a
                           * templateparm's name is replaced throughout the body by the valparm's value/type regardless
                           * of whether the templateparm was classified as 'typename T' or as a non-type parm.  The
                           * 'constraint:unresolved' remap of 'Concept T' to 'typename T' therefore has no observable
                           * effect on the generated wrapper. The warning would just result in unnecessary warnings about
                           * any missing typedef info for NNTP parameters, that wouldn't make any difference to the generated
                           * code if addressed.
                           *
                          {
                            Parm *tp = Getattr(nn, "templateparms");
                            SWIG_WARN_NODE_BEGIN(templnode);
                            while (tp) {
                              if (GetFlag(tp, "constraint:unresolved")) {
                                Node *atom = Getattr(tp, "constraint");
                                String *concept_name = atom ? Getattr(atom, "type") : 0;
                                concept_name = concept_name ? Copy(concept_name) : NewString("<unknown>");
                                Swig_warning(WARN_PARSE_TEMPLATE_TYPE_CONSTRAINT_UNDEF, cparse_file, cparse_line,
                                             "In instantiation of template '%s' with name '%s',\n",
                                             Swig_name_str(templnode), Getattr(templnode, "sym:name"));
                                Swig_warning(WARN_PARSE_TEMPLATE_TYPE_CONSTRAINT_UNDEF, Getfile(nn), Getline(nn),
                                             "nothing known about type-constraint '%s' - treated as 'typename'.\n",
                                             SwigType_str(concept_name, 0));
                                Delete(concept_name);
                              }
                              tp = nextSibling(tp);
                            }
                            SWIG_WARN_NODE_END(templnode);
                          }
                          */

			  if (Equal(nodeType(templnode), "classforward") && !(GetFlag(templnode, "feature:ignore") || GetFlag(templnode, "hidden"))) {
			    SWIG_WARN_NODE_BEGIN(templnode);
			    /* A full template class definition is required in order to wrap a template class as a proxy class so this %template is ineffective. */
			    if (GetFlag(templnode, "nested:forward"))
			      Swig_warning(WARN_PARSE_TEMPLATE_NESTED, cparse_file, cparse_line, "Unsupported template nested class '%s' cannot be used to instantiate a full template class with name '%s'.\n", Swig_name_decl(templnode), Getattr(templnode, "sym:name"));
			    else
			      Swig_warning(WARN_PARSE_TEMPLATE_FORWARD, cparse_file, cparse_line, "Template forward class '%s' cannot be used to instantiate a full template class with name '%s'.\n", Swig_name_decl(templnode), Getattr(templnode, "sym:name"));
			    SWIG_WARN_NODE_END(templnode);
			  } else if (GetFlag(templnode, "nested:ignore") && !GetFlag(templnode, "hidden")) {
			    /* A nested template class kept only as an ignored class (the target language does not
			       support nested classes) cannot be instantiated as a wrappable proxy class. */
			    SWIG_WARN_NODE_BEGIN(templnode);
			    Swig_warning(WARN_PARSE_TEMPLATE_NESTED, cparse_file, cparse_line, "Unsupported template nested class '%s' cannot be used to instantiate a full template class with name '%s'.\n", Swig_name_decl(templnode), symname);
			    SWIG_WARN_NODE_END(templnode);
			  }

                          if (Strcmp(nodeType(templnode),"class") == 0) {

                            /* Identify pure abstract methods */
                            Setattr(templnode,"abstracts", pure_abstracts(firstChild(templnode)));

                            /* Set up inheritance in symbol table */
                            {
                              Symtab  *csyms;
                              List *baselist = Getattr(templnode,"baselist");
                              csyms = Swig_symbol_current();
                              Swig_symbol_setscope(Getattr(templnode,"symtab"));
                              if (baselist) {
                                List *bases = Swig_make_inherit_list(Getattr(templnode,"name"),baselist, Namespaceprefix);
                                if (bases) {
                                  Iterator s;
                                  for (s = First(bases); s.item; s = Next(s)) {
                                    Symtab *st = Getattr(s.item,"symtab");
                                    if (st) {
				      Setfile(st,Getfile(s.item));
				      Setline(st,Getline(s.item));
                                      Swig_symbol_inherit(st);
                                    }
                                  }
				  Delete(bases);
                                }
                              }
                              Swig_symbol_setscope(csyms);
                            }

                            /* Merge in %extend methods for this class.
			       This only merges methods within %extend for a template specialized class such as
			         template<typename T> class K {}; %extend K<int> { ... }
			       The copy_node() call above has already added in the generic %extend methods such as
			         template<typename T> class K {}; %extend K { ... } */

			    /* !!! This may be broken.  We may have to add the
			       %extend methods at the beginning of the class */
                            {
                              String *stmp = 0;
                              String *clsname;
                              Node *am;
                              if (Namespaceprefix) {
                                clsname = stmp = NewStringf("%s::%s", Namespaceprefix, Getattr(templnode,"name"));
                              } else {
                                clsname = Getattr(templnode,"name");
                              }
                              am = Getattr(Swig_extend_hash(),clsname);
                              if (am) {
                                Symtab *st = Swig_symbol_current();
                                Swig_symbol_setscope(Getattr(templnode,"symtab"));
                                /*			    Printf(stdout,"%s: %s %p %p\n", Getattr(templnode,"name"), clsname, Swig_symbol_current(), Getattr(templnode,"symtab")); */
                                Swig_extend_merge(templnode,am);
                                Swig_symbol_setscope(st);
				Swig_extend_append_previous(templnode,am);
                                Delattr(Swig_extend_hash(),clsname);
                              }
			      if (stmp) Delete(stmp);
                            }

                            /* Add to classes hash */
			    if (!classes)
			      classes = NewHash();

			    if (Namespaceprefix) {
			      String *temp = NewStringf("%s::%s", Namespaceprefix, Getattr(templnode,"name"));
			      Setattr(classes,temp,templnode);
			      Delete(temp);
			    } else {
			      String *qs = Swig_symbol_qualifiedscopename(templnode);
			      Setattr(classes, qs,templnode);
			      Delete(qs);
			    }
                          }
                        }

                        /* all the overloaded function templates are added into a linked list */
                        if (!linkliststart)
                          linkliststart = templnode;
                        if (nscope_inner) {
                          /* non-global namespace */
                          if (templnode) {
                            appendChild(nscope_inner,templnode);
			    Delete(templnode);
                            if (nscope) (yyval.node) = nscope;
                          }
                        } else {
                          /* global namespace */
                          if (!linklistend) {
                            (yyval.node) = templnode;
                          } else {
                            set_nextSibling(linklistend,templnode);
			    Delete(templnode);
                          }
                          linklistend = templnode;
                        }
                      }
                      nn = Getattr(nn,"sym:nextSibling"); /* repeat for overloaded function templates. If a class template there will never be a sibling. */
                    }
                    update_defaultargs(linkliststart);
                    update_abstracts(linkliststart);
		  }
	          Swig_symbol_setscope(tscope);
		  Delete(Namespaceprefix);
		  Namespaceprefix = Swig_symbol_qualifiedscopename(0);
		  Delete(symname);
                }
#line 8142 "CParse/parser.c"
    break;

  case 104: /* warn_directive: WARN string  */
#line 4296 "CParse/parser.y"
                             {
		  Swig_warning(0,cparse_file, cparse_line,"%s\n", (yyvsp[0].str));
		  (yyval.node) = 0;
               }
#line 8151 "CParse/parser.c"
    break;

  case 105: /* c_declaration: c_decl  */
#line 4306 "CParse/parser.y"
                         {
                    (yyval.node) = (yyvsp[0].node); 
                    if ((yyval.node)) {
   		      add_symbols((yyval.node));
                      default_arguments((yyval.node));
   	            }
                }
#line 8163 "CParse/parser.c"
    break;

  case 109: /* $@3: %empty  */
#line 4319 "CParse/parser.y"
                                       {
		  if (Strcmp((yyvsp[-1].str),"C") == 0) {
		    cparse_externc = 1;
		  }
		}
#line 8173 "CParse/parser.c"
    break;

  case 110: /* c_declaration: EXTERN string LBRACE $@3 interface RBRACE  */
#line 4323 "CParse/parser.y"
                                   {
		  cparse_externc = 0;
		  if (Strcmp((yyvsp[-4].str),"C") == 0) {
		    Node *n = firstChild((yyvsp[-1].node));
		    (yyval.node) = new_node("extern");
		    Setattr((yyval.node),"name",(yyvsp[-4].str));
		    appendChild((yyval.node),n);
		    while (n) {
		      String *s = Getattr(n, "storage");
		      if (s) {
			if (Strstr(s, "thread_local")) {
			  Insert(s,0,"externc ");
			} else if (Strncmp(s, "static", 6) == 0) {
			  /* swig4ada: a declaration which is 'static' keeps its storage: it has no symbol, which 'extern "C"' does
			     not change, and a constant of it keeps its value ('static constexpr size_t AI_MAXLEN = 1024;', of
			     Assimp, was taken for a variable of the library). */
			} else if (!Equal(s, "typedef")) {
			  Setattr(n,"storage","externc");
			}
		      } else {
			Setattr(n,"storage","externc");
		      }
		      n = nextSibling(n);
		    }
		  } else {
		    if (!Equal((yyvsp[-4].str),"C++")) {
		      Swig_warning(WARN_PARSE_UNDEFINED_EXTERN,cparse_file, cparse_line,"Unrecognized extern type \"%s\".\n", (yyvsp[-4].str));
		    }
		    (yyval.node) = new_node("extern");
		    Setattr((yyval.node),"name",(yyvsp[-4].str));
		    appendChild((yyval.node),firstChild((yyvsp[-1].node)));
		  }
                }
#line 8211 "CParse/parser.c"
    break;

  case 111: /* c_declaration: cpp_lambda_decl  */
#line 4356 "CParse/parser.y"
                                  {
		  (yyval.node) = (yyvsp[0].node);
		  SWIG_WARN_NODE_BEGIN((yyval.node));
		  Swig_warning(WARN_CPP11_LAMBDA, cparse_file, cparse_line, "Lambda expressions and closures are not fully supported yet.\n");
		  SWIG_WARN_NODE_END((yyval.node));
		}
#line 8222 "CParse/parser.c"
    break;

  case 112: /* c_declaration: USING idcolon EQUAL type plain_declarator SEMI  */
#line 4362 "CParse/parser.y"
                                                                 {
		  /* Convert using statement to a typedef statement */
		  (yyval.node) = new_node("cdecl");
		  Setattr((yyval.node),"type",(yyvsp[-2].type));
		  Setattr((yyval.node),"storage","typedef");
		  Setattr((yyval.node),"name",(yyvsp[-4].str));
		  /* swig4ada: an alias of a function type ('using Callback = void (const Reset&);') keeps its parameters,
		     as a typedef of one does ('typedef void Callback (const Reset&);'). 'plain_declarator' takes the
		     function off the declarator, which is right for a parameter, and the alias was one of 'void'. */
		  if ((yyvsp[-1].decl).parms) {
		    SwigType_add_function((yyvsp[-1].decl).type, (yyvsp[-1].decl).parms);
		    Setattr((yyval.node),"kind","function");
		    Setattr((yyval.node),"parms",(yyvsp[-1].decl).parms);
		  }
		  Setattr((yyval.node),"decl",(yyvsp[-1].decl).type);
		  SetFlag((yyval.node),"typealias");
		  add_symbols((yyval.node));
		}
#line 8245 "CParse/parser.c"
    break;

  case 113: /* c_declaration: TEMPLATE LESSTHAN template_parms GREATERTHAN requires_clause_opt USING idcolon EQUAL type plain_declarator SEMI  */
#line 4380 "CParse/parser.y"
                                                                                                                                  {
		  /* Convert alias template to a "template" typedef statement */
		  (yyval.node) = new_node("template");
		  Setattr((yyval.node),"type",(yyvsp[-2].type));
		  Setattr((yyval.node),"storage","typedef");
		  Setattr((yyval.node),"name",(yyvsp[-4].str));
		  Setattr((yyval.node),"decl",(yyvsp[-1].decl).type);
		  Setattr((yyval.node),"templateparms",(yyvsp[-8].tparms));
		  Setattr((yyval.node),"templatetype","cdecl");
		  SetFlag((yyval.node),"aliastemplate");
		  if ((yyvsp[-6].node))
		    Setattr((yyval.node), "constraint", (yyvsp[-6].node));
		  add_symbols((yyval.node));
		}
#line 8264 "CParse/parser.c"
    break;

  case 115: /* c_decl: storage_class type declarator cpp_const initializer c_decl_tail  */
#line 4401 "CParse/parser.y"
                                                                          {
	      String *decl = (yyvsp[-3].decl).type;
              (yyval.node) = new_node("cdecl");
	      if ((yyvsp[-2].dtype).qualifier)
	        decl = add_qualifier_to_declarator((yyvsp[-3].decl).type, (yyvsp[-2].dtype).qualifier);
	      Setattr((yyval.node),"refqualifier",(yyvsp[-2].dtype).refqualifier);
	      Setattr((yyval.node),"type",(yyvsp[-4].type));
	      Setattr((yyval.node),"storage",(yyvsp[-5].str));
	      if (constexpr_after_type) {
		/* swig4ada: a 'constexpr' which followed the type (see the rule of 'rawtype'). */
		String *storage = (yyvsp[-5].str) ? NewStringf("%s constexpr", (yyvsp[-5].str)) : NewString("constexpr");
		Setattr((yyval.node),"storage",storage);
		Delete(storage);
		constexpr_after_type = 0;
	      }
	      Setattr((yyval.node),"name",(yyvsp[-3].decl).id);
	      Setattr((yyval.node),"decl",decl);
	      Setattr((yyval.node),"parms",(yyvsp[-3].decl).parms);
	      Setattr((yyval.node),"value",(yyvsp[-1].dtype).val);
	      if ((yyvsp[-1].dtype).stringval) Setattr((yyval.node), "stringval", (yyvsp[-1].dtype).stringval);
	      if ((yyvsp[-1].dtype).numval) Setattr((yyval.node), "numval", (yyvsp[-1].dtype).numval);
	      Setattr((yyval.node),"throws",(yyvsp[-2].dtype).throws);
	      Setattr((yyval.node),"throw",(yyvsp[-2].dtype).throwf);
	      Setattr((yyval.node),"noexcept",(yyvsp[-2].dtype).nexcept);
	      Setattr((yyval.node),"final",(yyvsp[-2].dtype).final);
              if ((yyvsp[-2].dtype).constraint_node)
                Setattr((yyval.node), "constraint", (yyvsp[-2].dtype).constraint_node);
	      if ((yyvsp[-1].dtype).val && (yyvsp[-1].dtype).type) {
		/* store initializer type as it might be different to the declared type */
		SwigType *valuetype = NewSwigType((yyvsp[-1].dtype).type);
		if (Len(valuetype) > 0) {
		  Setattr((yyval.node), "valuetype", valuetype);
		} else {
		  /* If we can't determine the initializer type use the declared type. */
		  Setattr((yyval.node), "valuetype", (yyvsp[-4].type));
		}
		Delete(valuetype);
	      }
	      if (!(yyvsp[0].node)) {
		if (Len(scanner_ccode)) {
		  String *code = Copy(scanner_ccode);
		  Setattr((yyval.node),"code",code);
		  Delete(code);
		}
	      } else {
		Node *n = (yyvsp[0].node);
		/* Inherit attributes */
		while (n) {
		  String *type = Copy((yyvsp[-4].type));
		  Setattr(n,"type",type);
		  Setattr(n,"storage",(yyvsp[-5].str));
		  n = nextSibling(n);
		  Delete(type);
		}
	      }
	      if ((yyvsp[-1].dtype).bitfield) {
		Setattr((yyval.node),"bitfield", (yyvsp[-1].dtype).bitfield);
	      }

	      if ((yyvsp[-3].decl).id) {
		/* Ignore all scoped declarations, could be 1. out of class function definition 2. friend function declaration 3. ... */
		String *p = Swig_scopename_prefix((yyvsp[-3].decl).id);
		if (p) {
		  /* This is a special case. If the scope name of the declaration exactly
		     matches that of the declaration, then we will allow it. Otherwise, delete. */
		  if ((Namespaceprefix && Strcmp(p, Namespaceprefix) == 0) ||
		      (Classprefix && Strcmp(p, Classprefix) == 0)) {
		    String *lstr = Swig_scopename_last((yyvsp[-3].decl).id);
		    Setattr((yyval.node), "name", lstr);
		    Delete(lstr);
		    set_nextSibling((yyval.node), (yyvsp[0].node));
		  } else {
		    Delete((yyval.node));
		    (yyval.node) = (yyvsp[0].node);
		  }
		  Delete(p);
		} else if (Strncmp((yyvsp[-3].decl).id, "::", 2) == 0) {
		  /* global scope declaration/definition ignored */
		  Delete((yyval.node));
		  (yyval.node) = (yyvsp[0].node);
		} else {
		  set_nextSibling((yyval.node), (yyvsp[0].node));
		}
	      } else {
		Swig_error(cparse_file, cparse_line, "Missing symbol name for global declaration\n");
		(yyval.node) = 0;
	      }

	      if ((yyvsp[-2].dtype).qualifier && (yyvsp[-5].str) && Strstr((yyvsp[-5].str), "static"))
		Swig_error(cparse_file, cparse_line, "Static function %s cannot have a qualifier.\n", Swig_name_decl((yyval.node)));
              /* C++20 abbreviated function template: any parm typed 'auto' becomes an invented type template parameter. */
              if ((yyval.node)) promote_abbreviated_template((yyval.node));
	      swig4ada_take_typedef_alignment((yyval.node), (yyvsp[-5].str));     /* swig4ada */
	      Delete((yyvsp[-5].str));
           }
#line 8364 "CParse/parser.c"
    break;

  case 116: /* c_decl: storage_class type declarator cpp_const EQUAL error SEMI  */
#line 4496 "CParse/parser.y"
                                                                      {
	      String *decl = (yyvsp[-4].decl).type;
	      (yyval.node) = new_node("cdecl");
	      if ((yyvsp[-3].dtype).qualifier)
	        decl = add_qualifier_to_declarator((yyvsp[-4].decl).type, (yyvsp[-3].dtype).qualifier);
	      Setattr((yyval.node), "refqualifier", (yyvsp[-3].dtype).refqualifier);
	      Setattr((yyval.node), "type", (yyvsp[-5].type));
	      Setattr((yyval.node), "storage", (yyvsp[-6].str));
	      Setattr((yyval.node), "name", (yyvsp[-4].decl).id);
	      Setattr((yyval.node), "decl", decl);
	      Setattr((yyval.node), "parms", (yyvsp[-4].decl).parms);

	      /* Set dummy value to avoid adding in code for handling missing value in later stages */
	      Setattr((yyval.node), "value", "*parse error*");
	      SetFlag((yyval.node), "valueignored");

	      Setattr((yyval.node), "throws", (yyvsp[-3].dtype).throws);
	      Setattr((yyval.node), "throw", (yyvsp[-3].dtype).throwf);
	      Setattr((yyval.node), "noexcept", (yyvsp[-3].dtype).nexcept);
	      Setattr((yyval.node), "final", (yyvsp[-3].dtype).final);

	      if ((yyvsp[-4].decl).id) {
		/* Ignore all scoped declarations, could be 1. out of class function definition 2. friend function declaration 3. ... */
		String *p = Swig_scopename_prefix((yyvsp[-4].decl).id);
		if (p) {
		  if ((Namespaceprefix && Strcmp(p, Namespaceprefix) == 0) ||
		      (Classprefix && Strcmp(p, Classprefix) == 0)) {
		    String *lstr = Swig_scopename_last((yyvsp[-4].decl).id);
		    Setattr((yyval.node), "name", lstr);
		    Delete(lstr);
		  } else {
		    Delete((yyval.node));
		    (yyval.node) = 0;
		  }
		  Delete(p);
		} else if (Strncmp((yyvsp[-4].decl).id, "::", 2) == 0) {
		  /* global scope declaration/definition ignored */
		  Delete((yyval.node));
		  (yyval.node) = 0;
		}
	      }

	      if ((yyvsp[-3].dtype).qualifier && (yyvsp[-6].str) && Strstr((yyvsp[-6].str), "static"))
		Swig_error(cparse_file, cparse_line, "Static function %s cannot have a qualifier.\n", Swig_name_decl((yyval.node)));
	      Delete((yyvsp[-6].str));
	   }
#line 8415 "CParse/parser.c"
    break;

  case 117: /* c_decl: storage_class idcolon AUTO declarator cpp_const ARROW cpp_alternate_rettype virt_specifier_seq_opt initializer c_decl_tail  */
#line 4547 "CParse/parser.y"
                                                                                                                                        {
              Node *atom;
              (yyval.node) = new_node("cdecl");
	      if ((yyvsp[-5].dtype).qualifier) SwigType_push((yyvsp[-6].decl).type, (yyvsp[-5].dtype).qualifier);
	      Setattr((yyval.node),"refqualifier",(yyvsp[-5].dtype).refqualifier);
	      Setattr((yyval.node),"type",(yyvsp[-3].type));
	      Setattr((yyval.node),"storage",(yyvsp[-9].str));
	      Setattr((yyval.node),"name",(yyvsp[-6].decl).id);
	      Setattr((yyval.node),"decl",(yyvsp[-6].decl).type);
	      Setattr((yyval.node),"parms",(yyvsp[-6].decl).parms);
	      Setattr((yyval.node),"throws",(yyvsp[-5].dtype).throws);
	      Setattr((yyval.node),"throw",(yyvsp[-5].dtype).throwf);
	      Setattr((yyval.node),"noexcept",(yyvsp[-5].dtype).nexcept);
	      Setattr((yyval.node),"final",(yyvsp[-5].dtype).final);
	      atom = Constraint_new_atom("concept-id");
	      Setattr(atom, "type", (yyvsp[-8].str));
	      Setattr((yyval.node), "constraint", atom);
	      if (!(yyvsp[0].node)) {
		if (Len(scanner_ccode)) {
		  String *code = Copy(scanner_ccode);
		  Setattr((yyval.node),"code",code);
		  Delete(code);
		}
	      } else {
		Node *n = (yyvsp[0].node);
		while (n) {
		  String *type = Copy((yyvsp[-3].type));
		  Setattr(n,"type",type);
		  Setattr(n,"storage",(yyvsp[-9].str));
		  n = nextSibling(n);
		  Delete(type);
		}
	      }

	      if ((yyvsp[-6].decl).id) {
		String *p = Swig_scopename_prefix((yyvsp[-6].decl).id);
		if (p) {
		  if ((Namespaceprefix && Strcmp(p, Namespaceprefix) == 0) ||
		      (Classprefix && Strcmp(p, Classprefix) == 0)) {
		    String *lstr = Swig_scopename_last((yyvsp[-6].decl).id);
		    Setattr((yyval.node),"name",lstr);
		    Delete(lstr);
		    set_nextSibling((yyval.node), (yyvsp[0].node));
		  } else {
		    Delete((yyval.node));
		    (yyval.node) = (yyvsp[0].node);
		  }
		  Delete(p);
		} else if (Strncmp((yyvsp[-6].decl).id, "::", 2) == 0) {
		  Delete((yyval.node));
		  (yyval.node) = (yyvsp[0].node);
		}
	      } else {
		set_nextSibling((yyval.node), (yyvsp[0].node));
	      }

	      if ((yyvsp[-5].dtype).qualifier && (yyvsp[-9].str) && Strstr((yyvsp[-9].str), "static"))
		Swig_error(cparse_file, cparse_line, "Static function %s cannot have a qualifier.\n", Swig_name_decl((yyval.node)));
              /* Promote any 'auto' / 'Concept auto' parm to an invented type template parameter. */
              if ((yyval.node)) promote_abbreviated_template((yyval.node));
	      Delete((yyvsp[-9].str));
           }
#line 8482 "CParse/parser.c"
    break;

  case 118: /* c_decl: storage_class AUTO declarator cpp_const ARROW cpp_alternate_rettype virt_specifier_seq_opt initializer c_decl_tail  */
#line 4611 "CParse/parser.y"
                                                                                                                                {
              (yyval.node) = new_node("cdecl");
	      if ((yyvsp[-5].dtype).qualifier) SwigType_push((yyvsp[-6].decl).type, (yyvsp[-5].dtype).qualifier);
	      Setattr((yyval.node),"refqualifier",(yyvsp[-5].dtype).refqualifier);
	      Setattr((yyval.node),"type",(yyvsp[-3].type));
	      Setattr((yyval.node),"storage",(yyvsp[-8].str));
	      Setattr((yyval.node),"name",(yyvsp[-6].decl).id);
	      Setattr((yyval.node),"decl",(yyvsp[-6].decl).type);
	      Setattr((yyval.node),"parms",(yyvsp[-6].decl).parms);
	      Setattr((yyval.node),"throws",(yyvsp[-5].dtype).throws);
	      Setattr((yyval.node),"throw",(yyvsp[-5].dtype).throwf);
	      Setattr((yyval.node),"noexcept",(yyvsp[-5].dtype).nexcept);
	      Setattr((yyval.node),"final",(yyvsp[-5].dtype).final);
	      if (!(yyvsp[0].node)) {
		if (Len(scanner_ccode)) {
		  String *code = Copy(scanner_ccode);
		  Setattr((yyval.node),"code",code);
		  Delete(code);
		}
	      } else {
		Node *n = (yyvsp[0].node);
		while (n) {
		  String *type = Copy((yyvsp[-3].type));
		  Setattr(n,"type",type);
		  Setattr(n,"storage",(yyvsp[-8].str));
		  n = nextSibling(n);
		  Delete(type);
		}
	      }

	      if ((yyvsp[-6].decl).id) {
		/* Ignore all scoped declarations, could be 1. out of class function definition 2. friend function declaration 3. ... */
		String *p = Swig_scopename_prefix((yyvsp[-6].decl).id);
		if (p) {
		  if ((Namespaceprefix && Strcmp(p, Namespaceprefix) == 0) ||
		      (Classprefix && Strcmp(p, Classprefix) == 0)) {
		    String *lstr = Swig_scopename_last((yyvsp[-6].decl).id);
		    Setattr((yyval.node),"name",lstr);
		    Delete(lstr);
		    set_nextSibling((yyval.node), (yyvsp[0].node));
		  } else {
		    Delete((yyval.node));
		    (yyval.node) = (yyvsp[0].node);
		  }
		  Delete(p);
		} else if (Strncmp((yyvsp[-6].decl).id, "::", 2) == 0) {
		  /* global scope declaration/definition ignored */
		  Delete((yyval.node));
		  (yyval.node) = (yyvsp[0].node);
		}
	      } else {
		set_nextSibling((yyval.node), (yyvsp[0].node));
	      }

	      if ((yyvsp[-5].dtype).qualifier && (yyvsp[-8].str) && Strstr((yyvsp[-8].str), "static"))
		Swig_error(cparse_file, cparse_line, "Static function %s cannot have a qualifier.\n", Swig_name_decl((yyval.node)));
              /* Promote any 'auto' / 'Concept auto' parm to an invented type template parameter. */
              if ((yyval.node)) promote_abbreviated_template((yyval.node));
	      Delete((yyvsp[-8].str));
           }
#line 8547 "CParse/parser.c"
    break;

  case 119: /* c_decl: storage_class AUTO declarator cpp_const LBRACE  */
#line 4678 "CParse/parser.y"
                                                            {
	      if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);

              (yyval.node) = new_node("cdecl");
	      if ((yyvsp[-1].dtype).qualifier) SwigType_push((yyvsp[-2].decl).type, (yyvsp[-1].dtype).qualifier);
	      Setattr((yyval.node), "refqualifier", (yyvsp[-1].dtype).refqualifier);
	      Setattr((yyval.node), "type", NewString("auto"));
	      Setattr((yyval.node), "storage", (yyvsp[-4].str));
	      Setattr((yyval.node), "name", (yyvsp[-2].decl).id);
	      Setattr((yyval.node), "decl", (yyvsp[-2].decl).type);
	      Setattr((yyval.node), "parms", (yyvsp[-2].decl).parms);
	      Setattr((yyval.node), "throws", (yyvsp[-1].dtype).throws);
	      Setattr((yyval.node), "throw", (yyvsp[-1].dtype).throwf);
	      Setattr((yyval.node), "noexcept", (yyvsp[-1].dtype).nexcept);
	      Setattr((yyval.node), "final", (yyvsp[-1].dtype).final);

	      if ((yyvsp[-2].decl).id) {
		/* Ignore all scoped declarations, could be 1. out of class function definition 2. friend function declaration 3. ... */
		String *p = Swig_scopename_prefix((yyvsp[-2].decl).id);
		if (p) {
		  if ((Namespaceprefix && Strcmp(p, Namespaceprefix) == 0) ||
		      (Classprefix && Strcmp(p, Classprefix) == 0)) {
		    String *lstr = Swig_scopename_last((yyvsp[-2].decl).id);
		    Setattr((yyval.node), "name", lstr);
		    Delete(lstr);
		  } else {
		    Delete((yyval.node));
		    (yyval.node) = 0;
		  }
		  Delete(p);
		} else if (Strncmp((yyvsp[-2].decl).id, "::", 2) == 0) {
		  /* global scope declaration/definition ignored */
		  Delete((yyval.node));
		  (yyval.node) = 0;
		}
	      }

	      if ((yyvsp[-1].dtype).qualifier && (yyvsp[-4].str) && Strstr((yyvsp[-4].str), "static"))
		Swig_error(cparse_file, cparse_line, "Static function %s cannot have a qualifier.\n", Swig_name_decl((yyval.node)));
	      Delete((yyvsp[-4].str));
	   }
#line 8593 "CParse/parser.c"
    break;

  case 120: /* c_decl: storage_class idcolon AUTO declarator cpp_const LBRACE  */
#line 4724 "CParse/parser.y"
                                                                    {
	      Node *atom;
	      if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);

              (yyval.node) = new_node("cdecl");
	      if ((yyvsp[-1].dtype).qualifier) SwigType_push((yyvsp[-2].decl).type, (yyvsp[-1].dtype).qualifier);
	      Setattr((yyval.node), "refqualifier", (yyvsp[-1].dtype).refqualifier);
	      Setattr((yyval.node), "type", NewString("auto"));
	      Setattr((yyval.node), "storage", (yyvsp[-5].str));
	      Setattr((yyval.node), "name", (yyvsp[-2].decl).id);
	      Setattr((yyval.node), "decl", (yyvsp[-2].decl).type);
	      Setattr((yyval.node), "parms", (yyvsp[-2].decl).parms);
	      Setattr((yyval.node), "throws", (yyvsp[-1].dtype).throws);
	      Setattr((yyval.node), "throw", (yyvsp[-1].dtype).throwf);
	      Setattr((yyval.node), "noexcept", (yyvsp[-1].dtype).nexcept);
	      Setattr((yyval.node), "final", (yyvsp[-1].dtype).final);
	      atom = Constraint_new_atom("concept-id");
	      Setattr(atom, "type", (yyvsp[-4].str));
	      Setattr((yyval.node), "constraint", atom);

	      if ((yyvsp[-2].decl).id) {
		String *p = Swig_scopename_prefix((yyvsp[-2].decl).id);
		if (p) {
		  if ((Namespaceprefix && Strcmp(p, Namespaceprefix) == 0) ||
		      (Classprefix && Strcmp(p, Classprefix) == 0)) {
		    String *lstr = Swig_scopename_last((yyvsp[-2].decl).id);
		    Setattr((yyval.node), "name", lstr);
		    Delete(lstr);
		  } else {
		    Delete((yyval.node));
		    (yyval.node) = 0;
		  }
		  Delete(p);
		} else if (Strncmp((yyvsp[-2].decl).id, "::", 2) == 0) {
		  Delete((yyval.node));
		  (yyval.node) = 0;
		}
	      }

	      if ((yyvsp[-1].dtype).qualifier && (yyvsp[-5].str) && Strstr((yyvsp[-5].str), "static"))
		Swig_error(cparse_file, cparse_line, "Static function %s cannot have a qualifier.\n", Swig_name_decl((yyval.node)));
	      Delete((yyvsp[-5].str));
	   }
#line 8641 "CParse/parser.c"
    break;

  case 121: /* c_decl: storage_class AUTO declarator cpp_const SEMI  */
#line 4771 "CParse/parser.y"
                                                          {
	      (yyval.node) = new_node("cdecl");
	      if ((yyvsp[-1].dtype).qualifier) SwigType_push((yyvsp[-2].decl).type, (yyvsp[-1].dtype).qualifier);
	      Setattr((yyval.node), "refqualifier", (yyvsp[-1].dtype).refqualifier);
	      Setattr((yyval.node), "type", NewString("auto"));
	      Setattr((yyval.node), "storage", (yyvsp[-4].str));
	      Setattr((yyval.node), "name", (yyvsp[-2].decl).id);
	      Setattr((yyval.node), "decl", (yyvsp[-2].decl).type);
	      Setattr((yyval.node), "parms", (yyvsp[-2].decl).parms);
	      Setattr((yyval.node), "throws", (yyvsp[-1].dtype).throws);
	      Setattr((yyval.node), "throw", (yyvsp[-1].dtype).throwf);
	      Setattr((yyval.node), "noexcept", (yyvsp[-1].dtype).nexcept);
	      Setattr((yyval.node), "final", (yyvsp[-1].dtype).final);

	      if ((yyvsp[-2].decl).id) {
		/* Ignore all scoped declarations, could be 1. out of class function definition 2. friend function declaration 3. ... */
		String *p = Swig_scopename_prefix((yyvsp[-2].decl).id);
		if (p) {
		  if ((Namespaceprefix && Strcmp(p, Namespaceprefix) == 0) ||
		      (Classprefix && Strcmp(p, Classprefix) == 0)) {
		    String *lstr = Swig_scopename_last((yyvsp[-2].decl).id);
		    Setattr((yyval.node), "name", lstr);
		    Delete(lstr);
		  } else {
		    Delete((yyval.node));
		    (yyval.node) = 0;
		  }
		  Delete(p);
		} else if (Strncmp((yyvsp[-2].decl).id, "::", 2) == 0) {
		  /* global scope declaration/definition ignored */
		  Delete((yyval.node));
		  (yyval.node) = 0;
		}
	      }

	      if ((yyvsp[-1].dtype).qualifier && (yyvsp[-4].str) && Strstr((yyvsp[-4].str), "static"))
		Swig_error(cparse_file, cparse_line, "Static function %s cannot have a qualifier.\n", Swig_name_decl((yyval.node)));
	      Delete((yyvsp[-4].str));
	   }
#line 8685 "CParse/parser.c"
    break;

  case 122: /* c_decl: storage_class idcolon AUTO declarator cpp_const SEMI  */
#line 4813 "CParse/parser.y"
                                                                  {
	      Node *atom;
	      (yyval.node) = new_node("cdecl");
	      if ((yyvsp[-1].dtype).qualifier) SwigType_push((yyvsp[-2].decl).type, (yyvsp[-1].dtype).qualifier);
	      Setattr((yyval.node), "refqualifier", (yyvsp[-1].dtype).refqualifier);
	      Setattr((yyval.node), "type", NewString("auto"));
	      Setattr((yyval.node), "storage", (yyvsp[-5].str));
	      Setattr((yyval.node), "name", (yyvsp[-2].decl).id);
	      Setattr((yyval.node), "decl", (yyvsp[-2].decl).type);
	      Setattr((yyval.node), "parms", (yyvsp[-2].decl).parms);
	      Setattr((yyval.node), "throws", (yyvsp[-1].dtype).throws);
	      Setattr((yyval.node), "throw", (yyvsp[-1].dtype).throwf);
	      Setattr((yyval.node), "noexcept", (yyvsp[-1].dtype).nexcept);
	      Setattr((yyval.node), "final", (yyvsp[-1].dtype).final);
	      atom = Constraint_new_atom("concept-id");
	      Setattr(atom, "type", (yyvsp[-4].str));
	      Setattr((yyval.node), "constraint", atom);

	      if ((yyvsp[-2].decl).id) {
		String *p = Swig_scopename_prefix((yyvsp[-2].decl).id);
		if (p) {
		  if ((Namespaceprefix && Strcmp(p, Namespaceprefix) == 0) ||
		      (Classprefix && Strcmp(p, Classprefix) == 0)) {
		    String *lstr = Swig_scopename_last((yyvsp[-2].decl).id);
		    Setattr((yyval.node), "name", lstr);
		    Delete(lstr);
		  } else {
		    Delete((yyval.node));
		    (yyval.node) = 0;
		  }
		  Delete(p);
		} else if (Strncmp((yyvsp[-2].decl).id, "::", 2) == 0) {
		  Delete((yyval.node));
		  (yyval.node) = 0;
		}
	      }

	      if ((yyvsp[-1].dtype).qualifier && (yyvsp[-5].str) && Strstr((yyvsp[-5].str), "static"))
		Swig_error(cparse_file, cparse_line, "Static function %s cannot have a qualifier.\n", Swig_name_decl((yyval.node)));
	      Delete((yyvsp[-5].str));
	   }
#line 8731 "CParse/parser.c"
    break;

  case 123: /* c_decl: storage_class AUTO idcolon EQUAL definetype SEMI  */
#line 4855 "CParse/parser.y"
                                                              {
	      SwigType *type = deduce_type(&(yyvsp[-1].dtype));
	      if (!type)
		type = NewString("auto");
	      (yyval.node) = new_node("cdecl");
	      Setattr((yyval.node), "type", type);
	      Setattr((yyval.node), "storage", (yyvsp[-5].str));
	      Setattr((yyval.node), "name", (yyvsp[-3].str));
	      Setattr((yyval.node), "decl", NewStringEmpty());
	      Setattr((yyval.node), "value", (yyvsp[-1].dtype).val);
	      if ((yyvsp[-1].dtype).stringval) Setattr((yyval.node), "stringval", (yyvsp[-1].dtype).stringval);
	      if ((yyvsp[-1].dtype).numval) Setattr((yyval.node), "numval", (yyvsp[-1].dtype).numval);
	      Setattr((yyval.node), "valuetype", type);
	      Delete((yyvsp[-5].str));
	      Delete(type);
	   }
#line 8752 "CParse/parser.c"
    break;

  case 124: /* c_decl: storage_class AUTO idcolon EQUAL error SEMI  */
#line 4872 "CParse/parser.y"
                                                         {
	      SwigType *type = NewString("auto");
	      (yyval.node) = new_node("cdecl");
	      Setattr((yyval.node), "type", type);
	      Setattr((yyval.node), "storage", (yyvsp[-5].str));
	      Setattr((yyval.node), "name", (yyvsp[-3].str));
	      Setattr((yyval.node), "decl", NewStringEmpty());
	      Setattr((yyval.node), "valuetype", type);
	      Delete((yyvsp[-5].str));
	      Delete(type);
	   }
#line 8768 "CParse/parser.c"
    break;

  case 125: /* c_decl_tail: SEMI  */
#line 4887 "CParse/parser.y"
                      { 
                   (yyval.node) = 0;
                   Clear(scanner_ccode); 
               }
#line 8777 "CParse/parser.c"
    break;

  case 126: /* $@4: %empty  */
#line 4891 "CParse/parser.y"
                       {
		 swig4ada_typedef_name++;     /* swig4ada: a further name of the declaration (see 'cparse_attribute'). */
	       }
#line 8785 "CParse/parser.c"
    break;

  case 127: /* c_decl_tail: COMMA $@4 declarator cpp_const initializer c_decl_tail  */
#line 4893 "CParse/parser.y"
                                                                  {
		 (yyval.node) = new_node("cdecl");
		 if ((yyvsp[-2].dtype).qualifier) SwigType_push((yyvsp[-3].decl).type,(yyvsp[-2].dtype).qualifier);
		 Setattr((yyval.node),"refqualifier",(yyvsp[-2].dtype).refqualifier);
		 Setattr((yyval.node),"name",(yyvsp[-3].decl).id);
		 Setattr((yyval.node),"decl",(yyvsp[-3].decl).type);
		 Setattr((yyval.node),"parms",(yyvsp[-3].decl).parms);
		 Setattr((yyval.node),"value",(yyvsp[-1].dtype).val);
		 if ((yyvsp[-1].dtype).stringval) Setattr((yyval.node), "stringval", (yyvsp[-1].dtype).stringval);
		 if ((yyvsp[-1].dtype).numval) Setattr((yyval.node), "numval", (yyvsp[-1].dtype).numval);
		 Setattr((yyval.node),"throws",(yyvsp[-2].dtype).throws);
		 Setattr((yyval.node),"throw",(yyvsp[-2].dtype).throwf);
		 Setattr((yyval.node),"noexcept",(yyvsp[-2].dtype).nexcept);
		 Setattr((yyval.node),"final",(yyvsp[-2].dtype).final);
		 if ((yyvsp[-1].dtype).bitfield) {
		   Setattr((yyval.node),"bitfield", (yyvsp[-1].dtype).bitfield);
		 }
		 if (!(yyvsp[0].node)) {
		   if (Len(scanner_ccode)) {
		     String *code = Copy(scanner_ccode);
		     Setattr((yyval.node),"code",code);
		     Delete(code);
		   }
		 } else {
		   set_nextSibling((yyval.node), (yyvsp[0].node));
		 }
	       }
#line 8817 "CParse/parser.c"
    break;

  case 128: /* c_decl_tail: LBRACE  */
#line 4920 "CParse/parser.y"
                        { 
                   if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
                   (yyval.node) = 0;
               }
#line 8826 "CParse/parser.c"
    break;

  case 129: /* c_decl_tail: error  */
#line 4924 "CParse/parser.y"
                       {
		   (yyval.node) = 0;
		   if (yychar == RPAREN) {
		       Swig_error(cparse_file, cparse_line, "Unexpected closing parenthesis (')').\n");
		   } else {
		       Swig_error(cparse_file, cparse_line, "Syntax error - possibly a missing semicolon (';').\n");
		   }
		   Exit(EXIT_FAILURE);
               }
#line 8840 "CParse/parser.c"
    break;

  case 131: /* initializer: COLON expr  */
#line 4936 "CParse/parser.y"
                           {
		(yyval.dtype) = default_dtype;
		(yyval.dtype).bitfield = (yyvsp[0].dtype).val;
	      }
#line 8849 "CParse/parser.c"
    break;

  case 135: /* cpp_alternate_rettype: c_enum_key idcolon  */
#line 4945 "CParse/parser.y"
                                   {
		(yyval.type) = (yyvsp[0].str);
		Insert((yyval.type), 0, "enum ");
	      }
#line 8858 "CParse/parser.c"
    break;

  case 136: /* cpp_alternate_rettype: idcolon  */
#line 4949 "CParse/parser.y"
                        { (yyval.type) = (yyvsp[0].str); }
#line 8864 "CParse/parser.c"
    break;

  case 137: /* cpp_alternate_rettype: idcolon AND  */
#line 4950 "CParse/parser.y"
                            {
                (yyval.type) = (yyvsp[-1].str);
                SwigType_add_reference((yyval.type));
              }
#line 8873 "CParse/parser.c"
    break;

  case 138: /* cpp_alternate_rettype: idcolon LAND  */
#line 4954 "CParse/parser.y"
                             {
                (yyval.type) = (yyvsp[-1].str);
                SwigType_add_rvalue_reference((yyval.type));
              }
#line 8882 "CParse/parser.c"
    break;

  case 139: /* cpp_alternate_rettype: CONST_QUAL idcolon AND  */
#line 4958 "CParse/parser.y"
                                       {
                (yyval.type) = (yyvsp[-1].str);
                SwigType_add_qualifier((yyval.type), "const");
                SwigType_add_reference((yyval.type));
              }
#line 8892 "CParse/parser.c"
    break;

  case 140: /* cpp_alternate_rettype: CONST_QUAL idcolon LAND  */
#line 4963 "CParse/parser.y"
                                        {
                (yyval.type) = (yyvsp[-1].str);
                SwigType_add_qualifier((yyval.type), "const");
                SwigType_add_rvalue_reference((yyval.type));
              }
#line 8902 "CParse/parser.c"
    break;

  case 142: /* cpp_lambda_decl: storage_class AUTO idcolon EQUAL lambda_introducer lambda_template requires_clause_opt LPAREN parms RPAREN cpp_const lambda_body lambda_tail  */
#line 4979 "CParse/parser.y"
                                                                                                                                                               {
		  (yyval.node) = new_node("lambda");
		  Setattr((yyval.node),"name",(yyvsp[-10].str));
		  Delete((yyvsp[-12].str));
		  add_symbols((yyval.node));
	        }
#line 8913 "CParse/parser.c"
    break;

  case 143: /* cpp_lambda_decl: storage_class AUTO idcolon EQUAL lambda_introducer lambda_template requires_clause_opt LPAREN parms RPAREN cpp_const ARROW type requires_clause_opt lambda_body lambda_tail  */
#line 4985 "CParse/parser.y"
                                                                                                                                                                                              {
		  (yyval.node) = new_node("lambda");
		  Setattr((yyval.node),"name",(yyvsp[-13].str));
		  Delete((yyvsp[-15].str));
		  add_symbols((yyval.node));
		}
#line 8924 "CParse/parser.c"
    break;

  case 144: /* cpp_lambda_decl: storage_class AUTO idcolon EQUAL lambda_introducer lambda_template requires_clause_opt lambda_body lambda_tail  */
#line 4991 "CParse/parser.y"
                                                                                                                                 {
		  (yyval.node) = new_node("lambda");
		  Setattr((yyval.node),"name",(yyvsp[-6].str));
		  Delete((yyvsp[-8].str));
		  add_symbols((yyval.node));
		}
#line 8935 "CParse/parser.c"
    break;

  case 145: /* lambda_introducer: LBRACKET  */
#line 4999 "CParse/parser.y"
                             {
		  if (skip_balanced('[',']') < 0) Exit(EXIT_FAILURE);
	        }
#line 8943 "CParse/parser.c"
    break;

  case 146: /* lambda_template: LESSTHAN  */
#line 5004 "CParse/parser.y"
                           {
		  if (skip_balanced('<','>') < 0) Exit(EXIT_FAILURE);
		}
#line 8951 "CParse/parser.c"
    break;

  case 148: /* lambda_body: LBRACE  */
#line 5010 "CParse/parser.y"
                     {
		  if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
		}
#line 8959 "CParse/parser.c"
    break;

  case 150: /* $@5: %empty  */
#line 5015 "CParse/parser.y"
                         {
		  if (skip_balanced('(',')') < 0) Exit(EXIT_FAILURE);
		}
#line 8967 "CParse/parser.c"
    break;

  case 151: /* lambda_tail: LPAREN $@5 SEMI  */
#line 5017 "CParse/parser.y"
                       {
		}
#line 8974 "CParse/parser.c"
    break;

  case 152: /* c_enum_key: ENUM  */
#line 5027 "CParse/parser.y"
                  {
		   (yyval.id) = "enum";
	      }
#line 8982 "CParse/parser.c"
    break;

  case 153: /* c_enum_key: ENUM CLASS  */
#line 5030 "CParse/parser.y"
                           {
		   (yyval.id) = "enum class";
	      }
#line 8990 "CParse/parser.c"
    break;

  case 154: /* c_enum_key: ENUM STRUCT  */
#line 5033 "CParse/parser.y"
                            {
		   (yyval.id) = "enum struct";
	      }
#line 8998 "CParse/parser.c"
    break;

  case 155: /* c_enum_inherit: COLON type_right  */
#line 5042 "CParse/parser.y"
                                  {
                   (yyval.type) = (yyvsp[0].type);
              }
#line 9006 "CParse/parser.c"
    break;

  case 156: /* c_enum_inherit: %empty  */
#line 5045 "CParse/parser.y"
                       { (yyval.type) = 0; }
#line 9012 "CParse/parser.c"
    break;

  case 157: /* c_enum_forward_decl: storage_class c_enum_key ename c_enum_inherit SEMI  */
#line 5052 "CParse/parser.y"
                                                                         {
		   SwigType *ty = 0;
		   int scopedenum = (yyvsp[-2].id) && !Equal((yyvsp[-3].id), "enum");
		   (yyval.node) = new_node("enumforward");
		   ty = NewStringf("enum %s", (yyvsp[-2].id));
		   Setattr((yyval.node),"enumkey",(yyvsp[-3].id));
		   if (scopedenum)
		     SetFlag((yyval.node), "scopedenum");
		   Setattr((yyval.node),"name",(yyvsp[-2].id));
		   Setattr((yyval.node), "enumbase", (yyvsp[-1].type));
		   Setattr((yyval.node),"type",ty);
		   Setattr((yyval.node),"sym:weak", "1");
		   Delete((yyvsp[-4].str));
		   swig4ada_take_enum_packing(0);     /* swig4ada: none is kept for a later enumeration. */
		   add_symbols((yyval.node));
	      }
#line 9033 "CParse/parser.c"
    break;

  case 158: /* enum_closed: %empty  */
#line 5072 "CParse/parser.y"
                     {
		   swig4ada_closed_enum = 1;
		   swig4ada_in_enum_body = 0;
	      }
#line 9042 "CParse/parser.c"
    break;

  case 159: /* enum_opened: %empty  */
#line 5079 "CParse/parser.y"
                     {
		   swig4ada_in_enum_body = 1;
	      }
#line 9050 "CParse/parser.c"
    break;

  case 160: /* c_enum_decl: storage_class c_enum_key ename c_enum_inherit LBRACE enum_opened enumlist RBRACE enum_closed SEMI  */
#line 5090 "CParse/parser.y"
                                                                                                                 {
		  SwigType *ty = 0;
		  int scopedenum = (yyvsp[-7].id) && !Equal((yyvsp[-8].id), "enum");
		  (yyval.node) = new_enum_node((yyvsp[-6].type));
		  swig4ada_take_enum_packing((yyval.node));     /* swig4ada */
		  ty = NewStringf("enum %s", (yyvsp[-7].id));
		  Setattr((yyval.node),"enumkey",(yyvsp[-8].id));
		  if (scopedenum)
		    SetFlag((yyval.node), "scopedenum");
		  Setattr((yyval.node),"name",(yyvsp[-7].id));
		  Setattr((yyval.node),"type",ty);
		  appendChild((yyval.node),(yyvsp[-3].node));
		  add_symbols((yyval.node));      /* Add to tag space */

		  if (scopedenum) {
		    Swig_symbol_newscope();
		    Swig_symbol_setscopename((yyvsp[-7].id));
		    Delete(Namespaceprefix);
		    Namespaceprefix = Swig_symbol_qualifiedscopename(0);
		  }

		  add_symbols((yyvsp[-3].node));      /* Add enum values to appropriate enum or enum class scope */

		  if (scopedenum) {
		    Setattr((yyval.node),"symtab", Swig_symbol_popscope());
		    Delete(Namespaceprefix);
		    Namespaceprefix = Swig_symbol_qualifiedscopename(0);
		  }
		  swig4ada_take_enum_body_constants((yyval.node), (yyvsp[-3].node));     /* swig4ada */
		  Delete((yyvsp[-9].str));
               }
#line 9086 "CParse/parser.c"
    break;

  case 161: /* c_enum_decl: storage_class c_enum_key ename c_enum_inherit LBRACE enum_opened enumlist RBRACE enum_closed declarator cpp_const initializer c_decl_tail  */
#line 5121 "CParse/parser.y"
                                                                                                                                                           {
		 Node *n;
		 SwigType *ty = 0;
		 String   *unnamed = 0;
		 int       unnamedinstance = 0;
		 int scopedenum = (yyvsp[-10].id) && !Equal((yyvsp[-11].id), "enum");
		 /* swig4ada: the declarator which names the enumeration, where upstream takes the first. */
		 String   *named_by = swig4ada_name_of_a_typedef_enum((yyvsp[-12].str), (yyvsp[-3].decl).id, (yyvsp[-3].decl).type, (yyvsp[0].node));

		 (yyval.node) = new_enum_node((yyvsp[-9].type));
		 swig4ada_take_enum_packing((yyval.node));     /* swig4ada */
		 Setattr((yyval.node),"enumkey",(yyvsp[-11].id));
		 if (scopedenum)
		   SetFlag((yyval.node), "scopedenum");
		 if ((yyvsp[-10].id)) {
		   Setattr((yyval.node),"name",(yyvsp[-10].id));
		   ty = NewStringf("enum %s", (yyvsp[-10].id));
		   if (GetFlag((yyval.node), "ada:const")) {
		     /* swig4ada: a qualifier stood beside the definition (see 'cparse_qualifier'). */
		     Delete(ty);
		     ty = NewStringf("q(const).enum %s", (yyvsp[-10].id));
		     Delattr((yyval.node), "ada:const");
		   }
		 } else if ((yyvsp[-3].decl).id) {
		   unnamed = make_unnamed();
		   ty = NewStringf("enum %s", unnamed);
		   Setattr((yyval.node),"unnamed",unnamed);
                   /* name is not set for unnamed enum instances, e.g. enum { foo } Instance; */
		   if ((yyvsp[-12].str) && Cmp((yyvsp[-12].str),"typedef") == 0) {
		     if (named_by)	/* swig4ada: none where each declarator is a pointer or an array: it has no name then. */
		       Setattr((yyval.node),"name",named_by);
                   } else {
                     unnamedinstance = 1;
                   }
		   Setattr((yyval.node),"storage",(yyvsp[-12].str));
		 }
		 if (named_by) {	/* swig4ada (upstream: 'if ($declarator.id && Cmp($storage_class,"typedef") == 0)', and the first declarator). */
		   Setattr((yyval.node),"tdname",named_by);
                   Setattr((yyval.node),"allows_typedef","1");
                 }
		 appendChild((yyval.node),(yyvsp[-6].node));
		 n = new_node("cdecl");
		 Setattr(n,"type",ty);
		 Setattr(n,"name",(yyvsp[-3].decl).id);
		 Setattr(n,"storage",(yyvsp[-12].str));
		 Setattr(n,"decl",(yyvsp[-3].decl).type);
		 Setattr(n,"parms",(yyvsp[-3].decl).parms);
		 Setattr(n,"unnamed",unnamed);

                 if (unnamedinstance) {
		   SwigType *cty = NewString("enum ");
		   Setattr((yyval.node),"type",cty);
		   SetFlag((yyval.node),"unnamedinstance");
		   SetFlag(n,"unnamedinstance");
		   Delete(cty);
                 }
		 if ((yyvsp[0].node)) {
		   Node *p = (yyvsp[0].node);
		   set_nextSibling(n,p);
		   while (p) {
		     SwigType *cty = Copy(ty);
		     Setattr(p,"type",cty);
		     Setattr(p,"unnamed",unnamed);
		     Setattr(p,"storage",(yyvsp[-12].str));
		     Delete(cty);
		     p = nextSibling(p);
		   }
		 } else {
		   if (Len(scanner_ccode)) {
		     String *code = Copy(scanner_ccode);
		     Setattr(n,"code",code);
		     Delete(code);
		   }
		 }

		 /* swig4ada: each further name of an enumeration with no tag is a typedef of the name which the enumeration
		    has ('typedef enum { A, B } First, Second, *Third;': 'Second' is 'First', and 'Third' a pointer to one),
		    where upstream leaves each a typedef of a name which it makes ('enum $unnamed1$') and nothing declares. */
		 if (unnamed && named_by) {
		   Node *p = n;
		   int   seen = 0;
		   while (p) {
		     if (!seen && Equal(Getattr(p,"name"), named_by) && !Len(Getattr(p,"decl"))) {
		       seen = 1;	/* The one which names it: as upstream has the first. */
		     } else {
		       SwigType *cty = Copy(named_by);
		       Setattr(p,"type",cty);
		       Delattr(p,"unnamed");
		       Delete(cty);
		     }
		     p = nextSibling(p);
		   }
		 }

                 /* Ensure that typedef enum ABC {foo} XYZ; uses XYZ for sym:name, like structs.
                  * Note that class_rename/yyrename are bit of a mess so used this simple approach to change the name. */
                 if (named_by && (yyvsp[-10].id)) {	/* swig4ada (upstream: the first declarator, whatever it declares). */
		   String *name = NewString(named_by);
                   Setattr((yyval.node), "parser:makename", name);
		   Delete(name);
                 }

		 add_symbols((yyval.node));       /* Add enum to tag space */
		 set_nextSibling((yyval.node),n);
		 Delete(n);

		 if (scopedenum) {
		   Swig_symbol_newscope();
		   Swig_symbol_setscopename((yyvsp[-10].id));
		   Delete(Namespaceprefix);
		   Namespaceprefix = Swig_symbol_qualifiedscopename(0);
		 }

		 add_symbols((yyvsp[-6].node));      /* Add enum values to appropriate enum or enum class scope */

		 if (scopedenum) {
		   Setattr((yyval.node),"symtab", Swig_symbol_popscope());
		   Delete(Namespaceprefix);
		   Namespaceprefix = Swig_symbol_qualifiedscopename(0);
		 }

	         add_symbols(n);
		 swig4ada_take_enum_body_constants((yyval.node), (yyvsp[-6].node));     /* swig4ada */
		 Delete((yyvsp[-12].str));
		 Delete(unnamed);
		 Delete(named_by);	/* swig4ada */
	       }
#line 9218 "CParse/parser.c"
    break;

  case 162: /* c_constructor_decl: storage_class type LPAREN parms RPAREN ctor_end  */
#line 5250 "CParse/parser.y"
                                                                     {
                   /* This is a sick hack.  If the ctor_end has parameters,
                      and the parms parameter only has 1 parameter, this
                      could be a declaration of the form:

                         type (id)(parms)

			 Otherwise it's an error. */
                    int err = 0;
                    (yyval.node) = 0;

		    if ((ParmList_len((yyvsp[-2].pl)) == 1) && (!Swig_scopename_check((yyvsp[-4].type)))) {
		      SwigType *ty = Getattr((yyvsp[-2].pl),"type");
		      String *name = Getattr((yyvsp[-2].pl),"name");
		      err = 1;
		      if (!name) {
			(yyval.node) = new_node("cdecl");
			Setattr((yyval.node),"type",(yyvsp[-4].type));
			Setattr((yyval.node),"storage",(yyvsp[-5].str));
			Setattr((yyval.node),"name",ty);

			if ((yyvsp[0].decl).have_parms) {
			  SwigType *decl = NewStringEmpty();
			  SwigType_add_function(decl,(yyvsp[0].decl).parms);
			  Setattr((yyval.node),"decl",decl);
			  Setattr((yyval.node),"parms",(yyvsp[0].decl).parms);
			  if (Len(scanner_ccode)) {
			    String *code = Copy(scanner_ccode);
			    Setattr((yyval.node),"code",code);
			    Delete(code);
			  }
			}
			if ((yyvsp[0].decl).defarg)
			  Setattr((yyval.node), "value", (yyvsp[0].decl).defarg);
			if ((yyvsp[0].decl).stringdefarg)
			  Setattr((yyval.node), "stringval", (yyvsp[0].decl).stringdefarg);
			if ((yyvsp[0].decl).numdefarg)
			  Setattr((yyval.node), "numval", (yyvsp[0].decl).numdefarg);
			Setattr((yyval.node),"throws",(yyvsp[0].decl).throws);
			Setattr((yyval.node),"throw",(yyvsp[0].decl).throwf);
			Setattr((yyval.node),"noexcept",(yyvsp[0].decl).nexcept);
			Setattr((yyval.node),"final",(yyvsp[0].decl).final);
			err = 0;
		      }
		    }
		    Delete((yyvsp[-5].str));
		    if (err) {
		      Swig_error(cparse_file,cparse_line,"Syntax error in input(2).\n");
		      Exit(EXIT_FAILURE);
		    }
                }
#line 9274 "CParse/parser.c"
    break;

  case 163: /* deduction_guide: storage_class type LPAREN parms RPAREN ARROW type requires_clause_opt SEMI  */
#line 5309 "CParse/parser.y"
                                                                                             {
                    (yyval.node) = 0;
                    Delete((yyvsp[-8].str));
                }
#line 9283 "CParse/parser.c"
    break;

  case 170: /* @6: %empty  */
#line 5333 "CParse/parser.y"
                                                                                            {
                   String *prefix;
                   List *bases = 0;
		   Node *scope = 0;
		   int errored_flag = 0;
		   String *code;
		   (yyval.node) = new_node("class");
		   Setattr((yyval.node),"kind",(yyvsp[-4].type));
		   if ((yyvsp[-1].bases)) {
		     Setattr((yyval.node),"baselist", Getattr((yyvsp[-1].bases),"public"));
		     Setattr((yyval.node),"protectedbaselist", Getattr((yyvsp[-1].bases),"protected"));
		     Setattr((yyval.node),"privatebaselist", Getattr((yyvsp[-1].bases),"private"));
		     Setattr((yyval.node),"virtualbaselist", Getattr((yyvsp[-1].bases),"virtual"));     /* swig4ada */
		   }
		   Setattr((yyval.node),"allows_typedef","1");
		   if (virtual_base_seen)
		     SetFlag((yyval.node), "has_virtual_base");
		   virtual_base_seen = 0;

		   /* Temporary unofficial symtab for use until add_symbols() adds "sym:symtab" */
		   Setattr((yyval.node), "unofficial:symtab", Swig_symbol_current());
		  
		   /* If the class name is qualified.  We need to create or lookup namespace/scope entries */
		   scope = resolve_create_node_scope((yyvsp[-3].str), 1, &errored_flag);
		   /* save nscope_inner to the class - it may be overwritten in nested classes*/
		   Setattr((yyval.node), "nested:innerscope", nscope_inner);
		   Setattr((yyval.node), "nested:nscope", nscope);
		   Setfile(scope,cparse_file);
		   Setline(scope,cparse_line);
		   Setattr((yyval.node), "name", scope);

		   if (currentOuterClass) {
		     SetFlag((yyval.node), "nested");
		     Setattr((yyval.node), "nested:outer", currentOuterClass);
		     set_access_mode((yyval.node));
		   }
		   Swig_features_get(Swig_cparse_features(), Namespaceprefix, Getattr((yyval.node), "name"), 0, (yyval.node));
		   /* save yyrename to the class attribute, to be used later in add_symbols()*/
		   Setattr((yyval.node), "class_rename", make_name((yyval.node), scope, 0));
		   Setattr((yyval.node), "Classprefix", scope);
		   Classprefix = NewString(scope);
		   /* Deal with inheritance  */
		   if ((yyvsp[-1].bases))
		     bases = Swig_make_inherit_list(scope, Getattr((yyvsp[-1].bases), "public"), Namespaceprefix);
		   prefix = SwigType_istemplate_templateprefix(scope);
		   if (prefix) {
		     String *fbase, *tbase;
		     if (Namespaceprefix) {
		       fbase = NewStringf("%s::%s", Namespaceprefix, scope);
		       tbase = NewStringf("%s::%s", Namespaceprefix, prefix);
		     } else {
		       fbase = Copy(scope);
		       tbase = Copy(prefix);
		     }
		     Swig_name_inherit(tbase,fbase);
		     Delete(fbase);
		     Delete(tbase);
		   }
                   if (Strcmp((yyvsp[-4].type), "class") == 0) {
		     cplus_mode = CPLUS_PRIVATE;
		   } else {
		     cplus_mode = CPLUS_PUBLIC;
		   }
		   if (!cparse_cplusplus) {
		     set_scope_to_global();
		   }
		   Swig_symbol_newscope();
		   Swig_symbol_setscopename(scope);
		   Swig_inherit_base_symbols(bases);
		   Delete(Namespaceprefix);
		   Namespaceprefix = Swig_symbol_qualifiedscopename(0);
		   cparse_start_line = cparse_line;

		   /* If there are active template parameters, we need to make sure they are
                      placed in the class symbol table so we can catch shadows */

		   if (template_parameters) {
		     Parm *tp = template_parameters;
		     while(tp) {
		       String *tpname = Copy(Getattr(tp,"name"));
		       Node *tn = new_node("templateparm");
		       Setattr(tn,"name",tpname);
		       Swig_symbol_cadd(tpname,tn);
		       tp = nextSibling(tp);
		       Delete(tpname);
		     }
		   }
		   Delete(prefix);
		   inclass = 1;
		   currentOuterClass = (yyval.node);
		   swig4ada_open_class((yyval.node));     /* swig4ada */
		   if (cparse_cplusplusout) {
		     /* save the structure declaration to declare it in global scope for C++ to see */
		     code = get_raw_text_balanced('{', '}');
		     Setattr((yyval.node), "code", code);
		     Delete(code);
		   }
               }
#line 9386 "CParse/parser.c"
    break;

  case 171: /* $@7: %empty  */
#line 5430 "CParse/parser.y"
                                          {
		   swig4ada_close_class();     /* swig4ada: the packing which holds at the closing brace. */
               }
#line 9394 "CParse/parser.c"
    break;

  case 172: /* cpp_class_decl: storage_class cpptype idcolon class_virt_specifier_opt inherit LBRACE @6 cpp_members RBRACE $@7 cpp_opt_declarators  */
#line 5432 "CParse/parser.y"
                                     {
		   Node *p;
		   SwigType *ty;
		   Symtab *cscope;
		   Node *am = 0;
		   String *scpname = 0;
		   (yyval.node) = currentOuterClass;
		   swig4ada_take_typedef_alignment_of_class((yyval.node));     /* swig4ada */
		   currentOuterClass = Getattr((yyval.node), "nested:outer");
		   nscope_inner = Getattr((yyval.node), "nested:innerscope");
		   nscope = Getattr((yyval.node), "nested:nscope");
		   Delattr((yyval.node), "nested:innerscope");
		   Delattr((yyval.node), "nested:nscope");
		   if (nscope_inner && Strcmp(nodeType(nscope_inner), "class") == 0) { /* actual parent class for this class */
		     Node* forward_declaration = Swig_symbol_clookup_no_inherit(Getattr((yyval.node),"name"), Getattr(nscope_inner, "symtab"));
		     if (forward_declaration) {
		       Setattr((yyval.node), "access", Getattr(forward_declaration, "access"));
		     }
		     Setattr((yyval.node), "nested:outer", nscope_inner);
		     SetFlag((yyval.node), "nested");
                   }
		   if (!currentOuterClass)
		     inclass = 0;
		   cscope = Getattr((yyval.node), "unofficial:symtab");
		   Delattr((yyval.node), "unofficial:symtab");
		   
		   /* Check for pure-abstract class */
		   Setattr((yyval.node),"abstracts", pure_abstracts((yyvsp[-3].node)));
		   
		   /* This bit of code merges in a previously defined %extend directive (if any) */
		   {
		     String *clsname = Swig_symbol_qualifiedscopename(0);
		     am = Getattr(Swig_extend_hash(), clsname);
		     if (am) {
		       Swig_extend_merge((yyval.node), am);
		       Delattr(Swig_extend_hash(), clsname);
		     }
		     Delete(clsname);
		   }
		   if (!classes) classes = NewHash();
		   scpname = Swig_symbol_qualifiedscopename(0);
		   Setattr(classes, scpname, (yyval.node));

		   appendChild((yyval.node), (yyvsp[-3].node));
		   
		   if (am) 
		     Swig_extend_append_previous((yyval.node), am);

		   p = (yyvsp[0].node);
		   if (p && !nscope_inner) {
		     /* swig4ada: in C the members which a nested structure with a name declares ('struct W { int a; } w;')
			were made children of the outer class here, at once, and so ahead of the members which were read
			before them, which are its children only once it is closed: they are handed on as the value of the
			rule, below, and take their place among the members, and their number. */
		     if (cparse_cplusplus || !currentOuterClass)
		      appendSibling((yyval.node), p);
		   }
		   
		   if (nscope_inner) {
		     ty = NewString(scpname); /* if the class is declared out of scope, let the declarator use fully qualified type*/
		   } else if (cparse_cplusplus && !cparse_externc) {
		     ty = NewString(Getattr((yyvsp[-4].node), "name"));
		   } else {
		     ty = NewStringf("%s %s", (yyvsp[-9].type), Getattr((yyvsp[-4].node), "name"));
		   }
		   if (GetFlag((yyval.node), "ada:const")) {
		     /* swig4ada: a qualifier stood beside the definition (see 'cparse_qualifier'). */
		     SwigType *constant = NewStringf("q(const).%s", ty);
		     Delete(ty);
		     ty = constant;
		     Delattr((yyval.node), "ada:const");
		   }
		   while (p) {
		     Setattr(p, "storage", (yyvsp[-10].str));
		     Setattr(p, "type" ,ty);
		     if (!cparse_cplusplus && currentOuterClass && (!Getattr(currentOuterClass, "name"))) {
		       SetFlag(p, "hasconsttype");
		     }
		     p = nextSibling(p);
		   }
		   if ((yyvsp[0].node) && Cmp((yyvsp[-10].str),"typedef") == 0)
		     add_typedef_name((yyval.node), (yyvsp[0].node), Getattr((yyvsp[-4].node), "name"), cscope, scpname);
		   Delete(scpname);

		   if (cplus_mode != CPLUS_PUBLIC) {
		   /* we 'open' the class at the end, to allow %template
		      to add new members */
		     Node *pa = new_node("access");
		     Setattr(pa, "kind", "public");
		     cplus_mode = CPLUS_PUBLIC;
		     appendChild((yyval.node), pa);
		     Delete(pa);
		   }
		   if (currentOuterClass)
		     restore_access_mode((yyval.node));
		   Setattr((yyval.node), "symtab", Swig_symbol_popscope());
		   Classprefix = Getattr((yyval.node), "Classprefix");
		   Delattr((yyval.node), "Classprefix");
		   Delete(Namespaceprefix);
		   Namespaceprefix = Swig_symbol_qualifiedscopename(0);
		   if (cplus_mode == CPLUS_PRIVATE && !cparse_keep_private_nested) {     /* swig4ada: unless it is kept. */
		     (yyval.node) = 0; /* skip private nested classes */
		   } else if (cparse_cplusplus && currentOuterClass && ignore_nested_classes && !GetFlag((yyval.node), "feature:flatnested")) {
		     /* Nested classes are not supported by this target language. Keep the fully parsed
		        class node but mark it to be ignored, rather than discarding it and substituting a
		        forward class declaration. This leaves the real class (with its symbol table and
		        members) available for name resolution while suppressing its wrapping. */
		     yyrename = Copy(Getattr((yyval.node), "class_rename"));
		     add_symbols((yyval.node));
		     add_symbols((yyvsp[0].node));
		     Delattr((yyval.node), "class_rename");
		     /* add_symbols() above applies any %ignore the user requested. */
		     {
		       int user_ignored = GetFlag((yyval.node), "feature:ignore");
		       /* Warn only if not already being ignored and this is the outermost unsupported nesting level. */
		       if (!user_ignored && (!currentOuterClass || !GetFlag(currentOuterClass, "nested"))) {
		         SWIG_WARN_NODE_BEGIN((yyval.node));
		         Swig_warning(WARN_PARSE_NAMED_NESTED_CLASS, cparse_file, cparse_line, "Nested %s not currently supported (%s ignored)\n", (yyvsp[-9].type), SwigType_namestr(Getattr((yyvsp[-4].node), "name")));
		         SWIG_WARN_NODE_END((yyval.node));
		       }
		       SetFlag((yyval.node), "feature:ignore");
		       /* Mark as auto-ignored (not via the user's %ignore) so that a %template attempt on a
		          nested template class can still be reported as unusable (Warning 331). */
		       if (!user_ignored)
		         SetFlag((yyval.node), "nested:ignore");
		       /* Apply the same flags to all members so a member (eg a nested enum) used in a wrapped
		          signature is ignored consistently, as it was when this class was a forward declaration. */
		       mark_nested_ignore((yyval.node), !user_ignored);
		     }
		   } else if (nscope_inner) {
		     /* this is tricky */
		     /* we add the declaration in the original namespace */
		     if (Strcmp(nodeType(nscope_inner), "class") == 0 && cparse_cplusplus && ignore_nested_classes && !GetFlag((yyval.node), "feature:flatnested"))
		       (yyval.node) = nested_forward_declaration((yyvsp[-10].str), (yyvsp[-9].type), Getattr((yyvsp[-4].node), "name"), Copy(Getattr((yyvsp[-4].node), "name")), (yyvsp[0].node));
		     appendChild(nscope_inner, (yyval.node));
		     Swig_symbol_setscope(Getattr(nscope_inner, "symtab"));
		     Delete(Namespaceprefix);
		     Namespaceprefix = Swig_symbol_qualifiedscopename(0);
		     yyrename = Copy(Getattr((yyval.node), "class_rename"));
		     add_symbols((yyval.node));
		     Delattr((yyval.node), "class_rename");
		     /* but the variable definition in the current scope */
		     Swig_symbol_setscope(cscope);
		     Delete(Namespaceprefix);
		     Namespaceprefix = Swig_symbol_qualifiedscopename(0);
		     add_symbols((yyvsp[0].node));
		     if (nscope) {
		       (yyval.node) = nscope; /* here we return recreated namespace tower instead of the class itself */
		       if ((yyvsp[0].node)) {
			 appendSibling((yyval.node), (yyvsp[0].node));
		       }
		     } else if (!SwigType_istemplate(ty) && template_parameters == 0) { /* for template we need the class itself */
		       (yyval.node) = (yyvsp[0].node);
		     }
		   } else {
		     Delete(yyrename);
		     yyrename = 0;
		     if (!cparse_cplusplus && currentOuterClass) { /* nested C structs go into global scope*/
		       Node *outer = currentOuterClass;
		       while (Getattr(outer, "nested:outer"))
			 outer = Getattr(outer, "nested:outer");
		       appendSibling(outer, (yyval.node));
		       Swig_symbol_setscope(cscope); /* declaration goes in the parent scope */
		       add_symbols((yyvsp[0].node));
		       set_scope_to_global();
		       Delete(Namespaceprefix);
		       Namespaceprefix = Swig_symbol_qualifiedscopename(0);
		       yyrename = Copy(Getattr((yyval.node), "class_rename"));
		       add_symbols((yyval.node));
		       if (!cparse_cplusplusout)
			 Delattr((yyval.node), "nested:outer");
		       Delattr((yyval.node), "class_rename");
		       (yyval.node) = (yyvsp[0].node);     /* swig4ada: where upstream hands nothing on (see above). */
		     } else {
		       yyrename = Copy(Getattr((yyval.node), "class_rename"));
		       add_symbols((yyval.node));
		       add_symbols((yyvsp[0].node));
		       Delattr((yyval.node), "class_rename");
		     }
		   }
		   Delete(ty);
		   Swig_symbol_setscope(cscope);
		   Delete(Namespaceprefix);
		   Namespaceprefix = Swig_symbol_qualifiedscopename(0);
		   Classprefix = currentOuterClass ? Getattr(currentOuterClass, "Classprefix") : 0;
		   Delete((yyvsp[-10].str));
	       }
#line 9586 "CParse/parser.c"
    break;

  case 173: /* @8: %empty  */
#line 5622 "CParse/parser.y"
                                                          {
	       String *unnamed;
	       String *code;
	       unnamed = make_unnamed();
	       (yyval.node) = new_node("class");
	       Setattr((yyval.node),"kind",(yyvsp[-2].type));
	       if ((yyvsp[-1].bases)) {
		 Setattr((yyval.node),"baselist", Getattr((yyvsp[-1].bases),"public"));
		 Setattr((yyval.node),"protectedbaselist", Getattr((yyvsp[-1].bases),"protected"));
		 Setattr((yyval.node),"privatebaselist", Getattr((yyvsp[-1].bases),"private"));
		 Setattr((yyval.node),"virtualbaselist", Getattr((yyvsp[-1].bases),"virtual"));     /* swig4ada */
	       }
	       Setattr((yyval.node),"storage",(yyvsp[-3].str));
	       Setattr((yyval.node),"unnamed",unnamed);
	       Setattr((yyval.node),"allows_typedef","1");
	       if (virtual_base_seen)
		 SetFlag((yyval.node), "has_virtual_base");
	       virtual_base_seen = 0;

	       /* Temporary unofficial symtab for use until add_symbols() adds "sym:symtab" */
	       Setattr((yyval.node), "unofficial:symtab", Swig_symbol_current());

	       if (currentOuterClass) {
		 SetFlag((yyval.node), "nested");
		 Setattr((yyval.node), "nested:outer", currentOuterClass);
		 set_access_mode((yyval.node));
	       }
	       Swig_features_get(Swig_cparse_features(), Namespaceprefix, 0, 0, (yyval.node));
	       /* save yyrename to the class attribute, to be used later in add_symbols()*/
	       Setattr((yyval.node), "class_rename", make_name((yyval.node),0,0));
	       if (Strcmp((yyvsp[-2].type), "class") == 0) {
		 cplus_mode = CPLUS_PRIVATE;
	       } else {
		 cplus_mode = CPLUS_PUBLIC;
	       }
	       Swig_symbol_newscope();
	       cparse_start_line = cparse_line;
	       currentOuterClass = (yyval.node);
	       swig4ada_open_class((yyval.node));     /* swig4ada */
	       inclass = 1;
	       Classprefix = 0;
	       Delete(Namespaceprefix);
	       Namespaceprefix = Swig_symbol_qualifiedscopename(0);
	       /* save the structure declaration to make a typedef for it later*/
	       code = get_raw_text_balanced('{', '}');
	       Setattr((yyval.node), "code", code);
	       Delete(code);
	     }
#line 9639 "CParse/parser.c"
    break;

  case 174: /* $@9: %empty  */
#line 5669 "CParse/parser.y"
                                        {
	       swig4ada_close_class();     /* swig4ada: the packing which holds at the closing brace. */
	     }
#line 9647 "CParse/parser.c"
    break;

  case 175: /* cpp_class_decl: storage_class cpptype inherit LBRACE @8 cpp_members RBRACE $@9 cpp_opt_declarators  */
#line 5671 "CParse/parser.y"
                                   {
	       String *unnamed;
               List *bases = 0;
	       String *name = 0;
	       Node *n;
	       Symtab *cscope;
	       Classprefix = 0;
	       (void)(yyvsp[-4].node);
	       (yyval.node) = currentOuterClass;
	       swig4ada_take_typedef_alignment_of_class((yyval.node));     /* swig4ada */
	       currentOuterClass = Getattr((yyval.node), "nested:outer");
	       if (!currentOuterClass)
		 inclass = 0;
	       else
		 restore_access_mode((yyval.node));

	       cscope = Getattr((yyval.node), "unofficial:symtab");
	       Delattr((yyval.node), "unofficial:symtab");

	       unnamed = Getattr((yyval.node),"unnamed");
               /* Check for pure-abstract class */
	       Setattr((yyval.node),"abstracts", pure_abstracts((yyvsp[-3].node)));
	       n = (yyvsp[0].node);
	       /* swig4ada: a class with no name is dealt with here whether or not nested classes are flattened, as flattening
		  loses the members which are declared with it, and takes the members of an anonymous union for members of the
		  outer class. A typedef of such a class gives it a name, and is still flattened. */
	       /* swig4ada: so it is in C too, of one which no member declares ('union { long count; int parts[2]; };' within
		  a structure), for a language module which keeps them: its members were handed to the outer class one after
		  another, as those of an anonymous structure, where those of a union lie upon each other, and a structure
		  within a union or with padding of its own is no better served. One which a member declares is left to the
		  core, which names it. */
	       if (currentOuterClass
		   && (cparse_cplusplus
		       ? (ignore_nested_classes || cparse_keep_unnamed_nested)
			 && (!(GetFlag((yyval.node), "feature:flatnested") || cparse_keep_unnamed_nested) || !((yyvsp[-8].str) && Equal((yyvsp[-8].str), "typedef")))
		       : cparse_keep_unnamed_nested && !n)) {
		 String *name;
		 Node *enumerations = 0;     /* swig4ada: those of a class of C, which are handed on. */
		 /* swig4ada: the class is kept on the node of the outer class, with its members and the names of the members
		    which are declared with it, for a language module which lays the outer class out itself. */
		 {
		   List *kept = Getattr(currentOuterClass, "unnamed_nested");
		   List *declared = NewList();
		   String *line = NewStringf("%d", cparse_line);
		   Node *d = n;
		   if (!kept) {
		     kept = NewList();
		     Setattr(currentOuterClass, "unnamed_nested", kept);
		     Delete(kept);
		     kept = Getattr(currentOuterClass, "unnamed_nested");
		   }
		   while (d) {
		     String *decl = Getattr(d, "decl");
		     String *member = decl ? NewStringf("%s|%s", Getattr(d, "name"), decl) : NewStringf("%s|", Getattr(d, "name"));
		     Append(declared, member);
		     Delete(member);
		     d = nextSibling(d);
		   }
		   Setattr((yyval.node), "unnamed_nested:members", declared);
		   Setattr((yyval.node), "unnamed_nested:line", line);
		   SetInt((yyval.node), "unnamed_nested:member", swig4ada_next_member());     /* swig4ada: its place among the members. */
		   SetInt((yyval.node), "unnamed_nested:number", swig4ada_next_unnamed());
		   Setattr((yyval.node), "symtab", Swig_symbol_current());     /* swig4ada: its scope, in which a class within it seeks the types of its members. */
		   Delete(declared);
		   Delete(line);
		   appendChild((yyval.node), (yyvsp[-3].node));
		   if (!cparse_cplusplus) {
		     swig4ada_keep_unnamed_members((yyval.node));     /* swig4ada: those within it which a member declares. */
		     enumerations = swig4ada_enumerations_of((yyval.node));
		   }
		   Append(kept, (yyval.node));
		 }
		 name = n ? Copy(Getattr(n, "name")) : 0;
		 (yyval.node) = nested_forward_declaration((yyvsp[-8].str), (yyvsp[-7].type), 0, name, n);
		 if (enumerations) {
		   Swig_symbol_setscope(cscope);
		   Delete(Namespaceprefix);
		   Namespaceprefix = Swig_symbol_qualifiedscopename(0);
		   add_symbols(enumerations);
		   (yyval.node) = enumerations;
		 }
	       } else if (n) {
	         appendSibling((yyval.node),n);
		 /* If a proper typedef name was given, we'll use it to set the scope name */
		 name = try_to_find_a_name_for_unnamed_structure((yyvsp[-8].str), n);
		 if (name) {
		   String *scpname = 0;
		   SwigType *ty;
		   Setattr((yyval.node),"tdname",name);
		   Setattr((yyval.node),"name",name);
		   Swig_symbol_setscopename(name);
		   if ((yyvsp[-6].bases))
		     bases = Swig_make_inherit_list(name,Getattr((yyvsp[-6].bases),"public"),Namespaceprefix);
		   Swig_inherit_base_symbols(bases);

		     /* If a proper name was given, we use that as the typedef, not unnamed */
		   Clear(unnamed);
		   Append(unnamed, name);
		   if (cparse_cplusplus && !cparse_externc) {
		     ty = NewString(name);
		   } else {
		     ty = NewStringf("%s %s", (yyvsp[-7].type),name);
		   }
		   while (n) {
		     Setattr(n,"storage",(yyvsp[-8].str));
		     Setattr(n, "type", ty);
		     if (!cparse_cplusplus && currentOuterClass && (!Getattr(currentOuterClass, "name"))) {
		       SetFlag(n,"hasconsttype");
		     }
		     n = nextSibling(n);
		   }
		   n = (yyvsp[0].node);

		   /* Check for previous extensions */
		   {
		     String *clsname = Swig_symbol_qualifiedscopename(0);
		     Node *am = Getattr(Swig_extend_hash(),clsname);
		     if (am) {
		       /* Merge the extension into the symbol table */
		       Swig_extend_merge((yyval.node),am);
		       Swig_extend_append_previous((yyval.node),am);
		       Delattr(Swig_extend_hash(),clsname);
		     }
		     Delete(clsname);
		   }
		   if (!classes) classes = NewHash();
		   scpname = Swig_symbol_qualifiedscopename(0);
		   Setattr(classes,scpname,(yyval.node));
		   Delete(scpname);
		 } else { /* no suitable name was found for a struct */
		   Setattr((yyval.node), "nested:unnamed", Getattr(n, "name")); /* save the name of the first declarator for later use in name generation*/
		   if (currentOuterClass)
		     SetInt((yyval.node), "unnamed_nested:number", swig4ada_next_unnamed());     /* swig4ada */
		   while (n) { /* attach unnamed struct to the declarators, so that they would receive proper type later*/
		     Setattr(n, "nested:unnamedtype", (yyval.node));
		     Setattr(n, "storage", (yyvsp[-8].str));
		     n = nextSibling(n);
		   }
		   n = (yyvsp[0].node);
		   Swig_symbol_setscopename("<unnamed>");
		 }
		 appendChild((yyval.node),(yyvsp[-3].node));
		 /* Pop the scope */
		 Setattr((yyval.node),"symtab",Swig_symbol_popscope());
		 if (name) {
		   Delete(yyrename);
		   yyrename = Copy(Getattr((yyval.node), "class_rename"));
		   Delete(Namespaceprefix);
		   Namespaceprefix = Swig_symbol_qualifiedscopename(0);
		   add_symbols((yyval.node));
		   add_symbols(n);
		   Delattr((yyval.node), "class_rename");
		 } else if (cparse_cplusplus)
		   (yyval.node) = 0; /* ignore unnamed structs for C++ */
		   Delete(unnamed);
	       } else { /* unnamed struct without declarator*/
		 Swig_symbol_popscope();
	         Delete(Namespaceprefix);
		 Namespaceprefix = Swig_symbol_qualifiedscopename(0);
		 add_symbols((yyvsp[-3].node));
		 Delete((yyval.node));
		 (yyval.node) = (yyvsp[-3].node); /* pass member list to outer class/namespace (instead of self)*/
	       }
	       Swig_symbol_setscope(cscope);
	       Delete(Namespaceprefix);
	       Namespaceprefix = Swig_symbol_qualifiedscopename(0);
	       Classprefix = currentOuterClass ? Getattr(currentOuterClass, "Classprefix") : 0;
	       Delete((yyvsp[-8].str));
              }
#line 9821 "CParse/parser.c"
    break;

  case 176: /* cpp_opt_declarators: SEMI  */
#line 5842 "CParse/parser.y"
                            { (yyval.node) = 0; }
#line 9827 "CParse/parser.c"
    break;

  case 177: /* cpp_opt_declarators: declarator cpp_const initializer c_decl_tail  */
#line 5843 "CParse/parser.y"
                                                                    {
                        (yyval.node) = new_node("cdecl");
                        Setattr((yyval.node),"name",(yyvsp[-3].decl).id);
                        Setattr((yyval.node),"decl",(yyvsp[-3].decl).type);
                        Setattr((yyval.node),"parms",(yyvsp[-3].decl).parms);
			set_nextSibling((yyval.node), (yyvsp[0].node));
                    }
#line 9839 "CParse/parser.c"
    break;

  case 178: /* cpp_forward_class_decl: storage_class cpptype idcolon SEMI  */
#line 5855 "CParse/parser.y"
                                                            {
	      if ((yyvsp[-3].str) && Strstr((yyvsp[-3].str), "friend")) {
		/* Ignore */
		note_a_friend((yyvsp[-1].str));	/* swig4ada */
                (yyval.node) = 0; 
	      } else {
		(yyval.node) = new_node("classforward");
		Setattr((yyval.node),"kind",(yyvsp[-2].type));
		Setattr((yyval.node),"name",(yyvsp[-1].str));
		Setattr((yyval.node),"sym:weak", "1");
		add_symbols((yyval.node));
	      }
	      Delete((yyvsp[-3].str));
             }
#line 9858 "CParse/parser.c"
    break;

  case 179: /* $@10: %empty  */
#line 5875 "CParse/parser.y"
                                                                                     {
		    if (currentOuterClass)
		      Setattr(currentOuterClass, "template_parameters", template_parameters);
		    template_parameters = (yyvsp[-2].tparms);
		    parsing_template_declaration = 1;
		  }
#line 9869 "CParse/parser.c"
    break;

  case 180: /* cpp_template_decl: TEMPLATE LESSTHAN template_parms GREATERTHAN requires_clause_opt $@10 cpp_template_possible  */
#line 5880 "CParse/parser.y"
                                          {
			String *tname = 0;
			int     error = 0;

			/* check if we get a namespace node with a class declaration, and retrieve the class */
			Symtab *cscope = Swig_symbol_current();
			Symtab *sti = 0;
			Node *ntop = (yyvsp[0].node);
			Node *ni = ntop;
			SwigType *ntype = ni ? nodeType(ni) : 0;
			while (ni && Strcmp(ntype,"namespace") == 0) {
			  sti = Getattr(ni,"symtab");
			  ni = firstChild(ni);
			  ntype = nodeType(ni);
			}
			if (sti) {
			  Swig_symbol_setscope(sti);
			  Delete(Namespaceprefix);
			  Namespaceprefix = Swig_symbol_qualifiedscopename(0);
			  (yyval.node) = ni;
			} else {
			  (yyval.node) = (yyvsp[0].node);
			}

			if ((yyval.node)) tname = Getattr((yyval.node),"name");
			
			/* Check if the class is a template specialization */
			if (((yyval.node)) && (Strchr(tname,'<')) && (!is_operator(tname))) {
			  /* If a specialization.  Check if defined. */
			  Node *tempn = 0;
			  {
			    String *tbase = SwigType_templateprefix(tname);
			    tempn = Swig_symbol_clookup_local(tbase,0);
			    if (!tempn || (Strcmp(nodeType(tempn),"template") != 0)) {
			      SWIG_WARN_NODE_BEGIN(tempn);
			      Swig_warning(WARN_PARSE_TEMPLATE_SP_UNDEF, Getfile((yyval.node)),Getline((yyval.node)),"Specialization of non-template '%s'.\n", tbase);
			      SWIG_WARN_NODE_END(tempn);
			      tempn = 0;
			      error = 1;
			    }
			    Delete(tbase);
			  }
			  Setattr((yyval.node),"specialization","1");
			  Setattr((yyval.node),"templatetype",nodeType((yyval.node)));
			  set_nodeType((yyval.node),"template");
			  /* Template partial specialization */
			  if (tempn && ((yyvsp[-4].tparms)) && ((yyval.node))) {
			    ParmList *primary_templateparms = Getattr(tempn, "templateparms");
			    String *targs = SwigType_templateargs(tname); /* tname contains name and specialized template parameters, for example: X<(p.T,TT)> */
			    List *tlist = SwigType_parmlist(targs);
			    int specialization_parms_len = Len(tlist);
			    if (!Getattr((yyval.node),"sym:weak")) {
			      Setattr((yyval.node),"sym:typename","1");
			    }
			    Setattr((yyval.node), "primarytemplate", tempn);
			    Setattr((yyval.node), "templateparms", (yyvsp[-4].tparms));
			    Delattr((yyval.node), "specialization");
			    Setattr((yyval.node), "partialspecialization", "1");
			    
			    if (specialization_parms_len > ParmList_len(primary_templateparms)) {
			      Swig_error(Getfile((yyval.node)), Getline((yyval.node)), "Template partial specialization has more arguments than primary template %d %d.\n", specialization_parms_len, ParmList_len(primary_templateparms));
			      
			    } else if (specialization_parms_len < ParmList_numrequired(primary_templateparms)) {
			      Swig_error(Getfile((yyval.node)), Getline((yyval.node)), "Template partial specialization has fewer arguments than primary template %d %d.\n", specialization_parms_len, ParmList_len(primary_templateparms));
			    } else {
			      /* Create a specialized name with template parameters replaced with $ variables, such as, X<(T1,p.T2) => X<($1,p.$2)> */
			      Parm *p = (yyvsp[-4].tparms);
			      String *fname = NewString(tname);
			      String *ffname = 0;
			      ParmList *partialparms = 0;

			      char   tmp[32];
			      int i = 0;
			      while (p) {
				String *name = Getattr(p,"name");
				++i;
				if (!name) {
				  p = nextSibling(p);
				  continue;
				}
				snprintf(tmp, sizeof(tmp), "$%d", i);
				Replaceid(fname, name, tmp);
				p = nextSibling(p);
			      }
			      /* Patch argument names with typedef */
			      {
				Iterator tt;
				Parm *parm_current = 0;
				List *tparms = SwigType_parmlist(fname);
				ffname = SwigType_templateprefix(fname);
				Append(ffname,"<(");
				for (tt = First(tparms); tt.item; ) {
				  SwigType *rtt = Swig_symbol_typedef_reduce(tt.item,0);
				  SwigType *ttr = Swig_symbol_type_qualify(rtt,0);

				  Parm *newp = NewParmWithoutFileLineInfo(ttr, 0);
				  if (partialparms)
				    set_nextSibling(parm_current, newp);
				  else
				    partialparms = newp;
				  parm_current = newp;

				  Append(ffname,ttr);
				  tt = Next(tt);
				  if (tt.item) Putc(',',ffname);
				  Delete(rtt);
				  Delete(ttr);
				}
				Delete(tparms);
				Append(ffname,")>");
			      }
			      {
				/* Replace each primary template parameter's name and value with $ variables, such as, class Y,class T=Y => class $1,class $2=$1 */
				ParmList *primary_templateparms_copy = CopyParmList(primary_templateparms);
				p = primary_templateparms_copy;
				i = 0;
				while (p) {
				  String *name = Getattr(p, "name");
				  Parm *pp = nextSibling(p);
				  ++i;
				  snprintf(tmp, sizeof(tmp), "$%d", i);
				  while (pp) {
				    Replaceid(Getattr(pp, "value"), name, tmp);
				    pp = nextSibling(pp);
				  }
				  Setattr(p, "name", NewString(tmp));
				  p = nextSibling(p);
				}
				/* Modify partialparms by adding in missing default values ($ variables) from primary template parameters */
				partialparms = Swig_cparse_template_partialargs_expand(partialparms, tempn, primary_templateparms_copy);
				Delete(primary_templateparms_copy);
			      }
			      {
				Node *new_partial = NewHash();
				String *partials = Getattr(tempn,"partials");
				if (!partials) {
				  partials = NewList();
				  Setattr(tempn,"partials",partials);
				  Delete(partials);
				}
				/*			      Printf(stdout,"partial: fname = '%s', '%s'\n", fname, Swig_symbol_typedef_reduce(fname,0)); */
				Setattr(new_partial, "partialparms", partialparms);
				Setattr(new_partial, "templcsymname", ffname);
				Append(partials, new_partial);
			      }
			      Setattr((yyval.node),"partialargs",ffname);
			      Swig_symbol_cadd(ffname,(yyval.node));
			    }
			    Delete(tlist);
			    Delete(targs);
			  } else {
			    /* An explicit template specialization */
			    /* add default args from primary (unspecialized) template */
			    String *ty = Swig_symbol_template_deftype(tname,0);
			    String *fname = Swig_symbol_type_qualify(ty,0);
			    Swig_symbol_cadd(fname,(yyval.node));
			    Delete(ty);
			    Delete(fname);
			  }
			} else if ((yyval.node)) {
			  ParmList *invented = Getattr((yyval.node), "templateparms");
			  if (invented && Equal(nodeType((yyval.node)), "template")) {
			    /* The inner cdecl was already promoted to a template by promote_abbreviated_template
			     * (its parms contain auto / Concept auto), so it already has templatetype, nodeType
			     * and a templateparms list of invented __dummy_auto_N__ parms.  Per C++20 [dcl.fct]/19
			     * the invented type template parameters are appended to the explicit template parameter
			     * list, so merge here rather than overwriting (which would orphan the invented parms
			     * and trigger an infinite recursion in cparse_template_expand).  The nodeType check
			     * keeps us out of this branch when the templateparms attribute was propagated from a
			     * matching forward declaration onto an out of line nested class definition - that case
			     * has nodeType "class", and the else branch correctly overwrites with $template_parms. */
			    Setattr((yyval.node), "templateparms", ParmList_join((yyvsp[-4].tparms), invented));
			  } else {
			    Setattr((yyval.node), "templatetype", nodeType((yyval.node)));
			    set_nodeType((yyval.node), "template");
			    Setattr((yyval.node), "templateparms", (yyvsp[-4].tparms));
			  }
			  if (!Getattr((yyval.node),"sym:weak")) {
			    Setattr((yyval.node),"sym:typename","1");
			  }
			  add_symbols((yyval.node));
			  default_arguments((yyval.node));
			  /* We also place a fully parameterized version in the symbol table */
			  {
			    Parm *p;
			    String *fname = NewStringf("%s<(", Getattr((yyval.node),"name"));
			    p = (yyvsp[-4].tparms);
			    while (p) {
			      String *n = Getattr(p,"name");
			      if (!n) n = Getattr(p,"type");
			      Append(fname,n);
			      p = nextSibling(p);
			      if (p) Putc(',',fname);
			    }
			    Append(fname,")>");
			    Swig_symbol_cadd(fname,(yyval.node));
			  }
			}
                        /* Attach prefix requires-clause subtree (e.g. 'template<T> requires C<T>') to the
                           inner template node's "constraint" attribute.  If a trailing requires-clause is
                           already present on the cdecl (set by c_decl), conjoin the two structurally into
                           a single op="and" constraint subtree per [temp.constr.decl]. */
                        if (ni && (yyvsp[-2].node)) {
                          Node *trailing = Getattr(ni, "constraint");
                          Node *combined;
                          if (trailing) {
                            Delattr(ni, "constraint");
                            combined = Constraint_combine("and", (yyvsp[-2].node), trailing);
                          } else {
                            combined = (yyvsp[-2].node);
                          }
                          Setattr(ni, "constraint", combined);
                        }
			(yyval.node) = ntop;
			Swig_symbol_setscope(cscope);
			Delete(Namespaceprefix);
			Namespaceprefix = Swig_symbol_qualifiedscopename(0);
			if (error || (nscope_inner && Strcmp(nodeType(nscope_inner), "class") == 0)) {
			  (yyval.node) = 0;
			}
			if (currentOuterClass)
			  template_parameters = Getattr(currentOuterClass, "template_parameters");
			else
			  template_parameters = 0;
			parsing_template_declaration = 0;
                }
#line 10100 "CParse/parser.c"
    break;

  case 181: /* cpp_template_decl: TEMPLATE cpptype idcolon  */
#line 6108 "CParse/parser.y"
                                           {
		  Swig_warning(WARN_PARSE_EXPLICIT_TEMPLATE, cparse_file, cparse_line, "Explicit template instantiation ignored.\n");
                  (yyval.node) = 0; 
		}
#line 10109 "CParse/parser.c"
    break;

  case 182: /* cpp_template_decl: TEMPLATE cpp_alternate_rettype idcolon LPAREN parms RPAREN SEMI  */
#line 6117 "CParse/parser.y"
                                                                                  {
			Swig_warning(WARN_PARSE_EXPLICIT_TEMPLATE, cparse_file, cparse_line, "Explicit template instantiation ignored.\n");
                  (yyval.node) = 0; 
		}
#line 10118 "CParse/parser.c"
    break;

  case 183: /* cpp_template_decl: TEMPLATE cpp_alternate_rettype idcolon LPAREN parms RPAREN cv_ref_qualifier SEMI  */
#line 6121 "CParse/parser.y"
                                                                                                   {
			Swig_warning(WARN_PARSE_EXPLICIT_TEMPLATE, cparse_file, cparse_line, "Explicit template instantiation ignored.\n");
                  (yyval.node) = 0; 
		}
#line 10127 "CParse/parser.c"
    break;

  case 184: /* cpp_template_decl: EXTERN TEMPLATE cpptype idcolon  */
#line 6127 "CParse/parser.y"
                                                  {
		  Swig_warning(WARN_PARSE_EXTERN_TEMPLATE, cparse_file, cparse_line, "Extern template ignored.\n");
                  (yyval.node) = 0; 
                }
#line 10136 "CParse/parser.c"
    break;

  case 185: /* cpp_template_decl: EXTERN TEMPLATE cpp_alternate_rettype idcolon LPAREN parms RPAREN SEMI  */
#line 6134 "CParse/parser.y"
                                                                                         {
			Swig_warning(WARN_PARSE_EXTERN_TEMPLATE, cparse_file, cparse_line, "Extern template ignored.\n");
                  (yyval.node) = 0; 
		}
#line 10145 "CParse/parser.c"
    break;

  case 186: /* cpp_template_decl: EXTERN TEMPLATE cpp_alternate_rettype idcolon LPAREN parms RPAREN cv_ref_qualifier SEMI  */
#line 6138 "CParse/parser.y"
                                                                                                          {
			Swig_warning(WARN_PARSE_EXTERN_TEMPLATE, cparse_file, cparse_line, "Extern template ignored.\n");
                  (yyval.node) = 0; 
		}
#line 10154 "CParse/parser.c"
    break;

  case 190: /* cpp_template_possible: cpp_template_decl  */
#line 6147 "CParse/parser.y"
                                    {
		  (yyval.node) = 0;
                }
#line 10162 "CParse/parser.c"
    break;

  case 195: /* cpp_concept_decl: CONCEPT idcolon EQUAL constraint SEMI  */
#line 6163 "CParse/parser.y"
                                                         {
                  (yyval.node) = new_node("concept");
                  Setattr((yyval.node), "name", (yyvsp[-3].str));
                  Setattr((yyval.node), "type", NewString("bool"));
                  Setattr((yyval.node), "constraint", (yyvsp[-1].node));
                }
#line 10173 "CParse/parser.c"
    break;

  case 196: /* template_parms: template_parms_builder  */
#line 6171 "CParse/parser.y"
                                        {
		 (yyval.tparms) = (yyvsp[0].pbuilder).parms;
	       }
#line 10181 "CParse/parser.c"
    break;

  case 197: /* template_parms: %empty  */
#line 6174 "CParse/parser.y"
                        {
		 (yyval.tparms) = 0;
	       }
#line 10189 "CParse/parser.c"
    break;

  case 198: /* template_parms_builder: templateparameter  */
#line 6179 "CParse/parser.y"
                                           {
		    (yyval.pbuilder).parms = (yyval.pbuilder).last = (yyvsp[0].p);
		  }
#line 10197 "CParse/parser.c"
    break;

  case 199: /* template_parms_builder: template_parms_builder COMMA templateparameter  */
#line 6182 "CParse/parser.y"
                                                                       {
		    // Build a linked list in the order specified, but avoiding
		    // a right recursion rule because "Right recursion uses up
		    // space on the Bison stack in proportion to the number of
		    // elements in the sequence".
		    set_nextSibling((yyvsp[-2].pbuilder).last, (yyvsp[0].p));
		    (yyval.pbuilder).parms = (yyvsp[-2].pbuilder).parms;
		    (yyval.pbuilder).last = (yyvsp[0].p);
		  }
#line 10211 "CParse/parser.c"
    break;

  case 200: /* templateparameter: templcpptype def_args  */
#line 6193 "CParse/parser.y"
                                          {
		    (yyval.p) = NewParmWithoutFileLineInfo((yyvsp[-1].type), 0);
		    Setfile((yyval.p), cparse_file);
		    Setline((yyval.p), cparse_line);
		    Setattr((yyval.p), "value", (yyvsp[0].dtype).val);
		    if ((yyvsp[0].dtype).stringval) Setattr((yyval.p), "stringval", (yyvsp[0].dtype).stringval);
		    if ((yyvsp[0].dtype).numval) Setattr((yyval.p), "numval", (yyvsp[0].dtype).numval);
		  }
#line 10224 "CParse/parser.c"
    break;

  case 201: /* templateparameter: TEMPLATE LESSTHAN template_parms GREATERTHAN cpptype idcolon def_args  */
#line 6201 "CParse/parser.y"
                                                                                          {
		    (yyval.p) = NewParmWithoutFileLineInfo(NewStringf("template< %s > %s %s", ParmList_str_defaultargs((yyvsp[-4].tparms)), (yyvsp[-2].type), (yyvsp[-1].str)), (yyvsp[-1].str));
		    Setfile((yyval.p), cparse_file);
		    Setline((yyval.p), cparse_line);
		    if ((yyvsp[0].dtype).val) {
		      Setattr((yyval.p), "value", (yyvsp[0].dtype).val);
		    }
		  }
#line 10237 "CParse/parser.c"
    break;

  case 202: /* templateparameter: TEMPLATE LESSTHAN template_parms GREATERTHAN cpptype def_args  */
#line 6209 "CParse/parser.y"
                                                                                  {
		    (yyval.p) = NewParmWithoutFileLineInfo(NewStringf("template< %s > %s", ParmList_str_defaultargs((yyvsp[-3].tparms)), (yyvsp[-1].type)), 0);
		    Setfile((yyval.p), cparse_file);
		    Setline((yyval.p), cparse_line);
		    if ((yyvsp[0].dtype).val) {
		      Setattr((yyval.p), "value", (yyvsp[0].dtype).val);
		    }
		  }
#line 10250 "CParse/parser.c"
    break;

  case 203: /* templateparameter: parm  */
#line 6217 "CParse/parser.y"
                         {
		    Parm *p = (yyvsp[0].p);
		    String *name = Getattr(p, "name");
		    (yyval.p) = (yyvsp[0].p);

		    /* Correct the 'type name' parameter string, split into the appropriate "name" and "type" attributes */
		    if (!name) {
		      String *type = Getattr(p, "type");
		      if ((Strncmp(type, "class ", 6) == 0) || (Strncmp(type, "typename ", 9) == 0)) {
			/* A 'class T' parameter */
			const char *t = Strchr(type, ' ');
			Setattr(p, "name", t + 1);
			Setattr(p, "type", NewStringWithSize(type, (int)(t - Char(type))));
		      } else if ((Strncmp(type, "v.class ", 8) == 0) || (Strncmp(type, "v.typename ", 11) == 0)) {
			/* Variadic template args */
			const char *t = Strchr(type, ' ');
			Setattr(p, "name", t + 1);
			Setattr(p, "type", NewStringWithSize(type, (int)(t - Char(type))));
		      }
                    } else {
                      /* C++20 type-constraint in template parameter list, e.g. 'Numeric T',
                       * 'std::floating_point T', 'Printable ...Ts'.  The 'parm' rule consumed
                       * the concept-id as an idcolon style rawtype; the classifier decides
                       * whether to remap to 'typename T' (or 'v.typename Ts...') plus a
                       * concept-id constraint atom on the parm's "constraint" attribute
                       * (the same parm representation promote_abbreviated_template() builds
                       * for 'Concept auto x'), to leave the parm as a non-type template
                       * parameter, or to flag the identifier as undeclared. */
                      SwigType *t = Getattr(p, "type");
                      int verdict = t ? classify_template_param_type(t) : TPC_KEEP;
                      if (verdict == TPC_REMAP || verdict == TPC_UNKNOWN) {
                        /* In keeping with SWIG's "best effort wrap on partial type information" policy,
                         * the unresolved (TPC_UNKNOWN) case is handled the same way as a confirmed concept
                         * (TPC_REMAP): rewrite the parm to 'typename T' and attach the captured concept-id
                         * as a constraint atom on the "constraint" attribute.  Reasoning:
                         *   - The wrapper SWIG eventually emits invokes the user's templated function
                         *     literally (e.g. 'cube< int >(arg1)') - whether SWIG saw the concept declaration
                         *     plays no part in that emission.  If the user's C++ build environment has the
                         *     concept visible the wrapper compiles; if not, the C++ compiler issues its own
                         *     clear "does not name a concept" error.
                         *   - In modern C++ a bare unknown identifier in template-parameter position is far
                         *     more likely a concept-id than a non-type template parameter type (NTTP) which
                         *     are almost always primitives or registered typedefs and reach TPC_KEEP via
                         *     SwigType_type / typedef resolution.  Defaulting to remap therefore has a
                         *     strictly smaller failure surface than rejecting outright.
                         * For TPC_UNKNOWN we additionally flag the parm with 'constraint:unresolved' so
                         * the %template instantiation path can warn about a missing concept-id, noting
                         * that an unused declaration that happens to reference an unparsed concept is silent. */
                        SwigType *new_type = NewString("typename");
                        String *concept_name = Copy(t);
                        Node *atom = Constraint_new_atom("concept-id");
                        if (SwigType_isvariadic(t)) {
                          SwigType_del_variadic(concept_name);
                          SwigType_add_variadic(new_type);
                        }
                        Setattr(atom, "type", concept_name);
                        Setattr(p, "constraint", atom);
                        Setattr(p, "type", new_type);
                        if (verdict == TPC_UNKNOWN)
                          SetFlag(p, "constraint:unresolved");
                        Delete(new_type);
                        Delete(concept_name);
                      }
                    }
                  }
#line 10320 "CParse/parser.c"
    break;

  case 204: /* cpp_using_decl: USING idcolon SEMI  */
#line 6286 "CParse/parser.y"
                                    {
                  String *uname = Swig_symbol_type_qualify((yyvsp[-1].str),0);
                  /* Possible TODO: In testcase using_member_multiple_inherit class Susing3, uname is "Susing1::usingmethod" instead of "Susing2::usingmethod" */
		  String *name = Swig_scopename_last((yyvsp[-1].str));
                  (yyval.node) = new_node("using");
		  Setattr((yyval.node),"uname",uname);
		  Setattr((yyval.node),"name", name);
		  Delete(uname);
		  Delete(name);
		  add_symbols((yyval.node));
             }
#line 10336 "CParse/parser.c"
    break;

  case 205: /* cpp_using_decl: USING using_conversion SEMI  */
#line 6297 "CParse/parser.y"
                                           {
                  /* Inherited conversion operator, e.g. "using Base::operator int;". */
                  String *uname = Swig_symbol_type_qualify((yyvsp[-1].str), 0);
                  String *name = Swig_scopename_last((yyvsp[-1].str));
                  (yyval.node) = new_node("using");
                  Setattr((yyval.node), "uname", uname);
                  Setattr((yyval.node), "name", name);
                  Delete(uname);
                  Delete(name);
                  add_symbols((yyval.node));
             }
#line 10352 "CParse/parser.c"
    break;

  case 206: /* cpp_using_decl: USING idcolon ELLIPSIS SEMI  */
#line 6308 "CParse/parser.y"
                                           {
                  /* C++17 pack expansion in a using-declaration, e.g. "using Ts::operator()...;" */
                  String *uname = Swig_symbol_type_qualify((yyvsp[-2].str), 0);
                  String *name  = Swig_scopename_last((yyvsp[-2].str));
                  (yyval.node) = new_node("using");
                  Setattr((yyval.node), "uname", uname);
                  Setattr((yyval.node), "name", name);
                  SetFlag((yyval.node), "pack");
                  Delete(uname);
                  Delete(name);
                  add_symbols((yyval.node));
             }
#line 10369 "CParse/parser.c"
    break;

  case 207: /* cpp_using_decl: USING TYPENAME idcolon SEMI  */
#line 6320 "CParse/parser.y"
                                           {
		  String *uname = Swig_symbol_type_qualify((yyvsp[-1].str),0);
		  String *name = Swig_scopename_last((yyvsp[-1].str));
		  (yyval.node) = new_node("using");
		  Setattr((yyval.node),"uname",uname);
		  Setattr((yyval.node),"name", name);
		  Delete(uname);
		  Delete(name);
		  add_symbols((yyval.node));
	     }
#line 10384 "CParse/parser.c"
    break;

  case 208: /* cpp_using_decl: USING TYPENAME idcolon ELLIPSIS SEMI  */
#line 6330 "CParse/parser.y"
                                                    {
                  /* C++17 member type pack expansion, e.g. "using typename Ts::type...;" */
                  String *uname = Swig_symbol_type_qualify((yyvsp[-2].str), 0);
                  String *name  = Swig_scopename_last((yyvsp[-2].str));
                  (yyval.node) = new_node("using");
                  Setattr((yyval.node), "uname", uname);
                  Setattr((yyval.node), "name", name);
                  SetFlag((yyval.node), "pack");
                  Delete(uname);
                  Delete(name);
                  add_symbols((yyval.node));
             }
#line 10401 "CParse/parser.c"
    break;

  case 209: /* cpp_using_decl: USING NAMESPACE idcolon SEMI  */
#line 6342 "CParse/parser.y"
                                            {
	       Node *n = Swig_symbol_clookup((yyvsp[-1].str),0);
	       if (!n) {
		 Swig_error(cparse_file, cparse_line, "Nothing known about namespace '%s'\n", SwigType_namestr((yyvsp[-1].str)));
		 (yyval.node) = 0;
	       } else {

		 while (Strcmp(nodeType(n),"using") == 0) {
		   n = Getattr(n,"node");
		 }
		 if (n) {
		   if (Strcmp(nodeType(n),"namespace") == 0) {
		     Symtab *current = Swig_symbol_current();
		     Symtab *symtab = Getattr(n,"symtab");
		     (yyval.node) = new_node("using");
		     Setattr((yyval.node),"node",n);
		     Setattr((yyval.node),"namespace", (yyvsp[-1].str));
		     if (current != symtab) {
		       Swig_symbol_inherit(symtab);
		     }
		   } else {
		     Swig_error(cparse_file, cparse_line, "'%s' is not a namespace.\n", SwigType_namestr((yyvsp[-1].str)));
		     (yyval.node) = 0;
		   }
		 } else {
		   (yyval.node) = 0;
		 }
	       }
             }
#line 10435 "CParse/parser.c"
    break;

  case 210: /* using_conversion: using_scope CONVERSIONOPERATOR type  */
#line 6377 "CParse/parser.y"
                                                       {
                  /* The conversion type was re-fed to the scanner and is reparsed here as 'type',
                     but it is already part of the CONVERSIONOPERATOR name, so it is discarded. */
                  (yyval.str) = NewStringf("%s%s", (yyvsp[-2].str), (yyvsp[-1].str));
                  Delete((yyvsp[-2].str));
                  Delete((yyvsp[-1].str));
                  Delete((yyvsp[0].type));
             }
#line 10448 "CParse/parser.c"
    break;

  case 211: /* using_scope: idtemplate DCOLON  */
#line 6387 "CParse/parser.y"
                                 {
                  (yyval.str) = NewStringf("%s::", (yyvsp[-1].str));
                  Delete((yyvsp[-1].str));
             }
#line 10457 "CParse/parser.c"
    break;

  case 212: /* @11: %empty  */
#line 6393 "CParse/parser.y"
                                                    {
                Hash *h;
		Node *parent_ns = 0;
		List *scopes = Swig_scopename_tolist((yyvsp[-1].str));
		int ilen = Len(scopes);
		int i;

/*
Printf(stdout, "==== Namespace %s creation...\n", $idcolon);
*/
		(yyval.node) = 0;
		for (i = 0; i < ilen; i++) {
		  Node *ns = new_node("namespace");
		  Symtab *current_symtab = Swig_symbol_current();
		  String *scopename = Getitem(scopes, i);
		  Setattr(ns, "name", scopename);
		  (yyval.node) = ns;
		  if (parent_ns)
		    appendChild(parent_ns, ns);
		  parent_ns = ns;
		  h = Swig_symbol_clookup(scopename, 0);
		  if (h && (current_symtab == Getattr(h, "sym:symtab")) && (Strcmp(nodeType(h), "namespace") == 0)) {
/*
Printf(stdout, "  Scope %s [found C++17 style]\n", scopename);
*/
		    if (Getattr(h, "alias")) {
		      h = Getattr(h, "namespace");
		      Swig_warning(WARN_PARSE_NAMESPACE_ALIAS, cparse_file, cparse_line, "Namespace alias '%s' not allowed here. Assuming '%s'\n",
				   scopename, Getattr(h, "name"));
		      scopename = Getattr(h, "name");
		    }
		    Swig_symbol_setscope(Getattr(h, "symtab"));
		  } else {
/*
Printf(stdout, "  Scope %s [creating single scope C++17 style]\n", scopename);
*/
		    h = Swig_symbol_newscope();
		    Swig_symbol_setscopename(scopename);
		  }
		  Delete(Namespaceprefix);
		  Namespaceprefix = Swig_symbol_qualifiedscopename(0);
		}
		Delete(scopes);
             }
#line 10506 "CParse/parser.c"
    break;

  case 213: /* cpp_namespace_decl: NAMESPACE idcolon LBRACE @11 interface RBRACE  */
#line 6436 "CParse/parser.y"
                                      {
		Node *n = (yyvsp[-2].node);
		Node *top_ns = 0;
		do {
		  Setattr(n, "symtab", Swig_symbol_popscope());
		  Delete(Namespaceprefix);
		  Namespaceprefix = Swig_symbol_qualifiedscopename(0);
		  add_symbols(n);
		  top_ns = n;
		  n = parentNode(n);
		} while(n);
		appendChild((yyvsp[-2].node), firstChild((yyvsp[-1].node)));
		Delete((yyvsp[-1].node));
		(yyval.node) = top_ns;
             }
#line 10526 "CParse/parser.c"
    break;

  case 214: /* @12: %empty  */
#line 6451 "CParse/parser.y"
                                      {
	       Hash *h;
	       (yyval.node) = Swig_symbol_current();
	       h = Swig_symbol_clookup("    ",0);
	       if (h && (Strcmp(nodeType(h),"namespace") == 0)) {
		 Swig_symbol_setscope(Getattr(h,"symtab"));
	       } else {
		 Swig_symbol_newscope();
		 /* we don't use "__unnamed__", but a long 'empty' name */
		 Swig_symbol_setscopename("    ");
	       }
	       Namespaceprefix = 0;
             }
#line 10544 "CParse/parser.c"
    break;

  case 215: /* cpp_namespace_decl: NAMESPACE LBRACE @12 interface RBRACE  */
#line 6463 "CParse/parser.y"
                                      {
	       (yyval.node) = (yyvsp[-1].node);
	       set_nodeType((yyval.node),"namespace");
	       Setattr((yyval.node),"unnamed","1");
	       Setattr((yyval.node),"symtab", Swig_symbol_popscope());
	       Swig_symbol_setscope((yyvsp[-2].node));
	       Delete(Namespaceprefix);
	       Namespaceprefix = Swig_symbol_qualifiedscopename(0);
	       add_symbols((yyval.node));
             }
#line 10559 "CParse/parser.c"
    break;

  case 216: /* cpp_namespace_decl: NAMESPACE identifier EQUAL idcolon SEMI  */
#line 6473 "CParse/parser.y"
                                                       {
	       /* Namespace alias */
	       Node *n;
	       (yyval.node) = new_node("namespace");
	       Setattr((yyval.node),"name",(yyvsp[-3].id));
	       Setattr((yyval.node),"alias",(yyvsp[-1].str));
	       n = Swig_symbol_clookup((yyvsp[-1].str),0);
	       if (!n) {
		 Swig_error(cparse_file, cparse_line, "Unknown namespace '%s'\n", SwigType_namestr((yyvsp[-1].str)));
		 (yyval.node) = 0;
	       } else {
		 if (Strcmp(nodeType(n),"namespace") != 0) {
		   Swig_error(cparse_file, cparse_line, "'%s' is not a namespace\n", SwigType_namestr((yyvsp[-1].str)));
		   (yyval.node) = 0;
		 } else {
		   while (Getattr(n,"alias")) {
		     n = Getattr(n,"namespace");
		   }
		   Setattr((yyval.node),"namespace",n);
		   add_symbols((yyval.node));
		   /* Set up a scope alias */
		   Swig_symbol_alias((yyvsp[-3].id),Getattr(n,"symtab"));
		 }
	       }
             }
#line 10589 "CParse/parser.c"
    break;

  case 217: /* cpp_members: cpp_members_builder  */
#line 6500 "CParse/parser.y"
                                  {
		 (yyval.node) = (yyvsp[0].nodebuilder).node;
	       }
#line 10597 "CParse/parser.c"
    break;

  case 218: /* cpp_members: cpp_members_builder DOXYGENSTRING  */
#line 6503 "CParse/parser.y"
                                                   {
		 /* Quietly ignore misplaced doxygen string after a member, like Doxygen does */
		 (yyval.node) = (yyvsp[-1].nodebuilder).node;
		 Delete((yyvsp[0].str));
	       }
#line 10607 "CParse/parser.c"
    break;

  case 219: /* cpp_members: %empty  */
#line 6508 "CParse/parser.y"
                        {
		 (yyval.node) = 0;
	       }
#line 10615 "CParse/parser.c"
    break;

  case 220: /* cpp_members: DOXYGENSTRING  */
#line 6511 "CParse/parser.y"
                               {
		 /* Quietly ignore misplaced doxygen string in empty class, like Doxygen does */
		 (yyval.node) = 0;
		 Delete((yyvsp[0].str));
	       }
#line 10625 "CParse/parser.c"
    break;

  case 221: /* cpp_members: error  */
#line 6516 "CParse/parser.y"
                       {
		 Swig_error(cparse_file, cparse_line, "Syntax error in input(3).\n");
		 Exit(EXIT_FAILURE);
	       }
#line 10634 "CParse/parser.c"
    break;

  case 222: /* cpp_members_builder: cpp_member  */
#line 6522 "CParse/parser.y"
                                 {
	     swig4ada_number_member((yyvsp[0].node));     /* swig4ada */
	     (yyval.nodebuilder).node = (yyval.nodebuilder).last = (yyvsp[0].node);
	   }
#line 10643 "CParse/parser.c"
    break;

  case 223: /* cpp_members_builder: cpp_members_builder cpp_member  */
#line 6526 "CParse/parser.y"
                                                {
	     // Build a linked list in the order specified, but avoiding
	     // a right recursion rule because "Right recursion uses up
	     // space on the Bison stack in proportion to the number of
	     // elements in the sequence".
	     swig4ada_number_member((yyvsp[0].node));     /* swig4ada */
	     if ((yyvsp[0].node)) {
	       if ((yyvsp[-1].nodebuilder).node) {
		 Node *last = (yyvsp[-1].nodebuilder).last;
		 /* Advance to the last sibling. */
		 for (Node *p = last; p; p = nextSibling(p)) {
		   last = p;
		 }
		 set_nextSibling(last, (yyvsp[0].node));
		 set_previousSibling((yyvsp[0].node), last);
		 (yyval.nodebuilder).node = (yyvsp[-1].nodebuilder).node;
	       } else {
		 (yyval.nodebuilder).node = (yyval.nodebuilder).last = (yyvsp[0].node);
	       }
	     } else {
	       (yyval.nodebuilder) = (yyvsp[-1].nodebuilder);
	     }
	   }
#line 10671 "CParse/parser.c"
    break;

  case 225: /* cpp_member_no_dox: cpp_constructor_decl  */
#line 6558 "CParse/parser.y"
                                    { 
                 (yyval.node) = (yyvsp[0].node); 
		 if (extendmode && current_class) {
		   String *symname;
		   symname= make_name((yyval.node),Getattr((yyval.node),"name"), Getattr((yyval.node),"decl"));
		   if (Strcmp(symname,Getattr((yyval.node),"name")) == 0) {
		     /* No renaming operation.  Set name to class name */
		     Delete(yyrename);
		     yyrename = NewString(Getattr(current_class,"sym:name"));
		   } else {
		     Delete(yyrename);
		     yyrename = symname;
		   }
		 }
		 add_symbols((yyval.node));
                 default_arguments((yyval.node));
             }
#line 10693 "CParse/parser.c"
    break;

  case 232: /* cpp_member_no_dox: storage_class idcolon SEMI  */
#line 6581 "CParse/parser.y"
                                          {
		 if ((yyvsp[-2].str) && Strstr((yyvsp[-2].str), "friend"))
		   note_a_friend((yyvsp[-1].str));	/* swig4ada: 'friend Keeper;', which names a class with no key. */
		 (yyval.node) = 0; Delete((yyvsp[-2].str));
	       }
#line 10703 "CParse/parser.c"
    break;

  case 239: /* cpp_member_no_dox: anonymous_bitfield  */
#line 6592 "CParse/parser.y"
                                  { (yyval.node) = 0; }
#line 10709 "CParse/parser.c"
    break;

  case 242: /* cpp_member_no_dox: SEMI  */
#line 6595 "CParse/parser.y"
                    { (yyval.node) = 0; }
#line 10715 "CParse/parser.c"
    break;

  case 244: /* cpp_member: DOXYGENSTRING cpp_member_no_dox  */
#line 6598 "CParse/parser.y"
                                               {
	         (yyval.node) = (yyvsp[0].node);
		 set_comment((yyvsp[0].node), (yyvsp[-1].str));
	     }
#line 10724 "CParse/parser.c"
    break;

  case 245: /* cpp_member: cpp_member_no_dox DOXYGENPOSTSTRING  */
#line 6602 "CParse/parser.y"
                                                   {
	         (yyval.node) = (yyvsp[-1].node);
		 set_comment((yyvsp[-1].node), (yyvsp[0].str));
	     }
#line 10733 "CParse/parser.c"
    break;

  case 246: /* $@13: %empty  */
#line 6606 "CParse/parser.y"
                             {
	       extendmode = 1;
	       if (cplus_mode != CPLUS_PUBLIC) {
		 Swig_error(cparse_file,cparse_line,"%%extend can only be used in a public section\n");
	       }
	     }
#line 10744 "CParse/parser.c"
    break;

  case 247: /* cpp_member: EXTEND LBRACE $@13 cpp_members RBRACE  */
#line 6611 "CParse/parser.y"
                                  {
	       extendmode = 0;
	       (yyval.node) = new_node("extend");
	       mark_nodes_as_extend((yyvsp[-1].node));
	       appendChild((yyval.node), (yyvsp[-1].node));
	     }
#line 10755 "CParse/parser.c"
    break;

  case 248: /* cpp_constructor_decl: storage_class type LPAREN parms RPAREN ctor_end  */
#line 6625 "CParse/parser.y"
                                                                       {
	      /* Cannot be a constructor declaration/definition if parsed as a friend destructor/constructor
	         or a badly declared friend function without return type */
	      int isfriend = Strstr((yyvsp[-5].str), "friend") != NULL;
	      if (!isfriend && (inclass || extendmode)) {
	        String *name = SwigType_templateprefix((yyvsp[-4].type)); /* A constructor can optionally be declared with template parameters before C++20, strip these off */
		SwigType *decl = NewStringEmpty();
		(yyval.node) = new_node("constructor");
		Setattr((yyval.node),"storage",(yyvsp[-5].str));
		Setattr((yyval.node), "name", name);
		Setattr((yyval.node),"parms",(yyvsp[-2].pl));
		SwigType_add_function(decl,(yyvsp[-2].pl));
		Setattr((yyval.node),"decl",decl);
		Setattr((yyval.node),"throws",(yyvsp[0].decl).throws);
		Setattr((yyval.node),"throw",(yyvsp[0].decl).throwf);
		Setattr((yyval.node),"noexcept",(yyvsp[0].decl).nexcept);
		Setattr((yyval.node),"final",(yyvsp[0].decl).final);
		if ((yyvsp[0].decl).constraint_node)
		  Setattr((yyval.node), "constraint", (yyvsp[0].decl).constraint_node);
		if (Len(scanner_ccode)) {
		  String *code = Copy(scanner_ccode);
		  Setattr((yyval.node),"code",code);
		  Delete(code);
		}
		SetFlag((yyval.node),"feature:new");
		if ((yyvsp[0].decl).defarg)
		  Setattr((yyval.node), "value", (yyvsp[0].decl).defarg);
		if ((yyvsp[0].decl).stringdefarg)
		  Setattr((yyval.node), "stringval", (yyvsp[0].decl).stringdefarg);
		if ((yyvsp[0].decl).numdefarg)
		  Setattr((yyval.node), "numval", (yyvsp[0].decl).numdefarg);
	      } else {
		(yyval.node) = 0;
              }
	      Delete((yyvsp[-5].str));
              }
#line 10796 "CParse/parser.c"
    break;

  case 249: /* cpp_destructor_decl: storage_class NOT idtemplate LPAREN parms RPAREN cpp_vend  */
#line 6665 "CParse/parser.y"
                                                                                {
	       String *name = SwigType_templateprefix((yyvsp[-4].str)); /* A destructor can optionally be declared with template parameters before C++20, strip these off */
	       Insert(name, 0, "~");
	       (yyval.node) = new_node("destructor");
	       Setattr((yyval.node), "storage", (yyvsp[-6].str));
	       Setattr((yyval.node), "name", name);
	       Delete(name);
	       if (Len(scanner_ccode)) {
		 String *code = Copy(scanner_ccode);
		 Setattr((yyval.node), "code", code);
		 Delete(code);
	       }
	       {
		 String *decl = NewStringEmpty();
		 SwigType_add_function(decl, (yyvsp[-2].pl));
		 Setattr((yyval.node), "decl", decl);
		 Delete(decl);
	       }
	       Setattr((yyval.node), "throws", (yyvsp[0].dtype).throws);
	       Setattr((yyval.node), "throw", (yyvsp[0].dtype).throwf);
	       Setattr((yyval.node), "noexcept", (yyvsp[0].dtype).nexcept);
	       Setattr((yyval.node), "final", (yyvsp[0].dtype).final);
	       if ((yyvsp[0].dtype).val) {
		 if (Equal((yyvsp[0].dtype).val, "0")) {
		   if (!Strstr((yyvsp[-6].str), "virtual"))
		     Swig_error(cparse_file, cparse_line, "Destructor %s uses a pure specifier but is not virtual.\n", Swig_name_decl((yyval.node)));
		 } else if (!(Equal((yyvsp[0].dtype).val, "delete") || Equal((yyvsp[0].dtype).val, "default"))) {
		   Swig_error(cparse_file, cparse_line, "Destructor %s has an invalid pure specifier, only = 0 is allowed.\n", Swig_name_decl((yyval.node)));
		 }
		 Setattr((yyval.node), "value", (yyvsp[0].dtype).val);
	       }
	       /* TODO: check all storage decl-specifiers are valid */
	       if ((yyvsp[0].dtype).qualifier)
		 Swig_error(cparse_file, cparse_line, "Destructor %s %s cannot have a qualifier.\n", Swig_name_decl((yyval.node)), SwigType_str((yyvsp[0].dtype).qualifier, 0));
	       add_symbols((yyval.node));
	       Delete((yyvsp[-6].str));
	      }
#line 10838 "CParse/parser.c"
    break;

  case 250: /* cpp_conversion_operator: storage_class CONVERSIONOPERATOR type pointer LPAREN parms RPAREN cpp_vend  */
#line 6706 "CParse/parser.y"
                                                                                                     {
                 (yyval.node) = new_node("cdecl");
                 Setattr((yyval.node),"type",(yyvsp[-5].type));
		 Setattr((yyval.node),"name",(yyvsp[-6].str));
		 Setattr((yyval.node),"storage",(yyvsp[-7].str));

		 SwigType_add_function((yyvsp[-4].type),(yyvsp[-2].pl));
		 if ((yyvsp[0].dtype).qualifier) {
		   SwigType_push((yyvsp[-4].type),(yyvsp[0].dtype).qualifier);
		 }
		 if ((yyvsp[0].dtype).val) {
		   Setattr((yyval.node),"value",(yyvsp[0].dtype).val);
		 }
		 Setattr((yyval.node),"refqualifier",(yyvsp[0].dtype).refqualifier);
		 Setattr((yyval.node),"decl",(yyvsp[-4].type));
		 Setattr((yyval.node),"parms",(yyvsp[-2].pl));
		 Setattr((yyval.node),"conversion_operator","1");
		 add_symbols((yyval.node));
		 Delete((yyvsp[-6].str));
		 Delete((yyvsp[-7].str));
              }
#line 10864 "CParse/parser.c"
    break;

  case 251: /* cpp_conversion_operator: storage_class CONVERSIONOPERATOR type AND LPAREN parms RPAREN cpp_vend  */
#line 6727 "CParse/parser.y"
                                                                                        {
		 SwigType *decl;
                 (yyval.node) = new_node("cdecl");
                 Setattr((yyval.node),"type",(yyvsp[-5].type));
		 Setattr((yyval.node),"name",(yyvsp[-6].str));
		 Setattr((yyval.node),"storage",(yyvsp[-7].str));
		 decl = NewStringEmpty();
		 SwigType_add_reference(decl);
		 SwigType_add_function(decl,(yyvsp[-2].pl));
		 if ((yyvsp[0].dtype).qualifier) {
		   SwigType_push(decl,(yyvsp[0].dtype).qualifier);
		 }
		 if ((yyvsp[0].dtype).val) {
		   Setattr((yyval.node),"value",(yyvsp[0].dtype).val);
		 }
		 Setattr((yyval.node),"refqualifier",(yyvsp[0].dtype).refqualifier);
		 Setattr((yyval.node),"decl",decl);
		 Setattr((yyval.node),"parms",(yyvsp[-2].pl));
		 Setattr((yyval.node),"conversion_operator","1");
		 add_symbols((yyval.node));
		 Delete((yyvsp[-6].str));
		 Delete((yyvsp[-7].str));
	       }
#line 10892 "CParse/parser.c"
    break;

  case 252: /* cpp_conversion_operator: storage_class CONVERSIONOPERATOR type LAND LPAREN parms RPAREN cpp_vend  */
#line 6750 "CParse/parser.y"
                                                                                         {
		 SwigType *decl;
                 (yyval.node) = new_node("cdecl");
                 Setattr((yyval.node),"type",(yyvsp[-5].type));
		 Setattr((yyval.node),"name",(yyvsp[-6].str));
		 Setattr((yyval.node),"storage",(yyvsp[-7].str));
		 decl = NewStringEmpty();
		 SwigType_add_rvalue_reference(decl);
		 SwigType_add_function(decl,(yyvsp[-2].pl));
		 if ((yyvsp[0].dtype).qualifier) {
		   SwigType_push(decl,(yyvsp[0].dtype).qualifier);
		 }
		 if ((yyvsp[0].dtype).val) {
		   Setattr((yyval.node),"value",(yyvsp[0].dtype).val);
		 }
		 Setattr((yyval.node),"refqualifier",(yyvsp[0].dtype).refqualifier);
		 Setattr((yyval.node),"decl",decl);
		 Setattr((yyval.node),"parms",(yyvsp[-2].pl));
		 Setattr((yyval.node),"conversion_operator","1");
		 add_symbols((yyval.node));
		 Delete((yyvsp[-6].str));
		 Delete((yyvsp[-7].str));
	       }
#line 10920 "CParse/parser.c"
    break;

  case 253: /* cpp_conversion_operator: storage_class CONVERSIONOPERATOR type pointer AND LPAREN parms RPAREN cpp_vend  */
#line 6774 "CParse/parser.y"
                                                                                                {
		 SwigType *decl;
                 (yyval.node) = new_node("cdecl");
                 Setattr((yyval.node),"type",(yyvsp[-6].type));
		 Setattr((yyval.node),"name",(yyvsp[-7].str));
		 Setattr((yyval.node),"storage",(yyvsp[-8].str));
		 decl = NewStringEmpty();
		 SwigType_add_pointer(decl);
		 SwigType_add_reference(decl);
		 SwigType_add_function(decl,(yyvsp[-2].pl));
		 if ((yyvsp[0].dtype).qualifier) {
		   SwigType_push(decl,(yyvsp[0].dtype).qualifier);
		 }
		 if ((yyvsp[0].dtype).val) {
		   Setattr((yyval.node),"value",(yyvsp[0].dtype).val);
		 }
		 Setattr((yyval.node),"refqualifier",(yyvsp[0].dtype).refqualifier);
		 Setattr((yyval.node),"decl",decl);
		 Setattr((yyval.node),"parms",(yyvsp[-2].pl));
		 Setattr((yyval.node),"conversion_operator","1");
		 add_symbols((yyval.node));
		 Delete((yyvsp[-7].str));
		 Delete((yyvsp[-8].str));
	       }
#line 10949 "CParse/parser.c"
    break;

  case 254: /* cpp_conversion_operator: storage_class CONVERSIONOPERATOR type LPAREN parms RPAREN cpp_vend  */
#line 6799 "CParse/parser.y"
                                                                                   {
		String *t = NewStringEmpty();
		(yyval.node) = new_node("cdecl");
		Setattr((yyval.node),"type",(yyvsp[-4].type));
		Setattr((yyval.node),"name",(yyvsp[-5].str));
		 Setattr((yyval.node),"storage",(yyvsp[-6].str));
		SwigType_add_function(t,(yyvsp[-2].pl));
		if ((yyvsp[0].dtype).qualifier) {
		  SwigType_push(t,(yyvsp[0].dtype).qualifier);
		}
		if ((yyvsp[0].dtype).val) {
		  Setattr((yyval.node),"value",(yyvsp[0].dtype).val);
		}
		Setattr((yyval.node),"refqualifier",(yyvsp[0].dtype).refqualifier);
		Setattr((yyval.node),"decl",t);
		Setattr((yyval.node),"parms",(yyvsp[-2].pl));
		Setattr((yyval.node),"conversion_operator","1");
		add_symbols((yyval.node));
		Delete((yyvsp[-5].str));
		Delete((yyvsp[-6].str));
              }
#line 10975 "CParse/parser.c"
    break;

  case 255: /* cpp_catch_decl: CATCH LPAREN parms RPAREN LBRACE  */
#line 6824 "CParse/parser.y"
                                                  {
                 if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
                 (yyval.node) = 0;
               }
#line 10984 "CParse/parser.c"
    break;

  case 256: /* cpp_static_assert: STATIC_ASSERT LPAREN  */
#line 6832 "CParse/parser.y"
                                         {
                if (skip_balanced('(',')') < 0) Exit(EXIT_FAILURE);
                (yyval.node) = 0;
              }
#line 10993 "CParse/parser.c"
    break;

  case 257: /* cpp_protection_decl: PUBLIC COLON  */
#line 6839 "CParse/parser.y"
                                   { 
                (yyval.node) = new_node("access");
		Setattr((yyval.node),"kind","public");
                cplus_mode = CPLUS_PUBLIC;
              }
#line 11003 "CParse/parser.c"
    break;

  case 258: /* cpp_protection_decl: PRIVATE COLON  */
#line 6846 "CParse/parser.y"
                              { 
                (yyval.node) = new_node("access");
                Setattr((yyval.node),"kind","private");
		cplus_mode = CPLUS_PRIVATE;
	      }
#line 11013 "CParse/parser.c"
    break;

  case 259: /* cpp_protection_decl: PROTECTED COLON  */
#line 6854 "CParse/parser.y"
                                { 
		(yyval.node) = new_node("access");
		Setattr((yyval.node),"kind","protected");
		cplus_mode = CPLUS_PROTECTED;
	      }
#line 11023 "CParse/parser.c"
    break;

  case 270: /* cpp_vend: cpp_const SEMI  */
#line 6877 "CParse/parser.y"
                                { 
                     Clear(scanner_ccode);
                     (yyval.dtype) = (yyvsp[-1].dtype);
               }
#line 11032 "CParse/parser.c"
    break;

  case 271: /* cpp_vend: cpp_const EQUAL definetype SEMI  */
#line 6881 "CParse/parser.y"
                                                 { 
                     Clear(scanner_ccode);
                     (yyval.dtype) = (yyvsp[-3].dtype);
                     (yyval.dtype).val = (yyvsp[-1].dtype).val;
               }
#line 11042 "CParse/parser.c"
    break;

  case 272: /* cpp_vend: cpp_const LBRACE  */
#line 6886 "CParse/parser.y"
                                  { 
                     if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
                     (yyval.dtype) = (yyvsp[-1].dtype);
               }
#line 11051 "CParse/parser.c"
    break;

  case 273: /* anonymous_bitfield: storage_class anon_bitfield_type COLON expr SEMI  */
#line 6893 "CParse/parser.y"
                                                                       {
                   /* swig4ada: A bit-field with no name takes part in the layout of its class, so its line, width
                      and type are noted on the class, for a language module which lays the class out itself, and
                      the number of its place among the members. */
                   if (currentOuterClass) {
                     List *fields = Getattr(currentOuterClass, "anonymous_bitfields");
                     String *field = NewStringf("%d|%s|%s|%d", cparse_line, (yyvsp[-1].dtype).val, (yyvsp[-3].type), swig4ada_next_member());
                     if (!fields) {
                       fields = NewList();
                       Setattr(currentOuterClass, "anonymous_bitfields", fields);
                       Delete(fields);
                       fields = Getattr(currentOuterClass, "anonymous_bitfields");
                     }
                     Append(fields, field);
                     Delete(field);
                   }
                   Delete((yyvsp[-4].str));
                 }
#line 11074 "CParse/parser.c"
    break;

  case 277: /* anon_bitfield_type: idcolon  */
#line 6917 "CParse/parser.y"
                         { (yyval.type) = (yyvsp[0].str); }
#line 11080 "CParse/parser.c"
    break;

  case 278: /* storage_class: storage_class_list  */
#line 6923 "CParse/parser.y"
                                    {
		 String *r = NewStringEmpty();

		 /* Check for invalid combinations. */
		 if (multiple_bits_set((yyvsp[0].intvalue) & (SWIG_STORAGE_CLASS_EXTERN |
					     SWIG_STORAGE_CLASS_STATIC))) {
		   Swig_error(cparse_file, cparse_line, "Storage class can't be both 'static' and 'extern'");
		 }
		 if (multiple_bits_set((yyvsp[0].intvalue) & (SWIG_STORAGE_CLASS_EXTERNC |
					     SWIG_STORAGE_CLASS_EXTERN |
					     SWIG_STORAGE_CLASS_EXTERNCPP))) {
		   Swig_error(cparse_file, cparse_line, "Declaration can only be one of 'extern', 'extern \"C\"' and 'extern \"C++\"'");
		 }

		 if ((yyvsp[0].intvalue) & SWIG_STORAGE_CLASS_TYPEDEF) {
		   Append(r, "typedef ");
		 } else {
		   if ((yyvsp[0].intvalue) & SWIG_STORAGE_CLASS_EXTERNC)
		     Append(r, "externc ");
		   if ((yyvsp[0].intvalue) & (SWIG_STORAGE_CLASS_EXTERN|SWIG_STORAGE_CLASS_EXTERNCPP))
		     Append(r, "extern ");
		   if ((yyvsp[0].intvalue) & SWIG_STORAGE_CLASS_STATIC)
		     Append(r, "static ");
		 }
		 if ((yyvsp[0].intvalue) & SWIG_STORAGE_CLASS_VIRTUAL)
		   Append(r, "virtual ");
		 if ((yyvsp[0].intvalue) & SWIG_STORAGE_CLASS_FRIEND)
		   Append(r, "friend ");
		 if ((yyvsp[0].intvalue) & SWIG_STORAGE_CLASS_EXPLICIT)
		   Append(r, "explicit ");
		 if ((yyvsp[0].intvalue) & SWIG_STORAGE_CLASS_CONSTEXPR)
		   Append(r, "constexpr ");
		 if ((yyvsp[0].intvalue) & SWIG_STORAGE_CLASS_THREAD_LOCAL)
		   Append(r, "thread_local ");
		 if (Len(r) == 0) {
		   Delete(r);
		   (yyval.str) = 0;
		 } else {
		   Chop(r);
		   (yyval.str) = r;
		 }
	       }
#line 11127 "CParse/parser.c"
    break;

  case 279: /* storage_class: %empty  */
#line 6965 "CParse/parser.y"
                        { (yyval.str) = 0; }
#line 11133 "CParse/parser.c"
    break;

  case 281: /* storage_class_list: storage_class_list storage_class_raw  */
#line 6969 "CParse/parser.y"
                                                          {
		  if ((yyvsp[-1].intvalue) & (yyvsp[0].intvalue)) {
		    Swig_error(cparse_file, cparse_line, "Repeated storage class or type specifier '%s'\n", storage_class_string((yyvsp[0].intvalue)));
		  }
		  (yyval.intvalue) = (yyvsp[-1].intvalue) | (yyvsp[0].intvalue);
	       }
#line 11144 "CParse/parser.c"
    break;

  case 282: /* storage_class_raw: EXTERN  */
#line 6977 "CParse/parser.y"
                            { (yyval.intvalue) = SWIG_STORAGE_CLASS_EXTERN; }
#line 11150 "CParse/parser.c"
    break;

  case 283: /* storage_class_raw: EXTERN string  */
#line 6978 "CParse/parser.y"
                               {
		   if (Strcmp((yyvsp[0].str),"C") == 0) {
		     (yyval.intvalue) = SWIG_STORAGE_CLASS_EXTERNC;
		   } else if (Strcmp((yyvsp[0].str),"C++") == 0) {
		     (yyval.intvalue) = SWIG_STORAGE_CLASS_EXTERNCPP;
		   } else {
		     Swig_warning(WARN_PARSE_UNDEFINED_EXTERN,cparse_file, cparse_line,"Unrecognized extern type \"%s\".\n", (yyvsp[0].str));
		     (yyval.intvalue) = 0;
		   }
	       }
#line 11165 "CParse/parser.c"
    break;

  case 284: /* storage_class_raw: STATIC  */
#line 6988 "CParse/parser.y"
                        { (yyval.intvalue) = SWIG_STORAGE_CLASS_STATIC; }
#line 11171 "CParse/parser.c"
    break;

  case 285: /* storage_class_raw: TYPEDEF  */
#line 6989 "CParse/parser.y"
                         { (yyval.intvalue) = SWIG_STORAGE_CLASS_TYPEDEF; }
#line 11177 "CParse/parser.c"
    break;

  case 286: /* storage_class_raw: VIRTUAL  */
#line 6990 "CParse/parser.y"
                         { (yyval.intvalue) = SWIG_STORAGE_CLASS_VIRTUAL; }
#line 11183 "CParse/parser.c"
    break;

  case 287: /* storage_class_raw: FRIEND  */
#line 6991 "CParse/parser.y"
                        { (yyval.intvalue) = SWIG_STORAGE_CLASS_FRIEND; }
#line 11189 "CParse/parser.c"
    break;

  case 288: /* storage_class_raw: EXPLICIT  */
#line 6992 "CParse/parser.y"
                          { (yyval.intvalue) = SWIG_STORAGE_CLASS_EXPLICIT; }
#line 11195 "CParse/parser.c"
    break;

  case 289: /* storage_class_raw: CONSTEXPR  */
#line 6993 "CParse/parser.y"
                           { (yyval.intvalue) = SWIG_STORAGE_CLASS_CONSTEXPR; }
#line 11201 "CParse/parser.c"
    break;

  case 290: /* storage_class_raw: THREAD_LOCAL  */
#line 6994 "CParse/parser.y"
                              { (yyval.intvalue) = SWIG_STORAGE_CLASS_THREAD_LOCAL; }
#line 11207 "CParse/parser.c"
    break;

  case 291: /* parms: rawparms  */
#line 7001 "CParse/parser.y"
                          {
                 Parm *p;
		 (yyval.pl) = (yyvsp[0].pl);
		 p = (yyvsp[0].pl);
                 while (p) {
		   Replace(Getattr(p,"type"),"typename ", "", DOH_REPLACE_ANY);
		   p = nextSibling(p);
                 }
               }
#line 11221 "CParse/parser.c"
    break;

  case 292: /* rawparms: parm  */
#line 7013 "CParse/parser.y"
                       { (yyval.pl) = (yyvsp[0].p); }
#line 11227 "CParse/parser.c"
    break;

  case 293: /* rawparms: parm DOXYGENPOSTSTRING  */
#line 7014 "CParse/parser.y"
                                         {
		  set_comment((yyvsp[-1].p), (yyvsp[0].str));
		  (yyval.pl) = (yyvsp[-1].p);
		}
#line 11236 "CParse/parser.c"
    break;

  case 294: /* rawparms: parm DOXYGENSTRING  */
#line 7018 "CParse/parser.y"
                                     {
		  /* Misplaced doxygen string, attach it to previous parameter, like Doxygen does */
		  set_comment((yyvsp[-1].p), (yyvsp[0].str));
		  (yyval.pl) = (yyvsp[-1].p);
		}
#line 11246 "CParse/parser.c"
    break;

  case 295: /* rawparms: parm COMMA parms  */
#line 7023 "CParse/parser.y"
                                   {
		  if ((yyvsp[0].pl)) {
		    set_nextSibling((yyvsp[-2].p), (yyvsp[0].pl));
		  }
		  (yyval.pl) = (yyvsp[-2].p);
		}
#line 11257 "CParse/parser.c"
    break;

  case 296: /* rawparms: parm DOXYGENPOSTSTRING COMMA parms  */
#line 7029 "CParse/parser.y"
                                                     {
		  if ((yyvsp[0].pl)) {
		    set_nextSibling((yyvsp[-3].p), (yyvsp[0].pl));
		  }
		  set_comment((yyvsp[-3].p), (yyvsp[-2].str));
		  (yyval.pl) = (yyvsp[-3].p);
		}
#line 11269 "CParse/parser.c"
    break;

  case 297: /* rawparms: parm COMMA DOXYGENPOSTSTRING parms  */
#line 7036 "CParse/parser.y"
                                                     {
		  if ((yyvsp[0].pl)) {
		    set_nextSibling((yyvsp[-3].p), (yyvsp[0].pl));
		  }
		  set_comment((yyvsp[-3].p), (yyvsp[-1].str));
		  (yyval.pl) = (yyvsp[-3].p);
		}
#line 11281 "CParse/parser.c"
    break;

  case 298: /* rawparms: %empty  */
#line 7043 "CParse/parser.y"
                         {
		  (yyval.pl) = 0;
		}
#line 11289 "CParse/parser.c"
    break;

  case 299: /* parm_no_dox: rawtype parameter_declarator  */
#line 7048 "CParse/parser.y"
                                               {
                   SwigType_push((yyvsp[-1].type),(yyvsp[0].decl).type);
		   (yyval.p) = NewParmWithoutFileLineInfo((yyvsp[-1].type),(yyvsp[0].decl).id);
		   Setfile((yyval.p),cparse_file);
		   Setline((yyval.p),cparse_line);
		   if ((yyvsp[0].decl).defarg)
		     Setattr((yyval.p), "value", (yyvsp[0].decl).defarg);
		   if ((yyvsp[0].decl).stringdefarg)
		     Setattr((yyval.p), "stringval", (yyvsp[0].decl).stringdefarg);
		   if ((yyvsp[0].decl).numdefarg)
		     Setattr((yyval.p), "numval", (yyvsp[0].decl).numdefarg);
		}
#line 11306 "CParse/parser.c"
    break;

  case 300: /* parm_no_dox: AUTO parameter_declarator  */
#line 7060 "CParse/parser.y"
                                            {
                   /* C++14 generic lambda / C++20 abbreviated function template parm, e.g. 'auto x'.  Placed in parm_no_dox
                    * rather than type_right so it does not collide with the 'storage_class AUTO declarator ...' rules. */
                   SwigType *t = NewString("auto");
                   SwigType_push(t, (yyvsp[0].decl).type);
                   (yyval.p) = NewParmWithoutFileLineInfo(t, (yyvsp[0].decl).id);
                   Setfile((yyval.p), cparse_file);
                   Setline((yyval.p), cparse_line);
                   if ((yyvsp[0].decl).defarg)
                     Setattr((yyval.p), "value", (yyvsp[0].decl).defarg);
                   if ((yyvsp[0].decl).stringdefarg)
                     Setattr((yyval.p), "stringval", (yyvsp[0].decl).stringdefarg);
                   if ((yyvsp[0].decl).numdefarg)
                     Setattr((yyval.p), "numval", (yyvsp[0].decl).numdefarg);
                }
#line 11326 "CParse/parser.c"
    break;

  case 301: /* parm_no_dox: idcolon AUTO parameter_declarator  */
#line 7075 "CParse/parser.y"
                                                    {
                   /* C++20 abbreviated function template with concept type-constraint, e.g. 'Numeric auto x'. */
                   SwigType *t = NewStringf("c(%s)", (yyvsp[-2].str));
                   SwigType_push(t, "auto.");
                   SwigType_push(t, (yyvsp[0].decl).type);
                   (yyval.p) = NewParmWithoutFileLineInfo(t, (yyvsp[0].decl).id);
                   Setfile((yyval.p), cparse_file);
                   Setline((yyval.p), cparse_line);
                   if ((yyvsp[0].decl).defarg)
                     Setattr((yyval.p), "value", (yyvsp[0].decl).defarg);
                   if ((yyvsp[0].decl).stringdefarg)
                     Setattr((yyval.p), "stringval", (yyvsp[0].decl).stringdefarg);
                   if ((yyvsp[0].decl).numdefarg)
                     Setattr((yyval.p), "numval", (yyvsp[0].decl).numdefarg);
                }
#line 11346 "CParse/parser.c"
    break;

  case 302: /* parm_no_dox: type_qualifier AUTO parameter_declarator  */
#line 7090 "CParse/parser.y"
                                                           {
                   /* C++20 abbreviated function template with a CV-qualifier on the auto placeholder, e.g.
                    * 'const auto x', 'const auto& x', 'volatile auto* x'. */
                   SwigType *t = NewString("auto");
                   SwigType_push(t, (yyvsp[-2].str));
                   SwigType_push(t, (yyvsp[0].decl).type);
                   (yyval.p) = NewParmWithoutFileLineInfo(t, (yyvsp[0].decl).id);
                   Setfile((yyval.p), cparse_file);
                   Setline((yyval.p), cparse_line);
                   if ((yyvsp[0].decl).defarg)
                     Setattr((yyval.p), "value", (yyvsp[0].decl).defarg);
                   if ((yyvsp[0].decl).stringdefarg)
                     Setattr((yyval.p), "stringval", (yyvsp[0].decl).stringdefarg);
                   if ((yyvsp[0].decl).numdefarg)
                     Setattr((yyval.p), "numval", (yyvsp[0].decl).numdefarg);
                }
#line 11367 "CParse/parser.c"
    break;

  case 303: /* parm_no_dox: type_qualifier idcolon AUTO parameter_declarator  */
#line 7106 "CParse/parser.y"
                                                                   {
                   /* C++20 abbreviated function template with a CV-qualified type-constraint, e.g. 'const Numeric auto& x'. */
                   SwigType *t = NewStringf("c(%s)", (yyvsp[-2].str));
                   SwigType_push(t, "auto.");
                   SwigType_push(t, (yyvsp[-3].str));
                   SwigType_push(t, (yyvsp[0].decl).type);
                   (yyval.p) = NewParmWithoutFileLineInfo(t, (yyvsp[0].decl).id);
                   Setfile((yyval.p), cparse_file);
                   Setline((yyval.p), cparse_line);
                   if ((yyvsp[0].decl).defarg)
                     Setattr((yyval.p), "value", (yyvsp[0].decl).defarg);
                   if ((yyvsp[0].decl).stringdefarg)
                     Setattr((yyval.p), "stringval", (yyvsp[0].decl).stringdefarg);
                   if ((yyvsp[0].decl).numdefarg)
                     Setattr((yyval.p), "numval", (yyvsp[0].decl).numdefarg);
                }
#line 11388 "CParse/parser.c"
    break;

  case 304: /* parm_no_dox: ELLIPSIS  */
#line 7122 "CParse/parser.y"
                           {
		  SwigType *t = NewString("v(...)");
		  (yyval.p) = NewParmWithoutFileLineInfo(t, 0);
		  Setfile((yyval.p),cparse_file);
		  Setline((yyval.p),cparse_line);
		}
#line 11399 "CParse/parser.c"
    break;

  case 306: /* parm: DOXYGENSTRING parm_no_dox  */
#line 7131 "CParse/parser.y"
                                            {
		  (yyval.p) = (yyvsp[0].p);
		  set_comment((yyvsp[0].p), (yyvsp[-1].str));
		}
#line 11408 "CParse/parser.c"
    break;

  case 307: /* valparms: valparms_builder  */
#line 7137 "CParse/parser.y"
                            {
		 (yyval.p) = (yyvsp[0].pbuilder).parms;
                 for (Parm *p = (yyval.p); p; p = nextSibling(p)) {
		   if (Getattr(p,"type")) {
		     Replace(Getattr(p,"type"),"typename ", "", DOH_REPLACE_ANY);
		   }
                 }
	       }
#line 11421 "CParse/parser.c"
    break;

  case 308: /* valparms: %empty  */
#line 7145 "CParse/parser.y"
                        {
		 (yyval.p) = 0;
	       }
#line 11429 "CParse/parser.c"
    break;

  case 309: /* valparms_builder: valparm  */
#line 7150 "CParse/parser.y"
                           {
		    (yyval.pbuilder).parms = (yyval.pbuilder).last = (yyvsp[0].p);
		  }
#line 11437 "CParse/parser.c"
    break;

  case 310: /* valparms_builder: valparms_builder COMMA valparm  */
#line 7153 "CParse/parser.y"
                                                       {
		    // Build a linked list in the order specified, but avoiding
		    // a right recursion rule because "Right recursion uses up
		    // space on the Bison stack in proportion to the number of
		    // elements in the sequence".
		    set_nextSibling((yyvsp[-2].pbuilder).last, (yyvsp[0].p));
		    (yyval.pbuilder).parms = (yyvsp[-2].pbuilder).parms;
		    (yyval.pbuilder).last = (yyvsp[0].p);
		  }
#line 11451 "CParse/parser.c"
    break;

  case 311: /* valparm: parm  */
#line 7164 "CParse/parser.y"
                      {
		  (yyval.p) = (yyvsp[0].p);
		  {
		    /* We need to make a possible adjustment for integer parameters. */
		    SwigType *type;
		    Node     *n = 0;

		    while (!n) {
		      type = Getattr((yyvsp[0].p),"type");
		      n = Swig_symbol_clookup(type,0);     /* See if we can find a node that matches the typename */
		      if ((n) && (Strcmp(nodeType(n),"cdecl") == 0)) {
			SwigType *decl = Getattr(n,"decl");
			if (!SwigType_isfunction(decl)) {
			  String *value = Getattr(n,"value");
			  if (value) {
			    String *v = Copy(value);
			    Setattr((yyvsp[0].p),"type",v);
			    Delete(v);
			    n = 0;
			  }
			}
		      } else {
			break;
		      }
		    }
		  }

               }
#line 11484 "CParse/parser.c"
    break;

  case 312: /* valparm: valexpr  */
#line 7192 "CParse/parser.y"
                         {
                  (yyval.p) = NewParmWithoutFileLineInfo(0,0);
                  Setfile((yyval.p),cparse_file);
		  Setline((yyval.p),cparse_line);
		  Setattr((yyval.p),"value",(yyvsp[0].dtype).val);
		  if ((yyvsp[0].dtype).stringval) Setattr((yyval.p), "stringval", (yyvsp[0].dtype).stringval);
		  if ((yyvsp[0].dtype).numval) Setattr((yyval.p), "numval", (yyvsp[0].dtype).numval);
               }
#line 11497 "CParse/parser.c"
    break;

  case 313: /* def_args: EQUAL definetype  */
#line 7202 "CParse/parser.y"
                                  { 
                 (yyval.dtype) = (yyvsp[0].dtype);
               }
#line 11505 "CParse/parser.c"
    break;

  case 314: /* def_args: EQUAL definetype LBRACKET  */
#line 7205 "CParse/parser.y"
                                           {
		 if (skip_balanced('[', ']') < 0) Exit(EXIT_FAILURE);
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).type = T_UNKNOWN;
		 (yyval.dtype).val = (yyvsp[-1].dtype).val;
		 Append((yyval.dtype).val, scanner_ccode);
		 Clear(scanner_ccode);
               }
#line 11518 "CParse/parser.c"
    break;

  case 315: /* def_args: EQUAL LBRACE  */
#line 7213 "CParse/parser.y"
                              {
		 if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewString(scanner_ccode);
		 (yyval.dtype).type = T_UNKNOWN;
	       }
#line 11529 "CParse/parser.c"
    break;

  case 316: /* def_args: %empty  */
#line 7219 "CParse/parser.y"
                        {
		 (yyval.dtype) = default_dtype;
                 (yyval.dtype).type = T_UNKNOWN;
               }
#line 11538 "CParse/parser.c"
    break;

  case 317: /* parameter_declarator: declarator def_args  */
#line 7225 "CParse/parser.y"
                                           {
                 (yyval.decl) = (yyvsp[-1].decl);
		 (yyval.decl).defarg = (yyvsp[0].dtype).val;
		 (yyval.decl).stringdefarg = (yyvsp[0].dtype).stringval;
		 (yyval.decl).numdefarg = (yyvsp[0].dtype).numval;
            }
#line 11549 "CParse/parser.c"
    break;

  case 318: /* parameter_declarator: abstract_declarator def_args  */
#line 7231 "CParse/parser.y"
                                           {
	      (yyval.decl) = (yyvsp[-1].decl);
	      (yyval.decl).defarg = (yyvsp[0].dtype).val;
	      (yyval.decl).stringdefarg = (yyvsp[0].dtype).stringval;
	      (yyval.decl).numdefarg = (yyvsp[0].dtype).numval;
            }
#line 11560 "CParse/parser.c"
    break;

  case 319: /* parameter_declarator: def_args  */
#line 7237 "CParse/parser.y"
                       {
	      (yyval.decl) = default_decl;
	      (yyval.decl).defarg = (yyvsp[0].dtype).val;
	      (yyval.decl).stringdefarg = (yyvsp[0].dtype).stringval;
	      (yyval.decl).numdefarg = (yyvsp[0].dtype).numval;
            }
#line 11571 "CParse/parser.c"
    break;

  case 320: /* parameter_declarator: direct_declarator LPAREN parms RPAREN qualifiers_exception_specification  */
#line 7245 "CParse/parser.y"
                                                                                       {
	      SwigType *t;
	      (yyval.decl) = (yyvsp[-4].decl);
	      t = NewStringEmpty();
	      SwigType_add_function(t,(yyvsp[-2].pl));
	      if ((yyvsp[0].dtype).qualifier)
		SwigType_push(t, (yyvsp[0].dtype).qualifier);
	      if ((yyvsp[0].dtype).nexcept)
		SwigType_add_qualifier(t, "noexcept");
	      if (!(yyval.decl).have_parms) {
		(yyval.decl).parms = (yyvsp[-2].pl);
		(yyval.decl).have_parms = 1;
	      }
	      if (!(yyval.decl).type) {
		(yyval.decl).type = t;
	      } else {
		SwigType_push(t, (yyval.decl).type);
		Delete((yyval.decl).type);
		(yyval.decl).type = t;
	      }
	    }
#line 11597 "CParse/parser.c"
    break;

  case 321: /* plain_declarator: declarator  */
#line 7268 "CParse/parser.y"
                              {
                 (yyval.decl) = (yyvsp[0].decl);
		 if (SwigType_isfunction((yyvsp[0].decl).type)) {
		   Delete(SwigType_pop_function((yyvsp[0].decl).type));
		 } else if (SwigType_isarray((yyvsp[0].decl).type)) {
		   SwigType *ta = SwigType_pop_arrays((yyvsp[0].decl).type);
		   if (SwigType_isfunction((yyvsp[0].decl).type)) {
		     Delete(SwigType_pop_function((yyvsp[0].decl).type));
		   } else {
		     (yyval.decl).parms = 0;
		   }
		   SwigType_push((yyvsp[0].decl).type,ta);
		   Delete(ta);
		 } else {
		   (yyval.decl).parms = 0;
		 }
            }
#line 11619 "CParse/parser.c"
    break;

  case 322: /* plain_declarator: abstract_declarator  */
#line 7285 "CParse/parser.y"
                                  {
              (yyval.decl) = (yyvsp[0].decl);
	      if (SwigType_isfunction((yyvsp[0].decl).type)) {
		Delete(SwigType_pop_function((yyvsp[0].decl).type));
	      } else if (SwigType_isarray((yyvsp[0].decl).type)) {
		SwigType *ta = SwigType_pop_arrays((yyvsp[0].decl).type);
		if (SwigType_isfunction((yyvsp[0].decl).type)) {
		  Delete(SwigType_pop_function((yyvsp[0].decl).type));
		} else {
		  (yyval.decl).parms = 0;
		}
		SwigType_push((yyvsp[0].decl).type,ta);
		Delete(ta);
	      } else {
		(yyval.decl).parms = 0;
	      }
            }
#line 11641 "CParse/parser.c"
    break;

  case 323: /* plain_declarator: direct_declarator LPAREN parms RPAREN cv_ref_qualifier  */
#line 7304 "CParse/parser.y"
                                                                     {
	      SwigType *t;
	      (yyval.decl) = (yyvsp[-4].decl);
	      t = NewStringEmpty();
	      SwigType_add_function(t, (yyvsp[-2].pl));
	      if ((yyvsp[0].dtype).qualifier)
	        SwigType_push(t, (yyvsp[0].dtype).qualifier);
	      if (!(yyval.decl).have_parms) {
		(yyval.decl).parms = (yyvsp[-2].pl);
		(yyval.decl).have_parms = 1;
	      }
	      if (!(yyval.decl).type) {
		(yyval.decl).type = t;
	      } else {
		SwigType_push(t, (yyval.decl).type);
		Delete((yyval.decl).type);
		(yyval.decl).type = t;
	      }
	    }
#line 11665 "CParse/parser.c"
    break;

  case 324: /* plain_declarator: %empty  */
#line 7323 "CParse/parser.y"
                     {
	      (yyval.decl) = default_decl;
	    }
#line 11673 "CParse/parser.c"
    break;

  case 325: /* declarator: pointer notso_direct_declarator  */
#line 7328 "CParse/parser.y"
                                              {
              (yyval.decl) = (yyvsp[0].decl);
	      if ((yyval.decl).type) {
		SwigType_push((yyvsp[-1].type),(yyval.decl).type);
		Delete((yyval.decl).type);
	      }
	      (yyval.decl).type = (yyvsp[-1].type);
           }
#line 11686 "CParse/parser.c"
    break;

  case 326: /* declarator: pointer AND notso_direct_declarator  */
#line 7336 "CParse/parser.y"
                                                 {
              (yyval.decl) = (yyvsp[0].decl);
	      SwigType_add_reference((yyvsp[-2].type));
              if ((yyval.decl).type) {
		SwigType_push((yyvsp[-2].type),(yyval.decl).type);
		Delete((yyval.decl).type);
	      }
	      (yyval.decl).type = (yyvsp[-2].type);
           }
#line 11700 "CParse/parser.c"
    break;

  case 327: /* declarator: pointer LAND notso_direct_declarator  */
#line 7345 "CParse/parser.y"
                                                  {
              (yyval.decl) = (yyvsp[0].decl);
	      SwigType_add_rvalue_reference((yyvsp[-2].type));
              if ((yyval.decl).type) {
		SwigType_push((yyvsp[-2].type),(yyval.decl).type);
		Delete((yyval.decl).type);
	      }
	      (yyval.decl).type = (yyvsp[-2].type);
           }
#line 11714 "CParse/parser.c"
    break;

  case 328: /* declarator: direct_declarator  */
#line 7354 "CParse/parser.y"
                               {
              (yyval.decl) = (yyvsp[0].decl);
	      if (!(yyval.decl).type) (yyval.decl).type = NewStringEmpty();
           }
#line 11723 "CParse/parser.c"
    break;

  case 329: /* declarator: AND notso_direct_declarator  */
#line 7358 "CParse/parser.y"
                                         {
	     (yyval.decl) = (yyvsp[0].decl);
	     (yyval.decl).type = NewStringEmpty();
	     SwigType_add_reference((yyval.decl).type);
	     if ((yyvsp[0].decl).type) {
	       SwigType_push((yyval.decl).type,(yyvsp[0].decl).type);
	       Delete((yyvsp[0].decl).type);
	     }
           }
#line 11737 "CParse/parser.c"
    break;

  case 330: /* declarator: LAND notso_direct_declarator  */
#line 7367 "CParse/parser.y"
                                          {
	     /* Introduced in C++11, move operator && */
             /* Adds one S/R conflict */
	     (yyval.decl) = (yyvsp[0].decl);
	     (yyval.decl).type = NewStringEmpty();
	     SwigType_add_rvalue_reference((yyval.decl).type);
	     if ((yyvsp[0].decl).type) {
	       SwigType_push((yyval.decl).type,(yyvsp[0].decl).type);
	       Delete((yyvsp[0].decl).type);
	     }
           }
#line 11753 "CParse/parser.c"
    break;

  case 331: /* declarator: idcolon DSTAR notso_direct_declarator  */
#line 7378 "CParse/parser.y"
                                                   { 
	     SwigType *t = NewStringEmpty();

	     (yyval.decl) = (yyvsp[0].decl);
	     SwigType_add_memberpointer(t,(yyvsp[-2].str));
	     if ((yyval.decl).type) {
	       SwigType_push(t,(yyval.decl).type);
	       Delete((yyval.decl).type);
	     }
	     (yyval.decl).type = t;
	     }
#line 11769 "CParse/parser.c"
    break;

  case 332: /* declarator: pointer idcolon DSTAR notso_direct_declarator  */
#line 7389 "CParse/parser.y"
                                                           { 
	     SwigType *t = NewStringEmpty();
	     (yyval.decl) = (yyvsp[0].decl);
	     SwigType_add_memberpointer(t,(yyvsp[-2].str));
	     SwigType_push((yyvsp[-3].type),t);
	     if ((yyval.decl).type) {
	       SwigType_push((yyvsp[-3].type),(yyval.decl).type);
	       Delete((yyval.decl).type);
	     }
	     (yyval.decl).type = (yyvsp[-3].type);
	     Delete(t);
	   }
#line 11786 "CParse/parser.c"
    break;

  case 333: /* declarator: idcolon DSTAR type_qualifier notso_direct_declarator  */
#line 7404 "CParse/parser.y"
                                                                  {
	     SwigType *t = NewStringEmpty();

	     (yyval.decl) = (yyvsp[0].decl);
	     SwigType_add_memberpointer(t,(yyvsp[-3].str));
	     SwigType_push(t,(yyvsp[-1].str));
	     if ((yyval.decl).type) {
	       SwigType_push(t,(yyval.decl).type);
	       Delete((yyval.decl).type);
	     }
	     (yyval.decl).type = t;
	   }
#line 11803 "CParse/parser.c"
    break;

  case 334: /* declarator: pointer idcolon DSTAR type_qualifier notso_direct_declarator  */
#line 7416 "CParse/parser.y"
                                                                          {
	     SwigType *t = NewStringEmpty();
	     (yyval.decl) = (yyvsp[0].decl);
	     SwigType_add_memberpointer(t,(yyvsp[-3].str));
	     SwigType_push(t,(yyvsp[-1].str));
	     SwigType_push((yyvsp[-4].type),t);
	     if ((yyval.decl).type) {
	       SwigType_push((yyvsp[-4].type),(yyval.decl).type);
	       Delete((yyval.decl).type);
	     }
	     (yyval.decl).type = (yyvsp[-4].type);
	     Delete(t);
	   }
#line 11821 "CParse/parser.c"
    break;

  case 335: /* declarator: pointer idcolon DSTAR AND notso_direct_declarator  */
#line 7429 "CParse/parser.y"
                                                               { 
	     (yyval.decl) = (yyvsp[0].decl);
	     SwigType_add_memberpointer((yyvsp[-4].type),(yyvsp[-3].str));
	     SwigType_add_reference((yyvsp[-4].type));
	     if ((yyval.decl).type) {
	       SwigType_push((yyvsp[-4].type),(yyval.decl).type);
	       Delete((yyval.decl).type);
	     }
	     (yyval.decl).type = (yyvsp[-4].type);
	   }
#line 11836 "CParse/parser.c"
    break;

  case 336: /* declarator: idcolon DSTAR AND notso_direct_declarator  */
#line 7439 "CParse/parser.y"
                                                       { 
	     SwigType *t = NewStringEmpty();
	     (yyval.decl) = (yyvsp[0].decl);
	     SwigType_add_memberpointer(t,(yyvsp[-3].str));
	     SwigType_add_reference(t);
	     if ((yyval.decl).type) {
	       SwigType_push(t,(yyval.decl).type);
	       Delete((yyval.decl).type);
	     } 
	     (yyval.decl).type = t;
	   }
#line 11852 "CParse/parser.c"
    break;

  case 337: /* declarator: pointer ELLIPSIS notso_direct_declarator  */
#line 7453 "CParse/parser.y"
                                                       {
              (yyval.decl) = (yyvsp[0].decl);
	      if ((yyval.decl).type) {
		SwigType_push((yyvsp[-2].type),(yyval.decl).type);
		Delete((yyval.decl).type);
	      }
	      (yyval.decl).type = (yyvsp[-2].type);
	      SwigType_add_variadic((yyval.decl).type);
           }
#line 11866 "CParse/parser.c"
    break;

  case 338: /* declarator: pointer AND ELLIPSIS notso_direct_declarator  */
#line 7462 "CParse/parser.y"
                                                          {
              (yyval.decl) = (yyvsp[0].decl);
	      SwigType_add_reference((yyvsp[-3].type));
              if ((yyval.decl).type) {
		SwigType_push((yyvsp[-3].type),(yyval.decl).type);
		Delete((yyval.decl).type);
	      }
	      (yyval.decl).type = (yyvsp[-3].type);
	      SwigType_add_variadic((yyval.decl).type);
           }
#line 11881 "CParse/parser.c"
    break;

  case 339: /* declarator: pointer LAND ELLIPSIS notso_direct_declarator  */
#line 7472 "CParse/parser.y"
                                                           {
              (yyval.decl) = (yyvsp[0].decl);
	      SwigType_add_rvalue_reference((yyvsp[-3].type));
              if ((yyval.decl).type) {
		SwigType_push((yyvsp[-3].type),(yyval.decl).type);
		Delete((yyval.decl).type);
	      }
	      (yyval.decl).type = (yyvsp[-3].type);
	      SwigType_add_variadic((yyval.decl).type);
           }
#line 11896 "CParse/parser.c"
    break;

  case 340: /* declarator: AND ELLIPSIS notso_direct_declarator  */
#line 7482 "CParse/parser.y"
                                                  {
	     (yyval.decl) = (yyvsp[0].decl);
	     (yyval.decl).type = NewStringEmpty();
	     SwigType_add_reference((yyval.decl).type);
	     SwigType_add_variadic((yyval.decl).type);
	     if ((yyvsp[0].decl).type) {
	       SwigType_push((yyval.decl).type,(yyvsp[0].decl).type);
	       Delete((yyvsp[0].decl).type);
	     }
           }
#line 11911 "CParse/parser.c"
    break;

  case 341: /* declarator: LAND ELLIPSIS notso_direct_declarator  */
#line 7492 "CParse/parser.y"
                                                   {
	     /* Introduced in C++11, move operator && */
             /* Adds one S/R conflict */
	     (yyval.decl) = (yyvsp[0].decl);
	     (yyval.decl).type = NewStringEmpty();
	     SwigType_add_rvalue_reference((yyval.decl).type);
	     SwigType_add_variadic((yyval.decl).type);
	     if ((yyvsp[0].decl).type) {
	       SwigType_push((yyval.decl).type,(yyvsp[0].decl).type);
	       Delete((yyvsp[0].decl).type);
	     }
           }
#line 11928 "CParse/parser.c"
    break;

  case 342: /* declarator: idcolon DSTAR ELLIPSIS notso_direct_declarator  */
#line 7504 "CParse/parser.y"
                                                            {
	     SwigType *t = NewStringEmpty();

	     (yyval.decl) = (yyvsp[0].decl);
	     SwigType_add_memberpointer(t,(yyvsp[-3].str));
	     SwigType_add_variadic(t);
	     if ((yyval.decl).type) {
	       SwigType_push(t,(yyval.decl).type);
	       Delete((yyval.decl).type);
	     }
	     (yyval.decl).type = t;
	     }
#line 11945 "CParse/parser.c"
    break;

  case 343: /* declarator: pointer idcolon DSTAR ELLIPSIS notso_direct_declarator  */
#line 7516 "CParse/parser.y"
                                                                    {
	     SwigType *t = NewStringEmpty();
	     (yyval.decl) = (yyvsp[0].decl);
	     SwigType_add_memberpointer(t,(yyvsp[-3].str));
	     SwigType_add_variadic(t);
	     SwigType_push((yyvsp[-4].type),t);
	     if ((yyval.decl).type) {
	       SwigType_push((yyvsp[-4].type),(yyval.decl).type);
	       Delete((yyval.decl).type);
	     }
	     (yyval.decl).type = (yyvsp[-4].type);
	     Delete(t);
	   }
#line 11963 "CParse/parser.c"
    break;

  case 344: /* declarator: pointer idcolon DSTAR AND ELLIPSIS notso_direct_declarator  */
#line 7529 "CParse/parser.y"
                                                                        {
	     (yyval.decl) = (yyvsp[0].decl);
	     SwigType_add_memberpointer((yyvsp[-5].type),(yyvsp[-4].str));
	     SwigType_add_reference((yyvsp[-5].type));
	     SwigType_add_variadic((yyvsp[-5].type));
	     if ((yyval.decl).type) {
	       SwigType_push((yyvsp[-5].type),(yyval.decl).type);
	       Delete((yyval.decl).type);
	     }
	     (yyval.decl).type = (yyvsp[-5].type);
	   }
#line 11979 "CParse/parser.c"
    break;

  case 345: /* declarator: pointer idcolon DSTAR LAND ELLIPSIS notso_direct_declarator  */
#line 7540 "CParse/parser.y"
                                                                         {
	     (yyval.decl) = (yyvsp[0].decl);
	     SwigType_add_memberpointer((yyvsp[-5].type),(yyvsp[-4].str));
	     SwigType_add_rvalue_reference((yyvsp[-5].type));
	     SwigType_add_variadic((yyvsp[-5].type));
	     if ((yyval.decl).type) {
	       SwigType_push((yyvsp[-5].type),(yyval.decl).type);
	       Delete((yyval.decl).type);
	     }
	     (yyval.decl).type = (yyvsp[-5].type);
	   }
#line 11995 "CParse/parser.c"
    break;

  case 346: /* declarator: idcolon DSTAR AND ELLIPSIS notso_direct_declarator  */
#line 7551 "CParse/parser.y"
                                                                {
	     SwigType *t = NewStringEmpty();
	     (yyval.decl) = (yyvsp[0].decl);
	     SwigType_add_memberpointer(t,(yyvsp[-4].str));
	     SwigType_add_reference(t);
	     SwigType_add_variadic(t);
	     if ((yyval.decl).type) {
	       SwigType_push(t,(yyval.decl).type);
	       Delete((yyval.decl).type);
	     } 
	     (yyval.decl).type = t;
	   }
#line 12012 "CParse/parser.c"
    break;

  case 347: /* declarator: idcolon DSTAR LAND ELLIPSIS notso_direct_declarator  */
#line 7563 "CParse/parser.y"
                                                                 {
	     SwigType *t = NewStringEmpty();
	     (yyval.decl) = (yyvsp[0].decl);
	     SwigType_add_memberpointer(t,(yyvsp[-4].str));
	     SwigType_add_rvalue_reference(t);
	     SwigType_add_variadic(t);
	     if ((yyval.decl).type) {
	       SwigType_push(t,(yyval.decl).type);
	       Delete((yyval.decl).type);
	     } 
	     (yyval.decl).type = t;
	   }
#line 12029 "CParse/parser.c"
    break;

  case 348: /* notso_direct_declarator: idcolon  */
#line 7577 "CParse/parser.y"
                                  {
                /* Note: This is non-standard C.  Template declarator is allowed to follow an identifier */
		 (yyval.decl) = default_decl;
                 (yyval.decl).id = Char((yyvsp[0].str));
                  }
#line 12039 "CParse/parser.c"
    break;

  case 349: /* notso_direct_declarator: NOT idcolon  */
#line 7582 "CParse/parser.y"
                                {
		  (yyval.decl) = default_decl;
                  (yyval.decl).id = Char(NewStringf("~%s",(yyvsp[0].str)));
                  }
#line 12048 "CParse/parser.c"
    break;

  case 350: /* notso_direct_declarator: LPAREN idcolon RPAREN  */
#line 7588 "CParse/parser.y"
                                         {
		  (yyval.decl) = default_decl;
                  (yyval.decl).id = Char((yyvsp[-1].str));
                  }
#line 12057 "CParse/parser.c"
    break;

  case 351: /* notso_direct_declarator: LPAREN pointer notso_direct_declarator RPAREN  */
#line 7600 "CParse/parser.y"
                                                                      {
		    (yyval.decl) = (yyvsp[-1].decl);
		    if ((yyval.decl).type) {
		      SwigType_push((yyvsp[-2].type),(yyval.decl).type);
		      Delete((yyval.decl).type);
		    }
		    (yyval.decl).type = (yyvsp[-2].type);
                  }
#line 12070 "CParse/parser.c"
    break;

  case 352: /* notso_direct_declarator: LPAREN idcolon DSTAR notso_direct_declarator RPAREN  */
#line 7608 "CParse/parser.y"
                                                                            {
		    SwigType *t;
		    (yyval.decl) = (yyvsp[-1].decl);
		    t = NewStringEmpty();
		    SwigType_add_memberpointer(t,(yyvsp[-3].str));
		    if ((yyval.decl).type) {
		      SwigType_push(t,(yyval.decl).type);
		      Delete((yyval.decl).type);
		    }
		    (yyval.decl).type = t;
		    }
#line 12086 "CParse/parser.c"
    break;

  case 353: /* notso_direct_declarator: notso_direct_declarator LBRACKET RBRACKET  */
#line 7619 "CParse/parser.y"
                                                                  { 
		    SwigType *t;
		    (yyval.decl) = (yyvsp[-2].decl);
		    t = NewStringEmpty();
		    SwigType_add_array(t,"");
		    if ((yyval.decl).type) {
		      SwigType_push(t,(yyval.decl).type);
		      Delete((yyval.decl).type);
		    }
		    (yyval.decl).type = t;
                  }
#line 12102 "CParse/parser.c"
    break;

  case 354: /* notso_direct_declarator: notso_direct_declarator LBRACKET expr RBRACKET  */
#line 7630 "CParse/parser.y"
                                                                       { 
		    SwigType *t;
		    (yyval.decl) = (yyvsp[-3].decl);
		    t = NewStringEmpty();
		    SwigType_add_array(t,(yyvsp[-1].dtype).val);
		    if ((yyval.decl).type) {
		      SwigType_push(t,(yyval.decl).type);
		      Delete((yyval.decl).type);
		    }
		    (yyval.decl).type = t;
                  }
#line 12118 "CParse/parser.c"
    break;

  case 355: /* notso_direct_declarator: notso_direct_declarator LPAREN parms RPAREN  */
#line 7641 "CParse/parser.y"
                                                                    {
		    SwigType *t;
                    (yyval.decl) = (yyvsp[-3].decl);
		    t = NewStringEmpty();
		    SwigType_add_function(t,(yyvsp[-1].pl));
		    if (!(yyval.decl).have_parms) {
		      (yyval.decl).parms = (yyvsp[-1].pl);
		      (yyval.decl).have_parms = 1;
		    }
		    if (!(yyval.decl).type) {
		      (yyval.decl).type = t;
		    } else {
		      SwigType_push(t, (yyval.decl).type);
		      Delete((yyval.decl).type);
		      (yyval.decl).type = t;
		    }
		  }
#line 12140 "CParse/parser.c"
    break;

  case 356: /* direct_declarator: idcolon  */
#line 7660 "CParse/parser.y"
                            {
                /* Note: This is non-standard C.  Template declarator is allowed to follow an identifier */
		 (yyval.decl) = default_decl;
                 (yyval.decl).id = Char((yyvsp[0].str));
                  }
#line 12150 "CParse/parser.c"
    break;

  case 357: /* direct_declarator: NOT idcolon  */
#line 7666 "CParse/parser.y"
                                {
		  (yyval.decl) = default_decl;
                  (yyval.decl).id = Char(NewStringf("~%s",(yyvsp[0].str)));
                  }
#line 12159 "CParse/parser.c"
    break;

  case 358: /* direct_declarator: LPAREN pointer direct_declarator RPAREN  */
#line 7679 "CParse/parser.y"
                                                                {
		    (yyval.decl) = (yyvsp[-1].decl);
		    if ((yyval.decl).type) {
		      SwigType_push((yyvsp[-2].type),(yyval.decl).type);
		      Delete((yyval.decl).type);
		    }
		    (yyval.decl).type = (yyvsp[-2].type);
                  }
#line 12172 "CParse/parser.c"
    break;

  case 359: /* direct_declarator: LPAREN pointer direct_declarator type_qualifier RPAREN  */
#line 7691 "CParse/parser.y"
                                                                               {
		    (yyval.decl) = (yyvsp[-2].decl);
		    if ((yyval.decl).type) {
		      SwigType_push((yyval.decl).type,(yyvsp[-1].str));
		      SwigType_push((yyvsp[-3].type),(yyval.decl).type);
		      Delete((yyval.decl).type);
		    }
		    (yyval.decl).type = (yyvsp[-3].type);
                  }
#line 12186 "CParse/parser.c"
    break;

  case 360: /* direct_declarator: LPAREN AND direct_declarator RPAREN  */
#line 7700 "CParse/parser.y"
                                                            {
                    (yyval.decl) = (yyvsp[-1].decl);
		    if (!(yyval.decl).type) {
		      (yyval.decl).type = NewStringEmpty();
		    }
		    SwigType_add_reference((yyval.decl).type);
                  }
#line 12198 "CParse/parser.c"
    break;

  case 361: /* direct_declarator: LPAREN LAND direct_declarator RPAREN  */
#line 7707 "CParse/parser.y"
                                                             {
                    (yyval.decl) = (yyvsp[-1].decl);
		    if (!(yyval.decl).type) {
		      (yyval.decl).type = NewStringEmpty();
		    }
		    SwigType_add_rvalue_reference((yyval.decl).type);
                  }
#line 12210 "CParse/parser.c"
    break;

  case 362: /* direct_declarator: LPAREN idcolon DSTAR declarator RPAREN  */
#line 7714 "CParse/parser.y"
                                                           {
		    SwigType *t;
		    (yyval.decl) = (yyvsp[-1].decl);
		    t = NewStringEmpty();
		    SwigType_add_memberpointer(t,(yyvsp[-3].str));
		    if ((yyval.decl).type) {
		      SwigType_push(t,(yyval.decl).type);
		      Delete((yyval.decl).type);
		    }
		    (yyval.decl).type = t;
		  }
#line 12226 "CParse/parser.c"
    break;

  case 363: /* direct_declarator: LPAREN idcolon DSTAR type_qualifier declarator RPAREN  */
#line 7725 "CParse/parser.y"
                                                                          {
		    SwigType *t;
		    (yyval.decl) = (yyvsp[-1].decl);
		    t = NewStringEmpty();
		    SwigType_add_memberpointer(t, (yyvsp[-4].str));
		    SwigType_push(t, (yyvsp[-2].str));
		    if ((yyval.decl).type) {
		      SwigType_push(t, (yyval.decl).type);
		      Delete((yyval.decl).type);
		    }
		    (yyval.decl).type = t;
		  }
#line 12243 "CParse/parser.c"
    break;

  case 364: /* direct_declarator: LPAREN idcolon DSTAR abstract_declarator RPAREN  */
#line 7737 "CParse/parser.y"
                                                                    {
		    SwigType *t;
		    (yyval.decl) = (yyvsp[-1].decl);
		    t = NewStringEmpty();
		    SwigType_add_memberpointer(t, (yyvsp[-3].str));
		    if ((yyval.decl).type) {
		      SwigType_push(t, (yyval.decl).type);
		      Delete((yyval.decl).type);
		    }
		    (yyval.decl).type = t;
		  }
#line 12259 "CParse/parser.c"
    break;

  case 365: /* direct_declarator: LPAREN idcolon DSTAR type_qualifier abstract_declarator RPAREN  */
#line 7748 "CParse/parser.y"
                                                                                   {
		    SwigType *t;
		    (yyval.decl) = (yyvsp[-1].decl);
		    t = NewStringEmpty();
		    SwigType_add_memberpointer(t, (yyvsp[-4].str));
		    SwigType_push(t, (yyvsp[-2].str));
		    if ((yyval.decl).type) {
		      SwigType_push(t, (yyval.decl).type);
		      Delete((yyval.decl).type);
		    }
		    (yyval.decl).type = t;
		  }
#line 12276 "CParse/parser.c"
    break;

  case 366: /* direct_declarator: direct_declarator LBRACKET RBRACKET  */
#line 7760 "CParse/parser.y"
                                                            { 
		    SwigType *t;
		    (yyval.decl) = (yyvsp[-2].decl);
		    t = NewStringEmpty();
		    SwigType_add_array(t,"");
		    if ((yyval.decl).type) {
		      SwigType_push(t,(yyval.decl).type);
		      Delete((yyval.decl).type);
		    }
		    (yyval.decl).type = t;
                  }
#line 12292 "CParse/parser.c"
    break;

  case 367: /* direct_declarator: direct_declarator LBRACKET expr RBRACKET  */
#line 7771 "CParse/parser.y"
                                                                 { 
		    SwigType *t;
		    (yyval.decl) = (yyvsp[-3].decl);
		    t = NewStringEmpty();
		    SwigType_add_array(t,(yyvsp[-1].dtype).val);
		    if ((yyval.decl).type) {
		      SwigType_push(t,(yyval.decl).type);
		      Delete((yyval.decl).type);
		    }
		    (yyval.decl).type = t;
                  }
#line 12308 "CParse/parser.c"
    break;

  case 368: /* direct_declarator: direct_declarator LPAREN parms RPAREN  */
#line 7782 "CParse/parser.y"
                                                              {
		    SwigType *t;
                    (yyval.decl) = (yyvsp[-3].decl);
		    t = NewStringEmpty();
		    SwigType_add_function(t,(yyvsp[-1].pl));
		    if (!(yyval.decl).have_parms) {
		      (yyval.decl).parms = (yyvsp[-1].pl);
		      (yyval.decl).have_parms = 1;
		    }
		    if (!(yyval.decl).type) {
		      (yyval.decl).type = t;
		    } else {
		      SwigType_push(t, (yyval.decl).type);
		      Delete((yyval.decl).type);
		      (yyval.decl).type = t;
		    }
		  }
#line 12330 "CParse/parser.c"
    break;

  case 369: /* direct_declarator: OPERATOR ID LPAREN parms RPAREN  */
#line 7804 "CParse/parser.y"
                                                   {
		    (yyval.decl) = default_decl;
		    SwigType *t;
		    Append((yyvsp[-4].str), (yyvsp[-3].id));
		    (yyval.decl).id = Char((yyvsp[-4].str));
		    t = NewStringEmpty();
		    SwigType_add_function(t,(yyvsp[-1].pl));
		    (yyval.decl).parms = (yyvsp[-1].pl);
		    (yyval.decl).have_parms = 1;
		    (yyval.decl).type = t;
		  }
#line 12346 "CParse/parser.c"
    break;

  case 370: /* abstract_declarator: pointer variadic_opt  */
#line 7817 "CParse/parser.y"
                                           {
		    (yyval.decl) = default_decl;
		    (yyval.decl).type = (yyvsp[-1].type);
		    if ((yyvsp[0].intvalue)) SwigType_add_variadic((yyval.decl).type);
                  }
#line 12356 "CParse/parser.c"
    break;

  case 371: /* abstract_declarator: pointer direct_abstract_declarator  */
#line 7822 "CParse/parser.y"
                                                       { 
                     (yyval.decl) = (yyvsp[0].decl);
                     SwigType_push((yyvsp[-1].type),(yyvsp[0].decl).type);
		     (yyval.decl).type = (yyvsp[-1].type);
		     Delete((yyvsp[0].decl).type);
                  }
#line 12367 "CParse/parser.c"
    break;

  case 372: /* abstract_declarator: pointer AND variadic_opt  */
#line 7828 "CParse/parser.y"
                                             {
		    (yyval.decl) = default_decl;
		    (yyval.decl).type = (yyvsp[-2].type);
		    SwigType_add_reference((yyval.decl).type);
		    if ((yyvsp[0].intvalue)) SwigType_add_variadic((yyval.decl).type);
		  }
#line 12378 "CParse/parser.c"
    break;

  case 373: /* abstract_declarator: pointer LAND variadic_opt  */
#line 7834 "CParse/parser.y"
                                              {
		    (yyval.decl) = default_decl;
		    (yyval.decl).type = (yyvsp[-2].type);
		    SwigType_add_rvalue_reference((yyval.decl).type);
		    if ((yyvsp[0].intvalue)) SwigType_add_variadic((yyval.decl).type);
		  }
#line 12389 "CParse/parser.c"
    break;

  case 374: /* abstract_declarator: pointer AND direct_abstract_declarator  */
#line 7840 "CParse/parser.y"
                                                           {
		    (yyval.decl) = (yyvsp[0].decl);
		    SwigType_add_reference((yyvsp[-2].type));
		    if ((yyval.decl).type) {
		      SwigType_push((yyvsp[-2].type),(yyval.decl).type);
		      Delete((yyval.decl).type);
		    }
		    (yyval.decl).type = (yyvsp[-2].type);
                  }
#line 12403 "CParse/parser.c"
    break;

  case 375: /* abstract_declarator: pointer LAND direct_abstract_declarator  */
#line 7849 "CParse/parser.y"
                                                            {
		    (yyval.decl) = (yyvsp[0].decl);
		    SwigType_add_rvalue_reference((yyvsp[-2].type));
		    if ((yyval.decl).type) {
		      SwigType_push((yyvsp[-2].type),(yyval.decl).type);
		      Delete((yyval.decl).type);
		    }
		    (yyval.decl).type = (yyvsp[-2].type);
                  }
#line 12417 "CParse/parser.c"
    break;

  case 377: /* abstract_declarator: AND direct_abstract_declarator  */
#line 7859 "CParse/parser.y"
                                                   {
		    (yyval.decl) = (yyvsp[0].decl);
		    (yyval.decl).type = NewStringEmpty();
		    SwigType_add_reference((yyval.decl).type);
		    if ((yyvsp[0].decl).type) {
		      SwigType_push((yyval.decl).type,(yyvsp[0].decl).type);
		      Delete((yyvsp[0].decl).type);
		    }
                  }
#line 12431 "CParse/parser.c"
    break;

  case 378: /* abstract_declarator: LAND direct_abstract_declarator  */
#line 7868 "CParse/parser.y"
                                                    {
		    (yyval.decl) = (yyvsp[0].decl);
		    (yyval.decl).type = NewStringEmpty();
		    SwigType_add_rvalue_reference((yyval.decl).type);
		    if ((yyvsp[0].decl).type) {
		      SwigType_push((yyval.decl).type,(yyvsp[0].decl).type);
		      Delete((yyvsp[0].decl).type);
		    }
                  }
#line 12445 "CParse/parser.c"
    break;

  case 379: /* abstract_declarator: AND variadic_opt  */
#line 7877 "CParse/parser.y"
                                     {
		    (yyval.decl) = default_decl;
                    (yyval.decl).type = NewStringEmpty();
		    SwigType_add_reference((yyval.decl).type);
		    if ((yyvsp[0].intvalue)) SwigType_add_variadic((yyval.decl).type);
                  }
#line 12456 "CParse/parser.c"
    break;

  case 380: /* abstract_declarator: LAND variadic_opt  */
#line 7883 "CParse/parser.y"
                                      {
		    (yyval.decl) = default_decl;
                    (yyval.decl).type = NewStringEmpty();
		    SwigType_add_rvalue_reference((yyval.decl).type);
		    if ((yyvsp[0].intvalue)) SwigType_add_variadic((yyval.decl).type);
                  }
#line 12467 "CParse/parser.c"
    break;

  case 381: /* abstract_declarator: idcolon DSTAR  */
#line 7889 "CParse/parser.y"
                                  { 
		    (yyval.decl) = default_decl;
		    (yyval.decl).type = NewStringEmpty();
                    SwigType_add_memberpointer((yyval.decl).type,(yyvsp[-1].str));
      	          }
#line 12477 "CParse/parser.c"
    break;

  case 382: /* abstract_declarator: idcolon DSTAR type_qualifier  */
#line 7894 "CParse/parser.y"
                                                 {
		    (yyval.decl) = default_decl;
		    (yyval.decl).type = NewStringEmpty();
		    SwigType_add_memberpointer((yyval.decl).type, (yyvsp[-2].str));
		    SwigType_push((yyval.decl).type, (yyvsp[0].str));
		  }
#line 12488 "CParse/parser.c"
    break;

  case 383: /* abstract_declarator: pointer idcolon DSTAR  */
#line 7900 "CParse/parser.y"
                                          { 
		    (yyval.decl) = default_decl;
		    SwigType *t = NewStringEmpty();
                    (yyval.decl).type = (yyvsp[-2].type);
		    SwigType_add_memberpointer(t,(yyvsp[-1].str));
		    SwigType_push((yyval.decl).type,t);
		    Delete(t);
                  }
#line 12501 "CParse/parser.c"
    break;

  case 384: /* abstract_declarator: pointer idcolon DSTAR direct_abstract_declarator  */
#line 7908 "CParse/parser.y"
                                                                     { 
		    (yyval.decl) = (yyvsp[0].decl);
		    SwigType_add_memberpointer((yyvsp[-3].type),(yyvsp[-2].str));
		    if ((yyval.decl).type) {
		      SwigType_push((yyvsp[-3].type),(yyval.decl).type);
		      Delete((yyval.decl).type);
		    }
		    (yyval.decl).type = (yyvsp[-3].type);
                  }
#line 12515 "CParse/parser.c"
    break;

  case 385: /* direct_abstract_declarator: direct_abstract_declarator LBRACKET RBRACKET  */
#line 7919 "CParse/parser.y"
                                                                              { 
		    SwigType *t;
		    (yyval.decl) = (yyvsp[-2].decl);
		    t = NewStringEmpty();
		    SwigType_add_array(t,"");
		    if ((yyval.decl).type) {
		      SwigType_push(t,(yyval.decl).type);
		      Delete((yyval.decl).type);
		    }
		    (yyval.decl).type = t;
                  }
#line 12531 "CParse/parser.c"
    break;

  case 386: /* direct_abstract_declarator: direct_abstract_declarator LBRACKET expr RBRACKET  */
#line 7930 "CParse/parser.y"
                                                                          { 
		    SwigType *t;
		    (yyval.decl) = (yyvsp[-3].decl);
		    t = NewStringEmpty();
		    SwigType_add_array(t,(yyvsp[-1].dtype).val);
		    if ((yyval.decl).type) {
		      SwigType_push(t,(yyval.decl).type);
		      Delete((yyval.decl).type);
		    }
		    (yyval.decl).type = t;
                  }
#line 12547 "CParse/parser.c"
    break;

  case 387: /* direct_abstract_declarator: LBRACKET RBRACKET  */
#line 7941 "CParse/parser.y"
                                      { 
		    (yyval.decl) = default_decl;
		    (yyval.decl).type = NewStringEmpty();
		    SwigType_add_array((yyval.decl).type,"");
                  }
#line 12557 "CParse/parser.c"
    break;

  case 388: /* direct_abstract_declarator: LBRACKET expr RBRACKET  */
#line 7946 "CParse/parser.y"
                                           { 
		    (yyval.decl) = default_decl;
		    (yyval.decl).type = NewStringEmpty();
		    SwigType_add_array((yyval.decl).type,(yyvsp[-1].dtype).val);
		  }
#line 12567 "CParse/parser.c"
    break;

  case 389: /* direct_abstract_declarator: LPAREN abstract_declarator RPAREN  */
#line 7951 "CParse/parser.y"
                                                      {
                    (yyval.decl) = (yyvsp[-1].decl);
		  }
#line 12575 "CParse/parser.c"
    break;

  case 390: /* direct_abstract_declarator: direct_abstract_declarator LPAREN parms RPAREN  */
#line 7954 "CParse/parser.y"
                                                                       {
		    SwigType *t;
                    (yyval.decl) = (yyvsp[-3].decl);
		    {
		      /* swig4ada: 'int (callback_fn) (void *detail)' is a parameter 'callback_fn', and not a function
			 which takes a 'callback_fn' and returns a function. */
		      char *name = swig4ada_name_in_brackets((yyval.decl).id, (yyval.decl).type, (yyval.decl).parms);
		      if (name) {
			(yyval.decl).id = name;
			Delete((yyval.decl).type);
			(yyval.decl).type = 0;
			(yyval.decl).parms = 0;
			(yyval.decl).have_parms = 0;
		      }
		    }
		    t = NewStringEmpty();
                    SwigType_add_function(t,(yyvsp[-1].pl));
		    if (!(yyval.decl).type) {
		      (yyval.decl).type = t;
		    } else {
		      SwigType_push(t,(yyval.decl).type);
		      Delete((yyval.decl).type);
		      (yyval.decl).type = t;
		    }
		    if (!(yyval.decl).have_parms) {
		      (yyval.decl).parms = (yyvsp[-1].pl);
		      (yyval.decl).have_parms = 1;
		    }
		  }
#line 12609 "CParse/parser.c"
    break;

  case 391: /* direct_abstract_declarator: direct_abstract_declarator LPAREN parms RPAREN cv_ref_qualifier  */
#line 7983 "CParse/parser.y"
                                                                                        {
		    SwigType *t;
                    (yyval.decl) = (yyvsp[-4].decl);
		    t = NewStringEmpty();
                    SwigType_add_function(t,(yyvsp[-2].pl));
		    SwigType_push(t, (yyvsp[0].dtype).qualifier);
		    if (!(yyval.decl).type) {
		      (yyval.decl).type = t;
		    } else {
		      SwigType_push(t,(yyval.decl).type);
		      Delete((yyval.decl).type);
		      (yyval.decl).type = t;
		    }
		    if (!(yyval.decl).have_parms) {
		      (yyval.decl).parms = (yyvsp[-2].pl);
		      (yyval.decl).have_parms = 1;
		    }
		  }
#line 12632 "CParse/parser.c"
    break;

  case 392: /* direct_abstract_declarator: LPAREN parms RPAREN  */
#line 8001 "CParse/parser.y"
                                        {
		    (yyval.decl) = default_decl;
                    (yyval.decl).type = NewStringEmpty();
                    SwigType_add_function((yyval.decl).type,(yyvsp[-1].pl));
		    (yyval.decl).parms = (yyvsp[-1].pl);
		    (yyval.decl).have_parms = 1;
                  }
#line 12644 "CParse/parser.c"
    break;

  case 393: /* pointer: pointer STAR type_qualifier  */
#line 8011 "CParse/parser.y"
                                             {
	     (yyval.type) = (yyvsp[-2].type);
             SwigType_add_pointer((yyval.type));
	     SwigType_push((yyval.type),(yyvsp[0].str));
           }
#line 12654 "CParse/parser.c"
    break;

  case 394: /* pointer: pointer STAR  */
#line 8016 "CParse/parser.y"
                              {
	     (yyval.type) = (yyvsp[-1].type);
	     SwigType_add_pointer((yyval.type));
	   }
#line 12663 "CParse/parser.c"
    break;

  case 395: /* pointer: STAR type_qualifier  */
#line 8020 "CParse/parser.y"
                                 {
	     (yyval.type) = NewStringEmpty();
	     SwigType_add_pointer((yyval.type));
	     SwigType_push((yyval.type),(yyvsp[0].str));
           }
#line 12673 "CParse/parser.c"
    break;

  case 396: /* pointer: STAR  */
#line 8025 "CParse/parser.y"
                  {
	     (yyval.type) = NewStringEmpty();
	     SwigType_add_pointer((yyval.type));
           }
#line 12682 "CParse/parser.c"
    break;

  case 397: /* cv_ref_qualifier: type_qualifier  */
#line 8032 "CParse/parser.y"
                                  {
		  (yyval.dtype).qualifier = (yyvsp[0].str);
	       }
#line 12690 "CParse/parser.c"
    break;

  case 398: /* cv_ref_qualifier: type_qualifier ref_qualifier  */
#line 8035 "CParse/parser.y"
                                              {
		  (yyval.dtype).qualifier = (yyvsp[-1].str);
		  (yyval.dtype).refqualifier = (yyvsp[0].str);
		  SwigType_push((yyval.dtype).qualifier, (yyvsp[0].str));
	       }
#line 12700 "CParse/parser.c"
    break;

  case 399: /* cv_ref_qualifier: ref_qualifier  */
#line 8040 "CParse/parser.y"
                               {
		  (yyval.dtype).qualifier = NewStringEmpty();
		  (yyval.dtype).refqualifier = (yyvsp[0].str);
		  SwigType_push((yyval.dtype).qualifier, (yyvsp[0].str));
	       }
#line 12710 "CParse/parser.c"
    break;

  case 400: /* ref_qualifier: AND  */
#line 8047 "CParse/parser.y"
                    {
	          (yyval.str) = NewStringEmpty();
	          SwigType_add_reference((yyval.str));
	       }
#line 12719 "CParse/parser.c"
    break;

  case 401: /* ref_qualifier: LAND  */
#line 8051 "CParse/parser.y"
                      {
	          (yyval.str) = NewStringEmpty();
	          SwigType_add_rvalue_reference((yyval.str));
	       }
#line 12728 "CParse/parser.c"
    break;

  case 402: /* type_qualifier: type_qualifier_raw  */
#line 8057 "CParse/parser.y"
                                    {
	          (yyval.str) = NewStringEmpty();
	          if ((yyvsp[0].id)) SwigType_add_qualifier((yyval.str),(yyvsp[0].id));
               }
#line 12737 "CParse/parser.c"
    break;

  case 403: /* type_qualifier: type_qualifier type_qualifier_raw  */
#line 8061 "CParse/parser.y"
                                                       {
		  (yyval.str) = (yyvsp[-1].str);
	          if ((yyvsp[0].id)) SwigType_add_qualifier((yyval.str),(yyvsp[0].id));
               }
#line 12746 "CParse/parser.c"
    break;

  case 404: /* type_qualifier_raw: CONST_QUAL  */
#line 8067 "CParse/parser.y"
                                 { (yyval.id) = "const"; }
#line 12752 "CParse/parser.c"
    break;

  case 405: /* type_qualifier_raw: VOLATILE  */
#line 8068 "CParse/parser.y"
                               { (yyval.id) = "volatile"; }
#line 12758 "CParse/parser.c"
    break;

  case 406: /* type_qualifier_raw: REGISTER  */
#line 8069 "CParse/parser.y"
                               { (yyval.id) = 0; }
#line 12764 "CParse/parser.c"
    break;

  case 407: /* type: rawtype  */
#line 8075 "CParse/parser.y"
                                    {
                   (yyval.type) = (yyvsp[0].type);
                   Replace((yyval.type),"typename ","", DOH_REPLACE_ANY);
                }
#line 12773 "CParse/parser.c"
    break;

  case 408: /* rawtype: type_qualifier type_right  */
#line 8081 "CParse/parser.y"
                                           {
                   (yyval.type) = (yyvsp[0].type);
	           SwigType_push((yyval.type),(yyvsp[-1].str));
               }
#line 12782 "CParse/parser.c"
    break;

  case 410: /* rawtype: type_right type_qualifier  */
#line 8086 "CParse/parser.y"
                                           {
		  (yyval.type) = (yyvsp[-1].type);
	          SwigType_push((yyval.type),(yyvsp[0].str));
	       }
#line 12791 "CParse/parser.c"
    break;

  case 411: /* rawtype: type_right CONSTEXPR  */
#line 8090 "CParse/parser.y"
                                      {
		  /* swig4ada: the specifiers of a declaration may come in any order, and 'constexpr' after the type is
		     as it is ahead of it. Upstream's grammar has it ahead alone, and took the other for a syntax error,
		     which ended the reading of the header. */
		  (yyval.type) = (yyvsp[-1].type);
		  constexpr_after_type = 1;
	       }
#line 12803 "CParse/parser.c"
    break;

  case 412: /* rawtype: type_qualifier type_right type_qualifier  */
#line 8097 "CParse/parser.y"
                                                                                            {
		  (yyval.type) = (yyvsp[-1].type);
	          SwigType_push((yyval.type),(yyvsp[0].str));
	          SwigType_push((yyval.type),(yyvsp[-2].str));
	       }
#line 12813 "CParse/parser.c"
    break;

  case 413: /* rawtype: rawtype ELLIPSIS  */
#line 8102 "CParse/parser.y"
                                      {
		  (yyval.type) = (yyvsp[-1].type);
		  SwigType_add_variadic((yyval.type));
	       }
#line 12822 "CParse/parser.c"
    break;

  case 417: /* type_right: c_enum_key idcolon  */
#line 8111 "CParse/parser.y"
                                    { (yyval.type) = NewStringf("enum %s", (yyvsp[0].str)); }
#line 12828 "CParse/parser.c"
    break;

  case 418: /* type_right: idcolon  */
#line 8113 "CParse/parser.y"
                                   {
		  (yyval.type) = (yyvsp[0].str);
               }
#line 12836 "CParse/parser.c"
    break;

  case 419: /* type_right: cpptype idcolon  */
#line 8116 "CParse/parser.y"
                                           {
		 (yyval.type) = NewStringf("%s %s", (yyvsp[-1].type), (yyvsp[0].str));
               }
#line 12844 "CParse/parser.c"
    break;

  case 421: /* @14: %empty  */
#line 8122 "CParse/parser.y"
                                      {
		 (yyval.str) = get_raw_text_balanced('(', ')');
	       }
#line 12852 "CParse/parser.c"
    break;

  case 422: /* decltype: DECLTYPE LPAREN @14 decltypeexpr  */
#line 8124 "CParse/parser.y"
                                    {
		 String *expr = (yyvsp[-1].str);
		 if ((yyvsp[0].type)) {
		   (yyval.type) = (yyvsp[0].type);
		 } else {
		   (yyval.type) = NewStringf("decltype%s", expr);
		   /* expr includes parentheses but don't include them in the warning message. */
		   Delitem(expr, 0);
		   Delitem(expr, DOH_END);
		   Swig_warning(WARN_CPP11_DECLTYPE, cparse_file, cparse_line, "Unable to deduce decltype for '%s'.\n", expr);
		 }
		 Delete(expr);
	       }
#line 12870 "CParse/parser.c"
    break;

  case 423: /* decltypeexpr: expr RPAREN  */
#line 8139 "CParse/parser.y"
                             {
		 (yyval.type) = deduce_type(&(yyvsp[-1].dtype));
	       }
#line 12878 "CParse/parser.c"
    break;

  case 424: /* decltypeexpr: error RPAREN  */
#line 8142 "CParse/parser.y"
                              {
		 /* Avoid a parse error if we can't parse the expression
		  * decltype() is applied to.
		  *
		  * Set $$ to 0 here to trigger the decltype rule above to
		  * issue a warning.
		  */
		 (yyval.type) = 0;
		 if (skip_balanced('(',')') < 0) Exit(EXIT_FAILURE);
		 Clear(scanner_ccode);
	       }
#line 12894 "CParse/parser.c"
    break;

  case 425: /* primitive_type: primitive_type_list  */
#line 8155 "CParse/parser.y"
                                     {
		 String *type = (yyvsp[0].ptype).type;
		 if (!type) type = NewString("int");
		 if ((yyvsp[0].ptype).us) {
		   (yyval.type) = NewStringf("%s %s", (yyvsp[0].ptype).us, type);
		   Delete((yyvsp[0].ptype).us);
                   Delete(type);
		 } else {
                   (yyval.type) = type;
		 }
		 if (Cmp((yyval.type),"signed int") == 0) {
		   Delete((yyval.type));
		   (yyval.type) = NewString("int");
                 } else if (Cmp((yyval.type),"signed long") == 0) {
		   Delete((yyval.type));
                   (yyval.type) = NewString("long");
                 } else if (Cmp((yyval.type),"signed short") == 0) {
		   Delete((yyval.type));
		   (yyval.type) = NewString("short");
		 } else if (Cmp((yyval.type),"signed long long") == 0) {
		   Delete((yyval.type));
		   (yyval.type) = NewString("long long");
		 }
               }
#line 12923 "CParse/parser.c"
    break;

  case 427: /* primitive_type_list: type_specifier primitive_type_list  */
#line 8182 "CParse/parser.y"
                                                        {
                    if ((yyvsp[-1].ptype).us && (yyvsp[0].ptype).us) {
		      Swig_error(cparse_file, cparse_line, "Extra %s specifier.\n", (yyvsp[0].ptype).us);
		    }
                    (yyval.ptype) = (yyvsp[0].ptype);
                    if ((yyvsp[-1].ptype).us) (yyval.ptype).us = (yyvsp[-1].ptype).us;
		    if ((yyvsp[-1].ptype).type) {
		      if (!(yyvsp[0].ptype).type) (yyval.ptype).type = (yyvsp[-1].ptype).type;
		      else {
			int err = 0;
			if ((Cmp((yyvsp[-1].ptype).type,"long") == 0)) {
			  if ((Cmp((yyvsp[0].ptype).type,"long") == 0) || (Strncmp((yyvsp[0].ptype).type,"double",6) == 0)) {
			    (yyval.ptype).type = NewStringf("long %s", (yyvsp[0].ptype).type);
			  } else if (Cmp((yyvsp[0].ptype).type,"int") == 0) {
			    (yyval.ptype).type = (yyvsp[-1].ptype).type;
			  } else {
			    err = 1;
			  }
			} else if ((Cmp((yyvsp[-1].ptype).type,"short")) == 0) {
			  if (Cmp((yyvsp[0].ptype).type,"int") == 0) {
			    (yyval.ptype).type = (yyvsp[-1].ptype).type;
			  } else {
			    err = 1;
			  }
			} else if (Cmp((yyvsp[-1].ptype).type,"int") == 0) {
			  (yyval.ptype).type = (yyvsp[0].ptype).type;
			} else if (Cmp((yyvsp[-1].ptype).type,"double") == 0) {
			  if (Cmp((yyvsp[0].ptype).type,"long") == 0) {
			    (yyval.ptype).type = NewString("long double");
			  } else if (Cmp((yyvsp[0].ptype).type,"_Complex") == 0) {
			    (yyval.ptype).type = NewString("double _Complex");
			  } else {
			    err = 1;
			  }
			} else if (Cmp((yyvsp[-1].ptype).type,"float") == 0) {
			  if (Cmp((yyvsp[0].ptype).type,"_Complex") == 0) {
			    (yyval.ptype).type = NewString("float _Complex");
			  } else {
			    err = 1;
			  }
			} else if (Cmp((yyvsp[-1].ptype).type,"_Complex") == 0) {
			  (yyval.ptype).type = NewStringf("%s _Complex", (yyvsp[0].ptype).type);
			} else {
			  err = 1;
			}
			if (err) {
			  Swig_error(cparse_file, cparse_line, "Extra %s specifier.\n", (yyvsp[-1].ptype).type);
			}
		      }
		    }
               }
#line 12979 "CParse/parser.c"
    break;

  case 428: /* type_specifier: TYPE_INT  */
#line 8236 "CParse/parser.y"
                          { 
		    (yyval.ptype).type = NewString("int");
                    (yyval.ptype).us = 0;
               }
#line 12988 "CParse/parser.c"
    break;

  case 429: /* type_specifier: TYPE_SHORT  */
#line 8240 "CParse/parser.y"
                            { 
                    (yyval.ptype).type = NewString("short");
                    (yyval.ptype).us = 0;
                }
#line 12997 "CParse/parser.c"
    break;

  case 430: /* type_specifier: TYPE_LONG  */
#line 8244 "CParse/parser.y"
                           { 
                    (yyval.ptype).type = NewString("long");
                    (yyval.ptype).us = 0;
                }
#line 13006 "CParse/parser.c"
    break;

  case 431: /* type_specifier: TYPE_CHAR  */
#line 8248 "CParse/parser.y"
                           { 
                    (yyval.ptype).type = NewString("char");
                    (yyval.ptype).us = 0;
                }
#line 13015 "CParse/parser.c"
    break;

  case 432: /* type_specifier: TYPE_WCHAR  */
#line 8252 "CParse/parser.y"
                            { 
                    (yyval.ptype).type = NewString("wchar_t");
                    (yyval.ptype).us = 0;
                }
#line 13024 "CParse/parser.c"
    break;

  case 433: /* type_specifier: TYPE_FLOAT  */
#line 8256 "CParse/parser.y"
                            { 
                    (yyval.ptype).type = NewString("float");
                    (yyval.ptype).us = 0;
                }
#line 13033 "CParse/parser.c"
    break;

  case 434: /* type_specifier: TYPE_DOUBLE  */
#line 8260 "CParse/parser.y"
                             { 
                    (yyval.ptype).type = NewString("double");
                    (yyval.ptype).us = 0;
                }
#line 13042 "CParse/parser.c"
    break;

  case 435: /* type_specifier: TYPE_SIGNED  */
#line 8264 "CParse/parser.y"
                             { 
                    (yyval.ptype).us = NewString("signed");
                    (yyval.ptype).type = 0;
                }
#line 13051 "CParse/parser.c"
    break;

  case 436: /* type_specifier: TYPE_UNSIGNED  */
#line 8268 "CParse/parser.y"
                               { 
                    (yyval.ptype).us = NewString("unsigned");
                    (yyval.ptype).type = 0;
                }
#line 13060 "CParse/parser.c"
    break;

  case 437: /* type_specifier: TYPE_COMPLEX  */
#line 8272 "CParse/parser.y"
                              { 
                    (yyval.ptype).type = NewString("_Complex");
                    (yyval.ptype).us = 0;
                }
#line 13069 "CParse/parser.c"
    break;

  case 438: /* type_specifier: TYPE_NON_ISO_INT8  */
#line 8276 "CParse/parser.y"
                                   { 
                    (yyval.ptype).type = NewString("__int8");
                    (yyval.ptype).us = 0;
                }
#line 13078 "CParse/parser.c"
    break;

  case 439: /* type_specifier: TYPE_NON_ISO_INT16  */
#line 8280 "CParse/parser.y"
                                    { 
                    (yyval.ptype).type = NewString("__int16");
                    (yyval.ptype).us = 0;
                }
#line 13087 "CParse/parser.c"
    break;

  case 440: /* type_specifier: TYPE_NON_ISO_INT32  */
#line 8284 "CParse/parser.y"
                                    { 
                    (yyval.ptype).type = NewString("__int32");
                    (yyval.ptype).us = 0;
                }
#line 13096 "CParse/parser.c"
    break;

  case 441: /* type_specifier: TYPE_NON_ISO_INT64  */
#line 8288 "CParse/parser.y"
                                    { 
                    (yyval.ptype).type = NewString("__int64");
                    (yyval.ptype).us = 0;
                }
#line 13105 "CParse/parser.c"
    break;

  case 446: /* deleted_definition: DELETE_KW  */
#line 8303 "CParse/parser.y"
                               {
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = NewString("delete");
		  (yyval.dtype).type = T_STRING;
		}
#line 13115 "CParse/parser.c"
    break;

  case 447: /* explicit_default: DEFAULT  */
#line 8311 "CParse/parser.y"
                           {
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = NewString("default");
		  (yyval.dtype).type = T_STRING;
		}
#line 13125 "CParse/parser.c"
    break;

  case 449: /* ename: %empty  */
#line 8321 "CParse/parser.y"
                         { (yyval.id) = 0; }
#line 13131 "CParse/parser.c"
    break;

  case 456: /* enumlist: enumlist_item  */
#line 8346 "CParse/parser.y"
                                {
		  Setattr((yyvsp[0].node),"_last",(yyvsp[0].node));
		  (yyval.node) = (yyvsp[0].node);
		}
#line 13140 "CParse/parser.c"
    break;

  case 457: /* enumlist: enumlist_item DOXYGENPOSTSTRING  */
#line 8350 "CParse/parser.y"
                                                  {
		  Setattr((yyvsp[-1].node),"_last",(yyvsp[-1].node));
		  set_comment((yyvsp[-1].node), (yyvsp[0].str));
		  (yyval.node) = (yyvsp[-1].node);
		}
#line 13150 "CParse/parser.c"
    break;

  case 458: /* enumlist: enumlist_item DOXYGENSTRING  */
#line 8355 "CParse/parser.y"
                                              {
		  Setattr((yyvsp[-1].node), "_last", (yyvsp[-1].node));
		  /* Misplaced doxygen string, attach it to previous parameter, like Doxygen does */
		  set_comment((yyvsp[-1].node), (yyvsp[0].str));
		  (yyval.node) = (yyvsp[-1].node);
		}
#line 13161 "CParse/parser.c"
    break;

  case 459: /* enumlist: enumlist_item COMMA enumlist  */
#line 8361 "CParse/parser.y"
                                                   {
		  if ((yyvsp[0].node)) {
		    set_nextSibling((yyvsp[-2].node), (yyvsp[0].node));
		    Setattr((yyvsp[-2].node),"_last",Getattr((yyvsp[0].node),"_last"));
		    Setattr((yyvsp[0].node),"_last",NULL);
		  } else {
		    Setattr((yyvsp[-2].node),"_last",(yyvsp[-2].node));
		  }
		  (yyval.node) = (yyvsp[-2].node);
		}
#line 13176 "CParse/parser.c"
    break;

  case 460: /* enumlist: enumlist_item DOXYGENPOSTSTRING COMMA enumlist  */
#line 8371 "CParse/parser.y"
                                                                     {
		  if ((yyvsp[0].node)) {
		    set_nextSibling((yyvsp[-3].node), (yyvsp[0].node));
		    Setattr((yyvsp[-3].node),"_last",Getattr((yyvsp[0].node),"_last"));
		    Setattr((yyvsp[0].node),"_last",NULL);
		  } else {
		    Setattr((yyvsp[-3].node),"_last",(yyvsp[-3].node));
		  }
		  set_comment((yyvsp[-3].node), (yyvsp[-2].str));
		  (yyval.node) = (yyvsp[-3].node);
		}
#line 13192 "CParse/parser.c"
    break;

  case 461: /* enumlist: enumlist_item COMMA DOXYGENPOSTSTRING enumlist  */
#line 8382 "CParse/parser.y"
                                                                     {
		  if ((yyvsp[0].node)) {
		    set_nextSibling((yyvsp[-3].node), (yyvsp[0].node));
		    Setattr((yyvsp[-3].node),"_last",Getattr((yyvsp[0].node),"_last"));
		    Setattr((yyvsp[0].node),"_last",NULL);
		  } else {
		    Setattr((yyvsp[-3].node),"_last",(yyvsp[-3].node));
		  }
		  set_comment((yyvsp[-3].node), (yyvsp[-1].str));
		  (yyval.node) = (yyvsp[-3].node);
		}
#line 13208 "CParse/parser.c"
    break;

  case 462: /* enumlist: optional_ignored_defines  */
#line 8393 "CParse/parser.y"
                                           {
		  (yyval.node) = 0;
		}
#line 13216 "CParse/parser.c"
    break;

  case 463: /* enumlist_item: optional_ignored_defines edecl_with_dox optional_ignored_defines  */
#line 8398 "CParse/parser.y"
                                                                                   {
		  (yyval.node) = (yyvsp[-1].node);
		}
#line 13224 "CParse/parser.c"
    break;

  case 465: /* edecl_with_dox: DOXYGENSTRING edecl  */
#line 8404 "CParse/parser.y"
                                      {
		  (yyval.node) = (yyvsp[0].node);
		  set_comment((yyvsp[0].node), (yyvsp[-1].str));
		}
#line 13233 "CParse/parser.c"
    break;

  case 466: /* edecl: identifier  */
#line 8410 "CParse/parser.y"
                             {
		   SwigType *type = NewSwigType(T_INT);
		   (yyval.node) = new_node("enumitem");
		   Setattr((yyval.node),"name",(yyvsp[0].id));
		   Setattr((yyval.node),"type",type);
		   SetFlag((yyval.node),"feature:immutable");
		   Delete(type);
		 }
#line 13246 "CParse/parser.c"
    break;

  case 467: /* edecl: identifier EQUAL optional_enum_value_defines etype  */
#line 8418 "CParse/parser.y"
                                                                      {
		   /* swig4ada: 'optional_enum_value_defines', for a '#define' which stands ahead of the value. */
		   SwigType *type = NewSwigType((yyvsp[0].dtype).type == T_BOOL ? T_BOOL : ((yyvsp[0].dtype).type == T_CHAR ? T_CHAR : T_INT));
		   (yyval.node) = new_node("enumitem");
		   Setattr((yyval.node),"name",(yyvsp[-3].id));
		   Setattr((yyval.node),"type",type);
		   SetFlag((yyval.node),"feature:immutable");
		   Setattr((yyval.node),"enumvalue", (yyvsp[0].dtype).val);
		   if ((yyvsp[0].dtype).stringval) {
		     Setattr((yyval.node), "enumstringval", (yyvsp[0].dtype).stringval);
		   }
		   if ((yyvsp[0].dtype).numval) {
		     Setattr((yyval.node), "enumnumval", (yyvsp[0].dtype).numval);
		   }
		   Setattr((yyval.node),"value",(yyvsp[-3].id));
		   Delete(type);
                 }
#line 13268 "CParse/parser.c"
    break;

  case 468: /* etype: expr  */
#line 8437 "CParse/parser.y"
                        {
                   (yyval.dtype) = (yyvsp[0].dtype);
		   /* We get T_USER here for a typedef - unfortunately we can't
		    * currently resolve typedefs at this stage of parsing. */
		   if (((yyval.dtype).type != T_INT) && ((yyval.dtype).type != T_UINT) &&
		       ((yyval.dtype).type != T_LONG) && ((yyval.dtype).type != T_ULONG) &&
		       ((yyval.dtype).type != T_LONGLONG) && ((yyval.dtype).type != T_ULONGLONG) &&
		       ((yyval.dtype).type != T_SHORT) && ((yyval.dtype).type != T_USHORT) &&
		       ((yyval.dtype).type != T_SCHAR) && ((yyval.dtype).type != T_UCHAR) &&
		       ((yyval.dtype).type != T_CHAR) && ((yyval.dtype).type != T_BOOL) &&
		       ((yyval.dtype).type != T_UNKNOWN) && ((yyval.dtype).type != T_USER)) {
		     Swig_error(cparse_file,cparse_line,"Type error. Expecting an integral type\n");
		   }
                }
#line 13287 "CParse/parser.c"
    break;

  case 470: /* expr: type  */
#line 8456 "CParse/parser.y"
                      {
		 Node *n;
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = (yyvsp[0].type);
		 (yyval.dtype).type = T_UNKNOWN;
		 {
		   int code = SwigType_type((yyvsp[0].type));     /* swig4ada */
		   if (code != T_USER && code != T_UNKNOWN && code != T_VOID && code != T_STRING && code != T_WSTRING
		       && !SwigType_ispointer((yyvsp[0].type)) && !SwigType_isreference((yyvsp[0].type)) && !SwigType_isrvalue_reference((yyvsp[0].type))
		       && !SwigType_isarray((yyvsp[0].type)) && !SwigType_isqualifier((yyvsp[0].type)) && !SwigType_isfunction((yyvsp[0].type)))
		     (yyval.dtype).standard_type = code;
		 }
		 /* Check if value is in scope */
		 n = Swig_symbol_clookup((yyvsp[0].type),0);
		 if (n) {
                   /* A band-aid for enum values used in expressions. */
                   if (Strcmp(nodeType(n),"enumitem") == 0) {
                     String *q = Swig_symbol_qualified(n);
                     if (q) {
                       (yyval.dtype).val = NewStringf("%s::%s", q, Getattr(n,"name"));
		       (yyval.dtype).type = SwigType_type(Getattr(n, "type"));
                       Delete(q);
                     }
		   } else {
		     SwigType *type = Getattr(n, "type");
		     if (type) {
		       (yyval.dtype).type = SwigType_type(type);
		     }
		   }
		 }
               }
#line 13323 "CParse/parser.c"
    break;

  case 471: /* exprmem: idcolon ARROW ID  */
#line 8490 "CParse/parser.y"
                                  {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s->%s", (yyvsp[-2].str), (yyvsp[0].id));
	       }
#line 13332 "CParse/parser.c"
    break;

  case 472: /* exprmem: exprmem ARROW ID  */
#line 8494 "CParse/parser.y"
                                      {
		 (yyval.dtype) = (yyvsp[-2].dtype);
		 Printf((yyval.dtype).val, "->%s", (yyvsp[0].id));
	       }
#line 13341 "CParse/parser.c"
    break;

  case 473: /* exprmem: idcolon PERIOD ID  */
#line 8498 "CParse/parser.y"
                                   {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s.%s", (yyvsp[-2].str), (yyvsp[0].id));
	       }
#line 13350 "CParse/parser.c"
    break;

  case 474: /* exprmem: exprmem PERIOD ID  */
#line 8502 "CParse/parser.y"
                                       {
		 (yyval.dtype) = (yyvsp[-2].dtype);
		 Printf((yyval.dtype).val, ".%s", (yyvsp[0].id));
	       }
#line 13359 "CParse/parser.c"
    break;

  case 475: /* exprmem: exprmem LPAREN  */
#line 8506 "CParse/parser.y"
                                    {
		 if (skip_balanced('(', ')') < 0) Exit(EXIT_FAILURE);
		 (yyval.dtype) = (yyvsp[-1].dtype);
		 append_expr_from_scanner((yyval.dtype).val);
	       }
#line 13369 "CParse/parser.c"
    break;

  case 476: /* exprmem: type LPAREN  */
#line 8511 "CParse/parser.y"
                             {
		 (yyval.dtype) = default_dtype;
		 if (skip_balanced('(', ')') < 0) Exit(EXIT_FAILURE);

		 String *qty = Swig_symbol_type_qualify((yyvsp[-1].type), 0);
		 if (SwigType_istemplate(qty)) {
		   String *nstr = SwigType_namestr(qty);
		   Delete(qty);
		   qty = nstr;
		 }
		 /* Try to deduce the type - this could be a C++ "constructor
		  * cast" such as `double(4)` or a function call such as
		  * `some_func()`.  In the latter case we get T_USER, but that
		  * is wrong so we map it to T_UNKNOWN until we can actually
		  * deduce the return type of a function call (which is
		  * complicated because the return type can vary between
		  * overloaded forms).
		  */
		 (yyval.dtype).type = SwigType_type(qty);
		 if ((yyval.dtype).type == T_USER) (yyval.dtype).type = T_UNKNOWN;
		 (yyval.dtype).unary_arg_type = 0;

		 (yyval.dtype).val = qty;
		 append_expr_from_scanner((yyval.dtype).val);
	       }
#line 13399 "CParse/parser.c"
    break;

  case 479: /* constraint_or: constraint_or LOR constraint_and  */
#line 8563 "CParse/parser.y"
                                                  {
                    (yyval.node) = Constraint_combine("or", (yyvsp[-2].node), (yyvsp[0].node));
                 }
#line 13407 "CParse/parser.c"
    break;

  case 481: /* constraint_and: constraint_and LAND constraint_primary  */
#line 8569 "CParse/parser.y"
                                                        {
                    (yyval.node) = Constraint_combine("and", (yyvsp[-2].node), (yyvsp[0].node));
                 }
#line 13415 "CParse/parser.c"
    break;

  case 482: /* constraint_primary: idcolon  */
#line 8574 "CParse/parser.y"
                             {
                    /* idcolon's value is a SwigType encoded concept-id (e.g. 'AllNumeric<(T,v.Rest)>'),
                       so it lives on a "type" attribute, not "name". */
                    (yyval.node) = Constraint_new_atom("concept-id");
                    Setattr((yyval.node), "type", (yyvsp[0].str));
                 }
#line 13426 "CParse/parser.c"
    break;

  case 483: /* @15: %empty  */
#line 8580 "CParse/parser.y"
                              {
                    /* Parenthesised primary - opaque captured at the scanner
                     * level so the body can be any C++ expression, not only a
                     * constraint.  This handles forms like '(sizeof(T) <= 4)'
                     * that are valid constraint primaries but not constraint
                     * expressions, and avoids the LALR(1) conflict between
                     * 'LPAREN constraint RPAREN' and an expression alternative.
                     * The captured text retains its surrounding parens. */
                    String *captured;
                    if (skip_balanced('(', ')') < 0) Exit(EXIT_FAILURE);
                    captured = Copy(scanner_ccode);
                    (yyval.node) = Constraint_new_atom("expression");
                    Setattr((yyval.node), "value", captured);
                    Delete(captured);
                 }
#line 13446 "CParse/parser.c"
    break;

  case 484: /* constraint_primary: LPAREN @15  */
#line 8594 "CParse/parser.y"
                         {
                    (yyval.node) = (yyvsp[0].node);
                 }
#line 13454 "CParse/parser.c"
    break;

  case 485: /* constraint_primary: requires_expression  */
#line 8597 "CParse/parser.y"
                                     {
                    (yyval.node) = Constraint_new_atom("requires-expression");
                    appendChild((yyval.node), (yyvsp[0].node));
                 }
#line 13463 "CParse/parser.c"
    break;

  case 486: /* requires_expression: REQUIRES requirement_parameter_list_opt requirement_body  */
#line 8603 "CParse/parser.y"
                                                                               {
                    (yyval.node) = Constraint_new_requires_expression();
                    if ((yyvsp[-1].pl))
                      Setattr((yyval.node), "parms", (yyvsp[-1].pl));
                    {
                      Node *r = (yyvsp[0].node);
                      while (r) {
                        Node *next = nextSibling(r);
                        set_nextSibling(r, 0);
                        set_previousSibling(r, 0);
                        appendChild((yyval.node), r);
                        r = next;
                      }
                    }
                 }
#line 13483 "CParse/parser.c"
    break;

  case 487: /* requirement_parameter_list_opt: LPAREN parms RPAREN  */
#line 8620 "CParse/parser.y"
                                                     {
                    (yyval.pl) = (yyvsp[-1].pl);
                 }
#line 13491 "CParse/parser.c"
    break;

  case 488: /* requirement_parameter_list_opt: %empty  */
#line 8623 "CParse/parser.y"
                        {
                    (yyval.pl) = 0;
                 }
#line 13499 "CParse/parser.c"
    break;

  case 489: /* requirement_body: LBRACE  */
#line 8628 "CParse/parser.y"
                          {
                    if (skip_balanced('{', '}') < 0) Exit(EXIT_FAILURE);
                    (yyval.node) = parse_requirement_seq(scanner_ccode);
                 }
#line 13508 "CParse/parser.c"
    break;

  case 492: /* exprsimple: string  */
#line 8637 "CParse/parser.y"
                        {
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).stringval = (yyvsp[0].str);
		  (yyval.dtype).val = NewStringf("\"%(escape)s\"", (yyvsp[0].str));
		  (yyval.dtype).type = T_STRING;
	       }
#line 13519 "CParse/parser.c"
    break;

  case 493: /* exprsimple: wstring  */
#line 8643 "CParse/parser.y"
                         {
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).stringval = (yyvsp[0].str);
		  (yyval.dtype).val = NewStringf("L\"%(escape)s\"", (yyvsp[0].str));
		  (yyval.dtype).type = T_WSTRING;
	       }
#line 13530 "CParse/parser.c"
    break;

  case 494: /* exprsimple: CHARCONST  */
#line 8649 "CParse/parser.y"
                           {
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = NewStringf("'%(escape)s'", (yyvsp[0].str));
		  if (Len((yyvsp[0].str)) > 1) {
		    /* A multicharacter constant, e.g. 'ab', has type int per the C and
		     * C++ standards (unlike a single-character literal, which has type
		     * char in C++). Its value is implementation-defined. */
		    (yyval.dtype).type = T_INT;
		  } else {
		    (yyval.dtype).stringval = (yyvsp[0].str);
		    (yyval.dtype).type = T_CHAR;
		  }
	       }
#line 13548 "CParse/parser.c"
    break;

  case 495: /* exprsimple: WCHARCONST  */
#line 8662 "CParse/parser.y"
                            {
		  /* swig4ada: the literal is written with its own prefix ('u', 'U', 'u8'), where upstream writes each as
		   * 'L'...'': the Ada module tells a character of UTF-16 or of UTF-32 from a wide one by it. */
		  String *prefix = Getmeta((yyvsp[0].str), "prefix");
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).stringval = (yyvsp[0].str);
		  (yyval.dtype).val = NewStringf("%s'%(escape)s'", (prefix && Len(prefix)) ? Char(prefix) : "L", (yyvsp[0].str));
		  (yyval.dtype).type = T_WCHAR;
	       }
#line 13562 "CParse/parser.c"
    break;

  case 496: /* exprsimple: SIZEOF LPAREN  */
#line 8677 "CParse/parser.y"
                               {
		  if (skip_balanced('(', ')') < 0) Exit(EXIT_FAILURE);
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = NewString("sizeof");
		  append_expr_from_scanner((yyval.dtype).val);
		  (yyval.dtype).type = T_ULONG;
               }
#line 13574 "CParse/parser.c"
    break;

  case 497: /* exprsimple: ALIGNOF LPAREN  */
#line 8685 "CParse/parser.y"
                                {
		  if (skip_balanced('(', ')') < 0) Exit(EXIT_FAILURE);
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = NewString("alignof");
		  append_expr_from_scanner((yyval.dtype).val);
		  (yyval.dtype).type = T_ULONG;
	       }
#line 13586 "CParse/parser.c"
    break;

  case 498: /* exprsimple: NOEXCEPT LPAREN  */
#line 8693 "CParse/parser.y"
                                 {
		  if (skip_balanced('(', ')') < 0) Exit(EXIT_FAILURE);
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = NewString("noexcept");
		  append_expr_from_scanner((yyval.dtype).val);
		  (yyval.dtype).type = T_BOOL;
	       }
#line 13598 "CParse/parser.c"
    break;

  case 499: /* exprsimple: SIZEOF ELLIPSIS LPAREN identifier RPAREN  */
#line 8700 "CParse/parser.y"
                                                          {
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = NewStringf("sizeof...(%s)", (yyvsp[-1].id));
		  (yyval.dtype).type = T_ULONG;
               }
#line 13608 "CParse/parser.c"
    break;

  case 500: /* exprsimple: SIZEOF exprsimple  */
#line 8710 "CParse/parser.y"
                                       {
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = NewStringf("sizeof(%s)", (yyvsp[0].dtype).val);
		  (yyval.dtype).type = T_ULONG;
	       }
#line 13618 "CParse/parser.c"
    break;

  case 503: /* valexpr: requires_expression  */
#line 8728 "CParse/parser.y"
                                     {
		    (yyval.dtype) = default_dtype;
		    (yyval.dtype).val = NewString("");
		    (yyval.dtype).type = T_BOOL;
		    Delete((yyvsp[0].node));
	       }
#line 13629 "CParse/parser.c"
    break;

  case 504: /* valexpr: LPAREN expr RPAREN  */
#line 8736 "CParse/parser.y"
                                                {
	            (yyval.dtype) = default_dtype;
		    (yyval.dtype).val = NewStringf("(%s)",(yyvsp[-1].dtype).val);
		    (yyval.dtype).stringval = Copy((yyvsp[-1].dtype).stringval);
		    (yyval.dtype).numval = Copy((yyvsp[-1].dtype).numval);
		    (yyval.dtype).type = (yyvsp[-1].dtype).type;
		    (yyval.dtype).standard_type = (yyvsp[-1].dtype).standard_type;     /* swig4ada */
	       }
#line 13642 "CParse/parser.c"
    break;

  case 505: /* valexpr: LPAREN expr RPAREN expr  */
#line 8747 "CParse/parser.y"
                                                              {
		 int cast_type_code = SwigType_type((yyvsp[-2].dtype).val);
		 (yyval.dtype) = (yyvsp[0].dtype);
		 (yyval.dtype).unary_arg_type = 0;
		 if ((yyvsp[0].dtype).type != T_STRING) {
		   switch ((yyvsp[-2].dtype).type) {
		     case T_FLOAT:
		     case T_DOUBLE:
		     case T_LONGDOUBLE:
		     case T_FLTCPLX:
		     case T_DBLCPLX:
		       (yyval.dtype).val = NewStringf("(%s)%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val); /* SwigType_str and decimal points don't mix! */
		       break;
		     default:
		       (yyval.dtype).val = NewStringf("(%s) %s", SwigType_str((yyvsp[-2].dtype).val,0), (yyvsp[0].dtype).val);
		       break;
		   }
		   (yyval.dtype).stringval = 0;
		   (yyval.dtype).numval = 0;
		 }
		 /* As well as C-style casts, this grammar rule currently also
		  * matches a binary operator with a LHS in parentheses for
		  * binary operators which also have an unary form, e.g.:
		  *
		  * (6)*7
		  * (6)&7
		  * (6)+7
		  * (6)-7
		  */
		 if (cast_type_code != T_USER && cast_type_code != T_UNKNOWN) {
		   /* $lhs is definitely a type so we know this is a cast. */
		   (yyval.dtype).type = cast_type_code;
		 } else if ((yyvsp[0].dtype).type == 0 || (yyvsp[0].dtype).unary_arg_type == 0) {
		   /* Not one of the cases above, so we know this is a cast. */
		   (yyval.dtype).type = cast_type_code;
		 } else {
		   (yyval.dtype).type = promote((yyvsp[-2].dtype).type, (yyvsp[0].dtype).unary_arg_type);
		 }
 	       }
#line 13686 "CParse/parser.c"
    break;

  case 506: /* valexpr: LPAREN expr pointer RPAREN expr  */
#line 8786 "CParse/parser.y"
                                                                      {
                 (yyval.dtype) = (yyvsp[0].dtype);
		 (yyval.dtype).unary_arg_type = 0;
		 if ((yyvsp[0].dtype).type != T_STRING) {
		   SwigType_push((yyvsp[-3].dtype).val,(yyvsp[-2].type));
		   (yyval.dtype).val = NewStringf("(%s) %s", SwigType_str((yyvsp[-3].dtype).val,0), (yyvsp[0].dtype).val);
		   (yyval.dtype).stringval = 0;
		   (yyval.dtype).numval = 0;
		 }
 	       }
#line 13701 "CParse/parser.c"
    break;

  case 507: /* valexpr: LPAREN expr AND RPAREN expr  */
#line 8796 "CParse/parser.y"
                                                                  {
                 (yyval.dtype) = (yyvsp[0].dtype);
		 (yyval.dtype).unary_arg_type = 0;
		 if ((yyvsp[0].dtype).type != T_STRING) {
		   SwigType_add_reference((yyvsp[-3].dtype).val);
		   (yyval.dtype).val = NewStringf("(%s) %s", SwigType_str((yyvsp[-3].dtype).val,0), (yyvsp[0].dtype).val);
		   (yyval.dtype).stringval = 0;
		   (yyval.dtype).numval = 0;
		 }
 	       }
#line 13716 "CParse/parser.c"
    break;

  case 508: /* valexpr: LPAREN expr LAND RPAREN expr  */
#line 8806 "CParse/parser.y"
                                                                   {
                 (yyval.dtype) = (yyvsp[0].dtype);
		 (yyval.dtype).unary_arg_type = 0;
		 if ((yyvsp[0].dtype).type != T_STRING) {
		   SwigType_add_rvalue_reference((yyvsp[-3].dtype).val);
		   (yyval.dtype).val = NewStringf("(%s) %s", SwigType_str((yyvsp[-3].dtype).val,0), (yyvsp[0].dtype).val);
		   (yyval.dtype).stringval = 0;
		   (yyval.dtype).numval = 0;
		 }
 	       }
#line 13731 "CParse/parser.c"
    break;

  case 509: /* valexpr: LPAREN expr pointer AND RPAREN expr  */
#line 8816 "CParse/parser.y"
                                                                          {
                 (yyval.dtype) = (yyvsp[0].dtype);
		 (yyval.dtype).unary_arg_type = 0;
		 if ((yyvsp[0].dtype).type != T_STRING) {
		   SwigType_push((yyvsp[-4].dtype).val,(yyvsp[-3].type));
		   SwigType_add_reference((yyvsp[-4].dtype).val);
		   (yyval.dtype).val = NewStringf("(%s) %s", SwigType_str((yyvsp[-4].dtype).val,0), (yyvsp[0].dtype).val);
		   (yyval.dtype).stringval = 0;
		   (yyval.dtype).numval = 0;
		 }
 	       }
#line 13747 "CParse/parser.c"
    break;

  case 510: /* valexpr: LPAREN expr pointer LAND RPAREN expr  */
#line 8827 "CParse/parser.y"
                                                                           {
                 (yyval.dtype) = (yyvsp[0].dtype);
		 (yyval.dtype).unary_arg_type = 0;
		 if ((yyvsp[0].dtype).type != T_STRING) {
		   SwigType_push((yyvsp[-4].dtype).val,(yyvsp[-3].type));
		   SwigType_add_rvalue_reference((yyvsp[-4].dtype).val);
		   (yyval.dtype).val = NewStringf("(%s) %s", SwigType_str((yyvsp[-4].dtype).val,0), (yyvsp[0].dtype).val);
		   (yyval.dtype).stringval = 0;
		   (yyval.dtype).numval = 0;
		 }
 	       }
#line 13763 "CParse/parser.c"
    break;

  case 511: /* valexpr: AND expr  */
#line 8838 "CParse/parser.y"
                          {
		 (yyval.dtype) = (yyvsp[0].dtype);
		 (yyval.dtype).val = NewStringf("&%s", (yyvsp[0].dtype).val);
		 (yyval.dtype).stringval = 0;
		 (yyval.dtype).numval = 0;
		 /* Record the type code for expr so we can properly handle
		  * cases such as (6)&7 which get parsed using this rule then
		  * the rule for a C-style cast.
		  */
		 (yyval.dtype).unary_arg_type = (yyvsp[0].dtype).type;
		 switch ((yyval.dtype).type) {
		   case T_CHAR:
		     (yyval.dtype).type = T_STRING;
		     break;
		   case T_WCHAR:
		     (yyval.dtype).type = T_WSTRING;
		     break;
		   default:
		     (yyval.dtype).type = T_POINTER;
		 }
	       }
#line 13789 "CParse/parser.c"
    break;

  case 512: /* valexpr: STAR expr  */
#line 8859 "CParse/parser.y"
                           {
		 (yyval.dtype) = (yyvsp[0].dtype);
		 (yyval.dtype).val = NewStringf("*%s", (yyvsp[0].dtype).val);
		 (yyval.dtype).stringval = 0;
		 (yyval.dtype).numval = 0;
		 /* Record the type code for expr so we can properly handle
		  * cases such as (6)*7 which get parsed using this rule then
		  * the rule for a C-style cast.
		  */
		 (yyval.dtype).unary_arg_type = (yyvsp[0].dtype).type;
		 switch ((yyval.dtype).type) {
		   case T_STRING:
		     (yyval.dtype).type = T_CHAR;
		     break;
		   case T_WSTRING:
		     (yyval.dtype).type = T_WCHAR;
		     break;
		   default:
		     (yyval.dtype).type = T_UNKNOWN;
		 }
	       }
#line 13815 "CParse/parser.c"
    break;

  case 523: /* exprcompound: expr PLUS expr  */
#line 8894 "CParse/parser.y"
                                          {
		 (yyval.dtype) = default_dtype;
		 if ((yyvsp[-2].dtype).val && Char((yyvsp[-2].dtype).val)[0] == '(' && (yyvsp[-2].dtype).standard_type) {
		   /* swig4ada: a standard type in brackets is a cast of the operand with its sign, of that type. */
		   (yyval.dtype).val = NewStringf("%s +%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		   (yyval.dtype).type = (yyvsp[-2].dtype).standard_type;
		 } else {
		   (yyval.dtype).val = NewStringf("%s+%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		   (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
		 }
	       }
#line 13831 "CParse/parser.c"
    break;

  case 524: /* exprcompound: expr MINUS expr  */
#line 8905 "CParse/parser.y"
                                           {
		 (yyval.dtype) = default_dtype;
		 if ((yyvsp[-2].dtype).val && Char((yyvsp[-2].dtype).val)[0] == '(' && (yyvsp[-2].dtype).standard_type) {
		   /* swig4ada: likewise. */
		   (yyval.dtype).val = NewStringf("%s -%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		   (yyval.dtype).type = (yyvsp[-2].dtype).standard_type;
		 } else {
		   (yyval.dtype).val = NewStringf("%s-%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		   (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
		 }
	       }
#line 13847 "CParse/parser.c"
    break;

  case 525: /* exprcompound: expr STAR expr  */
#line 8916 "CParse/parser.y"
                                          {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s*%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
	       }
#line 13857 "CParse/parser.c"
    break;

  case 526: /* exprcompound: expr SLASH expr  */
#line 8921 "CParse/parser.y"
                                           {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s/%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
	       }
#line 13867 "CParse/parser.c"
    break;

  case 527: /* exprcompound: expr MODULO expr  */
#line 8926 "CParse/parser.y"
                                            {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s%%%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
	       }
#line 13877 "CParse/parser.c"
    break;

  case 528: /* exprcompound: expr AND expr  */
#line 8931 "CParse/parser.y"
                                         {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s&%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
	       }
#line 13887 "CParse/parser.c"
    break;

  case 529: /* exprcompound: expr OR expr  */
#line 8936 "CParse/parser.y"
                                        {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s|%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
	       }
#line 13897 "CParse/parser.c"
    break;

  case 530: /* exprcompound: expr XOR expr  */
#line 8941 "CParse/parser.y"
                                         {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s^%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
	       }
#line 13907 "CParse/parser.c"
    break;

  case 531: /* exprcompound: expr LSHIFT expr  */
#line 8946 "CParse/parser.y"
                                            {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s << %s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 13917 "CParse/parser.c"
    break;

  case 532: /* exprcompound: expr RSHIFT expr  */
#line 8951 "CParse/parser.y"
                                            {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s >> %s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 13927 "CParse/parser.c"
    break;

  case 533: /* exprcompound: expr LAND expr  */
#line 8956 "CParse/parser.y"
                                          {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s&&%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 13937 "CParse/parser.c"
    break;

  case 534: /* exprcompound: expr LOR expr  */
#line 8961 "CParse/parser.y"
                                         {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s||%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 13947 "CParse/parser.c"
    break;

  case 535: /* exprcompound: expr EQUALTO expr  */
#line 8966 "CParse/parser.y"
                                             {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s==%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 13957 "CParse/parser.c"
    break;

  case 536: /* exprcompound: expr NOTEQUALTO expr  */
#line 8971 "CParse/parser.y"
                                                {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s!=%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 13967 "CParse/parser.c"
    break;

  case 537: /* exprcompound: LPAREN expr GREATERTHAN expr RPAREN  */
#line 8980 "CParse/parser.y"
                                                               {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("(%s > %s)", (yyvsp[-3].dtype).val, (yyvsp[-1].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 13977 "CParse/parser.c"
    break;

  case 538: /* exprcompound: LPAREN exprsimple LESSTHAN expr RPAREN  */
#line 8991 "CParse/parser.y"
                                                                  {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("(%s < %s)", (yyvsp[-3].dtype).val, (yyvsp[-1].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 13987 "CParse/parser.c"
    break;

  case 539: /* exprcompound: expr GREATERTHANOREQUALTO expr  */
#line 8996 "CParse/parser.y"
                                                          {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s >= %s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 13997 "CParse/parser.c"
    break;

  case 540: /* exprcompound: expr LESSTHANOREQUALTO expr  */
#line 9001 "CParse/parser.y"
                                                       {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s <= %s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 14007 "CParse/parser.c"
    break;

  case 541: /* exprcompound: expr PLUS ELLIPSIS  */
#line 9018 "CParse/parser.y"
                                         {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s+...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 14017 "CParse/parser.c"
    break;

  case 542: /* exprcompound: expr MINUS ELLIPSIS  */
#line 9023 "CParse/parser.y"
                                          {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s-...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 14027 "CParse/parser.c"
    break;

  case 543: /* exprcompound: expr STAR ELLIPSIS  */
#line 9028 "CParse/parser.y"
                                         {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s*...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 14037 "CParse/parser.c"
    break;

  case 544: /* exprcompound: expr SLASH ELLIPSIS  */
#line 9033 "CParse/parser.y"
                                          {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s/...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 14047 "CParse/parser.c"
    break;

  case 545: /* exprcompound: expr MODULO ELLIPSIS  */
#line 9038 "CParse/parser.y"
                                           {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s%%...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 14057 "CParse/parser.c"
    break;

  case 546: /* exprcompound: expr AND ELLIPSIS  */
#line 9043 "CParse/parser.y"
                                        {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s&...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 14067 "CParse/parser.c"
    break;

  case 547: /* exprcompound: expr OR ELLIPSIS  */
#line 9048 "CParse/parser.y"
                                       {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s|...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 14077 "CParse/parser.c"
    break;

  case 548: /* exprcompound: expr XOR ELLIPSIS  */
#line 9053 "CParse/parser.y"
                                        {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s^...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 14087 "CParse/parser.c"
    break;

  case 549: /* exprcompound: expr LSHIFT ELLIPSIS  */
#line 9058 "CParse/parser.y"
                                           {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s << ...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 14097 "CParse/parser.c"
    break;

  case 550: /* exprcompound: expr RSHIFT ELLIPSIS  */
#line 9063 "CParse/parser.y"
                                           {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s >> ...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 14107 "CParse/parser.c"
    break;

  case 551: /* exprcompound: expr LAND ELLIPSIS  */
#line 9068 "CParse/parser.y"
                                         {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s&&...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 14117 "CParse/parser.c"
    break;

  case 552: /* exprcompound: expr LOR ELLIPSIS  */
#line 9073 "CParse/parser.y"
                                        {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s||...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 14127 "CParse/parser.c"
    break;

  case 553: /* exprcompound: expr EQUALTO ELLIPSIS  */
#line 9078 "CParse/parser.y"
                                            {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s==...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 14137 "CParse/parser.c"
    break;

  case 554: /* exprcompound: expr NOTEQUALTO ELLIPSIS  */
#line 9083 "CParse/parser.y"
                                               {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s!=...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 14147 "CParse/parser.c"
    break;

  case 555: /* exprcompound: LPAREN expr GREATERTHAN ELLIPSIS RPAREN  */
#line 9092 "CParse/parser.y"
                                                              {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("(%s > ...)", (yyvsp[-3].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 14157 "CParse/parser.c"
    break;

  case 556: /* exprcompound: LPAREN exprsimple LESSTHAN ELLIPSIS RPAREN  */
#line 9102 "CParse/parser.y"
                                                                 {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("(%s < %s)", (yyvsp[-3].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 14167 "CParse/parser.c"
    break;

  case 557: /* exprcompound: expr GREATERTHANOREQUALTO ELLIPSIS  */
#line 9107 "CParse/parser.y"
                                                         {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s >= ...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 14177 "CParse/parser.c"
    break;

  case 558: /* exprcompound: expr LESSTHANOREQUALTO ELLIPSIS  */
#line 9112 "CParse/parser.y"
                                                      {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s <= ...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 14187 "CParse/parser.c"
    break;

  case 559: /* exprcompound: expr LESSEQUALGREATER expr  */
#line 9118 "CParse/parser.y"
                                                      {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s <=> %s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 /* `<=>` returns one of `std::strong_ordering`,
		  * `std::partial_ordering` or `std::weak_ordering`.  The main
		  * thing to do with the return value in this context is to
		  * compare it with another ordering of the same type or
		  * with a literal 0.  We set .type = T_USER here which does
		  * what we want for the comparison operators, and also means
		  * that deduce_type() won't deduce a type for this (which is
		  * better than it deducing the wrong type).
		  */
		 (yyval.dtype).type = T_USER;
		 (yyval.dtype).unary_arg_type = 0;
	       }
#line 14207 "CParse/parser.c"
    break;

  case 560: /* exprcompound: expr QUESTIONMARK expr COLON expr  */
#line 9133 "CParse/parser.y"
                                                                                           {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s?%s:%s", (yyvsp[-4].dtype).val, (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 /* This may not be exactly right, but is probably good enough
		  * for the purposes of parsing constant expressions. */
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type, (yyvsp[0].dtype).type);
	       }
#line 14219 "CParse/parser.c"
    break;

  case 561: /* exprcompound: MINUS expr  */
#line 9140 "CParse/parser.y"
                                             {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("-%s",(yyvsp[0].dtype).val);
		 if ((yyvsp[0].dtype).numval) {
		   switch ((yyvsp[0].dtype).type) {
		     case T_CHAR: // Unsigned on some architectures.
		     case T_UCHAR:
		     case T_USHORT:
		     case T_UINT:
		     case T_ULONG:
		     case T_ULONGLONG:
		       // Avoid negative numval with an unsigned type.
		       break;
		     default:
		       (yyval.dtype).numval = NewStringf("-%s", (yyvsp[0].dtype).numval);
		       break;
		   }
		   Delete((yyvsp[0].dtype).numval);
		 }
		 (yyval.dtype).type = promote_type((yyvsp[0].dtype).type);
		 /* Record the type code for expr so we can properly handle
		  * cases such as (6)-7 which get parsed using this rule then
		  * the rule for a C-style cast.
		  */
		 (yyval.dtype).unary_arg_type = (yyvsp[0].dtype).type;
	       }
#line 14250 "CParse/parser.c"
    break;

  case 562: /* exprcompound: PLUS expr  */
#line 9166 "CParse/parser.y"
                                            {
		 (yyval.dtype) = default_dtype;
                 (yyval.dtype).val = NewStringf("+%s",(yyvsp[0].dtype).val);
		 (yyval.dtype).numval = (yyvsp[0].dtype).numval;
		 (yyval.dtype).type = promote_type((yyvsp[0].dtype).type);
		 /* Record the type code for expr so we can properly handle
		  * cases such as (6)+7 which get parsed using this rule then
		  * the rule for a C-style cast.
		  */
		 (yyval.dtype).unary_arg_type = (yyvsp[0].dtype).type;
	       }
#line 14266 "CParse/parser.c"
    break;

  case 563: /* exprcompound: NOT expr  */
#line 9177 "CParse/parser.y"
                              {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("~%s",(yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[0].dtype).type);
	       }
#line 14276 "CParse/parser.c"
    break;

  case 564: /* exprcompound: LNOT expr  */
#line 9182 "CParse/parser.y"
                               {
		 (yyval.dtype) = default_dtype;
                 (yyval.dtype).val = NewStringf("!%s", (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 14286 "CParse/parser.c"
    break;

  case 565: /* variadic_opt: ELLIPSIS  */
#line 9189 "CParse/parser.y"
                         {
		(yyval.intvalue) = 1;
	      }
#line 14294 "CParse/parser.c"
    break;

  case 566: /* variadic_opt: %empty  */
#line 9192 "CParse/parser.y"
                       {
	        (yyval.intvalue) = 0;
	      }
#line 14302 "CParse/parser.c"
    break;

  case 568: /* $@16: %empty  */
#line 9200 "CParse/parser.y"
                        { inherit_list = 1; }
#line 14308 "CParse/parser.c"
    break;

  case 569: /* raw_inherit: COLON $@16 base_list  */
#line 9200 "CParse/parser.y"
                                                        { (yyval.bases) = (yyvsp[0].bases); inherit_list = 0; }
#line 14314 "CParse/parser.c"
    break;

  case 570: /* raw_inherit: %empty  */
#line 9201 "CParse/parser.y"
                         { (yyval.bases) = 0; }
#line 14320 "CParse/parser.c"
    break;

  case 571: /* base_list: base_specifier  */
#line 9204 "CParse/parser.y"
                                {
		   Hash *list = NewHash();
		   Node *base = (yyvsp[0].node);
		   Node *name = Getattr(base,"name");
		   List *lpublic = NewList();
		   List *lprotected = NewList();
		   List *lprivate = NewList();
		   List *lvirtual = NewList();     /* swig4ada */
		   Setattr(list,"public",lpublic);
		   Setattr(list,"protected",lprotected);
		   Setattr(list,"private",lprivate);
		   Setattr(list,"virtual",lvirtual);
		   Delete(lpublic);
		   Delete(lprotected);
		   Delete(lprivate);
		   Delete(lvirtual);
		   Append(Getattr(list,Getattr(base,"access")),name);
		   if (Getattr(base,"virtual"))
		     Append(Getattr(list,"virtual"),name);
	           (yyval.bases) = list;
               }
#line 14346 "CParse/parser.c"
    break;

  case 572: /* base_list: base_list COMMA base_specifier  */
#line 9226 "CParse/parser.y"
                                                    {
		   Hash *list = (yyvsp[-2].bases);
		   Node *base = (yyvsp[0].node);
		   Node *name = Getattr(base,"name");
		   Append(Getattr(list,Getattr(base,"access")),name);
		   if (Getattr(base,"virtual"))     /* swig4ada */
		     Append(Getattr(list,"virtual"),name);
                   (yyval.bases) = list;
               }
#line 14360 "CParse/parser.c"
    break;

  case 573: /* @17: %empty  */
#line 9237 "CParse/parser.y"
                                       {
		 (yyval.intvalue) = cparse_line;
	       }
#line 14368 "CParse/parser.c"
    break;

  case 574: /* base_specifier: opt_virtual @17 idcolon variadic_opt  */
#line 9239 "CParse/parser.y"
                                            {
		 (yyval.node) = NewHash();
		 Setfile((yyval.node), cparse_file);
		 Setline((yyval.node), (yyvsp[-2].intvalue));
		 Setattr((yyval.node), "name", (yyvsp[-1].str));
		 Setfile((yyvsp[-1].str), cparse_file);
		 Setline((yyvsp[-1].str), (yyvsp[-2].intvalue));
                 if (last_cpptype && (Strcmp(last_cpptype,"struct") != 0)) {
		   Setattr((yyval.node),"access","private");
		   Swig_warning(WARN_PARSE_NO_ACCESS, Getfile((yyval.node)), Getline((yyval.node)), "No access specifier given for base class '%s' (ignored).\n", SwigType_namestr((yyvsp[-1].str)));
                 } else {
		   Setattr((yyval.node),"access","public");
		 }
		 if ((yyvsp[0].intvalue)) {
		   SwigType_add_variadic(Getattr((yyval.node), "name"));
		 }
		 if (this_base_virtual) {     /* swig4ada */
		   Setattr((yyval.node), "virtual", "1");
		   this_base_virtual = 0;
		 }
               }
#line 14394 "CParse/parser.c"
    break;

  case 575: /* @18: %empty  */
#line 9260 "CParse/parser.y"
                                                        {
		 (yyval.intvalue) = cparse_line;
	       }
#line 14402 "CParse/parser.c"
    break;

  case 576: /* base_specifier: opt_virtual access_specifier @18 opt_virtual idcolon variadic_opt  */
#line 9262 "CParse/parser.y"
                                                        {
		 (yyval.node) = NewHash();
		 Setfile((yyval.node), cparse_file);
		 Setline((yyval.node), (yyvsp[-3].intvalue));
		 Setattr((yyval.node), "name", (yyvsp[-1].str));
		 Setfile((yyvsp[-1].str), cparse_file);
		 Setline((yyvsp[-1].str), (yyvsp[-3].intvalue));
		 Setattr((yyval.node), "access", (yyvsp[-4].id));
		 if (Strcmp((yyvsp[-4].id), "public") != 0) {
		   Swig_warning(WARN_PARSE_PRIVATE_INHERIT, Getfile((yyval.node)), Getline((yyval.node)), "%s inheritance from base '%s' (ignored).\n", (yyvsp[-4].id), SwigType_namestr((yyvsp[-1].str)));
		 }
		 if ((yyvsp[0].intvalue)) {
		   SwigType_add_variadic(Getattr((yyval.node), "name"));
		 }
		 if (this_base_virtual) {     /* swig4ada */
		   Setattr((yyval.node), "virtual", "1");
		   this_base_virtual = 0;
		 }
               }
#line 14426 "CParse/parser.c"
    break;

  case 577: /* access_specifier: PUBLIC  */
#line 9283 "CParse/parser.y"
                           { (yyval.id) = "public"; }
#line 14432 "CParse/parser.c"
    break;

  case 578: /* access_specifier: PRIVATE  */
#line 9284 "CParse/parser.y"
                         { (yyval.id) = "private"; }
#line 14438 "CParse/parser.c"
    break;

  case 579: /* access_specifier: PROTECTED  */
#line 9285 "CParse/parser.y"
                           { (yyval.id) = "protected"; }
#line 14444 "CParse/parser.c"
    break;

  case 580: /* templcpptype: CLASS variadic_opt  */
#line 9288 "CParse/parser.y"
                                    {
                   (yyval.type) = NewString("class");
		   if (!inherit_list) last_cpptype = (yyval.type);
		   if ((yyvsp[0].intvalue)) SwigType_add_variadic((yyval.type));
               }
#line 14454 "CParse/parser.c"
    break;

  case 581: /* templcpptype: TYPENAME variadic_opt  */
#line 9293 "CParse/parser.y"
                                       {
                   (yyval.type) = NewString("typename");
		   if (!inherit_list) last_cpptype = (yyval.type);
		   if ((yyvsp[0].intvalue)) SwigType_add_variadic((yyval.type));
               }
#line 14464 "CParse/parser.c"
    break;

  case 583: /* cpptype: STRUCT  */
#line 9301 "CParse/parser.y"
                        {
                   (yyval.type) = NewString("struct");
		   if (!inherit_list) last_cpptype = (yyval.type);
               }
#line 14473 "CParse/parser.c"
    break;

  case 584: /* cpptype: UNION  */
#line 9305 "CParse/parser.y"
                       {
                   (yyval.type) = NewString("union");
		   if (!inherit_list) last_cpptype = (yyval.type);
               }
#line 14482 "CParse/parser.c"
    break;

  case 585: /* classkey: CLASS  */
#line 9311 "CParse/parser.y"
                       {
		   if (!inherit_list) last_cpptype = NewString("class");
               }
#line 14490 "CParse/parser.c"
    break;

  case 586: /* classkey: STRUCT  */
#line 9314 "CParse/parser.y"
                        {
		   if (!inherit_list) last_cpptype = NewString("struct");
               }
#line 14498 "CParse/parser.c"
    break;

  case 587: /* classkey: UNION  */
#line 9317 "CParse/parser.y"
                       {
		   if (!inherit_list) last_cpptype = NewString("union");
               }
#line 14506 "CParse/parser.c"
    break;

  case 590: /* opt_virtual: VIRTUAL  */
#line 9326 "CParse/parser.y"
                         { virtual_base_seen = 1; this_base_virtual = 1; }
#line 14512 "CParse/parser.c"
    break;

  case 592: /* virt_specifier_seq: OVERRIDE  */
#line 9330 "CParse/parser.y"
                              {
                   (yyval.str) = 0;
	       }
#line 14520 "CParse/parser.c"
    break;

  case 593: /* virt_specifier_seq: FINAL  */
#line 9333 "CParse/parser.y"
                       {
                   (yyval.str) = NewString("1");
	       }
#line 14528 "CParse/parser.c"
    break;

  case 594: /* virt_specifier_seq: FINAL OVERRIDE  */
#line 9336 "CParse/parser.y"
                                {
                   (yyval.str) = NewString("1");
	       }
#line 14536 "CParse/parser.c"
    break;

  case 595: /* virt_specifier_seq: OVERRIDE FINAL  */
#line 9339 "CParse/parser.y"
                                {
                   (yyval.str) = NewString("1");
	       }
#line 14544 "CParse/parser.c"
    break;

  case 597: /* virt_specifier_seq_opt: %empty  */
#line 9345 "CParse/parser.y"
                        {
                   (yyval.str) = 0;
               }
#line 14552 "CParse/parser.c"
    break;

  case 598: /* requires_clause_opt: REQUIRES constraint  */
#line 9357 "CParse/parser.y"
                                          {
                   (yyval.node) = (yyvsp[0].node);
               }
#line 14560 "CParse/parser.c"
    break;

  case 599: /* requires_clause_opt: %empty  */
#line 9360 "CParse/parser.y"
                        {
                   (yyval.node) = 0;
               }
#line 14568 "CParse/parser.c"
    break;

  case 600: /* class_virt_specifier_opt: FINAL  */
#line 9365 "CParse/parser.y"
                                 {
                   (yyval.str) = NewString("1");
               }
#line 14576 "CParse/parser.c"
    break;

  case 601: /* class_virt_specifier_opt: %empty  */
#line 9368 "CParse/parser.y"
                        {
                   (yyval.str) = 0;
               }
#line 14584 "CParse/parser.c"
    break;

  case 602: /* exception_specification: THROW LPAREN parms RPAREN  */
#line 9373 "CParse/parser.y"
                                                    {
		    (yyval.dtype) = default_dtype;
                    (yyval.dtype).throws = (yyvsp[-1].pl);
                    (yyval.dtype).throwf = NewString("1");
	       }
#line 14594 "CParse/parser.c"
    break;

  case 603: /* exception_specification: NOEXCEPT  */
#line 9378 "CParse/parser.y"
                          {
		    (yyval.dtype) = default_dtype;
                    (yyval.dtype).nexcept = NewString("true");
	       }
#line 14603 "CParse/parser.c"
    break;

  case 604: /* exception_specification: virt_specifier_seq  */
#line 9382 "CParse/parser.y"
                                    {
		    (yyval.dtype) = default_dtype;
                    (yyval.dtype).final = (yyvsp[0].str);
	       }
#line 14612 "CParse/parser.c"
    break;

  case 605: /* exception_specification: THROW LPAREN parms RPAREN virt_specifier_seq  */
#line 9386 "CParse/parser.y"
                                                              {
		    (yyval.dtype) = default_dtype;
                    (yyval.dtype).throws = (yyvsp[-2].pl);
                    (yyval.dtype).throwf = NewString("1");
                    (yyval.dtype).final = (yyvsp[0].str);
	       }
#line 14623 "CParse/parser.c"
    break;

  case 606: /* exception_specification: NOEXCEPT virt_specifier_seq  */
#line 9392 "CParse/parser.y"
                                             {
		    (yyval.dtype) = default_dtype;
                    (yyval.dtype).nexcept = NewString("true");
		    (yyval.dtype).final = (yyvsp[0].str);
	       }
#line 14633 "CParse/parser.c"
    break;

  case 607: /* exception_specification: NOEXCEPT LPAREN expr RPAREN  */
#line 9397 "CParse/parser.y"
                                             {
		    (yyval.dtype) = default_dtype;
                    (yyval.dtype).nexcept = (yyvsp[-1].dtype).val;
	       }
#line 14642 "CParse/parser.c"
    break;

  case 608: /* qualifiers_exception_specification: cv_ref_qualifier  */
#line 9403 "CParse/parser.y"
                                                      {
		    (yyval.dtype) = default_dtype;
                    (yyval.dtype).qualifier = (yyvsp[0].dtype).qualifier;
                    (yyval.dtype).refqualifier = (yyvsp[0].dtype).refqualifier;
               }
#line 14652 "CParse/parser.c"
    break;

  case 609: /* qualifiers_exception_specification: exception_specification  */
#line 9408 "CParse/parser.y"
                                         {
		    (yyval.dtype) = (yyvsp[0].dtype);
               }
#line 14660 "CParse/parser.c"
    break;

  case 610: /* qualifiers_exception_specification: cv_ref_qualifier exception_specification  */
#line 9411 "CParse/parser.y"
                                                          {
		    (yyval.dtype) = (yyvsp[0].dtype);
                    (yyval.dtype).qualifier = (yyvsp[-1].dtype).qualifier;
                    (yyval.dtype).refqualifier = (yyvsp[-1].dtype).refqualifier;
               }
#line 14670 "CParse/parser.c"
    break;

  case 612: /* cpp_const: qualifiers_exception_specification REQUIRES constraint  */
#line 9419 "CParse/parser.y"
                                                                        {
                 (yyval.dtype) = (yyvsp[-2].dtype);
                 (yyval.dtype).constraint_node = (yyvsp[0].node);
               }
#line 14679 "CParse/parser.c"
    break;

  case 613: /* cpp_const: REQUIRES constraint  */
#line 9423 "CParse/parser.y"
                                     {
                 (yyval.dtype) = default_dtype;
                 (yyval.dtype).constraint_node = (yyvsp[0].node);
               }
#line 14688 "CParse/parser.c"
    break;

  case 614: /* cpp_const: %empty  */
#line 9427 "CParse/parser.y"
                        {
                 (yyval.dtype) = default_dtype;
               }
#line 14696 "CParse/parser.c"
    break;

  case 615: /* ctor_end: cpp_const ctor_initializer SEMI  */
#line 9432 "CParse/parser.y"
                                                 {
                    Clear(scanner_ccode);
		    (yyval.decl) = default_decl;
		    (yyval.decl).throws = (yyvsp[-2].dtype).throws;
		    (yyval.decl).throwf = (yyvsp[-2].dtype).throwf;
		    (yyval.decl).nexcept = (yyvsp[-2].dtype).nexcept;
		    (yyval.decl).final = (yyvsp[-2].dtype).final;
		    (yyval.decl).constraint_node = (yyvsp[-2].dtype).constraint_node;
                    if ((yyvsp[-2].dtype).qualifier)
                      Swig_error(cparse_file, cparse_line, "Constructor cannot have a qualifier.\n");
               }
#line 14712 "CParse/parser.c"
    break;

  case 616: /* ctor_end: cpp_const ctor_initializer LBRACE  */
#line 9443 "CParse/parser.y"
                                                   {
                    if ((yyvsp[-2].dtype).qualifier)
                      Swig_error(cparse_file, cparse_line, "Constructor cannot have a qualifier.\n");
                    if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
		    (yyval.decl) = default_decl;
                    (yyval.decl).throws = (yyvsp[-2].dtype).throws;
                    (yyval.decl).throwf = (yyvsp[-2].dtype).throwf;
                    (yyval.decl).nexcept = (yyvsp[-2].dtype).nexcept;
                    (yyval.decl).final = (yyvsp[-2].dtype).final;
		    (yyval.decl).constraint_node = (yyvsp[-2].dtype).constraint_node;
               }
#line 14728 "CParse/parser.c"
    break;

  case 617: /* ctor_end: LPAREN parms RPAREN SEMI  */
#line 9454 "CParse/parser.y"
                                          { 
                    Clear(scanner_ccode); 
		    (yyval.decl) = default_decl;
                    (yyval.decl).parms = (yyvsp[-2].pl); 
                    (yyval.decl).have_parms = 1; 
               }
#line 14739 "CParse/parser.c"
    break;

  case 618: /* ctor_end: LPAREN parms RPAREN LBRACE  */
#line 9460 "CParse/parser.y"
                                            {
                    if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
		    (yyval.decl) = default_decl;
                    (yyval.decl).parms = (yyvsp[-2].pl); 
                    (yyval.decl).have_parms = 1; 
               }
#line 14750 "CParse/parser.c"
    break;

  case 619: /* ctor_end: EQUAL definetype SEMI  */
#line 9466 "CParse/parser.y"
                                       { 
		    (yyval.decl) = default_decl;
                    (yyval.decl).defarg = (yyvsp[-1].dtype).val; 
		    (yyval.decl).stringdefarg = (yyvsp[-1].dtype).stringval;
		    (yyval.decl).numdefarg = (yyvsp[-1].dtype).numval;
               }
#line 14761 "CParse/parser.c"
    break;

  case 620: /* ctor_end: exception_specification EQUAL default_delete SEMI  */
#line 9472 "CParse/parser.y"
                                                                   {
		    (yyval.decl) = default_decl;
                    (yyval.decl).defarg = (yyvsp[-1].dtype).val;
		    (yyval.decl).stringdefarg = (yyvsp[-1].dtype).stringval;
		    (yyval.decl).numdefarg = (yyvsp[-1].dtype).numval;
                    (yyval.decl).throws = (yyvsp[-3].dtype).throws;
                    (yyval.decl).throwf = (yyvsp[-3].dtype).throwf;
                    (yyval.decl).nexcept = (yyvsp[-3].dtype).nexcept;
                    (yyval.decl).final = (yyvsp[-3].dtype).final;
                    if ((yyvsp[-3].dtype).qualifier)
                      Swig_error(cparse_file, cparse_line, "Constructor cannot have a qualifier.\n");
               }
#line 14778 "CParse/parser.c"
    break;

  case 627: /* mem_initializer: idcolon LPAREN  */
#line 9496 "CParse/parser.y"
                                 {
		  if (skip_balanced('(',')') < 0) Exit(EXIT_FAILURE);
		  Clear(scanner_ccode);
		}
#line 14787 "CParse/parser.c"
    break;

  case 628: /* mem_initializer: idcolon LBRACE  */
#line 9508 "CParse/parser.y"
                                 {
		  if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
		  Clear(scanner_ccode);
		}
#line 14796 "CParse/parser.c"
    break;

  case 629: /* less_valparms_greater: LESSTHAN valparms GREATERTHAN  */
#line 9514 "CParse/parser.y"
                                                      {
                     String *s = NewStringEmpty();
                     SwigType_add_template(s,(yyvsp[-1].p));
		     (yyval.str) = s;
		     scanner_last_id(1);
                }
#line 14807 "CParse/parser.c"
    break;

  case 631: /* identifier: OVERRIDE  */
#line 9524 "CParse/parser.y"
                          { (yyval.id) = Swig_copy_string("override"); }
#line 14813 "CParse/parser.c"
    break;

  case 632: /* identifier: FINAL  */
#line 9525 "CParse/parser.y"
                       { (yyval.id) = Swig_copy_string("final"); }
#line 14819 "CParse/parser.c"
    break;

  case 634: /* idstring: default_delete  */
#line 9529 "CParse/parser.y"
                                { (yyval.id) = Char((yyvsp[0].dtype).val); }
#line 14825 "CParse/parser.c"
    break;

  case 635: /* idstring: string  */
#line 9530 "CParse/parser.y"
                        { (yyval.id) = Char((yyvsp[0].str)); }
#line 14831 "CParse/parser.c"
    break;

  case 637: /* idstringopt: %empty  */
#line 9534 "CParse/parser.y"
                        { (yyval.id) = 0; }
#line 14837 "CParse/parser.c"
    break;

  case 638: /* idcolon: idtemplate idcolontail  */
#line 9537 "CParse/parser.y"
                                        { 
		 (yyval.str) = NewStringf("%s%s", (yyvsp[-1].str), (yyvsp[0].str));
		 Delete((yyvsp[0].str));
               }
#line 14846 "CParse/parser.c"
    break;

  case 639: /* idcolon: NONID DCOLON idtemplatetemplate idcolontail  */
#line 9541 "CParse/parser.y"
                                                             {
		 (yyval.str) = NewStringf("::%s%s",(yyvsp[-1].str),(yyvsp[0].str));
                 Delete((yyvsp[0].str));
               }
#line 14855 "CParse/parser.c"
    break;

  case 640: /* idcolon: idtemplate  */
#line 9545 "CParse/parser.y"
                            {
		 (yyval.str) = NewString((yyvsp[0].str));
   	       }
#line 14863 "CParse/parser.c"
    break;

  case 641: /* idcolon: NONID DCOLON idtemplatetemplate  */
#line 9548 "CParse/parser.y"
                                                 {
		 (yyval.str) = NewStringf("::%s",(yyvsp[0].str));
               }
#line 14871 "CParse/parser.c"
    break;

  case 642: /* idcolon: OPERATOR  */
#line 9551 "CParse/parser.y"
                                    {
		 (yyval.str) = (yyvsp[0].str);
	       }
#line 14879 "CParse/parser.c"
    break;

  case 643: /* idcolon: OPERATOR less_valparms_greater  */
#line 9554 "CParse/parser.y"
                                                {
		 (yyval.str) = (yyvsp[-1].str);
		 Append((yyval.str), (yyvsp[0].str));
		 Delete((yyvsp[0].str));
	       }
#line 14889 "CParse/parser.c"
    break;

  case 644: /* idcolon: NONID DCOLON OPERATOR  */
#line 9559 "CParse/parser.y"
                                       {
		 (yyval.str) = (yyvsp[0].str);
		 Insert((yyval.str), 0, "::");
               }
#line 14898 "CParse/parser.c"
    break;

  case 645: /* idcolontail: DCOLON idtemplatetemplate idcolontail  */
#line 9565 "CParse/parser.y"
                                                           {
                   (yyval.str) = NewStringf("::%s%s",(yyvsp[-1].str),(yyvsp[0].str));
		   Delete((yyvsp[0].str));
               }
#line 14907 "CParse/parser.c"
    break;

  case 646: /* idcolontail: DCOLON idtemplatetemplate  */
#line 9569 "CParse/parser.y"
                                           {
                   (yyval.str) = NewStringf("::%s",(yyvsp[0].str));
               }
#line 14915 "CParse/parser.c"
    break;

  case 647: /* idcolontail: DCOLON OPERATOR  */
#line 9572 "CParse/parser.y"
                                 {
		   (yyval.str) = (yyvsp[0].str);
		   Insert((yyval.str), 0, "::");
               }
#line 14924 "CParse/parser.c"
    break;

  case 648: /* idcolontail: DCNOT idtemplate  */
#line 9576 "CParse/parser.y"
                                  {
		 (yyval.str) = NewStringf("::~%s",(yyvsp[0].str));
               }
#line 14932 "CParse/parser.c"
    break;

  case 649: /* idtemplate: identifier  */
#line 9582 "CParse/parser.y"
                           {
		(yyval.str) = NewString((yyvsp[0].id));
	      }
#line 14940 "CParse/parser.c"
    break;

  case 650: /* idtemplate: identifier less_valparms_greater  */
#line 9585 "CParse/parser.y"
                                                 {
		(yyval.str) = NewString((yyvsp[-1].id));
		Append((yyval.str), (yyvsp[0].str));
		Delete((yyvsp[0].str));
	      }
#line 14950 "CParse/parser.c"
    break;

  case 652: /* idtemplatetemplate: TEMPLATE identifier less_valparms_greater  */
#line 9593 "CParse/parser.y"
                                                          {
		(yyval.str) = NewString((yyvsp[-1].id));
		Append((yyval.str), (yyvsp[0].str));
		Delete((yyvsp[0].str));
	      }
#line 14960 "CParse/parser.c"
    break;

  case 653: /* idcolonnt: identifier idcolontailnt  */
#line 9601 "CParse/parser.y"
                                         {
		 (yyval.str) = NewStringf("%s%s", (yyvsp[-1].id), (yyvsp[0].str));
		 Delete((yyvsp[0].str));
               }
#line 14969 "CParse/parser.c"
    break;

  case 654: /* idcolonnt: NONID DCOLON identifier idcolontailnt  */
#line 9605 "CParse/parser.y"
                                                       {
		 (yyval.str) = NewStringf("::%s%s",(yyvsp[-1].id),(yyvsp[0].str));
                 Delete((yyvsp[0].str));
               }
#line 14978 "CParse/parser.c"
    break;

  case 655: /* idcolonnt: identifier  */
#line 9609 "CParse/parser.y"
                            {
		 (yyval.str) = NewString((yyvsp[0].id));
   	       }
#line 14986 "CParse/parser.c"
    break;

  case 656: /* idcolonnt: NONID DCOLON identifier  */
#line 9612 "CParse/parser.y"
                                         {
		 (yyval.str) = NewStringf("::%s",(yyvsp[0].id));
               }
#line 14994 "CParse/parser.c"
    break;

  case 657: /* idcolonnt: OPERATOR  */
#line 9615 "CParse/parser.y"
                          {
		 (yyval.str) = (yyvsp[0].str);
	       }
#line 15002 "CParse/parser.c"
    break;

  case 658: /* idcolonnt: NONID DCOLON OPERATOR  */
#line 9618 "CParse/parser.y"
                                       {
		 (yyval.str) = (yyvsp[0].str);
		 Insert((yyval.str), 0, "::");
               }
#line 15011 "CParse/parser.c"
    break;

  case 659: /* idcolontailnt: DCOLON identifier idcolontailnt  */
#line 9624 "CParse/parser.y"
                                                      {
                   (yyval.str) = NewStringf("::%s%s",(yyvsp[-1].id),(yyvsp[0].str));
		   Delete((yyvsp[0].str));
               }
#line 15020 "CParse/parser.c"
    break;

  case 660: /* idcolontailnt: DCOLON identifier  */
#line 9628 "CParse/parser.y"
                                   {
                   (yyval.str) = NewStringf("::%s",(yyvsp[0].id));
               }
#line 15028 "CParse/parser.c"
    break;

  case 661: /* idcolontailnt: DCOLON OPERATOR  */
#line 9631 "CParse/parser.y"
                                 {
		   (yyval.str) = (yyvsp[0].str);
		   Insert((yyval.str), 0, "::");
               }
#line 15037 "CParse/parser.c"
    break;

  case 662: /* idcolontailnt: DCNOT identifier  */
#line 9635 "CParse/parser.y"
                                  {
		 (yyval.str) = NewStringf("::~%s",(yyvsp[0].id));
               }
#line 15045 "CParse/parser.c"
    break;

  case 663: /* string: string STRING  */
#line 9641 "CParse/parser.y"
                                   { 
		   (yyval.str) = (yyvsp[-1].str);
		   Append((yyval.str), (yyvsp[0].str));
		   Delete((yyvsp[0].str));
	       }
#line 15055 "CParse/parser.c"
    break;

  case 665: /* wstring: wstring WSTRING  */
#line 9648 "CParse/parser.y"
                                     {
		   // Concatenated wide strings: L"str1" L"str2"
		   (yyval.str) = (yyvsp[-1].str);
		   Append((yyval.str), (yyvsp[0].str));
		   Delete((yyvsp[0].str));
	       }
#line 15066 "CParse/parser.c"
    break;

  case 666: /* wstring: wstring STRING  */
#line 9654 "CParse/parser.y"
                                    {
		   // Concatenated wide string and normal string literal: L"str1" "str2" (C++11).
		   (yyval.str) = (yyvsp[-1].str);
		   Append((yyval.str), (yyvsp[0].str));
		   Delete((yyvsp[0].str));
	       }
#line 15077 "CParse/parser.c"
    break;

  case 667: /* wstring: string WSTRING  */
#line 9660 "CParse/parser.y"
                                    {
		   // Concatenated normal string and wide string literal: "str1" L"str2" (C++11).
		   (yyval.str) = (yyvsp[-1].str);
		   Append((yyval.str), (yyvsp[0].str));
		   Delete((yyvsp[0].str));
	       }
#line 15088 "CParse/parser.c"
    break;

  case 670: /* stringbrace: LBRACE  */
#line 9670 "CParse/parser.y"
                        {
		  if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
		  (yyval.str) = NewString(scanner_ccode);
               }
#line 15097 "CParse/parser.c"
    break;

  case 672: /* options: LPAREN kwargs RPAREN  */
#line 9677 "CParse/parser.y"
                                      {
                  Hash *n;
                  (yyval.node) = NewHash();
                  n = (yyvsp[-1].node);
                  while(n) {
                     String *name, *value;
                     name = Getattr(n,"name");
                     value = Getattr(n,"value");
		     if (!value) value = (String *) "1";
                     Setattr((yyval.node),name, value);
		     n = nextSibling(n);
		  }
               }
#line 15115 "CParse/parser.c"
    break;

  case 673: /* options: %empty  */
#line 9690 "CParse/parser.y"
                        { (yyval.node) = 0; }
#line 15121 "CParse/parser.c"
    break;

  case 674: /* kwargs: kwargs_builder  */
#line 9694 "CParse/parser.y"
                                {
		 (yyval.node) = (yyvsp[0].nodebuilder).node;
	       }
#line 15129 "CParse/parser.c"
    break;

  case 675: /* kwargs_builder: idstring EQUAL stringnum  */
#line 9699 "CParse/parser.y"
                                          {
		 Node *n = NewHash();
		 Setattr(n, "name", (yyvsp[-2].id));
		 Setattr(n, "value", (yyvsp[0].str));
		 Delete((yyvsp[0].str));
		 (yyval.nodebuilder).node = (yyval.nodebuilder).last = n;
	       }
#line 15141 "CParse/parser.c"
    break;

  case 676: /* kwargs_builder: kwargs_builder COMMA idstring EQUAL stringnum  */
#line 9706 "CParse/parser.y"
                                                                   {
		 (yyval.nodebuilder) = (yyvsp[-4].nodebuilder);
		 Node *n = NewHash();
		 Setattr(n, "name", (yyvsp[-2].id));
		 Setattr(n, "value", (yyvsp[0].str));
		 Delete((yyvsp[0].str));
		 set_nextSibling((yyval.nodebuilder).last, n);
		 (yyval.nodebuilder).last = n;
	       }
#line 15155 "CParse/parser.c"
    break;

  case 677: /* kwargs_builder: idstring  */
#line 9715 "CParse/parser.y"
                          {
		 Node *n = NewHash();
		 Setattr(n, "name", (yyvsp[0].id));
		 (yyval.nodebuilder).node = (yyval.nodebuilder).last = n;
	       }
#line 15165 "CParse/parser.c"
    break;

  case 678: /* kwargs_builder: kwargs_builder COMMA idstring  */
#line 9720 "CParse/parser.y"
                                                   {
		 (yyval.nodebuilder) = (yyvsp[-2].nodebuilder);
		 Node *n = NewHash();
		 Setattr(n, "name", (yyvsp[0].id));
		 set_nextSibling((yyval.nodebuilder).last, n);
		 (yyval.nodebuilder).last = n;
	       }
#line 15177 "CParse/parser.c"
    break;

  case 679: /* kwargs_builder: idstring EQUAL stringtype  */
#line 9727 "CParse/parser.y"
                                           {
		 Node *n = (yyvsp[0].node);
		 Setattr(n, "name", (yyvsp[-2].id));
		 (yyval.nodebuilder).node = (yyval.nodebuilder).last = n;
	       }
#line 15187 "CParse/parser.c"
    break;

  case 680: /* kwargs_builder: kwargs_builder COMMA idstring EQUAL stringtype  */
#line 9732 "CParse/parser.y"
                                                                    {
		 (yyval.nodebuilder) = (yyvsp[-4].nodebuilder);
		 Node *n = (yyvsp[0].node);
		 Setattr(n, "name", (yyvsp[-2].id));
		 set_nextSibling((yyval.nodebuilder).last, n);
		 (yyval.nodebuilder).last = n;
	       }
#line 15199 "CParse/parser.c"
    break;

  case 682: /* stringnum: exprnum  */
#line 9742 "CParse/parser.y"
                         {
		 (yyval.str) = (yyvsp[0].dtype).val;
               }
#line 15207 "CParse/parser.c"
    break;


#line 15211 "CParse/parser.c"

      default: break;
    }
  /* User semantic actions sometimes alter yychar, and that requires
     that yytoken be updated with the new translation.  We take the
     approach of translating immediately before every use of yytoken.
     One alternative is translating here after every semantic action,
     but that translation would be missed if the semantic action invokes
     YYABORT, YYACCEPT, or YYERROR immediately after altering yychar or
     if it invokes YYBACKUP.  In the case of YYABORT or YYACCEPT, an
     incorrect destructor might then be invoked immediately.  In the
     case of YYERROR or YYBACKUP, subsequent parser actions might lead
     to an incorrect destructor call or verbose syntax error message
     before the lookahead is translated.  */
  YY_SYMBOL_PRINT ("-> $$ =", YY_CAST (yysymbol_kind_t, yyr1[yyn]), &yyval, &yyloc);

  YYPOPSTACK (yylen);
  yylen = 0;

  *++yyvsp = yyval;

  /* Now 'shift' the result of the reduction.  Determine what state
     that goes to, based on the state we popped back to and the rule
     number reduced by.  */
  {
    const int yylhs = yyr1[yyn] - YYNTOKENS;
    const int yyi = yypgoto[yylhs] + *yyssp;
    yystate = (0 <= yyi && yyi <= YYLAST && yycheck[yyi] == *yyssp
               ? yytable[yyi]
               : yydefgoto[yylhs]);
  }

  goto yynewstate;


/*--------------------------------------.
| yyerrlab -- here on detecting error.  |
`--------------------------------------*/
yyerrlab:
  /* Make sure we have latest lookahead translation.  See comments at
     user semantic actions for why this is necessary.  */
  yytoken = yychar == YYEMPTY ? YYSYMBOL_YYEMPTY : YYTRANSLATE (yychar);
  /* If not already recovering from an error, report this error.  */
  if (!yyerrstatus)
    {
      ++yynerrs;
      yyerror (YY_("syntax error"));
    }

  if (yyerrstatus == 3)
    {
      /* If just tried and failed to reuse lookahead token after an
         error, discard it.  */

      if (yychar <= END)
        {
          /* Return failure if at end of input.  */
          if (yychar == END)
            YYABORT;
        }
      else
        {
          yydestruct ("Error: discarding",
                      yytoken, &yylval);
          yychar = YYEMPTY;
        }
    }

  /* Else will try to reuse lookahead token after shifting the error
     token.  */
  goto yyerrlab1;


/*---------------------------------------------------.
| yyerrorlab -- error raised explicitly by YYERROR.  |
`---------------------------------------------------*/
yyerrorlab:
  /* Pacify compilers when the user code never invokes YYERROR and the
     label yyerrorlab therefore never appears in user code.  */
  if (0)
    YYERROR;
  ++yynerrs;

  /* Do not reclaim the symbols of the rule whose action triggered
     this YYERROR.  */
  YYPOPSTACK (yylen);
  yylen = 0;
  YY_STACK_PRINT (yyss, yyssp);
  yystate = *yyssp;
  goto yyerrlab1;


/*-------------------------------------------------------------.
| yyerrlab1 -- common code for both syntax error and YYERROR.  |
`-------------------------------------------------------------*/
yyerrlab1:
  yyerrstatus = 3;      /* Each real token shifted decrements this.  */

  /* Pop stack until we find a state that shifts the error token.  */
  for (;;)
    {
      yyn = yypact[yystate];
      if (!yypact_value_is_default (yyn))
        {
          yyn += YYSYMBOL_YYerror;
          if (0 <= yyn && yyn <= YYLAST && yycheck[yyn] == YYSYMBOL_YYerror)
            {
              yyn = yytable[yyn];
              if (0 < yyn)
                break;
            }
        }

      /* Pop the current state because it cannot handle the error token.  */
      if (yyssp == yyss)
        YYABORT;


      yydestruct ("Error: popping",
                  YY_ACCESSING_SYMBOL (yystate), yyvsp);
      YYPOPSTACK (1);
      yystate = *yyssp;
      YY_STACK_PRINT (yyss, yyssp);
    }

  YY_IGNORE_MAYBE_UNINITIALIZED_BEGIN
  *++yyvsp = yylval;
  YY_IGNORE_MAYBE_UNINITIALIZED_END


  /* Shift the error token.  */
  YY_SYMBOL_PRINT ("Shifting", YY_ACCESSING_SYMBOL (yyn), yyvsp, yylsp);

  yystate = yyn;
  goto yynewstate;


/*-------------------------------------.
| yyacceptlab -- YYACCEPT comes here.  |
`-------------------------------------*/
yyacceptlab:
  yyresult = 0;
  goto yyreturnlab;


/*-----------------------------------.
| yyabortlab -- YYABORT comes here.  |
`-----------------------------------*/
yyabortlab:
  yyresult = 1;
  goto yyreturnlab;


/*-----------------------------------------------------------.
| yyexhaustedlab -- YYNOMEM (memory exhaustion) comes here.  |
`-----------------------------------------------------------*/
yyexhaustedlab:
  yyerror (YY_("memory exhausted"));
  yyresult = 2;
  goto yyreturnlab;


/*----------------------------------------------------------.
| yyreturnlab -- parsing is finished, clean up and return.  |
`----------------------------------------------------------*/
yyreturnlab:
  if (yychar != YYEMPTY)
    {
      /* Make sure we have latest lookahead translation.  See comments at
         user semantic actions for why this is necessary.  */
      yytoken = YYTRANSLATE (yychar);
      yydestruct ("Cleanup: discarding lookahead",
                  yytoken, &yylval);
    }
  /* Do not reclaim the symbols of the rule whose action triggered
     this YYABORT or YYACCEPT.  */
  YYPOPSTACK (yylen);
  YY_STACK_PRINT (yyss, yyssp);
  while (yyssp != yyss)
    {
      yydestruct ("Cleanup: popping",
                  YY_ACCESSING_SYMBOL (+*yyssp), yyvsp);
      YYPOPSTACK (1);
    }
#ifndef yyoverflow
  if (yyss != yyssa)
    YYSTACK_FREE (yyss);
#endif

  return yyresult;
}

#line 9747 "CParse/parser.y"


SwigType *Swig_cparse_type(String *s) {
   String *ns;
   ns = NewString(s);
   Seek(ns,0,SEEK_SET);
   scanner_file(ns);
   top = 0;
   scanner_next_token(PARSETYPE);
   if (yyparse() == 2) {
      Swig_error(cparse_file, cparse_line, "Parser exceeded stack depth or ran out of memory\n");
      Exit(EXIT_FAILURE);
   }
   /*   Printf(stdout,"typeparse: '%s' ---> '%s'\n", s, top); */
   return (SwigType *)top;
}


Parm *Swig_cparse_parm(String *s) {
   String *ns;
   ns = NewString(s);
   Seek(ns,0,SEEK_SET);
   scanner_file(ns);
   top = 0;
   scanner_next_token(PARSEPARM);
   if (yyparse() == 2) {
      Swig_error(cparse_file, cparse_line, "Parser exceeded stack depth or ran out of memory\n");
      Exit(EXIT_FAILURE);
   }
   /*   Printf(stdout,"parmparse: '%s' ---> '%s'\n", s, top); */
   Delete(ns);
   return (Parm *)top;
}


ParmList *Swig_cparse_parms(String *s, Node *file_line_node) {
   String *ns;
   char *cs = Char(s);
   if (cs && cs[0] != '(') {
     ns = NewStringf("(%s)",s);
   } else {
     ns = NewString(s);
   }
   Setfile(ns, Getfile(file_line_node));
   Setline(ns, Getline(file_line_node));
   Seek(ns,0,SEEK_SET);
   scanner_file(ns);
   top = 0;
   scanner_next_token(PARSEPARMS);
   if (yyparse() == 2) {
      Swig_error(cparse_file, cparse_line, "Parser exceeded stack depth or ran out of memory\n");
      Exit(EXIT_FAILURE);
   }
   /*   Printf(stdout,"parmsparse: '%s' ---> '%s'\n", s, top); */
   return (ParmList *)top;
}

