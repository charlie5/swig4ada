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

#include <errno.h>     /* swig4ada */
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
extern SwigType *(*Swig_symbol_alias_type)(Node *alias, ParmList *arguments, Symtab *scope, int is_dependent);
extern int      Swig_symbol_aliases_followed;
extern SwigType *Swig_cparse_template_alias(Node *alias, ParmList *arguments, Symtab *scope, int is_dependent);     /* templ.c, as the next */
extern void     Swig_cparse_template_settle(Node *n);
static void     settle_declaration(Node *n);

/* Those of the instances which a name names. The parameters of the template which is being declared have no value yet. */
static void swig4ada_work_out_arguments(String *name) {
  Swig_symbol_hiding_parameters = template_parameters;
  Swig_symbol_template_arguments_worked_out(name, 0);
  Swig_symbol_hiding_parameters = 0;
}

/* Takes any: a lookup which has a check gives no warning of a 'using' declaration which names what is not known. */
static Node *any_symbol(Node *n) {
  return n;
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

/* '%template (CrateInt) Crate<int>;', of an alias, makes the instance which the alias stands for, where there is none as yet. */
static void swig4ada_follow_an_alias(String *name, ParmList **arguments) {
  Node *alias = Swig_symbol_clookup_check(name, 0, any_symbol);
  if (alias && GetFlag(alias, "aliastemplate")) {
    String *instance = Copy(name);
    SwigType_add_template(instance, *arguments);
    Swig_symbol_template_arguments_worked_out(instance, 0);
    if (SwigType_issimple(instance) && SwigType_istemplate(instance) && !Swig_symbol_clookup_check(instance, 0, any_symbol)) {
      String *prefix = SwigType_templateprefix(instance);
      String *suffix = SwigType_templatesuffix(instance);
      if (!Len(suffix) && !Equal(prefix, name)) {
	String *its_arguments = SwigType_templateargs(instance);
	Clear(name);
	Append(name, prefix);
	*arguments = SwigType_function_parms(its_arguments, 0);
	Delete(its_arguments);
      }
      Delete(suffix);
      Delete(prefix);
    }
    Delete(instance);
  }
}

/* The declarations of an instance whose type was an alias, which may be of a reference or of a function. */
static void swig4ada_settle_declarations(Node *n) {
  if (Equal(nodeType(n), "cdecl") && Getattr(n, "decl"))
    settle_declaration(n);
  for (n = firstChild(n); n; n = nextSibling(n))
    swig4ada_settle_declarations(n);
}

/* Those of the types and the values of an instance ('Arr<T, R * C>', which is 'Arr<(double,2*3)>' in 'Mat<double, 2, 3>'), whose names are
   sought in its own scope first: it may have a constant which hides another ('static const int Cells = R * C;'). */
static void swig4ada_work_out_types(Node *instance) {
  static const char *const each[] = {"ada:types", "ada:values"};
  Symtab *scope = Getattr(instance, "symtab");
  int followed = Swig_symbol_aliases_followed;
  int which;
  Iterator i;
  if (!scope)
    scope = Getattr(instance, "sym:symtab");
  for (which = 0; which < 2; which++) {
    for (i = First(Getattr(instance, each[which])); i.item; i = Next(i))
      Swig_symbol_template_arguments_worked_out(i.item, scope);
    Delattr(instance, each[which]);
  }
  if (Swig_symbol_aliases_followed != followed) {
    swig4ada_settle_declarations(instance);
    Swig_cparse_template_settle(instance);
  }
}

/* A parameter which is a pack of templates ('template <class> class... Rest') is a pack as any other is, whose type begins with
   its mark. Upstream has it after the 'template <...>' ('template< class > v.class Rest'), where nothing finds it. */
static void swig4ada_pack_of_templates(Parm *p) {
  String *type = Getattr(p, "type");
  const char *mark = strstr(Char(type), "> v.");
  if (mark) {
    int at = (int)(mark - Char(type)) + 2;
    Delslice(type, at, at + 2);
    SwigType_add_variadic(type);
  }
}

/* Adds 'noexcept' to the qualifiers which begin the type of a function, beside 'const' and below a '&': 'r.q(const noexcept).'. */
static void swig4ada_add_noexcept(SwigType *type) {
  SwigType *reference = SwigType_isreference(type) || SwigType_isrvalue_reference(type) ? SwigType_pop(type) : 0;
  SwigType_add_qualifier(type, "noexcept");
  if (reference)
    SwigType_push(type, reference);
  Delete(reference);
}

/* swig4ada: the type of a function which is for an rvalue, 'int () &&' as an argument of a template, is told from a reference to
   one, 'int (&&) ()', by an empty qualifier: 'z.q().f().int'. Both were 'z.f().int', and were written as the reference. One with
   another qualifier needs none, as there is no reference to 'int () const', and nor does a pointer to a member function. */
static void swig4ada_part_the_ref_qualifier(SwigType *type) {
  if (Equal(type, "r.") || Equal(type, "z."))
    Append(type, "q().");
}

static int swig4ada_is_a_parameter(const String *name) {
  Parm *p;
  for (p = template_parameters; p; p = nextSibling(p))
    if (Getattr(p, "name") && Equal(Getattr(p, "name"), name))
      return 1;
  return 0;
}

/* What a name names ('cparse.h'), for the scanner, which tells a comparison from the arguments of a template by it, and a call
   from the type of a function. 'ns::X<>::value' has no arguments, and is sought as 'ns::X::value'. A member of a parameter which
   is a type is a value, as C++ has it, unless 'typename' or 'template' stands ahead of it. */
static int kind_of_a_parameter(Parm *p, const char *name) {
  const char *end = strstr(name, "::");
  size_t length = end ? (size_t)(end - name) : strlen(name);
  for (; p; p = nextSibling(p)) {
    const char *its_name = GetChar(p, "name");
    if (its_name && strlen(its_name) == length && strncmp(its_name, name, length) == 0) {
      const char *type = GetChar(p, "type");
      if (type && strncmp(type, "v.", 2) == 0)
	type += 2;
      if (type && strncmp(type, "template", 8) == 0)
	return end ? SWIG4ADA_VALUE : SWIG4ADA_TYPE | SWIG4ADA_TEMPLATE;
      if (type && (strcmp(type, "typename") == 0 || strcmp(type, "class") == 0) && !GetFlag(p, "constraint:unresolved"))
	return end ? SWIG4ADA_VALUE : SWIG4ADA_TYPE;
      return SWIG4ADA_VALUE;     /* A type which is not known is taken for a concept ('std::size_t N'). */
    }
  }
  return 0;
}

int swig4ada_kind_of(const char *name) {
  String *plain;
  Node *n;
  int kind;
  if (!*name)
    return 0;
  kind = kind_of_a_parameter(template_parameters, name);
  if (!kind && currentOuterClass)
    kind = kind_of_a_parameter(Getattr(currentOuterClass, "template_parameters"), name);
  if (kind)
    return kind;
  plain = NewString(name);
  Replaceall(plain, "<>", "");
  for (n = Swig_symbol_clookup_check(plain, 0, any_symbol); n; n = Getattr(n, "csym:nextSibling")) {
    String *type = nodeType(n);
    int is_template = Equal(type, "template");
    if (is_template) {
      kind |= SWIG4ADA_TEMPLATE;
      type = Getattr(n, "templatetype");
    }
    if (Equal(type, "enumitem"))
      kind |= SWIG4ADA_VALUE;
    else if (Equal(type, "class") || Equal(type, "classforward") || Equal(type, "enum"))
      kind |= SWIG4ADA_TYPE;
    else if (Equal(type, "cdecl"))
      kind |= Equal(Getattr(n, "storage"), "typedef") ? SWIG4ADA_TYPE : SwigType_isfunction(Getattr(n, "decl")) ? SWIG4ADA_FUNCTION : SWIG4ADA_VALUE;
  }
  Delete(plain);
  return kind;
}

/* swig4ada: the text of a C++ expression is kept as it is written, and may stand in the name of an instance, whose arguments are
   between '<(' and ')>'. So neither may be in it: 'decltype (f<int ()> ())' within 'V<...>' ended the name at its ')>', and
   the lookup of it never ended, as it was another name each time. What a literal holds is left as it is. */
static void swig4ada_part_the_brackets(String *text) {
  const char *c = Char(text);
  String *parted;
  char quote = 0;
  if (!strstr(c, "<(") && !strstr(c, ")>"))
    return;
  parted = NewStringEmpty();
  for (; *c; c++) {
    Putc(*c, parted);
    if (quote) {
      if (*c == '\\' && c[1])
	Putc(*++c, parted);
      else if (*c == quote)
	quote = 0;
    } else if (*c == '"' || (*c == '\'' && !(c > Char(text) && isalnum((unsigned char) c[-1])))) {
      quote = *c;
    } else if ((*c == '<' && c[1] == '(') || (*c == ')' && c[1] == '>')) {
      Putc(' ', parted);
    }
  }
  Clear(text);
  Append(text, parted);
  Delete(parted);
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
static int swig4ada_inline_namespace = 0;     /* The 'namespace' which has been read last has the word ahead of it. */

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
static Hash *swig4ada_specialised = 0;     /* The members which a specialisation defines ('template <> int& bar<int>::r = n;'), by name. */

/* Whether a specialisation defines the static member, for the Ada module: 0, 1, or 2 where it is 'inline'. */
int swig4ada_specialisation_defines(String *member) {
  return swig4ada_specialised ? GetInt(swig4ada_specialised, member) : 0;
}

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
    if (!template_parameters && SwigType_istemplate(plain)) {
      String *scope = Swig_scopename_prefix(plain);
      SwigType *instance = Swig_symbol_type_qualify(scope, 0);
      String *last = Swig_scopename_last(plain);
      String *whole = NewStringf("%s::%s", instance, last);
      if (!swig4ada_specialised)
	swig4ada_specialised = NewHash();
      SetInt(swig4ada_specialised, whole, swig4ada_declares_inline() ? 2 : 1);
      Delete(whole);
      Delete(last);
      Delete(instance);
      Delete(scope);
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
    if (is_class_key == 8 && swig4ada_inline_seen == 1)     /* The word after an 'inline' is told of twice. */
      swig4ada_inline_namespace = 1;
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

/* swig4ada: the types which the typemaps are for, as they are written. The table of the typemaps is filled once the parsing is done. */
static Hash *swig4ada_types_of_typemaps = 0;

static void swig4ada_note_a_typemap_for(const SwigType *type) {
  if (!swig4ada_types_of_typemaps)
    swig4ada_types_of_typemaps = NewHash();
  SetFlag(swig4ada_types_of_typemaps, type);
}

/* swig4ada: a parameter whose name is in brackets, with no parameters of its own after it ('int f (int (a));', 'const char *(text)'),
   which the grammar reads as a function which takes an 'a'. C takes the word for a type where it is the name of one, and for the
   name of the parameter otherwise, so it is asked what the name is: one which the symbols have as a type, or which a typemap is for
   ('size_t'), is left as it is. Upstream leaves each, and the function was not bound, or its wrapper did not compile. */
static void swig4ada_name_a_parameter_in_brackets(SwigType *type, char **id, ParmList *parms) {
  SwigType *taken;
  SwigType *alone;
  char *name;

  if (*id || !type || !parms || !SwigType_isfunction(type))
    return;
  taken = Getattr(parms, "type");
  alone = NewStringEmpty();
  SwigType_add_function(alone, parms);
  name = swig4ada_name_in_brackets(0, alone, parms);
  if (name && Strncmp(type, alone, Len(alone)) == 0 && !(swig4ada_kind_of(name) & SWIG4ADA_TYPE) && !(swig4ada_types_of_typemaps && GetFlag(swig4ada_types_of_typemaps, taken))) {
    Delslice(type, 0, Len(alone));
    *id = name;
  }
  Delete(alone);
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
   module meet them as they do one which is declared within a structure that has a name.

   So are those of C++, and the typedefs, which C++ has in the scope of the class: the class has no name by which another could name
   them ('struct { enum { IDLE, BUSY } state; typedef int count_t; count_t n; } now;'), and the module makes it of its members alone,
   so each was a type which is not known, and the outer class one whose layout is not. Each with a name is named after the member
   which declares the class ('now_count_t'), as the module names the class, since C++ lets another class with no name, or the outer
   class, have a type of the same name. An enumeration of which a literal has a name that the outer class has already stays where it is. */
static int swig4ada_has_a_literal_of(Symtab *outer, Node *type) {
  Node *literal = Equal(nodeType(type), "enum") ? firstChild(type) : 0;
  for (; literal; literal = nextSibling(literal)) {
    String *name = Getattr(literal, "name");
    if (name && Swig_symbol_clookup_local(name, outer))
      return 1;
  }
  return 0;
}

static void swig4ada_rename_type_of_members(Node *kept, const String *old, const String *changed) {
  List *within = Getattr(kept, "unnamed_nested");
  Node *c;
  int i;
  for (c = firstChild(kept); c; c = nextSibling(c)) {
    String *type = Equal(nodeType(c), "cdecl") ? Getattr(c, "type") : 0;
    if (type && SwigType_isqualifier(type)) {
      String *qualifier = SwigType_parm(type);
      String *base = Copy(type);
      Delete(SwigType_pop(base));
      if (Equal(base, old) || (Strncmp(base, "enum ", 5) == 0 && Equal(Char(base) + 5, old))) {
	String *renamed = NewStringf("q(%s).%s%s", qualifier, Equal(base, old) ? "" : "enum ", changed);
	Setattr(c, "type", renamed);
	Delete(renamed);
      }
      Delete(base);
      Delete(qualifier);
    } else if (type && (Equal(type, old) || (Strncmp(type, "enum ", 5) == 0 && Equal(Char(type) + 5, old)))) {
      String *renamed = NewStringf("%s%s", Equal(type, old) ? "" : "enum ", changed);
      Setattr(c, "type", renamed);
      Delete(renamed);
    }
  }
  for (i = 0; within && i < Len(within); i++)
    swig4ada_rename_type_of_members(Getitem(within, i), old, changed);
}

/* Whether the type of a class with no name is handed on. It is given its name. */
static int swig4ada_hands_on(Node *kept, Symtab *outer, Node *type) {
  List *declared = Getattr(kept, "unnamed_nested:members");
  String *name = Getattr(type, "name");
  if (!cparse_cplusplus)
    return Equal(nodeType(type), "enum");
  if (!Len(declared) || !(Equal(nodeType(type), "enum") || checkAttribute(type, "storage", "typedef")) || swig4ada_has_a_literal_of(outer, type))
    return 0;
  if (name) {
    String *member = Copy(Getitem(declared, 0));
    char *bar = strchr(Char(member), '|');
    String *changed = NewStringWithSize(Char(member), (int) (bar - Char(member)));
    Printf(changed, "_%s", name);
    swig4ada_rename_type_of_members(kept, name, changed);
    Setattr(type, "name", changed);
    Delete(changed);
    Delete(member);
  }
  return 1;
}

static Node *swig4ada_enumerations_of(Node *kept, Symtab *outer) {
  Node *first = 0;
  Node *last = 0;
  Node *c = firstChild(kept);
  while (c) {
    Node *next = nextSibling(c);
    if (swig4ada_hands_on(kept, outer, c)) {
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
#define SWIG_STORAGE_CLASS_CONSTEVAL	0x0400     /* swig4ada */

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
    case SWIG_STORAGE_CLASS_CONSTEVAL:
      return "consteval";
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

/* swig4ada: the declarator in brackets declares what is of the type 'outer' ('p.', 'm(C).', 'r.'), which follows what it has. */
static void swig4ada_declares(SwigType **type, SwigType *outer) {
  if (*type) {
    SwigType_push(outer, *type);
    Delete(*type);
  }
  *type = outer;
}

/* swig4ada: and where it is a function which has a qualifier within the brackets, that is put on the function. */
static void swig4ada_qualified_function_returns(SwigType **type, SwigType *qualifier, SwigType *outer) {
  if (*type)
    SwigType_push(*type, qualifier);
  swig4ada_declares(type, outer);
}

/* swig4ada: the declarator of a parameter which points to a function takes the parameters of that function, and its own default. */
#define swig4ada_takes_qualified_parameters(declared, taken, default_args) \
  do { \
    (declared).defarg = (default_args).val;     /* '= &Funcs::member', a syntax error, upstream. */ \
    (declared).stringdefarg = (default_args).stringval; \
    (declared).numdefarg = (default_args).numval; \
    if (!(declared).have_parms) { \
      (declared).parms = (taken).parms; \
      (declared).have_parms = 1; \
    } \
    swig4ada_declares(&(declared).type, (taken).type); \
  } while (0)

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
      SwigType *invented_type = NewString("typename");
      Parm *tp;
      /* swig4ada: the parameter of a pack ('auto const&... a') is a pack itself, as upstream has it since its 4.6.0. */
      if (SwigType_isvariadic(ty))
	SwigType_add_variadic(invented_type);
      tp = NewParmWithoutFileLineInfo(invented_type, invented_name);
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

/* swig4ada: the name of a template which is the scope of what is being defined outside it, where that is made of the parameters of the
   definition, whatever the class calls its own ('template <class T> class one { class inner; };', 'template <class U> class one<U>::
   inner { ... };'): 'one<(T)>', as the template is entered, or null. Upstream finds the scope only where both have the same names, and
   no pack; any other ended the run. */
static String *swig4ada_scope_as_declared(String *scope) {
  String *arguments, *suffix, *given;
  String *declared = 0;
  Parm *p;
  if (!template_parameters || !SwigType_istemplate(scope))
    return 0;
  arguments = SwigType_templateargs(scope);
  suffix = SwigType_templatesuffix(scope);
  given = NewString("<(");
  for (p = template_parameters; p; p = nextSibling(p)) {
    SwigType *each = NewString(Getattr(p, "name") ? Getattr(p, "name") : "");
    if (SwigType_isvariadic(Getattr(p, "type")))
      SwigType_add_variadic(each);
    Printf(given, "%s%s", each, nextSibling(p) ? "," : "");
    Delete(each);
  }
  Append(given, ")>");
  if (Equal(given, arguments) && !Len(suffix)) {
    String *name = SwigType_templateprefix(scope);
    Node *found = Swig_symbol_clookup(name, 0);
    Parm *own = found && Equal(nodeType(found), "template") ? Getattr(found, "templateparms") : 0;
    if (own && ParmList_len(own) == ParmList_len(template_parameters)) {
      declared = NewStringf("%s<(", name);
      for (p = own; p; p = nextSibling(p))     /* As 'cpp_template_decl' enters it. */
        Printf(declared, "%s%s", Getattr(p, "name") ? Getattr(p, "name") : Getattr(p, "type"), nextSibling(p) ? "," : "");
      Append(declared, ")>");
    }
    Delete(name);
  }
  Delete(given);
  Delete(suffix);
  Delete(arguments);
  return declared;
}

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
    if (!ns) {     /* swig4ada */
      String *declared = swig4ada_scope_as_declared(prefix);
      if (declared) {
	Delete(prefix);
	prefix = declared;
	ns = Swig_symbol_clookup(prefix, 0);
      }
    }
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

/* swig4ada: a structure with no tag, outside any class, which a typedef names by pointers alone ('typedef struct { int a; }
   *P;'): nothing names the structure, so upstream drops the typedef. Each such pointer is kept for a language module which
   takes nested classes with no name, as one to what is not known, 'void *', and says so ("ada:nameless"). Returns whether
   the declarators are such. */

static int swig4ada_are_nameless_pointers(const String *storage, Node *decls) {
  Node *n;
  if (!cparse_keep_unnamed_nested || currentOuterClass || !storage || !Equal(storage, "typedef"))
    return 0;
  for (n = decls; n; n = nextSibling(n)) {
    SwigType *rest = Copy(Getattr(n, "decl"));
    int pointers = 0;
    while (SwigType_ispointer(rest) || SwigType_isqualifier(rest)) {
      pointers += SwigType_ispointer(rest);
      Delete(SwigType_pop(rest));
    }
    if (!pointers || Len(rest)) {
      Delete(rest);
      return 0;
    }
    Delete(rest);
  }
  for (n = decls; n; n = nextSibling(n)) {
    Delattr(n, "nested:unnamedtype");
    Setattr(n, "type", "void");
    Setattr(n, "storage", "typedef");
    SetFlag(n, "ada:nameless");
  }
  return 1;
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

/* swig4ada: as upstream has it since 4.6.0. Whether the qualifiers after a declarator of the type 'type' are those of the
   declared function ('int f (int) const;'). They are those of the last function type in 'type', which is another where the
   declarator is a pointer to a member function ('static int (C::*const p) (int) const = &C::f;'), or a function which
   returns one ('static int (C::*f ()) (int) const;'). */
static int declarator_qualifiers_are_own(SwigType *type) {
  List *elements = SwigType_split(type);
  int functions = 0;
  int own;
  Iterator element;
  for (element = First(elements); element.item; element = Next(element)) {
    if (SwigType_isfunction(element.item))
      functions++;
  }
  own = functions == 0 || (functions == 1 && SwigType_isfunction(Getitem(elements, 0)));
  Delete(elements);
  return own;
}

/* swig4ada: the type of a declarator with the qualifiers after it put where they belong. Those which are not the declared
   function's are none of the declaration's: it is not refused for being 'static', and is for no rvalue alone. */
/* What is left of the further declarators of a declaration once those are taken out which define what is declared elsewhere ('b' of
   'int S::a = 1, S::b = 2;'), as the grammar takes out the first. Upstream keeps them, and warns that 'S::b' is no identifier. */
static Node *swig4ada_less_definitions(Node *tail) {
  Node *kept = 0, *last = 0, *next;
  for (; tail; tail = next) {
    String *name = Getattr(tail, "name");
    String *prefix = name ? Swig_scopename_prefix(name) : 0;
    next = nextSibling(tail);
    if (prefix && !(Namespaceprefix && Equal(prefix, Namespaceprefix)) && !(Classprefix && Equal(prefix, Classprefix))) {
      Delete(prefix);
      continue;
    }
    if (prefix) {
      String *alone = Swig_scopename_last(name);
      Setattr(tail, "name", alone);
      Delete(alone);
      Delete(prefix);
    }
    set_previousSibling(tail, last);
    if (last)
      set_nextSibling(last, tail);
    else
      kept = tail;
    last = tail;
    set_nextSibling(tail, 0);
  }
  return kept;
}

/* The 'noexcept' of a typedef of a pointer to a member function is a part of its type, as C++17 has it ('typedef int (C::*M) () const
   noexcept;'): the wrapper did not compile for a function which takes one. One of a pointer to a plain function is left out, as it is
   of no use to a wrapper, which converts the pointer. */
static void swig4ada_typedef_is_noexcept(const String *storage, SwigType *type, const String *nexcept, SwigType **qualifier) {
  if (storage && Equal(storage, "typedef") && type && SwigType_ismemberpointer(type) && nexcept && Equal(nexcept, "true")) {
    if (!*qualifier)
      *qualifier = NewStringEmpty();
    swig4ada_add_noexcept(*qualifier);
  }
}

static SwigType *swig4ada_qualified_declarator(SwigType *type, SwigType **qualifier, SwigType **refqualifier) {
  SwigType *qualified = *qualifier ? add_qualifier_to_declarator(type, *qualifier) : type;
  if (!declarator_qualifiers_are_own(type))
    *qualifier = *refqualifier = 0;
  return qualified;
}


#line 3391 "CParse/parser.c"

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
  YYSYMBOL_USER_LITERAL = 13,              /* USER_LITERAL  */
  YYSYMBOL_END_OF_BRACES = 14,             /* END_OF_BRACES  */
  YYSYMBOL_BRACES_AND_MORE = 15,           /* BRACES_AND_MORE  */
  YYSYMBOL_NUM_INT = 16,                   /* NUM_INT  */
  YYSYMBOL_NUM_DOUBLE = 17,                /* NUM_DOUBLE  */
  YYSYMBOL_NUM_FLOAT = 18,                 /* NUM_FLOAT  */
  YYSYMBOL_NUM_LONGDOUBLE = 19,            /* NUM_LONGDOUBLE  */
  YYSYMBOL_NUM_UNSIGNED = 20,              /* NUM_UNSIGNED  */
  YYSYMBOL_NUM_LONG = 21,                  /* NUM_LONG  */
  YYSYMBOL_NUM_ULONG = 22,                 /* NUM_ULONG  */
  YYSYMBOL_NUM_LONGLONG = 23,              /* NUM_LONGLONG  */
  YYSYMBOL_NUM_ULONGLONG = 24,             /* NUM_ULONGLONG  */
  YYSYMBOL_NUM_BOOL = 25,                  /* NUM_BOOL  */
  YYSYMBOL_TYPEDEF = 26,                   /* TYPEDEF  */
  YYSYMBOL_TYPE_INT = 27,                  /* TYPE_INT  */
  YYSYMBOL_TYPE_UNSIGNED = 28,             /* TYPE_UNSIGNED  */
  YYSYMBOL_TYPE_SHORT = 29,                /* TYPE_SHORT  */
  YYSYMBOL_TYPE_LONG = 30,                 /* TYPE_LONG  */
  YYSYMBOL_TYPE_FLOAT = 31,                /* TYPE_FLOAT  */
  YYSYMBOL_TYPE_DOUBLE = 32,               /* TYPE_DOUBLE  */
  YYSYMBOL_TYPE_CHAR = 33,                 /* TYPE_CHAR  */
  YYSYMBOL_TYPE_WCHAR = 34,                /* TYPE_WCHAR  */
  YYSYMBOL_TYPE_VOID = 35,                 /* TYPE_VOID  */
  YYSYMBOL_TYPE_SIGNED = 36,               /* TYPE_SIGNED  */
  YYSYMBOL_TYPE_BOOL = 37,                 /* TYPE_BOOL  */
  YYSYMBOL_TYPE_COMPLEX = 38,              /* TYPE_COMPLEX  */
  YYSYMBOL_TYPE_NON_ISO_INT8 = 39,         /* TYPE_NON_ISO_INT8  */
  YYSYMBOL_TYPE_NON_ISO_INT16 = 40,        /* TYPE_NON_ISO_INT16  */
  YYSYMBOL_TYPE_NON_ISO_INT32 = 41,        /* TYPE_NON_ISO_INT32  */
  YYSYMBOL_TYPE_NON_ISO_INT64 = 42,        /* TYPE_NON_ISO_INT64  */
  YYSYMBOL_LPAREN = 43,                    /* LPAREN  */
  YYSYMBOL_RPAREN = 44,                    /* RPAREN  */
  YYSYMBOL_COMMA = 45,                     /* COMMA  */
  YYSYMBOL_SEMI = 46,                      /* SEMI  */
  YYSYMBOL_EXTERN = 47,                    /* EXTERN  */
  YYSYMBOL_LBRACE = 48,                    /* LBRACE  */
  YYSYMBOL_RBRACE = 49,                    /* RBRACE  */
  YYSYMBOL_PERIOD = 50,                    /* PERIOD  */
  YYSYMBOL_ELLIPSIS = 51,                  /* ELLIPSIS  */
  YYSYMBOL_CONST_QUAL = 52,                /* CONST_QUAL  */
  YYSYMBOL_VOLATILE = 53,                  /* VOLATILE  */
  YYSYMBOL_REGISTER = 54,                  /* REGISTER  */
  YYSYMBOL_STRUCT = 55,                    /* STRUCT  */
  YYSYMBOL_UNION = 56,                     /* UNION  */
  YYSYMBOL_EQUAL = 57,                     /* EQUAL  */
  YYSYMBOL_SIZEOF = 58,                    /* SIZEOF  */
  YYSYMBOL_ALIGNOF = 59,                   /* ALIGNOF  */
  YYSYMBOL_MODULE = 60,                    /* MODULE  */
  YYSYMBOL_LBRACKET = 61,                  /* LBRACKET  */
  YYSYMBOL_RBRACKET = 62,                  /* RBRACKET  */
  YYSYMBOL_BEGINFILE = 63,                 /* BEGINFILE  */
  YYSYMBOL_ENDOFFILE = 64,                 /* ENDOFFILE  */
  YYSYMBOL_CONSTANT = 65,                  /* CONSTANT  */
  YYSYMBOL_RENAME = 66,                    /* RENAME  */
  YYSYMBOL_NAMEWARN = 67,                  /* NAMEWARN  */
  YYSYMBOL_EXTEND = 68,                    /* EXTEND  */
  YYSYMBOL_PRAGMA = 69,                    /* PRAGMA  */
  YYSYMBOL_FEATURE = 70,                   /* FEATURE  */
  YYSYMBOL_VARARGS = 71,                   /* VARARGS  */
  YYSYMBOL_ENUM = 72,                      /* ENUM  */
  YYSYMBOL_CLASS = 73,                     /* CLASS  */
  YYSYMBOL_TYPENAME = 74,                  /* TYPENAME  */
  YYSYMBOL_PRIVATE = 75,                   /* PRIVATE  */
  YYSYMBOL_PUBLIC = 76,                    /* PUBLIC  */
  YYSYMBOL_PROTECTED = 77,                 /* PROTECTED  */
  YYSYMBOL_COLON = 78,                     /* COLON  */
  YYSYMBOL_STATIC = 79,                    /* STATIC  */
  YYSYMBOL_VIRTUAL = 80,                   /* VIRTUAL  */
  YYSYMBOL_FRIEND = 81,                    /* FRIEND  */
  YYSYMBOL_THROW = 82,                     /* THROW  */
  YYSYMBOL_CATCH = 83,                     /* CATCH  */
  YYSYMBOL_EXPLICIT = 84,                  /* EXPLICIT  */
  YYSYMBOL_STATIC_ASSERT = 85,             /* STATIC_ASSERT  */
  YYSYMBOL_CONSTEXPR = 86,                 /* CONSTEXPR  */
  YYSYMBOL_CONSTEVAL = 87,                 /* CONSTEVAL  */
  YYSYMBOL_THREAD_LOCAL = 88,              /* THREAD_LOCAL  */
  YYSYMBOL_DECLTYPE = 89,                  /* DECLTYPE  */
  YYSYMBOL_AUTO = 90,                      /* AUTO  */
  YYSYMBOL_NOEXCEPT = 91,                  /* NOEXCEPT  */
  YYSYMBOL_OVERRIDE = 92,                  /* OVERRIDE  */
  YYSYMBOL_FINAL = 93,                     /* FINAL  */
  YYSYMBOL_CONCEPT = 94,                   /* CONCEPT  */
  YYSYMBOL_REQUIRES = 95,                  /* REQUIRES  */
  YYSYMBOL_USING = 96,                     /* USING  */
  YYSYMBOL_NAMESPACE = 97,                 /* NAMESPACE  */
  YYSYMBOL_NATIVE = 98,                    /* NATIVE  */
  YYSYMBOL_INLINE = 99,                    /* INLINE  */
  YYSYMBOL_TYPEMAP = 100,                  /* TYPEMAP  */
  YYSYMBOL_ECHO = 101,                     /* ECHO  */
  YYSYMBOL_APPLY = 102,                    /* APPLY  */
  YYSYMBOL_CLEAR = 103,                    /* CLEAR  */
  YYSYMBOL_SWIGTEMPLATE = 104,             /* SWIGTEMPLATE  */
  YYSYMBOL_FRAGMENT = 105,                 /* FRAGMENT  */
  YYSYMBOL_WARN = 106,                     /* WARN  */
  YYSYMBOL_LESSTHAN = 107,                 /* LESSTHAN  */
  YYSYMBOL_GREATERTHAN = 108,              /* GREATERTHAN  */
  YYSYMBOL_DELETE_KW = 109,                /* DELETE_KW  */
  YYSYMBOL_DEFAULT = 110,                  /* DEFAULT  */
  YYSYMBOL_LESSTHAN_OPERATOR = 111,        /* LESSTHAN_OPERATOR  */
  YYSYMBOL_GREATERTHAN_OPERATOR = 112,     /* GREATERTHAN_OPERATOR  */
  YYSYMBOL_LAND_OPERATOR = 113,            /* LAND_OPERATOR  */
  YYSYMBOL_AND_OPERATOR = 114,             /* AND_OPERATOR  */
  YYSYMBOL_STAR_OPERATOR = 115,            /* STAR_OPERATOR  */
  YYSYMBOL_LAMBDA = 116,                   /* LAMBDA  */
  YYSYMBOL_CALL_LPAREN = 117,              /* CALL_LPAREN  */
  YYSYMBOL_VALUE_LPAREN = 118,             /* VALUE_LPAREN  */
  YYSYMBOL_NAME_LPAREN = 119,              /* NAME_LPAREN  */
  YYSYMBOL_TYPE_EQUAL = 120,               /* TYPE_EQUAL  */
  YYSYMBOL_TEMPLATE_INSTANCE = 121,        /* TEMPLATE_INSTANCE  */
  YYSYMBOL_INCREMENT = 122,                /* INCREMENT  */
  YYSYMBOL_ASSIGNMENT = 123,               /* ASSIGNMENT  */
  YYSYMBOL_NAMED_CAST = 124,               /* NAMED_CAST  */
  YYSYMBOL_LESSTHANOREQUALTO = 125,        /* LESSTHANOREQUALTO  */
  YYSYMBOL_GREATERTHANOREQUALTO = 126,     /* GREATERTHANOREQUALTO  */
  YYSYMBOL_EQUALTO = 127,                  /* EQUALTO  */
  YYSYMBOL_NOTEQUALTO = 128,               /* NOTEQUALTO  */
  YYSYMBOL_LESSEQUALGREATER = 129,         /* LESSEQUALGREATER  */
  YYSYMBOL_ARROW = 130,                    /* ARROW  */
  YYSYMBOL_ARROWSTAR = 131,                /* ARROWSTAR  */
  YYSYMBOL_QUESTIONMARK = 132,             /* QUESTIONMARK  */
  YYSYMBOL_TYPES = 133,                    /* TYPES  */
  YYSYMBOL_PARMS = 134,                    /* PARMS  */
  YYSYMBOL_NONID = 135,                    /* NONID  */
  YYSYMBOL_DSTAR = 136,                    /* DSTAR  */
  YYSYMBOL_DCNOT = 137,                    /* DCNOT  */
  YYSYMBOL_TEMPLATE = 138,                 /* TEMPLATE  */
  YYSYMBOL_OPERATOR = 139,                 /* OPERATOR  */
  YYSYMBOL_CONVERSIONOPERATOR = 140,       /* CONVERSIONOPERATOR  */
  YYSYMBOL_PARSETYPE = 141,                /* PARSETYPE  */
  YYSYMBOL_PARSEPARM = 142,                /* PARSEPARM  */
  YYSYMBOL_PARSEPARMS = 143,               /* PARSEPARMS  */
  YYSYMBOL_DOXYGENSTRING = 144,            /* DOXYGENSTRING  */
  YYSYMBOL_DOXYGENPOSTSTRING = 145,        /* DOXYGENPOSTSTRING  */
  YYSYMBOL_LOR = 146,                      /* LOR  */
  YYSYMBOL_LAND = 147,                     /* LAND  */
  YYSYMBOL_OR = 148,                       /* OR  */
  YYSYMBOL_XOR = 149,                      /* XOR  */
  YYSYMBOL_AND = 150,                      /* AND  */
  YYSYMBOL_LSHIFT = 151,                   /* LSHIFT  */
  YYSYMBOL_RSHIFT = 152,                   /* RSHIFT  */
  YYSYMBOL_PLUS = 153,                     /* PLUS  */
  YYSYMBOL_MINUS = 154,                    /* MINUS  */
  YYSYMBOL_STAR = 155,                     /* STAR  */
  YYSYMBOL_SLASH = 156,                    /* SLASH  */
  YYSYMBOL_MODULO = 157,                   /* MODULO  */
  YYSYMBOL_UMINUS = 158,                   /* UMINUS  */
  YYSYMBOL_NOT = 159,                      /* NOT  */
  YYSYMBOL_LNOT = 160,                     /* LNOT  */
  YYSYMBOL_CAST = 161,                     /* CAST  */
  YYSYMBOL_DCOLON = 162,                   /* DCOLON  */
  YYSYMBOL_YYACCEPT = 163,                 /* $accept  */
  YYSYMBOL_program = 164,                  /* program  */
  YYSYMBOL_interface = 165,                /* interface  */
  YYSYMBOL_declaration = 166,              /* declaration  */
  YYSYMBOL_swig_directive = 167,           /* swig_directive  */
  YYSYMBOL_extend_directive = 168,         /* extend_directive  */
  YYSYMBOL_169_1 = 169,                    /* $@1  */
  YYSYMBOL_apply_directive = 170,          /* apply_directive  */
  YYSYMBOL_clear_directive = 171,          /* clear_directive  */
  YYSYMBOL_constant_directive = 172,       /* constant_directive  */
  YYSYMBOL_echo_directive = 173,           /* echo_directive  */
  YYSYMBOL_stringtype = 174,               /* stringtype  */
  YYSYMBOL_fname = 175,                    /* fname  */
  YYSYMBOL_fragment_directive = 176,       /* fragment_directive  */
  YYSYMBOL_include_directive = 177,        /* include_directive  */
  YYSYMBOL_178_2 = 178,                    /* @2  */
  YYSYMBOL_includetype = 179,              /* includetype  */
  YYSYMBOL_inline_directive = 180,         /* inline_directive  */
  YYSYMBOL_insert_directive = 181,         /* insert_directive  */
  YYSYMBOL_module_directive = 182,         /* module_directive  */
  YYSYMBOL_native_directive = 183,         /* native_directive  */
  YYSYMBOL_pragma_directive = 184,         /* pragma_directive  */
  YYSYMBOL_pragma_arg = 185,               /* pragma_arg  */
  YYSYMBOL_pragma_lang = 186,              /* pragma_lang  */
  YYSYMBOL_rename_directive = 187,         /* rename_directive  */
  YYSYMBOL_rename_namewarn = 188,          /* rename_namewarn  */
  YYSYMBOL_feature_directive = 189,        /* feature_directive  */
  YYSYMBOL_stringbracesemi = 190,          /* stringbracesemi  */
  YYSYMBOL_featattr = 191,                 /* featattr  */
  YYSYMBOL_varargs_directive = 192,        /* varargs_directive  */
  YYSYMBOL_varargs_parms = 193,            /* varargs_parms  */
  YYSYMBOL_typemap_directive = 194,        /* typemap_directive  */
  YYSYMBOL_typemap_type = 195,             /* typemap_type  */
  YYSYMBOL_tm_list = 196,                  /* tm_list  */
  YYSYMBOL_tm_list_builder = 197,          /* tm_list_builder  */
  YYSYMBOL_typemap_parm = 198,             /* typemap_parm  */
  YYSYMBOL_types_directive = 199,          /* types_directive  */
  YYSYMBOL_template_directive = 200,       /* template_directive  */
  YYSYMBOL_warn_directive = 201,           /* warn_directive  */
  YYSYMBOL_c_declaration = 202,            /* c_declaration  */
  YYSYMBOL_203_3 = 203,                    /* $@3  */
  YYSYMBOL_204_4 = 204,                    /* $@4  */
  YYSYMBOL_c_decl = 205,                   /* c_decl  */
  YYSYMBOL_auto_type = 206,                /* auto_type  */
  YYSYMBOL_c_decl_tail = 207,              /* c_decl_tail  */
  YYSYMBOL_208_5 = 208,                    /* $@5  */
  YYSYMBOL_209_6 = 209,                    /* $@6  */
  YYSYMBOL_c_decl_after_braces = 210,      /* c_decl_after_braces  */
  YYSYMBOL_211_7 = 211,                    /* @7  */
  YYSYMBOL_212_8 = 212,                    /* $@8  */
  YYSYMBOL_value_in_brackets = 213,        /* value_in_brackets  */
  YYSYMBOL_initializer = 214,              /* initializer  */
  YYSYMBOL_215_9 = 215,                    /* @9  */
  YYSYMBOL_216_10 = 216,                   /* @10  */
  YYSYMBOL_cpp_trailing_rettype = 217,     /* cpp_trailing_rettype  */
  YYSYMBOL_cpp_trailing_declarator = 218,  /* cpp_trailing_declarator  */
  YYSYMBOL_cpp_lambda_decl = 219,          /* cpp_lambda_decl  */
  YYSYMBOL_lambda_constexpr = 220,         /* lambda_constexpr  */
  YYSYMBOL_lambda_introducer = 221,        /* lambda_introducer  */
  YYSYMBOL_lambda_template = 222,          /* lambda_template  */
  YYSYMBOL_lambda_body = 223,              /* lambda_body  */
  YYSYMBOL_lambda_tail = 224,              /* lambda_tail  */
  YYSYMBOL_225_11 = 225,                   /* $@11  */
  YYSYMBOL_c_enum_key = 226,               /* c_enum_key  */
  YYSYMBOL_c_enum_inherit = 227,           /* c_enum_inherit  */
  YYSYMBOL_c_enum_forward_decl = 228,      /* c_enum_forward_decl  */
  YYSYMBOL_enum_closed = 229,              /* enum_closed  */
  YYSYMBOL_enum_opened = 230,              /* enum_opened  */
  YYSYMBOL_c_enum_decl = 231,              /* c_enum_decl  */
  YYSYMBOL_c_constructor_decl = 232,       /* c_constructor_decl  */
  YYSYMBOL_deduction_guide = 233,          /* deduction_guide  */
  YYSYMBOL_cpp_declaration = 234,          /* cpp_declaration  */
  YYSYMBOL_cpp_class_decl = 235,           /* cpp_class_decl  */
  YYSYMBOL_236_12 = 236,                   /* @12  */
  YYSYMBOL_237_13 = 237,                   /* $@13  */
  YYSYMBOL_238_14 = 238,                   /* @14  */
  YYSYMBOL_239_15 = 239,                   /* $@15  */
  YYSYMBOL_storage_after_definition = 240, /* storage_after_definition  */
  YYSYMBOL_cpp_opt_declarators = 241,      /* cpp_opt_declarators  */
  YYSYMBOL_cpp_forward_class_decl = 242,   /* cpp_forward_class_decl  */
  YYSYMBOL_cpp_template_decl = 243,        /* cpp_template_decl  */
  YYSYMBOL_244_16 = 244,                   /* $@16  */
  YYSYMBOL_cpp_template_possible = 245,    /* cpp_template_possible  */
  YYSYMBOL_cpp_concept_decl = 246,         /* cpp_concept_decl  */
  YYSYMBOL_247_17 = 247,                   /* @17  */
  YYSYMBOL_template_parms = 248,           /* template_parms  */
  YYSYMBOL_template_parms_builder = 249,   /* template_parms_builder  */
  YYSYMBOL_templateparameter = 250,        /* templateparameter  */
  YYSYMBOL_using_declarator = 251,         /* using_declarator  */
  YYSYMBOL_using_declarators = 252,        /* using_declarators  */
  YYSYMBOL_cpp_using_decl = 253,           /* cpp_using_decl  */
  YYSYMBOL_using_conversion = 254,         /* using_conversion  */
  YYSYMBOL_using_scope = 255,              /* using_scope  */
  YYSYMBOL_cpp_namespace_decl = 256,       /* cpp_namespace_decl  */
  YYSYMBOL_257_18 = 257,                   /* @18  */
  YYSYMBOL_258_19 = 258,                   /* @19  */
  YYSYMBOL_cpp_members = 259,              /* cpp_members  */
  YYSYMBOL_cpp_members_builder = 260,      /* cpp_members_builder  */
  YYSYMBOL_cpp_member_no_dox = 261,        /* cpp_member_no_dox  */
  YYSYMBOL_cpp_member = 262,               /* cpp_member  */
  YYSYMBOL_263_20 = 263,                   /* $@20  */
  YYSYMBOL_cpp_constructor_decl = 264,     /* cpp_constructor_decl  */
  YYSYMBOL_cpp_destructor_decl = 265,      /* cpp_destructor_decl  */
  YYSYMBOL_cpp_conversion_operator = 266,  /* cpp_conversion_operator  */
  YYSYMBOL_cpp_catch_decl = 267,           /* cpp_catch_decl  */
  YYSYMBOL_cpp_static_assert = 268,        /* cpp_static_assert  */
  YYSYMBOL_cpp_protection_decl = 269,      /* cpp_protection_decl  */
  YYSYMBOL_cpp_swig_directive = 270,       /* cpp_swig_directive  */
  YYSYMBOL_cpp_vend = 271,                 /* cpp_vend  */
  YYSYMBOL_anonymous_bitfield = 272,       /* anonymous_bitfield  */
  YYSYMBOL_anon_bitfield_type = 273,       /* anon_bitfield_type  */
  YYSYMBOL_storage_class = 274,            /* storage_class  */
  YYSYMBOL_storage_class_list = 275,       /* storage_class_list  */
  YYSYMBOL_storage_class_raw = 276,        /* storage_class_raw  */
  YYSYMBOL_parms = 277,                    /* parms  */
  YYSYMBOL_rawparms = 278,                 /* rawparms  */
  YYSYMBOL_parm_no_dox = 279,              /* parm_no_dox  */
  YYSYMBOL_auto_parameter_type = 280,      /* auto_parameter_type  */
  YYSYMBOL_parm = 281,                     /* parm  */
  YYSYMBOL_valparms = 282,                 /* valparms  */
  YYSYMBOL_valparms_builder = 283,         /* valparms_builder  */
  YYSYMBOL_valparm = 284,                  /* valparm  */
  YYSYMBOL_def_args = 285,                 /* def_args  */
  YYSYMBOL_qualified_parameters = 286,     /* qualified_parameters  */
  YYSYMBOL_parameter_declarator = 287,     /* parameter_declarator  */
  YYSYMBOL_plain_declarator = 288,         /* plain_declarator  */
  YYSYMBOL_declarator = 289,               /* declarator  */
  YYSYMBOL_notso_direct_declarator = 290,  /* notso_direct_declarator  */
  YYSYMBOL_direct_declarator = 291,        /* direct_declarator  */
  YYSYMBOL_abstract_declarator = 292,      /* abstract_declarator  */
  YYSYMBOL_direct_abstract_declarator = 293, /* direct_abstract_declarator  */
  YYSYMBOL_pointer = 294,                  /* pointer  */
  YYSYMBOL_further_member_pointer = 295,   /* further_member_pointer  */
  YYSYMBOL_member_pointer_tail = 296,      /* member_pointer_tail  */
  YYSYMBOL_unnamed_declarator = 297,       /* unnamed_declarator  */
  YYSYMBOL_qualifiers_of_a_type = 298,     /* qualifiers_of_a_type  */
  YYSYMBOL_noexcept_of_a_type = 299,       /* noexcept_of_a_type  */
  YYSYMBOL_cv_ref_qualifier = 300,         /* cv_ref_qualifier  */
  YYSYMBOL_ref_qualifier = 301,            /* ref_qualifier  */
  YYSYMBOL_type_qualifier = 302,           /* type_qualifier  */
  YYSYMBOL_type_qualifier_raw = 303,       /* type_qualifier_raw  */
  YYSYMBOL_type = 304,                     /* type  */
  YYSYMBOL_rawtype = 305,                  /* rawtype  */
  YYSYMBOL_type_right = 306,               /* type_right  */
  YYSYMBOL_decltype = 307,                 /* decltype  */
  YYSYMBOL_decltype_alone = 308,           /* decltype_alone  */
  YYSYMBOL_309_21 = 309,                   /* @21  */
  YYSYMBOL_310_22 = 310,                   /* @22  */
  YYSYMBOL_decltypeexpr = 311,             /* decltypeexpr  */
  YYSYMBOL_primitive_type = 312,           /* primitive_type  */
  YYSYMBOL_primitive_type_list = 313,      /* primitive_type_list  */
  YYSYMBOL_type_specifier = 314,           /* type_specifier  */
  YYSYMBOL_definetype = 315,               /* definetype  */
  YYSYMBOL_default_delete = 316,           /* default_delete  */
  YYSYMBOL_deleted_definition = 317,       /* deleted_definition  */
  YYSYMBOL_explicit_default = 318,         /* explicit_default  */
  YYSYMBOL_ename = 319,                    /* ename  */
  YYSYMBOL_constant_directives = 320,      /* constant_directives  */
  YYSYMBOL_optional_ignored_defines = 321, /* optional_ignored_defines  */
  YYSYMBOL_optional_enum_value_defines = 322, /* optional_enum_value_defines  */
  YYSYMBOL_enumlist = 323,                 /* enumlist  */
  YYSYMBOL_enumlist_item = 324,            /* enumlist_item  */
  YYSYMBOL_edecl_with_dox = 325,           /* edecl_with_dox  */
  YYSYMBOL_edecl = 326,                    /* edecl  */
  YYSYMBOL_etype = 327,                    /* etype  */
  YYSYMBOL_expr = 328,                     /* expr  */
  YYSYMBOL_opens_a_call = 329,             /* opens_a_call  */
  YYSYMBOL_exprmem = 330,                  /* exprmem  */
  YYSYMBOL_constraint = 331,               /* constraint  */
  YYSYMBOL_constraint_or = 332,            /* constraint_or  */
  YYSYMBOL_constraint_and = 333,           /* constraint_and  */
  YYSYMBOL_constraint_primary = 334,       /* constraint_primary  */
  YYSYMBOL_335_23 = 335,                   /* @23  */
  YYSYMBOL_requires_expression = 336,      /* requires_expression  */
  YYSYMBOL_requirement_parameter_list_opt = 337, /* requirement_parameter_list_opt  */
  YYSYMBOL_requirement_body = 338,         /* requirement_body  */
  YYSYMBOL_member_of_brackets = 339,       /* member_of_brackets  */
  YYSYMBOL_user_literal = 340,             /* user_literal  */
  YYSYMBOL_exprsimple = 341,               /* exprsimple  */
  YYSYMBOL_valexpr = 342,                  /* valexpr  */
  YYSYMBOL_exprnum = 343,                  /* exprnum  */
  YYSYMBOL_exprcomma = 344,                /* exprcomma  */
  YYSYMBOL_exprcompound = 345,             /* exprcompound  */
  YYSYMBOL_fold_operator = 346,            /* fold_operator  */
  YYSYMBOL_variadic_opt = 347,             /* variadic_opt  */
  YYSYMBOL_inherit = 348,                  /* inherit  */
  YYSYMBOL_raw_inherit = 349,              /* raw_inherit  */
  YYSYMBOL_350_24 = 350,                   /* $@24  */
  YYSYMBOL_base_list = 351,                /* base_list  */
  YYSYMBOL_base_specifier = 352,           /* base_specifier  */
  YYSYMBOL_353_25 = 353,                   /* @25  */
  YYSYMBOL_354_26 = 354,                   /* @26  */
  YYSYMBOL_base_name = 355,                /* base_name  */
  YYSYMBOL_access_specifier = 356,         /* access_specifier  */
  YYSYMBOL_templcpptype = 357,             /* templcpptype  */
  YYSYMBOL_cpptype = 358,                  /* cpptype  */
  YYSYMBOL_classkey = 359,                 /* classkey  */
  YYSYMBOL_classkeyopt = 360,              /* classkeyopt  */
  YYSYMBOL_opt_virtual = 361,              /* opt_virtual  */
  YYSYMBOL_virt_specifier_seq = 362,       /* virt_specifier_seq  */
  YYSYMBOL_virt_specifier_seq_opt = 363,   /* virt_specifier_seq_opt  */
  YYSYMBOL_requires_clause_opt = 364,      /* requires_clause_opt  */
  YYSYMBOL_class_virt_specifier_opt = 365, /* class_virt_specifier_opt  */
  YYSYMBOL_exception_specification = 366,  /* exception_specification  */
  YYSYMBOL_qualifiers_exception_specification = 367, /* qualifiers_exception_specification  */
  YYSYMBOL_cpp_const = 368,                /* cpp_const  */
  YYSYMBOL_ctor_end = 369,                 /* ctor_end  */
  YYSYMBOL_ctor_initializer = 370,         /* ctor_initializer  */
  YYSYMBOL_mem_initializer_list = 371,     /* mem_initializer_list  */
  YYSYMBOL_mem_initializer = 372,          /* mem_initializer  */
  YYSYMBOL_less_valparms_greater = 373,    /* less_valparms_greater  */
  YYSYMBOL_identifier = 374,               /* identifier  */
  YYSYMBOL_idstring = 375,                 /* idstring  */
  YYSYMBOL_idstringopt = 376,              /* idstringopt  */
  YYSYMBOL_idcolon = 377,                  /* idcolon  */
  YYSYMBOL_idcolontail = 378,              /* idcolontail  */
  YYSYMBOL_idtemplate = 379,               /* idtemplate  */
  YYSYMBOL_idtemplatetemplate = 380,       /* idtemplatetemplate  */
  YYSYMBOL_idcolonnt = 381,                /* idcolonnt  */
  YYSYMBOL_idcolontailnt = 382,            /* idcolontailnt  */
  YYSYMBOL_string = 383,                   /* string  */
  YYSYMBOL_wstring = 384,                  /* wstring  */
  YYSYMBOL_stringbrace = 385,              /* stringbrace  */
  YYSYMBOL_options = 386,                  /* options  */
  YYSYMBOL_kwargs = 387,                   /* kwargs  */
  YYSYMBOL_kwargs_builder = 388,           /* kwargs_builder  */
  YYSYMBOL_stringnum = 389                 /* stringnum  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;


/* Second part of user prologue.  */
#line 3659 "CParse/parser.y"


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

/* swig4ada: the parameters of the declaration which is being read, so far. A 'decltype' may name one, in the type of a later
 * parameter or of the result ('auto f (int a) -> decltype (a)'), and a variable of that name elsewhere was taken for it. */
static List *swig4ada_parameters = 0;

void cparse_forget_the_parameters(void) {
  if (swig4ada_parameters && Len(swig4ada_parameters))
    Clear(swig4ada_parameters);
}

static void swig4ada_note_a_parameter(Parm *p) {
  if (!cparse_cplusplus || !Getattr(p, "name"))
    return;
  if (!swig4ada_parameters)
    swig4ada_parameters = NewList();
  Append(swig4ada_parameters, p);
}

/* What a name stands for in an operand: a parameter, or what the scope has by it ('scope', or the current one where it is null). */
static Node *swig4ada_parameter(const String *name) {
  int i;
  for (i = swig4ada_parameters ? Len(swig4ada_parameters) : 0; i > 0; i--) {
    if (Equal(Getattr(Getitem(swig4ada_parameters, i - 1), "name"), name))
      return Getitem(swig4ada_parameters, i - 1);
  }
  return 0;
}

static Node *swig4ada_named(const String *name, Symtab *scope) {
  Node *n = scope ? 0 : swig4ada_parameter(name);
  return n ? n : Swig_symbol_clookup(name, scope);
}

/* The type which a parameter or a variable is declared with. A parameter which is an array or a function is a pointer. */
static SwigType *swig4ada_declared_type(Node *n) {
  SwigType *type = declared_type(n);
  if (type && Equal(nodeType(n), "parm")) {
    if (SwigType_isarray(type)) {
      SwigType_del_array(type);
      SwigType_add_pointer(type);
    } else if (SwigType_isfunction(type)) {
      SwigType_add_pointer(type);
    }
  }
  return type;
}

/* swig4ada: the type of an operand, which is read from its text: a name, a literal, and what '*', '&', '[]', '.' and '->' make
 * of one, with brackets ('*p', 'table [0]', 'p->next', '(q.name)'). Each is worked out from the declaration of the name and of the
 * members. A call, an operator of two operands, and an operator which a class may define itself are not read. */
struct swig4ada_operand {
  SwigType *declared;     /* That which its declaration states, of a name or a member which stands in no brackets. */
  SwigType *type;         /* That of the expression: less a reference, and with the qualifiers of the object. */
  int is_object;          /* An lvalue. */
};

static void qualify_type(SwigType *type, String *qualifier);
static const char *swig4ada_read_an_operand(const char *c, struct swig4ada_operand *o, Symtab *scope);

static void swig4ada_set_operand(struct swig4ada_operand *o, SwigType *declared, SwigType *type, int is_object) {
  Delete(o->declared);
  Delete(o->type);
  o->declared = declared;
  o->type = type;
  o->is_object = is_object;
}

static const char *swig4ada_past_blanks(const char *c) {
  while (isspace((unsigned char) *c))
    c++;
  return c;
}

/* The type less its typedefs, where one of them may hide what it is, and less its qualifiers, of which it is told. */
static SwigType *swig4ada_bare_type(const SwigType *type, Symtab *scope, int *is_constant) {
  SwigType *bare = Copy(type);
  int i;
  for (i = 0; i < 2; i++) {
    while (SwigType_isqualifier(bare)) {
      String *qualifier = SwigType_pop(bare);
      if (Strstr(qualifier, "const"))
	*is_constant = 1;
      Delete(qualifier);
    }
    if (i == 0 && SwigType_issimple(bare)) {
      SwigType *reduced = Swig_symbol_typedef_reduce(bare, scope);
      Delete(bare);
      bare = reduced;
    }
  }
  return bare;
}

/* What the operand points to, or the first of its elements: '*p' and 'table [0]'. */
static int swig4ada_take_an_element(struct swig4ada_operand *o, Symtab *scope) {
  int is_constant = 0;
  SwigType *type = swig4ada_bare_type(o->type, scope, &is_constant);
  if (SwigType_isarray(type)) {
    SwigType_del_array(type);
    if (is_constant)
      SwigType_add_qualifier(type, "const");
  } else if (SwigType_ispointer(type)) {
    SwigType_del_pointer(type);
  } else {
    Delete(type);
    return 0;
  }
  if (SwigType_isfunction(type) || Len(type) == 0) {
    Delete(type);
    return 0;
  }
  swig4ada_set_operand(o, 0, type, 1);
  return 1;
}

/* A member of the object, or of what the operand points to. */
static int swig4ada_take_a_member(struct swig4ada_operand *o, const String *name, Symtab *scope) {
  int is_constant = 0;
  SwigType *type = swig4ada_bare_type(o->type, scope, &is_constant);
  Symtab *members;
  Node *n;
  Replaceall(type, "struct ", "");
  Replaceall(type, "union ", "");
  Replaceall(type, "class ", "");
  n = SwigType_issimple(type) ? Swig_symbol_clookup(type, scope) : 0;
  Delete(type);
  members = n && Equal(nodeType(n), "class") ? Getattr(n, "symtab") : 0;
  n = members ? Swig_symbol_clookup_local(name, members) : 0;
  if (!n || !Equal(nodeType(n), "cdecl") || Checkattr(n, "storage", "typedef") || SwigType_isfunction(Getattr(n, "decl")))
    return 0;
  type = swig4ada_declared_type(n);
  if (!type)
    return 0;
  {
    SwigType *declared = Copy(type);
    if (SwigType_isreference(type)) {
      SwigType_del_reference(type);
    } else if (SwigType_isrvalue_reference(type)) {
      SwigType_del_rvalue_reference(type);
    } else if (is_constant && !(Getattr(n, "storage") && (Strstr(Getattr(n, "storage"), "mutable") || Strstr(Getattr(n, "storage"), "static")))) {
      String *qualifier = NewString("q(const).");
      qualify_type(type, qualifier);
      Delete(qualifier);
    }
    swig4ada_set_operand(o, declared, type, 1);
  }
  return 1;
}

/* A number, a character or a text, whose type C gives by its form. */
static const char *swig4ada_read_a_literal(const char *c, struct swig4ada_operand *o) {
  const char *type = 0;
  const char *first = c;
  if (*c == '\'' || *c == '"') {
    const char quote = *c++;
    int length = 0;
    while (*c && *c != quote) {
      if (*c == '\\' && c[1])
	c++;
      c++;
      length++;
    }
    if (!*c)
      return 0;
    if (quote == '\'' && (length == 1 || first[1] == '\\'))
      type = cparse_cplusplus ? "char" : "int";
    if (!type)
      return 0;
    c++;
  } else {
    int is_hexadecimal = *c == '0' && (c[1] == 'x' || c[1] == 'X');
    int is_real = 0;
    while (isalnum((unsigned char) *c) || *c == '.' || (*c == '\'' && isxdigit((unsigned char) c[1]))
	   || ((*c == '+' || *c == '-') && (is_hexadecimal ? strchr("pP", c[-1]) != 0 : strchr("eE", c[-1]) != 0))) {
      if (*c == '.' || (is_hexadecimal ? strchr("pP", *c) != 0 : strchr("eE", *c) != 0))
	is_real = 1;
      c++;
    }
    if (is_real) {
      type = !is_hexadecimal && strchr("fF", c[-1]) ? "float" : strchr("lL", c[-1]) ? "long double" : isdigit((unsigned char) c[-1]) || c[-1] == '.' ? "double" : 0;
      if (isdigit((unsigned char) c[-1]) && memchr(first, 'f', c - first))     /* '0.5f32' */
	type = 0;
    } else {
      const char *suffix = c;
      int is_long = 0;
      int is_unsigned = 0;
      int is_decimal = *first != '0';
      unsigned long long value;
      String *digits = NewStringEmpty();
      while (suffix > first && strchr("uUlL", suffix[-1])) {
	suffix--;
	if (strchr("uU", *suffix))
	  is_unsigned++;
	else
	  is_long++;
      }
      for (; first < suffix; first++) {
	if (*first != '\'')
	  Putc(*first, digits);
      }
      {
	const char *text = Char(digits);
	char *rest;
	int is_binary = text[0] == '0' && (text[1] == 'b' || text[1] == 'B');
	errno = 0;
	value = strtoull(is_binary ? text + 2 : text, &rest, is_binary ? 2 : 0);
	if (*rest || errno || is_long > 2 || is_unsigned > 1)
	  is_long = 9;
      }
      Delete(digits);
      if (is_long == 9)
	return 0;
      if (value > 0x7fffffffULL && (is_decimal || value > 0xffffffffULL) && !is_long && !(is_unsigned && value <= 0xffffffffULL))
	is_long = 1;
      else if (value > 0x7fffffffULL && !is_long)
	is_unsigned = 1;
      if (value > 0x7fffffffffffffffULL && !is_unsigned) {
	if (is_decimal)
	  return 0;
	is_unsigned = 1;
      }
      type = is_long == 2 ? (is_unsigned ? "unsigned long long" : "long long") : is_long ? (is_unsigned ? "unsigned long" : "long") : is_unsigned ? "unsigned int" : "int";
    }
    if (!type)
      return 0;
  }
  swig4ada_set_operand(o, 0, NewString(type), 0);
  return c;
}

static const char *swig4ada_read_a_name(const char *c, struct swig4ada_operand *o, Symtab *scope) {
  String *name = NewStringEmpty();
  Node *n;
  while (isalnum((unsigned char) *c) || *c == '_' || (*c == ':' && c[1] == ':')) {
    if (*c == ':')
      Putc(*c++, name);
    Putc(*c++, name);
  }
  if (cparse_cplusplus && (Equal(name, "true") || Equal(name, "false"))) {
    swig4ada_set_operand(o, 0, NewString("bool"), 0);
    Delete(name);
    return c;
  }
  n = swig4ada_named(name, scope);
  Delete(name);
  if (!n)
    return 0;
  if (Equal(nodeType(n), "enumitem")) {
    SwigType *type = enumeration_type(Getattr(n, "parentNode"));
    if (!type || !cparse_cplusplus)
      return 0;
    swig4ada_set_operand(o, Copy(type), type, 0);
    return c;
  }
  if (!(Equal(nodeType(n), "cdecl") || Equal(nodeType(n), "parm")) || Checkattr(n, "storage", "typedef"))
    return 0;
  {
    SwigType *type = swig4ada_declared_type(n);
    SwigType *declared = type ? Copy(type) : 0;
    if (!type)
      return 0;
    if (SwigType_isreference(type))
      SwigType_del_reference(type);
    else if (SwigType_isrvalue_reference(type))
      SwigType_del_rvalue_reference(type);
    if (SwigType_isfunction(type) || SwigType_isvariadic(type) || Strncmp(type, "auto", 4) == 0) {
      Delete(type);
      Delete(declared);
      return 0;
    }
    swig4ada_set_operand(o, declared, type, 1);
  }
  return c;
}

static const char *swig4ada_read_an_operand(const char *c, struct swig4ada_operand *o, Symtab *scope) {
  c = swig4ada_past_blanks(c);
  if (*c == '*' || (*c == '&' && c[1] != '&')) {
    const char operator = *c;
    c = swig4ada_read_an_operand(c + 1, o, scope);
    if (!c)
      return 0;
    if (operator == '*')
      return swig4ada_take_an_element(o, scope) ? c : 0;
    if (!o->is_object)
      return 0;
    {
      SwigType *type = Copy(o->type);
      SwigType_add_pointer(type);
      swig4ada_set_operand(o, 0, type, 0);
    }
    return c;
  }
  if (*c == '(') {
    c = swig4ada_read_an_operand(c + 1, o, scope);
    if (!c)
      return 0;
    c = swig4ada_past_blanks(c);
    if (*c++ != ')')
      return 0;
    Delete(o->declared);
    o->declared = 0;
  } else if (isdigit((unsigned char) *c) || (*c == '.' && isdigit((unsigned char) c[1])) || *c == '\'') {
    c = swig4ada_read_a_literal(c, o);
  } else if (isalpha((unsigned char) *c) || *c == '_' || (*c == ':' && c[1] == ':')) {
    c = swig4ada_read_a_name(c, o, scope);
  } else {
    return 0;
  }
  while (c) {
    const char *after = swig4ada_past_blanks(c);
    if (*after == '[') {
      int depth = 0;
      do {
	if (*after == '[')
	  depth++;
	else if (*after == ']')
	  depth--;
	else if (!*after || *after == '"' || *after == '\'')
	  return 0;
	after++;
      } while (depth);
      if (!swig4ada_take_an_element(o, scope))
	return 0;
    } else if (*after == '.' || (*after == '-' && after[1] == '>')) {
      String *name = NewStringEmpty();
      int is_found;
      if (*after == '-' && !swig4ada_take_an_element(o, scope)) {
	Delete(name);
	return 0;
      }
      after = swig4ada_past_blanks(after + (*after == '-' ? 2 : 1));
      while (isalnum((unsigned char) *after) || *after == '_')
	Putc(*after++, name);
      is_found = Len(name) && swig4ada_take_a_member(o, name, scope);
      Delete(name);
      if (!is_found)
	return 0;
    } else {
      return c;
    }
    c = after;
  }
  return 0;
}

/* The type of an operand, or null: as 'decltype' gives it ('D'), as a variable which is 'auto' has it ('A'), or as 'sizeof' takes it
 * ('S'). The caller owns the result. The Ada module asks it too. */
SwigType *swig4ada_type_of_an_operand(const char *text, int purpose, Symtab *scope) {
  struct swig4ada_operand o = { 0, 0, 0 };
  const char *rest = swig4ada_read_an_operand(text, &o, scope);
  SwigType *type = 0;
  if (rest && !*swig4ada_past_blanks(rest)) {
    if (purpose == 'D' && o.declared) {
      type = Copy(o.declared);
    } else {
      type = Copy(o.type);
      if (purpose == 'D' && o.is_object) {
	SwigType_add_reference(type);
      } else if (purpose == 'A') {
	while (SwigType_isqualifier(type))
	  Delete(SwigType_pop(type));
	if (SwigType_isarray(type)) {
	  SwigType_del_array(type);
	  SwigType_add_pointer(type);
	}
      }
    }
  }
  Delete(o.declared);
  Delete(o.type);
  return type;
}

/* What 'decltype' gives for an operand which no name alone is, from its text with the brackets. */
static SwigType *swig4ada_type_of_decltype(const String *in_brackets) {
  String *text = NewStringWithSize(Char(in_brackets) + 1, Len(in_brackets) - 2);
  SwigType *type = swig4ada_type_of_an_operand(Char(text), 'D', 0);
  Delete(text);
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
  n = swig4ada_named(dtype->val, 0);
  if (!n && *Char(dtype->val) == '(') {
    String *name = Copy(dtype->val);
    while (Len(name) > 2 && *Char(name) == '(' && Char(name)[Len(name) - 1] == ')') {
      Delitem(name, 0);
      Delitem(name, DOH_END);
    }
    n = swig4ada_named(name, 0);
    Delete(name);
    if (n && (Equal(nodeType(n), "cdecl") || Equal(nodeType(n), "parm"))) {
      SwigType *type = swig4ada_declared_type(n);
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
    return swig4ada_declared_type(n);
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
/* swig4ada: the value which a variable of C++ is given in braces with no equals sign ('const int size {10};', 'const int sizes []
   {1, 2};') is its value, as it is with one. Upstream keeps it as code, as it keeps the body of a function. The braces of a
   single value of a variable which is no array are taken off, as they say no more than the value. 'tail' is the node of the
   next declarator, which has the text where there is one. */
static void swig4ada_take_value_in_braces(Node *n, Node *tail) {
  String *text = tail ? Getattr(tail, "ada:braces") : scanner_ccode;
  SwigType *decl = Getattr(n, "decl");
  const char *c;
  int depth = 0;
  int parts = 1;
  int quote = 0;
  if (!cparse_cplusplus || !text || *Char(text) != '{' || Getattr(n, "value") || (decl && SwigType_isfunction(decl)))
    return;
  for (c = Char(text); *c; c++) {
    if (quote) {
      if (*c == '\\' && c[1])
	c++;
      else if (*c == quote)
	quote = 0;
    } else if (*c == '"' || (*c == '\'' && (c == Char(text) || !isxdigit((unsigned char) c[-1])))) {
      quote = *c;
    } else if (*c == '(' || *c == '[' || *c == '{') {
      depth++;
    } else if (*c == ')' || *c == ']' || *c == '}') {
      depth--;
    } else if (*c == ',' && depth == 1) {
      parts++;
    }
  }
  text = Copy(text);
  if (parts == 1 && Len(text) > 2 && !(decl && SwigType_isarray(decl)) && Char(text)[1] != '{') {
    String *inner = NewStringWithSize(Char(text) + 1, Len(text) - 2);
    Chop(inner);
    c = Char(inner);
    while (isspace((unsigned char) *c))
      c++;
    if (*c) {
      Delete(text);
      text = NewString(c);
    }
    Delete(inner);
  }
  Setattr(n, "value", text);
  Delete(text);
  if (tail)
    Delattr(tail, "ada:braces");
  else
    Clear(scanner_ccode);
}

/* The type of a variable which is 'auto', with a value in braces: that of the one value, as C++17 has it. One whose type is not
 * worked out stays 'auto', and is left out with a warning. */
static void swig4ada_deduce_from_braces(Node *n, String *qualifiers) {
  SwigType *type;
  swig4ada_take_value_in_braces(n, 0);
  type = Getattr(n, "value") && *Char(Getattr(n, "value")) != '{' ? swig4ada_type_of_an_operand(Char(Getattr(n, "value")), 'A', 0) : 0;
  if (!type) {
    Delattr(n, "value");
    return;
  }
  if (Strstr(qualifiers, "const"))
    SwigType_add_qualifier(type, "const");
  if (Strstr(qualifiers, "volatile"))
    SwigType_add_qualifier(type, "volatile");
  Setattr(n, "type", type);
  Setattr(n, "valuetype", type);
  Delete(type);
}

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
  swig4ada_part_the_brackets(scanner_ccode);     /* swig4ada */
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


#line 4557 "CParse/parser.c"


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
#define YYFINAL  63
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   11314

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  163
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  227
/* YYNRULES -- Number of rules.  */
#define YYNRULES  811
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  1457

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   417


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX) YY_CAST (yysymbol_kind_t, YYX)

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,  4411,  4411,  4423,  4427,  4430,  4433,  4436,  4439,  4444,
    4453,  4458,  4467,  4472,  4473,  4474,  4475,  4476,  4485,  4501,
    4512,  4513,  4514,  4515,  4516,  4517,  4518,  4519,  4520,  4521,
    4522,  4523,  4524,  4525,  4526,  4527,  4528,  4529,  4530,  4537,
    4537,  4620,  4630,  4644,  4674,  4699,  4717,  4721,  4732,  4741,
    4754,  4761,  4765,  4776,  4786,  4801,  4814,  4814,  4875,  4876,
    4883,  4901,  4935,  4940,  4950,  4956,  4974,  5017,  5024,  5051,
    5057,  5064,  5065,  5068,  5069,  5076,  5122,  5168,  5179,  5182,
    5209,  5215,  5223,  5229,  5237,  5238,  5239,  5242,  5248,  5255,
    5291,  5292,  5326,  5345,  5355,  5370,  5392,  5397,  5400,  5411,
    5423,  5428,  5441,  5453,  5741,  5751,  5758,  5759,  5760,  5764,
    5764,  5807,  5813,  5832,  5832,  5854,  5861,  5963,  6013,  6077,
    6144,  6192,  6239,  6283,  6294,  6336,  6341,  6351,  6352,  6353,
    6354,  6362,  6366,  6366,  6397,  6397,  6403,  6416,  6419,  6422,
    6419,  6458,  6459,  6470,  6471,  6478,  6471,  6484,  6499,  6502,
    6510,  6513,  6517,  6521,  6525,  6529,  6532,  6547,  6553,  6559,
    6567,  6568,  6569,  6572,  6577,  6580,  6583,  6587,  6588,  6588,
    6600,  6603,  6606,  6615,  6618,  6625,  6645,  6652,  6663,  6694,
    6826,  6885,  6895,  6896,  6897,  6898,  6899,  6900,  6909,  7006,
    6909,  7199,  7246,  7199,  7434,  7435,  7436,  7437,  7440,  7441,
    7458,  7478,  7478,  7727,  7733,  7739,  7740,  7741,  7742,  7745,
    7749,  7750,  7751,  7752,  7765,  7765,  7778,  7781,  7786,  7789,
    7800,  7808,  7817,  7826,  7897,  7908,  7919,  7931,  7941,  7955,
    7958,  7966,  7969,  7994,  8031,  8041,  8047,  8047,  8112,  8112,
    8135,  8162,  8165,  8170,  8173,  8178,  8184,  8188,  8219,  8220,
    8237,  8238,  8239,  8240,  8241,  8242,  8243,  8248,  8249,  8250,
    8251,  8252,  8253,  8254,  8255,  8256,  8257,  8259,  8260,  8264,
    8268,  8268,  8287,  8327,  8372,  8393,  8416,  8440,  8465,  8490,
    8498,  8505,  8512,  8520,  8528,  8531,  8533,  8534,  8535,  8536,
    8537,  8538,  8539,  8540,  8543,  8547,  8552,  8559,  8579,  8580,
    8581,  8583,  8589,  8633,  8636,  8637,  8645,  8646,  8656,  8657,
    8658,  8659,  8660,  8661,  8662,  8663,  8670,  8682,  8683,  8687,
    8692,  8698,  8705,  8712,  8717,  8739,  8755,  8763,  8774,  8778,
    8781,  8785,  8789,  8796,  8800,  8806,  8814,  8819,  8822,  8833,
    8870,  8878,  8887,  8890,  8897,  8903,  8911,  8917,  8924,  8936,
    8942,  8948,  8958,  8962,  8967,  8973,  8982,  8999,  9018,  9037,
    9042,  9050,  9059,  9068,  9072,  9081,  9092,  9100,  9111,  9126,
    9138,  9151,  9161,  9175,  9184,  9194,  9204,  9214,  9226,  9238,
    9251,  9262,  9273,  9285,  9299,  9304,  9310,  9322,  9333,  9337,
    9343,  9349,  9355,  9361,  9366,  9371,  9383,  9394,  9404,  9415,
    9426,  9437,  9456,  9462,  9475,  9487,  9492,  9498,  9504,  9509,
    9514,  9520,  9526,  9537,  9549,  9560,  9572,  9583,  9594,  9616,
    9629,  9634,  9640,  9646,  9652,  9661,  9670,  9671,  9680,  9689,
    9695,  9701,  9706,  9712,  9720,  9731,  9742,  9753,  9758,  9763,
    9766,  9795,  9813,  9820,  9833,  9838,  9842,  9847,  9857,  9863,
    9871,  9872,  9876,  9880,  9884,  9888,  9893,  9901,  9902,  9906,
    9912,  9918,  9924,  9932,  9941,  9945,  9956,  9957,  9962,  9968,
    9969,  9973,  9976,  9981,  9988,  9992,  9998, 10002, 10008, 10009,
   10010, 10016, 10022, 10026, 10027, 10031, 10038, 10043, 10049, 10050,
   10051, 10052, 10054, 10057, 10060, 10061, 10066, 10067, 10070, 10076,
   10082, 10076, 10101, 10109, 10126, 10152, 10153, 10207, 10211, 10215,
   10219, 10223, 10227, 10231, 10235, 10239, 10243, 10247, 10251, 10255,
   10259, 10265, 10266, 10269, 10270, 10274, 10282, 10291, 10292, 10295,
   10296, 10300, 10301, 10306, 10307, 10317, 10321, 10326, 10332, 10342,
   10353, 10364, 10369, 10374, 10375, 10381, 10389, 10408, 10426, 10427,
   10461, 10462, 10466, 10470, 10474, 10478, 10482, 10487, 10492, 10498,
   10512, 10521, 10546, 10585, 10588, 10589, 10594, 10595, 10600, 10606,
   10606, 10623, 10627, 10633, 10650, 10653, 10658, 10667, 10670, 10673,
   10677, 10681, 10689, 10690, 10694, 10700, 10701, 10702, 10708, 10715,
   10721, 10734, 10744, 10755, 10764, 10772, 10779, 10789, 10796, 10797,
   10807, 10815, 10820, 10827, 10833, 10840, 10851, 10890, 10900, 10910,
   10920, 10931, 10942, 10963, 10986, 10987, 10988, 10989, 10990, 10991,
   10992, 10993, 10994, 10995, 10999, 11004, 11011, 11016, 11021, 11032,
   11043, 11048, 11053, 11058, 11063, 11068, 11073, 11078, 11083, 11088,
   11093, 11098, 11103, 11108, 11113, 11122, 11133, 11138, 11143, 11148,
   11153, 11171, 11176, 11181, 11186, 11191, 11196, 11201, 11206, 11211,
   11216, 11221, 11226, 11231, 11236, 11241, 11250, 11260, 11265, 11270,
   11275, 11280, 11286, 11301, 11308, 11334, 11345, 11350, 11357, 11358,
   11359, 11360, 11361, 11362, 11363, 11364, 11365, 11366, 11369, 11372,
   11377, 11380, 11380, 11381, 11384, 11406, 11417, 11417, 11440, 11440,
   11464, 11465, 11470, 11471, 11472, 11475, 11480, 11487, 11488, 11492,
   11498, 11501, 11504, 11509, 11510, 11513, 11514, 11517, 11520, 11523,
   11526, 11531, 11532, 11544, 11547, 11552, 11555, 11560, 11565, 11569,
   11573, 11579, 11584, 11588, 11595, 11600, 11603, 11610, 11611, 11615,
   11619, 11624, 11635, 11646, 11652, 11658, 11664, 11678, 11679, 11682,
   11683, 11684, 11685, 11688, 11700, 11706, 11715, 11716, 11717, 11720,
   11721, 11722, 11725, 11726, 11729, 11734, 11739, 11743, 11747, 11750,
   11755, 11759, 11767, 11771, 11774, 11778, 11784, 11790, 11793, 11800,
   11801, 11805, 11813, 11817, 11821, 11824, 11827, 11830, 11836, 11840,
   11843, 11847, 11853, 11860, 11862, 11868, 11874, 11880, 11883, 11884,
   11888, 11891, 11904, 11908, 11913, 11920, 11929, 11934, 11941, 11946,
   11955, 11956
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
  "USER_LITERAL", "END_OF_BRACES", "BRACES_AND_MORE", "NUM_INT",
  "NUM_DOUBLE", "NUM_FLOAT", "NUM_LONGDOUBLE", "NUM_UNSIGNED", "NUM_LONG",
  "NUM_ULONG", "NUM_LONGLONG", "NUM_ULONGLONG", "NUM_BOOL", "TYPEDEF",
  "TYPE_INT", "TYPE_UNSIGNED", "TYPE_SHORT", "TYPE_LONG", "TYPE_FLOAT",
  "TYPE_DOUBLE", "TYPE_CHAR", "TYPE_WCHAR", "TYPE_VOID", "TYPE_SIGNED",
  "TYPE_BOOL", "TYPE_COMPLEX", "TYPE_NON_ISO_INT8", "TYPE_NON_ISO_INT16",
  "TYPE_NON_ISO_INT32", "TYPE_NON_ISO_INT64", "LPAREN", "RPAREN", "COMMA",
  "SEMI", "EXTERN", "LBRACE", "RBRACE", "PERIOD", "ELLIPSIS", "CONST_QUAL",
  "VOLATILE", "REGISTER", "STRUCT", "UNION", "EQUAL", "SIZEOF", "ALIGNOF",
  "MODULE", "LBRACKET", "RBRACKET", "BEGINFILE", "ENDOFFILE", "CONSTANT",
  "RENAME", "NAMEWARN", "EXTEND", "PRAGMA", "FEATURE", "VARARGS", "ENUM",
  "CLASS", "TYPENAME", "PRIVATE", "PUBLIC", "PROTECTED", "COLON", "STATIC",
  "VIRTUAL", "FRIEND", "THROW", "CATCH", "EXPLICIT", "STATIC_ASSERT",
  "CONSTEXPR", "CONSTEVAL", "THREAD_LOCAL", "DECLTYPE", "AUTO", "NOEXCEPT",
  "OVERRIDE", "FINAL", "CONCEPT", "REQUIRES", "USING", "NAMESPACE",
  "NATIVE", "INLINE", "TYPEMAP", "ECHO", "APPLY", "CLEAR", "SWIGTEMPLATE",
  "FRAGMENT", "WARN", "LESSTHAN", "GREATERTHAN", "DELETE_KW", "DEFAULT",
  "LESSTHAN_OPERATOR", "GREATERTHAN_OPERATOR", "LAND_OPERATOR",
  "AND_OPERATOR", "STAR_OPERATOR", "LAMBDA", "CALL_LPAREN", "VALUE_LPAREN",
  "NAME_LPAREN", "TYPE_EQUAL", "TEMPLATE_INSTANCE", "INCREMENT",
  "ASSIGNMENT", "NAMED_CAST", "LESSTHANOREQUALTO", "GREATERTHANOREQUALTO",
  "EQUALTO", "NOTEQUALTO", "LESSEQUALGREATER", "ARROW", "ARROWSTAR",
  "QUESTIONMARK", "TYPES", "PARMS", "NONID", "DSTAR", "DCNOT", "TEMPLATE",
  "OPERATOR", "CONVERSIONOPERATOR", "PARSETYPE", "PARSEPARM", "PARSEPARMS",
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
  "c_declaration", "$@3", "$@4", "c_decl", "auto_type", "c_decl_tail",
  "$@5", "$@6", "c_decl_after_braces", "@7", "$@8", "value_in_brackets",
  "initializer", "@9", "@10", "cpp_trailing_rettype",
  "cpp_trailing_declarator", "cpp_lambda_decl", "lambda_constexpr",
  "lambda_introducer", "lambda_template", "lambda_body", "lambda_tail",
  "$@11", "c_enum_key", "c_enum_inherit", "c_enum_forward_decl",
  "enum_closed", "enum_opened", "c_enum_decl", "c_constructor_decl",
  "deduction_guide", "cpp_declaration", "cpp_class_decl", "@12", "$@13",
  "@14", "$@15", "storage_after_definition", "cpp_opt_declarators",
  "cpp_forward_class_decl", "cpp_template_decl", "$@16",
  "cpp_template_possible", "cpp_concept_decl", "@17", "template_parms",
  "template_parms_builder", "templateparameter", "using_declarator",
  "using_declarators", "cpp_using_decl", "using_conversion", "using_scope",
  "cpp_namespace_decl", "@18", "@19", "cpp_members", "cpp_members_builder",
  "cpp_member_no_dox", "cpp_member", "$@20", "cpp_constructor_decl",
  "cpp_destructor_decl", "cpp_conversion_operator", "cpp_catch_decl",
  "cpp_static_assert", "cpp_protection_decl", "cpp_swig_directive",
  "cpp_vend", "anonymous_bitfield", "anon_bitfield_type", "storage_class",
  "storage_class_list", "storage_class_raw", "parms", "rawparms",
  "parm_no_dox", "auto_parameter_type", "parm", "valparms",
  "valparms_builder", "valparm", "def_args", "qualified_parameters",
  "parameter_declarator", "plain_declarator", "declarator",
  "notso_direct_declarator", "direct_declarator", "abstract_declarator",
  "direct_abstract_declarator", "pointer", "further_member_pointer",
  "member_pointer_tail", "unnamed_declarator", "qualifiers_of_a_type",
  "noexcept_of_a_type", "cv_ref_qualifier", "ref_qualifier",
  "type_qualifier", "type_qualifier_raw", "type", "rawtype", "type_right",
  "decltype", "decltype_alone", "@21", "@22", "decltypeexpr",
  "primitive_type", "primitive_type_list", "type_specifier", "definetype",
  "default_delete", "deleted_definition", "explicit_default", "ename",
  "constant_directives", "optional_ignored_defines",
  "optional_enum_value_defines", "enumlist", "enumlist_item",
  "edecl_with_dox", "edecl", "etype", "expr", "opens_a_call", "exprmem",
  "constraint", "constraint_or", "constraint_and", "constraint_primary",
  "@23", "requires_expression", "requirement_parameter_list_opt",
  "requirement_body", "member_of_brackets", "user_literal", "exprsimple",
  "valexpr", "exprnum", "exprcomma", "exprcompound", "fold_operator",
  "variadic_opt", "inherit", "raw_inherit", "$@24", "base_list",
  "base_specifier", "@25", "@26", "base_name", "access_specifier",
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

#define YYPACT_NINF (-1339)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-778)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
     955,  9676,  9744,   106,   114,  9073, -1339, -1339, -1339, -1339,
   -1339, -1339, -1339, -1339, -1339, -1339, -1339, -1339, -1339, -1339,
   -1339, -1339, -1339, -1339, -1339, -1339, -1339, -1339, -1339, -1339,
     237,   214,   209,   233,  1193, -1339, -1339,   159,    14, 10508,
   -1339,   868, -1339,   120,   331, 10576, -1339,  1712,   680, -1339,
     246, -1339, -1339,  3118, -1339,   868,    14,   310,   332, -1339,
     629, -1339, 10029, -1339,   502, -1339, -1339, -1339,   632, -1339,
   -1339,    70,   648, 10235, -1339, -1339,   648,   652,   668,   677,
   -1339, -1339, -1339,   681, -1339,   702, -1339, -1339, -1339,   416,
      97,   715,   320,   726,   528, 10648, 10648,   735,   763,   639,
   -1339,   784,   643, -1339, -1339, -1339, -1339, -1339, -1339, -1339,
   -1339, -1339, -1339, -1339,   648, -1339, -1339, -1339, -1339, -1339,
   -1339,  2594, -1339, -1339, -1339, -1339, -1339, -1339, -1339, -1339,
   -1339, -1339, -1339, -1339, -1339, -1339, -1339, -1339, -1339,   440,
   -1339, -1339, -1339, -1339, 10716,  2408, -1339, -1339, -1339, -1339,
   -1339, -1339, -1339, -1339,  1193,   190,  3921, -1339, -1339, -1339,
    8675,  2254,  4066,  4646, 10788,    78,   783,   974,  1193,   868,
   -1339, -1339,   138,   576, -1339,    68,   609,   208,   138,   695,
   -1339,  1193, -1339,  1193,   750, -1339, -1339, -1339,  1193,   697,
   -1339, -1339, -1339,  1193,   337,   241, -1339, -1339,   798, -1339,
      30, -1339,  1216, -1339, -1339,   451,  1216,  1216,   101, 10788,
    2667,   806,    35, -1339,   808,   337,   337,  1216,  9886, 10029,
   -1339,   868,   868,   868, -1339, -1339,   727,   192,   426, -1339,
      53,   831,   337, -1339, -1339,  1216, -1339,   899, 10029,   883,
     670,   828,   887, -1339,  1216,   639,   899, 10029,  9961,   639,
    2877,   312,  1687,  1216,   646,  2209,   345,   809,   607, -1339,
    2667,   868, 10576,  2673,   600,   856,   639, -1339, -1339,   337,
      14, -1339,   332, -1339, -1339, -1339, -1339, -1339, -1339, -1339,
   -1339, -1339, -1339, -1339, -1339, -1339, -1339,  4791, 10394,   912,
     922,   925, -1339,   868,  8271,    14,  8271,  8271,  8271,  8271,
    8271,  8271, -1339,   867,   931, -1339,    98,  1116,  4889,   405,
   -1339,   487,   935, -1339,    42, -1339, -1339,   118,   794,   841,
    8743,  1109,  1109,   942,   947,   751,  1772,    12, -1339, -1339,
   -1339, -1339,   938, -1339, -1339, -1339,  4889, -1339,   224, -1339,
   10347,  2749,   962,  8872,   345,   868,   767,   751, -1339, -1339,
     345,   775,   751, -1339,  1193, -1339, -1339, 10029,  4936,   138,
   10029, -1339,  5081,   345,  1229,  1445,  1193,   775,   751, -1339,
     870,   767,   751, -1339,  1587,  1193,  1193,  1193,   306,  1193,
   -1339,    14,   332,  1010,  9818, -1339,   966, -1339, -1339,   969,
     899, -1339, -1339,   957,   972,   973, -1339, -1339, -1339,    95,
     138,   826,  4211, -1339, -1339, -1339, -1339,   868,   980,   971,
     997,   998,  1003, -1339,  1005,  1007,  1000,  1015, 10788, -1339,
   10788,   241, -1339,   868, -1339,  1019,  1024, -1339,  1026, 10648,
     974, -1339, -1339,   909,  2474, -1339, -1339, 10648, -1339,  1027,
   -1339,   534,   466,  1033,   975,   985,  1036, -1339, -1339,   542,
     116,   450,   450,  1954,   432,   963,  1060,   386,   345,   345,
     767,  1062, 10029,   345,  1842,  1845,   767,   970,  2148, -1339,
    1064,  1138,  1048,   470,  8940,  2821, -1339,  1063, -1339,   568,
    2667,   899,  3495,    14, -1339, -1339,  3104,  2922,  1020,   635,
   -1339,  1094,    98, -1339, -1339, -1339, 10029,  1095,  1097,  1022,
     176,  4041,  1022,  1022,     2,  1022,  1022, -1339,  3921, -1339,
   -1339, -1339, -1339,  5226,  5371,  8271,  8271,  8271, -1339,  8271,
    5516,  5661,  5806,  5951,  8271,  8271,  8271,  6096,  6241,  6386,
    6531,  6676,  6821,  6966,  7111,  7256,  7401,  7546,  7691, -1339,
    1143,  1144, -1339,  1148,  1150,  1154, -1339,  1155,  1159, -1339,
   -1339, -1339, -1339, -1339, -1339,   722,   722,   706,   254,   834,
   -1339,  1317,   504, -1339,   722,  1109,  1408,  1018,   342, -1339,
   -1339,   706,   913, -1339,  1028, 10029,  1809,  1809,  2628,    74,
     767, -1339, 10029,  7836,   767, 10029,   138,  1124, -1339, 11009,
   -1339,  1125, -1339, 11057,   767,   345,   767,   751, -1339,   345,
     775,   751, -1339,  1193,   138,  1745,   345,  1121,  2031,   767,
     751,   481, -1339,  1456,  1193,   332, -1339, -1339, -1339, 10029,
   -1339, 10029,   452, -1339,  3099, -1339,  1216,  1128, 10029,  1130,
    1139, -1339,   602,  8641,  1152, 10029,  2667,  1149, -1339, -1339,
   -1339, -1339,   670,  9194,  1153, -1339,  2408, 10648,  1157,  1158,
   10029,  1445, -1339,   941,  1160,  1216, 10029,   492,  9961,  1118,
    9961, -1339, -1339,   450,   342,  1948,   345,   345,  2261,    93,
   -1339,  1172,   345,   345,   767,  2179,  1121,  2031,  2389,  3175,
    1174,   480,  1133,  1129,   905, -1339, -1339,  1009, -1339,   318,
   -1339, -1339,   359,    40, 10856,   593,  1179,   256,  1140,   662,
    1145, -1339, -1339, -1339,  1156,  2821, -1339, -1339,  2981, -1339,
   -1339, -1339, -1339, -1339, -1339, -1339, -1339, -1339, -1339, -1339,
    8271,  8561,  8271,  7981,  4356,  4501,  8416,   365,  8126, -1339,
    8271,   337,  1184, -1339, -1339,  1195, -1339, -1339, -1339,  2617,
   -1339,  2617,  5324,  4041,     2,  4889, -1339,  2617, -1339,  2617,
   -1339,  3329, -1339,  3329,  2714,  1022, 11157, -1339,  5179, -1339,
    5324, -1339,  5469, -1339,  5614, -1339,  4041, -1339,  2050, -1339,
    2050, -1339,  1552, -1339,  1552, -1339,     2, -1339,     2, -1339,
       2, -1339, -1339, -1339, -1339, -1339, -1339, -1339,   722,  1018,
    1193, -1339, -1339,  1004,  1198, -1339, -1339,  1161,  1411, -1339,
    1127,   913,  1199,  1285,  1206,  2474,   342,  1122,  1131,  1132,
    1217,   965,  1482,  1809,  1599,  1018, -1339,   342,  1230, -1339,
   11105,  1234, -1339,  1516, -1339,   504, -1339,   767,   767,   138,
   -1339,   345,  1222,  2469,   767,   751, -1339,  2389,   767,   345,
     345,   767, -1339, -1339, -1339, -1339,   767,   751,   -25, -1339,
   -1339, -1339, -1339, -1339,   899,  9315, -1339, -1339,   466, -1339,
    1224, -1339,  1239, -1339, -1339, -1339, -1339,   899,  1232,   221,
    1246,  1917, -1339,  2821, -1339,  1251, -1339, -1339,  9436, 10788,
     984, 10029, -1339,  1255,  1170, -1339,   453,  1203, -1339,  1256,
    1264, -1339, -1339, -1339,  1274, -1339,   899, -1339,  1211,   905,
    1227, -1339, -1339,   342,  2821,   385,   345,   342, -1339,  2469,
    1290, -1339,  1213,  1301, 10029,  8271, -1339, -1339, -1339, -1339,
   -1339, -1339,  1204,  1205, -1339, -1339, -1339, -1339, -1339,   665,
     905, -1339, -1339, 10788, -1339, -1339, -1339,  8788,  3340,  8271,
   -1339,   787, -1339, -1339,  1313, -1339,  1219,  3777,  1319,   108,
   -1339,  3448,  1369,  1371,  1022,  4889,  1331,  3593,  8271,  8271,
   10788,  8271,  1333,  1336,  1353,  3874,  4889,  1355, -1339, -1339,
    8271,  1193, -1339,  8271, -1339, -1339,  1340, -1339, -1339,  1352,
   -1339,  1266,  1364,  1374,  2148,   718, -1339, -1339,  1151, -1339,
   -1339, -1339,  1357,  1641, -1339,  1429,  1376,  1285,  1377,   342,
   -1339, -1339,  1516, -1339, -1339, -1339,   767,   345,   345,   767,
     767,   767,   767, -1339, -1339,  3099,   318,  3777,  3099,  1216,
    1378, -1339,  2821,  1379, -1339, -1339,  2667,    50, -1339, 10648,
   -1339,  1380,   318,   129,   337,   132, -1339,  3921,   374, -1339,
   10029,   964, -1339, -1339,  3195,  9557,  1384, -1339,   342, -1339,
   -1339,  1118, -1339,  1382,  4309, -1339,   905,   905,  1387, -1339,
     711,   483,  1375, 10029,  4211, 10788,  1385,  1361, -1339,  1395,
    4889, -1339, -1339, -1339, -1339, -1339, -1339,  1145, -1339, -1339,
   -1339,   225, -1339, -1339, -1339,  1398,  1388,  1390,  1392, 10927,
   -1339, -1339, -1339, -1339, -1339, -1339, -1339, -1339, -1339, -1339,
   -1339, -1339, -1339, -1339, -1339, -1339, -1339, -1339, -1339, -1339,
    1400, 10116,  1302, -1339, -1339, -1339, -1339, -1339, -1339, -1339,
   -1339,  2921, -1339, -1339, -1339, 10788, -1339, -1339, -1339, -1339,
   -1339,  1022,  1022,  1022,  8271,  8271, -1339, -1339, -1339,  5034,
    4454, -1339, -1339,  2135, -1339, -1339,  2389, -1339,    51, -1339,
   -1339,  1487, -1339, -1339,  1534, -1339,  1427,  1431,   767,   767,
   -1339, -1339,   138,  1435,   899,  1246,  1339,   492, -1339,  1430,
   -1339,  1439, -1339, -1339, -1339,   453, -1339, -1339,   453,  1383,
   -1339, -1339,  1443,   214,   930,   868,    70,   868,  1386, -1339,
   -1339, -1339, -1339, -1339, -1339, -1339, -1339, -1339, -1339, 10303,
   -1339, -1339,   354,   711,   711,  1205, -1339, -1339, -1339,   673,
   -1339, -1339, -1339,   751,   485,  1375, -1339,    91,  1441,   117,
    1453,  1455,  1118,   665,   868,   620, -1339,  3640,  2667,   800,
   -1339, -1339,   214, -1339,  1145, -1339, -1339, -1339, -1339, -1339,
   -1339, 11012, -1339, -1339,  1424,  1426, 10788,   337,  1434,  2742,
    1437,   397,  3777,   711,  1022,  1022, -1339, -1339, -1339, -1339,
   -1339,  1459, -1339, -1339, -1339,  2821, -1339, -1339, -1339, -1339,
   -1339,  1472,  1473, -1339,   138,  1463,  1471,  9961, 10029, -1339,
     559, -1339, -1339,   787, -1339, -1339,   751, -1339,   337,  1375,
   -1339,  1475, -1339,    71, -1339,  1484,   707, -1339,  1501,  1507,
    1514,  1509,   550, -1339, -1339, -1339, -1339,  4599,  2821, -1339,
   -1339, -1339, -1339,   225,  3777,   380,   180,  1520,  8271,  8940,
   -1339,  1515,   673, -1339,  1519, -1339, -1339, -1339, 10788, -1339,
    1464,  1527, -1339, -1339, -1339, -1339, -1339, -1339,  1375,   290,
    1375, -1339,  1375, -1339, -1339, -1339, -1339,   868, -1339, -1339,
   -1339, -1339,   673,  1530,   214,  1532, -1339, -1339, -1339,  2430,
   10029,  1533,  1536,    52, 10029,  4744,  1538, -1339,   787, -1339,
     670,  1539,  1118,   764,  1550, -1339,  8271, -1339,  2667, -1339,
   -1339,  1546,   787, -1339, -1339, -1339, -1339, -1339,  2821,  1555,
   10029, 10029, 10029,  1557,  1558, -1339,  8788,   380, -1339,  1559,
   -1339, -1339, -1339, -1339,  2821, -1339, -1339,  4889,  2821, -1339,
   -1339,  2667,   673,  2821,  1566,  1568,  1572, 10029,  2821, -1339,
    2430, -1339,    21,   673,  2821,   787, -1339,   637,  2821,  2821,
    2821,  1573, -1339, -1339, 10788,   559,   787,   673, -1339, -1339,
   -1339,  4211, -1339, -1339, -1339,  2821,  1118, -1339, -1339,   787,
    1574, -1339,  1575, -1339, -1339,   559, -1339
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int16 yydefact[] =
{
      12,     0,     0,     0,     0,     0,     4,   756,   507,   515,
     508,   509,   512,   513,   510,   511,   490,   514,   489,   516,
     517,   518,   519,   520,   327,   478,   479,   480,   708,   709,
     170,   689,   689,     0,   127,   757,   758,     0,   768,     0,
     328,     0,   333,   347,     0,     0,   476,   347,   483,   494,
     496,   488,   504,   505,   707,     0,   777,   492,   766,     6,
       0,     8,   323,     1,    17,    62,    58,    59,     0,   309,
      16,   306,   802,     0,    78,    79,   802,    74,     0,     0,
     308,   310,   311,     0,   312,     0,   313,   314,   315,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     203,     0,     0,    10,    11,     9,    13,    20,    21,    22,
      23,    24,    25,    26,   802,    27,    28,    29,    30,    31,
      32,     0,    33,    34,    35,    36,    37,    38,    14,   105,
     111,   107,   106,    18,   108,    15,   182,   183,   184,     0,
     185,   186,   187,   115,     0,   302,   304,   172,   171,   688,
     705,   495,   706,   499,   129,     0,   336,   769,   334,   491,
     323,   347,     0,     0,     0,   768,   689,   689,   447,     0,
     351,   325,   347,   363,   457,   426,   689,   464,   347,   402,
       3,   128,   477,   482,   492,   487,   324,   485,   484,     0,
     506,   493,   778,   329,     0,     0,   764,     5,     0,   316,
     317,    19,     0,   793,   204,   307,     0,     0,     0,     0,
       0,   481,   777,   492,   714,     0,     0,     0,   323,   323,
     280,     0,     0,     0,   229,   225,     0,   224,   766,   238,
     777,     0,     0,    60,    61,     0,    48,    49,   323,     0,
     359,     0,    96,    97,   763,     0,   104,   323,   217,     0,
       0,     0,     0,     0,   363,     0,     0,   402,     0,   231,
       0,   528,     0,     0,   693,   492,   306,   305,   500,     0,
     770,   779,   767,   797,   590,   591,   582,   614,   615,   616,
     617,   618,   619,   620,   621,   622,   623,     0,     0,     0,
       0,   575,   558,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   339,     0,   335,   337,   549,   481,     0,   586,
     600,   604,   592,   598,   548,   585,   599,   492,   587,   589,
     323,   689,   689,     0,     0,   426,   689,   492,   326,   346,
     525,   526,   342,   522,   523,   524,   521,   548,   492,   437,
       0,   343,     0,   323,   688,     0,   365,   428,   430,   384,
     688,   364,   427,   429,   446,   403,   349,   323,     0,   347,
     323,   458,     0,   688,   689,   689,   445,   360,   421,   420,
     384,   366,   465,   350,   431,   130,   486,   331,     0,   330,
     776,   774,   773,     0,   323,   319,   318,   760,   759,     0,
     761,   792,   109,   806,     0,   803,    66,    47,    46,     0,
     347,   363,     0,   711,   712,   710,   713,     0,     0,    70,
      88,     0,     0,    90,     0,     0,   227,     0,     0,   226,
       0,   235,    12,     0,   236,     0,     0,    95,     0,     0,
     689,    99,   356,   363,   689,   357,    42,     0,   762,     0,
      52,     0,    51,     0,     0,     0,   216,   218,   223,   707,
       0,     0,     0,     0,   759,     0,     0,     0,     0,     0,
     364,     0,   323,     0,     0,     0,   360,   384,     0,   230,
     224,   740,   174,   777,   323,   740,   691,     0,   690,   493,
       0,   307,     0,   780,   771,   765,     0,     0,   598,     0,
     593,     0,     0,   597,   594,   595,   323,     0,     0,   601,
       0,   612,   675,   674,   613,   676,   677,   755,     0,   550,
     562,   551,   561,     0,     0,     0,     0,     0,   602,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   556,
       0,     0,   581,     0,     0,     0,   341,     0,     0,   796,
     583,   588,   795,   794,   584,   689,   689,   689,   492,     0,
     402,     0,   442,   439,   689,   689,     0,   402,   431,   345,
     438,   689,   464,   344,     0,   323,   689,   689,   689,   492,
     377,   385,   323,     0,   376,   323,   347,     0,   416,     0,
     352,     0,   435,     0,   373,   688,   362,   425,   423,   688,
     361,   424,   422,   444,   347,   433,     0,   460,   459,   367,
     462,   450,   448,   432,   332,   497,   775,   772,     7,   323,
     320,   323,     0,    12,     0,   801,     0,     0,   323,     0,
       0,    73,     0,     0,     0,     0,     0,     0,   232,   228,
     233,   234,   359,     0,     0,    12,   303,     0,   100,     0,
     323,   689,    98,     0,     0,     0,     0,     0,   217,   724,
       0,   220,    56,     0,     0,     0,     0,     0,     0,     0,
      75,     0,     0,     0,   361,     0,     0,     0,     0,     0,
       0,   728,   717,   718,     0,   475,   474,   734,   473,   471,
     729,   735,   737,     0,     0,     0,     0,   492,   737,   347,
     716,   191,   200,   725,   693,   740,   503,   501,     0,   781,
     685,   684,   682,   683,   681,   686,   687,   678,   679,   680,
       0,   605,     0,     0,     0,     0,   447,     0,     0,   603,
       0,     0,     0,   576,   573,     0,   559,   338,   669,   648,
     668,   647,   641,   640,   639,   626,   671,   650,   670,   649,
     664,   643,   665,   644,   672,   627,     0,   663,   642,   662,
     638,   658,   634,   659,   635,   657,   633,   660,   636,   661,
     637,   652,   628,   653,   629,   654,   630,   655,   631,   656,
     632,   555,   553,   579,   580,   557,   554,   552,   689,     0,
     431,   411,   407,     0,   469,   443,   467,   466,     0,   404,
       0,   433,     0,   363,     0,   689,   432,   402,     0,   431,
       0,     0,     0,   689,     0,   384,   386,   431,     0,   399,
       0,     0,   355,   418,   417,   440,   436,   375,   374,   347,
     353,     0,     0,   461,   368,   434,   449,     0,   378,     0,
       0,   372,   452,   451,   454,   453,   369,   463,   455,   498,
     322,   321,    64,    65,    63,     0,   808,   811,   810,   804,
     807,    44,     0,    43,    39,    72,    69,    71,     0,   810,
      88,     0,    91,   740,   279,     0,   239,   240,     0,     0,
       0,   323,    41,     0,     0,   786,   784,     0,    55,     0,
       0,   800,    85,   799,     0,   102,   798,    84,     0,     0,
     201,   219,    12,     0,   740,     0,     0,     0,   418,     0,
       0,   163,   165,     0,   323,     0,   731,   720,   719,   571,
     569,   739,   563,   564,   566,   572,   568,   736,   472,     0,
       0,   122,   120,     0,   173,   175,   177,   740,     0,     0,
     144,     0,   143,   715,   692,   694,   696,     0,     0,     0,
     502,     0,     0,     0,   606,   624,     0,     0,     0,     0,
     446,     0,     0,     0,     0,     0,   625,     0,   574,   560,
       0,   432,   410,     0,   468,   409,     0,   405,   412,     0,
     414,   384,     0,     0,   431,   433,   460,   459,   432,   419,
     392,   390,     0,     0,   387,     0,     0,   363,     0,   432,
     401,   400,   401,   348,   441,   354,   379,     0,     0,   371,
     370,   383,   382,   456,   110,     0,   418,     0,     0,     0,
       0,    82,   740,     0,   112,   237,     0,   777,    93,     0,
      92,     0,   418,     0,     0,     0,   782,   336,     0,    50,
     323,     0,   723,   113,   303,     0,     0,    77,     0,   126,
     164,   724,   125,     0,     0,   570,     0,     0,     0,   738,
     722,   148,   532,   323,     0,     0,   735,   748,   180,     0,
     147,   145,   136,   132,   131,   134,   116,   716,   703,   702,
     704,     0,   698,   245,   266,     0,     0,     0,     0,   303,
     291,   292,   285,   293,   264,   260,   289,   284,   286,   287,
     288,   290,   265,   261,   262,   248,   255,   254,   258,   257,
       0,   303,   267,   246,   249,   250,   253,   259,   251,   252,
     263,     0,   188,   124,   121,     0,   651,   577,   578,   666,
     645,   609,   608,   607,     0,     0,   667,   646,   596,   673,
       0,   408,   406,   433,   413,   415,   432,   461,     0,   391,
     394,     0,   388,   395,     0,   397,     0,     0,   381,   380,
     809,   805,   347,     0,   810,    88,     0,     0,    89,     0,
      67,     0,   101,   358,   787,   785,   791,   790,   789,     0,
      53,    54,     0,   689,   347,     0,   306,     0,     0,   205,
     209,   213,   206,   210,   208,   202,   212,   207,   211,     0,
      57,    76,     0,   727,   732,   565,   567,   123,   721,   347,
     154,   153,   149,   155,   150,   529,   531,   541,     0,   535,
       0,     0,   724,     0,     0,     0,   117,     0,     0,     0,
     695,   701,   689,   700,   716,   270,   282,   281,   283,   268,
     192,   303,   247,   269,   490,   489,     0,     0,     0,     0,
     488,   492,     0,   722,   611,   610,   470,   393,   389,   396,
     398,     0,    40,    87,    83,   740,    80,    68,    94,   783,
     788,     0,     0,   222,   347,     0,     0,   217,   323,   166,
       0,   730,   733,     0,   152,   151,   156,   530,     0,   532,
     543,   545,   176,   532,   537,   536,     0,   745,     0,     0,
     747,   749,     0,   741,   742,   142,   146,     0,   740,   137,
     138,   135,   697,     0,     0,   194,     0,     0,     0,   323,
     256,     0,   347,    45,     0,   103,    86,   221,     0,   214,
       0,     0,   168,   167,   159,   119,   544,   542,   534,   194,
     532,   538,   532,   743,   744,   181,   746,     0,   751,   753,
     754,   141,   347,     0,   689,     0,   197,   196,   195,     0,
     323,     0,     0,     0,   323,     0,     0,   189,     0,    81,
     359,     0,   724,   162,     0,   533,     0,   178,     0,   540,
     539,   750,     0,   139,   699,   271,   198,   193,   740,     0,
     323,   323,   323,     0,     0,   297,   740,   194,   118,     0,
     215,   201,   160,   161,   740,   169,   546,   547,   740,   752,
     133,     0,   347,   740,     0,     0,     0,   323,   740,   272,
       0,   114,     0,   347,   740,     0,   278,     0,   740,   740,
     740,     0,   273,   190,     0,     0,     0,   347,   199,   294,
     296,     0,   276,   275,   274,   740,   724,   157,   179,     0,
       0,   277,     0,   140,   295,     0,   158
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
   -1339, -1339,  -392, -1339, -1339, -1339, -1339,    15,    39,    41,
      45,  -592, -1339,    47,    60, -1339, -1339, -1339,    65, -1339,
   -1339,    69, -1339, -1339,    72, -1339,    73,  -815,  -812,    79,
   -1339,    80, -1339,  -363, -1339,   -76,    84,    85,    86,    94,
   -1339, -1339,   578,  -127, -1216, -1339, -1339, -1339, -1339, -1339,
   -1339, -1126, -1339, -1339,   500, -1339,   585, -1339, -1339, -1339,
    -872, -1338, -1339,  -126, -1339, -1339, -1339, -1339, -1339, -1339,
     587, -1339,    29, -1339, -1339, -1339, -1339, -1257,   212,    34,
      43, -1339, -1339, -1339, -1339,  -630, -1339,   986,  1389, -1339,
     104, -1339, -1339, -1339, -1339, -1339,  -963, -1339, -1027,   522,
   -1339,   590, -1339,   591,   111, -1339, -1339, -1339,  -519, -1339,
   -1339,    10, -1339,  1500,   264, -1339,  1610, -1339,     9,   622,
   -1339,  1164,   -34,  -287,    36,  -618,  1314,  2331,   -41,   -21,
    1460,  1571,   -35,  -560,  -235,   832,   865,  -513,   976,    -1,
    1709,   -36,   202,   -23,   -29, -1339, -1339, -1339, -1339,   552,
    1623, -1339,  -377,  -148, -1339, -1339, -1339, -1144,   393, -1339,
    -876, -1339, -1339,   398, -1339,  2128,  1187, -1339,  -522, -1339,
     633,   634, -1339,  -643, -1339, -1339, -1339, -1339,   603,  -133,
    -582, -1339, -1339, -1339,   141,   992, -1339, -1339, -1339,   626,
   -1339, -1339,   384, -1339,  -232,  -140, -1339, -1339,   471,  -628,
     457, -1022, -1339,  -660,  -436,   740,   308, -1339, -1339,   364,
      -7,    88,  -181, -1339,  1093,  -229,   -82,   -87, -1339, -1044,
     347, -1339,   833,   415,  -195, -1339,  -576
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
       0,     4,     5,   105,   106,   107,  1017,  1090,  1091,  1092,
    1093,   440,   441,  1094,  1095,   902,   114,   115,  1096,   117,
     118,  1097,   866,   216,  1098,   121,  1099,   895,   634,  1100,
     412,  1101,   426,   241,   242,   243,  1102,  1103,  1104,  1105,
     623,  1185,   129,    40,  1076,  1228,  1229,  1311,  1353,  1411,
    1306,   941,  1071,  1227,  1060,  1212,   130,  1404,   912,  1051,
    1280,  1334,  1374,    41,   695,   131,  1339,  1062,   132,   133,
     134,   135,  1106,  1252,  1397,   947,  1315,  1359,  1387,  1107,
    1108,  1044,  1195,  1196,  1371,   445,   446,   447,   224,   139,
    1109,   225,   226,   141,   645,   422,  1110,  1111,  1112,  1113,
    1314,  1114,  1115,  1116,  1117,   143,  1118,  1119,  1426,  1120,
    1248,  1121,   145,   146,   323,   199,    42,    43,   200,   303,
     304,   305,   942,   359,   186,   431,   172,   466,   254,   174,
     325,   255,   256,   612,   178,   795,   796,   687,   688,   209,
      46,   306,   211,    48,    49,    50,   268,   482,   707,    51,
      52,    53,   332,   387,   334,   335,   472,  1216,  1217,  1376,
    1218,  1219,  1289,  1290,  1406,   336,   512,   309,   921,   922,
     923,   924,  1055,   310,   497,   734,   311,   312,   313,   337,
     315,   489,   316,   720,   369,   477,   478,   700,   944,   945,
    1081,  1234,  1232,  1082,    54,    55,   406,   407,   946,   690,
    1209,   900,   704,   691,   698,  1427,  1068,  1225,  1300,  1301,
     192,    56,   393,   439,   338,   196,    58,   382,   887,  1036,
     318,   319,   897,   207,   394,   395,   859
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      45,    45,   173,   151,   264,   435,   173,   228,   177,   170,
      44,    60,   177,   170,   333,   144,   449,   260,   261,   239,
     108,   389,   183,   314,   875,   629,   396,   927,   898,  1202,
     643,   157,   856,   154,   136,   692,   410,   210,    45,   137,
     427,   925,   857,   485,   109,   836,   110,   188,   138,   797,
     111,   857,   112,   916,  1163,   456,  1021,   870,  1020,   240,
     240,    45,  1239,   438,   586,   113,   649,  1335,   272,  1279,
     116,  1287,   461,   271,   119,   384,   203,   120,   122,   171,
     604,   342,  1378,  1283,   123,   124,   931,  -340,   932,   125,
     126,   127,   402,   546,     7,  1392,  1170,  1447,     7,   128,
       7,   397,   193,    25,    26,    27,   573,    61,   263,   140,
     423,   360,   380,   271,    63,   836,   142,  1456,   816,   361,
     173,   156,   391,     7,   518,  1013,   177,   170,   341,   362,
     366,  1269,     7,   525,  1270,     7,    73,   816,   356,   324,
    1420,   509,   156,   262,   373,   229,   510,   398,   568,    62,
    -340,  1434,  1398,   617,  1123,    45,  1124,   156,   157,    45,
     156,   212,  1293,   160,   193,   302,  1410,   354,   547,   401,
     933,   161,   150,   152,   385,   386,   228,   162,   230,   662,
     375,   163,   376,    35,    36,   156,   183,    35,    36,    35,
      36,   204,   379,     7,  1375,   162,  1368,   328,   844,   433,
    1298,   845,  1393,    47,    47,   177,   168,   366,   193,  1438,
     817,     7,    35,    36,  1239,   511,  1340,    45,    45,   509,
    1448,    35,    36,  1360,    35,    36,  1382,   391,     7,   907,
      37,   855,    37,  1453,    38,  1288,    38,    45,  1125,   183,
     164,    47,   451,   419,     7,   452,    45,    45,   548,   420,
     168,   343,   492,   878,   333,    37,   925,   448,   164,   165,
     149,  1294,  1295,   484,    47,   149,   173,   166,  1174,   163,
     167,  1177,   177,   170,   547,   168,   153,  1066,  -761,   169,
     559,   561,    35,    36,   880,   566,  1425,   925,   500,  1321,
     388,   615,   147,   511,   388,   388,   271,  1436,    33,   324,
      35,    36,   913,   408,   409,   388,   572,   348,   353,     7,
     148,  1449,   797,   829,    33,     7,  1356,    35,    36,    45,
     425,   155,   324,   388,   233,   590,   198,  1361,   269,   270,
    1362,   180,   388,    35,    36,   168,  1377,  1357,   454,   271,
       7,   388,    45,    37,   193,     7,   193,    38,     7,   473,
    1401,  1355,  1266,  1263,   548,   457,    45,   483,   307,    45,
      37,   652,    47,   458,    38,   603,   627,   345,   234,  1358,
      25,    26,    27,   613,   616,   314,   614,  1042,  1180,   269,
     381,   189,   641,    45,   642,   160,   849,  1003,   457,     7,
     790,   391,   664,   240,    25,    26,    27,  1278,    35,    36,
     193,   240,  1279,   163,    35,    36,  1356,   435,  1059,   961,
     559,   561,   566,   925,   925,   661,   929,  1341,   205,     7,
      47,    47,  1181,  1160,  1452,   836,   449,  1357,   449,    35,
      36,  1047,  1208,   857,    35,    36,   857,    35,    36,  1161,
      47,   237,  1165,  1320,   269,   860,   246,    37,   539,    47,
      47,    38,   868,     7,   930,   540,   852,   391,   203,  1358,
     889,    45,   348,   353,  1379,   685,  1380,   678,   686,   194,
     689,   345,   391,    45,   689,  -301,   709,    37,    35,    36,
      37,   165,   413,   414,    38,   258,   259,   480,   221,   166,
     222,   214,   430,   399,   195,    45,   891,   168,   203,   392,
     853,   169,   428,  1162,   345,   598,   602,    45,    35,    36,
    1045,   443,   962,   223,   656,   963,  -527,   302,  -527,  1173,
     366,    37,    47,   915,   798,    38,   320,   803,   320,   249,
     542,   333,   236,   666,   203,   541,   667,   543,   892,   156,
     893,   168,    35,    36,   163,    47,   163,   804,  -527,   390,
    1435,    37,   822,   390,   390,    38,    25,    26,    27,    47,
     793,   689,    47,   194,   390,   800,  1003,   806,  -777,  -777,
     830,   353,   682,   683,    45,  1281,  1282,   156,   654,   655,
    1455,    45,   390,   836,    45,    37,    47,  -347,   421,   165,
    1034,   390,   442,  1349,  -777,   794,   450,   390,  1350,   162,
     390,   433,  1332,     7,   837,  1333,   865,   177,   203,   169,
       7,   240,     7,   481,   702,  1035,  -726,   544,    45,   357,
      45,   587,   798,   803,   591,  1208,   894,    45,   842,   197,
    1210,   843,  1284,  1211,    45,  1285,   366,   358,   168,   935,
     366,   936,   201,   804,   872,   203,  -726,  1330,   620,    45,
    -347,   685,   343,   144,   686,    45,   879,    45,   108,    45,
     363,   703,   164,   903,    47,   890,  1303,   448,  1304,   448,
     163,   934,   136,     7,   837,   202,    47,   137,   476,   729,
     730,   222,   109,  1439,   110,  1440,   138,  1221,   111,   462,
     112,   206,    35,    36,  1441,   215,   348,   353,    47,    35,
      36,    35,    36,   113,   689,   598,   602,   358,   116,     7,
     307,   217,   119,   160,   388,   120,   122,   348,   353,   938,
     218,   388,   123,   124,   219,   960,   671,   125,   126,   127,
     162,   163,    25,    26,    27,    37,  1066,   128,   696,    38,
     939,   886,    37,   388,    37,   220,    38,   140,    38,   320,
     248,   939,  1399,  1343,   142,  1344,   364,   149,   232,   365,
     732,   320,    35,    36,   366,   320,   187,   163,   345,   235,
      25,    26,    27,   149,   330,   331,   997,    47,   244,   163,
     940,  1058,   164,   163,    47,   983,     7,    47,  1072,   971,
     333,   940,   602,   164,   360,  1005,   998,   976,    35,    36,
     391,   549,   979,   682,   683,    37,   245,   550,   988,   165,
     582,   992,   362,   995,  1309,  1310,   999,   166,   585,   967,
     430,    47,   689,    47,   689,   168,   343,   247,   583,   169,
      47,   374,  1073,  1074,   344,  1075,   583,    47,   868,   810,
     377,    37,   383,  1026,   163,    38,   818,   552,   553,   821,
    1402,  1403,    47,   564,   554,   551,   788,   185,    47,   378,
      47,   366,    47,   403,   404,   144,   997,   418,  1147,   628,
     108,     7,   689,   168,   436,    35,    36,   462,   791,   424,
      45,   405,   983,   850,   136,   851,   998,   358,   144,   137,
     488,   493,   862,   108,   109,   358,   110,  1061,   138,  1432,
     111,  1184,   112,   689,   314,   391,  1048,   136,     7,  1442,
    1443,  1444,   137,    45,   883,   113,   333,   109,    37,   110,
     116,   138,    38,   111,   119,   112,  1451,   120,   122,   602,
     919,   429,   437,     7,   123,   124,   689,   183,   113,   125,
     126,   127,   345,   116,     7,   468,   480,   119,   920,   128,
     120,   122,   650,  1171,   602,   494,   320,   123,   124,   140,
      35,    36,   125,   126,   127,   495,   142,  1027,   496,   854,
     358,   858,   128,   390,   163,   507,   508,     7,  1157,   867,
     869,   264,   140,  1146,  1148,   545,   562,   162,   891,   142,
     203,   563,  1151,   240,   260,   261,  1154,    35,    36,   569,
     291,   689,   390,    37,   896,   575,   605,    38,   582,   990,
     618,   621,   905,   622,   624,   689,   625,   343,   626,    28,
      29,   689,    35,    36,   631,   350,   583,  1157,   632,  1222,
    1028,   689,   893,    35,    36,   163,    45,    31,  1183,    45,
      37,  1029,   633,   635,    38,   449,   302,   636,   972,   637,
     164,   639,  1231,   638,  1199,   144,    25,    26,    27,   264,
     108,   640,    45,   646,  1450,    37,    35,    36,   647,    38,
     648,   653,   260,  1192,   136,  1299,   884,   657,  1193,   137,
     885,   660,   658,    47,   109,  1249,   110,  1194,   138,  1061,
     111,   680,   112,   659,    57,    57,     1,     2,     3,   664,
     681,   682,   683,  1215,   665,   113,   675,   388,   670,    37,
     116,   701,     7,    38,   119,   419,    47,   120,   122,     7,
     262,  1175,  1176,  1178,   123,   124,   694,   728,  1261,   125,
     126,   127,    57,   345,   159,   435,   179,   731,   184,   128,
     179,   735,   837,   733,   518,  1031,   781,   782,   191,   140,
    1273,   783,   160,   784,   801,    57,   142,   785,   786,   160,
     149,  -347,   787,  1249,   809,  1317,   213,   185,   823,   825,
     163,   977,   839,   162,   861,   320,   863,   163,  1053,    25,
      26,    27,   227,   231,    25,    26,    27,   864,   213,   213,
      25,    26,    27,   163,   320,   679,   871,   874,   262,   877,
     881,    35,    36,    25,    26,    27,   888,   882,    35,    36,
    1316,   693,   163,   899,   257,   699,   908,   914,   896,     7,
     680,   918,   203,   937,  -347,   943,   917,   896,   968,   681,
     682,   683,     7,   684,   476,   930,   164,   265,   969,   307,
    1327,   973,    47,   978,    37,    25,    26,    27,   165,   317,
     980,    37,   794,   327,   179,   165,  1215,   213,   984,   349,
     349,   989,   355,   166,   689,    47,   167,   985,   169,   370,
     349,   168,   343,  1007,  1000,   169,    45,    45,  1002,   986,
     595,  1015,   987,  1016,  1231,   685,   448,   168,   686,  1018,
     163,  1019,  1370,   333,  1078,  1079,  1080,  1024,   844,  1032,
    1038,   845,   213,   257,  1182,  1291,   168,   689,    35,    36,
    1037,    57,    57,  1039,   415,   416,   417,  1040,    45,  1041,
    1050,    35,    36,  1043,   152,   330,   331,  1220,   462,   433,
    1215,    57,  1033,   179,  1215,   177,  1049,    25,    26,    27,
      57,    57,     7,   455,   349,   349,   358,  1052,   467,   349,
    1056,   470,  1057,   257,   159,   213,   257,   479,  1077,    45,
     462,   792,   858,    45,    37,  1164,   390,  1122,    38,    25,
      26,    27,  1127,  1312,  1128,  1129,  1291,  1134,   358,  1215,
    1135,  1215,   399,  1215,  1141,  1264,   498,   689,   345,    45,
      45,    45,    25,    26,    27,   689,  1142,  1136,  1446,  1138,
     179,  1149,  1143,   689,    25,    26,    27,   689,  1144,    25,
      26,    27,   689,   558,   560,   560,    45,   689,  1145,   567,
    1153,  1155,  1166,   689,  1172,  1168,  1203,   689,   689,   689,
    1201,    35,    36,  1207,   574,   253,   579,   349,   581,  1224,
      73,  1226,  1223,   349,   689,   949,  1235,  1243,     7,  1240,
      57,   462,   799,    57,   462,   975,   349,   349,   349,     7,
      25,    26,    27,    25,    26,    27,  1236,   349,  1237,   358,
    1238,  1259,   358,  1152,    37,  1260,  1267,    57,   165,    47,
      47,    25,    26,    27,  1262,  1268,   251,  1272,   343,   252,
    1292,  1271,   455,  1277,   168,  1384,   599,  1296,   169,   343,
     630,  1297,  -300,   175,  -299,  1323,   163,   175,    25,    26,
      27,   213,  1318,   213,   896,  -298,   644,   163,  1325,  1326,
    1328,    47,   213,   349,   400,   582,   991,   370,  1329,  1342,
     213,  1257,  1338,   481,    25,    26,    27,    35,    36,    25,
      26,    27,  1331,   583,   560,   560,   560,  1345,    35,    36,
     669,   349,   349,  1346,   432,    57,   349,   349,   349,  1347,
    1348,   349,    47,  1364,  1367,  1369,    47,   697,    25,    26,
      27,  1373,  1372,   257,   471,  1383,  1390,   475,  1258,  1391,
      37,  1385,  1396,  1366,    38,  1400,    25,    26,    27,    57,
       7,    37,    47,    47,    47,    38,  1405,  1409,   680,  1413,
    1417,   317,  1418,   844,   345,  1421,   845,   681,   682,   683,
    1428,   168,  1429,  1023,   176,   345,  1430,  1445,   176,    47,
    1454,   175,  1189,  1279,  1389,  1253,   347,   352,  1394,  1190,
     343,  1191,  1433,  1242,  1197,  1198,   368,   372,   606,    25,
      26,    27,   582,   994,  1046,   267,   901,   469,   163,   158,
     789,    25,    26,    27,  1414,  1415,  1416,  1004,   560,  1179,
     583,   807,   974,   685,   808,   928,   686,   517,    57,   349,
     349,   815,   737,  1250,   518,    57,   190,  1067,    57,    35,
      36,  1431,  1337,   525,   582,  1150,  1336,   736,   349,  1205,
       7,  1206,   349,    25,    26,    27,   948,  1354,   349,   349,
     175,   349,   583,  1230,  1419,  1313,   349,   536,   537,   538,
    1322,  1381,    57,  1030,    57,     7,     0,     0,     0,     0,
       0,    57,    37,     0,     0,     0,    38,     0,    57,   257,
     457,   326,   176,     0,   607,   179,     0,   608,   459,     0,
     213,     0,   168,    57,   349,     0,   345,     0,     7,    57,
       0,    57,     0,    57,   182,   160,   560,   807,   257,   349,
     349,   349,  1167,   185,     0,   349,   349,   175,   349,   162,
     349,   349,     0,   163,     0,     7,     0,   926,     0,    35,
      36,   347,   352,     0,     0,     0,   368,   213,   343,     0,
       0,     0,     0,     0,   705,     0,   831,    25,    26,    27,
       0,   175,     0,     0,    35,    36,   163,     0,     0,     0,
       0,   434,     7,     0,     0,   160,     0,     0,     0,     0,
       0,   453,    37,   149,   597,   601,    38,     0,     0,     0,
       0,     0,   164,   163,   610,     0,     0,    35,    36,     0,
       0,     0,     0,     0,     0,     7,   345,    37,     7,     0,
       0,   165,   343,     0,     0,     0,     0,     0,     0,   166,
     149,     0,   167,   182,    35,    36,     0,   168,     0,     0,
     163,   169,     0,     0,     0,     0,     0,     0,   176,     0,
      37,     0,   802,     0,    38,   457,     0,     0,   457,     0,
     352,   557,   832,   672,   368,   833,   673,   182,   981,   807,
     168,    35,    36,     0,   345,     0,   349,    37,     0,     0,
     807,   165,   571,     0,   578,     0,     0,     0,   182,   564,
       7,   891,   565,   203,   349,     0,   349,   366,     0,     0,
     349,   169,   349,   349,    35,    36,     0,    35,    36,     0,
       0,     0,     0,     0,    37,   611,     0,     0,    38,     0,
     873,     7,     0,     0,   203,     0,   432,     7,     0,     0,
     399,     0,     0,   892,   257,   893,     0,     0,   345,     0,
     453,   182,   213,     0,    57,     0,     0,    37,   802,   904,
      37,    38,     0,     0,    38,     0,     0,     0,     0,     0,
       0,   399,   926,     0,     0,     0,   807,   399,     0,   349,
     807,   345,   349,     0,   345,  1324,     0,    57,     0,    35,
      36,     0,     0,     0,     0,   347,   352,   368,     0,     0,
       0,     0,     0,   926,   597,   601,   213,     0,   668,     0,
       0,   368,   372,     0,     7,     0,   347,   352,   368,   611,
      35,    36,     0,     0,     0,   453,    35,    36,  1352,     0,
       0,   894,    37,   213,     0,     0,   165,     0,   727,     0,
       0,     0,     0,   182,   251,   835,     0,   252,     0,     0,
       0,     0,   168,   847,   457,     0,   169,   349,     0,     0,
       0,     0,   840,    37,   182,   182,     0,   165,   182,    37,
       0,     0,   807,   165,     0,   251,     0,     0,   252,     0,
     349,   349,   175,   168,   663,     0,     0,   169,     0,   366,
       0,   601,     0,   169,     0,     0,     0,     0,     0,   257,
     982,     0,   213,    35,    36,     0,     0,     0,  1412,     0,
     317,   996,     0,    57,     0,     0,  1067,     0,     7,   805,
       0,   807,     0,     0,  1422,     0,     0,     0,  1423,   926,
     926,     7,     0,     0,     0,     0,    57,     0,   213,     0,
       0,     0,     0,     0,  1437,   517,    37,     0,     0,     0,
      38,     0,   518,     0,  1233,     0,   611,     0,   343,     0,
       0,   525,     7,     0,   848,  1022,   831,    25,    26,    27,
     345,   457,     0,     0,     0,     0,   163,     0,     0,   606,
      25,    26,    27,   534,   535,   536,   537,   538,     0,     0,
       0,     0,     7,   434,  1251,     0,     0,   982,   213,     0,
       0,   996,   457,     0,     0,     0,     0,    35,    36,     0,
     831,    25,    26,    27,     0,   805,   349,     0,     0,   349,
      35,    36,     0,     0,     0,     0,   611,     0,   601,   848,
       0,     0,   457,     0,     0,     0,     0,     7,     0,   257,
     463,   835,     0,     0,     7,   368,     0,     0,     0,   610,
      37,    35,    36,   601,    38,     0,     0,  1274,  1275,     0,
    1276,     0,   832,    37,   308,   909,     0,    38,     0,     0,
     168,   340,   265,     0,   345,   676,     0,   160,   677,     0,
       0,    35,    36,   168,   457,     0,     0,   345,     0,     0,
       0,   162,   182,  1156,    37,   163,     0,  1302,    38,     0,
       0,   257,   182,   182,     0,     0,   832,     0,     0,   909,
       0,     0,     0,     0,   168,     0,     0,     0,   345,   213,
    1169,     0,   257,     0,    37,     0,    35,    36,    38,     0,
       0,     0,     0,    35,    36,     0,   464,     0,     0,   465,
       0,     0,  1156,     0,   366,     0,     0,     0,   345,     0,
      57,    57,     0,     0,   164,     0,     0,   805,     0,     0,
     611,     0,     0,     0,     0,     0,     0,   182,   805,    37,
       0,     0,     7,   165,     0,     0,    37,     0,   182,     0,
      38,   166,     0,     0,   167,     0,  1233,     0,   848,   168,
       0,   906,   697,   169,     0,   487,   366,     0,     0,     0,
     345,   213,   499,     0,   501,   502,   503,   504,   505,   506,
       0,     0,   457,     7,    69,     0,     0,     0,     0,     0,
    1302,    25,    26,    27,     0,   835,     0,     0,   847,     0,
       0,     0,   257,    57,     0,   266,     0,    57,     0,     0,
       0,     0,     0,   179,     0,     0,     0,     0,     0,     0,
       0,   257,     7,   399,   805,     0,  1386,     7,   805,     0,
    1265,    35,    36,    57,    57,    57,   589,    80,    81,    82,
     593,     0,    84,     0,    86,    87,    88,   346,   351,     0,
       0,     0,   182,     0,   257,     0,     0,   367,   371,   182,
      57,     0,   457,   257,     0,   182,     0,   343,     0,     0,
    1008,  1213,    35,    36,    37,   363,     0,   213,    38,     0,
       0,     0,     0,     0,     0,   163,   844,     0,     0,   845,
       0,     0,  1308,     0,   168,     0,   182,     0,   345,     0,
       0,     0,     0,     0,     0,   611,   611,     0,     0,   848,
       0,    35,    36,   475,     0,    37,    35,    36,     0,   165,
     805,     0,     0,     0,     0,     0,     0,   251,     0,     0,
     252,     0,   346,   460,     0,   168,     0,   371,     0,   169,
       0,     0,     0,     0,     0,     0,     0,     7,     0,     0,
       0,     0,     0,   835,    37,     0,     0,     0,    38,    37,
     708,     0,   182,    38,     0,     0,     0,     0,     0,   805,
       0,   364,     0,     0,   651,     0,     0,     0,   345,   366,
       0,     7,  1214,   345,     0,     0,   308,   250,     0,     0,
       0,   739,   741,   742,   743,   744,     0,   745,   747,   749,
     751,   753,   754,   755,   756,   758,   760,   762,   764,   766,
     768,   770,   772,   774,   776,   778,   780,     0,     0,   182,
       7,   343,     0,  1388,  1286,   580,     7,     0,     0,   149,
     182,   584,     0,     0,   432,   182,    35,    36,   182,   163,
       0,     0,  1408,     0,   594,   596,   600,   182,     0,     0,
       0,   182,     0,     0,   182,   609,     0,     0,   182,     0,
     399,   820,     0,     0,   611,     0,   474,   848,     0,   848,
      35,    36,     0,     0,     0,  1424,     0,     0,     0,    37,
       0,     0,   517,   165,  1388,     0,     0,     0,     0,   518,
       0,   251,     0,     0,   252,     7,   524,     0,   525,   168,
       0,     0,     7,   169,     0,     0,     0,   182,     0,    35,
      36,   460,     0,    37,     0,    35,    36,    38,   532,   533,
     534,   535,   536,   537,   538,   564,     0,     0,   813,     0,
       0,     0,     0,   366,     0,  1319,     0,   345,     0,   580,
     584,     0,   320,     0,   594,   596,   674,     0,     0,   609,
       0,     0,    37,     0,     0,     0,   165,     0,    37,     0,
     163,     0,   165,     0,   251,     0,     0,   252,     0,     0,
     251,     0,   168,   252,     0,     0,   169,     0,   168,   517,
     175,     0,   169,     0,    35,    36,   518,     0,     0,     0,
       0,    35,    36,     0,     0,   525,     0,     0,   951,   954,
     955,   957,   760,   766,   776,   182,   965,   182,   966,     0,
     182,     0,     0,   182,     0,   532,   533,   534,   535,   536,
     537,   538,     0,    25,    26,    27,     0,    37,     0,     0,
       7,   165,     0,   203,    37,     0,     0,  1363,    38,   251,
     453,     0,   252,     0,     0,     0,   555,   168,     0,   556,
       0,   169,     0,   680,   168,     0,     0,   811,   812,   814,
       0,     0,   681,   682,   683,     0,   684,     0,     0,     0,
       0,     0,     0,     0,     7,     0,   827,     0,     0,     0,
     828,     0,     0,     0,     0,     0,   834,   838,     0,   841,
       0,   434,     0,     0,   846,     0,     0,     0,     8,     9,
      10,    11,    12,    13,    14,    15,  1244,    17,  1245,    19,
      20,    21,    22,    23,     0,     0,   721,   722,   685,    35,
      36,   686,     0,    25,    26,    27,    28,    29,     0,     0,
       0,     0,   674,     0,     0,     0,   330,   331,     0,     0,
       0,     0,     0,    30,    31,    32,     0,   811,   812,   814,
       0,     0,     0,   827,   828,     0,   834,     0,   841,   846,
      33,    34,    37,    35,    36,     0,    38,     0,     0,     0,
       0,     0,     0,     0,   451,   950,     0,   452,     0,     0,
     723,     0,   168,   513,   514,   515,   516,   517,     0,     0,
       0,     0,     0,  1054,   518,   519,     0,   520,   521,   522,
     523,   524,     0,   525,   526,     0,    37,     0,     0,     0,
      38,  1246,     0,     0,     0,     0,     0,  1070,   527,   724,
     529,   530,   725,   532,   533,   534,   535,   726,   537,   538,
    1247,     0,     0,     0,     0,     0,  1131,  1132,     0,  1133,
       0,     0,   513,   514,   515,   516,   517,     0,  1139,     0,
       0,  1140,     0,   518,   519,   203,   520,   521,   522,   523,
     524,     0,   525,   526,     0,   277,   278,   279,   280,   281,
     282,   283,   284,   285,   286,     0,     0,   527,   528,   529,
     530,   531,   532,   533,   534,   535,   536,   537,   538,     0,
       0,     0,     0,     0,   993,     8,     9,    10,    11,    12,
      13,    14,    15,     0,    17,     0,    19,    20,    21,    22,
      23,     0,  1006,     0,  1009,   308,     0,     0,  1010,     0,
    1011,  1012,     0,     0,     0,     0,   910,     0,     7,     0,
       0,   203,   273,     0,     0,     0,   274,   275,   276,     0,
       0,   277,   278,   279,   280,   281,   282,   283,   284,   285,
     286,     0,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    23,   287,     0,
       0,    69,     0,     0,     0,     0,     0,    25,    26,    27,
      28,    29,     0,   288,   289,     0,   911,   993,     0,     0,
    1009,     0,  1186,     0,     0,     0,     0,    30,    31,    32,
     710,   711,   712,   713,   714,   715,   716,   717,   718,   719,
       0,     0,  1254,  1255,    33,     0,   290,    35,    36,     0,
     291,     0,     0,     0,    80,    81,    82,     0,     0,    84,
       0,    86,    87,    88,   330,   331,     0,     0,     0,  1187,
       0,   292,     0,     0,   293,     0,     0,   294,     0,   295,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      37,     0,     0,     0,    38,   609,   100,     0,     0,     0,
       0,     0,     0,     0,     0,   296,     0,     0,   297,   298,
     299,     0,     0,  1188,   300,   301,     0,     0,  1158,  1159,
       0,  1069,     0,     7,     0,     0,   203,   273,     0,     0,
       0,   274,   275,   276,     0,  1307,   277,   278,   279,   280,
     281,   282,   283,   284,   285,   286,     0,     8,     9,    10,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    23,   287,     0,     0,     0,     0,   329,     0,
       0,     0,    25,    26,    27,    28,    29,     0,   288,   289,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    30,    31,    32,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    33,
       0,   290,    35,    36,     0,   291,     0,     0,     0,     0,
     513,   514,     0,     0,   517,     0,  1365,     0,     0,   330,
     331,   518,     0,     0,   520,   521,   292,     0,   524,   293,
     525,     0,   294,     0,   295,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   834,    37,     0,   846,     0,    38,
     532,   533,   534,   535,   536,   537,   538,     0,     0,     0,
     296,     0,  1126,   297,   298,   299,   706,     0,     7,   300,
     301,   203,   273,     0,  1407,     0,   274,   275,   276,     0,
       0,   277,   278,   279,   280,   281,   282,   283,   284,   285,
     286,     0,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    23,   287,     0,
       0,     0,     0,     0,     0,     0,     0,    25,    26,    27,
      28,    29,     0,   288,   289,     0,     0,     0,     0,   513,
     514,   515,   516,   517,     0,     0,     0,    30,    31,    32,
     518,   519,     0,   520,   521,   522,   523,   524,     0,   525,
     526,     0,     0,     0,    33,     0,   290,    35,    36,     0,
     291,     0,     0,     0,   527,   528,   529,   530,   531,   532,
     533,   534,   535,   536,   537,   538,     0,     0,     0,     0,
       0,   292,     0,     0,   293,     0,     0,   294,     0,   295,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      37,     0,     0,     0,    38,     0,     0,  1130,     0,     0,
       0,  1305,     0,     7,     0,   296,   203,   273,   297,   298,
     299,   274,   275,   276,   300,   301,   277,   278,   279,   280,
     281,   282,   283,   284,   285,   286,     0,     8,     9,    10,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    23,   287,     0,     0,     0,     0,     0,     0,
       0,     0,    25,    26,    27,    28,    29,     0,   288,   289,
       0,     0,     0,     0,   513,   514,   515,   516,   517,     0,
       0,     0,    30,    31,    32,   518,   519,     0,   520,   521,
     522,   523,   524,     0,   525,   526,     0,     0,     0,    33,
       0,   290,    35,    36,     0,   291,     0,     0,     0,   527,
     528,   529,   530,   531,   532,   533,   534,   535,   536,   537,
     538,     0,     0,     0,     0,     0,   292,     0,     0,   293,
       0,     0,   294,     0,   295,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    37,     0,     0,  1083,    38,
    -303,    65,     0,     0,     0,    66,    67,    68,     0,     0,
     296,     0,     0,   297,   298,   299,     0,     0,     0,   300,
     301,     0,     0,    69,  -303,  -303,  -303,  -303,  -303,  -303,
    -303,  -303,  -303,  -303,  -303,  -303,  -303,  -303,  -303,  -303,
       0,     0,     0,  1084,    71,     0,  -243,     0,     0,  -303,
    -303,  -303,  -303,  -303,     0,     0,     0,     0,     0,     0,
       0,     0,    73,    74,    75,  1085,    77,    78,    79,  -303,
    -303,  -303,  1086,  1087,  1088,     0,    80,    81,    82,     0,
      83,    84,    85,    86,    87,    88,  -303,  -303,     0,  -303,
    -303,     0,     0,    89,     0,     0,     0,    93,    94,    95,
      96,    97,    98,    99,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   100,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     101,     0,  -303,     0,     0,   102,  -303,  -303,  1137,     0,
       0,  1089,     0,     0,     7,     0,     0,   203,   273,     0,
       0,     0,   274,   275,   276,     0,  -303,   277,   278,   279,
     280,   281,   282,   283,   284,   285,   286,     0,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,   287,     0,     0,     0,     0,     0,
       0,     0,    24,    25,    26,    27,    28,    29,     0,   288,
     289,     0,     0,     0,     0,   513,   514,   515,   516,   517,
       0,     0,     0,    30,    31,    32,   518,   519,     0,   520,
     521,   522,   523,   524,     0,   525,   526,     0,     0,     0,
      33,    34,   290,    35,    36,     0,   291,     0,     0,     0,
     527,   528,   529,   530,   531,   532,   533,   534,   535,   536,
     537,   538,     0,     0,     0,     0,     0,   292,     0,     0,
     293,     0,     0,   294,     0,   295,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    37,     0,     0,     0,
      38,     0,     0,     0,     0,    39,     0,     0,     0,     7,
       0,   296,   203,   273,   297,   298,   299,   274,   275,   276,
     300,   301,   277,   278,   279,   280,   281,   282,   283,   284,
     285,   286,     0,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,   287,
       0,     0,     0,     0,   329,     0,     0,     0,    25,    26,
      27,    28,    29,     0,   288,   289,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    30,    31,
      32,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   513,   514,     0,    33,   517,   290,    35,    36,
       0,   291,     0,   518,     0,     0,   520,   521,   522,   523,
     524,     0,   525,     0,     0,   330,   331,     0,     0,     0,
       0,     0,   292,     0,     0,   293,     0,     0,   294,     0,
     295,     0,   532,   533,   534,   535,   536,   537,   538,     0,
       0,    37,     0,     0,     0,    38,     0,     0,     0,     0,
       0,     0,     0,     0,     7,     0,   296,   203,   273,   297,
     298,   299,   274,   275,   276,   300,   301,   277,   278,   279,
     280,   281,   282,   283,   284,   285,   286,     0,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,   287,     0,     0,     0,     0,     0,
       0,     0,     0,    25,    26,    27,    28,    29,     0,   288,
     289,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    30,    31,    32,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      33,     0,   290,    35,    36,     0,   291,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     330,   331,     0,     0,     0,     0,     0,   292,     0,     0,
     293,     0,     0,   294,     0,   295,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    37,     0,     0,     0,
      38,     0,     0,  1204,     0,     0,     0,     0,     0,     7,
       0,   296,   203,   273,   297,   298,   299,   274,   275,   276,
     300,   301,   277,   278,   279,   280,   281,   282,   283,   284,
     285,   286,     0,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,   287,
     958,     0,     0,     0,     0,     0,     0,   759,    25,    26,
      27,    28,    29,     0,   288,   289,     0,     0,     0,     0,
     513,   514,   515,   516,   517,     0,     0,     0,    30,    31,
      32,   518,   519,     0,   520,   521,   522,   523,   524,     0,
     525,   526,     0,     0,     0,    33,     0,   290,    35,    36,
       0,   291,     0,     0,     0,   527,   528,   529,   530,   531,
     532,   533,   534,   535,   536,   537,   538,     0,     0,     0,
       0,     0,   292,     0,     0,   293,     0,     0,   294,     0,
     295,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    37,     0,     0,     0,    38,     0,     0,  1256,     0,
       0,     0,     0,     0,     7,     0,   296,   203,   273,   297,
     298,   299,   274,   275,   276,   300,   301,   277,   278,   279,
     280,   281,   282,   283,   284,   285,   286,     0,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,   287,   959,     0,     0,     0,     0,
       0,     0,   765,    25,    26,    27,    28,    29,     0,   288,
     289,     0,     0,     0,     0,   513,   514,   515,   516,   517,
       0,     0,     0,    30,    31,    32,   518,   519,     0,   520,
     521,   522,   523,   524,     0,   525,   526,     0,     0,     0,
      33,     0,   290,    35,    36,     0,   291,     0,     0,     0,
     527,   528,   529,   530,   531,   532,   533,   534,   535,   536,
     537,   538,     0,     0,     0,     0,     0,   292,     0,     0,
     293,     0,     0,   294,     0,   295,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    37,     0,     0,     0,
      38,     0,     0,  1351,     0,     0,     0,     0,     0,     7,
       0,   296,   203,   273,   297,   298,   299,   274,   275,   276,
     300,   301,   277,   278,   279,   280,   281,   282,   283,   284,
     285,   286,     0,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,   287,
       0,     0,     0,     0,     0,     0,     0,     0,    25,    26,
      27,    28,    29,     0,   288,   289,     0,     0,   339,     0,
     513,   514,   515,   516,   517,     0,     0,     0,    30,    31,
      32,   518,   519,     0,   520,   521,   522,   523,   524,     0,
     525,   526,     0,     0,     0,    33,     0,   290,    35,    36,
       0,   291,     0,     0,     0,   527,   528,   529,   530,   531,
     532,   533,   534,   535,   536,   537,   538,     0,     0,     0,
       0,     0,   292,     0,     0,   293,     0,     0,   294,     0,
     295,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    37,     0,     0,     0,    38,     0,     0,     0,     0,
    1395,     0,     0,     0,     7,     0,   296,   203,   273,   297,
     298,   299,   274,   275,   276,   300,   301,   277,   278,   279,
     280,   281,   282,   283,   284,   285,   286,     0,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,   287,     0,     0,     0,     0,     0,
       0,     0,   486,    25,    26,    27,    28,    29,     0,   288,
     289,     0,     0,     0,     0,   513,   514,   515,   516,   517,
       0,     0,     0,    30,    31,    32,   518,   519,     0,   520,
     521,   522,   523,   524,     0,   525,   526,     0,     0,     0,
      33,     0,   290,    35,    36,     0,   291,     0,     0,     0,
     527,   528,   529,   530,   531,   532,   533,   534,   535,   536,
     537,   538,     0,     0,     0,     0,     0,   292,     0,     0,
     293,     0,     0,   294,     0,   295,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    37,     0,     0,     0,
      38,     0,     0,     0,     0,     0,     0,     0,     0,     7,
       0,   296,   203,   273,   297,   298,   299,   274,   275,   276,
     300,   301,   277,   278,   279,   280,   281,   282,   283,   284,
     285,   286,     0,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,   287,
       0,     0,     0,     0,     0,     0,     0,     0,    25,    26,
      27,    28,    29,     0,   288,   289,     0,     0,   588,     0,
     513,   514,   515,   516,   517,     0,     0,     0,    30,    31,
      32,   518,   519,     0,   520,   521,   522,   523,   524,     0,
     525,   526,     0,     0,     0,    33,     0,   290,    35,    36,
       0,   291,     0,     0,     0,   527,   528,   529,   530,   531,
     532,   533,   534,   535,   536,   537,   538,     0,     0,     0,
       0,     0,   292,     0,     0,   293,     0,     0,   294,     0,
     295,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    37,     0,     0,     0,    38,     0,     0,     0,     0,
       0,     0,     0,     0,     7,     0,   296,   203,   273,   297,
     298,   299,   274,   275,   276,   300,   301,   277,   278,   279,
     280,   281,   282,   283,   284,   285,   286,     0,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,   287,     0,     0,     0,     0,     0,
       0,     0,     0,    25,    26,    27,    28,    29,     0,   288,
     289,     0,     0,   592,     0,   513,   514,   515,   516,   517,
       0,     0,     0,    30,    31,    32,   518,     0,     0,   520,
     521,   522,   523,   524,     0,   525,     0,     0,     0,     0,
      33,     0,   290,    35,    36,     0,   291,     0,     0,     0,
     527,   528,   529,   530,   531,   532,   533,   534,   535,   536,
     537,   538,     0,     0,     0,     0,     0,   292,     0,     0,
     293,     0,     0,   294,     0,   295,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    37,     0,     0,     0,
      38,     0,     0,     0,     0,     0,     0,     0,     0,     7,
       0,   296,   203,   273,   297,   298,   299,   274,   275,   276,
     300,   301,   277,   278,   279,   280,   281,   282,   283,   284,
     285,   286,     0,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,   287,
       0,     0,     0,     0,     0,     0,     0,   738,    25,    26,
      27,    28,    29,     0,   288,   289,     0,     0,     0,     0,
     513,   514,   515,   516,   517,     0,     0,     0,    30,    31,
      32,   518,     0,     0,   520,   521,   522,   523,   524,     0,
     525,     0,     0,     0,     0,    33,     0,   290,    35,    36,
       0,   291,     0,     0,     0,     0,   528,   529,   530,   531,
     532,   533,   534,   535,   536,   537,   538,     0,     0,     0,
       0,     0,   292,     0,     0,   293,     0,     0,   294,     0,
     295,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    37,     0,     0,     0,    38,     0,     0,     0,     0,
       0,     0,     0,     0,     7,     0,   296,   203,   273,   297,
     298,   299,   274,   275,   276,   300,   301,   277,   278,   279,
     280,   281,   282,   283,   284,   285,   286,     0,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,   287,     0,     0,     0,     0,     0,
       0,     0,   740,    25,    26,    27,    28,    29,     0,   288,
     289,     0,     0,     0,     0,   513,   514,     0,   516,   517,
       0,     0,     0,    30,    31,    32,   518,     0,     0,   520,
     521,   522,   523,   524,     0,   525,     0,     0,     0,     0,
      33,     0,   290,    35,    36,     0,   291,     0,     0,     0,
       0,     0,   529,   530,   531,   532,   533,   534,   535,   536,
     537,   538,     0,     0,     0,     0,     0,   292,     0,     0,
     293,     0,     0,   294,     0,   295,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    37,     0,     0,     0,
      38,     0,     0,     0,     0,     0,     0,     0,     0,     7,
       0,   296,   203,   273,   297,   298,   299,   274,   275,   276,
     300,   301,   277,   278,   279,   280,   281,   282,   283,   284,
     285,   286,     0,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,   287,
       0,     0,     0,     0,     0,     0,     0,   746,    25,    26,
      27,    28,    29,     0,   288,   289,     0,     0,     0,     0,
     513,   514,     0,   516,   517,     0,     0,     0,    30,    31,
      32,   518,     0,     0,   520,   521,   522,   523,   524,     0,
     525,     0,     0,     0,     0,    33,     0,   290,    35,    36,
       0,   291,     0,     0,     0,     0,     0,     0,   530,   531,
     532,   533,   534,   535,   536,   537,   538,     0,     0,     0,
       0,     0,   292,     0,     0,   293,     0,     0,   294,     0,
     295,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    37,     0,     0,     0,    38,     0,     0,     0,     0,
       0,     0,     0,     0,     7,     0,   296,   203,   273,   297,
     298,   299,   274,   275,   276,   300,   301,   277,   278,   279,
     280,   281,   282,   283,   284,   285,   286,     0,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,   287,     0,     0,     0,     0,     0,
       0,     0,   748,    25,    26,    27,    28,    29,     0,   288,
     289,     0,     0,     0,     0,   513,   514,     0,   516,   517,
       0,     0,     0,    30,    31,    32,   518,     0,     0,   520,
     521,   522,   523,   524,     0,   525,     0,     0,     0,     0,
      33,     0,   290,    35,    36,     0,   291,     0,     0,     0,
       0,     0,     0,     0,   531,   532,   533,   534,   535,   536,
     537,   538,     0,     0,     0,     0,     0,   292,     0,     0,
     293,     0,     0,   294,     0,   295,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    37,     0,     0,     0,
      38,     0,     0,     0,     0,     0,     0,     0,     0,     7,
       0,   296,   203,   273,   297,   298,   299,   274,   275,   276,
     300,   301,   277,   278,   279,   280,   281,   282,   283,   284,
     285,   286,     0,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,   287,
       0,     0,     0,     0,     0,     0,     0,   750,    25,    26,
      27,    28,    29,     0,   288,   289,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    30,    31,
      32,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    33,     0,   290,    35,    36,
       0,   291,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   292,     0,     0,   293,     0,     0,   294,     0,
     295,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    37,     0,     0,     0,    38,     0,     0,     0,     0,
       0,     0,     0,     0,     7,     0,   296,   203,   273,   297,
     298,   299,   274,   275,   276,   300,   301,   277,   278,   279,
     280,   281,   282,   283,   284,   285,   286,     0,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,   287,     0,     0,     0,     0,     0,
       0,     0,   752,    25,    26,    27,    28,    29,     0,   288,
     289,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    30,    31,    32,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      33,     0,   290,    35,    36,     0,   291,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   292,     0,     0,
     293,     0,     0,   294,     0,   295,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    37,     0,     0,     0,
      38,     0,     0,     0,     0,     0,     0,     0,     0,     7,
       0,   296,   203,   273,   297,   298,   299,   274,   275,   276,
     300,   301,   277,   278,   279,   280,   281,   282,   283,   284,
     285,   286,     0,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,   287,
       0,     0,     0,     0,     0,     0,     0,   757,    25,    26,
      27,    28,    29,     0,   288,   289,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    30,    31,
      32,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    33,     0,   290,    35,    36,
       0,   291,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   292,     0,     0,   293,     0,     0,   294,     0,
     295,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    37,     0,     0,     0,    38,     0,     0,     0,     0,
       0,     0,     0,     0,     7,     0,   296,   203,   273,   297,
     298,   299,   274,   275,   276,   300,   301,   277,   278,   279,
     280,   281,   282,   283,   284,   285,   286,     0,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,   287,     0,     0,     0,     0,     0,
       0,     0,   759,    25,    26,    27,    28,    29,     0,   288,
     289,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    30,    31,    32,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      33,     0,   290,    35,    36,     0,   291,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   292,     0,     0,
     293,     0,     0,   294,     0,   295,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    37,     0,     0,     0,
      38,     0,     0,     0,     0,     0,     0,     0,     0,     7,
       0,   296,   203,   273,   297,   298,   299,   274,   275,   276,
     300,   301,   277,   278,   279,   280,   281,   282,   283,   284,
     285,   286,     0,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,   287,
       0,     0,     0,     0,     0,     0,     0,   761,    25,    26,
      27,    28,    29,     0,   288,   289,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    30,    31,
      32,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    33,     0,   290,    35,    36,
       0,   291,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   292,     0,     0,   293,     0,     0,   294,     0,
     295,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    37,     0,     0,     0,    38,     0,     0,     0,     0,
       0,     0,     0,     0,     7,     0,   296,   203,   273,   297,
     298,   299,   274,   275,   276,   300,   301,   277,   278,   279,
     280,   281,   282,   283,   284,   285,   286,     0,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,   287,     0,     0,     0,     0,     0,
       0,     0,   763,    25,    26,    27,    28,    29,     0,   288,
     289,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    30,    31,    32,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      33,     0,   290,    35,    36,     0,   291,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   292,     0,     0,
     293,     0,     0,   294,     0,   295,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    37,     0,     0,     0,
      38,     0,     0,     0,     0,     0,     0,     0,     0,     7,
       0,   296,   203,   273,   297,   298,   299,   274,   275,   276,
     300,   301,   277,   278,   279,   280,   281,   282,   283,   284,
     285,   286,     0,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,   287,
       0,     0,     0,     0,     0,     0,     0,   765,    25,    26,
      27,    28,    29,     0,   288,   289,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    30,    31,
      32,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    33,     0,   290,    35,    36,
       0,   291,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   292,     0,     0,   293,     0,     0,   294,     0,
     295,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    37,     0,     0,     0,    38,     0,     0,     0,     0,
       0,     0,     0,     0,     7,     0,   296,   203,   273,   297,
     298,   299,   274,   275,   276,   300,   301,   277,   278,   279,
     280,   281,   282,   283,   284,   285,   286,     0,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,   287,     0,     0,     0,     0,     0,
       0,     0,   767,    25,    26,    27,    28,    29,     0,   288,
     289,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    30,    31,    32,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      33,     0,   290,    35,    36,     0,   291,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   292,     0,     0,
     293,     0,     0,   294,     0,   295,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    37,     0,     0,     0,
      38,     0,     0,     0,     0,     0,     0,     0,     0,     7,
       0,   296,   203,   273,   297,   298,   299,   274,   275,   276,
     300,   301,   277,   278,   279,   280,   281,   282,   283,   284,
     285,   286,     0,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,   287,
       0,     0,     0,     0,     0,     0,     0,   769,    25,    26,
      27,    28,    29,     0,   288,   289,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    30,    31,
      32,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    33,     0,   290,    35,    36,
       0,   291,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   292,     0,     0,   293,     0,     0,   294,     0,
     295,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    37,     0,     0,     0,    38,     0,     0,     0,     0,
       0,     0,     0,     0,     7,     0,   296,   203,   273,   297,
     298,   299,   274,   275,   276,   300,   301,   277,   278,   279,
     280,   281,   282,   283,   284,   285,   286,     0,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,   287,     0,     0,     0,     0,     0,
       0,     0,   771,    25,    26,    27,    28,    29,     0,   288,
     289,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    30,    31,    32,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      33,     0,   290,    35,    36,     0,   291,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   292,     0,     0,
     293,     0,     0,   294,     0,   295,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    37,     0,     0,     0,
      38,     0,     0,     0,     0,     0,     0,     0,     0,     7,
       0,   296,   203,   273,   297,   298,   299,   274,   275,   276,
     300,   301,   277,   278,   279,   280,   281,   282,   283,   284,
     285,   286,     0,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,   287,
       0,     0,     0,     0,     0,     0,     0,   773,    25,    26,
      27,    28,    29,     0,   288,   289,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    30,    31,
      32,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    33,     0,   290,    35,    36,
       0,   291,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   292,     0,     0,   293,     0,     0,   294,     0,
     295,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    37,     0,     0,     0,    38,     0,     0,     0,     0,
       0,     0,     0,     0,     7,     0,   296,   203,   273,   297,
     298,   299,   274,   275,   276,   300,   301,   277,   278,   279,
     280,   281,   282,   283,   284,   285,   286,     0,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,   287,     0,     0,     0,     0,     0,
       0,     0,   775,    25,    26,    27,    28,    29,     0,   288,
     289,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    30,    31,    32,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      33,     0,   290,    35,    36,     0,   291,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   292,     0,     0,
     293,     0,     0,   294,     0,   295,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    37,     0,     0,     0,
      38,     0,     0,     0,     0,     0,     0,     0,     0,     7,
       0,   296,   203,   273,   297,   298,   299,   274,   275,   276,
     300,   301,   277,   278,   279,   280,   281,   282,   283,   284,
     285,   286,     0,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,   287,
       0,     0,     0,     0,     0,     0,     0,   777,    25,    26,
      27,    28,    29,     0,   288,   289,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    30,    31,
      32,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    33,     0,   290,    35,    36,
       0,   291,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   292,     0,     0,   293,     0,     0,   294,     0,
     295,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    37,     0,     0,     0,    38,     0,     0,     0,     0,
       0,     0,     0,     0,     7,     0,   296,   203,   273,   297,
     298,   299,   274,   275,   276,   300,   301,   277,   278,   279,
     280,   281,   282,   283,   284,   285,   286,     0,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,   287,     0,     0,     0,     0,     0,
       0,     0,   779,    25,    26,    27,    28,    29,     0,   288,
     289,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    30,    31,    32,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      33,     0,   290,    35,    36,     0,   291,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   292,     0,     0,
     293,     0,     0,   294,     0,   295,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    37,     0,     0,     0,
      38,     0,     0,     0,     0,     0,     0,     0,     0,     7,
       0,   296,   203,   273,   297,   298,   299,   274,   275,   276,
     300,   301,   277,   278,   279,   280,   281,   282,   283,   284,
     285,   286,     0,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,   287,
       0,     0,     0,     0,     0,     0,     0,     0,    25,    26,
      27,    28,    29,     0,   288,   289,     0,     0,   819,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    30,    31,
      32,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    33,     0,   290,    35,    36,
       0,   291,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   292,     0,     0,   293,     0,     0,   294,     0,
     295,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    37,     0,     0,     0,    38,     0,     0,     0,     0,
       0,     0,     0,     0,     7,     0,   296,   203,   273,   297,
     298,   299,   274,   275,   276,   300,   301,   277,   278,   279,
     280,   281,   282,   283,   284,   285,   286,     0,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,   287,     0,     0,     0,     0,     0,
       0,     0,   956,    25,    26,    27,    28,    29,     0,   288,
     289,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    30,    31,    32,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      33,     0,   290,    35,    36,     0,   291,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   292,     0,     0,
     293,     0,     0,   294,     0,   295,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    37,     0,     0,     0,
      38,     0,     0,     0,     0,     0,     0,     0,     0,     7,
       0,   296,   203,   273,   297,   298,   299,   274,   275,   276,
     300,   301,   277,   278,   279,   280,   281,   282,   283,   284,
     285,   286,     0,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,   287,
       0,     0,     0,     0,     0,     0,     0,   964,    25,    26,
      27,    28,    29,     0,   288,   289,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    30,    31,
      32,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    33,     0,   290,    35,    36,
       0,   291,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   292,     0,     0,   293,     0,     0,   294,     0,
     295,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    37,     0,     0,     0,    38,     0,     0,     0,     0,
       0,     0,     0,     0,     7,     0,   296,   203,   273,   297,
     298,   299,   274,   275,   276,   300,   301,   277,   278,   279,
     280,   281,   282,   283,   284,   285,   286,     0,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,   287,     0,     0,     0,     0,     0,
       0,     0,     0,    25,    26,    27,    28,    29,     0,   288,
     289,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    30,    31,    32,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      33,     0,   290,    35,    36,     0,   291,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   292,     0,     0,
     293,     0,     0,   294,     0,   295,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    37,     0,     0,     0,
      38,     0,     0,     0,     0,     0,     0,     0,     0,     7,
       0,   296,   203,   273,   297,   298,   299,   274,   275,   276,
     300,   301,   277,   278,   279,   280,   281,   282,   283,   284,
     285,   286,     0,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,   287,
       0,     0,     0,     0,     0,     0,     0,   775,    25,    26,
      27,    28,    29,     0,   288,   289,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    30,    31,
      32,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    33,     0,   290,    35,    36,
       0,   291,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   292,     0,     0,   293,     0,     0,   294,     0,
     295,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    37,     0,     0,     0,    38,     0,     0,     0,     0,
       0,     0,     0,     0,     7,     0,     0,   203,   273,   297,
     298,     0,   274,   275,   276,   300,   301,   277,   278,   279,
     280,   281,   282,   283,   284,   285,   286,     0,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,   287,     0,     0,     0,     0,     0,
       0,   952,     0,    25,    26,    27,    28,    29,     0,   288,
     289,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    30,    31,    32,     0,     0,     0,     0,
       0,     0,     0,     0,     7,     0,     0,   203,     0,     0,
      33,     0,   290,    35,    36,     0,   291,   277,   278,   279,
     280,   281,   282,   283,   284,   285,   286,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   292,     7,     0,
     293,     0,     0,   294,     0,   295,     0,     0,     0,     0,
       0,   953,     0,     0,     0,     0,    37,     0,     0,     0,
      38,     0,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    23,   320,     0,
     300,   301,     0,     0,     0,     0,    24,    25,    26,    27,
      28,    29,     0,    35,    36,     0,   163,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     7,    30,    31,    32,
     330,   331,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    33,    34,     0,    35,    36,     0,
       8,     9,    10,    11,    12,    13,    14,    15,    16,    17,
      18,    19,    20,    21,    22,    23,   320,     0,     0,     0,
       0,     0,     0,     0,    24,    25,    26,    27,    28,    29,
       0,     0,     0,     0,   163,     0,     0,     0,     0,     0,
      37,     0,     0,     0,    38,    30,    31,    32,     0,    39,
       0,     0,   321,     0,     0,   322,     0,     0,     0,     0,
     168,  1063,    33,    34,     0,    35,    36,     0,     0,     0,
      25,    26,    27,     0,     0,  1064,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     680,     0,     0,     0,     0,     7,     0,     0,    37,   681,
     682,   683,    38,   684,     0,     0,     0,    39,     0,     0,
     555,     0,     0,   556,     0,     0,     0,     0,   168,     8,
       9,    10,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,   320,     0,     0,  1065,     0,
       0,     0,     0,    24,    25,    26,    27,    28,    29,     0,
       0,     0,     0,   163,     0,   685,     0,     0,   686,     0,
       0,     0,     0,     7,    30,    31,    32,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    33,    34,     0,    35,    36,     0,     8,     9,    10,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    23,     0,     0,     0,     0,     0,     0,     0,
       0,    24,    25,    26,    27,    28,    29,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    37,     0,     0,
       0,    38,    30,    31,    32,     0,    39,     0,     0,   576,
       0,     0,   577,     0,     0,     0,     0,   168,     0,    33,
      34,     0,    35,    36,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    -2,    64,    37,  -303,    65,     0,    38,
       0,    66,    67,    68,    39,     0,     0,   451,     0,     0,
     452,     0,     0,     0,     0,   168,     0,     0,     0,    69,
    -303,  -303,  -303,  -303,  -303,  -303,  -303,  -303,  -303,  -303,
    -303,  -303,  -303,  -303,  -303,  -303,     0,     0,     0,    70,
      71,     0,     0,     0,     0,  -303,  -303,  -303,  -303,  -303,
       0,     0,     0,    72,     0,     0,     0,     0,    73,    74,
      75,    76,    77,    78,    79,  -303,  -303,  -303,     0,     0,
       0,     0,    80,    81,    82,     0,    83,    84,    85,    86,
      87,    88,  -303,  -303,     0,  -303,  -303,     0,     0,    89,
      90,    91,    92,    93,    94,    95,    96,    97,    98,    99,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   100,    64,     0,  -303,    65,     0,
       0,     0,    66,    67,    68,     0,   101,     0,  -303,     0,
       0,   102,  -303,     0,     0,     0,     0,   103,   104,     0,
      69,  -303,  -303,  -303,  -303,  -303,  -303,  -303,  -303,  -303,
    -303,  -303,  -303,  -303,  -303,  -303,  -303,     0,     0,     0,
      70,    71,     0,   876,     0,     0,  -303,  -303,  -303,  -303,
    -303,     0,     0,     0,    72,     0,     0,     0,     0,    73,
      74,    75,    76,    77,    78,    79,  -303,  -303,  -303,     0,
       0,     0,     0,    80,    81,    82,     0,    83,    84,    85,
      86,    87,    88,  -303,  -303,     0,  -303,  -303,     0,     0,
      89,    90,    91,    92,    93,    94,    95,    96,    97,    98,
      99,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   100,    64,     0,  -303,    65,
       0,     0,     0,    66,    67,    68,     0,   101,     0,  -303,
       0,     0,   102,  -303,     0,     0,     0,     0,   103,   104,
       0,    69,  -303,  -303,  -303,  -303,  -303,  -303,  -303,  -303,
    -303,  -303,  -303,  -303,  -303,  -303,  -303,  -303,     0,     0,
       0,    70,    71,     0,  1014,     0,     0,  -303,  -303,  -303,
    -303,  -303,     0,     0,     0,    72,     0,     0,     0,     0,
      73,    74,    75,    76,    77,    78,    79,  -303,  -303,  -303,
       0,     0,     0,     0,    80,    81,    82,     0,    83,    84,
      85,    86,    87,    88,  -303,  -303,     0,  -303,  -303,     0,
       0,    89,    90,    91,    92,    93,    94,    95,    96,    97,
      98,    99,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   100,    64,     0,  -303,
      65,     0,     0,     0,    66,    67,    68,     0,   101,     0,
    -303,     0,     0,   102,  -303,     0,     0,     0,     0,   103,
     104,     0,    69,  -303,  -303,  -303,  -303,  -303,  -303,  -303,
    -303,  -303,  -303,  -303,  -303,  -303,  -303,  -303,  -303,     0,
       0,     0,    70,    71,     0,  1025,     0,     0,  -303,  -303,
    -303,  -303,  -303,     0,     0,     0,    72,     0,     0,     0,
       0,    73,    74,    75,    76,    77,    78,    79,  -303,  -303,
    -303,     0,     0,     0,     0,    80,    81,    82,     0,    83,
      84,    85,    86,    87,    88,  -303,  -303,     0,  -303,  -303,
       0,     0,    89,    90,    91,    92,    93,    94,    95,    96,
      97,    98,    99,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   100,    64,     0,
    -303,    65,     0,     0,     0,    66,    67,    68,     0,   101,
       0,  -303,     0,     0,   102,  -303,     0,     0,     0,     0,
     103,   104,     0,    69,  -303,  -303,  -303,  -303,  -303,  -303,
    -303,  -303,  -303,  -303,  -303,  -303,  -303,  -303,  -303,  -303,
       0,     0,     0,    70,    71,     0,     0,     0,     0,  -303,
    -303,  -303,  -303,  -303,     0,     0,     0,    72,     0,     0,
       0,  1200,    73,    74,    75,    76,    77,    78,    79,  -303,
    -303,  -303,     0,     0,     0,     0,    80,    81,    82,     0,
      83,    84,    85,    86,    87,    88,  -303,  -303,     0,  -303,
    -303,     0,     0,    89,    90,    91,    92,    93,    94,    95,
      96,    97,    98,    99,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     6,   100,     7,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     101,     0,  -303,     0,     0,   102,  -303,     0,     0,     0,
       0,   103,   104,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,     0,
       0,     0,     0,     0,     0,     0,     0,    24,    25,    26,
      27,    28,    29,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    59,     0,     7,    30,    31,
      32,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    33,    34,     0,    35,    36,
       0,     8,     9,    10,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,    23,     0,     0,     0,
       0,     0,     0,     0,     0,    24,    25,    26,    27,    28,
      29,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    37,     0,     0,     0,    38,    30,    31,    32,     0,
      39,     7,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    33,    34,     0,    35,    36,     0,     0,
       0,     0,     0,     0,     0,     8,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      23,     0,     0,     0,     0,     0,     0,     0,     0,    24,
      25,    26,    27,    28,    29,     0,     0,     0,     0,    37,
       0,     0,     0,    38,     0,     0,     0,     0,    39,     7,
      30,    31,    32,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   411,     0,     0,     0,     0,    33,    34,     0,
      35,    36,     0,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,     0,
       0,     0,     0,     0,     0,     0,     0,    24,    25,    26,
      27,    28,    29,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    37,     0,     0,     0,    38,    30,    31,
      32,     0,    39,   619,     7,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    33,    34,     0,    35,    36,
       0,     0,     0,     0,     0,     0,     0,     0,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,     0,     0,     0,     0,     0,     0,
       0,     0,    24,    25,    26,    27,    28,    29,     0,     0,
       0,    37,     0,     0,     0,    38,     0,     0,     0,     0,
      39,     0,     7,    30,    31,    32,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      33,    34,     0,    35,    36,     0,     8,     9,    10,    11,
      12,    13,    14,    15,    16,    17,    18,    19,    20,    21,
      22,    23,     0,     0,     0,     0,     0,     0,     0,     0,
      24,    25,    26,    27,    28,    29,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    37,     0,     0,   444,
      38,    30,    31,    32,     0,    39,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    33,    34,
      65,    35,    36,     0,    66,    67,    68,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    69,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  1084,    71,    37,  -241,     0,     0,    38,     0,
       0,     0,     0,    39,     0,     0,     0,     0,     0,     0,
       0,    73,    74,    75,  1085,    77,    78,    79,     0,     0,
       0,  1086,  1087,  1088,     0,    80,    81,    82,     0,    83,
      84,    85,    86,    87,    88,     0,     0,     0,     0,     0,
       0,     0,    89,     0,     0,     0,    93,    94,    95,    96,
      97,    98,    99,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   208,   100,     7,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   101,
       0,     0,     0,     0,   102,     0,     0,     0,     0,     0,
    1241,     0,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    23,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    25,    26,    27,
      28,    29,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     7,    30,    31,    32,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    33,     0,     0,    35,    36,     0,
       8,     9,    10,    11,    12,    13,    14,    15,    16,    17,
      18,    19,    20,    21,    22,    23,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    25,    26,    27,    28,    29,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      37,     0,     0,     0,    38,    30,    31,    32,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    33,    34,     0,    35,    36,     7,     0,     0,
     203,   273,     0,     0,     0,   274,   275,   276,     0,   570,
     277,   278,   279,   280,   281,   282,   283,   284,   285,   286,
       0,     8,     9,    10,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,    23,   490,    37,     0,
       0,     0,    38,  1246,     0,   491,    25,    26,    27,    28,
      29,     0,   288,   289,     0,     0,     0,     0,   513,   514,
     515,   516,   517,     0,     0,     0,    30,    31,    32,   518,
     519,     0,   520,   521,   522,   523,   524,     0,   525,   526,
       0,     0,     0,    33,     0,   290,    35,    36,     0,     0,
       0,     0,     0,   527,   528,   529,   530,   531,   532,   533,
     534,   535,   536,   537,   538,     0,     0,     0,     0,     0,
     292,     7,     0,   293,     0,     0,     0,     0,   295,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    37,
       0,     0,     0,    38,     0,     8,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      23,     0,     0,     0,     0,     0,     0,     0,     0,    24,
      25,    26,    27,    28,    29,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     7,
      30,    31,    32,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    33,    34,     0,
      35,    36,     0,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    25,    26,
      27,    28,    29,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    37,     0,     0,     0,    38,    30,    31,
      32,     7,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    33,   181,     0,    35,    36,
       0,     0,     0,     0,     0,     8,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      23,   238,     0,     0,     0,     0,     0,     0,     0,     0,
      25,    26,    27,    28,    29,     0,     0,     0,     0,     0,
       0,    37,     0,     0,     0,    38,     0,     0,     0,     7,
      30,    31,    32,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    33,     0,     0,
      35,    36,     0,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    25,    26,
      27,    28,    29,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    37,     0,     0,     0,    38,    30,    31,
      32,     7,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    33,    34,     0,    35,    36,
       0,     0,     0,     0,     0,     8,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      23,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      25,    26,    27,    28,    29,     0,     0,     0,     0,     0,
       0,    37,     0,     0,     0,    38,     0,     0,     0,     7,
      30,    31,    32,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    33,     0,     0,
      35,    36,     0,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    28,    29,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    37,     0,     0,     0,    38,    30,    31,
      32,    65,     0,     0,     0,    66,    67,    68,     0,     0,
       0,     0,     0,     0,     0,    33,     0,     0,    35,    36,
       0,     0,     0,    69,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  1084,    71,     0,  -244,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    37,    73,    74,    75,    38,    77,    78,    79,     0,
       0,     0,  1086,  1087,  1088,     0,    80,    81,    82,     0,
      83,    84,    85,    86,    87,    88,    65,     0,     0,     0,
      66,    67,    68,    89,     0,     0,     0,    93,    94,    95,
      96,    97,    98,    99,     0,     0,     0,     0,    69,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   100,     0,
       0,     0,     0,     0,     0,     0,     0,     0,  1084,    71,
     101,  -242,     0,     0,     0,   102,     0,     0,     0,     0,
       0,   824,     0,     0,     0,     0,     0,    73,    74,    75,
       0,    77,    78,    79,     0,     0,     0,  1086,  1087,  1088,
       0,    80,    81,    82,     0,    83,    84,    85,    86,    87,
      88,     0,     0,     0,     0,     0,     0,     0,    89,     0,
       0,     0,    93,    94,    95,    96,    97,    98,    99,   826,
     513,   514,   515,   516,   517,     0,     0,     0,     0,     0,
       0,   518,   519,   100,   520,   521,   522,   523,   524,     0,
     525,   526,     0,     0,     0,   101,     0,     0,     0,     0,
     102,     0,     0,     0,     0,   527,   528,   529,   530,   531,
     532,   533,   534,   535,   536,   537,   538,  1001,   513,   514,
     515,   516,   517,     0,     0,     0,     0,     0,     0,   518,
     519,     0,   520,   521,   522,   523,   524,     0,   525,   526,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   527,   528,   529,   530,   531,   532,   533,
     534,   535,   536,   537,   538,     0,   513,   514,   515,   516,
     517,     0,     0,     0,     0,     0,     0,   518,   519,     0,
     520,   521,   522,   523,   524,   970,   525,   526,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   527,   528,   529,   530,   531,   532,   533,   534,   535,
     536,   537,   538,     0,     0,     0,     0,     0,   513,   514,
     515,   516,   517,     0,     0,     0,     0,     0,     0,   518,
     519,     0,   520,   521,   522,   523,   524,     0,   525,   526,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   527,   528,   529,   530,   531,   532,   533,
     534,   535,   536,   537,   538
};

static const yytype_int16 yycheck[] =
{
       1,     2,    43,    32,   144,   240,    47,    89,    43,    43,
       1,     2,    47,    47,   162,     5,   248,   144,   144,    95,
       5,   202,    45,   156,   642,   402,   207,   687,   658,  1051,
     422,    38,   624,    34,     5,   471,   217,    73,    39,     5,
     235,   684,   624,   272,     5,   605,     5,    48,     5,   562,
       5,   633,     5,   681,  1017,   250,   871,   633,   870,    95,
      96,    62,  1089,   244,   351,     5,   429,  1283,   155,    48,
       5,  1215,   253,   155,     5,    45,     6,     5,     5,    43,
     367,     3,  1339,  1209,     5,     5,    46,    45,    48,     5,
       5,     5,    57,    51,     3,    43,    46,  1435,     3,     5,
       3,     0,    90,    52,    53,    54,   341,     1,   144,     5,
      57,    43,   194,   195,     0,   675,     5,  1455,    44,    51,
     161,   107,     6,     3,   122,   150,   161,   161,   164,    61,
     155,  1175,     3,   131,  1178,     3,    65,    44,   172,   160,
    1397,    43,   107,   144,   178,    48,    48,    46,   136,    43,
     108,   130,  1368,   382,    46,   156,    48,   107,   165,   160,
     107,    73,    45,    43,    90,   156,  1382,   168,    50,   210,
     130,    51,    31,    32,   144,   145,   258,    57,    90,    63,
     181,    61,   183,    92,    93,   107,   209,    92,    93,    92,
      93,   121,   193,     3,  1338,    57,  1322,   161,   147,   240,
    1222,   150,   150,     1,     2,   240,   155,   155,    90,  1425,
     136,     3,    92,    93,  1241,   117,   145,   218,   219,    43,
    1436,    92,    93,    43,    92,    93,  1352,     6,     3,   136,
     135,   623,   135,  1449,   139,   144,   139,   238,   130,   262,
     120,    39,   147,    51,     3,   150,   247,   248,   130,    57,
     155,    43,   288,   645,   402,   135,   899,   248,   120,   139,
      51,   144,   145,   270,    62,    51,   307,   147,   139,    61,
     150,   139,   307,   307,    50,   155,    43,   937,    57,   159,
     321,   322,    92,    93,   647,   326,  1412,   930,   295,  1252,
     202,   378,    55,   117,   206,   207,   378,  1423,    89,   320,
      92,    93,   679,   215,   216,   217,   341,   166,   167,     3,
      73,  1437,   825,   600,    89,     3,    26,    92,    93,   320,
     232,   162,   343,   235,     4,   359,    62,   147,   138,   139,
     150,     0,   244,    92,    93,   155,    46,    47,   250,   421,
       3,   253,   343,   135,    90,     3,    90,   139,     3,   261,
    1372,  1314,  1167,  1165,   130,    43,   357,   269,   156,   360,
     135,   437,   160,    51,   139,   366,   400,   159,    48,    79,
      52,    53,    54,   374,   381,   508,   377,   899,     4,   138,
     139,   135,   418,   384,   420,    43,   615,   823,    43,     3,
     136,     6,   136,   429,    52,    53,    54,    43,    92,    93,
      90,   437,    48,    61,    92,    93,    26,   642,   930,    44,
     451,   452,   453,  1056,  1057,   449,    57,  1293,    71,     3,
     218,   219,    48,  1015,  1446,   985,   658,    47,   660,    92,
      93,    46,  1060,  1015,    92,    93,  1018,    92,    93,  1015,
     238,    94,  1018,    46,   138,   626,    99,   135,    43,   247,
     248,   139,   633,     3,    95,    50,     4,     6,     6,    79,
     655,   462,   321,   322,  1340,   147,  1342,   468,   150,   137,
     471,   159,     6,   474,   475,    78,   483,   135,    92,    93,
     135,   139,   218,   219,   139,    45,    46,    90,    72,   147,
      74,    76,   150,    43,   162,   496,     4,   155,     6,    48,
      48,   159,   238,  1016,   159,   364,   365,   508,    92,    93,
     902,   247,   147,    97,    48,   150,    46,   508,    48,  1032,
     155,   135,   320,    43,   565,   139,    43,   568,    43,   114,
      43,   679,     4,   147,     6,   130,   150,    50,    46,   107,
      48,   155,    92,    93,    61,   343,    61,   568,    78,   202,
    1422,   135,   586,   206,   207,   139,    52,    53,    54,   357,
     561,   562,   360,   137,   217,   566,  1002,   568,   136,   137,
     604,   430,    92,    93,   575,  1203,  1204,   107,    44,    45,
    1452,   582,   235,  1143,   585,   135,   384,    45,   162,   139,
     137,   244,   245,    43,   162,    91,   249,   250,    48,    57,
     253,   642,    43,     3,   605,    46,     4,   642,     6,   159,
       3,   647,     3,   266,    46,   162,    48,   130,   619,    43,
     621,   357,   663,   664,   360,  1253,   134,   628,   147,     0,
     147,   150,   147,   150,   635,   150,   155,    61,   155,    46,
     155,    48,   140,   664,   635,     6,    78,  1277,   384,   650,
     108,   147,    43,   643,   150,   656,   646,   658,   643,   660,
      51,    93,   120,   664,   462,   656,    46,   658,    48,   660,
      61,   694,   643,     3,   675,    43,   474,   643,    78,    44,
      45,    74,   643,    46,   643,    48,   643,  1064,   643,    43,
     643,    43,    92,    93,    57,    43,   555,   556,   496,    92,
      93,    92,    93,   643,   705,   564,   565,    61,   643,     3,
     508,    43,   643,    43,   626,   643,   643,   576,   577,    57,
      43,   633,   643,   643,    43,   726,   462,   643,   643,   643,
      57,    61,    52,    53,    54,   135,  1396,   643,   474,   139,
      78,   653,   135,   655,   135,    43,   139,   643,   139,    43,
     107,    78,  1370,    46,   643,    48,   147,    51,    43,   150,
     496,    43,    92,    93,   155,    43,    86,    61,   159,    43,
      52,    53,    54,    51,   109,   110,   817,   575,    43,    61,
     118,   929,   120,    61,   582,   806,     3,   585,     1,   790,
     938,   118,   651,   120,    43,   829,   817,   798,    92,    93,
       6,     7,   803,    92,    93,   135,    43,    13,   809,   139,
      43,   812,    61,   814,    14,    15,   817,   147,    43,   731,
     150,   619,   823,   621,   825,   155,    43,    43,    61,   159,
     628,   136,    45,    46,    51,    48,    61,   635,  1019,   575,
      90,   135,    44,   879,    61,   139,   582,     6,     7,   585,
      86,    87,   650,   147,    13,    61,   150,    51,   656,   162,
     658,   155,   660,    55,    56,   855,   907,   140,   150,    43,
     855,     3,   873,   155,    46,    92,    93,    43,    44,    48,
     881,    73,   903,   619,   855,   621,   907,    61,   878,   855,
     287,   288,   628,   878,   855,    61,   855,   933,   855,  1418,
     855,  1041,   855,   904,  1037,     6,   907,   878,     3,  1428,
    1429,  1430,   878,   914,   650,   855,  1064,   878,   135,   878,
     855,   878,   139,   878,   855,   878,  1445,   855,   855,   788,
      25,    48,    45,     3,   855,   855,   937,   960,   878,   855,
     855,   855,   159,   878,     3,   136,    90,   878,    43,   855,
     878,   878,    43,  1029,   813,    43,    43,   878,   878,   855,
      92,    93,   878,   878,   878,    43,   855,   879,    43,   622,
      61,   624,   878,   626,    61,   108,    45,     3,   999,   632,
     633,  1121,   878,   984,   985,    50,    44,    57,     4,   878,
       6,    44,   993,  1029,  1121,  1121,   997,    92,    93,    61,
      95,  1002,   655,   135,   657,    43,   136,   139,    43,    44,
       0,    45,   665,    44,    57,  1016,    44,    43,    45,    55,
      56,  1022,    92,    93,    44,    51,    61,  1048,    57,  1065,
      46,  1032,    48,    92,    93,    61,  1037,    73,    74,  1040,
     135,    57,    45,    45,   139,  1277,  1037,    44,    44,    44,
     120,    51,  1081,    46,  1044,  1045,    52,    53,    54,  1199,
    1045,    46,  1063,    44,  1441,   135,    92,    93,    44,   139,
      44,    44,  1199,  1044,  1045,  1223,   135,    44,  1044,  1045,
     139,    45,   107,   881,  1045,  1121,  1045,  1044,  1045,  1125,
    1045,    82,  1045,   108,     1,     2,   141,   142,   143,   136,
      91,    92,    93,  1062,    44,  1045,   136,  1019,    46,   135,
    1045,    48,     3,   139,  1045,    51,   914,  1045,  1045,     3,
    1121,  1033,  1034,  1035,  1045,  1045,    78,   107,  1162,  1045,
    1045,  1045,    39,   159,    41,  1370,    43,    43,    45,  1045,
      47,    44,  1143,    48,   122,   881,     3,     3,    55,  1045,
    1184,     3,    43,     3,   136,    62,  1045,     3,     3,    43,
      51,    45,     3,  1199,   136,  1247,    73,    51,    44,    44,
      61,    44,    51,    57,    46,    43,    46,    61,   914,    52,
      53,    54,    89,    90,    52,    53,    54,    48,    95,    96,
      52,    53,    54,    61,    43,    57,    44,    48,  1199,    46,
      43,    92,    93,    52,    53,    54,    46,    49,    92,    93,
    1246,   471,    61,    95,   121,   475,    44,    43,   871,     3,
      82,    92,     6,    44,   108,    80,    93,   880,    44,    91,
      92,    93,     3,    95,    78,    95,   120,   144,    43,  1037,
    1274,    43,  1040,    44,   135,    52,    53,    54,   139,   156,
      44,   135,    91,   160,   161,   139,  1215,   164,   136,   166,
     167,    44,   169,   147,  1265,  1063,   150,   136,   159,   176,
     177,   155,    43,    51,    44,   159,  1277,  1278,    44,   147,
      51,    57,   150,    44,  1313,   147,  1277,   155,   150,    57,
      61,    45,  1328,  1441,    75,    76,    77,    46,   147,    44,
      44,   150,   209,   210,  1040,  1217,   155,  1308,    92,    93,
     107,   218,   219,    49,   221,   222,   223,    43,  1319,   108,
     107,    92,    93,    96,  1183,   109,   110,  1063,    43,  1370,
    1289,   238,   162,   240,  1293,  1370,    46,    52,    53,    54,
     247,   248,     3,   250,   251,   252,    61,    46,   255,   256,
     146,   258,   147,   260,   261,   262,   263,   264,    45,  1360,
      43,    44,  1015,  1364,   135,  1018,  1019,    48,   139,    52,
      53,    54,     3,  1232,     3,    44,  1288,    44,    61,  1338,
      44,  1340,    43,  1342,    44,    46,   293,  1388,   159,  1390,
    1391,  1392,    52,    53,    54,  1396,    44,    44,  1434,    44,
     307,    44,   136,  1404,    52,    53,    54,  1408,    44,    52,
      53,    54,  1413,   320,   321,   322,  1417,  1418,    44,   326,
      44,    44,    44,  1424,    44,    46,    44,  1428,  1429,  1430,
      46,    92,    93,    46,   341,   121,   343,   344,   345,    78,
      65,    46,    57,   350,  1445,   705,    48,   145,     3,    49,
     357,    43,    44,   360,    43,    44,   363,   364,   365,     3,
      52,    53,    54,    52,    53,    54,    78,   374,    78,    61,
      78,    44,    61,    44,   135,    44,    46,   384,   139,  1277,
    1278,    52,    53,    54,    49,    46,   147,    44,    43,   150,
      49,   108,   399,   107,   155,  1354,    51,    44,   159,    43,
     407,    46,    78,    43,    78,    46,    61,    47,    52,    53,
      54,   418,    78,   420,  1167,    78,   423,    61,    46,    46,
      57,  1319,   429,   430,   210,    43,    44,   434,    57,    45,
     437,    44,    57,  1186,    52,    53,    54,    92,    93,    52,
      53,    54,  1278,    61,   451,   452,   453,    46,    92,    93,
     457,   458,   459,    46,   240,   462,   463,   464,   465,    45,
      51,   468,  1360,    43,    49,    46,  1364,   474,    52,    53,
      54,    44,   108,   480,   260,    45,    43,   263,    44,    43,
     135,    49,    44,  1319,   139,    46,    52,    53,    54,   496,
       3,   135,  1390,  1391,  1392,   139,    46,    51,    82,    44,
      43,   508,    44,   147,   159,    46,   150,    91,    92,    93,
      44,   155,    44,   873,    43,   159,    44,    44,    47,  1417,
      46,   161,  1044,    48,  1360,  1125,   166,   167,  1364,  1044,
      43,  1044,  1420,  1111,  1044,  1044,   176,   177,    51,    52,
      53,    54,    43,    44,   904,   145,   660,   258,    61,    39,
     557,    52,    53,    54,  1390,  1391,  1392,   825,   565,  1037,
      61,   568,   797,   147,   571,   689,   150,   115,   575,   576,
     577,   578,   508,  1121,   122,   582,    53,   937,   585,    92,
      93,  1417,  1289,   131,    43,    44,  1288,   500,   595,  1056,
       3,  1057,   599,    52,    53,    54,   704,  1313,   605,   606,
     240,   608,    61,  1077,  1396,  1234,   613,   155,   156,   157,
    1253,  1347,   619,   880,   621,     3,    -1,    -1,    -1,    -1,
      -1,   628,   135,    -1,    -1,    -1,   139,    -1,   635,   636,
      43,   160,   161,    -1,   147,   642,    -1,   150,    51,    -1,
     647,    -1,   155,   650,   651,    -1,   159,    -1,     3,   656,
      -1,   658,    -1,   660,    45,    43,   663,   664,   665,   666,
     667,   668,  1022,    51,    -1,   672,   673,   307,   675,    57,
     677,   678,    -1,    61,    -1,     3,    -1,   684,    -1,    92,
      93,   321,   322,    -1,    -1,    -1,   326,   694,    43,    -1,
      -1,    -1,    -1,    -1,   480,    -1,    51,    52,    53,    54,
      -1,   341,    -1,    -1,    92,    93,    61,    -1,    -1,    -1,
      -1,   240,     3,    -1,    -1,    43,    -1,    -1,    -1,    -1,
      -1,   250,   135,    51,   364,   365,   139,    -1,    -1,    -1,
      -1,    -1,   120,    61,   374,    -1,    -1,    92,    93,    -1,
      -1,    -1,    -1,    -1,    -1,     3,   159,   135,     3,    -1,
      -1,   139,    43,    -1,    -1,    -1,    -1,    -1,    -1,   147,
      51,    -1,   150,   154,    92,    93,    -1,   155,    -1,    -1,
      61,   159,    -1,    -1,    -1,    -1,    -1,    -1,   307,    -1,
     135,    -1,   568,    -1,   139,    43,    -1,    -1,    43,    -1,
     430,   320,   147,    51,   434,   150,    51,   188,   805,   806,
     155,    92,    93,    -1,   159,    -1,   813,   135,    -1,    -1,
     817,   139,   341,    -1,   343,    -1,    -1,    -1,   209,   147,
       3,     4,   150,     6,   831,    -1,   833,   155,    -1,    -1,
     837,   159,   839,   840,    92,    93,    -1,    92,    93,    -1,
      -1,    -1,    -1,    -1,   135,   374,    -1,    -1,   139,    -1,
     636,     3,    -1,    -1,     6,    -1,   642,     3,    -1,    -1,
      43,    -1,    -1,    46,   871,    48,    -1,    -1,   159,    -1,
     399,   262,   879,    -1,   881,    -1,    -1,   135,   664,   665,
     135,   139,    -1,    -1,   139,    -1,    -1,    -1,    -1,    -1,
      -1,    43,   899,    -1,    -1,    -1,   903,    43,    -1,   906,
     907,   159,   909,    -1,   159,  1265,    -1,   914,    -1,    92,
      93,    -1,    -1,    -1,    -1,   555,   556,   557,    -1,    -1,
      -1,    -1,    -1,   930,   564,   565,   933,    -1,   457,    -1,
      -1,   571,   572,    -1,     3,    -1,   576,   577,   578,   468,
      92,    93,    -1,    -1,    -1,   474,    92,    93,  1308,    -1,
      -1,   134,   135,   960,    -1,    -1,   139,    -1,   487,    -1,
      -1,    -1,    -1,   354,   147,   605,    -1,   150,    -1,    -1,
      -1,    -1,   155,   613,    43,    -1,   159,   984,    -1,    -1,
      -1,    -1,    51,   135,   375,   376,    -1,   139,   379,   135,
      -1,    -1,   999,   139,    -1,   147,    -1,    -1,   150,    -1,
    1007,  1008,   642,   155,   150,    -1,    -1,   159,    -1,   155,
      -1,   651,    -1,   159,    -1,    -1,    -1,    -1,    -1,  1026,
     806,    -1,  1029,    92,    93,    -1,    -1,    -1,  1388,    -1,
    1037,   817,    -1,  1040,    -1,    -1,  1396,    -1,     3,   568,
      -1,  1048,    -1,    -1,  1404,    -1,    -1,    -1,  1408,  1056,
    1057,     3,    -1,    -1,    -1,    -1,  1063,    -1,  1065,    -1,
      -1,    -1,    -1,    -1,  1424,   115,   135,    -1,    -1,    -1,
     139,    -1,   122,    -1,  1081,    -1,   605,    -1,    43,    -1,
      -1,   131,     3,    -1,   613,   871,    51,    52,    53,    54,
     159,    43,    -1,    -1,    -1,    -1,    61,    -1,    -1,    51,
      52,    53,    54,   153,   154,   155,   156,   157,    -1,    -1,
      -1,    -1,     3,   642,  1121,    -1,    -1,   903,  1125,    -1,
      -1,   907,    43,    -1,    -1,    -1,    -1,    92,    93,    -1,
      51,    52,    53,    54,    -1,   664,  1143,    -1,    -1,  1146,
      92,    93,    -1,    -1,    -1,    -1,   675,    -1,   788,   678,
      -1,    -1,    43,    -1,    -1,    -1,    -1,     3,    -1,  1166,
      51,   801,    -1,    -1,     3,   805,    -1,    -1,    -1,   809,
     135,    92,    93,   813,   139,    -1,    -1,  1184,  1185,    -1,
    1187,    -1,   147,   135,   156,   150,    -1,   139,    -1,    -1,
     155,   163,  1199,    -1,   159,   147,    -1,    43,   150,    -1,
      -1,    92,    93,   155,    43,    -1,    -1,   159,    -1,    -1,
      -1,    57,   603,   999,   135,    61,    -1,  1224,   139,    -1,
      -1,  1228,   613,   614,    -1,    -1,   147,    -1,    -1,   150,
      -1,    -1,    -1,    -1,   155,    -1,    -1,    -1,   159,  1246,
    1026,    -1,  1249,    -1,   135,    -1,    92,    93,   139,    -1,
      -1,    -1,    -1,    92,    93,    -1,   147,    -1,    -1,   150,
      -1,    -1,  1048,    -1,   155,    -1,    -1,    -1,   159,    -1,
    1277,  1278,    -1,    -1,   120,    -1,    -1,   806,    -1,    -1,
     809,    -1,    -1,    -1,    -1,    -1,    -1,   678,   817,   135,
      -1,    -1,     3,   139,    -1,    -1,   135,    -1,   689,    -1,
     139,   147,    -1,    -1,   150,    -1,  1313,    -1,   837,   155,
      -1,   150,  1319,   159,    -1,   287,   155,    -1,    -1,    -1,
     159,  1328,   294,    -1,   296,   297,   298,   299,   300,   301,
      -1,    -1,    43,     3,    26,    -1,    -1,    -1,    -1,    -1,
    1347,    52,    53,    54,    -1,   985,    -1,    -1,   988,    -1,
      -1,    -1,  1359,  1360,    -1,    47,    -1,  1364,    -1,    -1,
      -1,    -1,    -1,  1370,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,  1378,     3,    43,   903,    -1,    46,     3,   907,    -1,
    1166,    92,    93,  1390,  1391,  1392,   358,    79,    80,    81,
     362,    -1,    84,    -1,    86,    87,    88,   166,   167,    -1,
      -1,    -1,   793,    -1,  1411,    -1,    -1,   176,   177,   800,
    1417,    -1,    43,  1420,    -1,   806,    -1,    43,    -1,    -1,
      51,  1061,    92,    93,   135,    51,    -1,  1434,   139,    -1,
      -1,    -1,    -1,    -1,    -1,    61,   147,    -1,    -1,   150,
      -1,    -1,  1228,    -1,   155,    -1,   837,    -1,   159,    -1,
      -1,    -1,    -1,    -1,    -1,   984,   985,    -1,    -1,   988,
      -1,    92,    93,  1249,    -1,   135,    92,    93,    -1,   139,
     999,    -1,    -1,    -1,    -1,    -1,    -1,   147,    -1,    -1,
     150,    -1,   251,   252,    -1,   155,    -1,   256,    -1,   159,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,     3,    -1,    -1,
      -1,    -1,    -1,  1143,   135,    -1,    -1,    -1,   139,   135,
     482,    -1,   903,   139,    -1,    -1,    -1,    -1,    -1,  1048,
      -1,   147,    -1,    -1,   150,    -1,    -1,    -1,   159,   155,
      -1,     3,  1061,   159,    -1,    -1,   508,    43,    -1,    -1,
      -1,   513,   514,   515,   516,   517,    -1,   519,   520,   521,
     522,   523,   524,   525,   526,   527,   528,   529,   530,   531,
     532,   533,   534,   535,   536,   537,   538,    -1,    -1,   960,
       3,    43,    -1,  1359,  1214,   344,     3,    -1,    -1,    51,
     971,   350,    -1,    -1,  1370,   976,    92,    93,   979,    61,
      -1,    -1,  1378,    -1,   363,   364,   365,   988,    -1,    -1,
      -1,   992,    -1,    -1,   995,   374,    -1,    -1,   999,    -1,
      43,   583,    -1,    -1,  1143,    -1,    43,  1146,    -1,  1148,
      92,    93,    -1,    -1,    -1,  1411,    -1,    -1,    -1,   135,
      -1,    -1,   115,   139,  1420,    -1,    -1,    -1,    -1,   122,
      -1,   147,    -1,    -1,   150,     3,   129,    -1,   131,   155,
      -1,    -1,     3,   159,    -1,    -1,    -1,  1048,    -1,    92,
      93,   430,    -1,   135,    -1,    92,    93,   139,   151,   152,
     153,   154,   155,   156,   157,   147,    -1,    -1,   150,    -1,
      -1,    -1,    -1,   155,    -1,    43,    -1,   159,    -1,   458,
     459,    -1,    43,    -1,   463,   464,   465,    -1,    -1,   468,
      -1,    -1,   135,    -1,    -1,    -1,   139,    -1,   135,    -1,
      61,    -1,   139,    -1,   147,    -1,    -1,   150,    -1,    -1,
     147,    -1,   155,   150,    -1,    -1,   159,    -1,   155,   115,
    1370,    -1,   159,    -1,    92,    93,   122,    -1,    -1,    -1,
      -1,    92,    93,    -1,    -1,   131,    -1,    -1,   720,   721,
     722,   723,   724,   725,   726,  1146,   728,  1148,   730,    -1,
    1151,    -1,    -1,  1154,    -1,   151,   152,   153,   154,   155,
     156,   157,    -1,    52,    53,    54,    -1,   135,    -1,    -1,
       3,   139,    -1,     6,   135,    -1,    -1,  1316,   139,   147,
    1319,    -1,   150,    -1,    -1,    -1,   147,   155,    -1,   150,
      -1,   159,    -1,    82,   155,    -1,    -1,   576,   577,   578,
      -1,    -1,    91,    92,    93,    -1,    95,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,     3,    -1,   595,    -1,    -1,    -1,
     599,    -1,    -1,    -1,    -1,    -1,   605,   606,    -1,   608,
      -1,  1370,    -1,    -1,   613,    -1,    -1,    -1,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    42,    -1,    -1,    44,    45,   147,    92,
      93,   150,    -1,    52,    53,    54,    55,    56,    -1,    -1,
      -1,    -1,   651,    -1,    -1,    -1,   109,   110,    -1,    -1,
      -1,    -1,    -1,    72,    73,    74,    -1,   666,   667,   668,
      -1,    -1,    -1,   672,   673,    -1,   675,    -1,   677,   678,
      89,    90,   135,    92,    93,    -1,   139,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   147,    44,    -1,   150,    -1,    -1,
     108,    -1,   155,   111,   112,   113,   114,   115,    -1,    -1,
      -1,    -1,    -1,   915,   122,   123,    -1,   125,   126,   127,
     128,   129,    -1,   131,   132,    -1,   135,    -1,    -1,    -1,
     139,   140,    -1,    -1,    -1,    -1,    -1,   939,   146,   147,
     148,   149,   150,   151,   152,   153,   154,   155,   156,   157,
     159,    -1,    -1,    -1,    -1,    -1,   958,   959,    -1,   961,
      -1,    -1,   111,   112,   113,   114,   115,    -1,   970,    -1,
      -1,   973,    -1,   122,   123,     6,   125,   126,   127,   128,
     129,    -1,   131,   132,    -1,    16,    17,    18,    19,    20,
      21,    22,    23,    24,    25,    -1,    -1,   146,   147,   148,
     149,   150,   151,   152,   153,   154,   155,   156,   157,    -1,
      -1,    -1,    -1,    -1,   813,    27,    28,    29,    30,    31,
      32,    33,    34,    -1,    36,    -1,    38,    39,    40,    41,
      42,    -1,   831,    -1,   833,  1037,    -1,    -1,   837,    -1,
     839,   840,    -1,    -1,    -1,    -1,     1,    -1,     3,    -1,
      -1,     6,     7,    -1,    -1,    -1,    11,    12,    13,    -1,
      -1,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    -1,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    -1,
      -1,    26,    -1,    -1,    -1,    -1,    -1,    52,    53,    54,
      55,    56,    -1,    58,    59,    -1,    61,   906,    -1,    -1,
     909,    -1,    47,    -1,    -1,    -1,    -1,    72,    73,    74,
     146,   147,   148,   149,   150,   151,   152,   153,   154,   155,
      -1,    -1,  1134,  1135,    89,    -1,    91,    92,    93,    -1,
      95,    -1,    -1,    -1,    79,    80,    81,    -1,    -1,    84,
      -1,    86,    87,    88,   109,   110,    -1,    -1,    -1,    94,
      -1,   116,    -1,    -1,   119,    -1,    -1,   122,    -1,   124,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     135,    -1,    -1,    -1,   139,   984,   121,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   150,    -1,    -1,   153,   154,
     155,    -1,    -1,   138,   159,   160,    -1,    -1,  1007,  1008,
      -1,     1,    -1,     3,    -1,    -1,     6,     7,    -1,    -1,
      -1,    11,    12,    13,    -1,  1227,    16,    17,    18,    19,
      20,    21,    22,    23,    24,    25,    -1,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    41,    42,    43,    -1,    -1,    -1,    -1,    48,    -1,
      -1,    -1,    52,    53,    54,    55,    56,    -1,    58,    59,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    72,    73,    74,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    89,
      -1,    91,    92,    93,    -1,    95,    -1,    -1,    -1,    -1,
     111,   112,    -1,    -1,   115,    -1,  1318,    -1,    -1,   109,
     110,   122,    -1,    -1,   125,   126,   116,    -1,   129,   119,
     131,    -1,   122,    -1,   124,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,  1143,   135,    -1,  1146,    -1,   139,
     151,   152,   153,   154,   155,   156,   157,    -1,    -1,    -1,
     150,    -1,    44,   153,   154,   155,     1,    -1,     3,   159,
     160,     6,     7,    -1,  1376,    -1,    11,    12,    13,    -1,
      -1,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    -1,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    52,    53,    54,
      55,    56,    -1,    58,    59,    -1,    -1,    -1,    -1,   111,
     112,   113,   114,   115,    -1,    -1,    -1,    72,    73,    74,
     122,   123,    -1,   125,   126,   127,   128,   129,    -1,   131,
     132,    -1,    -1,    -1,    89,    -1,    91,    92,    93,    -1,
      95,    -1,    -1,    -1,   146,   147,   148,   149,   150,   151,
     152,   153,   154,   155,   156,   157,    -1,    -1,    -1,    -1,
      -1,   116,    -1,    -1,   119,    -1,    -1,   122,    -1,   124,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     135,    -1,    -1,    -1,   139,    -1,    -1,    44,    -1,    -1,
      -1,     1,    -1,     3,    -1,   150,     6,     7,   153,   154,
     155,    11,    12,    13,   159,   160,    16,    17,    18,    19,
      20,    21,    22,    23,    24,    25,    -1,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    41,    42,    43,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    52,    53,    54,    55,    56,    -1,    58,    59,
      -1,    -1,    -1,    -1,   111,   112,   113,   114,   115,    -1,
      -1,    -1,    72,    73,    74,   122,   123,    -1,   125,   126,
     127,   128,   129,    -1,   131,   132,    -1,    -1,    -1,    89,
      -1,    91,    92,    93,    -1,    95,    -1,    -1,    -1,   146,
     147,   148,   149,   150,   151,   152,   153,   154,   155,   156,
     157,    -1,    -1,    -1,    -1,    -1,   116,    -1,    -1,   119,
      -1,    -1,   122,    -1,   124,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   135,    -1,    -1,     1,   139,
       3,     4,    -1,    -1,    -1,     8,     9,    10,    -1,    -1,
     150,    -1,    -1,   153,   154,   155,    -1,    -1,    -1,   159,
     160,    -1,    -1,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    41,    42,
      -1,    -1,    -1,    46,    47,    -1,    49,    -1,    -1,    52,
      53,    54,    55,    56,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    65,    66,    67,    68,    69,    70,    71,    72,
      73,    74,    75,    76,    77,    -1,    79,    80,    81,    -1,
      83,    84,    85,    86,    87,    88,    89,    90,    -1,    92,
      93,    -1,    -1,    96,    -1,    -1,    -1,   100,   101,   102,
     103,   104,   105,   106,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   121,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     133,    -1,   135,    -1,    -1,   138,   139,   140,    44,    -1,
      -1,   144,    -1,    -1,     3,    -1,    -1,     6,     7,    -1,
      -1,    -1,    11,    12,    13,    -1,   159,    16,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    -1,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    42,    43,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    51,    52,    53,    54,    55,    56,    -1,    58,
      59,    -1,    -1,    -1,    -1,   111,   112,   113,   114,   115,
      -1,    -1,    -1,    72,    73,    74,   122,   123,    -1,   125,
     126,   127,   128,   129,    -1,   131,   132,    -1,    -1,    -1,
      89,    90,    91,    92,    93,    -1,    95,    -1,    -1,    -1,
     146,   147,   148,   149,   150,   151,   152,   153,   154,   155,
     156,   157,    -1,    -1,    -1,    -1,    -1,   116,    -1,    -1,
     119,    -1,    -1,   122,    -1,   124,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   135,    -1,    -1,    -1,
     139,    -1,    -1,    -1,    -1,   144,    -1,    -1,    -1,     3,
      -1,   150,     6,     7,   153,   154,   155,    11,    12,    13,
     159,   160,    16,    17,    18,    19,    20,    21,    22,    23,
      24,    25,    -1,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    43,
      -1,    -1,    -1,    -1,    48,    -1,    -1,    -1,    52,    53,
      54,    55,    56,    -1,    58,    59,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    72,    73,
      74,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   111,   112,    -1,    89,   115,    91,    92,    93,
      -1,    95,    -1,   122,    -1,    -1,   125,   126,   127,   128,
     129,    -1,   131,    -1,    -1,   109,   110,    -1,    -1,    -1,
      -1,    -1,   116,    -1,    -1,   119,    -1,    -1,   122,    -1,
     124,    -1,   151,   152,   153,   154,   155,   156,   157,    -1,
      -1,   135,    -1,    -1,    -1,   139,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,     3,    -1,   150,     6,     7,   153,
     154,   155,    11,    12,    13,   159,   160,    16,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    -1,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    42,    43,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    52,    53,    54,    55,    56,    -1,    58,
      59,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    72,    73,    74,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      89,    -1,    91,    92,    93,    -1,    95,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     109,   110,    -1,    -1,    -1,    -1,    -1,   116,    -1,    -1,
     119,    -1,    -1,   122,    -1,   124,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   135,    -1,    -1,    -1,
     139,    -1,    -1,    44,    -1,    -1,    -1,    -1,    -1,     3,
      -1,   150,     6,     7,   153,   154,   155,    11,    12,    13,
     159,   160,    16,    17,    18,    19,    20,    21,    22,    23,
      24,    25,    -1,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    43,
      44,    -1,    -1,    -1,    -1,    -1,    -1,    51,    52,    53,
      54,    55,    56,    -1,    58,    59,    -1,    -1,    -1,    -1,
     111,   112,   113,   114,   115,    -1,    -1,    -1,    72,    73,
      74,   122,   123,    -1,   125,   126,   127,   128,   129,    -1,
     131,   132,    -1,    -1,    -1,    89,    -1,    91,    92,    93,
      -1,    95,    -1,    -1,    -1,   146,   147,   148,   149,   150,
     151,   152,   153,   154,   155,   156,   157,    -1,    -1,    -1,
      -1,    -1,   116,    -1,    -1,   119,    -1,    -1,   122,    -1,
     124,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   135,    -1,    -1,    -1,   139,    -1,    -1,    44,    -1,
      -1,    -1,    -1,    -1,     3,    -1,   150,     6,     7,   153,
     154,   155,    11,    12,    13,   159,   160,    16,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    -1,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    42,    43,    44,    -1,    -1,    -1,    -1,
      -1,    -1,    51,    52,    53,    54,    55,    56,    -1,    58,
      59,    -1,    -1,    -1,    -1,   111,   112,   113,   114,   115,
      -1,    -1,    -1,    72,    73,    74,   122,   123,    -1,   125,
     126,   127,   128,   129,    -1,   131,   132,    -1,    -1,    -1,
      89,    -1,    91,    92,    93,    -1,    95,    -1,    -1,    -1,
     146,   147,   148,   149,   150,   151,   152,   153,   154,   155,
     156,   157,    -1,    -1,    -1,    -1,    -1,   116,    -1,    -1,
     119,    -1,    -1,   122,    -1,   124,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   135,    -1,    -1,    -1,
     139,    -1,    -1,    44,    -1,    -1,    -1,    -1,    -1,     3,
      -1,   150,     6,     7,   153,   154,   155,    11,    12,    13,
     159,   160,    16,    17,    18,    19,    20,    21,    22,    23,
      24,    25,    -1,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    43,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    52,    53,
      54,    55,    56,    -1,    58,    59,    -1,    -1,    62,    -1,
     111,   112,   113,   114,   115,    -1,    -1,    -1,    72,    73,
      74,   122,   123,    -1,   125,   126,   127,   128,   129,    -1,
     131,   132,    -1,    -1,    -1,    89,    -1,    91,    92,    93,
      -1,    95,    -1,    -1,    -1,   146,   147,   148,   149,   150,
     151,   152,   153,   154,   155,   156,   157,    -1,    -1,    -1,
      -1,    -1,   116,    -1,    -1,   119,    -1,    -1,   122,    -1,
     124,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   135,    -1,    -1,    -1,   139,    -1,    -1,    -1,    -1,
      46,    -1,    -1,    -1,     3,    -1,   150,     6,     7,   153,
     154,   155,    11,    12,    13,   159,   160,    16,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    -1,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    42,    43,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    51,    52,    53,    54,    55,    56,    -1,    58,
      59,    -1,    -1,    -1,    -1,   111,   112,   113,   114,   115,
      -1,    -1,    -1,    72,    73,    74,   122,   123,    -1,   125,
     126,   127,   128,   129,    -1,   131,   132,    -1,    -1,    -1,
      89,    -1,    91,    92,    93,    -1,    95,    -1,    -1,    -1,
     146,   147,   148,   149,   150,   151,   152,   153,   154,   155,
     156,   157,    -1,    -1,    -1,    -1,    -1,   116,    -1,    -1,
     119,    -1,    -1,   122,    -1,   124,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   135,    -1,    -1,    -1,
     139,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     3,
      -1,   150,     6,     7,   153,   154,   155,    11,    12,    13,
     159,   160,    16,    17,    18,    19,    20,    21,    22,    23,
      24,    25,    -1,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    43,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    52,    53,
      54,    55,    56,    -1,    58,    59,    -1,    -1,    62,    -1,
     111,   112,   113,   114,   115,    -1,    -1,    -1,    72,    73,
      74,   122,   123,    -1,   125,   126,   127,   128,   129,    -1,
     131,   132,    -1,    -1,    -1,    89,    -1,    91,    92,    93,
      -1,    95,    -1,    -1,    -1,   146,   147,   148,   149,   150,
     151,   152,   153,   154,   155,   156,   157,    -1,    -1,    -1,
      -1,    -1,   116,    -1,    -1,   119,    -1,    -1,   122,    -1,
     124,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   135,    -1,    -1,    -1,   139,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,     3,    -1,   150,     6,     7,   153,
     154,   155,    11,    12,    13,   159,   160,    16,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    -1,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    42,    43,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    52,    53,    54,    55,    56,    -1,    58,
      59,    -1,    -1,    62,    -1,   111,   112,   113,   114,   115,
      -1,    -1,    -1,    72,    73,    74,   122,    -1,    -1,   125,
     126,   127,   128,   129,    -1,   131,    -1,    -1,    -1,    -1,
      89,    -1,    91,    92,    93,    -1,    95,    -1,    -1,    -1,
     146,   147,   148,   149,   150,   151,   152,   153,   154,   155,
     156,   157,    -1,    -1,    -1,    -1,    -1,   116,    -1,    -1,
     119,    -1,    -1,   122,    -1,   124,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   135,    -1,    -1,    -1,
     139,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     3,
      -1,   150,     6,     7,   153,   154,   155,    11,    12,    13,
     159,   160,    16,    17,    18,    19,    20,    21,    22,    23,
      24,    25,    -1,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    43,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    51,    52,    53,
      54,    55,    56,    -1,    58,    59,    -1,    -1,    -1,    -1,
     111,   112,   113,   114,   115,    -1,    -1,    -1,    72,    73,
      74,   122,    -1,    -1,   125,   126,   127,   128,   129,    -1,
     131,    -1,    -1,    -1,    -1,    89,    -1,    91,    92,    93,
      -1,    95,    -1,    -1,    -1,    -1,   147,   148,   149,   150,
     151,   152,   153,   154,   155,   156,   157,    -1,    -1,    -1,
      -1,    -1,   116,    -1,    -1,   119,    -1,    -1,   122,    -1,
     124,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   135,    -1,    -1,    -1,   139,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,     3,    -1,   150,     6,     7,   153,
     154,   155,    11,    12,    13,   159,   160,    16,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    -1,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    42,    43,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    51,    52,    53,    54,    55,    56,    -1,    58,
      59,    -1,    -1,    -1,    -1,   111,   112,    -1,   114,   115,
      -1,    -1,    -1,    72,    73,    74,   122,    -1,    -1,   125,
     126,   127,   128,   129,    -1,   131,    -1,    -1,    -1,    -1,
      89,    -1,    91,    92,    93,    -1,    95,    -1,    -1,    -1,
      -1,    -1,   148,   149,   150,   151,   152,   153,   154,   155,
     156,   157,    -1,    -1,    -1,    -1,    -1,   116,    -1,    -1,
     119,    -1,    -1,   122,    -1,   124,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   135,    -1,    -1,    -1,
     139,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     3,
      -1,   150,     6,     7,   153,   154,   155,    11,    12,    13,
     159,   160,    16,    17,    18,    19,    20,    21,    22,    23,
      24,    25,    -1,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    43,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    51,    52,    53,
      54,    55,    56,    -1,    58,    59,    -1,    -1,    -1,    -1,
     111,   112,    -1,   114,   115,    -1,    -1,    -1,    72,    73,
      74,   122,    -1,    -1,   125,   126,   127,   128,   129,    -1,
     131,    -1,    -1,    -1,    -1,    89,    -1,    91,    92,    93,
      -1,    95,    -1,    -1,    -1,    -1,    -1,    -1,   149,   150,
     151,   152,   153,   154,   155,   156,   157,    -1,    -1,    -1,
      -1,    -1,   116,    -1,    -1,   119,    -1,    -1,   122,    -1,
     124,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   135,    -1,    -1,    -1,   139,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,     3,    -1,   150,     6,     7,   153,
     154,   155,    11,    12,    13,   159,   160,    16,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    -1,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    42,    43,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    51,    52,    53,    54,    55,    56,    -1,    58,
      59,    -1,    -1,    -1,    -1,   111,   112,    -1,   114,   115,
      -1,    -1,    -1,    72,    73,    74,   122,    -1,    -1,   125,
     126,   127,   128,   129,    -1,   131,    -1,    -1,    -1,    -1,
      89,    -1,    91,    92,    93,    -1,    95,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   150,   151,   152,   153,   154,   155,
     156,   157,    -1,    -1,    -1,    -1,    -1,   116,    -1,    -1,
     119,    -1,    -1,   122,    -1,   124,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   135,    -1,    -1,    -1,
     139,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     3,
      -1,   150,     6,     7,   153,   154,   155,    11,    12,    13,
     159,   160,    16,    17,    18,    19,    20,    21,    22,    23,
      24,    25,    -1,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    43,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    51,    52,    53,
      54,    55,    56,    -1,    58,    59,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    72,    73,
      74,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    89,    -1,    91,    92,    93,
      -1,    95,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   116,    -1,    -1,   119,    -1,    -1,   122,    -1,
     124,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   135,    -1,    -1,    -1,   139,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,     3,    -1,   150,     6,     7,   153,
     154,   155,    11,    12,    13,   159,   160,    16,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    -1,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    42,    43,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    51,    52,    53,    54,    55,    56,    -1,    58,
      59,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    72,    73,    74,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      89,    -1,    91,    92,    93,    -1,    95,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   116,    -1,    -1,
     119,    -1,    -1,   122,    -1,   124,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   135,    -1,    -1,    -1,
     139,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     3,
      -1,   150,     6,     7,   153,   154,   155,    11,    12,    13,
     159,   160,    16,    17,    18,    19,    20,    21,    22,    23,
      24,    25,    -1,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    43,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    51,    52,    53,
      54,    55,    56,    -1,    58,    59,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    72,    73,
      74,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    89,    -1,    91,    92,    93,
      -1,    95,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   116,    -1,    -1,   119,    -1,    -1,   122,    -1,
     124,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   135,    -1,    -1,    -1,   139,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,     3,    -1,   150,     6,     7,   153,
     154,   155,    11,    12,    13,   159,   160,    16,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    -1,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    42,    43,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    51,    52,    53,    54,    55,    56,    -1,    58,
      59,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    72,    73,    74,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      89,    -1,    91,    92,    93,    -1,    95,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   116,    -1,    -1,
     119,    -1,    -1,   122,    -1,   124,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   135,    -1,    -1,    -1,
     139,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     3,
      -1,   150,     6,     7,   153,   154,   155,    11,    12,    13,
     159,   160,    16,    17,    18,    19,    20,    21,    22,    23,
      24,    25,    -1,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    43,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    51,    52,    53,
      54,    55,    56,    -1,    58,    59,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    72,    73,
      74,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    89,    -1,    91,    92,    93,
      -1,    95,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   116,    -1,    -1,   119,    -1,    -1,   122,    -1,
     124,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   135,    -1,    -1,    -1,   139,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,     3,    -1,   150,     6,     7,   153,
     154,   155,    11,    12,    13,   159,   160,    16,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    -1,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    42,    43,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    51,    52,    53,    54,    55,    56,    -1,    58,
      59,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    72,    73,    74,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      89,    -1,    91,    92,    93,    -1,    95,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   116,    -1,    -1,
     119,    -1,    -1,   122,    -1,   124,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   135,    -1,    -1,    -1,
     139,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     3,
      -1,   150,     6,     7,   153,   154,   155,    11,    12,    13,
     159,   160,    16,    17,    18,    19,    20,    21,    22,    23,
      24,    25,    -1,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    43,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    51,    52,    53,
      54,    55,    56,    -1,    58,    59,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    72,    73,
      74,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    89,    -1,    91,    92,    93,
      -1,    95,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   116,    -1,    -1,   119,    -1,    -1,   122,    -1,
     124,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   135,    -1,    -1,    -1,   139,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,     3,    -1,   150,     6,     7,   153,
     154,   155,    11,    12,    13,   159,   160,    16,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    -1,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    42,    43,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    51,    52,    53,    54,    55,    56,    -1,    58,
      59,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    72,    73,    74,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      89,    -1,    91,    92,    93,    -1,    95,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   116,    -1,    -1,
     119,    -1,    -1,   122,    -1,   124,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   135,    -1,    -1,    -1,
     139,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     3,
      -1,   150,     6,     7,   153,   154,   155,    11,    12,    13,
     159,   160,    16,    17,    18,    19,    20,    21,    22,    23,
      24,    25,    -1,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    43,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    51,    52,    53,
      54,    55,    56,    -1,    58,    59,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    72,    73,
      74,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    89,    -1,    91,    92,    93,
      -1,    95,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   116,    -1,    -1,   119,    -1,    -1,   122,    -1,
     124,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   135,    -1,    -1,    -1,   139,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,     3,    -1,   150,     6,     7,   153,
     154,   155,    11,    12,    13,   159,   160,    16,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    -1,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    42,    43,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    51,    52,    53,    54,    55,    56,    -1,    58,
      59,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    72,    73,    74,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      89,    -1,    91,    92,    93,    -1,    95,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   116,    -1,    -1,
     119,    -1,    -1,   122,    -1,   124,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   135,    -1,    -1,    -1,
     139,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     3,
      -1,   150,     6,     7,   153,   154,   155,    11,    12,    13,
     159,   160,    16,    17,    18,    19,    20,    21,    22,    23,
      24,    25,    -1,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    43,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    51,    52,    53,
      54,    55,    56,    -1,    58,    59,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    72,    73,
      74,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    89,    -1,    91,    92,    93,
      -1,    95,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   116,    -1,    -1,   119,    -1,    -1,   122,    -1,
     124,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   135,    -1,    -1,    -1,   139,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,     3,    -1,   150,     6,     7,   153,
     154,   155,    11,    12,    13,   159,   160,    16,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    -1,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    42,    43,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    51,    52,    53,    54,    55,    56,    -1,    58,
      59,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    72,    73,    74,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      89,    -1,    91,    92,    93,    -1,    95,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   116,    -1,    -1,
     119,    -1,    -1,   122,    -1,   124,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   135,    -1,    -1,    -1,
     139,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     3,
      -1,   150,     6,     7,   153,   154,   155,    11,    12,    13,
     159,   160,    16,    17,    18,    19,    20,    21,    22,    23,
      24,    25,    -1,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    43,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    51,    52,    53,
      54,    55,    56,    -1,    58,    59,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    72,    73,
      74,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    89,    -1,    91,    92,    93,
      -1,    95,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   116,    -1,    -1,   119,    -1,    -1,   122,    -1,
     124,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   135,    -1,    -1,    -1,   139,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,     3,    -1,   150,     6,     7,   153,
     154,   155,    11,    12,    13,   159,   160,    16,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    -1,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    42,    43,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    51,    52,    53,    54,    55,    56,    -1,    58,
      59,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    72,    73,    74,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      89,    -1,    91,    92,    93,    -1,    95,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   116,    -1,    -1,
     119,    -1,    -1,   122,    -1,   124,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   135,    -1,    -1,    -1,
     139,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     3,
      -1,   150,     6,     7,   153,   154,   155,    11,    12,    13,
     159,   160,    16,    17,    18,    19,    20,    21,    22,    23,
      24,    25,    -1,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    43,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    52,    53,
      54,    55,    56,    -1,    58,    59,    -1,    -1,    62,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    72,    73,
      74,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    89,    -1,    91,    92,    93,
      -1,    95,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   116,    -1,    -1,   119,    -1,    -1,   122,    -1,
     124,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   135,    -1,    -1,    -1,   139,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,     3,    -1,   150,     6,     7,   153,
     154,   155,    11,    12,    13,   159,   160,    16,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    -1,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    42,    43,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    51,    52,    53,    54,    55,    56,    -1,    58,
      59,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    72,    73,    74,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      89,    -1,    91,    92,    93,    -1,    95,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   116,    -1,    -1,
     119,    -1,    -1,   122,    -1,   124,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   135,    -1,    -1,    -1,
     139,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     3,
      -1,   150,     6,     7,   153,   154,   155,    11,    12,    13,
     159,   160,    16,    17,    18,    19,    20,    21,    22,    23,
      24,    25,    -1,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    43,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    51,    52,    53,
      54,    55,    56,    -1,    58,    59,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    72,    73,
      74,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    89,    -1,    91,    92,    93,
      -1,    95,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   116,    -1,    -1,   119,    -1,    -1,   122,    -1,
     124,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   135,    -1,    -1,    -1,   139,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,     3,    -1,   150,     6,     7,   153,
     154,   155,    11,    12,    13,   159,   160,    16,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    -1,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    42,    43,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    52,    53,    54,    55,    56,    -1,    58,
      59,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    72,    73,    74,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      89,    -1,    91,    92,    93,    -1,    95,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   116,    -1,    -1,
     119,    -1,    -1,   122,    -1,   124,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   135,    -1,    -1,    -1,
     139,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     3,
      -1,   150,     6,     7,   153,   154,   155,    11,    12,    13,
     159,   160,    16,    17,    18,    19,    20,    21,    22,    23,
      24,    25,    -1,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    43,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    51,    52,    53,
      54,    55,    56,    -1,    58,    59,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    72,    73,
      74,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    89,    -1,    91,    92,    93,
      -1,    95,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   116,    -1,    -1,   119,    -1,    -1,   122,    -1,
     124,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   135,    -1,    -1,    -1,   139,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,     3,    -1,    -1,     6,     7,   153,
     154,    -1,    11,    12,    13,   159,   160,    16,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    -1,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    42,    43,    -1,    -1,    -1,    -1,    -1,
      -1,    50,    -1,    52,    53,    54,    55,    56,    -1,    58,
      59,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    72,    73,    74,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,     3,    -1,    -1,     6,    -1,    -1,
      89,    -1,    91,    92,    93,    -1,    95,    16,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   116,     3,    -1,
     119,    -1,    -1,   122,    -1,   124,    -1,    -1,    -1,    -1,
      -1,   130,    -1,    -1,    -1,    -1,   135,    -1,    -1,    -1,
     139,    -1,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    -1,
     159,   160,    -1,    -1,    -1,    -1,    51,    52,    53,    54,
      55,    56,    -1,    92,    93,    -1,    61,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,     3,    72,    73,    74,
     109,   110,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    89,    90,    -1,    92,    93,    -1,
      27,    28,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    40,    41,    42,    43,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    51,    52,    53,    54,    55,    56,
      -1,    -1,    -1,    -1,    61,    -1,    -1,    -1,    -1,    -1,
     135,    -1,    -1,    -1,   139,    72,    73,    74,    -1,   144,
      -1,    -1,   147,    -1,    -1,   150,    -1,    -1,    -1,    -1,
     155,    43,    89,    90,    -1,    92,    93,    -1,    -1,    -1,
      52,    53,    54,    -1,    -1,    57,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      82,    -1,    -1,    -1,    -1,     3,    -1,    -1,   135,    91,
      92,    93,   139,    95,    -1,    -1,    -1,   144,    -1,    -1,
     147,    -1,    -1,   150,    -1,    -1,    -1,    -1,   155,    27,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    41,    42,    43,    -1,    -1,   130,    -1,
      -1,    -1,    -1,    51,    52,    53,    54,    55,    56,    -1,
      -1,    -1,    -1,    61,    -1,   147,    -1,    -1,   150,    -1,
      -1,    -1,    -1,     3,    72,    73,    74,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    89,    90,    -1,    92,    93,    -1,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    41,    42,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    51,    52,    53,    54,    55,    56,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   135,    -1,    -1,
      -1,   139,    72,    73,    74,    -1,   144,    -1,    -1,   147,
      -1,    -1,   150,    -1,    -1,    -1,    -1,   155,    -1,    89,
      90,    -1,    92,    93,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,     0,     1,   135,     3,     4,    -1,   139,
      -1,     8,     9,    10,   144,    -1,    -1,   147,    -1,    -1,
     150,    -1,    -1,    -1,    -1,   155,    -1,    -1,    -1,    26,
      27,    28,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    40,    41,    42,    -1,    -1,    -1,    46,
      47,    -1,    -1,    -1,    -1,    52,    53,    54,    55,    56,
      -1,    -1,    -1,    60,    -1,    -1,    -1,    -1,    65,    66,
      67,    68,    69,    70,    71,    72,    73,    74,    -1,    -1,
      -1,    -1,    79,    80,    81,    -1,    83,    84,    85,    86,
      87,    88,    89,    90,    -1,    92,    93,    -1,    -1,    96,
      97,    98,    99,   100,   101,   102,   103,   104,   105,   106,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   121,     1,    -1,     3,     4,    -1,
      -1,    -1,     8,     9,    10,    -1,   133,    -1,   135,    -1,
      -1,   138,   139,    -1,    -1,    -1,    -1,   144,   145,    -1,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    42,    -1,    -1,    -1,
      46,    47,    -1,    49,    -1,    -1,    52,    53,    54,    55,
      56,    -1,    -1,    -1,    60,    -1,    -1,    -1,    -1,    65,
      66,    67,    68,    69,    70,    71,    72,    73,    74,    -1,
      -1,    -1,    -1,    79,    80,    81,    -1,    83,    84,    85,
      86,    87,    88,    89,    90,    -1,    92,    93,    -1,    -1,
      96,    97,    98,    99,   100,   101,   102,   103,   104,   105,
     106,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   121,     1,    -1,     3,     4,
      -1,    -1,    -1,     8,     9,    10,    -1,   133,    -1,   135,
      -1,    -1,   138,   139,    -1,    -1,    -1,    -1,   144,   145,
      -1,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    -1,    -1,
      -1,    46,    47,    -1,    49,    -1,    -1,    52,    53,    54,
      55,    56,    -1,    -1,    -1,    60,    -1,    -1,    -1,    -1,
      65,    66,    67,    68,    69,    70,    71,    72,    73,    74,
      -1,    -1,    -1,    -1,    79,    80,    81,    -1,    83,    84,
      85,    86,    87,    88,    89,    90,    -1,    92,    93,    -1,
      -1,    96,    97,    98,    99,   100,   101,   102,   103,   104,
     105,   106,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   121,     1,    -1,     3,
       4,    -1,    -1,    -1,     8,     9,    10,    -1,   133,    -1,
     135,    -1,    -1,   138,   139,    -1,    -1,    -1,    -1,   144,
     145,    -1,    26,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    -1,
      -1,    -1,    46,    47,    -1,    49,    -1,    -1,    52,    53,
      54,    55,    56,    -1,    -1,    -1,    60,    -1,    -1,    -1,
      -1,    65,    66,    67,    68,    69,    70,    71,    72,    73,
      74,    -1,    -1,    -1,    -1,    79,    80,    81,    -1,    83,
      84,    85,    86,    87,    88,    89,    90,    -1,    92,    93,
      -1,    -1,    96,    97,    98,    99,   100,   101,   102,   103,
     104,   105,   106,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   121,     1,    -1,
       3,     4,    -1,    -1,    -1,     8,     9,    10,    -1,   133,
      -1,   135,    -1,    -1,   138,   139,    -1,    -1,    -1,    -1,
     144,   145,    -1,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    41,    42,
      -1,    -1,    -1,    46,    47,    -1,    -1,    -1,    -1,    52,
      53,    54,    55,    56,    -1,    -1,    -1,    60,    -1,    -1,
      -1,    64,    65,    66,    67,    68,    69,    70,    71,    72,
      73,    74,    -1,    -1,    -1,    -1,    79,    80,    81,    -1,
      83,    84,    85,    86,    87,    88,    89,    90,    -1,    92,
      93,    -1,    -1,    96,    97,    98,    99,   100,   101,   102,
     103,   104,   105,   106,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,     1,   121,     3,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     133,    -1,   135,    -1,    -1,   138,   139,    -1,    -1,    -1,
      -1,   144,   145,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    51,    52,    53,
      54,    55,    56,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,     1,    -1,     3,    72,    73,
      74,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    89,    90,    -1,    92,    93,
      -1,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    42,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    51,    52,    53,    54,    55,
      56,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   135,    -1,    -1,    -1,   139,    72,    73,    74,    -1,
     144,     3,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    89,    90,    -1,    92,    93,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    41,
      42,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    51,
      52,    53,    54,    55,    56,    -1,    -1,    -1,    -1,   135,
      -1,    -1,    -1,   139,    -1,    -1,    -1,    -1,   144,     3,
      72,    73,    74,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    16,    -1,    -1,    -1,    -1,    89,    90,    -1,
      92,    93,    -1,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    51,    52,    53,
      54,    55,    56,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   135,    -1,    -1,    -1,   139,    72,    73,
      74,    -1,   144,   145,     3,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    89,    90,    -1,    92,    93,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    42,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    51,    52,    53,    54,    55,    56,    -1,    -1,
      -1,   135,    -1,    -1,    -1,   139,    -1,    -1,    -1,    -1,
     144,    -1,     3,    72,    73,    74,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      89,    90,    -1,    92,    93,    -1,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      41,    42,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      51,    52,    53,    54,    55,    56,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   135,    -1,    -1,   138,
     139,    72,    73,    74,    -1,   144,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    89,    90,
       4,    92,    93,    -1,     8,     9,    10,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    26,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    46,    47,   135,    49,    -1,    -1,   139,    -1,
      -1,    -1,    -1,   144,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    65,    66,    67,    68,    69,    70,    71,    -1,    -1,
      -1,    75,    76,    77,    -1,    79,    80,    81,    -1,    83,
      84,    85,    86,    87,    88,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    96,    -1,    -1,    -1,   100,   101,   102,   103,
     104,   105,   106,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,     1,   121,     3,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   133,
      -1,    -1,    -1,    -1,   138,    -1,    -1,    -1,    -1,    -1,
     144,    -1,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    52,    53,    54,
      55,    56,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,     3,    72,    73,    74,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    89,    -1,    -1,    92,    93,    -1,
      27,    28,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    40,    41,    42,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    52,    53,    54,    55,    56,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     135,    -1,    -1,    -1,   139,    72,    73,    74,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    89,    90,    -1,    92,    93,     3,    -1,    -1,
       6,     7,    -1,    -1,    -1,    11,    12,    13,    -1,    62,
      16,    17,    18,    19,    20,    21,    22,    23,    24,    25,
      -1,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    42,    43,   135,    -1,
      -1,    -1,   139,   140,    -1,    51,    52,    53,    54,    55,
      56,    -1,    58,    59,    -1,    -1,    -1,    -1,   111,   112,
     113,   114,   115,    -1,    -1,    -1,    72,    73,    74,   122,
     123,    -1,   125,   126,   127,   128,   129,    -1,   131,   132,
      -1,    -1,    -1,    89,    -1,    91,    92,    93,    -1,    -1,
      -1,    -1,    -1,   146,   147,   148,   149,   150,   151,   152,
     153,   154,   155,   156,   157,    -1,    -1,    -1,    -1,    -1,
     116,     3,    -1,   119,    -1,    -1,    -1,    -1,   124,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   135,
      -1,    -1,    -1,   139,    -1,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    41,
      42,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    51,
      52,    53,    54,    55,    56,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     3,
      72,    73,    74,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    89,    90,    -1,
      92,    93,    -1,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    52,    53,
      54,    55,    56,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   135,    -1,    -1,    -1,   139,    72,    73,
      74,     3,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    89,    90,    -1,    92,    93,
      -1,    -1,    -1,    -1,    -1,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    41,
      42,    43,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      52,    53,    54,    55,    56,    -1,    -1,    -1,    -1,    -1,
      -1,   135,    -1,    -1,    -1,   139,    -1,    -1,    -1,     3,
      72,    73,    74,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    89,    -1,    -1,
      92,    93,    -1,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    52,    53,
      54,    55,    56,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   135,    -1,    -1,    -1,   139,    72,    73,
      74,     3,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    89,    90,    -1,    92,    93,
      -1,    -1,    -1,    -1,    -1,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    41,
      42,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      52,    53,    54,    55,    56,    -1,    -1,    -1,    -1,    -1,
      -1,   135,    -1,    -1,    -1,   139,    -1,    -1,    -1,     3,
      72,    73,    74,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    89,    -1,    -1,
      92,    93,    -1,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    55,    56,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   135,    -1,    -1,    -1,   139,    72,    73,
      74,     4,    -1,    -1,    -1,     8,     9,    10,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    89,    -1,    -1,    92,    93,
      -1,    -1,    -1,    26,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    46,    47,    -1,    49,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   135,    65,    66,    67,   139,    69,    70,    71,    -1,
      -1,    -1,    75,    76,    77,    -1,    79,    80,    81,    -1,
      83,    84,    85,    86,    87,    88,     4,    -1,    -1,    -1,
       8,     9,    10,    96,    -1,    -1,    -1,   100,   101,   102,
     103,   104,   105,   106,    -1,    -1,    -1,    -1,    26,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   121,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    46,    47,
     133,    49,    -1,    -1,    -1,   138,    -1,    -1,    -1,    -1,
      -1,    62,    -1,    -1,    -1,    -1,    -1,    65,    66,    67,
      -1,    69,    70,    71,    -1,    -1,    -1,    75,    76,    77,
      -1,    79,    80,    81,    -1,    83,    84,    85,    86,    87,
      88,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    96,    -1,
      -1,    -1,   100,   101,   102,   103,   104,   105,   106,    62,
     111,   112,   113,   114,   115,    -1,    -1,    -1,    -1,    -1,
      -1,   122,   123,   121,   125,   126,   127,   128,   129,    -1,
     131,   132,    -1,    -1,    -1,   133,    -1,    -1,    -1,    -1,
     138,    -1,    -1,    -1,    -1,   146,   147,   148,   149,   150,
     151,   152,   153,   154,   155,   156,   157,    62,   111,   112,
     113,   114,   115,    -1,    -1,    -1,    -1,    -1,    -1,   122,
     123,    -1,   125,   126,   127,   128,   129,    -1,   131,   132,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   146,   147,   148,   149,   150,   151,   152,
     153,   154,   155,   156,   157,    -1,   111,   112,   113,   114,
     115,    -1,    -1,    -1,    -1,    -1,    -1,   122,   123,    -1,
     125,   126,   127,   128,   129,    78,   131,   132,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   146,   147,   148,   149,   150,   151,   152,   153,   154,
     155,   156,   157,    -1,    -1,    -1,    -1,    -1,   111,   112,
     113,   114,   115,    -1,    -1,    -1,    -1,    -1,    -1,   122,
     123,    -1,   125,   126,   127,   128,   129,    -1,   131,   132,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   146,   147,   148,   149,   150,   151,   152,
     153,   154,   155,   156,   157
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int16 yystos[] =
{
       0,   141,   142,   143,   164,   165,     1,     3,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    42,    51,    52,    53,    54,    55,    56,
      72,    73,    74,    89,    90,    92,    93,   135,   139,   144,
     206,   226,   279,   280,   281,   302,   303,   305,   306,   307,
     308,   312,   313,   314,   357,   358,   374,   377,   379,     1,
     281,     1,    43,     0,     1,     4,     8,     9,    10,    26,
      46,    47,    60,    65,    66,    67,    68,    69,    70,    71,
      79,    80,    81,    83,    84,    85,    86,    87,    88,    96,
      97,    98,    99,   100,   101,   102,   103,   104,   105,   106,
     121,   133,   138,   144,   145,   166,   167,   168,   170,   171,
     172,   173,   176,   177,   179,   180,   181,   182,   183,   184,
     187,   188,   189,   192,   194,   199,   200,   201,   202,   205,
     219,   228,   231,   232,   233,   234,   235,   242,   243,   252,
     253,   256,   267,   268,   274,   275,   276,    55,    73,    51,
     347,   307,   347,    43,   302,   162,   107,   373,   279,   377,
      43,    51,    57,    61,   120,   139,   147,   150,   155,   159,
     285,   287,   289,   291,   292,   293,   294,   295,   297,   377,
       0,    90,   303,   306,   377,    51,   287,    86,   302,   135,
     313,   377,   373,    90,   137,   162,   378,     0,   277,   278,
     281,   140,    43,     6,   121,   383,    43,   386,     1,   302,
     304,   305,   374,   377,   386,    43,   186,    43,    43,    43,
      43,    72,    74,    97,   251,   254,   255,   377,   379,    48,
     374,   377,    43,     4,    48,    43,     4,   383,    43,   198,
     304,   196,   197,   198,    43,    43,   383,    43,   107,   386,
      43,   147,   150,   289,   291,   294,   295,   377,    45,    46,
     206,   226,   302,   304,   358,   377,    47,   276,   309,   138,
     139,   379,   380,     7,    11,    12,    13,    16,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    43,    58,    59,
      91,    95,   116,   119,   122,   124,   150,   153,   154,   155,
     159,   160,   281,   282,   283,   284,   304,   305,   328,   330,
     336,   339,   340,   341,   342,   343,   345,   377,   383,   384,
      43,   147,   150,   277,   292,   293,   294,   377,   287,    48,
     109,   110,   315,   316,   317,   318,   328,   342,   377,    62,
     328,   304,     3,    43,    51,   159,   290,   293,   347,   377,
      51,   290,   293,   347,   302,   377,   285,    43,    61,   286,
      43,    51,    61,    51,   147,   150,   155,   290,   293,   347,
     377,   290,   293,   285,   136,   302,   302,    90,   162,   302,
     379,   139,   380,    44,    45,   144,   145,   316,   374,   375,
     383,     6,    48,   375,   387,   388,   375,     0,    46,    43,
     289,   291,    57,    55,    56,    73,   359,   360,   374,   374,
     375,    16,   193,   277,   277,   377,   377,   377,   140,    51,
      57,   162,   258,    57,    48,   374,   195,   387,   277,    48,
     150,   288,   289,   291,   294,   297,    46,    45,   375,   376,
     174,   175,   383,   277,   138,   248,   249,   250,   281,   357,
     383,   147,   150,   294,   374,   377,   387,    43,    51,    51,
     290,   375,    43,    51,   147,   150,   290,   377,   136,   251,
     377,   289,   319,   374,    43,   289,    78,   348,   349,   377,
      90,   383,   310,   374,   373,   378,    51,   328,   341,   344,
      43,    51,   304,   341,    43,    43,    43,   337,   377,   328,
     373,   328,   328,   328,   328,   328,   328,   108,    45,    43,
      48,   117,   329,   111,   112,   113,   114,   115,   122,   123,
     125,   126,   127,   128,   129,   131,   132,   146,   147,   148,
     149,   150,   151,   152,   153,   154,   155,   156,   157,    43,
      50,   130,    43,    50,   130,    50,    51,    50,   130,     7,
      13,    61,     6,     7,    13,   147,   150,   294,   377,   291,
     377,   291,    44,    44,   147,   150,   291,   377,   136,    61,
      62,   294,   295,   297,   377,    43,   147,   150,   294,   377,
     290,   377,    43,    61,   290,    43,   286,   277,    62,   328,
     285,   277,    62,   328,   290,    51,   290,   293,   347,    51,
     290,   293,   347,   302,   286,   136,    51,   147,   150,   290,
     293,   294,   296,   302,   302,   380,   373,   378,     0,   145,
     277,    45,    44,   203,    57,    44,    45,   285,    43,   315,
     377,    44,    57,    45,   191,    45,    44,    44,    46,    51,
      46,   304,   304,   165,   377,   257,    44,    44,    44,   196,
      43,   150,   198,    44,    44,    45,    48,    44,   107,   108,
      45,   285,    63,   150,   136,    44,   147,   150,   294,   377,
      46,   277,    51,    51,   290,   136,   147,   150,   302,    57,
      82,    91,    92,    93,    95,   147,   150,   300,   301,   302,
     362,   366,   367,   368,    78,   227,   277,   377,   367,   368,
     350,    48,    46,    93,   365,   289,     1,   311,   328,   373,
     146,   147,   148,   149,   150,   151,   152,   153,   154,   155,
     346,    44,    45,   108,   147,   150,   155,   294,   107,    44,
      45,    43,   277,    48,   338,    44,   329,   284,    51,   328,
      51,   328,   328,   328,   328,   328,    51,   328,    51,   328,
      51,   328,    51,   328,   328,   328,   328,    51,   328,    51,
     328,    51,   328,    51,   328,    51,   328,    51,   328,    51,
     328,    51,   328,    51,   328,    51,   328,    51,   328,    51,
     328,     3,     3,     3,     3,     3,     3,     3,   150,   377,
     136,    44,    44,   302,    91,   298,   299,   300,   291,    44,
     302,   136,   289,   291,   292,   294,   302,   377,   377,   136,
     277,   290,   290,   150,   290,   377,    44,   136,   277,    62,
     328,   277,   285,    44,    62,    44,    62,   290,   290,   286,
     285,    51,   147,   150,   290,   293,   296,   302,   290,    51,
      51,   290,   147,   150,   147,   150,   290,   293,   294,   378,
     277,   277,     4,    48,   383,   165,   174,   343,   383,   389,
     375,    46,   277,    46,    48,     4,   185,   383,   375,   383,
     389,    44,   281,   289,    48,   288,    49,    46,   165,   274,
     196,    43,    49,   277,   135,   139,   374,   381,    46,   387,
     281,     4,    46,    48,   134,   190,   383,   385,   248,    95,
     364,   250,   178,   302,   289,   383,   150,   136,    44,   150,
       1,    61,   221,   315,    43,    43,   362,    93,    92,    25,
      43,   331,   332,   333,   334,   336,   377,   366,   301,    57,
      95,    46,    48,   130,   306,    46,    48,    44,    57,    78,
     118,   214,   285,    80,   351,   352,   361,   238,   348,   368,
      44,   328,    50,   130,   328,   328,    51,   328,    44,    44,
     302,    44,   147,   150,    51,   328,   328,   374,    44,    43,
      78,   302,    44,    43,   299,    44,   302,    44,    44,   302,
      44,   377,   289,   292,   136,   136,   147,   150,   302,    44,
      44,    44,   302,   290,    44,   302,   289,   291,   292,   302,
      44,    62,    44,   367,   298,   285,   290,    51,    51,   290,
     290,   290,   290,   150,    49,    57,    44,   169,    57,    45,
     191,   190,   289,   368,    46,    49,   304,   374,    46,    57,
     385,   277,    44,   162,   137,   162,   382,   107,    44,    49,
      43,   108,   331,    96,   244,   165,   368,    46,   302,    46,
     107,   222,    46,   277,   328,   335,   146,   147,   316,   331,
     217,   304,   230,    43,    57,   130,   366,   368,   369,     1,
     328,   215,     1,    45,    46,    48,   207,    45,    75,    76,
      77,   353,   356,     1,    46,    68,    75,    76,    77,   144,
     170,   171,   172,   173,   176,   177,   181,   184,   187,   189,
     192,   194,   199,   200,   201,   202,   235,   242,   243,   253,
     259,   260,   261,   262,   264,   265,   266,   267,   269,   270,
     272,   274,    48,    46,    48,   130,    44,     3,     3,    44,
      44,   328,   328,   328,    44,    44,    44,    44,    44,   328,
     328,    44,    44,   136,    44,    44,   302,   150,   302,    44,
      44,   302,    44,    44,   302,    44,   289,   292,   290,   290,
     174,   389,   300,   259,   383,   389,    44,   368,    46,   289,
      46,   198,    44,   300,   139,   374,   374,   139,   374,   282,
       4,    48,   277,    74,   358,   204,    47,    94,   138,   205,
     219,   233,   235,   242,   243,   245,   246,   264,   266,   274,
      64,    46,   364,    44,    44,   333,   334,    46,   362,   363,
     147,   150,   218,   293,   294,   172,   320,   321,   323,   324,
     277,   315,   304,    57,    78,   370,    46,   216,   208,   209,
     352,   307,   355,   377,   354,    48,    78,    78,    78,   261,
      49,   144,   262,   145,    35,    37,   140,   159,   273,   304,
     312,   377,   236,   217,   328,   328,    44,    44,    44,    44,
      44,   285,    49,   191,    46,   289,   190,    46,    46,   382,
     382,   108,    44,   285,   377,   377,   377,   107,    43,    48,
     223,   362,   362,   214,   147,   150,   293,   320,   144,   325,
     326,   374,    49,    45,   144,   145,    44,    46,   364,   316,
     371,   372,   377,    46,    48,     1,   213,   328,   289,    14,
      15,   210,   347,   361,   263,   239,   304,   379,    78,    43,
      46,   259,   363,    46,   368,    46,    46,   285,    57,    57,
     248,   277,    43,    46,   224,   207,   326,   321,    57,   229,
     145,   323,    45,    46,    48,    46,    46,    45,    51,    43,
      48,    44,   368,   211,   355,   259,    26,    47,    79,   240,
      43,   147,   150,   294,    43,   328,   277,    49,   214,    46,
     304,   247,   108,    44,   225,   320,   322,    46,   240,   323,
     323,   372,   214,    45,   347,    49,    46,   241,   289,   277,
      43,    43,    43,   150,   277,    46,    44,   237,   207,   288,
      46,   364,    86,    87,   220,    46,   327,   328,   289,    51,
     207,   212,   368,    44,   277,   277,   277,    43,    44,   369,
     240,    46,   368,   368,   289,   214,   271,   368,    44,    44,
      44,   277,   271,   241,   130,   223,   214,   368,   207,    46,
      48,    57,   271,   271,   271,    44,   304,   224,   207,   214,
     315,   271,   364,   207,    46,   223,   224
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int16 yyr1[] =
{
       0,   163,   164,   164,   164,   164,   164,   164,   164,   165,
     165,   165,   165,   166,   166,   166,   166,   166,   166,   166,
     167,   167,   167,   167,   167,   167,   167,   167,   167,   167,
     167,   167,   167,   167,   167,   167,   167,   167,   167,   169,
     168,   170,   171,   172,   172,   172,   172,   172,   173,   173,
     174,   175,   175,   176,   176,   176,   178,   177,   179,   179,
     180,   180,   181,   181,   181,   181,   182,   183,   183,   184,
     184,   185,   185,   186,   186,   187,   187,   187,   188,   188,
     189,   189,   189,   189,   190,   190,   190,   191,   191,   192,
     193,   193,   194,   194,   194,   195,   196,   197,   197,   198,
     198,   198,   199,   200,   201,   202,   202,   202,   202,   203,
     202,   202,   202,   204,   202,   202,   205,   205,   205,   205,
     205,   205,   205,   205,   205,   205,   205,   206,   206,   206,
     206,   207,   208,   207,   209,   207,   207,   210,   211,   212,
     210,   213,   213,   214,   215,   216,   214,   214,   217,   217,
     218,   218,   218,   218,   218,   218,   218,   219,   219,   219,
     220,   220,   220,   221,   222,   222,   223,   224,   225,   224,
     226,   226,   226,   227,   227,   228,   229,   230,   231,   231,
     232,   233,   234,   234,   234,   234,   234,   234,   236,   237,
     235,   238,   239,   235,   240,   240,   240,   240,   241,   241,
     242,   244,   243,   243,   243,   245,   245,   245,   245,   245,
     245,   245,   245,   245,   247,   246,   248,   248,   249,   249,
     250,   250,   250,   250,   251,   251,   251,   251,   251,   252,
     252,   253,   253,   253,   254,   255,   257,   256,   258,   256,
     256,   259,   259,   259,   259,   259,   260,   260,   261,   261,
     261,   261,   261,   261,   261,   261,   261,   261,   261,   261,
     261,   261,   261,   261,   261,   261,   261,   262,   262,   262,
     263,   262,   264,   265,   266,   266,   266,   266,   266,   267,
     268,   269,   269,   269,   270,   270,   270,   270,   270,   270,
     270,   270,   270,   270,   271,   271,   271,   272,   273,   273,
     273,   273,   274,   274,   275,   275,   276,   276,   276,   276,
     276,   276,   276,   276,   276,   276,   277,   278,   278,   278,
     278,   278,   278,   278,   279,   279,   279,   279,   280,   280,
     280,   280,   280,   281,   281,   282,   282,   283,   283,   284,
     284,   284,   285,   285,   285,   285,   285,   285,   286,   287,
     287,   287,   287,   287,   287,   287,   288,   288,   288,   288,
     289,   289,   289,   289,   289,   289,   289,   289,   289,   289,
     289,   289,   289,   289,   289,   289,   289,   289,   289,   289,
     289,   289,   289,   289,   290,   290,   290,   290,   290,   290,
     290,   290,   290,   290,   290,   290,   290,   290,   290,   290,
     290,   290,   291,   291,   291,   291,   291,   291,   291,   291,
     291,   291,   291,   291,   291,   291,   291,   291,   291,   291,
     292,   292,   292,   292,   292,   292,   292,   292,   292,   292,
     292,   292,   292,   292,   292,   293,   293,   293,   293,   293,
     293,   293,   293,   293,   294,   294,   294,   294,   295,   295,
     296,   296,   296,   296,   296,   296,   296,   297,   297,   297,
     297,   297,   297,   297,   297,   297,   298,   298,   298,   299,
     299,   300,   300,   300,   301,   301,   302,   302,   303,   303,
     303,   304,   305,   305,   305,   305,   305,   305,   306,   306,
     306,   306,   306,   306,   306,   306,   307,   307,   307,   309,
     310,   308,   311,   311,   312,   313,   313,   314,   314,   314,
     314,   314,   314,   314,   314,   314,   314,   314,   314,   314,
     314,   315,   315,   316,   316,   317,   318,   319,   319,   320,
     320,   321,   321,   322,   322,   323,   323,   323,   323,   323,
     323,   323,   324,   325,   325,   326,   326,   327,   328,   328,
     329,   329,   330,   330,   330,   330,   330,   330,   330,   330,
     330,   330,   330,   331,   332,   332,   333,   333,   334,   335,
     334,   334,   334,   336,   337,   337,   338,   339,   339,   339,
     339,   339,   340,   340,   340,   341,   341,   341,   341,   341,
     341,   341,   341,   341,   341,   341,   341,   341,   342,   342,
     342,   342,   342,   342,   342,   342,   342,   342,   342,   342,
     342,   342,   342,   342,   343,   343,   343,   343,   343,   343,
     343,   343,   343,   343,   344,   344,   345,   345,   345,   345,
     345,   345,   345,   345,   345,   345,   345,   345,   345,   345,
     345,   345,   345,   345,   345,   345,   345,   345,   345,   345,
     345,   345,   345,   345,   345,   345,   345,   345,   345,   345,
     345,   345,   345,   345,   345,   345,   345,   345,   345,   345,
     345,   345,   345,   345,   345,   345,   345,   345,   346,   346,
     346,   346,   346,   346,   346,   346,   346,   346,   347,   347,
     348,   350,   349,   349,   351,   351,   353,   352,   354,   352,
     355,   355,   356,   356,   356,   357,   357,   358,   358,   358,
     359,   359,   359,   360,   360,   361,   361,   362,   362,   362,
     362,   363,   363,   364,   364,   365,   365,   366,   366,   366,
     366,   366,   366,   366,   367,   367,   367,   368,   368,   368,
     368,   369,   369,   369,   369,   369,   369,   370,   370,   371,
     371,   371,   371,   372,   372,   373,   374,   374,   374,   375,
     375,   375,   376,   376,   377,   377,   377,   377,   377,   377,
     377,   377,   378,   378,   378,   378,   378,   379,   379,   380,
     380,   380,   381,   381,   381,   381,   381,   381,   382,   382,
     382,   382,   383,   383,   384,   384,   384,   384,   385,   385,
     385,   386,   386,   387,   388,   388,   388,   388,   388,   388,
     389,   389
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
       6,     1,     6,     0,    12,     1,     6,     7,    10,     9,
       5,     6,     5,     7,     6,     6,     6,     1,     2,     2,
       3,     1,     0,     6,     0,     3,     1,     1,     0,     0,
       8,     2,     1,     1,     0,     0,     4,     2,     1,     2,
       1,     2,     2,     1,     1,     1,     2,    14,    17,     9,
       1,     1,     0,     1,     1,     0,     1,     1,     0,     3,
       1,     2,     2,     2,     0,     5,     0,     0,    10,    14,
       6,     9,     1,     1,     1,     1,     1,     1,     0,     0,
      12,     0,     0,    10,     0,     1,     1,     1,     1,     4,
       4,     0,     7,     1,     2,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     0,     5,     1,     0,     1,     3,
       2,     7,     6,     1,     1,     1,     2,     2,     3,     2,
       3,     2,     4,     4,     3,     2,     0,     6,     0,     5,
       5,     1,     2,     0,     1,     1,     1,     2,     1,     1,
       1,     1,     1,     1,     1,     1,     3,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     2,     2,
       0,     5,     6,     7,     8,     8,     8,     9,     7,     5,
       2,     2,     2,     2,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     2,     4,     2,     5,     1,     1,
       1,     1,     1,     0,     1,     2,     1,     2,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     2,     2,
       3,     4,     4,     0,     2,     2,     3,     1,     1,     2,
       3,     3,     4,     1,     2,     1,     0,     1,     3,     1,
       1,     2,     2,     2,     3,     3,     2,     0,     4,     2,
       2,     1,     3,     4,     5,     4,     1,     1,     5,     0,
       2,     3,     3,     1,     2,     2,     2,     3,     4,     4,
       5,     5,     4,     3,     4,     4,     3,     3,     4,     5,
       6,     6,     5,     5,     1,     2,     3,     4,     5,     6,
       4,     5,     4,     6,     5,     5,     6,     5,     6,     3,
       4,     4,     1,     2,     4,     5,     6,     4,     6,     5,
       5,     4,     5,     6,     5,     6,     3,     4,     4,     5,
       2,     2,     3,     3,     3,     3,     1,     2,     2,     2,
       2,     2,     3,     3,     4,     3,     4,     2,     3,     3,
       4,     5,     3,     4,     3,     2,     2,     1,     3,     4,
       1,     2,     2,     2,     2,     2,     3,     1,     2,     3,
       3,     4,     3,     4,     1,     2,     1,     1,     2,     1,
       4,     1,     2,     1,     1,     1,     1,     2,     1,     1,
       1,     1,     2,     1,     2,     2,     3,     2,     1,     1,
       1,     2,     1,     2,     1,     2,     1,     4,     5,     0,
       0,     5,     2,     1,     1,     1,     2,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     0,     1,
       2,     1,     0,     1,     0,     1,     2,     2,     3,     4,
       4,     1,     3,     1,     2,     1,     4,     1,     1,     1,
       1,     1,     3,     3,     3,     3,     2,     3,     1,     3,
       4,     2,     2,     1,     1,     3,     1,     3,     1,     0,
       2,     1,     1,     3,     3,     0,     1,     5,     5,     3,
       3,     2,     1,     2,     2,     1,     1,     1,     2,     1,
       1,     1,     1,     2,     2,     2,     5,     2,     1,     1,
       1,     2,     2,     3,     1,     3,     4,     5,     5,     5,
       6,     6,     2,     2,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     5,     5,     3,     3,     3,
       3,     5,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     5,     5,     3,     3,
       3,     3,     3,     5,     2,     2,     2,     2,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     0,
       1,     0,     3,     0,     1,     3,     0,     4,     0,     6,
       1,     1,     1,     1,     1,     2,     2,     1,     1,     1,
       1,     1,     1,     1,     0,     1,     0,     1,     1,     2,
       2,     1,     0,     2,     0,     1,     0,     4,     1,     1,
       5,     2,     4,     5,     1,     1,     2,     1,     3,     2,
       0,     3,     3,     4,     4,     3,     4,     2,     0,     1,
       3,     2,     4,     2,     2,     3,     1,     1,     1,     1,
       1,     1,     1,     0,     2,     4,     1,     3,     1,     2,
       3,     4,     3,     2,     2,     3,     2,     1,     2,     1,
       2,     3,     2,     4,     1,     3,     1,     3,     3,     2,
       2,     2,     2,     1,     2,     2,     2,     1,     1,     1,
       1,     3,     0,     1,     3,     5,     1,     3,     3,     5,
       1,     1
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
#line 4411 "CParse/parser.y"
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
#line 8543 "CParse/parser.c"
    break;

  case 3: /* program: PARSETYPE parm END  */
#line 4423 "CParse/parser.y"
                                    {
                 top = Copy(Getattr((yyvsp[-1].p),"type"));
		 Delete((yyvsp[-1].p));
               }
#line 8552 "CParse/parser.c"
    break;

  case 4: /* program: PARSETYPE error  */
#line 4427 "CParse/parser.y"
                                 {
                 top = 0;
               }
#line 8560 "CParse/parser.c"
    break;

  case 5: /* program: PARSEPARM parm END  */
#line 4430 "CParse/parser.y"
                                    {
                 top = (yyvsp[-1].p);
               }
#line 8568 "CParse/parser.c"
    break;

  case 6: /* program: PARSEPARM error  */
#line 4433 "CParse/parser.y"
                                 {
                 top = 0;
               }
#line 8576 "CParse/parser.c"
    break;

  case 7: /* program: PARSEPARMS LPAREN parms RPAREN END  */
#line 4436 "CParse/parser.y"
                                                    {
                 top = (yyvsp[-2].pl);
               }
#line 8584 "CParse/parser.c"
    break;

  case 8: /* program: PARSEPARMS error  */
#line 4439 "CParse/parser.y"
                                  {
                 top = 0;
               }
#line 8592 "CParse/parser.c"
    break;

  case 9: /* interface: interface declaration  */
#line 4444 "CParse/parser.y"
                                           {  
                   /* add declaration to end of linked list (the declaration isn't always a single declaration, sometimes it is a linked list itself) */
                   if (currentDeclComment != NULL) {
		     set_comment((yyvsp[0].node), currentDeclComment);
		     currentDeclComment = NULL;
                   }                                      
                   appendChild((yyvsp[-1].node),(yyvsp[0].node));
                   (yyval.node) = (yyvsp[-1].node);
               }
#line 8606 "CParse/parser.c"
    break;

  case 10: /* interface: interface DOXYGENSTRING  */
#line 4453 "CParse/parser.y"
                                             {
		   Delete(currentDeclComment);
                   currentDeclComment = (yyvsp[0].str); 
                   (yyval.node) = (yyvsp[-1].node);
               }
#line 8616 "CParse/parser.c"
    break;

  case 11: /* interface: interface DOXYGENPOSTSTRING  */
#line 4458 "CParse/parser.y"
                                                 {
                   Node *node = lastChild((yyvsp[-1].node));
                   if (node) {
                     set_comment(node, (yyvsp[0].str));
		   } else {
		     Delete((yyvsp[0].str));
		   }
                   (yyval.node) = (yyvsp[-1].node);
               }
#line 8630 "CParse/parser.c"
    break;

  case 12: /* interface: %empty  */
#line 4467 "CParse/parser.y"
                        {
                   (yyval.node) = new_node("top");
               }
#line 8638 "CParse/parser.c"
    break;

  case 16: /* declaration: SEMI  */
#line 4475 "CParse/parser.y"
                      { (yyval.node) = 0; }
#line 8644 "CParse/parser.c"
    break;

  case 17: /* declaration: error  */
#line 4476 "CParse/parser.y"
                       {
		  if (cparse_unknown_directive) {
		      Swig_error(cparse_file, cparse_line, "Unknown directive '%s'.\n", cparse_unknown_directive);
		  } else {
		      Swig_error(cparse_file, cparse_line, "Syntax error in input(1).\n");
		  }
		  Exit(EXIT_FAILURE);
               }
#line 8657 "CParse/parser.c"
    break;

  case 18: /* declaration: c_constructor_decl  */
#line 4485 "CParse/parser.y"
                                    { 
                  if ((yyval.node)) {
   		      add_symbols((yyval.node));
                  }
                  (yyval.node) = (yyvsp[0].node); 
	       }
#line 8668 "CParse/parser.c"
    break;

  case 19: /* declaration: error CONVERSIONOPERATOR  */
#line 4501 "CParse/parser.y"
                                          {
                  (yyval.node) = 0;
		  Delete((yyvsp[0].str));
                  skip_decl();
               }
#line 8678 "CParse/parser.c"
    break;

  case 39: /* $@1: %empty  */
#line 4537 "CParse/parser.y"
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
#line 8724 "CParse/parser.c"
    break;

  case 40: /* extend_directive: EXTEND options classkeyopt idcolon LBRACE $@1 cpp_members RBRACE  */
#line 4577 "CParse/parser.y"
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
#line 8766 "CParse/parser.c"
    break;

  case 41: /* apply_directive: APPLY typemap_parm LBRACE tm_list RBRACE  */
#line 4620 "CParse/parser.y"
                                                           {
                    (yyval.node) = new_node("apply");
                    Setattr((yyval.node),"pattern",Getattr((yyvsp[-3].p),"pattern"));
		    appendChild((yyval.node),(yyvsp[-1].p));
               }
#line 8776 "CParse/parser.c"
    break;

  case 42: /* clear_directive: CLEAR tm_list SEMI  */
#line 4630 "CParse/parser.y"
                                     {
		 (yyval.node) = new_node("clear");
		 appendChild((yyval.node),(yyvsp[-1].p));
               }
#line 8785 "CParse/parser.c"
    break;

  case 43: /* constant_directive: CONSTANT identifier EQUAL definetype SEMI  */
#line 4644 "CParse/parser.y"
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
#line 8820 "CParse/parser.c"
    break;

  case 44: /* constant_directive: CONSTANT type declarator def_args SEMI  */
#line 4674 "CParse/parser.y"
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
#line 8848 "CParse/parser.c"
    break;

  case 45: /* constant_directive: CONSTANT type direct_declarator LPAREN parms RPAREN cv_ref_qualifier def_args SEMI  */
#line 4699 "CParse/parser.y"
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
#line 8871 "CParse/parser.c"
    break;

  case 46: /* constant_directive: CONSTANT error SEMI  */
#line 4717 "CParse/parser.y"
                                     {
		 Swig_warning(WARN_PARSE_BAD_VALUE,cparse_file,cparse_line,"Bad constant value (ignored).\n");
		 (yyval.node) = 0;
	       }
#line 8880 "CParse/parser.c"
    break;

  case 47: /* constant_directive: CONSTANT error END  */
#line 4721 "CParse/parser.y"
                                    {
		 Swig_error(cparse_file,cparse_line,"Missing semicolon (';') after %%constant.\n");
		 Exit(EXIT_FAILURE);
	       }
#line 8889 "CParse/parser.c"
    break;

  case 48: /* echo_directive: ECHO HBLOCK  */
#line 4732 "CParse/parser.y"
                             {
		 char temp[64];
		 Replace((yyvsp[0].str),"$file",cparse_file, DOH_REPLACE_ANY);
		 snprintf(temp, sizeof(temp),"%d", cparse_line);
		 Replace((yyvsp[0].str),"$line",temp,DOH_REPLACE_ANY);
		 Printf(stderr,"%s\n", (yyvsp[0].str));
		 Delete((yyvsp[0].str));
                 (yyval.node) = 0;
	       }
#line 8903 "CParse/parser.c"
    break;

  case 49: /* echo_directive: ECHO string  */
#line 4741 "CParse/parser.y"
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
#line 8918 "CParse/parser.c"
    break;

  case 50: /* stringtype: string LBRACE parm RBRACE  */
#line 4754 "CParse/parser.y"
                                          {		 
                 (yyval.node) = NewHash();
                 Setattr((yyval.node),"value",(yyvsp[-3].str));
		 Setattr((yyval.node),"type",Getattr((yyvsp[-1].p),"type"));
               }
#line 8928 "CParse/parser.c"
    break;

  case 51: /* fname: string  */
#line 4761 "CParse/parser.y"
                       {
                 (yyval.node) = NewHash();
                 Setattr((yyval.node),"value",(yyvsp[0].str));
              }
#line 8937 "CParse/parser.c"
    break;

  case 53: /* fragment_directive: FRAGMENT LPAREN fname COMMA kwargs RPAREN HBLOCK  */
#line 4776 "CParse/parser.y"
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
#line 8952 "CParse/parser.c"
    break;

  case 54: /* fragment_directive: FRAGMENT LPAREN fname COMMA kwargs RPAREN LBRACE  */
#line 4786 "CParse/parser.y"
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
#line 8972 "CParse/parser.c"
    break;

  case 55: /* fragment_directive: FRAGMENT LPAREN fname RPAREN SEMI  */
#line 4801 "CParse/parser.y"
                                                     {
		   (yyval.node) = new_node("fragment");
		   Setattr((yyval.node),"value",Getattr((yyvsp[-2].node),"value"));
		   Setattr((yyval.node),"type",Getattr((yyvsp[-2].node),"type"));
		   Setattr((yyval.node),"emitonly","1");
		 }
#line 8983 "CParse/parser.c"
    break;

  case 56: /* @2: %empty  */
#line 4814 "CParse/parser.y"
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
#line 8998 "CParse/parser.c"
    break;

  case 57: /* include_directive: includetype options string BEGINFILE @2 interface ENDOFFILE  */
#line 4823 "CParse/parser.y"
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
#line 9053 "CParse/parser.c"
    break;

  case 58: /* includetype: INCLUDE  */
#line 4875 "CParse/parser.y"
                         { (yyval.includetype) = INCLUDE_INCLUDE; }
#line 9059 "CParse/parser.c"
    break;

  case 59: /* includetype: IMPORT  */
#line 4876 "CParse/parser.y"
                         { (yyval.includetype) = INCLUDE_IMPORT; ++import_mode;}
#line 9065 "CParse/parser.c"
    break;

  case 60: /* inline_directive: INLINE HBLOCK  */
#line 4883 "CParse/parser.y"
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
#line 9088 "CParse/parser.c"
    break;

  case 61: /* inline_directive: INLINE LBRACE  */
#line 4901 "CParse/parser.y"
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
#line 9115 "CParse/parser.c"
    break;

  case 62: /* insert_directive: HBLOCK  */
#line 4935 "CParse/parser.y"
                          {
                 (yyval.node) = new_node("insert");
		 Setattr((yyval.node),"code",(yyvsp[0].str));
		 Delete((yyvsp[0].str));
	       }
#line 9125 "CParse/parser.c"
    break;

  case 63: /* insert_directive: INSERT LPAREN idstring RPAREN string  */
#line 4940 "CParse/parser.y"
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
#line 9140 "CParse/parser.c"
    break;

  case 64: /* insert_directive: INSERT LPAREN idstring RPAREN HBLOCK  */
#line 4950 "CParse/parser.y"
                                                      {
		 (yyval.node) = new_node("insert");
		 Setattr((yyval.node),"section",(yyvsp[-2].id));
		 Setattr((yyval.node),"code",(yyvsp[0].str));
		 Delete((yyvsp[0].str));
               }
#line 9151 "CParse/parser.c"
    break;

  case 65: /* insert_directive: INSERT LPAREN idstring RPAREN LBRACE  */
#line 4956 "CParse/parser.y"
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
#line 9167 "CParse/parser.c"
    break;

  case 66: /* module_directive: MODULE options idstring  */
#line 4974 "CParse/parser.y"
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
#line 9208 "CParse/parser.c"
    break;

  case 67: /* native_directive: NATIVE LPAREN identifier RPAREN storage_class identifier SEMI  */
#line 5017 "CParse/parser.y"
                                                                                                  {
                 (yyval.node) = new_node("native");
		 Setattr((yyval.node),"name",(yyvsp[-4].id));
		 Setattr((yyval.node),"wrap:name",(yyvsp[-1].id));
		 Delete((yyvsp[-2].str));
	         add_symbols((yyval.node));
	       }
#line 9220 "CParse/parser.c"
    break;

  case 68: /* native_directive: NATIVE LPAREN identifier RPAREN storage_class type declarator SEMI  */
#line 5024 "CParse/parser.y"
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
#line 9243 "CParse/parser.c"
    break;

  case 69: /* pragma_directive: PRAGMA pragma_lang identifier EQUAL pragma_arg  */
#line 5051 "CParse/parser.y"
                                                                  {
                 (yyval.node) = new_node("pragma");
		 Setattr((yyval.node),"lang",(yyvsp[-3].id));
		 Setattr((yyval.node),"name",(yyvsp[-2].id));
		 Setattr((yyval.node),"value",(yyvsp[0].str));
	       }
#line 9254 "CParse/parser.c"
    break;

  case 70: /* pragma_directive: PRAGMA pragma_lang identifier  */
#line 5057 "CParse/parser.y"
                                              {
		(yyval.node) = new_node("pragma");
		Setattr((yyval.node),"lang",(yyvsp[-1].id));
		Setattr((yyval.node),"name",(yyvsp[0].id));
	      }
#line 9264 "CParse/parser.c"
    break;

  case 73: /* pragma_lang: LPAREN identifier RPAREN  */
#line 5068 "CParse/parser.y"
                                         { (yyval.id) = (yyvsp[-1].id); }
#line 9270 "CParse/parser.c"
    break;

  case 74: /* pragma_lang: %empty  */
#line 5069 "CParse/parser.y"
                       { (yyval.id) = "swig"; }
#line 9276 "CParse/parser.c"
    break;

  case 75: /* rename_directive: rename_namewarn declarator idstring SEMI  */
#line 5076 "CParse/parser.y"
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
#line 9327 "CParse/parser.c"
    break;

  case 76: /* rename_directive: rename_namewarn LPAREN kwargs RPAREN declarator cpp_const SEMI  */
#line 5122 "CParse/parser.y"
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
#line 9378 "CParse/parser.c"
    break;

  case 77: /* rename_directive: rename_namewarn LPAREN kwargs RPAREN string SEMI  */
#line 5168 "CParse/parser.y"
                                                                 {
		if ((yyvsp[-5].intvalue)) {
		  Swig_name_rename_add(Namespaceprefix,(yyvsp[-1].str),0,(yyvsp[-3].node),0);
		} else {
		  Swig_name_namewarn_add(Namespaceprefix,(yyvsp[-1].str),0,(yyvsp[-3].node));
		}
		(yyval.node) = 0;
		scanner_clear_rename();
              }
#line 9392 "CParse/parser.c"
    break;

  case 78: /* rename_namewarn: RENAME  */
#line 5179 "CParse/parser.y"
                         {
		    (yyval.intvalue) = 1;
                }
#line 9400 "CParse/parser.c"
    break;

  case 79: /* rename_namewarn: NAMEWARN  */
#line 5182 "CParse/parser.y"
                           {
                    (yyval.intvalue) = 0;
                }
#line 9408 "CParse/parser.c"
    break;

  case 80: /* feature_directive: FEATURE LPAREN idstring featattr RPAREN declarator cpp_const stringbracesemi  */
#line 5209 "CParse/parser.y"
                                                                                                 {
                    String *val = (yyvsp[0].str) ? NewString((yyvsp[0].str)) : NewString("1");
                    new_feature((yyvsp[-5].id), val, (yyvsp[-4].node), (yyvsp[-2].decl).id, (yyvsp[-2].decl).type, (yyvsp[-2].decl).parms, (yyvsp[-1].dtype).qualifier);
                    (yyval.node) = 0;
                    scanner_clear_rename();
                  }
#line 9419 "CParse/parser.c"
    break;

  case 81: /* feature_directive: FEATURE LPAREN idstring COMMA stringnum featattr RPAREN declarator cpp_const SEMI  */
#line 5215 "CParse/parser.y"
                                                                                                      {
                    String *val = Len((yyvsp[-5].str)) ? (yyvsp[-5].str) : 0;
                    new_feature((yyvsp[-7].id), val, (yyvsp[-4].node), (yyvsp[-2].decl).id, (yyvsp[-2].decl).type, (yyvsp[-2].decl).parms, (yyvsp[-1].dtype).qualifier);
                    (yyval.node) = 0;
                    scanner_clear_rename();
                  }
#line 9430 "CParse/parser.c"
    break;

  case 82: /* feature_directive: FEATURE LPAREN idstring featattr RPAREN stringbracesemi  */
#line 5223 "CParse/parser.y"
                                                                            {
                    String *val = (yyvsp[0].str) ? NewString((yyvsp[0].str)) : NewString("1");
                    new_feature((yyvsp[-3].id), val, (yyvsp[-2].node), 0, 0, 0, 0);
                    (yyval.node) = 0;
                    scanner_clear_rename();
                  }
#line 9441 "CParse/parser.c"
    break;

  case 83: /* feature_directive: FEATURE LPAREN idstring COMMA stringnum featattr RPAREN SEMI  */
#line 5229 "CParse/parser.y"
                                                                                 {
                    String *val = Len((yyvsp[-3].str)) ? (yyvsp[-3].str) : 0;
                    new_feature((yyvsp[-5].id), val, (yyvsp[-2].node), 0, 0, 0, 0);
                    (yyval.node) = 0;
                    scanner_clear_rename();
                  }
#line 9452 "CParse/parser.c"
    break;

  case 85: /* stringbracesemi: SEMI  */
#line 5238 "CParse/parser.y"
                       { (yyval.str) = 0; }
#line 9458 "CParse/parser.c"
    break;

  case 86: /* stringbracesemi: PARMS LPAREN parms RPAREN SEMI  */
#line 5239 "CParse/parser.y"
                                                 { (yyval.str) = (yyvsp[-2].pl); }
#line 9464 "CParse/parser.c"
    break;

  case 87: /* featattr: COMMA idstring EQUAL stringnum featattr  */
#line 5242 "CParse/parser.y"
                                                              {
		  (yyval.node) = NewHash();
		  Setattr((yyval.node),"name",(yyvsp[-3].id));
		  Setattr((yyval.node),"value",(yyvsp[-1].str));
		  if ((yyvsp[0].node)) set_nextSibling((yyval.node), (yyvsp[0].node));
		}
#line 9475 "CParse/parser.c"
    break;

  case 88: /* featattr: %empty  */
#line 5248 "CParse/parser.y"
                         {
		  (yyval.node) = 0;
		}
#line 9483 "CParse/parser.c"
    break;

  case 89: /* varargs_directive: VARARGS LPAREN varargs_parms RPAREN declarator cpp_const SEMI  */
#line 5255 "CParse/parser.y"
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
#line 9523 "CParse/parser.c"
    break;

  case 91: /* varargs_parms: NUM_INT COMMA parm  */
#line 5292 "CParse/parser.y"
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
#line 9552 "CParse/parser.c"
    break;

  case 92: /* typemap_directive: TYPEMAP LPAREN typemap_type RPAREN tm_list stringbrace  */
#line 5326 "CParse/parser.y"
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
#line 9576 "CParse/parser.c"
    break;

  case 93: /* typemap_directive: TYPEMAP LPAREN typemap_type RPAREN tm_list SEMI  */
#line 5345 "CParse/parser.y"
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
#line 9591 "CParse/parser.c"
    break;

  case 94: /* typemap_directive: TYPEMAP LPAREN typemap_type RPAREN tm_list EQUAL typemap_parm SEMI  */
#line 5355 "CParse/parser.y"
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
#line 9607 "CParse/parser.c"
    break;

  case 95: /* typemap_type: kwargs  */
#line 5370 "CParse/parser.y"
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
#line 9632 "CParse/parser.c"
    break;

  case 96: /* tm_list: tm_list_builder  */
#line 5392 "CParse/parser.y"
                                 {
		 (yyval.p) = (yyvsp[0].pbuilder).parms;
	       }
#line 9640 "CParse/parser.c"
    break;

  case 97: /* tm_list_builder: typemap_parm  */
#line 5397 "CParse/parser.y"
                              {
                 (yyval.pbuilder).parms = (yyval.pbuilder).last = (yyvsp[0].p);
	       }
#line 9648 "CParse/parser.c"
    break;

  case 98: /* tm_list_builder: tm_list_builder COMMA typemap_parm  */
#line 5400 "CParse/parser.y"
                                                        {
		 // Build a linked list in the order specified, but avoiding
		 // a right recursion rule because "Right recursion uses up
		 // space on the Bison stack in proportion to the number of
		 // elements in the sequence".
		 set_nextSibling((yyvsp[-2].pbuilder).last, (yyvsp[0].p));
		 (yyval.pbuilder).parms = (yyvsp[-2].pbuilder).parms;
		 (yyval.pbuilder).last = (yyvsp[0].p);
	       }
#line 9662 "CParse/parser.c"
    break;

  case 99: /* typemap_parm: type plain_declarator  */
#line 5411 "CParse/parser.y"
                                       {
                  Parm *parm;
		  swig4ada_note_a_typemap_for((yyvsp[-1].type));     /* swig4ada */
		  SwigType_push((yyvsp[-1].type),(yyvsp[0].decl).type);
		  (yyval.p) = new_node("typemapitem");
		  parm = NewParmWithoutFileLineInfo((yyvsp[-1].type),(yyvsp[0].decl).id);
		  Setattr((yyval.p),"pattern",parm);
		  Setattr((yyval.p),"parms", (yyvsp[0].decl).parms);
		  Delete(parm);
		  /*		  $$ = NewParmWithoutFileLineInfo($type,$plain_declarator.id);
				  Setattr($$,"parms",$plain_declarator.parms); */
                }
#line 9679 "CParse/parser.c"
    break;

  case 100: /* typemap_parm: LPAREN parms RPAREN  */
#line 5423 "CParse/parser.y"
                                     {
                  (yyval.p) = new_node("typemapitem");
		  Setattr((yyval.p),"pattern",(yyvsp[-1].pl));
		  /*		  Setattr($$,"multitype",$parms); */
               }
#line 9689 "CParse/parser.c"
    break;

  case 101: /* typemap_parm: LPAREN parms RPAREN LPAREN parms RPAREN  */
#line 5428 "CParse/parser.y"
                                                                      {
		 (yyval.p) = new_node("typemapitem");
		 Setattr((yyval.p),"pattern", (yyvsp[-4].pl));
		 /*                 Setattr($$,"multitype",$in); */
		 Setattr((yyval.p),"parms",(yyvsp[-1].pl));
               }
#line 9700 "CParse/parser.c"
    break;

  case 102: /* types_directive: TYPES LPAREN parms RPAREN stringbracesemi  */
#line 5441 "CParse/parser.y"
                                                            {
                   (yyval.node) = new_node("types");
		   Setattr((yyval.node),"parms",(yyvsp[-2].pl));
                   if ((yyvsp[0].str))
		     Setattr((yyval.node),"convcode",NewString((yyvsp[0].str)));
               }
#line 9711 "CParse/parser.c"
    break;

  case 103: /* template_directive: SWIGTEMPLATE LPAREN idstringopt RPAREN idcolonnt LESSTHAN valparms GREATERTHAN SEMI  */
#line 5453 "CParse/parser.y"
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

		  if (symname)     /* swig4ada */
		    swig4ada_follow_an_alias((yyvsp[-4].str), &(yyvsp[-2].p));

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
#line 9998 "CParse/parser.c"
    break;

  case 104: /* warn_directive: WARN string  */
#line 5741 "CParse/parser.y"
                             {
		  Swig_warning(0,cparse_file, cparse_line,"%s\n", (yyvsp[0].str));
		  (yyval.node) = 0;
               }
#line 10007 "CParse/parser.c"
    break;

  case 105: /* c_declaration: c_decl  */
#line 5751 "CParse/parser.y"
                         {
                    (yyval.node) = (yyvsp[0].node); 
                    if ((yyval.node)) {
   		      add_symbols((yyval.node));
                      default_arguments((yyval.node));
   	            }
                }
#line 10019 "CParse/parser.c"
    break;

  case 109: /* $@3: %empty  */
#line 5764 "CParse/parser.y"
                                       {
		  if (Strcmp((yyvsp[-1].str),"C") == 0) {
		    cparse_externc = 1;
		  }
		}
#line 10029 "CParse/parser.c"
    break;

  case 110: /* c_declaration: EXTERN string LBRACE $@3 interface RBRACE  */
#line 5768 "CParse/parser.y"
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
#line 10073 "CParse/parser.c"
    break;

  case 111: /* c_declaration: cpp_lambda_decl  */
#line 5807 "CParse/parser.y"
                                  {
		  (yyval.node) = (yyvsp[0].node);
		  SWIG_WARN_NODE_BEGIN((yyval.node));
		  Swig_warning(WARN_CPP11_LAMBDA, cparse_file, cparse_line, "Lambda expressions and closures are not fully supported yet.\n");
		  SWIG_WARN_NODE_END((yyval.node));
		}
#line 10084 "CParse/parser.c"
    break;

  case 112: /* c_declaration: USING idcolon EQUAL type plain_declarator SEMI  */
#line 5813 "CParse/parser.y"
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
#line 10108 "CParse/parser.c"
    break;

  case 113: /* $@4: %empty  */
#line 5832 "CParse/parser.y"
                                                                                         {
		  template_parameters = (yyvsp[-3].tparms);     /* swig4ada: as in 'cpp_template_decl'. */
		}
#line 10116 "CParse/parser.c"
    break;

  case 114: /* c_declaration: TEMPLATE LESSTHAN template_parms GREATERTHAN requires_clause_opt USING $@4 idcolon EQUAL type plain_declarator SEMI  */
#line 5834 "CParse/parser.y"
                                                           {
		  template_parameters = currentOuterClass ? Getattr(currentOuterClass, "template_parameters") : 0;
		  /* Convert alias template to a "template" typedef statement */
		  (yyval.node) = new_node("template");
		  Setattr((yyval.node),"type",(yyvsp[-2].type));
		  Setattr((yyval.node),"storage","typedef");
		  Setattr((yyval.node),"name",(yyvsp[-4].str));
		  if ((yyvsp[-1].decl).parms)     /* swig4ada: an alias of a function type, as above. */
		    SwigType_add_function((yyvsp[-1].decl).type, (yyvsp[-1].decl).parms);
		  Setattr((yyval.node),"decl",(yyvsp[-1].decl).type);
		  Setattr((yyval.node),"templateparms",(yyvsp[-9].tparms));
		  Setattr((yyval.node),"templatetype","cdecl");
		  SetFlag((yyval.node),"aliastemplate");
		  Swig_symbol_alias_type = Swig_cparse_template_alias;     /* swig4ada: and an instance of it is the type which it is. */
		  if (currentOuterClass)
		    Setattr((yyval.node),"ada:outer_parameters",Getattr(currentOuterClass, "template_parameters"));
		  if ((yyvsp[-7].node))
		    Setattr((yyval.node), "constraint", (yyvsp[-7].node));
		  add_symbols((yyval.node));
		}
#line 10141 "CParse/parser.c"
    break;

  case 116: /* c_decl: storage_class type declarator cpp_const initializer c_decl_tail  */
#line 5861 "CParse/parser.y"
                                                                          {
	      String *decl = (yyvsp[-3].decl).type;
              (yyval.node) = new_node("cdecl");
	      swig4ada_typedef_is_noexcept((yyvsp[-5].str), (yyvsp[-3].decl).type, (yyvsp[-2].dtype).nexcept, &(yyvsp[-2].dtype).qualifier);     /* swig4ada */
	      decl = swig4ada_qualified_declarator((yyvsp[-3].decl).type, &(yyvsp[-2].dtype).qualifier, &(yyvsp[-2].dtype).refqualifier);     /* swig4ada */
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
	      swig4ada_take_value_in_braces((yyval.node), (yyvsp[0].node));     /* swig4ada */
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

	      (yyvsp[0].node) = swig4ada_less_definitions((yyvsp[0].node));     /* swig4ada */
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
#line 10248 "CParse/parser.c"
    break;

  case 117: /* c_decl: storage_class type declarator cpp_const EQUAL error SEMI  */
#line 5963 "CParse/parser.y"
                                                                      {
	      String *decl = (yyvsp[-4].decl).type;
	      (yyval.node) = new_node("cdecl");
	      decl = swig4ada_qualified_declarator((yyvsp[-4].decl).type, &(yyvsp[-3].dtype).qualifier, &(yyvsp[-3].dtype).refqualifier);     /* swig4ada */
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
#line 10298 "CParse/parser.c"
    break;

  case 118: /* c_decl: storage_class idcolon AUTO declarator cpp_const ARROW cpp_trailing_rettype virt_specifier_seq_opt initializer c_decl_tail  */
#line 6013 "CParse/parser.y"
                                                                                                                                       {
              Node *atom;
              (yyval.node) = new_node("cdecl");
	      (yyvsp[-6].decl).type = swig4ada_qualified_declarator((yyvsp[-6].decl).type, &(yyvsp[-5].dtype).qualifier, &(yyvsp[-5].dtype).refqualifier);     /* swig4ada */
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
#line 10365 "CParse/parser.c"
    break;

  case 119: /* c_decl: storage_class auto_type declarator cpp_const ARROW cpp_trailing_rettype virt_specifier_seq_opt initializer c_decl_tail  */
#line 6077 "CParse/parser.y"
                                                                                                                                    {
              (yyval.node) = new_node("cdecl");
	      (yyvsp[-6].decl).type = swig4ada_qualified_declarator((yyvsp[-6].decl).type, &(yyvsp[-5].dtype).qualifier, &(yyvsp[-5].dtype).refqualifier);     /* swig4ada */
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
#line 10430 "CParse/parser.c"
    break;

  case 120: /* c_decl: storage_class auto_type declarator cpp_const LBRACE  */
#line 6144 "CParse/parser.y"
                                                                 {
	      if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);

              (yyval.node) = new_node("cdecl");
	      (yyvsp[-2].decl).type = swig4ada_qualified_declarator((yyvsp[-2].decl).type, &(yyvsp[-1].dtype).qualifier, &(yyvsp[-1].dtype).refqualifier);     /* swig4ada */
	      Setattr((yyval.node), "refqualifier", (yyvsp[-1].dtype).refqualifier);
	      Setattr((yyval.node), "type", NewString("auto"));
	      Setattr((yyval.node), "storage", (yyvsp[-4].str));
	      Setattr((yyval.node), "name", (yyvsp[-2].decl).id);
	      Setattr((yyval.node), "decl", (yyvsp[-2].decl).type);
	      Setattr((yyval.node), "parms", (yyvsp[-2].decl).parms);
	      if (!(yyvsp[-2].decl).have_parms && Len((yyvsp[-2].decl).type) == 0)     /* swig4ada: 'auto size {5};' */
		swig4ada_deduce_from_braces((yyval.node), (yyvsp[-3].str));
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
#line 10478 "CParse/parser.c"
    break;

  case 121: /* c_decl: storage_class idcolon AUTO declarator cpp_const LBRACE  */
#line 6192 "CParse/parser.y"
                                                                    {
	      Node *atom;
	      if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);

              (yyval.node) = new_node("cdecl");
	      (yyvsp[-2].decl).type = swig4ada_qualified_declarator((yyvsp[-2].decl).type, &(yyvsp[-1].dtype).qualifier, &(yyvsp[-1].dtype).refqualifier);     /* swig4ada */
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
#line 10526 "CParse/parser.c"
    break;

  case 122: /* c_decl: storage_class auto_type declarator cpp_const SEMI  */
#line 6239 "CParse/parser.y"
                                                               {
	      (yyval.node) = new_node("cdecl");
	      (yyvsp[-2].decl).type = swig4ada_qualified_declarator((yyvsp[-2].decl).type, &(yyvsp[-1].dtype).qualifier, &(yyvsp[-1].dtype).refqualifier);     /* swig4ada */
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
#line 10570 "CParse/parser.c"
    break;

  case 123: /* c_decl: storage_class auto_type declarator qualifiers_exception_specification EQUAL default_delete SEMI  */
#line 6283 "CParse/parser.y"
                                                                                                             {
	      (yyval.node) = new_node("cdecl");
	      (yyvsp[-4].decl).type = swig4ada_qualified_declarator((yyvsp[-4].decl).type, &(yyvsp[-3].dtype).qualifier, &(yyvsp[-3].dtype).refqualifier);
	      Setattr((yyval.node), "type", NewString("auto"));
	      Setattr((yyval.node), "storage", (yyvsp[-6].str));
	      Setattr((yyval.node), "name", (yyvsp[-4].decl).id);
	      Setattr((yyval.node), "decl", (yyvsp[-4].decl).type);
	      Setattr((yyval.node), "parms", (yyvsp[-4].decl).parms);
	      Setattr((yyval.node), "value", (yyvsp[-1].dtype).val);
	      Delete((yyvsp[-6].str));
	   }
#line 10586 "CParse/parser.c"
    break;

  case 124: /* c_decl: storage_class idcolon AUTO declarator cpp_const SEMI  */
#line 6294 "CParse/parser.y"
                                                                  {
	      Node *atom;
	      (yyval.node) = new_node("cdecl");
	      (yyvsp[-2].decl).type = swig4ada_qualified_declarator((yyvsp[-2].decl).type, &(yyvsp[-1].dtype).qualifier, &(yyvsp[-1].dtype).refqualifier);     /* swig4ada */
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
#line 10632 "CParse/parser.c"
    break;

  case 125: /* c_decl: storage_class auto_type declarator EQUAL definetype SEMI  */
#line 6336 "CParse/parser.y"
                                                                      {
	      (yyval.node) = new_auto_variable((yyvsp[-5].str), (yyvsp[-4].str), &(yyvsp[-3].decl), &(yyvsp[-1].dtype));
	      Delete((yyvsp[-5].str));
	   }
#line 10641 "CParse/parser.c"
    break;

  case 126: /* c_decl: storage_class auto_type declarator EQUAL error SEMI  */
#line 6341 "CParse/parser.y"
                                                                 {
	      (yyval.node) = new_auto_variable((yyvsp[-5].str), (yyvsp[-4].str), &(yyvsp[-3].decl), NULL);
	      Delete((yyvsp[-5].str));
	   }
#line 10650 "CParse/parser.c"
    break;

  case 127: /* auto_type: AUTO  */
#line 6351 "CParse/parser.y"
                      { (yyval.str) = NewStringEmpty(); }
#line 10656 "CParse/parser.c"
    break;

  case 128: /* auto_type: type_qualifier AUTO  */
#line 6352 "CParse/parser.y"
                                     { (yyval.str) = (yyvsp[-1].str); }
#line 10662 "CParse/parser.c"
    break;

  case 129: /* auto_type: AUTO type_qualifier  */
#line 6353 "CParse/parser.y"
                                     { (yyval.str) = (yyvsp[0].str); }
#line 10668 "CParse/parser.c"
    break;

  case 130: /* auto_type: type_qualifier AUTO type_qualifier  */
#line 6354 "CParse/parser.y"
                                                                   {
		  (yyval.str) = (yyvsp[-2].str);
		  Append((yyval.str), (yyvsp[0].str));
	       }
#line 10677 "CParse/parser.c"
    break;

  case 131: /* c_decl_tail: SEMI  */
#line 6362 "CParse/parser.y"
                      { 
                   (yyval.node) = 0;
                   Clear(scanner_ccode); 
               }
#line 10686 "CParse/parser.c"
    break;

  case 132: /* $@5: %empty  */
#line 6366 "CParse/parser.y"
                       {
		 swig4ada_typedef_name++;     /* swig4ada: a further name of the declaration (see 'cparse_attribute'). */
		 swig4ada_asm_name++;         /* swig4ada: and see 'cparse_asm_label'. */
	       }
#line 10695 "CParse/parser.c"
    break;

  case 133: /* c_decl_tail: COMMA $@5 declarator cpp_const initializer c_decl_tail  */
#line 6369 "CParse/parser.y"
                                                                  {
		 (yyval.node) = new_node("cdecl");
		 (yyvsp[-3].decl).type = swig4ada_qualified_declarator((yyvsp[-3].decl).type, &(yyvsp[-2].dtype).qualifier, &(yyvsp[-2].dtype).refqualifier);     /* swig4ada */
		 Setattr((yyval.node),"refqualifier",(yyvsp[-2].dtype).refqualifier);
		 Setattr((yyval.node),"name",(yyvsp[-3].decl).id);
		 Setattr((yyval.node),"decl",(yyvsp[-3].decl).type);
		 Setattr((yyval.node),"parms",(yyvsp[-3].decl).parms);
		 Setattr((yyval.node),"value",(yyvsp[-1].dtype).val);
		 swig4ada_take_value_in_braces((yyval.node), (yyvsp[0].node));     /* swig4ada */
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
#line 10728 "CParse/parser.c"
    break;

  case 134: /* $@6: %empty  */
#line 6397 "CParse/parser.y"
                        {
		 if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
		 cparse_end_of_braces();     /* swig4ada: upstream's rule ends with the closing brace. */
	       }
#line 10737 "CParse/parser.c"
    break;

  case 135: /* c_decl_tail: LBRACE $@6 c_decl_after_braces  */
#line 6400 "CParse/parser.y"
                                     {
		 (yyval.node) = (yyvsp[0].node);
	       }
#line 10745 "CParse/parser.c"
    break;

  case 136: /* c_decl_tail: error  */
#line 6403 "CParse/parser.y"
                       {
		   (yyval.node) = 0;
		   if (yychar == RPAREN) {
		       Swig_error(cparse_file, cparse_line, "Unexpected closing parenthesis (')').\n");
		   } else {
		       Swig_error(cparse_file, cparse_line, "Syntax error - possibly a missing semicolon (';').\n");
		   }
		   Exit(EXIT_FAILURE);
               }
#line 10759 "CParse/parser.c"
    break;

  case 137: /* c_decl_after_braces: END_OF_BRACES  */
#line 6416 "CParse/parser.y"
                                    {
		 (yyval.node) = 0;
	       }
#line 10767 "CParse/parser.c"
    break;

  case 138: /* @7: %empty  */
#line 6419 "CParse/parser.y"
                                      {
		 (yyval.str) = Copy(scanner_ccode);
		 Clear(scanner_ccode);
	       }
#line 10776 "CParse/parser.c"
    break;

  case 139: /* $@8: %empty  */
#line 6422 "CParse/parser.y"
                               {
		 swig4ada_typedef_name++;
		 swig4ada_asm_name++;
	       }
#line 10785 "CParse/parser.c"
    break;

  case 140: /* c_decl_after_braces: BRACES_AND_MORE @7 COMMA $@8 declarator cpp_const initializer c_decl_tail  */
#line 6425 "CParse/parser.y"
                                                                  {
		 (yyval.node) = new_node("cdecl");
		 (yyvsp[-3].decl).type = swig4ada_qualified_declarator((yyvsp[-3].decl).type, &(yyvsp[-2].dtype).qualifier, &(yyvsp[-2].dtype).refqualifier);     /* swig4ada */
		 Setattr((yyval.node),"refqualifier",(yyvsp[-2].dtype).refqualifier);
		 Setattr((yyval.node),"name",(yyvsp[-3].decl).id);
		 Setattr((yyval.node),"decl",(yyvsp[-3].decl).type);
		 Setattr((yyval.node),"parms",(yyvsp[-3].decl).parms);
		 Setattr((yyval.node),"value",(yyvsp[-1].dtype).val);
		 swig4ada_take_value_in_braces((yyval.node), (yyvsp[0].node));     /* swig4ada */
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
		 Setattr((yyval.node),"ada:braces",(yyvsp[-6].str));
	       }
#line 10819 "CParse/parser.c"
    break;

  case 142: /* value_in_brackets: error  */
#line 6459 "CParse/parser.y"
                      {
		(yyval.dtype) = default_dtype;
		(yyval.dtype).type = T_UNKNOWN;
		if (yychar != COMMA)
		  (yyval.dtype).val = Copy((yyvsp[(-1) - (1)].str));     /* An expression which the grammar has not, by its text. */
		if (skip_to_bracket_depth((yyvsp[-1].intvalue)) < 0) Exit(EXIT_FAILURE);
		yyclearin;
		yyerrok;
	      }
#line 10833 "CParse/parser.c"
    break;

  case 144: /* @9: %empty  */
#line 6471 "CParse/parser.y"
                                  {
		(yyval.str) = get_raw_text_balanced('(', ')');
		if (!(yyval.str)) {
		  Swig_error(cparse_file, cparse_line, "Missing ')'. Reached end of input.\n");
		  Exit(EXIT_FAILURE);
		}
		swig4ada_part_the_brackets((yyval.str));
	      }
#line 10846 "CParse/parser.c"
    break;

  case 145: /* @10: %empty  */
#line 6478 "CParse/parser.y"
                                {
		(yyval.intvalue) = bracket_depth();
	      }
#line 10854 "CParse/parser.c"
    break;

  case 146: /* initializer: VALUE_LPAREN @9 @10 value_in_brackets  */
#line 6480 "CParse/parser.y"
                                  {
		(yyval.dtype) = (yyvsp[0].dtype);
		Delete((yyvsp[-2].str));
	      }
#line 10863 "CParse/parser.c"
    break;

  case 147: /* initializer: COLON expr  */
#line 6484 "CParse/parser.y"
                           {
		(yyval.dtype) = default_dtype;
		(yyval.dtype).bitfield = (yyvsp[0].dtype).val;
	      }
#line 10872 "CParse/parser.c"
    break;

  case 148: /* cpp_trailing_rettype: type  */
#line 6499 "CParse/parser.y"
                            {
		(yyval.type) = (yyvsp[0].type);
	      }
#line 10880 "CParse/parser.c"
    break;

  case 149: /* cpp_trailing_rettype: type cpp_trailing_declarator  */
#line 6502 "CParse/parser.y"
                                             {
		(yyval.type) = (yyvsp[-1].type);
		collapse_references((yyval.type), (yyvsp[0].type));
		SwigType_push((yyval.type), (yyvsp[0].type));
		Delete((yyvsp[0].type));
	      }
#line 10891 "CParse/parser.c"
    break;

  case 150: /* cpp_trailing_declarator: pointer  */
#line 6510 "CParse/parser.y"
                                  {
		(yyval.type) = (yyvsp[0].type);
	      }
#line 10899 "CParse/parser.c"
    break;

  case 151: /* cpp_trailing_declarator: pointer AND  */
#line 6513 "CParse/parser.y"
                            {
		(yyval.type) = (yyvsp[-1].type);
		SwigType_add_reference((yyval.type));
	      }
#line 10908 "CParse/parser.c"
    break;

  case 152: /* cpp_trailing_declarator: pointer LAND  */
#line 6517 "CParse/parser.y"
                             {
		(yyval.type) = (yyvsp[-1].type);
		SwigType_add_rvalue_reference((yyval.type));
	      }
#line 10917 "CParse/parser.c"
    break;

  case 153: /* cpp_trailing_declarator: AND  */
#line 6521 "CParse/parser.y"
                    {
		(yyval.type) = NewStringEmpty();
		SwigType_add_reference((yyval.type));
	      }
#line 10926 "CParse/parser.c"
    break;

  case 154: /* cpp_trailing_declarator: LAND  */
#line 6525 "CParse/parser.y"
                     {
		(yyval.type) = NewStringEmpty();
		SwigType_add_rvalue_reference((yyval.type));
	      }
#line 10935 "CParse/parser.c"
    break;

  case 155: /* cpp_trailing_declarator: direct_abstract_declarator  */
#line 6529 "CParse/parser.y"
                                           {
		(yyval.type) = (yyvsp[0].decl).type;
	      }
#line 10943 "CParse/parser.c"
    break;

  case 156: /* cpp_trailing_declarator: pointer direct_abstract_declarator  */
#line 6532 "CParse/parser.y"
                                                   {
		(yyval.type) = (yyvsp[-1].type);
		SwigType_push((yyval.type), (yyvsp[0].decl).type);
		Delete((yyvsp[0].decl).type);
	      }
#line 10953 "CParse/parser.c"
    break;

  case 157: /* cpp_lambda_decl: storage_class auto_type declarator EQUAL lambda_introducer lambda_template requires_clause_opt LPAREN parms RPAREN lambda_constexpr cpp_const lambda_body lambda_tail  */
#line 6547 "CParse/parser.y"
                                                                                                                                                                                        {
		  (yyval.node) = new_node("lambda");
		  Setattr((yyval.node),"name",(yyvsp[-11].decl).id);
		  Delete((yyvsp[-13].str));
		  add_symbols((yyval.node));
	        }
#line 10964 "CParse/parser.c"
    break;

  case 158: /* cpp_lambda_decl: storage_class auto_type declarator EQUAL lambda_introducer lambda_template requires_clause_opt LPAREN parms RPAREN lambda_constexpr cpp_const ARROW type requires_clause_opt lambda_body lambda_tail  */
#line 6553 "CParse/parser.y"
                                                                                                                                                                                                                       {
		  (yyval.node) = new_node("lambda");
		  Setattr((yyval.node),"name",(yyvsp[-14].decl).id);
		  Delete((yyvsp[-16].str));
		  add_symbols((yyval.node));
		}
#line 10975 "CParse/parser.c"
    break;

  case 159: /* cpp_lambda_decl: storage_class auto_type declarator EQUAL lambda_introducer lambda_template requires_clause_opt lambda_body lambda_tail  */
#line 6559 "CParse/parser.y"
                                                                                                                                         {
		  (yyval.node) = new_node("lambda");
		  Setattr((yyval.node),"name",(yyvsp[-6].decl).id);
		  Delete((yyvsp[-8].str));
		  add_symbols((yyval.node));
		}
#line 10986 "CParse/parser.c"
    break;

  case 163: /* lambda_introducer: LBRACKET  */
#line 6572 "CParse/parser.y"
                             {
		  if (skip_balanced('[',']') < 0) Exit(EXIT_FAILURE);
	        }
#line 10994 "CParse/parser.c"
    break;

  case 164: /* lambda_template: LESSTHAN  */
#line 6577 "CParse/parser.y"
                           {
		  if (skip_balanced('<','>') < 0) Exit(EXIT_FAILURE);
		}
#line 11002 "CParse/parser.c"
    break;

  case 166: /* lambda_body: LBRACE  */
#line 6583 "CParse/parser.y"
                     {
		  if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
		}
#line 11010 "CParse/parser.c"
    break;

  case 168: /* $@11: %empty  */
#line 6588 "CParse/parser.y"
                         {
		  if (skip_balanced('(',')') < 0) Exit(EXIT_FAILURE);
		}
#line 11018 "CParse/parser.c"
    break;

  case 169: /* lambda_tail: LPAREN $@11 SEMI  */
#line 6590 "CParse/parser.y"
                       {
		}
#line 11025 "CParse/parser.c"
    break;

  case 170: /* c_enum_key: ENUM  */
#line 6600 "CParse/parser.y"
                  {
		   (yyval.id) = "enum";
	      }
#line 11033 "CParse/parser.c"
    break;

  case 171: /* c_enum_key: ENUM CLASS  */
#line 6603 "CParse/parser.y"
                           {
		   (yyval.id) = "enum class";
	      }
#line 11041 "CParse/parser.c"
    break;

  case 172: /* c_enum_key: ENUM STRUCT  */
#line 6606 "CParse/parser.y"
                            {
		   (yyval.id) = "enum struct";
	      }
#line 11049 "CParse/parser.c"
    break;

  case 173: /* c_enum_inherit: COLON type_right  */
#line 6615 "CParse/parser.y"
                                  {
                   (yyval.type) = (yyvsp[0].type);
              }
#line 11057 "CParse/parser.c"
    break;

  case 174: /* c_enum_inherit: %empty  */
#line 6618 "CParse/parser.y"
                       { (yyval.type) = 0; }
#line 11063 "CParse/parser.c"
    break;

  case 175: /* c_enum_forward_decl: storage_class c_enum_key ename c_enum_inherit SEMI  */
#line 6625 "CParse/parser.y"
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
#line 11084 "CParse/parser.c"
    break;

  case 176: /* enum_closed: %empty  */
#line 6645 "CParse/parser.y"
                     {
		   swig4ada_closed_enum = 1;
		   swig4ada_in_enum_body = 0;
	      }
#line 11093 "CParse/parser.c"
    break;

  case 177: /* enum_opened: %empty  */
#line 6652 "CParse/parser.y"
                     {
		   swig4ada_in_enum_body = 1;
	      }
#line 11101 "CParse/parser.c"
    break;

  case 178: /* c_enum_decl: storage_class c_enum_key ename c_enum_inherit LBRACE enum_opened enumlist RBRACE enum_closed SEMI  */
#line 6663 "CParse/parser.y"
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
#line 11137 "CParse/parser.c"
    break;

  case 179: /* c_enum_decl: storage_class c_enum_key ename c_enum_inherit LBRACE enum_opened enumlist RBRACE enum_closed storage_after_definition declarator cpp_const initializer c_decl_tail  */
#line 6694 "CParse/parser.y"
                                                                                                                                                                                    {
		 if ((yyvsp[-4].str)) (yyvsp[-13].str) = (yyvsp[-4].str);     /* swig4ada */
		 Node *n;
		 SwigType *ty = 0;
		 String   *unnamed = 0;
		 int       unnamedinstance = 0;
		 int scopedenum = (yyvsp[-11].id) && !Equal((yyvsp[-12].id), "enum");
		 /* swig4ada: the declarator which names the enumeration, where upstream takes the first. */
		 String   *named_by = swig4ada_name_of_a_typedef_enum((yyvsp[-13].str), (yyvsp[-3].decl).id, (yyvsp[-3].decl).type, (yyvsp[0].node));

		 (yyval.node) = new_enum_node((yyvsp[-10].type));
		 swig4ada_take_enum_packing((yyval.node));     /* swig4ada */
		 Setattr((yyval.node),"enumkey",(yyvsp[-12].id));
		 if (scopedenum)
		   SetFlag((yyval.node), "scopedenum");
		 if ((yyvsp[-11].id)) {
		   Setattr((yyval.node),"name",(yyvsp[-11].id));
		   ty = NewStringf("enum %s", (yyvsp[-11].id));
		   if (GetFlag((yyval.node), "ada:const")) {
		     /* swig4ada: a qualifier stood beside the definition (see 'cparse_qualifier'). */
		     Delete(ty);
		     ty = NewStringf("q(const).enum %s", (yyvsp[-11].id));
		     Delattr((yyval.node), "ada:const");
		   }
		 } else if ((yyvsp[-3].decl).id) {
		   unnamed = make_unnamed();
		   ty = NewStringf("enum %s", unnamed);
		   Setattr((yyval.node),"unnamed",unnamed);
                   /* name is not set for unnamed enum instances, e.g. enum { foo } Instance; */
		   if ((yyvsp[-13].str) && Cmp((yyvsp[-13].str),"typedef") == 0) {
		     if (named_by)	/* swig4ada: none where each declarator is a pointer or an array: it has no name then. */
		       Setattr((yyval.node),"name",named_by);
                   } else {
                     unnamedinstance = 1;
                   }
		   Setattr((yyval.node),"storage",(yyvsp[-13].str));
		 }
		 if (named_by) {	/* swig4ada (upstream: 'if ($declarator.id && Cmp($storage_class,"typedef") == 0)', and the first declarator). */
		   Setattr((yyval.node),"tdname",named_by);
                   Setattr((yyval.node),"allows_typedef","1");
                 }
		 appendChild((yyval.node),(yyvsp[-7].node));
		 n = new_node("cdecl");
		 Setattr(n,"type",ty);
		 Setattr(n,"name",(yyvsp[-3].decl).id);
		 Setattr(n,"storage",(yyvsp[-13].str));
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
		     Setattr(p,"storage",(yyvsp[-13].str));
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
                 if (named_by && (yyvsp[-11].id)) {	/* swig4ada (upstream: the first declarator, whatever it declares). */
		   String *name = NewString(named_by);
                   Setattr((yyval.node), "parser:makename", name);
		   Delete(name);
                 }

		 add_symbols((yyval.node));       /* Add enum to tag space */
		 set_nextSibling((yyval.node),n);
		 Delete(n);

		 if (scopedenum) {
		   Swig_symbol_newscope();
		   Swig_symbol_setscopename((yyvsp[-11].id));
		   Delete(Namespaceprefix);
		   Namespaceprefix = Swig_symbol_qualifiedscopename(0);
		 }

		 add_symbols((yyvsp[-7].node));      /* Add enum values to appropriate enum or enum class scope */

		 if (scopedenum) {
		   Setattr((yyval.node),"symtab", Swig_symbol_popscope());
		   Delete(Namespaceprefix);
		   Namespaceprefix = Swig_symbol_qualifiedscopename(0);
		 }

	         add_symbols(n);
		 swig4ada_take_enum_body_constants((yyval.node), (yyvsp[-7].node));     /* swig4ada */
		 Delete((yyvsp[-13].str));
		 Delete(unnamed);
		 Delete(named_by);	/* swig4ada */
	       }
#line 11272 "CParse/parser.c"
    break;

  case 180: /* c_constructor_decl: storage_class type LPAREN parms RPAREN ctor_end  */
#line 6826 "CParse/parser.y"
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
#line 11328 "CParse/parser.c"
    break;

  case 181: /* deduction_guide: storage_class type LPAREN parms RPAREN ARROW type requires_clause_opt SEMI  */
#line 6885 "CParse/parser.y"
                                                                                             {
                    (yyval.node) = 0;
                    Delete((yyvsp[-8].str));
                }
#line 11337 "CParse/parser.c"
    break;

  case 188: /* @12: %empty  */
#line 6909 "CParse/parser.y"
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
#line 11440 "CParse/parser.c"
    break;

  case 189: /* $@13: %empty  */
#line 7006 "CParse/parser.y"
                                          {
		   swig4ada_close_class();     /* swig4ada: the packing which holds at the closing brace. */
               }
#line 11448 "CParse/parser.c"
    break;

  case 190: /* cpp_class_decl: storage_class cpptype idcolon class_virt_specifier_opt inherit LBRACE @12 cpp_members RBRACE $@13 storage_after_definition cpp_opt_declarators  */
#line 7008 "CParse/parser.y"
                                                              {
		   Node *p;
		   SwigType *ty;
		   Symtab *cscope;
		   Node *am = 0;
		   String *scpname = 0;
		   if ((yyvsp[-1].str)) (yyvsp[-11].str) = (yyvsp[-1].str);     /* swig4ada */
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
		   Setattr((yyval.node),"abstracts", pure_abstracts((yyvsp[-4].node)));
		   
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

		   appendChild((yyval.node), (yyvsp[-4].node));
		   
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
		     ty = NewString(Getattr((yyvsp[-5].node), "name"));
		   } else {
		     ty = NewStringf("%s %s", (yyvsp[-10].type), Getattr((yyvsp[-5].node), "name"));
		   }
		   if (GetFlag((yyval.node), "ada:const")) {
		     /* swig4ada: a qualifier stood beside the definition (see 'cparse_qualifier'). */
		     SwigType *constant = NewStringf("q(const).%s", ty);
		     Delete(ty);
		     ty = constant;
		     Delattr((yyval.node), "ada:const");
		   }
		   while (p) {
		     Setattr(p, "storage", (yyvsp[-11].str));
		     Setattr(p, "type" ,ty);
		     if (!cparse_cplusplus && currentOuterClass && (!Getattr(currentOuterClass, "name"))) {
		       SetFlag(p, "hasconsttype");
		     }
		     p = nextSibling(p);
		   }
		   if ((yyvsp[0].node) && Cmp((yyvsp[-11].str),"typedef") == 0)
		     add_typedef_name((yyval.node), (yyvsp[0].node), Getattr((yyvsp[-5].node), "name"), cscope, scpname);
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
		         Swig_warning(WARN_PARSE_NAMED_NESTED_CLASS, cparse_file, cparse_line, "Nested %s not currently supported (%s ignored)\n", (yyvsp[-10].type), SwigType_namestr(Getattr((yyvsp[-5].node), "name")));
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
		       (yyval.node) = nested_forward_declaration((yyvsp[-11].str), (yyvsp[-10].type), Getattr((yyvsp[-5].node), "name"), Copy(Getattr((yyvsp[-5].node), "name")), (yyvsp[0].node));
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
		   Delete((yyvsp[-11].str));
	       }
#line 11641 "CParse/parser.c"
    break;

  case 191: /* @14: %empty  */
#line 7199 "CParse/parser.y"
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
#line 11694 "CParse/parser.c"
    break;

  case 192: /* $@15: %empty  */
#line 7246 "CParse/parser.y"
                                        {
	       swig4ada_close_class();     /* swig4ada: the packing which holds at the closing brace. */
	     }
#line 11702 "CParse/parser.c"
    break;

  case 193: /* cpp_class_decl: storage_class cpptype inherit LBRACE @14 cpp_members RBRACE $@15 storage_after_definition cpp_opt_declarators  */
#line 7248 "CParse/parser.y"
                                                            {
	       String *unnamed;
               List *bases = 0;
	       String *name = 0;
	       Node *n;
	       Symtab *cscope;
	       Classprefix = 0;
	       (void)(yyvsp[-5].node);
	       if ((yyvsp[-1].str)) (yyvsp[-9].str) = (yyvsp[-1].str);     /* swig4ada */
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
	       Setattr((yyval.node),"abstracts", pure_abstracts((yyvsp[-4].node)));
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
			 && (!(GetFlag((yyval.node), "feature:flatnested") || cparse_keep_unnamed_nested) || !((yyvsp[-9].str) && Equal((yyvsp[-9].str), "typedef")))
		       : cparse_keep_unnamed_nested && !n)) {
		 String *name;
		 Node *enumerations = 0;     /* swig4ada: those of the class, and the typedefs of one of C++, which are handed on. */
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
		   if ((yyvsp[-9].str) && Strstr((yyvsp[-9].str), "static"))
		     SetFlag((yyval.node), "unnamed_nested:static");     /* swig4ada: no object of the outer class holds its members. */
		   Setattr((yyval.node), "symtab", Swig_symbol_current());     /* swig4ada: its scope, in which a class within it seeks the types of its members. */
		   Delete(declared);
		   Delete(line);
		   appendChild((yyval.node), (yyvsp[-4].node));
		   if (!cparse_cplusplus)
		     swig4ada_keep_unnamed_members((yyval.node));     /* swig4ada: those within it which a member declares. */
		   enumerations = swig4ada_enumerations_of((yyval.node), cscope);
		   Append(kept, (yyval.node));
		 }
		 name = n ? Copy(Getattr(n, "name")) : 0;
		 (yyval.node) = nested_forward_declaration((yyvsp[-9].str), (yyvsp[-8].type), 0, name, n);
		 if (enumerations) {
		   Swig_symbol_setscope(cscope);
		   Delete(Namespaceprefix);
		   Namespaceprefix = Swig_symbol_qualifiedscopename(0);
		   add_symbols(enumerations);
		   if ((yyval.node))
		     appendSibling((yyval.node), enumerations);
		   else
		     (yyval.node) = enumerations;
		 }
	       } else if (n) {
	         appendSibling((yyval.node),n);
		 /* If a proper typedef name was given, we'll use it to set the scope name */
		 name = try_to_find_a_name_for_unnamed_structure((yyvsp[-9].str), n);
		 if (name) {
		   String *scpname = 0;
		   SwigType *ty;
		   Setattr((yyval.node),"tdname",name);
		   Setattr((yyval.node),"name",name);
		   Swig_symbol_setscopename(name);
		   if ((yyvsp[-7].bases))
		     bases = Swig_make_inherit_list(name,Getattr((yyvsp[-7].bases),"public"),Namespaceprefix);
		   Swig_inherit_base_symbols(bases);

		     /* If a proper name was given, we use that as the typedef, not unnamed */
		   Clear(unnamed);
		   Append(unnamed, name);
		   if (cparse_cplusplus && !cparse_externc) {
		     ty = NewString(name);
		   } else {
		     ty = NewStringf("%s %s", (yyvsp[-8].type),name);
		   }
		   while (n) {
		     Setattr(n,"storage",(yyvsp[-9].str));
		     /* swig4ada: in C a further name of the structure is one of what the typedef names, which need not be what
			'struct name' is ('typedef struct { long b; } node, *node_ptr;' beside 'struct node { int a; };'). */
		     Setattr(n, "type", !cparse_cplusplus && !Equal(Getattr(n, "name"), name) ? name : ty);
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
		     Setattr(n, "storage", (yyvsp[-9].str));
		     n = nextSibling(n);
		   }
		   n = (yyvsp[0].node);
		   Swig_symbol_setscopename("<unnamed>");
		 }
		 appendChild((yyval.node),(yyvsp[-4].node));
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
		 } else if (swig4ada_are_nameless_pointers((yyvsp[-9].str), n)) {     /* swig4ada */
		   Delete(Namespaceprefix);
		   Namespaceprefix = Swig_symbol_qualifiedscopename(0);
		   Delete((yyval.node));
		   (yyval.node) = n;
		   add_symbols(n);
		 } else if (cparse_cplusplus)
		   (yyval.node) = 0; /* ignore unnamed structs for C++ */
		   Delete(unnamed);
	       } else { /* unnamed struct without declarator*/
		 Swig_symbol_popscope();
	         Delete(Namespaceprefix);
		 Namespaceprefix = Swig_symbol_qualifiedscopename(0);
		 add_symbols((yyvsp[-4].node));
		 Delete((yyval.node));
		 (yyval.node) = (yyvsp[-4].node); /* pass member list to outer class/namespace (instead of self)*/
	       }
	       Swig_symbol_setscope(cscope);
	       Delete(Namespaceprefix);
	       Namespaceprefix = Swig_symbol_qualifiedscopename(0);
	       Classprefix = currentOuterClass ? Getattr(currentOuterClass, "Classprefix") : 0;
	       Delete((yyvsp[-9].str));
              }
#line 11889 "CParse/parser.c"
    break;

  case 194: /* storage_after_definition: %empty  */
#line 7434 "CParse/parser.y"
                                  { (yyval.str) = 0; }
#line 11895 "CParse/parser.c"
    break;

  case 195: /* storage_after_definition: STATIC  */
#line 7435 "CParse/parser.y"
                              { (yyval.str) = NewString("static"); }
#line 11901 "CParse/parser.c"
    break;

  case 196: /* storage_after_definition: EXTERN  */
#line 7436 "CParse/parser.y"
                              { (yyval.str) = NewString("extern"); }
#line 11907 "CParse/parser.c"
    break;

  case 197: /* storage_after_definition: TYPEDEF  */
#line 7437 "CParse/parser.y"
                              { (yyval.str) = NewString("typedef"); }
#line 11913 "CParse/parser.c"
    break;

  case 198: /* cpp_opt_declarators: SEMI  */
#line 7440 "CParse/parser.y"
                            { (yyval.node) = 0; }
#line 11919 "CParse/parser.c"
    break;

  case 199: /* cpp_opt_declarators: declarator cpp_const initializer c_decl_tail  */
#line 7441 "CParse/parser.y"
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
#line 11936 "CParse/parser.c"
    break;

  case 200: /* cpp_forward_class_decl: storage_class cpptype idcolon SEMI  */
#line 7458 "CParse/parser.y"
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
#line 11955 "CParse/parser.c"
    break;

  case 201: /* $@16: %empty  */
#line 7478 "CParse/parser.y"
                                                                                     {
		    if (currentOuterClass)
		      Setattr(currentOuterClass, "template_parameters", template_parameters);
		    template_parameters = (yyvsp[-2].tparms);
		    parsing_template_declaration = 1;
		  }
#line 11966 "CParse/parser.c"
    break;

  case 202: /* cpp_template_decl: TEMPLATE LESSTHAN template_parms GREATERTHAN requires_clause_opt $@16 cpp_template_possible  */
#line 7483 "CParse/parser.y"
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
			    if (specialization_parms_len < ParmList_numrequired(primary_templateparms) - has_pack) {
			      /* swig4ada: as where a declaration of the template which gives its defaults was not read. Upstream has it an
				 error, which ended the run, where it reads a full specialization ('template <> struct X<int>') of as few. */
			      SWIG_WARN_NODE_BEGIN((yyval.node));
			      Swig_warning(WARN_PARSE_TEMPLATE_SP_UNDEF, Getfile((yyval.node)), Getline((yyval.node)), "Specialization '%s' has fewer arguments than the template, whose defaults are not known. Ignored.\n", SwigType_namestr(tname));
			      SWIG_WARN_NODE_END((yyval.node));
			      error = 1;
			    }
			    if (!Getattr((yyval.node),"sym:weak")) {
			      Setattr((yyval.node),"sym:typename","1");
			    }
			    Setattr((yyval.node), "primarytemplate", tempn);
			    Setattr((yyval.node), "templateparms", (yyvsp[-4].tparms));
			    Delattr((yyval.node), "specialization");
			    Setattr((yyval.node), "partialspecialization", "1");
			    
			    if (!has_pack && specialization_parms_len > ParmList_len(primary_templateparms)) {
			      Swig_error(Getfile((yyval.node)), Getline((yyval.node)), "Template partial specialization has more arguments than primary template %d %d.\n", specialization_parms_len, ParmList_len(primary_templateparms));
			      
			    } else if (!error) {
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
#line 12211 "CParse/parser.c"
    break;

  case 203: /* cpp_template_decl: TEMPLATE_INSTANCE  */
#line 7727 "CParse/parser.y"
                                    {
		  Swig_warning(WARN_PARSE_EXPLICIT_TEMPLATE, cparse_file, cparse_line, "Explicit template instantiation ignored.\n");
                  (yyval.node) = 0; 
		}
#line 12220 "CParse/parser.c"
    break;

  case 204: /* cpp_template_decl: EXTERN TEMPLATE_INSTANCE  */
#line 7733 "CParse/parser.y"
                                           {
		  Swig_warning(WARN_PARSE_EXTERN_TEMPLATE, cparse_file, cparse_line, "Extern template ignored.\n");
                  (yyval.node) = 0; 
                }
#line 12229 "CParse/parser.c"
    break;

  case 208: /* cpp_template_possible: cpp_template_decl  */
#line 7742 "CParse/parser.y"
                                    {
		  (yyval.node) = 0;
                }
#line 12237 "CParse/parser.c"
    break;

  case 209: /* cpp_template_possible: cpp_lambda_decl  */
#line 7745 "CParse/parser.y"
                                  {     /* swig4ada: 'template <class T> auto f = [] (T a) { ... };', which is passed over as one of no template is. */
		  Swig_warning(WARN_CPP11_LAMBDA, cparse_file, cparse_line, "Lambda expressions and closures are not fully supported yet.\n");
		  (yyval.node) = 0;
                }
#line 12246 "CParse/parser.c"
    break;

  case 214: /* @17: %empty  */
#line 7765 "CParse/parser.y"
                                               {
                  String *text = swig4ada_text_to_semicolon();
                  (yyval.node) = Constraint_new_atom("expression");
                  Setattr((yyval.node), "value", text);
                  Delete(text);
                }
#line 12257 "CParse/parser.c"
    break;

  case 215: /* cpp_concept_decl: CONCEPT idcolon EQUAL @17 SEMI  */
#line 7770 "CParse/parser.y"
                                   {
                  (yyval.node) = new_node("concept");
                  Setattr((yyval.node), "name", (yyvsp[-3].str));
                  Setattr((yyval.node), "type", NewString("bool"));
                  Setattr((yyval.node), "constraint", (yyvsp[-1].node));
                }
#line 12268 "CParse/parser.c"
    break;

  case 216: /* template_parms: template_parms_builder  */
#line 7778 "CParse/parser.y"
                                        {
		 (yyval.tparms) = (yyvsp[0].pbuilder).parms;
	       }
#line 12276 "CParse/parser.c"
    break;

  case 217: /* template_parms: %empty  */
#line 7781 "CParse/parser.y"
                        {
		 (yyval.tparms) = 0;
	       }
#line 12284 "CParse/parser.c"
    break;

  case 218: /* template_parms_builder: templateparameter  */
#line 7786 "CParse/parser.y"
                                           {
		    (yyval.pbuilder).parms = (yyval.pbuilder).last = (yyvsp[0].p);
		  }
#line 12292 "CParse/parser.c"
    break;

  case 219: /* template_parms_builder: template_parms_builder COMMA templateparameter  */
#line 7789 "CParse/parser.y"
                                                                       {
		    // Build a linked list in the order specified, but avoiding
		    // a right recursion rule because "Right recursion uses up
		    // space on the Bison stack in proportion to the number of
		    // elements in the sequence".
		    set_nextSibling((yyvsp[-2].pbuilder).last, (yyvsp[0].p));
		    (yyval.pbuilder).parms = (yyvsp[-2].pbuilder).parms;
		    (yyval.pbuilder).last = (yyvsp[0].p);
		  }
#line 12306 "CParse/parser.c"
    break;

  case 220: /* templateparameter: templcpptype def_args  */
#line 7800 "CParse/parser.y"
                                          {
		    (yyval.p) = NewParmWithoutFileLineInfo((yyvsp[-1].type), 0);
		    Setfile((yyval.p), cparse_file);
		    Setline((yyval.p), cparse_line);
		    Setattr((yyval.p), "value", (yyvsp[0].dtype).val);
		    if ((yyvsp[0].dtype).stringval) Setattr((yyval.p), "stringval", (yyvsp[0].dtype).stringval);
		    if ((yyvsp[0].dtype).numval) Setattr((yyval.p), "numval", (yyvsp[0].dtype).numval);
		  }
#line 12319 "CParse/parser.c"
    break;

  case 221: /* templateparameter: TEMPLATE LESSTHAN template_parms GREATERTHAN cpptype idcolon def_args  */
#line 7808 "CParse/parser.y"
                                                                                          {
		    (yyval.p) = NewParmWithoutFileLineInfo(NewStringf("template< %s > %s %s", ParmList_str_defaultargs((yyvsp[-4].tparms)), (yyvsp[-2].type), (yyvsp[-1].str)), (yyvsp[-1].str));
		    swig4ada_pack_of_templates((yyval.p));     /* swig4ada: and in the next. */
		    Setfile((yyval.p), cparse_file);
		    Setline((yyval.p), cparse_line);
		    if ((yyvsp[0].dtype).val) {
		      Setattr((yyval.p), "value", (yyvsp[0].dtype).val);
		    }
		  }
#line 12333 "CParse/parser.c"
    break;

  case 222: /* templateparameter: TEMPLATE LESSTHAN template_parms GREATERTHAN cpptype def_args  */
#line 7817 "CParse/parser.y"
                                                                                  {
		    (yyval.p) = NewParmWithoutFileLineInfo(NewStringf("template< %s > %s", ParmList_str_defaultargs((yyvsp[-3].tparms)), (yyvsp[-1].type)), 0);
		    swig4ada_pack_of_templates((yyval.p));
		    Setfile((yyval.p), cparse_file);
		    Setline((yyval.p), cparse_line);
		    if ((yyvsp[0].dtype).val) {
		      Setattr((yyval.p), "value", (yyvsp[0].dtype).val);
		    }
		  }
#line 12347 "CParse/parser.c"
    break;

  case 223: /* templateparameter: parm  */
#line 7826 "CParse/parser.y"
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
#line 12417 "CParse/parser.c"
    break;

  case 224: /* using_declarator: idcolon  */
#line 7897 "CParse/parser.y"
                           {
                  String *uname = Swig_symbol_type_qualify((yyvsp[0].str),0);
                  /* Possible TODO: In testcase using_member_multiple_inherit class Susing3, uname is "Susing1::usingmethod" instead of "Susing2::usingmethod" */
		  String *name = Swig_scopename_last((yyvsp[0].str));
                  (yyval.node) = new_node("using");
		  Setattr((yyval.node),"uname",uname);
		  Setattr((yyval.node),"name", name);
		  Delete(uname);
		  Delete(name);
		  add_symbols((yyval.node));
             }
#line 12433 "CParse/parser.c"
    break;

  case 225: /* using_declarator: using_conversion  */
#line 7908 "CParse/parser.y"
                                {
                  /* Inherited conversion operator, e.g. "using Base::operator int;". */
                  String *uname = Swig_symbol_type_qualify((yyvsp[0].str), 0);
                  String *name = Swig_scopename_last((yyvsp[0].str));
                  (yyval.node) = new_node("using");
                  Setattr((yyval.node), "uname", uname);
                  Setattr((yyval.node), "name", name);
                  Delete(uname);
                  Delete(name);
                  add_symbols((yyval.node));
             }
#line 12449 "CParse/parser.c"
    break;

  case 226: /* using_declarator: idcolon ELLIPSIS  */
#line 7919 "CParse/parser.y"
                                {
                  /* C++17 pack expansion in a using-declaration, e.g. "using Ts::operator()...;" */
                  String *uname = Swig_symbol_type_qualify((yyvsp[-1].str), 0);
                  String *name  = Swig_scopename_last((yyvsp[-1].str));
                  (yyval.node) = new_node("using");
                  Setattr((yyval.node), "uname", uname);
                  Setattr((yyval.node), "name", name);
                  SetFlag((yyval.node), "pack");
                  Delete(uname);
                  Delete(name);
                  add_symbols((yyval.node));
             }
#line 12466 "CParse/parser.c"
    break;

  case 227: /* using_declarator: TYPENAME idcolon  */
#line 7931 "CParse/parser.y"
                                {
		  String *uname = Swig_symbol_type_qualify((yyvsp[0].str),0);
		  String *name = Swig_scopename_last((yyvsp[0].str));
		  (yyval.node) = new_node("using");
		  Setattr((yyval.node),"uname",uname);
		  Setattr((yyval.node),"name", name);
		  Delete(uname);
		  Delete(name);
		  add_symbols((yyval.node));
	     }
#line 12481 "CParse/parser.c"
    break;

  case 228: /* using_declarator: TYPENAME idcolon ELLIPSIS  */
#line 7941 "CParse/parser.y"
                                         {
                  /* C++17 member type pack expansion, e.g. "using typename Ts::type...;" */
                  String *uname = Swig_symbol_type_qualify((yyvsp[-1].str), 0);
                  String *name  = Swig_scopename_last((yyvsp[-1].str));
                  (yyval.node) = new_node("using");
                  Setattr((yyval.node), "uname", uname);
                  Setattr((yyval.node), "name", name);
                  SetFlag((yyval.node), "pack");
                  Delete(uname);
                  Delete(name);
                  add_symbols((yyval.node));
             }
#line 12498 "CParse/parser.c"
    break;

  case 229: /* using_declarators: USING using_declarator  */
#line 7955 "CParse/parser.y"
                                           {
                  (yyval.nodebuilder).node = (yyval.nodebuilder).last = (yyvsp[0].node);
             }
#line 12506 "CParse/parser.c"
    break;

  case 230: /* using_declarators: using_declarators COMMA using_declarator  */
#line 7958 "CParse/parser.y"
                                                            {
                  set_nextSibling((yyvsp[-2].nodebuilder).last, (yyvsp[0].node));
                  set_previousSibling((yyvsp[0].node), (yyvsp[-2].nodebuilder).last);
                  (yyval.nodebuilder).node = (yyvsp[-2].nodebuilder).node;
                  (yyval.nodebuilder).last = (yyvsp[0].node);
             }
#line 12517 "CParse/parser.c"
    break;

  case 231: /* cpp_using_decl: using_declarators SEMI  */
#line 7966 "CParse/parser.y"
                                        {
                  (yyval.node) = (yyvsp[-1].nodebuilder).node;
             }
#line 12525 "CParse/parser.c"
    break;

  case 232: /* cpp_using_decl: USING ENUM idcolon SEMI  */
#line 7969 "CParse/parser.y"
                                       {     /* swig4ada: 'using enum n::colour;', of C++20: a using declaration of each of its literals. */
                  Node *n = Swig_symbol_clookup_resolve_typedef((yyvsp[-1].str), 0);
                  Node *last = 0;
                  (yyval.node) = 0;
                  if (!n || !Equal(nodeType(n), "enum")) {
                    Swig_warning(WARN_PARSE_USING_UNDEF, cparse_file, cparse_line, "Nothing known about '%s'.\n", SwigType_namestr((yyvsp[-1].str)));
                  } else {
                    for (n = firstChild(n); n; n = nextSibling(n)) {
                      String *scope = Swig_symbol_qualified(n);     /* That of the enumeration itself where it has one of its own. */
                      Node *each = new_node("using");
                      String *uname = Len(scope) ? NewStringf("%s::%s", scope, Getattr(n, "name")) : Copy(Getattr(n, "name"));
                      Setattr(each, "uname", uname);
                      Setattr(each, "name", Getattr(n, "name"));
                      add_symbols(each);
                      if (last) {
                        set_nextSibling(last, each);
                        set_previousSibling(each, last);
                      } else
                        (yyval.node) = each;
                      last = each;
                      Delete(uname);
                      Delete(scope);
                    }
                  }
             }
#line 12555 "CParse/parser.c"
    break;

  case 233: /* cpp_using_decl: USING NAMESPACE idcolon SEMI  */
#line 7994 "CParse/parser.y"
                                            {
	       Node *n = Swig_symbol_clookup((yyvsp[-1].str),0);
	       if (!n) {
		 /* swig4ada: a warning, where upstream has an error, as of a 'using' declaration of a name which is not known: the
		    header of the C++ library which declares it is seldom shown ('using namespace std::placeholders;'). */
		 Swig_warning(WARN_PARSE_USING_UNDEF, cparse_file, cparse_line, "Nothing known about namespace '%s'.\n", SwigType_namestr((yyvsp[-1].str)));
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
#line 12591 "CParse/parser.c"
    break;

  case 234: /* using_conversion: using_scope CONVERSIONOPERATOR type  */
#line 8031 "CParse/parser.y"
                                                       {
                  /* The conversion type was re-fed to the scanner and is reparsed here as 'type',
                     but it is already part of the CONVERSIONOPERATOR name, so it is discarded. */
                  (yyval.str) = NewStringf("%s%s", (yyvsp[-2].str), (yyvsp[-1].str));
                  Delete((yyvsp[-2].str));
                  Delete((yyvsp[-1].str));
                  Delete((yyvsp[0].type));
             }
#line 12604 "CParse/parser.c"
    break;

  case 235: /* using_scope: idtemplate DCOLON  */
#line 8041 "CParse/parser.y"
                                 {
                  (yyval.str) = NewStringf("%s::", (yyvsp[-1].str));
                  Delete((yyvsp[-1].str));
             }
#line 12613 "CParse/parser.c"
    break;

  case 236: /* @18: %empty  */
#line 8047 "CParse/parser.y"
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
		if (swig4ada_inline_namespace || swig4ada_inline_seen == 1)     /* swig4ada: 'namespace A::inline B {' has the word within. */
		  SetFlag((yyval.node), "ada:inline_namespace");
		swig4ada_inline_namespace = swig4ada_inline_seen = 0;
             }
#line 12665 "CParse/parser.c"
    break;

  case 237: /* cpp_namespace_decl: NAMESPACE idcolon LBRACE @18 interface RBRACE  */
#line 8093 "CParse/parser.y"
                                      {
		Node *n = (yyvsp[-2].node);
		Node *top_ns = 0;
		do {
		  Setattr(n, "symtab", Swig_symbol_popscope());
		  /* swig4ada: the names of an inline namespace are those of the one around it too, as a using directive has them (see
		     'namespaceDeclaration' of 'typepass.cxx', which says so of the types). */
		  if (GetFlag(n, "ada:inline_namespace") && Getattr(n, "symtab") != Swig_symbol_current())
		    Swig_symbol_inherit(Getattr(n, "symtab"));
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
#line 12689 "CParse/parser.c"
    break;

  case 238: /* @19: %empty  */
#line 8112 "CParse/parser.y"
                                      {
	       Hash *h;
	       swig4ada_inline_namespace = 0;     /* swig4ada: one with no name is seen from the scope around it as it is. */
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
#line 12708 "CParse/parser.c"
    break;

  case 239: /* cpp_namespace_decl: NAMESPACE LBRACE @19 interface RBRACE  */
#line 8125 "CParse/parser.y"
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
#line 12723 "CParse/parser.c"
    break;

  case 240: /* cpp_namespace_decl: NAMESPACE identifier EQUAL idcolon SEMI  */
#line 8135 "CParse/parser.y"
                                                       {
	       /* Namespace alias */
	       Node *n;
	       (yyval.node) = new_node("namespace");
	       Setattr((yyval.node),"name",(yyvsp[-3].id));
	       Setattr((yyval.node),"alias",(yyvsp[-1].str));
	       n = Swig_symbol_clookup((yyvsp[-1].str),0);
	       if (!n) {
		 Swig_warning(WARN_PARSE_USING_UNDEF, cparse_file, cparse_line, "Nothing known about namespace '%s'.\n", SwigType_namestr((yyvsp[-1].str)));     /* swig4ada: likewise. */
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
#line 12753 "CParse/parser.c"
    break;

  case 241: /* cpp_members: cpp_members_builder  */
#line 8162 "CParse/parser.y"
                                  {
		 (yyval.node) = (yyvsp[0].nodebuilder).node;
	       }
#line 12761 "CParse/parser.c"
    break;

  case 242: /* cpp_members: cpp_members_builder DOXYGENSTRING  */
#line 8165 "CParse/parser.y"
                                                   {
		 /* Quietly ignore misplaced doxygen string after a member, like Doxygen does */
		 (yyval.node) = (yyvsp[-1].nodebuilder).node;
		 Delete((yyvsp[0].str));
	       }
#line 12771 "CParse/parser.c"
    break;

  case 243: /* cpp_members: %empty  */
#line 8170 "CParse/parser.y"
                        {
		 (yyval.node) = 0;
	       }
#line 12779 "CParse/parser.c"
    break;

  case 244: /* cpp_members: DOXYGENSTRING  */
#line 8173 "CParse/parser.y"
                               {
		 /* Quietly ignore misplaced doxygen string in empty class, like Doxygen does */
		 (yyval.node) = 0;
		 Delete((yyvsp[0].str));
	       }
#line 12789 "CParse/parser.c"
    break;

  case 245: /* cpp_members: error  */
#line 8178 "CParse/parser.y"
                       {
		 Swig_error(cparse_file, cparse_line, "Syntax error in input(3).\n");
		 Exit(EXIT_FAILURE);
	       }
#line 12798 "CParse/parser.c"
    break;

  case 246: /* cpp_members_builder: cpp_member  */
#line 8184 "CParse/parser.y"
                                 {
	     swig4ada_number_member((yyvsp[0].node));     /* swig4ada */
	     (yyval.nodebuilder).node = (yyval.nodebuilder).last = (yyvsp[0].node);
	   }
#line 12807 "CParse/parser.c"
    break;

  case 247: /* cpp_members_builder: cpp_members_builder cpp_member  */
#line 8188 "CParse/parser.y"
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
#line 12835 "CParse/parser.c"
    break;

  case 249: /* cpp_member_no_dox: cpp_constructor_decl  */
#line 8220 "CParse/parser.y"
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
#line 12857 "CParse/parser.c"
    break;

  case 256: /* cpp_member_no_dox: storage_class idcolon SEMI  */
#line 8243 "CParse/parser.y"
                                          {
		 if ((yyvsp[-2].str) && Strstr((yyvsp[-2].str), "friend"))
		   note_a_friend((yyvsp[-1].str));	/* swig4ada: 'friend Keeper;', which names a class with no key. */
		 (yyval.node) = 0; Delete((yyvsp[-2].str));
	       }
#line 12867 "CParse/parser.c"
    break;

  case 263: /* cpp_member_no_dox: anonymous_bitfield  */
#line 8254 "CParse/parser.y"
                                  { (yyval.node) = 0; }
#line 12873 "CParse/parser.c"
    break;

  case 266: /* cpp_member_no_dox: SEMI  */
#line 8257 "CParse/parser.y"
                    { (yyval.node) = 0; }
#line 12879 "CParse/parser.c"
    break;

  case 268: /* cpp_member: DOXYGENSTRING cpp_member_no_dox  */
#line 8260 "CParse/parser.y"
                                               {
	         (yyval.node) = (yyvsp[0].node);
		 set_comment((yyvsp[0].node), (yyvsp[-1].str));
	     }
#line 12888 "CParse/parser.c"
    break;

  case 269: /* cpp_member: cpp_member_no_dox DOXYGENPOSTSTRING  */
#line 8264 "CParse/parser.y"
                                                   {
	         (yyval.node) = (yyvsp[-1].node);
		 set_comment((yyvsp[-1].node), (yyvsp[0].str));
	     }
#line 12897 "CParse/parser.c"
    break;

  case 270: /* $@20: %empty  */
#line 8268 "CParse/parser.y"
                             {
	       extendmode = 1;
	       if (cplus_mode != CPLUS_PUBLIC) {
		 Swig_error(cparse_file,cparse_line,"%%extend can only be used in a public section\n");
	       }
	     }
#line 12908 "CParse/parser.c"
    break;

  case 271: /* cpp_member: EXTEND LBRACE $@20 cpp_members RBRACE  */
#line 8273 "CParse/parser.y"
                                  {
	       extendmode = 0;
	       (yyval.node) = new_node("extend");
	       mark_nodes_as_extend((yyvsp[-1].node));
	       appendChild((yyval.node), (yyvsp[-1].node));
	     }
#line 12919 "CParse/parser.c"
    break;

  case 272: /* cpp_constructor_decl: storage_class type LPAREN parms RPAREN ctor_end  */
#line 8287 "CParse/parser.y"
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
#line 12960 "CParse/parser.c"
    break;

  case 273: /* cpp_destructor_decl: storage_class NOT idtemplate LPAREN parms RPAREN cpp_vend  */
#line 8327 "CParse/parser.y"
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
		   /* swig4ada: one whose class has a base is virtual where that of the base is, with the word or without it
		      ('~D () override = 0;'), and C++ allows it nowhere else. */
		   if (!(yyvsp[-6].str) && currentOuterClass && Getattr(currentOuterClass, "baselist"))
		     Setattr((yyval.node), "storage", "virtual");
		   else if (!Strstr((yyvsp[-6].str), "virtual"))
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
#line 13006 "CParse/parser.c"
    break;

  case 274: /* cpp_conversion_operator: storage_class CONVERSIONOPERATOR type pointer LPAREN parms RPAREN cpp_vend  */
#line 8372 "CParse/parser.y"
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
#line 13032 "CParse/parser.c"
    break;

  case 275: /* cpp_conversion_operator: storage_class CONVERSIONOPERATOR type AND LPAREN parms RPAREN cpp_vend  */
#line 8393 "CParse/parser.y"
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
#line 13060 "CParse/parser.c"
    break;

  case 276: /* cpp_conversion_operator: storage_class CONVERSIONOPERATOR type LAND LPAREN parms RPAREN cpp_vend  */
#line 8416 "CParse/parser.y"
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
#line 13088 "CParse/parser.c"
    break;

  case 277: /* cpp_conversion_operator: storage_class CONVERSIONOPERATOR type pointer AND LPAREN parms RPAREN cpp_vend  */
#line 8440 "CParse/parser.y"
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
#line 13117 "CParse/parser.c"
    break;

  case 278: /* cpp_conversion_operator: storage_class CONVERSIONOPERATOR type LPAREN parms RPAREN cpp_vend  */
#line 8465 "CParse/parser.y"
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
#line 13143 "CParse/parser.c"
    break;

  case 279: /* cpp_catch_decl: CATCH LPAREN parms RPAREN LBRACE  */
#line 8490 "CParse/parser.y"
                                                  {
                 if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
                 (yyval.node) = 0;
               }
#line 13152 "CParse/parser.c"
    break;

  case 280: /* cpp_static_assert: STATIC_ASSERT LPAREN  */
#line 8498 "CParse/parser.y"
                                         {
                if (skip_balanced('(',')') < 0) Exit(EXIT_FAILURE);
                (yyval.node) = 0;
              }
#line 13161 "CParse/parser.c"
    break;

  case 281: /* cpp_protection_decl: PUBLIC COLON  */
#line 8505 "CParse/parser.y"
                                   { 
                (yyval.node) = new_node("access");
		Setattr((yyval.node),"kind","public");
                cplus_mode = CPLUS_PUBLIC;
              }
#line 13171 "CParse/parser.c"
    break;

  case 282: /* cpp_protection_decl: PRIVATE COLON  */
#line 8512 "CParse/parser.y"
                              { 
                (yyval.node) = new_node("access");
                Setattr((yyval.node),"kind","private");
		cplus_mode = CPLUS_PRIVATE;
	      }
#line 13181 "CParse/parser.c"
    break;

  case 283: /* cpp_protection_decl: PROTECTED COLON  */
#line 8520 "CParse/parser.y"
                                { 
		(yyval.node) = new_node("access");
		Setattr((yyval.node),"kind","protected");
		cplus_mode = CPLUS_PROTECTED;
	      }
#line 13191 "CParse/parser.c"
    break;

  case 294: /* cpp_vend: cpp_const SEMI  */
#line 8543 "CParse/parser.y"
                                { 
                     Clear(scanner_ccode);
                     (yyval.dtype) = (yyvsp[-1].dtype);
               }
#line 13200 "CParse/parser.c"
    break;

  case 295: /* cpp_vend: cpp_const EQUAL definetype SEMI  */
#line 8547 "CParse/parser.y"
                                                 { 
                     Clear(scanner_ccode);
                     (yyval.dtype) = (yyvsp[-3].dtype);
                     (yyval.dtype).val = (yyvsp[-1].dtype).val;
               }
#line 13210 "CParse/parser.c"
    break;

  case 296: /* cpp_vend: cpp_const LBRACE  */
#line 8552 "CParse/parser.y"
                                  { 
                     if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
                     (yyval.dtype) = (yyvsp[-1].dtype);
               }
#line 13219 "CParse/parser.c"
    break;

  case 297: /* anonymous_bitfield: storage_class anon_bitfield_type COLON expr SEMI  */
#line 8559 "CParse/parser.y"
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
#line 13242 "CParse/parser.c"
    break;

  case 301: /* anon_bitfield_type: idcolon  */
#line 8583 "CParse/parser.y"
                         { (yyval.type) = (yyvsp[0].str); }
#line 13248 "CParse/parser.c"
    break;

  case 302: /* storage_class: storage_class_list  */
#line 8589 "CParse/parser.y"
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
		 if ((yyvsp[0].intvalue) & SWIG_STORAGE_CLASS_CONSTEVAL)
		   Append(r, "consteval ");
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
#line 13297 "CParse/parser.c"
    break;

  case 303: /* storage_class: %empty  */
#line 8633 "CParse/parser.y"
                        { (yyval.str) = 0; }
#line 13303 "CParse/parser.c"
    break;

  case 305: /* storage_class_list: storage_class_list storage_class_raw  */
#line 8637 "CParse/parser.y"
                                                          {
		  if ((yyvsp[-1].intvalue) & (yyvsp[0].intvalue)) {
		    Swig_error(cparse_file, cparse_line, "Repeated storage class or type specifier '%s'\n", storage_class_string((yyvsp[0].intvalue)));
		  }
		  (yyval.intvalue) = (yyvsp[-1].intvalue) | (yyvsp[0].intvalue);
	       }
#line 13314 "CParse/parser.c"
    break;

  case 306: /* storage_class_raw: EXTERN  */
#line 8645 "CParse/parser.y"
                            { (yyval.intvalue) = SWIG_STORAGE_CLASS_EXTERN; }
#line 13320 "CParse/parser.c"
    break;

  case 307: /* storage_class_raw: EXTERN string  */
#line 8646 "CParse/parser.y"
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
#line 13335 "CParse/parser.c"
    break;

  case 308: /* storage_class_raw: STATIC  */
#line 8656 "CParse/parser.y"
                        { (yyval.intvalue) = SWIG_STORAGE_CLASS_STATIC; }
#line 13341 "CParse/parser.c"
    break;

  case 309: /* storage_class_raw: TYPEDEF  */
#line 8657 "CParse/parser.y"
                         { (yyval.intvalue) = SWIG_STORAGE_CLASS_TYPEDEF; }
#line 13347 "CParse/parser.c"
    break;

  case 310: /* storage_class_raw: VIRTUAL  */
#line 8658 "CParse/parser.y"
                         { (yyval.intvalue) = SWIG_STORAGE_CLASS_VIRTUAL; }
#line 13353 "CParse/parser.c"
    break;

  case 311: /* storage_class_raw: FRIEND  */
#line 8659 "CParse/parser.y"
                        { (yyval.intvalue) = SWIG_STORAGE_CLASS_FRIEND; }
#line 13359 "CParse/parser.c"
    break;

  case 312: /* storage_class_raw: EXPLICIT  */
#line 8660 "CParse/parser.y"
                          { (yyval.intvalue) = SWIG_STORAGE_CLASS_EXPLICIT; }
#line 13365 "CParse/parser.c"
    break;

  case 313: /* storage_class_raw: CONSTEXPR  */
#line 8661 "CParse/parser.y"
                           { (yyval.intvalue) = SWIG_STORAGE_CLASS_CONSTEXPR; }
#line 13371 "CParse/parser.c"
    break;

  case 314: /* storage_class_raw: CONSTEVAL  */
#line 8662 "CParse/parser.y"
                           { (yyval.intvalue) = SWIG_STORAGE_CLASS_CONSTEVAL; }
#line 13377 "CParse/parser.c"
    break;

  case 315: /* storage_class_raw: THREAD_LOCAL  */
#line 8663 "CParse/parser.y"
                              { (yyval.intvalue) = SWIG_STORAGE_CLASS_THREAD_LOCAL; }
#line 13383 "CParse/parser.c"
    break;

  case 316: /* parms: rawparms  */
#line 8670 "CParse/parser.y"
                          {
                 Parm *p;
		 (yyval.pl) = (yyvsp[0].pl);
		 p = (yyvsp[0].pl);
                 while (p) {
		   Replace(Getattr(p,"type"),"typename ", "", DOH_REPLACE_ANY);
		   p = nextSibling(p);
                 }
               }
#line 13397 "CParse/parser.c"
    break;

  case 317: /* rawparms: parm  */
#line 8682 "CParse/parser.y"
                       { (yyval.pl) = (yyvsp[0].p); }
#line 13403 "CParse/parser.c"
    break;

  case 318: /* rawparms: parm DOXYGENPOSTSTRING  */
#line 8683 "CParse/parser.y"
                                         {
		  set_comment((yyvsp[-1].p), (yyvsp[0].str));
		  (yyval.pl) = (yyvsp[-1].p);
		}
#line 13412 "CParse/parser.c"
    break;

  case 319: /* rawparms: parm DOXYGENSTRING  */
#line 8687 "CParse/parser.y"
                                     {
		  /* Misplaced doxygen string, attach it to previous parameter, like Doxygen does */
		  set_comment((yyvsp[-1].p), (yyvsp[0].str));
		  (yyval.pl) = (yyvsp[-1].p);
		}
#line 13422 "CParse/parser.c"
    break;

  case 320: /* rawparms: parm COMMA parms  */
#line 8692 "CParse/parser.y"
                                   {
		  if ((yyvsp[0].pl)) {
		    set_nextSibling((yyvsp[-2].p), (yyvsp[0].pl));
		  }
		  (yyval.pl) = (yyvsp[-2].p);
		}
#line 13433 "CParse/parser.c"
    break;

  case 321: /* rawparms: parm DOXYGENPOSTSTRING COMMA parms  */
#line 8698 "CParse/parser.y"
                                                     {
		  if ((yyvsp[0].pl)) {
		    set_nextSibling((yyvsp[-3].p), (yyvsp[0].pl));
		  }
		  set_comment((yyvsp[-3].p), (yyvsp[-2].str));
		  (yyval.pl) = (yyvsp[-3].p);
		}
#line 13445 "CParse/parser.c"
    break;

  case 322: /* rawparms: parm COMMA DOXYGENPOSTSTRING parms  */
#line 8705 "CParse/parser.y"
                                                     {
		  if ((yyvsp[0].pl)) {
		    set_nextSibling((yyvsp[-3].p), (yyvsp[0].pl));
		  }
		  set_comment((yyvsp[-3].p), (yyvsp[-1].str));
		  (yyval.pl) = (yyvsp[-3].p);
		}
#line 13457 "CParse/parser.c"
    break;

  case 323: /* rawparms: %empty  */
#line 8712 "CParse/parser.y"
                         {
		  (yyval.pl) = 0;
		}
#line 13465 "CParse/parser.c"
    break;

  case 324: /* parm_no_dox: rawtype parameter_declarator  */
#line 8717 "CParse/parser.y"
                                               {
		   const char *its_name = (yyvsp[0].decl).id;
		   SwigType *written = Copy((yyvsp[-1].type));     /* swig4ada: the type as it is, where what stands in brackets is no name. */
		   SwigType_push(written, (yyvsp[0].decl).type);
		   swig4ada_name_a_parameter_in_brackets((yyvsp[0].decl).type, &(yyvsp[0].decl).id, (yyvsp[0].decl).parms);
                   collapse_references((yyvsp[-1].type),(yyvsp[0].decl).type);
                   SwigType_push((yyvsp[-1].type),(yyvsp[0].decl).type);
		   (yyval.p) = NewParmWithoutFileLineInfo((yyvsp[-1].type),(yyvsp[0].decl).id);
		   Setfile((yyval.p),cparse_file);
		   Setline((yyval.p),cparse_line);
		   if ((yyvsp[0].decl).id != its_name)     /* swig4ada: see 'valparm'. */
		     Setattr((yyval.p), "ada:written", written);
		   Delete(written);
		   if (swig4ada_parm_atomic)	/* swig4ada: see 'cparse_atomic'. */
		     SetFlag((yyval.p), "ada:atomic");
		   if ((yyvsp[0].decl).defarg)
		     Setattr((yyval.p), "value", (yyvsp[0].decl).defarg);
		   if ((yyvsp[0].decl).stringdefarg)
		     Setattr((yyval.p), "stringval", (yyvsp[0].decl).stringdefarg);
		   if ((yyvsp[0].decl).numdefarg)
		     Setattr((yyval.p), "numval", (yyvsp[0].decl).numdefarg);
		}
#line 13492 "CParse/parser.c"
    break;

  case 325: /* parm_no_dox: auto_parameter_type parameter_declarator  */
#line 8739 "CParse/parser.y"
                                                           {
                   /* C++14 generic lambda / C++20 abbreviated function template parm, in any of the spellings of the placeholder, e.g.
                    * 'auto x', 'const auto& x', 'auto const& x', 'Numeric auto x'.  Placed in parm_no_dox rather than type_right so it
                    * does not collide with the 'storage_class auto_type declarator ...' rules. */
                   SwigType *t = (yyvsp[-1].str);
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
#line 13513 "CParse/parser.c"
    break;

  case 326: /* parm_no_dox: auto_parameter_type ELLIPSIS parameter_declarator  */
#line 8755 "CParse/parser.y"
                                                                    {     /* swig4ada: a pack of them, 'template <auto... N>', 'void f (auto const... a);'. */
                   SwigType *t = (yyvsp[-2].str);
                   SwigType_add_variadic(t);
                   SwigType_push(t, (yyvsp[0].decl).type);
                   (yyval.p) = NewParmWithoutFileLineInfo(t, (yyvsp[0].decl).id);
                   Setfile((yyval.p), cparse_file);
                   Setline((yyval.p), cparse_line);
                }
#line 13526 "CParse/parser.c"
    break;

  case 327: /* parm_no_dox: ELLIPSIS  */
#line 8763 "CParse/parser.y"
                           {
		  SwigType *t = NewString("v(...)");
		  (yyval.p) = NewParmWithoutFileLineInfo(t, 0);
		  Setfile((yyval.p),cparse_file);
		  Setline((yyval.p),cparse_line);
		}
#line 13537 "CParse/parser.c"
    break;

  case 328: /* auto_parameter_type: auto_type  */
#line 8774 "CParse/parser.y"
                                {
                   (yyval.str) = NewString("auto");
                   SwigType_push((yyval.str), (yyvsp[0].str));
                }
#line 13546 "CParse/parser.c"
    break;

  case 329: /* auto_parameter_type: idcolon AUTO  */
#line 8778 "CParse/parser.y"
                               {
                   (yyval.str) = NewStringf("auto.c(%s)", (yyvsp[-1].str));
                }
#line 13554 "CParse/parser.c"
    break;

  case 330: /* auto_parameter_type: idcolon AUTO type_qualifier  */
#line 8781 "CParse/parser.y"
                                              {
                   (yyval.str) = NewStringf("auto.c(%s)", (yyvsp[-2].str));
                   SwigType_push((yyval.str), (yyvsp[0].str));
                }
#line 13563 "CParse/parser.c"
    break;

  case 331: /* auto_parameter_type: type_qualifier idcolon AUTO  */
#line 8785 "CParse/parser.y"
                                              {
                   (yyval.str) = NewStringf("auto.c(%s)", (yyvsp[-1].str));
                   SwigType_push((yyval.str), (yyvsp[-2].str));
                }
#line 13572 "CParse/parser.c"
    break;

  case 332: /* auto_parameter_type: type_qualifier idcolon AUTO type_qualifier  */
#line 8789 "CParse/parser.y"
                                                                            {
                   (yyval.str) = NewStringf("auto.c(%s)", (yyvsp[-2].str));
                   SwigType_push((yyval.str), (yyvsp[0].str));
                   SwigType_push((yyval.str), (yyvsp[-3].str));
                }
#line 13582 "CParse/parser.c"
    break;

  case 333: /* parm: parm_no_dox  */
#line 8796 "CParse/parser.y"
                              {
		  (yyval.p) = (yyvsp[0].p);
		  swig4ada_note_a_parameter((yyval.p));     /* swig4ada */
		}
#line 13591 "CParse/parser.c"
    break;

  case 334: /* parm: DOXYGENSTRING parm_no_dox  */
#line 8800 "CParse/parser.y"
                                            {
		  (yyval.p) = (yyvsp[0].p);
		  set_comment((yyvsp[0].p), (yyvsp[-1].str));
		}
#line 13600 "CParse/parser.c"
    break;

  case 335: /* valparms: valparms_builder  */
#line 8806 "CParse/parser.y"
                            {
		 (yyval.p) = (yyvsp[0].pbuilder).parms;
                 for (Parm *p = (yyval.p); p; p = nextSibling(p)) {
		   if (Getattr(p,"type")) {
		     Replace(Getattr(p,"type"),"typename ", "", DOH_REPLACE_ANY);
		   }
                 }
	       }
#line 13613 "CParse/parser.c"
    break;

  case 336: /* valparms: %empty  */
#line 8814 "CParse/parser.y"
                        {
		 (yyval.p) = 0;
	       }
#line 13621 "CParse/parser.c"
    break;

  case 337: /* valparms_builder: valparm  */
#line 8819 "CParse/parser.y"
                           {
		    (yyval.pbuilder).parms = (yyval.pbuilder).last = (yyvsp[0].p);
		  }
#line 13629 "CParse/parser.c"
    break;

  case 338: /* valparms_builder: valparms_builder COMMA valparm  */
#line 8822 "CParse/parser.y"
                                                       {
		    // Build a linked list in the order specified, but avoiding
		    // a right recursion rule because "Right recursion uses up
		    // space on the Bison stack in proportion to the number of
		    // elements in the sequence".
		    set_nextSibling((yyvsp[-2].pbuilder).last, (yyvsp[0].p));
		    (yyval.pbuilder).parms = (yyvsp[-2].pbuilder).parms;
		    (yyval.pbuilder).last = (yyvsp[0].p);
		  }
#line 13643 "CParse/parser.c"
    break;

  case 339: /* valparm: parm  */
#line 8833 "CParse/parser.y"
                      {
		  (yyval.p) = (yyvsp[0].p);
		  /* swig4ada: an argument of a template has no name, so 'void (error_code)' is a function, whatever is known of the word. */
		  if (Getattr((yyvsp[0].p), "ada:written")) {
		    Setattr((yyvsp[0].p), "type", Getattr((yyvsp[0].p), "ada:written"));
		    Delattr((yyvsp[0].p), "ada:written");
		    Delattr((yyvsp[0].p), "name");
		  }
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
#line 13685 "CParse/parser.c"
    break;

  case 340: /* valparm: valexpr  */
#line 8870 "CParse/parser.y"
                         {
                  (yyval.p) = NewParmWithoutFileLineInfo(0,0);
                  Setfile((yyval.p),cparse_file);
		  Setline((yyval.p),cparse_line);
		  Setattr((yyval.p),"value",(yyvsp[0].dtype).val);
		  if ((yyvsp[0].dtype).stringval) Setattr((yyval.p), "stringval", (yyvsp[0].dtype).stringval);
		  if ((yyvsp[0].dtype).numval) Setattr((yyval.p), "numval", (yyvsp[0].dtype).numval);
               }
#line 13698 "CParse/parser.c"
    break;

  case 341: /* valparm: valexpr ELLIPSIS  */
#line 8878 "CParse/parser.y"
                                  {
		  /* swig4ada: an expression which is expanded for each element of a pack, '(I + 1)...'. */
		  (yyval.p) = NewParmWithoutFileLineInfo(0,0);
		  Setfile((yyval.p),cparse_file);
		  Setline((yyval.p),cparse_line);
		  Setattr((yyval.p),"value",NewStringf("%s...", (yyvsp[-1].dtype).val));
               }
#line 13710 "CParse/parser.c"
    break;

  case 342: /* def_args: EQUAL definetype  */
#line 8887 "CParse/parser.y"
                                  { 
                 (yyval.dtype) = (yyvsp[0].dtype);
               }
#line 13718 "CParse/parser.c"
    break;

  case 343: /* def_args: TYPE_EQUAL type  */
#line 8890 "CParse/parser.y"
                                 {
		 /* swig4ada: the default of a parameter which is a type, with whatever a declarator adds to one ('class P = T *').
		    Upstream reads an expression there, so that a '*' or an '&' was a syntax error. */
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = (yyvsp[0].type);
		 (yyval.dtype).type = T_UNKNOWN;
	       }
#line 13730 "CParse/parser.c"
    break;

  case 344: /* def_args: TYPE_EQUAL type unnamed_declarator  */
#line 8897 "CParse/parser.y"
                                                    {
		 (yyval.dtype) = default_dtype;
		 SwigType_push((yyvsp[-1].type), (yyvsp[0].decl).type);
		 (yyval.dtype).val = (yyvsp[-1].type);
		 (yyval.dtype).type = T_UNKNOWN;
	       }
#line 13741 "CParse/parser.c"
    break;

  case 345: /* def_args: EQUAL definetype LBRACKET  */
#line 8903 "CParse/parser.y"
                                           {
		 if (skip_balanced('[', ']') < 0) Exit(EXIT_FAILURE);
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).type = T_UNKNOWN;
		 (yyval.dtype).val = (yyvsp[-1].dtype).val;
		 Append((yyval.dtype).val, scanner_ccode);
		 Clear(scanner_ccode);
               }
#line 13754 "CParse/parser.c"
    break;

  case 346: /* def_args: EQUAL LBRACE  */
#line 8911 "CParse/parser.y"
                              {
		 if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewString(scanner_ccode);
		 (yyval.dtype).type = T_UNKNOWN;
	       }
#line 13765 "CParse/parser.c"
    break;

  case 347: /* def_args: %empty  */
#line 8917 "CParse/parser.y"
                        {
		 (yyval.dtype) = default_dtype;
                 (yyval.dtype).type = T_UNKNOWN;
               }
#line 13774 "CParse/parser.c"
    break;

  case 348: /* qualified_parameters: LPAREN parms RPAREN qualifiers_exception_specification  */
#line 8924 "CParse/parser.y"
                                                                              {
	      (yyval.decl) = default_decl;
	      (yyval.decl).parms = (yyvsp[-2].pl);
	      (yyval.decl).type = NewStringEmpty();
	      SwigType_add_function((yyval.decl).type, (yyvsp[-2].pl));
	      if ((yyvsp[0].dtype).qualifier)
		SwigType_push((yyval.decl).type, (yyvsp[0].dtype).qualifier);
	      if ((yyvsp[0].dtype).nexcept)
		swig4ada_add_noexcept((yyval.decl).type);
	    }
#line 13789 "CParse/parser.c"
    break;

  case 349: /* parameter_declarator: declarator def_args  */
#line 8936 "CParse/parser.y"
                                           {
                 (yyval.decl) = (yyvsp[-1].decl);
		 (yyval.decl).defarg = (yyvsp[0].dtype).val;
		 (yyval.decl).stringdefarg = (yyvsp[0].dtype).stringval;
		 (yyval.decl).numdefarg = (yyvsp[0].dtype).numval;
            }
#line 13800 "CParse/parser.c"
    break;

  case 350: /* parameter_declarator: unnamed_declarator def_args  */
#line 8942 "CParse/parser.y"
                                          {     /* swig4ada: 'abstract_declarator', of upstream. */
	      (yyval.decl) = (yyvsp[-1].decl);
	      (yyval.decl).defarg = (yyvsp[0].dtype).val;
	      (yyval.decl).stringdefarg = (yyvsp[0].dtype).stringval;
	      (yyval.decl).numdefarg = (yyvsp[0].dtype).numval;
            }
#line 13811 "CParse/parser.c"
    break;

  case 351: /* parameter_declarator: def_args  */
#line 8948 "CParse/parser.y"
                       {
	      (yyval.decl) = default_decl;
	      (yyval.decl).defarg = (yyvsp[0].dtype).val;
	      (yyval.decl).stringdefarg = (yyvsp[0].dtype).stringval;
	      (yyval.decl).numdefarg = (yyvsp[0].dtype).numval;
            }
#line 13822 "CParse/parser.c"
    break;

  case 352: /* parameter_declarator: direct_declarator qualified_parameters def_args  */
#line 8958 "CParse/parser.y"
                                                              {
	      (yyval.decl) = (yyvsp[-2].decl);
	      swig4ada_takes_qualified_parameters((yyval.decl), (yyvsp[-1].decl), (yyvsp[0].dtype));
	    }
#line 13831 "CParse/parser.c"
    break;

  case 353: /* parameter_declarator: pointer notso_direct_declarator qualified_parameters def_args  */
#line 8962 "CParse/parser.y"
                                                                            {
	      (yyval.decl) = (yyvsp[-2].decl);
	      swig4ada_takes_qualified_parameters((yyval.decl), (yyvsp[-1].decl), (yyvsp[0].dtype));
	      swig4ada_declares(&(yyval.decl).type, (yyvsp[-3].type));
	    }
#line 13841 "CParse/parser.c"
    break;

  case 354: /* parameter_declarator: pointer AND notso_direct_declarator qualified_parameters def_args  */
#line 8967 "CParse/parser.y"
                                                                                {
	      (yyval.decl) = (yyvsp[-2].decl);
	      swig4ada_takes_qualified_parameters((yyval.decl), (yyvsp[-1].decl), (yyvsp[0].dtype));
	      SwigType_add_reference((yyvsp[-4].type));
	      swig4ada_declares(&(yyval.decl).type, (yyvsp[-4].type));
	    }
#line 13852 "CParse/parser.c"
    break;

  case 355: /* parameter_declarator: AND notso_direct_declarator qualified_parameters def_args  */
#line 8973 "CParse/parser.y"
                                                                        {
	      SwigType *t = NewStringEmpty();
	      (yyval.decl) = (yyvsp[-2].decl);
	      swig4ada_takes_qualified_parameters((yyval.decl), (yyvsp[-1].decl), (yyvsp[0].dtype));
	      SwigType_add_reference(t);
	      swig4ada_declares(&(yyval.decl).type, t);
	    }
#line 13864 "CParse/parser.c"
    break;

  case 356: /* plain_declarator: declarator  */
#line 8982 "CParse/parser.y"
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
#line 13886 "CParse/parser.c"
    break;

  case 357: /* plain_declarator: unnamed_declarator  */
#line 8999 "CParse/parser.y"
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
#line 13908 "CParse/parser.c"
    break;

  case 358: /* plain_declarator: direct_declarator LPAREN parms RPAREN cv_ref_qualifier  */
#line 9018 "CParse/parser.y"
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
#line 13932 "CParse/parser.c"
    break;

  case 359: /* plain_declarator: %empty  */
#line 9037 "CParse/parser.y"
                     {
	      (yyval.decl) = default_decl;
	    }
#line 13940 "CParse/parser.c"
    break;

  case 360: /* declarator: pointer notso_direct_declarator  */
#line 9042 "CParse/parser.y"
                                              {
              (yyval.decl) = (yyvsp[0].decl);
	      if ((yyval.decl).type) {
		SwigType_push((yyvsp[-1].type),(yyval.decl).type);
		Delete((yyval.decl).type);
	      }
	      (yyval.decl).type = (yyvsp[-1].type);
           }
#line 13953 "CParse/parser.c"
    break;

  case 361: /* declarator: pointer AND notso_direct_declarator  */
#line 9050 "CParse/parser.y"
                                                 {
              (yyval.decl) = (yyvsp[0].decl);
	      SwigType_add_reference((yyvsp[-2].type));
              if ((yyval.decl).type) {
		SwigType_push((yyvsp[-2].type),(yyval.decl).type);
		Delete((yyval.decl).type);
	      }
	      (yyval.decl).type = (yyvsp[-2].type);
           }
#line 13967 "CParse/parser.c"
    break;

  case 362: /* declarator: pointer LAND notso_direct_declarator  */
#line 9059 "CParse/parser.y"
                                                  {
              (yyval.decl) = (yyvsp[0].decl);
	      SwigType_add_rvalue_reference((yyvsp[-2].type));
              if ((yyval.decl).type) {
		SwigType_push((yyvsp[-2].type),(yyval.decl).type);
		Delete((yyval.decl).type);
	      }
	      (yyval.decl).type = (yyvsp[-2].type);
           }
#line 13981 "CParse/parser.c"
    break;

  case 363: /* declarator: direct_declarator  */
#line 9068 "CParse/parser.y"
                               {
              (yyval.decl) = (yyvsp[0].decl);
	      if (!(yyval.decl).type) (yyval.decl).type = NewStringEmpty();
           }
#line 13990 "CParse/parser.c"
    break;

  case 364: /* declarator: AND notso_direct_declarator  */
#line 9072 "CParse/parser.y"
                                         {
	     (yyval.decl) = (yyvsp[0].decl);
	     (yyval.decl).type = NewStringEmpty();
	     SwigType_add_reference((yyval.decl).type);
	     if ((yyvsp[0].decl).type) {
	       SwigType_push((yyval.decl).type,(yyvsp[0].decl).type);
	       Delete((yyvsp[0].decl).type);
	     }
           }
#line 14004 "CParse/parser.c"
    break;

  case 365: /* declarator: LAND notso_direct_declarator  */
#line 9081 "CParse/parser.y"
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
#line 14020 "CParse/parser.c"
    break;

  case 366: /* declarator: further_member_pointer notso_direct_declarator  */
#line 9092 "CParse/parser.y"
                                                            {     /* swig4ada: 'int C::**p', 'int C::* const &p'. */
	     (yyval.decl) = (yyvsp[0].decl);
	     if ((yyval.decl).type) {
	       SwigType_push((yyvsp[-1].type),(yyval.decl).type);
	       Delete((yyval.decl).type);
	     }
	     (yyval.decl).type = (yyvsp[-1].type);
	   }
#line 14033 "CParse/parser.c"
    break;

  case 367: /* declarator: idcolon DSTAR notso_direct_declarator  */
#line 9100 "CParse/parser.y"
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
#line 14049 "CParse/parser.c"
    break;

  case 368: /* declarator: pointer idcolon DSTAR notso_direct_declarator  */
#line 9111 "CParse/parser.y"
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
#line 14066 "CParse/parser.c"
    break;

  case 369: /* declarator: idcolon DSTAR type_qualifier notso_direct_declarator  */
#line 9126 "CParse/parser.y"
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
#line 14083 "CParse/parser.c"
    break;

  case 370: /* declarator: pointer idcolon DSTAR type_qualifier notso_direct_declarator  */
#line 9138 "CParse/parser.y"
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
#line 14101 "CParse/parser.c"
    break;

  case 371: /* declarator: pointer idcolon DSTAR AND notso_direct_declarator  */
#line 9151 "CParse/parser.y"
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
#line 14116 "CParse/parser.c"
    break;

  case 372: /* declarator: idcolon DSTAR AND notso_direct_declarator  */
#line 9161 "CParse/parser.y"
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
#line 14132 "CParse/parser.c"
    break;

  case 373: /* declarator: pointer ELLIPSIS notso_direct_declarator  */
#line 9175 "CParse/parser.y"
                                                       {
              (yyval.decl) = (yyvsp[0].decl);
	      if ((yyval.decl).type) {
		SwigType_push((yyvsp[-2].type),(yyval.decl).type);
		Delete((yyval.decl).type);
	      }
	      (yyval.decl).type = (yyvsp[-2].type);
	      SwigType_add_variadic((yyval.decl).type);
           }
#line 14146 "CParse/parser.c"
    break;

  case 374: /* declarator: pointer AND ELLIPSIS notso_direct_declarator  */
#line 9184 "CParse/parser.y"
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
#line 14161 "CParse/parser.c"
    break;

  case 375: /* declarator: pointer LAND ELLIPSIS notso_direct_declarator  */
#line 9194 "CParse/parser.y"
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
#line 14176 "CParse/parser.c"
    break;

  case 376: /* declarator: AND ELLIPSIS notso_direct_declarator  */
#line 9204 "CParse/parser.y"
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
#line 14191 "CParse/parser.c"
    break;

  case 377: /* declarator: LAND ELLIPSIS notso_direct_declarator  */
#line 9214 "CParse/parser.y"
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
#line 14208 "CParse/parser.c"
    break;

  case 378: /* declarator: idcolon DSTAR ELLIPSIS notso_direct_declarator  */
#line 9226 "CParse/parser.y"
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
#line 14225 "CParse/parser.c"
    break;

  case 379: /* declarator: pointer idcolon DSTAR ELLIPSIS notso_direct_declarator  */
#line 9238 "CParse/parser.y"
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
#line 14243 "CParse/parser.c"
    break;

  case 380: /* declarator: pointer idcolon DSTAR AND ELLIPSIS notso_direct_declarator  */
#line 9251 "CParse/parser.y"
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
#line 14259 "CParse/parser.c"
    break;

  case 381: /* declarator: pointer idcolon DSTAR LAND ELLIPSIS notso_direct_declarator  */
#line 9262 "CParse/parser.y"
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
#line 14275 "CParse/parser.c"
    break;

  case 382: /* declarator: idcolon DSTAR AND ELLIPSIS notso_direct_declarator  */
#line 9273 "CParse/parser.y"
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
#line 14292 "CParse/parser.c"
    break;

  case 383: /* declarator: idcolon DSTAR LAND ELLIPSIS notso_direct_declarator  */
#line 9285 "CParse/parser.y"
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
#line 14309 "CParse/parser.c"
    break;

  case 384: /* notso_direct_declarator: idcolon  */
#line 9299 "CParse/parser.y"
                                  {
                /* Note: This is non-standard C.  Template declarator is allowed to follow an identifier */
		 (yyval.decl) = default_decl;
                 (yyval.decl).id = Char((yyvsp[0].str));
                  }
#line 14319 "CParse/parser.c"
    break;

  case 385: /* notso_direct_declarator: NOT idcolon  */
#line 9304 "CParse/parser.y"
                                {
		  (yyval.decl) = default_decl;
                  (yyval.decl).id = Char(NewStringf("~%s",(yyvsp[0].str)));
                  }
#line 14328 "CParse/parser.c"
    break;

  case 386: /* notso_direct_declarator: LPAREN idcolon RPAREN  */
#line 9310 "CParse/parser.y"
                                         {
		  (yyval.decl) = default_decl;
                  (yyval.decl).id = Char((yyvsp[-1].str));
                  }
#line 14337 "CParse/parser.c"
    break;

  case 387: /* notso_direct_declarator: LPAREN pointer notso_direct_declarator RPAREN  */
#line 9322 "CParse/parser.y"
                                                                      {
		    (yyval.decl) = (yyvsp[-1].decl);
		    if ((yyval.decl).type) {
		      SwigType_push((yyvsp[-2].type),(yyval.decl).type);
		      Delete((yyval.decl).type);
		    }
		    (yyval.decl).type = (yyvsp[-2].type);
                  }
#line 14350 "CParse/parser.c"
    break;

  case 388: /* notso_direct_declarator: LPAREN pointer notso_direct_declarator type_qualifier RPAREN  */
#line 9333 "CParse/parser.y"
                                                                                     {
		    (yyval.decl) = (yyvsp[-2].decl);
		    swig4ada_qualified_function_returns(&(yyval.decl).type, (yyvsp[-1].str), (yyvsp[-3].type));
                  }
#line 14359 "CParse/parser.c"
    break;

  case 389: /* notso_direct_declarator: LPAREN idcolon DSTAR direct_declarator type_qualifier RPAREN  */
#line 9337 "CParse/parser.y"
                                                                                     {
		    SwigType *t = NewStringEmpty();
		    (yyval.decl) = (yyvsp[-2].decl);
		    SwigType_add_memberpointer(t, (yyvsp[-4].str));
		    swig4ada_qualified_function_returns(&(yyval.decl).type, (yyvsp[-1].str), t);
                  }
#line 14370 "CParse/parser.c"
    break;

  case 390: /* notso_direct_declarator: LPAREN AND notso_direct_declarator RPAREN  */
#line 9343 "CParse/parser.y"
                                                                  {
		    SwigType *t = NewStringEmpty();
		    (yyval.decl) = (yyvsp[-1].decl);
		    SwigType_add_reference(t);
		    swig4ada_declares(&(yyval.decl).type, t);
                  }
#line 14381 "CParse/parser.c"
    break;

  case 391: /* notso_direct_declarator: LPAREN AND notso_direct_declarator type_qualifier RPAREN  */
#line 9349 "CParse/parser.y"
                                                                                 {
		    SwigType *t = NewStringEmpty();
		    (yyval.decl) = (yyvsp[-2].decl);
		    SwigType_add_reference(t);
		    swig4ada_qualified_function_returns(&(yyval.decl).type, (yyvsp[-1].str), t);
                  }
#line 14392 "CParse/parser.c"
    break;

  case 392: /* notso_direct_declarator: LPAREN LAND notso_direct_declarator RPAREN  */
#line 9355 "CParse/parser.y"
                                                                   {
		    SwigType *t = NewStringEmpty();
		    (yyval.decl) = (yyvsp[-1].decl);
		    SwigType_add_rvalue_reference(t);
		    swig4ada_declares(&(yyval.decl).type, t);
                  }
#line 14403 "CParse/parser.c"
    break;

  case 393: /* notso_direct_declarator: LPAREN pointer AND notso_direct_declarator type_qualifier RPAREN  */
#line 9361 "CParse/parser.y"
                                                                                         {     /* swig4ada: 'int (*const& get () const) (int);'. */
		    (yyval.decl) = (yyvsp[-2].decl);
		    SwigType_add_reference((yyvsp[-4].type));
		    swig4ada_qualified_function_returns(&(yyval.decl).type, (yyvsp[-1].str), (yyvsp[-4].type));
                  }
#line 14413 "CParse/parser.c"
    break;

  case 394: /* notso_direct_declarator: LPAREN pointer AND notso_direct_declarator RPAREN  */
#line 9366 "CParse/parser.y"
                                                                          {
		    (yyval.decl) = (yyvsp[-1].decl);
		    SwigType_add_reference((yyvsp[-3].type));
		    swig4ada_declares(&(yyval.decl).type, (yyvsp[-3].type));
                  }
#line 14423 "CParse/parser.c"
    break;

  case 395: /* notso_direct_declarator: LPAREN idcolon DSTAR declarator RPAREN  */
#line 9371 "CParse/parser.y"
                                                               {     /* swig4ada: 'declarator', for 'int * (C::**f)'. */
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
#line 14439 "CParse/parser.c"
    break;

  case 396: /* notso_direct_declarator: LPAREN idcolon DSTAR type_qualifier declarator RPAREN  */
#line 9383 "CParse/parser.y"
                                                                              {
		    SwigType *t = NewStringEmpty();
		    (yyval.decl) = (yyvsp[-1].decl);
		    SwigType_add_memberpointer(t,(yyvsp[-4].str));
		    SwigType_push(t, (yyvsp[-2].str));
		    if ((yyval.decl).type) {
		      SwigType_push(t,(yyval.decl).type);
		      Delete((yyval.decl).type);
		    }
		    (yyval.decl).type = t;
		    }
#line 14455 "CParse/parser.c"
    break;

  case 397: /* notso_direct_declarator: LPAREN idcolon DSTAR abstract_declarator RPAREN  */
#line 9394 "CParse/parser.y"
                                                                        {
		    SwigType *t = NewStringEmpty();
		    (yyval.decl) = (yyvsp[-1].decl);
		    SwigType_add_memberpointer(t,(yyvsp[-3].str));
		    if ((yyval.decl).type) {
		      SwigType_push(t,(yyval.decl).type);
		      Delete((yyval.decl).type);
		    }
		    (yyval.decl).type = t;
		    }
#line 14470 "CParse/parser.c"
    break;

  case 398: /* notso_direct_declarator: LPAREN idcolon DSTAR type_qualifier abstract_declarator RPAREN  */
#line 9404 "CParse/parser.y"
                                                                                       {
		    SwigType *t = NewStringEmpty();
		    (yyval.decl) = (yyvsp[-1].decl);
		    SwigType_add_memberpointer(t,(yyvsp[-4].str));
		    SwigType_push(t, (yyvsp[-2].str));
		    if ((yyval.decl).type) {
		      SwigType_push(t,(yyval.decl).type);
		      Delete((yyval.decl).type);
		    }
		    (yyval.decl).type = t;
		    }
#line 14486 "CParse/parser.c"
    break;

  case 399: /* notso_direct_declarator: notso_direct_declarator LBRACKET RBRACKET  */
#line 9415 "CParse/parser.y"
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
#line 14502 "CParse/parser.c"
    break;

  case 400: /* notso_direct_declarator: notso_direct_declarator LBRACKET expr RBRACKET  */
#line 9426 "CParse/parser.y"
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
#line 14518 "CParse/parser.c"
    break;

  case 401: /* notso_direct_declarator: notso_direct_declarator LPAREN parms RPAREN  */
#line 9437 "CParse/parser.y"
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
#line 14540 "CParse/parser.c"
    break;

  case 402: /* direct_declarator: idcolon  */
#line 9456 "CParse/parser.y"
                            {
                /* Note: This is non-standard C.  Template declarator is allowed to follow an identifier */
		 (yyval.decl) = default_decl;
                 (yyval.decl).id = Char((yyvsp[0].str));
                  }
#line 14550 "CParse/parser.c"
    break;

  case 403: /* direct_declarator: NOT idcolon  */
#line 9462 "CParse/parser.y"
                                {
		  (yyval.decl) = default_decl;
                  (yyval.decl).id = Char(NewStringf("~%s",(yyvsp[0].str)));
                  }
#line 14559 "CParse/parser.c"
    break;

  case 404: /* direct_declarator: LPAREN pointer direct_declarator RPAREN  */
#line 9475 "CParse/parser.y"
                                                                {
		    (yyval.decl) = (yyvsp[-1].decl);
		    if ((yyval.decl).type) {
		      SwigType_push((yyvsp[-2].type),(yyval.decl).type);
		      Delete((yyval.decl).type);
		    }
		    (yyval.decl).type = (yyvsp[-2].type);
                  }
#line 14572 "CParse/parser.c"
    break;

  case 405: /* direct_declarator: LPAREN pointer direct_declarator type_qualifier RPAREN  */
#line 9487 "CParse/parser.y"
                                                                               {
		    (yyval.decl) = (yyvsp[-2].decl);
		    swig4ada_qualified_function_returns(&(yyval.decl).type, (yyvsp[-1].str), (yyvsp[-3].type));
                  }
#line 14581 "CParse/parser.c"
    break;

  case 406: /* direct_declarator: LPAREN idcolon DSTAR direct_declarator type_qualifier RPAREN  */
#line 9492 "CParse/parser.y"
                                                                                     {
		    SwigType *t = NewStringEmpty();
		    (yyval.decl) = (yyvsp[-2].decl);
		    SwigType_add_memberpointer(t, (yyvsp[-4].str));
		    swig4ada_qualified_function_returns(&(yyval.decl).type, (yyvsp[-1].str), t);
                  }
#line 14592 "CParse/parser.c"
    break;

  case 407: /* direct_declarator: LPAREN AND direct_declarator RPAREN  */
#line 9498 "CParse/parser.y"
                                                            {     /* swig4ada: a function in the brackets returns the reference ('int (&f ()) [3];'). */
		    SwigType *t = NewStringEmpty();
                    (yyval.decl) = (yyvsp[-1].decl);
		    SwigType_add_reference(t);
		    swig4ada_declares(&(yyval.decl).type, t);
                  }
#line 14603 "CParse/parser.c"
    break;

  case 408: /* direct_declarator: LPAREN pointer AND direct_declarator type_qualifier RPAREN  */
#line 9504 "CParse/parser.y"
                                                                                   {     /* swig4ada: 'int (*const& get () const) (int);'. */
		    (yyval.decl) = (yyvsp[-2].decl);
		    SwigType_add_reference((yyvsp[-4].type));
		    swig4ada_qualified_function_returns(&(yyval.decl).type, (yyvsp[-1].str), (yyvsp[-4].type));
                  }
#line 14613 "CParse/parser.c"
    break;

  case 409: /* direct_declarator: LPAREN pointer AND direct_declarator RPAREN  */
#line 9509 "CParse/parser.y"
                                                                    {     /* swig4ada: 'int (*&r) (int)'. */
		    (yyval.decl) = (yyvsp[-1].decl);
		    SwigType_add_reference((yyvsp[-3].type));
		    swig4ada_declares(&(yyval.decl).type, (yyvsp[-3].type));
                  }
#line 14623 "CParse/parser.c"
    break;

  case 410: /* direct_declarator: LPAREN AND direct_declarator type_qualifier RPAREN  */
#line 9514 "CParse/parser.y"
                                                                           {     /* swig4ada: 'int (&f () const) [3];'. */
		    SwigType *t = NewStringEmpty();
		    (yyval.decl) = (yyvsp[-2].decl);
		    SwigType_add_reference(t);
		    swig4ada_qualified_function_returns(&(yyval.decl).type, (yyvsp[-1].str), t);
                  }
#line 14634 "CParse/parser.c"
    break;

  case 411: /* direct_declarator: LPAREN LAND direct_declarator RPAREN  */
#line 9520 "CParse/parser.y"
                                                             {     /* swig4ada: a function in the brackets returns the reference ('int (&f ()) [3];'). */
		    SwigType *t = NewStringEmpty();
                    (yyval.decl) = (yyvsp[-1].decl);
		    SwigType_add_rvalue_reference(t);
		    swig4ada_declares(&(yyval.decl).type, t);
                  }
#line 14645 "CParse/parser.c"
    break;

  case 412: /* direct_declarator: LPAREN idcolon DSTAR declarator RPAREN  */
#line 9526 "CParse/parser.y"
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
#line 14661 "CParse/parser.c"
    break;

  case 413: /* direct_declarator: LPAREN idcolon DSTAR type_qualifier declarator RPAREN  */
#line 9537 "CParse/parser.y"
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
#line 14678 "CParse/parser.c"
    break;

  case 414: /* direct_declarator: LPAREN idcolon DSTAR abstract_declarator RPAREN  */
#line 9549 "CParse/parser.y"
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
#line 14694 "CParse/parser.c"
    break;

  case 415: /* direct_declarator: LPAREN idcolon DSTAR type_qualifier abstract_declarator RPAREN  */
#line 9560 "CParse/parser.y"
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
#line 14711 "CParse/parser.c"
    break;

  case 416: /* direct_declarator: direct_declarator LBRACKET RBRACKET  */
#line 9572 "CParse/parser.y"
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
#line 14727 "CParse/parser.c"
    break;

  case 417: /* direct_declarator: direct_declarator LBRACKET expr RBRACKET  */
#line 9583 "CParse/parser.y"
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
#line 14743 "CParse/parser.c"
    break;

  case 418: /* direct_declarator: direct_declarator LPAREN parms RPAREN  */
#line 9594 "CParse/parser.y"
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
#line 14765 "CParse/parser.c"
    break;

  case 419: /* direct_declarator: OPERATOR ID LPAREN parms RPAREN  */
#line 9616 "CParse/parser.y"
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
#line 14781 "CParse/parser.c"
    break;

  case 420: /* abstract_declarator: pointer variadic_opt  */
#line 9629 "CParse/parser.y"
                                           {
		    (yyval.decl) = default_decl;
		    (yyval.decl).type = (yyvsp[-1].type);
		    if ((yyvsp[0].intvalue)) SwigType_add_variadic((yyval.decl).type);
                  }
#line 14791 "CParse/parser.c"
    break;

  case 421: /* abstract_declarator: pointer direct_abstract_declarator  */
#line 9634 "CParse/parser.y"
                                                       { 
                     (yyval.decl) = (yyvsp[0].decl);
                     SwigType_push((yyvsp[-1].type),(yyvsp[0].decl).type);
		     (yyval.decl).type = (yyvsp[-1].type);
		     Delete((yyvsp[0].decl).type);
                  }
#line 14802 "CParse/parser.c"
    break;

  case 422: /* abstract_declarator: pointer AND variadic_opt  */
#line 9640 "CParse/parser.y"
                                             {
		    (yyval.decl) = default_decl;
		    (yyval.decl).type = (yyvsp[-2].type);
		    SwigType_add_reference((yyval.decl).type);
		    if ((yyvsp[0].intvalue)) SwigType_add_variadic((yyval.decl).type);
		  }
#line 14813 "CParse/parser.c"
    break;

  case 423: /* abstract_declarator: pointer LAND variadic_opt  */
#line 9646 "CParse/parser.y"
                                              {
		    (yyval.decl) = default_decl;
		    (yyval.decl).type = (yyvsp[-2].type);
		    SwigType_add_rvalue_reference((yyval.decl).type);
		    if ((yyvsp[0].intvalue)) SwigType_add_variadic((yyval.decl).type);
		  }
#line 14824 "CParse/parser.c"
    break;

  case 424: /* abstract_declarator: pointer AND direct_abstract_declarator  */
#line 9652 "CParse/parser.y"
                                                           {
		    (yyval.decl) = (yyvsp[0].decl);
		    SwigType_add_reference((yyvsp[-2].type));
		    if ((yyval.decl).type) {
		      SwigType_push((yyvsp[-2].type),(yyval.decl).type);
		      Delete((yyval.decl).type);
		    }
		    (yyval.decl).type = (yyvsp[-2].type);
                  }
#line 14838 "CParse/parser.c"
    break;

  case 425: /* abstract_declarator: pointer LAND direct_abstract_declarator  */
#line 9661 "CParse/parser.y"
                                                            {
		    (yyval.decl) = (yyvsp[0].decl);
		    SwigType_add_rvalue_reference((yyvsp[-2].type));
		    if ((yyval.decl).type) {
		      SwigType_push((yyvsp[-2].type),(yyval.decl).type);
		      Delete((yyval.decl).type);
		    }
		    (yyval.decl).type = (yyvsp[-2].type);
                  }
#line 14852 "CParse/parser.c"
    break;

  case 427: /* abstract_declarator: AND direct_abstract_declarator  */
#line 9671 "CParse/parser.y"
                                                   {
		    (yyval.decl) = (yyvsp[0].decl);
		    (yyval.decl).type = NewStringEmpty();
		    SwigType_add_reference((yyval.decl).type);
		    if ((yyvsp[0].decl).type) {
		      SwigType_push((yyval.decl).type,(yyvsp[0].decl).type);
		      Delete((yyvsp[0].decl).type);
		    }
                  }
#line 14866 "CParse/parser.c"
    break;

  case 428: /* abstract_declarator: LAND direct_abstract_declarator  */
#line 9680 "CParse/parser.y"
                                                    {
		    (yyval.decl) = (yyvsp[0].decl);
		    (yyval.decl).type = NewStringEmpty();
		    SwigType_add_rvalue_reference((yyval.decl).type);
		    if ((yyvsp[0].decl).type) {
		      SwigType_push((yyval.decl).type,(yyvsp[0].decl).type);
		      Delete((yyvsp[0].decl).type);
		    }
                  }
#line 14880 "CParse/parser.c"
    break;

  case 429: /* abstract_declarator: AND variadic_opt  */
#line 9689 "CParse/parser.y"
                                     {
		    (yyval.decl) = default_decl;
                    (yyval.decl).type = NewStringEmpty();
		    SwigType_add_reference((yyval.decl).type);
		    if ((yyvsp[0].intvalue)) SwigType_add_variadic((yyval.decl).type);
                  }
#line 14891 "CParse/parser.c"
    break;

  case 430: /* abstract_declarator: LAND variadic_opt  */
#line 9695 "CParse/parser.y"
                                      {
		    (yyval.decl) = default_decl;
                    (yyval.decl).type = NewStringEmpty();
		    SwigType_add_rvalue_reference((yyval.decl).type);
		    if ((yyvsp[0].intvalue)) SwigType_add_variadic((yyval.decl).type);
                  }
#line 14902 "CParse/parser.c"
    break;

  case 431: /* abstract_declarator: idcolon DSTAR  */
#line 9701 "CParse/parser.y"
                                  { 
		    (yyval.decl) = default_decl;
		    (yyval.decl).type = NewStringEmpty();
                    SwigType_add_memberpointer((yyval.decl).type,(yyvsp[-1].str));
      	          }
#line 14912 "CParse/parser.c"
    break;

  case 432: /* abstract_declarator: idcolon DSTAR type_qualifier  */
#line 9706 "CParse/parser.y"
                                                 {
		    (yyval.decl) = default_decl;
		    (yyval.decl).type = NewStringEmpty();
		    SwigType_add_memberpointer((yyval.decl).type, (yyvsp[-2].str));
		    SwigType_push((yyval.decl).type, (yyvsp[0].str));
		  }
#line 14923 "CParse/parser.c"
    break;

  case 433: /* abstract_declarator: pointer idcolon DSTAR  */
#line 9712 "CParse/parser.y"
                                          { 
		    (yyval.decl) = default_decl;
		    SwigType *t = NewStringEmpty();
                    (yyval.decl).type = (yyvsp[-2].type);
		    SwigType_add_memberpointer(t,(yyvsp[-1].str));
		    SwigType_push((yyval.decl).type,t);
		    Delete(t);
                  }
#line 14936 "CParse/parser.c"
    break;

  case 434: /* abstract_declarator: pointer idcolon DSTAR direct_abstract_declarator  */
#line 9720 "CParse/parser.y"
                                                                     { 
		    (yyval.decl) = (yyvsp[0].decl);
		    SwigType_add_memberpointer((yyvsp[-3].type),(yyvsp[-2].str));
		    if ((yyval.decl).type) {
		      SwigType_push((yyvsp[-3].type),(yyval.decl).type);
		      Delete((yyval.decl).type);
		    }
		    (yyval.decl).type = (yyvsp[-3].type);
                  }
#line 14950 "CParse/parser.c"
    break;

  case 435: /* direct_abstract_declarator: direct_abstract_declarator LBRACKET RBRACKET  */
#line 9731 "CParse/parser.y"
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
#line 14966 "CParse/parser.c"
    break;

  case 436: /* direct_abstract_declarator: direct_abstract_declarator LBRACKET expr RBRACKET  */
#line 9742 "CParse/parser.y"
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
#line 14982 "CParse/parser.c"
    break;

  case 437: /* direct_abstract_declarator: LBRACKET RBRACKET  */
#line 9753 "CParse/parser.y"
                                      { 
		    (yyval.decl) = default_decl;
		    (yyval.decl).type = NewStringEmpty();
		    SwigType_add_array((yyval.decl).type,"");
                  }
#line 14992 "CParse/parser.c"
    break;

  case 438: /* direct_abstract_declarator: LBRACKET expr RBRACKET  */
#line 9758 "CParse/parser.y"
                                           { 
		    (yyval.decl) = default_decl;
		    (yyval.decl).type = NewStringEmpty();
		    SwigType_add_array((yyval.decl).type,(yyvsp[-1].dtype).val);
		  }
#line 15002 "CParse/parser.c"
    break;

  case 439: /* direct_abstract_declarator: LPAREN abstract_declarator RPAREN  */
#line 9763 "CParse/parser.y"
                                                      {
                    (yyval.decl) = (yyvsp[-1].decl);
		  }
#line 15010 "CParse/parser.c"
    break;

  case 440: /* direct_abstract_declarator: direct_abstract_declarator LPAREN parms RPAREN  */
#line 9766 "CParse/parser.y"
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
#line 15044 "CParse/parser.c"
    break;

  case 441: /* direct_abstract_declarator: direct_abstract_declarator LPAREN parms RPAREN qualifiers_of_a_type  */
#line 9795 "CParse/parser.y"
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
#line 15067 "CParse/parser.c"
    break;

  case 442: /* direct_abstract_declarator: LPAREN parms RPAREN  */
#line 9813 "CParse/parser.y"
                                        {
		    (yyval.decl) = default_decl;
                    (yyval.decl).type = NewStringEmpty();
                    SwigType_add_function((yyval.decl).type,(yyvsp[-1].pl));
		    (yyval.decl).parms = (yyvsp[-1].pl);
		    (yyval.decl).have_parms = 1;
                  }
#line 15079 "CParse/parser.c"
    break;

  case 443: /* direct_abstract_declarator: LPAREN parms RPAREN qualifiers_of_a_type  */
#line 9820 "CParse/parser.y"
                                                             {
		    /* swig4ada: the type of a member function, 'int (int) const'. */
		    (yyval.decl) = default_decl;
                    (yyval.decl).type = NewStringEmpty();
                    SwigType_add_function((yyval.decl).type,(yyvsp[-2].pl));
		    swig4ada_part_the_ref_qualifier((yyvsp[0].dtype).qualifier);
		    SwigType_push((yyval.decl).type, (yyvsp[0].dtype).qualifier);
		    (yyval.decl).parms = (yyvsp[-2].pl);
		    (yyval.decl).have_parms = 1;
                  }
#line 15094 "CParse/parser.c"
    break;

  case 444: /* pointer: pointer STAR type_qualifier  */
#line 9833 "CParse/parser.y"
                                             {
	     (yyval.type) = (yyvsp[-2].type);
             SwigType_add_pointer((yyval.type));
	     SwigType_push((yyval.type),(yyvsp[0].str));
           }
#line 15104 "CParse/parser.c"
    break;

  case 445: /* pointer: pointer STAR  */
#line 9838 "CParse/parser.y"
                              {
	     (yyval.type) = (yyvsp[-1].type);
	     SwigType_add_pointer((yyval.type));
	   }
#line 15113 "CParse/parser.c"
    break;

  case 446: /* pointer: STAR type_qualifier  */
#line 9842 "CParse/parser.y"
                                 {
	     (yyval.type) = NewStringEmpty();
	     SwigType_add_pointer((yyval.type));
	     SwigType_push((yyval.type),(yyvsp[0].str));
           }
#line 15123 "CParse/parser.c"
    break;

  case 447: /* pointer: STAR  */
#line 9847 "CParse/parser.y"
                  {
	     (yyval.type) = NewStringEmpty();
	     SwigType_add_pointer((yyval.type));
           }
#line 15132 "CParse/parser.c"
    break;

  case 448: /* further_member_pointer: idcolon DSTAR member_pointer_tail  */
#line 9857 "CParse/parser.y"
                                                           {
	     (yyval.type) = NewStringEmpty();
	     SwigType_add_memberpointer((yyval.type),(yyvsp[-2].str));
	     SwigType_push((yyval.type),(yyvsp[0].type));
	     Delete((yyvsp[0].type));
           }
#line 15143 "CParse/parser.c"
    break;

  case 449: /* further_member_pointer: pointer idcolon DSTAR member_pointer_tail  */
#line 9863 "CParse/parser.y"
                                                       {
	     (yyval.type) = (yyvsp[-3].type);
	     SwigType_add_memberpointer((yyval.type),(yyvsp[-2].str));
	     SwigType_push((yyval.type),(yyvsp[0].type));
	     Delete((yyvsp[0].type));
           }
#line 15154 "CParse/parser.c"
    break;

  case 451: /* member_pointer_tail: pointer AND  */
#line 9872 "CParse/parser.y"
                         {
	     (yyval.type) = (yyvsp[-1].type);
	     SwigType_add_reference((yyval.type));
           }
#line 15163 "CParse/parser.c"
    break;

  case 452: /* member_pointer_tail: pointer LAND  */
#line 9876 "CParse/parser.y"
                          {
	     (yyval.type) = (yyvsp[-1].type);
	     SwigType_add_rvalue_reference((yyval.type));
           }
#line 15172 "CParse/parser.c"
    break;

  case 453: /* member_pointer_tail: type_qualifier AND  */
#line 9880 "CParse/parser.y"
                                {
	     (yyval.type) = (yyvsp[-1].str);
	     SwigType_add_reference((yyval.type));
           }
#line 15181 "CParse/parser.c"
    break;

  case 454: /* member_pointer_tail: type_qualifier LAND  */
#line 9884 "CParse/parser.y"
                                 {     /* 'int C::* const &&' */
	     (yyval.type) = (yyvsp[-1].str);
	     SwigType_add_rvalue_reference((yyval.type));
           }
#line 15190 "CParse/parser.c"
    break;

  case 455: /* member_pointer_tail: type_qualifier pointer  */
#line 9888 "CParse/parser.y"
                                    {
	     (yyval.type) = (yyvsp[-1].str);
	     SwigType_push((yyval.type),(yyvsp[0].type));
	     Delete((yyvsp[0].type));
           }
#line 15200 "CParse/parser.c"
    break;

  case 456: /* member_pointer_tail: type_qualifier pointer AND  */
#line 9893 "CParse/parser.y"
                                        {
	     (yyval.type) = (yyvsp[-2].str);
	     SwigType_push((yyval.type),(yyvsp[-1].type));
	     SwigType_add_reference((yyval.type));
	     Delete((yyvsp[-1].type));
           }
#line 15211 "CParse/parser.c"
    break;

  case 458: /* unnamed_declarator: direct_abstract_declarator ELLIPSIS  */
#line 9902 "CParse/parser.y"
                                                 {     /* A pack of the types of functions, 'T (int)...'. */
	     (yyval.decl) = (yyvsp[-1].decl);
	     SwigType_add_variadic((yyval.decl).type);
           }
#line 15220 "CParse/parser.c"
    break;

  case 459: /* unnamed_declarator: idcolon DSTAR AND  */
#line 9906 "CParse/parser.y"
                               {     /* 'int C::*&' */
	     (yyval.decl) = default_decl;
	     (yyval.decl).type = NewStringEmpty();
	     SwigType_add_memberpointer((yyval.decl).type,(yyvsp[-2].str));
	     SwigType_add_reference((yyval.decl).type);
           }
#line 15231 "CParse/parser.c"
    break;

  case 460: /* unnamed_declarator: idcolon DSTAR LAND  */
#line 9912 "CParse/parser.y"
                                {     /* 'int C::*&&' */
	     (yyval.decl) = default_decl;
	     (yyval.decl).type = NewStringEmpty();
	     SwigType_add_memberpointer((yyval.decl).type,(yyvsp[-2].str));
	     SwigType_add_rvalue_reference((yyval.decl).type);
           }
#line 15242 "CParse/parser.c"
    break;

  case 461: /* unnamed_declarator: pointer idcolon DSTAR AND  */
#line 9918 "CParse/parser.y"
                                       {
	     (yyval.decl) = default_decl;
	     (yyval.decl).type = (yyvsp[-3].type);
	     SwigType_add_memberpointer((yyval.decl).type,(yyvsp[-2].str));
	     SwigType_add_reference((yyval.decl).type);
           }
#line 15253 "CParse/parser.c"
    break;

  case 462: /* unnamed_declarator: idcolon DSTAR direct_abstract_declarator  */
#line 9924 "CParse/parser.y"
                                                      {     /* 'int C::* [3]' */
	     (yyval.decl) = (yyvsp[0].decl);
	     SwigType *t = NewStringEmpty();
	     SwigType_add_memberpointer(t,(yyvsp[-2].str));
	     SwigType_push(t,(yyval.decl).type);
	     Delete((yyval.decl).type);
	     (yyval.decl).type = t;
           }
#line 15266 "CParse/parser.c"
    break;

  case 463: /* unnamed_declarator: idcolon DSTAR type_qualifier direct_abstract_declarator  */
#line 9932 "CParse/parser.y"
                                                                     {
	     (yyval.decl) = (yyvsp[0].decl);
	     SwigType *t = NewStringEmpty();
	     SwigType_add_memberpointer(t,(yyvsp[-3].str));
	     SwigType_push(t,(yyvsp[-1].str));
	     SwigType_push(t,(yyval.decl).type);
	     Delete((yyval.decl).type);
	     (yyval.decl).type = t;
           }
#line 15280 "CParse/parser.c"
    break;

  case 464: /* unnamed_declarator: further_member_pointer  */
#line 9941 "CParse/parser.y"
                                    {
	     (yyval.decl) = default_decl;
	     (yyval.decl).type = (yyvsp[0].type);
           }
#line 15289 "CParse/parser.c"
    break;

  case 465: /* unnamed_declarator: further_member_pointer direct_abstract_declarator  */
#line 9945 "CParse/parser.y"
                                                               {
	     (yyval.decl) = (yyvsp[0].decl);
	     SwigType_push((yyvsp[-1].type),(yyval.decl).type);
	     Delete((yyval.decl).type);
	     (yyval.decl).type = (yyvsp[-1].type);
           }
#line 15300 "CParse/parser.c"
    break;

  case 467: /* qualifiers_of_a_type: noexcept_of_a_type  */
#line 9957 "CParse/parser.y"
                                    {
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).qualifier = NewStringEmpty();
		  if ((yyvsp[0].intvalue)) swig4ada_add_noexcept((yyval.dtype).qualifier);
	       }
#line 15310 "CParse/parser.c"
    break;

  case 468: /* qualifiers_of_a_type: cv_ref_qualifier noexcept_of_a_type  */
#line 9962 "CParse/parser.y"
                                                     {
		  (yyval.dtype) = (yyvsp[-1].dtype);
		  if ((yyvsp[0].intvalue)) swig4ada_add_noexcept((yyval.dtype).qualifier);
	       }
#line 15319 "CParse/parser.c"
    break;

  case 469: /* noexcept_of_a_type: NOEXCEPT  */
#line 9968 "CParse/parser.y"
                                        { (yyval.intvalue) = 1; }
#line 15325 "CParse/parser.c"
    break;

  case 470: /* noexcept_of_a_type: NOEXCEPT LPAREN expr RPAREN  */
#line 9969 "CParse/parser.y"
                                             { (yyval.intvalue) = (yyvsp[-1].dtype).val && Equal((yyvsp[-1].dtype).val, "true"); }
#line 15331 "CParse/parser.c"
    break;

  case 471: /* cv_ref_qualifier: type_qualifier  */
#line 9973 "CParse/parser.y"
                                  {
		  (yyval.dtype).qualifier = (yyvsp[0].str);
	       }
#line 15339 "CParse/parser.c"
    break;

  case 472: /* cv_ref_qualifier: type_qualifier ref_qualifier  */
#line 9976 "CParse/parser.y"
                                              {
		  (yyval.dtype).qualifier = (yyvsp[-1].str);
		  (yyval.dtype).refqualifier = (yyvsp[0].str);
		  SwigType_push((yyval.dtype).qualifier, (yyvsp[0].str));
	       }
#line 15349 "CParse/parser.c"
    break;

  case 473: /* cv_ref_qualifier: ref_qualifier  */
#line 9981 "CParse/parser.y"
                               {
		  (yyval.dtype).qualifier = NewStringEmpty();
		  (yyval.dtype).refqualifier = (yyvsp[0].str);
		  SwigType_push((yyval.dtype).qualifier, (yyvsp[0].str));
	       }
#line 15359 "CParse/parser.c"
    break;

  case 474: /* ref_qualifier: AND  */
#line 9988 "CParse/parser.y"
                    {
	          (yyval.str) = NewStringEmpty();
	          SwigType_add_reference((yyval.str));
	       }
#line 15368 "CParse/parser.c"
    break;

  case 475: /* ref_qualifier: LAND  */
#line 9992 "CParse/parser.y"
                      {
	          (yyval.str) = NewStringEmpty();
	          SwigType_add_rvalue_reference((yyval.str));
	       }
#line 15377 "CParse/parser.c"
    break;

  case 476: /* type_qualifier: type_qualifier_raw  */
#line 9998 "CParse/parser.y"
                                    {
	          (yyval.str) = NewStringEmpty();
	          if ((yyvsp[0].id)) SwigType_add_qualifier((yyval.str),(yyvsp[0].id));
               }
#line 15386 "CParse/parser.c"
    break;

  case 477: /* type_qualifier: type_qualifier type_qualifier_raw  */
#line 10002 "CParse/parser.y"
                                                       {
		  (yyval.str) = (yyvsp[-1].str);
	          if ((yyvsp[0].id)) SwigType_add_qualifier((yyval.str),(yyvsp[0].id));
               }
#line 15395 "CParse/parser.c"
    break;

  case 478: /* type_qualifier_raw: CONST_QUAL  */
#line 10008 "CParse/parser.y"
                                 { (yyval.id) = "const"; }
#line 15401 "CParse/parser.c"
    break;

  case 479: /* type_qualifier_raw: VOLATILE  */
#line 10009 "CParse/parser.y"
                               { (yyval.id) = "volatile"; }
#line 15407 "CParse/parser.c"
    break;

  case 480: /* type_qualifier_raw: REGISTER  */
#line 10010 "CParse/parser.y"
                               { (yyval.id) = 0; }
#line 15413 "CParse/parser.c"
    break;

  case 481: /* type: rawtype  */
#line 10016 "CParse/parser.y"
                                    {
                   (yyval.type) = (yyvsp[0].type);
                   Replace((yyval.type),"typename ","", DOH_REPLACE_ANY);
                }
#line 15422 "CParse/parser.c"
    break;

  case 482: /* rawtype: type_qualifier type_right  */
#line 10022 "CParse/parser.y"
                                           {
                   (yyval.type) = (yyvsp[0].type);
	           qualify_type((yyval.type),(yyvsp[-1].str));
               }
#line 15431 "CParse/parser.c"
    break;

  case 484: /* rawtype: type_right type_qualifier  */
#line 10027 "CParse/parser.y"
                                           {
		  (yyval.type) = (yyvsp[-1].type);
	          qualify_type((yyval.type),(yyvsp[0].str));
	       }
#line 15440 "CParse/parser.c"
    break;

  case 485: /* rawtype: type_right CONSTEXPR  */
#line 10031 "CParse/parser.y"
                                      {
		  /* swig4ada: the specifiers of a declaration may come in any order, and 'constexpr' after the type is
		     as it is ahead of it. Upstream's grammar has it ahead alone, and took the other for a syntax error,
		     which ended the reading of the header. */
		  (yyval.type) = (yyvsp[-1].type);
		  constexpr_after_type = 1;
	       }
#line 15452 "CParse/parser.c"
    break;

  case 486: /* rawtype: type_qualifier type_right type_qualifier  */
#line 10038 "CParse/parser.y"
                                                                                            {
		  (yyval.type) = (yyvsp[-1].type);
	          qualify_type((yyval.type),(yyvsp[0].str));
	          qualify_type((yyval.type),(yyvsp[-2].str));
	       }
#line 15462 "CParse/parser.c"
    break;

  case 487: /* rawtype: rawtype ELLIPSIS  */
#line 10043 "CParse/parser.y"
                                      {
		  (yyval.type) = (yyvsp[-1].type);
		  SwigType_add_variadic((yyval.type));
	       }
#line 15471 "CParse/parser.c"
    break;

  case 491: /* type_right: c_enum_key idcolon  */
#line 10052 "CParse/parser.y"
                                    { (yyval.type) = NewStringf("enum %s", (yyvsp[0].str)); }
#line 15477 "CParse/parser.c"
    break;

  case 492: /* type_right: idcolon  */
#line 10054 "CParse/parser.y"
                                   {
		  (yyval.type) = (yyvsp[0].str);
               }
#line 15485 "CParse/parser.c"
    break;

  case 493: /* type_right: cpptype idcolon  */
#line 10057 "CParse/parser.y"
                                           {
		 (yyval.type) = NewStringf("%s %s", (yyvsp[-1].type), (yyvsp[0].str));
               }
#line 15493 "CParse/parser.c"
    break;

  case 495: /* type_right: TYPENAME decltype  */
#line 10061 "CParse/parser.y"
                                   { (yyval.type) = (yyvsp[0].type); }
#line 15499 "CParse/parser.c"
    break;

  case 497: /* decltype: decltype_alone NONID DCOLON idtemplatetemplate  */
#line 10067 "CParse/parser.y"
                                                                {
		 (yyval.type) = NewStringf("%s::%s", (yyvsp[-3].type), (yyvsp[0].str));
	       }
#line 15507 "CParse/parser.c"
    break;

  case 498: /* decltype: decltype_alone NONID DCOLON idtemplatetemplate idcolontail  */
#line 10070 "CParse/parser.y"
                                                                            {
		 (yyval.type) = NewStringf("%s::%s%s", (yyvsp[-4].type), (yyvsp[-1].str), (yyvsp[0].str));
		 Delete((yyvsp[0].str));
	       }
#line 15516 "CParse/parser.c"
    break;

  case 499: /* @21: %empty  */
#line 10076 "CParse/parser.y"
                                      {
		 (yyval.str) = get_raw_text_balanced('(', ')');
		 if (!(yyval.str)) {     /* swig4ada: at the line of it, and not at the end of the input. */
		   Swig_error(cparse_file, cparse_line, "Missing ')'. Reached end of input.\n");
		   Exit(EXIT_FAILURE);
		 }
	       }
#line 15528 "CParse/parser.c"
    break;

  case 500: /* @22: %empty  */
#line 10082 "CParse/parser.y"
                                 {
		 (yyval.intvalue) = bracket_depth();     /* swig4ada */
	       }
#line 15536 "CParse/parser.c"
    break;

  case 501: /* decltype_alone: DECLTYPE LPAREN @21 @22 decltypeexpr  */
#line 10084 "CParse/parser.y"
                              {
		 String *expr = (yyvsp[-2].str);
		 if ((yyvsp[0].type)) {
		   (yyval.type) = (yyvsp[0].type);
		 } else if (((yyval.type) = swig4ada_type_of_decltype(expr))) {     /* swig4ada: the type of '*p', 'table [0]', 'p->next'. */
		 } else {
		   swig4ada_part_the_brackets(expr);     /* swig4ada */
		   (yyval.type) = NewStringf("decltype%s", expr);
		   /* expr includes parentheses but don't include them in the warning message. */
		   Delitem(expr, 0);
		   Delitem(expr, DOH_END);
		   Swig_warning(WARN_CPP11_DECLTYPE, cparse_file, cparse_line, "Unable to deduce decltype for '%s'.\n", expr);
		 }
		 Delete(expr);
	       }
#line 15556 "CParse/parser.c"
    break;

  case 502: /* decltypeexpr: expr RPAREN  */
#line 10101 "CParse/parser.y"
                             {
		 /* swig4ada: a text is an array of constant characters, and 'decltype' gives a reference to it. It was taken for a pointer,
		    and the wrapper did not compile. */
		 if ((yyvsp[-1].dtype).type == T_STRING && (yyvsp[-1].dtype).stringval)
		   (yyval.type) = NewStringf("r.a(%d).q(const).char", Len((yyvsp[-1].dtype).stringval) + 1);
		 else
		   (yyval.type) = deduce_type(&(yyvsp[-1].dtype));     /* The address of a character is a T_STRING too. */
	       }
#line 15569 "CParse/parser.c"
    break;

  case 503: /* decltypeexpr: error  */
#line 10109 "CParse/parser.y"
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
#line 15589 "CParse/parser.c"
    break;

  case 504: /* primitive_type: primitive_type_list  */
#line 10126 "CParse/parser.y"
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
#line 15618 "CParse/parser.c"
    break;

  case 506: /* primitive_type_list: type_specifier primitive_type_list  */
#line 10153 "CParse/parser.y"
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
#line 15674 "CParse/parser.c"
    break;

  case 507: /* type_specifier: TYPE_INT  */
#line 10207 "CParse/parser.y"
                          { 
		    (yyval.ptype).type = NewString("int");
                    (yyval.ptype).us = 0;
               }
#line 15683 "CParse/parser.c"
    break;

  case 508: /* type_specifier: TYPE_SHORT  */
#line 10211 "CParse/parser.y"
                            { 
                    (yyval.ptype).type = NewString("short");
                    (yyval.ptype).us = 0;
                }
#line 15692 "CParse/parser.c"
    break;

  case 509: /* type_specifier: TYPE_LONG  */
#line 10215 "CParse/parser.y"
                           { 
                    (yyval.ptype).type = NewString("long");
                    (yyval.ptype).us = 0;
                }
#line 15701 "CParse/parser.c"
    break;

  case 510: /* type_specifier: TYPE_CHAR  */
#line 10219 "CParse/parser.y"
                           { 
                    (yyval.ptype).type = NewString("char");
                    (yyval.ptype).us = 0;
                }
#line 15710 "CParse/parser.c"
    break;

  case 511: /* type_specifier: TYPE_WCHAR  */
#line 10223 "CParse/parser.y"
                            { 
                    (yyval.ptype).type = NewString("wchar_t");
                    (yyval.ptype).us = 0;
                }
#line 15719 "CParse/parser.c"
    break;

  case 512: /* type_specifier: TYPE_FLOAT  */
#line 10227 "CParse/parser.y"
                            { 
                    (yyval.ptype).type = NewString("float");
                    (yyval.ptype).us = 0;
                }
#line 15728 "CParse/parser.c"
    break;

  case 513: /* type_specifier: TYPE_DOUBLE  */
#line 10231 "CParse/parser.y"
                             { 
                    (yyval.ptype).type = NewString("double");
                    (yyval.ptype).us = 0;
                }
#line 15737 "CParse/parser.c"
    break;

  case 514: /* type_specifier: TYPE_SIGNED  */
#line 10235 "CParse/parser.y"
                             { 
                    (yyval.ptype).us = NewString("signed");
                    (yyval.ptype).type = 0;
                }
#line 15746 "CParse/parser.c"
    break;

  case 515: /* type_specifier: TYPE_UNSIGNED  */
#line 10239 "CParse/parser.y"
                               { 
                    (yyval.ptype).us = NewString("unsigned");
                    (yyval.ptype).type = 0;
                }
#line 15755 "CParse/parser.c"
    break;

  case 516: /* type_specifier: TYPE_COMPLEX  */
#line 10243 "CParse/parser.y"
                              { 
                    (yyval.ptype).type = NewString("_Complex");
                    (yyval.ptype).us = 0;
                }
#line 15764 "CParse/parser.c"
    break;

  case 517: /* type_specifier: TYPE_NON_ISO_INT8  */
#line 10247 "CParse/parser.y"
                                   { 
                    (yyval.ptype).type = NewString("__int8");
                    (yyval.ptype).us = 0;
                }
#line 15773 "CParse/parser.c"
    break;

  case 518: /* type_specifier: TYPE_NON_ISO_INT16  */
#line 10251 "CParse/parser.y"
                                    { 
                    (yyval.ptype).type = NewString("__int16");
                    (yyval.ptype).us = 0;
                }
#line 15782 "CParse/parser.c"
    break;

  case 519: /* type_specifier: TYPE_NON_ISO_INT32  */
#line 10255 "CParse/parser.y"
                                    { 
                    (yyval.ptype).type = NewString("__int32");
                    (yyval.ptype).us = 0;
                }
#line 15791 "CParse/parser.c"
    break;

  case 520: /* type_specifier: TYPE_NON_ISO_INT64  */
#line 10259 "CParse/parser.y"
                                    { 
                    (yyval.ptype).type = NewString("__int64");
                    (yyval.ptype).us = 0;
                }
#line 15800 "CParse/parser.c"
    break;

  case 525: /* deleted_definition: DELETE_KW  */
#line 10274 "CParse/parser.y"
                               {
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = NewString("delete");
		  (yyval.dtype).type = T_STRING;
		}
#line 15810 "CParse/parser.c"
    break;

  case 526: /* explicit_default: DEFAULT  */
#line 10282 "CParse/parser.y"
                           {
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = NewString("default");
		  (yyval.dtype).type = T_STRING;
		}
#line 15820 "CParse/parser.c"
    break;

  case 528: /* ename: %empty  */
#line 10292 "CParse/parser.y"
                         { (yyval.id) = 0; }
#line 15826 "CParse/parser.c"
    break;

  case 535: /* enumlist: enumlist_item  */
#line 10317 "CParse/parser.y"
                                {
		  Setattr((yyvsp[0].node),"_last",(yyvsp[0].node));
		  (yyval.node) = (yyvsp[0].node);
		}
#line 15835 "CParse/parser.c"
    break;

  case 536: /* enumlist: enumlist_item DOXYGENPOSTSTRING  */
#line 10321 "CParse/parser.y"
                                                  {
		  Setattr((yyvsp[-1].node),"_last",(yyvsp[-1].node));
		  set_comment((yyvsp[-1].node), (yyvsp[0].str));
		  (yyval.node) = (yyvsp[-1].node);
		}
#line 15845 "CParse/parser.c"
    break;

  case 537: /* enumlist: enumlist_item DOXYGENSTRING  */
#line 10326 "CParse/parser.y"
                                              {
		  Setattr((yyvsp[-1].node), "_last", (yyvsp[-1].node));
		  /* Misplaced doxygen string, attach it to previous parameter, like Doxygen does */
		  set_comment((yyvsp[-1].node), (yyvsp[0].str));
		  (yyval.node) = (yyvsp[-1].node);
		}
#line 15856 "CParse/parser.c"
    break;

  case 538: /* enumlist: enumlist_item COMMA enumlist  */
#line 10332 "CParse/parser.y"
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
#line 15871 "CParse/parser.c"
    break;

  case 539: /* enumlist: enumlist_item DOXYGENPOSTSTRING COMMA enumlist  */
#line 10342 "CParse/parser.y"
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
#line 15887 "CParse/parser.c"
    break;

  case 540: /* enumlist: enumlist_item COMMA DOXYGENPOSTSTRING enumlist  */
#line 10353 "CParse/parser.y"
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
#line 15903 "CParse/parser.c"
    break;

  case 541: /* enumlist: optional_ignored_defines  */
#line 10364 "CParse/parser.y"
                                           {
		  (yyval.node) = 0;
		}
#line 15911 "CParse/parser.c"
    break;

  case 542: /* enumlist_item: optional_ignored_defines edecl_with_dox optional_ignored_defines  */
#line 10369 "CParse/parser.y"
                                                                                   {
		  (yyval.node) = (yyvsp[-1].node);
		}
#line 15919 "CParse/parser.c"
    break;

  case 544: /* edecl_with_dox: DOXYGENSTRING edecl  */
#line 10375 "CParse/parser.y"
                                      {
		  (yyval.node) = (yyvsp[0].node);
		  set_comment((yyvsp[0].node), (yyvsp[-1].str));
		}
#line 15928 "CParse/parser.c"
    break;

  case 545: /* edecl: identifier  */
#line 10381 "CParse/parser.y"
                             {
		   SwigType *type = NewSwigType(T_INT);
		   (yyval.node) = new_node("enumitem");
		   Setattr((yyval.node),"name",(yyvsp[0].id));
		   Setattr((yyval.node),"type",type);
		   SetFlag((yyval.node),"feature:immutable");
		   Delete(type);
		 }
#line 15941 "CParse/parser.c"
    break;

  case 546: /* edecl: identifier EQUAL optional_enum_value_defines etype  */
#line 10389 "CParse/parser.y"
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
#line 15963 "CParse/parser.c"
    break;

  case 547: /* etype: expr  */
#line 10408 "CParse/parser.y"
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
#line 15982 "CParse/parser.c"
    break;

  case 549: /* expr: type  */
#line 10427 "CParse/parser.y"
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
#line 16018 "CParse/parser.c"
    break;

  case 552: /* exprmem: idcolon ARROW ID  */
#line 10466 "CParse/parser.y"
                                  {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s->%s", (yyvsp[-2].str), (yyvsp[0].id));
	       }
#line 16027 "CParse/parser.c"
    break;

  case 553: /* exprmem: exprmem ARROW ID  */
#line 10470 "CParse/parser.y"
                                      {
		 (yyval.dtype) = (yyvsp[-2].dtype);
		 Printf((yyval.dtype).val, "->%s", (yyvsp[0].id));
	       }
#line 16036 "CParse/parser.c"
    break;

  case 554: /* exprmem: idcolon PERIOD ID  */
#line 10474 "CParse/parser.y"
                                   {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s.%s", (yyvsp[-2].str), (yyvsp[0].id));
	       }
#line 16045 "CParse/parser.c"
    break;

  case 555: /* exprmem: exprmem PERIOD ID  */
#line 10478 "CParse/parser.y"
                                       {
		 (yyval.dtype) = (yyvsp[-2].dtype);
		 Printf((yyval.dtype).val, ".%s", (yyvsp[0].id));
	       }
#line 16054 "CParse/parser.c"
    break;

  case 556: /* exprmem: exprmem LPAREN  */
#line 10482 "CParse/parser.y"
                                    {
		 if (skip_balanced('(', ')') < 0) Exit(EXIT_FAILURE);
		 (yyval.dtype) = (yyvsp[-1].dtype);
		 append_expr_from_scanner((yyval.dtype).val);
	       }
#line 16064 "CParse/parser.c"
    break;

  case 557: /* exprmem: user_literal PERIOD ID  */
#line 10487 "CParse/parser.y"
                                        {     /* swig4ada */
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).type = T_UNKNOWN;
		 (yyval.dtype).val = NewStringf("%s.%s", (yyvsp[-2].str), (yyvsp[0].id));
	       }
#line 16074 "CParse/parser.c"
    break;

  case 558: /* exprmem: LAMBDA  */
#line 10492 "CParse/parser.y"
                        {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).type = T_UNKNOWN;
		 (yyval.dtype).val = NewString((yyvsp[0].id));
		 swig4ada_part_the_brackets((yyval.dtype).val);
	       }
#line 16085 "CParse/parser.c"
    break;

  case 559: /* exprmem: NAMED_CAST less_valparms_greater opens_a_call  */
#line 10498 "CParse/parser.y"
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
#line 16104 "CParse/parser.c"
    break;

  case 560: /* exprmem: NAME_LPAREN idcolon RPAREN LPAREN  */
#line 10512 "CParse/parser.y"
                                                   {     /* swig4ada: '(L::max) ()' */
		 SwigType *qty = Swig_symbol_type_qualify((yyvsp[-2].str), 0);
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).type = T_UNKNOWN;
		 if (skip_balanced('(', ')') < 0) Exit(EXIT_FAILURE);
		 (yyval.dtype).val = NewStringf("(%s)", SwigType_namestr(qty));
		 append_expr_from_scanner((yyval.dtype).val);
		 Delete(qty);
	       }
#line 16118 "CParse/parser.c"
    break;

  case 561: /* exprmem: type opens_a_call  */
#line 10521 "CParse/parser.y"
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
#line 16148 "CParse/parser.c"
    break;

  case 562: /* exprmem: type LBRACE  */
#line 10546 "CParse/parser.y"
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
#line 16169 "CParse/parser.c"
    break;

  case 565: /* constraint_or: constraint_or LOR constraint_and  */
#line 10589 "CParse/parser.y"
                                                  {
                    (yyval.node) = Constraint_combine("or", (yyvsp[-2].node), (yyvsp[0].node));
                 }
#line 16177 "CParse/parser.c"
    break;

  case 567: /* constraint_and: constraint_and LAND constraint_primary  */
#line 10595 "CParse/parser.y"
                                                        {
                    (yyval.node) = Constraint_combine("and", (yyvsp[-2].node), (yyvsp[0].node));
                 }
#line 16185 "CParse/parser.c"
    break;

  case 568: /* constraint_primary: idcolon  */
#line 10600 "CParse/parser.y"
                             {
                    /* idcolon's value is a SwigType encoded concept-id (e.g. 'AllNumeric<(T,v.Rest)>'),
                       so it lives on a "type" attribute, not "name". */
                    (yyval.node) = Constraint_new_atom("concept-id");
                    Setattr((yyval.node), "type", (yyvsp[0].str));
                 }
#line 16196 "CParse/parser.c"
    break;

  case 569: /* @23: %empty  */
#line 10606 "CParse/parser.y"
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
#line 16216 "CParse/parser.c"
    break;

  case 570: /* constraint_primary: LPAREN @23  */
#line 10620 "CParse/parser.y"
                         {
                    (yyval.node) = (yyvsp[0].node);
                 }
#line 16224 "CParse/parser.c"
    break;

  case 571: /* constraint_primary: NUM_BOOL  */
#line 10623 "CParse/parser.y"
                          {     /* swig4ada: 'requires true', as upstream has it since its 4.6.0. */
                    (yyval.node) = Constraint_new_atom("expression");
                    Setattr((yyval.node), "value", (yyvsp[0].dtype).val);
                 }
#line 16233 "CParse/parser.c"
    break;

  case 572: /* constraint_primary: requires_expression  */
#line 10627 "CParse/parser.y"
                                     {
                    (yyval.node) = Constraint_new_atom("requires-expression");
                    appendChild((yyval.node), (yyvsp[0].node));
                 }
#line 16242 "CParse/parser.c"
    break;

  case 573: /* requires_expression: REQUIRES requirement_parameter_list_opt requirement_body  */
#line 10633 "CParse/parser.y"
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
#line 16262 "CParse/parser.c"
    break;

  case 574: /* requirement_parameter_list_opt: LPAREN parms RPAREN  */
#line 10650 "CParse/parser.y"
                                                     {
                    (yyval.pl) = (yyvsp[-1].pl);
                 }
#line 16270 "CParse/parser.c"
    break;

  case 575: /* requirement_parameter_list_opt: %empty  */
#line 10653 "CParse/parser.y"
                        {
                    (yyval.pl) = 0;
                 }
#line 16278 "CParse/parser.c"
    break;

  case 576: /* requirement_body: LBRACE  */
#line 10658 "CParse/parser.y"
                          {
                    if (skip_balanced('{', '}') < 0) Exit(EXIT_FAILURE);
                    (yyval.node) = parse_requirement_seq(scanner_ccode);
                 }
#line 16287 "CParse/parser.c"
    break;

  case 577: /* member_of_brackets: LPAREN expr RPAREN PERIOD ID  */
#line 10667 "CParse/parser.y"
                                                  {
		 (yyval.str) = NewStringf("(%s).%s", (yyvsp[-3].dtype).val, (yyvsp[0].id));
	       }
#line 16295 "CParse/parser.c"
    break;

  case 578: /* member_of_brackets: LPAREN expr RPAREN ARROW ID  */
#line 10670 "CParse/parser.y"
                                             {
		 (yyval.str) = NewStringf("(%s)->%s", (yyvsp[-3].dtype).val, (yyvsp[0].id));
	       }
#line 16303 "CParse/parser.c"
    break;

  case 579: /* member_of_brackets: member_of_brackets PERIOD ID  */
#line 10673 "CParse/parser.y"
                                                  {
		 (yyval.str) = (yyvsp[-2].str);
		 Printf((yyval.str), ".%s", (yyvsp[0].id));
	       }
#line 16312 "CParse/parser.c"
    break;

  case 580: /* member_of_brackets: member_of_brackets ARROW ID  */
#line 10677 "CParse/parser.y"
                                                 {
		 (yyval.str) = (yyvsp[-2].str);
		 Printf((yyval.str), "->%s", (yyvsp[0].id));
	       }
#line 16321 "CParse/parser.c"
    break;

  case 581: /* member_of_brackets: member_of_brackets LPAREN  */
#line 10681 "CParse/parser.y"
                                               {
		 if (skip_balanced('(', ')') < 0) Exit(EXIT_FAILURE);
		 (yyval.str) = (yyvsp[-1].str);
		 append_expr_from_scanner((yyval.str));
	       }
#line 16331 "CParse/parser.c"
    break;

  case 583: /* user_literal: string USER_LITERAL  */
#line 10690 "CParse/parser.y"
                                     {
		  (yyval.str) = NewStringf("\"%(escape)s\" %s", (yyvsp[-1].str), (yyvsp[0].str));
		  Delete((yyvsp[0].str));
	       }
#line 16340 "CParse/parser.c"
    break;

  case 584: /* user_literal: wstring USER_LITERAL  */
#line 10694 "CParse/parser.y"
                                      {
		  (yyval.str) = NewStringf("L\"%(escape)s\" %s", (yyvsp[-1].str), (yyvsp[0].str));
		  Delete((yyvsp[0].str));
	       }
#line 16349 "CParse/parser.c"
    break;

  case 587: /* exprsimple: string  */
#line 10702 "CParse/parser.y"
                        {
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).stringval = (yyvsp[0].str);
		  (yyval.dtype).val = NewStringf("\"%(escape)s\"", (yyvsp[0].str));
		  (yyval.dtype).type = T_STRING;
	       }
#line 16360 "CParse/parser.c"
    break;

  case 588: /* exprsimple: string LBRACKET  */
#line 10708 "CParse/parser.y"
                                 {     /* swig4ada: a character of a string ('enum { is_utf8 = "\u00A7"[1] == '\xA7' };'). What is in the brackets is not read. */
		  if (skip_balanced('[', ']') < 0) Exit(EXIT_FAILURE);
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = NewStringf("\"%(escape)s\"%s", (yyvsp[-1].str), scanner_ccode);
		  Clear(scanner_ccode);
		  (yyval.dtype).type = T_UNKNOWN;
	       }
#line 16372 "CParse/parser.c"
    break;

  case 589: /* exprsimple: wstring  */
#line 10715 "CParse/parser.y"
                         {
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).stringval = (yyvsp[0].str);
		  (yyval.dtype).val = NewStringf("L\"%(escape)s\"", (yyvsp[0].str));
		  (yyval.dtype).type = T_WSTRING;
	       }
#line 16383 "CParse/parser.c"
    break;

  case 590: /* exprsimple: CHARCONST  */
#line 10721 "CParse/parser.y"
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
#line 16401 "CParse/parser.c"
    break;

  case 591: /* exprsimple: WCHARCONST  */
#line 10734 "CParse/parser.y"
                            {
		  /* swig4ada: the literal is written with its own prefix ('u', 'U', 'u8'), where upstream writes each as
		   * 'L'...'': the Ada module tells a character of UTF-16 or of UTF-32 from a wide one by it. */
		  String *prefix = Getmeta((yyvsp[0].str), "prefix");
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).stringval = (yyvsp[0].str);
		  (yyval.dtype).val = NewStringf("%s'%(escape)s'", (prefix && Len(prefix)) ? Char(prefix) : "L", (yyvsp[0].str));
		  (yyval.dtype).type = T_WCHAR;
	       }
#line 16415 "CParse/parser.c"
    break;

  case 592: /* exprsimple: user_literal  */
#line 10744 "CParse/parser.y"
                              {     /* swig4ada: the call of a function, whose type and value are not known. */
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = (yyvsp[0].str);
		  (yyval.dtype).type = T_UNKNOWN;
	       }
#line 16425 "CParse/parser.c"
    break;

  case 593: /* exprsimple: SIZEOF LPAREN  */
#line 10755 "CParse/parser.y"
                               {
		  if (skip_balanced('(', ')') < 0) Exit(EXIT_FAILURE);
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = NewString("sizeof");
		  append_expr_from_scanner((yyval.dtype).val);
		  swig4ada_add_what_it_selects((yyval.dtype).val);     /* swig4ada: 'sizeof (table) [0]'. */
		  (yyval.dtype).type = T_ULONG;
               }
#line 16438 "CParse/parser.c"
    break;

  case 594: /* exprsimple: ALIGNOF LPAREN  */
#line 10764 "CParse/parser.y"
                                {
		  if (skip_balanced('(', ')') < 0) Exit(EXIT_FAILURE);
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = NewString("alignof");
		  append_expr_from_scanner((yyval.dtype).val);
		  (yyval.dtype).type = T_ULONG;
	       }
#line 16450 "CParse/parser.c"
    break;

  case 595: /* exprsimple: NOEXCEPT LPAREN  */
#line 10772 "CParse/parser.y"
                                 {
		  if (skip_balanced('(', ')') < 0) Exit(EXIT_FAILURE);
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = NewString("noexcept");
		  append_expr_from_scanner((yyval.dtype).val);
		  (yyval.dtype).type = T_BOOL;
	       }
#line 16462 "CParse/parser.c"
    break;

  case 596: /* exprsimple: SIZEOF ELLIPSIS LPAREN identifier RPAREN  */
#line 10779 "CParse/parser.y"
                                                          {
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = NewStringf("sizeof...(%s)", (yyvsp[-1].id));
		  (yyval.dtype).type = T_ULONG;
               }
#line 16472 "CParse/parser.c"
    break;

  case 597: /* exprsimple: SIZEOF exprsimple  */
#line 10789 "CParse/parser.y"
                                       {
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = NewStringf("sizeof(%s)", (yyvsp[0].dtype).val);
		  (yyval.dtype).type = T_ULONG;
	       }
#line 16482 "CParse/parser.c"
    break;

  case 600: /* valexpr: requires_expression  */
#line 10807 "CParse/parser.y"
                                     {
		    (yyval.dtype) = default_dtype;
		    (yyval.dtype).val = NewString("");
		    (yyval.dtype).type = T_BOOL;
		    Delete((yyvsp[0].node));
	       }
#line 16493 "CParse/parser.c"
    break;

  case 601: /* valexpr: INCREMENT expr  */
#line 10815 "CParse/parser.y"
                                             {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s%s", (yyvsp[-1].id), (yyvsp[0].dtype).val);
		 (yyval.dtype).type = T_UNKNOWN;
	       }
#line 16503 "CParse/parser.c"
    break;

  case 602: /* valexpr: expr INCREMENT  */
#line 10820 "CParse/parser.y"
                                    {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s%s", (yyvsp[-1].dtype).val, (yyvsp[0].id));
		 (yyval.dtype).type = T_UNKNOWN;
	       }
#line 16513 "CParse/parser.c"
    break;

  case 603: /* valexpr: LPAREN exprcomma RPAREN  */
#line 10827 "CParse/parser.y"
                                                    {
		 (yyval.dtype) = (yyvsp[-1].dtype);
		 (yyval.dtype).val = NewStringf("(%s)", (yyvsp[-1].dtype).val);
	       }
#line 16522 "CParse/parser.c"
    break;

  case 604: /* valexpr: member_of_brackets  */
#line 10833 "CParse/parser.y"
                                    {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).type = T_UNKNOWN;
		 (yyval.dtype).val = (yyvsp[0].str);
	       }
#line 16532 "CParse/parser.c"
    break;

  case 605: /* valexpr: LPAREN expr RPAREN  */
#line 10840 "CParse/parser.y"
                                                {
	            (yyval.dtype) = default_dtype;
		    (yyval.dtype).val = NewStringf("(%s)",(yyvsp[-1].dtype).val);
		    (yyval.dtype).stringval = Copy((yyvsp[-1].dtype).stringval);
		    (yyval.dtype).numval = Copy((yyvsp[-1].dtype).numval);
		    (yyval.dtype).type = (yyvsp[-1].dtype).type;
		    (yyval.dtype).standard_type = (yyvsp[-1].dtype).standard_type;     /* swig4ada */
	       }
#line 16545 "CParse/parser.c"
    break;

  case 606: /* valexpr: LPAREN expr RPAREN expr  */
#line 10851 "CParse/parser.y"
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
#line 16589 "CParse/parser.c"
    break;

  case 607: /* valexpr: LPAREN expr pointer RPAREN expr  */
#line 10890 "CParse/parser.y"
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
#line 16604 "CParse/parser.c"
    break;

  case 608: /* valexpr: LPAREN expr AND RPAREN expr  */
#line 10900 "CParse/parser.y"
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
#line 16619 "CParse/parser.c"
    break;

  case 609: /* valexpr: LPAREN expr LAND RPAREN expr  */
#line 10910 "CParse/parser.y"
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
#line 16634 "CParse/parser.c"
    break;

  case 610: /* valexpr: LPAREN expr pointer AND RPAREN expr  */
#line 10920 "CParse/parser.y"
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
#line 16650 "CParse/parser.c"
    break;

  case 611: /* valexpr: LPAREN expr pointer LAND RPAREN expr  */
#line 10931 "CParse/parser.y"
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
#line 16666 "CParse/parser.c"
    break;

  case 612: /* valexpr: AND expr  */
#line 10942 "CParse/parser.y"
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
#line 16692 "CParse/parser.c"
    break;

  case 613: /* valexpr: STAR expr  */
#line 10963 "CParse/parser.y"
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
#line 16718 "CParse/parser.c"
    break;

  case 624: /* exprcomma: expr COMMA expr  */
#line 10999 "CParse/parser.y"
                                           {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s,%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = (yyvsp[0].dtype).type;
	       }
#line 16728 "CParse/parser.c"
    break;

  case 625: /* exprcomma: exprcomma COMMA expr  */
#line 11004 "CParse/parser.y"
                                                {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s,%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = (yyvsp[0].dtype).type;
	       }
#line 16738 "CParse/parser.c"
    break;

  case 626: /* exprcompound: expr ASSIGNMENT expr  */
#line 11011 "CParse/parser.y"
                                                {     /* swig4ada: likewise not worked out. */
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s%s%s", (yyvsp[-2].dtype).val, (yyvsp[-1].id), (yyvsp[0].dtype).val);
		 (yyval.dtype).type = T_UNKNOWN;
	       }
#line 16748 "CParse/parser.c"
    break;

  case 627: /* exprcompound: expr ARROWSTAR expr  */
#line 11016 "CParse/parser.y"
                                               {     /* swig4ada: upstream's scanner ends the run on a '->*'. */
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s->*%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = T_UNKNOWN;
	       }
#line 16758 "CParse/parser.c"
    break;

  case 628: /* exprcompound: expr PLUS expr  */
#line 11021 "CParse/parser.y"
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
#line 16774 "CParse/parser.c"
    break;

  case 629: /* exprcompound: expr MINUS expr  */
#line 11032 "CParse/parser.y"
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
#line 16790 "CParse/parser.c"
    break;

  case 630: /* exprcompound: expr STAR expr  */
#line 11043 "CParse/parser.y"
                                          {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s*%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
	       }
#line 16800 "CParse/parser.c"
    break;

  case 631: /* exprcompound: expr SLASH expr  */
#line 11048 "CParse/parser.y"
                                           {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s/%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
	       }
#line 16810 "CParse/parser.c"
    break;

  case 632: /* exprcompound: expr MODULO expr  */
#line 11053 "CParse/parser.y"
                                            {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s%%%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
	       }
#line 16820 "CParse/parser.c"
    break;

  case 633: /* exprcompound: expr AND expr  */
#line 11058 "CParse/parser.y"
                                         {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s&%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
	       }
#line 16830 "CParse/parser.c"
    break;

  case 634: /* exprcompound: expr OR expr  */
#line 11063 "CParse/parser.y"
                                        {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s|%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
	       }
#line 16840 "CParse/parser.c"
    break;

  case 635: /* exprcompound: expr XOR expr  */
#line 11068 "CParse/parser.y"
                                         {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s^%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
	       }
#line 16850 "CParse/parser.c"
    break;

  case 636: /* exprcompound: expr LSHIFT expr  */
#line 11073 "CParse/parser.y"
                                            {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s << %s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 16860 "CParse/parser.c"
    break;

  case 637: /* exprcompound: expr RSHIFT expr  */
#line 11078 "CParse/parser.y"
                                            {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s >> %s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 16870 "CParse/parser.c"
    break;

  case 638: /* exprcompound: expr LAND expr  */
#line 11083 "CParse/parser.y"
                                          {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s&&%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 16880 "CParse/parser.c"
    break;

  case 639: /* exprcompound: expr STAR_OPERATOR expr  */
#line 11088 "CParse/parser.y"
                                                   {     /* swig4ada: one which may not be taken for a pointer, and the next two. */
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s*%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
	       }
#line 16890 "CParse/parser.c"
    break;

  case 640: /* exprcompound: expr AND_OPERATOR expr  */
#line 11093 "CParse/parser.y"
                                                  {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s&%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
	       }
#line 16900 "CParse/parser.c"
    break;

  case 641: /* exprcompound: expr LAND_OPERATOR expr  */
#line 11098 "CParse/parser.y"
                                                   {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s&&%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 16910 "CParse/parser.c"
    break;

  case 642: /* exprcompound: expr LOR expr  */
#line 11103 "CParse/parser.y"
                                         {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s||%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 16920 "CParse/parser.c"
    break;

  case 643: /* exprcompound: expr EQUALTO expr  */
#line 11108 "CParse/parser.y"
                                             {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s==%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 16930 "CParse/parser.c"
    break;

  case 644: /* exprcompound: expr NOTEQUALTO expr  */
#line 11113 "CParse/parser.y"
                                                {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s!=%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 16940 "CParse/parser.c"
    break;

  case 645: /* exprcompound: LPAREN expr GREATERTHAN expr RPAREN  */
#line 11122 "CParse/parser.y"
                                                               {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("(%s > %s)", (yyvsp[-3].dtype).val, (yyvsp[-1].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 16950 "CParse/parser.c"
    break;

  case 646: /* exprcompound: LPAREN exprsimple LESSTHAN expr RPAREN  */
#line 11133 "CParse/parser.y"
                                                                  {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("(%s < %s)", (yyvsp[-3].dtype).val, (yyvsp[-1].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 16960 "CParse/parser.c"
    break;

  case 647: /* exprcompound: expr GREATERTHAN_OPERATOR expr  */
#line 11138 "CParse/parser.y"
                                                          {     /* swig4ada: and the next. */
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s > %s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 16970 "CParse/parser.c"
    break;

  case 648: /* exprcompound: expr LESSTHAN_OPERATOR expr  */
#line 11143 "CParse/parser.y"
                                                       {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s < %s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 16980 "CParse/parser.c"
    break;

  case 649: /* exprcompound: expr GREATERTHANOREQUALTO expr  */
#line 11148 "CParse/parser.y"
                                                          {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s >= %s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 16990 "CParse/parser.c"
    break;

  case 650: /* exprcompound: expr LESSTHANOREQUALTO expr  */
#line 11153 "CParse/parser.y"
                                                       {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s <= %s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 17000 "CParse/parser.c"
    break;

  case 651: /* exprcompound: LPAREN ELLIPSIS fold_operator expr RPAREN  */
#line 11171 "CParse/parser.y"
                                                                           {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("(...%s%s)", (yyvsp[-2].id), (yyvsp[-1].dtype).val);
		 (yyval.dtype).type = !strcmp((yyvsp[-2].id), "&&") || !strcmp((yyvsp[-2].id), "||") ? (cparse_cplusplus ? T_BOOL : T_INT) : promote_type((yyvsp[-1].dtype).type);
	       }
#line 17010 "CParse/parser.c"
    break;

  case 652: /* exprcompound: expr PLUS ELLIPSIS  */
#line 11176 "CParse/parser.y"
                                         {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s+...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 17020 "CParse/parser.c"
    break;

  case 653: /* exprcompound: expr MINUS ELLIPSIS  */
#line 11181 "CParse/parser.y"
                                          {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s-...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 17030 "CParse/parser.c"
    break;

  case 654: /* exprcompound: expr STAR ELLIPSIS  */
#line 11186 "CParse/parser.y"
                                         {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s*...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 17040 "CParse/parser.c"
    break;

  case 655: /* exprcompound: expr SLASH ELLIPSIS  */
#line 11191 "CParse/parser.y"
                                          {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s/...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 17050 "CParse/parser.c"
    break;

  case 656: /* exprcompound: expr MODULO ELLIPSIS  */
#line 11196 "CParse/parser.y"
                                           {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s%%...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 17060 "CParse/parser.c"
    break;

  case 657: /* exprcompound: expr AND ELLIPSIS  */
#line 11201 "CParse/parser.y"
                                        {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s&...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 17070 "CParse/parser.c"
    break;

  case 658: /* exprcompound: expr OR ELLIPSIS  */
#line 11206 "CParse/parser.y"
                                       {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s|...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 17080 "CParse/parser.c"
    break;

  case 659: /* exprcompound: expr XOR ELLIPSIS  */
#line 11211 "CParse/parser.y"
                                        {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s^...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 17090 "CParse/parser.c"
    break;

  case 660: /* exprcompound: expr LSHIFT ELLIPSIS  */
#line 11216 "CParse/parser.y"
                                           {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s << ...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 17100 "CParse/parser.c"
    break;

  case 661: /* exprcompound: expr RSHIFT ELLIPSIS  */
#line 11221 "CParse/parser.y"
                                           {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s >> ...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 17110 "CParse/parser.c"
    break;

  case 662: /* exprcompound: expr LAND ELLIPSIS  */
#line 11226 "CParse/parser.y"
                                         {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s&&...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 17120 "CParse/parser.c"
    break;

  case 663: /* exprcompound: expr LOR ELLIPSIS  */
#line 11231 "CParse/parser.y"
                                        {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s||...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 17130 "CParse/parser.c"
    break;

  case 664: /* exprcompound: expr EQUALTO ELLIPSIS  */
#line 11236 "CParse/parser.y"
                                            {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s==...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 17140 "CParse/parser.c"
    break;

  case 665: /* exprcompound: expr NOTEQUALTO ELLIPSIS  */
#line 11241 "CParse/parser.y"
                                               {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s!=...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 17150 "CParse/parser.c"
    break;

  case 666: /* exprcompound: LPAREN expr GREATERTHAN ELLIPSIS RPAREN  */
#line 11250 "CParse/parser.y"
                                                              {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("(%s > ...)", (yyvsp[-3].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 17160 "CParse/parser.c"
    break;

  case 667: /* exprcompound: LPAREN exprsimple LESSTHAN ELLIPSIS RPAREN  */
#line 11260 "CParse/parser.y"
                                                                 {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("(%s < %s)", (yyvsp[-3].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 17170 "CParse/parser.c"
    break;

  case 668: /* exprcompound: expr GREATERTHAN_OPERATOR ELLIPSIS  */
#line 11265 "CParse/parser.y"
                                                         {     /* swig4ada: and the next. */
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s > ...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 17180 "CParse/parser.c"
    break;

  case 669: /* exprcompound: expr LESSTHAN_OPERATOR ELLIPSIS  */
#line 11270 "CParse/parser.y"
                                                      {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s < ...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 17190 "CParse/parser.c"
    break;

  case 670: /* exprcompound: expr GREATERTHANOREQUALTO ELLIPSIS  */
#line 11275 "CParse/parser.y"
                                                         {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s >= ...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 17200 "CParse/parser.c"
    break;

  case 671: /* exprcompound: expr LESSTHANOREQUALTO ELLIPSIS  */
#line 11280 "CParse/parser.y"
                                                      {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s <= ...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 17210 "CParse/parser.c"
    break;

  case 672: /* exprcompound: expr LESSEQUALGREATER expr  */
#line 11286 "CParse/parser.y"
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
#line 17230 "CParse/parser.c"
    break;

  case 673: /* exprcompound: expr QUESTIONMARK expr COLON expr  */
#line 11301 "CParse/parser.y"
                                                                                           {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s?%s:%s", (yyvsp[-4].dtype).val, (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 /* This may not be exactly right, but is probably good enough
		  * for the purposes of parsing constant expressions. */
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type, (yyvsp[0].dtype).type);
	       }
#line 17242 "CParse/parser.c"
    break;

  case 674: /* exprcompound: MINUS expr  */
#line 11308 "CParse/parser.y"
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
#line 17273 "CParse/parser.c"
    break;

  case 675: /* exprcompound: PLUS expr  */
#line 11334 "CParse/parser.y"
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
#line 17289 "CParse/parser.c"
    break;

  case 676: /* exprcompound: NOT expr  */
#line 11345 "CParse/parser.y"
                              {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("~%s",(yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[0].dtype).type);
	       }
#line 17299 "CParse/parser.c"
    break;

  case 677: /* exprcompound: LNOT expr  */
#line 11350 "CParse/parser.y"
                               {
		 (yyval.dtype) = default_dtype;
                 (yyval.dtype).val = NewStringf("!%s", (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 17309 "CParse/parser.c"
    break;

  case 678: /* fold_operator: PLUS  */
#line 11357 "CParse/parser.y"
                     { (yyval.id) = "+"; }
#line 17315 "CParse/parser.c"
    break;

  case 679: /* fold_operator: MINUS  */
#line 11358 "CParse/parser.y"
                      { (yyval.id) = "-"; }
#line 17321 "CParse/parser.c"
    break;

  case 680: /* fold_operator: STAR  */
#line 11359 "CParse/parser.y"
                     { (yyval.id) = "*"; }
#line 17327 "CParse/parser.c"
    break;

  case 681: /* fold_operator: AND  */
#line 11360 "CParse/parser.y"
                    { (yyval.id) = "&"; }
#line 17333 "CParse/parser.c"
    break;

  case 682: /* fold_operator: OR  */
#line 11361 "CParse/parser.y"
                   { (yyval.id) = "|"; }
#line 17339 "CParse/parser.c"
    break;

  case 683: /* fold_operator: XOR  */
#line 11362 "CParse/parser.y"
                    { (yyval.id) = "^"; }
#line 17345 "CParse/parser.c"
    break;

  case 684: /* fold_operator: LAND  */
#line 11363 "CParse/parser.y"
                     { (yyval.id) = "&&"; }
#line 17351 "CParse/parser.c"
    break;

  case 685: /* fold_operator: LOR  */
#line 11364 "CParse/parser.y"
                    { (yyval.id) = "||"; }
#line 17357 "CParse/parser.c"
    break;

  case 686: /* fold_operator: LSHIFT  */
#line 11365 "CParse/parser.y"
                       { (yyval.id) = "<<"; }
#line 17363 "CParse/parser.c"
    break;

  case 687: /* fold_operator: RSHIFT  */
#line 11366 "CParse/parser.y"
                       { (yyval.id) = ">>"; }
#line 17369 "CParse/parser.c"
    break;

  case 688: /* variadic_opt: ELLIPSIS  */
#line 11369 "CParse/parser.y"
                         {
		(yyval.intvalue) = 1;
	      }
#line 17377 "CParse/parser.c"
    break;

  case 689: /* variadic_opt: %empty  */
#line 11372 "CParse/parser.y"
                       {
	        (yyval.intvalue) = 0;
	      }
#line 17385 "CParse/parser.c"
    break;

  case 691: /* $@24: %empty  */
#line 11380 "CParse/parser.y"
                        { inherit_list = 1; }
#line 17391 "CParse/parser.c"
    break;

  case 692: /* raw_inherit: COLON $@24 base_list  */
#line 11380 "CParse/parser.y"
                                                        { (yyval.bases) = (yyvsp[0].bases); inherit_list = 0; }
#line 17397 "CParse/parser.c"
    break;

  case 693: /* raw_inherit: %empty  */
#line 11381 "CParse/parser.y"
                         { (yyval.bases) = 0; }
#line 17403 "CParse/parser.c"
    break;

  case 694: /* base_list: base_specifier  */
#line 11384 "CParse/parser.y"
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
#line 17429 "CParse/parser.c"
    break;

  case 695: /* base_list: base_list COMMA base_specifier  */
#line 11406 "CParse/parser.y"
                                                    {
		   Hash *list = (yyvsp[-2].bases);
		   Node *base = (yyvsp[0].node);
		   Node *name = Getattr(base,"name");
		   Append(Getattr(list,Getattr(base,"access")),name);
		   if (Getattr(base,"virtual"))     /* swig4ada */
		     Append(Getattr(list,"virtual"),name);
                   (yyval.bases) = list;
               }
#line 17443 "CParse/parser.c"
    break;

  case 696: /* @25: %empty  */
#line 11417 "CParse/parser.y"
                                       {
		 (yyval.intvalue) = cparse_line;
	       }
#line 17451 "CParse/parser.c"
    break;

  case 697: /* base_specifier: opt_virtual @25 base_name variadic_opt  */
#line 11419 "CParse/parser.y"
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
#line 17477 "CParse/parser.c"
    break;

  case 698: /* @26: %empty  */
#line 11440 "CParse/parser.y"
                                                        {
		 (yyval.intvalue) = cparse_line;
	       }
#line 17485 "CParse/parser.c"
    break;

  case 699: /* base_specifier: opt_virtual access_specifier @26 opt_virtual base_name variadic_opt  */
#line 11442 "CParse/parser.y"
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
#line 17509 "CParse/parser.c"
    break;

  case 701: /* base_name: decltype  */
#line 11465 "CParse/parser.y"
                          {
		 (yyval.str) = (yyvsp[0].type);
	       }
#line 17517 "CParse/parser.c"
    break;

  case 702: /* access_specifier: PUBLIC  */
#line 11470 "CParse/parser.y"
                           { (yyval.id) = "public"; }
#line 17523 "CParse/parser.c"
    break;

  case 703: /* access_specifier: PRIVATE  */
#line 11471 "CParse/parser.y"
                         { (yyval.id) = "private"; }
#line 17529 "CParse/parser.c"
    break;

  case 704: /* access_specifier: PROTECTED  */
#line 11472 "CParse/parser.y"
                           { (yyval.id) = "protected"; }
#line 17535 "CParse/parser.c"
    break;

  case 705: /* templcpptype: CLASS variadic_opt  */
#line 11475 "CParse/parser.y"
                                    {
                   (yyval.type) = NewString("class");
		   if (!inherit_list) last_cpptype = (yyval.type);
		   if ((yyvsp[0].intvalue)) SwigType_add_variadic((yyval.type));
               }
#line 17545 "CParse/parser.c"
    break;

  case 706: /* templcpptype: TYPENAME variadic_opt  */
#line 11480 "CParse/parser.y"
                                       {
                   (yyval.type) = NewString("typename");
		   if (!inherit_list) last_cpptype = (yyval.type);
		   if ((yyvsp[0].intvalue)) SwigType_add_variadic((yyval.type));
               }
#line 17555 "CParse/parser.c"
    break;

  case 708: /* cpptype: STRUCT  */
#line 11488 "CParse/parser.y"
                        {
                   (yyval.type) = NewString("struct");
		   if (!inherit_list) last_cpptype = (yyval.type);
               }
#line 17564 "CParse/parser.c"
    break;

  case 709: /* cpptype: UNION  */
#line 11492 "CParse/parser.y"
                       {
                   (yyval.type) = NewString("union");
		   if (!inherit_list) last_cpptype = (yyval.type);
               }
#line 17573 "CParse/parser.c"
    break;

  case 710: /* classkey: CLASS  */
#line 11498 "CParse/parser.y"
                       {
		   if (!inherit_list) last_cpptype = NewString("class");
               }
#line 17581 "CParse/parser.c"
    break;

  case 711: /* classkey: STRUCT  */
#line 11501 "CParse/parser.y"
                        {
		   if (!inherit_list) last_cpptype = NewString("struct");
               }
#line 17589 "CParse/parser.c"
    break;

  case 712: /* classkey: UNION  */
#line 11504 "CParse/parser.y"
                       {
		   if (!inherit_list) last_cpptype = NewString("union");
               }
#line 17597 "CParse/parser.c"
    break;

  case 715: /* opt_virtual: VIRTUAL  */
#line 11513 "CParse/parser.y"
                         { virtual_base_seen = 1; this_base_virtual = 1; }
#line 17603 "CParse/parser.c"
    break;

  case 717: /* virt_specifier_seq: OVERRIDE  */
#line 11517 "CParse/parser.y"
                              {
                   (yyval.str) = 0;
	       }
#line 17611 "CParse/parser.c"
    break;

  case 718: /* virt_specifier_seq: FINAL  */
#line 11520 "CParse/parser.y"
                       {
                   (yyval.str) = NewString("1");
	       }
#line 17619 "CParse/parser.c"
    break;

  case 719: /* virt_specifier_seq: FINAL OVERRIDE  */
#line 11523 "CParse/parser.y"
                                {
                   (yyval.str) = NewString("1");
	       }
#line 17627 "CParse/parser.c"
    break;

  case 720: /* virt_specifier_seq: OVERRIDE FINAL  */
#line 11526 "CParse/parser.y"
                                {
                   (yyval.str) = NewString("1");
	       }
#line 17635 "CParse/parser.c"
    break;

  case 722: /* virt_specifier_seq_opt: %empty  */
#line 11532 "CParse/parser.y"
                        {
                   (yyval.str) = 0;
               }
#line 17643 "CParse/parser.c"
    break;

  case 723: /* requires_clause_opt: REQUIRES constraint  */
#line 11544 "CParse/parser.y"
                                          {
                   (yyval.node) = (yyvsp[0].node);
               }
#line 17651 "CParse/parser.c"
    break;

  case 724: /* requires_clause_opt: %empty  */
#line 11547 "CParse/parser.y"
                        {
                   (yyval.node) = 0;
               }
#line 17659 "CParse/parser.c"
    break;

  case 725: /* class_virt_specifier_opt: FINAL  */
#line 11552 "CParse/parser.y"
                                 {
                   (yyval.str) = NewString("1");
               }
#line 17667 "CParse/parser.c"
    break;

  case 726: /* class_virt_specifier_opt: %empty  */
#line 11555 "CParse/parser.y"
                        {
                   (yyval.str) = 0;
               }
#line 17675 "CParse/parser.c"
    break;

  case 727: /* exception_specification: THROW LPAREN parms RPAREN  */
#line 11560 "CParse/parser.y"
                                                    {
		    (yyval.dtype) = default_dtype;
                    (yyval.dtype).throws = (yyvsp[-1].pl);
                    (yyval.dtype).throwf = NewString("1");
	       }
#line 17685 "CParse/parser.c"
    break;

  case 728: /* exception_specification: NOEXCEPT  */
#line 11565 "CParse/parser.y"
                          {
		    (yyval.dtype) = default_dtype;
                    (yyval.dtype).nexcept = NewString("true");
	       }
#line 17694 "CParse/parser.c"
    break;

  case 729: /* exception_specification: virt_specifier_seq  */
#line 11569 "CParse/parser.y"
                                    {
		    (yyval.dtype) = default_dtype;
                    (yyval.dtype).final = (yyvsp[0].str);
	       }
#line 17703 "CParse/parser.c"
    break;

  case 730: /* exception_specification: THROW LPAREN parms RPAREN virt_specifier_seq  */
#line 11573 "CParse/parser.y"
                                                              {
		    (yyval.dtype) = default_dtype;
                    (yyval.dtype).throws = (yyvsp[-2].pl);
                    (yyval.dtype).throwf = NewString("1");
                    (yyval.dtype).final = (yyvsp[0].str);
	       }
#line 17714 "CParse/parser.c"
    break;

  case 731: /* exception_specification: NOEXCEPT virt_specifier_seq  */
#line 11579 "CParse/parser.y"
                                             {
		    (yyval.dtype) = default_dtype;
                    (yyval.dtype).nexcept = NewString("true");
		    (yyval.dtype).final = (yyvsp[0].str);
	       }
#line 17724 "CParse/parser.c"
    break;

  case 732: /* exception_specification: NOEXCEPT LPAREN expr RPAREN  */
#line 11584 "CParse/parser.y"
                                             {
		    (yyval.dtype) = default_dtype;
                    (yyval.dtype).nexcept = (yyvsp[-1].dtype).val;
	       }
#line 17733 "CParse/parser.c"
    break;

  case 733: /* exception_specification: NOEXCEPT LPAREN expr RPAREN virt_specifier_seq  */
#line 11588 "CParse/parser.y"
                                                                {     /* swig4ada: 'const char *what () const noexcept (true) override;', of oneTBB. */
		    (yyval.dtype) = default_dtype;
                    (yyval.dtype).nexcept = (yyvsp[-2].dtype).val;
		    (yyval.dtype).final = (yyvsp[0].str);
	       }
#line 17743 "CParse/parser.c"
    break;

  case 734: /* qualifiers_exception_specification: cv_ref_qualifier  */
#line 11595 "CParse/parser.y"
                                                      {
		    (yyval.dtype) = default_dtype;
                    (yyval.dtype).qualifier = (yyvsp[0].dtype).qualifier;
                    (yyval.dtype).refqualifier = (yyvsp[0].dtype).refqualifier;
               }
#line 17753 "CParse/parser.c"
    break;

  case 735: /* qualifiers_exception_specification: exception_specification  */
#line 11600 "CParse/parser.y"
                                         {
		    (yyval.dtype) = (yyvsp[0].dtype);
               }
#line 17761 "CParse/parser.c"
    break;

  case 736: /* qualifiers_exception_specification: cv_ref_qualifier exception_specification  */
#line 11603 "CParse/parser.y"
                                                          {
		    (yyval.dtype) = (yyvsp[0].dtype);
                    (yyval.dtype).qualifier = (yyvsp[-1].dtype).qualifier;
                    (yyval.dtype).refqualifier = (yyvsp[-1].dtype).refqualifier;
               }
#line 17771 "CParse/parser.c"
    break;

  case 738: /* cpp_const: qualifiers_exception_specification REQUIRES constraint  */
#line 11611 "CParse/parser.y"
                                                                        {
                 (yyval.dtype) = (yyvsp[-2].dtype);
                 (yyval.dtype).constraint_node = (yyvsp[0].node);
               }
#line 17780 "CParse/parser.c"
    break;

  case 739: /* cpp_const: REQUIRES constraint  */
#line 11615 "CParse/parser.y"
                                     {
                 (yyval.dtype) = default_dtype;
                 (yyval.dtype).constraint_node = (yyvsp[0].node);
               }
#line 17789 "CParse/parser.c"
    break;

  case 740: /* cpp_const: %empty  */
#line 11619 "CParse/parser.y"
                        {
                 (yyval.dtype) = default_dtype;
               }
#line 17797 "CParse/parser.c"
    break;

  case 741: /* ctor_end: cpp_const ctor_initializer SEMI  */
#line 11624 "CParse/parser.y"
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
#line 17813 "CParse/parser.c"
    break;

  case 742: /* ctor_end: cpp_const ctor_initializer LBRACE  */
#line 11635 "CParse/parser.y"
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
#line 17829 "CParse/parser.c"
    break;

  case 743: /* ctor_end: LPAREN parms RPAREN SEMI  */
#line 11646 "CParse/parser.y"
                                          { 
                    Clear(scanner_ccode); 
		    (yyval.decl) = default_decl;
                    (yyval.decl).parms = (yyvsp[-2].pl); 
                    (yyval.decl).have_parms = 1; 
               }
#line 17840 "CParse/parser.c"
    break;

  case 744: /* ctor_end: LPAREN parms RPAREN LBRACE  */
#line 11652 "CParse/parser.y"
                                            {
                    if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
		    (yyval.decl) = default_decl;
                    (yyval.decl).parms = (yyvsp[-2].pl); 
                    (yyval.decl).have_parms = 1; 
               }
#line 17851 "CParse/parser.c"
    break;

  case 745: /* ctor_end: EQUAL definetype SEMI  */
#line 11658 "CParse/parser.y"
                                       { 
		    (yyval.decl) = default_decl;
                    (yyval.decl).defarg = (yyvsp[-1].dtype).val; 
		    (yyval.decl).stringdefarg = (yyvsp[-1].dtype).stringval;
		    (yyval.decl).numdefarg = (yyvsp[-1].dtype).numval;
               }
#line 17862 "CParse/parser.c"
    break;

  case 746: /* ctor_end: exception_specification EQUAL default_delete SEMI  */
#line 11664 "CParse/parser.y"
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
#line 17879 "CParse/parser.c"
    break;

  case 753: /* mem_initializer: idcolon LPAREN  */
#line 11688 "CParse/parser.y"
                                 {
		  if (skip_balanced('(',')') < 0) Exit(EXIT_FAILURE);
		  Clear(scanner_ccode);
		}
#line 17888 "CParse/parser.c"
    break;

  case 754: /* mem_initializer: idcolon LBRACE  */
#line 11700 "CParse/parser.y"
                                 {
		  if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
		  Clear(scanner_ccode);
		}
#line 17897 "CParse/parser.c"
    break;

  case 755: /* less_valparms_greater: LESSTHAN valparms GREATERTHAN  */
#line 11706 "CParse/parser.y"
                                                      {
                     String *s = NewStringEmpty();
                     SwigType_add_template(s,(yyvsp[-1].p));
		     (yyval.str) = s;
		     scanner_last_id(1);
                }
#line 17908 "CParse/parser.c"
    break;

  case 757: /* identifier: OVERRIDE  */
#line 11716 "CParse/parser.y"
                          { (yyval.id) = Swig_copy_string("override"); }
#line 17914 "CParse/parser.c"
    break;

  case 758: /* identifier: FINAL  */
#line 11717 "CParse/parser.y"
                       { (yyval.id) = Swig_copy_string("final"); }
#line 17920 "CParse/parser.c"
    break;

  case 760: /* idstring: default_delete  */
#line 11721 "CParse/parser.y"
                                { (yyval.id) = Char((yyvsp[0].dtype).val); }
#line 17926 "CParse/parser.c"
    break;

  case 761: /* idstring: string  */
#line 11722 "CParse/parser.y"
                        { (yyval.id) = Char((yyvsp[0].str)); }
#line 17932 "CParse/parser.c"
    break;

  case 763: /* idstringopt: %empty  */
#line 11726 "CParse/parser.y"
                        { (yyval.id) = 0; }
#line 17938 "CParse/parser.c"
    break;

  case 764: /* idcolon: idtemplate idcolontail  */
#line 11729 "CParse/parser.y"
                                        { 
		 (yyval.str) = NewStringf("%s%s", (yyvsp[-1].str), (yyvsp[0].str));
		 Delete((yyvsp[0].str));
		 swig4ada_work_out_arguments((yyval.str));     /* swig4ada: and in the next three. */
               }
#line 17948 "CParse/parser.c"
    break;

  case 765: /* idcolon: NONID DCOLON idtemplatetemplate idcolontail  */
#line 11734 "CParse/parser.y"
                                                             {
		 (yyval.str) = NewStringf("::%s%s",(yyvsp[-1].str),(yyvsp[0].str));
                 Delete((yyvsp[0].str));
		 swig4ada_work_out_arguments((yyval.str));
               }
#line 17958 "CParse/parser.c"
    break;

  case 766: /* idcolon: idtemplate  */
#line 11739 "CParse/parser.y"
                            {
		 (yyval.str) = NewString((yyvsp[0].str));
		 swig4ada_work_out_arguments((yyval.str));
   	       }
#line 17967 "CParse/parser.c"
    break;

  case 767: /* idcolon: NONID DCOLON idtemplatetemplate  */
#line 11743 "CParse/parser.y"
                                                 {
		 (yyval.str) = NewStringf("::%s",(yyvsp[0].str));
		 swig4ada_work_out_arguments((yyval.str));
               }
#line 17976 "CParse/parser.c"
    break;

  case 768: /* idcolon: OPERATOR  */
#line 11747 "CParse/parser.y"
                                    {
		 (yyval.str) = (yyvsp[0].str);
	       }
#line 17984 "CParse/parser.c"
    break;

  case 769: /* idcolon: OPERATOR less_valparms_greater  */
#line 11750 "CParse/parser.y"
                                                {
		 (yyval.str) = (yyvsp[-1].str);
		 Append((yyval.str), (yyvsp[0].str));
		 Delete((yyvsp[0].str));
	       }
#line 17994 "CParse/parser.c"
    break;

  case 770: /* idcolon: NONID DCOLON OPERATOR  */
#line 11755 "CParse/parser.y"
                                       {
		 (yyval.str) = (yyvsp[0].str);
		 Insert((yyval.str), 0, "::");
               }
#line 18003 "CParse/parser.c"
    break;

  case 771: /* idcolon: NONID DCOLON OPERATOR less_valparms_greater  */
#line 11759 "CParse/parser.y"
                                                             {     /* swig4ada: and in 'idcolontail'. */
		 (yyval.str) = (yyvsp[-1].str);
		 Insert((yyval.str), 0, "::");
		 Append((yyval.str), (yyvsp[0].str));
		 Delete((yyvsp[0].str));
               }
#line 18014 "CParse/parser.c"
    break;

  case 772: /* idcolontail: DCOLON idtemplatetemplate idcolontail  */
#line 11767 "CParse/parser.y"
                                                           {
                   (yyval.str) = NewStringf("::%s%s",(yyvsp[-1].str),(yyvsp[0].str));
		   Delete((yyvsp[0].str));
               }
#line 18023 "CParse/parser.c"
    break;

  case 773: /* idcolontail: DCOLON idtemplatetemplate  */
#line 11771 "CParse/parser.y"
                                           {
                   (yyval.str) = NewStringf("::%s",(yyvsp[0].str));
               }
#line 18031 "CParse/parser.c"
    break;

  case 774: /* idcolontail: DCOLON OPERATOR  */
#line 11774 "CParse/parser.y"
                                 {
		   (yyval.str) = (yyvsp[0].str);
		   Insert((yyval.str), 0, "::");
               }
#line 18040 "CParse/parser.c"
    break;

  case 775: /* idcolontail: DCOLON OPERATOR less_valparms_greater  */
#line 11778 "CParse/parser.y"
                                                       {     /* 'L::operator<< <int>' */
		   (yyval.str) = (yyvsp[-1].str);
		   Insert((yyval.str), 0, "::");
		   Append((yyval.str), (yyvsp[0].str));
		   Delete((yyvsp[0].str));
               }
#line 18051 "CParse/parser.c"
    break;

  case 776: /* idcolontail: DCNOT idtemplate  */
#line 11784 "CParse/parser.y"
                                  {
		 (yyval.str) = NewStringf("::~%s",(yyvsp[0].str));
               }
#line 18059 "CParse/parser.c"
    break;

  case 777: /* idtemplate: identifier  */
#line 11790 "CParse/parser.y"
                           {
		(yyval.str) = NewString((yyvsp[0].id));
	      }
#line 18067 "CParse/parser.c"
    break;

  case 778: /* idtemplate: identifier less_valparms_greater  */
#line 11793 "CParse/parser.y"
                                                 {
		(yyval.str) = NewString((yyvsp[-1].id));
		Append((yyval.str), (yyvsp[0].str));
		Delete((yyvsp[0].str));
	      }
#line 18077 "CParse/parser.c"
    break;

  case 780: /* idtemplatetemplate: TEMPLATE identifier  */
#line 11801 "CParse/parser.y"
                                    {
		/* swig4ada: a template which is an argument of another, 'apply<Q::template fn>'. */
		(yyval.str) = NewString((yyvsp[0].id));
	      }
#line 18086 "CParse/parser.c"
    break;

  case 781: /* idtemplatetemplate: TEMPLATE identifier less_valparms_greater  */
#line 11805 "CParse/parser.y"
                                                          {
		(yyval.str) = NewString((yyvsp[-1].id));
		Append((yyval.str), (yyvsp[0].str));
		Delete((yyvsp[0].str));
	      }
#line 18096 "CParse/parser.c"
    break;

  case 782: /* idcolonnt: identifier idcolontailnt  */
#line 11813 "CParse/parser.y"
                                         {
		 (yyval.str) = NewStringf("%s%s", (yyvsp[-1].id), (yyvsp[0].str));
		 Delete((yyvsp[0].str));
               }
#line 18105 "CParse/parser.c"
    break;

  case 783: /* idcolonnt: NONID DCOLON identifier idcolontailnt  */
#line 11817 "CParse/parser.y"
                                                       {
		 (yyval.str) = NewStringf("::%s%s",(yyvsp[-1].id),(yyvsp[0].str));
                 Delete((yyvsp[0].str));
               }
#line 18114 "CParse/parser.c"
    break;

  case 784: /* idcolonnt: identifier  */
#line 11821 "CParse/parser.y"
                            {
		 (yyval.str) = NewString((yyvsp[0].id));
   	       }
#line 18122 "CParse/parser.c"
    break;

  case 785: /* idcolonnt: NONID DCOLON identifier  */
#line 11824 "CParse/parser.y"
                                         {
		 (yyval.str) = NewStringf("::%s",(yyvsp[0].id));
               }
#line 18130 "CParse/parser.c"
    break;

  case 786: /* idcolonnt: OPERATOR  */
#line 11827 "CParse/parser.y"
                          {
		 (yyval.str) = (yyvsp[0].str);
	       }
#line 18138 "CParse/parser.c"
    break;

  case 787: /* idcolonnt: NONID DCOLON OPERATOR  */
#line 11830 "CParse/parser.y"
                                       {
		 (yyval.str) = (yyvsp[0].str);
		 Insert((yyval.str), 0, "::");
               }
#line 18147 "CParse/parser.c"
    break;

  case 788: /* idcolontailnt: DCOLON identifier idcolontailnt  */
#line 11836 "CParse/parser.y"
                                                      {
                   (yyval.str) = NewStringf("::%s%s",(yyvsp[-1].id),(yyvsp[0].str));
		   Delete((yyvsp[0].str));
               }
#line 18156 "CParse/parser.c"
    break;

  case 789: /* idcolontailnt: DCOLON identifier  */
#line 11840 "CParse/parser.y"
                                   {
                   (yyval.str) = NewStringf("::%s",(yyvsp[0].id));
               }
#line 18164 "CParse/parser.c"
    break;

  case 790: /* idcolontailnt: DCOLON OPERATOR  */
#line 11843 "CParse/parser.y"
                                 {
		   (yyval.str) = (yyvsp[0].str);
		   Insert((yyval.str), 0, "::");
               }
#line 18173 "CParse/parser.c"
    break;

  case 791: /* idcolontailnt: DCNOT identifier  */
#line 11847 "CParse/parser.y"
                                  {
		 (yyval.str) = NewStringf("::~%s",(yyvsp[0].id));
               }
#line 18181 "CParse/parser.c"
    break;

  case 792: /* string: string STRING  */
#line 11853 "CParse/parser.y"
                                   { 
		   (yyval.str) = (yyvsp[-1].str);
		   /* swig4ada: the whole is of the prefix which a part of it has ('"a" u"b"'). */
		   if (!Getmeta((yyval.str), "prefix") && Getmeta((yyvsp[0].str), "prefix")) Setmeta((yyval.str), "prefix", Getmeta((yyvsp[0].str), "prefix"));
		   Append((yyval.str), (yyvsp[0].str));
		   Delete((yyvsp[0].str));
	       }
#line 18193 "CParse/parser.c"
    break;

  case 794: /* wstring: wstring WSTRING  */
#line 11862 "CParse/parser.y"
                                     {
		   // Concatenated wide strings: L"str1" L"str2"
		   (yyval.str) = (yyvsp[-1].str);
		   Append((yyval.str), (yyvsp[0].str));
		   Delete((yyvsp[0].str));
	       }
#line 18204 "CParse/parser.c"
    break;

  case 795: /* wstring: wstring STRING  */
#line 11868 "CParse/parser.y"
                                    {
		   // Concatenated wide string and normal string literal: L"str1" "str2" (C++11).
		   (yyval.str) = (yyvsp[-1].str);
		   Append((yyval.str), (yyvsp[0].str));
		   Delete((yyvsp[0].str));
	       }
#line 18215 "CParse/parser.c"
    break;

  case 796: /* wstring: string WSTRING  */
#line 11874 "CParse/parser.y"
                                    {
		   // Concatenated normal string and wide string literal: "str1" L"str2" (C++11).
		   (yyval.str) = (yyvsp[-1].str);
		   Append((yyval.str), (yyvsp[0].str));
		   Delete((yyvsp[0].str));
	       }
#line 18226 "CParse/parser.c"
    break;

  case 799: /* stringbrace: LBRACE  */
#line 11884 "CParse/parser.y"
                        {
		  if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
		  (yyval.str) = NewString(scanner_ccode);
               }
#line 18235 "CParse/parser.c"
    break;

  case 801: /* options: LPAREN kwargs RPAREN  */
#line 11891 "CParse/parser.y"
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
#line 18253 "CParse/parser.c"
    break;

  case 802: /* options: %empty  */
#line 11904 "CParse/parser.y"
                        { (yyval.node) = 0; }
#line 18259 "CParse/parser.c"
    break;

  case 803: /* kwargs: kwargs_builder  */
#line 11908 "CParse/parser.y"
                                {
		 (yyval.node) = (yyvsp[0].nodebuilder).node;
	       }
#line 18267 "CParse/parser.c"
    break;

  case 804: /* kwargs_builder: idstring EQUAL stringnum  */
#line 11913 "CParse/parser.y"
                                          {
		 Node *n = NewHash();
		 Setattr(n, "name", (yyvsp[-2].id));
		 Setattr(n, "value", (yyvsp[0].str));
		 Delete((yyvsp[0].str));
		 (yyval.nodebuilder).node = (yyval.nodebuilder).last = n;
	       }
#line 18279 "CParse/parser.c"
    break;

  case 805: /* kwargs_builder: kwargs_builder COMMA idstring EQUAL stringnum  */
#line 11920 "CParse/parser.y"
                                                                   {
		 (yyval.nodebuilder) = (yyvsp[-4].nodebuilder);
		 Node *n = NewHash();
		 Setattr(n, "name", (yyvsp[-2].id));
		 Setattr(n, "value", (yyvsp[0].str));
		 Delete((yyvsp[0].str));
		 set_nextSibling((yyval.nodebuilder).last, n);
		 (yyval.nodebuilder).last = n;
	       }
#line 18293 "CParse/parser.c"
    break;

  case 806: /* kwargs_builder: idstring  */
#line 11929 "CParse/parser.y"
                          {
		 Node *n = NewHash();
		 Setattr(n, "name", (yyvsp[0].id));
		 (yyval.nodebuilder).node = (yyval.nodebuilder).last = n;
	       }
#line 18303 "CParse/parser.c"
    break;

  case 807: /* kwargs_builder: kwargs_builder COMMA idstring  */
#line 11934 "CParse/parser.y"
                                                   {
		 (yyval.nodebuilder) = (yyvsp[-2].nodebuilder);
		 Node *n = NewHash();
		 Setattr(n, "name", (yyvsp[0].id));
		 set_nextSibling((yyval.nodebuilder).last, n);
		 (yyval.nodebuilder).last = n;
	       }
#line 18315 "CParse/parser.c"
    break;

  case 808: /* kwargs_builder: idstring EQUAL stringtype  */
#line 11941 "CParse/parser.y"
                                           {
		 Node *n = (yyvsp[0].node);
		 Setattr(n, "name", (yyvsp[-2].id));
		 (yyval.nodebuilder).node = (yyval.nodebuilder).last = n;
	       }
#line 18325 "CParse/parser.c"
    break;

  case 809: /* kwargs_builder: kwargs_builder COMMA idstring EQUAL stringtype  */
#line 11946 "CParse/parser.y"
                                                                    {
		 (yyval.nodebuilder) = (yyvsp[-4].nodebuilder);
		 Node *n = (yyvsp[0].node);
		 Setattr(n, "name", (yyvsp[-2].id));
		 set_nextSibling((yyval.nodebuilder).last, n);
		 (yyval.nodebuilder).last = n;
	       }
#line 18337 "CParse/parser.c"
    break;

  case 811: /* stringnum: exprnum  */
#line 11956 "CParse/parser.y"
                         {
		 (yyval.str) = (yyvsp[0].dtype).val;
               }
#line 18345 "CParse/parser.c"
    break;


#line 18349 "CParse/parser.c"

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

#line 11961 "CParse/parser.y"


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

