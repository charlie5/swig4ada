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

/* swig4ada: the value of an argument of a template ('Arr<double, 2 * 3>'), by which its instance is known (symbol.c). */
extern String *(*Swig_symbol_argument_value)(const String *argument, const SwigType *declared, Symtab *scope, Symtab *declared_scope);
extern ParmList *Swig_symbol_hiding_parameters;
extern String  *Swig_symbol_template_argument_value(const String *argument, Parm *parameter, ParmList *parameters, ParmList *arguments, Symtab *scope,
						    Symtab *declared_scope);
extern void     Swig_symbol_template_arguments_worked_out(String *name, Symtab *scope);
extern void     Swig_symbol_key_waits(Hash *table, const String *key);
extern void     Swig_symbol_keys_worked_out(void);

/* Those of the instances which a name names. The parameters of the template which is being declared have no value yet. */
static void swig4ada_work_out_arguments(String *name) {
  Swig_symbol_hiding_parameters = template_parameters;
  Swig_symbol_template_arguments_worked_out(name, 0);
  Swig_symbol_hiding_parameters = 0;
}

/* Those which a '%template' gives. */
static void swig4ada_work_out_instance(String *name, ParmList *arguments, Symtab *scope) {
  Node *primary = Swig_symbol_clookup(name, 0);
  ParmList *parameters = primary ? Getattr(primary, "templateparms") : 0;
  Parm *a, *p = parameters;
  for (a = arguments; a && p; a = nextSibling(a)) {
    const char *as = Getattr(a, "value") ? "value" : "type";
    String *value = Swig_symbol_template_argument_value(Getattr(a, as), p, parameters, arguments, scope, Getattr(primary, "sym:symtab"));
    if (value) {
      Setattr(a, as, value);
      Delete(value);
    }
    if (!SwigType_isvariadic(Getattr(p, "type")))
      p = nextSibling(p);
  }
}

/* Those of the types of an instance ('Arr<T, R * C>', which is 'Arr<(double,2*3)>' in 'Mat<double, 2, 3>'), whose names are
   sought in its own scope first: it may have a constant which hides another ('static const int Cells = R * C;'). */
static void swig4ada_work_out_types(Node *instance) {
  List *types = Getattr(instance, "ada:types");
  Symtab *scope = Getattr(instance, "symtab");
  Iterator i;
  if (!scope)
    scope = Getattr(instance, "sym:symtab");
  for (i = First(types); i.item; i = Next(i))
    Swig_symbol_template_arguments_worked_out(i.item, scope);
  Delattr(instance, "ada:types");
}

static int swig4ada_is_a_parameter(const String *name) {
  Parm *p;
  for (p = template_parameters; p; p = nextSibling(p))
    if (Getattr(p, "name") && Equal(Getattr(p, "name"), name))
      return 1;
  return 0;
}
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
   and a structure with a member of such a type failed its check of layout.)

   The alignment of a typedef is the last which is stated of it ('aligned (4), aligned (2)' aligns it to 2, where
   a class is aligned to the greatest), and may be no number ('aligned (sizeof (short))', 'aligned (two)'): such
   a one is kept as -1, with what is written between its brackets ('..._as'), and the node is given that as
   "ada:align_as", for the Ada module to work out. An alias of C++ is a typedef in this ('using loose = long
   __attribute__ ((aligned (1)));'): the scanner tells of 'using' as it tells of 'typedef', and the rule of an
   alias takes what was stated. (Until 2026-12-18 neither was read, and a structure with a member of such a type
   failed its check of layout.) */
#define SWIG4ADA_TYPEDEF_NAMES 16
static int swig4ada_typedef_open = 0;
static int swig4ada_typedef_depth = 0;
static int swig4ada_typedef_pending = 0;
static int swig4ada_typedef_all = 0;
static int swig4ada_typedef_own[SWIG4ADA_TYPEDEF_NAMES];
static int swig4ada_typedef_name = 0;
static String *swig4ada_typedef_pending_as = 0;
static String *swig4ada_typedef_all_as = 0;
static String *swig4ada_typedef_own_as[SWIG4ADA_TYPEDEF_NAMES];
static String *swig4ada_last_aligned_as = 0;

static void swig4ada_forget_typedef_alignment(void) {
  int i;
  swig4ada_typedef_pending = 0;
  swig4ada_typedef_all = 0;
  swig4ada_typedef_name = 0;
  Delete(swig4ada_typedef_pending_as);
  swig4ada_typedef_pending_as = 0;
  Delete(swig4ada_typedef_all_as);
  swig4ada_typedef_all_as = 0;
  for (i = 0; i < SWIG4ADA_TYPEDEF_NAMES; i++) {
    swig4ada_typedef_own[i] = 0;
    Delete(swig4ada_typedef_own_as[i]);
    swig4ada_typedef_own_as[i] = 0;
  }
}

/* swig4ada: the name which '__asm__ ("...")' gives the linker for what is declared just ahead of it ('extern int v
   __asm__ ("v_real");'), which the scanner passes over. It is kept for the name which it follows, as the alignment
   of a typedef is ('swig4ada_asm_name' counts the names of a declaration, from its commas, and begins anew at a
   semicolon), until the action of the declaration, or that of the names which follow the body of a class or of an
   enumeration, gives it to the node of that name ("ada:asm"): the Ada module imports a variable by it. One which
   the action of its own declaration did not take is given to no later one: 'swig4ada_asm_ended' is 1 once the
   semicolon of its declaration is read, and 2 once a token follows that. (The semicolons are not counted, as a
   token which follows a word that the scanner passes over is told of twice.) (Until 2026-12-18 nothing was noted
   of one, a variable was imported by its own name, and a program which named it did not link.)

   The label of a variable which is kept in a register ('register long held __asm__ ("r12");', which GCC allows of
   a variable of the program) names the register, and such a variable has no symbol and no address. The grammar
   drops the word, so the scanner tells of one which begins a declaration ('swig4ada_register_seen': 1 from the
   word, 2 once the semicolon of its declaration is read, and 0 again at the token after that), and each name of
   that declaration is flagged "ada:register" in place of being given a label: the Ada module leaves it out. */
static String *swig4ada_asm_own[SWIG4ADA_TYPEDEF_NAMES];
static int swig4ada_asm_name = 0;
static int swig4ada_asm_ended = 0;
static int swig4ada_register_seen = 0;

/* swig4ada: '_Atomic', which the scanner passes over, changes how GCC aligns a structure: one of 2, 4, 8 or 16 bytes
   is aligned as the number of that size is ('struct eight { char a [8]; };  struct h { char c;  _Atomic struct
   eight t; };' is of 16 bytes, and of 9 with no '_Atomic'). The scanner tells of the word where it is of a
   declaration ('cparse_atomic'; not of a parameter), and each name of that declaration is flagged "ada:atomic":
   the Ada module does not follow the layout of a class with such a member which is a structure, or of a typedef
   of one. 'swig4ada_atomic_seen' is 1 from the word, 2 once the semicolon of its declaration is read (one which
   stands among the classes that were open at the word, 'swig4ada_atomic_depth', so that a member of a structure
   with no name which the declaration defines does not take it), and 0 again at the token after that, or at the
   brace which opens the body of a function. (Until 2026-12-18 nothing was noted of it, and a structure with such
   a member failed its check of layout.)

   A parameter is flagged "ada:atomic" too, where the word stands in its declaration, or ahead of it in the
   declaration which it is of ('swig4ada_parm_atomic', from the word to the semicolon or the body): a pointer to
   an atomic type is another type to C than the pointer which the wrapper holds ('int count (const _Atomic int*
   p);' takes no 'int const *'), and the call of the function hands such an argument on as a 'void *' (see
   'Swig_cfunction_call' of 'cwrap.c'). A parameter which is a pointer to a function that takes one is so too,
   which is why the flag is not dropped at the first parameter. (Until 2026-12-18 the wrapper of such a function
   did not compile under GCC 14 and later.) */
static int swig4ada_atomic_seen = 0;
static int swig4ada_atomic_depth = 0;
static int swig4ada_parm_atomic = 0;

/* swig4ada: 'inline', which the scanner passes over, gives a constant of C++17 a symbol, which one that is not
   'extern' has not ('inline const point origin = {0, 0};'). The scanner tells of the word ('cparse_inline'), and each
   name of its declaration is flagged "ada:inline": the Ada module imports such a constant, whose value it cannot
   work out. 'swig4ada_inline_seen' is 1 from the word, 2 once the semicolon of its declaration is read, among the
   classes which were open at the word ('swig4ada_inline_depth'), and 0 again at the token after that, as
   'swig4ada_atomic_seen' is.

   Most of what is 'inline' is a function, whose body no semicolon ends, and what follows that is no part of its
   declaration. So the scanner tells of braces which it passes over ('swig4ada_inline_braces'): they are the value of
   a variable where a semicolon or a comma follows them, and the body of a function where another token does. An
   'inline namespace' declares no variable. Braces with no equals sign ahead of them ('inline const point origin {0,
   0};') end a declaration to the grammar, as a body does: its action is done ahead of the token after them. (Until 2026-12-19 nothing was noted of the word, and such a constant was
   left out, with warning 861.) */
static int swig4ada_inline_seen = 0;
static int swig4ada_inline_depth = 0;
static int swig4ada_inline_braces = 0;

static void swig4ada_forget_asm_labels(void) {
  int i;
  for (i = 0; i < SWIG4ADA_TYPEDEF_NAMES; i++) {
    if (swig4ada_asm_own[i])
      Delete(swig4ada_asm_own[i]);
    swig4ada_asm_own[i] = 0;
  }
  swig4ada_asm_ended = 0;
}

void cparse_asm_label(String *text) {
  /* '("v_real")', or '("_" "v_real")': the strings between the brackets, joined. */
  const char *c = Char(text);
  String *label = NewStringEmpty();
  int within = 0;
  for (; *c; c++) {
    if (*c == '"') {
      within = !within;
    } else if (within) {
      if (*c == '\\' && c[1])
	c++;
      Putc(*c, label);
    }
  }
  if (swig4ada_asm_ended)
    swig4ada_forget_asm_labels();     /* What was kept is of a declaration which has ended. */
  if (Len(label) && swig4ada_asm_name < SWIG4ADA_TYPEDEF_NAMES) {
    if (swig4ada_asm_own[swig4ada_asm_name])
      Delete(swig4ada_asm_own[swig4ada_asm_name]);
    swig4ada_asm_own[swig4ada_asm_name] = label;
  } else {
    Delete(label);
  }
}

/* Whether the declaration whose action is being done is 'inline'. */
static int swig4ada_declares_inline(void) {
  return swig4ada_inline_seen == 2 || (swig4ada_inline_seen == 1 && swig4ada_inline_braces);
}

/* swig4ada: a static member may have its definition outside its class ('inline int foo::n = 1;', 'template <class T>
   int& bar<T>::r = n;'), which the rules of a declaration drop, as it declares nothing. The member is told of it first,
   for the Ada module: it is flagged "ada:defined", and "ada:inline" where the definition is. The compiler makes such a
   member of an instance, or one which is 'inline', only where it is used, so the wrapper must use it, and can do so
   in every way only where there is a definition. One of a template counts where its arguments are the parameters
   ('bar<T>'), as that of a specialisation ('bar<int>', 'bar<T*>') defines no member of the others. */
static void swig4ada_note_definitions(Node *first) {
  Node *each;
  for (each = first; each; each = nextSibling(each)) {
    String *name = Getattr(each, "name");
    String *plain;
    Node *member;
    if (!name || !Swig_scopename_check(name) || SwigType_isfunction(Getattr(each, "decl")))
      continue;
    plain = Copy(name);
    if (template_parameters) {
      String *own = NewString("<(");
      Parm *p;
      for (p = template_parameters; p; p = nextSibling(p))
	Printf(own, "%s%s%s", SwigType_isvariadic(Getattr(p, "type")) ? "v." : "", Getattr(p, "name"), nextSibling(p) ? "," : "");
      Append(own, ")>");
      Replace(plain, own, "", DOH_REPLACE_FIRST);
      Delete(own);
    }
    member = SwigType_istemplate(plain) ? 0 : Swig_symbol_clookup(plain, 0);
    if (member && Equal(nodeType(member), "cdecl") && Strstr(Getattr(member, "storage"), "static")) {
      SetFlag(member, "ada:defined");
      if (swig4ada_declares_inline())
	SetFlag(member, "ada:inline");
    }
    Delete(plain);
  }
}

/* Called by the action of a declaration: each name which it declares takes the label which followed it. */
static void swig4ada_take_asm_labels(Node *first) {
  Node *each;
  int name = 0;
  for (each = first; each; each = nextSibling(each), name++) {
    if (swig4ada_register_seen)
      SetFlag(each, "ada:register");
    else if (swig4ada_asm_ended <= 1 && name < SWIG4ADA_TYPEDEF_NAMES && swig4ada_asm_own[name])
      Setattr(each, "ada:asm", swig4ada_asm_own[name]);
    if (swig4ada_atomic_seen == 2)
      SetFlag(each, "ada:atomic");
    if (swig4ada_declares_inline())
      SetFlag(each, "ada:inline");
  }
  swig4ada_forget_asm_labels();
  swig4ada_register_seen = 0;
  if (swig4ada_atomic_seen == 2)
    swig4ada_atomic_seen = 0;
  if (swig4ada_inline_seen == 2 || swig4ada_inline_braces)
    swig4ada_inline_seen = 0;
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

void cparse_atomic(int of_a_declaration) {
  swig4ada_parm_atomic = 1;
  if (of_a_declaration) {
    swig4ada_atomic_seen = 1;
    swig4ada_atomic_depth = swig4ada_open_bodies ? Len(swig4ada_open_bodies) : 0;
  }
}

void cparse_inline(int what) {
  /* 1 is the word, 2 braces which are passed over, and 0 a declaration which is passed over whole. */
  if (what == 1) {
    swig4ada_inline_depth = swig4ada_open_bodies ? Len(swig4ada_open_bodies) : 0;
    swig4ada_inline_seen = 1;
  } else if (what == 0) {
    swig4ada_inline_seen = 0;
  }
  swig4ada_inline_braces = what == 2;
}

void cparse_token_seen(int is_class_key) {
  /* 1 is the keyword of a class, 2 is 'enum', 3 is 'typedef' or 'using', 4 is a semicolon, 5 a comma, 6 a 'register' which
     begins a declaration, 7 the brace which opens the body of a function and 8 'namespace'. In 'enum class E' the
     keyword of a class is of the enumeration. */
  int of_an_enum = is_class_key == 2 || (is_class_key == 1 && swig4ada_after_enum_key);
  int open_classes = swig4ada_open_bodies ? Len(swig4ada_open_bodies) : 0;
  if (is_class_key == 4) {
    if (swig4ada_atomic_seen == 1 && open_classes == swig4ada_atomic_depth)
      swig4ada_atomic_seen = 2;     /* See 'cparse_atomic'. */
  } else if (swig4ada_atomic_seen == 2 || is_class_key == 7) {
    swig4ada_atomic_seen = 0;
  }
  if (is_class_key == 4 || is_class_key == 7)
    swig4ada_parm_atomic = 0;
  if (is_class_key == 4) {
    if (swig4ada_inline_seen == 1 && open_classes == swig4ada_inline_depth)
      swig4ada_inline_seen = 2;     /* See 'cparse_inline'. */
  } else if (swig4ada_inline_seen == 2 || is_class_key == 8 || (swig4ada_inline_braces && is_class_key != 5)) {
    swig4ada_inline_seen = 0;
  }
  swig4ada_inline_braces = 0;
  if (is_class_key == 4) {
    if (swig4ada_asm_ended == 0)
      swig4ada_asm_ended = 1;     /* See 'cparse_asm_label'. */
    swig4ada_asm_name = 0;
  } else if (swig4ada_asm_ended == 1) {
    swig4ada_asm_ended = 2;
  }
  if (is_class_key == 6)
    swig4ada_register_seen = 1;     /* See 'cparse_asm_label'. */
  else if (is_class_key == 4)
    swig4ada_register_seen = swig4ada_register_seen ? 2 : 0;
  else if (swig4ada_register_seen == 2)
    swig4ada_register_seen = 0;
  if (swig4ada_typedef_pending) {
    /* The token after an attribute of a typedef: a comma or the semicolon, and it was of the name before it. */
    if (is_class_key == 4 || is_class_key == 5) {
      if (swig4ada_typedef_name < SWIG4ADA_TYPEDEF_NAMES) {
	swig4ada_typedef_own[swig4ada_typedef_name] = swig4ada_typedef_pending;
	Delete(swig4ada_typedef_own_as[swig4ada_typedef_name]);
	swig4ada_typedef_own_as[swig4ada_typedef_name] = swig4ada_typedef_pending_as;
      } else {
	Delete(swig4ada_typedef_pending_as);
      }
    } else {
      swig4ada_typedef_all = swig4ada_typedef_pending;
      Delete(swig4ada_typedef_all_as);
      swig4ada_typedef_all_as = swig4ada_typedef_pending_as;
    }
    swig4ada_typedef_pending = 0;
    swig4ada_typedef_pending_as = 0;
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
  int last_aligned = 0;     /* The last alignment which is stated, which is that of a typedef: -1 where it is no number. */

  Delete(swig4ada_last_aligned_as);
  swig4ada_last_aligned_as = 0;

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
            last_aligned = alignment < 0 ? -1 : alignment;
            Delete(swig4ada_last_aligned_as);
            swig4ada_last_aligned_as = alignment < 0 ? NewStringWithSize(open + 1, (int) (close - open - 1)) : 0;
            c = *close ? close + 1 : close;
          } else {
            if (aligned < 16)
              aligned = 16;     /* With no number: the greatest alignment which the target has for a type. */
            last_aligned = 16;
            Delete(swig4ada_last_aligned_as);
            swig4ada_last_aligned_as = 0;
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
    /* Of a typedef, which GCC aligns as it says last. That it is packed says nothing of a typedef. */
    if (last_aligned) {
      swig4ada_typedef_pending = last_aligned;
      Delete(swig4ada_typedef_pending_as);
      swig4ada_typedef_pending_as = last_aligned < 0 ? Copy(swig4ada_last_aligned_as) : 0;
    }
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
      if (own > 0)
	SetInt(each, "ada:align", own);
      else if (own < 0)
	Setattr(each, "ada:align_as", swig4ada_typedef_own_as[name]);     /* No number: the Ada module works it out. */
      else if (swig4ada_typedef_all > 0)
	SetInt(each, "ada:align", swig4ada_typedef_all);
      else if (swig4ada_typedef_all < 0)
	Setattr(each, "ada:align_as", swig4ada_typedef_all_as);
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


#line 2929 "CParse/parser.c"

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
  YYSYMBOL_LESSTHAN_OPERATOR = 107,        /* LESSTHAN_OPERATOR  */
  YYSYMBOL_GREATERTHAN_OPERATOR = 108,     /* GREATERTHAN_OPERATOR  */
  YYSYMBOL_LAND_OPERATOR = 109,            /* LAND_OPERATOR  */
  YYSYMBOL_AND_OPERATOR = 110,             /* AND_OPERATOR  */
  YYSYMBOL_STAR_OPERATOR = 111,            /* STAR_OPERATOR  */
  YYSYMBOL_LAMBDA = 112,                   /* LAMBDA  */
  YYSYMBOL_NAMED_CAST = 113,               /* NAMED_CAST  */
  YYSYMBOL_LESSTHANOREQUALTO = 114,        /* LESSTHANOREQUALTO  */
  YYSYMBOL_GREATERTHANOREQUALTO = 115,     /* GREATERTHANOREQUALTO  */
  YYSYMBOL_EQUALTO = 116,                  /* EQUALTO  */
  YYSYMBOL_NOTEQUALTO = 117,               /* NOTEQUALTO  */
  YYSYMBOL_LESSEQUALGREATER = 118,         /* LESSEQUALGREATER  */
  YYSYMBOL_ARROW = 119,                    /* ARROW  */
  YYSYMBOL_QUESTIONMARK = 120,             /* QUESTIONMARK  */
  YYSYMBOL_TYPES = 121,                    /* TYPES  */
  YYSYMBOL_PARMS = 122,                    /* PARMS  */
  YYSYMBOL_NONID = 123,                    /* NONID  */
  YYSYMBOL_DSTAR = 124,                    /* DSTAR  */
  YYSYMBOL_DCNOT = 125,                    /* DCNOT  */
  YYSYMBOL_TEMPLATE = 126,                 /* TEMPLATE  */
  YYSYMBOL_OPERATOR = 127,                 /* OPERATOR  */
  YYSYMBOL_CONVERSIONOPERATOR = 128,       /* CONVERSIONOPERATOR  */
  YYSYMBOL_PARSETYPE = 129,                /* PARSETYPE  */
  YYSYMBOL_PARSEPARM = 130,                /* PARSEPARM  */
  YYSYMBOL_PARSEPARMS = 131,               /* PARSEPARMS  */
  YYSYMBOL_DOXYGENSTRING = 132,            /* DOXYGENSTRING  */
  YYSYMBOL_DOXYGENPOSTSTRING = 133,        /* DOXYGENPOSTSTRING  */
  YYSYMBOL_LOR = 134,                      /* LOR  */
  YYSYMBOL_LAND = 135,                     /* LAND  */
  YYSYMBOL_OR = 136,                       /* OR  */
  YYSYMBOL_XOR = 137,                      /* XOR  */
  YYSYMBOL_AND = 138,                      /* AND  */
  YYSYMBOL_LSHIFT = 139,                   /* LSHIFT  */
  YYSYMBOL_RSHIFT = 140,                   /* RSHIFT  */
  YYSYMBOL_PLUS = 141,                     /* PLUS  */
  YYSYMBOL_MINUS = 142,                    /* MINUS  */
  YYSYMBOL_STAR = 143,                     /* STAR  */
  YYSYMBOL_SLASH = 144,                    /* SLASH  */
  YYSYMBOL_MODULO = 145,                   /* MODULO  */
  YYSYMBOL_UMINUS = 146,                   /* UMINUS  */
  YYSYMBOL_NOT = 147,                      /* NOT  */
  YYSYMBOL_LNOT = 148,                     /* LNOT  */
  YYSYMBOL_CAST = 149,                     /* CAST  */
  YYSYMBOL_DCOLON = 150,                   /* DCOLON  */
  YYSYMBOL_YYACCEPT = 151,                 /* $accept  */
  YYSYMBOL_program = 152,                  /* program  */
  YYSYMBOL_interface = 153,                /* interface  */
  YYSYMBOL_declaration = 154,              /* declaration  */
  YYSYMBOL_swig_directive = 155,           /* swig_directive  */
  YYSYMBOL_extend_directive = 156,         /* extend_directive  */
  YYSYMBOL_157_1 = 157,                    /* $@1  */
  YYSYMBOL_apply_directive = 158,          /* apply_directive  */
  YYSYMBOL_clear_directive = 159,          /* clear_directive  */
  YYSYMBOL_constant_directive = 160,       /* constant_directive  */
  YYSYMBOL_echo_directive = 161,           /* echo_directive  */
  YYSYMBOL_stringtype = 162,               /* stringtype  */
  YYSYMBOL_fname = 163,                    /* fname  */
  YYSYMBOL_fragment_directive = 164,       /* fragment_directive  */
  YYSYMBOL_include_directive = 165,        /* include_directive  */
  YYSYMBOL_166_2 = 166,                    /* @2  */
  YYSYMBOL_includetype = 167,              /* includetype  */
  YYSYMBOL_inline_directive = 168,         /* inline_directive  */
  YYSYMBOL_insert_directive = 169,         /* insert_directive  */
  YYSYMBOL_module_directive = 170,         /* module_directive  */
  YYSYMBOL_native_directive = 171,         /* native_directive  */
  YYSYMBOL_pragma_directive = 172,         /* pragma_directive  */
  YYSYMBOL_pragma_arg = 173,               /* pragma_arg  */
  YYSYMBOL_pragma_lang = 174,              /* pragma_lang  */
  YYSYMBOL_rename_directive = 175,         /* rename_directive  */
  YYSYMBOL_rename_namewarn = 176,          /* rename_namewarn  */
  YYSYMBOL_feature_directive = 177,        /* feature_directive  */
  YYSYMBOL_stringbracesemi = 178,          /* stringbracesemi  */
  YYSYMBOL_featattr = 179,                 /* featattr  */
  YYSYMBOL_varargs_directive = 180,        /* varargs_directive  */
  YYSYMBOL_varargs_parms = 181,            /* varargs_parms  */
  YYSYMBOL_typemap_directive = 182,        /* typemap_directive  */
  YYSYMBOL_typemap_type = 183,             /* typemap_type  */
  YYSYMBOL_tm_list = 184,                  /* tm_list  */
  YYSYMBOL_tm_list_builder = 185,          /* tm_list_builder  */
  YYSYMBOL_typemap_parm = 186,             /* typemap_parm  */
  YYSYMBOL_types_directive = 187,          /* types_directive  */
  YYSYMBOL_template_directive = 188,       /* template_directive  */
  YYSYMBOL_warn_directive = 189,           /* warn_directive  */
  YYSYMBOL_c_declaration = 190,            /* c_declaration  */
  YYSYMBOL_191_3 = 191,                    /* $@3  */
  YYSYMBOL_c_decl = 192,                   /* c_decl  */
  YYSYMBOL_auto_declarator = 193,          /* auto_declarator  */
  YYSYMBOL_auto_type = 194,                /* auto_type  */
  YYSYMBOL_c_decl_tail = 195,              /* c_decl_tail  */
  YYSYMBOL_196_4 = 196,                    /* $@4  */
  YYSYMBOL_initializer = 197,              /* initializer  */
  YYSYMBOL_cpp_trailing_rettype = 198,     /* cpp_trailing_rettype  */
  YYSYMBOL_cpp_trailing_declarator = 199,  /* cpp_trailing_declarator  */
  YYSYMBOL_cpp_alternate_rettype = 200,    /* cpp_alternate_rettype  */
  YYSYMBOL_cpp_lambda_decl = 201,          /* cpp_lambda_decl  */
  YYSYMBOL_lambda_introducer = 202,        /* lambda_introducer  */
  YYSYMBOL_lambda_template = 203,          /* lambda_template  */
  YYSYMBOL_lambda_body = 204,              /* lambda_body  */
  YYSYMBOL_lambda_tail = 205,              /* lambda_tail  */
  YYSYMBOL_206_5 = 206,                    /* $@5  */
  YYSYMBOL_c_enum_key = 207,               /* c_enum_key  */
  YYSYMBOL_c_enum_inherit = 208,           /* c_enum_inherit  */
  YYSYMBOL_c_enum_forward_decl = 209,      /* c_enum_forward_decl  */
  YYSYMBOL_enum_closed = 210,              /* enum_closed  */
  YYSYMBOL_enum_opened = 211,              /* enum_opened  */
  YYSYMBOL_c_enum_decl = 212,              /* c_enum_decl  */
  YYSYMBOL_c_constructor_decl = 213,       /* c_constructor_decl  */
  YYSYMBOL_deduction_guide = 214,          /* deduction_guide  */
  YYSYMBOL_cpp_declaration = 215,          /* cpp_declaration  */
  YYSYMBOL_cpp_class_decl = 216,           /* cpp_class_decl  */
  YYSYMBOL_217_6 = 217,                    /* @6  */
  YYSYMBOL_218_7 = 218,                    /* $@7  */
  YYSYMBOL_219_8 = 219,                    /* @8  */
  YYSYMBOL_220_9 = 220,                    /* $@9  */
  YYSYMBOL_cpp_opt_declarators = 221,      /* cpp_opt_declarators  */
  YYSYMBOL_cpp_forward_class_decl = 222,   /* cpp_forward_class_decl  */
  YYSYMBOL_cpp_template_decl = 223,        /* cpp_template_decl  */
  YYSYMBOL_224_10 = 224,                   /* $@10  */
  YYSYMBOL_cpp_template_possible = 225,    /* cpp_template_possible  */
  YYSYMBOL_cpp_concept_decl = 226,         /* cpp_concept_decl  */
  YYSYMBOL_template_parms = 227,           /* template_parms  */
  YYSYMBOL_template_parms_builder = 228,   /* template_parms_builder  */
  YYSYMBOL_templateparameter = 229,        /* templateparameter  */
  YYSYMBOL_cpp_using_decl = 230,           /* cpp_using_decl  */
  YYSYMBOL_using_conversion = 231,         /* using_conversion  */
  YYSYMBOL_using_scope = 232,              /* using_scope  */
  YYSYMBOL_cpp_namespace_decl = 233,       /* cpp_namespace_decl  */
  YYSYMBOL_234_11 = 234,                   /* @11  */
  YYSYMBOL_235_12 = 235,                   /* @12  */
  YYSYMBOL_cpp_members = 236,              /* cpp_members  */
  YYSYMBOL_cpp_members_builder = 237,      /* cpp_members_builder  */
  YYSYMBOL_cpp_member_no_dox = 238,        /* cpp_member_no_dox  */
  YYSYMBOL_cpp_member = 239,               /* cpp_member  */
  YYSYMBOL_240_13 = 240,                   /* $@13  */
  YYSYMBOL_cpp_constructor_decl = 241,     /* cpp_constructor_decl  */
  YYSYMBOL_cpp_destructor_decl = 242,      /* cpp_destructor_decl  */
  YYSYMBOL_cpp_conversion_operator = 243,  /* cpp_conversion_operator  */
  YYSYMBOL_cpp_catch_decl = 244,           /* cpp_catch_decl  */
  YYSYMBOL_cpp_static_assert = 245,        /* cpp_static_assert  */
  YYSYMBOL_cpp_protection_decl = 246,      /* cpp_protection_decl  */
  YYSYMBOL_cpp_swig_directive = 247,       /* cpp_swig_directive  */
  YYSYMBOL_cpp_vend = 248,                 /* cpp_vend  */
  YYSYMBOL_anonymous_bitfield = 249,       /* anonymous_bitfield  */
  YYSYMBOL_anon_bitfield_type = 250,       /* anon_bitfield_type  */
  YYSYMBOL_storage_class = 251,            /* storage_class  */
  YYSYMBOL_storage_class_list = 252,       /* storage_class_list  */
  YYSYMBOL_storage_class_raw = 253,        /* storage_class_raw  */
  YYSYMBOL_parms = 254,                    /* parms  */
  YYSYMBOL_rawparms = 255,                 /* rawparms  */
  YYSYMBOL_parm_no_dox = 256,              /* parm_no_dox  */
  YYSYMBOL_parm = 257,                     /* parm  */
  YYSYMBOL_valparms = 258,                 /* valparms  */
  YYSYMBOL_valparms_builder = 259,         /* valparms_builder  */
  YYSYMBOL_valparm = 260,                  /* valparm  */
  YYSYMBOL_def_args = 261,                 /* def_args  */
  YYSYMBOL_parameter_declarator = 262,     /* parameter_declarator  */
  YYSYMBOL_plain_declarator = 263,         /* plain_declarator  */
  YYSYMBOL_declarator = 264,               /* declarator  */
  YYSYMBOL_notso_direct_declarator = 265,  /* notso_direct_declarator  */
  YYSYMBOL_direct_declarator = 266,        /* direct_declarator  */
  YYSYMBOL_abstract_declarator = 267,      /* abstract_declarator  */
  YYSYMBOL_direct_abstract_declarator = 268, /* direct_abstract_declarator  */
  YYSYMBOL_pointer = 269,                  /* pointer  */
  YYSYMBOL_further_member_pointer = 270,   /* further_member_pointer  */
  YYSYMBOL_member_pointer_tail = 271,      /* member_pointer_tail  */
  YYSYMBOL_unnamed_declarator = 272,       /* unnamed_declarator  */
  YYSYMBOL_cv_ref_qualifier = 273,         /* cv_ref_qualifier  */
  YYSYMBOL_ref_qualifier = 274,            /* ref_qualifier  */
  YYSYMBOL_type_qualifier = 275,           /* type_qualifier  */
  YYSYMBOL_type_qualifier_raw = 276,       /* type_qualifier_raw  */
  YYSYMBOL_type = 277,                     /* type  */
  YYSYMBOL_rawtype = 278,                  /* rawtype  */
  YYSYMBOL_type_right = 279,               /* type_right  */
  YYSYMBOL_decltype = 280,                 /* decltype  */
  YYSYMBOL_281_14 = 281,                   /* @14  */
  YYSYMBOL_282_15 = 282,                   /* @15  */
  YYSYMBOL_decltypeexpr = 283,             /* decltypeexpr  */
  YYSYMBOL_primitive_type = 284,           /* primitive_type  */
  YYSYMBOL_primitive_type_list = 285,      /* primitive_type_list  */
  YYSYMBOL_type_specifier = 286,           /* type_specifier  */
  YYSYMBOL_definetype = 287,               /* definetype  */
  YYSYMBOL_default_delete = 288,           /* default_delete  */
  YYSYMBOL_deleted_definition = 289,       /* deleted_definition  */
  YYSYMBOL_explicit_default = 290,         /* explicit_default  */
  YYSYMBOL_ename = 291,                    /* ename  */
  YYSYMBOL_constant_directives = 292,      /* constant_directives  */
  YYSYMBOL_optional_ignored_defines = 293, /* optional_ignored_defines  */
  YYSYMBOL_optional_enum_value_defines = 294, /* optional_enum_value_defines  */
  YYSYMBOL_enumlist = 295,                 /* enumlist  */
  YYSYMBOL_enumlist_item = 296,            /* enumlist_item  */
  YYSYMBOL_edecl_with_dox = 297,           /* edecl_with_dox  */
  YYSYMBOL_edecl = 298,                    /* edecl  */
  YYSYMBOL_etype = 299,                    /* etype  */
  YYSYMBOL_expr = 300,                     /* expr  */
  YYSYMBOL_exprmem = 301,                  /* exprmem  */
  YYSYMBOL_constraint = 302,               /* constraint  */
  YYSYMBOL_constraint_or = 303,            /* constraint_or  */
  YYSYMBOL_constraint_and = 304,           /* constraint_and  */
  YYSYMBOL_constraint_primary = 305,       /* constraint_primary  */
  YYSYMBOL_306_16 = 306,                   /* @16  */
  YYSYMBOL_requires_expression = 307,      /* requires_expression  */
  YYSYMBOL_requirement_parameter_list_opt = 308, /* requirement_parameter_list_opt  */
  YYSYMBOL_requirement_body = 309,         /* requirement_body  */
  YYSYMBOL_exprsimple = 310,               /* exprsimple  */
  YYSYMBOL_valexpr = 311,                  /* valexpr  */
  YYSYMBOL_exprnum = 312,                  /* exprnum  */
  YYSYMBOL_exprcompound = 313,             /* exprcompound  */
  YYSYMBOL_variadic_opt = 314,             /* variadic_opt  */
  YYSYMBOL_inherit = 315,                  /* inherit  */
  YYSYMBOL_raw_inherit = 316,              /* raw_inherit  */
  YYSYMBOL_317_17 = 317,                   /* $@17  */
  YYSYMBOL_base_list = 318,                /* base_list  */
  YYSYMBOL_base_specifier = 319,           /* base_specifier  */
  YYSYMBOL_320_18 = 320,                   /* @18  */
  YYSYMBOL_321_19 = 321,                   /* @19  */
  YYSYMBOL_base_name = 322,                /* base_name  */
  YYSYMBOL_access_specifier = 323,         /* access_specifier  */
  YYSYMBOL_templcpptype = 324,             /* templcpptype  */
  YYSYMBOL_cpptype = 325,                  /* cpptype  */
  YYSYMBOL_classkey = 326,                 /* classkey  */
  YYSYMBOL_classkeyopt = 327,              /* classkeyopt  */
  YYSYMBOL_opt_virtual = 328,              /* opt_virtual  */
  YYSYMBOL_virt_specifier_seq = 329,       /* virt_specifier_seq  */
  YYSYMBOL_virt_specifier_seq_opt = 330,   /* virt_specifier_seq_opt  */
  YYSYMBOL_requires_clause_opt = 331,      /* requires_clause_opt  */
  YYSYMBOL_class_virt_specifier_opt = 332, /* class_virt_specifier_opt  */
  YYSYMBOL_exception_specification = 333,  /* exception_specification  */
  YYSYMBOL_qualifiers_exception_specification = 334, /* qualifiers_exception_specification  */
  YYSYMBOL_cpp_const = 335,                /* cpp_const  */
  YYSYMBOL_ctor_end = 336,                 /* ctor_end  */
  YYSYMBOL_ctor_initializer = 337,         /* ctor_initializer  */
  YYSYMBOL_mem_initializer_list = 338,     /* mem_initializer_list  */
  YYSYMBOL_mem_initializer = 339,          /* mem_initializer  */
  YYSYMBOL_less_valparms_greater = 340,    /* less_valparms_greater  */
  YYSYMBOL_identifier = 341,               /* identifier  */
  YYSYMBOL_idstring = 342,                 /* idstring  */
  YYSYMBOL_idstringopt = 343,              /* idstringopt  */
  YYSYMBOL_idcolon = 344,                  /* idcolon  */
  YYSYMBOL_idcolontail = 345,              /* idcolontail  */
  YYSYMBOL_idtemplate = 346,               /* idtemplate  */
  YYSYMBOL_idtemplatetemplate = 347,       /* idtemplatetemplate  */
  YYSYMBOL_idcolonnt = 348,                /* idcolonnt  */
  YYSYMBOL_idcolontailnt = 349,            /* idcolontailnt  */
  YYSYMBOL_string = 350,                   /* string  */
  YYSYMBOL_wstring = 351,                  /* wstring  */
  YYSYMBOL_stringbrace = 352,              /* stringbrace  */
  YYSYMBOL_options = 353,                  /* options  */
  YYSYMBOL_kwargs = 354,                   /* kwargs  */
  YYSYMBOL_kwargs_builder = 355,           /* kwargs_builder  */
  YYSYMBOL_stringnum = 356                 /* stringnum  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;


/* Second part of user prologue.  */
#line 3187 "CParse/parser.y"


// Default-initialised instances of token types to avoid uninitialised fields.
// The compiler will initialise all fields to zero or NULL for us.

static const struct Decl default_decl;
static const struct Define default_dtype;

/* C++ decltype/auto type deduction. */
/* swig4ada: the type which a variable or a function is declared with, its declarator and all, as it is named from any scope.
 * Null where there is none, or where it is an 'auto' which was not deduced.  The caller owns the result. */
static SwigType *declared_type(Node *n) {
  SwigType *type = Getattr(n, "type");
  Symtab *symtab = Getattr(n, "sym:symtab");
  if (!type || Equal(type, "auto")) return NULL;
  type = Copy(type);
  if (Getattr(n, "decl")) SwigType_push(type, Getattr(n, "decl"));
  if (symtab) {
    SwigType *qualified = Swig_symbol_type_qualify(type, symtab);
    Delete(type);
    type = qualified;
  }
  return type;
}

/* swig4ada: the type of an enumeration, as it is named from any scope: 'enum n::Colour'.  The caller owns the result. */
static SwigType *enumeration_type(Node *n) {
  String *name = Getattr(n, "name");
  String *scope = name ? Swig_symbol_qualified(n) : NULL;
  SwigType *type = Getattr(n, "type") ? Copy(Getattr(n, "type")) : NULL;
  if (type && Len(scope) && !Strstr(name, "::")) {
    Delete(type);
    type = NewStringf("enum %s::%s", scope, name);
  }
  Delete(scope);
  return type;
}

/* swig4ada: the type which 'decltype' gives.  That of a name is the one which it is declared with, and a name in brackets of
 * its own is a reference to what it names.  Upstream gave the "type" of the declaration alone, less its declarator, so that a
 * pointer, an array, a function and a reference were each taken for what they point to, hold, return or name; and gave that
 * very string, so that what the declaration pushed onto it was pushed onto the type of the name too.  The caller owns the
 * result. */
static SwigType *deduce_type(const struct Define *dtype) {
  Node *n;
  if (!dtype->val) return NULL;
  n = Swig_symbol_clookup(dtype->val, 0);
  if (!n && *Char(dtype->val) == '(') {
    String *name = Copy(dtype->val);
    while (Len(name) > 2 && *Char(name) == '(' && Char(name)[Len(name) - 1] == ')') {
      Delitem(name, 0);
      Delitem(name, DOH_END);
    }
    n = Swig_symbol_clookup(name, 0);
    Delete(name);
    if (n && Equal(nodeType(n), "cdecl")) {
      SwigType *type = declared_type(n);
      if (type) {
	if (SwigType_isrvalue_reference(type)) SwigType_del_rvalue_reference(type);
	if (!SwigType_isreference(type)) SwigType_add_reference(type);
      }
      return type;
    }
  }
  if (n) {
    if (Strcmp(nodeType(n),"enumitem") == 0) {
      /* For an enumitem, the "type" attribute gives us the underlying integer
       * type - we want the "type" attribute from the enum itself, which is
       * "parentNode".
       */
      n = Getattr(n, "parentNode");
      return enumeration_type(n);
    }
    return declared_type(n);
  } else if (dtype->type != T_AUTO && dtype->type != T_UNKNOWN) {
    /* Try to deduce the type from the T_* type code. */
    String *deduced_type = NewSwigType(dtype->type);
    if (Len(deduced_type) > 0) return deduced_type;
    Delete(deduced_type);
  }
  return NULL;
}

/* swig4ada: a qualifier ahead of a type.  The type which 'decltype' gives may be a reference or a function, which takes none,
 * or an array, whose elements take it, or have the qualifier already. */
static void qualify_type(SwigType *type, String *qualifier) {
  if (SwigType_isreference(type) || SwigType_isrvalue_reference(type) || SwigType_isfunction(type)) return;
  if (SwigType_isarray(type)) {
    SwigType *arrays = SwigType_pop_arrays(type);
    SwigType_push(type, qualifier);
    SwigType_push(type, arrays);
    Delete(arrays);
  } else if (SwigType_isqualifier(type)) {
    if (Strstr(qualifier, "const")) SwigType_add_qualifier(type, "const");
    if (Strstr(qualifier, "volatile")) SwigType_add_qualifier(type, "volatile");
  } else {
    SwigType_push(type, qualifier);
  }
}

/* swig4ada: a declarator whose innermost part is a reference, of a type which is one, as 'decltype' may give, makes one
 * reference: 'decltype (r) &'.  It is one to an rvalue where both are. */
static void collapse_references(SwigType *type, SwigType *declarator) {
  int length = declarator ? Len(declarator) : 0;
  int of_rvalue = SwigType_isrvalue_reference(type);
  const char *last = length >= 2 ? Char(declarator) + length - 2 : "";
  if (!(of_rvalue || SwigType_isreference(type)) || !(strcmp(last, "r.") == 0 || strcmp(last, "z.") == 0)) return;
  if (length > 2 && last[-1] != '.') return;
  if (of_rvalue && *last == 'r') {
    SwigType_del_rvalue_reference(type);
    SwigType_add_reference(type);
  }
  Delitem(declarator, DOH_END);
  Delitem(declarator, DOH_END);
}

/* swig4ada: a declaration whose type is one which 'decltype' gives is made as it is where the type is written out.  One of
 * a reference is collapsed, and the part of a function goes to the declarator: 'decltype (f) g;' declares a function, with
 * the parameters of that.  Each name of a declaration has its own copy of the type. */
static void settle_declaration(Node *n) {
  SwigType *type = Getattr(n, "type");
  SwigType *declarator = Getattr(n, "decl");
  if (!type) return;
  if (SwigType_isreference(type) || SwigType_isrvalue_reference(type)) {
    type = Copy(type);
    declarator = declarator ? Copy(declarator) : NewStringEmpty();
    collapse_references(type, declarator);
  } else if (SwigType_isfunction(type)) {
    SwigType *function;
    if (!SwigType_isfunction(declarator))     /* One which returns a pointer to such has parameters of its own. */
      Setattr(n, "parms", SwigType_function_parms(type, n));
    type = Copy(type);
    function = SwigType_pop_function(type);
    if (declarator) SwigType_push(function, declarator);
    declarator = function;
  } else {
    return;
  }
  Setattr(n, "type", type);
  Setattr(n, "decl", declarator);
  Delete(type);
  Delete(declarator);
}

/* swig4ada: the type of a variable which is 'auto', as C++ deduces it: for 'auto' that which a value of the initialiser
 * has, and for 'auto &' (is_reference) that which the object has.  Upstream asked deduce_type(), which gives the type
 * that the name is declared with, so that a copy of a constant was taken for a constant.  The caller owns the result. */
static SwigType *deduce_auto_type(const struct Define *dtype, int is_reference) {
  Node *n;
  if (!dtype->val) return NULL;
  n = Swig_symbol_clookup(dtype->val, 0);
  if (n) {
    SwigType *type;
    SwigType *reduced;
    if (Strcmp(nodeType(n),"enumitem") == 0) {
      /* For an enumitem, the "type" attribute gives us the underlying integer
       * type - we want the "type" attribute from the enum itself, which is
       * "parentNode".
       */
      n = Getattr(n, "parentNode");
      return is_reference ? NULL : enumeration_type(n);
    }
    type = declared_type(n);
    if (!type) return NULL;

    /* A typedef of a reference, a constant, an array or a function is seen through. */
    reduced = Swig_symbol_typedef_reduce(type, Getattr(n, "sym:symtab"));
    if (SwigType_isreference(reduced) || SwigType_isrvalue_reference(reduced) || SwigType_isqualifier(reduced) ||
	SwigType_isarray(reduced) || SwigType_isfunction(reduced)) {
      Delete(type);
      type = reduced;
    } else {
      Delete(reduced);
    }

    if (SwigType_isreference(type)) {
      SwigType_del_reference(type);
    } else if (SwigType_isrvalue_reference(type)) {
      SwigType_del_rvalue_reference(type);
    }
    if (is_reference) {
      if (SwigType_isarray(type) || SwigType_isfunction(type)) {
	Delete(type);
	return NULL;
      }
      return type;
    }
    while (SwigType_isqualifier(type)) {
      Delete(SwigType_pop(type));
    }
    if (SwigType_isarray(type)) {
      SwigType_del_array(type);
      SwigType_add_pointer(type);
    } else if (SwigType_isfunction(type)) {
      SwigType_add_pointer(type);
    }
    return type;
  } else if (!is_reference && dtype->type != T_AUTO && dtype->type != T_UNKNOWN) {
    /* Try to deduce the type from the T_* type code. */
    String *deduced_type = NewSwigType(dtype->type);
    if (Len(deduced_type) > 0) return deduced_type;
    Delete(deduced_type);
  }
  return NULL;
}

/* swig4ada: the node of a variable which is declared 'auto', with the qualifiers which stand beside the 'auto'.  One whose
 * type is not deduced, as 'dtype' is null or the declarator is neither a name alone nor a reference, has the type 'auto',
 * by which add_symbols() leaves it out with a warning. */
static Node *new_auto_variable(String *storage, String *qualifiers, const struct Decl *declarator, const struct Define *dtype) {
  Node *n = new_node("cdecl");
  SwigType *type = NULL;
  int is_reference = declarator->type && Equal(declarator->type, "r.");
  if (dtype && (is_reference || Len(declarator->type) == 0))
    type = deduce_auto_type(dtype, is_reference);
  if (type) {
    if (Strstr(qualifiers, "const")) SwigType_add_qualifier(type, "const");
    if (Strstr(qualifiers, "volatile")) SwigType_add_qualifier(type, "volatile");
  } else {
    type = NewString("auto");
  }
  Setattr(n, "type", type);
  Setattr(n, "storage", storage);
  Setattr(n, "name", declarator->id);
  Setattr(n, "decl", declarator->type ? declarator->type : NewStringEmpty());
  if (dtype) {
    Setattr(n, "value", dtype->val);
    if (dtype->stringval) Setattr(n, "stringval", dtype->stringval);
    if (dtype->numval) Setattr(n, "numval", dtype->numval);
  }
  Setattr(n, "valuetype", type);
  Delete(type);
  swig4ada_take_asm_labels(n);     /* And whether it is 'inline'. */
  return n;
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


#line 3611 "CParse/parser.c"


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
#define YYLAST   10894

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  151
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  206
/* YYNRULES -- Number of rules.  */
#define YYNRULES  728
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  1316

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   405


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX) YY_CAST (yysymbol_kind_t, YYX)

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,  3488,  3488,  3500,  3504,  3507,  3510,  3513,  3516,  3521,
    3530,  3535,  3544,  3549,  3550,  3551,  3552,  3553,  3562,  3578,
    3589,  3590,  3591,  3592,  3593,  3594,  3595,  3596,  3597,  3598,
    3599,  3600,  3601,  3602,  3603,  3604,  3605,  3606,  3607,  3614,
    3614,  3697,  3707,  3721,  3751,  3776,  3794,  3798,  3809,  3818,
    3831,  3838,  3842,  3853,  3863,  3878,  3891,  3891,  3952,  3953,
    3960,  3978,  4012,  4017,  4027,  4033,  4051,  4094,  4101,  4128,
    4134,  4141,  4142,  4145,  4146,  4153,  4199,  4245,  4256,  4259,
    4286,  4292,  4300,  4306,  4314,  4315,  4316,  4319,  4325,  4332,
    4368,  4369,  4403,  4422,  4432,  4447,  4469,  4474,  4477,  4488,
    4499,  4504,  4517,  4529,  4814,  4824,  4831,  4832,  4833,  4837,
    4837,  4880,  4886,  4905,  4919,  4926,  5026,  5077,  5141,  5208,
    5254,  5301,  5343,  5385,  5390,  5401,  5402,  5412,  5413,  5414,
    5415,  5423,  5427,  5427,  5457,  5461,  5472,  5473,  5488,  5491,
    5499,  5502,  5506,  5510,  5514,  5518,  5521,  5528,  5529,  5530,
    5531,  5535,  5536,  5540,  5544,  5549,  5554,  5565,  5571,  5577,
    5585,  5590,  5593,  5596,  5600,  5601,  5601,  5613,  5616,  5619,
    5628,  5631,  5638,  5658,  5665,  5676,  5707,  5838,  5897,  5907,
    5908,  5909,  5910,  5911,  5912,  5921,  6018,  5921,  6210,  6257,
    6210,  6430,  6431,  6448,  6468,  6468,  6709,  6718,  6722,  6728,
    6735,  6739,  6745,  6746,  6747,  6748,  6751,  6752,  6753,  6754,
    6764,  6772,  6775,  6780,  6783,  6794,  6802,  6810,  6818,  6887,
    6898,  6909,  6921,  6931,  6943,  6978,  6988,  6994,  6994,  7052,
    7052,  7074,  7101,  7104,  7109,  7112,  7117,  7123,  7127,  7158,
    7159,  7176,  7177,  7178,  7179,  7180,  7181,  7182,  7187,  7188,
    7189,  7190,  7191,  7192,  7193,  7194,  7195,  7196,  7198,  7199,
    7203,  7207,  7207,  7226,  7266,  7307,  7328,  7351,  7375,  7400,
    7425,  7433,  7440,  7447,  7455,  7463,  7466,  7468,  7469,  7470,
    7471,  7472,  7473,  7474,  7475,  7478,  7482,  7487,  7494,  7514,
    7515,  7516,  7518,  7524,  7566,  7569,  7570,  7578,  7579,  7589,
    7590,  7591,  7592,  7593,  7594,  7595,  7602,  7614,  7615,  7619,
    7624,  7630,  7637,  7644,  7649,  7664,  7679,  7694,  7710,  7726,
    7734,  7735,  7741,  7749,  7754,  7757,  7768,  7799,  7807,  7816,
    7819,  7827,  7833,  7839,  7845,  7851,  7859,  7882,  7899,  7918,
    7937,  7942,  7950,  7959,  7968,  7972,  7981,  7992,  8000,  8011,
    8026,  8038,  8051,  8061,  8075,  8084,  8094,  8104,  8114,  8126,
    8138,  8151,  8162,  8173,  8185,  8199,  8204,  8210,  8222,  8230,
    8241,  8252,  8263,  8282,  8288,  8301,  8313,  8322,  8329,  8336,
    8347,  8359,  8370,  8382,  8393,  8404,  8426,  8439,  8444,  8450,
    8456,  8462,  8471,  8480,  8481,  8490,  8499,  8505,  8511,  8516,
    8522,  8530,  8541,  8552,  8563,  8568,  8573,  8576,  8605,  8623,
    8630,  8642,  8647,  8651,  8656,  8666,  8672,  8680,  8681,  8685,
    8689,  8694,  8702,  8703,  8709,  8715,  8723,  8732,  8736,  8745,
    8748,  8753,  8760,  8764,  8770,  8774,  8780,  8781,  8782,  8788,
    8794,  8798,  8799,  8803,  8810,  8815,  8821,  8822,  8823,  8824,
    8826,  8829,  8832,  8835,  8841,  8835,  8858,  8861,  8878,  8904,
    8905,  8959,  8963,  8967,  8971,  8975,  8979,  8983,  8987,  8991,
    8995,  8999,  9003,  9007,  9011,  9017,  9018,  9021,  9022,  9026,
    9034,  9043,  9044,  9047,  9048,  9052,  9053,  9058,  9059,  9069,
    9073,  9078,  9084,  9094,  9105,  9116,  9121,  9126,  9127,  9133,
    9141,  9160,  9178,  9179,  9213,  9217,  9221,  9225,  9229,  9234,
    9239,  9253,  9278,  9317,  9320,  9321,  9326,  9327,  9332,  9338,
    9338,  9355,  9361,  9378,  9381,  9386,  9393,  9394,  9395,  9401,
    9407,  9420,  9435,  9443,  9451,  9458,  9468,  9475,  9476,  9486,
    9494,  9505,  9544,  9554,  9564,  9574,  9585,  9596,  9617,  9640,
    9641,  9642,  9643,  9644,  9645,  9646,  9647,  9648,  9649,  9652,
    9663,  9674,  9679,  9684,  9689,  9694,  9699,  9704,  9709,  9714,
    9719,  9724,  9729,  9734,  9739,  9744,  9753,  9764,  9769,  9774,
    9779,  9784,  9801,  9806,  9811,  9816,  9821,  9826,  9831,  9836,
    9841,  9846,  9851,  9856,  9861,  9866,  9875,  9885,  9890,  9895,
    9900,  9905,  9911,  9926,  9933,  9959,  9970,  9975,  9982,  9985,
    9990,  9993,  9993,  9994,  9997, 10019, 10030, 10030, 10053, 10053,
   10077, 10078, 10083, 10084, 10085, 10088, 10093, 10100, 10101, 10105,
   10111, 10114, 10117, 10122, 10123, 10126, 10127, 10130, 10133, 10136,
   10139, 10144, 10145, 10157, 10160, 10165, 10168, 10173, 10178, 10182,
   10186, 10192, 10197, 10203, 10208, 10211, 10218, 10219, 10223, 10227,
   10232, 10243, 10254, 10260, 10266, 10272, 10286, 10287, 10290, 10291,
   10292, 10293, 10296, 10308, 10314, 10323, 10324, 10325, 10328, 10329,
   10330, 10333, 10334, 10337, 10342, 10347, 10351, 10355, 10358, 10363,
   10369, 10373, 10376, 10380, 10386, 10389, 10396, 10397, 10401, 10409,
   10413, 10417, 10420, 10423, 10426, 10432, 10436, 10439, 10443, 10449,
   10456, 10458, 10464, 10470, 10476, 10479, 10480, 10484, 10487, 10500,
   10504, 10509, 10516, 10525, 10530, 10537, 10542, 10551, 10552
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
  "GREATERTHAN", "DELETE_KW", "DEFAULT", "LESSTHAN_OPERATOR",
  "GREATERTHAN_OPERATOR", "LAND_OPERATOR", "AND_OPERATOR", "STAR_OPERATOR",
  "LAMBDA", "NAMED_CAST", "LESSTHANOREQUALTO", "GREATERTHANOREQUALTO",
  "EQUALTO", "NOTEQUALTO", "LESSEQUALGREATER", "ARROW", "QUESTIONMARK",
  "TYPES", "PARMS", "NONID", "DSTAR", "DCNOT", "TEMPLATE", "OPERATOR",
  "CONVERSIONOPERATOR", "PARSETYPE", "PARSEPARM", "PARSEPARMS",
  "DOXYGENSTRING", "DOXYGENPOSTSTRING", "LOR", "LAND", "OR", "XOR", "AND",
  "LSHIFT", "RSHIFT", "PLUS", "MINUS", "STAR", "SLASH", "MODULO", "UMINUS",
  "NOT", "LNOT", "CAST", "DCOLON", "$accept", "program", "interface",
  "declaration", "swig_directive", "extend_directive", "$@1",
  "apply_directive", "clear_directive", "constant_directive",
  "echo_directive", "stringtype", "fname", "fragment_directive",
  "include_directive", "@2", "includetype", "inline_directive",
  "insert_directive", "module_directive", "native_directive",
  "pragma_directive", "pragma_arg", "pragma_lang", "rename_directive",
  "rename_namewarn", "feature_directive", "stringbracesemi", "featattr",
  "varargs_directive", "varargs_parms", "typemap_directive",
  "typemap_type", "tm_list", "tm_list_builder", "typemap_parm",
  "types_directive", "template_directive", "warn_directive",
  "c_declaration", "$@3", "c_decl", "auto_declarator", "auto_type",
  "c_decl_tail", "$@4", "initializer", "cpp_trailing_rettype",
  "cpp_trailing_declarator", "cpp_alternate_rettype", "cpp_lambda_decl",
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
  "direct_abstract_declarator", "pointer", "further_member_pointer",
  "member_pointer_tail", "unnamed_declarator", "cv_ref_qualifier",
  "ref_qualifier", "type_qualifier", "type_qualifier_raw", "type",
  "rawtype", "type_right", "decltype", "@14", "@15", "decltypeexpr",
  "primitive_type", "primitive_type_list", "type_specifier", "definetype",
  "default_delete", "deleted_definition", "explicit_default", "ename",
  "constant_directives", "optional_ignored_defines",
  "optional_enum_value_defines", "enumlist", "enumlist_item",
  "edecl_with_dox", "edecl", "etype", "expr", "exprmem", "constraint",
  "constraint_or", "constraint_and", "constraint_primary", "@16",
  "requires_expression", "requirement_parameter_list_opt",
  "requirement_body", "exprsimple", "valexpr", "exprnum", "exprcompound",
  "variadic_opt", "inherit", "raw_inherit", "$@17", "base_list",
  "base_specifier", "@18", "@19", "base_name", "access_specifier",
  "templcpptype", "cpptype", "classkey", "classkeyopt", "opt_virtual",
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

#define YYPACT_NINF (-1220)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-695)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
     367,  8859,  8968,   461,   127,  8265, -1220, -1220, -1220, -1220,
   -1220, -1220, -1220, -1220, -1220, -1220, -1220, -1220, -1220, -1220,
   -1220, -1220, -1220, -1220, -1220, -1220, -1220, -1220, -1220, -1220,
     310,   103,   103,   314,   997, -1220, -1220,   261,   365,  9646,
     676, -1220,   234,  9715, -1220,  1461,   491, -1220, -1220, -1220,
    3307, -1220,   676,   365,   344,   124, -1220,   527, -1220,  9244,
   -1220,   415, -1220, -1220, -1220,   537, -1220, -1220,    64,   580,
    9390, -1220, -1220,   580,   584,   590,   594, -1220, -1220, -1220,
     620, -1220,   634, -1220, -1220,  1059,   381,   664,   239,   689,
     112,  9784,  9784,   699,   703,   760,   733, 10060, -1220, -1220,
   -1220, -1220, -1220, -1220, -1220, -1220, -1220, -1220, -1220,   580,
   -1220, -1220, -1220, -1220, -1220, -1220,  1521, -1220, -1220, -1220,
   -1220, -1220, -1220, -1220, -1220, -1220, -1220, -1220, -1220, -1220,
   -1220, -1220, -1220, -1220, -1220, -1220, -1220, -1220,  9853,  1536,
   -1220, -1220, -1220, -1220, -1220, -1220, -1220,  7902,  3365,  4080,
      78,   247,   320,   926,   676, -1220, -1220,   722,   377, -1220,
     453,   156,  1232,   722,   668,   327,  3508, -1220, -1220, -1220,
   -1220,   997, -1220,   926,   702, -1220, -1220, -1220,   926, -1220,
   -1220, -1220,   997,   131,   457, -1220, -1220,   755, -1220,    41,
   -1220,   331, -1220, 10220,   126,   331,   331,   218,  9991,  2368,
     752,   174, -1220,   625,   131,   131,   331,  9106,  9244, -1220,
     676,   676,   764,   684,   687,   151, -1220,   285,   775,   131,
   -1220, -1220,   331, -1220,   821,  9244,   789,   573,   792,   798,
   -1220,   331,   760,   821,  9244, -1220, -1220,   676,  9175,   676,
     676, -1220, -1220,   676,   317,   760,   383,   609,  1713,   331,
     553,  1309,  1983,   727,   926,  2458,   676,  9922,  2498,   179,
     774,   760, -1220, -1220,  8023,  1584,  1584,   826,   829,  1595,
     194, -1220, -1220, -1220, -1220, -1220, -1220, -1220, -1220, -1220,
   -1220, -1220, -1220, -1220,  7512, -1220,  9577,   831,   834,   835,
   -1220, -1220, -1220,   365,  7512,  7512,  7512,  7512,  7512,  7512,
     104,   822, -1220, -1220, -1220,  3903,    73, -1220, -1220, -1220,
   -1220, -1220,    28,   543,   552, -1220, 10618,   846,  8023,  1983,
     676,   588,   453, -1220, -1220,  1983,   588,   453, -1220,   926,
   -1220, -1220,  9244,  4223,  9244,  4366,  1983,  1718,  1824,   926,
     588,   453, -1220,   779,   588,   453, -1220,   356,   131, -1220,
   -1220,   124, -1220,   795,   862, -1220,   686,  3903,    49,   395,
   -1220,   926,   997, -1220, -1220, -1220,   124,   906,  9037, -1220,
     869, -1220, -1220,   881,   821,   676,   676, -1220, -1220,   872,
     882,   887, -1220, -1220, -1220,  1322,   722,   607,  3651, -1220,
   -1220, -1220, -1220,   676,   890,   878,   894,   899,   901, -1220,
     905,   556,   907, -1220,  9991, -1220,   908,  9991,   457, -1220,
     676, -1220,   921,   922, -1220,   929,  9784, -1220, -1220,   615,
   -1220, -1220,  9784, -1220,   931, -1220,   566,   486,   937,   577,
     892,   877,   954, -1220, -1220,   287,   968, -1220, -1220, -1220,
   -1220,   250,  2385,  2385,  1126,   -17,   885,   973,    66,  1983,
    1983,   993,  9244,  1983,  2029,  2234,   914,  1875,   926,  1322,
    2799,   962,   964,    53,   926,  8144,  2799, -1220,   999, -1220,
     512,  2368,   821,  3101,   538,   538,  7859,   258,   641, -1220,
     669,  1023, -1220,   538,   538,  1076,   925,  1120, 10409,   943,
   -1220,  1012,   104, -1220, -1220, -1220,  9244,  1008,  1016,  4760,
   -1220, -1220, -1220, -1220, -1220, -1220, -1220, -1220,  4509,  4652,
    7512,  7512,  7512,  4795,  4938,  5081,  5224,  7512,  7512,  5367,
    5510,  5653,  5796,  5939,  6082,  6225,  6368,  6511,  6654,  6797,
    6940, -1220,  1055,  1057,  1058,  1060, -1220, -1220, -1220, -1220,
    9244,  2305,    37,   588, -1220,  9244,  7083,   588,  1026, -1220,
   10657,  1028, -1220, 10710,   588,  1983,   588,   453, -1220,  1983,
     588,   453, -1220,   926,   521,  1983,  1029,  2456,   588,   453,
     520, -1220,  2263,   365, -1220, -1220,  3508, -1220, -1220, -1220,
   -1220,  9244, -1220,  9244,   472,  1036, -1220, -1220,  3017, -1220,
     331,  1038,  9244,  1046,  1047, -1220,   391,  3073,  1050,  9244,
    2368,  1064, -1220,  1052, -1220, -1220, -1220,   573,  8386,  1061,
   -1220,  1536,  9784,  1067,  1054,  9244, -1220,   769,  1072,   331,
    9244,   100, -1220, -1220,  9175,  1019,  9175, -1220,  9244, -1220,
    1120,   181,  1916,    74, -1220,  1077,  1983,  1983,  2146,  2456,
     128,    76,  1079,    50,  1039,  1048,   311, -1220, -1220,  1009,
   -1220,  1023, -1220, -1220,  1068,   386,  2657, 10289,   736,   926,
    1096,   342,   278,  1069, -1220, -1220, -1220,  1063,  2799, -1220,
   -1220, 10448,   925,   926, -1220, -1220, -1220, -1220,  1062,   635,
    1100,  1104,   156,  1120,  1025,  7798,  7226,  3794,  3937,  7655,
     147,  7369,   131,  1123, -1220, -1220, -1220, -1220,  2612, -1220,
    2612,  4331,  4760, -1220, -1220,  2612, -1220,  2612, -1220,  3354,
   -1220,  3354,  2157,  4046, -1220,  4188, -1220,  4331, -1220,  4474,
   -1220,  4617, -1220,  4760, -1220,   626, -1220,   626, -1220,   389,
   -1220,   389, -1220, -1220, -1220, -1220, -1220, -1220, -1220, -1220,
   -1220, -1220,  1131,   761,   925, -1220,   479,  1132, -1220, 10749,
    2817, -1220,  1023, -1220,   588,   588,  1983,  1119,  2613,   588,
     453, -1220,   128,   588,  1983,  1983,   588, -1220, -1220,   588,
     453,   528, -1220, -1220, -1220, -1220, -1220, -1220,   821,  9244,
    8507, -1220, -1220,   486, -1220,  1121, -1220,  1138, -1220, -1220,
   -1220, -1220,   821,  1127,   106,  1141,  1956, -1220,  2799, -1220,
   -1220,  1142, -1220, -1220,  8628,  9991,   519,  9244, -1220,  1146,
    1043, -1220,   248,  1094, -1220,  1172,  1170, -1220, -1220, -1220,
    1178, -1220,   821, -1220,  1115,   311,  1128, -1220,  1185, -1220,
    1120,  2799,    81,  1983, -1220,  2613,  1187,  9244,  7512, -1220,
   -1220, -1220, -1220, -1220,  1103,  1093, -1220, -1220, -1220, -1220,
   -1220,   311, -1220, -1220,  9991,  1202, -1220,  1145,  1211, -1220,
   -1220, -1220,  2511,  2806,  7512,   547, -1220, -1220,  1214, -1220,
     960,  3228,  1212,   396, -1220,   926, -1220, -1220, -1220,  1135,
    1224,  1227,  1875, -1220,  1229, 10487,  7512,  7512,  9991,  7512,
    1230,  1233,  1235, 10526,  1236, -1220,  7512, -1220, -1220,   875,
   -1220, -1220, -1220, -1220,   588,  1983,  1983,   588,   588,   588,
     588, -1220,  1237, -1220,  3017,  1023,  3228,  3017,   331,  1238,
   -1220,  2799,  1239, -1220, -1220,  2368,   189, -1220,  9784, -1220,
    1240,  1023,   137,   131,   200, -1220,  3508,   277, -1220,  9244,
     632, -1220,   676,    86,   709,  8749,  1246, -1220,  9244,  1251,
   10565, -1220,   311,   311, -1220,   726,   462, -1220, -1220,  1019,
   -1220,  1231,  9244,  3651,  9991,  1244,  1228, -1220,  1256,  3903,
   -1220, -1220, -1220, -1220, -1220,  1069, -1220, -1220, -1220,   424,
   -1220, -1220, -1220,  1257,  1241,  1242,  1248, 10325, -1220, -1220,
   -1220, -1220, -1220, -1220, -1220, -1220, -1220, -1220, -1220, -1220,
   -1220, -1220, -1220, -1220, -1220, -1220, -1220, -1220,  1258,  9281,
    1173, -1220, -1220, -1220, -1220, -1220, -1220, -1220, -1220,  1447,
   -1220, -1220, -1220,  9991,  2140, -1220, -1220,   128, -1220, -1220,
   -1220, -1220, -1220,  7512,  7512, -1220, -1220, -1220,  3473, -1220,
     588,   588,  1285, -1220, -1220,   722,  1261,   821,  1141,  1720,
     100, -1220,  1271, -1220,  1272, -1220, -1220, -1220,   248, -1220,
   -1220,   248,  1220, -1220, -1220,  1290,   563,  1276,    64,   676,
   10140, -1220, -1220, -1220, -1220, -1220, -1220, -1220, -1220, -1220,
    9459, -1220,  1283, -1220, -1220,  1292,   726, -1220,  1093, -1220,
   -1220,   371, -1220, -1220, -1220,   453,   498,   674,  1231, -1220,
      69,  1291,   244,  1298,  1297,  1019,   657,   676,   739, -1220,
    2368, -1220, -1220,   103, -1220,  1069, -1220, -1220, -1220, -1220,
   -1220, -1220, 10410, -1220, -1220,  1266,  1267,  9991,   131,  1268,
    3058,  1269,   326,  3228,   726, -1220, -1220, -1220,  1304,  1305,
   -1220, -1220, -1220,  2799, -1220, -1220, -1220, -1220, -1220,  1307,
    1308, -1220,   722,  9991,  1300,  9175,  2458, -1220, -1220, -1220,
     547, -1220, -1220,   453,  9244, -1220,   678, -1220,   131,  1231,
   -1220,  1302, -1220,   113, -1220,  1318,   765, -1220,  1321,  1326,
    1323,  1325,   710, -1220, -1220,  2799, -1220,   424,  3228,  2288,
     275,  1335,  7512,  8144, -1220,  1334,   371, -1220, -1220,  1338,
   -1220, -1220, -1220,   573,   311,  1284,  1333, -1220,  1349, -1220,
   -1220, -1220, -1220, -1220,  1231,  2393,  1231, -1220,  1231, -1220,
   -1220, -1220, -1220,   676, -1220, -1220, -1220,   371,   103,  1345,
   -1220, -1220,  2799,  9244,  1353,  1355,   212,  9244,  3760,  1358,
   -1220,   547, -1220,  1357,  1359,  1019,  2958,  2799,  1362, -1220,
    7512, -1220,  2799, -1220, -1220,  1348,   547, -1220, -1220,   371,
    1360,  9244,  9244,  9244,  1367,  1368, -1220,  2511,  2288, -1220,
   -1220, -1220, -1220,    17, -1220, -1220,  3903,   371, -1220, -1220,
     547,  2799,  1373,  1375,  1376,  9244,  2799, -1220, -1220,  9991,
     678,   547, -1220, -1220,   688,  2799,  2799,  2799,  1377, -1220,
    1019, -1220, -1220, -1220, -1220,  3651, -1220, -1220, -1220,  2799,
    1363,  1378, -1220,   678, -1220, -1220
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int16 yydefact[] =
{
      12,     0,     0,     0,     0,     0,     4,   675,   461,   469,
     462,   463,   466,   467,   464,   465,   448,   468,   447,   470,
     471,   472,   473,   474,   319,   436,   437,   438,   628,   629,
     167,   609,   609,     0,   332,   676,   677,     0,   687,     0,
       0,   320,     0,     0,   434,   332,   441,   452,   446,   458,
     459,   627,     0,   694,   450,   685,     6,     0,     8,   313,
       1,    17,    62,    58,    59,     0,   300,    16,   297,   719,
       0,    78,    79,   719,    74,     0,     0,   299,   301,   302,
       0,   303,     0,   304,   305,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    10,    11,
       9,    13,    20,    21,    22,    23,    24,    25,    26,   719,
      27,    28,    29,    30,    31,    32,     0,    33,    34,    35,
      36,    37,    38,    14,   105,   111,   107,   106,    18,   108,
      15,   179,   180,   181,   182,   183,   184,   114,     0,   293,
     295,   169,   168,   608,   625,   626,   453,   313,     0,     0,
     687,   609,   609,   414,     0,   335,   315,   332,   344,   422,
     393,   609,   427,   332,   373,     0,   323,   688,   321,   449,
       3,   332,   435,   440,   450,   445,   314,   443,   442,   460,
     451,   695,   332,     0,     0,   683,     5,     0,   306,   307,
      19,     0,   710,     0,   298,     0,     0,     0,     0,     0,
     439,   694,   450,   634,     0,     0,     0,   313,   313,   271,
       0,     0,     0,     0,     0,   685,   229,   694,     0,     0,
      60,    61,     0,    48,    49,   313,     0,   340,     0,    96,
      97,   682,     0,   104,   313,   149,   148,     0,   212,     0,
       0,   156,   147,     0,   151,     0,     0,     0,     0,     0,
     344,     0,     0,   373,   127,     0,   482,     0,     0,   613,
     450,   297,   296,   454,   313,   609,   609,     0,     0,   609,
     450,   714,   530,   531,   549,   550,   551,   552,   553,   554,
     555,   556,   557,   558,     0,   331,     0,     0,     0,   524,
     479,   480,   509,     0,     0,     0,     0,     0,     0,     0,
     503,   329,   476,   477,   478,   475,   527,   539,   537,   502,
     526,   538,   450,   528,   529,   404,     0,     0,   313,   608,
       0,   346,   395,   397,   365,   608,   345,   394,   396,   413,
     374,   333,   313,     0,   313,     0,   608,   609,   609,   412,
     341,   388,   387,   365,   347,   428,   334,   398,     0,   689,
     696,   686,   326,     0,   322,   324,   439,     0,   502,   450,
     317,   444,   332,   316,   693,   692,   691,     0,   313,   309,
     308,   679,   678,     0,   680,     0,     0,   709,   109,   723,
       0,   720,    66,    47,    46,     0,   332,   344,     0,   631,
     632,   630,   633,     0,     0,    70,    88,     0,     0,    90,
       0,     0,     0,   220,     0,   219,     0,     0,   226,    12,
       0,   227,     0,     0,    95,     0,     0,    99,   337,   344,
     338,    42,     0,   681,     0,    52,     0,    51,     0,     0,
       0,     0,   211,   213,   218,   627,     0,   150,   196,   153,
     152,     0,     0,     0,     0,   678,     0,     0,     0,     0,
       0,     0,   313,     0,     0,     0,   365,     0,   129,     0,
     659,   125,   171,   694,   128,   313,   659,   611,     0,   610,
     451,     0,   298,     0,   609,   609,   609,   450,     0,   373,
       0,   409,   406,   609,   609,     0,   373,   398,     0,   537,
     532,     0,     0,   536,   533,   534,   313,     0,     0,   547,
     605,   604,   548,   606,   607,   511,   512,   330,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   508,     0,     0,     0,     0,   713,   712,   711,   405,
     313,   609,   450,   358,   366,   313,     0,   357,     0,   383,
       0,     0,   402,     0,   354,   608,   343,   392,   390,   608,
     342,   391,   389,   411,   400,     0,     0,   423,   348,   425,
     417,   415,   399,   697,   684,   674,     0,   328,   318,   690,
       7,   313,   310,   313,     0,     0,   199,    12,     0,   718,
       0,     0,   313,     0,     0,    73,     0,     0,     0,     0,
       0,     0,   222,     0,   224,   225,   221,   340,     0,     0,
      12,   294,     0,   100,     0,   313,    98,     0,     0,     0,
       0,     0,   155,   154,   212,   644,     0,   215,   313,    56,
       0,     0,     0,     0,    75,     0,     0,     0,     0,     0,
       0,     0,     0,   648,   637,   638,     0,   433,   432,   653,
     431,   429,   649,   654,   656,     0,     0,     0,     0,   130,
       0,   450,   332,   636,   188,   193,   645,   613,   659,   457,
     455,     0,     0,   398,   378,   377,   410,   375,     0,   400,
       0,     0,   609,   399,   373,   540,     0,     0,     0,   414,
       0,     0,     0,     0,   525,   522,   510,   599,   579,   598,
     578,   572,   571,   570,   601,   581,   600,   580,   594,   574,
     595,   575,   602,     0,   593,   573,   592,   569,   588,   565,
     589,   566,   587,   564,   590,   567,   591,   568,   582,   559,
     583,   560,   584,   561,   585,   562,   586,   563,   507,   505,
     506,   504,     0,     0,   365,   367,   398,     0,   370,     0,
     385,   384,   407,   403,   356,   355,     0,     0,   424,   349,
     401,   416,     0,   359,     0,     0,   353,   418,   419,   350,
     426,   420,   698,   325,   312,   311,    64,    65,    63,   313,
       0,   725,   728,   727,   721,   724,    44,     0,    43,    39,
      72,    69,    71,     0,   727,    88,     0,    91,   659,   270,
     223,     0,   230,   231,     0,     0,     0,   313,    41,     0,
       0,   703,   701,     0,    55,     0,     0,   717,    85,   716,
       0,   102,   715,    84,     0,     0,   194,   214,     0,    12,
       0,   659,     0,     0,   385,     0,     0,   313,     0,   651,
     640,   639,   519,   658,   513,   514,   516,   521,   518,   655,
     430,     0,   121,   119,     0,     0,   160,   162,     0,   170,
     172,   174,   659,     0,     0,     0,   136,   635,   612,   614,
     616,     0,     0,     0,   456,   399,   376,   379,   381,   365,
       0,     0,   398,   541,     0,     0,     0,     0,   413,     0,
       0,     0,     0,     0,     0,   523,     0,   386,   368,     0,
     372,   371,   336,   408,   360,     0,     0,   352,   351,   364,
     363,   421,     0,   110,     0,   385,     0,     0,     0,     0,
      82,   659,     0,   112,   228,     0,   694,    93,     0,    92,
       0,   385,     0,     0,     0,   699,   323,     0,    50,   313,
       0,   643,     0,   294,     0,     0,     0,    77,   313,     0,
       0,   520,     0,     0,   657,   642,   138,   124,   161,   644,
     123,   486,   313,     0,     0,   654,   667,   177,     0,   137,
     135,   132,   131,   134,   115,   636,   623,   622,   624,     0,
     618,   236,   257,     0,     0,     0,     0,   294,   282,   283,
     276,   284,   255,   251,   280,   275,   277,   278,   279,   281,
     256,   252,   253,   239,   246,   245,   249,   248,     0,   294,
     258,   237,   240,   241,   244,   250,   242,   243,   254,     0,
     185,   122,   120,     0,   400,   380,   382,   399,   596,   576,
     544,   543,   542,     0,     0,   597,   577,   535,   603,   369,
     362,   361,     0,   726,   722,   332,     0,   727,    88,     0,
       0,    89,     0,    67,     0,   101,   339,   704,   702,   708,
     707,   706,     0,    53,    54,     0,   332,     0,   297,     0,
       0,   202,   209,   203,   206,   205,   195,   208,   204,   207,
       0,   197,     0,    57,    76,     0,   647,   652,   515,   517,
     641,   332,   144,   143,   139,   145,   140,     0,   483,   485,
     495,     0,   489,     0,     0,   644,     0,     0,     0,   116,
       0,   615,   621,   609,   620,   636,   261,   273,   272,   274,
     259,   189,   294,   238,   260,   448,   447,     0,     0,     0,
       0,   446,   450,     0,   642,   546,   545,   200,     0,     0,
      40,    87,    83,   659,    80,    68,    94,   700,   705,     0,
       0,   217,   332,     0,     0,   212,     0,   198,   126,   650,
       0,   142,   141,   146,   313,   163,     0,   484,     0,   486,
     497,   499,   173,   486,   491,   490,     0,   664,     0,     0,
     666,   668,     0,   660,   661,   659,   617,     0,     0,     0,
       0,     0,     0,   313,   247,     0,   332,   201,    45,     0,
     103,    86,   216,   340,     0,     0,   125,   118,     0,   165,
     164,   159,   498,   496,   488,     0,   486,   492,   486,   662,
     663,   178,   665,     0,   670,   672,   673,   332,   609,     0,
     191,   190,   659,   313,     0,     0,     0,   313,     0,     0,
     186,     0,    81,     0,     0,   644,     0,   659,     0,   487,
       0,   175,   659,   494,   493,   669,     0,   619,   262,   332,
       0,   313,   313,   313,     0,     0,   288,   659,     0,   117,
     113,   210,   194,     0,   166,   500,   501,   332,   671,   133,
       0,   659,     0,     0,     0,   313,   659,   263,   187,     0,
       0,     0,   192,   269,     0,   659,   659,   659,     0,   264,
     644,   157,   176,   285,   287,     0,   267,   266,   265,   659,
       0,     0,   268,     0,   286,   158
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
   -1220, -1220,  -379, -1220, -1220, -1220, -1220,    13,    14,     7,
      42,  -574, -1220,    45,    46, -1220, -1220, -1220,    61, -1220,
   -1220,    62, -1220, -1220,    68, -1220,    72,  -743,  -735,    75,
   -1220,    83, -1220,  -353, -1220,   -75,    98,   105,   109,   114,
   -1220,   476, -1220,   345, -1018, -1220, -1030,   399, -1220,  1234,
   -1220, -1220, -1220,  -907, -1219, -1220,   -82, -1220, -1220, -1220,
   -1220, -1220, -1220,   481, -1220,    79, -1220, -1220, -1220, -1220,
     158,    84,    97, -1220, -1220, -1220,  -601, -1220,   805,   130,
   -1220, -1220, -1220, -1220, -1220,  -868, -1220,  -923,   425, -1220,
     490, -1220,   492,   145, -1220, -1220, -1220,   -57, -1220, -1220,
      24, -1220,  1301,   823, -1220,  1398,    19,   505, -1220,   866,
    -126,    23,  -600,    94,  1886,    31,  -123,  1638,  1532,     9,
    -539,  -224,  -454,   797,    -1,  1289,   -59,  1205,   -15,   -88,
   -1220, -1220, -1220,   -71,  1396, -1220,  -378,  -140, -1220, -1220,
   -1220, -1003,   284, -1220,  -794, -1220, -1220,   286, -1220,  1731,
   -1220,  -783, -1220,   503,   506, -1220,  -610, -1220, -1220,   570,
    -153,  -542, -1220,   -26,   791, -1220, -1220, -1220,   487, -1220,
   -1220,   274, -1220,  -234,   -45, -1220, -1220,   348,  -599,   332,
    -919, -1220,  -627,   718,   379,   203, -1220, -1220,   265,   -21,
    1471,  -157, -1220,   746,   171,   -83,  1324, -1220,  -304,  1299,
   -1220,   685,    12,  -187, -1220,  -556
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
       0,     4,     5,   100,   101,   102,   916,   988,   989,   990,
     991,   425,   426,   992,   993,   829,   109,   110,   994,   112,
     113,   995,   791,   205,   996,   116,   997,   821,   598,   998,
     398,   999,   413,   228,   229,   230,  1000,  1001,  1002,  1003,
     587,   124,   460,   255,   974,  1110,   865,   955,  1094,   239,
     125,   857,   959,  1166,  1211,  1248,    40,   658,   126,  1215,
     961,   127,   128,   129,   130,  1004,  1133,  1268,   871,  1189,
    1231,  1005,  1006,   943,  1076,  1077,   431,   432,   433,  1007,
     212,   213,   135,   610,   409,  1008,  1009,  1010,  1011,  1188,
    1012,  1013,  1014,  1015,   137,  1016,  1017,  1293,  1018,  1129,
    1019,   139,   140,   267,   188,    41,   189,   353,   354,   355,
     155,   176,   417,   157,   340,   250,   159,   160,   251,   252,
     571,   163,   649,   650,   198,    44,   300,   200,    46,    47,
     263,   473,   670,    48,    49,    50,   301,   371,   303,   304,
     462,  1099,  1100,  1250,  1101,  1102,  1169,  1170,  1275,   305,
     306,   843,   844,   845,   846,   951,   307,   497,   695,   308,
     309,   310,   311,   342,   468,   469,   663,   868,   869,   979,
    1115,  1113,   980,    51,    52,   392,   393,   870,   652,  1091,
     826,   667,   653,   654,  1294,   967,  1108,  1180,  1181,   181,
      53,   379,   424,   312,   185,    55,   366,   813,   935,   313,
     314,   823,   196,   380,   381,   784
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      43,    43,   215,   420,   435,   144,   145,   801,   302,   241,
     593,   199,   105,   358,   781,   240,   226,   167,   103,   104,
      42,    57,   849,   824,   268,   761,   242,   676,   173,   138,
     608,   331,   227,   227,   373,   414,   847,   346,    43,   382,
    1097,   795,   941,   162,   839,   178,   782,   106,  1046,   396,
     107,   108,   243,   920,   162,   782,   256,   156,    43,   447,
     919,  1160,  1165,   614,  1120,   158,   111,   114,   954,     7,
     192,  1301,     7,   115,   423,   534,   158,   117,   745,   258,
     118,   317,   350,   368,   131,   203,   166,   377,   119,   132,
     838,  -327,   451,   259,  1315,  1167,  -481,   577,  -481,   761,
     364,   350,   133,   120,   817,   241,   192,  -694,  -694,    66,
     121,   240,   377,   531,   122,   745,   223,   836,   192,   123,
     532,   245,   242,   182,   947,   323,   328,    60,  -481,   167,
    1068,     7,   377,  -694,     7,   134,  1289,   257,   644,   645,
       7,   268,  1207,   818,   505,   819,    43,   535,   376,   506,
     136,   143,   329,  -327,    35,    36,   166,    35,    36,     7,
    -680,   746,    77,    78,    79,    43,  1241,    81,   448,    83,
      84,   378,   361,   369,   370,    70,  1069,    25,    26,    27,
     162,   166,     7,   173,     7,   352,  1178,   192,   889,    37,
     193,   162,   533,    38,   360,   268,   318,  1256,   833,  1120,
     630,  1168,   158,     7,   336,   363,    43,    43,   780,   153,
     249,  1249,  1070,   158,   149,   847,    35,    36,   383,    35,
      36,   385,   820,  1269,    43,    35,    36,   492,   388,  1280,
     387,   804,  1053,    43,   170,   965,   162,    43,  1279,   323,
     328,   847,   173,   220,    35,    36,  1216,  1291,   302,   183,
       7,    37,  1263,   458,   467,    38,   377,   434,   419,   806,
     591,   384,  1292,    43,  1057,  1195,   768,    35,    36,    35,
      36,   153,   498,  1302,   184,   320,   183,   166,   858,    37,
     182,  1063,   890,    38,   221,   891,  1173,   318,    35,    36,
     339,   337,   166,   386,   338,   319,   478,   480,   903,   339,
     485,   408,    37,   320,    37,   149,    38,  1144,   150,   627,
     629,   558,   562,  1141,     7,  1233,   247,    43,   487,   248,
    1229,   418,  1064,     7,   153,   350,  1272,  1060,   154,  -332,
       7,    43,   863,    43,     7,    35,    36,   192,   563,   410,
    1043,   148,   847,   847,   182,   605,   572,   616,   607,   461,
    1264,   842,   466,   864,   146,   339,  1090,   227,  1044,     7,
     318,  1048,   141,   227,   681,   162,  1290,    43,   325,  1194,
      37,   162,   782,   933,    38,   782,  1174,  1175,   149,  1217,
     142,  1310,   673,   420,     7,   578,     7,   158,   166,   192,
     435,  -332,   435,   158,   320,   790,   318,   192,   934,    35,
      36,  -292,   289,  1313,   565,    25,    26,    27,    35,    36,
    1234,   165,   471,  1235,   149,    35,    36,   332,   153,    35,
      36,  1244,  1253,   358,  1254,   148,   216,     7,   182,   852,
     182,   853,   815,   785,    37,   333,   290,   291,    38,  1021,
     793,  1022,   534,    37,    35,    36,   864,    38,   323,   328,
     945,    43,   439,   348,   349,   440,   640,   558,   562,   651,
       7,  1045,    58,   659,    43,   651,   630,   320,   166,    35,
      36,    35,    36,   478,   480,   485,   776,  1056,   192,    37,
     651,   182,     7,    38,   678,   761,   683,  1159,   290,   291,
    1082,   566,   377,   334,   567,    43,     1,     2,     3,   153,
     512,    59,   264,   320,    37,   854,    37,   681,    38,    33,
      38,   335,    35,    36,   535,  1023,   302,   777,   442,   448,
     149,   443,   574,   817,     7,   192,   153,   186,    25,    26,
      27,   620,   528,   529,   530,  1090,   866,   579,   264,    43,
      25,    26,    27,   190,    43,    35,    36,    37,   970,   377,
     536,    38,   772,   227,  1205,   665,   149,  -646,   537,   538,
     881,   318,   927,   762,   819,   668,     7,    35,    36,   756,
      25,    26,    27,   928,   177,    43,     7,   191,   264,   149,
      43,   680,    43,   348,   365,  1104,   143,  -646,  1138,   971,
     972,    43,   973,   452,   847,   352,   149,  1092,    43,   602,
    1093,   666,    37,  1243,   603,   153,    38,   618,   619,    35,
      36,   333,     7,   147,    43,   105,   162,   148,   797,    43,
     195,   103,   104,    43,   204,    43,   320,    43,   545,   830,
     206,   149,   138,  1161,   207,   805,  1162,   762,   419,   816,
     965,   339,   859,   434,    37,   434,   546,   592,    38,   448,
     106,    35,    36,   107,   108,   615,   757,   449,   767,   758,
     208,    35,    36,   339,   153,   333,   911,   651,   320,   111,
     114,   339,   875,   333,   209,   264,   115,   389,   390,     7,
     117,   452,   674,   118,    28,    29,    37,   131,   888,     7,
      38,   119,   132,   149,   798,   391,    37,    35,    36,   333,
     150,   418,    31,    32,   219,   133,   120,   881,   151,   452,
     675,   152,   622,   121,  1164,   623,   153,   122,  1209,  1165,
     154,  1210,   123,   302,   680,   831,   147,   333,  -332,   222,
     405,  1303,    37,  1304,   175,   406,    38,   512,   134,   231,
     148,   407,  1305,   232,   149,   875,   925,    54,    54,   651,
    1225,   651,  1081,   136,  1147,  1226,   320,  1148,    25,    26,
      27,   793,   290,   291,    35,    36,   192,   526,   527,   528,
     529,   530,     7,   234,    35,    36,   148,   880,    43,   860,
     164,   861,  1183,   358,  1184,    54,   169,   105,   362,   174,
    -332,   164,   347,   103,   104,   956,   367,   651,   180,    37,
     175,   545,   898,    38,   138,    54,    43,   403,  1219,    37,
    1220,   105,   404,   150,   644,   645,   202,   103,   104,   546,
     411,   151,   106,   302,   152,   107,   108,   377,   138,   153,
     651,   214,   218,   154,   416,   421,    43,   202,   202,   655,
     422,   111,   114,   244,   647,   662,   106,   648,   115,   107,
     108,   457,   117,  1054,   489,   118,   493,    35,    36,   131,
     471,   651,   253,   119,   132,   111,   114,   481,   858,   227,
     482,   494,   115,   173,   495,   496,   117,   133,   120,   118,
     507,  1027,   187,   131,   260,   121,   540,   119,   132,   122,
     921,  1112,   810,   270,   123,  1066,   811,   324,   324,   575,
     330,   133,   120,   564,   576,  1105,   580,   343,   324,   121,
     134,   583,   359,   122,   651,   545,  1039,   164,   123,  1139,
     651,   435,   584,   589,   880,   136,   588,  1311,   164,   590,
     651,   595,   596,   546,   134,    43,   597,   256,    43,   244,
    1151,   599,   600,   651,   202,   253,   601,    43,  1131,   136,
     604,   606,   105,    54,    54,   352,   401,   402,   103,   104,
    1130,    43,   611,   612,   956,   866,  1179,  1080,  1098,   138,
     613,    54,   617,   164,   259,    25,    26,    27,   621,   420,
      54,   625,   241,   429,    54,   436,   437,   106,   240,   438,
     107,   108,   446,   324,   324,   624,   626,   456,   324,   242,
       7,   253,   169,   202,   253,   470,   111,   114,   628,   630,
     477,   479,   479,   115,   631,   486,   656,   117,   257,  1052,
     118,  1130,  1073,   762,   131,   243,  1202,  1074,   119,   132,
     399,   400,   976,   977,   978,   259,   634,   147,   638,   657,
    1075,   651,   133,   120,   664,  1191,   691,   873,   415,   679,
     121,   148,   692,   694,   122,   149,   696,   428,   738,   123,
     739,   740,     7,   741,   542,   324,   544,   750,  1190,   752,
     866,   324,    25,    26,    27,   134,   779,   764,    54,   257,
      54,   786,   324,   324,   324,    35,    36,  1186,   642,   788,
     136,   796,   789,   324,  1203,   800,   643,   644,   645,  1112,
     808,   866,   164,   876,   803,  1098,   302,   807,   164,   799,
     825,    25,    26,    27,    54,   814,   452,   677,   834,   837,
      37,   585,   586,     7,   150,    25,    26,    27,   840,     7,
     210,   446,   151,   866,   333,   152,   841,   862,   467,   594,
     153,   877,   651,  1143,   154,   878,   867,    35,    36,   882,
     202,   866,   211,   202,    43,   548,   609,   551,   647,   851,
     147,   648,   202,    43,   895,   302,   385,   905,   202,    25,
      26,    27,   897,   900,   434,   914,  1098,   922,   149,   915,
    1098,   917,    37,   918,   651,   923,    38,   931,   479,   479,
     479,   582,    43,   932,   633,   324,   324,   936,    54,   324,
     324,   324,  1257,   324,  1185,   641,    45,    45,    35,    36,
     946,   661,   162,   937,    35,    36,   938,   253,   939,   940,
     942,  1098,   672,  1098,   466,  1098,   944,   948,   953,  1299,
    1300,   651,    43,   684,   419,     7,    43,   952,  1306,  1307,
    1308,   966,    54,    37,    45,   957,   651,   150,   958,    37,
    1206,   651,  1312,   150,   960,   151,   975,  1020,   152,  1024,
      43,    43,    43,   153,    45,  1025,   651,   154,  1026,   339,
    1028,  1033,   318,   154,  1034,   635,  1035,  1037,  1042,  1049,
     651,  1055,  1051,  1232,    43,   651,    54,   744,   660,  1084,
     149,    54,  1086,    70,   651,   651,   651,   418,  1106,  1109,
    1050,   324,  1116,  1107,  1121,   324,  1124,  1140,   651,  1252,
     324,   324,     7,   324,  1145,  1146,  1117,  1118,   324,   693,
      35,    36,   359,  1119,  1149,     7,  1157,    54,  1137,    54,
    1153,  1150,   172,  1158,    25,    26,    27,  1172,    54,  1176,
    1177,  -291,  -290,  1192,  -289,    54,   253,  1197,  1198,   448,
    1200,  1201,    45,   164,  1204,    37,  1214,   453,   202,    38,
    1218,    54,  1232,   742,  1221,  1223,    54,   194,   747,  1222,
      54,   356,    54,  1224,    54,  1237,   684,   253,   324,   320,
    1240,  1242,   324,   324,   324,   324,   324,  1246,  1245,   224,
    1247,  1258,   848,  1261,   233,  1262,  1278,    35,    36,  1267,
    1270,  1281,  1271,   202,   774,  1274,   775,  1285,  1165,  1286,
      35,    36,    45,    45,  1295,   787,  1296,  1297,  1309,  1071,
     647,  1314,  1134,   648,  1072,  1156,  1288,   375,   879,   684,
      45,   827,    37,  1078,  1123,  1079,    38,   168,   809,    45,
     262,  1062,   773,    45,   454,    37,   179,   455,   850,    38,
       7,   828,   339,  1213,  1212,  1088,   320,   442,   872,  1089,
     443,  1228,  1111,  1187,     7,   153,  1196,   172,   902,    45,
    1287,     8,     9,    10,    11,    12,    13,    14,    15,  1125,
      17,  1126,    19,    20,    21,    22,    23,   172,  1255,   351,
     374,   929,   324,     0,   374,   374,    25,    26,    27,    28,
      29,   147,   324,     0,   324,   374,     0,     0,   324,   175,
     324,   324,     0,     0,     0,   148,    30,    31,    32,   149,
       0,   374,  1199,    45,     7,    54,     0,     0,     0,     0,
     374,   427,    33,   254,     0,    35,    36,    45,     0,    45,
       0,   201,   253,     0,   441,   374,   172,     0,   374,    35,
      36,   202,     0,    54,     0,     0,     0,   217,     0,    66,
     472,   246,     0,     0,  1227,     0,   161,     0,     0,     0,
      37,   848,     0,    45,    38,  1127,   684,   161,     0,   324,
     261,   324,     0,    54,    37,     0,     0,     7,   150,     0,
       0,     0,     0,     0,  1128,     0,   151,   848,     7,   152,
     202,     0,   912,     0,   153,     0,     0,     0,   154,    35,
      36,  1259,    77,    78,    79,     0,     0,    81,   172,    83,
      84,     0,     0,     0,   147,     0,  1273,     0,   324,     0,
     930,  1277,   143,     0,   202,   147,     0,     0,     0,     0,
       0,     0,   149,   143,    37,     0,   966,     0,   150,     0,
     172,   324,   324,   149,     0,     0,   247,    45,     0,   248,
     949,     0,   372,     0,   153,     0,   372,   372,   154,     0,
      45,   253,    35,    36,   202,   394,   395,   372,     0,   269,
       0,     0,   359,    35,    36,    54,     0,     0,  1067,     0,
     412,     0,     0,   372,    54,     0,     0,     0,   848,   848,
       0,    45,   372,   161,     0,     0,     0,    37,    54,     0,
     202,   150,     0,     0,   161,     0,     7,   445,    37,     0,
     372,     7,   150,     7,     0,  1114,     0,   463,     0,     0,
     483,   154,     0,   484,     0,     0,     0,     0,   339,     0,
       0,     0,   154,     0,     0,    45,     0,   172,     0,     0,
      45,     0,     0,   448,     0,     0,     0,     0,   318,   161,
     385,   450,  1065,  1142,     0,  1132,   555,     0,     0,   202,
     324,  1085,     0,   324,     0,     0,   149,     0,   444,     0,
       0,   356,     0,     0,     0,  1103,    45,     0,    45,   322,
     327,     0,     0,     0,     0,   253,   476,    45,     0,   341,
     345,    35,    36,     0,    45,     0,    35,    36,    35,    36,
       0,     0,  1152,     0,     0,  1154,   244,     0,     0,   573,
      45,     0,     0,     0,     0,    45,   260,     7,     0,    45,
       0,    45,     0,    45,     0,     0,    37,     0,     0,     0,
      38,    37,     0,    37,     0,    38,     0,   150,     0,     0,
     541,     0,   172,  1182,     0,   247,   253,     0,   248,     0,
     320,   172,     0,   153,   318,   320,     0,   154,     0,     0,
       0,     0,   559,   202,     0,     0,   253,     0,     7,   570,
     316,     0,   149,   778,     0,     0,     0,   783,   161,   374,
       0,     0,     0,     0,   161,   792,   794,   357,     0,   202,
       0,    54,   253,   322,   327,     0,     0,   341,     0,     0,
      54,     0,    35,    36,     0,   448,     0,   444,   374,     7,
     822,     0,     0,   565,    25,    26,    27,     0,     0,   172,
     832,     0,     0,  1114,     0,   253,     0,     0,     0,   661,
     172,     0,     0,     0,     0,     0,     0,    37,   172,   164,
     848,    38,     0,     0,     0,     0,   448,     0,     0,     7,
     817,   253,   192,    35,    36,     0,     0,   172,     0,  1182,
       0,   320,   172,     0,     0,   557,   561,     0,     0,    54,
     632,     0,     0,    54,    45,   569,     7,  1208,     0,   570,
       0,   444,     0,     0,     0,     0,   385,   444,    37,   818,
       0,   819,    38,     0,    35,    36,     0,    54,    54,    54,
     566,     0,    45,   639,   253,   488,  1239,     0,   153,   682,
     690,     0,   320,   448,     0,   499,   500,   501,   502,   503,
     504,    54,     7,     0,     0,   202,     0,   321,   326,    37,
       0,     0,    45,    38,    35,    36,     0,     0,   344,     0,
       0,   172,     0,     0,     0,     0,  1260,     0,     0,   339,
    1265,   372,     0,   320,   550,     0,   553,     0,   372,   448,
       0,    35,    36,     0,     0,     0,     0,   636,   820,    37,
       0,     0,     0,   150,  1282,  1283,  1284,     0,   812,     0,
     372,   247,     0,     0,   248,   822,   570,     0,     0,   153,
       0,     0,     0,   154,   771,   822,    37,     0,  1298,     0,
      38,     0,   322,   327,   341,     0,     0,    35,    36,   172,
       0,   557,   561,     0,     0,     0,     0,     0,     0,     0,
     320,     0,     0,   321,   326,     0,     0,     0,   344,   161,
       0,   356,     0,     7,    45,     0,     0,     0,     0,     7,
       0,     0,    37,    45,     0,     0,    38,     0,     0,     0,
       0,     0,   682,   894,   172,     0,     0,    45,     0,     0,
     570,     0,   771,     0,     0,     0,   320,   172,     0,   341,
     318,     0,     0,     0,     0,     0,   448,     0,   756,    25,
      26,    27,     0,     0,   756,    25,    26,    27,   149,     0,
       0,     0,   760,     0,   671,   543,     0,     0,     0,     0,
     770,   547,     0,   783,     0,   682,  1047,   374,     0,     0,
       0,     0,   554,   556,   560,     0,     0,     0,    35,    36,
       0,     0,     0,   568,    35,    36,     0,     7,     0,   698,
     700,   701,   702,   703,   705,   707,   709,   711,   712,   713,
     715,   717,   719,   721,   723,   725,   727,   729,   731,   733,
     735,   737,     0,    37,     0,     0,     7,    38,   512,    37,
       0,     0,     0,    38,   448,   757,   926,   749,   835,     0,
       0,   757,   637,   153,   835,     0,     0,   320,     0,   153,
       0,     7,     0,   320,   771,     0,   524,   525,   526,   527,
     528,   529,   530,   318,     0,     0,     0,   357,     7,     0,
       0,     0,    25,    26,    27,     0,   172,   760,     0,     0,
     341,   149,    35,    36,     0,     0,     0,     0,   385,     0,
       0,  1230,     0,     0,     0,   543,   547,     0,     0,   554,
     556,   560,     0,   568,     0,   318,     0,     0,     0,   822,
       0,    35,    36,   143,     0,     0,     0,    37,     0,     0,
      45,    38,   682,   149,     0,     0,     0,   472,     0,    45,
       0,     7,     0,     0,     0,     0,    35,    36,     0,     0,
       0,   320,     0,     0,     0,     0,    37,     0,     7,   372,
      38,     0,     0,    35,    36,     0,     7,     0,    45,     0,
       0,   768,     0,  1058,  1059,  1061,   153,     0,   385,     0,
     320,    37,     0,     0,   570,   150,   883,   885,   717,   723,
     733,     0,   893,   247,     0,   385,   248,   743,    37,     0,
       0,   153,    38,   385,     0,   154,  1251,     0,    45,     0,
     483,   754,    45,   484,     0,   755,     0,     0,   339,     0,
     759,   763,   320,   766,     0,     0,    35,    36,   769,     7,
       0,     7,     0,     0,     0,     0,    45,    45,    45,     0,
       0,     0,     0,    35,    36,     0,     0,     0,     0,     0,
       0,    35,    36,     0,     0,     0,     0,     0,  1096,     0,
      45,    37,     0,     0,     0,   150,   448,     0,   459,     0,
       0,     7,     0,   247,   765,     0,   248,     0,    37,     0,
       0,   153,   150,     0,     0,   154,    37,     0,   743,     0,
     150,     0,   754,   755,   759,   766,   769,     0,   247,     0,
       0,   248,   154,     0,     0,     0,   153,     0,   465,     0,
     154,     0,     0,     0,    35,    36,    35,    36,     0,     0,
       0,   962,     0,     0,     0,     0,   570,     0,     0,   771,
      25,    26,    27,     0,     0,   963,     0,     0,     0,   950,
       0,  1171,     0,     0,     0,     0,     0,     0,     0,    37,
       0,    37,     0,    38,     0,   150,    35,    36,     0,     0,
     642,     0,     0,   247,  1095,   969,   248,     0,   643,   644,
     645,   153,   646,   320,     0,   154,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     7,  1030,  1031,     0,
    1032,    37,     0,     0,     0,   150,     0,  1038,     0,     0,
     964,     0,   899,   247,     0,     0,   248,     0,     0,  1171,
       0,   153,   904,     0,   907,   154,   647,     0,   908,   648,
     909,   910,     0,   448,     0,     0,     0,     0,   855,     0,
       7,   906,   760,   192,   271,     0,     0,   357,   272,   273,
     274,   275,   276,   277,   278,   279,   280,   281,   282,   283,
       0,     8,     9,    10,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,    23,   284,     0,     0,
       0,    35,    36,     0,     0,     0,    25,    26,    27,    28,
      29,     0,   286,   287,     0,   856,     0,     0,     0,   899,
       0,   907,  1236,   512,     0,   444,    30,    31,    32,     0,
     517,     0,     0,     0,  1163,   161,    37,     0,     0,     0,
      38,     0,    33,     0,   288,    35,    36,     0,   289,     0,
       0,   524,   525,   526,   527,   528,   529,   530,     0,     0,
     320,     0,   290,   291,  1135,  1136,     0,     0,   568,   292,
     293,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      37,     0,     0,     0,    38,     0,     0,     0,     0,     0,
       0,  1040,  1041,     0,     0,   294,     0,     0,   295,   296,
     297,     0,     0,     0,   298,   299,     0,   968,     0,     7,
       0,     0,   192,   271,     0,     0,     0,   272,   273,   274,
     275,   276,   277,   278,   279,   280,   281,   282,   283,     0,
       8,     9,    10,    11,    12,    13,    14,    15,    16,    17,
      18,    19,    20,    21,    22,    23,   284,     0,    25,    26,
      27,   285,     0,     0,     0,    25,    26,    27,    28,    29,
       0,   286,   287,     0,     0,     0,    25,    26,    27,     0,
       0,     0,     0,     0,     0,    30,    31,    32,   642,     0,
       0,     0,     0,     0,     0,     0,   643,   644,   645,     0,
     646,    33,     0,   288,    35,    36,   642,   289,     0,     0,
       0,     0,     0,     0,   643,   644,   645,     0,     0,     0,
     759,   290,   291,   769,     0,     0,     0,     0,   292,   293,
       0,     0,     0,  1238,     0,     0,     0,     0,     0,    37,
       0,     0,     0,    38,   647,     0,     0,   648,     0,     0,
       0,     0,     0,     0,   294,     0,     0,   295,   296,   297,
       0,     0,   647,   298,   299,   648,     0,     0,     0,   855,
       0,     7,     0,     0,   192,   271,     0,     0,     0,   272,
     273,   274,   275,   276,   277,   278,   279,   280,   281,   282,
     283,  1276,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    23,   284,     0,
       0,     0,     0,     0,     0,     0,     0,    25,    26,    27,
      28,    29,     0,   286,   287,     0,     0,     0,     0,     0,
       0,     0,     0,   192,     0,     0,     0,    30,    31,    32,
     274,   275,   276,   277,   278,   279,   280,   281,   282,   283,
       0,     0,     0,    33,     0,   288,    35,    36,     0,   289,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     7,     0,   290,   291,     0,     0,     0,     0,     0,
     292,   293,     0,     0,     0,     0,     7,     0,     0,   192,
       0,    37,     0,     0,     0,    38,   274,   275,   276,   277,
     278,   279,   280,   281,   282,   283,   294,     0,  1193,   295,
     296,   297,   669,     0,     7,   298,   299,   192,   271,     0,
       0,     0,   272,   273,   274,   275,   276,   277,   278,   279,
     280,   281,   282,   283,     0,     8,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      23,   284,     0,     0,     0,     0,    35,    36,     0,     0,
      25,    26,    27,    28,    29,     0,   286,   287,     0,     0,
       0,    35,    36,     0,     0,     0,     0,     0,     0,     0,
      30,    31,    32,     0,     0,     0,     0,     0,   290,   291,
       0,    37,     0,     0,     0,   150,    33,     0,   288,    35,
      36,     0,   289,   247,     0,     0,   248,     0,     0,     0,
       0,   153,     0,     0,     0,   154,     0,     0,     0,     0,
       0,     0,     0,   292,   293,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    37,     0,     0,     0,    38,   981,
       0,  -294,    62,     0,     0,     0,    63,    64,    65,   294,
       0,     0,   295,   296,   297,     0,     0,     0,   298,   299,
       0,    66,  -294,  -294,  -294,  -294,  -294,  -294,  -294,  -294,
    -294,  -294,  -294,  -294,  -294,  -294,  -294,  -294,     0,     0,
       0,   982,    68,     0,  -234,     0,     0,  -294,  -294,  -294,
    -294,  -294,     0,     0,     0,     0,     0,     0,     0,     0,
      70,    71,    72,   983,    74,    75,    76,  -294,  -294,  -294,
     984,   985,   986,     0,    77,    78,    79,     0,    80,    81,
      82,    83,    84,  -294,  -294,     0,  -294,  -294,     0,     0,
      85,     0,     0,     0,    89,    90,    91,    92,    93,    94,
      95,     8,     9,    10,    11,    12,    13,    14,    15,     0,
      17,     0,    19,    20,    21,    22,    23,     0,     0,    96,
       0,  -294,     0,     0,    97,  -294,  -294,     0,     0,     0,
     987,     0,     0,     0,     0,     0,     0,     0,     7,     0,
       0,   192,   271,     0,     0,  -294,   272,   273,   274,   275,
     276,   277,   278,   279,   280,   281,   282,   283,     0,     8,
       9,    10,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,   284,     0,     0,     0,     0,
     285,     0,     0,     0,    25,    26,    27,    28,    29,     0,
     286,   287,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    30,    31,    32,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      33,     0,   288,    35,    36,     0,   289,     0,     0,     0,
       0,   508,   509,     0,     0,   512,     0,     0,   513,   514,
     290,   291,   517,     0,     0,     0,     0,   292,   293,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    37,     0,
       0,     0,    38,   524,   525,   526,   527,   528,   529,   530,
       0,     0,     0,   294,     0,     0,   295,   296,   297,     0,
       0,     7,   298,   299,   192,   271,     0,     0,     0,   272,
     273,   274,   275,   276,   277,   278,   279,   280,   281,   282,
     283,     0,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    23,   284,     0,
       0,     0,     0,     0,     0,     0,    24,    25,    26,    27,
      28,    29,     0,   286,   287,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    30,    31,    32,
     508,   509,   510,   511,   512,     0,     0,   513,   514,   515,
     516,   517,     0,    33,    34,   288,    35,    36,     0,   289,
       0,     0,     0,     0,     0,     0,     0,   519,   520,   521,
     522,   523,   524,   525,   526,   527,   528,   529,   530,     0,
     292,   293,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    37,     0,     0,     0,    38,     0,     0,     0,     0,
      39,     0,     0,     0,     0,     0,   294,     0,     0,   295,
     296,   297,     0,     0,     7,   298,   299,   192,   271,     0,
       0,     0,   272,   273,   274,   275,   276,   277,   278,   279,
     280,   281,   282,   283,     0,     8,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      23,   284,     0,     0,     0,     0,     0,     0,     0,     0,
      25,    26,    27,    28,    29,     0,   286,   287,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      30,    31,    32,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    33,     0,   288,    35,
      36,     0,   289,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   290,   291,     0,     0,
       0,     0,     0,   292,   293,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    37,     0,     0,     0,    38,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   294,
       0,     0,   295,   296,   297,     0,     0,     7,   298,   299,
     192,   271,     0,  1266,     0,   272,   273,   274,   275,   276,
     277,   278,   279,   280,   281,   282,   283,     0,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,   284,   886,     0,     0,     0,     0,
       0,     0,   716,    25,    26,    27,    28,    29,     0,   286,
     287,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    30,    31,    32,     0,   508,   509,   510,
     511,   512,     0,     0,   513,   514,   515,   516,   517,    33,
     518,   288,    35,    36,     0,   289,     0,     0,     0,     0,
       0,     0,     0,     0,   519,   520,   521,   522,   523,   524,
     525,   526,   527,   528,   529,   530,   292,   293,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    37,     0,     0,
       0,    38,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   294,     0,     0,   295,   296,   297,     0,     0,
       7,   298,   299,   192,   271,     0,     0,     0,   272,   273,
     274,   275,   276,   277,   278,   279,   280,   281,   282,   283,
       0,     8,     9,    10,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,    23,   284,   887,     0,
       0,     0,     0,     0,     0,   722,    25,    26,    27,    28,
      29,     0,   286,   287,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    30,    31,    32,     0,
     508,   509,   510,   511,   512,     0,     0,   513,   514,   515,
     516,   517,    33,   518,   288,    35,    36,     0,   289,     0,
       0,     0,     0,     0,     0,     0,     0,   519,   520,   521,
     522,   523,   524,   525,   526,   527,   528,   529,   530,   292,
     293,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      37,     0,     0,     0,    38,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   294,     0,     0,   295,   296,
     297,     0,     0,     7,   298,   299,   192,   271,     0,     0,
       0,   272,   273,   274,   275,   276,   277,   278,   279,   280,
     281,   282,   283,     0,     8,     9,    10,    11,    12,    13,
      14,    15,    16,    17,    18,    19,    20,    21,    22,    23,
     284,   896,     0,     0,     0,     0,     0,     0,     0,    25,
      26,    27,    28,    29,     0,   286,   287,     0,     0,   315,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    30,
      31,    32,     0,   508,   509,   510,   511,   512,     0,     0,
     513,   514,   515,   516,   517,    33,   518,   288,    35,    36,
       0,   289,     0,     0,     0,     0,     0,     0,     0,     0,
     519,   520,   521,   522,   523,   524,   525,   526,   527,   528,
     529,   530,   292,   293,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    37,     0,     0,     0,    38,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   294,     0,
       0,   295,   296,   297,     0,     0,     7,   298,   299,   192,
     271,     0,     0,     0,   272,   273,   274,   275,   276,   277,
     278,   279,   280,   281,   282,   283,     0,     8,     9,    10,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    23,   284,     0,     0,     0,     0,     0,     0,
       0,     0,    25,    26,    27,    28,    29,     0,   286,   287,
       0,     0,   549,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    30,    31,    32,   508,   509,   510,   511,   512,
       0,     0,   513,   514,   515,   516,   517,     0,    33,     0,
     288,    35,    36,     0,   289,     0,     0,     0,     0,     0,
       0,     0,     0,   520,   521,   522,   523,   524,   525,   526,
     527,   528,   529,   530,     0,   292,   293,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    37,     0,     0,     0,
      38,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   294,     0,     0,   295,   296,   297,     0,     0,     7,
     298,   299,   192,   271,     0,     0,     0,   272,   273,   274,
     275,   276,   277,   278,   279,   280,   281,   282,   283,     0,
       8,     9,    10,    11,    12,    13,    14,    15,    16,    17,
      18,    19,    20,    21,    22,    23,   284,     0,     0,     0,
       0,     0,     0,     0,     0,    25,    26,    27,    28,    29,
       0,   286,   287,     0,     0,   552,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    30,    31,    32,   508,   509,
       0,   511,   512,     0,     0,   513,   514,   515,   516,   517,
       0,    33,     0,   288,    35,    36,     0,   289,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   521,   522,   523,
     524,   525,   526,   527,   528,   529,   530,     0,   292,   293,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    37,
       0,     0,     0,    38,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   294,     0,     0,   295,   296,   297,
       0,     0,     7,   298,   299,   192,   271,     0,     0,     0,
     272,   273,   274,   275,   276,   277,   278,   279,   280,   281,
     282,   283,     0,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,   284,
       0,     0,     0,     0,     0,     0,     0,   697,    25,    26,
      27,    28,    29,     0,   286,   287,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    30,    31,
      32,   508,   509,     0,   511,   512,     0,     0,   513,   514,
     515,   516,   517,     0,    33,     0,   288,    35,    36,     0,
     289,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   522,   523,   524,   525,   526,   527,   528,   529,   530,
       0,   292,   293,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    37,     0,     0,     0,    38,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   294,     0,     0,
     295,   296,   297,     0,     0,     7,   298,   299,   192,   271,
       0,     0,     0,   272,   273,   274,   275,   276,   277,   278,
     279,   280,   281,   282,   283,     0,     8,     9,    10,    11,
      12,    13,    14,    15,    16,    17,    18,    19,    20,    21,
      22,    23,   284,     0,     0,     0,     0,     0,     0,     0,
     699,    25,    26,    27,    28,    29,     0,   286,   287,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    30,    31,    32,   508,   509,     0,   511,   512,     0,
       0,   513,   514,   515,   516,   517,     0,    33,     0,   288,
      35,    36,     0,   289,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   523,   524,   525,   526,   527,
     528,   529,   530,     0,   292,   293,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    37,     0,     0,     0,    38,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     294,     0,     0,   295,   296,   297,     0,     0,     7,   298,
     299,   192,   271,     0,     0,     0,   272,   273,   274,   275,
     276,   277,   278,   279,   280,   281,   282,   283,     0,     8,
       9,    10,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,   284,     0,     0,     0,     0,
       0,     0,     0,   704,    25,    26,    27,    28,    29,     0,
     286,   287,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    30,    31,    32,   508,   509,     0,
       0,   512,     0,     0,   513,   514,   515,   516,   517,     0,
      33,     0,   288,    35,    36,     0,   289,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   524,
     525,   526,   527,   528,   529,   530,     0,   292,   293,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    37,     0,
       0,     0,    38,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   294,     0,     0,   295,   296,   297,     0,
       0,     7,   298,   299,   192,   271,     0,     0,     0,   272,
     273,   274,   275,   276,   277,   278,   279,   280,   281,   282,
     283,     0,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    23,   284,     0,
       0,     0,     0,     0,     0,     0,   706,    25,    26,    27,
      28,    29,     0,   286,   287,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    30,    31,    32,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    33,     0,   288,    35,    36,     0,   289,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     292,   293,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    37,     0,     0,     0,    38,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   294,     0,     0,   295,
     296,   297,     0,     0,     7,   298,   299,   192,   271,     0,
       0,     0,   272,   273,   274,   275,   276,   277,   278,   279,
     280,   281,   282,   283,     0,     8,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      23,   284,     0,     0,     0,     0,     0,     0,     0,   708,
      25,    26,    27,    28,    29,     0,   286,   287,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      30,    31,    32,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    33,     0,   288,    35,
      36,     0,   289,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   292,   293,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    37,     0,     0,     0,    38,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   294,
       0,     0,   295,   296,   297,     0,     0,     7,   298,   299,
     192,   271,     0,     0,     0,   272,   273,   274,   275,   276,
     277,   278,   279,   280,   281,   282,   283,     0,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,   284,     0,     0,     0,     0,     0,
       0,     0,   710,    25,    26,    27,    28,    29,     0,   286,
     287,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    30,    31,    32,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    33,
       0,   288,    35,    36,     0,   289,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   292,   293,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    37,     0,     0,
       0,    38,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   294,     0,     0,   295,   296,   297,     0,     0,
       7,   298,   299,   192,   271,     0,     0,     0,   272,   273,
     274,   275,   276,   277,   278,   279,   280,   281,   282,   283,
       0,     8,     9,    10,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,    23,   284,     0,     0,
       0,     0,     0,     0,     0,   714,    25,    26,    27,    28,
      29,     0,   286,   287,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    30,    31,    32,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    33,     0,   288,    35,    36,     0,   289,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   292,
     293,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      37,     0,     0,     0,    38,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   294,     0,     0,   295,   296,
     297,     0,     0,     7,   298,   299,   192,   271,     0,     0,
       0,   272,   273,   274,   275,   276,   277,   278,   279,   280,
     281,   282,   283,     0,     8,     9,    10,    11,    12,    13,
      14,    15,    16,    17,    18,    19,    20,    21,    22,    23,
     284,     0,     0,     0,     0,     0,     0,     0,   716,    25,
      26,    27,    28,    29,     0,   286,   287,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    30,
      31,    32,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    33,     0,   288,    35,    36,
       0,   289,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   292,   293,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    37,     0,     0,     0,    38,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   294,     0,
       0,   295,   296,   297,     0,     0,     7,   298,   299,   192,
     271,     0,     0,     0,   272,   273,   274,   275,   276,   277,
     278,   279,   280,   281,   282,   283,     0,     8,     9,    10,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    23,   284,     0,     0,     0,     0,     0,     0,
       0,   718,    25,    26,    27,    28,    29,     0,   286,   287,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    30,    31,    32,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    33,     0,
     288,    35,    36,     0,   289,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   292,   293,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    37,     0,     0,     0,
      38,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   294,     0,     0,   295,   296,   297,     0,     0,     7,
     298,   299,   192,   271,     0,     0,     0,   272,   273,   274,
     275,   276,   277,   278,   279,   280,   281,   282,   283,     0,
       8,     9,    10,    11,    12,    13,    14,    15,    16,    17,
      18,    19,    20,    21,    22,    23,   284,     0,     0,     0,
       0,     0,     0,     0,   720,    25,    26,    27,    28,    29,
       0,   286,   287,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    30,    31,    32,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    33,     0,   288,    35,    36,     0,   289,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   292,   293,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    37,
       0,     0,     0,    38,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   294,     0,     0,   295,   296,   297,
       0,     0,     7,   298,   299,   192,   271,     0,     0,     0,
     272,   273,   274,   275,   276,   277,   278,   279,   280,   281,
     282,   283,     0,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,   284,
       0,     0,     0,     0,     0,     0,     0,   722,    25,    26,
      27,    28,    29,     0,   286,   287,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    30,    31,
      32,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    33,     0,   288,    35,    36,     0,
     289,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   292,   293,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    37,     0,     0,     0,    38,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   294,     0,     0,
     295,   296,   297,     0,     0,     7,   298,   299,   192,   271,
       0,     0,     0,   272,   273,   274,   275,   276,   277,   278,
     279,   280,   281,   282,   283,     0,     8,     9,    10,    11,
      12,    13,    14,    15,    16,    17,    18,    19,    20,    21,
      22,    23,   284,     0,     0,     0,     0,     0,     0,     0,
     724,    25,    26,    27,    28,    29,     0,   286,   287,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    30,    31,    32,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    33,     0,   288,
      35,    36,     0,   289,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   292,   293,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    37,     0,     0,     0,    38,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     294,     0,     0,   295,   296,   297,     0,     0,     7,   298,
     299,   192,   271,     0,     0,     0,   272,   273,   274,   275,
     276,   277,   278,   279,   280,   281,   282,   283,     0,     8,
       9,    10,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,   284,     0,     0,     0,     0,
       0,     0,     0,   726,    25,    26,    27,    28,    29,     0,
     286,   287,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    30,    31,    32,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      33,     0,   288,    35,    36,     0,   289,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   292,   293,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    37,     0,
       0,     0,    38,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   294,     0,     0,   295,   296,   297,     0,
       0,     7,   298,   299,   192,   271,     0,     0,     0,   272,
     273,   274,   275,   276,   277,   278,   279,   280,   281,   282,
     283,     0,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    23,   284,     0,
       0,     0,     0,     0,     0,     0,   728,    25,    26,    27,
      28,    29,     0,   286,   287,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    30,    31,    32,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    33,     0,   288,    35,    36,     0,   289,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     292,   293,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    37,     0,     0,     0,    38,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   294,     0,     0,   295,
     296,   297,     0,     0,     7,   298,   299,   192,   271,     0,
       0,     0,   272,   273,   274,   275,   276,   277,   278,   279,
     280,   281,   282,   283,     0,     8,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      23,   284,     0,     0,     0,     0,     0,     0,     0,   730,
      25,    26,    27,    28,    29,     0,   286,   287,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      30,    31,    32,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    33,     0,   288,    35,
      36,     0,   289,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   292,   293,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    37,     0,     0,     0,    38,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   294,
       0,     0,   295,   296,   297,     0,     0,     7,   298,   299,
     192,   271,     0,     0,     0,   272,   273,   274,   275,   276,
     277,   278,   279,   280,   281,   282,   283,     0,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,   284,     0,     0,     0,     0,     0,
       0,     0,   732,    25,    26,    27,    28,    29,     0,   286,
     287,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    30,    31,    32,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    33,
       0,   288,    35,    36,     0,   289,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   292,   293,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    37,     0,     0,
       0,    38,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   294,     0,     0,   295,   296,   297,     0,     0,
       7,   298,   299,   192,   271,     0,     0,     0,   272,   273,
     274,   275,   276,   277,   278,   279,   280,   281,   282,   283,
       0,     8,     9,    10,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,    23,   284,     0,     0,
       0,     0,     0,     0,     0,   734,    25,    26,    27,    28,
      29,     0,   286,   287,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    30,    31,    32,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    33,     0,   288,    35,    36,     0,   289,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   292,
     293,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      37,     0,     0,     0,    38,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   294,     0,     0,   295,   296,
     297,     0,     0,     7,   298,   299,   192,   271,     0,     0,
       0,   272,   273,   274,   275,   276,   277,   278,   279,   280,
     281,   282,   283,     0,     8,     9,    10,    11,    12,    13,
      14,    15,    16,    17,    18,    19,    20,    21,    22,    23,
     284,     0,     0,     0,     0,     0,     0,     0,   736,    25,
      26,    27,    28,    29,     0,   286,   287,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    30,
      31,    32,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    33,     0,   288,    35,    36,
       0,   289,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   292,   293,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    37,     0,     0,     0,    38,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   294,     0,
       0,   295,   296,   297,     0,     0,     7,   298,   299,   192,
     271,     0,     0,     0,   272,   273,   274,   275,   276,   277,
     278,   279,   280,   281,   282,   283,     0,     8,     9,    10,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    23,   284,     0,     0,     0,     0,     0,     0,
       0,     0,    25,    26,    27,    28,    29,     0,   286,   287,
       0,     0,   748,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    30,    31,    32,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    33,     0,
     288,    35,    36,     0,   289,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   292,   293,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    37,     0,     0,     0,
      38,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   294,     0,     0,   295,   296,   297,     0,     0,     7,
     298,   299,   192,   271,     0,     0,     0,   272,   273,   274,
     275,   276,   277,   278,   279,   280,   281,   282,   283,     0,
       8,     9,    10,    11,    12,    13,    14,    15,    16,    17,
      18,    19,    20,    21,    22,    23,   284,     0,     0,     0,
       0,     0,     0,     0,   884,    25,    26,    27,    28,    29,
       0,   286,   287,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    30,    31,    32,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    33,     0,   288,    35,    36,     0,   289,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   292,   293,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    37,
       0,     0,     0,    38,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   294,     0,     0,   295,   296,   297,
       0,     0,     7,   298,   299,   192,   271,     0,     0,     0,
     272,   273,   274,   275,   276,   277,   278,   279,   280,   281,
     282,   283,     0,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,   284,
       0,     0,     0,     0,     0,     0,     0,   892,    25,    26,
      27,    28,    29,     0,   286,   287,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    30,    31,
      32,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    33,     0,   288,    35,    36,     0,
     289,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   292,   293,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    37,     0,     0,     0,    38,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   294,     0,     0,
     295,   296,   297,     0,     0,     7,   298,   299,   192,   271,
       0,     0,     0,   272,   273,   274,   275,   276,   277,   278,
     279,   280,   281,   282,   283,     0,     8,     9,    10,    11,
      12,    13,    14,    15,    16,    17,    18,    19,    20,    21,
      22,    23,   284,     0,     0,     0,     0,     0,     0,     0,
       0,    25,    26,    27,    28,    29,     0,   286,   287,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    30,    31,    32,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    33,     0,   288,
      35,    36,     0,   289,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   292,   293,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    37,     0,     0,     0,    38,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     294,     0,     0,   295,   296,   297,     0,     0,     7,   298,
     299,   192,   271,     0,     0,     0,   272,   273,   274,   275,
     276,   277,   278,   279,   280,   281,   282,   283,     0,     8,
       9,    10,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,   284,     0,     0,     0,     0,
       0,     0,     0,   732,    25,    26,    27,    28,    29,     0,
     286,   287,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    30,    31,    32,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      33,     0,   288,    35,    36,     0,   289,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   292,   293,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    37,     0,
       0,     0,    38,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   295,   296,     0,     0,
       0,     7,   298,   299,   192,   271,     0,     0,     0,   272,
     273,   274,   275,   276,   277,   278,   279,   280,   281,   282,
     283,     0,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    23,   284,     0,
       0,     0,     0,     0,     0,     0,     0,    25,    26,    27,
      28,    29,     0,   286,   287,     0,     0,     0,     0,     0,
       0,     0,     7,     0,     0,     0,     0,    30,    31,    32,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    33,     0,   288,    35,    36,     0,   289,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   264,
       0,     0,     0,     0,     0,     7,     0,   143,     0,     0,
     292,   293,     0,     0,     0,     0,     0,   149,     0,     0,
       0,    37,     0,     0,     0,    38,     8,     9,    10,    11,
      12,    13,    14,    15,    16,    17,    18,    19,    20,    21,
      22,    23,   264,     0,     0,   298,   299,    35,    36,     0,
      24,    25,    26,    27,    28,    29,     0,     0,     0,     0,
     149,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    30,    31,    32,     0,     0,     0,     0,     0,     0,
       0,     0,    37,     0,     0,     0,    38,    33,    34,     0,
      35,    36,     0,     0,   483,     0,     0,   484,     0,     0,
       0,     0,   339,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    37,     7,     0,     0,    38,
       0,     0,     0,     0,    39,     0,     0,   265,     0,     0,
     266,     0,     0,     0,     0,   153,     0,     8,     9,    10,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    23,   264,     0,     0,     0,     0,     0,     0,
       0,    24,    25,    26,    27,    28,    29,     0,     0,     0,
       0,   149,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    30,    31,    32,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    33,    34,
       0,    35,    36,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    37,     7,     0,     0,
      38,     0,     0,     0,     0,    39,     0,     0,   474,     0,
       0,   475,     0,     0,     0,     0,   153,     0,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,     0,     0,     0,     0,     0,     0,
       0,     0,    24,    25,    26,    27,    28,    29,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    30,    31,    32,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    33,
      34,     0,    35,    36,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    -2,    61,    37,  -294,    62,
       0,    38,     0,    63,    64,    65,    39,     0,     0,   442,
       0,     0,   443,     0,     0,     0,     0,   153,    66,  -294,
    -294,  -294,  -294,  -294,  -294,  -294,  -294,  -294,  -294,  -294,
    -294,  -294,  -294,  -294,  -294,     0,     0,     0,    67,    68,
       0,     0,     0,     0,  -294,  -294,  -294,  -294,  -294,     0,
       0,     0,    69,     0,     0,     0,     0,    70,    71,    72,
      73,    74,    75,    76,  -294,  -294,  -294,     0,     0,     0,
       0,    77,    78,    79,     0,    80,    81,    82,    83,    84,
    -294,  -294,     0,  -294,  -294,     0,     0,    85,    86,    87,
      88,    89,    90,    91,    92,    93,    94,    95,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    96,    61,  -294,  -294,
      62,    97,  -294,     0,    63,    64,    65,    98,    99,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    66,
    -294,  -294,  -294,  -294,  -294,  -294,  -294,  -294,  -294,  -294,
    -294,  -294,  -294,  -294,  -294,  -294,     0,     0,     0,    67,
      68,     0,   802,     0,     0,  -294,  -294,  -294,  -294,  -294,
       0,     0,     0,    69,     0,     0,     0,     0,    70,    71,
      72,    73,    74,    75,    76,  -294,  -294,  -294,     0,     0,
       0,     0,    77,    78,    79,     0,    80,    81,    82,    83,
      84,  -294,  -294,     0,  -294,  -294,     0,     0,    85,    86,
      87,    88,    89,    90,    91,    92,    93,    94,    95,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    96,    61,  -294,
    -294,    62,    97,  -294,     0,    63,    64,    65,    98,    99,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      66,  -294,  -294,  -294,  -294,  -294,  -294,  -294,  -294,  -294,
    -294,  -294,  -294,  -294,  -294,  -294,  -294,     0,     0,     0,
      67,    68,     0,   913,     0,     0,  -294,  -294,  -294,  -294,
    -294,     0,     0,     0,    69,     0,     0,     0,     0,    70,
      71,    72,    73,    74,    75,    76,  -294,  -294,  -294,     0,
       0,     0,     0,    77,    78,    79,     0,    80,    81,    82,
      83,    84,  -294,  -294,     0,  -294,  -294,     0,     0,    85,
      86,    87,    88,    89,    90,    91,    92,    93,    94,    95,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    96,    61,
    -294,  -294,    62,    97,  -294,     0,    63,    64,    65,    98,
      99,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    66,  -294,  -294,  -294,  -294,  -294,  -294,  -294,  -294,
    -294,  -294,  -294,  -294,  -294,  -294,  -294,  -294,     0,     0,
       0,    67,    68,     0,   924,     0,     0,  -294,  -294,  -294,
    -294,  -294,     0,     0,     0,    69,     0,     0,     0,     0,
      70,    71,    72,    73,    74,    75,    76,  -294,  -294,  -294,
       0,     0,     0,     0,    77,    78,    79,     0,    80,    81,
      82,    83,    84,  -294,  -294,     0,  -294,  -294,     0,     0,
      85,    86,    87,    88,    89,    90,    91,    92,    93,    94,
      95,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    96,
      61,  -294,  -294,    62,    97,  -294,     0,    63,    64,    65,
      98,    99,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    66,  -294,  -294,  -294,  -294,  -294,  -294,  -294,
    -294,  -294,  -294,  -294,  -294,  -294,  -294,  -294,  -294,     0,
       0,     0,    67,    68,     0,     0,     0,     0,  -294,  -294,
    -294,  -294,  -294,     0,     0,     0,    69,     0,     0,     0,
    1083,    70,    71,    72,    73,    74,    75,    76,  -294,  -294,
    -294,     0,     0,     0,     0,    77,    78,    79,     0,    80,
      81,    82,    83,    84,  -294,  -294,     0,  -294,  -294,     0,
       0,    85,    86,    87,    88,    89,    90,    91,    92,    93,
      94,    95,     0,     0,     0,     0,     0,     0,     0,     0,
       6,     0,     7,     0,     0,     0,     0,     0,     0,     0,
      96,     0,  -294,     0,     0,    97,  -294,     0,     0,     0,
       0,    98,    99,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,     0,
       0,     0,     0,     0,     0,     0,     0,    24,    25,    26,
      27,    28,    29,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    30,    31,
      32,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    33,    34,     0,    35,    36,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    56,
       0,     7,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    37,     0,     0,     0,    38,     0,     0,     0,
       0,    39,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    23,     0,     0,
       0,     0,     0,     0,     0,     0,    24,    25,    26,    27,
      28,    29,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    30,    31,    32,
       7,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    33,    34,     0,    35,    36,     0,     0,
       0,     8,     9,    10,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,    23,     0,     0,     0,
       0,     0,     0,     0,     0,    24,    25,    26,    27,    28,
      29,    37,     0,     0,     0,    38,     0,     0,     0,     0,
      39,     0,     0,     0,     0,     0,    30,    31,    32,     7,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   397,
       0,     0,    33,    34,     0,    35,    36,     0,     0,     0,
       8,     9,    10,    11,    12,    13,    14,    15,    16,    17,
      18,    19,    20,    21,    22,    23,     0,     0,     0,     0,
       0,     0,     0,     0,    24,    25,    26,    27,    28,    29,
      37,     0,     0,     0,    38,     0,     0,     0,     0,    39,
     581,     0,     0,     0,     0,    30,    31,    32,     7,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    33,    34,     0,    35,    36,     0,     0,     0,     8,
       9,    10,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,     0,     0,     0,     0,     0,
       0,     0,     0,    24,    25,    26,    27,    28,    29,    37,
       0,     0,     0,    38,     0,     0,     0,     0,    39,     0,
       0,     0,     0,     0,    30,    31,    32,     7,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      33,    34,     0,    35,    36,     0,     0,     0,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,     0,    62,     0,     0,     0,    63,
      64,    65,    24,    25,    26,    27,    28,    29,    37,     0,
       0,   430,    38,     0,    66,     0,     0,    39,     0,     0,
       0,     0,     0,    30,    31,    32,     0,     0,     0,     0,
       0,     0,     0,     0,   982,    68,     0,  -232,     0,    33,
      34,     0,    35,    36,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    70,    71,    72,   983,    74,    75,    76,
       0,     0,     0,   984,   985,   986,     0,    77,    78,    79,
       0,    80,    81,    82,    83,    84,     0,    37,     0,     0,
       0,    38,     0,    85,     0,     0,    39,    89,    90,    91,
      92,    93,    94,    95,     0,     0,     0,     0,     0,     0,
       0,   197,     0,     7,     0,     0,     0,     0,     0,     0,
       0,     0,    96,     0,     0,     0,     0,    97,     0,     0,
       0,     0,     0,  1122,     8,     9,    10,    11,    12,    13,
      14,    15,    16,    17,    18,    19,    20,    21,    22,    23,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    25,
      26,    27,    28,    29,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    30,
      31,    32,     7,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    33,     0,     0,    35,    36,
       0,     0,     0,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    25,    26,
      27,    28,    29,    37,     0,     0,     0,    38,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    30,    31,
      32,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    33,   254,     0,    35,    36,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       7,     0,    37,   192,   271,     0,    38,  1127,   272,   273,
     274,   275,   276,   277,   278,   279,   280,   281,   282,   283,
       0,     8,     9,    10,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,    23,   490,     0,     0,
       0,     0,     0,     0,     0,   491,    25,    26,    27,    28,
      29,     0,   286,   287,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    30,    31,    32,     7,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    33,     0,   288,    35,    36,     0,     0,     0,
       8,     9,    10,    11,    12,    13,    14,    15,    16,    17,
      18,    19,    20,    21,    22,    23,     0,     0,     0,   292,
     293,     0,     0,     0,    24,    25,    26,    27,    28,    29,
      37,     0,     0,     0,    38,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    30,    31,    32,     7,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    33,    34,     0,    35,    36,     0,     0,     0,     8,
       9,    10,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    25,    26,    27,    28,    29,    37,
       0,     0,     0,    38,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    30,    31,    32,     7,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      33,   171,     0,    35,    36,     0,     0,     0,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,   225,     0,     0,     0,     0,     0,
       0,     0,     0,    25,    26,    27,    28,    29,    37,     0,
       0,     0,    38,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    30,    31,    32,     7,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    33,
       0,     0,    35,    36,     0,     0,     0,     8,     9,    10,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    23,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    25,    26,    27,    28,    29,    37,     0,     0,
       0,    38,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    30,    31,    32,     7,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    33,   254,
       0,    35,    36,     0,     0,     0,     8,     9,    10,    11,
      12,    13,    14,    15,    16,    17,    18,    19,    20,    21,
      22,    23,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    25,    26,    27,    28,    29,    37,     0,     0,     0,
      38,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    30,    31,    32,     7,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    33,   464,     0,
      35,    36,     0,     0,     0,     8,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      23,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      25,    26,    27,    28,    29,    37,     0,     0,     0,    38,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      30,    31,    32,     7,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    33,     0,     0,    35,
      36,     0,     0,     0,     8,     9,    10,    11,    12,    13,
      14,    15,   235,    17,   236,    19,    20,    21,    22,    23,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   237,
       0,     0,    28,    29,    37,     0,     0,     0,    38,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    30,
      31,    32,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     7,     0,    33,     0,     0,    35,    36,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   238,     8,     9,    10,    11,    12,    13,
      14,    15,   235,    17,   236,    19,    20,    21,    22,    23,
       0,     0,     0,    37,     0,     0,     0,    38,     0,   237,
       0,     0,    28,    29,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    30,
      31,    32,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     7,     0,    33,     0,     0,    35,    36,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  1155,     8,     9,    10,    11,    12,    13,
      14,    15,   235,    17,   236,    19,    20,    21,    22,    23,
       0,     0,     0,    37,     0,     0,     0,    38,     0,   237,
       0,     0,    28,    29,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    30,
      31,    32,     7,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    33,     0,     0,    35,    36,
       0,     0,     0,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,    62,
       0,     0,     0,    63,    64,    65,     0,     0,     0,     0,
       0,    28,    29,    37,     0,     0,     0,    38,    66,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    30,    31,
      32,     0,     0,     0,     0,     0,     0,     0,   982,    68,
       0,  -235,     0,     0,    33,     0,     0,    35,    36,     0,
       0,     0,     0,     0,     0,     0,     0,    70,    71,    72,
       0,    74,    75,    76,     0,     0,     0,   984,   985,   986,
       0,    77,    78,    79,     0,    80,    81,    82,    83,    84,
       0,     0,    37,     0,    62,     0,    38,    85,    63,    64,
      65,    89,    90,    91,    92,    93,    94,    95,     0,     0,
       0,     0,     0,    66,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    96,     0,     0,     0,
     685,    97,     0,   982,    68,     0,  -233,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    70,    71,    72,     0,    74,    75,    76,     0,
       0,     0,   984,   985,   986,     0,    77,    78,    79,   874,
      80,    81,    82,    83,    84,     0,     0,     0,     0,     0,
       0,     0,    85,     0,     0,     0,    89,    90,    91,    92,
      93,    94,    95,   686,     0,     0,   508,   509,   510,   511,
     512,     0,     0,   513,   514,   515,   516,   517,  1029,   518,
       0,    96,     0,     0,     0,     0,    97,     0,     0,     0,
       0,     0,     0,   519,   687,   521,   522,   688,   524,   525,
     526,   527,   689,   529,   530,   508,   509,   510,   511,   512,
       0,     0,   513,   514,   515,   516,   517,  1036,   518,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   519,   520,   521,   522,   523,   524,   525,   526,
     527,   528,   529,   530,   508,   509,   510,   511,   512,     0,
       0,   513,   514,   515,   516,   517,  1087,   518,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   519,   520,   521,   522,   523,   524,   525,   526,   527,
     528,   529,   530,   508,   509,   510,   511,   512,     0,     0,
     513,   514,   515,   516,   517,     0,   518,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     519,   520,   521,   522,   523,   524,   525,   526,   527,   528,
     529,   530,   508,   509,   510,   511,   512,   539,     0,   513,
     514,   515,   516,   517,     0,   518,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   519,
     520,   521,   522,   523,   524,   525,   526,   527,   528,   529,
     530,     0,     0,     0,     0,     0,   751,     0,     0,     0,
       0,     0,     0,     0,     0,   508,   509,   510,   511,   512,
       0,     0,   513,   514,   515,   516,   517,     0,   518,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   519,   520,   521,   522,   523,   524,   525,   526,
     527,   528,   529,   530,   508,   509,   510,   511,   512,   753,
       0,   513,   514,   515,   516,   517,     0,   518,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   519,   520,   521,   522,   523,   524,   525,   526,   527,
     528,   529,   530,     0,     0,     0,     0,     0,   901,     0,
       0,     0,     0,     0,     0,     0,     0,   508,   509,   510,
     511,   512,     0,     0,   513,   514,   515,   516,   517,     0,
     518,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   519,   520,   521,   522,   523,   524,
     525,   526,   527,   528,   529,   530,   508,   509,   510,   511,
     512,     0,     0,   513,   514,   515,   516,   517,     0,   518,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   519,   520,   521,   522,   523,   524,   525,
     526,   527,   528,   529,   530
};

static const yytype_int16 yycheck[] =
{
       1,     2,    85,   227,   238,    31,    32,   607,   148,    97,
     388,    70,     5,   166,   588,    97,    91,    38,     5,     5,
       1,     2,   649,   624,   147,   564,    97,   481,    43,     5,
     409,   157,    91,    92,   191,   222,   646,   163,    39,   196,
     959,   597,   825,    34,   643,    46,   588,     5,   916,   206,
       5,     5,    97,   796,    45,   597,   138,    34,    59,   246,
     795,  1091,    45,   416,   987,    34,     5,     5,   851,     3,
       6,  1290,     3,     5,   231,    47,    45,     5,    41,   138,
       5,     3,   165,    42,     5,    73,   103,     6,     5,     5,
      40,    42,   249,   138,  1313,  1098,    43,    48,    45,   638,
     183,   184,     5,     5,     4,   193,     6,   124,   125,    23,
       5,   193,     6,    40,     5,    41,     4,    41,     6,     5,
      47,   109,   193,    86,    43,   151,   152,     0,    75,   150,
      44,     3,     6,   150,     3,     5,   119,   138,    88,    89,
       3,   264,  1160,    43,    40,    45,   147,   119,   193,    45,
       5,    48,   153,   104,    88,    89,   103,    88,    89,     3,
      54,   124,    76,    77,    78,   166,  1196,    81,    40,    83,
      84,    45,   173,   132,   133,    62,    90,    49,    50,    51,
     171,   103,     3,   198,     3,   166,  1105,     6,    41,   123,
     126,   182,   119,   127,   171,   318,    40,  1227,   124,  1122,
     124,   132,   171,     3,    48,   182,   207,   208,   587,   143,
     116,  1214,   126,   182,    58,   825,    88,    89,     0,    88,
      89,    40,   122,  1241,   225,    88,    89,   286,    54,  1259,
     199,   610,    43,   234,     0,   862,   227,   238,  1256,   265,
     266,   851,   257,     4,    88,    89,   133,  1277,   388,   125,
       3,   123,    40,   254,    75,   127,     6,   238,   227,   612,
     386,    43,  1280,   264,   127,  1133,   138,    88,    89,    88,
      89,   143,   293,  1291,   150,   147,   125,   103,   656,   123,
      86,     4,   135,   127,    45,   138,    42,    40,    88,    89,
     143,   135,   103,   199,   138,    48,   265,   266,   752,   143,
     269,   150,   123,   147,   123,    58,   127,  1050,   127,   435,
      60,   337,   338,  1048,     3,    40,   135,   318,   124,   138,
    1188,   227,    45,     3,   143,   408,  1245,   127,   147,    42,
       3,   332,    54,   334,     3,    88,    89,     6,   339,    54,
     914,    54,   952,   953,    86,   404,   347,   422,   407,   255,
     138,    40,   258,    75,    40,   143,   955,   416,   914,     3,
      40,   917,    52,   422,   487,   356,  1273,   368,    48,    43,
     123,   362,   914,   125,   127,   917,   132,   133,    58,  1173,
      70,  1300,   124,   607,     3,   362,     3,   356,   103,     6,
     624,   104,   626,   362,   147,     4,    40,     6,   150,    88,
      89,    75,    91,  1310,    48,    49,    50,    51,    88,    89,
     135,   150,    86,   138,    58,    88,    89,    40,   143,    88,
      89,  1204,  1216,   576,  1218,    54,    45,     3,    86,    43,
      86,    45,   619,   590,   123,    58,   105,   106,   127,    43,
     597,    45,    47,   123,    88,    89,    75,   127,   474,   475,
     829,   452,   135,   126,   127,   138,   457,   483,   484,   460,
       3,   915,     1,   464,   465,   466,   124,   147,   103,    88,
      89,    88,    89,   442,   443,   444,     4,   931,     6,   123,
     481,    86,     3,   127,   485,  1024,   487,  1086,   105,   106,
     944,   135,     6,    40,   138,   496,   129,   130,   131,   143,
     111,    40,    40,   147,   123,   119,   123,   630,   127,    85,
     127,    58,    88,    89,   119,   119,   656,    45,   135,    40,
      58,   138,   351,     4,     3,     6,   143,     0,    49,    50,
      51,    45,   143,   144,   145,  1134,   662,   366,    40,   540,
      49,    50,    51,   128,   545,    88,    89,   123,     1,     6,
       7,   127,   573,   612,  1155,    43,    58,    45,     6,     7,
     683,    40,    43,   564,    45,   471,     3,    88,    89,    48,
      49,    50,    51,    54,    83,   576,     3,    40,    40,    58,
     581,   487,   583,   126,   127,   963,    48,    75,  1042,    42,
      43,   592,    45,    40,  1204,   576,    58,   135,   599,    43,
     138,    89,   123,  1203,    48,   143,   127,    41,    42,    88,
      89,    58,     3,    40,   615,   608,   607,    54,   599,   620,
      40,   608,   608,   624,    40,   626,   147,   628,    40,   630,
      40,    58,   608,   135,    40,   611,   138,   638,   607,   620,
    1267,   143,   657,   624,   123,   626,    58,    40,   127,    40,
     608,    88,    89,   608,   608,    40,   135,    48,   138,   138,
      40,    88,    89,   143,   143,    58,   138,   668,   147,   608,
     608,   143,   673,    58,    40,    40,   608,    52,    53,     3,
     608,    40,    41,   608,    52,    53,   123,   608,   689,     3,
     127,   608,   608,    58,   600,    70,   123,    88,    89,    58,
     127,   607,    70,    71,    40,   608,   608,   830,   135,    40,
      41,   138,   135,   608,    40,   138,   143,   608,    40,    45,
     147,    43,   608,   863,   630,   631,    40,    58,    42,    40,
      43,    43,   123,    45,    48,    48,   127,   111,   608,    40,
      54,    54,    54,    40,    58,   746,   805,     1,     2,   750,
      40,   752,    43,   608,  1058,    45,   147,  1061,    49,    50,
      51,   918,   105,   106,    88,    89,     6,   141,   142,   143,
     144,   145,     3,    40,    88,    89,    54,   683,   779,    43,
      34,    45,    43,   936,    45,    39,    40,   780,    86,    43,
     104,    45,   124,   780,   780,   854,    41,   798,    52,   123,
      48,    40,    41,   127,   780,    59,   807,    43,    43,   123,
      45,   804,   128,   127,    88,    89,    70,   804,   804,    58,
      45,   135,   780,   963,   138,   780,   780,     6,   804,   143,
     831,    85,    86,   147,    45,    43,   837,    91,    92,   460,
      42,   780,   780,    97,   135,   466,   804,   138,   780,   804,
     804,   124,   780,   928,   284,   780,   286,    88,    89,   780,
      86,   862,   116,   780,   780,   804,   804,    41,  1246,   928,
      41,    40,   804,   888,    40,    40,   804,   780,   780,   804,
      58,   882,    59,   804,   138,   780,    40,   804,   804,   780,
     796,   979,   123,   147,   780,   940,   127,   151,   152,   104,
     154,   804,   804,   124,    42,   964,     0,   161,   162,   804,
     780,    42,   166,   804,   915,    40,    41,   171,   804,  1045,
     921,  1155,    41,    41,   830,   780,    54,  1305,   182,    42,
     931,    41,    54,    58,   804,   936,    42,  1019,   939,   193,
    1066,    42,    41,   944,   198,   199,    41,   948,  1019,   804,
      43,    43,   945,   207,   208,   936,   210,   211,   945,   945,
    1019,   962,    41,    41,  1023,  1091,  1106,   943,   961,   945,
      41,   225,    41,   227,  1019,    49,    50,    51,    41,  1203,
     234,   104,  1070,   237,   238,   239,   240,   945,  1070,   243,
     945,   945,   246,   247,   248,   103,    42,   251,   252,  1070,
       3,   255,   256,   257,   258,   259,   945,   945,    40,   124,
     264,   265,   266,   945,    41,   269,    54,   945,  1019,   925,
     945,  1080,   943,  1024,   945,  1070,  1152,   943,   945,   945,
     207,   208,    72,    73,    74,  1080,    43,    40,   124,    75,
     943,  1042,   945,   945,    45,  1128,   103,   668,   225,   124,
     945,    54,    40,    45,   945,    58,    40,   234,     3,   945,
       3,     3,     3,     3,   318,   319,   320,    41,  1127,    41,
    1196,   325,    49,    50,    51,   945,    40,    48,   332,  1080,
     334,    43,   336,   337,   338,    88,    89,  1113,    79,    43,
     945,    41,    45,   347,  1153,    43,    87,    88,    89,  1187,
      46,  1227,   356,    41,    43,  1098,  1246,    40,   362,    45,
      91,    49,    50,    51,   368,    43,    40,    41,    41,    40,
     123,   375,   376,     3,   127,    49,    50,    51,    89,     3,
      71,   385,   135,  1259,    58,   138,    88,    41,    75,   393,
     143,    41,  1143,  1049,   147,    41,    77,    88,    89,   124,
     404,  1277,    93,   407,  1155,   332,   410,   334,   135,    91,
      40,   138,   416,  1164,    41,  1305,    40,    48,   422,    49,
      50,    51,    41,    41,  1155,    54,  1169,   798,    58,    41,
    1173,    54,   123,    42,  1185,    43,   127,    41,   442,   443,
     444,   368,  1193,   150,   448,   449,   450,   103,   452,   453,
     454,   455,  1228,   457,  1110,   459,     1,     2,    88,    89,
     831,   465,  1203,    41,    88,    89,    46,   471,    40,   104,
      92,  1214,   476,  1216,  1130,  1218,    41,    40,   135,  1286,
    1289,  1232,  1233,   487,  1203,     3,  1237,   134,  1295,  1296,
    1297,   862,   496,   123,    39,    43,  1247,   127,   103,   123,
    1156,  1252,  1309,   127,    43,   135,    42,    45,   138,   124,
    1261,  1262,  1263,   143,    59,    41,  1267,   147,    41,   143,
      41,    41,    40,   147,    41,   452,    41,    41,    41,    41,
    1281,    41,    43,  1189,  1285,  1286,   540,   541,   465,    43,
      58,   545,    41,    62,  1295,  1296,  1297,  1203,    54,    43,
     921,   555,    45,    75,    46,   559,   133,    46,  1309,  1215,
     564,   565,     3,   567,    43,    43,    75,    75,   572,   496,
      88,    89,   576,    75,   104,     3,    43,   581,    43,   583,
      54,    41,    43,    41,    49,    50,    51,    46,   592,    41,
      43,    75,    75,    75,    75,   599,   600,    43,    43,    40,
      43,    43,   147,   607,    54,   123,    54,    48,   612,   127,
      42,   615,  1268,   540,    43,    42,   620,    68,   545,    43,
     624,   166,   626,    48,   628,    40,   630,   631,   632,   147,
      46,    43,   636,   637,   638,   639,   640,    54,   104,    90,
      41,    46,   646,    40,    95,    40,    48,    88,    89,    41,
      43,    41,    43,   657,   581,    43,   583,    40,    45,    41,
      88,    89,   207,   208,    41,   592,    41,    41,    41,   943,
     135,    43,  1023,   138,   943,  1080,  1268,   193,   682,   683,
     225,   626,   123,   943,  1009,   943,   127,    39,   615,   234,
     139,   936,   576,   238,   135,   123,    50,   138,   651,   127,
       3,   628,   143,  1169,  1168,   952,   147,   135,   667,   953,
     138,  1187,   975,  1115,     3,   143,  1134,   178,   750,   264,
    1267,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,   198,  1223,   165,
     191,   806,   746,    -1,   195,   196,    49,    50,    51,    52,
      53,    40,   756,    -1,   758,   206,    -1,    -1,   762,    48,
     764,   765,    -1,    -1,    -1,    54,    69,    70,    71,    58,
      -1,   222,  1143,   318,     3,   779,    -1,    -1,    -1,    -1,
     231,   232,    85,    86,    -1,    88,    89,   332,    -1,   334,
      -1,    70,   796,    -1,   245,   246,   257,    -1,   249,    88,
      89,   805,    -1,   807,    -1,    -1,    -1,    86,    -1,    23,
     261,    40,    -1,    -1,  1185,    -1,    34,    -1,    -1,    -1,
     123,   825,    -1,   368,   127,   128,   830,    45,    -1,   833,
      44,   835,    -1,   837,   123,    -1,    -1,     3,   127,    -1,
      -1,    -1,    -1,    -1,   147,    -1,   135,   851,     3,   138,
     854,    -1,   779,    -1,   143,    -1,    -1,    -1,   147,    88,
      89,  1232,    76,    77,    78,    -1,    -1,    81,   329,    83,
      84,    -1,    -1,    -1,    40,    -1,  1247,    -1,   882,    -1,
     807,  1252,    48,    -1,   888,    40,    -1,    -1,    -1,    -1,
      -1,    -1,    58,    48,   123,    -1,  1267,    -1,   127,    -1,
     361,   905,   906,    58,    -1,    -1,   135,   452,    -1,   138,
     837,    -1,   191,    -1,   143,    -1,   195,   196,   147,    -1,
     465,   925,    88,    89,   928,   204,   205,   206,    -1,   147,
      -1,    -1,   936,    88,    89,   939,    -1,    -1,   942,    -1,
     219,    -1,    -1,   222,   948,    -1,    -1,    -1,   952,   953,
      -1,   496,   231,   171,    -1,    -1,    -1,   123,   962,    -1,
     964,   127,    -1,    -1,   182,    -1,     3,   246,   123,    -1,
     249,     3,   127,     3,    -1,   979,    -1,   256,    -1,    -1,
     135,   147,    -1,   138,    -1,    -1,    -1,    -1,   143,    -1,
      -1,    -1,   147,    -1,    -1,   540,    -1,   458,    -1,    -1,
     545,    -1,    -1,    40,    -1,    -1,    -1,    -1,    40,   227,
      40,    48,   939,    43,    -1,  1019,    48,    -1,    -1,  1023,
    1024,   948,    -1,  1027,    -1,    -1,    58,    -1,   246,    -1,
      -1,   576,    -1,    -1,    -1,   962,   581,    -1,   583,   151,
     152,    -1,    -1,    -1,    -1,  1049,   264,   592,    -1,   161,
     162,    88,    89,    -1,   599,    -1,    88,    89,    88,    89,
      -1,    -1,  1066,    -1,    -1,  1069,  1070,    -1,    -1,   348,
     615,    -1,    -1,    -1,    -1,   620,  1080,     3,    -1,   624,
      -1,   626,    -1,   628,    -1,    -1,   123,    -1,    -1,    -1,
     127,   123,    -1,   123,    -1,   127,    -1,   127,    -1,    -1,
     318,    -1,   563,  1107,    -1,   135,  1110,    -1,   138,    -1,
     147,   572,    -1,   143,    40,   147,    -1,   147,    -1,    -1,
      -1,    -1,    48,  1127,    -1,    -1,  1130,    -1,     3,   347,
     149,    -1,    58,   584,    -1,    -1,    -1,   588,   356,   590,
      -1,    -1,    -1,    -1,   362,   596,   597,   166,    -1,  1153,
      -1,  1155,  1156,   265,   266,    -1,    -1,   269,    -1,    -1,
    1164,    -1,    88,    89,    -1,    40,    -1,   385,   619,     3,
     621,    -1,    -1,    48,    49,    50,    51,    -1,    -1,   640,
     631,    -1,    -1,  1187,    -1,  1189,    -1,    -1,    -1,  1193,
     651,    -1,    -1,    -1,    -1,    -1,    -1,   123,   659,  1203,
    1204,   127,    -1,    -1,    -1,    -1,    40,    -1,    -1,     3,
       4,  1215,     6,    88,    89,    -1,    -1,   678,    -1,  1223,
      -1,   147,   683,    -1,    -1,   337,   338,    -1,    -1,  1233,
     448,    -1,    -1,  1237,   779,   347,     3,  1164,    -1,   457,
      -1,   459,    -1,    -1,    -1,    -1,    40,   465,   123,    43,
      -1,    45,   127,    -1,    88,    89,    -1,  1261,  1262,  1263,
     135,    -1,   807,   138,  1268,   284,  1193,    -1,   143,   487,
     488,    -1,   147,    40,    -1,   294,   295,   296,   297,   298,
     299,  1285,     3,    -1,    -1,  1289,    -1,   151,   152,   123,
      -1,    -1,   837,   127,    88,    89,    -1,    -1,   162,    -1,
      -1,   762,    -1,    -1,    -1,    -1,  1233,    -1,    -1,   143,
    1237,   590,    -1,   147,   333,    -1,   335,    -1,   597,    40,
      -1,    88,    89,    -1,    -1,    -1,    -1,    48,   122,   123,
      -1,    -1,    -1,   127,  1261,  1262,  1263,    -1,   617,    -1,
     619,   135,    -1,    -1,   138,   796,   564,    -1,    -1,   143,
      -1,    -1,    -1,   147,   572,   806,   123,    -1,  1285,    -1,
     127,    -1,   474,   475,   476,    -1,    -1,    88,    89,   830,
      -1,   483,   484,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     147,    -1,    -1,   247,   248,    -1,    -1,    -1,   252,   607,
      -1,   936,    -1,     3,   939,    -1,    -1,    -1,    -1,     3,
      -1,    -1,   123,   948,    -1,    -1,   127,    -1,    -1,    -1,
      -1,    -1,   630,   692,   875,    -1,    -1,   962,    -1,    -1,
     638,    -1,   640,    -1,    -1,    -1,   147,   888,    -1,   541,
      40,    -1,    -1,    -1,    -1,    -1,    40,    -1,    48,    49,
      50,    51,    -1,    -1,    48,    49,    50,    51,    58,    -1,
      -1,    -1,   564,    -1,   473,   319,    -1,    -1,    -1,    -1,
     572,   325,    -1,   914,    -1,   683,   917,   918,    -1,    -1,
      -1,    -1,   336,   337,   338,    -1,    -1,    -1,    88,    89,
      -1,    -1,    -1,   347,    88,    89,    -1,     3,    -1,   508,
     509,   510,   511,   512,   513,   514,   515,   516,   517,   518,
     519,   520,   521,   522,   523,   524,   525,   526,   527,   528,
     529,   530,    -1,   123,    -1,    -1,     3,   127,   111,   123,
      -1,    -1,    -1,   127,    40,   135,   805,   546,   138,    -1,
      -1,   135,    48,   143,   138,    -1,    -1,   147,    -1,   143,
      -1,     3,    -1,   147,   762,    -1,   139,   140,   141,   142,
     143,   144,   145,    40,    -1,    -1,    -1,   576,     3,    -1,
      -1,    -1,    49,    50,    51,    -1,  1027,   679,    -1,    -1,
     682,    58,    88,    89,    -1,    -1,    -1,    -1,    40,    -1,
      -1,    43,    -1,    -1,    -1,   449,   450,    -1,    -1,   453,
     454,   455,    -1,   457,    -1,    40,    -1,    -1,    -1,  1050,
      -1,    88,    89,    48,    -1,    -1,    -1,   123,    -1,    -1,
    1155,   127,   830,    58,    -1,    -1,    -1,  1068,    -1,  1164,
      -1,     3,    -1,    -1,    -1,    -1,    88,    89,    -1,    -1,
      -1,   147,    -1,    -1,    -1,    -1,   123,    -1,     3,   918,
     127,    -1,    -1,    88,    89,    -1,     3,    -1,  1193,    -1,
      -1,   138,    -1,   932,   933,   934,   143,    -1,    40,    -1,
     147,   123,    -1,    -1,   882,   127,   685,   686,   687,   688,
     689,    -1,   691,   135,    -1,    40,   138,   541,   123,    -1,
      -1,   143,   127,    40,    -1,   147,    43,    -1,  1233,    -1,
     135,   555,  1237,   138,    -1,   559,    -1,    -1,   143,    -1,
     564,   565,   147,   567,    -1,    -1,    88,    89,   572,     3,
      -1,     3,    -1,    -1,    -1,    -1,  1261,  1262,  1263,    -1,
      -1,    -1,    -1,    88,    89,    -1,    -1,    -1,    -1,    -1,
      -1,    88,    89,    -1,    -1,    -1,    -1,    -1,   956,    -1,
    1285,   123,    -1,    -1,    -1,   127,    40,    -1,    40,    -1,
      -1,     3,    -1,   135,    48,    -1,   138,    -1,   123,    -1,
      -1,   143,   127,    -1,    -1,   147,   123,    -1,   632,    -1,
     127,    -1,   636,   637,   638,   639,   640,    -1,   135,    -1,
      -1,   138,   147,    -1,    -1,    -1,   143,    -1,    40,    -1,
     147,    -1,    -1,    -1,    88,    89,    88,    89,    -1,    -1,
      -1,    40,    -1,    -1,    -1,    -1,  1024,    -1,    -1,  1027,
      49,    50,    51,    -1,    -1,    54,    -1,    -1,    -1,   838,
      -1,  1100,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   123,
      -1,   123,    -1,   127,    -1,   127,    88,    89,    -1,    -1,
      79,    -1,    -1,   135,   956,   864,   138,    -1,    87,    88,
      89,   143,    91,   147,    -1,   147,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,     3,   886,   887,    -1,
     889,   123,    -1,    -1,    -1,   127,    -1,   896,    -1,    -1,
     119,    -1,   746,   135,    -1,    -1,   138,    -1,    -1,  1168,
      -1,   143,   756,    -1,   758,   147,   135,    -1,   762,   138,
     764,   765,    -1,    40,    -1,    -1,    -1,    -1,     1,    -1,
       3,    48,  1024,     6,     7,    -1,    -1,   936,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      -1,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    -1,    -1,
      -1,    88,    89,    -1,    -1,    -1,    49,    50,    51,    52,
      53,    -1,    55,    56,    -1,    58,    -1,    -1,    -1,   833,
      -1,   835,  1190,   111,    -1,  1193,    69,    70,    71,    -1,
     118,    -1,    -1,    -1,  1096,  1203,   123,    -1,    -1,    -1,
     127,    -1,    85,    -1,    87,    88,    89,    -1,    91,    -1,
      -1,   139,   140,   141,   142,   143,   144,   145,    -1,    -1,
     147,    -1,   105,   106,  1033,  1034,    -1,    -1,   882,   112,
     113,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     123,    -1,    -1,    -1,   127,    -1,    -1,    -1,    -1,    -1,
      -1,   905,   906,    -1,    -1,   138,    -1,    -1,   141,   142,
     143,    -1,    -1,    -1,   147,   148,    -1,     1,    -1,     3,
      -1,    -1,     6,     7,    -1,    -1,    -1,    11,    12,    13,
      14,    15,    16,    17,    18,    19,    20,    21,    22,    -1,
      24,    25,    26,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    -1,    49,    50,
      51,    45,    -1,    -1,    -1,    49,    50,    51,    52,    53,
      -1,    55,    56,    -1,    -1,    -1,    49,    50,    51,    -1,
      -1,    -1,    -1,    -1,    -1,    69,    70,    71,    79,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    87,    88,    89,    -1,
      91,    85,    -1,    87,    88,    89,    79,    91,    -1,    -1,
      -1,    -1,    -1,    -1,    87,    88,    89,    -1,    -1,    -1,
    1024,   105,   106,  1027,    -1,    -1,    -1,    -1,   112,   113,
      -1,    -1,    -1,  1192,    -1,    -1,    -1,    -1,    -1,   123,
      -1,    -1,    -1,   127,   135,    -1,    -1,   138,    -1,    -1,
      -1,    -1,    -1,    -1,   138,    -1,    -1,   141,   142,   143,
      -1,    -1,   135,   147,   148,   138,    -1,    -1,    -1,     1,
      -1,     3,    -1,    -1,     6,     7,    -1,    -1,    -1,    11,
      12,    13,    14,    15,    16,    17,    18,    19,    20,    21,
      22,  1250,    24,    25,    26,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    49,    50,    51,
      52,    53,    -1,    55,    56,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,     6,    -1,    -1,    -1,    69,    70,    71,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      -1,    -1,    -1,    85,    -1,    87,    88,    89,    -1,    91,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,     3,    -1,   105,   106,    -1,    -1,    -1,    -1,    -1,
     112,   113,    -1,    -1,    -1,    -1,     3,    -1,    -1,     6,
      -1,   123,    -1,    -1,    -1,   127,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,   138,    -1,    40,   141,
     142,   143,     1,    -1,     3,   147,   148,     6,     7,    -1,
      -1,    -1,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    -1,    24,    25,    26,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    -1,    -1,    -1,    -1,    88,    89,    -1,    -1,
      49,    50,    51,    52,    53,    -1,    55,    56,    -1,    -1,
      -1,    88,    89,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      69,    70,    71,    -1,    -1,    -1,    -1,    -1,   105,   106,
      -1,   123,    -1,    -1,    -1,   127,    85,    -1,    87,    88,
      89,    -1,    91,   135,    -1,    -1,   138,    -1,    -1,    -1,
      -1,   143,    -1,    -1,    -1,   147,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   112,   113,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   123,    -1,    -1,    -1,   127,     1,
      -1,     3,     4,    -1,    -1,    -1,     8,     9,    10,   138,
      -1,    -1,   141,   142,   143,    -1,    -1,    -1,   147,   148,
      -1,    23,    24,    25,    26,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    -1,    -1,
      -1,    43,    44,    -1,    46,    -1,    -1,    49,    50,    51,
      52,    53,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      62,    63,    64,    65,    66,    67,    68,    69,    70,    71,
      72,    73,    74,    -1,    76,    77,    78,    -1,    80,    81,
      82,    83,    84,    85,    86,    -1,    88,    89,    -1,    -1,
      92,    -1,    -1,    -1,    96,    97,    98,    99,   100,   101,
     102,    24,    25,    26,    27,    28,    29,    30,    31,    -1,
      33,    -1,    35,    36,    37,    38,    39,    -1,    -1,   121,
      -1,   123,    -1,    -1,   126,   127,   128,    -1,    -1,    -1,
     132,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     3,    -1,
      -1,     6,     7,    -1,    -1,   147,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    -1,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    -1,    -1,    -1,    -1,
      45,    -1,    -1,    -1,    49,    50,    51,    52,    53,    -1,
      55,    56,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    69,    70,    71,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      85,    -1,    87,    88,    89,    -1,    91,    -1,    -1,    -1,
      -1,   107,   108,    -1,    -1,   111,    -1,    -1,   114,   115,
     105,   106,   118,    -1,    -1,    -1,    -1,   112,   113,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   123,    -1,
      -1,    -1,   127,   139,   140,   141,   142,   143,   144,   145,
      -1,    -1,    -1,   138,    -1,    -1,   141,   142,   143,    -1,
      -1,     3,   147,   148,     6,     7,    -1,    -1,    -1,    11,
      12,    13,    14,    15,    16,    17,    18,    19,    20,    21,
      22,    -1,    24,    25,    26,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    48,    49,    50,    51,
      52,    53,    -1,    55,    56,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    69,    70,    71,
     107,   108,   109,   110,   111,    -1,    -1,   114,   115,   116,
     117,   118,    -1,    85,    86,    87,    88,    89,    -1,    91,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   134,   135,   136,
     137,   138,   139,   140,   141,   142,   143,   144,   145,    -1,
     112,   113,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   123,    -1,    -1,    -1,   127,    -1,    -1,    -1,    -1,
     132,    -1,    -1,    -1,    -1,    -1,   138,    -1,    -1,   141,
     142,   143,    -1,    -1,     3,   147,   148,     6,     7,    -1,
      -1,    -1,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    -1,    24,    25,    26,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      49,    50,    51,    52,    53,    -1,    55,    56,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      69,    70,    71,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    85,    -1,    87,    88,
      89,    -1,    91,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   105,   106,    -1,    -1,
      -1,    -1,    -1,   112,   113,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   123,    -1,    -1,    -1,   127,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   138,
      -1,    -1,   141,   142,   143,    -1,    -1,     3,   147,   148,
       6,     7,    -1,    43,    -1,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    -1,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    -1,    -1,    -1,    -1,
      -1,    -1,    48,    49,    50,    51,    52,    53,    -1,    55,
      56,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    69,    70,    71,    -1,   107,   108,   109,
     110,   111,    -1,    -1,   114,   115,   116,   117,   118,    85,
     120,    87,    88,    89,    -1,    91,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   134,   135,   136,   137,   138,   139,
     140,   141,   142,   143,   144,   145,   112,   113,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   123,    -1,    -1,
      -1,   127,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   138,    -1,    -1,   141,   142,   143,    -1,    -1,
       3,   147,   148,     6,     7,    -1,    -1,    -1,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      -1,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    41,    -1,
      -1,    -1,    -1,    -1,    -1,    48,    49,    50,    51,    52,
      53,    -1,    55,    56,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    69,    70,    71,    -1,
     107,   108,   109,   110,   111,    -1,    -1,   114,   115,   116,
     117,   118,    85,   120,    87,    88,    89,    -1,    91,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   134,   135,   136,
     137,   138,   139,   140,   141,   142,   143,   144,   145,   112,
     113,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     123,    -1,    -1,    -1,   127,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   138,    -1,    -1,   141,   142,
     143,    -1,    -1,     3,   147,   148,     6,     7,    -1,    -1,
      -1,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    -1,    24,    25,    26,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    75,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    49,
      50,    51,    52,    53,    -1,    55,    56,    -1,    -1,    59,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    69,
      70,    71,    -1,   107,   108,   109,   110,   111,    -1,    -1,
     114,   115,   116,   117,   118,    85,   120,    87,    88,    89,
      -1,    91,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     134,   135,   136,   137,   138,   139,   140,   141,   142,   143,
     144,   145,   112,   113,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   123,    -1,    -1,    -1,   127,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   138,    -1,
      -1,   141,   142,   143,    -1,    -1,     3,   147,   148,     6,
       7,    -1,    -1,    -1,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,    -1,    24,    25,    26,
      27,    28,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    40,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    49,    50,    51,    52,    53,    -1,    55,    56,
      -1,    -1,    59,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    69,    70,    71,   107,   108,   109,   110,   111,
      -1,    -1,   114,   115,   116,   117,   118,    -1,    85,    -1,
      87,    88,    89,    -1,    91,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   135,   136,   137,   138,   139,   140,   141,
     142,   143,   144,   145,    -1,   112,   113,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   123,    -1,    -1,    -1,
     127,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   138,    -1,    -1,   141,   142,   143,    -1,    -1,     3,
     147,   148,     6,     7,    -1,    -1,    -1,    11,    12,    13,
      14,    15,    16,    17,    18,    19,    20,    21,    22,    -1,
      24,    25,    26,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    49,    50,    51,    52,    53,
      -1,    55,    56,    -1,    -1,    59,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    69,    70,    71,   107,   108,
      -1,   110,   111,    -1,    -1,   114,   115,   116,   117,   118,
      -1,    85,    -1,    87,    88,    89,    -1,    91,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   136,   137,   138,
     139,   140,   141,   142,   143,   144,   145,    -1,   112,   113,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   123,
      -1,    -1,    -1,   127,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   138,    -1,    -1,   141,   142,   143,
      -1,    -1,     3,   147,   148,     6,     7,    -1,    -1,    -1,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    -1,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    48,    49,    50,
      51,    52,    53,    -1,    55,    56,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    69,    70,
      71,   107,   108,    -1,   110,   111,    -1,    -1,   114,   115,
     116,   117,   118,    -1,    85,    -1,    87,    88,    89,    -1,
      91,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   137,   138,   139,   140,   141,   142,   143,   144,   145,
      -1,   112,   113,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   123,    -1,    -1,    -1,   127,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   138,    -1,    -1,
     141,   142,   143,    -1,    -1,     3,   147,   148,     6,     7,
      -1,    -1,    -1,    11,    12,    13,    14,    15,    16,    17,
      18,    19,    20,    21,    22,    -1,    24,    25,    26,    27,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      48,    49,    50,    51,    52,    53,    -1,    55,    56,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    69,    70,    71,   107,   108,    -1,   110,   111,    -1,
      -1,   114,   115,   116,   117,   118,    -1,    85,    -1,    87,
      88,    89,    -1,    91,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   138,   139,   140,   141,   142,
     143,   144,   145,    -1,   112,   113,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   123,    -1,    -1,    -1,   127,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     138,    -1,    -1,   141,   142,   143,    -1,    -1,     3,   147,
     148,     6,     7,    -1,    -1,    -1,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    -1,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    48,    49,    50,    51,    52,    53,    -1,
      55,    56,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    69,    70,    71,   107,   108,    -1,
      -1,   111,    -1,    -1,   114,   115,   116,   117,   118,    -1,
      85,    -1,    87,    88,    89,    -1,    91,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   139,
     140,   141,   142,   143,   144,   145,    -1,   112,   113,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   123,    -1,
      -1,    -1,   127,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   138,    -1,    -1,   141,   142,   143,    -1,
      -1,     3,   147,   148,     6,     7,    -1,    -1,    -1,    11,
      12,    13,    14,    15,    16,    17,    18,    19,    20,    21,
      22,    -1,    24,    25,    26,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    48,    49,    50,    51,
      52,    53,    -1,    55,    56,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    69,    70,    71,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    85,    -1,    87,    88,    89,    -1,    91,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     112,   113,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   123,    -1,    -1,    -1,   127,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   138,    -1,    -1,   141,
     142,   143,    -1,    -1,     3,   147,   148,     6,     7,    -1,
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
      -1,    -1,    -1,   112,   113,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   123,    -1,    -1,    -1,   127,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   138,
      -1,    -1,   141,   142,   143,    -1,    -1,     3,   147,   148,
       6,     7,    -1,    -1,    -1,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    -1,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    48,    49,    50,    51,    52,    53,    -1,    55,
      56,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    69,    70,    71,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    85,
      -1,    87,    88,    89,    -1,    91,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   112,   113,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   123,    -1,    -1,
      -1,   127,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   138,    -1,    -1,   141,   142,   143,    -1,    -1,
       3,   147,   148,     6,     7,    -1,    -1,    -1,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      -1,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    48,    49,    50,    51,    52,
      53,    -1,    55,    56,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    69,    70,    71,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    85,    -1,    87,    88,    89,    -1,    91,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   112,
     113,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     123,    -1,    -1,    -1,   127,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   138,    -1,    -1,   141,   142,
     143,    -1,    -1,     3,   147,   148,     6,     7,    -1,    -1,
      -1,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    -1,    24,    25,    26,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    48,    49,
      50,    51,    52,    53,    -1,    55,    56,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    69,
      70,    71,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    85,    -1,    87,    88,    89,
      -1,    91,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   112,   113,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   123,    -1,    -1,    -1,   127,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   138,    -1,
      -1,   141,   142,   143,    -1,    -1,     3,   147,   148,     6,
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
      -1,    -1,    -1,    -1,    -1,   112,   113,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   123,    -1,    -1,    -1,
     127,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   138,    -1,    -1,   141,   142,   143,    -1,    -1,     3,
     147,   148,     6,     7,    -1,    -1,    -1,    11,    12,    13,
      14,    15,    16,    17,    18,    19,    20,    21,    22,    -1,
      24,    25,    26,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    48,    49,    50,    51,    52,    53,
      -1,    55,    56,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    69,    70,    71,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    85,    -1,    87,    88,    89,    -1,    91,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   112,   113,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   123,
      -1,    -1,    -1,   127,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   138,    -1,    -1,   141,   142,   143,
      -1,    -1,     3,   147,   148,     6,     7,    -1,    -1,    -1,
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
      -1,   112,   113,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   123,    -1,    -1,    -1,   127,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   138,    -1,    -1,
     141,   142,   143,    -1,    -1,     3,   147,   148,     6,     7,
      -1,    -1,    -1,    11,    12,    13,    14,    15,    16,    17,
      18,    19,    20,    21,    22,    -1,    24,    25,    26,    27,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      48,    49,    50,    51,    52,    53,    -1,    55,    56,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    69,    70,    71,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    85,    -1,    87,
      88,    89,    -1,    91,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   112,   113,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   123,    -1,    -1,    -1,   127,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     138,    -1,    -1,   141,   142,   143,    -1,    -1,     3,   147,
     148,     6,     7,    -1,    -1,    -1,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    -1,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    48,    49,    50,    51,    52,    53,    -1,
      55,    56,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    69,    70,    71,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      85,    -1,    87,    88,    89,    -1,    91,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   112,   113,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   123,    -1,
      -1,    -1,   127,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   138,    -1,    -1,   141,   142,   143,    -1,
      -1,     3,   147,   148,     6,     7,    -1,    -1,    -1,    11,
      12,    13,    14,    15,    16,    17,    18,    19,    20,    21,
      22,    -1,    24,    25,    26,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    48,    49,    50,    51,
      52,    53,    -1,    55,    56,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    69,    70,    71,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    85,    -1,    87,    88,    89,    -1,    91,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     112,   113,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   123,    -1,    -1,    -1,   127,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   138,    -1,    -1,   141,
     142,   143,    -1,    -1,     3,   147,   148,     6,     7,    -1,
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
      -1,    -1,    -1,   112,   113,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   123,    -1,    -1,    -1,   127,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   138,
      -1,    -1,   141,   142,   143,    -1,    -1,     3,   147,   148,
       6,     7,    -1,    -1,    -1,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    -1,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    48,    49,    50,    51,    52,    53,    -1,    55,
      56,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    69,    70,    71,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    85,
      -1,    87,    88,    89,    -1,    91,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   112,   113,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   123,    -1,    -1,
      -1,   127,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   138,    -1,    -1,   141,   142,   143,    -1,    -1,
       3,   147,   148,     6,     7,    -1,    -1,    -1,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      -1,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    48,    49,    50,    51,    52,
      53,    -1,    55,    56,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    69,    70,    71,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    85,    -1,    87,    88,    89,    -1,    91,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   112,
     113,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     123,    -1,    -1,    -1,   127,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   138,    -1,    -1,   141,   142,
     143,    -1,    -1,     3,   147,   148,     6,     7,    -1,    -1,
      -1,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    -1,    24,    25,    26,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    48,    49,
      50,    51,    52,    53,    -1,    55,    56,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    69,
      70,    71,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    85,    -1,    87,    88,    89,
      -1,    91,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   112,   113,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   123,    -1,    -1,    -1,   127,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   138,    -1,
      -1,   141,   142,   143,    -1,    -1,     3,   147,   148,     6,
       7,    -1,    -1,    -1,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,    -1,    24,    25,    26,
      27,    28,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    40,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    49,    50,    51,    52,    53,    -1,    55,    56,
      -1,    -1,    59,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    69,    70,    71,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    85,    -1,
      87,    88,    89,    -1,    91,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   112,   113,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   123,    -1,    -1,    -1,
     127,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   138,    -1,    -1,   141,   142,   143,    -1,    -1,     3,
     147,   148,     6,     7,    -1,    -1,    -1,    11,    12,    13,
      14,    15,    16,    17,    18,    19,    20,    21,    22,    -1,
      24,    25,    26,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    48,    49,    50,    51,    52,    53,
      -1,    55,    56,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    69,    70,    71,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    85,    -1,    87,    88,    89,    -1,    91,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   112,   113,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   123,
      -1,    -1,    -1,   127,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   138,    -1,    -1,   141,   142,   143,
      -1,    -1,     3,   147,   148,     6,     7,    -1,    -1,    -1,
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
      -1,   112,   113,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   123,    -1,    -1,    -1,   127,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   138,    -1,    -1,
     141,   142,   143,    -1,    -1,     3,   147,   148,     6,     7,
      -1,    -1,    -1,    11,    12,    13,    14,    15,    16,    17,
      18,    19,    20,    21,    22,    -1,    24,    25,    26,    27,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    49,    50,    51,    52,    53,    -1,    55,    56,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    69,    70,    71,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    85,    -1,    87,
      88,    89,    -1,    91,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   112,   113,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   123,    -1,    -1,    -1,   127,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     138,    -1,    -1,   141,   142,   143,    -1,    -1,     3,   147,
     148,     6,     7,    -1,    -1,    -1,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    -1,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    48,    49,    50,    51,    52,    53,    -1,
      55,    56,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    69,    70,    71,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      85,    -1,    87,    88,    89,    -1,    91,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   112,   113,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   123,    -1,
      -1,    -1,   127,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   141,   142,    -1,    -1,
      -1,     3,   147,   148,     6,     7,    -1,    -1,    -1,    11,
      12,    13,    14,    15,    16,    17,    18,    19,    20,    21,
      22,    -1,    24,    25,    26,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    49,    50,    51,
      52,    53,    -1,    55,    56,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,     3,    -1,    -1,    -1,    -1,    69,    70,    71,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    85,    -1,    87,    88,    89,    -1,    91,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    40,
      -1,    -1,    -1,    -1,    -1,     3,    -1,    48,    -1,    -1,
     112,   113,    -1,    -1,    -1,    -1,    -1,    58,    -1,    -1,
      -1,   123,    -1,    -1,    -1,   127,    24,    25,    26,    27,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    -1,    -1,   147,   148,    88,    89,    -1,
      48,    49,    50,    51,    52,    53,    -1,    -1,    -1,    -1,
      58,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    69,    70,    71,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   123,    -1,    -1,    -1,   127,    85,    86,    -1,
      88,    89,    -1,    -1,   135,    -1,    -1,   138,    -1,    -1,
      -1,    -1,   143,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   123,     3,    -1,    -1,   127,
      -1,    -1,    -1,    -1,   132,    -1,    -1,   135,    -1,    -1,
     138,    -1,    -1,    -1,    -1,   143,    -1,    24,    25,    26,
      27,    28,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    40,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    48,    49,    50,    51,    52,    53,    -1,    -1,    -1,
      -1,    58,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    69,    70,    71,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    85,    86,
      -1,    88,    89,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   123,     3,    -1,    -1,
     127,    -1,    -1,    -1,    -1,   132,    -1,    -1,   135,    -1,
      -1,   138,    -1,    -1,    -1,    -1,   143,    -1,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    48,    49,    50,    51,    52,    53,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    69,    70,    71,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    85,
      86,    -1,    88,    89,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,     0,     1,   123,     3,     4,
      -1,   127,    -1,     8,     9,    10,   132,    -1,    -1,   135,
      -1,    -1,   138,    -1,    -1,    -1,    -1,   143,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    -1,    -1,    -1,    43,    44,
      -1,    -1,    -1,    -1,    49,    50,    51,    52,    53,    -1,
      -1,    -1,    57,    -1,    -1,    -1,    -1,    62,    63,    64,
      65,    66,    67,    68,    69,    70,    71,    -1,    -1,    -1,
      -1,    76,    77,    78,    -1,    80,    81,    82,    83,    84,
      85,    86,    -1,    88,    89,    -1,    -1,    92,    93,    94,
      95,    96,    97,    98,    99,   100,   101,   102,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   121,     1,   123,     3,
       4,   126,   127,    -1,     8,     9,    10,   132,   133,    -1,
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
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   121,     1,   123,
       3,     4,   126,   127,    -1,     8,     9,    10,   132,   133,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      23,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    -1,    -1,    -1,
      43,    44,    -1,    46,    -1,    -1,    49,    50,    51,    52,
      53,    -1,    -1,    -1,    57,    -1,    -1,    -1,    -1,    62,
      63,    64,    65,    66,    67,    68,    69,    70,    71,    -1,
      -1,    -1,    -1,    76,    77,    78,    -1,    80,    81,    82,
      83,    84,    85,    86,    -1,    88,    89,    -1,    -1,    92,
      93,    94,    95,    96,    97,    98,    99,   100,   101,   102,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   121,     1,
     123,     3,     4,   126,   127,    -1,     8,     9,    10,   132,
     133,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    23,    24,    25,    26,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    -1,    -1,
      -1,    43,    44,    -1,    46,    -1,    -1,    49,    50,    51,
      52,    53,    -1,    -1,    -1,    57,    -1,    -1,    -1,    -1,
      62,    63,    64,    65,    66,    67,    68,    69,    70,    71,
      -1,    -1,    -1,    -1,    76,    77,    78,    -1,    80,    81,
      82,    83,    84,    85,    86,    -1,    88,    89,    -1,    -1,
      92,    93,    94,    95,    96,    97,    98,    99,   100,   101,
     102,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   121,
       1,   123,     3,     4,   126,   127,    -1,     8,     9,    10,
     132,   133,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    23,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    -1,
      -1,    -1,    43,    44,    -1,    -1,    -1,    -1,    49,    50,
      51,    52,    53,    -1,    -1,    -1,    57,    -1,    -1,    -1,
      61,    62,    63,    64,    65,    66,    67,    68,    69,    70,
      71,    -1,    -1,    -1,    -1,    76,    77,    78,    -1,    80,
      81,    82,    83,    84,    85,    86,    -1,    88,    89,    -1,
      -1,    92,    93,    94,    95,    96,    97,    98,    99,   100,
     101,   102,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
       1,    -1,     3,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     121,    -1,   123,    -1,    -1,   126,   127,    -1,    -1,    -1,
      -1,   132,   133,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    48,    49,    50,
      51,    52,    53,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    69,    70,
      71,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    85,    86,    -1,    88,    89,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     1,
      -1,     3,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   123,    -1,    -1,    -1,   127,    -1,    -1,    -1,
      -1,   132,    24,    25,    26,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    48,    49,    50,    51,
      52,    53,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    69,    70,    71,
       3,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    85,    86,    -1,    88,    89,    -1,    -1,
      -1,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    48,    49,    50,    51,    52,
      53,   123,    -1,    -1,    -1,   127,    -1,    -1,    -1,    -1,
     132,    -1,    -1,    -1,    -1,    -1,    69,    70,    71,     3,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    13,
      -1,    -1,    85,    86,    -1,    88,    89,    -1,    -1,    -1,
      24,    25,    26,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    48,    49,    50,    51,    52,    53,
     123,    -1,    -1,    -1,   127,    -1,    -1,    -1,    -1,   132,
     133,    -1,    -1,    -1,    -1,    69,    70,    71,     3,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    85,    86,    -1,    88,    89,    -1,    -1,    -1,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    48,    49,    50,    51,    52,    53,   123,
      -1,    -1,    -1,   127,    -1,    -1,    -1,    -1,   132,    -1,
      -1,    -1,    -1,    -1,    69,    70,    71,     3,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      85,    86,    -1,    88,    89,    -1,    -1,    -1,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    -1,     4,    -1,    -1,    -1,     8,
       9,    10,    48,    49,    50,    51,    52,    53,   123,    -1,
      -1,   126,   127,    -1,    23,    -1,    -1,   132,    -1,    -1,
      -1,    -1,    -1,    69,    70,    71,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    43,    44,    -1,    46,    -1,    85,
      86,    -1,    88,    89,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    62,    63,    64,    65,    66,    67,    68,
      -1,    -1,    -1,    72,    73,    74,    -1,    76,    77,    78,
      -1,    80,    81,    82,    83,    84,    -1,   123,    -1,    -1,
      -1,   127,    -1,    92,    -1,    -1,   132,    96,    97,    98,
      99,   100,   101,   102,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,     1,    -1,     3,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   121,    -1,    -1,    -1,    -1,   126,    -1,    -1,
      -1,    -1,    -1,   132,    24,    25,    26,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    49,
      50,    51,    52,    53,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    69,
      70,    71,     3,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    85,    -1,    -1,    88,    89,
      -1,    -1,    -1,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    49,    50,
      51,    52,    53,   123,    -1,    -1,    -1,   127,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    69,    70,
      71,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    85,    86,    -1,    88,    89,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
       3,    -1,   123,     6,     7,    -1,   127,   128,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      -1,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    48,    49,    50,    51,    52,
      53,    -1,    55,    56,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    69,    70,    71,     3,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    85,    -1,    87,    88,    89,    -1,    -1,    -1,
      24,    25,    26,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    -1,    -1,    -1,   112,
     113,    -1,    -1,    -1,    48,    49,    50,    51,    52,    53,
     123,    -1,    -1,    -1,   127,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    69,    70,    71,     3,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    85,    86,    -1,    88,    89,    -1,    -1,    -1,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    49,    50,    51,    52,    53,   123,
      -1,    -1,    -1,   127,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    69,    70,    71,     3,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      85,    86,    -1,    88,    89,    -1,    -1,    -1,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    49,    50,    51,    52,    53,   123,    -1,
      -1,    -1,   127,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    69,    70,    71,     3,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    85,
      -1,    -1,    88,    89,    -1,    -1,    -1,    24,    25,    26,
      27,    28,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    49,    50,    51,    52,    53,   123,    -1,    -1,
      -1,   127,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    69,    70,    71,     3,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    85,    86,
      -1,    88,    89,    -1,    -1,    -1,    24,    25,    26,    27,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    49,    50,    51,    52,    53,   123,    -1,    -1,    -1,
     127,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    69,    70,    71,     3,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    85,    86,    -1,
      88,    89,    -1,    -1,    -1,    24,    25,    26,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      49,    50,    51,    52,    53,   123,    -1,    -1,    -1,   127,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      69,    70,    71,     3,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    85,    -1,    -1,    88,
      89,    -1,    -1,    -1,    24,    25,    26,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    49,
      -1,    -1,    52,    53,   123,    -1,    -1,    -1,   127,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    69,
      70,    71,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,     3,    -1,    85,    -1,    -1,    88,    89,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   103,    24,    25,    26,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      -1,    -1,    -1,   123,    -1,    -1,    -1,   127,    -1,    49,
      -1,    -1,    52,    53,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    69,
      70,    71,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,     3,    -1,    85,    -1,    -1,    88,    89,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   103,    24,    25,    26,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      -1,    -1,    -1,   123,    -1,    -1,    -1,   127,    -1,    49,
      -1,    -1,    52,    53,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    69,
      70,    71,     3,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    85,    -1,    -1,    88,    89,
      -1,    -1,    -1,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,     4,
      -1,    -1,    -1,     8,     9,    10,    -1,    -1,    -1,    -1,
      -1,    52,    53,   123,    -1,    -1,    -1,   127,    23,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    69,    70,
      71,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    43,    44,
      -1,    46,    -1,    -1,    85,    -1,    -1,    88,    89,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    62,    63,    64,
      -1,    66,    67,    68,    -1,    -1,    -1,    72,    73,    74,
      -1,    76,    77,    78,    -1,    80,    81,    82,    83,    84,
      -1,    -1,   123,    -1,     4,    -1,   127,    92,     8,     9,
      10,    96,    97,    98,    99,   100,   101,   102,    -1,    -1,
      -1,    -1,    -1,    23,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   121,    -1,    -1,    -1,
      41,   126,    -1,    43,    44,    -1,    46,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    62,    63,    64,    -1,    66,    67,    68,    -1,
      -1,    -1,    72,    73,    74,    -1,    76,    77,    78,    41,
      80,    81,    82,    83,    84,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    92,    -1,    -1,    -1,    96,    97,    98,    99,
     100,   101,   102,   104,    -1,    -1,   107,   108,   109,   110,
     111,    -1,    -1,   114,   115,   116,   117,   118,    41,   120,
      -1,   121,    -1,    -1,    -1,    -1,   126,    -1,    -1,    -1,
      -1,    -1,    -1,   134,   135,   136,   137,   138,   139,   140,
     141,   142,   143,   144,   145,   107,   108,   109,   110,   111,
      -1,    -1,   114,   115,   116,   117,   118,    41,   120,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   134,   135,   136,   137,   138,   139,   140,   141,
     142,   143,   144,   145,   107,   108,   109,   110,   111,    -1,
      -1,   114,   115,   116,   117,   118,    41,   120,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   134,   135,   136,   137,   138,   139,   140,   141,   142,
     143,   144,   145,   107,   108,   109,   110,   111,    -1,    -1,
     114,   115,   116,   117,   118,    -1,   120,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     134,   135,   136,   137,   138,   139,   140,   141,   142,   143,
     144,   145,   107,   108,   109,   110,   111,    59,    -1,   114,
     115,   116,   117,   118,    -1,   120,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   134,
     135,   136,   137,   138,   139,   140,   141,   142,   143,   144,
     145,    -1,    -1,    -1,    -1,    -1,    59,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   107,   108,   109,   110,   111,
      -1,    -1,   114,   115,   116,   117,   118,    -1,   120,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   134,   135,   136,   137,   138,   139,   140,   141,
     142,   143,   144,   145,   107,   108,   109,   110,   111,    59,
      -1,   114,   115,   116,   117,   118,    -1,   120,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   134,   135,   136,   137,   138,   139,   140,   141,   142,
     143,   144,   145,    -1,    -1,    -1,    -1,    -1,    59,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   107,   108,   109,
     110,   111,    -1,    -1,   114,   115,   116,   117,   118,    -1,
     120,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   134,   135,   136,   137,   138,   139,
     140,   141,   142,   143,   144,   145,   107,   108,   109,   110,
     111,    -1,    -1,   114,   115,   116,   117,   118,    -1,   120,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   134,   135,   136,   137,   138,   139,   140,
     141,   142,   143,   144,   145
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int16 yystos[] =
{
       0,   129,   130,   131,   152,   153,     1,     3,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    48,    49,    50,    51,    52,    53,
      69,    70,    71,    85,    86,    88,    89,   123,   127,   132,
     207,   256,   257,   275,   276,   278,   279,   280,   284,   285,
     286,   324,   325,   341,   344,   346,     1,   257,     1,    40,
       0,     1,     4,     8,     9,    10,    23,    43,    44,    57,
      62,    63,    64,    65,    66,    67,    68,    76,    77,    78,
      80,    81,    82,    83,    84,    92,    93,    94,    95,    96,
      97,    98,    99,   100,   101,   102,   121,   126,   132,   133,
     154,   155,   156,   158,   159,   160,   161,   164,   165,   167,
     168,   169,   170,   171,   172,   175,   176,   177,   180,   182,
     187,   188,   189,   190,   192,   201,   209,   212,   213,   214,
     215,   216,   222,   223,   230,   233,   244,   245,   251,   252,
     253,    52,    70,    48,   314,   314,    40,    40,    54,    58,
     127,   135,   138,   143,   147,   261,   262,   264,   266,   267,
     268,   269,   270,   272,   344,   150,   103,   340,   256,   344,
       0,    86,   276,   279,   344,    48,   262,    83,   275,   285,
     344,   340,    86,   125,   150,   345,     0,   254,   255,   257,
     128,    40,     6,   126,   350,    40,   353,     1,   275,   277,
     278,   341,   344,   353,    40,   174,    40,    40,    40,    40,
      71,    93,   231,   232,   344,   346,    45,   341,   344,    40,
       4,    45,    40,     4,   350,    40,   186,   277,   184,   185,
     186,    40,    40,   350,    40,    32,    34,    49,   103,   200,
     207,   280,   284,   325,   344,   353,    40,   135,   138,   264,
     266,   269,   270,   344,    86,   194,   207,   275,   277,   325,
     344,    44,   253,   281,    40,   135,   138,   254,   267,   269,
     344,     7,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    40,    45,    55,    56,    87,    91,
     105,   106,   112,   113,   138,   141,   142,   143,   147,   148,
     277,   287,   288,   289,   290,   300,   301,   307,   310,   311,
     312,   313,   344,   350,   351,    59,   300,     3,    40,    48,
     147,   265,   268,   314,   344,    48,   265,   268,   314,   275,
     344,   261,    40,    58,    40,    58,    48,   135,   138,   143,
     265,   268,   314,   344,   265,   268,   261,   124,   126,   127,
     346,   347,   257,   258,   259,   260,   278,   300,   311,   344,
     262,   275,    86,   262,   346,   127,   347,    41,    42,   132,
     133,   288,   341,   342,   350,   200,   325,     6,    45,   342,
     354,   355,   342,     0,    43,    40,   264,   266,    54,    52,
      53,    70,   326,   327,   341,   341,   342,    13,   181,   254,
     254,   344,   344,    43,   128,    43,    48,    54,   150,   235,
      54,    45,   341,   183,   354,   254,    45,   263,   264,   266,
     272,    43,    42,   342,   343,   162,   163,   350,   254,   344,
     126,   227,   228,   229,   257,   324,   344,   344,   344,   135,
     138,   350,   135,   138,   269,   341,   344,   354,    40,    48,
      48,   342,    40,    48,   135,   138,   344,   124,   275,    40,
     193,   264,   291,   341,    86,    40,   264,    75,   315,   316,
     344,    86,   350,   282,   135,   138,   269,   344,   266,   344,
     266,    41,    41,   135,   138,   266,   344,   124,   300,   310,
      40,    48,   277,   310,    40,    40,    40,   308,   340,   300,
     300,   300,   300,   300,   300,    40,    45,    58,   107,   108,
     109,   110,   111,   114,   115,   116,   117,   118,   120,   134,
     135,   136,   137,   138,   139,   140,   141,   142,   143,   144,
     145,    40,    47,   119,    47,   119,     7,     6,     7,    59,
      40,   269,   344,   265,   344,    40,    58,   265,   254,    59,
     300,   254,    59,   300,   265,    48,   265,   268,   314,    48,
     265,   268,   314,   275,   124,    48,   135,   138,   265,   268,
     269,   271,   275,   341,   345,   104,    42,    48,   262,   345,
       0,   133,   254,    42,    41,   344,   344,   191,    54,    41,
      42,   261,    40,   287,   344,    41,    54,    42,   179,    42,
      41,    41,    43,    48,    43,   277,    43,   277,   153,   344,
     234,    41,    41,    41,   184,    40,   186,    41,    41,    42,
      45,    41,   135,   138,   103,   104,    42,   261,    40,    60,
     124,    41,   269,   344,    43,   254,    48,    48,   124,   138,
     275,   344,    79,    87,    88,    89,    91,   135,   138,   273,
     274,   275,   329,   333,   334,   335,    54,    75,   208,   275,
     254,   344,   335,   317,    45,    43,    89,   332,   264,     1,
     283,   300,   344,   124,    41,    41,   273,    41,   275,   124,
     264,   267,   269,   275,   344,    41,   104,   135,   138,   143,
     269,   103,    40,   254,    45,   309,    40,    48,   300,    48,
     300,   300,   300,   300,    48,   300,    48,   300,    48,   300,
      48,   300,   300,   300,    48,   300,    48,   300,    48,   300,
      48,   300,    48,   300,    48,   300,    48,   300,    48,   300,
      48,   300,    48,   300,    48,   300,    48,   300,     3,     3,
       3,     3,   254,   265,   344,    41,   124,   254,    59,   300,
      41,    59,    41,    59,   265,   265,    48,   135,   138,   265,
     268,   271,   275,   265,    48,    48,   265,   138,   138,   265,
     268,   269,   340,   260,   254,   254,     4,    45,   350,    40,
     153,   162,   312,   350,   356,   342,    43,   254,    43,    45,
       4,   173,   350,   342,   350,   356,    41,   257,   264,    45,
      43,   263,    46,    43,   153,   251,   184,    40,    46,   254,
     123,   127,   341,   348,    43,   354,   257,     4,    43,    45,
     122,   178,   350,   352,   227,    91,   331,   229,   254,   166,
     275,   264,   350,   124,    41,   138,    41,    40,    40,   329,
      89,    88,    40,   302,   303,   304,   305,   307,   344,   333,
     274,    91,    43,    45,   119,     1,    58,   202,   287,   279,
      43,    45,    41,    54,    75,   197,   261,    77,   318,   319,
     328,   219,   315,   335,    41,   275,    41,    41,    41,   344,
     264,   267,   124,   300,    48,   300,    41,    41,   275,    41,
     135,   138,    48,   300,   341,    41,    75,    41,    41,   265,
      41,    59,   334,   273,   265,    48,    48,   265,   265,   265,
     265,   138,   254,    46,    54,    41,   157,    54,    42,   179,
     178,   264,   335,    43,    46,   277,   341,    43,    54,   352,
     254,    41,   150,   125,   150,   349,   103,    41,    46,    40,
     104,   302,    92,   224,    41,   153,   335,    43,    40,   254,
     300,   306,   134,   135,   302,   198,   277,    43,   103,   203,
      43,   211,    40,    54,   119,   333,   335,   336,     1,   300,
       1,    42,    43,    45,   195,    42,    72,    73,    74,   320,
     323,     1,    43,    65,    72,    73,    74,   132,   158,   159,
     160,   161,   164,   165,   169,   172,   175,   177,   180,   182,
     187,   188,   189,   190,   216,   222,   223,   230,   236,   237,
     238,   239,   241,   242,   243,   244,   246,   247,   249,   251,
      45,    43,    45,   119,   124,    41,    41,   275,    41,    41,
     300,   300,   300,    41,    41,    41,    41,    41,   300,    41,
     265,   265,    41,   162,   356,   273,   236,   350,   356,    41,
     335,    43,   264,    43,   186,    41,   273,   127,   341,   341,
     127,   341,   258,     4,    45,   254,   325,   344,    44,    90,
     126,   192,   214,   216,   222,   223,   225,   226,   241,   243,
     251,    43,   273,    61,    43,   254,    41,    41,   304,   305,
     329,   330,   135,   138,   199,   268,   269,   331,   160,   292,
     293,   295,   296,   254,   287,   277,    54,    75,   337,    43,
     196,   319,   280,   322,   344,   321,    45,    75,    75,    75,
     238,    46,   132,   239,   133,    32,    34,   128,   147,   250,
     277,   284,   344,   217,   198,   300,   300,    43,   273,   261,
      46,   179,    43,   264,   178,    43,    43,   349,   349,   104,
      41,   261,   344,    54,   344,   103,   194,    43,    41,   329,
     197,   135,   138,   268,    40,    45,   204,   292,   132,   297,
     298,   341,    46,    42,   132,   133,    41,    43,   331,   288,
     338,   339,   344,    43,    45,   264,   314,   328,   240,   220,
     277,   346,    75,    40,    43,   236,   330,    43,    43,   335,
      43,    43,   261,   277,    54,   227,   264,   195,   254,    40,
      43,   205,   298,   293,    54,   210,   133,   295,    42,    43,
      45,    43,    43,    42,    48,    40,    45,   335,   322,   236,
      43,   221,   264,    40,   135,   138,   269,    40,   300,   254,
      46,   197,    43,   263,   302,   104,    54,    41,   206,   292,
     294,    43,   264,   295,   295,   339,   197,   314,    46,   335,
     254,    40,    40,    40,   138,   254,    43,    41,   218,   195,
      43,    43,   331,   335,    43,   299,   300,   335,    48,   195,
     197,    41,   254,   254,   254,    40,    41,   336,   221,   119,
     204,   197,   195,   248,   335,    41,    41,    41,   254,   248,
     277,   205,   195,    43,    45,    54,   248,   248,   248,    41,
     331,   287,   248,   204,    43,   205
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int16 yyr1[] =
{
       0,   151,   152,   152,   152,   152,   152,   152,   152,   153,
     153,   153,   153,   154,   154,   154,   154,   154,   154,   154,
     155,   155,   155,   155,   155,   155,   155,   155,   155,   155,
     155,   155,   155,   155,   155,   155,   155,   155,   155,   157,
     156,   158,   159,   160,   160,   160,   160,   160,   161,   161,
     162,   163,   163,   164,   164,   164,   166,   165,   167,   167,
     168,   168,   169,   169,   169,   169,   170,   171,   171,   172,
     172,   173,   173,   174,   174,   175,   175,   175,   176,   176,
     177,   177,   177,   177,   178,   178,   178,   179,   179,   180,
     181,   181,   182,   182,   182,   183,   184,   185,   185,   186,
     186,   186,   187,   188,   189,   190,   190,   190,   190,   191,
     190,   190,   190,   190,   190,   192,   192,   192,   192,   192,
     192,   192,   192,   192,   192,   193,   193,   194,   194,   194,
     194,   195,   196,   195,   195,   195,   197,   197,   198,   198,
     199,   199,   199,   199,   199,   199,   199,   200,   200,   200,
     200,   200,   200,   200,   200,   200,   200,   201,   201,   201,
     202,   203,   203,   204,   205,   206,   205,   207,   207,   207,
     208,   208,   209,   210,   211,   212,   212,   213,   214,   215,
     215,   215,   215,   215,   215,   217,   218,   216,   219,   220,
     216,   221,   221,   222,   224,   223,   223,   223,   223,   223,
     223,   223,   225,   225,   225,   225,   225,   225,   225,   225,
     226,   227,   227,   228,   228,   229,   229,   229,   229,   230,
     230,   230,   230,   230,   230,   231,   232,   234,   233,   235,
     233,   233,   236,   236,   236,   236,   236,   237,   237,   238,
     238,   238,   238,   238,   238,   238,   238,   238,   238,   238,
     238,   238,   238,   238,   238,   238,   238,   238,   239,   239,
     239,   240,   239,   241,   242,   243,   243,   243,   243,   243,
     244,   245,   246,   246,   246,   247,   247,   247,   247,   247,
     247,   247,   247,   247,   247,   248,   248,   248,   249,   250,
     250,   250,   250,   251,   251,   252,   252,   253,   253,   253,
     253,   253,   253,   253,   253,   253,   254,   255,   255,   255,
     255,   255,   255,   255,   256,   256,   256,   256,   256,   256,
     257,   257,   258,   258,   259,   259,   260,   260,   260,   261,
     261,   261,   261,   262,   262,   262,   262,   263,   263,   263,
     263,   264,   264,   264,   264,   264,   264,   264,   264,   264,
     264,   264,   264,   264,   264,   264,   264,   264,   264,   264,
     264,   264,   264,   264,   264,   265,   265,   265,   265,   265,
     265,   265,   265,   266,   266,   266,   266,   266,   266,   266,
     266,   266,   266,   266,   266,   266,   266,   267,   267,   267,
     267,   267,   267,   267,   267,   267,   267,   267,   267,   267,
     267,   267,   268,   268,   268,   268,   268,   268,   268,   268,
     268,   269,   269,   269,   269,   270,   270,   271,   271,   271,
     271,   271,   272,   272,   272,   272,   272,   272,   272,   273,
     273,   273,   274,   274,   275,   275,   276,   276,   276,   277,
     278,   278,   278,   278,   278,   278,   279,   279,   279,   279,
     279,   279,   279,   281,   282,   280,   283,   283,   284,   285,
     285,   286,   286,   286,   286,   286,   286,   286,   286,   286,
     286,   286,   286,   286,   286,   287,   287,   288,   288,   289,
     290,   291,   291,   292,   292,   293,   293,   294,   294,   295,
     295,   295,   295,   295,   295,   295,   296,   297,   297,   298,
     298,   299,   300,   300,   301,   301,   301,   301,   301,   301,
     301,   301,   301,   302,   303,   303,   304,   304,   305,   306,
     305,   305,   307,   308,   308,   309,   310,   310,   310,   310,
     310,   310,   310,   310,   310,   310,   310,   311,   311,   311,
     311,   311,   311,   311,   311,   311,   311,   311,   311,   312,
     312,   312,   312,   312,   312,   312,   312,   312,   312,   313,
     313,   313,   313,   313,   313,   313,   313,   313,   313,   313,
     313,   313,   313,   313,   313,   313,   313,   313,   313,   313,
     313,   313,   313,   313,   313,   313,   313,   313,   313,   313,
     313,   313,   313,   313,   313,   313,   313,   313,   313,   313,
     313,   313,   313,   313,   313,   313,   313,   313,   314,   314,
     315,   317,   316,   316,   318,   318,   320,   319,   321,   319,
     322,   322,   323,   323,   323,   324,   324,   325,   325,   325,
     326,   326,   326,   327,   327,   328,   328,   329,   329,   329,
     329,   330,   330,   331,   331,   332,   332,   333,   333,   333,
     333,   333,   333,   334,   334,   334,   335,   335,   335,   335,
     336,   336,   336,   336,   336,   336,   337,   337,   338,   338,
     338,   338,   339,   339,   340,   341,   341,   341,   342,   342,
     342,   343,   343,   344,   344,   344,   344,   344,   344,   344,
     345,   345,   345,   345,   346,   346,   347,   347,   347,   348,
     348,   348,   348,   348,   348,   349,   349,   349,   349,   350,
     350,   351,   351,   351,   351,   352,   352,   352,   353,   353,
     354,   355,   355,   355,   355,   355,   355,   356,   356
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
       6,     5,     6,     6,     6,     1,     6,     1,     2,     2,
       3,     1,     0,     6,     1,     1,     1,     2,     1,     2,
       1,     2,     2,     1,     1,     1,     2,     1,     1,     1,
       2,     1,     2,     2,     3,     3,     1,    13,    16,     9,
       1,     1,     0,     1,     1,     0,     3,     1,     2,     2,
       2,     0,     5,     0,     0,    10,    13,     6,     9,     1,
       1,     1,     1,     1,     1,     0,     0,    11,     0,     0,
       9,     1,     4,     4,     0,     7,     3,     7,     8,     4,
       8,     9,     1,     1,     1,     1,     1,     1,     1,     1,
       5,     1,     0,     1,     3,     2,     7,     6,     1,     3,
       3,     4,     4,     5,     4,     3,     2,     0,     6,     0,
       5,     5,     1,     2,     0,     1,     1,     1,     2,     1,
       1,     1,     1,     1,     1,     1,     1,     3,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     2,
       2,     0,     5,     6,     7,     8,     8,     8,     9,     7,
       5,     2,     2,     2,     2,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     2,     4,     2,     5,     1,
       1,     1,     1,     1,     0,     1,     2,     1,     2,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     2,     2,
       3,     4,     4,     0,     2,     2,     3,     3,     4,     1,
       1,     2,     1,     0,     1,     3,     1,     1,     2,     2,
       3,     2,     0,     2,     2,     1,     5,     1,     1,     5,
       0,     2,     3,     3,     1,     2,     2,     2,     3,     4,
       4,     5,     5,     4,     3,     4,     4,     3,     3,     4,
       5,     6,     6,     5,     5,     1,     2,     3,     4,     5,
       3,     4,     4,     1,     2,     4,     5,     4,     4,     5,
       6,     5,     6,     3,     4,     4,     5,     2,     2,     3,
       3,     3,     3,     1,     2,     2,     2,     2,     2,     3,
       3,     4,     3,     4,     2,     3,     3,     4,     5,     3,
       4,     3,     2,     2,     1,     3,     4,     1,     2,     2,
       2,     3,     1,     3,     4,     3,     4,     1,     2,     1,
       2,     1,     1,     1,     1,     2,     1,     1,     1,     1,
       2,     1,     2,     2,     3,     2,     1,     1,     1,     2,
       1,     2,     1,     0,     0,     5,     2,     1,     1,     1,
       2,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     0,     1,     2,     1,     0,     1,     0,     1,
       2,     2,     3,     4,     4,     1,     3,     1,     2,     1,
       4,     1,     1,     1,     3,     3,     3,     3,     2,     1,
       3,     2,     2,     1,     1,     3,     1,     3,     1,     0,
       2,     1,     3,     3,     0,     1,     1,     1,     1,     1,
       1,     1,     2,     2,     2,     5,     2,     1,     1,     1,
       3,     4,     5,     5,     5,     6,     6,     2,     2,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     5,     5,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     5,     5,     3,     3,
       3,     3,     3,     5,     2,     2,     2,     2,     1,     0,
       1,     0,     3,     0,     1,     3,     0,     4,     0,     6,
       1,     1,     1,     1,     1,     2,     2,     1,     1,     1,
       1,     1,     1,     1,     0,     1,     0,     1,     1,     2,
       2,     1,     0,     2,     0,     1,     0,     4,     1,     1,
       5,     2,     4,     1,     1,     2,     1,     3,     2,     0,
       3,     3,     4,     4,     3,     4,     2,     0,     1,     3,
       2,     4,     2,     2,     3,     1,     1,     1,     1,     1,
       1,     1,     0,     2,     4,     1,     3,     1,     2,     3,
       3,     2,     2,     2,     1,     2,     1,     2,     3,     2,
       4,     1,     3,     1,     3,     3,     2,     2,     2,     2,
       1,     2,     2,     2,     1,     1,     1,     1,     3,     0,
       1,     3,     5,     1,     3,     3,     5,     1,     1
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
#line 3488 "CParse/parser.y"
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
#line 7433 "CParse/parser.c"
    break;

  case 3: /* program: PARSETYPE parm END  */
#line 3500 "CParse/parser.y"
                                    {
                 top = Copy(Getattr((yyvsp[-1].p),"type"));
		 Delete((yyvsp[-1].p));
               }
#line 7442 "CParse/parser.c"
    break;

  case 4: /* program: PARSETYPE error  */
#line 3504 "CParse/parser.y"
                                 {
                 top = 0;
               }
#line 7450 "CParse/parser.c"
    break;

  case 5: /* program: PARSEPARM parm END  */
#line 3507 "CParse/parser.y"
                                    {
                 top = (yyvsp[-1].p);
               }
#line 7458 "CParse/parser.c"
    break;

  case 6: /* program: PARSEPARM error  */
#line 3510 "CParse/parser.y"
                                 {
                 top = 0;
               }
#line 7466 "CParse/parser.c"
    break;

  case 7: /* program: PARSEPARMS LPAREN parms RPAREN END  */
#line 3513 "CParse/parser.y"
                                                    {
                 top = (yyvsp[-2].pl);
               }
#line 7474 "CParse/parser.c"
    break;

  case 8: /* program: PARSEPARMS error  */
#line 3516 "CParse/parser.y"
                                  {
                 top = 0;
               }
#line 7482 "CParse/parser.c"
    break;

  case 9: /* interface: interface declaration  */
#line 3521 "CParse/parser.y"
                                           {  
                   /* add declaration to end of linked list (the declaration isn't always a single declaration, sometimes it is a linked list itself) */
                   if (currentDeclComment != NULL) {
		     set_comment((yyvsp[0].node), currentDeclComment);
		     currentDeclComment = NULL;
                   }                                      
                   appendChild((yyvsp[-1].node),(yyvsp[0].node));
                   (yyval.node) = (yyvsp[-1].node);
               }
#line 7496 "CParse/parser.c"
    break;

  case 10: /* interface: interface DOXYGENSTRING  */
#line 3530 "CParse/parser.y"
                                             {
		   Delete(currentDeclComment);
                   currentDeclComment = (yyvsp[0].str); 
                   (yyval.node) = (yyvsp[-1].node);
               }
#line 7506 "CParse/parser.c"
    break;

  case 11: /* interface: interface DOXYGENPOSTSTRING  */
#line 3535 "CParse/parser.y"
                                                 {
                   Node *node = lastChild((yyvsp[-1].node));
                   if (node) {
                     set_comment(node, (yyvsp[0].str));
		   } else {
		     Delete((yyvsp[0].str));
		   }
                   (yyval.node) = (yyvsp[-1].node);
               }
#line 7520 "CParse/parser.c"
    break;

  case 12: /* interface: %empty  */
#line 3544 "CParse/parser.y"
                        {
                   (yyval.node) = new_node("top");
               }
#line 7528 "CParse/parser.c"
    break;

  case 16: /* declaration: SEMI  */
#line 3552 "CParse/parser.y"
                      { (yyval.node) = 0; }
#line 7534 "CParse/parser.c"
    break;

  case 17: /* declaration: error  */
#line 3553 "CParse/parser.y"
                       {
		  if (cparse_unknown_directive) {
		      Swig_error(cparse_file, cparse_line, "Unknown directive '%s'.\n", cparse_unknown_directive);
		  } else {
		      Swig_error(cparse_file, cparse_line, "Syntax error in input(1).\n");
		  }
		  Exit(EXIT_FAILURE);
               }
#line 7547 "CParse/parser.c"
    break;

  case 18: /* declaration: c_constructor_decl  */
#line 3562 "CParse/parser.y"
                                    { 
                  if ((yyval.node)) {
   		      add_symbols((yyval.node));
                  }
                  (yyval.node) = (yyvsp[0].node); 
	       }
#line 7558 "CParse/parser.c"
    break;

  case 19: /* declaration: error CONVERSIONOPERATOR  */
#line 3578 "CParse/parser.y"
                                          {
                  (yyval.node) = 0;
		  Delete((yyvsp[0].str));
                  skip_decl();
               }
#line 7568 "CParse/parser.c"
    break;

  case 39: /* $@1: %empty  */
#line 3614 "CParse/parser.y"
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
#line 7614 "CParse/parser.c"
    break;

  case 40: /* extend_directive: EXTEND options classkeyopt idcolon LBRACE $@1 cpp_members RBRACE  */
#line 3654 "CParse/parser.y"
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
		   Swig_symbol_key_waits(Swig_extend_hash(), clsname);     /* swig4ada */
		 }
	       }
	       current_class = 0;
	       Delete(Classprefix);
	       Delete(clsname);
	       Classprefix = 0;
	       prev_symtab = 0;
	       (yyval.node) = 0;

	     }
#line 7656 "CParse/parser.c"
    break;

  case 41: /* apply_directive: APPLY typemap_parm LBRACE tm_list RBRACE  */
#line 3697 "CParse/parser.y"
                                                           {
                    (yyval.node) = new_node("apply");
                    Setattr((yyval.node),"pattern",Getattr((yyvsp[-3].p),"pattern"));
		    appendChild((yyval.node),(yyvsp[-1].p));
               }
#line 7666 "CParse/parser.c"
    break;

  case 42: /* clear_directive: CLEAR tm_list SEMI  */
#line 3707 "CParse/parser.y"
                                     {
		 (yyval.node) = new_node("clear");
		 appendChild((yyval.node),(yyvsp[-1].p));
               }
#line 7675 "CParse/parser.c"
    break;

  case 43: /* constant_directive: CONSTANT identifier EQUAL definetype SEMI  */
#line 3721 "CParse/parser.y"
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
		   /* swig4ada: a string of UTF-16 or of UTF-32 says so by its prefix ('u' or 'U'), which the scanner
		      puts on the token: the type which the core makes of the value is that of a narrow string. */
		   if ((yyvsp[-1].dtype).stringval && Getmeta((yyvsp[-1].dtype).stringval, "prefix")) Setattr((yyval.node), "ada:prefix", Getmeta((yyvsp[-1].dtype).stringval, "prefix"));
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
#line 7710 "CParse/parser.c"
    break;

  case 44: /* constant_directive: CONSTANT type declarator def_args SEMI  */
#line 3751 "CParse/parser.y"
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
#line 7738 "CParse/parser.c"
    break;

  case 45: /* constant_directive: CONSTANT type direct_declarator LPAREN parms RPAREN cv_ref_qualifier def_args SEMI  */
#line 3776 "CParse/parser.y"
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
#line 7761 "CParse/parser.c"
    break;

  case 46: /* constant_directive: CONSTANT error SEMI  */
#line 3794 "CParse/parser.y"
                                     {
		 Swig_warning(WARN_PARSE_BAD_VALUE,cparse_file,cparse_line,"Bad constant value (ignored).\n");
		 (yyval.node) = 0;
	       }
#line 7770 "CParse/parser.c"
    break;

  case 47: /* constant_directive: CONSTANT error END  */
#line 3798 "CParse/parser.y"
                                    {
		 Swig_error(cparse_file,cparse_line,"Missing semicolon (';') after %%constant.\n");
		 Exit(EXIT_FAILURE);
	       }
#line 7779 "CParse/parser.c"
    break;

  case 48: /* echo_directive: ECHO HBLOCK  */
#line 3809 "CParse/parser.y"
                             {
		 char temp[64];
		 Replace((yyvsp[0].str),"$file",cparse_file, DOH_REPLACE_ANY);
		 snprintf(temp, sizeof(temp),"%d", cparse_line);
		 Replace((yyvsp[0].str),"$line",temp,DOH_REPLACE_ANY);
		 Printf(stderr,"%s\n", (yyvsp[0].str));
		 Delete((yyvsp[0].str));
                 (yyval.node) = 0;
	       }
#line 7793 "CParse/parser.c"
    break;

  case 49: /* echo_directive: ECHO string  */
#line 3818 "CParse/parser.y"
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
#line 7808 "CParse/parser.c"
    break;

  case 50: /* stringtype: string LBRACE parm RBRACE  */
#line 3831 "CParse/parser.y"
                                          {		 
                 (yyval.node) = NewHash();
                 Setattr((yyval.node),"value",(yyvsp[-3].str));
		 Setattr((yyval.node),"type",Getattr((yyvsp[-1].p),"type"));
               }
#line 7818 "CParse/parser.c"
    break;

  case 51: /* fname: string  */
#line 3838 "CParse/parser.y"
                       {
                 (yyval.node) = NewHash();
                 Setattr((yyval.node),"value",(yyvsp[0].str));
              }
#line 7827 "CParse/parser.c"
    break;

  case 53: /* fragment_directive: FRAGMENT LPAREN fname COMMA kwargs RPAREN HBLOCK  */
#line 3853 "CParse/parser.y"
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
#line 7842 "CParse/parser.c"
    break;

  case 54: /* fragment_directive: FRAGMENT LPAREN fname COMMA kwargs RPAREN LBRACE  */
#line 3863 "CParse/parser.y"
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
#line 7862 "CParse/parser.c"
    break;

  case 55: /* fragment_directive: FRAGMENT LPAREN fname RPAREN SEMI  */
#line 3878 "CParse/parser.y"
                                                     {
		   (yyval.node) = new_node("fragment");
		   Setattr((yyval.node),"value",Getattr((yyvsp[-2].node),"value"));
		   Setattr((yyval.node),"type",Getattr((yyvsp[-2].node),"type"));
		   Setattr((yyval.node),"emitonly","1");
		 }
#line 7873 "CParse/parser.c"
    break;

  case 56: /* @2: %empty  */
#line 3891 "CParse/parser.y"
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
#line 7888 "CParse/parser.c"
    break;

  case 57: /* include_directive: includetype options string BEGINFILE @2 interface ENDOFFILE  */
#line 3900 "CParse/parser.y"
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
#line 7943 "CParse/parser.c"
    break;

  case 58: /* includetype: INCLUDE  */
#line 3952 "CParse/parser.y"
                         { (yyval.includetype) = INCLUDE_INCLUDE; }
#line 7949 "CParse/parser.c"
    break;

  case 59: /* includetype: IMPORT  */
#line 3953 "CParse/parser.y"
                         { (yyval.includetype) = INCLUDE_IMPORT; ++import_mode;}
#line 7955 "CParse/parser.c"
    break;

  case 60: /* inline_directive: INLINE HBLOCK  */
#line 3960 "CParse/parser.y"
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
#line 7978 "CParse/parser.c"
    break;

  case 61: /* inline_directive: INLINE LBRACE  */
#line 3978 "CParse/parser.y"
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
#line 8005 "CParse/parser.c"
    break;

  case 62: /* insert_directive: HBLOCK  */
#line 4012 "CParse/parser.y"
                          {
                 (yyval.node) = new_node("insert");
		 Setattr((yyval.node),"code",(yyvsp[0].str));
		 Delete((yyvsp[0].str));
	       }
#line 8015 "CParse/parser.c"
    break;

  case 63: /* insert_directive: INSERT LPAREN idstring RPAREN string  */
#line 4017 "CParse/parser.y"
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
#line 8030 "CParse/parser.c"
    break;

  case 64: /* insert_directive: INSERT LPAREN idstring RPAREN HBLOCK  */
#line 4027 "CParse/parser.y"
                                                      {
		 (yyval.node) = new_node("insert");
		 Setattr((yyval.node),"section",(yyvsp[-2].id));
		 Setattr((yyval.node),"code",(yyvsp[0].str));
		 Delete((yyvsp[0].str));
               }
#line 8041 "CParse/parser.c"
    break;

  case 65: /* insert_directive: INSERT LPAREN idstring RPAREN LBRACE  */
#line 4033 "CParse/parser.y"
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
#line 8057 "CParse/parser.c"
    break;

  case 66: /* module_directive: MODULE options idstring  */
#line 4051 "CParse/parser.y"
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
#line 8098 "CParse/parser.c"
    break;

  case 67: /* native_directive: NATIVE LPAREN identifier RPAREN storage_class identifier SEMI  */
#line 4094 "CParse/parser.y"
                                                                                                  {
                 (yyval.node) = new_node("native");
		 Setattr((yyval.node),"name",(yyvsp[-4].id));
		 Setattr((yyval.node),"wrap:name",(yyvsp[-1].id));
		 Delete((yyvsp[-2].str));
	         add_symbols((yyval.node));
	       }
#line 8110 "CParse/parser.c"
    break;

  case 68: /* native_directive: NATIVE LPAREN identifier RPAREN storage_class type declarator SEMI  */
#line 4101 "CParse/parser.y"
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
#line 8133 "CParse/parser.c"
    break;

  case 69: /* pragma_directive: PRAGMA pragma_lang identifier EQUAL pragma_arg  */
#line 4128 "CParse/parser.y"
                                                                  {
                 (yyval.node) = new_node("pragma");
		 Setattr((yyval.node),"lang",(yyvsp[-3].id));
		 Setattr((yyval.node),"name",(yyvsp[-2].id));
		 Setattr((yyval.node),"value",(yyvsp[0].str));
	       }
#line 8144 "CParse/parser.c"
    break;

  case 70: /* pragma_directive: PRAGMA pragma_lang identifier  */
#line 4134 "CParse/parser.y"
                                              {
		(yyval.node) = new_node("pragma");
		Setattr((yyval.node),"lang",(yyvsp[-1].id));
		Setattr((yyval.node),"name",(yyvsp[0].id));
	      }
#line 8154 "CParse/parser.c"
    break;

  case 73: /* pragma_lang: LPAREN identifier RPAREN  */
#line 4145 "CParse/parser.y"
                                         { (yyval.id) = (yyvsp[-1].id); }
#line 8160 "CParse/parser.c"
    break;

  case 74: /* pragma_lang: %empty  */
#line 4146 "CParse/parser.y"
                       { (yyval.id) = "swig"; }
#line 8166 "CParse/parser.c"
    break;

  case 75: /* rename_directive: rename_namewarn declarator idstring SEMI  */
#line 4153 "CParse/parser.y"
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
#line 8217 "CParse/parser.c"
    break;

  case 76: /* rename_directive: rename_namewarn LPAREN kwargs RPAREN declarator cpp_const SEMI  */
#line 4199 "CParse/parser.y"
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
#line 8268 "CParse/parser.c"
    break;

  case 77: /* rename_directive: rename_namewarn LPAREN kwargs RPAREN string SEMI  */
#line 4245 "CParse/parser.y"
                                                                 {
		if ((yyvsp[-5].intvalue)) {
		  Swig_name_rename_add(Namespaceprefix,(yyvsp[-1].str),0,(yyvsp[-3].node),0);
		} else {
		  Swig_name_namewarn_add(Namespaceprefix,(yyvsp[-1].str),0,(yyvsp[-3].node));
		}
		(yyval.node) = 0;
		scanner_clear_rename();
              }
#line 8282 "CParse/parser.c"
    break;

  case 78: /* rename_namewarn: RENAME  */
#line 4256 "CParse/parser.y"
                         {
		    (yyval.intvalue) = 1;
                }
#line 8290 "CParse/parser.c"
    break;

  case 79: /* rename_namewarn: NAMEWARN  */
#line 4259 "CParse/parser.y"
                           {
                    (yyval.intvalue) = 0;
                }
#line 8298 "CParse/parser.c"
    break;

  case 80: /* feature_directive: FEATURE LPAREN idstring featattr RPAREN declarator cpp_const stringbracesemi  */
#line 4286 "CParse/parser.y"
                                                                                                 {
                    String *val = (yyvsp[0].str) ? NewString((yyvsp[0].str)) : NewString("1");
                    new_feature((yyvsp[-5].id), val, (yyvsp[-4].node), (yyvsp[-2].decl).id, (yyvsp[-2].decl).type, (yyvsp[-2].decl).parms, (yyvsp[-1].dtype).qualifier);
                    (yyval.node) = 0;
                    scanner_clear_rename();
                  }
#line 8309 "CParse/parser.c"
    break;

  case 81: /* feature_directive: FEATURE LPAREN idstring COMMA stringnum featattr RPAREN declarator cpp_const SEMI  */
#line 4292 "CParse/parser.y"
                                                                                                      {
                    String *val = Len((yyvsp[-5].str)) ? (yyvsp[-5].str) : 0;
                    new_feature((yyvsp[-7].id), val, (yyvsp[-4].node), (yyvsp[-2].decl).id, (yyvsp[-2].decl).type, (yyvsp[-2].decl).parms, (yyvsp[-1].dtype).qualifier);
                    (yyval.node) = 0;
                    scanner_clear_rename();
                  }
#line 8320 "CParse/parser.c"
    break;

  case 82: /* feature_directive: FEATURE LPAREN idstring featattr RPAREN stringbracesemi  */
#line 4300 "CParse/parser.y"
                                                                            {
                    String *val = (yyvsp[0].str) ? NewString((yyvsp[0].str)) : NewString("1");
                    new_feature((yyvsp[-3].id), val, (yyvsp[-2].node), 0, 0, 0, 0);
                    (yyval.node) = 0;
                    scanner_clear_rename();
                  }
#line 8331 "CParse/parser.c"
    break;

  case 83: /* feature_directive: FEATURE LPAREN idstring COMMA stringnum featattr RPAREN SEMI  */
#line 4306 "CParse/parser.y"
                                                                                 {
                    String *val = Len((yyvsp[-3].str)) ? (yyvsp[-3].str) : 0;
                    new_feature((yyvsp[-5].id), val, (yyvsp[-2].node), 0, 0, 0, 0);
                    (yyval.node) = 0;
                    scanner_clear_rename();
                  }
#line 8342 "CParse/parser.c"
    break;

  case 85: /* stringbracesemi: SEMI  */
#line 4315 "CParse/parser.y"
                       { (yyval.str) = 0; }
#line 8348 "CParse/parser.c"
    break;

  case 86: /* stringbracesemi: PARMS LPAREN parms RPAREN SEMI  */
#line 4316 "CParse/parser.y"
                                                 { (yyval.str) = (yyvsp[-2].pl); }
#line 8354 "CParse/parser.c"
    break;

  case 87: /* featattr: COMMA idstring EQUAL stringnum featattr  */
#line 4319 "CParse/parser.y"
                                                              {
		  (yyval.node) = NewHash();
		  Setattr((yyval.node),"name",(yyvsp[-3].id));
		  Setattr((yyval.node),"value",(yyvsp[-1].str));
		  if ((yyvsp[0].node)) set_nextSibling((yyval.node), (yyvsp[0].node));
		}
#line 8365 "CParse/parser.c"
    break;

  case 88: /* featattr: %empty  */
#line 4325 "CParse/parser.y"
                         {
		  (yyval.node) = 0;
		}
#line 8373 "CParse/parser.c"
    break;

  case 89: /* varargs_directive: VARARGS LPAREN varargs_parms RPAREN declarator cpp_const SEMI  */
#line 4332 "CParse/parser.y"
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
#line 8413 "CParse/parser.c"
    break;

  case 91: /* varargs_parms: NUM_INT COMMA parm  */
#line 4369 "CParse/parser.y"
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
#line 8442 "CParse/parser.c"
    break;

  case 92: /* typemap_directive: TYPEMAP LPAREN typemap_type RPAREN tm_list stringbrace  */
#line 4403 "CParse/parser.y"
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
#line 8466 "CParse/parser.c"
    break;

  case 93: /* typemap_directive: TYPEMAP LPAREN typemap_type RPAREN tm_list SEMI  */
#line 4422 "CParse/parser.y"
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
#line 8481 "CParse/parser.c"
    break;

  case 94: /* typemap_directive: TYPEMAP LPAREN typemap_type RPAREN tm_list EQUAL typemap_parm SEMI  */
#line 4432 "CParse/parser.y"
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
#line 8497 "CParse/parser.c"
    break;

  case 95: /* typemap_type: kwargs  */
#line 4447 "CParse/parser.y"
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
#line 8522 "CParse/parser.c"
    break;

  case 96: /* tm_list: tm_list_builder  */
#line 4469 "CParse/parser.y"
                                 {
		 (yyval.p) = (yyvsp[0].pbuilder).parms;
	       }
#line 8530 "CParse/parser.c"
    break;

  case 97: /* tm_list_builder: typemap_parm  */
#line 4474 "CParse/parser.y"
                              {
                 (yyval.pbuilder).parms = (yyval.pbuilder).last = (yyvsp[0].p);
	       }
#line 8538 "CParse/parser.c"
    break;

  case 98: /* tm_list_builder: tm_list_builder COMMA typemap_parm  */
#line 4477 "CParse/parser.y"
                                                        {
		 // Build a linked list in the order specified, but avoiding
		 // a right recursion rule because "Right recursion uses up
		 // space on the Bison stack in proportion to the number of
		 // elements in the sequence".
		 set_nextSibling((yyvsp[-2].pbuilder).last, (yyvsp[0].p));
		 (yyval.pbuilder).parms = (yyvsp[-2].pbuilder).parms;
		 (yyval.pbuilder).last = (yyvsp[0].p);
	       }
#line 8552 "CParse/parser.c"
    break;

  case 99: /* typemap_parm: type plain_declarator  */
#line 4488 "CParse/parser.y"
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
#line 8568 "CParse/parser.c"
    break;

  case 100: /* typemap_parm: LPAREN parms RPAREN  */
#line 4499 "CParse/parser.y"
                                     {
                  (yyval.p) = new_node("typemapitem");
		  Setattr((yyval.p),"pattern",(yyvsp[-1].pl));
		  /*		  Setattr($$,"multitype",$parms); */
               }
#line 8578 "CParse/parser.c"
    break;

  case 101: /* typemap_parm: LPAREN parms RPAREN LPAREN parms RPAREN  */
#line 4504 "CParse/parser.y"
                                                                      {
		 (yyval.p) = new_node("typemapitem");
		 Setattr((yyval.p),"pattern", (yyvsp[-4].pl));
		 /*                 Setattr($$,"multitype",$in); */
		 Setattr((yyval.p),"parms",(yyvsp[-1].pl));
               }
#line 8589 "CParse/parser.c"
    break;

  case 102: /* types_directive: TYPES LPAREN parms RPAREN stringbracesemi  */
#line 4517 "CParse/parser.y"
                                                            {
                   (yyval.node) = new_node("types");
		   Setattr((yyval.node),"parms",(yyvsp[-2].pl));
                   if ((yyvsp[0].str))
		     Setattr((yyval.node),"convcode",NewString((yyvsp[0].str)));
               }
#line 8600 "CParse/parser.c"
    break;

  case 103: /* template_directive: SWIGTEMPLATE LPAREN idstringopt RPAREN idcolonnt LESSTHAN valparms GREATERTHAN SEMI  */
#line 4529 "CParse/parser.y"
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
		    swig4ada_work_out_instance(idcolonnt, (yyvsp[-2].p), tscope);     /* swig4ada: and what a directive says of it. */
		    Swig_symbol_keys_worked_out();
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
                          swig4ada_work_out_types(templnode);     /* swig4ada */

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
#line 8884 "CParse/parser.c"
    break;

  case 104: /* warn_directive: WARN string  */
#line 4814 "CParse/parser.y"
                             {
		  Swig_warning(0,cparse_file, cparse_line,"%s\n", (yyvsp[0].str));
		  (yyval.node) = 0;
               }
#line 8893 "CParse/parser.c"
    break;

  case 105: /* c_declaration: c_decl  */
#line 4824 "CParse/parser.y"
                         {
                    (yyval.node) = (yyvsp[0].node); 
                    if ((yyval.node)) {
   		      add_symbols((yyval.node));
                      default_arguments((yyval.node));
   	            }
                }
#line 8905 "CParse/parser.c"
    break;

  case 109: /* $@3: %empty  */
#line 4837 "CParse/parser.y"
                                       {
		  if (Strcmp((yyvsp[-1].str),"C") == 0) {
		    cparse_externc = 1;
		  }
		}
#line 8915 "CParse/parser.c"
    break;

  case 110: /* c_declaration: EXTERN string LBRACE $@3 interface RBRACE  */
#line 4841 "CParse/parser.y"
                                   {
		  cparse_externc = 0;
		  if (Strcmp((yyvsp[-4].str),"C") == 0) {
		    Node *n = firstChild((yyvsp[-1].node));
		    (yyval.node) = new_node("extern");
		    Setattr((yyval.node),"name",(yyvsp[-4].str));
		    appendChild((yyval.node),n);
		    while (n) {
		      String *s = Getattr(n, "storage");
		      /* swig4ada: the storage which the declaration itself has, or none, is kept for the Ada module, as what
		         replaces it says neither whether it is 'extern' nor 'constexpr': a constant which is not 'extern' has no
		         symbol in C++ ('extern "C" { const int sizes [2] = {1, 2}; }'), which the braces do not change. */
		      String *own = s ? Copy(s) : NewStringEmpty();
		      Setattr(n, "ada:storage", own);
		      Delete(own);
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
#line 8959 "CParse/parser.c"
    break;

  case 111: /* c_declaration: cpp_lambda_decl  */
#line 4880 "CParse/parser.y"
                                  {
		  (yyval.node) = (yyvsp[0].node);
		  SWIG_WARN_NODE_BEGIN((yyval.node));
		  Swig_warning(WARN_CPP11_LAMBDA, cparse_file, cparse_line, "Lambda expressions and closures are not fully supported yet.\n");
		  SWIG_WARN_NODE_END((yyval.node));
		}
#line 8970 "CParse/parser.c"
    break;

  case 112: /* c_declaration: USING idcolon EQUAL type plain_declarator SEMI  */
#line 4886 "CParse/parser.y"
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
		  swig4ada_take_typedef_alignment((yyval.node), Getattr((yyval.node),"storage"));     /* swig4ada: what an attribute of the alias states. */
		  add_symbols((yyval.node));
		}
#line 8994 "CParse/parser.c"
    break;

  case 113: /* c_declaration: TEMPLATE LESSTHAN template_parms GREATERTHAN requires_clause_opt USING idcolon EQUAL type plain_declarator SEMI  */
#line 4905 "CParse/parser.y"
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
#line 9013 "CParse/parser.c"
    break;

  case 115: /* c_decl: storage_class type declarator cpp_const initializer c_decl_tail  */
#line 4926 "CParse/parser.y"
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
	      settle_declaration((yyval.node));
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
		  settle_declaration(n);
		  n = nextSibling(n);
		  Delete(type);
		}
	      }
	      if ((yyvsp[-1].dtype).bitfield) {
		Setattr((yyval.node),"bitfield", (yyvsp[-1].dtype).bitfield);
	      }
	      swig4ada_note_definitions((yyval.node));     /* swig4ada */
	      swig4ada_note_definitions((yyvsp[0].node));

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
	      swig4ada_take_asm_labels((yyval.node));     /* swig4ada */
	      swig4ada_take_typedef_alignment((yyval.node), (yyvsp[-5].str));     /* swig4ada */
	      Delete((yyvsp[-5].str));
           }
#line 9118 "CParse/parser.c"
    break;

  case 116: /* c_decl: storage_class type declarator cpp_const EQUAL error SEMI  */
#line 5026 "CParse/parser.y"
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
#line 9169 "CParse/parser.c"
    break;

  case 117: /* c_decl: storage_class idcolon AUTO declarator cpp_const ARROW cpp_trailing_rettype virt_specifier_seq_opt initializer c_decl_tail  */
#line 5077 "CParse/parser.y"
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
#line 9236 "CParse/parser.c"
    break;

  case 118: /* c_decl: storage_class auto_type auto_declarator cpp_const ARROW cpp_trailing_rettype virt_specifier_seq_opt initializer c_decl_tail  */
#line 5141 "CParse/parser.y"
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
#line 9301 "CParse/parser.c"
    break;

  case 119: /* c_decl: storage_class auto_type auto_declarator cpp_const LBRACE  */
#line 5208 "CParse/parser.y"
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
#line 9347 "CParse/parser.c"
    break;

  case 120: /* c_decl: storage_class idcolon AUTO declarator cpp_const LBRACE  */
#line 5254 "CParse/parser.y"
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
#line 9395 "CParse/parser.c"
    break;

  case 121: /* c_decl: storage_class auto_type auto_declarator cpp_const SEMI  */
#line 5301 "CParse/parser.y"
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
#line 9439 "CParse/parser.c"
    break;

  case 122: /* c_decl: storage_class idcolon AUTO declarator cpp_const SEMI  */
#line 5343 "CParse/parser.y"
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
#line 9485 "CParse/parser.c"
    break;

  case 123: /* c_decl: storage_class auto_type declarator EQUAL definetype SEMI  */
#line 5385 "CParse/parser.y"
                                                                      {
	      (yyval.node) = new_auto_variable((yyvsp[-5].str), (yyvsp[-4].str), &(yyvsp[-3].decl), &(yyvsp[-1].dtype));
	      Delete((yyvsp[-5].str));
	   }
#line 9494 "CParse/parser.c"
    break;

  case 124: /* c_decl: storage_class auto_type declarator EQUAL error SEMI  */
#line 5390 "CParse/parser.y"
                                                                 {
	      (yyval.node) = new_auto_variable((yyvsp[-5].str), (yyvsp[-4].str), &(yyvsp[-3].decl), NULL);
	      Delete((yyvsp[-5].str));
	   }
#line 9503 "CParse/parser.c"
    break;

  case 126: /* auto_declarator: LPAREN idcolon RPAREN LPAREN parms RPAREN  */
#line 5402 "CParse/parser.y"
                                                           {
		 (yyval.decl) = default_decl;
		 (yyval.decl).id = Char((yyvsp[-4].str));
		 (yyval.decl).type = NewStringEmpty();
		 SwigType_add_function((yyval.decl).type, (yyvsp[-1].pl));
		 (yyval.decl).parms = (yyvsp[-1].pl);
		 (yyval.decl).have_parms = 1;
	       }
#line 9516 "CParse/parser.c"
    break;

  case 127: /* auto_type: AUTO  */
#line 5412 "CParse/parser.y"
                      { (yyval.str) = NewStringEmpty(); }
#line 9522 "CParse/parser.c"
    break;

  case 128: /* auto_type: type_qualifier AUTO  */
#line 5413 "CParse/parser.y"
                                     { (yyval.str) = (yyvsp[-1].str); }
#line 9528 "CParse/parser.c"
    break;

  case 129: /* auto_type: AUTO type_qualifier  */
#line 5414 "CParse/parser.y"
                                     { (yyval.str) = (yyvsp[0].str); }
#line 9534 "CParse/parser.c"
    break;

  case 130: /* auto_type: type_qualifier AUTO type_qualifier  */
#line 5415 "CParse/parser.y"
                                                                   {
		  (yyval.str) = (yyvsp[-2].str);
		  Append((yyval.str), (yyvsp[0].str));
	       }
#line 9543 "CParse/parser.c"
    break;

  case 131: /* c_decl_tail: SEMI  */
#line 5423 "CParse/parser.y"
                      { 
                   (yyval.node) = 0;
                   Clear(scanner_ccode); 
               }
#line 9552 "CParse/parser.c"
    break;

  case 132: /* $@4: %empty  */
#line 5427 "CParse/parser.y"
                       {
		 swig4ada_typedef_name++;     /* swig4ada: a further name of the declaration (see 'cparse_attribute'). */
		 swig4ada_asm_name++;         /* swig4ada: and see 'cparse_asm_label'. */
	       }
#line 9561 "CParse/parser.c"
    break;

  case 133: /* c_decl_tail: COMMA $@4 declarator cpp_const initializer c_decl_tail  */
#line 5430 "CParse/parser.y"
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
#line 9593 "CParse/parser.c"
    break;

  case 134: /* c_decl_tail: LBRACE  */
#line 5457 "CParse/parser.y"
                        { 
                   if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
                   (yyval.node) = 0;
               }
#line 9602 "CParse/parser.c"
    break;

  case 135: /* c_decl_tail: error  */
#line 5461 "CParse/parser.y"
                       {
		   (yyval.node) = 0;
		   if (yychar == RPAREN) {
		       Swig_error(cparse_file, cparse_line, "Unexpected closing parenthesis (')').\n");
		   } else {
		       Swig_error(cparse_file, cparse_line, "Syntax error - possibly a missing semicolon (';').\n");
		   }
		   Exit(EXIT_FAILURE);
               }
#line 9616 "CParse/parser.c"
    break;

  case 137: /* initializer: COLON expr  */
#line 5473 "CParse/parser.y"
                           {
		(yyval.dtype) = default_dtype;
		(yyval.dtype).bitfield = (yyvsp[0].dtype).val;
	      }
#line 9625 "CParse/parser.c"
    break;

  case 138: /* cpp_trailing_rettype: type  */
#line 5488 "CParse/parser.y"
                            {
		(yyval.type) = (yyvsp[0].type);
	      }
#line 9633 "CParse/parser.c"
    break;

  case 139: /* cpp_trailing_rettype: type cpp_trailing_declarator  */
#line 5491 "CParse/parser.y"
                                             {
		(yyval.type) = (yyvsp[-1].type);
		collapse_references((yyval.type), (yyvsp[0].type));
		SwigType_push((yyval.type), (yyvsp[0].type));
		Delete((yyvsp[0].type));
	      }
#line 9644 "CParse/parser.c"
    break;

  case 140: /* cpp_trailing_declarator: pointer  */
#line 5499 "CParse/parser.y"
                                  {
		(yyval.type) = (yyvsp[0].type);
	      }
#line 9652 "CParse/parser.c"
    break;

  case 141: /* cpp_trailing_declarator: pointer AND  */
#line 5502 "CParse/parser.y"
                            {
		(yyval.type) = (yyvsp[-1].type);
		SwigType_add_reference((yyval.type));
	      }
#line 9661 "CParse/parser.c"
    break;

  case 142: /* cpp_trailing_declarator: pointer LAND  */
#line 5506 "CParse/parser.y"
                             {
		(yyval.type) = (yyvsp[-1].type);
		SwigType_add_rvalue_reference((yyval.type));
	      }
#line 9670 "CParse/parser.c"
    break;

  case 143: /* cpp_trailing_declarator: AND  */
#line 5510 "CParse/parser.y"
                    {
		(yyval.type) = NewStringEmpty();
		SwigType_add_reference((yyval.type));
	      }
#line 9679 "CParse/parser.c"
    break;

  case 144: /* cpp_trailing_declarator: LAND  */
#line 5514 "CParse/parser.y"
                     {
		(yyval.type) = NewStringEmpty();
		SwigType_add_rvalue_reference((yyval.type));
	      }
#line 9688 "CParse/parser.c"
    break;

  case 145: /* cpp_trailing_declarator: direct_abstract_declarator  */
#line 5518 "CParse/parser.y"
                                           {
		(yyval.type) = (yyvsp[0].decl).type;
	      }
#line 9696 "CParse/parser.c"
    break;

  case 146: /* cpp_trailing_declarator: pointer direct_abstract_declarator  */
#line 5521 "CParse/parser.y"
                                                   {
		(yyval.type) = (yyvsp[-1].type);
		SwigType_push((yyval.type), (yyvsp[0].decl).type);
		Delete((yyvsp[0].decl).type);
	      }
#line 9706 "CParse/parser.c"
    break;

  case 150: /* cpp_alternate_rettype: c_enum_key idcolon  */
#line 5531 "CParse/parser.y"
                                   {
		(yyval.type) = (yyvsp[0].str);
		Insert((yyval.type), 0, "enum ");
	      }
#line 9715 "CParse/parser.c"
    break;

  case 151: /* cpp_alternate_rettype: idcolon  */
#line 5535 "CParse/parser.y"
                        { (yyval.type) = (yyvsp[0].str); }
#line 9721 "CParse/parser.c"
    break;

  case 152: /* cpp_alternate_rettype: idcolon AND  */
#line 5536 "CParse/parser.y"
                            {
                (yyval.type) = (yyvsp[-1].str);
                SwigType_add_reference((yyval.type));
              }
#line 9730 "CParse/parser.c"
    break;

  case 153: /* cpp_alternate_rettype: idcolon LAND  */
#line 5540 "CParse/parser.y"
                             {
                (yyval.type) = (yyvsp[-1].str);
                SwigType_add_rvalue_reference((yyval.type));
              }
#line 9739 "CParse/parser.c"
    break;

  case 154: /* cpp_alternate_rettype: CONST_QUAL idcolon AND  */
#line 5544 "CParse/parser.y"
                                       {
                (yyval.type) = (yyvsp[-1].str);
                SwigType_add_qualifier((yyval.type), "const");
                SwigType_add_reference((yyval.type));
              }
#line 9749 "CParse/parser.c"
    break;

  case 155: /* cpp_alternate_rettype: CONST_QUAL idcolon LAND  */
#line 5549 "CParse/parser.y"
                                        {
                (yyval.type) = (yyvsp[-1].str);
                SwigType_add_qualifier((yyval.type), "const");
                SwigType_add_rvalue_reference((yyval.type));
              }
#line 9759 "CParse/parser.c"
    break;

  case 157: /* cpp_lambda_decl: storage_class auto_type declarator EQUAL lambda_introducer lambda_template requires_clause_opt LPAREN parms RPAREN cpp_const lambda_body lambda_tail  */
#line 5565 "CParse/parser.y"
                                                                                                                                                                       {
		  (yyval.node) = new_node("lambda");
		  Setattr((yyval.node),"name",(yyvsp[-10].decl).id);
		  Delete((yyvsp[-12].str));
		  add_symbols((yyval.node));
	        }
#line 9770 "CParse/parser.c"
    break;

  case 158: /* cpp_lambda_decl: storage_class auto_type declarator EQUAL lambda_introducer lambda_template requires_clause_opt LPAREN parms RPAREN cpp_const ARROW type requires_clause_opt lambda_body lambda_tail  */
#line 5571 "CParse/parser.y"
                                                                                                                                                                                                      {
		  (yyval.node) = new_node("lambda");
		  Setattr((yyval.node),"name",(yyvsp[-13].decl).id);
		  Delete((yyvsp[-15].str));
		  add_symbols((yyval.node));
		}
#line 9781 "CParse/parser.c"
    break;

  case 159: /* cpp_lambda_decl: storage_class auto_type declarator EQUAL lambda_introducer lambda_template requires_clause_opt lambda_body lambda_tail  */
#line 5577 "CParse/parser.y"
                                                                                                                                         {
		  (yyval.node) = new_node("lambda");
		  Setattr((yyval.node),"name",(yyvsp[-6].decl).id);
		  Delete((yyvsp[-8].str));
		  add_symbols((yyval.node));
		}
#line 9792 "CParse/parser.c"
    break;

  case 160: /* lambda_introducer: LBRACKET  */
#line 5585 "CParse/parser.y"
                             {
		  if (skip_balanced('[',']') < 0) Exit(EXIT_FAILURE);
	        }
#line 9800 "CParse/parser.c"
    break;

  case 161: /* lambda_template: LESSTHAN  */
#line 5590 "CParse/parser.y"
                           {
		  if (skip_balanced('<','>') < 0) Exit(EXIT_FAILURE);
		}
#line 9808 "CParse/parser.c"
    break;

  case 163: /* lambda_body: LBRACE  */
#line 5596 "CParse/parser.y"
                     {
		  if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
		}
#line 9816 "CParse/parser.c"
    break;

  case 165: /* $@5: %empty  */
#line 5601 "CParse/parser.y"
                         {
		  if (skip_balanced('(',')') < 0) Exit(EXIT_FAILURE);
		}
#line 9824 "CParse/parser.c"
    break;

  case 166: /* lambda_tail: LPAREN $@5 SEMI  */
#line 5603 "CParse/parser.y"
                       {
		}
#line 9831 "CParse/parser.c"
    break;

  case 167: /* c_enum_key: ENUM  */
#line 5613 "CParse/parser.y"
                  {
		   (yyval.id) = "enum";
	      }
#line 9839 "CParse/parser.c"
    break;

  case 168: /* c_enum_key: ENUM CLASS  */
#line 5616 "CParse/parser.y"
                           {
		   (yyval.id) = "enum class";
	      }
#line 9847 "CParse/parser.c"
    break;

  case 169: /* c_enum_key: ENUM STRUCT  */
#line 5619 "CParse/parser.y"
                            {
		   (yyval.id) = "enum struct";
	      }
#line 9855 "CParse/parser.c"
    break;

  case 170: /* c_enum_inherit: COLON type_right  */
#line 5628 "CParse/parser.y"
                                  {
                   (yyval.type) = (yyvsp[0].type);
              }
#line 9863 "CParse/parser.c"
    break;

  case 171: /* c_enum_inherit: %empty  */
#line 5631 "CParse/parser.y"
                       { (yyval.type) = 0; }
#line 9869 "CParse/parser.c"
    break;

  case 172: /* c_enum_forward_decl: storage_class c_enum_key ename c_enum_inherit SEMI  */
#line 5638 "CParse/parser.y"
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
#line 9890 "CParse/parser.c"
    break;

  case 173: /* enum_closed: %empty  */
#line 5658 "CParse/parser.y"
                     {
		   swig4ada_closed_enum = 1;
		   swig4ada_in_enum_body = 0;
	      }
#line 9899 "CParse/parser.c"
    break;

  case 174: /* enum_opened: %empty  */
#line 5665 "CParse/parser.y"
                     {
		   swig4ada_in_enum_body = 1;
	      }
#line 9907 "CParse/parser.c"
    break;

  case 175: /* c_enum_decl: storage_class c_enum_key ename c_enum_inherit LBRACE enum_opened enumlist RBRACE enum_closed SEMI  */
#line 5676 "CParse/parser.y"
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
#line 9943 "CParse/parser.c"
    break;

  case 176: /* c_enum_decl: storage_class c_enum_key ename c_enum_inherit LBRACE enum_opened enumlist RBRACE enum_closed declarator cpp_const initializer c_decl_tail  */
#line 5707 "CParse/parser.y"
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
		   swig4ada_take_asm_labels(n);     /* swig4ada */
		 } else {
		   swig4ada_take_asm_labels(n);     /* swig4ada */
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
#line 10077 "CParse/parser.c"
    break;

  case 177: /* c_constructor_decl: storage_class type LPAREN parms RPAREN ctor_end  */
#line 5838 "CParse/parser.y"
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
#line 10133 "CParse/parser.c"
    break;

  case 178: /* deduction_guide: storage_class type LPAREN parms RPAREN ARROW type requires_clause_opt SEMI  */
#line 5897 "CParse/parser.y"
                                                                                             {
                    (yyval.node) = 0;
                    Delete((yyvsp[-8].str));
                }
#line 10142 "CParse/parser.c"
    break;

  case 185: /* @6: %empty  */
#line 5921 "CParse/parser.y"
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
#line 10245 "CParse/parser.c"
    break;

  case 186: /* $@7: %empty  */
#line 6018 "CParse/parser.y"
                                          {
		   swig4ada_close_class();     /* swig4ada: the packing which holds at the closing brace. */
               }
#line 10253 "CParse/parser.c"
    break;

  case 187: /* cpp_class_decl: storage_class cpptype idcolon class_virt_specifier_opt inherit LBRACE @6 cpp_members RBRACE $@7 cpp_opt_declarators  */
#line 6020 "CParse/parser.y"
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
#line 10445 "CParse/parser.c"
    break;

  case 188: /* @8: %empty  */
#line 6210 "CParse/parser.y"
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
#line 10498 "CParse/parser.c"
    break;

  case 189: /* $@9: %empty  */
#line 6257 "CParse/parser.y"
                                        {
	       swig4ada_close_class();     /* swig4ada: the packing which holds at the closing brace. */
	     }
#line 10506 "CParse/parser.c"
    break;

  case 190: /* cpp_class_decl: storage_class cpptype inherit LBRACE @8 cpp_members RBRACE $@9 cpp_opt_declarators  */
#line 6259 "CParse/parser.y"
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
#line 10680 "CParse/parser.c"
    break;

  case 191: /* cpp_opt_declarators: SEMI  */
#line 6430 "CParse/parser.y"
                            { (yyval.node) = 0; }
#line 10686 "CParse/parser.c"
    break;

  case 192: /* cpp_opt_declarators: declarator cpp_const initializer c_decl_tail  */
#line 6431 "CParse/parser.y"
                                                                    {
                        (yyval.node) = new_node("cdecl");
                        Setattr((yyval.node),"name",(yyvsp[-3].decl).id);
                        Setattr((yyval.node),"decl",(yyvsp[-3].decl).type);
                        Setattr((yyval.node),"parms",(yyvsp[-3].decl).parms);
			set_nextSibling((yyval.node), (yyvsp[0].node));
			/* swig4ada: an atomic class which is defined where a member of a class declares it ('_Atomic struct
			   { char a [8]; } t;'): the class which holds it is not followed (see 'cparse_atomic'). */
			if (swig4ada_atomic_seen == 2 && swig4ada_open_bodies && Len(swig4ada_open_bodies))
			  SetFlag(Getitem(swig4ada_open_bodies, Len(swig4ada_open_bodies) - 1), "ada:unfollowed");
			swig4ada_take_asm_labels((yyval.node));     /* swig4ada */
                    }
#line 10703 "CParse/parser.c"
    break;

  case 193: /* cpp_forward_class_decl: storage_class cpptype idcolon SEMI  */
#line 6448 "CParse/parser.y"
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
#line 10722 "CParse/parser.c"
    break;

  case 194: /* $@10: %empty  */
#line 6468 "CParse/parser.y"
                                                                                     {
		    if (currentOuterClass)
		      Setattr(currentOuterClass, "template_parameters", template_parameters);
		    template_parameters = (yyvsp[-2].tparms);
		    parsing_template_declaration = 1;
		  }
#line 10733 "CParse/parser.c"
    break;

  case 195: /* cpp_template_decl: TEMPLATE LESSTHAN template_parms GREATERTHAN requires_clause_opt $@10 cpp_template_possible  */
#line 6473 "CParse/parser.y"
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
			    /* swig4ada: a pack of the primary template takes any number of arguments, or none. Upstream counts it as one. */
			    int has_pack = ParmList_variadic_parm(primary_templateparms) != 0;
			    if (!Getattr((yyval.node),"sym:weak")) {
			      Setattr((yyval.node),"sym:typename","1");
			    }
			    Setattr((yyval.node), "primarytemplate", tempn);
			    Setattr((yyval.node), "templateparms", (yyvsp[-4].tparms));
			    Delattr((yyval.node), "specialization");
			    Setattr((yyval.node), "partialspecialization", "1");
			    
			    if (!has_pack && specialization_parms_len > ParmList_len(primary_templateparms)) {
			      Swig_error(Getfile((yyval.node)), Getline((yyval.node)), "Template partial specialization has more arguments than primary template %d %d.\n", specialization_parms_len, ParmList_len(primary_templateparms));
			      
			    } else if (specialization_parms_len < ParmList_numrequired(primary_templateparms) - has_pack) {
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
				Parm *primary_parm = primary_templateparms;     /* swig4ada */
				for (tt = First(tparms); tt.item; ) {
				  SwigType *rtt = Swig_symbol_typedef_reduce(tt.item,0);
				  SwigType *ttr = Swig_symbol_template_argument_value(tt.item, primary_parm, primary_templateparms, 0, 0, 0);
				  if (!ttr)
				    ttr = Swig_symbol_type_qualify(rtt,0);
				  if (primary_parm && !SwigType_isvariadic(Getattr(primary_parm, "type")))
				    primary_parm = nextSibling(primary_parm);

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
			Swig_symbol_keys_worked_out();     /* swig4ada: those which name an instance of this template. */
			if (error || (nscope_inner && Strcmp(nodeType(nscope_inner), "class") == 0)) {
			  (yyval.node) = 0;
			}
			if (currentOuterClass)
			  template_parameters = Getattr(currentOuterClass, "template_parameters");
			else
			  template_parameters = 0;
			parsing_template_declaration = 0;
                }
#line 10972 "CParse/parser.c"
    break;

  case 196: /* cpp_template_decl: TEMPLATE cpptype idcolon  */
#line 6709 "CParse/parser.y"
                                           {
		  Swig_warning(WARN_PARSE_EXPLICIT_TEMPLATE, cparse_file, cparse_line, "Explicit template instantiation ignored.\n");
                  (yyval.node) = 0; 
		}
#line 10981 "CParse/parser.c"
    break;

  case 197: /* cpp_template_decl: TEMPLATE cpp_alternate_rettype idcolon LPAREN parms RPAREN SEMI  */
#line 6718 "CParse/parser.y"
                                                                                  {
			Swig_warning(WARN_PARSE_EXPLICIT_TEMPLATE, cparse_file, cparse_line, "Explicit template instantiation ignored.\n");
                  (yyval.node) = 0; 
		}
#line 10990 "CParse/parser.c"
    break;

  case 198: /* cpp_template_decl: TEMPLATE cpp_alternate_rettype idcolon LPAREN parms RPAREN cv_ref_qualifier SEMI  */
#line 6722 "CParse/parser.y"
                                                                                                   {
			Swig_warning(WARN_PARSE_EXPLICIT_TEMPLATE, cparse_file, cparse_line, "Explicit template instantiation ignored.\n");
                  (yyval.node) = 0; 
		}
#line 10999 "CParse/parser.c"
    break;

  case 199: /* cpp_template_decl: EXTERN TEMPLATE cpptype idcolon  */
#line 6728 "CParse/parser.y"
                                                  {
		  Swig_warning(WARN_PARSE_EXTERN_TEMPLATE, cparse_file, cparse_line, "Extern template ignored.\n");
                  (yyval.node) = 0; 
                }
#line 11008 "CParse/parser.c"
    break;

  case 200: /* cpp_template_decl: EXTERN TEMPLATE cpp_alternate_rettype idcolon LPAREN parms RPAREN SEMI  */
#line 6735 "CParse/parser.y"
                                                                                         {
			Swig_warning(WARN_PARSE_EXTERN_TEMPLATE, cparse_file, cparse_line, "Extern template ignored.\n");
                  (yyval.node) = 0; 
		}
#line 11017 "CParse/parser.c"
    break;

  case 201: /* cpp_template_decl: EXTERN TEMPLATE cpp_alternate_rettype idcolon LPAREN parms RPAREN cv_ref_qualifier SEMI  */
#line 6739 "CParse/parser.y"
                                                                                                          {
			Swig_warning(WARN_PARSE_EXTERN_TEMPLATE, cparse_file, cparse_line, "Extern template ignored.\n");
                  (yyval.node) = 0; 
		}
#line 11026 "CParse/parser.c"
    break;

  case 205: /* cpp_template_possible: cpp_template_decl  */
#line 6748 "CParse/parser.y"
                                    {
		  (yyval.node) = 0;
                }
#line 11034 "CParse/parser.c"
    break;

  case 210: /* cpp_concept_decl: CONCEPT idcolon EQUAL constraint SEMI  */
#line 6764 "CParse/parser.y"
                                                         {
                  (yyval.node) = new_node("concept");
                  Setattr((yyval.node), "name", (yyvsp[-3].str));
                  Setattr((yyval.node), "type", NewString("bool"));
                  Setattr((yyval.node), "constraint", (yyvsp[-1].node));
                }
#line 11045 "CParse/parser.c"
    break;

  case 211: /* template_parms: template_parms_builder  */
#line 6772 "CParse/parser.y"
                                        {
		 (yyval.tparms) = (yyvsp[0].pbuilder).parms;
	       }
#line 11053 "CParse/parser.c"
    break;

  case 212: /* template_parms: %empty  */
#line 6775 "CParse/parser.y"
                        {
		 (yyval.tparms) = 0;
	       }
#line 11061 "CParse/parser.c"
    break;

  case 213: /* template_parms_builder: templateparameter  */
#line 6780 "CParse/parser.y"
                                           {
		    (yyval.pbuilder).parms = (yyval.pbuilder).last = (yyvsp[0].p);
		  }
#line 11069 "CParse/parser.c"
    break;

  case 214: /* template_parms_builder: template_parms_builder COMMA templateparameter  */
#line 6783 "CParse/parser.y"
                                                                       {
		    // Build a linked list in the order specified, but avoiding
		    // a right recursion rule because "Right recursion uses up
		    // space on the Bison stack in proportion to the number of
		    // elements in the sequence".
		    set_nextSibling((yyvsp[-2].pbuilder).last, (yyvsp[0].p));
		    (yyval.pbuilder).parms = (yyvsp[-2].pbuilder).parms;
		    (yyval.pbuilder).last = (yyvsp[0].p);
		  }
#line 11083 "CParse/parser.c"
    break;

  case 215: /* templateparameter: templcpptype def_args  */
#line 6794 "CParse/parser.y"
                                          {
		    (yyval.p) = NewParmWithoutFileLineInfo((yyvsp[-1].type), 0);
		    Setfile((yyval.p), cparse_file);
		    Setline((yyval.p), cparse_line);
		    Setattr((yyval.p), "value", (yyvsp[0].dtype).val);
		    if ((yyvsp[0].dtype).stringval) Setattr((yyval.p), "stringval", (yyvsp[0].dtype).stringval);
		    if ((yyvsp[0].dtype).numval) Setattr((yyval.p), "numval", (yyvsp[0].dtype).numval);
		  }
#line 11096 "CParse/parser.c"
    break;

  case 216: /* templateparameter: TEMPLATE LESSTHAN template_parms GREATERTHAN cpptype idcolon def_args  */
#line 6802 "CParse/parser.y"
                                                                                          {
		    (yyval.p) = NewParmWithoutFileLineInfo(NewStringf("template< %s > %s %s", ParmList_str_defaultargs((yyvsp[-4].tparms)), (yyvsp[-2].type), (yyvsp[-1].str)), (yyvsp[-1].str));
		    Setfile((yyval.p), cparse_file);
		    Setline((yyval.p), cparse_line);
		    if ((yyvsp[0].dtype).val) {
		      Setattr((yyval.p), "value", (yyvsp[0].dtype).val);
		    }
		  }
#line 11109 "CParse/parser.c"
    break;

  case 217: /* templateparameter: TEMPLATE LESSTHAN template_parms GREATERTHAN cpptype def_args  */
#line 6810 "CParse/parser.y"
                                                                                  {
		    (yyval.p) = NewParmWithoutFileLineInfo(NewStringf("template< %s > %s", ParmList_str_defaultargs((yyvsp[-3].tparms)), (yyvsp[-1].type)), 0);
		    Setfile((yyval.p), cparse_file);
		    Setline((yyval.p), cparse_line);
		    if ((yyvsp[0].dtype).val) {
		      Setattr((yyval.p), "value", (yyvsp[0].dtype).val);
		    }
		  }
#line 11122 "CParse/parser.c"
    break;

  case 218: /* templateparameter: parm  */
#line 6818 "CParse/parser.y"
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
#line 11192 "CParse/parser.c"
    break;

  case 219: /* cpp_using_decl: USING idcolon SEMI  */
#line 6887 "CParse/parser.y"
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
#line 11208 "CParse/parser.c"
    break;

  case 220: /* cpp_using_decl: USING using_conversion SEMI  */
#line 6898 "CParse/parser.y"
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
#line 11224 "CParse/parser.c"
    break;

  case 221: /* cpp_using_decl: USING idcolon ELLIPSIS SEMI  */
#line 6909 "CParse/parser.y"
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
#line 11241 "CParse/parser.c"
    break;

  case 222: /* cpp_using_decl: USING TYPENAME idcolon SEMI  */
#line 6921 "CParse/parser.y"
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
#line 11256 "CParse/parser.c"
    break;

  case 223: /* cpp_using_decl: USING TYPENAME idcolon ELLIPSIS SEMI  */
#line 6931 "CParse/parser.y"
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
#line 11273 "CParse/parser.c"
    break;

  case 224: /* cpp_using_decl: USING NAMESPACE idcolon SEMI  */
#line 6943 "CParse/parser.y"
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
#line 11307 "CParse/parser.c"
    break;

  case 225: /* using_conversion: using_scope CONVERSIONOPERATOR type  */
#line 6978 "CParse/parser.y"
                                                       {
                  /* The conversion type was re-fed to the scanner and is reparsed here as 'type',
                     but it is already part of the CONVERSIONOPERATOR name, so it is discarded. */
                  (yyval.str) = NewStringf("%s%s", (yyvsp[-2].str), (yyvsp[-1].str));
                  Delete((yyvsp[-2].str));
                  Delete((yyvsp[-1].str));
                  Delete((yyvsp[0].type));
             }
#line 11320 "CParse/parser.c"
    break;

  case 226: /* using_scope: idtemplate DCOLON  */
#line 6988 "CParse/parser.y"
                                 {
                  (yyval.str) = NewStringf("%s::", (yyvsp[-1].str));
                  Delete((yyvsp[-1].str));
             }
#line 11329 "CParse/parser.c"
    break;

  case 227: /* @11: %empty  */
#line 6994 "CParse/parser.y"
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
#line 11378 "CParse/parser.c"
    break;

  case 228: /* cpp_namespace_decl: NAMESPACE idcolon LBRACE @11 interface RBRACE  */
#line 7037 "CParse/parser.y"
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
#line 11398 "CParse/parser.c"
    break;

  case 229: /* @12: %empty  */
#line 7052 "CParse/parser.y"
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
#line 11416 "CParse/parser.c"
    break;

  case 230: /* cpp_namespace_decl: NAMESPACE LBRACE @12 interface RBRACE  */
#line 7064 "CParse/parser.y"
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
#line 11431 "CParse/parser.c"
    break;

  case 231: /* cpp_namespace_decl: NAMESPACE identifier EQUAL idcolon SEMI  */
#line 7074 "CParse/parser.y"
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
#line 11461 "CParse/parser.c"
    break;

  case 232: /* cpp_members: cpp_members_builder  */
#line 7101 "CParse/parser.y"
                                  {
		 (yyval.node) = (yyvsp[0].nodebuilder).node;
	       }
#line 11469 "CParse/parser.c"
    break;

  case 233: /* cpp_members: cpp_members_builder DOXYGENSTRING  */
#line 7104 "CParse/parser.y"
                                                   {
		 /* Quietly ignore misplaced doxygen string after a member, like Doxygen does */
		 (yyval.node) = (yyvsp[-1].nodebuilder).node;
		 Delete((yyvsp[0].str));
	       }
#line 11479 "CParse/parser.c"
    break;

  case 234: /* cpp_members: %empty  */
#line 7109 "CParse/parser.y"
                        {
		 (yyval.node) = 0;
	       }
#line 11487 "CParse/parser.c"
    break;

  case 235: /* cpp_members: DOXYGENSTRING  */
#line 7112 "CParse/parser.y"
                               {
		 /* Quietly ignore misplaced doxygen string in empty class, like Doxygen does */
		 (yyval.node) = 0;
		 Delete((yyvsp[0].str));
	       }
#line 11497 "CParse/parser.c"
    break;

  case 236: /* cpp_members: error  */
#line 7117 "CParse/parser.y"
                       {
		 Swig_error(cparse_file, cparse_line, "Syntax error in input(3).\n");
		 Exit(EXIT_FAILURE);
	       }
#line 11506 "CParse/parser.c"
    break;

  case 237: /* cpp_members_builder: cpp_member  */
#line 7123 "CParse/parser.y"
                                 {
	     swig4ada_number_member((yyvsp[0].node));     /* swig4ada */
	     (yyval.nodebuilder).node = (yyval.nodebuilder).last = (yyvsp[0].node);
	   }
#line 11515 "CParse/parser.c"
    break;

  case 238: /* cpp_members_builder: cpp_members_builder cpp_member  */
#line 7127 "CParse/parser.y"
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
#line 11543 "CParse/parser.c"
    break;

  case 240: /* cpp_member_no_dox: cpp_constructor_decl  */
#line 7159 "CParse/parser.y"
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
#line 11565 "CParse/parser.c"
    break;

  case 247: /* cpp_member_no_dox: storage_class idcolon SEMI  */
#line 7182 "CParse/parser.y"
                                          {
		 if ((yyvsp[-2].str) && Strstr((yyvsp[-2].str), "friend"))
		   note_a_friend((yyvsp[-1].str));	/* swig4ada: 'friend Keeper;', which names a class with no key. */
		 (yyval.node) = 0; Delete((yyvsp[-2].str));
	       }
#line 11575 "CParse/parser.c"
    break;

  case 254: /* cpp_member_no_dox: anonymous_bitfield  */
#line 7193 "CParse/parser.y"
                                  { (yyval.node) = 0; }
#line 11581 "CParse/parser.c"
    break;

  case 257: /* cpp_member_no_dox: SEMI  */
#line 7196 "CParse/parser.y"
                    { (yyval.node) = 0; }
#line 11587 "CParse/parser.c"
    break;

  case 259: /* cpp_member: DOXYGENSTRING cpp_member_no_dox  */
#line 7199 "CParse/parser.y"
                                               {
	         (yyval.node) = (yyvsp[0].node);
		 set_comment((yyvsp[0].node), (yyvsp[-1].str));
	     }
#line 11596 "CParse/parser.c"
    break;

  case 260: /* cpp_member: cpp_member_no_dox DOXYGENPOSTSTRING  */
#line 7203 "CParse/parser.y"
                                                   {
	         (yyval.node) = (yyvsp[-1].node);
		 set_comment((yyvsp[-1].node), (yyvsp[0].str));
	     }
#line 11605 "CParse/parser.c"
    break;

  case 261: /* $@13: %empty  */
#line 7207 "CParse/parser.y"
                             {
	       extendmode = 1;
	       if (cplus_mode != CPLUS_PUBLIC) {
		 Swig_error(cparse_file,cparse_line,"%%extend can only be used in a public section\n");
	       }
	     }
#line 11616 "CParse/parser.c"
    break;

  case 262: /* cpp_member: EXTEND LBRACE $@13 cpp_members RBRACE  */
#line 7212 "CParse/parser.y"
                                  {
	       extendmode = 0;
	       (yyval.node) = new_node("extend");
	       mark_nodes_as_extend((yyvsp[-1].node));
	       appendChild((yyval.node), (yyvsp[-1].node));
	     }
#line 11627 "CParse/parser.c"
    break;

  case 263: /* cpp_constructor_decl: storage_class type LPAREN parms RPAREN ctor_end  */
#line 7226 "CParse/parser.y"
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
#line 11668 "CParse/parser.c"
    break;

  case 264: /* cpp_destructor_decl: storage_class NOT idtemplate LPAREN parms RPAREN cpp_vend  */
#line 7266 "CParse/parser.y"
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
#line 11710 "CParse/parser.c"
    break;

  case 265: /* cpp_conversion_operator: storage_class CONVERSIONOPERATOR type pointer LPAREN parms RPAREN cpp_vend  */
#line 7307 "CParse/parser.y"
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
#line 11736 "CParse/parser.c"
    break;

  case 266: /* cpp_conversion_operator: storage_class CONVERSIONOPERATOR type AND LPAREN parms RPAREN cpp_vend  */
#line 7328 "CParse/parser.y"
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
#line 11764 "CParse/parser.c"
    break;

  case 267: /* cpp_conversion_operator: storage_class CONVERSIONOPERATOR type LAND LPAREN parms RPAREN cpp_vend  */
#line 7351 "CParse/parser.y"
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
#line 11792 "CParse/parser.c"
    break;

  case 268: /* cpp_conversion_operator: storage_class CONVERSIONOPERATOR type pointer AND LPAREN parms RPAREN cpp_vend  */
#line 7375 "CParse/parser.y"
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
#line 11821 "CParse/parser.c"
    break;

  case 269: /* cpp_conversion_operator: storage_class CONVERSIONOPERATOR type LPAREN parms RPAREN cpp_vend  */
#line 7400 "CParse/parser.y"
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
#line 11847 "CParse/parser.c"
    break;

  case 270: /* cpp_catch_decl: CATCH LPAREN parms RPAREN LBRACE  */
#line 7425 "CParse/parser.y"
                                                  {
                 if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
                 (yyval.node) = 0;
               }
#line 11856 "CParse/parser.c"
    break;

  case 271: /* cpp_static_assert: STATIC_ASSERT LPAREN  */
#line 7433 "CParse/parser.y"
                                         {
                if (skip_balanced('(',')') < 0) Exit(EXIT_FAILURE);
                (yyval.node) = 0;
              }
#line 11865 "CParse/parser.c"
    break;

  case 272: /* cpp_protection_decl: PUBLIC COLON  */
#line 7440 "CParse/parser.y"
                                   { 
                (yyval.node) = new_node("access");
		Setattr((yyval.node),"kind","public");
                cplus_mode = CPLUS_PUBLIC;
              }
#line 11875 "CParse/parser.c"
    break;

  case 273: /* cpp_protection_decl: PRIVATE COLON  */
#line 7447 "CParse/parser.y"
                              { 
                (yyval.node) = new_node("access");
                Setattr((yyval.node),"kind","private");
		cplus_mode = CPLUS_PRIVATE;
	      }
#line 11885 "CParse/parser.c"
    break;

  case 274: /* cpp_protection_decl: PROTECTED COLON  */
#line 7455 "CParse/parser.y"
                                { 
		(yyval.node) = new_node("access");
		Setattr((yyval.node),"kind","protected");
		cplus_mode = CPLUS_PROTECTED;
	      }
#line 11895 "CParse/parser.c"
    break;

  case 285: /* cpp_vend: cpp_const SEMI  */
#line 7478 "CParse/parser.y"
                                { 
                     Clear(scanner_ccode);
                     (yyval.dtype) = (yyvsp[-1].dtype);
               }
#line 11904 "CParse/parser.c"
    break;

  case 286: /* cpp_vend: cpp_const EQUAL definetype SEMI  */
#line 7482 "CParse/parser.y"
                                                 { 
                     Clear(scanner_ccode);
                     (yyval.dtype) = (yyvsp[-3].dtype);
                     (yyval.dtype).val = (yyvsp[-1].dtype).val;
               }
#line 11914 "CParse/parser.c"
    break;

  case 287: /* cpp_vend: cpp_const LBRACE  */
#line 7487 "CParse/parser.y"
                                  { 
                     if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
                     (yyval.dtype) = (yyvsp[-1].dtype);
               }
#line 11923 "CParse/parser.c"
    break;

  case 288: /* anonymous_bitfield: storage_class anon_bitfield_type COLON expr SEMI  */
#line 7494 "CParse/parser.y"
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
#line 11946 "CParse/parser.c"
    break;

  case 292: /* anon_bitfield_type: idcolon  */
#line 7518 "CParse/parser.y"
                         { (yyval.type) = (yyvsp[0].str); }
#line 11952 "CParse/parser.c"
    break;

  case 293: /* storage_class: storage_class_list  */
#line 7524 "CParse/parser.y"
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
#line 11999 "CParse/parser.c"
    break;

  case 294: /* storage_class: %empty  */
#line 7566 "CParse/parser.y"
                        { (yyval.str) = 0; }
#line 12005 "CParse/parser.c"
    break;

  case 296: /* storage_class_list: storage_class_list storage_class_raw  */
#line 7570 "CParse/parser.y"
                                                          {
		  if ((yyvsp[-1].intvalue) & (yyvsp[0].intvalue)) {
		    Swig_error(cparse_file, cparse_line, "Repeated storage class or type specifier '%s'\n", storage_class_string((yyvsp[0].intvalue)));
		  }
		  (yyval.intvalue) = (yyvsp[-1].intvalue) | (yyvsp[0].intvalue);
	       }
#line 12016 "CParse/parser.c"
    break;

  case 297: /* storage_class_raw: EXTERN  */
#line 7578 "CParse/parser.y"
                            { (yyval.intvalue) = SWIG_STORAGE_CLASS_EXTERN; }
#line 12022 "CParse/parser.c"
    break;

  case 298: /* storage_class_raw: EXTERN string  */
#line 7579 "CParse/parser.y"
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
#line 12037 "CParse/parser.c"
    break;

  case 299: /* storage_class_raw: STATIC  */
#line 7589 "CParse/parser.y"
                        { (yyval.intvalue) = SWIG_STORAGE_CLASS_STATIC; }
#line 12043 "CParse/parser.c"
    break;

  case 300: /* storage_class_raw: TYPEDEF  */
#line 7590 "CParse/parser.y"
                         { (yyval.intvalue) = SWIG_STORAGE_CLASS_TYPEDEF; }
#line 12049 "CParse/parser.c"
    break;

  case 301: /* storage_class_raw: VIRTUAL  */
#line 7591 "CParse/parser.y"
                         { (yyval.intvalue) = SWIG_STORAGE_CLASS_VIRTUAL; }
#line 12055 "CParse/parser.c"
    break;

  case 302: /* storage_class_raw: FRIEND  */
#line 7592 "CParse/parser.y"
                        { (yyval.intvalue) = SWIG_STORAGE_CLASS_FRIEND; }
#line 12061 "CParse/parser.c"
    break;

  case 303: /* storage_class_raw: EXPLICIT  */
#line 7593 "CParse/parser.y"
                          { (yyval.intvalue) = SWIG_STORAGE_CLASS_EXPLICIT; }
#line 12067 "CParse/parser.c"
    break;

  case 304: /* storage_class_raw: CONSTEXPR  */
#line 7594 "CParse/parser.y"
                           { (yyval.intvalue) = SWIG_STORAGE_CLASS_CONSTEXPR; }
#line 12073 "CParse/parser.c"
    break;

  case 305: /* storage_class_raw: THREAD_LOCAL  */
#line 7595 "CParse/parser.y"
                              { (yyval.intvalue) = SWIG_STORAGE_CLASS_THREAD_LOCAL; }
#line 12079 "CParse/parser.c"
    break;

  case 306: /* parms: rawparms  */
#line 7602 "CParse/parser.y"
                          {
                 Parm *p;
		 (yyval.pl) = (yyvsp[0].pl);
		 p = (yyvsp[0].pl);
                 while (p) {
		   Replace(Getattr(p,"type"),"typename ", "", DOH_REPLACE_ANY);
		   p = nextSibling(p);
                 }
               }
#line 12093 "CParse/parser.c"
    break;

  case 307: /* rawparms: parm  */
#line 7614 "CParse/parser.y"
                       { (yyval.pl) = (yyvsp[0].p); }
#line 12099 "CParse/parser.c"
    break;

  case 308: /* rawparms: parm DOXYGENPOSTSTRING  */
#line 7615 "CParse/parser.y"
                                         {
		  set_comment((yyvsp[-1].p), (yyvsp[0].str));
		  (yyval.pl) = (yyvsp[-1].p);
		}
#line 12108 "CParse/parser.c"
    break;

  case 309: /* rawparms: parm DOXYGENSTRING  */
#line 7619 "CParse/parser.y"
                                     {
		  /* Misplaced doxygen string, attach it to previous parameter, like Doxygen does */
		  set_comment((yyvsp[-1].p), (yyvsp[0].str));
		  (yyval.pl) = (yyvsp[-1].p);
		}
#line 12118 "CParse/parser.c"
    break;

  case 310: /* rawparms: parm COMMA parms  */
#line 7624 "CParse/parser.y"
                                   {
		  if ((yyvsp[0].pl)) {
		    set_nextSibling((yyvsp[-2].p), (yyvsp[0].pl));
		  }
		  (yyval.pl) = (yyvsp[-2].p);
		}
#line 12129 "CParse/parser.c"
    break;

  case 311: /* rawparms: parm DOXYGENPOSTSTRING COMMA parms  */
#line 7630 "CParse/parser.y"
                                                     {
		  if ((yyvsp[0].pl)) {
		    set_nextSibling((yyvsp[-3].p), (yyvsp[0].pl));
		  }
		  set_comment((yyvsp[-3].p), (yyvsp[-2].str));
		  (yyval.pl) = (yyvsp[-3].p);
		}
#line 12141 "CParse/parser.c"
    break;

  case 312: /* rawparms: parm COMMA DOXYGENPOSTSTRING parms  */
#line 7637 "CParse/parser.y"
                                                     {
		  if ((yyvsp[0].pl)) {
		    set_nextSibling((yyvsp[-3].p), (yyvsp[0].pl));
		  }
		  set_comment((yyvsp[-3].p), (yyvsp[-1].str));
		  (yyval.pl) = (yyvsp[-3].p);
		}
#line 12153 "CParse/parser.c"
    break;

  case 313: /* rawparms: %empty  */
#line 7644 "CParse/parser.y"
                         {
		  (yyval.pl) = 0;
		}
#line 12161 "CParse/parser.c"
    break;

  case 314: /* parm_no_dox: rawtype parameter_declarator  */
#line 7649 "CParse/parser.y"
                                               {
                   collapse_references((yyvsp[-1].type),(yyvsp[0].decl).type);
                   SwigType_push((yyvsp[-1].type),(yyvsp[0].decl).type);
		   (yyval.p) = NewParmWithoutFileLineInfo((yyvsp[-1].type),(yyvsp[0].decl).id);
		   Setfile((yyval.p),cparse_file);
		   Setline((yyval.p),cparse_line);
		   if (swig4ada_parm_atomic)	/* swig4ada: see 'cparse_atomic'. */
		     SetFlag((yyval.p), "ada:atomic");
		   if ((yyvsp[0].decl).defarg)
		     Setattr((yyval.p), "value", (yyvsp[0].decl).defarg);
		   if ((yyvsp[0].decl).stringdefarg)
		     Setattr((yyval.p), "stringval", (yyvsp[0].decl).stringdefarg);
		   if ((yyvsp[0].decl).numdefarg)
		     Setattr((yyval.p), "numval", (yyvsp[0].decl).numdefarg);
		}
#line 12181 "CParse/parser.c"
    break;

  case 315: /* parm_no_dox: AUTO parameter_declarator  */
#line 7664 "CParse/parser.y"
                                            {
                   /* C++14 generic lambda / C++20 abbreviated function template parm, e.g. 'auto x'.  Placed in parm_no_dox
                    * rather than type_right so it does not collide with the 'storage_class auto_type declarator ...' rules. */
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
#line 12201 "CParse/parser.c"
    break;

  case 316: /* parm_no_dox: idcolon AUTO parameter_declarator  */
#line 7679 "CParse/parser.y"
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
#line 12221 "CParse/parser.c"
    break;

  case 317: /* parm_no_dox: type_qualifier AUTO parameter_declarator  */
#line 7694 "CParse/parser.y"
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
#line 12242 "CParse/parser.c"
    break;

  case 318: /* parm_no_dox: type_qualifier idcolon AUTO parameter_declarator  */
#line 7710 "CParse/parser.y"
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
#line 12263 "CParse/parser.c"
    break;

  case 319: /* parm_no_dox: ELLIPSIS  */
#line 7726 "CParse/parser.y"
                           {
		  SwigType *t = NewString("v(...)");
		  (yyval.p) = NewParmWithoutFileLineInfo(t, 0);
		  Setfile((yyval.p),cparse_file);
		  Setline((yyval.p),cparse_line);
		}
#line 12274 "CParse/parser.c"
    break;

  case 321: /* parm: DOXYGENSTRING parm_no_dox  */
#line 7735 "CParse/parser.y"
                                            {
		  (yyval.p) = (yyvsp[0].p);
		  set_comment((yyvsp[0].p), (yyvsp[-1].str));
		}
#line 12283 "CParse/parser.c"
    break;

  case 322: /* valparms: valparms_builder  */
#line 7741 "CParse/parser.y"
                            {
		 (yyval.p) = (yyvsp[0].pbuilder).parms;
                 for (Parm *p = (yyval.p); p; p = nextSibling(p)) {
		   if (Getattr(p,"type")) {
		     Replace(Getattr(p,"type"),"typename ", "", DOH_REPLACE_ANY);
		   }
                 }
	       }
#line 12296 "CParse/parser.c"
    break;

  case 323: /* valparms: %empty  */
#line 7749 "CParse/parser.y"
                        {
		 (yyval.p) = 0;
	       }
#line 12304 "CParse/parser.c"
    break;

  case 324: /* valparms_builder: valparm  */
#line 7754 "CParse/parser.y"
                           {
		    (yyval.pbuilder).parms = (yyval.pbuilder).last = (yyvsp[0].p);
		  }
#line 12312 "CParse/parser.c"
    break;

  case 325: /* valparms_builder: valparms_builder COMMA valparm  */
#line 7757 "CParse/parser.y"
                                                       {
		    // Build a linked list in the order specified, but avoiding
		    // a right recursion rule because "Right recursion uses up
		    // space on the Bison stack in proportion to the number of
		    // elements in the sequence".
		    set_nextSibling((yyvsp[-2].pbuilder).last, (yyvsp[0].p));
		    (yyval.pbuilder).parms = (yyvsp[-2].pbuilder).parms;
		    (yyval.pbuilder).last = (yyvsp[0].p);
		  }
#line 12326 "CParse/parser.c"
    break;

  case 326: /* valparm: parm  */
#line 7768 "CParse/parser.y"
                      {
		  (yyval.p) = (yyvsp[0].p);
		  {
		    /* We need to make a possible adjustment for integer parameters. */
		    SwigType *type;
		    Node     *n = 0;

		    while (!n) {
		      type = Getattr((yyvsp[0].p),"type");
		      if (swig4ada_is_a_parameter(type)) break;     /* swig4ada: which hides a constant of its name. */
		      n = Swig_symbol_clookup(type,0);     /* See if we can find a node that matches the typename */
		      if ((n) && (Strcmp(nodeType(n),"cdecl") == 0)) {
			SwigType *decl = Getattr(n,"decl");
			if (!SwigType_isfunction(decl)) {
			  String *value = Getattr(n,"value");
			  if (value) {
			    /* swig4ada: the names of its value are those of the scope which declares it. */
			    String *worked = Swig_symbol_argument_value ? Swig_symbol_argument_value(type, "auto", 0, 0) : 0;
			    String *v = worked ? worked : Copy(value);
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
#line 12362 "CParse/parser.c"
    break;

  case 327: /* valparm: valexpr  */
#line 7799 "CParse/parser.y"
                         {
                  (yyval.p) = NewParmWithoutFileLineInfo(0,0);
                  Setfile((yyval.p),cparse_file);
		  Setline((yyval.p),cparse_line);
		  Setattr((yyval.p),"value",(yyvsp[0].dtype).val);
		  if ((yyvsp[0].dtype).stringval) Setattr((yyval.p), "stringval", (yyvsp[0].dtype).stringval);
		  if ((yyvsp[0].dtype).numval) Setattr((yyval.p), "numval", (yyvsp[0].dtype).numval);
               }
#line 12375 "CParse/parser.c"
    break;

  case 328: /* valparm: valexpr ELLIPSIS  */
#line 7807 "CParse/parser.y"
                                  {
		  /* swig4ada: an expression which is expanded for each element of a pack, '(I + 1)...'. */
		  (yyval.p) = NewParmWithoutFileLineInfo(0,0);
		  Setfile((yyval.p),cparse_file);
		  Setline((yyval.p),cparse_line);
		  Setattr((yyval.p),"value",NewStringf("%s...", (yyvsp[-1].dtype).val));
               }
#line 12387 "CParse/parser.c"
    break;

  case 329: /* def_args: EQUAL definetype  */
#line 7816 "CParse/parser.y"
                                  { 
                 (yyval.dtype) = (yyvsp[0].dtype);
               }
#line 12395 "CParse/parser.c"
    break;

  case 330: /* def_args: EQUAL definetype LBRACKET  */
#line 7819 "CParse/parser.y"
                                           {
		 if (skip_balanced('[', ']') < 0) Exit(EXIT_FAILURE);
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).type = T_UNKNOWN;
		 (yyval.dtype).val = (yyvsp[-1].dtype).val;
		 Append((yyval.dtype).val, scanner_ccode);
		 Clear(scanner_ccode);
               }
#line 12408 "CParse/parser.c"
    break;

  case 331: /* def_args: EQUAL LBRACE  */
#line 7827 "CParse/parser.y"
                              {
		 if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewString(scanner_ccode);
		 (yyval.dtype).type = T_UNKNOWN;
	       }
#line 12419 "CParse/parser.c"
    break;

  case 332: /* def_args: %empty  */
#line 7833 "CParse/parser.y"
                        {
		 (yyval.dtype) = default_dtype;
                 (yyval.dtype).type = T_UNKNOWN;
               }
#line 12428 "CParse/parser.c"
    break;

  case 333: /* parameter_declarator: declarator def_args  */
#line 7839 "CParse/parser.y"
                                           {
                 (yyval.decl) = (yyvsp[-1].decl);
		 (yyval.decl).defarg = (yyvsp[0].dtype).val;
		 (yyval.decl).stringdefarg = (yyvsp[0].dtype).stringval;
		 (yyval.decl).numdefarg = (yyvsp[0].dtype).numval;
            }
#line 12439 "CParse/parser.c"
    break;

  case 334: /* parameter_declarator: unnamed_declarator def_args  */
#line 7845 "CParse/parser.y"
                                          {     /* swig4ada: 'abstract_declarator', of upstream. */
	      (yyval.decl) = (yyvsp[-1].decl);
	      (yyval.decl).defarg = (yyvsp[0].dtype).val;
	      (yyval.decl).stringdefarg = (yyvsp[0].dtype).stringval;
	      (yyval.decl).numdefarg = (yyvsp[0].dtype).numval;
            }
#line 12450 "CParse/parser.c"
    break;

  case 335: /* parameter_declarator: def_args  */
#line 7851 "CParse/parser.y"
                       {
	      (yyval.decl) = default_decl;
	      (yyval.decl).defarg = (yyvsp[0].dtype).val;
	      (yyval.decl).stringdefarg = (yyvsp[0].dtype).stringval;
	      (yyval.decl).numdefarg = (yyvsp[0].dtype).numval;
            }
#line 12461 "CParse/parser.c"
    break;

  case 336: /* parameter_declarator: direct_declarator LPAREN parms RPAREN qualifiers_exception_specification  */
#line 7859 "CParse/parser.y"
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
#line 12487 "CParse/parser.c"
    break;

  case 337: /* plain_declarator: declarator  */
#line 7882 "CParse/parser.y"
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
#line 12509 "CParse/parser.c"
    break;

  case 338: /* plain_declarator: unnamed_declarator  */
#line 7899 "CParse/parser.y"
                                 {     /* swig4ada: likewise. */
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
#line 12531 "CParse/parser.c"
    break;

  case 339: /* plain_declarator: direct_declarator LPAREN parms RPAREN cv_ref_qualifier  */
#line 7918 "CParse/parser.y"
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
#line 12555 "CParse/parser.c"
    break;

  case 340: /* plain_declarator: %empty  */
#line 7937 "CParse/parser.y"
                     {
	      (yyval.decl) = default_decl;
	    }
#line 12563 "CParse/parser.c"
    break;

  case 341: /* declarator: pointer notso_direct_declarator  */
#line 7942 "CParse/parser.y"
                                              {
              (yyval.decl) = (yyvsp[0].decl);
	      if ((yyval.decl).type) {
		SwigType_push((yyvsp[-1].type),(yyval.decl).type);
		Delete((yyval.decl).type);
	      }
	      (yyval.decl).type = (yyvsp[-1].type);
           }
#line 12576 "CParse/parser.c"
    break;

  case 342: /* declarator: pointer AND notso_direct_declarator  */
#line 7950 "CParse/parser.y"
                                                 {
              (yyval.decl) = (yyvsp[0].decl);
	      SwigType_add_reference((yyvsp[-2].type));
              if ((yyval.decl).type) {
		SwigType_push((yyvsp[-2].type),(yyval.decl).type);
		Delete((yyval.decl).type);
	      }
	      (yyval.decl).type = (yyvsp[-2].type);
           }
#line 12590 "CParse/parser.c"
    break;

  case 343: /* declarator: pointer LAND notso_direct_declarator  */
#line 7959 "CParse/parser.y"
                                                  {
              (yyval.decl) = (yyvsp[0].decl);
	      SwigType_add_rvalue_reference((yyvsp[-2].type));
              if ((yyval.decl).type) {
		SwigType_push((yyvsp[-2].type),(yyval.decl).type);
		Delete((yyval.decl).type);
	      }
	      (yyval.decl).type = (yyvsp[-2].type);
           }
#line 12604 "CParse/parser.c"
    break;

  case 344: /* declarator: direct_declarator  */
#line 7968 "CParse/parser.y"
                               {
              (yyval.decl) = (yyvsp[0].decl);
	      if (!(yyval.decl).type) (yyval.decl).type = NewStringEmpty();
           }
#line 12613 "CParse/parser.c"
    break;

  case 345: /* declarator: AND notso_direct_declarator  */
#line 7972 "CParse/parser.y"
                                         {
	     (yyval.decl) = (yyvsp[0].decl);
	     (yyval.decl).type = NewStringEmpty();
	     SwigType_add_reference((yyval.decl).type);
	     if ((yyvsp[0].decl).type) {
	       SwigType_push((yyval.decl).type,(yyvsp[0].decl).type);
	       Delete((yyvsp[0].decl).type);
	     }
           }
#line 12627 "CParse/parser.c"
    break;

  case 346: /* declarator: LAND notso_direct_declarator  */
#line 7981 "CParse/parser.y"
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
#line 12643 "CParse/parser.c"
    break;

  case 347: /* declarator: further_member_pointer notso_direct_declarator  */
#line 7992 "CParse/parser.y"
                                                            {     /* swig4ada: 'int C::**p', 'int C::* const &p'. */
	     (yyval.decl) = (yyvsp[0].decl);
	     if ((yyval.decl).type) {
	       SwigType_push((yyvsp[-1].type),(yyval.decl).type);
	       Delete((yyval.decl).type);
	     }
	     (yyval.decl).type = (yyvsp[-1].type);
	   }
#line 12656 "CParse/parser.c"
    break;

  case 348: /* declarator: idcolon DSTAR notso_direct_declarator  */
#line 8000 "CParse/parser.y"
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
#line 12672 "CParse/parser.c"
    break;

  case 349: /* declarator: pointer idcolon DSTAR notso_direct_declarator  */
#line 8011 "CParse/parser.y"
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
#line 12689 "CParse/parser.c"
    break;

  case 350: /* declarator: idcolon DSTAR type_qualifier notso_direct_declarator  */
#line 8026 "CParse/parser.y"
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
#line 12706 "CParse/parser.c"
    break;

  case 351: /* declarator: pointer idcolon DSTAR type_qualifier notso_direct_declarator  */
#line 8038 "CParse/parser.y"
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
#line 12724 "CParse/parser.c"
    break;

  case 352: /* declarator: pointer idcolon DSTAR AND notso_direct_declarator  */
#line 8051 "CParse/parser.y"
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
#line 12739 "CParse/parser.c"
    break;

  case 353: /* declarator: idcolon DSTAR AND notso_direct_declarator  */
#line 8061 "CParse/parser.y"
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
#line 12755 "CParse/parser.c"
    break;

  case 354: /* declarator: pointer ELLIPSIS notso_direct_declarator  */
#line 8075 "CParse/parser.y"
                                                       {
              (yyval.decl) = (yyvsp[0].decl);
	      if ((yyval.decl).type) {
		SwigType_push((yyvsp[-2].type),(yyval.decl).type);
		Delete((yyval.decl).type);
	      }
	      (yyval.decl).type = (yyvsp[-2].type);
	      SwigType_add_variadic((yyval.decl).type);
           }
#line 12769 "CParse/parser.c"
    break;

  case 355: /* declarator: pointer AND ELLIPSIS notso_direct_declarator  */
#line 8084 "CParse/parser.y"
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
#line 12784 "CParse/parser.c"
    break;

  case 356: /* declarator: pointer LAND ELLIPSIS notso_direct_declarator  */
#line 8094 "CParse/parser.y"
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
#line 12799 "CParse/parser.c"
    break;

  case 357: /* declarator: AND ELLIPSIS notso_direct_declarator  */
#line 8104 "CParse/parser.y"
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
#line 12814 "CParse/parser.c"
    break;

  case 358: /* declarator: LAND ELLIPSIS notso_direct_declarator  */
#line 8114 "CParse/parser.y"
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
#line 12831 "CParse/parser.c"
    break;

  case 359: /* declarator: idcolon DSTAR ELLIPSIS notso_direct_declarator  */
#line 8126 "CParse/parser.y"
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
#line 12848 "CParse/parser.c"
    break;

  case 360: /* declarator: pointer idcolon DSTAR ELLIPSIS notso_direct_declarator  */
#line 8138 "CParse/parser.y"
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
#line 12866 "CParse/parser.c"
    break;

  case 361: /* declarator: pointer idcolon DSTAR AND ELLIPSIS notso_direct_declarator  */
#line 8151 "CParse/parser.y"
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
#line 12882 "CParse/parser.c"
    break;

  case 362: /* declarator: pointer idcolon DSTAR LAND ELLIPSIS notso_direct_declarator  */
#line 8162 "CParse/parser.y"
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
#line 12898 "CParse/parser.c"
    break;

  case 363: /* declarator: idcolon DSTAR AND ELLIPSIS notso_direct_declarator  */
#line 8173 "CParse/parser.y"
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
#line 12915 "CParse/parser.c"
    break;

  case 364: /* declarator: idcolon DSTAR LAND ELLIPSIS notso_direct_declarator  */
#line 8185 "CParse/parser.y"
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
#line 12932 "CParse/parser.c"
    break;

  case 365: /* notso_direct_declarator: idcolon  */
#line 8199 "CParse/parser.y"
                                  {
                /* Note: This is non-standard C.  Template declarator is allowed to follow an identifier */
		 (yyval.decl) = default_decl;
                 (yyval.decl).id = Char((yyvsp[0].str));
                  }
#line 12942 "CParse/parser.c"
    break;

  case 366: /* notso_direct_declarator: NOT idcolon  */
#line 8204 "CParse/parser.y"
                                {
		  (yyval.decl) = default_decl;
                  (yyval.decl).id = Char(NewStringf("~%s",(yyvsp[0].str)));
                  }
#line 12951 "CParse/parser.c"
    break;

  case 367: /* notso_direct_declarator: LPAREN idcolon RPAREN  */
#line 8210 "CParse/parser.y"
                                         {
		  (yyval.decl) = default_decl;
                  (yyval.decl).id = Char((yyvsp[-1].str));
                  }
#line 12960 "CParse/parser.c"
    break;

  case 368: /* notso_direct_declarator: LPAREN pointer notso_direct_declarator RPAREN  */
#line 8222 "CParse/parser.y"
                                                                      {
		    (yyval.decl) = (yyvsp[-1].decl);
		    if ((yyval.decl).type) {
		      SwigType_push((yyvsp[-2].type),(yyval.decl).type);
		      Delete((yyval.decl).type);
		    }
		    (yyval.decl).type = (yyvsp[-2].type);
                  }
#line 12973 "CParse/parser.c"
    break;

  case 369: /* notso_direct_declarator: LPAREN idcolon DSTAR notso_direct_declarator RPAREN  */
#line 8230 "CParse/parser.y"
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
#line 12989 "CParse/parser.c"
    break;

  case 370: /* notso_direct_declarator: notso_direct_declarator LBRACKET RBRACKET  */
#line 8241 "CParse/parser.y"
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
#line 13005 "CParse/parser.c"
    break;

  case 371: /* notso_direct_declarator: notso_direct_declarator LBRACKET expr RBRACKET  */
#line 8252 "CParse/parser.y"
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
#line 13021 "CParse/parser.c"
    break;

  case 372: /* notso_direct_declarator: notso_direct_declarator LPAREN parms RPAREN  */
#line 8263 "CParse/parser.y"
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
#line 13043 "CParse/parser.c"
    break;

  case 373: /* direct_declarator: idcolon  */
#line 8282 "CParse/parser.y"
                            {
                /* Note: This is non-standard C.  Template declarator is allowed to follow an identifier */
		 (yyval.decl) = default_decl;
                 (yyval.decl).id = Char((yyvsp[0].str));
                  }
#line 13053 "CParse/parser.c"
    break;

  case 374: /* direct_declarator: NOT idcolon  */
#line 8288 "CParse/parser.y"
                                {
		  (yyval.decl) = default_decl;
                  (yyval.decl).id = Char(NewStringf("~%s",(yyvsp[0].str)));
                  }
#line 13062 "CParse/parser.c"
    break;

  case 375: /* direct_declarator: LPAREN pointer direct_declarator RPAREN  */
#line 8301 "CParse/parser.y"
                                                                {
		    (yyval.decl) = (yyvsp[-1].decl);
		    if ((yyval.decl).type) {
		      SwigType_push((yyvsp[-2].type),(yyval.decl).type);
		      Delete((yyval.decl).type);
		    }
		    (yyval.decl).type = (yyvsp[-2].type);
                  }
#line 13075 "CParse/parser.c"
    break;

  case 376: /* direct_declarator: LPAREN pointer direct_declarator type_qualifier RPAREN  */
#line 8313 "CParse/parser.y"
                                                                               {
		    (yyval.decl) = (yyvsp[-2].decl);
		    if ((yyval.decl).type) {
		      SwigType_push((yyval.decl).type,(yyvsp[-1].str));
		      SwigType_push((yyvsp[-3].type),(yyval.decl).type);
		      Delete((yyval.decl).type);
		    }
		    (yyval.decl).type = (yyvsp[-3].type);
                  }
#line 13089 "CParse/parser.c"
    break;

  case 377: /* direct_declarator: LPAREN AND direct_declarator RPAREN  */
#line 8322 "CParse/parser.y"
                                                            {
                    (yyval.decl) = (yyvsp[-1].decl);
		    if (!(yyval.decl).type) {
		      (yyval.decl).type = NewStringEmpty();
		    }
		    SwigType_add_reference((yyval.decl).type);
                  }
#line 13101 "CParse/parser.c"
    break;

  case 378: /* direct_declarator: LPAREN LAND direct_declarator RPAREN  */
#line 8329 "CParse/parser.y"
                                                             {
                    (yyval.decl) = (yyvsp[-1].decl);
		    if (!(yyval.decl).type) {
		      (yyval.decl).type = NewStringEmpty();
		    }
		    SwigType_add_rvalue_reference((yyval.decl).type);
                  }
#line 13113 "CParse/parser.c"
    break;

  case 379: /* direct_declarator: LPAREN idcolon DSTAR declarator RPAREN  */
#line 8336 "CParse/parser.y"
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
#line 13129 "CParse/parser.c"
    break;

  case 380: /* direct_declarator: LPAREN idcolon DSTAR type_qualifier declarator RPAREN  */
#line 8347 "CParse/parser.y"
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
#line 13146 "CParse/parser.c"
    break;

  case 381: /* direct_declarator: LPAREN idcolon DSTAR abstract_declarator RPAREN  */
#line 8359 "CParse/parser.y"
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
#line 13162 "CParse/parser.c"
    break;

  case 382: /* direct_declarator: LPAREN idcolon DSTAR type_qualifier abstract_declarator RPAREN  */
#line 8370 "CParse/parser.y"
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
#line 13179 "CParse/parser.c"
    break;

  case 383: /* direct_declarator: direct_declarator LBRACKET RBRACKET  */
#line 8382 "CParse/parser.y"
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
#line 13195 "CParse/parser.c"
    break;

  case 384: /* direct_declarator: direct_declarator LBRACKET expr RBRACKET  */
#line 8393 "CParse/parser.y"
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
#line 13211 "CParse/parser.c"
    break;

  case 385: /* direct_declarator: direct_declarator LPAREN parms RPAREN  */
#line 8404 "CParse/parser.y"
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
#line 13233 "CParse/parser.c"
    break;

  case 386: /* direct_declarator: OPERATOR ID LPAREN parms RPAREN  */
#line 8426 "CParse/parser.y"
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
#line 13249 "CParse/parser.c"
    break;

  case 387: /* abstract_declarator: pointer variadic_opt  */
#line 8439 "CParse/parser.y"
                                           {
		    (yyval.decl) = default_decl;
		    (yyval.decl).type = (yyvsp[-1].type);
		    if ((yyvsp[0].intvalue)) SwigType_add_variadic((yyval.decl).type);
                  }
#line 13259 "CParse/parser.c"
    break;

  case 388: /* abstract_declarator: pointer direct_abstract_declarator  */
#line 8444 "CParse/parser.y"
                                                       { 
                     (yyval.decl) = (yyvsp[0].decl);
                     SwigType_push((yyvsp[-1].type),(yyvsp[0].decl).type);
		     (yyval.decl).type = (yyvsp[-1].type);
		     Delete((yyvsp[0].decl).type);
                  }
#line 13270 "CParse/parser.c"
    break;

  case 389: /* abstract_declarator: pointer AND variadic_opt  */
#line 8450 "CParse/parser.y"
                                             {
		    (yyval.decl) = default_decl;
		    (yyval.decl).type = (yyvsp[-2].type);
		    SwigType_add_reference((yyval.decl).type);
		    if ((yyvsp[0].intvalue)) SwigType_add_variadic((yyval.decl).type);
		  }
#line 13281 "CParse/parser.c"
    break;

  case 390: /* abstract_declarator: pointer LAND variadic_opt  */
#line 8456 "CParse/parser.y"
                                              {
		    (yyval.decl) = default_decl;
		    (yyval.decl).type = (yyvsp[-2].type);
		    SwigType_add_rvalue_reference((yyval.decl).type);
		    if ((yyvsp[0].intvalue)) SwigType_add_variadic((yyval.decl).type);
		  }
#line 13292 "CParse/parser.c"
    break;

  case 391: /* abstract_declarator: pointer AND direct_abstract_declarator  */
#line 8462 "CParse/parser.y"
                                                           {
		    (yyval.decl) = (yyvsp[0].decl);
		    SwigType_add_reference((yyvsp[-2].type));
		    if ((yyval.decl).type) {
		      SwigType_push((yyvsp[-2].type),(yyval.decl).type);
		      Delete((yyval.decl).type);
		    }
		    (yyval.decl).type = (yyvsp[-2].type);
                  }
#line 13306 "CParse/parser.c"
    break;

  case 392: /* abstract_declarator: pointer LAND direct_abstract_declarator  */
#line 8471 "CParse/parser.y"
                                                            {
		    (yyval.decl) = (yyvsp[0].decl);
		    SwigType_add_rvalue_reference((yyvsp[-2].type));
		    if ((yyval.decl).type) {
		      SwigType_push((yyvsp[-2].type),(yyval.decl).type);
		      Delete((yyval.decl).type);
		    }
		    (yyval.decl).type = (yyvsp[-2].type);
                  }
#line 13320 "CParse/parser.c"
    break;

  case 394: /* abstract_declarator: AND direct_abstract_declarator  */
#line 8481 "CParse/parser.y"
                                                   {
		    (yyval.decl) = (yyvsp[0].decl);
		    (yyval.decl).type = NewStringEmpty();
		    SwigType_add_reference((yyval.decl).type);
		    if ((yyvsp[0].decl).type) {
		      SwigType_push((yyval.decl).type,(yyvsp[0].decl).type);
		      Delete((yyvsp[0].decl).type);
		    }
                  }
#line 13334 "CParse/parser.c"
    break;

  case 395: /* abstract_declarator: LAND direct_abstract_declarator  */
#line 8490 "CParse/parser.y"
                                                    {
		    (yyval.decl) = (yyvsp[0].decl);
		    (yyval.decl).type = NewStringEmpty();
		    SwigType_add_rvalue_reference((yyval.decl).type);
		    if ((yyvsp[0].decl).type) {
		      SwigType_push((yyval.decl).type,(yyvsp[0].decl).type);
		      Delete((yyvsp[0].decl).type);
		    }
                  }
#line 13348 "CParse/parser.c"
    break;

  case 396: /* abstract_declarator: AND variadic_opt  */
#line 8499 "CParse/parser.y"
                                     {
		    (yyval.decl) = default_decl;
                    (yyval.decl).type = NewStringEmpty();
		    SwigType_add_reference((yyval.decl).type);
		    if ((yyvsp[0].intvalue)) SwigType_add_variadic((yyval.decl).type);
                  }
#line 13359 "CParse/parser.c"
    break;

  case 397: /* abstract_declarator: LAND variadic_opt  */
#line 8505 "CParse/parser.y"
                                      {
		    (yyval.decl) = default_decl;
                    (yyval.decl).type = NewStringEmpty();
		    SwigType_add_rvalue_reference((yyval.decl).type);
		    if ((yyvsp[0].intvalue)) SwigType_add_variadic((yyval.decl).type);
                  }
#line 13370 "CParse/parser.c"
    break;

  case 398: /* abstract_declarator: idcolon DSTAR  */
#line 8511 "CParse/parser.y"
                                  { 
		    (yyval.decl) = default_decl;
		    (yyval.decl).type = NewStringEmpty();
                    SwigType_add_memberpointer((yyval.decl).type,(yyvsp[-1].str));
      	          }
#line 13380 "CParse/parser.c"
    break;

  case 399: /* abstract_declarator: idcolon DSTAR type_qualifier  */
#line 8516 "CParse/parser.y"
                                                 {
		    (yyval.decl) = default_decl;
		    (yyval.decl).type = NewStringEmpty();
		    SwigType_add_memberpointer((yyval.decl).type, (yyvsp[-2].str));
		    SwigType_push((yyval.decl).type, (yyvsp[0].str));
		  }
#line 13391 "CParse/parser.c"
    break;

  case 400: /* abstract_declarator: pointer idcolon DSTAR  */
#line 8522 "CParse/parser.y"
                                          { 
		    (yyval.decl) = default_decl;
		    SwigType *t = NewStringEmpty();
                    (yyval.decl).type = (yyvsp[-2].type);
		    SwigType_add_memberpointer(t,(yyvsp[-1].str));
		    SwigType_push((yyval.decl).type,t);
		    Delete(t);
                  }
#line 13404 "CParse/parser.c"
    break;

  case 401: /* abstract_declarator: pointer idcolon DSTAR direct_abstract_declarator  */
#line 8530 "CParse/parser.y"
                                                                     { 
		    (yyval.decl) = (yyvsp[0].decl);
		    SwigType_add_memberpointer((yyvsp[-3].type),(yyvsp[-2].str));
		    if ((yyval.decl).type) {
		      SwigType_push((yyvsp[-3].type),(yyval.decl).type);
		      Delete((yyval.decl).type);
		    }
		    (yyval.decl).type = (yyvsp[-3].type);
                  }
#line 13418 "CParse/parser.c"
    break;

  case 402: /* direct_abstract_declarator: direct_abstract_declarator LBRACKET RBRACKET  */
#line 8541 "CParse/parser.y"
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
#line 13434 "CParse/parser.c"
    break;

  case 403: /* direct_abstract_declarator: direct_abstract_declarator LBRACKET expr RBRACKET  */
#line 8552 "CParse/parser.y"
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
#line 13450 "CParse/parser.c"
    break;

  case 404: /* direct_abstract_declarator: LBRACKET RBRACKET  */
#line 8563 "CParse/parser.y"
                                      { 
		    (yyval.decl) = default_decl;
		    (yyval.decl).type = NewStringEmpty();
		    SwigType_add_array((yyval.decl).type,"");
                  }
#line 13460 "CParse/parser.c"
    break;

  case 405: /* direct_abstract_declarator: LBRACKET expr RBRACKET  */
#line 8568 "CParse/parser.y"
                                           { 
		    (yyval.decl) = default_decl;
		    (yyval.decl).type = NewStringEmpty();
		    SwigType_add_array((yyval.decl).type,(yyvsp[-1].dtype).val);
		  }
#line 13470 "CParse/parser.c"
    break;

  case 406: /* direct_abstract_declarator: LPAREN abstract_declarator RPAREN  */
#line 8573 "CParse/parser.y"
                                                      {
                    (yyval.decl) = (yyvsp[-1].decl);
		  }
#line 13478 "CParse/parser.c"
    break;

  case 407: /* direct_abstract_declarator: direct_abstract_declarator LPAREN parms RPAREN  */
#line 8576 "CParse/parser.y"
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
#line 13512 "CParse/parser.c"
    break;

  case 408: /* direct_abstract_declarator: direct_abstract_declarator LPAREN parms RPAREN cv_ref_qualifier  */
#line 8605 "CParse/parser.y"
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
#line 13535 "CParse/parser.c"
    break;

  case 409: /* direct_abstract_declarator: LPAREN parms RPAREN  */
#line 8623 "CParse/parser.y"
                                        {
		    (yyval.decl) = default_decl;
                    (yyval.decl).type = NewStringEmpty();
                    SwigType_add_function((yyval.decl).type,(yyvsp[-1].pl));
		    (yyval.decl).parms = (yyvsp[-1].pl);
		    (yyval.decl).have_parms = 1;
                  }
#line 13547 "CParse/parser.c"
    break;

  case 410: /* direct_abstract_declarator: LPAREN parms RPAREN cv_ref_qualifier  */
#line 8630 "CParse/parser.y"
                                                         {
		    /* swig4ada: the type of a member function, 'int (int) const'. */
		    (yyval.decl) = default_decl;
                    (yyval.decl).type = NewStringEmpty();
                    SwigType_add_function((yyval.decl).type,(yyvsp[-2].pl));
		    SwigType_push((yyval.decl).type, (yyvsp[0].dtype).qualifier);
		    (yyval.decl).parms = (yyvsp[-2].pl);
		    (yyval.decl).have_parms = 1;
                  }
#line 13561 "CParse/parser.c"
    break;

  case 411: /* pointer: pointer STAR type_qualifier  */
#line 8642 "CParse/parser.y"
                                             {
	     (yyval.type) = (yyvsp[-2].type);
             SwigType_add_pointer((yyval.type));
	     SwigType_push((yyval.type),(yyvsp[0].str));
           }
#line 13571 "CParse/parser.c"
    break;

  case 412: /* pointer: pointer STAR  */
#line 8647 "CParse/parser.y"
                              {
	     (yyval.type) = (yyvsp[-1].type);
	     SwigType_add_pointer((yyval.type));
	   }
#line 13580 "CParse/parser.c"
    break;

  case 413: /* pointer: STAR type_qualifier  */
#line 8651 "CParse/parser.y"
                                 {
	     (yyval.type) = NewStringEmpty();
	     SwigType_add_pointer((yyval.type));
	     SwigType_push((yyval.type),(yyvsp[0].str));
           }
#line 13590 "CParse/parser.c"
    break;

  case 414: /* pointer: STAR  */
#line 8656 "CParse/parser.y"
                  {
	     (yyval.type) = NewStringEmpty();
	     SwigType_add_pointer((yyval.type));
           }
#line 13599 "CParse/parser.c"
    break;

  case 415: /* further_member_pointer: idcolon DSTAR member_pointer_tail  */
#line 8666 "CParse/parser.y"
                                                           {
	     (yyval.type) = NewStringEmpty();
	     SwigType_add_memberpointer((yyval.type),(yyvsp[-2].str));
	     SwigType_push((yyval.type),(yyvsp[0].type));
	     Delete((yyvsp[0].type));
           }
#line 13610 "CParse/parser.c"
    break;

  case 416: /* further_member_pointer: pointer idcolon DSTAR member_pointer_tail  */
#line 8672 "CParse/parser.y"
                                                       {
	     (yyval.type) = (yyvsp[-3].type);
	     SwigType_add_memberpointer((yyval.type),(yyvsp[-2].str));
	     SwigType_push((yyval.type),(yyvsp[0].type));
	     Delete((yyvsp[0].type));
           }
#line 13621 "CParse/parser.c"
    break;

  case 418: /* member_pointer_tail: pointer AND  */
#line 8681 "CParse/parser.y"
                         {
	     (yyval.type) = (yyvsp[-1].type);
	     SwigType_add_reference((yyval.type));
           }
#line 13630 "CParse/parser.c"
    break;

  case 419: /* member_pointer_tail: type_qualifier AND  */
#line 8685 "CParse/parser.y"
                                {
	     (yyval.type) = (yyvsp[-1].str);
	     SwigType_add_reference((yyval.type));
           }
#line 13639 "CParse/parser.c"
    break;

  case 420: /* member_pointer_tail: type_qualifier pointer  */
#line 8689 "CParse/parser.y"
                                    {
	     (yyval.type) = (yyvsp[-1].str);
	     SwigType_push((yyval.type),(yyvsp[0].type));
	     Delete((yyvsp[0].type));
           }
#line 13649 "CParse/parser.c"
    break;

  case 421: /* member_pointer_tail: type_qualifier pointer AND  */
#line 8694 "CParse/parser.y"
                                        {
	     (yyval.type) = (yyvsp[-2].str);
	     SwigType_push((yyval.type),(yyvsp[-1].type));
	     SwigType_add_reference((yyval.type));
	     Delete((yyvsp[-1].type));
           }
#line 13660 "CParse/parser.c"
    break;

  case 423: /* unnamed_declarator: idcolon DSTAR AND  */
#line 8703 "CParse/parser.y"
                               {     /* 'int C::*&' */
	     (yyval.decl) = default_decl;
	     (yyval.decl).type = NewStringEmpty();
	     SwigType_add_memberpointer((yyval.decl).type,(yyvsp[-2].str));
	     SwigType_add_reference((yyval.decl).type);
           }
#line 13671 "CParse/parser.c"
    break;

  case 424: /* unnamed_declarator: pointer idcolon DSTAR AND  */
#line 8709 "CParse/parser.y"
                                       {
	     (yyval.decl) = default_decl;
	     (yyval.decl).type = (yyvsp[-3].type);
	     SwigType_add_memberpointer((yyval.decl).type,(yyvsp[-2].str));
	     SwigType_add_reference((yyval.decl).type);
           }
#line 13682 "CParse/parser.c"
    break;

  case 425: /* unnamed_declarator: idcolon DSTAR direct_abstract_declarator  */
#line 8715 "CParse/parser.y"
                                                      {     /* 'int C::* [3]' */
	     (yyval.decl) = (yyvsp[0].decl);
	     SwigType *t = NewStringEmpty();
	     SwigType_add_memberpointer(t,(yyvsp[-2].str));
	     SwigType_push(t,(yyval.decl).type);
	     Delete((yyval.decl).type);
	     (yyval.decl).type = t;
           }
#line 13695 "CParse/parser.c"
    break;

  case 426: /* unnamed_declarator: idcolon DSTAR type_qualifier direct_abstract_declarator  */
#line 8723 "CParse/parser.y"
                                                                     {
	     (yyval.decl) = (yyvsp[0].decl);
	     SwigType *t = NewStringEmpty();
	     SwigType_add_memberpointer(t,(yyvsp[-3].str));
	     SwigType_push(t,(yyvsp[-1].str));
	     SwigType_push(t,(yyval.decl).type);
	     Delete((yyval.decl).type);
	     (yyval.decl).type = t;
           }
#line 13709 "CParse/parser.c"
    break;

  case 427: /* unnamed_declarator: further_member_pointer  */
#line 8732 "CParse/parser.y"
                                    {
	     (yyval.decl) = default_decl;
	     (yyval.decl).type = (yyvsp[0].type);
           }
#line 13718 "CParse/parser.c"
    break;

  case 428: /* unnamed_declarator: further_member_pointer direct_abstract_declarator  */
#line 8736 "CParse/parser.y"
                                                               {
	     (yyval.decl) = (yyvsp[0].decl);
	     SwigType_push((yyvsp[-1].type),(yyval.decl).type);
	     Delete((yyval.decl).type);
	     (yyval.decl).type = (yyvsp[-1].type);
           }
#line 13729 "CParse/parser.c"
    break;

  case 429: /* cv_ref_qualifier: type_qualifier  */
#line 8745 "CParse/parser.y"
                                  {
		  (yyval.dtype).qualifier = (yyvsp[0].str);
	       }
#line 13737 "CParse/parser.c"
    break;

  case 430: /* cv_ref_qualifier: type_qualifier ref_qualifier  */
#line 8748 "CParse/parser.y"
                                              {
		  (yyval.dtype).qualifier = (yyvsp[-1].str);
		  (yyval.dtype).refqualifier = (yyvsp[0].str);
		  SwigType_push((yyval.dtype).qualifier, (yyvsp[0].str));
	       }
#line 13747 "CParse/parser.c"
    break;

  case 431: /* cv_ref_qualifier: ref_qualifier  */
#line 8753 "CParse/parser.y"
                               {
		  (yyval.dtype).qualifier = NewStringEmpty();
		  (yyval.dtype).refqualifier = (yyvsp[0].str);
		  SwigType_push((yyval.dtype).qualifier, (yyvsp[0].str));
	       }
#line 13757 "CParse/parser.c"
    break;

  case 432: /* ref_qualifier: AND  */
#line 8760 "CParse/parser.y"
                    {
	          (yyval.str) = NewStringEmpty();
	          SwigType_add_reference((yyval.str));
	       }
#line 13766 "CParse/parser.c"
    break;

  case 433: /* ref_qualifier: LAND  */
#line 8764 "CParse/parser.y"
                      {
	          (yyval.str) = NewStringEmpty();
	          SwigType_add_rvalue_reference((yyval.str));
	       }
#line 13775 "CParse/parser.c"
    break;

  case 434: /* type_qualifier: type_qualifier_raw  */
#line 8770 "CParse/parser.y"
                                    {
	          (yyval.str) = NewStringEmpty();
	          if ((yyvsp[0].id)) SwigType_add_qualifier((yyval.str),(yyvsp[0].id));
               }
#line 13784 "CParse/parser.c"
    break;

  case 435: /* type_qualifier: type_qualifier type_qualifier_raw  */
#line 8774 "CParse/parser.y"
                                                       {
		  (yyval.str) = (yyvsp[-1].str);
	          if ((yyvsp[0].id)) SwigType_add_qualifier((yyval.str),(yyvsp[0].id));
               }
#line 13793 "CParse/parser.c"
    break;

  case 436: /* type_qualifier_raw: CONST_QUAL  */
#line 8780 "CParse/parser.y"
                                 { (yyval.id) = "const"; }
#line 13799 "CParse/parser.c"
    break;

  case 437: /* type_qualifier_raw: VOLATILE  */
#line 8781 "CParse/parser.y"
                               { (yyval.id) = "volatile"; }
#line 13805 "CParse/parser.c"
    break;

  case 438: /* type_qualifier_raw: REGISTER  */
#line 8782 "CParse/parser.y"
                               { (yyval.id) = 0; }
#line 13811 "CParse/parser.c"
    break;

  case 439: /* type: rawtype  */
#line 8788 "CParse/parser.y"
                                    {
                   (yyval.type) = (yyvsp[0].type);
                   Replace((yyval.type),"typename ","", DOH_REPLACE_ANY);
                }
#line 13820 "CParse/parser.c"
    break;

  case 440: /* rawtype: type_qualifier type_right  */
#line 8794 "CParse/parser.y"
                                           {
                   (yyval.type) = (yyvsp[0].type);
	           qualify_type((yyval.type),(yyvsp[-1].str));
               }
#line 13829 "CParse/parser.c"
    break;

  case 442: /* rawtype: type_right type_qualifier  */
#line 8799 "CParse/parser.y"
                                           {
		  (yyval.type) = (yyvsp[-1].type);
	          qualify_type((yyval.type),(yyvsp[0].str));
	       }
#line 13838 "CParse/parser.c"
    break;

  case 443: /* rawtype: type_right CONSTEXPR  */
#line 8803 "CParse/parser.y"
                                      {
		  /* swig4ada: the specifiers of a declaration may come in any order, and 'constexpr' after the type is
		     as it is ahead of it. Upstream's grammar has it ahead alone, and took the other for a syntax error,
		     which ended the reading of the header. */
		  (yyval.type) = (yyvsp[-1].type);
		  constexpr_after_type = 1;
	       }
#line 13850 "CParse/parser.c"
    break;

  case 444: /* rawtype: type_qualifier type_right type_qualifier  */
#line 8810 "CParse/parser.y"
                                                                                            {
		  (yyval.type) = (yyvsp[-1].type);
	          qualify_type((yyval.type),(yyvsp[0].str));
	          qualify_type((yyval.type),(yyvsp[-2].str));
	       }
#line 13860 "CParse/parser.c"
    break;

  case 445: /* rawtype: rawtype ELLIPSIS  */
#line 8815 "CParse/parser.y"
                                      {
		  (yyval.type) = (yyvsp[-1].type);
		  SwigType_add_variadic((yyval.type));
	       }
#line 13869 "CParse/parser.c"
    break;

  case 449: /* type_right: c_enum_key idcolon  */
#line 8824 "CParse/parser.y"
                                    { (yyval.type) = NewStringf("enum %s", (yyvsp[0].str)); }
#line 13875 "CParse/parser.c"
    break;

  case 450: /* type_right: idcolon  */
#line 8826 "CParse/parser.y"
                                   {
		  (yyval.type) = (yyvsp[0].str);
               }
#line 13883 "CParse/parser.c"
    break;

  case 451: /* type_right: cpptype idcolon  */
#line 8829 "CParse/parser.y"
                                           {
		 (yyval.type) = NewStringf("%s %s", (yyvsp[-1].type), (yyvsp[0].str));
               }
#line 13891 "CParse/parser.c"
    break;

  case 453: /* @14: %empty  */
#line 8835 "CParse/parser.y"
                                      {
		 (yyval.str) = get_raw_text_balanced('(', ')');
		 if (!(yyval.str)) {     /* swig4ada: at the line of it, and not at the end of the input. */
		   Swig_error(cparse_file, cparse_line, "Missing ')'. Reached end of input.\n");
		   Exit(EXIT_FAILURE);
		 }
	       }
#line 13903 "CParse/parser.c"
    break;

  case 454: /* @15: %empty  */
#line 8841 "CParse/parser.y"
                                 {
		 (yyval.intvalue) = bracket_depth();     /* swig4ada */
	       }
#line 13911 "CParse/parser.c"
    break;

  case 455: /* decltype: DECLTYPE LPAREN @14 @15 decltypeexpr  */
#line 8843 "CParse/parser.y"
                              {
		 String *expr = (yyvsp[-2].str);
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
#line 13929 "CParse/parser.c"
    break;

  case 456: /* decltypeexpr: expr RPAREN  */
#line 8858 "CParse/parser.y"
                             {
		 (yyval.type) = deduce_type(&(yyvsp[-1].dtype));
	       }
#line 13937 "CParse/parser.c"
    break;

  case 457: /* decltypeexpr: error  */
#line 8861 "CParse/parser.y"
                       {
		 /* Avoid a parse error if we can't parse the expression
		  * decltype() is applied to.
		  *
		  * Set $$ to 0 here to trigger the decltype rule above to
		  * issue a warning.
		  *
		  * swig4ada: what is passed over ends with the bracket which closes that of 'decltype', whose depth is below this
		  * rule on the stack. Upstream read up to the next closing bracket, and then on to the one which closed another.
		  */
		 (yyval.type) = 0;
		 if (skip_to_bracket_depth((yyvsp[-1].intvalue)) < 0) Exit(EXIT_FAILURE);
		 yyclearin;
		 yyerrok;
	       }
#line 13957 "CParse/parser.c"
    break;

  case 458: /* primitive_type: primitive_type_list  */
#line 8878 "CParse/parser.y"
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
#line 13986 "CParse/parser.c"
    break;

  case 460: /* primitive_type_list: type_specifier primitive_type_list  */
#line 8905 "CParse/parser.y"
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
#line 14042 "CParse/parser.c"
    break;

  case 461: /* type_specifier: TYPE_INT  */
#line 8959 "CParse/parser.y"
                          { 
		    (yyval.ptype).type = NewString("int");
                    (yyval.ptype).us = 0;
               }
#line 14051 "CParse/parser.c"
    break;

  case 462: /* type_specifier: TYPE_SHORT  */
#line 8963 "CParse/parser.y"
                            { 
                    (yyval.ptype).type = NewString("short");
                    (yyval.ptype).us = 0;
                }
#line 14060 "CParse/parser.c"
    break;

  case 463: /* type_specifier: TYPE_LONG  */
#line 8967 "CParse/parser.y"
                           { 
                    (yyval.ptype).type = NewString("long");
                    (yyval.ptype).us = 0;
                }
#line 14069 "CParse/parser.c"
    break;

  case 464: /* type_specifier: TYPE_CHAR  */
#line 8971 "CParse/parser.y"
                           { 
                    (yyval.ptype).type = NewString("char");
                    (yyval.ptype).us = 0;
                }
#line 14078 "CParse/parser.c"
    break;

  case 465: /* type_specifier: TYPE_WCHAR  */
#line 8975 "CParse/parser.y"
                            { 
                    (yyval.ptype).type = NewString("wchar_t");
                    (yyval.ptype).us = 0;
                }
#line 14087 "CParse/parser.c"
    break;

  case 466: /* type_specifier: TYPE_FLOAT  */
#line 8979 "CParse/parser.y"
                            { 
                    (yyval.ptype).type = NewString("float");
                    (yyval.ptype).us = 0;
                }
#line 14096 "CParse/parser.c"
    break;

  case 467: /* type_specifier: TYPE_DOUBLE  */
#line 8983 "CParse/parser.y"
                             { 
                    (yyval.ptype).type = NewString("double");
                    (yyval.ptype).us = 0;
                }
#line 14105 "CParse/parser.c"
    break;

  case 468: /* type_specifier: TYPE_SIGNED  */
#line 8987 "CParse/parser.y"
                             { 
                    (yyval.ptype).us = NewString("signed");
                    (yyval.ptype).type = 0;
                }
#line 14114 "CParse/parser.c"
    break;

  case 469: /* type_specifier: TYPE_UNSIGNED  */
#line 8991 "CParse/parser.y"
                               { 
                    (yyval.ptype).us = NewString("unsigned");
                    (yyval.ptype).type = 0;
                }
#line 14123 "CParse/parser.c"
    break;

  case 470: /* type_specifier: TYPE_COMPLEX  */
#line 8995 "CParse/parser.y"
                              { 
                    (yyval.ptype).type = NewString("_Complex");
                    (yyval.ptype).us = 0;
                }
#line 14132 "CParse/parser.c"
    break;

  case 471: /* type_specifier: TYPE_NON_ISO_INT8  */
#line 8999 "CParse/parser.y"
                                   { 
                    (yyval.ptype).type = NewString("__int8");
                    (yyval.ptype).us = 0;
                }
#line 14141 "CParse/parser.c"
    break;

  case 472: /* type_specifier: TYPE_NON_ISO_INT16  */
#line 9003 "CParse/parser.y"
                                    { 
                    (yyval.ptype).type = NewString("__int16");
                    (yyval.ptype).us = 0;
                }
#line 14150 "CParse/parser.c"
    break;

  case 473: /* type_specifier: TYPE_NON_ISO_INT32  */
#line 9007 "CParse/parser.y"
                                    { 
                    (yyval.ptype).type = NewString("__int32");
                    (yyval.ptype).us = 0;
                }
#line 14159 "CParse/parser.c"
    break;

  case 474: /* type_specifier: TYPE_NON_ISO_INT64  */
#line 9011 "CParse/parser.y"
                                    { 
                    (yyval.ptype).type = NewString("__int64");
                    (yyval.ptype).us = 0;
                }
#line 14168 "CParse/parser.c"
    break;

  case 479: /* deleted_definition: DELETE_KW  */
#line 9026 "CParse/parser.y"
                               {
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = NewString("delete");
		  (yyval.dtype).type = T_STRING;
		}
#line 14178 "CParse/parser.c"
    break;

  case 480: /* explicit_default: DEFAULT  */
#line 9034 "CParse/parser.y"
                           {
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = NewString("default");
		  (yyval.dtype).type = T_STRING;
		}
#line 14188 "CParse/parser.c"
    break;

  case 482: /* ename: %empty  */
#line 9044 "CParse/parser.y"
                         { (yyval.id) = 0; }
#line 14194 "CParse/parser.c"
    break;

  case 489: /* enumlist: enumlist_item  */
#line 9069 "CParse/parser.y"
                                {
		  Setattr((yyvsp[0].node),"_last",(yyvsp[0].node));
		  (yyval.node) = (yyvsp[0].node);
		}
#line 14203 "CParse/parser.c"
    break;

  case 490: /* enumlist: enumlist_item DOXYGENPOSTSTRING  */
#line 9073 "CParse/parser.y"
                                                  {
		  Setattr((yyvsp[-1].node),"_last",(yyvsp[-1].node));
		  set_comment((yyvsp[-1].node), (yyvsp[0].str));
		  (yyval.node) = (yyvsp[-1].node);
		}
#line 14213 "CParse/parser.c"
    break;

  case 491: /* enumlist: enumlist_item DOXYGENSTRING  */
#line 9078 "CParse/parser.y"
                                              {
		  Setattr((yyvsp[-1].node), "_last", (yyvsp[-1].node));
		  /* Misplaced doxygen string, attach it to previous parameter, like Doxygen does */
		  set_comment((yyvsp[-1].node), (yyvsp[0].str));
		  (yyval.node) = (yyvsp[-1].node);
		}
#line 14224 "CParse/parser.c"
    break;

  case 492: /* enumlist: enumlist_item COMMA enumlist  */
#line 9084 "CParse/parser.y"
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
#line 14239 "CParse/parser.c"
    break;

  case 493: /* enumlist: enumlist_item DOXYGENPOSTSTRING COMMA enumlist  */
#line 9094 "CParse/parser.y"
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
#line 14255 "CParse/parser.c"
    break;

  case 494: /* enumlist: enumlist_item COMMA DOXYGENPOSTSTRING enumlist  */
#line 9105 "CParse/parser.y"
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
#line 14271 "CParse/parser.c"
    break;

  case 495: /* enumlist: optional_ignored_defines  */
#line 9116 "CParse/parser.y"
                                           {
		  (yyval.node) = 0;
		}
#line 14279 "CParse/parser.c"
    break;

  case 496: /* enumlist_item: optional_ignored_defines edecl_with_dox optional_ignored_defines  */
#line 9121 "CParse/parser.y"
                                                                                   {
		  (yyval.node) = (yyvsp[-1].node);
		}
#line 14287 "CParse/parser.c"
    break;

  case 498: /* edecl_with_dox: DOXYGENSTRING edecl  */
#line 9127 "CParse/parser.y"
                                      {
		  (yyval.node) = (yyvsp[0].node);
		  set_comment((yyvsp[0].node), (yyvsp[-1].str));
		}
#line 14296 "CParse/parser.c"
    break;

  case 499: /* edecl: identifier  */
#line 9133 "CParse/parser.y"
                             {
		   SwigType *type = NewSwigType(T_INT);
		   (yyval.node) = new_node("enumitem");
		   Setattr((yyval.node),"name",(yyvsp[0].id));
		   Setattr((yyval.node),"type",type);
		   SetFlag((yyval.node),"feature:immutable");
		   Delete(type);
		 }
#line 14309 "CParse/parser.c"
    break;

  case 500: /* edecl: identifier EQUAL optional_enum_value_defines etype  */
#line 9141 "CParse/parser.y"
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
#line 14331 "CParse/parser.c"
    break;

  case 501: /* etype: expr  */
#line 9160 "CParse/parser.y"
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
#line 14350 "CParse/parser.c"
    break;

  case 503: /* expr: type  */
#line 9179 "CParse/parser.y"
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
#line 14386 "CParse/parser.c"
    break;

  case 504: /* exprmem: idcolon ARROW ID  */
#line 9213 "CParse/parser.y"
                                  {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s->%s", (yyvsp[-2].str), (yyvsp[0].id));
	       }
#line 14395 "CParse/parser.c"
    break;

  case 505: /* exprmem: exprmem ARROW ID  */
#line 9217 "CParse/parser.y"
                                      {
		 (yyval.dtype) = (yyvsp[-2].dtype);
		 Printf((yyval.dtype).val, "->%s", (yyvsp[0].id));
	       }
#line 14404 "CParse/parser.c"
    break;

  case 506: /* exprmem: idcolon PERIOD ID  */
#line 9221 "CParse/parser.y"
                                   {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s.%s", (yyvsp[-2].str), (yyvsp[0].id));
	       }
#line 14413 "CParse/parser.c"
    break;

  case 507: /* exprmem: exprmem PERIOD ID  */
#line 9225 "CParse/parser.y"
                                       {
		 (yyval.dtype) = (yyvsp[-2].dtype);
		 Printf((yyval.dtype).val, ".%s", (yyvsp[0].id));
	       }
#line 14422 "CParse/parser.c"
    break;

  case 508: /* exprmem: exprmem LPAREN  */
#line 9229 "CParse/parser.y"
                                    {
		 if (skip_balanced('(', ')') < 0) Exit(EXIT_FAILURE);
		 (yyval.dtype) = (yyvsp[-1].dtype);
		 append_expr_from_scanner((yyval.dtype).val);
	       }
#line 14432 "CParse/parser.c"
    break;

  case 509: /* exprmem: LAMBDA  */
#line 9234 "CParse/parser.y"
                        {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).type = T_UNKNOWN;
		 (yyval.dtype).val = NewString((yyvsp[0].id));
	       }
#line 14442 "CParse/parser.c"
    break;

  case 510: /* exprmem: NAMED_CAST less_valparms_greater LPAREN  */
#line 9239 "CParse/parser.y"
                                                         {
		 /* swig4ada: upstream takes 'static_cast<int>' for a type, and in the arguments of a template, where a type may
		  * stand, 'static_cast<int> (3)' for a function which returns it. */
		 String *cast = NewStringf("%s%s", (yyvsp[-2].id), (yyvsp[-1].str));
		 String *qty = Swig_symbol_type_qualify(cast, 0);
		 if (skip_balanced('(', ')') < 0) Exit(EXIT_FAILURE);
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).type = T_UNKNOWN;
		 (yyval.dtype).val = SwigType_namestr(qty);
		 append_expr_from_scanner((yyval.dtype).val);
		 Delete(qty);
		 Delete(cast);
		 Delete((yyvsp[-1].str));
	       }
#line 14461 "CParse/parser.c"
    break;

  case 511: /* exprmem: type LPAREN  */
#line 9253 "CParse/parser.y"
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
#line 14491 "CParse/parser.c"
    break;

  case 512: /* exprmem: type LBRACE  */
#line 9278 "CParse/parser.y"
                             {
		 /* swig4ada: 'Cmp {}', 'long {3}'. As upstream has it since 4.6.0. */
		 String *qty;
		 if (skip_balanced('{', '}') < 0) Exit(EXIT_FAILURE);
		 (yyval.dtype) = default_dtype;
		 qty = Swig_symbol_type_qualify((yyvsp[-1].type), 0);
		 if (SwigType_istemplate(qty)) {
		   String *nstr = SwigType_namestr(qty);
		   Delete(qty);
		   qty = nstr;
		 }
		 (yyval.dtype).type = SwigType_type(qty);
		 if ((yyval.dtype).type == T_USER) (yyval.dtype).type = T_UNKNOWN;
		 (yyval.dtype).val = qty;
		 append_expr_from_scanner((yyval.dtype).val);
	       }
#line 14512 "CParse/parser.c"
    break;

  case 515: /* constraint_or: constraint_or LOR constraint_and  */
#line 9321 "CParse/parser.y"
                                                  {
                    (yyval.node) = Constraint_combine("or", (yyvsp[-2].node), (yyvsp[0].node));
                 }
#line 14520 "CParse/parser.c"
    break;

  case 517: /* constraint_and: constraint_and LAND constraint_primary  */
#line 9327 "CParse/parser.y"
                                                        {
                    (yyval.node) = Constraint_combine("and", (yyvsp[-2].node), (yyvsp[0].node));
                 }
#line 14528 "CParse/parser.c"
    break;

  case 518: /* constraint_primary: idcolon  */
#line 9332 "CParse/parser.y"
                             {
                    /* idcolon's value is a SwigType encoded concept-id (e.g. 'AllNumeric<(T,v.Rest)>'),
                       so it lives on a "type" attribute, not "name". */
                    (yyval.node) = Constraint_new_atom("concept-id");
                    Setattr((yyval.node), "type", (yyvsp[0].str));
                 }
#line 14539 "CParse/parser.c"
    break;

  case 519: /* @16: %empty  */
#line 9338 "CParse/parser.y"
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
#line 14559 "CParse/parser.c"
    break;

  case 520: /* constraint_primary: LPAREN @16  */
#line 9352 "CParse/parser.y"
                         {
                    (yyval.node) = (yyvsp[0].node);
                 }
#line 14567 "CParse/parser.c"
    break;

  case 521: /* constraint_primary: requires_expression  */
#line 9355 "CParse/parser.y"
                                     {
                    (yyval.node) = Constraint_new_atom("requires-expression");
                    appendChild((yyval.node), (yyvsp[0].node));
                 }
#line 14576 "CParse/parser.c"
    break;

  case 522: /* requires_expression: REQUIRES requirement_parameter_list_opt requirement_body  */
#line 9361 "CParse/parser.y"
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
#line 14596 "CParse/parser.c"
    break;

  case 523: /* requirement_parameter_list_opt: LPAREN parms RPAREN  */
#line 9378 "CParse/parser.y"
                                                     {
                    (yyval.pl) = (yyvsp[-1].pl);
                 }
#line 14604 "CParse/parser.c"
    break;

  case 524: /* requirement_parameter_list_opt: %empty  */
#line 9381 "CParse/parser.y"
                        {
                    (yyval.pl) = 0;
                 }
#line 14612 "CParse/parser.c"
    break;

  case 525: /* requirement_body: LBRACE  */
#line 9386 "CParse/parser.y"
                          {
                    if (skip_balanced('{', '}') < 0) Exit(EXIT_FAILURE);
                    (yyval.node) = parse_requirement_seq(scanner_ccode);
                 }
#line 14621 "CParse/parser.c"
    break;

  case 528: /* exprsimple: string  */
#line 9395 "CParse/parser.y"
                        {
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).stringval = (yyvsp[0].str);
		  (yyval.dtype).val = NewStringf("\"%(escape)s\"", (yyvsp[0].str));
		  (yyval.dtype).type = T_STRING;
	       }
#line 14632 "CParse/parser.c"
    break;

  case 529: /* exprsimple: wstring  */
#line 9401 "CParse/parser.y"
                         {
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).stringval = (yyvsp[0].str);
		  (yyval.dtype).val = NewStringf("L\"%(escape)s\"", (yyvsp[0].str));
		  (yyval.dtype).type = T_WSTRING;
	       }
#line 14643 "CParse/parser.c"
    break;

  case 530: /* exprsimple: CHARCONST  */
#line 9407 "CParse/parser.y"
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
#line 14661 "CParse/parser.c"
    break;

  case 531: /* exprsimple: WCHARCONST  */
#line 9420 "CParse/parser.y"
                            {
		  /* swig4ada: the literal is written with its own prefix ('u', 'U', 'u8'), where upstream writes each as
		   * 'L'...'': the Ada module tells a character of UTF-16 or of UTF-32 from a wide one by it. */
		  String *prefix = Getmeta((yyvsp[0].str), "prefix");
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).stringval = (yyvsp[0].str);
		  (yyval.dtype).val = NewStringf("%s'%(escape)s'", (prefix && Len(prefix)) ? Char(prefix) : "L", (yyvsp[0].str));
		  (yyval.dtype).type = T_WCHAR;
	       }
#line 14675 "CParse/parser.c"
    break;

  case 532: /* exprsimple: SIZEOF LPAREN  */
#line 9435 "CParse/parser.y"
                               {
		  if (skip_balanced('(', ')') < 0) Exit(EXIT_FAILURE);
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = NewString("sizeof");
		  append_expr_from_scanner((yyval.dtype).val);
		  (yyval.dtype).type = T_ULONG;
               }
#line 14687 "CParse/parser.c"
    break;

  case 533: /* exprsimple: ALIGNOF LPAREN  */
#line 9443 "CParse/parser.y"
                                {
		  if (skip_balanced('(', ')') < 0) Exit(EXIT_FAILURE);
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = NewString("alignof");
		  append_expr_from_scanner((yyval.dtype).val);
		  (yyval.dtype).type = T_ULONG;
	       }
#line 14699 "CParse/parser.c"
    break;

  case 534: /* exprsimple: NOEXCEPT LPAREN  */
#line 9451 "CParse/parser.y"
                                 {
		  if (skip_balanced('(', ')') < 0) Exit(EXIT_FAILURE);
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = NewString("noexcept");
		  append_expr_from_scanner((yyval.dtype).val);
		  (yyval.dtype).type = T_BOOL;
	       }
#line 14711 "CParse/parser.c"
    break;

  case 535: /* exprsimple: SIZEOF ELLIPSIS LPAREN identifier RPAREN  */
#line 9458 "CParse/parser.y"
                                                          {
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = NewStringf("sizeof...(%s)", (yyvsp[-1].id));
		  (yyval.dtype).type = T_ULONG;
               }
#line 14721 "CParse/parser.c"
    break;

  case 536: /* exprsimple: SIZEOF exprsimple  */
#line 9468 "CParse/parser.y"
                                       {
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = NewStringf("sizeof(%s)", (yyvsp[0].dtype).val);
		  (yyval.dtype).type = T_ULONG;
	       }
#line 14731 "CParse/parser.c"
    break;

  case 539: /* valexpr: requires_expression  */
#line 9486 "CParse/parser.y"
                                     {
		    (yyval.dtype) = default_dtype;
		    (yyval.dtype).val = NewString("");
		    (yyval.dtype).type = T_BOOL;
		    Delete((yyvsp[0].node));
	       }
#line 14742 "CParse/parser.c"
    break;

  case 540: /* valexpr: LPAREN expr RPAREN  */
#line 9494 "CParse/parser.y"
                                                {
	            (yyval.dtype) = default_dtype;
		    (yyval.dtype).val = NewStringf("(%s)",(yyvsp[-1].dtype).val);
		    (yyval.dtype).stringval = Copy((yyvsp[-1].dtype).stringval);
		    (yyval.dtype).numval = Copy((yyvsp[-1].dtype).numval);
		    (yyval.dtype).type = (yyvsp[-1].dtype).type;
		    (yyval.dtype).standard_type = (yyvsp[-1].dtype).standard_type;     /* swig4ada */
	       }
#line 14755 "CParse/parser.c"
    break;

  case 541: /* valexpr: LPAREN expr RPAREN expr  */
#line 9505 "CParse/parser.y"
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
#line 14799 "CParse/parser.c"
    break;

  case 542: /* valexpr: LPAREN expr pointer RPAREN expr  */
#line 9544 "CParse/parser.y"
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
#line 14814 "CParse/parser.c"
    break;

  case 543: /* valexpr: LPAREN expr AND RPAREN expr  */
#line 9554 "CParse/parser.y"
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
#line 14829 "CParse/parser.c"
    break;

  case 544: /* valexpr: LPAREN expr LAND RPAREN expr  */
#line 9564 "CParse/parser.y"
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
#line 14844 "CParse/parser.c"
    break;

  case 545: /* valexpr: LPAREN expr pointer AND RPAREN expr  */
#line 9574 "CParse/parser.y"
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
#line 14860 "CParse/parser.c"
    break;

  case 546: /* valexpr: LPAREN expr pointer LAND RPAREN expr  */
#line 9585 "CParse/parser.y"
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
#line 14876 "CParse/parser.c"
    break;

  case 547: /* valexpr: AND expr  */
#line 9596 "CParse/parser.y"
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
#line 14902 "CParse/parser.c"
    break;

  case 548: /* valexpr: STAR expr  */
#line 9617 "CParse/parser.y"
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
#line 14928 "CParse/parser.c"
    break;

  case 559: /* exprcompound: expr PLUS expr  */
#line 9652 "CParse/parser.y"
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
#line 14944 "CParse/parser.c"
    break;

  case 560: /* exprcompound: expr MINUS expr  */
#line 9663 "CParse/parser.y"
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
#line 14960 "CParse/parser.c"
    break;

  case 561: /* exprcompound: expr STAR expr  */
#line 9674 "CParse/parser.y"
                                          {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s*%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
	       }
#line 14970 "CParse/parser.c"
    break;

  case 562: /* exprcompound: expr SLASH expr  */
#line 9679 "CParse/parser.y"
                                           {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s/%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
	       }
#line 14980 "CParse/parser.c"
    break;

  case 563: /* exprcompound: expr MODULO expr  */
#line 9684 "CParse/parser.y"
                                            {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s%%%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
	       }
#line 14990 "CParse/parser.c"
    break;

  case 564: /* exprcompound: expr AND expr  */
#line 9689 "CParse/parser.y"
                                         {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s&%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
	       }
#line 15000 "CParse/parser.c"
    break;

  case 565: /* exprcompound: expr OR expr  */
#line 9694 "CParse/parser.y"
                                        {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s|%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
	       }
#line 15010 "CParse/parser.c"
    break;

  case 566: /* exprcompound: expr XOR expr  */
#line 9699 "CParse/parser.y"
                                         {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s^%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
	       }
#line 15020 "CParse/parser.c"
    break;

  case 567: /* exprcompound: expr LSHIFT expr  */
#line 9704 "CParse/parser.y"
                                            {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s << %s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 15030 "CParse/parser.c"
    break;

  case 568: /* exprcompound: expr RSHIFT expr  */
#line 9709 "CParse/parser.y"
                                            {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s >> %s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 15040 "CParse/parser.c"
    break;

  case 569: /* exprcompound: expr LAND expr  */
#line 9714 "CParse/parser.y"
                                          {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s&&%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 15050 "CParse/parser.c"
    break;

  case 570: /* exprcompound: expr STAR_OPERATOR expr  */
#line 9719 "CParse/parser.y"
                                                   {     /* swig4ada: one which may not be taken for a pointer, and the next two. */
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s*%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
	       }
#line 15060 "CParse/parser.c"
    break;

  case 571: /* exprcompound: expr AND_OPERATOR expr  */
#line 9724 "CParse/parser.y"
                                                  {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s&%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
	       }
#line 15070 "CParse/parser.c"
    break;

  case 572: /* exprcompound: expr LAND_OPERATOR expr  */
#line 9729 "CParse/parser.y"
                                                   {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s&&%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 15080 "CParse/parser.c"
    break;

  case 573: /* exprcompound: expr LOR expr  */
#line 9734 "CParse/parser.y"
                                         {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s||%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 15090 "CParse/parser.c"
    break;

  case 574: /* exprcompound: expr EQUALTO expr  */
#line 9739 "CParse/parser.y"
                                             {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s==%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 15100 "CParse/parser.c"
    break;

  case 575: /* exprcompound: expr NOTEQUALTO expr  */
#line 9744 "CParse/parser.y"
                                                {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s!=%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 15110 "CParse/parser.c"
    break;

  case 576: /* exprcompound: LPAREN expr GREATERTHAN expr RPAREN  */
#line 9753 "CParse/parser.y"
                                                               {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("(%s > %s)", (yyvsp[-3].dtype).val, (yyvsp[-1].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 15120 "CParse/parser.c"
    break;

  case 577: /* exprcompound: LPAREN exprsimple LESSTHAN expr RPAREN  */
#line 9764 "CParse/parser.y"
                                                                  {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("(%s < %s)", (yyvsp[-3].dtype).val, (yyvsp[-1].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 15130 "CParse/parser.c"
    break;

  case 578: /* exprcompound: expr GREATERTHAN_OPERATOR expr  */
#line 9769 "CParse/parser.y"
                                                          {     /* swig4ada: and the next. */
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s > %s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 15140 "CParse/parser.c"
    break;

  case 579: /* exprcompound: expr LESSTHAN_OPERATOR expr  */
#line 9774 "CParse/parser.y"
                                                       {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s < %s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 15150 "CParse/parser.c"
    break;

  case 580: /* exprcompound: expr GREATERTHANOREQUALTO expr  */
#line 9779 "CParse/parser.y"
                                                          {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s >= %s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 15160 "CParse/parser.c"
    break;

  case 581: /* exprcompound: expr LESSTHANOREQUALTO expr  */
#line 9784 "CParse/parser.y"
                                                       {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s <= %s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 15170 "CParse/parser.c"
    break;

  case 582: /* exprcompound: expr PLUS ELLIPSIS  */
#line 9801 "CParse/parser.y"
                                         {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s+...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 15180 "CParse/parser.c"
    break;

  case 583: /* exprcompound: expr MINUS ELLIPSIS  */
#line 9806 "CParse/parser.y"
                                          {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s-...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 15190 "CParse/parser.c"
    break;

  case 584: /* exprcompound: expr STAR ELLIPSIS  */
#line 9811 "CParse/parser.y"
                                         {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s*...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 15200 "CParse/parser.c"
    break;

  case 585: /* exprcompound: expr SLASH ELLIPSIS  */
#line 9816 "CParse/parser.y"
                                          {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s/...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 15210 "CParse/parser.c"
    break;

  case 586: /* exprcompound: expr MODULO ELLIPSIS  */
#line 9821 "CParse/parser.y"
                                           {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s%%...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 15220 "CParse/parser.c"
    break;

  case 587: /* exprcompound: expr AND ELLIPSIS  */
#line 9826 "CParse/parser.y"
                                        {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s&...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 15230 "CParse/parser.c"
    break;

  case 588: /* exprcompound: expr OR ELLIPSIS  */
#line 9831 "CParse/parser.y"
                                       {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s|...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 15240 "CParse/parser.c"
    break;

  case 589: /* exprcompound: expr XOR ELLIPSIS  */
#line 9836 "CParse/parser.y"
                                        {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s^...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 15250 "CParse/parser.c"
    break;

  case 590: /* exprcompound: expr LSHIFT ELLIPSIS  */
#line 9841 "CParse/parser.y"
                                           {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s << ...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 15260 "CParse/parser.c"
    break;

  case 591: /* exprcompound: expr RSHIFT ELLIPSIS  */
#line 9846 "CParse/parser.y"
                                           {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s >> ...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 15270 "CParse/parser.c"
    break;

  case 592: /* exprcompound: expr LAND ELLIPSIS  */
#line 9851 "CParse/parser.y"
                                         {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s&&...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 15280 "CParse/parser.c"
    break;

  case 593: /* exprcompound: expr LOR ELLIPSIS  */
#line 9856 "CParse/parser.y"
                                        {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s||...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 15290 "CParse/parser.c"
    break;

  case 594: /* exprcompound: expr EQUALTO ELLIPSIS  */
#line 9861 "CParse/parser.y"
                                            {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s==...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 15300 "CParse/parser.c"
    break;

  case 595: /* exprcompound: expr NOTEQUALTO ELLIPSIS  */
#line 9866 "CParse/parser.y"
                                               {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s!=...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 15310 "CParse/parser.c"
    break;

  case 596: /* exprcompound: LPAREN expr GREATERTHAN ELLIPSIS RPAREN  */
#line 9875 "CParse/parser.y"
                                                              {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("(%s > ...)", (yyvsp[-3].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 15320 "CParse/parser.c"
    break;

  case 597: /* exprcompound: LPAREN exprsimple LESSTHAN ELLIPSIS RPAREN  */
#line 9885 "CParse/parser.y"
                                                                 {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("(%s < %s)", (yyvsp[-3].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 15330 "CParse/parser.c"
    break;

  case 598: /* exprcompound: expr GREATERTHAN_OPERATOR ELLIPSIS  */
#line 9890 "CParse/parser.y"
                                                         {     /* swig4ada: and the next. */
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s > ...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 15340 "CParse/parser.c"
    break;

  case 599: /* exprcompound: expr LESSTHAN_OPERATOR ELLIPSIS  */
#line 9895 "CParse/parser.y"
                                                      {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s < ...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 15350 "CParse/parser.c"
    break;

  case 600: /* exprcompound: expr GREATERTHANOREQUALTO ELLIPSIS  */
#line 9900 "CParse/parser.y"
                                                         {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s >= ...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 15360 "CParse/parser.c"
    break;

  case 601: /* exprcompound: expr LESSTHANOREQUALTO ELLIPSIS  */
#line 9905 "CParse/parser.y"
                                                      {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s <= ...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 15370 "CParse/parser.c"
    break;

  case 602: /* exprcompound: expr LESSEQUALGREATER expr  */
#line 9911 "CParse/parser.y"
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
#line 15390 "CParse/parser.c"
    break;

  case 603: /* exprcompound: expr QUESTIONMARK expr COLON expr  */
#line 9926 "CParse/parser.y"
                                                                                           {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s?%s:%s", (yyvsp[-4].dtype).val, (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 /* This may not be exactly right, but is probably good enough
		  * for the purposes of parsing constant expressions. */
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type, (yyvsp[0].dtype).type);
	       }
#line 15402 "CParse/parser.c"
    break;

  case 604: /* exprcompound: MINUS expr  */
#line 9933 "CParse/parser.y"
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
#line 15433 "CParse/parser.c"
    break;

  case 605: /* exprcompound: PLUS expr  */
#line 9959 "CParse/parser.y"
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
#line 15449 "CParse/parser.c"
    break;

  case 606: /* exprcompound: NOT expr  */
#line 9970 "CParse/parser.y"
                              {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("~%s",(yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[0].dtype).type);
	       }
#line 15459 "CParse/parser.c"
    break;

  case 607: /* exprcompound: LNOT expr  */
#line 9975 "CParse/parser.y"
                               {
		 (yyval.dtype) = default_dtype;
                 (yyval.dtype).val = NewStringf("!%s", (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 15469 "CParse/parser.c"
    break;

  case 608: /* variadic_opt: ELLIPSIS  */
#line 9982 "CParse/parser.y"
                         {
		(yyval.intvalue) = 1;
	      }
#line 15477 "CParse/parser.c"
    break;

  case 609: /* variadic_opt: %empty  */
#line 9985 "CParse/parser.y"
                       {
	        (yyval.intvalue) = 0;
	      }
#line 15485 "CParse/parser.c"
    break;

  case 611: /* $@17: %empty  */
#line 9993 "CParse/parser.y"
                        { inherit_list = 1; }
#line 15491 "CParse/parser.c"
    break;

  case 612: /* raw_inherit: COLON $@17 base_list  */
#line 9993 "CParse/parser.y"
                                                        { (yyval.bases) = (yyvsp[0].bases); inherit_list = 0; }
#line 15497 "CParse/parser.c"
    break;

  case 613: /* raw_inherit: %empty  */
#line 9994 "CParse/parser.y"
                         { (yyval.bases) = 0; }
#line 15503 "CParse/parser.c"
    break;

  case 614: /* base_list: base_specifier  */
#line 9997 "CParse/parser.y"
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
#line 15529 "CParse/parser.c"
    break;

  case 615: /* base_list: base_list COMMA base_specifier  */
#line 10019 "CParse/parser.y"
                                                    {
		   Hash *list = (yyvsp[-2].bases);
		   Node *base = (yyvsp[0].node);
		   Node *name = Getattr(base,"name");
		   Append(Getattr(list,Getattr(base,"access")),name);
		   if (Getattr(base,"virtual"))     /* swig4ada */
		     Append(Getattr(list,"virtual"),name);
                   (yyval.bases) = list;
               }
#line 15543 "CParse/parser.c"
    break;

  case 616: /* @18: %empty  */
#line 10030 "CParse/parser.y"
                                       {
		 (yyval.intvalue) = cparse_line;
	       }
#line 15551 "CParse/parser.c"
    break;

  case 617: /* base_specifier: opt_virtual @18 base_name variadic_opt  */
#line 10032 "CParse/parser.y"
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
#line 15577 "CParse/parser.c"
    break;

  case 618: /* @19: %empty  */
#line 10053 "CParse/parser.y"
                                                        {
		 (yyval.intvalue) = cparse_line;
	       }
#line 15585 "CParse/parser.c"
    break;

  case 619: /* base_specifier: opt_virtual access_specifier @19 opt_virtual base_name variadic_opt  */
#line 10055 "CParse/parser.y"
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
#line 15609 "CParse/parser.c"
    break;

  case 621: /* base_name: decltype  */
#line 10078 "CParse/parser.y"
                          {
		 (yyval.str) = (yyvsp[0].type);
	       }
#line 15617 "CParse/parser.c"
    break;

  case 622: /* access_specifier: PUBLIC  */
#line 10083 "CParse/parser.y"
                           { (yyval.id) = "public"; }
#line 15623 "CParse/parser.c"
    break;

  case 623: /* access_specifier: PRIVATE  */
#line 10084 "CParse/parser.y"
                         { (yyval.id) = "private"; }
#line 15629 "CParse/parser.c"
    break;

  case 624: /* access_specifier: PROTECTED  */
#line 10085 "CParse/parser.y"
                           { (yyval.id) = "protected"; }
#line 15635 "CParse/parser.c"
    break;

  case 625: /* templcpptype: CLASS variadic_opt  */
#line 10088 "CParse/parser.y"
                                    {
                   (yyval.type) = NewString("class");
		   if (!inherit_list) last_cpptype = (yyval.type);
		   if ((yyvsp[0].intvalue)) SwigType_add_variadic((yyval.type));
               }
#line 15645 "CParse/parser.c"
    break;

  case 626: /* templcpptype: TYPENAME variadic_opt  */
#line 10093 "CParse/parser.y"
                                       {
                   (yyval.type) = NewString("typename");
		   if (!inherit_list) last_cpptype = (yyval.type);
		   if ((yyvsp[0].intvalue)) SwigType_add_variadic((yyval.type));
               }
#line 15655 "CParse/parser.c"
    break;

  case 628: /* cpptype: STRUCT  */
#line 10101 "CParse/parser.y"
                        {
                   (yyval.type) = NewString("struct");
		   if (!inherit_list) last_cpptype = (yyval.type);
               }
#line 15664 "CParse/parser.c"
    break;

  case 629: /* cpptype: UNION  */
#line 10105 "CParse/parser.y"
                       {
                   (yyval.type) = NewString("union");
		   if (!inherit_list) last_cpptype = (yyval.type);
               }
#line 15673 "CParse/parser.c"
    break;

  case 630: /* classkey: CLASS  */
#line 10111 "CParse/parser.y"
                       {
		   if (!inherit_list) last_cpptype = NewString("class");
               }
#line 15681 "CParse/parser.c"
    break;

  case 631: /* classkey: STRUCT  */
#line 10114 "CParse/parser.y"
                        {
		   if (!inherit_list) last_cpptype = NewString("struct");
               }
#line 15689 "CParse/parser.c"
    break;

  case 632: /* classkey: UNION  */
#line 10117 "CParse/parser.y"
                       {
		   if (!inherit_list) last_cpptype = NewString("union");
               }
#line 15697 "CParse/parser.c"
    break;

  case 635: /* opt_virtual: VIRTUAL  */
#line 10126 "CParse/parser.y"
                         { virtual_base_seen = 1; this_base_virtual = 1; }
#line 15703 "CParse/parser.c"
    break;

  case 637: /* virt_specifier_seq: OVERRIDE  */
#line 10130 "CParse/parser.y"
                              {
                   (yyval.str) = 0;
	       }
#line 15711 "CParse/parser.c"
    break;

  case 638: /* virt_specifier_seq: FINAL  */
#line 10133 "CParse/parser.y"
                       {
                   (yyval.str) = NewString("1");
	       }
#line 15719 "CParse/parser.c"
    break;

  case 639: /* virt_specifier_seq: FINAL OVERRIDE  */
#line 10136 "CParse/parser.y"
                                {
                   (yyval.str) = NewString("1");
	       }
#line 15727 "CParse/parser.c"
    break;

  case 640: /* virt_specifier_seq: OVERRIDE FINAL  */
#line 10139 "CParse/parser.y"
                                {
                   (yyval.str) = NewString("1");
	       }
#line 15735 "CParse/parser.c"
    break;

  case 642: /* virt_specifier_seq_opt: %empty  */
#line 10145 "CParse/parser.y"
                        {
                   (yyval.str) = 0;
               }
#line 15743 "CParse/parser.c"
    break;

  case 643: /* requires_clause_opt: REQUIRES constraint  */
#line 10157 "CParse/parser.y"
                                          {
                   (yyval.node) = (yyvsp[0].node);
               }
#line 15751 "CParse/parser.c"
    break;

  case 644: /* requires_clause_opt: %empty  */
#line 10160 "CParse/parser.y"
                        {
                   (yyval.node) = 0;
               }
#line 15759 "CParse/parser.c"
    break;

  case 645: /* class_virt_specifier_opt: FINAL  */
#line 10165 "CParse/parser.y"
                                 {
                   (yyval.str) = NewString("1");
               }
#line 15767 "CParse/parser.c"
    break;

  case 646: /* class_virt_specifier_opt: %empty  */
#line 10168 "CParse/parser.y"
                        {
                   (yyval.str) = 0;
               }
#line 15775 "CParse/parser.c"
    break;

  case 647: /* exception_specification: THROW LPAREN parms RPAREN  */
#line 10173 "CParse/parser.y"
                                                    {
		    (yyval.dtype) = default_dtype;
                    (yyval.dtype).throws = (yyvsp[-1].pl);
                    (yyval.dtype).throwf = NewString("1");
	       }
#line 15785 "CParse/parser.c"
    break;

  case 648: /* exception_specification: NOEXCEPT  */
#line 10178 "CParse/parser.y"
                          {
		    (yyval.dtype) = default_dtype;
                    (yyval.dtype).nexcept = NewString("true");
	       }
#line 15794 "CParse/parser.c"
    break;

  case 649: /* exception_specification: virt_specifier_seq  */
#line 10182 "CParse/parser.y"
                                    {
		    (yyval.dtype) = default_dtype;
                    (yyval.dtype).final = (yyvsp[0].str);
	       }
#line 15803 "CParse/parser.c"
    break;

  case 650: /* exception_specification: THROW LPAREN parms RPAREN virt_specifier_seq  */
#line 10186 "CParse/parser.y"
                                                              {
		    (yyval.dtype) = default_dtype;
                    (yyval.dtype).throws = (yyvsp[-2].pl);
                    (yyval.dtype).throwf = NewString("1");
                    (yyval.dtype).final = (yyvsp[0].str);
	       }
#line 15814 "CParse/parser.c"
    break;

  case 651: /* exception_specification: NOEXCEPT virt_specifier_seq  */
#line 10192 "CParse/parser.y"
                                             {
		    (yyval.dtype) = default_dtype;
                    (yyval.dtype).nexcept = NewString("true");
		    (yyval.dtype).final = (yyvsp[0].str);
	       }
#line 15824 "CParse/parser.c"
    break;

  case 652: /* exception_specification: NOEXCEPT LPAREN expr RPAREN  */
#line 10197 "CParse/parser.y"
                                             {
		    (yyval.dtype) = default_dtype;
                    (yyval.dtype).nexcept = (yyvsp[-1].dtype).val;
	       }
#line 15833 "CParse/parser.c"
    break;

  case 653: /* qualifiers_exception_specification: cv_ref_qualifier  */
#line 10203 "CParse/parser.y"
                                                      {
		    (yyval.dtype) = default_dtype;
                    (yyval.dtype).qualifier = (yyvsp[0].dtype).qualifier;
                    (yyval.dtype).refqualifier = (yyvsp[0].dtype).refqualifier;
               }
#line 15843 "CParse/parser.c"
    break;

  case 654: /* qualifiers_exception_specification: exception_specification  */
#line 10208 "CParse/parser.y"
                                         {
		    (yyval.dtype) = (yyvsp[0].dtype);
               }
#line 15851 "CParse/parser.c"
    break;

  case 655: /* qualifiers_exception_specification: cv_ref_qualifier exception_specification  */
#line 10211 "CParse/parser.y"
                                                          {
		    (yyval.dtype) = (yyvsp[0].dtype);
                    (yyval.dtype).qualifier = (yyvsp[-1].dtype).qualifier;
                    (yyval.dtype).refqualifier = (yyvsp[-1].dtype).refqualifier;
               }
#line 15861 "CParse/parser.c"
    break;

  case 657: /* cpp_const: qualifiers_exception_specification REQUIRES constraint  */
#line 10219 "CParse/parser.y"
                                                                        {
                 (yyval.dtype) = (yyvsp[-2].dtype);
                 (yyval.dtype).constraint_node = (yyvsp[0].node);
               }
#line 15870 "CParse/parser.c"
    break;

  case 658: /* cpp_const: REQUIRES constraint  */
#line 10223 "CParse/parser.y"
                                     {
                 (yyval.dtype) = default_dtype;
                 (yyval.dtype).constraint_node = (yyvsp[0].node);
               }
#line 15879 "CParse/parser.c"
    break;

  case 659: /* cpp_const: %empty  */
#line 10227 "CParse/parser.y"
                        {
                 (yyval.dtype) = default_dtype;
               }
#line 15887 "CParse/parser.c"
    break;

  case 660: /* ctor_end: cpp_const ctor_initializer SEMI  */
#line 10232 "CParse/parser.y"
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
#line 15903 "CParse/parser.c"
    break;

  case 661: /* ctor_end: cpp_const ctor_initializer LBRACE  */
#line 10243 "CParse/parser.y"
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
#line 15919 "CParse/parser.c"
    break;

  case 662: /* ctor_end: LPAREN parms RPAREN SEMI  */
#line 10254 "CParse/parser.y"
                                          { 
                    Clear(scanner_ccode); 
		    (yyval.decl) = default_decl;
                    (yyval.decl).parms = (yyvsp[-2].pl); 
                    (yyval.decl).have_parms = 1; 
               }
#line 15930 "CParse/parser.c"
    break;

  case 663: /* ctor_end: LPAREN parms RPAREN LBRACE  */
#line 10260 "CParse/parser.y"
                                            {
                    if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
		    (yyval.decl) = default_decl;
                    (yyval.decl).parms = (yyvsp[-2].pl); 
                    (yyval.decl).have_parms = 1; 
               }
#line 15941 "CParse/parser.c"
    break;

  case 664: /* ctor_end: EQUAL definetype SEMI  */
#line 10266 "CParse/parser.y"
                                       { 
		    (yyval.decl) = default_decl;
                    (yyval.decl).defarg = (yyvsp[-1].dtype).val; 
		    (yyval.decl).stringdefarg = (yyvsp[-1].dtype).stringval;
		    (yyval.decl).numdefarg = (yyvsp[-1].dtype).numval;
               }
#line 15952 "CParse/parser.c"
    break;

  case 665: /* ctor_end: exception_specification EQUAL default_delete SEMI  */
#line 10272 "CParse/parser.y"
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
#line 15969 "CParse/parser.c"
    break;

  case 672: /* mem_initializer: idcolon LPAREN  */
#line 10296 "CParse/parser.y"
                                 {
		  if (skip_balanced('(',')') < 0) Exit(EXIT_FAILURE);
		  Clear(scanner_ccode);
		}
#line 15978 "CParse/parser.c"
    break;

  case 673: /* mem_initializer: idcolon LBRACE  */
#line 10308 "CParse/parser.y"
                                 {
		  if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
		  Clear(scanner_ccode);
		}
#line 15987 "CParse/parser.c"
    break;

  case 674: /* less_valparms_greater: LESSTHAN valparms GREATERTHAN  */
#line 10314 "CParse/parser.y"
                                                      {
                     String *s = NewStringEmpty();
                     SwigType_add_template(s,(yyvsp[-1].p));
		     (yyval.str) = s;
		     scanner_last_id(1);
                }
#line 15998 "CParse/parser.c"
    break;

  case 676: /* identifier: OVERRIDE  */
#line 10324 "CParse/parser.y"
                          { (yyval.id) = Swig_copy_string("override"); }
#line 16004 "CParse/parser.c"
    break;

  case 677: /* identifier: FINAL  */
#line 10325 "CParse/parser.y"
                       { (yyval.id) = Swig_copy_string("final"); }
#line 16010 "CParse/parser.c"
    break;

  case 679: /* idstring: default_delete  */
#line 10329 "CParse/parser.y"
                                { (yyval.id) = Char((yyvsp[0].dtype).val); }
#line 16016 "CParse/parser.c"
    break;

  case 680: /* idstring: string  */
#line 10330 "CParse/parser.y"
                        { (yyval.id) = Char((yyvsp[0].str)); }
#line 16022 "CParse/parser.c"
    break;

  case 682: /* idstringopt: %empty  */
#line 10334 "CParse/parser.y"
                        { (yyval.id) = 0; }
#line 16028 "CParse/parser.c"
    break;

  case 683: /* idcolon: idtemplate idcolontail  */
#line 10337 "CParse/parser.y"
                                        { 
		 (yyval.str) = NewStringf("%s%s", (yyvsp[-1].str), (yyvsp[0].str));
		 Delete((yyvsp[0].str));
		 swig4ada_work_out_arguments((yyval.str));     /* swig4ada: and in the next three. */
               }
#line 16038 "CParse/parser.c"
    break;

  case 684: /* idcolon: NONID DCOLON idtemplatetemplate idcolontail  */
#line 10342 "CParse/parser.y"
                                                             {
		 (yyval.str) = NewStringf("::%s%s",(yyvsp[-1].str),(yyvsp[0].str));
                 Delete((yyvsp[0].str));
		 swig4ada_work_out_arguments((yyval.str));
               }
#line 16048 "CParse/parser.c"
    break;

  case 685: /* idcolon: idtemplate  */
#line 10347 "CParse/parser.y"
                            {
		 (yyval.str) = NewString((yyvsp[0].str));
		 swig4ada_work_out_arguments((yyval.str));
   	       }
#line 16057 "CParse/parser.c"
    break;

  case 686: /* idcolon: NONID DCOLON idtemplatetemplate  */
#line 10351 "CParse/parser.y"
                                                 {
		 (yyval.str) = NewStringf("::%s",(yyvsp[0].str));
		 swig4ada_work_out_arguments((yyval.str));
               }
#line 16066 "CParse/parser.c"
    break;

  case 687: /* idcolon: OPERATOR  */
#line 10355 "CParse/parser.y"
                                    {
		 (yyval.str) = (yyvsp[0].str);
	       }
#line 16074 "CParse/parser.c"
    break;

  case 688: /* idcolon: OPERATOR less_valparms_greater  */
#line 10358 "CParse/parser.y"
                                                {
		 (yyval.str) = (yyvsp[-1].str);
		 Append((yyval.str), (yyvsp[0].str));
		 Delete((yyvsp[0].str));
	       }
#line 16084 "CParse/parser.c"
    break;

  case 689: /* idcolon: NONID DCOLON OPERATOR  */
#line 10363 "CParse/parser.y"
                                       {
		 (yyval.str) = (yyvsp[0].str);
		 Insert((yyval.str), 0, "::");
               }
#line 16093 "CParse/parser.c"
    break;

  case 690: /* idcolontail: DCOLON idtemplatetemplate idcolontail  */
#line 10369 "CParse/parser.y"
                                                           {
                   (yyval.str) = NewStringf("::%s%s",(yyvsp[-1].str),(yyvsp[0].str));
		   Delete((yyvsp[0].str));
               }
#line 16102 "CParse/parser.c"
    break;

  case 691: /* idcolontail: DCOLON idtemplatetemplate  */
#line 10373 "CParse/parser.y"
                                           {
                   (yyval.str) = NewStringf("::%s",(yyvsp[0].str));
               }
#line 16110 "CParse/parser.c"
    break;

  case 692: /* idcolontail: DCOLON OPERATOR  */
#line 10376 "CParse/parser.y"
                                 {
		   (yyval.str) = (yyvsp[0].str);
		   Insert((yyval.str), 0, "::");
               }
#line 16119 "CParse/parser.c"
    break;

  case 693: /* idcolontail: DCNOT idtemplate  */
#line 10380 "CParse/parser.y"
                                  {
		 (yyval.str) = NewStringf("::~%s",(yyvsp[0].str));
               }
#line 16127 "CParse/parser.c"
    break;

  case 694: /* idtemplate: identifier  */
#line 10386 "CParse/parser.y"
                           {
		(yyval.str) = NewString((yyvsp[0].id));
	      }
#line 16135 "CParse/parser.c"
    break;

  case 695: /* idtemplate: identifier less_valparms_greater  */
#line 10389 "CParse/parser.y"
                                                 {
		(yyval.str) = NewString((yyvsp[-1].id));
		Append((yyval.str), (yyvsp[0].str));
		Delete((yyvsp[0].str));
	      }
#line 16145 "CParse/parser.c"
    break;

  case 697: /* idtemplatetemplate: TEMPLATE identifier  */
#line 10397 "CParse/parser.y"
                                    {
		/* swig4ada: a template which is an argument of another, 'apply<Q::template fn>'. */
		(yyval.str) = NewString((yyvsp[0].id));
	      }
#line 16154 "CParse/parser.c"
    break;

  case 698: /* idtemplatetemplate: TEMPLATE identifier less_valparms_greater  */
#line 10401 "CParse/parser.y"
                                                          {
		(yyval.str) = NewString((yyvsp[-1].id));
		Append((yyval.str), (yyvsp[0].str));
		Delete((yyvsp[0].str));
	      }
#line 16164 "CParse/parser.c"
    break;

  case 699: /* idcolonnt: identifier idcolontailnt  */
#line 10409 "CParse/parser.y"
                                         {
		 (yyval.str) = NewStringf("%s%s", (yyvsp[-1].id), (yyvsp[0].str));
		 Delete((yyvsp[0].str));
               }
#line 16173 "CParse/parser.c"
    break;

  case 700: /* idcolonnt: NONID DCOLON identifier idcolontailnt  */
#line 10413 "CParse/parser.y"
                                                       {
		 (yyval.str) = NewStringf("::%s%s",(yyvsp[-1].id),(yyvsp[0].str));
                 Delete((yyvsp[0].str));
               }
#line 16182 "CParse/parser.c"
    break;

  case 701: /* idcolonnt: identifier  */
#line 10417 "CParse/parser.y"
                            {
		 (yyval.str) = NewString((yyvsp[0].id));
   	       }
#line 16190 "CParse/parser.c"
    break;

  case 702: /* idcolonnt: NONID DCOLON identifier  */
#line 10420 "CParse/parser.y"
                                         {
		 (yyval.str) = NewStringf("::%s",(yyvsp[0].id));
               }
#line 16198 "CParse/parser.c"
    break;

  case 703: /* idcolonnt: OPERATOR  */
#line 10423 "CParse/parser.y"
                          {
		 (yyval.str) = (yyvsp[0].str);
	       }
#line 16206 "CParse/parser.c"
    break;

  case 704: /* idcolonnt: NONID DCOLON OPERATOR  */
#line 10426 "CParse/parser.y"
                                       {
		 (yyval.str) = (yyvsp[0].str);
		 Insert((yyval.str), 0, "::");
               }
#line 16215 "CParse/parser.c"
    break;

  case 705: /* idcolontailnt: DCOLON identifier idcolontailnt  */
#line 10432 "CParse/parser.y"
                                                      {
                   (yyval.str) = NewStringf("::%s%s",(yyvsp[-1].id),(yyvsp[0].str));
		   Delete((yyvsp[0].str));
               }
#line 16224 "CParse/parser.c"
    break;

  case 706: /* idcolontailnt: DCOLON identifier  */
#line 10436 "CParse/parser.y"
                                   {
                   (yyval.str) = NewStringf("::%s",(yyvsp[0].id));
               }
#line 16232 "CParse/parser.c"
    break;

  case 707: /* idcolontailnt: DCOLON OPERATOR  */
#line 10439 "CParse/parser.y"
                                 {
		   (yyval.str) = (yyvsp[0].str);
		   Insert((yyval.str), 0, "::");
               }
#line 16241 "CParse/parser.c"
    break;

  case 708: /* idcolontailnt: DCNOT identifier  */
#line 10443 "CParse/parser.y"
                                  {
		 (yyval.str) = NewStringf("::~%s",(yyvsp[0].id));
               }
#line 16249 "CParse/parser.c"
    break;

  case 709: /* string: string STRING  */
#line 10449 "CParse/parser.y"
                                   { 
		   (yyval.str) = (yyvsp[-1].str);
		   /* swig4ada: the whole is of the prefix which a part of it has ('"a" u"b"'). */
		   if (!Getmeta((yyval.str), "prefix") && Getmeta((yyvsp[0].str), "prefix")) Setmeta((yyval.str), "prefix", Getmeta((yyvsp[0].str), "prefix"));
		   Append((yyval.str), (yyvsp[0].str));
		   Delete((yyvsp[0].str));
	       }
#line 16261 "CParse/parser.c"
    break;

  case 711: /* wstring: wstring WSTRING  */
#line 10458 "CParse/parser.y"
                                     {
		   // Concatenated wide strings: L"str1" L"str2"
		   (yyval.str) = (yyvsp[-1].str);
		   Append((yyval.str), (yyvsp[0].str));
		   Delete((yyvsp[0].str));
	       }
#line 16272 "CParse/parser.c"
    break;

  case 712: /* wstring: wstring STRING  */
#line 10464 "CParse/parser.y"
                                    {
		   // Concatenated wide string and normal string literal: L"str1" "str2" (C++11).
		   (yyval.str) = (yyvsp[-1].str);
		   Append((yyval.str), (yyvsp[0].str));
		   Delete((yyvsp[0].str));
	       }
#line 16283 "CParse/parser.c"
    break;

  case 713: /* wstring: string WSTRING  */
#line 10470 "CParse/parser.y"
                                    {
		   // Concatenated normal string and wide string literal: "str1" L"str2" (C++11).
		   (yyval.str) = (yyvsp[-1].str);
		   Append((yyval.str), (yyvsp[0].str));
		   Delete((yyvsp[0].str));
	       }
#line 16294 "CParse/parser.c"
    break;

  case 716: /* stringbrace: LBRACE  */
#line 10480 "CParse/parser.y"
                        {
		  if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
		  (yyval.str) = NewString(scanner_ccode);
               }
#line 16303 "CParse/parser.c"
    break;

  case 718: /* options: LPAREN kwargs RPAREN  */
#line 10487 "CParse/parser.y"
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
#line 16321 "CParse/parser.c"
    break;

  case 719: /* options: %empty  */
#line 10500 "CParse/parser.y"
                        { (yyval.node) = 0; }
#line 16327 "CParse/parser.c"
    break;

  case 720: /* kwargs: kwargs_builder  */
#line 10504 "CParse/parser.y"
                                {
		 (yyval.node) = (yyvsp[0].nodebuilder).node;
	       }
#line 16335 "CParse/parser.c"
    break;

  case 721: /* kwargs_builder: idstring EQUAL stringnum  */
#line 10509 "CParse/parser.y"
                                          {
		 Node *n = NewHash();
		 Setattr(n, "name", (yyvsp[-2].id));
		 Setattr(n, "value", (yyvsp[0].str));
		 Delete((yyvsp[0].str));
		 (yyval.nodebuilder).node = (yyval.nodebuilder).last = n;
	       }
#line 16347 "CParse/parser.c"
    break;

  case 722: /* kwargs_builder: kwargs_builder COMMA idstring EQUAL stringnum  */
#line 10516 "CParse/parser.y"
                                                                   {
		 (yyval.nodebuilder) = (yyvsp[-4].nodebuilder);
		 Node *n = NewHash();
		 Setattr(n, "name", (yyvsp[-2].id));
		 Setattr(n, "value", (yyvsp[0].str));
		 Delete((yyvsp[0].str));
		 set_nextSibling((yyval.nodebuilder).last, n);
		 (yyval.nodebuilder).last = n;
	       }
#line 16361 "CParse/parser.c"
    break;

  case 723: /* kwargs_builder: idstring  */
#line 10525 "CParse/parser.y"
                          {
		 Node *n = NewHash();
		 Setattr(n, "name", (yyvsp[0].id));
		 (yyval.nodebuilder).node = (yyval.nodebuilder).last = n;
	       }
#line 16371 "CParse/parser.c"
    break;

  case 724: /* kwargs_builder: kwargs_builder COMMA idstring  */
#line 10530 "CParse/parser.y"
                                                   {
		 (yyval.nodebuilder) = (yyvsp[-2].nodebuilder);
		 Node *n = NewHash();
		 Setattr(n, "name", (yyvsp[0].id));
		 set_nextSibling((yyval.nodebuilder).last, n);
		 (yyval.nodebuilder).last = n;
	       }
#line 16383 "CParse/parser.c"
    break;

  case 725: /* kwargs_builder: idstring EQUAL stringtype  */
#line 10537 "CParse/parser.y"
                                           {
		 Node *n = (yyvsp[0].node);
		 Setattr(n, "name", (yyvsp[-2].id));
		 (yyval.nodebuilder).node = (yyval.nodebuilder).last = n;
	       }
#line 16393 "CParse/parser.c"
    break;

  case 726: /* kwargs_builder: kwargs_builder COMMA idstring EQUAL stringtype  */
#line 10542 "CParse/parser.y"
                                                                    {
		 (yyval.nodebuilder) = (yyvsp[-4].nodebuilder);
		 Node *n = (yyvsp[0].node);
		 Setattr(n, "name", (yyvsp[-2].id));
		 set_nextSibling((yyval.nodebuilder).last, n);
		 (yyval.nodebuilder).last = n;
	       }
#line 16405 "CParse/parser.c"
    break;

  case 728: /* stringnum: exprnum  */
#line 10552 "CParse/parser.y"
                         {
		 (yyval.str) = (yyvsp[0].dtype).val;
               }
#line 16413 "CParse/parser.c"
    break;


#line 16417 "CParse/parser.c"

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

#line 10557 "CParse/parser.y"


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

