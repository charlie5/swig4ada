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

/* '%template (points) std::vector<struct point>;' of C++ makes the instance which a function names, whose type the type pass
   has without the keyword: with it the two were two types, in upstream too, and the function was left out. */
static void swig4ada_take_the_keywords_off(ParmList *arguments) {
  static const char *const keywords[] = {"struct ", "class ", "union ", "enum ", 0};
  Parm *a;
  for (a = cparse_cplusplus ? arguments : 0; a; a = nextSibling(a)) {
    String *type = Getattr(a, "value") ? 0 : Getattr(a, "type");
    int i;
    for (i = 0; type && keywords[i]; i++) {
      char *at = strstr(Char(type), keywords[i]);
      while (at) {
	int place = (int) (at - Char(type));
	if (place == 0 || strchr(".(,", at[-1]))
	  Delslice(type, place, place + (int) strlen(keywords[i]));
	else
	  place++;
	at = strstr(Char(type) + place, keywords[i]);
      }
    }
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
      if (GetFlag(n, "ada:after_bits"))     /* A bit-field with no name is between the two ('a : 1, : 2, b : 3;'). */
	number++;
      SetInt(n, "ada:member", number);
    }
    SetInt(currentOuterClass, "ada:members", number + 1);
  }
}

/* swig4ada: notes a bit-field with no name on its class: it takes part in the layout of that, so its line, width and type are noted
   for a language module which lays the class out itself, and the number of its place among the members. In C++ the name of an
   enumeration stands for it with no keyword, which the core's own search for a name does not read. */
static void swig4ada_note_bits(const String *width, const SwigType *type, int line, int place) {
  if (currentOuterClass) {
    List *fields = Getattr(currentOuterClass, "anonymous_bitfields");
    int keyword = (cparse_cplusplus && Strncmp(type, "enum ", 5) == 0 && Char(type)[5] != '$') ? 5 : 0;
    String *field = NewStringf("%d|%s|%s|%d", line, width, Char(type) + keyword, place);
    if (!fields) {
      fields = NewList();
      Setattr(currentOuterClass, "anonymous_bitfields", fields);
      Delete(fields);
      fields = Getattr(currentOuterClass, "anonymous_bitfields");
    }
    Append(fields, field);
    Delete(field);
  }
}

/* swig4ada: takes those with no name out of the list of a declaration ('unsigned short a : 1, : 2, b : 2;'), which was a syntax
   error, and gives what is left of the list. 'after_bits' is set where one is ahead of the whole of it ('int : 5, c : 2;'). */
static Node *swig4ada_less_unnamed_bits(Node *list, const SwigType *type, int after_bits) {
  Node *first = 0, *last = 0, *n, *next;
  int place = swig4ada_next_member();
  for (n = list; n; n = next) {
    next = nextSibling(n);
    if (Equal(nodeType(n), "ada:bits")) {
      swig4ada_note_bits(Getattr(n, "bitfield"), type, Getline(n), place);
      after_bits = 1;
      continue;
    }
    if (after_bits) {
      SetFlag(n, "ada:after_bits");
      place++;
      after_bits = 0;
    }
    if (last) {
      set_nextSibling(last, n);
      set_previousSibling(n, last);
    } else {
      first = n;
      set_previousSibling(n, 0);
    }
    last = n;
  }
  if (last)
    set_nextSibling(last, 0);
  return first;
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
  List *declared = Getattr(kept, "unnamed_nested:members");
  while (c) {
    Node *next = nextSibling(c);
    Node *given = 0;
    if (swig4ada_hands_on(kept, outer, c)) {
      removeNode(c);
      Delattr(c, "sym:name");      /* It is entered again, in the scope of the outer class, where a member of its type seeks it. */
      Delattr(c, "sym:symtab");
      given = c;
    } else if (cparse_cplusplus && Len(declared) && Equal(nodeType(c), "class") && Getattr(c, "name")) {
      /* Those of a class with a name, which is met by the core no more than the one which holds it is ('now_Cell_tone'). */
      String *member = Getitem(declared, 0);
      List *named = NewList();
      String *both = NewStringf("%.*s_%s|", (int) (strchr(Char(member), '|') - Char(member)), Char(member), Getattr(c, "name"));
      Append(named, both);
      Setattr(c, "unnamed_nested:members", named);
      given = swig4ada_enumerations_of(c, outer);
      Delattr(c, "unnamed_nested:members");
      Delete(both);
      Delete(named);
    }
    if (given) {
      if (last) {
	set_nextSibling(last, given);
	set_previousSibling(given, last);
      } else {
	first = given;
      }
      for (last = given; nextSibling(last); last = nextSibling(last))
	;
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


#line 3482 "CParse/parser.c"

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
  YYSYMBOL_VALUE_IN_BRACES = 125,          /* VALUE_IN_BRACES  */
  YYSYMBOL_LESSTHANOREQUALTO = 126,        /* LESSTHANOREQUALTO  */
  YYSYMBOL_GREATERTHANOREQUALTO = 127,     /* GREATERTHANOREQUALTO  */
  YYSYMBOL_EQUALTO = 128,                  /* EQUALTO  */
  YYSYMBOL_NOTEQUALTO = 129,               /* NOTEQUALTO  */
  YYSYMBOL_LESSEQUALGREATER = 130,         /* LESSEQUALGREATER  */
  YYSYMBOL_ARROW = 131,                    /* ARROW  */
  YYSYMBOL_ARROWSTAR = 132,                /* ARROWSTAR  */
  YYSYMBOL_QUESTIONMARK = 133,             /* QUESTIONMARK  */
  YYSYMBOL_TYPES = 134,                    /* TYPES  */
  YYSYMBOL_PARMS = 135,                    /* PARMS  */
  YYSYMBOL_NONID = 136,                    /* NONID  */
  YYSYMBOL_DSTAR = 137,                    /* DSTAR  */
  YYSYMBOL_DCNOT = 138,                    /* DCNOT  */
  YYSYMBOL_TEMPLATE = 139,                 /* TEMPLATE  */
  YYSYMBOL_OPERATOR = 140,                 /* OPERATOR  */
  YYSYMBOL_CONVERSIONOPERATOR = 141,       /* CONVERSIONOPERATOR  */
  YYSYMBOL_PARSETYPE = 142,                /* PARSETYPE  */
  YYSYMBOL_PARSEPARM = 143,                /* PARSEPARM  */
  YYSYMBOL_PARSEPARMS = 144,               /* PARSEPARMS  */
  YYSYMBOL_DOXYGENSTRING = 145,            /* DOXYGENSTRING  */
  YYSYMBOL_DOXYGENPOSTSTRING = 146,        /* DOXYGENPOSTSTRING  */
  YYSYMBOL_LOR = 147,                      /* LOR  */
  YYSYMBOL_LAND = 148,                     /* LAND  */
  YYSYMBOL_OR = 149,                       /* OR  */
  YYSYMBOL_XOR = 150,                      /* XOR  */
  YYSYMBOL_AND = 151,                      /* AND  */
  YYSYMBOL_LSHIFT = 152,                   /* LSHIFT  */
  YYSYMBOL_RSHIFT = 153,                   /* RSHIFT  */
  YYSYMBOL_PLUS = 154,                     /* PLUS  */
  YYSYMBOL_MINUS = 155,                    /* MINUS  */
  YYSYMBOL_STAR = 156,                     /* STAR  */
  YYSYMBOL_SLASH = 157,                    /* SLASH  */
  YYSYMBOL_MODULO = 158,                   /* MODULO  */
  YYSYMBOL_UMINUS = 159,                   /* UMINUS  */
  YYSYMBOL_NOT = 160,                      /* NOT  */
  YYSYMBOL_LNOT = 161,                     /* LNOT  */
  YYSYMBOL_CAST = 162,                     /* CAST  */
  YYSYMBOL_DCOLON = 163,                   /* DCOLON  */
  YYSYMBOL_YYACCEPT = 164,                 /* $accept  */
  YYSYMBOL_program = 165,                  /* program  */
  YYSYMBOL_interface = 166,                /* interface  */
  YYSYMBOL_declaration = 167,              /* declaration  */
  YYSYMBOL_swig_directive = 168,           /* swig_directive  */
  YYSYMBOL_extend_directive = 169,         /* extend_directive  */
  YYSYMBOL_170_1 = 170,                    /* $@1  */
  YYSYMBOL_apply_directive = 171,          /* apply_directive  */
  YYSYMBOL_clear_directive = 172,          /* clear_directive  */
  YYSYMBOL_constant_directive = 173,       /* constant_directive  */
  YYSYMBOL_echo_directive = 174,           /* echo_directive  */
  YYSYMBOL_stringtype = 175,               /* stringtype  */
  YYSYMBOL_fname = 176,                    /* fname  */
  YYSYMBOL_fragment_directive = 177,       /* fragment_directive  */
  YYSYMBOL_include_directive = 178,        /* include_directive  */
  YYSYMBOL_179_2 = 179,                    /* @2  */
  YYSYMBOL_includetype = 180,              /* includetype  */
  YYSYMBOL_inline_directive = 181,         /* inline_directive  */
  YYSYMBOL_insert_directive = 182,         /* insert_directive  */
  YYSYMBOL_module_directive = 183,         /* module_directive  */
  YYSYMBOL_native_directive = 184,         /* native_directive  */
  YYSYMBOL_pragma_directive = 185,         /* pragma_directive  */
  YYSYMBOL_pragma_arg = 186,               /* pragma_arg  */
  YYSYMBOL_pragma_lang = 187,              /* pragma_lang  */
  YYSYMBOL_rename_directive = 188,         /* rename_directive  */
  YYSYMBOL_rename_namewarn = 189,          /* rename_namewarn  */
  YYSYMBOL_feature_directive = 190,        /* feature_directive  */
  YYSYMBOL_stringbracesemi = 191,          /* stringbracesemi  */
  YYSYMBOL_featattr = 192,                 /* featattr  */
  YYSYMBOL_varargs_directive = 193,        /* varargs_directive  */
  YYSYMBOL_varargs_parms = 194,            /* varargs_parms  */
  YYSYMBOL_typemap_directive = 195,        /* typemap_directive  */
  YYSYMBOL_typemap_type = 196,             /* typemap_type  */
  YYSYMBOL_tm_list = 197,                  /* tm_list  */
  YYSYMBOL_tm_list_builder = 198,          /* tm_list_builder  */
  YYSYMBOL_typemap_parm = 199,             /* typemap_parm  */
  YYSYMBOL_types_directive = 200,          /* types_directive  */
  YYSYMBOL_template_directive = 201,       /* template_directive  */
  YYSYMBOL_warn_directive = 202,           /* warn_directive  */
  YYSYMBOL_c_declaration = 203,            /* c_declaration  */
  YYSYMBOL_204_3 = 204,                    /* $@3  */
  YYSYMBOL_205_4 = 205,                    /* $@4  */
  YYSYMBOL_aliased_type = 206,             /* aliased_type  */
  YYSYMBOL_c_decl = 207,                   /* c_decl  */
  YYSYMBOL_auto_type = 208,                /* auto_type  */
  YYSYMBOL_c_decl_tail = 209,              /* c_decl_tail  */
  YYSYMBOL_210_5 = 210,                    /* $@5  */
  YYSYMBOL_211_6 = 211,                    /* $@6  */
  YYSYMBOL_c_decl_after_braces = 212,      /* c_decl_after_braces  */
  YYSYMBOL_213_7 = 213,                    /* @7  */
  YYSYMBOL_214_8 = 214,                    /* $@8  */
  YYSYMBOL_value_in_brackets = 215,        /* value_in_brackets  */
  YYSYMBOL_initializer = 216,              /* initializer  */
  YYSYMBOL_217_9 = 217,                    /* @9  */
  YYSYMBOL_218_10 = 218,                   /* @10  */
  YYSYMBOL_cpp_trailing_rettype = 219,     /* cpp_trailing_rettype  */
  YYSYMBOL_cpp_trailing_declarator = 220,  /* cpp_trailing_declarator  */
  YYSYMBOL_cpp_lambda_decl = 221,          /* cpp_lambda_decl  */
  YYSYMBOL_lambda_constexpr = 222,         /* lambda_constexpr  */
  YYSYMBOL_lambda_introducer = 223,        /* lambda_introducer  */
  YYSYMBOL_lambda_template = 224,          /* lambda_template  */
  YYSYMBOL_lambda_body = 225,              /* lambda_body  */
  YYSYMBOL_lambda_tail = 226,              /* lambda_tail  */
  YYSYMBOL_227_11 = 227,                   /* $@11  */
  YYSYMBOL_c_enum_key = 228,               /* c_enum_key  */
  YYSYMBOL_c_enum_inherit = 229,           /* c_enum_inherit  */
  YYSYMBOL_c_enum_forward_decl = 230,      /* c_enum_forward_decl  */
  YYSYMBOL_enum_closed = 231,              /* enum_closed  */
  YYSYMBOL_enum_opened = 232,              /* enum_opened  */
  YYSYMBOL_c_enum_decl = 233,              /* c_enum_decl  */
  YYSYMBOL_c_constructor_decl = 234,       /* c_constructor_decl  */
  YYSYMBOL_deduction_guide = 235,          /* deduction_guide  */
  YYSYMBOL_cpp_declaration = 236,          /* cpp_declaration  */
  YYSYMBOL_cpp_class_decl = 237,           /* cpp_class_decl  */
  YYSYMBOL_238_12 = 238,                   /* @12  */
  YYSYMBOL_239_13 = 239,                   /* $@13  */
  YYSYMBOL_240_14 = 240,                   /* @14  */
  YYSYMBOL_241_15 = 241,                   /* $@15  */
  YYSYMBOL_storage_after_definition = 242, /* storage_after_definition  */
  YYSYMBOL_cpp_opt_declarators = 243,      /* cpp_opt_declarators  */
  YYSYMBOL_cpp_forward_class_decl = 244,   /* cpp_forward_class_decl  */
  YYSYMBOL_cpp_template_decl = 245,        /* cpp_template_decl  */
  YYSYMBOL_246_16 = 246,                   /* $@16  */
  YYSYMBOL_cpp_template_possible = 247,    /* cpp_template_possible  */
  YYSYMBOL_cpp_concept_decl = 248,         /* cpp_concept_decl  */
  YYSYMBOL_249_17 = 249,                   /* @17  */
  YYSYMBOL_template_parms = 250,           /* template_parms  */
  YYSYMBOL_template_parms_builder = 251,   /* template_parms_builder  */
  YYSYMBOL_templateparameter = 252,        /* templateparameter  */
  YYSYMBOL_using_declarator = 253,         /* using_declarator  */
  YYSYMBOL_using_declarators = 254,        /* using_declarators  */
  YYSYMBOL_cpp_using_decl = 255,           /* cpp_using_decl  */
  YYSYMBOL_using_conversion = 256,         /* using_conversion  */
  YYSYMBOL_using_scope = 257,              /* using_scope  */
  YYSYMBOL_cpp_namespace_decl = 258,       /* cpp_namespace_decl  */
  YYSYMBOL_259_18 = 259,                   /* @18  */
  YYSYMBOL_260_19 = 260,                   /* @19  */
  YYSYMBOL_cpp_members = 261,              /* cpp_members  */
  YYSYMBOL_cpp_members_builder = 262,      /* cpp_members_builder  */
  YYSYMBOL_cpp_member_no_dox = 263,        /* cpp_member_no_dox  */
  YYSYMBOL_cpp_member = 264,               /* cpp_member  */
  YYSYMBOL_265_20 = 265,                   /* $@20  */
  YYSYMBOL_cpp_constructor_decl = 266,     /* cpp_constructor_decl  */
  YYSYMBOL_cpp_destructor_decl = 267,      /* cpp_destructor_decl  */
  YYSYMBOL_cpp_conversion_operator = 268,  /* cpp_conversion_operator  */
  YYSYMBOL_cpp_catch_decl = 269,           /* cpp_catch_decl  */
  YYSYMBOL_cpp_static_assert = 270,        /* cpp_static_assert  */
  YYSYMBOL_cpp_protection_decl = 271,      /* cpp_protection_decl  */
  YYSYMBOL_cpp_swig_directive = 272,       /* cpp_swig_directive  */
  YYSYMBOL_cpp_vend = 273,                 /* cpp_vend  */
  YYSYMBOL_anonymous_bitfield = 274,       /* anonymous_bitfield  */
  YYSYMBOL_anon_bitfield_type = 275,       /* anon_bitfield_type  */
  YYSYMBOL_storage_class = 276,            /* storage_class  */
  YYSYMBOL_storage_class_list = 277,       /* storage_class_list  */
  YYSYMBOL_storage_class_raw = 278,        /* storage_class_raw  */
  YYSYMBOL_parms = 279,                    /* parms  */
  YYSYMBOL_rawparms = 280,                 /* rawparms  */
  YYSYMBOL_parm_no_dox = 281,              /* parm_no_dox  */
  YYSYMBOL_auto_parameter_type = 282,      /* auto_parameter_type  */
  YYSYMBOL_parm = 283,                     /* parm  */
  YYSYMBOL_valparms = 284,                 /* valparms  */
  YYSYMBOL_valparms_builder = 285,         /* valparms_builder  */
  YYSYMBOL_valparm = 286,                  /* valparm  */
  YYSYMBOL_def_args = 287,                 /* def_args  */
  YYSYMBOL_qualified_parameters = 288,     /* qualified_parameters  */
  YYSYMBOL_parameter_declarator = 289,     /* parameter_declarator  */
  YYSYMBOL_plain_declarator = 290,         /* plain_declarator  */
  YYSYMBOL_declarator = 291,               /* declarator  */
  YYSYMBOL_notso_direct_declarator = 292,  /* notso_direct_declarator  */
  YYSYMBOL_direct_declarator = 293,        /* direct_declarator  */
  YYSYMBOL_abstract_declarator = 294,      /* abstract_declarator  */
  YYSYMBOL_direct_abstract_declarator = 295, /* direct_abstract_declarator  */
  YYSYMBOL_pointer = 296,                  /* pointer  */
  YYSYMBOL_further_member_pointer = 297,   /* further_member_pointer  */
  YYSYMBOL_member_pointer_tail = 298,      /* member_pointer_tail  */
  YYSYMBOL_unnamed_declarator = 299,       /* unnamed_declarator  */
  YYSYMBOL_qualifiers_of_a_type = 300,     /* qualifiers_of_a_type  */
  YYSYMBOL_noexcept_of_a_type = 301,       /* noexcept_of_a_type  */
  YYSYMBOL_cv_ref_qualifier = 302,         /* cv_ref_qualifier  */
  YYSYMBOL_ref_qualifier = 303,            /* ref_qualifier  */
  YYSYMBOL_type_qualifier = 304,           /* type_qualifier  */
  YYSYMBOL_type_qualifier_raw = 305,       /* type_qualifier_raw  */
  YYSYMBOL_type = 306,                     /* type  */
  YYSYMBOL_rawtype = 307,                  /* rawtype  */
  YYSYMBOL_type_right = 308,               /* type_right  */
  YYSYMBOL_decltype = 309,                 /* decltype  */
  YYSYMBOL_decltype_alone = 310,           /* decltype_alone  */
  YYSYMBOL_311_21 = 311,                   /* @21  */
  YYSYMBOL_312_22 = 312,                   /* @22  */
  YYSYMBOL_decltypeexpr = 313,             /* decltypeexpr  */
  YYSYMBOL_primitive_type = 314,           /* primitive_type  */
  YYSYMBOL_primitive_type_list = 315,      /* primitive_type_list  */
  YYSYMBOL_type_specifier = 316,           /* type_specifier  */
  YYSYMBOL_definetype = 317,               /* definetype  */
  YYSYMBOL_default_delete = 318,           /* default_delete  */
  YYSYMBOL_deleted_definition = 319,       /* deleted_definition  */
  YYSYMBOL_explicit_default = 320,         /* explicit_default  */
  YYSYMBOL_ename = 321,                    /* ename  */
  YYSYMBOL_constant_directives = 322,      /* constant_directives  */
  YYSYMBOL_optional_ignored_defines = 323, /* optional_ignored_defines  */
  YYSYMBOL_optional_enum_value_defines = 324, /* optional_enum_value_defines  */
  YYSYMBOL_enumlist = 325,                 /* enumlist  */
  YYSYMBOL_enumlist_item = 326,            /* enumlist_item  */
  YYSYMBOL_edecl_with_dox = 327,           /* edecl_with_dox  */
  YYSYMBOL_edecl = 328,                    /* edecl  */
  YYSYMBOL_etype = 329,                    /* etype  */
  YYSYMBOL_expr = 330,                     /* expr  */
  YYSYMBOL_opens_a_call = 331,             /* opens_a_call  */
  YYSYMBOL_exprmem = 332,                  /* exprmem  */
  YYSYMBOL_constraint = 333,               /* constraint  */
  YYSYMBOL_constraint_or = 334,            /* constraint_or  */
  YYSYMBOL_constraint_and = 335,           /* constraint_and  */
  YYSYMBOL_constraint_primary = 336,       /* constraint_primary  */
  YYSYMBOL_337_23 = 337,                   /* @23  */
  YYSYMBOL_requires_expression = 338,      /* requires_expression  */
  YYSYMBOL_requirement_parameter_list_opt = 339, /* requirement_parameter_list_opt  */
  YYSYMBOL_requirement_body = 340,         /* requirement_body  */
  YYSYMBOL_member_of_brackets = 341,       /* member_of_brackets  */
  YYSYMBOL_user_literal = 342,             /* user_literal  */
  YYSYMBOL_exprsimple = 343,               /* exprsimple  */
  YYSYMBOL_valexpr = 344,                  /* valexpr  */
  YYSYMBOL_exprnum = 345,                  /* exprnum  */
  YYSYMBOL_exprcomma = 346,                /* exprcomma  */
  YYSYMBOL_exprcompound = 347,             /* exprcompound  */
  YYSYMBOL_fold_operator = 348,            /* fold_operator  */
  YYSYMBOL_variadic_opt = 349,             /* variadic_opt  */
  YYSYMBOL_inherit = 350,                  /* inherit  */
  YYSYMBOL_raw_inherit = 351,              /* raw_inherit  */
  YYSYMBOL_352_24 = 352,                   /* $@24  */
  YYSYMBOL_base_list = 353,                /* base_list  */
  YYSYMBOL_base_specifier = 354,           /* base_specifier  */
  YYSYMBOL_355_25 = 355,                   /* @25  */
  YYSYMBOL_356_26 = 356,                   /* @26  */
  YYSYMBOL_base_name = 357,                /* base_name  */
  YYSYMBOL_access_specifier = 358,         /* access_specifier  */
  YYSYMBOL_templcpptype = 359,             /* templcpptype  */
  YYSYMBOL_cpptype = 360,                  /* cpptype  */
  YYSYMBOL_classkey = 361,                 /* classkey  */
  YYSYMBOL_classkeyopt = 362,              /* classkeyopt  */
  YYSYMBOL_opt_virtual = 363,              /* opt_virtual  */
  YYSYMBOL_virt_specifier_seq = 364,       /* virt_specifier_seq  */
  YYSYMBOL_virt_specifier_seq_opt = 365,   /* virt_specifier_seq_opt  */
  YYSYMBOL_requires_clause_opt = 366,      /* requires_clause_opt  */
  YYSYMBOL_class_virt_specifier_opt = 367, /* class_virt_specifier_opt  */
  YYSYMBOL_exception_specification = 368,  /* exception_specification  */
  YYSYMBOL_qualifiers_exception_specification = 369, /* qualifiers_exception_specification  */
  YYSYMBOL_cpp_const = 370,                /* cpp_const  */
  YYSYMBOL_ctor_end = 371,                 /* ctor_end  */
  YYSYMBOL_ctor_initializer = 372,         /* ctor_initializer  */
  YYSYMBOL_mem_initializer_list = 373,     /* mem_initializer_list  */
  YYSYMBOL_mem_initializer = 374,          /* mem_initializer  */
  YYSYMBOL_less_valparms_greater = 375,    /* less_valparms_greater  */
  YYSYMBOL_identifier = 376,               /* identifier  */
  YYSYMBOL_idstring = 377,                 /* idstring  */
  YYSYMBOL_idstringopt = 378,              /* idstringopt  */
  YYSYMBOL_idcolon = 379,                  /* idcolon  */
  YYSYMBOL_idcolontail = 380,              /* idcolontail  */
  YYSYMBOL_idtemplate = 381,               /* idtemplate  */
  YYSYMBOL_idtemplatetemplate = 382,       /* idtemplatetemplate  */
  YYSYMBOL_idcolonnt = 383,                /* idcolonnt  */
  YYSYMBOL_idcolontailnt = 384,            /* idcolontailnt  */
  YYSYMBOL_string = 385,                   /* string  */
  YYSYMBOL_wstring = 386,                  /* wstring  */
  YYSYMBOL_stringbrace = 387,              /* stringbrace  */
  YYSYMBOL_options = 388,                  /* options  */
  YYSYMBOL_kwargs = 389,                   /* kwargs  */
  YYSYMBOL_kwargs_builder = 390,           /* kwargs_builder  */
  YYSYMBOL_stringnum = 391                 /* stringnum  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;


/* Second part of user prologue.  */
#line 3753 "CParse/parser.y"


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
 * of one, with brackets ('*p', 'table [0]', 'p->next', '(q.name)'), and a call ('f (1)', 'q.size ()', 'the_callback (2)', 'Point (3)').
 * Each is worked out from the declaration of the name and of the members. An operator of two operands, but for a comma, and an
 * operator which a class may define itself are not read. */
struct swig4ada_operand {
  SwigType *declared;     /* That which its declaration states, of a name or a member which stands in no brackets. */
  SwigType *type;         /* That of the expression: less a reference, and with the qualifiers of the object. */
  int is_object;          /* 1 of an lvalue, 2 of one which is about to end ('make ().name', and what returns a 'T &&'), else 0. */
  int is_made_of_none;    /* 'Point ()', which 'sizeof' takes for the type of a function. */
};

static void qualify_type(SwigType *type, String *qualifier);
static const char *swig4ada_read_an_operand(const char *c, struct swig4ada_operand *o, Symtab *scope);
static const char *swig4ada_after_the_commas(const char *text);

static void swig4ada_set_operand(struct swig4ada_operand *o, SwigType *declared, SwigType *type, int is_object) {
  Delete(o->declared);
  Delete(o->type);
  o->declared = declared;
  o->type = type;
  o->is_object = is_object;
  o->is_made_of_none = 0;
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

/* What follows the bracket which 'c' is at, and how many arguments are within it, or -1 where a '<' leaves that open. Null where
 * it has no end. */
static const char *swig4ada_past_the_arguments(const char *c, int *count) {
  int depth = 0, commas = 0, has_angle = 0, is_empty = 1;
  do {
    if (*c == '(' || *c == '[' || *c == '{') {
      if (depth++)
	is_empty = 0;
    } else if (*c == ')' || *c == ']' || *c == '}') {
      depth--;
    } else if (*c == '"' || *c == '\'') {
      const char quote = *c++;
      while (*c && *c != quote)
	c += *c == '\\' && c[1] ? 2 : 1;
      is_empty = 0;
    } else if (*c == ',' && depth == 1) {
      commas++;
    } else if (*c == '<') {
      has_angle = 1;
    } else if (!isspace((unsigned char) *c)) {
      is_empty = 0;
    }
    if (!*c)
      return 0;
    c++;
  } while (depth);
  *count = has_angle && commas ? -1 : is_empty ? 0 : commas + 1;
  return c;
}

/* The operand becomes what a function returns, whose type it takes over. */
static int swig4ada_take_a_result(struct swig4ada_operand *o, SwigType *type, Symtab *scope) {
  int is_object = 0;
  if (!type || Strncmp(type, "auto", 4) == 0 || SwigType_isvariadic(type)) {
    Delete(type);
    return 0;
  }
  if (SwigType_isreference(type)) {
    SwigType_del_reference(type);
    is_object = 1;
  } else if (SwigType_isrvalue_reference(type)) {
    SwigType_del_rvalue_reference(type);
    is_object = 2;
  } else if (SwigType_isqualifier(type)) {     /* A number which is returned has no qualifier. */
    int is_constant = 0;
    SwigType *bare = swig4ada_bare_type(type, scope, &is_constant);
    if (SwigType_type(bare) != T_USER) {
      while (SwigType_isqualifier(type))
	Delete(SwigType_pop(type));
    }
    Delete(bare);
  }
  swig4ada_set_operand(o, 0, type, is_object);
  return 1;
}

/* Whether a function may be called with so many arguments (any number, of -1). */
static int swig4ada_takes_so_many(Node *function, int count) {
  Parm *p;
  int least = 0, most = 0;
  for (p = Getattr(function, "parms"); p; p = nextSibling(p)) {
    SwigType *type = Getattr(p, "type");
    if (!type || SwigType_isvarargs(type) || SwigType_isvariadic(type))
      return count < 0 || count >= least;
    if (Equal(type, "void"))
      continue;
    most++;
    if (!Getattr(p, "value"))
      least = most;
  }
  return count < 0 || (count >= least && count <= most);
}

/* Whether two functions have the same parameters, whatever each says of the object or returns. */
static int swig4ada_have_the_same_parameters(Node *one, Node *other) {
  SwigType *of_one = Copy(Getattr(one, "decl"));
  SwigType *of_other = Copy(Getattr(other, "decl"));
  int are_same = 0;
  if (SwigType_isfunction(of_one) && SwigType_isfunction(of_other)) {
    SwigType *first = SwigType_pop_function(of_one);
    SwigType *second = SwigType_pop_function(of_other);
    while (SwigType_isqualifier(first) || SwigType_isreference(first) || SwigType_isrvalue_reference(first))
      Delete(SwigType_pop(first));
    while (SwigType_isqualifier(second) || SwigType_isreference(second) || SwigType_isrvalue_reference(second))
      Delete(SwigType_pop(second));
    are_same = Equal(first, second);
    Delete(first);
    Delete(second);
  }
  Delete(of_one);
  Delete(of_other);
  return are_same;
}

/* The operand becomes what a call gives, of the function which is the first of its name. Which of several C++ chooses is not
 * worked out: each which takes so many arguments, and may be called of the object (1, or 2 of a constant one), returns the same type,
 * or nothing is said. */
static int swig4ada_take_a_call(struct swig4ada_operand *o, Node *first, int count, int object, Symtab *scope) {
  SwigType *result = 0;
  Node *n;
  for (n = first; n; n = Getattr(n, "csym:nextSibling")) {
    SwigType *type;
    if (!Equal(nodeType(n), "cdecl") || !SwigType_isfunction(Getattr(n, "decl")) || Checkattr(n, "storage", "typedef")) {
      Delete(result);
      return 0;
    }
    if (!swig4ada_takes_so_many(n, count))
      continue;
    if (object && !Strstr(Getattr(n, "storage") ? Getattr(n, "storage") : "", "static")) {
      int is_constant = Strncmp(Getattr(n, "decl"), "q(const", 7) == 0;
      Node *other = is_constant && object == 1 ? first : 0;
      if (object == 2 && !is_constant)
	continue;
      while (other && (other == n || Strncmp(Getattr(other, "decl"), "q(const", 7) == 0 || !swig4ada_have_the_same_parameters(n, other)))
	other = Getattr(other, "csym:nextSibling");
      if (other)     /* The one for an object which is not constant is chosen. */
	continue;
    }
    type = declared_type(n);
    if (type) {
      while (SwigType_isqualifier(type) && strchr(Char(type), '.') && !SwigType_isfunction(type))
	Delete(SwigType_pop(type));
      Delete(SwigType_pop_function(type));
    }
    if (!type || (result && !Equal(result, type))) {
      Delete(type);
      Delete(result);
      return 0;
    }
    Delete(result);
    result = type;
  }
  return result && swig4ada_take_a_result(o, result, scope);
}

/* A call through a pointer to a function, or of a name which is a typedef of one. */
static int swig4ada_take_a_call_by_pointer(struct swig4ada_operand *o, Symtab *scope) {
  int is_constant = 0;
  SwigType *type = swig4ada_bare_type(o->type, scope, &is_constant);
  if (SwigType_ispointer(type)) {
    SwigType *pointed;
    SwigType_del_pointer(type);
    pointed = swig4ada_bare_type(type, scope, &is_constant);
    Delete(type);
    type = pointed;
  }
  if (!SwigType_isfunction(type)) {
    Delete(type);
    return 0;
  }
  Delete(SwigType_pop_function(type));
  return swig4ada_take_a_result(o, type, scope);
}

/* The class which a type is, or null. */
static Node *swig4ada_class_of(const SwigType *of_type, Symtab *scope, int *is_constant) {
  SwigType *type = swig4ada_bare_type(of_type, scope, is_constant);
  Node *n;
  Replaceall(type, "struct ", "");
  Replaceall(type, "union ", "");
  Replaceall(type, "class ", "");
  n = SwigType_issimple(type) ? Swig_symbol_clookup(type, scope) : 0;
  Delete(type);
  return n && Equal(nodeType(n), "class") ? n : 0;
}

/* A member of a class, or of one of its bases. What the scopes about the class have by the name is none. */
static Node *swig4ada_member_of(Node *the_class, const String *name) {
  Symtab *members = Getattr(the_class, "symtab");
  Node *n = members ? Swig_symbol_clookup_local(name, members) : 0;
  Node *about;
  if (n || !members)
    return n;
  n = Swig_symbol_clookup(name, members);
  if (!n || !parentNode(n) || !Equal(nodeType(parentNode(n)), "class"))
    return 0;
  for (about = parentNode(the_class); about; about = parentNode(about)) {
    if (about == parentNode(n))
      return 0;
  }
  return n;
}

/* A member of the object, or of what the operand points to. */
static int swig4ada_take_a_member(struct swig4ada_operand *o, const String *name, Symtab *scope) {
  int is_constant = 0;
  Node *n = swig4ada_class_of(o->type, scope, &is_constant);
  SwigType *type;
  n = n ? swig4ada_member_of(n, name) : 0;
  if (!n || !Equal(nodeType(n), "cdecl") || Checkattr(n, "storage", "typedef") || SwigType_isfunction(Getattr(n, "decl")))
    return 0;
  type = swig4ada_declared_type(n);
  if (!type)
    return 0;
  {
    SwigType *declared = Copy(type);
    int is_object = o->is_object == 1 || SwigType_isreference(type) || Strstr(Getattr(n, "storage") ? Getattr(n, "storage") : "", "static") ? 1 : 2;
    if (SwigType_isreference(type)) {
      SwigType_del_reference(type);
    } else if (SwigType_isrvalue_reference(type)) {
      SwigType_del_rvalue_reference(type);
    } else if (is_constant && !(Getattr(n, "storage") && (Strstr(Getattr(n, "storage"), "mutable") || Strstr(Getattr(n, "storage"), "static")))) {
      String *qualifier = NewString("q(const).");
      qualify_type(type, qualifier);
      Delete(qualifier);
    }
    swig4ada_set_operand(o, declared, type, is_object);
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
  if (cparse_cplusplus && Equal(name, "nullptr")) {
    swig4ada_set_operand(o, 0, NewString("std::nullptr_t"), 0);
    Delete(name);
    return c;
  }
  n = swig4ada_named(name, scope);
  if (n && cparse_cplusplus && (*swig4ada_past_blanks(c) == '(' || *swig4ada_past_blanks(c) == '{')
      && (Equal(nodeType(n), "class") || (Equal(nodeType(n), "cdecl") && Checkattr(n, "storage", "typedef")))) {
    /* An object which is made: 'Point (3)', 'Point {3}'. */
    int count;
    SwigType *type = Swig_symbol_type_qualify(name, scope);
    int is_bracket = *swig4ada_past_blanks(c) == '(';
    Delete(name);
    c = swig4ada_past_the_arguments(swig4ada_past_blanks(c), &count);
    if (!c || !swig4ada_take_a_result(o, type, scope))
      return 0;
    o->is_made_of_none = is_bracket && count == 0;
    return c;
  }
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
  if (*swig4ada_past_blanks(c) == '(' && Equal(nodeType(n), "cdecl") && SwigType_isfunction(Getattr(n, "decl"))) {
    int count;
    c = swig4ada_past_the_arguments(swig4ada_past_blanks(c), &count);
    return c && swig4ada_take_a_call(o, n, count, 0, scope) ? c : 0;
  }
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
    if (o->is_object != 1)
      return 0;
    {
      SwigType *type = Copy(o->type);
      SwigType_add_pointer(type);
      swig4ada_set_operand(o, 0, type, 0);
    }
    return c;
  }
  if (*c == '(') {
    c = swig4ada_read_an_operand(swig4ada_after_the_commas(c + 1), o, scope);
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
    } else if (*after == '(') {
      int count;
      after = swig4ada_past_the_arguments(after, &count);
      if (!after || !swig4ada_take_a_call_by_pointer(o, scope))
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
      if (Len(name) && !is_found && *swig4ada_past_blanks(after) == '(') {
	int count, is_constant = 0;
	Node *the_class = swig4ada_class_of(o->type, scope, &is_constant);
	Node *function = the_class ? swig4ada_member_of(the_class, name) : 0;
	after = swig4ada_past_the_arguments(swig4ada_past_blanks(after), &count);
	is_found = after && function && swig4ada_take_a_call(o, function, count, is_constant ? 2 : 1, scope);
      }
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

/* What follows the last comma of an expression which is in no brackets of its own, up to the bracket which closes what it is in, or
 * all of it where a '<' leaves open what a comma is. */
static const char *swig4ada_after_the_commas(const char *text) {
  const char *last = text;
  const char *c;
  for (c = text; *c;) {
    if (*c == '(' || *c == '[' || *c == '{') {
      int count;
      c = swig4ada_past_the_arguments(c, &count);
      if (!c)
	return text;
      continue;
    } else if (*c == '"' || *c == '\'' || *c == '<') {
      return text;
    } else if (*c == ',') {
      last = c + 1;
    } else if (*c == ')') {
      break;
    }
    c++;
  }
  return last;
}

/* The type of an operand, or null: as 'decltype' gives it ('D'), as a variable which is 'auto' has it ('A') or one which is 'auto &'
 * ('R'), or as 'sizeof' takes it ('S'). The caller owns the result. The Ada module asks it too. */
SwigType *swig4ada_type_of_an_operand(const char *text, int purpose, Symtab *scope) {
  struct swig4ada_operand o = { 0, 0, 0, 0 };
  const char *last = swig4ada_after_the_commas(text);
  const char *rest = swig4ada_read_an_operand(last, &o, scope);
  SwigType *type = 0;
  if (rest && !*swig4ada_past_blanks(rest) && !(purpose == 'S' && o.is_made_of_none)) {
    if (purpose == 'D' && o.declared && last == text) {
      type = Copy(o.declared);
    } else if (purpose == 'R') {
      type = o.is_object == 1 && !SwigType_isarray(o.type) ? Copy(o.type) : 0;
    } else {
      type = Copy(o.type);
      if (purpose == 'D' && o.is_object == 2) {
	SwigType_add_rvalue_reference(type);
      } else if (purpose == 'D' && o.is_object) {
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

/* Whether a declarator is that of a pointer alone ('auto *p', 'auto *const p'). */
static int swig4ada_is_of_a_pointer(const SwigType *declarator) {
  const char *c = declarator ? Char(declarator) : "";
  if (strncmp(c, "q(", 2) == 0) {
    c = strchr(c, '.');
    c = c ? c + 1 : "";
  }
  return strcmp(c, "p.") == 0;
}

/* What 'auto' stands for in the declaration of a pointer whose value is given ('auto *p = &n;'): what the value points to, or null. */
static SwigType *swig4ada_pointed_to_by(const String *value) {
  SwigType *type = value ? swig4ada_type_of_an_operand(Char(value), 'A', 0) : 0;
  if (type && SwigType_ispointer(type)) {
    SwigType_del_pointer(type);
    return type;
  }
  Delete(type);
  return 0;
}

/* The type of a variable which is 'auto', with a value in braces: that of the one value, as C++17 has it. One whose type is not
 * worked out stays 'auto', and is left out with a warning. */
static void swig4ada_deduce_from_braces(Node *n, String *qualifiers) {
  SwigType *type = 0;
  swig4ada_take_value_in_braces(n, 0);
  if (Getattr(n, "value") && *Char(Getattr(n, "value")) != '{')
    type = swig4ada_is_of_a_pointer(Getattr(n, "decl")) ? swig4ada_pointed_to_by(Getattr(n, "value"))
							: swig4ada_type_of_an_operand(Char(Getattr(n, "value")), 'A', 0);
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
 * type is not deduced, as 'dtype' is null or the declarator is none of a name alone, a reference and a pointer, has the type
 * 'auto', by which add_symbols() leaves it out with a warning. */
static Node *new_auto_variable(String *storage, String *qualifiers, const struct Decl *declarator, const struct Define *dtype) {
  Node *n = new_node("cdecl");
  SwigType *type = NULL;
  int is_reference = declarator->type && Equal(declarator->type, "r.");
  if (dtype && (is_reference || Len(declarator->type) == 0)) {
    type = deduce_auto_type(dtype, is_reference);
    if (!type && dtype->val)     /* 'auto a = f (1);' */
      type = swig4ada_type_of_an_operand(Char(dtype->val), is_reference ? 'R' : 'A', 0);
    if (type && Equal(type, "void")) {
      Delete(type);
      type = NULL;
    }
  } else if (dtype && swig4ada_is_of_a_pointer(declarator->type))
    type = swig4ada_pointed_to_by(dtype->val);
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


#line 4926 "CParse/parser.c"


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
#define YYLAST   11643

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  164
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  228
/* YYNRULES -- Number of rules.  */
#define YYNRULES  816
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  1467

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   418


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX) YY_CAST (yysymbol_kind_t, YYX)

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,  4781,  4781,  4793,  4797,  4800,  4803,  4806,  4809,  4814,
    4823,  4828,  4837,  4842,  4843,  4844,  4845,  4846,  4855,  4871,
    4882,  4883,  4884,  4885,  4886,  4887,  4888,  4889,  4890,  4891,
    4892,  4893,  4894,  4895,  4896,  4897,  4898,  4899,  4900,  4907,
    4907,  4990,  5000,  5014,  5044,  5069,  5087,  5091,  5102,  5111,
    5124,  5131,  5135,  5146,  5156,  5171,  5184,  5184,  5245,  5246,
    5253,  5271,  5305,  5310,  5320,  5326,  5344,  5387,  5394,  5421,
    5427,  5434,  5435,  5438,  5439,  5446,  5492,  5538,  5549,  5552,
    5579,  5585,  5593,  5599,  5607,  5608,  5609,  5612,  5618,  5625,
    5661,  5662,  5696,  5715,  5725,  5740,  5762,  5767,  5770,  5781,
    5793,  5798,  5811,  5823,  6112,  6122,  6129,  6130,  6131,  6135,
    6135,  6178,  6184,  6203,  6203,  6225,  6230,  6234,  6244,  6347,
    6397,  6461,  6528,  6576,  6623,  6667,  6678,  6720,  6725,  6735,
    6736,  6737,  6738,  6746,  6750,  6750,  6781,  6786,  6786,  6792,
    6805,  6808,  6811,  6808,  6847,  6848,  6859,  6860,  6867,  6860,
    6873,  6877,  6892,  6895,  6903,  6906,  6910,  6914,  6918,  6922,
    6925,  6940,  6946,  6952,  6960,  6961,  6962,  6965,  6970,  6973,
    6976,  6980,  6981,  6981,  6993,  6996,  6999,  7008,  7011,  7018,
    7038,  7045,  7056,  7087,  7222,  7281,  7291,  7292,  7293,  7294,
    7295,  7296,  7305,  7402,  7305,  7595,  7642,  7595,  7830,  7831,
    7832,  7833,  7836,  7837,  7854,  7874,  7874,  8123,  8129,  8135,
    8136,  8137,  8138,  8141,  8145,  8146,  8147,  8148,  8161,  8161,
    8174,  8177,  8182,  8185,  8196,  8204,  8213,  8222,  8293,  8304,
    8315,  8327,  8337,  8351,  8354,  8362,  8365,  8390,  8427,  8437,
    8443,  8443,  8508,  8508,  8531,  8558,  8561,  8566,  8569,  8574,
    8580,  8584,  8615,  8616,  8633,  8634,  8635,  8636,  8637,  8638,
    8639,  8644,  8645,  8646,  8647,  8648,  8649,  8650,  8655,  8656,
    8657,  8659,  8660,  8664,  8668,  8668,  8687,  8727,  8772,  8793,
    8816,  8840,  8865,  8890,  8898,  8905,  8912,  8920,  8928,  8931,
    8933,  8934,  8935,  8936,  8937,  8938,  8939,  8940,  8943,  8947,
    8952,  8959,  8969,  8970,  8971,  8973,  8979,  9023,  9026,  9027,
    9035,  9036,  9046,  9047,  9048,  9049,  9050,  9051,  9052,  9053,
    9060,  9072,  9073,  9077,  9082,  9088,  9095,  9102,  9107,  9129,
    9145,  9153,  9164,  9168,  9171,  9175,  9179,  9186,  9190,  9196,
    9204,  9209,  9212,  9223,  9260,  9268,  9277,  9280,  9287,  9293,
    9301,  9307,  9314,  9326,  9332,  9338,  9348,  9352,  9357,  9363,
    9372,  9389,  9408,  9427,  9432,  9440,  9449,  9458,  9462,  9471,
    9482,  9490,  9501,  9516,  9528,  9541,  9551,  9565,  9574,  9584,
    9594,  9604,  9616,  9628,  9641,  9652,  9663,  9675,  9689,  9694,
    9700,  9712,  9723,  9727,  9733,  9739,  9745,  9751,  9756,  9761,
    9773,  9784,  9794,  9805,  9816,  9827,  9846,  9852,  9865,  9877,
    9882,  9888,  9894,  9899,  9904,  9910,  9916,  9927,  9939,  9950,
    9962,  9973,  9984, 10006, 10019, 10024, 10030, 10036, 10042, 10051,
   10060, 10061, 10070, 10079, 10085, 10091, 10096, 10102, 10110, 10121,
   10132, 10143, 10148, 10153, 10156, 10185, 10203, 10210, 10223, 10228,
   10232, 10237, 10247, 10253, 10261, 10262, 10266, 10270, 10274, 10278,
   10283, 10291, 10292, 10296, 10302, 10308, 10314, 10322, 10331, 10335,
   10346, 10347, 10352, 10358, 10359, 10363, 10366, 10371, 10378, 10382,
   10388, 10392, 10398, 10399, 10400, 10406, 10412, 10416, 10417, 10421,
   10428, 10433, 10439, 10440, 10441, 10442, 10444, 10447, 10450, 10451,
   10456, 10457, 10460, 10466, 10472, 10466, 10491, 10499, 10516, 10542,
   10543, 10597, 10601, 10605, 10609, 10613, 10617, 10621, 10625, 10629,
   10633, 10637, 10641, 10645, 10649, 10655, 10656, 10659, 10660, 10664,
   10672, 10681, 10682, 10685, 10686, 10690, 10691, 10696, 10697, 10707,
   10711, 10716, 10722, 10732, 10743, 10754, 10759, 10764, 10765, 10771,
   10779, 10798, 10817, 10818, 10852, 10853, 10857, 10861, 10865, 10869,
   10873, 10878, 10883, 10889, 10903, 10912, 10937, 10976, 10979, 10980,
   10985, 10986, 10991, 10997, 10997, 11014, 11018, 11024, 11041, 11044,
   11049, 11058, 11061, 11064, 11068, 11072, 11080, 11081, 11085, 11091,
   11092, 11093, 11099, 11106, 11112, 11125, 11135, 11146, 11155, 11163,
   11170, 11180, 11187, 11188, 11198, 11206, 11211, 11218, 11224, 11231,
   11238, 11249, 11288, 11298, 11308, 11318, 11329, 11340, 11361, 11384,
   11385, 11386, 11387, 11388, 11389, 11390, 11391, 11392, 11393, 11397,
   11402, 11409, 11414, 11419, 11430, 11441, 11446, 11451, 11456, 11461,
   11466, 11471, 11476, 11481, 11486, 11491, 11496, 11501, 11506, 11511,
   11520, 11531, 11536, 11541, 11546, 11551, 11569, 11574, 11579, 11584,
   11589, 11594, 11599, 11604, 11609, 11614, 11619, 11624, 11629, 11634,
   11639, 11648, 11658, 11663, 11668, 11673, 11678, 11684, 11699, 11706,
   11732, 11743, 11748, 11755, 11756, 11757, 11758, 11759, 11760, 11761,
   11762, 11763, 11764, 11767, 11770, 11775, 11778, 11778, 11779, 11782,
   11804, 11815, 11815, 11838, 11838, 11862, 11863, 11868, 11869, 11870,
   11873, 11878, 11885, 11886, 11890, 11896, 11899, 11902, 11907, 11908,
   11911, 11912, 11915, 11918, 11921, 11924, 11929, 11930, 11942, 11945,
   11950, 11953, 11958, 11963, 11967, 11971, 11977, 11982, 11986, 11993,
   11998, 12001, 12008, 12009, 12013, 12017, 12022, 12033, 12044, 12050,
   12056, 12062, 12076, 12077, 12080, 12081, 12082, 12083, 12086, 12098,
   12104, 12113, 12114, 12115, 12118, 12119, 12120, 12123, 12124, 12127,
   12132, 12137, 12141, 12145, 12148, 12153, 12157, 12165, 12169, 12172,
   12176, 12182, 12188, 12191, 12198, 12199, 12203, 12211, 12215, 12219,
   12222, 12225, 12228, 12234, 12238, 12241, 12245, 12251, 12258, 12260,
   12266, 12272, 12278, 12281, 12282, 12286, 12289, 12302, 12306, 12311,
   12318, 12327, 12332, 12339, 12344, 12353, 12354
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
  "ASSIGNMENT", "NAMED_CAST", "VALUE_IN_BRACES", "LESSTHANOREQUALTO",
  "GREATERTHANOREQUALTO", "EQUALTO", "NOTEQUALTO", "LESSEQUALGREATER",
  "ARROW", "ARROWSTAR", "QUESTIONMARK", "TYPES", "PARMS", "NONID", "DSTAR",
  "DCNOT", "TEMPLATE", "OPERATOR", "CONVERSIONOPERATOR", "PARSETYPE",
  "PARSEPARM", "PARSEPARMS", "DOXYGENSTRING", "DOXYGENPOSTSTRING", "LOR",
  "LAND", "OR", "XOR", "AND", "LSHIFT", "RSHIFT", "PLUS", "MINUS", "STAR",
  "SLASH", "MODULO", "UMINUS", "NOT", "LNOT", "CAST", "DCOLON", "$accept",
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
  "warn_directive", "c_declaration", "$@3", "$@4", "aliased_type",
  "c_decl", "auto_type", "c_decl_tail", "$@5", "$@6",
  "c_decl_after_braces", "@7", "$@8", "value_in_brackets", "initializer",
  "@9", "@10", "cpp_trailing_rettype", "cpp_trailing_declarator",
  "cpp_lambda_decl", "lambda_constexpr", "lambda_introducer",
  "lambda_template", "lambda_body", "lambda_tail", "$@11", "c_enum_key",
  "c_enum_inherit", "c_enum_forward_decl", "enum_closed", "enum_opened",
  "c_enum_decl", "c_constructor_decl", "deduction_guide",
  "cpp_declaration", "cpp_class_decl", "@12", "$@13", "@14", "$@15",
  "storage_after_definition", "cpp_opt_declarators",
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

#define YYPACT_NINF (-1334)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-783)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
     624, 10054, 10128,   360,   121,  9449, -1334, -1334, -1334, -1334,
   -1334, -1334, -1334, -1334, -1334, -1334, -1334, -1334, -1334, -1334,
   -1334, -1334, -1334, -1334, -1334, -1334, -1334, -1334, -1334, -1334,
     430,   155,   412,   188,   925, -1334, -1334,   109,   213, 10913,
   -1334,   222, -1334,  1584,   374, 10985, -1334,  1858,   919, -1334,
     244, -1334, -1334,  3022, -1334,   222,   213,   312,   420, -1334,
     432, -1334, 10425, -1334,   340, -1334, -1334, -1334,   451, -1334,
   -1334,    78,   520, 10636, -1334, -1334,   520,   568,   573,   580,
   -1334, -1334, -1334,   595, -1334,   600, -1334, -1334, -1334,   105,
     623,   619,   471,   652,   588, 11057, 11057,   669,   676,   625,
   -1334,   685,   615, -1334, -1334, -1334, -1334, -1334, -1334, -1334,
   -1334, -1334, -1334, -1334,   520, -1334, -1334, -1334, -1334, -1334,
   -1334,  2569, -1334, -1334, -1334, -1334, -1334, -1334, -1334, -1334,
   -1334, -1334, -1334, -1334, -1334, -1334, -1334, -1334, -1334,   608,
   -1334, -1334, -1334, -1334, 11129,  1605, -1334, -1334, -1334, -1334,
   -1334, -1334, -1334, -1334,   925,   303,  4118, -1334, -1334, -1334,
    8925,   459,  4264,  4848, 11273,    93,   127,   695,   925,   222,
   -1334, -1334,    22,   496, -1334,    73,  1974,   485,    22,   594,
   -1334,   925, -1334,   925,   653, -1334, -1334, -1334,   925,   584,
   -1334, -1334, -1334,   925,   437,   540, -1334, -1334,   726, -1334,
      77, -1334,  1217, -1334, -1334,   474,  1217,  1217,   102, 11273,
    2724,   700,   179, -1334,   632,   437,   437,  1217, 10277, 10425,
   -1334,   222,   222,   222, -1334, -1334,   635,    75,   506, -1334,
     192,   741,   437, -1334, -1334,  1217, -1334,   799, 10425,   766,
    2251,   782,   798, -1334,  1217,   625,   799, 10425, 10351,   625,
    2036,    98,   181,  1217,   681,   258,  1503,   710,   385, -1334,
    2724,   222, 10985,  2816,   714,   761,   625, -1334, -1334,   437,
     213, -1334,   420, -1334, -1334, -1334, -1334, -1334, -1334, -1334,
   -1334, -1334, -1334, -1334, -1334, -1334, -1334,  4994, 10799,   813,
     816,   823, -1334,   222,  8498,   213,  8498,  8498,  8498,  8498,
    8498,  8498, -1334,   771,   831, -1334,   275,   336,  5239,   200,
   -1334,   214,   848, -1334,   318, -1334, -1334,    37,   104,   795,
    9055,  1106,  1106,   864,   895,   734,  2000,   207, -1334, -1334,
   -1334, -1334,   882, -1334, -1334, -1334,  5239, -1334,    54, -1334,
    8878,   891,   917,  9185,  1503,   222,   817,   734, -1334, -1334,
    1503,   821,   734, -1334,   925, -1334, -1334, 10425,  5140,    22,
   10425, -1334,  5286,  1503,  1202,  1666,   925,   821,   734, -1334,
     827,   817,   734, -1334,   457,   925,   925,   925,   319,   925,
   -1334,   213,   420,   975, 10202, -1334,   935, -1334, -1334,   949,
     799, -1334, -1334,   939,   963,   988, -1334, -1334, -1334,  1066,
      22,   825,  4410, -1334, -1334, -1334, -1334,   222,   971,   973,
     993,  1011,  1022, -1334,  1032,  1033,  1031,  1054, 11273, -1334,
   11201,   540, -1334,   222, -1334,  1060,  1063, -1334,  1070, 11057,
     695, -1334, -1334,   830,  2070, -1334, -1334, 11057, -1334,  1095,
   -1334,   664,   483,  1096,  1003,  1035,  1099, -1334, -1334,   363,
     321,  1847,  1847,   609,   361,  1004,  1102,  1300,  1503,  1503,
     817,  1104, 10425,  1503,   462,   563,   817,  1016,   729, -1334,
    1112,  1367,  1101,   725,  9315,  2941, -1334,  1123, -1334,   262,
    2724,   799,  3689,   213, -1334, -1334,  2918,  3188,  1077,   753,
   -1334,  1142,   275, -1334, -1334, -1334, 10425,  1138,  1143,  1069,
      52,  3127,  1069,  1069,     3,  1069,  1069, -1334,  4118, -1334,
   -1334, -1334, -1334,  5432,  5578,  8498,  8498,  8498, -1334,  8498,
    5724,  5870,  6016,  6162,  8498,  8498,  8498,  6308,  6454,  6600,
    6746,  6892,  7038,  7184,  7330,  7476,  7622,  7768,  7914, -1334,
    1185,  1187, -1334,  1198,  1200,  1206, -1334,  1207,  1209, -1334,
   -1334, -1334, -1334, -1334, -1334,   597,   597,   120,   282,   768,
   -1334,  2047,  1392, -1334,   597,  1106,  2136,  1076,  1806, -1334,
   -1334,   120,   838, -1334,  1079, 10425,  2045,  2045,  2132,    56,
     817, -1334, 10425,  8060,   817, 10425,    22,  1153, -1334,  9009,
   -1334,  1174, -1334,  9139,   817,  1503,   817,   734, -1334,  1503,
     821,   734, -1334,   925,    22,   701,  1503,  1179,  1777,   817,
     734,   688, -1334,  1868,   925,   420, -1334, -1334, -1334, 10425,
   -1334, 10425,   528, -1334,  3021, -1334,  1217,  1186, 10425,  1191,
    1183, -1334,   679,  2920,  1195, 10425,  2724,  1190, -1334, -1334,
   -1334, -1334,  2251,  1197,  2251,  9570,  1208, -1334,  1605, 11057,
    1205,  1203, 10425,  1666, -1334,   727,  1215,  1217, 10425,    59,
   10351,  1167, 10351, -1334, -1334,  1847,  1806,   889,  1503,  1503,
    1337,   122, -1334,  1221,  1503,  1503,   817,  1920,  1179,  1777,
    1938,  3352,  1224,   448,  1176,  1178,   346, -1334, -1334,   926,
   -1334,   519, -1334, -1334,   447,    44, 11345,   842,  1229,   285,
    1173,   707,  1196, -1334, -1334, -1334,  1204,  2941, -1334, -1334,
    3788, -1334, -1334, -1334, -1334, -1334, -1334, -1334, -1334, -1334,
   -1334, -1334,  8498,  8644,  8498,  8206,  4556,  4702,  8790,   182,
    8352, -1334,  8498,   437,  1231, -1334, -1334,  1237, -1334, -1334,
   -1334,  2329, -1334,  2329,  3645,  3127,     3,  5239, -1334,  2329,
   -1334,  2329, -1334,  5381, -1334,  5381,  2513,  1069, 11485, -1334,
    3025, -1334,  3645, -1334,  4213, -1334,  4359, -1334,  3127, -1334,
    2142, -1334,  2142, -1334,  1093, -1334,  1093, -1334,     3, -1334,
       3, -1334,     3, -1334, -1334, -1334, -1334, -1334, -1334, -1334,
     597,  1076,   925, -1334, -1334,   970,  1240, -1334, -1334,  1199,
    2296, -1334,  1040,   838,  1243,  1068,  1248,  2070,  1806,  1162,
    1163,  1000,  1260,   773,  2729,  2045,  2748,  1076, -1334,  1806,
    1261, -1334,  9269,  1264, -1334,  2457, -1334,  1392, -1334,   817,
     817,    22, -1334,  1503,  1268,  1893,   817,   734, -1334,  1938,
     817,  1503,  1503,   817, -1334, -1334, -1334, -1334,   817,   734,
     424, -1334, -1334, -1334, -1334, -1334,   799,  9691, -1334, -1334,
     483, -1334,  1254, -1334,  1271, -1334, -1334, -1334, -1334,   799,
    1255,   107,  1275,  1522, -1334,  2941, -1334,  1210, -1334, -1334,
   -1334, -1334,  9812, 11273,   582, 10425, -1334,  1285,  1168, -1334,
     509,  1223, -1334,  1289,  1286, -1334, -1334, -1334,  1296, -1334,
     799, -1334,  1238,   346,  1249, -1334, -1334,  1806,  2941,   364,
    1503,  1806, -1334,  1893,  1301, -1334,  1242,  1306, 10425,  8498,
   -1334, -1334, -1334, -1334, -1334, -1334,  1211,  1212, -1334, -1334,
   -1334, -1334, -1334,   803,   346, -1334, -1334, 11273, -1334, -1334,
   -1334,  2524,  3543,  8498, -1334,   555, -1334, -1334,  1316, -1334,
     915,  3973,  1315,    99, -1334,  4071,  1361, -1334,  1365,  1069,
    5239,  1325,  4509,  8498,  8498, 11273,  8498,  1345,  1346,  1347,
    4655,  5239,  1359, -1334, -1334,  8498,   925, -1334,  8498, -1334,
   -1334,  1129, -1334, -1334,  1175, -1334,  1244,  1360,  1371,   729,
    1478, -1334, -1334,  1730, -1334, -1334, -1334,  1270,  2754, -1334,
    1331,  1372,  1068,  1373,  1806, -1334, -1334,  2457, -1334, -1334,
   -1334,   817,  1503,  1503,   817,   817,   817,   817, -1334, -1334,
    3021,   519,  3973,  3021,  1217,  1381, -1334,  2941,  1380, 11273,
   -1334,  2724,    94, -1334, 11057, -1334,  1390,   519,   112,   437,
     212, -1334,  4118,   511, -1334, 10425,   912, -1334, -1334,  2309,
    9933,  1389, -1334,  1806, -1334, -1334,  1167, -1334,  1399,  4801,
   -1334,   346,   346,  1401, -1334,   843,   526,  1340, 10425,  4410,
   11273,  1354,  1374, -1334,  1404,  8743, -1334, -1334,  1377, -1334,
   -1334, -1334,  1196, -1334, -1334, -1334,   357, -1334, -1334, -1334,
    1409,  1383,  1385,  1387, 11386, -1334, -1334, -1334, -1334, -1334,
   -1334, -1334, -1334, -1334, -1334, -1334, -1334, -1334, -1334, -1334,
   -1334, -1334, -1334, -1334, -1334,  1417, 10517,  1323, -1334, -1334,
   -1334, -1334, -1334, -1334, -1334, -1334,  2793, -1334, -1334, -1334,
   11273, -1334, -1334, -1334, -1334, -1334,  1069,  1069,  1069,  8498,
    8498, -1334, -1334, -1334,  3369,  4947, -1334, -1334,  1645, -1334,
   -1334,  1938, -1334,   682, -1334, -1334,  1343, -1334, -1334,  1355,
   -1334,  1426,  1432,   817,   817, -1334, -1334,    22,  1429,   799,
    1275,  2287,    59, -1334, -1334,  1434, -1334,  1435, -1334, -1334,
   -1334,   509, -1334, -1334,   509,  1376, -1334, -1334,  1442,   155,
     115,   222,    78,   222,  1388, -1334, -1334, -1334, -1334, -1334,
   -1334, -1334, -1334, -1334, -1334, 10708, -1334, -1334,    85,   843,
     843,  1212, -1334, -1334, -1334,   722, -1334, -1334, -1334,   734,
     697,  1340, -1334,   103,  1438,   183,  1454,  1455,  1167,   803,
     222,   908, -1334,  8498,  3835,  8498,  2724,   985, -1334, -1334,
     155, -1334,  1196, -1334, -1334, -1334, -1334, -1334, -1334, 11489,
   -1334, -1334,  1422,  1424, 11273,   437,  1427,  2868,  1430,   379,
    3973,   843,  1069,  1069, -1334, -1334, -1334, -1334, -1334,  1458,
   -1334, -1334, -1334,  2941, -1334, -1334, -1334, -1334, -1334,  1461,
    1464, -1334,    22,  1459,  1460, 10351, 10425, -1334,   654, -1334,
   -1334,   555, -1334, -1334,   734, -1334,   437,  1340, -1334,  1466,
   -1334,   197, -1334,  1467,   986, -1334,  1465,  1483,  1479,  1485,
     542, -1334, -1334,  5239, -1334, -1334,  5093,  2404,  2941, -1334,
   -1334, -1334, -1334,   357,  3973,   387,   234,  1491,  8498,  9315,
   -1334,  1489,   722, -1334,  1495, -1334, -1334, -1334, 11201, -1334,
    1436,  1501, -1334, -1334, -1334, -1334, -1334, -1334,  1340,   491,
    1340, -1334,  1340, -1334, -1334, -1334, -1334,   222, -1334, -1334,
   -1334, -1334, -1334,   722,  1502,   155,  1499, -1334, -1334, -1334,
    2453, 10425,  1510,  1512,   133, 10425,  2404,  1513, -1334,   555,
   -1334,  1514,  1515,  1167,   976,  1516, -1334,  8498, -1334,  2724,
   -1334, -1334,  1508,   555, -1334, -1334, -1334, -1334, -1334,  2941,
    1520, 10425, 10425, 10425,  1526,  1527, -1334,  2524,   387, -1334,
   -1334, -1334, -1334, -1334, -1334,  2941, -1334, -1334,  5239,  2941,
   -1334, -1334,  2724,   722,  2941,  1529,  1531,  1533, 10425,  2941,
   -1334,  2453,    21,   722,  2941,   555, -1334,   693,  2941,  2941,
    2941,  1541, -1334, -1334, 11273,   654,   555,   722, -1334, -1334,
   -1334,  4410, -1334, -1334, -1334,  2941,  1167, -1334, -1334,   555,
    1540, -1334,  1542, -1334, -1334,   654, -1334
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int16 yydefact[] =
{
      12,     0,     0,     0,     0,     0,     4,   761,   511,   519,
     512,   513,   516,   517,   514,   515,   494,   518,   493,   520,
     521,   522,   523,   524,   331,   482,   483,   484,   713,   714,
     174,   694,   694,     0,   129,   762,   763,     0,   773,     0,
     332,     0,   337,   351,     0,     0,   480,   351,   487,   498,
     500,   492,   508,   509,   712,     0,   782,   496,   771,     6,
       0,     8,   327,     1,    17,    62,    58,    59,     0,   313,
      16,   310,   807,     0,    78,    79,   807,    74,     0,     0,
     312,   314,   315,     0,   316,     0,   317,   318,   319,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     207,     0,     0,    10,    11,     9,    13,    20,    21,    22,
      23,    24,    25,    26,   807,    27,    28,    29,    30,    31,
      32,     0,    33,    34,    35,    36,    37,    38,    14,   105,
     111,   107,   106,    18,   108,    15,   186,   187,   188,     0,
     189,   190,   191,   115,     0,   306,   308,   176,   175,   693,
     710,   499,   711,   503,   131,     0,   340,   774,   338,   495,
     327,   351,     0,     0,     0,   773,   694,   694,   451,     0,
     355,   329,   351,   367,   461,   430,   694,   468,   351,   406,
       3,   130,   481,   486,   496,   491,   328,   489,   488,     0,
     510,   497,   783,   333,     0,     0,   769,     5,     0,   320,
     321,    19,     0,   798,   208,   311,     0,     0,     0,     0,
       0,   485,   782,   496,   719,     0,     0,     0,   327,   327,
     284,     0,     0,     0,   233,   229,     0,   228,   771,   242,
     782,     0,     0,    60,    61,     0,    48,    49,   327,     0,
     363,     0,    96,    97,   768,     0,   104,   327,   221,     0,
       0,     0,     0,     0,   367,     0,     0,   406,     0,   235,
       0,   532,     0,     0,   698,   496,   310,   309,   504,     0,
     775,   784,   772,   802,   594,   595,   586,   619,   620,   621,
     622,   623,   624,   625,   626,   627,   628,     0,     0,     0,
       0,   579,   562,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   343,     0,   339,   341,   553,   485,     0,   590,
     604,   608,   596,   602,   552,   589,   603,   496,   591,   593,
     327,   694,   694,     0,     0,   430,   694,   496,   330,   350,
     529,   530,   346,   526,   527,   528,   525,   552,   496,   441,
       0,   347,     0,   327,   693,     0,   369,   432,   434,   388,
     693,   368,   431,   433,   450,   407,   353,   327,     0,   351,
     327,   462,     0,   693,   694,   694,   449,   364,   425,   424,
     388,   370,   469,   354,   435,   132,   490,   335,     0,   334,
     781,   779,   778,     0,   327,   323,   322,   765,   764,     0,
     766,   797,   109,   811,     0,   808,    66,    47,    46,     0,
     351,   367,     0,   716,   717,   715,   718,     0,     0,    70,
      88,     0,     0,    90,     0,     0,   231,     0,     0,   230,
       0,   239,    12,     0,   240,     0,     0,    95,     0,     0,
     694,    99,   360,   367,   694,   361,    42,     0,   767,     0,
      52,     0,    51,     0,     0,     0,   220,   222,   227,   712,
       0,     0,     0,     0,   764,     0,     0,     0,     0,     0,
     368,     0,   327,     0,     0,     0,   364,   388,     0,   234,
     228,   745,   178,   782,   327,   745,   696,     0,   695,   497,
       0,   311,     0,   785,   776,   770,     0,     0,   602,     0,
     597,     0,     0,   601,   598,   599,   327,     0,     0,   605,
       0,   617,   680,   679,   618,   681,   682,   760,     0,   554,
     566,   555,   565,     0,     0,     0,     0,     0,   606,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   560,
       0,     0,   585,     0,     0,     0,   345,     0,     0,   801,
     587,   592,   800,   799,   588,   694,   694,   694,   496,     0,
     406,     0,   446,   443,   694,   694,     0,   406,   435,   349,
     442,   694,   468,   348,     0,   327,   694,   694,   694,   496,
     381,   389,   327,     0,   380,   327,   351,     0,   420,     0,
     356,     0,   439,     0,   377,   693,   366,   429,   427,   693,
     365,   428,   426,   448,   351,   437,     0,   464,   463,   371,
     466,   454,   452,   436,   336,   501,   780,   777,     7,   327,
     324,   327,     0,    12,     0,   806,     0,     0,   327,     0,
       0,    73,     0,     0,     0,     0,     0,     0,   236,   232,
     237,   238,   363,     0,   363,     0,     0,    12,   307,     0,
     100,     0,   327,   694,    98,     0,     0,     0,     0,     0,
     221,   729,     0,   224,    56,     0,     0,     0,     0,     0,
       0,     0,    75,     0,     0,     0,   365,     0,     0,     0,
       0,     0,     0,   733,   722,   723,     0,   479,   478,   739,
     477,   475,   734,   740,   742,     0,     0,     0,     0,   496,
     742,   351,   721,   195,   204,   730,   698,   745,   507,   505,
       0,   786,   690,   689,   687,   688,   686,   691,   692,   683,
     684,   685,     0,   610,     0,     0,     0,     0,   451,     0,
       0,   607,     0,     0,     0,   580,   577,     0,   563,   342,
     674,   653,   673,   652,   646,   645,   644,   631,   676,   655,
     675,   654,   669,   648,   670,   649,   677,   632,     0,   668,
     647,   667,   643,   663,   639,   664,   640,   662,   638,   665,
     641,   666,   642,   657,   633,   658,   634,   659,   635,   660,
     636,   661,   637,   559,   557,   583,   584,   561,   558,   556,
     694,     0,   435,   415,   411,     0,   473,   447,   471,   470,
       0,   408,     0,   437,     0,   367,     0,   694,   436,   406,
       0,   435,     0,     0,     0,   694,     0,   388,   390,   435,
       0,   403,     0,     0,   359,   422,   421,   444,   440,   379,
     378,   351,   357,     0,     0,   465,   372,   438,   453,     0,
     382,     0,     0,   376,   456,   455,   458,   457,   373,   467,
     459,   502,   326,   325,    64,    65,    63,     0,   813,   816,
     815,   809,   812,    44,     0,    43,    39,    72,    69,    71,
       0,   815,    88,     0,    91,   745,   283,     0,   112,   116,
     243,   244,     0,     0,     0,   327,    41,     0,     0,   791,
     789,     0,    55,     0,     0,   805,    85,   804,     0,   102,
     803,    84,     0,     0,   205,   223,    12,     0,   745,     0,
       0,     0,   422,     0,     0,   167,   169,     0,   327,     0,
     736,   725,   724,   575,   573,   744,   567,   568,   570,   576,
     572,   741,   476,     0,     0,   124,   122,     0,   177,   179,
     181,   745,     0,     0,   147,     0,   146,   720,   697,   699,
     701,     0,     0,     0,   506,     0,     0,   609,     0,   611,
     629,     0,     0,     0,     0,   450,     0,     0,     0,     0,
       0,   630,     0,   578,   564,     0,   436,   414,     0,   472,
     413,     0,   409,   416,     0,   418,   388,     0,     0,   435,
     437,   464,   463,   436,   423,   396,   394,     0,     0,   391,
       0,     0,   367,     0,   436,   405,   404,   405,   352,   445,
     358,   383,     0,     0,   375,   374,   387,   386,   460,   110,
       0,   422,     0,     0,     0,     0,    82,   745,     0,     0,
     241,     0,   782,    93,     0,    92,     0,   422,     0,     0,
       0,   787,   340,     0,    50,   327,     0,   728,   113,   307,
       0,     0,    77,     0,   128,   168,   729,   127,     0,     0,
     574,     0,     0,     0,   743,   727,   152,   536,   327,     0,
       0,   740,   753,   184,     0,   150,   148,   139,   134,   133,
     137,   118,   721,   708,   707,   709,     0,   703,   249,   270,
       0,     0,     0,     0,   307,   295,   296,   289,   297,   268,
     264,   293,   288,   290,   291,   292,   294,   269,   265,   266,
     252,   259,   258,   262,   261,     0,   307,   271,   250,   253,
     254,   257,   263,   255,   256,   267,     0,   192,   126,   123,
       0,   656,   581,   582,   671,   650,   614,   613,   612,     0,
       0,   672,   651,   600,   678,     0,   412,   410,   437,   417,
     419,   436,   465,     0,   395,   398,     0,   392,   399,     0,
     401,     0,     0,   385,   384,   814,   810,   351,     0,   815,
      88,     0,     0,    89,   117,     0,    67,     0,   101,   362,
     792,   790,   796,   795,   794,     0,    53,    54,     0,   694,
     351,     0,   310,     0,     0,   209,   213,   217,   210,   214,
     212,   206,   216,   211,   215,     0,    57,    76,     0,   732,
     737,   569,   571,   125,   726,   351,   158,   157,   153,   159,
     154,   533,   535,   545,     0,   539,     0,     0,   729,     0,
       0,     0,   119,     0,     0,     0,     0,     0,   700,   706,
     694,   705,   721,   274,   286,   285,   287,   272,   196,   307,
     251,   273,   494,   493,     0,     0,     0,     0,   492,   496,
       0,   727,   616,   615,   474,   397,   393,   400,   402,     0,
      40,    87,    83,   745,    80,    68,    94,   788,   793,     0,
       0,   226,   351,     0,     0,   221,   327,   170,     0,   735,
     738,     0,   156,   155,   160,   534,     0,   536,   547,   549,
     180,   536,   541,   540,     0,   750,     0,     0,   752,   754,
       0,   746,   747,   151,   145,   149,     0,     0,   745,   140,
     141,   138,   702,     0,     0,   198,     0,     0,     0,   327,
     260,     0,   351,    45,     0,   103,    86,   225,     0,   218,
       0,     0,   172,   171,   163,   121,   548,   546,   538,   198,
     536,   542,   536,   748,   749,   185,   751,     0,   756,   758,
     759,   144,   136,   351,     0,   694,     0,   201,   200,   199,
       0,   327,     0,     0,     0,   327,     0,     0,   193,     0,
      81,     0,     0,   729,   166,     0,   537,     0,   182,     0,
     544,   543,   755,     0,   142,   704,   275,   202,   197,   745,
       0,   327,   327,   327,     0,     0,   301,   745,   198,   120,
     114,   219,   205,   164,   165,   745,   173,   550,   551,   745,
     757,   135,     0,   351,   745,     0,     0,     0,   327,   745,
     276,     0,     0,   351,   745,     0,   282,     0,   745,   745,
     745,     0,   277,   194,     0,     0,     0,   351,   203,   298,
     300,     0,   280,   279,   278,   745,   729,   161,   183,     0,
       0,   281,     0,   143,   299,     0,   162
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
   -1334, -1334,  -394, -1334, -1334, -1334, -1334,    18,    45,     5,
      46,  -589, -1334,    47,    48, -1334, -1334, -1334,    49, -1334,
   -1334,    62, -1334, -1334,    65, -1334,    66,  -824,  -816,    68,
   -1334,    69, -1334,  -361, -1334,   -69,    76,    80,    81,    84,
   -1334, -1334,   254,   552,  -128, -1219, -1334, -1334, -1334, -1334,
   -1334, -1334, -1121, -1334, -1334,  -941, -1334,   553, -1334, -1334,
   -1334, -1333,  -836, -1334,  -131, -1334, -1334, -1334, -1334, -1334,
   -1334,   554, -1334,    15, -1334, -1334, -1334, -1334, -1235,   173,
      36,    39, -1334, -1334, -1334, -1334,  -643, -1334,   943,  1348,
   -1334,    88, -1334, -1334, -1334, -1334, -1334,  -977, -1334, -1035,
     492, -1334,   558, -1334,   560,    92, -1334, -1334, -1334,  -427,
   -1334, -1334,     1, -1334,  1472,  1256, -1334,  1572, -1334,     6,
     570, -1334,  1110,   -22,  -289,    60,   464,   984,  2618,  1146,
    -133,  2199,  1590,    -7,  -586,  -197,   792,   822,  -531,   931,
      -1,  2119,   -13,  1194,   -23,   -27, -1334, -1334, -1334, -1334,
     497,  1571, -1334,  -391,  -158, -1334, -1334, -1334, -1145,   328,
   -1334,  -935, -1334, -1334,   334, -1334,  2166,  1132, -1334,  -504,
   -1334,   575,   576, -1334,  -609, -1334, -1334, -1334, -1334,   840,
    -141,  -569, -1334, -1334, -1334,   -29,   936, -1334, -1334, -1334,
     562, -1334, -1334,   323, -1334,  -239,  -132, -1334, -1334,   405,
    -665,   388, -1019, -1334,  -659,  -439,  -118,   246, -1334, -1334,
     297,    -4,    63,  -178, -1334,   914,  -224,   -75,   -97, -1334,
   -1072,  2102, -1334,   775,   477,  -193, -1334,  -587
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
       0,     4,     5,   105,   106,   107,  1022,  1095,  1096,  1097,
    1098,   440,   441,  1099,  1100,   906,   114,   115,  1101,   117,
     118,  1102,   868,   216,  1103,   121,  1104,   899,   634,  1105,
     412,  1106,   426,   241,   242,   243,  1107,  1108,  1109,  1110,
     623,  1191,   643,   129,    40,  1081,  1236,  1237,  1321,  1364,
    1422,  1315,   945,  1076,  1234,  1065,  1218,   130,  1415,   916,
    1056,  1288,  1344,  1385,    41,   697,   131,  1349,  1067,   132,
     133,   134,   135,  1111,  1260,  1408,   951,  1325,  1370,  1398,
    1112,  1113,  1049,  1201,  1202,  1382,   445,   446,   447,   224,
     139,  1114,   225,   226,   141,   647,   422,  1115,  1116,  1117,
    1118,  1324,  1119,  1120,  1121,  1122,   143,  1123,  1124,  1436,
    1125,  1256,  1126,   145,   146,   323,   199,    42,    43,   200,
     303,   304,   305,   946,   359,   186,   431,   172,   466,   254,
     174,   325,   255,   256,   612,   178,   797,   798,   689,   690,
     209,    46,   306,   211,    48,    49,    50,   268,   482,   709,
      51,    52,    53,   332,   387,   334,   335,   472,  1222,  1223,
    1387,  1224,  1225,  1297,  1298,  1417,   336,   512,   309,   925,
     926,   927,   928,  1060,   310,   497,   736,   311,   312,   313,
     337,   315,   489,   316,   722,   369,   477,   478,   702,   948,
     949,  1086,  1242,  1240,  1087,    54,    55,   406,   407,   950,
     692,  1215,   904,   706,   693,   700,  1437,  1073,  1231,  1308,
    1309,   192,    56,   393,   439,   338,   196,    58,   382,   891,
    1041,   318,   319,   901,   207,   394,   395,   861
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      45,    45,   150,   152,   333,   151,   144,    44,    60,   449,
     110,   629,   264,   261,   228,   314,   260,   902,   920,   838,
     136,   170,   183,   108,   389,   170,   239,   324,   645,   396,
     931,   799,   694,   154,   157,   858,   177,  1208,    45,   410,
     177,   137,   427,   435,   138,  1168,   872,   188,   485,  1026,
     109,   111,   112,   113,   116,   859,  1025,   456,   272,  1247,
     210,    45,   586,   895,   859,   203,   438,   119,   651,  1287,
     120,   122,  1345,   123,   124,   461,  1295,   929,   604,   162,
     271,   125,   240,   240,   203,   126,   127,   547,  1174,   128,
     935,   838,   936,   140,  1291,   509,   342,   142,  1362,  1445,
     818,     7,   397,   171,   547,   896,     7,   897,     7,  1277,
     391,   549,  1278,   391,  1389,     7,   360,   550,     7,   380,
     271,    63,   384,     7,   361,   518,   419,   193,  1286,  1465,
       7,   263,   420,  1287,   362,   525,   212,   348,   353,   170,
    1176,   457,   164,   262,   573,  1128,   193,  1129,   398,   458,
     356,   341,  1444,   230,   177,    45,   373,  1406,   617,    45,
    1409,   157,   302,   320,  -766,   551,   818,   354,   548,   511,
     343,   149,   162,  1431,  1421,   937,  1403,   221,   344,   222,
     375,   163,   376,   228,     7,   548,   183,   324,   163,  1261,
      35,    36,   379,   819,   898,    35,    36,    35,    36,   204,
     156,   156,   223,  1386,    35,    36,   149,    35,    36,  1306,
     324,  1379,    35,    36,  1247,     7,  1448,    45,    45,    35,
      36,   328,   385,   386,   457,     7,   966,  1458,  1301,   857,
    1130,   153,   459,   177,    37,   164,   402,    45,    38,   183,
    1463,    37,  1393,   539,   333,    38,    45,    45,  1296,   423,
     540,    37,  1180,   882,   448,    38,    37,   542,   345,   911,
      38,     7,    73,    37,   543,   388,   484,    38,   564,   388,
     388,   790,   155,    35,    36,   492,   366,  1371,   408,   409,
     388,   615,  1071,  1331,  1404,   170,   156,   345,   884,   366,
     917,   500,   348,   353,   929,   425,   799,   193,   388,   156,
     177,   457,  1435,   271,    35,    36,     7,   388,   704,   463,
    -731,   831,  1446,   454,    35,    36,   388,    37,   509,    45,
     156,    38,     7,   510,   473,   929,  1459,   391,  1302,  1303,
     967,   541,   483,   968,   572,   598,   602,   590,   366,     7,
    -731,   345,    45,  1350,   568,   544,   271,  1366,  1274,     7,
      35,    36,  1183,   695,  1271,   705,    45,   701,    37,    45,
       7,    61,    38,  -344,  1412,   603,  1351,   314,   654,   546,
     391,   923,   193,   613,   180,   193,   614,   616,   627,   160,
     189,  -351,  1372,    45,   664,  1373,  1008,   185,     7,   924,
     168,   851,   511,   162,    37,    35,    36,   163,    38,  1047,
    1214,   353,   193,    62,   838,   641,   464,   644,  -351,   465,
    1052,    35,    36,  1367,   366,  1390,   240,  1391,   345,   792,
     162,   449,   666,   449,   240,  1330,  -344,   663,    35,    36,
    1064,  1165,   197,  1166,  1368,   806,  1170,  1462,    35,    36,
       7,   291,   269,   270,  -351,   435,    33,   435,   862,    35,
      36,   859,   929,   929,   859,   870,   164,  -305,   269,   222,
       7,    45,     7,   149,   893,     7,  1369,   680,   156,   480,
     691,  -351,    37,    45,   691,   233,   165,    35,    36,   711,
     391,   201,    37,   164,   166,   147,    38,   167,     7,   391,
    1167,   919,   168,    37,   202,    45,   169,    38,  -782,  -782,
     343,    33,   160,   148,   933,   457,  1179,    45,   606,    25,
      26,    27,  1050,   674,   302,  1186,   162,  1367,   163,   234,
     163,    37,   392,   333,  -782,    38,   348,   353,   343,    35,
      36,   658,   854,   806,   203,   598,   602,  1388,  1368,   357,
     684,   685,   934,     7,  1289,  1290,   163,   348,   353,    35,
      36,    35,    36,   214,    35,    36,  1077,   358,   194,  1187,
     795,   691,   838,   206,   824,   802,     7,   808,  1008,   320,
    1369,    25,    26,    27,    45,  1018,   855,    35,    36,   164,
     366,    45,   832,   195,    45,  1359,   895,   163,   203,   953,
    1360,   249,   236,    37,   203,    37,  1214,    38,    37,   165,
    1078,  1079,    38,  1080,   839,   607,   457,   166,   608,  1457,
     167,   215,     7,   168,   675,   168,   217,   345,    45,   169,
      45,    37,   345,   218,   602,    38,     7,    45,  1033,  1466,
     897,   203,    35,    36,    45,   177,   240,   177,   219,  1034,
     320,   874,  1340,   220,   194,   345,   144,  1039,   149,   883,
     110,    45,   399,   258,   259,    35,    36,    45,   163,    45,
     136,    45,   232,   108,   894,   907,   448,   687,   448,   421,
     688,   229,  1040,   938,  1216,   988,   839,  1217,  1227,   269,
     381,   137,   168,   867,   138,   203,  1003,   403,   404,   388,
     109,   111,   112,   113,   116,   235,   388,  1342,     7,    37,
    1343,    35,    36,    38,     7,   405,   691,   119,   656,   657,
     120,   122,   244,   123,   124,    35,    36,     7,   890,   245,
     388,   125,   248,   345,   462,   126,   127,   965,   247,   128,
       7,   374,     7,   140,    25,    26,    27,   142,   343,  1449,
     320,  1450,   358,   377,   343,    37,   350,   378,  1071,   165,
    1451,   185,   833,    25,    26,    27,   163,  1028,   163,    37,
     665,   602,   163,    38,   942,   366,     1,     2,     3,   169,
     383,  -531,   457,  -531,   988,  1063,   418,   360,  1003,   162,
     606,    25,    26,    27,   333,   943,   602,    35,    36,   424,
    1051,   976,   476,    35,    36,   362,   972,   731,   732,   981,
     943,   552,   553,  -531,   984,   391,    35,    36,   554,  1010,
     993,   462,   793,   997,   429,  1000,   582,   995,  1004,    35,
      36,    35,    36,  1072,   691,   944,   691,   164,   436,   358,
     846,    37,   156,   847,   583,    38,   844,    37,   168,   845,
     944,    38,   164,   437,   366,  1292,   870,   468,  1293,   834,
      37,   480,   835,   366,    38,   345,   494,   168,   144,   495,
     582,   345,   110,   888,   585,    37,   496,   889,   628,    38,
    1031,  1162,   136,   652,   691,   108,   508,   678,   583,   507,
     679,   320,   583,   144,    45,   168,   358,   110,   939,   345,
     940,   358,     7,   137,     7,   203,   138,   136,   545,   163,
     108,   314,   109,   111,   112,   113,   116,   691,   562,  1172,
    1053,   333,   330,   331,  1190,    57,    57,    45,   137,   119,
    1162,   138,   120,   122,  1066,   123,   124,   109,   111,   112,
     113,   116,   399,   125,   320,   684,   685,   126,   127,   563,
     691,   128,   183,   569,   119,   140,  1032,   120,   122,   142,
     123,   124,   163,    57,  1311,   159,  1312,   179,   125,   184,
     575,   179,   126,   127,   605,  1177,   128,    28,    29,   191,
     140,    25,    26,    27,   142,   618,    57,    25,    26,    27,
     621,    35,    36,    35,    36,    31,  1189,   213,  1151,  1153,
    1083,  1084,  1085,   622,   264,   261,   624,  1156,   260,  1319,
    1320,  1159,  1442,   227,   231,   187,   691,   625,   682,   213,
     213,  1452,  1453,  1454,   977,   631,  1066,   683,   684,   685,
     691,   240,    25,    26,    27,    37,   691,    37,  1461,   165,
     632,    38,  1353,   626,  1354,   257,   691,   251,   633,   555,
     252,    45,   556,   320,    45,   168,   449,   168,   302,   169,
    1205,   144,    25,    26,    27,   110,   635,  1228,   265,  1239,
    1460,   163,  1413,  1414,  1198,   136,   636,    45,   108,     7,
     317,  1307,  1221,   264,   327,   179,   637,   260,   213,   638,
     349,   349,   639,   355,   982,  1199,   137,   388,  1200,   138,
     370,   349,    25,    26,    27,   109,   111,   112,   113,   116,
     640,  1181,  1182,  1184,   648,   253,   877,   649,   879,     7,
     660,   462,   119,  1257,   650,   120,   122,  1066,   123,   124,
      25,    26,    27,   213,   257,   262,   125,   488,   493,   358,
     126,   127,    57,    57,   128,   415,   416,   417,   140,   655,
     659,   666,   142,   661,   662,  1269,   667,   839,   991,   160,
     672,   992,    57,   677,   179,  1334,   168,   149,    35,    36,
     152,    57,    57,   419,   455,   349,   349,   163,  1281,   467,
     349,   703,   470,  1146,   257,   159,   213,   257,   479,   696,
    1327,    25,    26,    27,   730,   733,   735,   737,   783,   173,
     784,   518,  1257,   173,   400,    47,    47,   825,    35,    36,
    1363,   785,    37,   786,   262,     7,    38,   498,   517,   787,
     788,  1322,   789,   803,   451,   518,   811,   452,   827,  1147,
       7,   179,   168,   203,   432,   525,  1221,    25,    26,    27,
     841,   866,   863,    47,   558,   560,   560,   865,   876,   873,
     567,  1326,    37,   878,   471,   343,   165,   475,   885,   536,
     537,   538,   886,   595,   881,   574,    47,   579,   349,   581,
    1337,   892,   903,   163,   349,   912,   169,   918,   934,   921,
     922,    57,   691,   941,    57,   973,   947,   349,   349,   349,
     974,  1423,   476,   978,    45,    45,  1299,   983,   349,  1072,
     796,   448,   985,   333,    35,    36,  1239,  1432,    57,   989,
     990,  1433,  1221,     7,   994,  1005,  1221,   173,  1007,    35,
      36,  1020,  1023,   455,  1154,  1021,  1447,   691,   198,  1012,
    1024,   630,    25,    26,    27,   644,   330,   331,    45,  1037,
    1042,  1038,   213,  1043,   213,  1044,  1395,   646,    37,  1045,
       7,  1029,    38,   213,   349,  1048,  1046,  1054,   370,  1055,
     307,   213,  1057,  1221,    47,  1221,   401,  1221,  1061,  1299,
    1062,  1082,   345,  1127,  1132,   560,   560,   560,  1133,  1134,
      45,   671,   349,   349,    45,  1157,    57,   349,   349,   349,
     457,  1148,   349,    25,    26,    27,   433,  1265,   699,  1139,
    1140,  1141,    35,    36,   257,    25,    26,    27,   691,  1266,
      45,    45,    45,  1143,  1149,    73,   691,    25,    26,    27,
      57,  1229,    47,    47,   691,  1150,  1158,  1160,   691,    25,
      26,    27,   317,   691,   681,  1171,  1173,    45,   691,    35,
      36,  1456,    47,   691,  1178,  1207,    37,   691,   691,   691,
      38,    47,    47,  1209,    25,    26,    27,  1213,   668,   682,
    1232,   669,  1230,   173,   691,  1235,   168,  1243,   683,   684,
     685,  1244,   686,  1245,   707,  1246,  1248,   559,   561,  1251,
    1267,   791,   566,    37,   413,   414,  1268,    38,  1270,   560,
    1275,  1276,   809,   796,  1279,   810,  1280,  1300,   910,    57,
     349,   349,   817,   366,   428,  1285,    57,   345,  1304,    57,
    -304,  1305,  -303,   443,  1333,  1328,     7,  1335,  -302,   349,
    1336,  1355,  1352,   349,    47,   687,  1338,  1339,   688,   349,
     349,   320,   349,  1348,  1357,     7,   895,   349,   203,  1356,
      25,    26,    27,    57,  1375,    57,  1358,    47,  1378,   163,
     687,  1380,    57,   688,  1383,  1384,   457,  1394,  1396,    57,
     257,    47,   804,  1401,    47,  1402,   179,  1407,   179,  1420,
    1410,  1411,  1416,   213,  1424,   399,    57,   349,   896,  1428,
     897,  1429,    57,  1438,    57,  1439,    57,  1440,    47,   560,
     809,   257,   349,   349,   349,  1455,  1464,     7,   349,   349,
    1287,   349,  1381,   349,   349,    35,    36,   559,   561,   566,
     930,  1195,  1196,  1197,  1443,   905,   469,  1203,  1250,  1204,
     213,   158,  1185,   587,    35,    36,   591,   267,   739,  1009,
     875,   979,   932,  1258,   190,  1347,   432,   160,   432,  1152,
    1346,    69,   738,   176,   168,   161,  1211,   176,  1212,    37,
     620,   162,   952,    38,  1238,   163,  1365,  1323,     7,  1332,
     804,   908,   266,  1430,  1392,     0,    47,   898,    37,  1035,
       0,     0,   165,   345,     0,     0,     0,     0,    47,     7,
     251,     0,     0,   252,     0,     0,    35,    36,   168,     0,
       0,     0,   169,     0,    80,    81,    82,     0,   343,    84,
      47,    86,    87,    88,     0,     0,   833,    25,    26,    27,
       0,     0,   307,     0,   164,     0,   163,     0,     0,   343,
       0,   800,     0,     0,   805,     0,     0,   599,   673,     0,
      37,   986,   809,     0,   165,     0,     0,   163,     0,   349,
     698,     0,   166,   809,     0,   167,     0,    35,    36,     0,
     168,     0,     0,     0,   169,     0,     0,   349,     0,   349,
     326,   176,   734,   349,     0,   349,   349,     0,    35,    36,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    47,
       0,     0,     0,   320,     0,     0,    47,     0,     0,    47,
       7,    37,    25,    26,    27,    38,     0,   257,   433,     0,
     433,   163,   987,   834,     0,     0,   913,   213,     0,    57,
       0,   168,    37,  1001,     0,   345,    38,     0,     0,     7,
       0,   800,   805,    47,     0,    47,     0,   930,     0,     0,
     457,   809,    47,     0,   349,   809,   345,   349,   842,    47,
     434,   812,    57,     0,     0,     0,     0,     0,   820,     0,
     453,   823,     0,     0,     0,     0,    47,     0,   930,   160,
       7,   213,    47,     0,    47,     0,    47,  1027,    25,    26,
      27,     7,     0,     0,     0,     0,     0,   163,     0,    35,
      36,     7,     0,     0,     0,   852,     0,   853,   846,   213,
       0,   847,     0,     0,   864,     0,   168,     0,     0,     0,
     399,   987,     0,     0,     0,  1001,     7,   176,    35,    36,
       0,   160,     0,   349,     0,     0,     0,     0,   887,   185,
     557,   343,     0,    37,     0,   162,     0,    38,   809,   163,
      25,    26,    27,     7,     0,     0,   349,   349,     0,   163,
       0,   571,     0,   578,     0,     0,   457,   345,     0,    35,
      36,     7,    37,   213,  1013,   257,   165,     0,   213,     0,
      35,    36,     0,     0,   166,     0,   317,   430,     0,    57,
      35,    36,   168,   457,   611,  1002,   169,   809,     0,     0,
       0,   833,    25,    26,    27,   930,   930,     7,   164,     0,
       0,   457,    57,    37,   213,    35,    36,   165,  1161,   453,
      25,    26,    27,     0,    37,     0,     0,     0,   165,     0,
    1241,     0,     0,     7,    37,     0,   166,   169,    38,   167,
       0,     0,    35,    36,   168,  1175,   846,   343,   169,   847,
       0,     0,     0,     0,   168,   363,     0,     0,   345,    37,
      35,    36,     0,    38,     0,   163,     0,  1161,     0,     7,
    1259,     0,   203,   160,   213,     0,     0,   670,     7,     0,
       0,   149,     0,   345,     0,     0,    37,  1002,   611,     0,
      38,   163,   349,     0,   453,   349,    35,    36,   834,     0,
       0,   913,     0,     7,    37,     0,   168,   729,    38,    47,
     345,     0,     0,     0,     0,   257,   846,     0,   343,   847,
     462,   794,    35,    36,   168,     0,   149,     0,   345,    25,
      26,    27,     0,     0,  1282,  1283,   163,  1284,   358,     0,
      37,     0,    47,   343,    38,     0,     0,     0,     0,   265,
       0,   363,   364,     0,     0,   365,     0,     0,    35,    36,
     366,   163,     0,     0,   345,     7,    37,    35,    36,     0,
     165,  1036,     0,     0,  1310,   330,   331,     0,   564,     0,
     257,   565,     0,     0,     0,  1273,   366,     0,   807,     0,
     169,     0,    35,    36,   182,     0,     0,     0,   213,     0,
       0,   257,    37,   205,  1058,   343,    38,     0,     0,   462,
     801,    37,     0,   149,   451,    38,     0,   452,    25,    26,
      27,     0,   168,   163,     0,   611,   237,   358,     0,    57,
      57,   246,     0,   850,     0,   345,    37,     0,     0,     0,
      38,     0,     0,     0,     0,     0,     0,     0,   364,     0,
    1318,   653,     0,     0,    35,    36,   366,     0,     0,     0,
     345,     0,   434,     0,   434,     0,   307,  1241,     0,    47,
       0,   475,   175,   699,     0,     0,   175,     0,     0,     0,
       0,     0,   213,     0,     7,     0,   807,   517,     0,     0,
       0,     0,    47,     0,   518,     0,     0,   611,    37,     0,
     850,  1310,    38,   182,   525,     0,     0,     0,     0,     0,
     564,     0,     0,   815,   257,    57,     0,     0,   366,    57,
       7,     0,   345,     0,   160,     0,   534,   535,   536,   537,
     538,  1188,     0,   257,   390,     0,     0,   182,   390,   390,
       0,     0,   163,     0,     0,    57,    57,    57,     0,   390,
       0,     0,   308,     0,  1226,     0,     0,     0,   182,   340,
     399,     0,     0,  1272,     0,    69,   257,   390,     0,   462,
     980,     0,    57,    35,    36,   257,   390,   442,    25,    26,
      27,   450,   390,     0,  1399,   390,  1192,   358,   213,     0,
     175,     0,     0,     0,     0,   347,   352,     0,   481,     0,
       0,     0,     0,  1419,     0,   368,   372,     0,     0,    35,
      36,   182,     0,     0,     0,     0,     0,    37,    80,    81,
      82,   165,     0,    84,     0,    86,    87,    88,   807,   166,
       0,   611,   430,  1193,     0,  1077,  1434,   168,     0,   807,
       0,   169,     0,     0,     0,  1399,     0,     0,     0,     0,
       0,     0,     0,    37,     0,     0,     0,   165,     0,   850,
     100,     0,     0,     0,     0,   251,     0,     0,   252,   175,
       0,     0,     0,   168,   517,     0,     0,   169,  1194,  1078,
    1079,   518,  1080,   487,     0,     0,     7,     0,     0,   524,
     499,   525,   501,   502,   503,   504,   505,   506,     0,     0,
       0,     0,     0,   182,     0,     0,     0,     0,     0,    47,
      47,   532,   533,   534,   535,   536,   537,   538,     0,     0,
       0,     0,     0,     0,   182,   182,   399,   807,   182,  1397,
       0,   807,     0,     0,     0,     0,   175,     0,     0,    25,
      26,    27,     0,     0,     0,   513,   514,   515,   516,   517,
     347,   352,     0,    47,   589,   368,   518,   519,   593,     0,
     520,   521,   522,   523,   524,     0,   525,   526,     0,   682,
     175,     0,  1341,     0,     0,    35,    36,     0,   683,   684,
     685,   527,   528,   529,   530,   531,   532,   533,   534,   535,
     536,   537,   538,   597,   601,    47,     0,  1068,     0,    47,
       0,     0,     7,   610,     0,     0,    25,    26,    27,   611,
     611,  1069,     0,   850,     0,  1377,     0,     0,     0,    37,
       0,     0,     0,   165,   807,    47,    47,    47,     0,     0,
       0,   251,     0,     0,   252,   687,   682,     0,   688,   168,
       0,     0,   250,   169,     0,   683,   684,   685,     0,   686,
       0,     0,    47,     0,     0,     0,     0,  1400,   517,   352,
       0,  1405,     0,   368,     0,   518,     0,     0,     0,     0,
       0,     0,     0,   807,     0,   525,     0,     0,   710,     0,
       0,     0,     0,     0,     0,  1070,  1220,  1425,  1426,  1427,
       0,    35,    36,     0,     0,   532,   533,   534,   535,   536,
     537,   538,   687,     0,   308,   688,     0,     0,     0,   741,
     743,   744,   745,   746,  1441,   747,   749,   751,   753,   755,
     756,   757,   758,   760,   762,   764,   766,   768,   770,   772,
     774,   776,   778,   780,   782,    37,     0,     0,     0,   165,
       0,     0,     0,     0,     0,     0,     0,   251,     0,     0,
     252,     0,   182,     0,   856,   168,   860,     7,   390,   169,
       0,     0,   182,   182,   869,   871,     0,     0,   611,     0,
       0,   850,     0,   850,     0,     0,     0,     0,     0,   822,
       0,     0,     0,     0,   347,   352,   368,     0,     0,   390,
       0,   900,     0,   597,   601,     0,     0,   399,     0,   909,
     368,   372,   582,   996,     0,   347,   352,   368,     0,     0,
       0,    25,    26,    27,   346,   351,     0,     0,     0,     0,
     583,   582,   999,     0,   367,   371,     7,   582,  1155,   182,
      25,    26,    27,     0,   837,     0,    25,    26,    27,   583,
     182,     0,   849,     0,     0,   583,    35,    36,     0,     7,
       8,     9,    10,    11,    12,    13,    14,    15,  1252,    17,
    1253,    19,    20,    21,    22,    23,     0,     0,     0,     0,
       0,   175,     0,   175,     0,    25,    26,    27,    28,    29,
       0,     0,   601,     0,     0,     0,     0,     0,     0,   474,
      37,     0,     0,     0,   165,    30,    31,    32,     0,   346,
     460,     7,   251,     0,   371,   252,     0,     0,     0,     0,
     168,     0,    33,    34,   169,    35,    36,     0,   955,   959,
     960,   962,   762,   768,   778,     0,   970,     0,   971,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    35,    36,
       0,  1329,     0,     0,   182,     0,  1374,     0,     0,   453,
       0,   182,     0,     7,     0,     0,   203,   182,     0,    37,
       0,     0,     0,    38,  1254,     0,   277,   278,   279,   280,
     281,   282,   283,   284,   285,   286,     0,     0,     0,     0,
       0,     0,    37,  1255,     0,     0,   165,     0,   182,     0,
      35,    36,   580,     0,   251,     0,     0,   252,   584,     0,
       0,     0,   168,     0,     0,   900,   169,     0,     0,     0,
       0,   594,   596,   600,     0,     0,   900,     0,     0,   601,
       0,     0,   609,    25,    26,    27,     0,     0,     0,     0,
       0,     0,   837,     0,    37,     0,   368,     0,   165,     0,
     610,     0,    35,    36,   601,     0,   251,     0,     0,   252,
       0,     0,     0,   682,   168,     0,   182,   203,   169,   330,
     331,     0,   683,   684,   685,     0,   686,   277,   278,   279,
     280,   281,   282,   283,   284,   285,   286,     0,   460,     8,
       9,    10,    11,    12,    13,    14,    15,     0,    17,     0,
      19,    20,    21,    22,    23,   712,   713,   714,   715,   716,
     717,   718,   719,   720,   721,     0,   580,   584,     0,     0,
       0,   594,   596,   676,   182,  1059,   609,     0,     0,   687,
       0,     0,   688,     0,     0,   182,     0,     0,     0,     0,
     182,     0,     0,   182,     0,     0,     0,     0,     0,  1075,
       0,     0,   182,     0,     0,     0,   182,     0,     0,   182,
       0,     0,   860,   182,     0,  1169,   390,     0,     0,  1136,
    1137,     0,  1138,     0,     0,     0,   513,   514,   515,   516,
     517,  1144,     0,     0,  1145,     0,     0,   518,     0,     0,
       0,   520,   521,   522,   523,   524,     0,   525,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   182,   528,   529,   530,   531,   532,   533,   534,
     535,   536,   537,   538,     0,     0,     0,     0,     0,   837,
       0,     0,   849,     0,   813,   814,   816,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   308,     0,
       0,     0,     0,   829,     0,     0,     0,   830,     0,     0,
       0,     0,     0,   836,   840,     0,   843,     0,     0,     0,
       0,   848,   723,   724,     0,     0,     0,     0,   513,   514,
       0,     0,   517,     0,     0,     0,     0,     0,     0,   518,
       0,     0,     0,   520,   521,   522,   523,   524,     0,   525,
       0,     0,     0,     0,     0,  1219,     0,     0,     0,     0,
     182,   676,   182,     0,   900,   182,     0,     0,   182,   532,
     533,   534,   535,   536,   537,   538,   813,   814,   816,     0,
       0,     0,   829,   830,   481,   836,   725,   843,   848,   513,
     514,   515,   516,   517,     0,  1262,  1263,     0,     0,     0,
     518,   519,     0,     0,   520,   521,   522,   523,   524,     0,
     525,   526,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   527,   726,   529,   530,   727,
     532,   533,   534,   535,   728,   537,   538,   837,     0,     0,
       0,     0,     0,   914,     0,     7,     0,     0,   203,   273,
       0,     0,     0,   274,   275,   276,     0,     0,   277,   278,
     279,   280,   281,   282,   283,   284,   285,   286,     0,     8,
       9,    10,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,   287,     0,     0,     0,  1313,
    1316,  1317,     0,     0,    25,    26,    27,    28,    29,     0,
     288,   289,     0,   915,     0,     0,     0,     0,     0,  1294,
       0,     0,     0,     0,    30,    31,    32,     0,     0,     0,
       0,     0,     0,   998,     0,     0,     0,     0,     0,     0,
       0,    33,     0,   290,    35,    36,     0,   291,     0,     0,
       0,  1011,     0,  1014,     0,     0,     0,  1015,     0,  1016,
    1017,   330,   331,     0,     0,     0,     0,     0,   292,     0,
       0,   293,     0,     0,   294,     0,   295,     0,     0,     0,
     513,   514,   515,   516,   517,     0,     0,     0,    37,     0,
       0,   518,    38,     0,  1376,   520,   521,   522,   523,   524,
       0,   525,     0,   296,     0,     0,   297,   298,   299,     0,
       0,     0,   300,   301,     0,     0,   527,   528,   529,   530,
     531,   532,   533,   534,   535,   536,   537,   538,   998,     0,
       0,  1014,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  1074,     0,     7,     0,     0,   203,
     273,     0,     0,  1418,   274,   275,   276,     0,     0,   277,
     278,   279,   280,   281,   282,   283,   284,   285,   286,     0,
       8,     9,    10,    11,    12,    13,    14,    15,    16,    17,
      18,    19,    20,    21,    22,    23,   287,     0,     0,     0,
       0,   329,     0,     0,     0,    25,    26,    27,    28,    29,
       0,   288,   289,     0,     0,     0,     0,   609,     0,     0,
       0,     0,     0,     0,     0,    30,    31,    32,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    1163,  1164,    33,     0,   290,    35,    36,     0,   291,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   330,   331,     0,     0,     0,     0,     0,   292,
       0,     0,   293,     0,     0,   294,     0,   295,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    37,
       0,     0,     0,    38,     0,     0,     0,     0,     0,     0,
     708,     0,     7,     0,   296,   203,   273,   297,   298,   299,
     274,   275,   276,   300,   301,   277,   278,   279,   280,   281,
     282,   283,   284,   285,   286,     0,     8,     9,    10,    11,
      12,    13,    14,    15,    16,    17,    18,    19,    20,    21,
      22,    23,   287,     0,     0,     0,     0,     0,     0,     0,
       0,    25,    26,    27,    28,    29,     0,   288,   289,     0,
       0,     0,     0,     0,     0,     0,   513,   514,     0,   516,
     517,    30,    31,    32,     0,     0,   836,   518,     0,   848,
       0,   520,   521,   522,   523,   524,     0,   525,    33,     0,
     290,    35,    36,     0,   291,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   529,   530,   531,   532,   533,   534,
     535,   536,   537,   538,     0,   292,     0,     0,   293,     0,
       0,   294,     0,   295,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    37,     0,     0,     0,    38,
       0,     0,   954,     0,     0,     0,  1314,     0,     7,     0,
     296,   203,   273,   297,   298,   299,   274,   275,   276,   300,
     301,   277,   278,   279,   280,   281,   282,   283,   284,   285,
     286,     0,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    23,   287,     0,
       0,     0,     0,     0,     0,     0,     0,    25,    26,    27,
      28,    29,     0,   288,   289,     0,     0,     0,     0,   513,
     514,   515,   516,   517,     0,     0,     0,    30,    31,    32,
     518,   519,     0,     0,   520,   521,   522,   523,   524,     0,
     525,   526,     0,     0,    33,     0,   290,    35,    36,     0,
     291,     0,     0,     0,     0,   527,   528,   529,   530,   531,
     532,   533,   534,   535,   536,   537,   538,     0,     0,     0,
       0,   292,     0,     0,   293,     0,     0,   294,     0,   295,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    37,     0,     0,  1088,    38,  -307,    65,     0,     0,
       0,    66,    67,    68,     0,     0,   296,     0,     0,   297,
     298,   299,     0,     0,     0,   300,   301,     0,     0,    69,
    -307,  -307,  -307,  -307,  -307,  -307,  -307,  -307,  -307,  -307,
    -307,  -307,  -307,  -307,  -307,  -307,     0,     0,     0,  1089,
      71,     0,  -247,     0,     0,  -307,  -307,  -307,  -307,  -307,
       0,     0,     0,     0,     0,     0,     0,     0,    73,    74,
      75,  1090,    77,    78,    79,  -307,  -307,  -307,  1091,  1092,
    1093,     0,    80,    81,    82,     0,    83,    84,    85,    86,
      87,    88,  -307,  -307,     0,  -307,  -307,     0,     0,    89,
       0,     0,     0,    93,    94,    95,    96,    97,    98,    99,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   100,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   101,     0,  -307,
       0,     0,   102,  -307,  -307,  1131,     0,     0,  1094,     0,
       0,     7,     0,     0,   203,   273,     0,     0,     0,   274,
     275,   276,     0,  -307,   277,   278,   279,   280,   281,   282,
     283,   284,   285,   286,     0,     8,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      23,   287,     0,     0,     0,     0,     0,     0,     0,    24,
      25,    26,    27,    28,    29,     0,   288,   289,     0,     0,
       0,     0,   513,   514,   515,   516,   517,     0,     0,     0,
      30,    31,    32,   518,   519,     0,     0,   520,   521,   522,
     523,   524,     0,   525,   526,     0,     0,    33,    34,   290,
      35,    36,     0,   291,     0,     0,     0,     0,   527,   528,
     529,   530,   531,   532,   533,   534,   535,   536,   537,   538,
       0,     0,     0,     0,   292,     0,     0,   293,     0,     0,
     294,     0,   295,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    37,     0,     0,     0,    38,     0,
       0,     0,     0,    39,     0,     0,     0,     7,     0,   296,
     203,   273,   297,   298,   299,   274,   275,   276,   300,   301,
     277,   278,   279,   280,   281,   282,   283,   284,   285,   286,
       0,     8,     9,    10,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,    23,   287,     0,     0,
       0,     0,   329,     0,     0,     0,    25,    26,    27,    28,
      29,     0,   288,   289,   513,   514,     0,   516,   517,     0,
       0,     0,     0,     0,     0,   518,    30,    31,    32,   520,
     521,   522,   523,   524,     0,   525,     0,     0,     0,     0,
       0,     0,     0,    33,     0,   290,    35,    36,     0,   291,
       0,     0,     0,   530,   531,   532,   533,   534,   535,   536,
     537,   538,     0,   330,   331,     0,     0,     0,     0,     0,
     292,     0,     0,   293,     0,     0,   294,     0,   295,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      37,     0,     0,     0,    38,     0,     0,     0,     0,     0,
       0,     0,     0,     7,     0,   296,   203,   273,   297,   298,
     299,   274,   275,   276,   300,   301,   277,   278,   279,   280,
     281,   282,   283,   284,   285,   286,     0,     8,     9,    10,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    23,   287,     0,     0,     0,     0,     0,     0,
       0,     0,    25,    26,    27,    28,    29,     0,   288,   289,
     513,   514,     0,   516,   517,     0,     0,     0,     0,     0,
       0,   518,    30,    31,    32,   520,   521,   522,   523,   524,
       0,   525,     0,     0,     0,     0,     0,     0,     0,    33,
       0,   290,    35,    36,     0,   291,     0,     0,     0,     0,
     531,   532,   533,   534,   535,   536,   537,   538,     0,   330,
     331,     0,     0,     0,     0,     0,   292,     0,     0,   293,
       0,     0,   294,     0,   295,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    37,     0,     0,     0,
      38,     0,     0,  1135,     0,     0,     0,     0,     0,     7,
       0,   296,   203,   273,   297,   298,   299,   274,   275,   276,
     300,   301,   277,   278,   279,   280,   281,   282,   283,   284,
     285,   286,     0,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,   287,
     963,     0,     0,     0,     0,     0,     0,   761,    25,    26,
      27,    28,    29,     0,   288,   289,     0,     0,     0,     0,
     513,   514,   515,   516,   517,     0,     0,     0,    30,    31,
      32,   518,   519,     0,     0,   520,   521,   522,   523,   524,
       0,   525,   526,     0,     0,    33,     0,   290,    35,    36,
       0,   291,     0,     0,     0,     0,   527,   528,   529,   530,
     531,   532,   533,   534,   535,   536,   537,   538,     0,     0,
       0,     0,   292,     0,     0,   293,     0,     0,   294,     0,
     295,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    37,     0,     0,     0,    38,     0,     0,  1142,
       0,     0,     0,     0,     0,     7,     0,   296,   203,   273,
     297,   298,   299,   274,   275,   276,   300,   301,   277,   278,
     279,   280,   281,   282,   283,   284,   285,   286,     0,     8,
       9,    10,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,   287,   964,     0,     0,     0,
       0,     0,     0,   767,    25,    26,    27,    28,    29,     0,
     288,   289,     0,     0,     0,     0,   513,   514,   515,   516,
     517,     0,     0,     0,    30,    31,    32,   518,   519,     0,
       0,   520,   521,   522,   523,   524,     0,   525,   526,     0,
       0,    33,     0,   290,    35,    36,     0,   291,     0,     0,
       0,     0,   527,   528,   529,   530,   531,   532,   533,   534,
     535,   536,   537,   538,     0,     0,     0,     0,   292,     0,
       0,   293,     0,     0,   294,     0,   295,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    37,     0,
       0,     0,    38,     0,     0,  1210,     0,     0,     0,     0,
       0,     7,     0,   296,   203,   273,   297,   298,   299,   274,
     275,   276,   300,   301,   277,   278,   279,   280,   281,   282,
     283,   284,   285,   286,     0,     8,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      23,   287,     0,     0,     0,     0,     0,     0,     0,     0,
      25,    26,    27,    28,    29,     0,   288,   289,     0,     0,
     339,     0,   513,   514,   515,   516,   517,     0,     0,     0,
      30,    31,    32,   518,   519,     0,     0,   520,   521,   522,
     523,   524,     0,   525,   526,     0,     0,    33,     0,   290,
      35,    36,     0,   291,     0,     0,     0,     0,   527,   528,
     529,   530,   531,   532,   533,   534,   535,   536,   537,   538,
       0,     0,     0,     0,   292,     0,     0,   293,     0,     0,
     294,     0,   295,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    37,     0,     0,     0,    38,     0,
       0,  1264,     0,     0,     0,     0,     0,     7,     0,   296,
     203,   273,   297,   298,   299,   274,   275,   276,   300,   301,
     277,   278,   279,   280,   281,   282,   283,   284,   285,   286,
       0,     8,     9,    10,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,    23,   287,     0,     0,
       0,     0,     0,     0,     0,   486,    25,    26,    27,    28,
      29,     0,   288,   289,     0,     0,     0,     0,   513,   514,
     515,   516,   517,     0,     0,     0,    30,    31,    32,   518,
     519,     0,     0,   520,   521,   522,   523,   524,     0,   525,
     526,     0,     0,    33,     0,   290,    35,    36,     0,   291,
       0,     0,     0,     0,   527,   528,   529,   530,   531,   532,
     533,   534,   535,   536,   537,   538,     0,     0,     0,     0,
     292,     0,     0,   293,     0,     0,   294,     0,   295,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      37,     0,     0,     0,    38,     0,     0,  1361,     0,     0,
       0,     0,     0,     7,     0,   296,   203,   273,   297,   298,
     299,   274,   275,   276,   300,   301,   277,   278,   279,   280,
     281,   282,   283,   284,   285,   286,     0,     8,     9,    10,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    23,   287,     0,     0,     0,     0,     0,     0,
       0,     0,    25,    26,    27,    28,    29,     0,   288,   289,
       0,     0,   588,     0,   513,   514,   515,   516,   517,     0,
       0,     0,    30,    31,    32,   518,   519,     0,     0,   520,
     521,   522,   523,   524,     0,   525,   526,     0,     0,    33,
       0,   290,    35,    36,     0,   291,     0,     0,     0,     0,
     527,   528,   529,   530,   531,   532,   533,   534,   535,   536,
     537,   538,     0,     0,     0,     0,   292,     0,     0,   293,
       0,     0,   294,     0,   295,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    37,     0,     0,     0,
      38,     0,     0,     0,     0,     0,     0,     0,     0,     7,
       0,   296,   203,   273,   297,   298,   299,   274,   275,   276,
     300,   301,   277,   278,   279,   280,   281,   282,   283,   284,
     285,   286,     0,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,   287,
       0,     0,     0,     0,     0,     0,     0,     0,    25,    26,
      27,    28,    29,     0,   288,   289,     0,     0,   592,     0,
     513,   514,   515,   516,   517,     0,     0,     0,    30,    31,
      32,   518,   519,     0,     0,   520,   521,   522,   523,   524,
       0,   525,   526,     0,     0,    33,     0,   290,    35,    36,
       0,   291,     0,     0,     0,     0,   527,   528,   529,   530,
     531,   532,   533,   534,   535,   536,   537,   538,     0,     0,
       0,     0,   292,     0,     0,   293,     0,     0,   294,     0,
     295,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    37,     0,     0,     0,    38,     0,     0,     0,
       0,     0,     0,     0,     0,     7,     0,   296,   203,   273,
     297,   298,   299,   274,   275,   276,   300,   301,   277,   278,
     279,   280,   281,   282,   283,   284,   285,   286,     0,     8,
       9,    10,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,   287,     0,     0,     0,     0,
       0,     0,     0,   740,    25,    26,    27,    28,    29,     0,
     288,   289,   513,   514,     0,     0,   517,     0,     0,     0,
       0,     0,     0,   518,    30,    31,    32,   520,   521,     0,
       0,   524,     0,   525,     0,     0,     0,     0,     0,     0,
       0,    33,     0,   290,    35,    36,     0,   291,     0,     0,
       0,     0,     0,   532,   533,   534,   535,   536,   537,   538,
       0,     0,     0,     0,     0,     0,     0,     0,   292,     0,
       0,   293,     0,     0,   294,     0,   295,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    37,     0,
       0,     0,    38,     0,     0,     0,     0,     0,     0,     0,
       0,     7,     0,   296,   203,   273,   297,   298,   299,   274,
     275,   276,   300,   301,   277,   278,   279,   280,   281,   282,
     283,   284,   285,   286,     0,     8,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      23,   287,     0,     0,     0,     0,     0,     0,     0,   742,
      25,    26,    27,    28,    29,     0,   288,   289,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      30,    31,    32,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    33,     0,   290,
      35,    36,     0,   291,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   292,     0,     0,   293,     0,     0,
     294,     0,   295,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    37,     0,     0,     0,    38,     0,
       0,     0,     0,     0,     0,     0,     0,     7,     0,   296,
     203,   273,   297,   298,   299,   274,   275,   276,   300,   301,
     277,   278,   279,   280,   281,   282,   283,   284,   285,   286,
       0,     8,     9,    10,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,    23,   287,     0,     0,
       0,     0,     0,     0,     0,   748,    25,    26,    27,    28,
      29,     0,   288,   289,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    30,    31,    32,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    33,     0,   290,    35,    36,     0,   291,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     292,     0,     0,   293,     0,     0,   294,     0,   295,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      37,     0,     0,     0,    38,     0,     0,     0,     0,     0,
       0,     0,     0,     7,     0,   296,   203,   273,   297,   298,
     299,   274,   275,   276,   300,   301,   277,   278,   279,   280,
     281,   282,   283,   284,   285,   286,     0,     8,     9,    10,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    23,   287,     0,     0,     0,     0,     0,     0,
       0,   750,    25,    26,    27,    28,    29,     0,   288,   289,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    30,    31,    32,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    33,
       0,   290,    35,    36,     0,   291,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   292,     0,     0,   293,
       0,     0,   294,     0,   295,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    37,     0,     0,     0,
      38,     0,     0,     0,     0,     0,     0,     0,     0,     7,
       0,   296,   203,   273,   297,   298,   299,   274,   275,   276,
     300,   301,   277,   278,   279,   280,   281,   282,   283,   284,
     285,   286,     0,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,   287,
       0,     0,     0,     0,     0,     0,     0,   752,    25,    26,
      27,    28,    29,     0,   288,   289,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    30,    31,
      32,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    33,     0,   290,    35,    36,
       0,   291,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   292,     0,     0,   293,     0,     0,   294,     0,
     295,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    37,     0,     0,     0,    38,     0,     0,     0,
       0,     0,     0,     0,     0,     7,     0,   296,   203,   273,
     297,   298,   299,   274,   275,   276,   300,   301,   277,   278,
     279,   280,   281,   282,   283,   284,   285,   286,     0,     8,
       9,    10,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,   287,     0,     0,     0,     0,
       0,     0,     0,   754,    25,    26,    27,    28,    29,     0,
     288,   289,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    30,    31,    32,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    33,     0,   290,    35,    36,     0,   291,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   292,     0,
       0,   293,     0,     0,   294,     0,   295,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    37,     0,
       0,     0,    38,     0,     0,     0,     0,     0,     0,     0,
       0,     7,     0,   296,   203,   273,   297,   298,   299,   274,
     275,   276,   300,   301,   277,   278,   279,   280,   281,   282,
     283,   284,   285,   286,     0,     8,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      23,   287,     0,     0,     0,     0,     0,     0,     0,   759,
      25,    26,    27,    28,    29,     0,   288,   289,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      30,    31,    32,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    33,     0,   290,
      35,    36,     0,   291,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   292,     0,     0,   293,     0,     0,
     294,     0,   295,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    37,     0,     0,     0,    38,     0,
       0,     0,     0,     0,     0,     0,     0,     7,     0,   296,
     203,   273,   297,   298,   299,   274,   275,   276,   300,   301,
     277,   278,   279,   280,   281,   282,   283,   284,   285,   286,
       0,     8,     9,    10,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,    23,   287,     0,     0,
       0,     0,     0,     0,     0,   761,    25,    26,    27,    28,
      29,     0,   288,   289,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    30,    31,    32,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    33,     0,   290,    35,    36,     0,   291,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     292,     0,     0,   293,     0,     0,   294,     0,   295,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      37,     0,     0,     0,    38,     0,     0,     0,     0,     0,
       0,     0,     0,     7,     0,   296,   203,   273,   297,   298,
     299,   274,   275,   276,   300,   301,   277,   278,   279,   280,
     281,   282,   283,   284,   285,   286,     0,     8,     9,    10,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    23,   287,     0,     0,     0,     0,     0,     0,
       0,   763,    25,    26,    27,    28,    29,     0,   288,   289,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    30,    31,    32,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    33,
       0,   290,    35,    36,     0,   291,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   292,     0,     0,   293,
       0,     0,   294,     0,   295,     0,     0,     0,     0,     0,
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
       0,     0,    37,     0,     0,     0,    38,     0,     0,     0,
       0,     0,     0,     0,     0,     7,     0,   296,   203,   273,
     297,   298,   299,   274,   275,   276,   300,   301,   277,   278,
     279,   280,   281,   282,   283,   284,   285,   286,     0,     8,
       9,    10,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,   287,     0,     0,     0,     0,
       0,     0,     0,   767,    25,    26,    27,    28,    29,     0,
     288,   289,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    30,    31,    32,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    33,     0,   290,    35,    36,     0,   291,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   292,     0,
       0,   293,     0,     0,   294,     0,   295,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    37,     0,
       0,     0,    38,     0,     0,     0,     0,     0,     0,     0,
       0,     7,     0,   296,   203,   273,   297,   298,   299,   274,
     275,   276,   300,   301,   277,   278,   279,   280,   281,   282,
     283,   284,   285,   286,     0,     8,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      23,   287,     0,     0,     0,     0,     0,     0,     0,   769,
      25,    26,    27,    28,    29,     0,   288,   289,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      30,    31,    32,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    33,     0,   290,
      35,    36,     0,   291,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   292,     0,     0,   293,     0,     0,
     294,     0,   295,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    37,     0,     0,     0,    38,     0,
       0,     0,     0,     0,     0,     0,     0,     7,     0,   296,
     203,   273,   297,   298,   299,   274,   275,   276,   300,   301,
     277,   278,   279,   280,   281,   282,   283,   284,   285,   286,
       0,     8,     9,    10,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,    23,   287,     0,     0,
       0,     0,     0,     0,     0,   771,    25,    26,    27,    28,
      29,     0,   288,   289,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    30,    31,    32,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    33,     0,   290,    35,    36,     0,   291,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     292,     0,     0,   293,     0,     0,   294,     0,   295,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      37,     0,     0,     0,    38,     0,     0,     0,     0,     0,
       0,     0,     0,     7,     0,   296,   203,   273,   297,   298,
     299,   274,   275,   276,   300,   301,   277,   278,   279,   280,
     281,   282,   283,   284,   285,   286,     0,     8,     9,    10,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    23,   287,     0,     0,     0,     0,     0,     0,
       0,   773,    25,    26,    27,    28,    29,     0,   288,   289,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    30,    31,    32,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    33,
       0,   290,    35,    36,     0,   291,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   292,     0,     0,   293,
       0,     0,   294,     0,   295,     0,     0,     0,     0,     0,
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
       0,     0,    37,     0,     0,     0,    38,     0,     0,     0,
       0,     0,     0,     0,     0,     7,     0,   296,   203,   273,
     297,   298,   299,   274,   275,   276,   300,   301,   277,   278,
     279,   280,   281,   282,   283,   284,   285,   286,     0,     8,
       9,    10,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,   287,     0,     0,     0,     0,
       0,     0,     0,   777,    25,    26,    27,    28,    29,     0,
     288,   289,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    30,    31,    32,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    33,     0,   290,    35,    36,     0,   291,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   292,     0,
       0,   293,     0,     0,   294,     0,   295,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    37,     0,
       0,     0,    38,     0,     0,     0,     0,     0,     0,     0,
       0,     7,     0,   296,   203,   273,   297,   298,   299,   274,
     275,   276,   300,   301,   277,   278,   279,   280,   281,   282,
     283,   284,   285,   286,     0,     8,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      23,   287,     0,     0,     0,     0,     0,     0,     0,   779,
      25,    26,    27,    28,    29,     0,   288,   289,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      30,    31,    32,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    33,     0,   290,
      35,    36,     0,   291,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   292,     0,     0,   293,     0,     0,
     294,     0,   295,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    37,     0,     0,     0,    38,     0,
       0,     0,     0,     0,     0,     0,     0,     7,     0,   296,
     203,   273,   297,   298,   299,   274,   275,   276,   300,   301,
     277,   278,   279,   280,   281,   282,   283,   284,   285,   286,
       0,     8,     9,    10,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,    23,   287,     0,     0,
       0,     0,     0,     0,     0,   781,    25,    26,    27,    28,
      29,     0,   288,   289,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    30,    31,    32,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    33,     0,   290,    35,    36,     0,   291,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     292,     0,     0,   293,     0,     0,   294,     0,   295,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      37,     0,     0,     0,    38,     0,     0,     0,     0,     0,
       0,     0,     0,     7,     0,   296,   203,   273,   297,   298,
     299,   274,   275,   276,   300,   301,   277,   278,   279,   280,
     281,   282,   283,   284,   285,   286,     0,     8,     9,    10,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    23,   287,     0,     0,     0,     0,     0,     0,
       0,     0,    25,    26,    27,    28,    29,     0,   288,   289,
       0,     0,   821,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    30,    31,    32,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    33,
       0,   290,    35,    36,     0,   291,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   292,     0,     0,   293,
       0,     0,   294,     0,   295,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    37,     0,     0,     0,
      38,     0,     0,     0,     0,     0,     0,     0,     0,     7,
       0,   296,   203,   273,   297,   298,   299,   274,   275,   276,
     300,   301,   277,   278,   279,   280,   281,   282,   283,   284,
     285,   286,     0,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,   287,
       0,     0,     0,     0,     0,     0,     0,   961,    25,    26,
      27,    28,    29,     0,   288,   289,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    30,    31,
      32,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    33,     0,   290,    35,    36,
       0,   291,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   292,     0,     0,   293,     0,     0,   294,     0,
     295,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    37,     0,     0,     0,    38,     0,     0,     0,
       0,     0,     0,     0,     0,     7,     0,   296,   203,   273,
     297,   298,   299,   274,   275,   276,   300,   301,   277,   278,
     279,   280,   281,   282,   283,   284,   285,   286,     0,     8,
       9,    10,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,   287,     0,     0,     0,     0,
       0,     0,     0,   969,    25,    26,    27,    28,    29,     0,
     288,   289,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    30,    31,    32,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    33,     0,   290,    35,    36,     0,   291,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   292,     0,
       0,   293,     0,     0,   294,     0,   295,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    37,     0,
       0,     0,    38,     0,     0,     0,     0,     0,     0,     0,
       0,     7,     0,   296,   203,   273,   297,   298,   299,   274,
     275,   276,   300,   301,   277,   278,   279,   280,   281,   282,
     283,   284,   285,   286,     0,     8,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      23,   287,     0,     0,     0,     0,     0,     0,     0,     0,
      25,    26,    27,    28,    29,     0,   288,   289,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      30,    31,    32,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    33,     0,   290,
      35,    36,     0,   291,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   292,     0,     0,   293,     0,     0,
     294,     0,   295,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    37,     0,     0,     0,    38,     0,
       0,     0,     0,     0,     0,     0,     0,     7,     0,   296,
     203,   273,   297,   298,   299,   274,   275,   276,   300,   301,
     277,   278,   279,   280,   281,   282,   283,   284,   285,   286,
       0,     8,     9,    10,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,    23,   287,     0,     0,
       0,     0,     0,     0,   956,     0,    25,    26,    27,    28,
      29,     0,   288,   289,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    30,    31,    32,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    33,     0,   290,    35,    36,     0,   291,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     292,     0,     0,   293,     0,     0,   294,     0,   295,   957,
       0,     0,     0,     0,     0,   958,     0,     0,     0,     0,
      37,     0,     0,     0,    38,     0,     0,     0,     0,     0,
       0,     0,     0,     7,     0,     0,   203,   273,     0,     0,
    1233,   274,   275,   276,   300,   301,   277,   278,   279,   280,
     281,   282,   283,   284,   285,   286,     0,     8,     9,    10,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    23,   287,     0,     0,     0,     0,     0,     0,
       0,   777,    25,    26,    27,    28,    29,     0,   288,   289,
       0,     0,     0,     0,   513,   514,   515,   516,   517,     0,
       0,     0,    30,    31,    32,   518,   519,     0,     0,   520,
     521,   522,   523,   524,     0,   525,   526,     0,     0,    33,
       0,   290,    35,    36,     0,   291,     0,     0,     0,     0,
     527,   528,   529,   530,   531,   532,   533,   534,   535,   536,
     537,   538,     0,     0,     0,     0,   292,     0,     0,   293,
       0,     0,   294,     0,   295,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    37,     0,     7,     0,
      38,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     570,     0,     0,     0,   297,   298,     0,     0,     0,     0,
     300,   301,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    23,   320,     0,
       0,     0,     0,     0,     0,     0,    24,    25,    26,    27,
      28,    29,     0,     0,     0,     0,   163,     0,     0,   513,
     514,   515,   516,   517,     0,     0,     0,    30,    31,    32,
     518,   519,     0,     0,   520,   521,   522,   523,   524,     0,
     525,   526,     0,     0,    33,    34,     0,    35,    36,     0,
       0,     0,     0,     0,     0,   527,   528,   529,   530,   531,
     532,   533,   534,   535,   536,   537,   538,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     7,     0,
       0,    37,     0,     0,     0,    38,     0,     0,     0,     0,
      39,   826,     0,   321,     0,     0,   322,     0,     0,     0,
       0,   168,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    23,   320,     0,
       0,     0,     0,     0,     0,     0,    24,    25,    26,    27,
      28,    29,     0,     0,     0,     0,   163,     0,     0,     0,
     513,   514,   515,   516,   517,     0,     0,    30,    31,    32,
       0,   518,   519,     0,     0,   520,   521,   522,   523,   524,
       0,   525,   526,     0,    33,    34,     0,    35,    36,     0,
       0,     0,     0,     0,     0,     0,   527,   528,   529,   530,
     531,   532,   533,   534,   535,   536,   537,   538,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     7,     0,
       0,    37,     0,     0,     0,    38,     0,     0,     0,     0,
      39,   828,     0,   555,     0,     0,   556,     0,     0,     0,
       0,   168,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    23,   320,     0,
       0,     0,     0,     0,     0,     0,    24,    25,    26,    27,
      28,    29,     0,     0,     0,     0,   163,     0,     0,     0,
     513,   514,   515,   516,   517,     0,     0,    30,    31,    32,
       0,   518,   519,     0,     0,   520,   521,   522,   523,   524,
       0,   525,   526,     0,    33,    34,     0,    35,    36,     0,
       0,     0,     0,     0,     0,     0,   527,   528,   529,   530,
     531,   532,   533,   534,   535,   536,   537,   538,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     7,     0,
       0,    37,     0,     0,     0,    38,     0,     0,     0,     0,
      39,  1006,     0,   576,     0,     0,   577,     0,     0,     0,
       0,   168,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    23,     0,     0,
       0,     0,     0,     0,     0,     0,    24,    25,    26,    27,
      28,    29,     0,     0,     0,     0,     0,     0,     0,     0,
     513,   514,   515,   516,   517,     0,     0,    30,    31,    32,
       0,   518,   519,     0,     0,   520,   521,   522,   523,   524,
       0,   525,   526,     0,    33,    34,     0,    35,    36,     0,
       0,     0,     0,     0,     0,     0,   527,   528,   529,   530,
     531,   532,   533,   534,   535,   536,   537,   538,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    -2,
      64,    37,  -307,    65,     0,    38,     0,    66,    67,    68,
      39,     0,     0,   451,     0,     0,   452,     0,     0,     0,
       0,   168,     0,     0,     0,    69,  -307,  -307,  -307,  -307,
    -307,  -307,  -307,  -307,  -307,  -307,  -307,  -307,  -307,  -307,
    -307,  -307,     0,     0,     0,    70,    71,     0,     0,     0,
       0,  -307,  -307,  -307,  -307,  -307,     0,     0,     0,    72,
       0,     0,     0,     0,    73,    74,    75,    76,    77,    78,
      79,  -307,  -307,  -307,     0,     0,     0,     0,    80,    81,
      82,     0,    83,    84,    85,    86,    87,    88,  -307,  -307,
       0,  -307,  -307,     0,     0,    89,    90,    91,    92,    93,
      94,    95,    96,    97,    98,    99,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     100,    64,     0,  -307,    65,     0,     0,     0,    66,    67,
      68,     0,     0,   101,     0,  -307,     0,     0,   102,  -307,
       0,     0,     0,     0,   103,   104,    69,  -307,  -307,  -307,
    -307,  -307,  -307,  -307,  -307,  -307,  -307,  -307,  -307,  -307,
    -307,  -307,  -307,     0,     0,     0,    70,    71,     0,   880,
       0,     0,  -307,  -307,  -307,  -307,  -307,     0,     0,     0,
      72,     0,     0,     0,     0,    73,    74,    75,    76,    77,
      78,    79,  -307,  -307,  -307,     0,     0,     0,     0,    80,
      81,    82,     0,    83,    84,    85,    86,    87,    88,  -307,
    -307,     0,  -307,  -307,     0,     0,    89,    90,    91,    92,
      93,    94,    95,    96,    97,    98,    99,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   100,    64,     0,  -307,    65,     0,     0,     0,    66,
      67,    68,     0,     0,   101,     0,  -307,     0,     0,   102,
    -307,     0,     0,     0,     0,   103,   104,    69,  -307,  -307,
    -307,  -307,  -307,  -307,  -307,  -307,  -307,  -307,  -307,  -307,
    -307,  -307,  -307,  -307,     0,     0,     0,    70,    71,     0,
    1019,     0,     0,  -307,  -307,  -307,  -307,  -307,     0,     0,
       0,    72,     0,     0,     0,     0,    73,    74,    75,    76,
      77,    78,    79,  -307,  -307,  -307,     0,     0,     0,     0,
      80,    81,    82,     0,    83,    84,    85,    86,    87,    88,
    -307,  -307,     0,  -307,  -307,     0,     0,    89,    90,    91,
      92,    93,    94,    95,    96,    97,    98,    99,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   100,    64,     0,  -307,    65,     0,     0,     0,
      66,    67,    68,     0,     0,   101,     0,  -307,     0,     0,
     102,  -307,     0,     0,     0,     0,   103,   104,    69,  -307,
    -307,  -307,  -307,  -307,  -307,  -307,  -307,  -307,  -307,  -307,
    -307,  -307,  -307,  -307,  -307,     0,     0,     0,    70,    71,
       0,  1030,     0,     0,  -307,  -307,  -307,  -307,  -307,     0,
       0,     0,    72,     0,     0,     0,     0,    73,    74,    75,
      76,    77,    78,    79,  -307,  -307,  -307,     0,     0,     0,
       0,    80,    81,    82,     0,    83,    84,    85,    86,    87,
      88,  -307,  -307,     0,  -307,  -307,     0,     0,    89,    90,
      91,    92,    93,    94,    95,    96,    97,    98,    99,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   100,    64,     0,  -307,    65,     0,     0,
       0,    66,    67,    68,     0,     0,   101,     0,  -307,     0,
       0,   102,  -307,     0,     0,     0,     0,   103,   104,    69,
    -307,  -307,  -307,  -307,  -307,  -307,  -307,  -307,  -307,  -307,
    -307,  -307,  -307,  -307,  -307,  -307,     0,     0,     0,    70,
      71,     0,     0,     0,     0,  -307,  -307,  -307,  -307,  -307,
       0,     0,     0,    72,     0,     0,     0,  1206,    73,    74,
      75,    76,    77,    78,    79,  -307,  -307,  -307,     0,     0,
       0,     0,    80,    81,    82,     0,    83,    84,    85,    86,
      87,    88,  -307,  -307,     0,  -307,  -307,     0,     0,    89,
      90,    91,    92,    93,    94,    95,    96,    97,    98,    99,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   100,     6,     0,     7,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   101,     0,  -307,
       0,     0,   102,  -307,     0,     0,     0,     0,   103,   104,
       0,     8,     9,    10,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,    23,     0,     0,     0,
       0,     0,     0,     0,     0,    24,    25,    26,    27,    28,
      29,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    30,    31,    32,    59,
       0,     7,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    33,    34,     0,    35,    36,     0,     0,
       0,     0,     0,     0,     0,     8,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      23,     0,     0,     0,     0,     0,     0,     0,     0,    24,
      25,    26,    27,    28,    29,     0,     0,     0,     0,     0,
      37,     0,     0,     0,    38,     0,     0,     0,     0,    39,
      30,    31,    32,     0,     0,     7,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    33,    34,     0,
      35,    36,     0,     0,     0,     0,     0,     0,     0,     8,
       9,    10,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,     0,     0,     0,     0,     0,
       0,     0,     0,    24,    25,    26,    27,    28,    29,     0,
       0,     0,     0,     0,    37,     0,     0,     0,    38,     0,
       0,     0,     0,    39,    30,    31,    32,     0,     0,     0,
       7,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    33,    34,   411,    35,    36,     0,     0,     0,     0,
       0,     0,     0,     0,     8,     9,    10,    11,    12,    13,
      14,    15,    16,    17,    18,    19,    20,    21,    22,    23,
       0,     0,     0,     0,     0,     0,     0,     0,    24,    25,
      26,    27,    28,    29,     0,     0,     0,     0,    37,     0,
       0,     0,    38,     0,     0,     0,     0,    39,   619,    30,
      31,    32,     0,     0,     7,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    33,    34,     0,    35,
      36,     0,     0,     0,     0,     0,     0,     0,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,     0,     0,     0,     0,     0,     0,
       0,     0,    24,    25,    26,    27,    28,    29,     0,     0,
       0,     0,     0,    37,     0,     0,     0,    38,     0,     0,
       0,     0,    39,    30,    31,    32,     0,     0,     7,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      33,    34,     0,    35,    36,     0,     0,     0,     0,     0,
       0,     0,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    23,     0,     0,
       0,     0,     0,     0,     0,     0,    24,    25,    26,    27,
      28,    29,     0,     0,     0,     0,     0,    37,     0,     0,
     444,    38,     0,     0,     0,     0,    39,    30,    31,    32,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    33,    34,     0,    35,    36,     0,
       0,    65,     0,     0,     0,    66,    67,    68,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    69,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    37,     0,  1089,    71,    38,  -245,     0,     0,     0,
      39,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    73,    74,    75,  1090,    77,    78,    79,     0,
       0,     0,  1091,  1092,  1093,     0,    80,    81,    82,     0,
      83,    84,    85,    86,    87,    88,     0,     0,     0,     0,
       0,     0,     0,    89,     0,     0,     0,    93,    94,    95,
      96,    97,    98,    99,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   208,   100,     7,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   101,     0,     0,     0,     0,   102,     0,     0,     0,
       0,     0,  1249,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    25,    26,
      27,    28,    29,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    30,    31,
      32,     7,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    33,     0,     0,    35,    36,
       0,     0,     0,     0,     0,     8,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      23,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      25,    26,    27,    28,    29,     0,     0,     0,     0,     0,
       0,     0,    37,     0,     0,     0,    38,     0,     0,     0,
      30,    31,    32,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    33,    34,     0,
      35,    36,     7,     0,     0,   203,   273,     0,     0,     0,
     274,   275,   276,     0,     0,   277,   278,   279,   280,   281,
     282,   283,   284,   285,   286,     0,     8,     9,    10,    11,
      12,    13,    14,    15,    16,    17,    18,    19,    20,    21,
      22,    23,   490,     0,    37,     0,     0,     0,    38,  1254,
     491,    25,    26,    27,    28,    29,     0,   288,   289,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    30,    31,    32,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    33,     0,
     290,    35,    36,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   292,     7,     0,   293,     0,
       0,     0,     0,   295,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    37,     0,     0,     0,    38,
       8,     9,    10,    11,    12,    13,    14,    15,    16,    17,
      18,    19,    20,    21,    22,    23,     0,     0,     0,     0,
       0,     0,     0,     0,    24,    25,    26,    27,    28,    29,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    30,    31,    32,     7,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    33,    34,     0,    35,    36,     0,     0,     0,
       0,     0,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    23,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    25,    26,    27,
      28,    29,     0,     0,     0,     0,     0,     0,     0,    37,
       0,     0,     0,    38,     0,     0,     0,    30,    31,    32,
       7,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    33,   181,     0,    35,    36,     0,
       0,     0,     0,     0,     8,     9,    10,    11,    12,    13,
      14,    15,    16,    17,    18,    19,    20,    21,    22,    23,
     238,     0,     0,     0,     0,     0,     0,     0,     0,    25,
      26,    27,    28,    29,     0,     0,     0,     0,     0,     0,
       0,    37,     0,     0,     0,    38,     0,     0,     0,    30,
      31,    32,     7,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    33,     0,     0,    35,
      36,     0,     0,     0,     0,     0,     8,     9,    10,    11,
      12,    13,    14,    15,    16,    17,    18,    19,    20,    21,
      22,    23,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    25,    26,    27,    28,    29,     0,     0,     0,     0,
       0,     0,     0,    37,     0,     0,     0,    38,     0,     0,
       0,    30,    31,    32,     7,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    33,    34,
       0,    35,    36,     0,     0,     0,     0,     0,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    25,    26,    27,    28,    29,     0,     0,
       0,     0,     0,     0,     0,    37,     0,     0,     0,    38,
       0,     0,     0,    30,    31,    32,     7,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      33,   642,     0,    35,    36,     0,     0,     0,     0,     0,
       8,     9,    10,    11,    12,    13,    14,    15,    16,    17,
      18,    19,    20,    21,    22,    23,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    25,    26,    27,    28,    29,
       0,     0,     0,     0,     0,     0,     0,    37,     0,     0,
       0,    38,     0,     0,     0,    30,    31,    32,     7,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    33,     0,     0,    35,    36,     0,     0,     0,
       0,     0,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    23,     0,     0,
      65,     0,     0,     0,    66,    67,    68,     0,     0,     0,
      28,    29,     0,     0,     0,     0,     0,     0,     0,    37,
       0,     0,    69,    38,     0,     0,     0,    30,    31,    32,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  1089,    71,    33,  -248,     0,    35,    36,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    73,    74,    75,     0,    77,    78,    79,     0,     0,
       0,  1091,  1092,  1093,     0,    80,    81,    82,     0,    83,
      84,    85,    86,    87,    88,     0,     0,     0,     0,     0,
       0,    37,    89,     0,     0,    38,    93,    94,    95,    96,
      97,    98,    99,    65,     0,     0,     0,    66,    67,    68,
       0,     0,     0,     0,     0,     0,     0,   100,     0,     0,
       0,     0,     0,     0,     0,    69,     0,     0,     0,     0,
     101,     0,     0,     0,     0,   102,     0,     0,     0,     0,
       0,     0,     0,     0,     0,  1089,    71,     0,  -246,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    73,    74,    75,     0,    77,    78,
      79,     0,     0,   975,  1091,  1092,  1093,     0,    80,    81,
      82,     0,    83,    84,    85,    86,    87,    88,     0,     0,
       0,     0,     0,     0,     0,    89,     0,     0,     0,    93,
      94,    95,    96,    97,    98,    99,   513,   514,   515,   516,
     517,     0,     0,     0,     0,     0,     0,   518,   519,     0,
     100,   520,   521,   522,   523,   524,     0,   525,   526,     0,
       0,     0,     0,   101,     0,     0,     0,     0,   102,     0,
       0,     0,   527,   528,   529,   530,   531,   532,   533,   534,
     535,   536,   537,   538
};

static const yytype_int16 yycheck[] =
{
       1,     2,    31,    32,   162,    32,     5,     1,     2,   248,
       5,   402,   144,   144,    89,   156,   144,   660,   683,   605,
       5,    43,    45,     5,   202,    47,    95,   160,   422,   207,
     689,   562,   471,    34,    38,   624,    43,  1056,    39,   217,
      47,     5,   235,   240,     5,  1022,   633,    48,   272,   873,
       5,     5,     5,     5,     5,   624,   872,   250,   155,  1094,
      73,    62,   351,     4,   633,     6,   244,     5,   429,    48,
       5,     5,  1291,     5,     5,   253,  1221,   686,   367,    57,
     155,     5,    95,    96,     6,     5,     5,    50,  1029,     5,
      46,   677,    48,     5,  1215,    43,     3,     5,  1317,  1432,
      44,     3,     0,    43,    50,    46,     3,    48,     3,  1181,
       6,     7,  1184,     6,  1349,     3,    43,    13,     3,   194,
     195,     0,    45,     3,    51,   122,    51,    90,    43,  1462,
       3,   144,    57,    48,    61,   132,    73,   166,   167,   161,
      46,    43,   120,   144,   341,    46,    90,    48,    46,    51,
     172,   164,   131,    90,   161,   156,   178,  1376,   382,   160,
    1379,   165,   156,    43,    57,    61,    44,   168,   131,   117,
      43,    51,    57,  1408,  1393,   131,    43,    72,    51,    74,
     181,    61,   183,   258,     3,   131,   209,   320,    61,  1130,
      92,    93,   193,   137,   135,    92,    93,    92,    93,   121,
     107,   107,    97,  1348,    92,    93,    51,    92,    93,  1228,
     343,  1332,    92,    93,  1249,     3,  1435,   218,   219,    92,
      93,   161,   145,   146,    43,     3,    44,  1446,    45,   623,
     131,    43,    51,   240,   136,   120,    57,   238,   140,   262,
    1459,   136,  1363,    43,   402,   140,   247,   248,   145,    57,
      50,   136,   140,   647,   248,   140,   136,    43,   160,   137,
     140,     3,    65,   136,    50,   202,   270,   140,   148,   206,
     207,   151,   163,    92,    93,   288,   156,    43,   215,   216,
     217,   378,   941,  1260,   151,   307,   107,   160,   649,   156,
     681,   295,   321,   322,   903,   232,   827,    90,   235,   107,
     307,    43,  1423,   378,    92,    93,     3,   244,    46,    51,
      48,   600,  1433,   250,    92,    93,   253,   136,    43,   320,
     107,   140,     3,    48,   261,   934,  1447,     6,   145,   146,
     148,   131,   269,   151,   341,   364,   365,   359,   156,     3,
      78,   160,   343,   146,   137,   131,   421,  1324,  1172,     3,
      92,    93,   140,   471,  1170,    93,   357,   475,   136,   360,
       3,     1,   140,    45,  1383,   366,  1301,   508,   437,    51,
       6,    25,    90,   374,     0,    90,   377,   381,   400,    43,
     136,    45,   148,   384,    63,   151,   825,    51,     3,    43,
     156,   615,   117,    57,   136,    92,    93,    61,   140,   903,
    1065,   430,    90,    43,   990,   418,   148,   420,    45,   151,
      46,    92,    93,    26,   156,  1350,   429,  1352,   160,   137,
      57,   660,   137,   662,   437,    46,   108,   449,    92,    93,
     934,  1020,     0,  1020,    47,   568,  1023,  1456,    92,    93,
       3,    95,   139,   140,   108,   642,    89,   644,   626,    92,
      93,  1020,  1061,  1062,  1023,   633,   120,    78,   139,    74,
       3,   462,     3,    51,   657,     3,    79,   468,   107,    90,
     471,   108,   136,   474,   475,     4,   140,    92,    93,   483,
       6,   141,   136,   120,   148,    55,   140,   151,     3,     6,
    1021,    43,   156,   136,    43,   496,   160,   140,   137,   138,
      43,    89,    43,    73,    57,    43,  1037,   508,    51,    52,
      53,    54,   906,    51,   508,     4,    57,    26,    61,    48,
      61,   136,    48,   681,   163,   140,   555,   556,    43,    92,
      93,    48,     4,   666,     6,   564,   565,    46,    47,    43,
      92,    93,    95,     3,  1209,  1210,    61,   576,   577,    92,
      93,    92,    93,    76,    92,    93,     1,    61,   138,    48,
     561,   562,  1148,    43,   586,   566,     3,   568,  1007,    43,
      79,    52,    53,    54,   575,   151,    48,    92,    93,   120,
     156,   582,   604,   163,   585,    43,     4,    61,     6,   707,
      48,   114,     4,   136,     6,   136,  1261,   140,   136,   140,
      45,    46,   140,    48,   605,   148,    43,   148,   151,  1445,
     151,    43,     3,   156,    51,   156,    43,   160,   619,   160,
     621,   136,   160,    43,   653,   140,     3,   628,    46,  1465,
      48,     6,    92,    93,   635,   642,   649,   644,    43,    57,
      43,   635,  1285,    43,   138,   160,   645,   138,    51,   648,
     645,   652,    43,    45,    46,    92,    93,   658,    61,   660,
     645,   662,    43,   645,   658,   666,   660,   148,   662,   163,
     151,    48,   163,   696,   148,   808,   677,   151,  1069,   139,
     140,   645,   156,     4,   645,     6,   819,    55,    56,   626,
     645,   645,   645,   645,   645,    43,   633,    43,     3,   136,
      46,    92,    93,   140,     3,    73,   707,   645,    44,    45,
     645,   645,    43,   645,   645,    92,    93,     3,   655,    43,
     657,   645,   107,   160,    43,   645,   645,   728,    43,   645,
       3,   137,     3,   645,    52,    53,    54,   645,    43,    46,
      43,    48,    61,    90,    43,   136,    51,   163,  1407,   140,
      57,    51,    51,    52,    53,    54,    61,   875,    61,   136,
     151,   790,    61,   140,    57,   156,   142,   143,   144,   160,
      44,    46,    43,    48,   907,   933,   141,    43,   911,    57,
      51,    52,    53,    54,   942,    78,   815,    92,    93,    48,
     908,   792,    78,    92,    93,    61,   733,    44,    45,   800,
      78,     6,     7,    78,   805,     6,    92,    93,    13,   831,
     811,    43,    44,   814,    48,   816,    43,    44,   819,    92,
      93,    92,    93,   941,   825,   118,   827,   120,    46,    61,
     148,   136,   107,   151,    61,   140,   148,   136,   156,   151,
     118,   140,   120,    45,   156,   148,  1024,   137,   151,   148,
     136,    90,   151,   156,   140,   160,    43,   156,   857,    43,
      43,   160,   857,   136,    43,   136,    43,   140,    43,   140,
     883,  1004,   857,    43,   875,   857,    45,   148,    61,   108,
     151,    43,    61,   882,   885,   156,    61,   882,    46,   160,
      48,    61,     3,   857,     3,     6,   857,   882,    50,    61,
     882,  1042,   857,   857,   857,   857,   857,   908,    44,  1027,
     911,  1069,   109,   110,  1046,     1,     2,   918,   882,   857,
    1053,   882,   857,   857,   937,   857,   857,   882,   882,   882,
     882,   882,    43,   857,    43,    92,    93,   857,   857,    44,
     941,   857,   965,    61,   882,   857,   883,   882,   882,   857,
     882,   882,    61,    39,    46,    41,    48,    43,   882,    45,
      43,    47,   882,   882,   137,  1034,   882,    55,    56,    55,
     882,    52,    53,    54,   882,     0,    62,    52,    53,    54,
      45,    92,    93,    92,    93,    73,    74,    73,   989,   990,
      75,    76,    77,    44,  1126,  1126,    57,   998,  1126,    14,
      15,  1002,  1429,    89,    90,    86,  1007,    44,    82,    95,
      96,  1438,  1439,  1440,    44,    44,  1029,    91,    92,    93,
    1021,  1034,    52,    53,    54,   136,  1027,   136,  1455,   140,
      57,   140,    46,    45,    48,   121,  1037,   148,    45,   148,
     151,  1042,   151,    43,  1045,   156,  1285,   156,  1042,   160,
    1049,  1050,    52,    53,    54,  1050,    45,  1070,   144,  1086,
    1451,    61,    86,    87,  1049,  1050,    44,  1068,  1050,     3,
     156,  1229,  1067,  1205,   160,   161,    44,  1205,   164,    46,
     166,   167,    51,   169,    44,  1049,  1050,  1024,  1049,  1050,
     176,   177,    52,    53,    54,  1050,  1050,  1050,  1050,  1050,
      46,  1038,  1039,  1040,    44,   121,   642,    44,   644,     3,
     107,    43,  1050,  1126,    44,  1050,  1050,  1130,  1050,  1050,
      52,    53,    54,   209,   210,  1126,  1050,   287,   288,    61,
    1050,  1050,   218,   219,  1050,   221,   222,   223,  1050,    44,
      44,   137,  1050,   108,    45,  1167,    44,  1148,   148,    43,
      46,   151,   238,   137,   240,  1273,   156,    51,    92,    93,
    1189,   247,   248,    51,   250,   251,   252,    61,  1190,   255,
     256,    48,   258,    44,   260,   261,   262,   263,   264,    78,
    1255,    52,    53,    54,   107,    43,    48,    44,     3,    43,
       3,   122,  1205,    47,   210,     1,     2,    44,    92,    93,
    1318,     3,   136,     3,  1205,     3,   140,   293,   115,     3,
       3,  1240,     3,   137,   148,   122,   137,   151,    44,    44,
       3,   307,   156,     6,   240,   132,  1221,    52,    53,    54,
      51,    48,    46,    39,   320,   321,   322,    46,    48,    44,
     326,  1254,   136,    46,   260,    43,   140,   263,    43,   156,
     157,   158,    49,    51,    46,   341,    62,   343,   344,   345,
    1282,    46,    95,    61,   350,    44,   160,    43,    95,    93,
      92,   357,  1273,    44,   360,    44,    80,   363,   364,   365,
      43,  1399,    78,    43,  1285,  1286,  1223,    44,   374,  1407,
      91,  1285,    44,  1451,    92,    93,  1323,  1415,   384,   137,
     137,  1419,  1297,     3,    44,    44,  1301,   161,    44,    92,
      93,    57,    57,   399,    44,    44,  1434,  1318,    62,    51,
      45,   407,    52,    53,    54,  1338,   109,   110,  1329,    44,
     107,   163,   418,    44,   420,    49,  1365,   423,   136,    43,
       3,   131,   140,   429,   430,    96,   108,    46,   434,   107,
     156,   437,    46,  1348,   160,  1350,   210,  1352,   147,  1296,
     148,    45,   160,    48,     3,   451,   452,   453,     3,    44,
    1371,   457,   458,   459,  1375,    44,   462,   463,   464,   465,
      43,   137,   468,    52,    53,    54,   240,    44,   474,    44,
      44,    44,    92,    93,   480,    52,    53,    54,  1399,    44,
    1401,  1402,  1403,    44,    44,    65,  1407,    52,    53,    54,
     496,    57,   218,   219,  1415,    44,    44,    44,  1419,    52,
      53,    54,   508,  1424,    57,    44,    46,  1428,  1429,    92,
      93,  1444,   238,  1434,    44,    46,   136,  1438,  1439,  1440,
     140,   247,   248,    44,    52,    53,    54,    46,   148,    82,
      46,   151,    78,   307,  1455,    78,   156,    48,    91,    92,
      93,    78,    95,    78,   480,    78,    49,   321,   322,   146,
      44,   557,   326,   136,   218,   219,    44,   140,    49,   565,
      46,    46,   568,    91,   108,   571,    44,    49,   151,   575,
     576,   577,   578,   156,   238,   107,   582,   160,    44,   585,
      78,    46,    78,   247,    46,    78,     3,    46,    78,   595,
      46,    46,    45,   599,   320,   148,    57,    57,   151,   605,
     606,    43,   608,    57,    45,     3,     4,   613,     6,    46,
      52,    53,    54,   619,    43,   621,    51,   343,    49,    61,
     148,    46,   628,   151,   108,    44,    43,    45,    49,   635,
     636,   357,   568,    43,   360,    43,   642,    44,   644,    51,
      46,    46,    46,   649,    44,    43,   652,   653,    46,    43,
      48,    44,   658,    44,   660,    44,   662,    44,   384,   665,
     666,   667,   668,   669,   670,    44,    46,     3,   674,   675,
      48,   677,  1338,   679,   680,    92,    93,   451,   452,   453,
     686,  1049,  1049,  1049,  1431,   662,   258,  1049,  1116,  1049,
     696,    39,  1042,   357,    92,    93,   360,   145,   508,   827,
     636,   799,   691,  1126,    53,  1297,   642,    43,   644,   151,
    1296,    26,   500,    43,   156,    51,  1061,    47,  1062,   136,
     384,    57,   706,   140,  1082,    61,  1323,  1242,     3,  1261,
     666,   667,    47,  1407,  1357,    -1,   462,   135,   136,   884,
      -1,    -1,   140,   160,    -1,    -1,    -1,    -1,   474,     3,
     148,    -1,    -1,   151,    -1,    -1,    92,    93,   156,    -1,
      -1,    -1,   160,    -1,    79,    80,    81,    -1,    43,    84,
     496,    86,    87,    88,    -1,    -1,    51,    52,    53,    54,
      -1,    -1,   508,    -1,   120,    -1,    61,    -1,    -1,    43,
      -1,   565,    -1,    -1,   568,    -1,    -1,    51,   462,    -1,
     136,   807,   808,    -1,   140,    -1,    -1,    61,    -1,   815,
     474,    -1,   148,   819,    -1,   151,    -1,    92,    93,    -1,
     156,    -1,    -1,    -1,   160,    -1,    -1,   833,    -1,   835,
     160,   161,   496,   839,    -1,   841,   842,    -1,    92,    93,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   575,
      -1,    -1,    -1,    43,    -1,    -1,   582,    -1,    -1,   585,
       3,   136,    52,    53,    54,   140,    -1,   873,   642,    -1,
     644,    61,   808,   148,    -1,    -1,   151,   883,    -1,   885,
      -1,   156,   136,   819,    -1,   160,   140,    -1,    -1,     3,
      -1,   665,   666,   619,    -1,   621,    -1,   903,    -1,    -1,
      43,   907,   628,    -1,   910,   911,   160,   913,    51,   635,
     240,   575,   918,    -1,    -1,    -1,    -1,    -1,   582,    -1,
     250,   585,    -1,    -1,    -1,    -1,   652,    -1,   934,    43,
       3,   937,   658,    -1,   660,    -1,   662,   873,    52,    53,
      54,     3,    -1,    -1,    -1,    -1,    -1,    61,    -1,    92,
      93,     3,    -1,    -1,    -1,   619,    -1,   621,   148,   965,
      -1,   151,    -1,    -1,   628,    -1,   156,    -1,    -1,    -1,
      43,   907,    -1,    -1,    -1,   911,     3,   307,    92,    93,
      -1,    43,    -1,   989,    -1,    -1,    -1,    -1,   652,    51,
     320,    43,    -1,   136,    -1,    57,    -1,   140,  1004,    61,
      52,    53,    54,     3,    -1,    -1,  1012,  1013,    -1,    61,
      -1,   341,    -1,   343,    -1,    -1,    43,   160,    -1,    92,
      93,     3,   136,  1029,    51,  1031,   140,    -1,  1034,    -1,
      92,    93,    -1,    -1,   148,    -1,  1042,   151,    -1,  1045,
      92,    93,   156,    43,   374,   819,   160,  1053,    -1,    -1,
      -1,    51,    52,    53,    54,  1061,  1062,     3,   120,    -1,
      -1,    43,  1068,   136,  1070,    92,    93,   140,  1004,   399,
      52,    53,    54,    -1,   136,    -1,    -1,    -1,   140,    -1,
    1086,    -1,    -1,     3,   136,    -1,   148,   160,   140,   151,
      -1,    -1,    92,    93,   156,  1031,   148,    43,   160,   151,
      -1,    -1,    -1,    -1,   156,    51,    -1,    -1,   160,   136,
      92,    93,    -1,   140,    -1,    61,    -1,  1053,    -1,     3,
    1126,    -1,     6,    43,  1130,    -1,    -1,   457,     3,    -1,
      -1,    51,    -1,   160,    -1,    -1,   136,   911,   468,    -1,
     140,    61,  1148,    -1,   474,  1151,    92,    93,   148,    -1,
      -1,   151,    -1,     3,   136,    -1,   156,   487,   140,   885,
     160,    -1,    -1,    -1,    -1,  1171,   148,    -1,    43,   151,
      43,    44,    92,    93,   156,    -1,    51,    -1,   160,    52,
      53,    54,    -1,    -1,  1190,  1191,    61,  1193,    61,    -1,
     136,    -1,   918,    43,   140,    -1,    -1,    -1,    -1,  1205,
      -1,    51,   148,    -1,    -1,   151,    -1,    -1,    92,    93,
     156,    61,    -1,    -1,   160,     3,   136,    92,    93,    -1,
     140,   885,    -1,    -1,  1230,   109,   110,    -1,   148,    -1,
    1236,   151,    -1,    -1,    -1,  1171,   156,    -1,   568,    -1,
     160,    -1,    92,    93,    45,    -1,    -1,    -1,  1254,    -1,
      -1,  1257,   136,    71,   918,    43,   140,    -1,    -1,    43,
      44,   136,    -1,    51,   148,   140,    -1,   151,    52,    53,
      54,    -1,   156,    61,    -1,   605,    94,    61,    -1,  1285,
    1286,    99,    -1,   613,    -1,   160,   136,    -1,    -1,    -1,
     140,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   148,    -1,
    1236,   151,    -1,    -1,    92,    93,   156,    -1,    -1,    -1,
     160,    -1,   642,    -1,   644,    -1,  1042,  1323,    -1,  1045,
      -1,  1257,    43,  1329,    -1,    -1,    47,    -1,    -1,    -1,
      -1,    -1,  1338,    -1,     3,    -1,   666,   115,    -1,    -1,
      -1,    -1,  1068,    -1,   122,    -1,    -1,   677,   136,    -1,
     680,  1357,   140,   154,   132,    -1,    -1,    -1,    -1,    -1,
     148,    -1,    -1,   151,  1370,  1371,    -1,    -1,   156,  1375,
       3,    -1,   160,    -1,    43,    -1,   154,   155,   156,   157,
     158,  1045,    -1,  1389,   202,    -1,    -1,   188,   206,   207,
      -1,    -1,    61,    -1,    -1,  1401,  1402,  1403,    -1,   217,
      -1,    -1,   156,    -1,  1068,    -1,    -1,    -1,   209,   163,
      43,    -1,    -1,    46,    -1,    26,  1422,   235,    -1,    43,
      44,    -1,  1428,    92,    93,  1431,   244,   245,    52,    53,
      54,   249,   250,    -1,  1370,   253,    47,    61,  1444,    -1,
     161,    -1,    -1,    -1,    -1,   166,   167,    -1,   266,    -1,
      -1,    -1,    -1,  1389,    -1,   176,   177,    -1,    -1,    92,
      93,   262,    -1,    -1,    -1,    -1,    -1,   136,    79,    80,
      81,   140,    -1,    84,    -1,    86,    87,    88,   808,   148,
      -1,   811,   151,    94,    -1,     1,  1422,   156,    -1,   819,
      -1,   160,    -1,    -1,    -1,  1431,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   136,    -1,    -1,    -1,   140,    -1,   839,
     121,    -1,    -1,    -1,    -1,   148,    -1,    -1,   151,   240,
      -1,    -1,    -1,   156,   115,    -1,    -1,   160,   139,    45,
      46,   122,    48,   287,    -1,    -1,     3,    -1,    -1,   130,
     294,   132,   296,   297,   298,   299,   300,   301,    -1,    -1,
      -1,    -1,    -1,   354,    -1,    -1,    -1,    -1,    -1,  1285,
    1286,   152,   153,   154,   155,   156,   157,   158,    -1,    -1,
      -1,    -1,    -1,    -1,   375,   376,    43,   907,   379,    46,
      -1,   911,    -1,    -1,    -1,    -1,   307,    -1,    -1,    52,
      53,    54,    -1,    -1,    -1,   111,   112,   113,   114,   115,
     321,   322,    -1,  1329,   358,   326,   122,   123,   362,    -1,
     126,   127,   128,   129,   130,    -1,   132,   133,    -1,    82,
     341,    -1,  1286,    -1,    -1,    92,    93,    -1,    91,    92,
      93,   147,   148,   149,   150,   151,   152,   153,   154,   155,
     156,   157,   158,   364,   365,  1371,    -1,    43,    -1,  1375,
      -1,    -1,     3,   374,    -1,    -1,    52,    53,    54,   989,
     990,    57,    -1,   993,    -1,  1329,    -1,    -1,    -1,   136,
      -1,    -1,    -1,   140,  1004,  1401,  1402,  1403,    -1,    -1,
      -1,   148,    -1,    -1,   151,   148,    82,    -1,   151,   156,
      -1,    -1,    43,   160,    -1,    91,    92,    93,    -1,    95,
      -1,    -1,  1428,    -1,    -1,    -1,    -1,  1371,   115,   430,
      -1,  1375,    -1,   434,    -1,   122,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  1053,    -1,   132,    -1,    -1,   482,    -1,
      -1,    -1,    -1,    -1,    -1,   131,  1066,  1401,  1402,  1403,
      -1,    92,    93,    -1,    -1,   152,   153,   154,   155,   156,
     157,   158,   148,    -1,   508,   151,    -1,    -1,    -1,   513,
     514,   515,   516,   517,  1428,   519,   520,   521,   522,   523,
     524,   525,   526,   527,   528,   529,   530,   531,   532,   533,
     534,   535,   536,   537,   538,   136,    -1,    -1,    -1,   140,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   148,    -1,    -1,
     151,    -1,   603,    -1,   622,   156,   624,     3,   626,   160,
      -1,    -1,   613,   614,   632,   633,    -1,    -1,  1148,    -1,
      -1,  1151,    -1,  1153,    -1,    -1,    -1,    -1,    -1,   583,
      -1,    -1,    -1,    -1,   555,   556,   557,    -1,    -1,   657,
      -1,   659,    -1,   564,   565,    -1,    -1,    43,    -1,   667,
     571,   572,    43,    44,    -1,   576,   577,   578,    -1,    -1,
      -1,    52,    53,    54,   166,   167,    -1,    -1,    -1,    -1,
      61,    43,    44,    -1,   176,   177,     3,    43,    44,   680,
      52,    53,    54,    -1,   605,    -1,    52,    53,    54,    61,
     691,    -1,   613,    -1,    -1,    61,    92,    93,    -1,     3,
      27,    28,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    40,    41,    42,    -1,    -1,    -1,    -1,
      -1,   642,    -1,   644,    -1,    52,    53,    54,    55,    56,
      -1,    -1,   653,    -1,    -1,    -1,    -1,    -1,    -1,    43,
     136,    -1,    -1,    -1,   140,    72,    73,    74,    -1,   251,
     252,     3,   148,    -1,   256,   151,    -1,    -1,    -1,    -1,
     156,    -1,    89,    90,   160,    92,    93,    -1,   722,   723,
     724,   725,   726,   727,   728,    -1,   730,    -1,   732,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    92,    93,
      -1,    43,    -1,    -1,   795,    -1,  1326,    -1,    -1,  1329,
      -1,   802,    -1,     3,    -1,    -1,     6,   808,    -1,   136,
      -1,    -1,    -1,   140,   141,    -1,    16,    17,    18,    19,
      20,    21,    22,    23,    24,    25,    -1,    -1,    -1,    -1,
      -1,    -1,   136,   160,    -1,    -1,   140,    -1,   839,    -1,
      92,    93,   344,    -1,   148,    -1,    -1,   151,   350,    -1,
      -1,    -1,   156,    -1,    -1,   873,   160,    -1,    -1,    -1,
      -1,   363,   364,   365,    -1,    -1,   884,    -1,    -1,   790,
      -1,    -1,   374,    52,    53,    54,    -1,    -1,    -1,    -1,
      -1,    -1,   803,    -1,   136,    -1,   807,    -1,   140,    -1,
     811,    -1,    92,    93,   815,    -1,   148,    -1,    -1,   151,
      -1,    -1,    -1,    82,   156,    -1,   907,     6,   160,   109,
     110,    -1,    91,    92,    93,    -1,    95,    16,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    -1,   430,    27,
      28,    29,    30,    31,    32,    33,    34,    -1,    36,    -1,
      38,    39,    40,    41,    42,   147,   148,   149,   150,   151,
     152,   153,   154,   155,   156,    -1,   458,   459,    -1,    -1,
      -1,   463,   464,   465,   965,   919,   468,    -1,    -1,   148,
      -1,    -1,   151,    -1,    -1,   976,    -1,    -1,    -1,    -1,
     981,    -1,    -1,   984,    -1,    -1,    -1,    -1,    -1,   943,
      -1,    -1,   993,    -1,    -1,    -1,   997,    -1,    -1,  1000,
      -1,    -1,  1020,  1004,    -1,  1023,  1024,    -1,    -1,   963,
     964,    -1,   966,    -1,    -1,    -1,   111,   112,   113,   114,
     115,   975,    -1,    -1,   978,    -1,    -1,   122,    -1,    -1,
      -1,   126,   127,   128,   129,   130,    -1,   132,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,  1053,   148,   149,   150,   151,   152,   153,   154,
     155,   156,   157,   158,    -1,    -1,    -1,    -1,    -1,   990,
      -1,    -1,   993,    -1,   576,   577,   578,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,  1042,    -1,
      -1,    -1,    -1,   595,    -1,    -1,    -1,   599,    -1,    -1,
      -1,    -1,    -1,   605,   606,    -1,   608,    -1,    -1,    -1,
      -1,   613,    44,    45,    -1,    -1,    -1,    -1,   111,   112,
      -1,    -1,   115,    -1,    -1,    -1,    -1,    -1,    -1,   122,
      -1,    -1,    -1,   126,   127,   128,   129,   130,    -1,   132,
      -1,    -1,    -1,    -1,    -1,  1066,    -1,    -1,    -1,    -1,
    1151,   653,  1153,    -1,  1172,  1156,    -1,    -1,  1159,   152,
     153,   154,   155,   156,   157,   158,   668,   669,   670,    -1,
      -1,    -1,   674,   675,  1192,   677,   108,   679,   680,   111,
     112,   113,   114,   115,    -1,  1139,  1140,    -1,    -1,    -1,
     122,   123,    -1,    -1,   126,   127,   128,   129,   130,    -1,
     132,   133,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   147,   148,   149,   150,   151,
     152,   153,   154,   155,   156,   157,   158,  1148,    -1,    -1,
      -1,    -1,    -1,     1,    -1,     3,    -1,    -1,     6,     7,
      -1,    -1,    -1,    11,    12,    13,    -1,    -1,    16,    17,
      18,    19,    20,    21,    22,    23,    24,    25,    -1,    27,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    41,    42,    43,    -1,    -1,    -1,  1233,
    1234,  1235,    -1,    -1,    52,    53,    54,    55,    56,    -1,
      58,    59,    -1,    61,    -1,    -1,    -1,    -1,    -1,  1220,
      -1,    -1,    -1,    -1,    72,    73,    74,    -1,    -1,    -1,
      -1,    -1,    -1,   815,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    89,    -1,    91,    92,    93,    -1,    95,    -1,    -1,
      -1,   833,    -1,   835,    -1,    -1,    -1,   839,    -1,   841,
     842,   109,   110,    -1,    -1,    -1,    -1,    -1,   116,    -1,
      -1,   119,    -1,    -1,   122,    -1,   124,    -1,    -1,    -1,
     111,   112,   113,   114,   115,    -1,    -1,    -1,   136,    -1,
      -1,   122,   140,    -1,  1328,   126,   127,   128,   129,   130,
      -1,   132,    -1,   151,    -1,    -1,   154,   155,   156,    -1,
      -1,    -1,   160,   161,    -1,    -1,   147,   148,   149,   150,
     151,   152,   153,   154,   155,   156,   157,   158,   910,    -1,
      -1,   913,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,     1,    -1,     3,    -1,    -1,     6,
       7,    -1,    -1,  1387,    11,    12,    13,    -1,    -1,    16,
      17,    18,    19,    20,    21,    22,    23,    24,    25,    -1,
      27,    28,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    40,    41,    42,    43,    -1,    -1,    -1,
      -1,    48,    -1,    -1,    -1,    52,    53,    54,    55,    56,
      -1,    58,    59,    -1,    -1,    -1,    -1,   989,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    72,    73,    74,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
    1012,  1013,    89,    -1,    91,    92,    93,    -1,    95,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   109,   110,    -1,    -1,    -1,    -1,    -1,   116,
      -1,    -1,   119,    -1,    -1,   122,    -1,   124,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   136,
      -1,    -1,    -1,   140,    -1,    -1,    -1,    -1,    -1,    -1,
       1,    -1,     3,    -1,   151,     6,     7,   154,   155,   156,
      11,    12,    13,   160,   161,    16,    17,    18,    19,    20,
      21,    22,    23,    24,    25,    -1,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      41,    42,    43,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    52,    53,    54,    55,    56,    -1,    58,    59,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   111,   112,    -1,   114,
     115,    72,    73,    74,    -1,    -1,  1148,   122,    -1,  1151,
      -1,   126,   127,   128,   129,   130,    -1,   132,    89,    -1,
      91,    92,    93,    -1,    95,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   149,   150,   151,   152,   153,   154,
     155,   156,   157,   158,    -1,   116,    -1,    -1,   119,    -1,
      -1,   122,    -1,   124,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   136,    -1,    -1,    -1,   140,
      -1,    -1,    44,    -1,    -1,    -1,     1,    -1,     3,    -1,
     151,     6,     7,   154,   155,   156,    11,    12,    13,   160,
     161,    16,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    -1,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    52,    53,    54,
      55,    56,    -1,    58,    59,    -1,    -1,    -1,    -1,   111,
     112,   113,   114,   115,    -1,    -1,    -1,    72,    73,    74,
     122,   123,    -1,    -1,   126,   127,   128,   129,   130,    -1,
     132,   133,    -1,    -1,    89,    -1,    91,    92,    93,    -1,
      95,    -1,    -1,    -1,    -1,   147,   148,   149,   150,   151,
     152,   153,   154,   155,   156,   157,   158,    -1,    -1,    -1,
      -1,   116,    -1,    -1,   119,    -1,    -1,   122,    -1,   124,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   136,    -1,    -1,     1,   140,     3,     4,    -1,    -1,
      -1,     8,     9,    10,    -1,    -1,   151,    -1,    -1,   154,
     155,   156,    -1,    -1,    -1,   160,   161,    -1,    -1,    26,
      27,    28,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    40,    41,    42,    -1,    -1,    -1,    46,
      47,    -1,    49,    -1,    -1,    52,    53,    54,    55,    56,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    65,    66,
      67,    68,    69,    70,    71,    72,    73,    74,    75,    76,
      77,    -1,    79,    80,    81,    -1,    83,    84,    85,    86,
      87,    88,    89,    90,    -1,    92,    93,    -1,    -1,    96,
      -1,    -1,    -1,   100,   101,   102,   103,   104,   105,   106,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   121,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   134,    -1,   136,
      -1,    -1,   139,   140,   141,    44,    -1,    -1,   145,    -1,
      -1,     3,    -1,    -1,     6,     7,    -1,    -1,    -1,    11,
      12,    13,    -1,   160,    16,    17,    18,    19,    20,    21,
      22,    23,    24,    25,    -1,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    41,
      42,    43,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    51,
      52,    53,    54,    55,    56,    -1,    58,    59,    -1,    -1,
      -1,    -1,   111,   112,   113,   114,   115,    -1,    -1,    -1,
      72,    73,    74,   122,   123,    -1,    -1,   126,   127,   128,
     129,   130,    -1,   132,   133,    -1,    -1,    89,    90,    91,
      92,    93,    -1,    95,    -1,    -1,    -1,    -1,   147,   148,
     149,   150,   151,   152,   153,   154,   155,   156,   157,   158,
      -1,    -1,    -1,    -1,   116,    -1,    -1,   119,    -1,    -1,
     122,    -1,   124,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   136,    -1,    -1,    -1,   140,    -1,
      -1,    -1,    -1,   145,    -1,    -1,    -1,     3,    -1,   151,
       6,     7,   154,   155,   156,    11,    12,    13,   160,   161,
      16,    17,    18,    19,    20,    21,    22,    23,    24,    25,
      -1,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    42,    43,    -1,    -1,
      -1,    -1,    48,    -1,    -1,    -1,    52,    53,    54,    55,
      56,    -1,    58,    59,   111,   112,    -1,   114,   115,    -1,
      -1,    -1,    -1,    -1,    -1,   122,    72,    73,    74,   126,
     127,   128,   129,   130,    -1,   132,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    89,    -1,    91,    92,    93,    -1,    95,
      -1,    -1,    -1,   150,   151,   152,   153,   154,   155,   156,
     157,   158,    -1,   109,   110,    -1,    -1,    -1,    -1,    -1,
     116,    -1,    -1,   119,    -1,    -1,   122,    -1,   124,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     136,    -1,    -1,    -1,   140,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,     3,    -1,   151,     6,     7,   154,   155,
     156,    11,    12,    13,   160,   161,    16,    17,    18,    19,
      20,    21,    22,    23,    24,    25,    -1,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    41,    42,    43,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    52,    53,    54,    55,    56,    -1,    58,    59,
     111,   112,    -1,   114,   115,    -1,    -1,    -1,    -1,    -1,
      -1,   122,    72,    73,    74,   126,   127,   128,   129,   130,
      -1,   132,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    89,
      -1,    91,    92,    93,    -1,    95,    -1,    -1,    -1,    -1,
     151,   152,   153,   154,   155,   156,   157,   158,    -1,   109,
     110,    -1,    -1,    -1,    -1,    -1,   116,    -1,    -1,   119,
      -1,    -1,   122,    -1,   124,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   136,    -1,    -1,    -1,
     140,    -1,    -1,    44,    -1,    -1,    -1,    -1,    -1,     3,
      -1,   151,     6,     7,   154,   155,   156,    11,    12,    13,
     160,   161,    16,    17,    18,    19,    20,    21,    22,    23,
      24,    25,    -1,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    43,
      44,    -1,    -1,    -1,    -1,    -1,    -1,    51,    52,    53,
      54,    55,    56,    -1,    58,    59,    -1,    -1,    -1,    -1,
     111,   112,   113,   114,   115,    -1,    -1,    -1,    72,    73,
      74,   122,   123,    -1,    -1,   126,   127,   128,   129,   130,
      -1,   132,   133,    -1,    -1,    89,    -1,    91,    92,    93,
      -1,    95,    -1,    -1,    -1,    -1,   147,   148,   149,   150,
     151,   152,   153,   154,   155,   156,   157,   158,    -1,    -1,
      -1,    -1,   116,    -1,    -1,   119,    -1,    -1,   122,    -1,
     124,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   136,    -1,    -1,    -1,   140,    -1,    -1,    44,
      -1,    -1,    -1,    -1,    -1,     3,    -1,   151,     6,     7,
     154,   155,   156,    11,    12,    13,   160,   161,    16,    17,
      18,    19,    20,    21,    22,    23,    24,    25,    -1,    27,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    41,    42,    43,    44,    -1,    -1,    -1,
      -1,    -1,    -1,    51,    52,    53,    54,    55,    56,    -1,
      58,    59,    -1,    -1,    -1,    -1,   111,   112,   113,   114,
     115,    -1,    -1,    -1,    72,    73,    74,   122,   123,    -1,
      -1,   126,   127,   128,   129,   130,    -1,   132,   133,    -1,
      -1,    89,    -1,    91,    92,    93,    -1,    95,    -1,    -1,
      -1,    -1,   147,   148,   149,   150,   151,   152,   153,   154,
     155,   156,   157,   158,    -1,    -1,    -1,    -1,   116,    -1,
      -1,   119,    -1,    -1,   122,    -1,   124,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   136,    -1,
      -1,    -1,   140,    -1,    -1,    44,    -1,    -1,    -1,    -1,
      -1,     3,    -1,   151,     6,     7,   154,   155,   156,    11,
      12,    13,   160,   161,    16,    17,    18,    19,    20,    21,
      22,    23,    24,    25,    -1,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    41,
      42,    43,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      52,    53,    54,    55,    56,    -1,    58,    59,    -1,    -1,
      62,    -1,   111,   112,   113,   114,   115,    -1,    -1,    -1,
      72,    73,    74,   122,   123,    -1,    -1,   126,   127,   128,
     129,   130,    -1,   132,   133,    -1,    -1,    89,    -1,    91,
      92,    93,    -1,    95,    -1,    -1,    -1,    -1,   147,   148,
     149,   150,   151,   152,   153,   154,   155,   156,   157,   158,
      -1,    -1,    -1,    -1,   116,    -1,    -1,   119,    -1,    -1,
     122,    -1,   124,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   136,    -1,    -1,    -1,   140,    -1,
      -1,    44,    -1,    -1,    -1,    -1,    -1,     3,    -1,   151,
       6,     7,   154,   155,   156,    11,    12,    13,   160,   161,
      16,    17,    18,    19,    20,    21,    22,    23,    24,    25,
      -1,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    42,    43,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    51,    52,    53,    54,    55,
      56,    -1,    58,    59,    -1,    -1,    -1,    -1,   111,   112,
     113,   114,   115,    -1,    -1,    -1,    72,    73,    74,   122,
     123,    -1,    -1,   126,   127,   128,   129,   130,    -1,   132,
     133,    -1,    -1,    89,    -1,    91,    92,    93,    -1,    95,
      -1,    -1,    -1,    -1,   147,   148,   149,   150,   151,   152,
     153,   154,   155,   156,   157,   158,    -1,    -1,    -1,    -1,
     116,    -1,    -1,   119,    -1,    -1,   122,    -1,   124,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     136,    -1,    -1,    -1,   140,    -1,    -1,    44,    -1,    -1,
      -1,    -1,    -1,     3,    -1,   151,     6,     7,   154,   155,
     156,    11,    12,    13,   160,   161,    16,    17,    18,    19,
      20,    21,    22,    23,    24,    25,    -1,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    41,    42,    43,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    52,    53,    54,    55,    56,    -1,    58,    59,
      -1,    -1,    62,    -1,   111,   112,   113,   114,   115,    -1,
      -1,    -1,    72,    73,    74,   122,   123,    -1,    -1,   126,
     127,   128,   129,   130,    -1,   132,   133,    -1,    -1,    89,
      -1,    91,    92,    93,    -1,    95,    -1,    -1,    -1,    -1,
     147,   148,   149,   150,   151,   152,   153,   154,   155,   156,
     157,   158,    -1,    -1,    -1,    -1,   116,    -1,    -1,   119,
      -1,    -1,   122,    -1,   124,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   136,    -1,    -1,    -1,
     140,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     3,
      -1,   151,     6,     7,   154,   155,   156,    11,    12,    13,
     160,   161,    16,    17,    18,    19,    20,    21,    22,    23,
      24,    25,    -1,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    43,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    52,    53,
      54,    55,    56,    -1,    58,    59,    -1,    -1,    62,    -1,
     111,   112,   113,   114,   115,    -1,    -1,    -1,    72,    73,
      74,   122,   123,    -1,    -1,   126,   127,   128,   129,   130,
      -1,   132,   133,    -1,    -1,    89,    -1,    91,    92,    93,
      -1,    95,    -1,    -1,    -1,    -1,   147,   148,   149,   150,
     151,   152,   153,   154,   155,   156,   157,   158,    -1,    -1,
      -1,    -1,   116,    -1,    -1,   119,    -1,    -1,   122,    -1,
     124,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   136,    -1,    -1,    -1,   140,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,     3,    -1,   151,     6,     7,
     154,   155,   156,    11,    12,    13,   160,   161,    16,    17,
      18,    19,    20,    21,    22,    23,    24,    25,    -1,    27,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    41,    42,    43,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    51,    52,    53,    54,    55,    56,    -1,
      58,    59,   111,   112,    -1,    -1,   115,    -1,    -1,    -1,
      -1,    -1,    -1,   122,    72,    73,    74,   126,   127,    -1,
      -1,   130,    -1,   132,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    89,    -1,    91,    92,    93,    -1,    95,    -1,    -1,
      -1,    -1,    -1,   152,   153,   154,   155,   156,   157,   158,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   116,    -1,
      -1,   119,    -1,    -1,   122,    -1,   124,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   136,    -1,
      -1,    -1,   140,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,     3,    -1,   151,     6,     7,   154,   155,   156,    11,
      12,    13,   160,   161,    16,    17,    18,    19,    20,    21,
      22,    23,    24,    25,    -1,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    41,
      42,    43,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    51,
      52,    53,    54,    55,    56,    -1,    58,    59,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      72,    73,    74,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    89,    -1,    91,
      92,    93,    -1,    95,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   116,    -1,    -1,   119,    -1,    -1,
     122,    -1,   124,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   136,    -1,    -1,    -1,   140,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,     3,    -1,   151,
       6,     7,   154,   155,   156,    11,    12,    13,   160,   161,
      16,    17,    18,    19,    20,    21,    22,    23,    24,    25,
      -1,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    42,    43,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    51,    52,    53,    54,    55,
      56,    -1,    58,    59,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    72,    73,    74,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    89,    -1,    91,    92,    93,    -1,    95,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     116,    -1,    -1,   119,    -1,    -1,   122,    -1,   124,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     136,    -1,    -1,    -1,   140,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,     3,    -1,   151,     6,     7,   154,   155,
     156,    11,    12,    13,   160,   161,    16,    17,    18,    19,
      20,    21,    22,    23,    24,    25,    -1,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    41,    42,    43,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    51,    52,    53,    54,    55,    56,    -1,    58,    59,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    72,    73,    74,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    89,
      -1,    91,    92,    93,    -1,    95,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   116,    -1,    -1,   119,
      -1,    -1,   122,    -1,   124,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   136,    -1,    -1,    -1,
     140,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     3,
      -1,   151,     6,     7,   154,   155,   156,    11,    12,    13,
     160,   161,    16,    17,    18,    19,    20,    21,    22,    23,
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
      -1,    -1,   136,    -1,    -1,    -1,   140,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,     3,    -1,   151,     6,     7,
     154,   155,   156,    11,    12,    13,   160,   161,    16,    17,
      18,    19,    20,    21,    22,    23,    24,    25,    -1,    27,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    41,    42,    43,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    51,    52,    53,    54,    55,    56,    -1,
      58,    59,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    72,    73,    74,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    89,    -1,    91,    92,    93,    -1,    95,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   116,    -1,
      -1,   119,    -1,    -1,   122,    -1,   124,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   136,    -1,
      -1,    -1,   140,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,     3,    -1,   151,     6,     7,   154,   155,   156,    11,
      12,    13,   160,   161,    16,    17,    18,    19,    20,    21,
      22,    23,    24,    25,    -1,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    41,
      42,    43,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    51,
      52,    53,    54,    55,    56,    -1,    58,    59,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      72,    73,    74,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    89,    -1,    91,
      92,    93,    -1,    95,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   116,    -1,    -1,   119,    -1,    -1,
     122,    -1,   124,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   136,    -1,    -1,    -1,   140,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,     3,    -1,   151,
       6,     7,   154,   155,   156,    11,    12,    13,   160,   161,
      16,    17,    18,    19,    20,    21,    22,    23,    24,    25,
      -1,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    42,    43,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    51,    52,    53,    54,    55,
      56,    -1,    58,    59,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    72,    73,    74,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    89,    -1,    91,    92,    93,    -1,    95,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     116,    -1,    -1,   119,    -1,    -1,   122,    -1,   124,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     136,    -1,    -1,    -1,   140,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,     3,    -1,   151,     6,     7,   154,   155,
     156,    11,    12,    13,   160,   161,    16,    17,    18,    19,
      20,    21,    22,    23,    24,    25,    -1,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    41,    42,    43,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    51,    52,    53,    54,    55,    56,    -1,    58,    59,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    72,    73,    74,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    89,
      -1,    91,    92,    93,    -1,    95,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   116,    -1,    -1,   119,
      -1,    -1,   122,    -1,   124,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   136,    -1,    -1,    -1,
     140,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     3,
      -1,   151,     6,     7,   154,   155,   156,    11,    12,    13,
     160,   161,    16,    17,    18,    19,    20,    21,    22,    23,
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
      -1,    -1,   136,    -1,    -1,    -1,   140,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,     3,    -1,   151,     6,     7,
     154,   155,   156,    11,    12,    13,   160,   161,    16,    17,
      18,    19,    20,    21,    22,    23,    24,    25,    -1,    27,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    41,    42,    43,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    51,    52,    53,    54,    55,    56,    -1,
      58,    59,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    72,    73,    74,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    89,    -1,    91,    92,    93,    -1,    95,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   116,    -1,
      -1,   119,    -1,    -1,   122,    -1,   124,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   136,    -1,
      -1,    -1,   140,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,     3,    -1,   151,     6,     7,   154,   155,   156,    11,
      12,    13,   160,   161,    16,    17,    18,    19,    20,    21,
      22,    23,    24,    25,    -1,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    41,
      42,    43,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    51,
      52,    53,    54,    55,    56,    -1,    58,    59,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      72,    73,    74,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    89,    -1,    91,
      92,    93,    -1,    95,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   116,    -1,    -1,   119,    -1,    -1,
     122,    -1,   124,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   136,    -1,    -1,    -1,   140,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,     3,    -1,   151,
       6,     7,   154,   155,   156,    11,    12,    13,   160,   161,
      16,    17,    18,    19,    20,    21,    22,    23,    24,    25,
      -1,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    42,    43,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    51,    52,    53,    54,    55,
      56,    -1,    58,    59,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    72,    73,    74,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    89,    -1,    91,    92,    93,    -1,    95,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     116,    -1,    -1,   119,    -1,    -1,   122,    -1,   124,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     136,    -1,    -1,    -1,   140,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,     3,    -1,   151,     6,     7,   154,   155,
     156,    11,    12,    13,   160,   161,    16,    17,    18,    19,
      20,    21,    22,    23,    24,    25,    -1,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    41,    42,    43,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    51,    52,    53,    54,    55,    56,    -1,    58,    59,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    72,    73,    74,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    89,
      -1,    91,    92,    93,    -1,    95,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   116,    -1,    -1,   119,
      -1,    -1,   122,    -1,   124,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   136,    -1,    -1,    -1,
     140,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     3,
      -1,   151,     6,     7,   154,   155,   156,    11,    12,    13,
     160,   161,    16,    17,    18,    19,    20,    21,    22,    23,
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
      -1,    -1,   136,    -1,    -1,    -1,   140,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,     3,    -1,   151,     6,     7,
     154,   155,   156,    11,    12,    13,   160,   161,    16,    17,
      18,    19,    20,    21,    22,    23,    24,    25,    -1,    27,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    41,    42,    43,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    51,    52,    53,    54,    55,    56,    -1,
      58,    59,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    72,    73,    74,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    89,    -1,    91,    92,    93,    -1,    95,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   116,    -1,
      -1,   119,    -1,    -1,   122,    -1,   124,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   136,    -1,
      -1,    -1,   140,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,     3,    -1,   151,     6,     7,   154,   155,   156,    11,
      12,    13,   160,   161,    16,    17,    18,    19,    20,    21,
      22,    23,    24,    25,    -1,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    41,
      42,    43,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    51,
      52,    53,    54,    55,    56,    -1,    58,    59,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      72,    73,    74,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    89,    -1,    91,
      92,    93,    -1,    95,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   116,    -1,    -1,   119,    -1,    -1,
     122,    -1,   124,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   136,    -1,    -1,    -1,   140,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,     3,    -1,   151,
       6,     7,   154,   155,   156,    11,    12,    13,   160,   161,
      16,    17,    18,    19,    20,    21,    22,    23,    24,    25,
      -1,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    42,    43,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    51,    52,    53,    54,    55,
      56,    -1,    58,    59,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    72,    73,    74,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    89,    -1,    91,    92,    93,    -1,    95,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     116,    -1,    -1,   119,    -1,    -1,   122,    -1,   124,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     136,    -1,    -1,    -1,   140,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,     3,    -1,   151,     6,     7,   154,   155,
     156,    11,    12,    13,   160,   161,    16,    17,    18,    19,
      20,    21,    22,    23,    24,    25,    -1,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    41,    42,    43,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    52,    53,    54,    55,    56,    -1,    58,    59,
      -1,    -1,    62,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    72,    73,    74,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    89,
      -1,    91,    92,    93,    -1,    95,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   116,    -1,    -1,   119,
      -1,    -1,   122,    -1,   124,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   136,    -1,    -1,    -1,
     140,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     3,
      -1,   151,     6,     7,   154,   155,   156,    11,    12,    13,
     160,   161,    16,    17,    18,    19,    20,    21,    22,    23,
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
      -1,    -1,   136,    -1,    -1,    -1,   140,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,     3,    -1,   151,     6,     7,
     154,   155,   156,    11,    12,    13,   160,   161,    16,    17,
      18,    19,    20,    21,    22,    23,    24,    25,    -1,    27,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    41,    42,    43,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    51,    52,    53,    54,    55,    56,    -1,
      58,    59,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    72,    73,    74,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    89,    -1,    91,    92,    93,    -1,    95,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   116,    -1,
      -1,   119,    -1,    -1,   122,    -1,   124,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   136,    -1,
      -1,    -1,   140,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,     3,    -1,   151,     6,     7,   154,   155,   156,    11,
      12,    13,   160,   161,    16,    17,    18,    19,    20,    21,
      22,    23,    24,    25,    -1,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    41,
      42,    43,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      52,    53,    54,    55,    56,    -1,    58,    59,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      72,    73,    74,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    89,    -1,    91,
      92,    93,    -1,    95,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   116,    -1,    -1,   119,    -1,    -1,
     122,    -1,   124,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   136,    -1,    -1,    -1,   140,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,     3,    -1,   151,
       6,     7,   154,   155,   156,    11,    12,    13,   160,   161,
      16,    17,    18,    19,    20,    21,    22,    23,    24,    25,
      -1,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    42,    43,    -1,    -1,
      -1,    -1,    -1,    -1,    50,    -1,    52,    53,    54,    55,
      56,    -1,    58,    59,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    72,    73,    74,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    89,    -1,    91,    92,    93,    -1,    95,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     116,    -1,    -1,   119,    -1,    -1,   122,    -1,   124,   125,
      -1,    -1,    -1,    -1,    -1,   131,    -1,    -1,    -1,    -1,
     136,    -1,    -1,    -1,   140,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,     3,    -1,    -1,     6,     7,    -1,    -1,
      57,    11,    12,    13,   160,   161,    16,    17,    18,    19,
      20,    21,    22,    23,    24,    25,    -1,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    41,    42,    43,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    51,    52,    53,    54,    55,    56,    -1,    58,    59,
      -1,    -1,    -1,    -1,   111,   112,   113,   114,   115,    -1,
      -1,    -1,    72,    73,    74,   122,   123,    -1,    -1,   126,
     127,   128,   129,   130,    -1,   132,   133,    -1,    -1,    89,
      -1,    91,    92,    93,    -1,    95,    -1,    -1,    -1,    -1,
     147,   148,   149,   150,   151,   152,   153,   154,   155,   156,
     157,   158,    -1,    -1,    -1,    -1,   116,    -1,    -1,   119,
      -1,    -1,   122,    -1,   124,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   136,    -1,     3,    -1,
     140,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      62,    -1,    -1,    -1,   154,   155,    -1,    -1,    -1,    -1,
     160,   161,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    51,    52,    53,    54,
      55,    56,    -1,    -1,    -1,    -1,    61,    -1,    -1,   111,
     112,   113,   114,   115,    -1,    -1,    -1,    72,    73,    74,
     122,   123,    -1,    -1,   126,   127,   128,   129,   130,    -1,
     132,   133,    -1,    -1,    89,    90,    -1,    92,    93,    -1,
      -1,    -1,    -1,    -1,    -1,   147,   148,   149,   150,   151,
     152,   153,   154,   155,   156,   157,   158,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     3,    -1,
      -1,   136,    -1,    -1,    -1,   140,    -1,    -1,    -1,    -1,
     145,    62,    -1,   148,    -1,    -1,   151,    -1,    -1,    -1,
      -1,   156,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    51,    52,    53,    54,
      55,    56,    -1,    -1,    -1,    -1,    61,    -1,    -1,    -1,
     111,   112,   113,   114,   115,    -1,    -1,    72,    73,    74,
      -1,   122,   123,    -1,    -1,   126,   127,   128,   129,   130,
      -1,   132,   133,    -1,    89,    90,    -1,    92,    93,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   147,   148,   149,   150,
     151,   152,   153,   154,   155,   156,   157,   158,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     3,    -1,
      -1,   136,    -1,    -1,    -1,   140,    -1,    -1,    -1,    -1,
     145,    62,    -1,   148,    -1,    -1,   151,    -1,    -1,    -1,
      -1,   156,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    51,    52,    53,    54,
      55,    56,    -1,    -1,    -1,    -1,    61,    -1,    -1,    -1,
     111,   112,   113,   114,   115,    -1,    -1,    72,    73,    74,
      -1,   122,   123,    -1,    -1,   126,   127,   128,   129,   130,
      -1,   132,   133,    -1,    89,    90,    -1,    92,    93,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   147,   148,   149,   150,
     151,   152,   153,   154,   155,   156,   157,   158,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     3,    -1,
      -1,   136,    -1,    -1,    -1,   140,    -1,    -1,    -1,    -1,
     145,    62,    -1,   148,    -1,    -1,   151,    -1,    -1,    -1,
      -1,   156,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    51,    52,    53,    54,
      55,    56,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     111,   112,   113,   114,   115,    -1,    -1,    72,    73,    74,
      -1,   122,   123,    -1,    -1,   126,   127,   128,   129,   130,
      -1,   132,   133,    -1,    89,    90,    -1,    92,    93,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   147,   148,   149,   150,
     151,   152,   153,   154,   155,   156,   157,   158,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     0,
       1,   136,     3,     4,    -1,   140,    -1,     8,     9,    10,
     145,    -1,    -1,   148,    -1,    -1,   151,    -1,    -1,    -1,
      -1,   156,    -1,    -1,    -1,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      41,    42,    -1,    -1,    -1,    46,    47,    -1,    -1,    -1,
      -1,    52,    53,    54,    55,    56,    -1,    -1,    -1,    60,
      -1,    -1,    -1,    -1,    65,    66,    67,    68,    69,    70,
      71,    72,    73,    74,    -1,    -1,    -1,    -1,    79,    80,
      81,    -1,    83,    84,    85,    86,    87,    88,    89,    90,
      -1,    92,    93,    -1,    -1,    96,    97,    98,    99,   100,
     101,   102,   103,   104,   105,   106,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     121,     1,    -1,     3,     4,    -1,    -1,    -1,     8,     9,
      10,    -1,    -1,   134,    -1,   136,    -1,    -1,   139,   140,
      -1,    -1,    -1,    -1,   145,   146,    26,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    41,    42,    -1,    -1,    -1,    46,    47,    -1,    49,
      -1,    -1,    52,    53,    54,    55,    56,    -1,    -1,    -1,
      60,    -1,    -1,    -1,    -1,    65,    66,    67,    68,    69,
      70,    71,    72,    73,    74,    -1,    -1,    -1,    -1,    79,
      80,    81,    -1,    83,    84,    85,    86,    87,    88,    89,
      90,    -1,    92,    93,    -1,    -1,    96,    97,    98,    99,
     100,   101,   102,   103,   104,   105,   106,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   121,     1,    -1,     3,     4,    -1,    -1,    -1,     8,
       9,    10,    -1,    -1,   134,    -1,   136,    -1,    -1,   139,
     140,    -1,    -1,    -1,    -1,   145,   146,    26,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    42,    -1,    -1,    -1,    46,    47,    -1,
      49,    -1,    -1,    52,    53,    54,    55,    56,    -1,    -1,
      -1,    60,    -1,    -1,    -1,    -1,    65,    66,    67,    68,
      69,    70,    71,    72,    73,    74,    -1,    -1,    -1,    -1,
      79,    80,    81,    -1,    83,    84,    85,    86,    87,    88,
      89,    90,    -1,    92,    93,    -1,    -1,    96,    97,    98,
      99,   100,   101,   102,   103,   104,   105,   106,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   121,     1,    -1,     3,     4,    -1,    -1,    -1,
       8,     9,    10,    -1,    -1,   134,    -1,   136,    -1,    -1,
     139,   140,    -1,    -1,    -1,    -1,   145,   146,    26,    27,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    41,    42,    -1,    -1,    -1,    46,    47,
      -1,    49,    -1,    -1,    52,    53,    54,    55,    56,    -1,
      -1,    -1,    60,    -1,    -1,    -1,    -1,    65,    66,    67,
      68,    69,    70,    71,    72,    73,    74,    -1,    -1,    -1,
      -1,    79,    80,    81,    -1,    83,    84,    85,    86,    87,
      88,    89,    90,    -1,    92,    93,    -1,    -1,    96,    97,
      98,    99,   100,   101,   102,   103,   104,   105,   106,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   121,     1,    -1,     3,     4,    -1,    -1,
      -1,     8,     9,    10,    -1,    -1,   134,    -1,   136,    -1,
      -1,   139,   140,    -1,    -1,    -1,    -1,   145,   146,    26,
      27,    28,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    40,    41,    42,    -1,    -1,    -1,    46,
      47,    -1,    -1,    -1,    -1,    52,    53,    54,    55,    56,
      -1,    -1,    -1,    60,    -1,    -1,    -1,    64,    65,    66,
      67,    68,    69,    70,    71,    72,    73,    74,    -1,    -1,
      -1,    -1,    79,    80,    81,    -1,    83,    84,    85,    86,
      87,    88,    89,    90,    -1,    92,    93,    -1,    -1,    96,
      97,    98,    99,   100,   101,   102,   103,   104,   105,   106,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   121,     1,    -1,     3,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   134,    -1,   136,
      -1,    -1,   139,   140,    -1,    -1,    -1,    -1,   145,   146,
      -1,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    42,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    51,    52,    53,    54,    55,
      56,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    72,    73,    74,     1,
      -1,     3,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    89,    90,    -1,    92,    93,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    41,
      42,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    51,
      52,    53,    54,    55,    56,    -1,    -1,    -1,    -1,    -1,
     136,    -1,    -1,    -1,   140,    -1,    -1,    -1,    -1,   145,
      72,    73,    74,    -1,    -1,     3,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    89,    90,    -1,
      92,    93,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    27,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    41,    42,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    51,    52,    53,    54,    55,    56,    -1,
      -1,    -1,    -1,    -1,   136,    -1,    -1,    -1,   140,    -1,
      -1,    -1,    -1,   145,    72,    73,    74,    -1,    -1,    -1,
       3,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    89,    90,    16,    92,    93,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    41,    42,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    51,    52,
      53,    54,    55,    56,    -1,    -1,    -1,    -1,   136,    -1,
      -1,    -1,   140,    -1,    -1,    -1,    -1,   145,   146,    72,
      73,    74,    -1,    -1,     3,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    89,    90,    -1,    92,
      93,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    42,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    51,    52,    53,    54,    55,    56,    -1,    -1,
      -1,    -1,    -1,   136,    -1,    -1,    -1,   140,    -1,    -1,
      -1,    -1,   145,    72,    73,    74,    -1,    -1,     3,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      89,    90,    -1,    92,    93,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    51,    52,    53,    54,
      55,    56,    -1,    -1,    -1,    -1,    -1,   136,    -1,    -1,
     139,   140,    -1,    -1,    -1,    -1,   145,    72,    73,    74,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    89,    90,    -1,    92,    93,    -1,
      -1,     4,    -1,    -1,    -1,     8,     9,    10,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    26,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   136,    -1,    46,    47,   140,    49,    -1,    -1,    -1,
     145,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    65,    66,    67,    68,    69,    70,    71,    -1,
      -1,    -1,    75,    76,    77,    -1,    79,    80,    81,    -1,
      83,    84,    85,    86,    87,    88,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    96,    -1,    -1,    -1,   100,   101,   102,
     103,   104,   105,   106,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,     1,   121,     3,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   134,    -1,    -1,    -1,    -1,   139,    -1,    -1,    -1,
      -1,    -1,   145,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    52,    53,
      54,    55,    56,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    72,    73,
      74,     3,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    89,    -1,    -1,    92,    93,
      -1,    -1,    -1,    -1,    -1,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    41,
      42,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      52,    53,    54,    55,    56,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   136,    -1,    -1,    -1,   140,    -1,    -1,    -1,
      72,    73,    74,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    89,    90,    -1,
      92,    93,     3,    -1,    -1,     6,     7,    -1,    -1,    -1,
      11,    12,    13,    -1,    -1,    16,    17,    18,    19,    20,
      21,    22,    23,    24,    25,    -1,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      41,    42,    43,    -1,   136,    -1,    -1,    -1,   140,   141,
      51,    52,    53,    54,    55,    56,    -1,    58,    59,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    72,    73,    74,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    89,    -1,
      91,    92,    93,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   116,     3,    -1,   119,    -1,
      -1,    -1,    -1,   124,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   136,    -1,    -1,    -1,   140,
      27,    28,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    40,    41,    42,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    51,    52,    53,    54,    55,    56,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    72,    73,    74,     3,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    89,    90,    -1,    92,    93,    -1,    -1,    -1,
      -1,    -1,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    52,    53,    54,
      55,    56,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   136,
      -1,    -1,    -1,   140,    -1,    -1,    -1,    72,    73,    74,
       3,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    89,    90,    -1,    92,    93,    -1,
      -1,    -1,    -1,    -1,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    41,    42,
      43,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    52,
      53,    54,    55,    56,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   136,    -1,    -1,    -1,   140,    -1,    -1,    -1,    72,
      73,    74,     3,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    89,    -1,    -1,    92,
      93,    -1,    -1,    -1,    -1,    -1,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      41,    42,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    52,    53,    54,    55,    56,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   136,    -1,    -1,    -1,   140,    -1,    -1,
      -1,    72,    73,    74,     3,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    89,    90,
      -1,    92,    93,    -1,    -1,    -1,    -1,    -1,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    42,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    52,    53,    54,    55,    56,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   136,    -1,    -1,    -1,   140,
      -1,    -1,    -1,    72,    73,    74,     3,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      89,    90,    -1,    92,    93,    -1,    -1,    -1,    -1,    -1,
      27,    28,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    40,    41,    42,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    52,    53,    54,    55,    56,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   136,    -1,    -1,
      -1,   140,    -1,    -1,    -1,    72,    73,    74,     3,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    89,    -1,    -1,    92,    93,    -1,    -1,    -1,
      -1,    -1,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    -1,    -1,
       4,    -1,    -1,    -1,     8,     9,    10,    -1,    -1,    -1,
      55,    56,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   136,
      -1,    -1,    26,   140,    -1,    -1,    -1,    72,    73,    74,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    46,    47,    89,    49,    -1,    92,    93,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    65,    66,    67,    -1,    69,    70,    71,    -1,    -1,
      -1,    75,    76,    77,    -1,    79,    80,    81,    -1,    83,
      84,    85,    86,    87,    88,    -1,    -1,    -1,    -1,    -1,
      -1,   136,    96,    -1,    -1,   140,   100,   101,   102,   103,
     104,   105,   106,     4,    -1,    -1,    -1,     8,     9,    10,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   121,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    26,    -1,    -1,    -1,    -1,
     134,    -1,    -1,    -1,    -1,   139,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    46,    47,    -1,    49,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    65,    66,    67,    -1,    69,    70,
      71,    -1,    -1,    78,    75,    76,    77,    -1,    79,    80,
      81,    -1,    83,    84,    85,    86,    87,    88,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    96,    -1,    -1,    -1,   100,
     101,   102,   103,   104,   105,   106,   111,   112,   113,   114,
     115,    -1,    -1,    -1,    -1,    -1,    -1,   122,   123,    -1,
     121,   126,   127,   128,   129,   130,    -1,   132,   133,    -1,
      -1,    -1,    -1,   134,    -1,    -1,    -1,    -1,   139,    -1,
      -1,    -1,   147,   148,   149,   150,   151,   152,   153,   154,
     155,   156,   157,   158
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int16 yystos[] =
{
       0,   142,   143,   144,   165,   166,     1,     3,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    42,    51,    52,    53,    54,    55,    56,
      72,    73,    74,    89,    90,    92,    93,   136,   140,   145,
     208,   228,   281,   282,   283,   304,   305,   307,   308,   309,
     310,   314,   315,   316,   359,   360,   376,   379,   381,     1,
     283,     1,    43,     0,     1,     4,     8,     9,    10,    26,
      46,    47,    60,    65,    66,    67,    68,    69,    70,    71,
      79,    80,    81,    83,    84,    85,    86,    87,    88,    96,
      97,    98,    99,   100,   101,   102,   103,   104,   105,   106,
     121,   134,   139,   145,   146,   167,   168,   169,   171,   172,
     173,   174,   177,   178,   180,   181,   182,   183,   184,   185,
     188,   189,   190,   193,   195,   200,   201,   202,   203,   207,
     221,   230,   233,   234,   235,   236,   237,   244,   245,   254,
     255,   258,   269,   270,   276,   277,   278,    55,    73,    51,
     349,   309,   349,    43,   304,   163,   107,   375,   281,   379,
      43,    51,    57,    61,   120,   140,   148,   151,   156,   160,
     287,   289,   291,   293,   294,   295,   296,   297,   299,   379,
       0,    90,   305,   308,   379,    51,   289,    86,   304,   136,
     315,   379,   375,    90,   138,   163,   380,     0,   279,   280,
     283,   141,    43,     6,   121,   385,    43,   388,     1,   304,
     306,   307,   376,   379,   388,    43,   187,    43,    43,    43,
      43,    72,    74,    97,   253,   256,   257,   379,   381,    48,
     376,   379,    43,     4,    48,    43,     4,   385,    43,   199,
     306,   197,   198,   199,    43,    43,   385,    43,   107,   388,
      43,   148,   151,   291,   293,   296,   297,   379,    45,    46,
     208,   228,   304,   306,   360,   379,    47,   278,   311,   139,
     140,   381,   382,     7,    11,    12,    13,    16,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    43,    58,    59,
      91,    95,   116,   119,   122,   124,   151,   154,   155,   156,
     160,   161,   283,   284,   285,   286,   306,   307,   330,   332,
     338,   341,   342,   343,   344,   345,   347,   379,   385,   386,
      43,   148,   151,   279,   294,   295,   296,   379,   289,    48,
     109,   110,   317,   318,   319,   320,   330,   344,   379,    62,
     330,   306,     3,    43,    51,   160,   292,   295,   349,   379,
      51,   292,   295,   349,   304,   379,   287,    43,    61,   288,
      43,    51,    61,    51,   148,   151,   156,   292,   295,   349,
     379,   292,   295,   287,   137,   304,   304,    90,   163,   304,
     381,   140,   382,    44,    45,   145,   146,   318,   376,   377,
     385,     6,    48,   377,   389,   390,   377,     0,    46,    43,
     291,   293,    57,    55,    56,    73,   361,   362,   376,   376,
     377,    16,   194,   279,   279,   379,   379,   379,   141,    51,
      57,   163,   260,    57,    48,   376,   196,   389,   279,    48,
     151,   290,   291,   293,   296,   299,    46,    45,   377,   378,
     175,   176,   385,   279,   139,   250,   251,   252,   283,   359,
     385,   148,   151,   296,   376,   379,   389,    43,    51,    51,
     292,   377,    43,    51,   148,   151,   292,   379,   137,   253,
     379,   291,   321,   376,    43,   291,    78,   350,   351,   379,
      90,   385,   312,   376,   375,   380,    51,   330,   343,   346,
      43,    51,   306,   343,    43,    43,    43,   339,   379,   330,
     375,   330,   330,   330,   330,   330,   330,   108,    45,    43,
      48,   117,   331,   111,   112,   113,   114,   115,   122,   123,
     126,   127,   128,   129,   130,   132,   133,   147,   148,   149,
     150,   151,   152,   153,   154,   155,   156,   157,   158,    43,
      50,   131,    43,    50,   131,    50,    51,    50,   131,     7,
      13,    61,     6,     7,    13,   148,   151,   296,   379,   293,
     379,   293,    44,    44,   148,   151,   293,   379,   137,    61,
      62,   296,   297,   299,   379,    43,   148,   151,   296,   379,
     292,   379,    43,    61,   292,    43,   288,   279,    62,   330,
     287,   279,    62,   330,   292,    51,   292,   295,   349,    51,
     292,   295,   349,   304,   288,   137,    51,   148,   151,   292,
     295,   296,   298,   304,   304,   382,   375,   380,     0,   146,
     279,    45,    44,   204,    57,    44,    45,   287,    43,   317,
     379,    44,    57,    45,   192,    45,    44,    44,    46,    51,
      46,   306,    90,   206,   306,   166,   379,   259,    44,    44,
      44,   197,    43,   151,   199,    44,    44,    45,    48,    44,
     107,   108,    45,   287,    63,   151,   137,    44,   148,   151,
     296,   379,    46,   279,    51,    51,   292,   137,   148,   151,
     304,    57,    82,    91,    92,    93,    95,   148,   151,   302,
     303,   304,   364,   368,   369,   370,    78,   229,   279,   379,
     369,   370,   352,    48,    46,    93,   367,   291,     1,   313,
     330,   375,   147,   148,   149,   150,   151,   152,   153,   154,
     155,   156,   348,    44,    45,   108,   148,   151,   156,   296,
     107,    44,    45,    43,   279,    48,   340,    44,   331,   286,
      51,   330,    51,   330,   330,   330,   330,   330,    51,   330,
      51,   330,    51,   330,    51,   330,   330,   330,   330,    51,
     330,    51,   330,    51,   330,    51,   330,    51,   330,    51,
     330,    51,   330,    51,   330,    51,   330,    51,   330,    51,
     330,    51,   330,     3,     3,     3,     3,     3,     3,     3,
     151,   379,   137,    44,    44,   304,    91,   300,   301,   302,
     293,    44,   304,   137,   291,   293,   294,   296,   304,   379,
     379,   137,   279,   292,   292,   151,   292,   379,    44,   137,
     279,    62,   330,   279,   287,    44,    62,    44,    62,   292,
     292,   288,   287,    51,   148,   151,   292,   295,   298,   304,
     292,    51,    51,   292,   148,   151,   148,   151,   292,   295,
     296,   380,   279,   279,     4,    48,   385,   166,   175,   345,
     385,   391,   377,    46,   279,    46,    48,     4,   186,   385,
     377,   385,   391,    44,   283,   291,    48,   290,    46,   290,
      49,    46,   166,   276,   197,    43,    49,   279,   136,   140,
     376,   383,    46,   389,   283,     4,    46,    48,   135,   191,
     385,   387,   250,    95,   366,   252,   179,   304,   291,   385,
     151,   137,    44,   151,     1,    61,   223,   317,    43,    43,
     364,    93,    92,    25,    43,   333,   334,   335,   336,   338,
     379,   368,   303,    57,    95,    46,    48,   131,   308,    46,
      48,    44,    57,    78,   118,   216,   287,    80,   353,   354,
     363,   240,   350,   370,    44,   330,    50,   125,   131,   330,
     330,    51,   330,    44,    44,   304,    44,   148,   151,    51,
     330,   330,   376,    44,    43,    78,   304,    44,    43,   301,
      44,   304,    44,    44,   304,    44,   379,   291,   294,   137,
     137,   148,   151,   304,    44,    44,    44,   304,   292,    44,
     304,   291,   293,   294,   304,    44,    62,    44,   369,   300,
     287,   292,    51,    51,   292,   292,   292,   292,   151,    49,
      57,    44,   170,    57,    45,   192,   191,   291,   370,   131,
      49,   306,   376,    46,    57,   387,   279,    44,   163,   138,
     163,   384,   107,    44,    49,    43,   108,   333,    96,   246,
     166,   370,    46,   304,    46,   107,   224,    46,   279,   330,
     337,   147,   148,   318,   333,   219,   306,   232,    43,    57,
     131,   368,   370,   371,     1,   330,   217,     1,    45,    46,
      48,   209,    45,    75,    76,    77,   355,   358,     1,    46,
      68,    75,    76,    77,   145,   171,   172,   173,   174,   177,
     178,   182,   185,   188,   190,   193,   195,   200,   201,   202,
     203,   237,   244,   245,   255,   261,   262,   263,   264,   266,
     267,   268,   269,   271,   272,   274,   276,    48,    46,    48,
     131,    44,     3,     3,    44,    44,   330,   330,   330,    44,
      44,    44,    44,    44,   330,   330,    44,    44,   137,    44,
      44,   304,   151,   304,    44,    44,   304,    44,    44,   304,
      44,   291,   294,   292,   292,   175,   391,   302,   261,   385,
     391,    44,   370,    46,   219,   291,    46,   199,    44,   302,
     140,   376,   376,   140,   376,   284,     4,    48,   279,    74,
     360,   205,    47,    94,   139,   207,   221,   235,   237,   244,
     245,   247,   248,   266,   268,   276,    64,    46,   366,    44,
      44,   335,   336,    46,   364,   365,   148,   151,   220,   295,
     296,   173,   322,   323,   325,   326,   279,   317,   306,    57,
      78,   372,    46,    57,   218,    78,   210,   211,   354,   309,
     357,   379,   356,    48,    78,    78,    78,   263,    49,   145,
     264,   146,    35,    37,   141,   160,   275,   306,   314,   379,
     238,   219,   330,   330,    44,    44,    44,    44,    44,   287,
      49,   192,    46,   291,   191,    46,    46,   384,   384,   108,
      44,   287,   379,   379,   379,   107,    43,    48,   225,   364,
     364,   216,   148,   151,   295,   322,   145,   327,   328,   376,
      49,    45,   145,   146,    44,    46,   366,   318,   373,   374,
     379,    46,    48,   330,     1,   215,   330,   330,   291,    14,
      15,   212,   349,   363,   265,   241,   306,   381,    78,    43,
      46,   261,   365,    46,   370,    46,    46,   287,    57,    57,
     250,   279,    43,    46,   226,   209,   328,   323,    57,   231,
     146,   325,    45,    46,    48,    46,    46,    45,    51,    43,
      48,    44,   209,   370,   213,   357,   261,    26,    47,    79,
     242,    43,   148,   151,   296,    43,   330,   279,    49,   216,
      46,   206,   249,   108,    44,   227,   322,   324,    46,   242,
     325,   325,   374,   216,    45,   349,    49,    46,   243,   291,
     279,    43,    43,    43,   151,   279,   209,    44,   239,   209,
      46,    46,   366,    86,    87,   222,    46,   329,   330,   291,
      51,   209,   214,   370,    44,   279,   279,   279,    43,    44,
     371,   242,   370,   370,   291,   216,   273,   370,    44,    44,
      44,   279,   273,   243,   131,   225,   216,   370,   209,    46,
      48,    57,   273,   273,   273,    44,   306,   226,   209,   216,
     317,   273,   366,   209,    46,   225,   226
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int16 yyr1[] =
{
       0,   164,   165,   165,   165,   165,   165,   165,   165,   166,
     166,   166,   166,   167,   167,   167,   167,   167,   167,   167,
     168,   168,   168,   168,   168,   168,   168,   168,   168,   168,
     168,   168,   168,   168,   168,   168,   168,   168,   168,   170,
     169,   171,   172,   173,   173,   173,   173,   173,   174,   174,
     175,   176,   176,   177,   177,   177,   179,   178,   180,   180,
     181,   181,   182,   182,   182,   182,   183,   184,   184,   185,
     185,   186,   186,   187,   187,   188,   188,   188,   189,   189,
     190,   190,   190,   190,   191,   191,   191,   192,   192,   193,
     194,   194,   195,   195,   195,   196,   197,   198,   198,   199,
     199,   199,   200,   201,   202,   203,   203,   203,   203,   204,
     203,   203,   203,   205,   203,   203,   206,   206,   207,   207,
     207,   207,   207,   207,   207,   207,   207,   207,   207,   208,
     208,   208,   208,   209,   210,   209,   209,   211,   209,   209,
     212,   213,   214,   212,   215,   215,   216,   217,   218,   216,
     216,   216,   219,   219,   220,   220,   220,   220,   220,   220,
     220,   221,   221,   221,   222,   222,   222,   223,   224,   224,
     225,   226,   227,   226,   228,   228,   228,   229,   229,   230,
     231,   232,   233,   233,   234,   235,   236,   236,   236,   236,
     236,   236,   238,   239,   237,   240,   241,   237,   242,   242,
     242,   242,   243,   243,   244,   246,   245,   245,   245,   247,
     247,   247,   247,   247,   247,   247,   247,   247,   249,   248,
     250,   250,   251,   251,   252,   252,   252,   252,   253,   253,
     253,   253,   253,   254,   254,   255,   255,   255,   256,   257,
     259,   258,   260,   258,   258,   261,   261,   261,   261,   261,
     262,   262,   263,   263,   263,   263,   263,   263,   263,   263,
     263,   263,   263,   263,   263,   263,   263,   263,   263,   263,
     263,   264,   264,   264,   265,   264,   266,   267,   268,   268,
     268,   268,   268,   269,   270,   271,   271,   271,   272,   272,
     272,   272,   272,   272,   272,   272,   272,   272,   273,   273,
     273,   274,   275,   275,   275,   275,   276,   276,   277,   277,
     278,   278,   278,   278,   278,   278,   278,   278,   278,   278,
     279,   280,   280,   280,   280,   280,   280,   280,   281,   281,
     281,   281,   282,   282,   282,   282,   282,   283,   283,   284,
     284,   285,   285,   286,   286,   286,   287,   287,   287,   287,
     287,   287,   288,   289,   289,   289,   289,   289,   289,   289,
     290,   290,   290,   290,   291,   291,   291,   291,   291,   291,
     291,   291,   291,   291,   291,   291,   291,   291,   291,   291,
     291,   291,   291,   291,   291,   291,   291,   291,   292,   292,
     292,   292,   292,   292,   292,   292,   292,   292,   292,   292,
     292,   292,   292,   292,   292,   292,   293,   293,   293,   293,
     293,   293,   293,   293,   293,   293,   293,   293,   293,   293,
     293,   293,   293,   293,   294,   294,   294,   294,   294,   294,
     294,   294,   294,   294,   294,   294,   294,   294,   294,   295,
     295,   295,   295,   295,   295,   295,   295,   295,   296,   296,
     296,   296,   297,   297,   298,   298,   298,   298,   298,   298,
     298,   299,   299,   299,   299,   299,   299,   299,   299,   299,
     300,   300,   300,   301,   301,   302,   302,   302,   303,   303,
     304,   304,   305,   305,   305,   306,   307,   307,   307,   307,
     307,   307,   308,   308,   308,   308,   308,   308,   308,   308,
     309,   309,   309,   311,   312,   310,   313,   313,   314,   315,
     315,   316,   316,   316,   316,   316,   316,   316,   316,   316,
     316,   316,   316,   316,   316,   317,   317,   318,   318,   319,
     320,   321,   321,   322,   322,   323,   323,   324,   324,   325,
     325,   325,   325,   325,   325,   325,   326,   327,   327,   328,
     328,   329,   330,   330,   331,   331,   332,   332,   332,   332,
     332,   332,   332,   332,   332,   332,   332,   333,   334,   334,
     335,   335,   336,   337,   336,   336,   336,   338,   339,   339,
     340,   341,   341,   341,   341,   341,   342,   342,   342,   343,
     343,   343,   343,   343,   343,   343,   343,   343,   343,   343,
     343,   343,   344,   344,   344,   344,   344,   344,   344,   344,
     344,   344,   344,   344,   344,   344,   344,   344,   344,   345,
     345,   345,   345,   345,   345,   345,   345,   345,   345,   346,
     346,   347,   347,   347,   347,   347,   347,   347,   347,   347,
     347,   347,   347,   347,   347,   347,   347,   347,   347,   347,
     347,   347,   347,   347,   347,   347,   347,   347,   347,   347,
     347,   347,   347,   347,   347,   347,   347,   347,   347,   347,
     347,   347,   347,   347,   347,   347,   347,   347,   347,   347,
     347,   347,   347,   348,   348,   348,   348,   348,   348,   348,
     348,   348,   348,   349,   349,   350,   352,   351,   351,   353,
     353,   355,   354,   356,   354,   357,   357,   358,   358,   358,
     359,   359,   360,   360,   360,   361,   361,   361,   362,   362,
     363,   363,   364,   364,   364,   364,   365,   365,   366,   366,
     367,   367,   368,   368,   368,   368,   368,   368,   368,   369,
     369,   369,   370,   370,   370,   370,   371,   371,   371,   371,
     371,   371,   372,   372,   373,   373,   373,   373,   374,   374,
     375,   376,   376,   376,   377,   377,   377,   378,   378,   379,
     379,   379,   379,   379,   379,   379,   379,   380,   380,   380,
     380,   380,   381,   381,   382,   382,   382,   383,   383,   383,
     383,   383,   383,   384,   384,   384,   384,   385,   385,   386,
     386,   386,   386,   387,   387,   387,   388,   388,   389,   390,
     390,   390,   390,   390,   390,   391,   391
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
       6,     1,     5,     0,    11,     1,     2,     4,     6,     7,
      10,     9,     5,     6,     5,     7,     6,     6,     6,     1,
       2,     2,     3,     1,     0,     6,     4,     0,     3,     1,
       1,     0,     0,     8,     2,     1,     1,     0,     0,     4,
       2,     4,     1,     2,     1,     2,     2,     1,     1,     1,
       2,    14,    17,     9,     1,     1,     0,     1,     1,     0,
       1,     1,     0,     3,     1,     2,     2,     2,     0,     5,
       0,     0,    10,    14,     6,     9,     1,     1,     1,     1,
       1,     1,     0,     0,    12,     0,     0,    10,     0,     1,
       1,     1,     1,     4,     4,     0,     7,     1,     2,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     0,     5,
       1,     0,     1,     3,     2,     7,     6,     1,     1,     1,
       2,     2,     3,     2,     3,     2,     4,     4,     3,     2,
       0,     6,     0,     5,     5,     1,     2,     0,     1,     1,
       1,     2,     1,     1,     1,     1,     1,     1,     1,     1,
       3,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     2,     2,     0,     5,     6,     7,     8,     8,
       8,     9,     7,     5,     2,     2,     2,     2,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     2,     4,
       2,     5,     1,     1,     1,     1,     1,     0,     1,     2,
       1,     2,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     2,     2,     3,     4,     4,     0,     2,     2,
       3,     1,     1,     2,     3,     3,     4,     1,     2,     1,
       0,     1,     3,     1,     1,     2,     2,     2,     3,     3,
       2,     0,     4,     2,     2,     1,     3,     4,     5,     4,
       1,     1,     5,     0,     2,     3,     3,     1,     2,     2,
       2,     3,     4,     4,     5,     5,     4,     3,     4,     4,
       3,     3,     4,     5,     6,     6,     5,     5,     1,     2,
       3,     4,     5,     6,     4,     5,     4,     6,     5,     5,
       6,     5,     6,     3,     4,     4,     1,     2,     4,     5,
       6,     4,     6,     5,     5,     4,     5,     6,     5,     6,
       3,     4,     4,     5,     2,     2,     3,     3,     3,     3,
       1,     2,     2,     2,     2,     2,     3,     3,     4,     3,
       4,     2,     3,     3,     4,     5,     3,     4,     3,     2,
       2,     1,     3,     4,     1,     2,     2,     2,     2,     2,
       3,     1,     2,     3,     3,     4,     3,     4,     1,     2,
       1,     1,     2,     1,     4,     1,     2,     1,     1,     1,
       1,     2,     1,     1,     1,     1,     2,     1,     2,     2,
       3,     2,     1,     1,     1,     2,     1,     2,     1,     2,
       1,     4,     5,     0,     0,     5,     2,     1,     1,     1,
       2,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     0,     1,     2,     1,     0,     1,     0,     1,
       2,     2,     3,     4,     4,     1,     3,     1,     2,     1,
       4,     1,     1,     1,     1,     1,     3,     3,     3,     3,
       2,     3,     1,     3,     4,     2,     2,     1,     1,     3,
       1,     3,     1,     0,     2,     1,     1,     3,     3,     0,
       1,     5,     5,     3,     3,     2,     1,     2,     2,     1,
       1,     1,     2,     1,     1,     1,     1,     2,     2,     2,
       5,     2,     1,     1,     1,     2,     2,     3,     1,     4,
       3,     4,     5,     5,     5,     6,     6,     2,     2,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       5,     5,     3,     3,     3,     3,     5,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     5,     5,     3,     3,     3,     3,     3,     5,     2,
       2,     2,     2,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     0,     1,     0,     3,     0,     1,
       3,     0,     4,     0,     6,     1,     1,     1,     1,     1,
       2,     2,     1,     1,     1,     1,     1,     1,     1,     0,
       1,     0,     1,     1,     2,     2,     1,     0,     2,     0,
       1,     0,     4,     1,     1,     5,     2,     4,     5,     1,
       1,     2,     1,     3,     2,     0,     3,     3,     4,     4,
       3,     4,     2,     0,     1,     3,     2,     4,     2,     2,
       3,     1,     1,     1,     1,     1,     1,     1,     0,     2,
       4,     1,     3,     1,     2,     3,     4,     3,     2,     2,
       3,     2,     1,     2,     1,     2,     3,     2,     4,     1,
       3,     1,     3,     3,     2,     2,     2,     2,     1,     2,
       2,     2,     1,     1,     1,     1,     3,     0,     1,     3,
       5,     1,     3,     3,     5,     1,     1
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
#line 4781 "CParse/parser.y"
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
#line 8982 "CParse/parser.c"
    break;

  case 3: /* program: PARSETYPE parm END  */
#line 4793 "CParse/parser.y"
                                    {
                 top = Copy(Getattr((yyvsp[-1].p),"type"));
		 Delete((yyvsp[-1].p));
               }
#line 8991 "CParse/parser.c"
    break;

  case 4: /* program: PARSETYPE error  */
#line 4797 "CParse/parser.y"
                                 {
                 top = 0;
               }
#line 8999 "CParse/parser.c"
    break;

  case 5: /* program: PARSEPARM parm END  */
#line 4800 "CParse/parser.y"
                                    {
                 top = (yyvsp[-1].p);
               }
#line 9007 "CParse/parser.c"
    break;

  case 6: /* program: PARSEPARM error  */
#line 4803 "CParse/parser.y"
                                 {
                 top = 0;
               }
#line 9015 "CParse/parser.c"
    break;

  case 7: /* program: PARSEPARMS LPAREN parms RPAREN END  */
#line 4806 "CParse/parser.y"
                                                    {
                 top = (yyvsp[-2].pl);
               }
#line 9023 "CParse/parser.c"
    break;

  case 8: /* program: PARSEPARMS error  */
#line 4809 "CParse/parser.y"
                                  {
                 top = 0;
               }
#line 9031 "CParse/parser.c"
    break;

  case 9: /* interface: interface declaration  */
#line 4814 "CParse/parser.y"
                                           {  
                   /* add declaration to end of linked list (the declaration isn't always a single declaration, sometimes it is a linked list itself) */
                   if (currentDeclComment != NULL) {
		     set_comment((yyvsp[0].node), currentDeclComment);
		     currentDeclComment = NULL;
                   }                                      
                   appendChild((yyvsp[-1].node),(yyvsp[0].node));
                   (yyval.node) = (yyvsp[-1].node);
               }
#line 9045 "CParse/parser.c"
    break;

  case 10: /* interface: interface DOXYGENSTRING  */
#line 4823 "CParse/parser.y"
                                             {
		   Delete(currentDeclComment);
                   currentDeclComment = (yyvsp[0].str); 
                   (yyval.node) = (yyvsp[-1].node);
               }
#line 9055 "CParse/parser.c"
    break;

  case 11: /* interface: interface DOXYGENPOSTSTRING  */
#line 4828 "CParse/parser.y"
                                                 {
                   Node *node = lastChild((yyvsp[-1].node));
                   if (node) {
                     set_comment(node, (yyvsp[0].str));
		   } else {
		     Delete((yyvsp[0].str));
		   }
                   (yyval.node) = (yyvsp[-1].node);
               }
#line 9069 "CParse/parser.c"
    break;

  case 12: /* interface: %empty  */
#line 4837 "CParse/parser.y"
                        {
                   (yyval.node) = new_node("top");
               }
#line 9077 "CParse/parser.c"
    break;

  case 16: /* declaration: SEMI  */
#line 4845 "CParse/parser.y"
                      { (yyval.node) = 0; }
#line 9083 "CParse/parser.c"
    break;

  case 17: /* declaration: error  */
#line 4846 "CParse/parser.y"
                       {
		  if (cparse_unknown_directive) {
		      Swig_error(cparse_file, cparse_line, "Unknown directive '%s'.\n", cparse_unknown_directive);
		  } else {
		      Swig_error(cparse_file, cparse_line, "Syntax error in input(1).\n");
		  }
		  Exit(EXIT_FAILURE);
               }
#line 9096 "CParse/parser.c"
    break;

  case 18: /* declaration: c_constructor_decl  */
#line 4855 "CParse/parser.y"
                                    { 
                  if ((yyval.node)) {
   		      add_symbols((yyval.node));
                  }
                  (yyval.node) = (yyvsp[0].node); 
	       }
#line 9107 "CParse/parser.c"
    break;

  case 19: /* declaration: error CONVERSIONOPERATOR  */
#line 4871 "CParse/parser.y"
                                          {
                  (yyval.node) = 0;
		  Delete((yyvsp[0].str));
                  skip_decl();
               }
#line 9117 "CParse/parser.c"
    break;

  case 39: /* $@1: %empty  */
#line 4907 "CParse/parser.y"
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
#line 9163 "CParse/parser.c"
    break;

  case 40: /* extend_directive: EXTEND options classkeyopt idcolon LBRACE $@1 cpp_members RBRACE  */
#line 4947 "CParse/parser.y"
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
#line 9205 "CParse/parser.c"
    break;

  case 41: /* apply_directive: APPLY typemap_parm LBRACE tm_list RBRACE  */
#line 4990 "CParse/parser.y"
                                                           {
                    (yyval.node) = new_node("apply");
                    Setattr((yyval.node),"pattern",Getattr((yyvsp[-3].p),"pattern"));
		    appendChild((yyval.node),(yyvsp[-1].p));
               }
#line 9215 "CParse/parser.c"
    break;

  case 42: /* clear_directive: CLEAR tm_list SEMI  */
#line 5000 "CParse/parser.y"
                                     {
		 (yyval.node) = new_node("clear");
		 appendChild((yyval.node),(yyvsp[-1].p));
               }
#line 9224 "CParse/parser.c"
    break;

  case 43: /* constant_directive: CONSTANT identifier EQUAL definetype SEMI  */
#line 5014 "CParse/parser.y"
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
#line 9259 "CParse/parser.c"
    break;

  case 44: /* constant_directive: CONSTANT type declarator def_args SEMI  */
#line 5044 "CParse/parser.y"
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
#line 9287 "CParse/parser.c"
    break;

  case 45: /* constant_directive: CONSTANT type direct_declarator LPAREN parms RPAREN cv_ref_qualifier def_args SEMI  */
#line 5069 "CParse/parser.y"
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
#line 9310 "CParse/parser.c"
    break;

  case 46: /* constant_directive: CONSTANT error SEMI  */
#line 5087 "CParse/parser.y"
                                     {
		 Swig_warning(WARN_PARSE_BAD_VALUE,cparse_file,cparse_line,"Bad constant value (ignored).\n");
		 (yyval.node) = 0;
	       }
#line 9319 "CParse/parser.c"
    break;

  case 47: /* constant_directive: CONSTANT error END  */
#line 5091 "CParse/parser.y"
                                    {
		 Swig_error(cparse_file,cparse_line,"Missing semicolon (';') after %%constant.\n");
		 Exit(EXIT_FAILURE);
	       }
#line 9328 "CParse/parser.c"
    break;

  case 48: /* echo_directive: ECHO HBLOCK  */
#line 5102 "CParse/parser.y"
                             {
		 char temp[64];
		 Replace((yyvsp[0].str),"$file",cparse_file, DOH_REPLACE_ANY);
		 snprintf(temp, sizeof(temp),"%d", cparse_line);
		 Replace((yyvsp[0].str),"$line",temp,DOH_REPLACE_ANY);
		 Printf(stderr,"%s\n", (yyvsp[0].str));
		 Delete((yyvsp[0].str));
                 (yyval.node) = 0;
	       }
#line 9342 "CParse/parser.c"
    break;

  case 49: /* echo_directive: ECHO string  */
#line 5111 "CParse/parser.y"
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
#line 9357 "CParse/parser.c"
    break;

  case 50: /* stringtype: string LBRACE parm RBRACE  */
#line 5124 "CParse/parser.y"
                                          {		 
                 (yyval.node) = NewHash();
                 Setattr((yyval.node),"value",(yyvsp[-3].str));
		 Setattr((yyval.node),"type",Getattr((yyvsp[-1].p),"type"));
               }
#line 9367 "CParse/parser.c"
    break;

  case 51: /* fname: string  */
#line 5131 "CParse/parser.y"
                       {
                 (yyval.node) = NewHash();
                 Setattr((yyval.node),"value",(yyvsp[0].str));
              }
#line 9376 "CParse/parser.c"
    break;

  case 53: /* fragment_directive: FRAGMENT LPAREN fname COMMA kwargs RPAREN HBLOCK  */
#line 5146 "CParse/parser.y"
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
#line 9391 "CParse/parser.c"
    break;

  case 54: /* fragment_directive: FRAGMENT LPAREN fname COMMA kwargs RPAREN LBRACE  */
#line 5156 "CParse/parser.y"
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
#line 9411 "CParse/parser.c"
    break;

  case 55: /* fragment_directive: FRAGMENT LPAREN fname RPAREN SEMI  */
#line 5171 "CParse/parser.y"
                                                     {
		   (yyval.node) = new_node("fragment");
		   Setattr((yyval.node),"value",Getattr((yyvsp[-2].node),"value"));
		   Setattr((yyval.node),"type",Getattr((yyvsp[-2].node),"type"));
		   Setattr((yyval.node),"emitonly","1");
		 }
#line 9422 "CParse/parser.c"
    break;

  case 56: /* @2: %empty  */
#line 5184 "CParse/parser.y"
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
#line 9437 "CParse/parser.c"
    break;

  case 57: /* include_directive: includetype options string BEGINFILE @2 interface ENDOFFILE  */
#line 5193 "CParse/parser.y"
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
#line 9492 "CParse/parser.c"
    break;

  case 58: /* includetype: INCLUDE  */
#line 5245 "CParse/parser.y"
                         { (yyval.includetype) = INCLUDE_INCLUDE; }
#line 9498 "CParse/parser.c"
    break;

  case 59: /* includetype: IMPORT  */
#line 5246 "CParse/parser.y"
                         { (yyval.includetype) = INCLUDE_IMPORT; ++import_mode;}
#line 9504 "CParse/parser.c"
    break;

  case 60: /* inline_directive: INLINE HBLOCK  */
#line 5253 "CParse/parser.y"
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
#line 9527 "CParse/parser.c"
    break;

  case 61: /* inline_directive: INLINE LBRACE  */
#line 5271 "CParse/parser.y"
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
#line 9554 "CParse/parser.c"
    break;

  case 62: /* insert_directive: HBLOCK  */
#line 5305 "CParse/parser.y"
                          {
                 (yyval.node) = new_node("insert");
		 Setattr((yyval.node),"code",(yyvsp[0].str));
		 Delete((yyvsp[0].str));
	       }
#line 9564 "CParse/parser.c"
    break;

  case 63: /* insert_directive: INSERT LPAREN idstring RPAREN string  */
#line 5310 "CParse/parser.y"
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
#line 9579 "CParse/parser.c"
    break;

  case 64: /* insert_directive: INSERT LPAREN idstring RPAREN HBLOCK  */
#line 5320 "CParse/parser.y"
                                                      {
		 (yyval.node) = new_node("insert");
		 Setattr((yyval.node),"section",(yyvsp[-2].id));
		 Setattr((yyval.node),"code",(yyvsp[0].str));
		 Delete((yyvsp[0].str));
               }
#line 9590 "CParse/parser.c"
    break;

  case 65: /* insert_directive: INSERT LPAREN idstring RPAREN LBRACE  */
#line 5326 "CParse/parser.y"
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
#line 9606 "CParse/parser.c"
    break;

  case 66: /* module_directive: MODULE options idstring  */
#line 5344 "CParse/parser.y"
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
#line 9647 "CParse/parser.c"
    break;

  case 67: /* native_directive: NATIVE LPAREN identifier RPAREN storage_class identifier SEMI  */
#line 5387 "CParse/parser.y"
                                                                                                  {
                 (yyval.node) = new_node("native");
		 Setattr((yyval.node),"name",(yyvsp[-4].id));
		 Setattr((yyval.node),"wrap:name",(yyvsp[-1].id));
		 Delete((yyvsp[-2].str));
	         add_symbols((yyval.node));
	       }
#line 9659 "CParse/parser.c"
    break;

  case 68: /* native_directive: NATIVE LPAREN identifier RPAREN storage_class type declarator SEMI  */
#line 5394 "CParse/parser.y"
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
#line 9682 "CParse/parser.c"
    break;

  case 69: /* pragma_directive: PRAGMA pragma_lang identifier EQUAL pragma_arg  */
#line 5421 "CParse/parser.y"
                                                                  {
                 (yyval.node) = new_node("pragma");
		 Setattr((yyval.node),"lang",(yyvsp[-3].id));
		 Setattr((yyval.node),"name",(yyvsp[-2].id));
		 Setattr((yyval.node),"value",(yyvsp[0].str));
	       }
#line 9693 "CParse/parser.c"
    break;

  case 70: /* pragma_directive: PRAGMA pragma_lang identifier  */
#line 5427 "CParse/parser.y"
                                              {
		(yyval.node) = new_node("pragma");
		Setattr((yyval.node),"lang",(yyvsp[-1].id));
		Setattr((yyval.node),"name",(yyvsp[0].id));
	      }
#line 9703 "CParse/parser.c"
    break;

  case 73: /* pragma_lang: LPAREN identifier RPAREN  */
#line 5438 "CParse/parser.y"
                                         { (yyval.id) = (yyvsp[-1].id); }
#line 9709 "CParse/parser.c"
    break;

  case 74: /* pragma_lang: %empty  */
#line 5439 "CParse/parser.y"
                       { (yyval.id) = "swig"; }
#line 9715 "CParse/parser.c"
    break;

  case 75: /* rename_directive: rename_namewarn declarator idstring SEMI  */
#line 5446 "CParse/parser.y"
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
#line 9766 "CParse/parser.c"
    break;

  case 76: /* rename_directive: rename_namewarn LPAREN kwargs RPAREN declarator cpp_const SEMI  */
#line 5492 "CParse/parser.y"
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
#line 9817 "CParse/parser.c"
    break;

  case 77: /* rename_directive: rename_namewarn LPAREN kwargs RPAREN string SEMI  */
#line 5538 "CParse/parser.y"
                                                                 {
		if ((yyvsp[-5].intvalue)) {
		  Swig_name_rename_add(Namespaceprefix,(yyvsp[-1].str),0,(yyvsp[-3].node),0);
		} else {
		  Swig_name_namewarn_add(Namespaceprefix,(yyvsp[-1].str),0,(yyvsp[-3].node));
		}
		(yyval.node) = 0;
		scanner_clear_rename();
              }
#line 9831 "CParse/parser.c"
    break;

  case 78: /* rename_namewarn: RENAME  */
#line 5549 "CParse/parser.y"
                         {
		    (yyval.intvalue) = 1;
                }
#line 9839 "CParse/parser.c"
    break;

  case 79: /* rename_namewarn: NAMEWARN  */
#line 5552 "CParse/parser.y"
                           {
                    (yyval.intvalue) = 0;
                }
#line 9847 "CParse/parser.c"
    break;

  case 80: /* feature_directive: FEATURE LPAREN idstring featattr RPAREN declarator cpp_const stringbracesemi  */
#line 5579 "CParse/parser.y"
                                                                                                 {
                    String *val = (yyvsp[0].str) ? NewString((yyvsp[0].str)) : NewString("1");
                    new_feature((yyvsp[-5].id), val, (yyvsp[-4].node), (yyvsp[-2].decl).id, (yyvsp[-2].decl).type, (yyvsp[-2].decl).parms, (yyvsp[-1].dtype).qualifier);
                    (yyval.node) = 0;
                    scanner_clear_rename();
                  }
#line 9858 "CParse/parser.c"
    break;

  case 81: /* feature_directive: FEATURE LPAREN idstring COMMA stringnum featattr RPAREN declarator cpp_const SEMI  */
#line 5585 "CParse/parser.y"
                                                                                                      {
                    String *val = Len((yyvsp[-5].str)) ? (yyvsp[-5].str) : 0;
                    new_feature((yyvsp[-7].id), val, (yyvsp[-4].node), (yyvsp[-2].decl).id, (yyvsp[-2].decl).type, (yyvsp[-2].decl).parms, (yyvsp[-1].dtype).qualifier);
                    (yyval.node) = 0;
                    scanner_clear_rename();
                  }
#line 9869 "CParse/parser.c"
    break;

  case 82: /* feature_directive: FEATURE LPAREN idstring featattr RPAREN stringbracesemi  */
#line 5593 "CParse/parser.y"
                                                                            {
                    String *val = (yyvsp[0].str) ? NewString((yyvsp[0].str)) : NewString("1");
                    new_feature((yyvsp[-3].id), val, (yyvsp[-2].node), 0, 0, 0, 0);
                    (yyval.node) = 0;
                    scanner_clear_rename();
                  }
#line 9880 "CParse/parser.c"
    break;

  case 83: /* feature_directive: FEATURE LPAREN idstring COMMA stringnum featattr RPAREN SEMI  */
#line 5599 "CParse/parser.y"
                                                                                 {
                    String *val = Len((yyvsp[-3].str)) ? (yyvsp[-3].str) : 0;
                    new_feature((yyvsp[-5].id), val, (yyvsp[-2].node), 0, 0, 0, 0);
                    (yyval.node) = 0;
                    scanner_clear_rename();
                  }
#line 9891 "CParse/parser.c"
    break;

  case 85: /* stringbracesemi: SEMI  */
#line 5608 "CParse/parser.y"
                       { (yyval.str) = 0; }
#line 9897 "CParse/parser.c"
    break;

  case 86: /* stringbracesemi: PARMS LPAREN parms RPAREN SEMI  */
#line 5609 "CParse/parser.y"
                                                 { (yyval.str) = (yyvsp[-2].pl); }
#line 9903 "CParse/parser.c"
    break;

  case 87: /* featattr: COMMA idstring EQUAL stringnum featattr  */
#line 5612 "CParse/parser.y"
                                                              {
		  (yyval.node) = NewHash();
		  Setattr((yyval.node),"name",(yyvsp[-3].id));
		  Setattr((yyval.node),"value",(yyvsp[-1].str));
		  if ((yyvsp[0].node)) set_nextSibling((yyval.node), (yyvsp[0].node));
		}
#line 9914 "CParse/parser.c"
    break;

  case 88: /* featattr: %empty  */
#line 5618 "CParse/parser.y"
                         {
		  (yyval.node) = 0;
		}
#line 9922 "CParse/parser.c"
    break;

  case 89: /* varargs_directive: VARARGS LPAREN varargs_parms RPAREN declarator cpp_const SEMI  */
#line 5625 "CParse/parser.y"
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
#line 9962 "CParse/parser.c"
    break;

  case 91: /* varargs_parms: NUM_INT COMMA parm  */
#line 5662 "CParse/parser.y"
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
#line 9991 "CParse/parser.c"
    break;

  case 92: /* typemap_directive: TYPEMAP LPAREN typemap_type RPAREN tm_list stringbrace  */
#line 5696 "CParse/parser.y"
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
#line 10015 "CParse/parser.c"
    break;

  case 93: /* typemap_directive: TYPEMAP LPAREN typemap_type RPAREN tm_list SEMI  */
#line 5715 "CParse/parser.y"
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
#line 10030 "CParse/parser.c"
    break;

  case 94: /* typemap_directive: TYPEMAP LPAREN typemap_type RPAREN tm_list EQUAL typemap_parm SEMI  */
#line 5725 "CParse/parser.y"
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
#line 10046 "CParse/parser.c"
    break;

  case 95: /* typemap_type: kwargs  */
#line 5740 "CParse/parser.y"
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
#line 10071 "CParse/parser.c"
    break;

  case 96: /* tm_list: tm_list_builder  */
#line 5762 "CParse/parser.y"
                                 {
		 (yyval.p) = (yyvsp[0].pbuilder).parms;
	       }
#line 10079 "CParse/parser.c"
    break;

  case 97: /* tm_list_builder: typemap_parm  */
#line 5767 "CParse/parser.y"
                              {
                 (yyval.pbuilder).parms = (yyval.pbuilder).last = (yyvsp[0].p);
	       }
#line 10087 "CParse/parser.c"
    break;

  case 98: /* tm_list_builder: tm_list_builder COMMA typemap_parm  */
#line 5770 "CParse/parser.y"
                                                        {
		 // Build a linked list in the order specified, but avoiding
		 // a right recursion rule because "Right recursion uses up
		 // space on the Bison stack in proportion to the number of
		 // elements in the sequence".
		 set_nextSibling((yyvsp[-2].pbuilder).last, (yyvsp[0].p));
		 (yyval.pbuilder).parms = (yyvsp[-2].pbuilder).parms;
		 (yyval.pbuilder).last = (yyvsp[0].p);
	       }
#line 10101 "CParse/parser.c"
    break;

  case 99: /* typemap_parm: type plain_declarator  */
#line 5781 "CParse/parser.y"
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
#line 10118 "CParse/parser.c"
    break;

  case 100: /* typemap_parm: LPAREN parms RPAREN  */
#line 5793 "CParse/parser.y"
                                     {
                  (yyval.p) = new_node("typemapitem");
		  Setattr((yyval.p),"pattern",(yyvsp[-1].pl));
		  /*		  Setattr($$,"multitype",$parms); */
               }
#line 10128 "CParse/parser.c"
    break;

  case 101: /* typemap_parm: LPAREN parms RPAREN LPAREN parms RPAREN  */
#line 5798 "CParse/parser.y"
                                                                      {
		 (yyval.p) = new_node("typemapitem");
		 Setattr((yyval.p),"pattern", (yyvsp[-4].pl));
		 /*                 Setattr($$,"multitype",$in); */
		 Setattr((yyval.p),"parms",(yyvsp[-1].pl));
               }
#line 10139 "CParse/parser.c"
    break;

  case 102: /* types_directive: TYPES LPAREN parms RPAREN stringbracesemi  */
#line 5811 "CParse/parser.y"
                                                            {
                   (yyval.node) = new_node("types");
		   Setattr((yyval.node),"parms",(yyvsp[-2].pl));
                   if ((yyvsp[0].str))
		     Setattr((yyval.node),"convcode",NewString((yyvsp[0].str)));
               }
#line 10150 "CParse/parser.c"
    break;

  case 103: /* template_directive: SWIGTEMPLATE LPAREN idstringopt RPAREN idcolonnt LESSTHAN valparms GREATERTHAN SEMI  */
#line 5823 "CParse/parser.y"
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

		  swig4ada_take_the_keywords_off((yyvsp[-2].p));     /* swig4ada */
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
#line 10438 "CParse/parser.c"
    break;

  case 104: /* warn_directive: WARN string  */
#line 6112 "CParse/parser.y"
                             {
		  Swig_warning(0,cparse_file, cparse_line,"%s\n", (yyvsp[0].str));
		  (yyval.node) = 0;
               }
#line 10447 "CParse/parser.c"
    break;

  case 105: /* c_declaration: c_decl  */
#line 6122 "CParse/parser.y"
                         {
                    (yyval.node) = (yyvsp[0].node); 
                    if ((yyval.node)) {
   		      add_symbols((yyval.node));
                      default_arguments((yyval.node));
   	            }
                }
#line 10459 "CParse/parser.c"
    break;

  case 109: /* $@3: %empty  */
#line 6135 "CParse/parser.y"
                                       {
		  if (Strcmp((yyvsp[-1].str),"C") == 0) {
		    cparse_externc = 1;
		  }
		}
#line 10469 "CParse/parser.c"
    break;

  case 110: /* c_declaration: EXTERN string LBRACE $@3 interface RBRACE  */
#line 6139 "CParse/parser.y"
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
#line 10513 "CParse/parser.c"
    break;

  case 111: /* c_declaration: cpp_lambda_decl  */
#line 6178 "CParse/parser.y"
                                  {
		  (yyval.node) = (yyvsp[0].node);
		  SWIG_WARN_NODE_BEGIN((yyval.node));
		  Swig_warning(WARN_CPP11_LAMBDA, cparse_file, cparse_line, "Lambda expressions and closures are not fully supported yet.\n");
		  SWIG_WARN_NODE_END((yyval.node));
		}
#line 10524 "CParse/parser.c"
    break;

  case 112: /* c_declaration: USING idcolon EQUAL aliased_type SEMI  */
#line 6184 "CParse/parser.y"
                                                        {     /* swig4ada: upstream has 'type plain_declarator' in the place of 'aliased_type'. */
		  /* Convert using statement to a typedef statement */
		  (yyval.node) = new_node("cdecl");
		  Setattr((yyval.node),"type",(yyvsp[-1].decl).defarg);
		  Setattr((yyval.node),"storage","typedef");
		  Setattr((yyval.node),"name",(yyvsp[-3].str));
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
#line 10548 "CParse/parser.c"
    break;

  case 113: /* $@4: %empty  */
#line 6203 "CParse/parser.y"
                                                                                         {
		  template_parameters = (yyvsp[-3].tparms);     /* swig4ada: as in 'cpp_template_decl'. */
		}
#line 10556 "CParse/parser.c"
    break;

  case 114: /* c_declaration: TEMPLATE LESSTHAN template_parms GREATERTHAN requires_clause_opt USING $@4 idcolon EQUAL aliased_type SEMI  */
#line 6205 "CParse/parser.y"
                                                  {
		  template_parameters = currentOuterClass ? Getattr(currentOuterClass, "template_parameters") : 0;
		  /* Convert alias template to a "template" typedef statement */
		  (yyval.node) = new_node("template");
		  Setattr((yyval.node),"type",(yyvsp[-1].decl).defarg);
		  Setattr((yyval.node),"storage","typedef");
		  Setattr((yyval.node),"name",(yyvsp[-3].str));
		  if ((yyvsp[-1].decl).parms)     /* swig4ada: an alias of a function type, as above. */
		    SwigType_add_function((yyvsp[-1].decl).type, (yyvsp[-1].decl).parms);
		  Setattr((yyval.node),"decl",(yyvsp[-1].decl).type);
		  Setattr((yyval.node),"templateparms",(yyvsp[-8].tparms));
		  Setattr((yyval.node),"templatetype","cdecl");
		  SetFlag((yyval.node),"aliastemplate");
		  Swig_symbol_alias_type = Swig_cparse_template_alias;     /* swig4ada: and an instance of it is the type which it is. */
		  if (currentOuterClass)
		    Setattr((yyval.node),"ada:outer_parameters",Getattr(currentOuterClass, "template_parameters"));
		  if ((yyvsp[-6].node))
		    Setattr((yyval.node), "constraint", (yyvsp[-6].node));
		  add_symbols((yyval.node));
		}
#line 10581 "CParse/parser.c"
    break;

  case 116: /* aliased_type: type plain_declarator  */
#line 6230 "CParse/parser.y"
                                        {
		  (yyval.decl) = (yyvsp[0].decl);
		  (yyval.decl).defarg = (yyvsp[-1].type);
		}
#line 10590 "CParse/parser.c"
    break;

  case 117: /* aliased_type: AUTO plain_declarator ARROW cpp_trailing_rettype  */
#line 6234 "CParse/parser.y"
                                                                   {
		  (yyval.decl) = (yyvsp[-2].decl);
		  (yyval.decl).defarg = (yyvsp[0].type);
		}
#line 10599 "CParse/parser.c"
    break;

  case 118: /* c_decl: storage_class type declarator cpp_const initializer c_decl_tail  */
#line 6244 "CParse/parser.y"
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
	      (yyvsp[0].node) = swig4ada_less_unnamed_bits((yyvsp[0].node), (yyvsp[-4].type), 0);     /* swig4ada */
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
#line 10707 "CParse/parser.c"
    break;

  case 119: /* c_decl: storage_class type declarator cpp_const EQUAL error SEMI  */
#line 6347 "CParse/parser.y"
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
#line 10757 "CParse/parser.c"
    break;

  case 120: /* c_decl: storage_class idcolon AUTO declarator cpp_const ARROW cpp_trailing_rettype virt_specifier_seq_opt initializer c_decl_tail  */
#line 6397 "CParse/parser.y"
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
#line 10824 "CParse/parser.c"
    break;

  case 121: /* c_decl: storage_class auto_type declarator cpp_const ARROW cpp_trailing_rettype virt_specifier_seq_opt initializer c_decl_tail  */
#line 6461 "CParse/parser.y"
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
#line 10889 "CParse/parser.c"
    break;

  case 122: /* c_decl: storage_class auto_type declarator cpp_const LBRACE  */
#line 6528 "CParse/parser.y"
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
	      if (!(yyvsp[-2].decl).have_parms && (Len((yyvsp[-2].decl).type) == 0 || swig4ada_is_of_a_pointer((yyvsp[-2].decl).type)))     /* swig4ada: 'auto size {5};' */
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
#line 10937 "CParse/parser.c"
    break;

  case 123: /* c_decl: storage_class idcolon AUTO declarator cpp_const LBRACE  */
#line 6576 "CParse/parser.y"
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
#line 10985 "CParse/parser.c"
    break;

  case 124: /* c_decl: storage_class auto_type declarator cpp_const SEMI  */
#line 6623 "CParse/parser.y"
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
#line 11029 "CParse/parser.c"
    break;

  case 125: /* c_decl: storage_class auto_type declarator qualifiers_exception_specification EQUAL default_delete SEMI  */
#line 6667 "CParse/parser.y"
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
#line 11045 "CParse/parser.c"
    break;

  case 126: /* c_decl: storage_class idcolon AUTO declarator cpp_const SEMI  */
#line 6678 "CParse/parser.y"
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
#line 11091 "CParse/parser.c"
    break;

  case 127: /* c_decl: storage_class auto_type declarator EQUAL definetype SEMI  */
#line 6720 "CParse/parser.y"
                                                                      {
	      (yyval.node) = new_auto_variable((yyvsp[-5].str), (yyvsp[-4].str), &(yyvsp[-3].decl), &(yyvsp[-1].dtype));
	      Delete((yyvsp[-5].str));
	   }
#line 11100 "CParse/parser.c"
    break;

  case 128: /* c_decl: storage_class auto_type declarator EQUAL error SEMI  */
#line 6725 "CParse/parser.y"
                                                                 {
	      (yyval.node) = new_auto_variable((yyvsp[-5].str), (yyvsp[-4].str), &(yyvsp[-3].decl), NULL);
	      Delete((yyvsp[-5].str));
	   }
#line 11109 "CParse/parser.c"
    break;

  case 129: /* auto_type: AUTO  */
#line 6735 "CParse/parser.y"
                      { (yyval.str) = NewStringEmpty(); }
#line 11115 "CParse/parser.c"
    break;

  case 130: /* auto_type: type_qualifier AUTO  */
#line 6736 "CParse/parser.y"
                                     { (yyval.str) = (yyvsp[-1].str); }
#line 11121 "CParse/parser.c"
    break;

  case 131: /* auto_type: AUTO type_qualifier  */
#line 6737 "CParse/parser.y"
                                     { (yyval.str) = (yyvsp[0].str); }
#line 11127 "CParse/parser.c"
    break;

  case 132: /* auto_type: type_qualifier AUTO type_qualifier  */
#line 6738 "CParse/parser.y"
                                                                   {
		  (yyval.str) = (yyvsp[-2].str);
		  Append((yyval.str), (yyvsp[0].str));
	       }
#line 11136 "CParse/parser.c"
    break;

  case 133: /* c_decl_tail: SEMI  */
#line 6746 "CParse/parser.y"
                      { 
                   (yyval.node) = 0;
                   Clear(scanner_ccode); 
               }
#line 11145 "CParse/parser.c"
    break;

  case 134: /* $@5: %empty  */
#line 6750 "CParse/parser.y"
                       {
		 swig4ada_typedef_name++;     /* swig4ada: a further name of the declaration (see 'cparse_attribute'). */
		 swig4ada_asm_name++;         /* swig4ada: and see 'cparse_asm_label'. */
	       }
#line 11154 "CParse/parser.c"
    break;

  case 135: /* c_decl_tail: COMMA $@5 declarator cpp_const initializer c_decl_tail  */
#line 6753 "CParse/parser.y"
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
#line 11187 "CParse/parser.c"
    break;

  case 136: /* c_decl_tail: COMMA COLON expr c_decl_tail  */
#line 6781 "CParse/parser.y"
                                                  {     /* swig4ada: a bit-field with no name (see 'swig4ada_less_unnamed_bits'). */
		 (yyval.node) = new_node("ada:bits");
		 Setattr((yyval.node),"bitfield",(yyvsp[-1].dtype).val);
		 set_nextSibling((yyval.node), (yyvsp[0].node));
	       }
#line 11197 "CParse/parser.c"
    break;

  case 137: /* $@6: %empty  */
#line 6786 "CParse/parser.y"
                        {
		 if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
		 cparse_end_of_braces();     /* swig4ada: upstream's rule ends with the closing brace. */
	       }
#line 11206 "CParse/parser.c"
    break;

  case 138: /* c_decl_tail: LBRACE $@6 c_decl_after_braces  */
#line 6789 "CParse/parser.y"
                                     {
		 (yyval.node) = (yyvsp[0].node);
	       }
#line 11214 "CParse/parser.c"
    break;

  case 139: /* c_decl_tail: error  */
#line 6792 "CParse/parser.y"
                       {
		   (yyval.node) = 0;
		   if (yychar == RPAREN) {
		       Swig_error(cparse_file, cparse_line, "Unexpected closing parenthesis (')').\n");
		   } else {
		       Swig_error(cparse_file, cparse_line, "Syntax error - possibly a missing semicolon (';').\n");
		   }
		   Exit(EXIT_FAILURE);
               }
#line 11228 "CParse/parser.c"
    break;

  case 140: /* c_decl_after_braces: END_OF_BRACES  */
#line 6805 "CParse/parser.y"
                                    {
		 (yyval.node) = 0;
	       }
#line 11236 "CParse/parser.c"
    break;

  case 141: /* @7: %empty  */
#line 6808 "CParse/parser.y"
                                      {
		 (yyval.str) = Copy(scanner_ccode);
		 Clear(scanner_ccode);
	       }
#line 11245 "CParse/parser.c"
    break;

  case 142: /* $@8: %empty  */
#line 6811 "CParse/parser.y"
                               {
		 swig4ada_typedef_name++;
		 swig4ada_asm_name++;
	       }
#line 11254 "CParse/parser.c"
    break;

  case 143: /* c_decl_after_braces: BRACES_AND_MORE @7 COMMA $@8 declarator cpp_const initializer c_decl_tail  */
#line 6814 "CParse/parser.y"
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
#line 11288 "CParse/parser.c"
    break;

  case 145: /* value_in_brackets: error  */
#line 6848 "CParse/parser.y"
                      {
		(yyval.dtype) = default_dtype;
		(yyval.dtype).type = T_UNKNOWN;
		if (yychar != COMMA)
		  (yyval.dtype).val = Copy((yyvsp[(-1) - (1)].str));     /* An expression which the grammar has not, by its text. */
		if (skip_to_bracket_depth((yyvsp[-1].intvalue)) < 0) Exit(EXIT_FAILURE);
		yyclearin;
		yyerrok;
	      }
#line 11302 "CParse/parser.c"
    break;

  case 147: /* @9: %empty  */
#line 6860 "CParse/parser.y"
                                  {
		(yyval.str) = get_raw_text_balanced('(', ')');
		if (!(yyval.str)) {
		  Swig_error(cparse_file, cparse_line, "Missing ')'. Reached end of input.\n");
		  Exit(EXIT_FAILURE);
		}
		swig4ada_part_the_brackets((yyval.str));
	      }
#line 11315 "CParse/parser.c"
    break;

  case 148: /* @10: %empty  */
#line 6867 "CParse/parser.y"
                                {
		(yyval.intvalue) = bracket_depth();
	      }
#line 11323 "CParse/parser.c"
    break;

  case 149: /* initializer: VALUE_LPAREN @9 @10 value_in_brackets  */
#line 6869 "CParse/parser.y"
                                  {
		(yyval.dtype) = (yyvsp[0].dtype);
		Delete((yyvsp[-2].str));
	      }
#line 11332 "CParse/parser.c"
    break;

  case 150: /* initializer: COLON expr  */
#line 6873 "CParse/parser.y"
                           {
		(yyval.dtype) = default_dtype;
		(yyval.dtype).bitfield = (yyvsp[0].dtype).val;
	      }
#line 11341 "CParse/parser.c"
    break;

  case 151: /* initializer: COLON expr EQUAL expr  */
#line 6877 "CParse/parser.y"
                                                    {     /* swig4ada: a bit-field with an initial value, of C++20 ('bool on : 1 = false;'). */
		(yyval.dtype) = (yyvsp[0].dtype);
		(yyval.dtype).bitfield = (yyvsp[-2].dtype).val;
	      }
#line 11350 "CParse/parser.c"
    break;

  case 152: /* cpp_trailing_rettype: type  */
#line 6892 "CParse/parser.y"
                            {
		(yyval.type) = (yyvsp[0].type);
	      }
#line 11358 "CParse/parser.c"
    break;

  case 153: /* cpp_trailing_rettype: type cpp_trailing_declarator  */
#line 6895 "CParse/parser.y"
                                             {
		(yyval.type) = (yyvsp[-1].type);
		collapse_references((yyval.type), (yyvsp[0].type));
		SwigType_push((yyval.type), (yyvsp[0].type));
		Delete((yyvsp[0].type));
	      }
#line 11369 "CParse/parser.c"
    break;

  case 154: /* cpp_trailing_declarator: pointer  */
#line 6903 "CParse/parser.y"
                                  {
		(yyval.type) = (yyvsp[0].type);
	      }
#line 11377 "CParse/parser.c"
    break;

  case 155: /* cpp_trailing_declarator: pointer AND  */
#line 6906 "CParse/parser.y"
                            {
		(yyval.type) = (yyvsp[-1].type);
		SwigType_add_reference((yyval.type));
	      }
#line 11386 "CParse/parser.c"
    break;

  case 156: /* cpp_trailing_declarator: pointer LAND  */
#line 6910 "CParse/parser.y"
                             {
		(yyval.type) = (yyvsp[-1].type);
		SwigType_add_rvalue_reference((yyval.type));
	      }
#line 11395 "CParse/parser.c"
    break;

  case 157: /* cpp_trailing_declarator: AND  */
#line 6914 "CParse/parser.y"
                    {
		(yyval.type) = NewStringEmpty();
		SwigType_add_reference((yyval.type));
	      }
#line 11404 "CParse/parser.c"
    break;

  case 158: /* cpp_trailing_declarator: LAND  */
#line 6918 "CParse/parser.y"
                     {
		(yyval.type) = NewStringEmpty();
		SwigType_add_rvalue_reference((yyval.type));
	      }
#line 11413 "CParse/parser.c"
    break;

  case 159: /* cpp_trailing_declarator: direct_abstract_declarator  */
#line 6922 "CParse/parser.y"
                                           {
		(yyval.type) = (yyvsp[0].decl).type;
	      }
#line 11421 "CParse/parser.c"
    break;

  case 160: /* cpp_trailing_declarator: pointer direct_abstract_declarator  */
#line 6925 "CParse/parser.y"
                                                   {
		(yyval.type) = (yyvsp[-1].type);
		SwigType_push((yyval.type), (yyvsp[0].decl).type);
		Delete((yyvsp[0].decl).type);
	      }
#line 11431 "CParse/parser.c"
    break;

  case 161: /* cpp_lambda_decl: storage_class auto_type declarator EQUAL lambda_introducer lambda_template requires_clause_opt LPAREN parms RPAREN lambda_constexpr cpp_const lambda_body lambda_tail  */
#line 6940 "CParse/parser.y"
                                                                                                                                                                                        {
		  (yyval.node) = new_node("lambda");
		  Setattr((yyval.node),"name",(yyvsp[-11].decl).id);
		  Delete((yyvsp[-13].str));
		  add_symbols((yyval.node));
	        }
#line 11442 "CParse/parser.c"
    break;

  case 162: /* cpp_lambda_decl: storage_class auto_type declarator EQUAL lambda_introducer lambda_template requires_clause_opt LPAREN parms RPAREN lambda_constexpr cpp_const ARROW type requires_clause_opt lambda_body lambda_tail  */
#line 6946 "CParse/parser.y"
                                                                                                                                                                                                                       {
		  (yyval.node) = new_node("lambda");
		  Setattr((yyval.node),"name",(yyvsp[-14].decl).id);
		  Delete((yyvsp[-16].str));
		  add_symbols((yyval.node));
		}
#line 11453 "CParse/parser.c"
    break;

  case 163: /* cpp_lambda_decl: storage_class auto_type declarator EQUAL lambda_introducer lambda_template requires_clause_opt lambda_body lambda_tail  */
#line 6952 "CParse/parser.y"
                                                                                                                                         {
		  (yyval.node) = new_node("lambda");
		  Setattr((yyval.node),"name",(yyvsp[-6].decl).id);
		  Delete((yyvsp[-8].str));
		  add_symbols((yyval.node));
		}
#line 11464 "CParse/parser.c"
    break;

  case 167: /* lambda_introducer: LBRACKET  */
#line 6965 "CParse/parser.y"
                             {
		  if (skip_balanced('[',']') < 0) Exit(EXIT_FAILURE);
	        }
#line 11472 "CParse/parser.c"
    break;

  case 168: /* lambda_template: LESSTHAN  */
#line 6970 "CParse/parser.y"
                           {
		  if (skip_balanced('<','>') < 0) Exit(EXIT_FAILURE);
		}
#line 11480 "CParse/parser.c"
    break;

  case 170: /* lambda_body: LBRACE  */
#line 6976 "CParse/parser.y"
                     {
		  if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
		}
#line 11488 "CParse/parser.c"
    break;

  case 172: /* $@11: %empty  */
#line 6981 "CParse/parser.y"
                         {
		  if (skip_balanced('(',')') < 0) Exit(EXIT_FAILURE);
		}
#line 11496 "CParse/parser.c"
    break;

  case 173: /* lambda_tail: LPAREN $@11 SEMI  */
#line 6983 "CParse/parser.y"
                       {
		}
#line 11503 "CParse/parser.c"
    break;

  case 174: /* c_enum_key: ENUM  */
#line 6993 "CParse/parser.y"
                  {
		   (yyval.id) = "enum";
	      }
#line 11511 "CParse/parser.c"
    break;

  case 175: /* c_enum_key: ENUM CLASS  */
#line 6996 "CParse/parser.y"
                           {
		   (yyval.id) = "enum class";
	      }
#line 11519 "CParse/parser.c"
    break;

  case 176: /* c_enum_key: ENUM STRUCT  */
#line 6999 "CParse/parser.y"
                            {
		   (yyval.id) = "enum struct";
	      }
#line 11527 "CParse/parser.c"
    break;

  case 177: /* c_enum_inherit: COLON type_right  */
#line 7008 "CParse/parser.y"
                                  {
                   (yyval.type) = (yyvsp[0].type);
              }
#line 11535 "CParse/parser.c"
    break;

  case 178: /* c_enum_inherit: %empty  */
#line 7011 "CParse/parser.y"
                       { (yyval.type) = 0; }
#line 11541 "CParse/parser.c"
    break;

  case 179: /* c_enum_forward_decl: storage_class c_enum_key ename c_enum_inherit SEMI  */
#line 7018 "CParse/parser.y"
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
#line 11562 "CParse/parser.c"
    break;

  case 180: /* enum_closed: %empty  */
#line 7038 "CParse/parser.y"
                     {
		   swig4ada_closed_enum = 1;
		   swig4ada_in_enum_body = 0;
	      }
#line 11571 "CParse/parser.c"
    break;

  case 181: /* enum_opened: %empty  */
#line 7045 "CParse/parser.y"
                     {
		   swig4ada_in_enum_body = 1;
	      }
#line 11579 "CParse/parser.c"
    break;

  case 182: /* c_enum_decl: storage_class c_enum_key ename c_enum_inherit LBRACE enum_opened enumlist RBRACE enum_closed SEMI  */
#line 7056 "CParse/parser.y"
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
#line 11615 "CParse/parser.c"
    break;

  case 183: /* c_enum_decl: storage_class c_enum_key ename c_enum_inherit LBRACE enum_opened enumlist RBRACE enum_closed storage_after_definition declarator cpp_const initializer c_decl_tail  */
#line 7087 "CParse/parser.y"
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
		 /* swig4ada: what follows the first declarator, which upstream drops ('enum kind { A, B } is_a : 2;' took an int). */
		 if ((yyvsp[-1].dtype).bitfield) Setattr(n, "bitfield", (yyvsp[-1].dtype).bitfield);
		 (yyvsp[0].node) = swig4ada_less_unnamed_bits((yyvsp[0].node), ty, 0);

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
#line 11753 "CParse/parser.c"
    break;

  case 184: /* c_constructor_decl: storage_class type LPAREN parms RPAREN ctor_end  */
#line 7222 "CParse/parser.y"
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
#line 11809 "CParse/parser.c"
    break;

  case 185: /* deduction_guide: storage_class type LPAREN parms RPAREN ARROW type requires_clause_opt SEMI  */
#line 7281 "CParse/parser.y"
                                                                                             {
                    (yyval.node) = 0;
                    Delete((yyvsp[-8].str));
                }
#line 11818 "CParse/parser.c"
    break;

  case 192: /* @12: %empty  */
#line 7305 "CParse/parser.y"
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
#line 11921 "CParse/parser.c"
    break;

  case 193: /* $@13: %empty  */
#line 7402 "CParse/parser.y"
                                          {
		   swig4ada_close_class();     /* swig4ada: the packing which holds at the closing brace. */
               }
#line 11929 "CParse/parser.c"
    break;

  case 194: /* cpp_class_decl: storage_class cpptype idcolon class_virt_specifier_opt inherit LBRACE @12 cpp_members RBRACE $@13 storage_after_definition cpp_opt_declarators  */
#line 7404 "CParse/parser.y"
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
#line 12122 "CParse/parser.c"
    break;

  case 195: /* @14: %empty  */
#line 7595 "CParse/parser.y"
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
#line 12175 "CParse/parser.c"
    break;

  case 196: /* $@15: %empty  */
#line 7642 "CParse/parser.y"
                                        {
	       swig4ada_close_class();     /* swig4ada: the packing which holds at the closing brace. */
	     }
#line 12183 "CParse/parser.c"
    break;

  case 197: /* cpp_class_decl: storage_class cpptype inherit LBRACE @14 cpp_members RBRACE $@15 storage_after_definition cpp_opt_declarators  */
#line 7644 "CParse/parser.y"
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
#line 12370 "CParse/parser.c"
    break;

  case 198: /* storage_after_definition: %empty  */
#line 7830 "CParse/parser.y"
                                  { (yyval.str) = 0; }
#line 12376 "CParse/parser.c"
    break;

  case 199: /* storage_after_definition: STATIC  */
#line 7831 "CParse/parser.y"
                              { (yyval.str) = NewString("static"); }
#line 12382 "CParse/parser.c"
    break;

  case 200: /* storage_after_definition: EXTERN  */
#line 7832 "CParse/parser.y"
                              { (yyval.str) = NewString("extern"); }
#line 12388 "CParse/parser.c"
    break;

  case 201: /* storage_after_definition: TYPEDEF  */
#line 7833 "CParse/parser.y"
                              { (yyval.str) = NewString("typedef"); }
#line 12394 "CParse/parser.c"
    break;

  case 202: /* cpp_opt_declarators: SEMI  */
#line 7836 "CParse/parser.y"
                            { (yyval.node) = 0; }
#line 12400 "CParse/parser.c"
    break;

  case 203: /* cpp_opt_declarators: declarator cpp_const initializer c_decl_tail  */
#line 7837 "CParse/parser.y"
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
#line 12417 "CParse/parser.c"
    break;

  case 204: /* cpp_forward_class_decl: storage_class cpptype idcolon SEMI  */
#line 7854 "CParse/parser.y"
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
#line 12436 "CParse/parser.c"
    break;

  case 205: /* $@16: %empty  */
#line 7874 "CParse/parser.y"
                                                                                     {
		    if (currentOuterClass)
		      Setattr(currentOuterClass, "template_parameters", template_parameters);
		    template_parameters = (yyvsp[-2].tparms);
		    parsing_template_declaration = 1;
		  }
#line 12447 "CParse/parser.c"
    break;

  case 206: /* cpp_template_decl: TEMPLATE LESSTHAN template_parms GREATERTHAN requires_clause_opt $@16 cpp_template_possible  */
#line 7879 "CParse/parser.y"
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
#line 12692 "CParse/parser.c"
    break;

  case 207: /* cpp_template_decl: TEMPLATE_INSTANCE  */
#line 8123 "CParse/parser.y"
                                    {
		  Swig_warning(WARN_PARSE_EXPLICIT_TEMPLATE, cparse_file, cparse_line, "Explicit template instantiation ignored.\n");
                  (yyval.node) = 0; 
		}
#line 12701 "CParse/parser.c"
    break;

  case 208: /* cpp_template_decl: EXTERN TEMPLATE_INSTANCE  */
#line 8129 "CParse/parser.y"
                                           {
		  Swig_warning(WARN_PARSE_EXTERN_TEMPLATE, cparse_file, cparse_line, "Extern template ignored.\n");
                  (yyval.node) = 0; 
                }
#line 12710 "CParse/parser.c"
    break;

  case 212: /* cpp_template_possible: cpp_template_decl  */
#line 8138 "CParse/parser.y"
                                    {
		  (yyval.node) = 0;
                }
#line 12718 "CParse/parser.c"
    break;

  case 213: /* cpp_template_possible: cpp_lambda_decl  */
#line 8141 "CParse/parser.y"
                                  {     /* swig4ada: 'template <class T> auto f = [] (T a) { ... };', which is passed over as one of no template is. */
		  Swig_warning(WARN_CPP11_LAMBDA, cparse_file, cparse_line, "Lambda expressions and closures are not fully supported yet.\n");
		  (yyval.node) = 0;
                }
#line 12727 "CParse/parser.c"
    break;

  case 218: /* @17: %empty  */
#line 8161 "CParse/parser.y"
                                               {
                  String *text = swig4ada_text_to_semicolon();
                  (yyval.node) = Constraint_new_atom("expression");
                  Setattr((yyval.node), "value", text);
                  Delete(text);
                }
#line 12738 "CParse/parser.c"
    break;

  case 219: /* cpp_concept_decl: CONCEPT idcolon EQUAL @17 SEMI  */
#line 8166 "CParse/parser.y"
                                   {
                  (yyval.node) = new_node("concept");
                  Setattr((yyval.node), "name", (yyvsp[-3].str));
                  Setattr((yyval.node), "type", NewString("bool"));
                  Setattr((yyval.node), "constraint", (yyvsp[-1].node));
                }
#line 12749 "CParse/parser.c"
    break;

  case 220: /* template_parms: template_parms_builder  */
#line 8174 "CParse/parser.y"
                                        {
		 (yyval.tparms) = (yyvsp[0].pbuilder).parms;
	       }
#line 12757 "CParse/parser.c"
    break;

  case 221: /* template_parms: %empty  */
#line 8177 "CParse/parser.y"
                        {
		 (yyval.tparms) = 0;
	       }
#line 12765 "CParse/parser.c"
    break;

  case 222: /* template_parms_builder: templateparameter  */
#line 8182 "CParse/parser.y"
                                           {
		    (yyval.pbuilder).parms = (yyval.pbuilder).last = (yyvsp[0].p);
		  }
#line 12773 "CParse/parser.c"
    break;

  case 223: /* template_parms_builder: template_parms_builder COMMA templateparameter  */
#line 8185 "CParse/parser.y"
                                                                       {
		    // Build a linked list in the order specified, but avoiding
		    // a right recursion rule because "Right recursion uses up
		    // space on the Bison stack in proportion to the number of
		    // elements in the sequence".
		    set_nextSibling((yyvsp[-2].pbuilder).last, (yyvsp[0].p));
		    (yyval.pbuilder).parms = (yyvsp[-2].pbuilder).parms;
		    (yyval.pbuilder).last = (yyvsp[0].p);
		  }
#line 12787 "CParse/parser.c"
    break;

  case 224: /* templateparameter: templcpptype def_args  */
#line 8196 "CParse/parser.y"
                                          {
		    (yyval.p) = NewParmWithoutFileLineInfo((yyvsp[-1].type), 0);
		    Setfile((yyval.p), cparse_file);
		    Setline((yyval.p), cparse_line);
		    Setattr((yyval.p), "value", (yyvsp[0].dtype).val);
		    if ((yyvsp[0].dtype).stringval) Setattr((yyval.p), "stringval", (yyvsp[0].dtype).stringval);
		    if ((yyvsp[0].dtype).numval) Setattr((yyval.p), "numval", (yyvsp[0].dtype).numval);
		  }
#line 12800 "CParse/parser.c"
    break;

  case 225: /* templateparameter: TEMPLATE LESSTHAN template_parms GREATERTHAN cpptype idcolon def_args  */
#line 8204 "CParse/parser.y"
                                                                                          {
		    (yyval.p) = NewParmWithoutFileLineInfo(NewStringf("template< %s > %s %s", ParmList_str_defaultargs((yyvsp[-4].tparms)), (yyvsp[-2].type), (yyvsp[-1].str)), (yyvsp[-1].str));
		    swig4ada_pack_of_templates((yyval.p));     /* swig4ada: and in the next. */
		    Setfile((yyval.p), cparse_file);
		    Setline((yyval.p), cparse_line);
		    if ((yyvsp[0].dtype).val) {
		      Setattr((yyval.p), "value", (yyvsp[0].dtype).val);
		    }
		  }
#line 12814 "CParse/parser.c"
    break;

  case 226: /* templateparameter: TEMPLATE LESSTHAN template_parms GREATERTHAN cpptype def_args  */
#line 8213 "CParse/parser.y"
                                                                                  {
		    (yyval.p) = NewParmWithoutFileLineInfo(NewStringf("template< %s > %s", ParmList_str_defaultargs((yyvsp[-3].tparms)), (yyvsp[-1].type)), 0);
		    swig4ada_pack_of_templates((yyval.p));
		    Setfile((yyval.p), cparse_file);
		    Setline((yyval.p), cparse_line);
		    if ((yyvsp[0].dtype).val) {
		      Setattr((yyval.p), "value", (yyvsp[0].dtype).val);
		    }
		  }
#line 12828 "CParse/parser.c"
    break;

  case 227: /* templateparameter: parm  */
#line 8222 "CParse/parser.y"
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
#line 12898 "CParse/parser.c"
    break;

  case 228: /* using_declarator: idcolon  */
#line 8293 "CParse/parser.y"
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
#line 12914 "CParse/parser.c"
    break;

  case 229: /* using_declarator: using_conversion  */
#line 8304 "CParse/parser.y"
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
#line 12930 "CParse/parser.c"
    break;

  case 230: /* using_declarator: idcolon ELLIPSIS  */
#line 8315 "CParse/parser.y"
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
#line 12947 "CParse/parser.c"
    break;

  case 231: /* using_declarator: TYPENAME idcolon  */
#line 8327 "CParse/parser.y"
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
#line 12962 "CParse/parser.c"
    break;

  case 232: /* using_declarator: TYPENAME idcolon ELLIPSIS  */
#line 8337 "CParse/parser.y"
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
#line 12979 "CParse/parser.c"
    break;

  case 233: /* using_declarators: USING using_declarator  */
#line 8351 "CParse/parser.y"
                                           {
                  (yyval.nodebuilder).node = (yyval.nodebuilder).last = (yyvsp[0].node);
             }
#line 12987 "CParse/parser.c"
    break;

  case 234: /* using_declarators: using_declarators COMMA using_declarator  */
#line 8354 "CParse/parser.y"
                                                            {
                  set_nextSibling((yyvsp[-2].nodebuilder).last, (yyvsp[0].node));
                  set_previousSibling((yyvsp[0].node), (yyvsp[-2].nodebuilder).last);
                  (yyval.nodebuilder).node = (yyvsp[-2].nodebuilder).node;
                  (yyval.nodebuilder).last = (yyvsp[0].node);
             }
#line 12998 "CParse/parser.c"
    break;

  case 235: /* cpp_using_decl: using_declarators SEMI  */
#line 8362 "CParse/parser.y"
                                        {
                  (yyval.node) = (yyvsp[-1].nodebuilder).node;
             }
#line 13006 "CParse/parser.c"
    break;

  case 236: /* cpp_using_decl: USING ENUM idcolon SEMI  */
#line 8365 "CParse/parser.y"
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
#line 13036 "CParse/parser.c"
    break;

  case 237: /* cpp_using_decl: USING NAMESPACE idcolon SEMI  */
#line 8390 "CParse/parser.y"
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
#line 13072 "CParse/parser.c"
    break;

  case 238: /* using_conversion: using_scope CONVERSIONOPERATOR type  */
#line 8427 "CParse/parser.y"
                                                       {
                  /* The conversion type was re-fed to the scanner and is reparsed here as 'type',
                     but it is already part of the CONVERSIONOPERATOR name, so it is discarded. */
                  (yyval.str) = NewStringf("%s%s", (yyvsp[-2].str), (yyvsp[-1].str));
                  Delete((yyvsp[-2].str));
                  Delete((yyvsp[-1].str));
                  Delete((yyvsp[0].type));
             }
#line 13085 "CParse/parser.c"
    break;

  case 239: /* using_scope: idtemplate DCOLON  */
#line 8437 "CParse/parser.y"
                                 {
                  (yyval.str) = NewStringf("%s::", (yyvsp[-1].str));
                  Delete((yyvsp[-1].str));
             }
#line 13094 "CParse/parser.c"
    break;

  case 240: /* @18: %empty  */
#line 8443 "CParse/parser.y"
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
#line 13146 "CParse/parser.c"
    break;

  case 241: /* cpp_namespace_decl: NAMESPACE idcolon LBRACE @18 interface RBRACE  */
#line 8489 "CParse/parser.y"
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
#line 13170 "CParse/parser.c"
    break;

  case 242: /* @19: %empty  */
#line 8508 "CParse/parser.y"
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
#line 13189 "CParse/parser.c"
    break;

  case 243: /* cpp_namespace_decl: NAMESPACE LBRACE @19 interface RBRACE  */
#line 8521 "CParse/parser.y"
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
#line 13204 "CParse/parser.c"
    break;

  case 244: /* cpp_namespace_decl: NAMESPACE identifier EQUAL idcolon SEMI  */
#line 8531 "CParse/parser.y"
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
#line 13234 "CParse/parser.c"
    break;

  case 245: /* cpp_members: cpp_members_builder  */
#line 8558 "CParse/parser.y"
                                  {
		 (yyval.node) = (yyvsp[0].nodebuilder).node;
	       }
#line 13242 "CParse/parser.c"
    break;

  case 246: /* cpp_members: cpp_members_builder DOXYGENSTRING  */
#line 8561 "CParse/parser.y"
                                                   {
		 /* Quietly ignore misplaced doxygen string after a member, like Doxygen does */
		 (yyval.node) = (yyvsp[-1].nodebuilder).node;
		 Delete((yyvsp[0].str));
	       }
#line 13252 "CParse/parser.c"
    break;

  case 247: /* cpp_members: %empty  */
#line 8566 "CParse/parser.y"
                        {
		 (yyval.node) = 0;
	       }
#line 13260 "CParse/parser.c"
    break;

  case 248: /* cpp_members: DOXYGENSTRING  */
#line 8569 "CParse/parser.y"
                               {
		 /* Quietly ignore misplaced doxygen string in empty class, like Doxygen does */
		 (yyval.node) = 0;
		 Delete((yyvsp[0].str));
	       }
#line 13270 "CParse/parser.c"
    break;

  case 249: /* cpp_members: error  */
#line 8574 "CParse/parser.y"
                       {
		 Swig_error(cparse_file, cparse_line, "Syntax error in input(3).\n");
		 Exit(EXIT_FAILURE);
	       }
#line 13279 "CParse/parser.c"
    break;

  case 250: /* cpp_members_builder: cpp_member  */
#line 8580 "CParse/parser.y"
                                 {
	     swig4ada_number_member((yyvsp[0].node));     /* swig4ada */
	     (yyval.nodebuilder).node = (yyval.nodebuilder).last = (yyvsp[0].node);
	   }
#line 13288 "CParse/parser.c"
    break;

  case 251: /* cpp_members_builder: cpp_members_builder cpp_member  */
#line 8584 "CParse/parser.y"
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
#line 13316 "CParse/parser.c"
    break;

  case 253: /* cpp_member_no_dox: cpp_constructor_decl  */
#line 8616 "CParse/parser.y"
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
#line 13338 "CParse/parser.c"
    break;

  case 260: /* cpp_member_no_dox: storage_class idcolon SEMI  */
#line 8639 "CParse/parser.y"
                                          {
		 if ((yyvsp[-2].str) && Strstr((yyvsp[-2].str), "friend"))
		   note_a_friend((yyvsp[-1].str));	/* swig4ada: 'friend Keeper;', which names a class with no key. */
		 (yyval.node) = 0; Delete((yyvsp[-2].str));
	       }
#line 13348 "CParse/parser.c"
    break;

  case 267: /* cpp_member_no_dox: anonymous_bitfield  */
#line 8650 "CParse/parser.y"
                                  {
	         (yyval.node) = (yyvsp[0].node);     /* swig4ada: those which follow it in its list. */
	         if ((yyval.node))
	           add_symbols((yyval.node));
	       }
#line 13358 "CParse/parser.c"
    break;

  case 270: /* cpp_member_no_dox: SEMI  */
#line 8657 "CParse/parser.y"
                    { (yyval.node) = 0; }
#line 13364 "CParse/parser.c"
    break;

  case 272: /* cpp_member: DOXYGENSTRING cpp_member_no_dox  */
#line 8660 "CParse/parser.y"
                                               {
	         (yyval.node) = (yyvsp[0].node);
		 set_comment((yyvsp[0].node), (yyvsp[-1].str));
	     }
#line 13373 "CParse/parser.c"
    break;

  case 273: /* cpp_member: cpp_member_no_dox DOXYGENPOSTSTRING  */
#line 8664 "CParse/parser.y"
                                                   {
	         (yyval.node) = (yyvsp[-1].node);
		 set_comment((yyvsp[-1].node), (yyvsp[0].str));
	     }
#line 13382 "CParse/parser.c"
    break;

  case 274: /* $@20: %empty  */
#line 8668 "CParse/parser.y"
                             {
	       extendmode = 1;
	       if (cplus_mode != CPLUS_PUBLIC) {
		 Swig_error(cparse_file,cparse_line,"%%extend can only be used in a public section\n");
	       }
	     }
#line 13393 "CParse/parser.c"
    break;

  case 275: /* cpp_member: EXTEND LBRACE $@20 cpp_members RBRACE  */
#line 8673 "CParse/parser.y"
                                  {
	       extendmode = 0;
	       (yyval.node) = new_node("extend");
	       mark_nodes_as_extend((yyvsp[-1].node));
	       appendChild((yyval.node), (yyvsp[-1].node));
	     }
#line 13404 "CParse/parser.c"
    break;

  case 276: /* cpp_constructor_decl: storage_class type LPAREN parms RPAREN ctor_end  */
#line 8687 "CParse/parser.y"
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
#line 13445 "CParse/parser.c"
    break;

  case 277: /* cpp_destructor_decl: storage_class NOT idtemplate LPAREN parms RPAREN cpp_vend  */
#line 8727 "CParse/parser.y"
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
#line 13491 "CParse/parser.c"
    break;

  case 278: /* cpp_conversion_operator: storage_class CONVERSIONOPERATOR type pointer LPAREN parms RPAREN cpp_vend  */
#line 8772 "CParse/parser.y"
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
#line 13517 "CParse/parser.c"
    break;

  case 279: /* cpp_conversion_operator: storage_class CONVERSIONOPERATOR type AND LPAREN parms RPAREN cpp_vend  */
#line 8793 "CParse/parser.y"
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
#line 13545 "CParse/parser.c"
    break;

  case 280: /* cpp_conversion_operator: storage_class CONVERSIONOPERATOR type LAND LPAREN parms RPAREN cpp_vend  */
#line 8816 "CParse/parser.y"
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
#line 13573 "CParse/parser.c"
    break;

  case 281: /* cpp_conversion_operator: storage_class CONVERSIONOPERATOR type pointer AND LPAREN parms RPAREN cpp_vend  */
#line 8840 "CParse/parser.y"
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
#line 13602 "CParse/parser.c"
    break;

  case 282: /* cpp_conversion_operator: storage_class CONVERSIONOPERATOR type LPAREN parms RPAREN cpp_vend  */
#line 8865 "CParse/parser.y"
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
#line 13628 "CParse/parser.c"
    break;

  case 283: /* cpp_catch_decl: CATCH LPAREN parms RPAREN LBRACE  */
#line 8890 "CParse/parser.y"
                                                  {
                 if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
                 (yyval.node) = 0;
               }
#line 13637 "CParse/parser.c"
    break;

  case 284: /* cpp_static_assert: STATIC_ASSERT LPAREN  */
#line 8898 "CParse/parser.y"
                                         {
                if (skip_balanced('(',')') < 0) Exit(EXIT_FAILURE);
                (yyval.node) = 0;
              }
#line 13646 "CParse/parser.c"
    break;

  case 285: /* cpp_protection_decl: PUBLIC COLON  */
#line 8905 "CParse/parser.y"
                                   { 
                (yyval.node) = new_node("access");
		Setattr((yyval.node),"kind","public");
                cplus_mode = CPLUS_PUBLIC;
              }
#line 13656 "CParse/parser.c"
    break;

  case 286: /* cpp_protection_decl: PRIVATE COLON  */
#line 8912 "CParse/parser.y"
                              { 
                (yyval.node) = new_node("access");
                Setattr((yyval.node),"kind","private");
		cplus_mode = CPLUS_PRIVATE;
	      }
#line 13666 "CParse/parser.c"
    break;

  case 287: /* cpp_protection_decl: PROTECTED COLON  */
#line 8920 "CParse/parser.y"
                                { 
		(yyval.node) = new_node("access");
		Setattr((yyval.node),"kind","protected");
		cplus_mode = CPLUS_PROTECTED;
	      }
#line 13676 "CParse/parser.c"
    break;

  case 298: /* cpp_vend: cpp_const SEMI  */
#line 8943 "CParse/parser.y"
                                { 
                     Clear(scanner_ccode);
                     (yyval.dtype) = (yyvsp[-1].dtype);
               }
#line 13685 "CParse/parser.c"
    break;

  case 299: /* cpp_vend: cpp_const EQUAL definetype SEMI  */
#line 8947 "CParse/parser.y"
                                                 { 
                     Clear(scanner_ccode);
                     (yyval.dtype) = (yyvsp[-3].dtype);
                     (yyval.dtype).val = (yyvsp[-1].dtype).val;
               }
#line 13695 "CParse/parser.c"
    break;

  case 300: /* cpp_vend: cpp_const LBRACE  */
#line 8952 "CParse/parser.y"
                                  { 
                     if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
                     (yyval.dtype) = (yyvsp[-1].dtype);
               }
#line 13704 "CParse/parser.c"
    break;

  case 301: /* anonymous_bitfield: storage_class anon_bitfield_type COLON expr c_decl_tail  */
#line 8959 "CParse/parser.y"
                                                                              {     /* swig4ada: upstream has SEMI in the place of the tail. */
                   Node *n;
                   swig4ada_note_bits((yyvsp[-1].dtype).val, (yyvsp[-3].type), cparse_line, swig4ada_next_member());
                   (yyval.node) = swig4ada_less_unnamed_bits((yyvsp[0].node), (yyvsp[-3].type), 1);
                   for (n = (yyval.node); n; n = nextSibling(n))
                     Setattr(n, "type", (yyvsp[-3].type));
                   Delete((yyvsp[-4].str));
                 }
#line 13717 "CParse/parser.c"
    break;

  case 305: /* anon_bitfield_type: idcolon  */
#line 8973 "CParse/parser.y"
                         { (yyval.type) = (yyvsp[0].str); }
#line 13723 "CParse/parser.c"
    break;

  case 306: /* storage_class: storage_class_list  */
#line 8979 "CParse/parser.y"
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
#line 13772 "CParse/parser.c"
    break;

  case 307: /* storage_class: %empty  */
#line 9023 "CParse/parser.y"
                        { (yyval.str) = 0; }
#line 13778 "CParse/parser.c"
    break;

  case 309: /* storage_class_list: storage_class_list storage_class_raw  */
#line 9027 "CParse/parser.y"
                                                          {
		  if ((yyvsp[-1].intvalue) & (yyvsp[0].intvalue)) {
		    Swig_error(cparse_file, cparse_line, "Repeated storage class or type specifier '%s'\n", storage_class_string((yyvsp[0].intvalue)));
		  }
		  (yyval.intvalue) = (yyvsp[-1].intvalue) | (yyvsp[0].intvalue);
	       }
#line 13789 "CParse/parser.c"
    break;

  case 310: /* storage_class_raw: EXTERN  */
#line 9035 "CParse/parser.y"
                            { (yyval.intvalue) = SWIG_STORAGE_CLASS_EXTERN; }
#line 13795 "CParse/parser.c"
    break;

  case 311: /* storage_class_raw: EXTERN string  */
#line 9036 "CParse/parser.y"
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
#line 13810 "CParse/parser.c"
    break;

  case 312: /* storage_class_raw: STATIC  */
#line 9046 "CParse/parser.y"
                        { (yyval.intvalue) = SWIG_STORAGE_CLASS_STATIC; }
#line 13816 "CParse/parser.c"
    break;

  case 313: /* storage_class_raw: TYPEDEF  */
#line 9047 "CParse/parser.y"
                         { (yyval.intvalue) = SWIG_STORAGE_CLASS_TYPEDEF; }
#line 13822 "CParse/parser.c"
    break;

  case 314: /* storage_class_raw: VIRTUAL  */
#line 9048 "CParse/parser.y"
                         { (yyval.intvalue) = SWIG_STORAGE_CLASS_VIRTUAL; }
#line 13828 "CParse/parser.c"
    break;

  case 315: /* storage_class_raw: FRIEND  */
#line 9049 "CParse/parser.y"
                        { (yyval.intvalue) = SWIG_STORAGE_CLASS_FRIEND; }
#line 13834 "CParse/parser.c"
    break;

  case 316: /* storage_class_raw: EXPLICIT  */
#line 9050 "CParse/parser.y"
                          { (yyval.intvalue) = SWIG_STORAGE_CLASS_EXPLICIT; }
#line 13840 "CParse/parser.c"
    break;

  case 317: /* storage_class_raw: CONSTEXPR  */
#line 9051 "CParse/parser.y"
                           { (yyval.intvalue) = SWIG_STORAGE_CLASS_CONSTEXPR; }
#line 13846 "CParse/parser.c"
    break;

  case 318: /* storage_class_raw: CONSTEVAL  */
#line 9052 "CParse/parser.y"
                           { (yyval.intvalue) = SWIG_STORAGE_CLASS_CONSTEVAL; }
#line 13852 "CParse/parser.c"
    break;

  case 319: /* storage_class_raw: THREAD_LOCAL  */
#line 9053 "CParse/parser.y"
                              { (yyval.intvalue) = SWIG_STORAGE_CLASS_THREAD_LOCAL; }
#line 13858 "CParse/parser.c"
    break;

  case 320: /* parms: rawparms  */
#line 9060 "CParse/parser.y"
                          {
                 Parm *p;
		 (yyval.pl) = (yyvsp[0].pl);
		 p = (yyvsp[0].pl);
                 while (p) {
		   Replace(Getattr(p,"type"),"typename ", "", DOH_REPLACE_ANY);
		   p = nextSibling(p);
                 }
               }
#line 13872 "CParse/parser.c"
    break;

  case 321: /* rawparms: parm  */
#line 9072 "CParse/parser.y"
                       { (yyval.pl) = (yyvsp[0].p); }
#line 13878 "CParse/parser.c"
    break;

  case 322: /* rawparms: parm DOXYGENPOSTSTRING  */
#line 9073 "CParse/parser.y"
                                         {
		  set_comment((yyvsp[-1].p), (yyvsp[0].str));
		  (yyval.pl) = (yyvsp[-1].p);
		}
#line 13887 "CParse/parser.c"
    break;

  case 323: /* rawparms: parm DOXYGENSTRING  */
#line 9077 "CParse/parser.y"
                                     {
		  /* Misplaced doxygen string, attach it to previous parameter, like Doxygen does */
		  set_comment((yyvsp[-1].p), (yyvsp[0].str));
		  (yyval.pl) = (yyvsp[-1].p);
		}
#line 13897 "CParse/parser.c"
    break;

  case 324: /* rawparms: parm COMMA parms  */
#line 9082 "CParse/parser.y"
                                   {
		  if ((yyvsp[0].pl)) {
		    set_nextSibling((yyvsp[-2].p), (yyvsp[0].pl));
		  }
		  (yyval.pl) = (yyvsp[-2].p);
		}
#line 13908 "CParse/parser.c"
    break;

  case 325: /* rawparms: parm DOXYGENPOSTSTRING COMMA parms  */
#line 9088 "CParse/parser.y"
                                                     {
		  if ((yyvsp[0].pl)) {
		    set_nextSibling((yyvsp[-3].p), (yyvsp[0].pl));
		  }
		  set_comment((yyvsp[-3].p), (yyvsp[-2].str));
		  (yyval.pl) = (yyvsp[-3].p);
		}
#line 13920 "CParse/parser.c"
    break;

  case 326: /* rawparms: parm COMMA DOXYGENPOSTSTRING parms  */
#line 9095 "CParse/parser.y"
                                                     {
		  if ((yyvsp[0].pl)) {
		    set_nextSibling((yyvsp[-3].p), (yyvsp[0].pl));
		  }
		  set_comment((yyvsp[-3].p), (yyvsp[-1].str));
		  (yyval.pl) = (yyvsp[-3].p);
		}
#line 13932 "CParse/parser.c"
    break;

  case 327: /* rawparms: %empty  */
#line 9102 "CParse/parser.y"
                         {
		  (yyval.pl) = 0;
		}
#line 13940 "CParse/parser.c"
    break;

  case 328: /* parm_no_dox: rawtype parameter_declarator  */
#line 9107 "CParse/parser.y"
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
#line 13967 "CParse/parser.c"
    break;

  case 329: /* parm_no_dox: auto_parameter_type parameter_declarator  */
#line 9129 "CParse/parser.y"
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
#line 13988 "CParse/parser.c"
    break;

  case 330: /* parm_no_dox: auto_parameter_type ELLIPSIS parameter_declarator  */
#line 9145 "CParse/parser.y"
                                                                    {     /* swig4ada: a pack of them, 'template <auto... N>', 'void f (auto const... a);'. */
                   SwigType *t = (yyvsp[-2].str);
                   SwigType_add_variadic(t);
                   SwigType_push(t, (yyvsp[0].decl).type);
                   (yyval.p) = NewParmWithoutFileLineInfo(t, (yyvsp[0].decl).id);
                   Setfile((yyval.p), cparse_file);
                   Setline((yyval.p), cparse_line);
                }
#line 14001 "CParse/parser.c"
    break;

  case 331: /* parm_no_dox: ELLIPSIS  */
#line 9153 "CParse/parser.y"
                           {
		  SwigType *t = NewString("v(...)");
		  (yyval.p) = NewParmWithoutFileLineInfo(t, 0);
		  Setfile((yyval.p),cparse_file);
		  Setline((yyval.p),cparse_line);
		}
#line 14012 "CParse/parser.c"
    break;

  case 332: /* auto_parameter_type: auto_type  */
#line 9164 "CParse/parser.y"
                                {
                   (yyval.str) = NewString("auto");
                   SwigType_push((yyval.str), (yyvsp[0].str));
                }
#line 14021 "CParse/parser.c"
    break;

  case 333: /* auto_parameter_type: idcolon AUTO  */
#line 9168 "CParse/parser.y"
                               {
                   (yyval.str) = NewStringf("auto.c(%s)", (yyvsp[-1].str));
                }
#line 14029 "CParse/parser.c"
    break;

  case 334: /* auto_parameter_type: idcolon AUTO type_qualifier  */
#line 9171 "CParse/parser.y"
                                              {
                   (yyval.str) = NewStringf("auto.c(%s)", (yyvsp[-2].str));
                   SwigType_push((yyval.str), (yyvsp[0].str));
                }
#line 14038 "CParse/parser.c"
    break;

  case 335: /* auto_parameter_type: type_qualifier idcolon AUTO  */
#line 9175 "CParse/parser.y"
                                              {
                   (yyval.str) = NewStringf("auto.c(%s)", (yyvsp[-1].str));
                   SwigType_push((yyval.str), (yyvsp[-2].str));
                }
#line 14047 "CParse/parser.c"
    break;

  case 336: /* auto_parameter_type: type_qualifier idcolon AUTO type_qualifier  */
#line 9179 "CParse/parser.y"
                                                                            {
                   (yyval.str) = NewStringf("auto.c(%s)", (yyvsp[-2].str));
                   SwigType_push((yyval.str), (yyvsp[0].str));
                   SwigType_push((yyval.str), (yyvsp[-3].str));
                }
#line 14057 "CParse/parser.c"
    break;

  case 337: /* parm: parm_no_dox  */
#line 9186 "CParse/parser.y"
                              {
		  (yyval.p) = (yyvsp[0].p);
		  swig4ada_note_a_parameter((yyval.p));     /* swig4ada */
		}
#line 14066 "CParse/parser.c"
    break;

  case 338: /* parm: DOXYGENSTRING parm_no_dox  */
#line 9190 "CParse/parser.y"
                                            {
		  (yyval.p) = (yyvsp[0].p);
		  set_comment((yyvsp[0].p), (yyvsp[-1].str));
		}
#line 14075 "CParse/parser.c"
    break;

  case 339: /* valparms: valparms_builder  */
#line 9196 "CParse/parser.y"
                            {
		 (yyval.p) = (yyvsp[0].pbuilder).parms;
                 for (Parm *p = (yyval.p); p; p = nextSibling(p)) {
		   if (Getattr(p,"type")) {
		     Replace(Getattr(p,"type"),"typename ", "", DOH_REPLACE_ANY);
		   }
                 }
	       }
#line 14088 "CParse/parser.c"
    break;

  case 340: /* valparms: %empty  */
#line 9204 "CParse/parser.y"
                        {
		 (yyval.p) = 0;
	       }
#line 14096 "CParse/parser.c"
    break;

  case 341: /* valparms_builder: valparm  */
#line 9209 "CParse/parser.y"
                           {
		    (yyval.pbuilder).parms = (yyval.pbuilder).last = (yyvsp[0].p);
		  }
#line 14104 "CParse/parser.c"
    break;

  case 342: /* valparms_builder: valparms_builder COMMA valparm  */
#line 9212 "CParse/parser.y"
                                                       {
		    // Build a linked list in the order specified, but avoiding
		    // a right recursion rule because "Right recursion uses up
		    // space on the Bison stack in proportion to the number of
		    // elements in the sequence".
		    set_nextSibling((yyvsp[-2].pbuilder).last, (yyvsp[0].p));
		    (yyval.pbuilder).parms = (yyvsp[-2].pbuilder).parms;
		    (yyval.pbuilder).last = (yyvsp[0].p);
		  }
#line 14118 "CParse/parser.c"
    break;

  case 343: /* valparm: parm  */
#line 9223 "CParse/parser.y"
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
#line 14160 "CParse/parser.c"
    break;

  case 344: /* valparm: valexpr  */
#line 9260 "CParse/parser.y"
                         {
                  (yyval.p) = NewParmWithoutFileLineInfo(0,0);
                  Setfile((yyval.p),cparse_file);
		  Setline((yyval.p),cparse_line);
		  Setattr((yyval.p),"value",(yyvsp[0].dtype).val);
		  if ((yyvsp[0].dtype).stringval) Setattr((yyval.p), "stringval", (yyvsp[0].dtype).stringval);
		  if ((yyvsp[0].dtype).numval) Setattr((yyval.p), "numval", (yyvsp[0].dtype).numval);
               }
#line 14173 "CParse/parser.c"
    break;

  case 345: /* valparm: valexpr ELLIPSIS  */
#line 9268 "CParse/parser.y"
                                  {
		  /* swig4ada: an expression which is expanded for each element of a pack, '(I + 1)...'. */
		  (yyval.p) = NewParmWithoutFileLineInfo(0,0);
		  Setfile((yyval.p),cparse_file);
		  Setline((yyval.p),cparse_line);
		  Setattr((yyval.p),"value",NewStringf("%s...", (yyvsp[-1].dtype).val));
               }
#line 14185 "CParse/parser.c"
    break;

  case 346: /* def_args: EQUAL definetype  */
#line 9277 "CParse/parser.y"
                                  { 
                 (yyval.dtype) = (yyvsp[0].dtype);
               }
#line 14193 "CParse/parser.c"
    break;

  case 347: /* def_args: TYPE_EQUAL type  */
#line 9280 "CParse/parser.y"
                                 {
		 /* swig4ada: the default of a parameter which is a type, with whatever a declarator adds to one ('class P = T *').
		    Upstream reads an expression there, so that a '*' or an '&' was a syntax error. */
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = (yyvsp[0].type);
		 (yyval.dtype).type = T_UNKNOWN;
	       }
#line 14205 "CParse/parser.c"
    break;

  case 348: /* def_args: TYPE_EQUAL type unnamed_declarator  */
#line 9287 "CParse/parser.y"
                                                    {
		 (yyval.dtype) = default_dtype;
		 SwigType_push((yyvsp[-1].type), (yyvsp[0].decl).type);
		 (yyval.dtype).val = (yyvsp[-1].type);
		 (yyval.dtype).type = T_UNKNOWN;
	       }
#line 14216 "CParse/parser.c"
    break;

  case 349: /* def_args: EQUAL definetype LBRACKET  */
#line 9293 "CParse/parser.y"
                                           {
		 if (skip_balanced('[', ']') < 0) Exit(EXIT_FAILURE);
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).type = T_UNKNOWN;
		 (yyval.dtype).val = (yyvsp[-1].dtype).val;
		 Append((yyval.dtype).val, scanner_ccode);
		 Clear(scanner_ccode);
               }
#line 14229 "CParse/parser.c"
    break;

  case 350: /* def_args: EQUAL LBRACE  */
#line 9301 "CParse/parser.y"
                              {
		 if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewString(scanner_ccode);
		 (yyval.dtype).type = T_UNKNOWN;
	       }
#line 14240 "CParse/parser.c"
    break;

  case 351: /* def_args: %empty  */
#line 9307 "CParse/parser.y"
                        {
		 (yyval.dtype) = default_dtype;
                 (yyval.dtype).type = T_UNKNOWN;
               }
#line 14249 "CParse/parser.c"
    break;

  case 352: /* qualified_parameters: LPAREN parms RPAREN qualifiers_exception_specification  */
#line 9314 "CParse/parser.y"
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
#line 14264 "CParse/parser.c"
    break;

  case 353: /* parameter_declarator: declarator def_args  */
#line 9326 "CParse/parser.y"
                                           {
                 (yyval.decl) = (yyvsp[-1].decl);
		 (yyval.decl).defarg = (yyvsp[0].dtype).val;
		 (yyval.decl).stringdefarg = (yyvsp[0].dtype).stringval;
		 (yyval.decl).numdefarg = (yyvsp[0].dtype).numval;
            }
#line 14275 "CParse/parser.c"
    break;

  case 354: /* parameter_declarator: unnamed_declarator def_args  */
#line 9332 "CParse/parser.y"
                                          {     /* swig4ada: 'abstract_declarator', of upstream. */
	      (yyval.decl) = (yyvsp[-1].decl);
	      (yyval.decl).defarg = (yyvsp[0].dtype).val;
	      (yyval.decl).stringdefarg = (yyvsp[0].dtype).stringval;
	      (yyval.decl).numdefarg = (yyvsp[0].dtype).numval;
            }
#line 14286 "CParse/parser.c"
    break;

  case 355: /* parameter_declarator: def_args  */
#line 9338 "CParse/parser.y"
                       {
	      (yyval.decl) = default_decl;
	      (yyval.decl).defarg = (yyvsp[0].dtype).val;
	      (yyval.decl).stringdefarg = (yyvsp[0].dtype).stringval;
	      (yyval.decl).numdefarg = (yyvsp[0].dtype).numval;
            }
#line 14297 "CParse/parser.c"
    break;

  case 356: /* parameter_declarator: direct_declarator qualified_parameters def_args  */
#line 9348 "CParse/parser.y"
                                                              {
	      (yyval.decl) = (yyvsp[-2].decl);
	      swig4ada_takes_qualified_parameters((yyval.decl), (yyvsp[-1].decl), (yyvsp[0].dtype));
	    }
#line 14306 "CParse/parser.c"
    break;

  case 357: /* parameter_declarator: pointer notso_direct_declarator qualified_parameters def_args  */
#line 9352 "CParse/parser.y"
                                                                            {
	      (yyval.decl) = (yyvsp[-2].decl);
	      swig4ada_takes_qualified_parameters((yyval.decl), (yyvsp[-1].decl), (yyvsp[0].dtype));
	      swig4ada_declares(&(yyval.decl).type, (yyvsp[-3].type));
	    }
#line 14316 "CParse/parser.c"
    break;

  case 358: /* parameter_declarator: pointer AND notso_direct_declarator qualified_parameters def_args  */
#line 9357 "CParse/parser.y"
                                                                                {
	      (yyval.decl) = (yyvsp[-2].decl);
	      swig4ada_takes_qualified_parameters((yyval.decl), (yyvsp[-1].decl), (yyvsp[0].dtype));
	      SwigType_add_reference((yyvsp[-4].type));
	      swig4ada_declares(&(yyval.decl).type, (yyvsp[-4].type));
	    }
#line 14327 "CParse/parser.c"
    break;

  case 359: /* parameter_declarator: AND notso_direct_declarator qualified_parameters def_args  */
#line 9363 "CParse/parser.y"
                                                                        {
	      SwigType *t = NewStringEmpty();
	      (yyval.decl) = (yyvsp[-2].decl);
	      swig4ada_takes_qualified_parameters((yyval.decl), (yyvsp[-1].decl), (yyvsp[0].dtype));
	      SwigType_add_reference(t);
	      swig4ada_declares(&(yyval.decl).type, t);
	    }
#line 14339 "CParse/parser.c"
    break;

  case 360: /* plain_declarator: declarator  */
#line 9372 "CParse/parser.y"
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
#line 14361 "CParse/parser.c"
    break;

  case 361: /* plain_declarator: unnamed_declarator  */
#line 9389 "CParse/parser.y"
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
#line 14383 "CParse/parser.c"
    break;

  case 362: /* plain_declarator: direct_declarator LPAREN parms RPAREN cv_ref_qualifier  */
#line 9408 "CParse/parser.y"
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
#line 14407 "CParse/parser.c"
    break;

  case 363: /* plain_declarator: %empty  */
#line 9427 "CParse/parser.y"
                     {
	      (yyval.decl) = default_decl;
	    }
#line 14415 "CParse/parser.c"
    break;

  case 364: /* declarator: pointer notso_direct_declarator  */
#line 9432 "CParse/parser.y"
                                              {
              (yyval.decl) = (yyvsp[0].decl);
	      if ((yyval.decl).type) {
		SwigType_push((yyvsp[-1].type),(yyval.decl).type);
		Delete((yyval.decl).type);
	      }
	      (yyval.decl).type = (yyvsp[-1].type);
           }
#line 14428 "CParse/parser.c"
    break;

  case 365: /* declarator: pointer AND notso_direct_declarator  */
#line 9440 "CParse/parser.y"
                                                 {
              (yyval.decl) = (yyvsp[0].decl);
	      SwigType_add_reference((yyvsp[-2].type));
              if ((yyval.decl).type) {
		SwigType_push((yyvsp[-2].type),(yyval.decl).type);
		Delete((yyval.decl).type);
	      }
	      (yyval.decl).type = (yyvsp[-2].type);
           }
#line 14442 "CParse/parser.c"
    break;

  case 366: /* declarator: pointer LAND notso_direct_declarator  */
#line 9449 "CParse/parser.y"
                                                  {
              (yyval.decl) = (yyvsp[0].decl);
	      SwigType_add_rvalue_reference((yyvsp[-2].type));
              if ((yyval.decl).type) {
		SwigType_push((yyvsp[-2].type),(yyval.decl).type);
		Delete((yyval.decl).type);
	      }
	      (yyval.decl).type = (yyvsp[-2].type);
           }
#line 14456 "CParse/parser.c"
    break;

  case 367: /* declarator: direct_declarator  */
#line 9458 "CParse/parser.y"
                               {
              (yyval.decl) = (yyvsp[0].decl);
	      if (!(yyval.decl).type) (yyval.decl).type = NewStringEmpty();
           }
#line 14465 "CParse/parser.c"
    break;

  case 368: /* declarator: AND notso_direct_declarator  */
#line 9462 "CParse/parser.y"
                                         {
	     (yyval.decl) = (yyvsp[0].decl);
	     (yyval.decl).type = NewStringEmpty();
	     SwigType_add_reference((yyval.decl).type);
	     if ((yyvsp[0].decl).type) {
	       SwigType_push((yyval.decl).type,(yyvsp[0].decl).type);
	       Delete((yyvsp[0].decl).type);
	     }
           }
#line 14479 "CParse/parser.c"
    break;

  case 369: /* declarator: LAND notso_direct_declarator  */
#line 9471 "CParse/parser.y"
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
#line 14495 "CParse/parser.c"
    break;

  case 370: /* declarator: further_member_pointer notso_direct_declarator  */
#line 9482 "CParse/parser.y"
                                                            {     /* swig4ada: 'int C::**p', 'int C::* const &p'. */
	     (yyval.decl) = (yyvsp[0].decl);
	     if ((yyval.decl).type) {
	       SwigType_push((yyvsp[-1].type),(yyval.decl).type);
	       Delete((yyval.decl).type);
	     }
	     (yyval.decl).type = (yyvsp[-1].type);
	   }
#line 14508 "CParse/parser.c"
    break;

  case 371: /* declarator: idcolon DSTAR notso_direct_declarator  */
#line 9490 "CParse/parser.y"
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
#line 14524 "CParse/parser.c"
    break;

  case 372: /* declarator: pointer idcolon DSTAR notso_direct_declarator  */
#line 9501 "CParse/parser.y"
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
#line 14541 "CParse/parser.c"
    break;

  case 373: /* declarator: idcolon DSTAR type_qualifier notso_direct_declarator  */
#line 9516 "CParse/parser.y"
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
#line 14558 "CParse/parser.c"
    break;

  case 374: /* declarator: pointer idcolon DSTAR type_qualifier notso_direct_declarator  */
#line 9528 "CParse/parser.y"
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
#line 14576 "CParse/parser.c"
    break;

  case 375: /* declarator: pointer idcolon DSTAR AND notso_direct_declarator  */
#line 9541 "CParse/parser.y"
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
#line 14591 "CParse/parser.c"
    break;

  case 376: /* declarator: idcolon DSTAR AND notso_direct_declarator  */
#line 9551 "CParse/parser.y"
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
#line 14607 "CParse/parser.c"
    break;

  case 377: /* declarator: pointer ELLIPSIS notso_direct_declarator  */
#line 9565 "CParse/parser.y"
                                                       {
              (yyval.decl) = (yyvsp[0].decl);
	      if ((yyval.decl).type) {
		SwigType_push((yyvsp[-2].type),(yyval.decl).type);
		Delete((yyval.decl).type);
	      }
	      (yyval.decl).type = (yyvsp[-2].type);
	      SwigType_add_variadic((yyval.decl).type);
           }
#line 14621 "CParse/parser.c"
    break;

  case 378: /* declarator: pointer AND ELLIPSIS notso_direct_declarator  */
#line 9574 "CParse/parser.y"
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
#line 14636 "CParse/parser.c"
    break;

  case 379: /* declarator: pointer LAND ELLIPSIS notso_direct_declarator  */
#line 9584 "CParse/parser.y"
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
#line 14651 "CParse/parser.c"
    break;

  case 380: /* declarator: AND ELLIPSIS notso_direct_declarator  */
#line 9594 "CParse/parser.y"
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
#line 14666 "CParse/parser.c"
    break;

  case 381: /* declarator: LAND ELLIPSIS notso_direct_declarator  */
#line 9604 "CParse/parser.y"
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
#line 14683 "CParse/parser.c"
    break;

  case 382: /* declarator: idcolon DSTAR ELLIPSIS notso_direct_declarator  */
#line 9616 "CParse/parser.y"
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
#line 14700 "CParse/parser.c"
    break;

  case 383: /* declarator: pointer idcolon DSTAR ELLIPSIS notso_direct_declarator  */
#line 9628 "CParse/parser.y"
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
#line 14718 "CParse/parser.c"
    break;

  case 384: /* declarator: pointer idcolon DSTAR AND ELLIPSIS notso_direct_declarator  */
#line 9641 "CParse/parser.y"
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
#line 14734 "CParse/parser.c"
    break;

  case 385: /* declarator: pointer idcolon DSTAR LAND ELLIPSIS notso_direct_declarator  */
#line 9652 "CParse/parser.y"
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
#line 14750 "CParse/parser.c"
    break;

  case 386: /* declarator: idcolon DSTAR AND ELLIPSIS notso_direct_declarator  */
#line 9663 "CParse/parser.y"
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
#line 14767 "CParse/parser.c"
    break;

  case 387: /* declarator: idcolon DSTAR LAND ELLIPSIS notso_direct_declarator  */
#line 9675 "CParse/parser.y"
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
#line 14784 "CParse/parser.c"
    break;

  case 388: /* notso_direct_declarator: idcolon  */
#line 9689 "CParse/parser.y"
                                  {
                /* Note: This is non-standard C.  Template declarator is allowed to follow an identifier */
		 (yyval.decl) = default_decl;
                 (yyval.decl).id = Char((yyvsp[0].str));
                  }
#line 14794 "CParse/parser.c"
    break;

  case 389: /* notso_direct_declarator: NOT idcolon  */
#line 9694 "CParse/parser.y"
                                {
		  (yyval.decl) = default_decl;
                  (yyval.decl).id = Char(NewStringf("~%s",(yyvsp[0].str)));
                  }
#line 14803 "CParse/parser.c"
    break;

  case 390: /* notso_direct_declarator: LPAREN idcolon RPAREN  */
#line 9700 "CParse/parser.y"
                                         {
		  (yyval.decl) = default_decl;
                  (yyval.decl).id = Char((yyvsp[-1].str));
                  }
#line 14812 "CParse/parser.c"
    break;

  case 391: /* notso_direct_declarator: LPAREN pointer notso_direct_declarator RPAREN  */
#line 9712 "CParse/parser.y"
                                                                      {
		    (yyval.decl) = (yyvsp[-1].decl);
		    if ((yyval.decl).type) {
		      SwigType_push((yyvsp[-2].type),(yyval.decl).type);
		      Delete((yyval.decl).type);
		    }
		    (yyval.decl).type = (yyvsp[-2].type);
                  }
#line 14825 "CParse/parser.c"
    break;

  case 392: /* notso_direct_declarator: LPAREN pointer notso_direct_declarator type_qualifier RPAREN  */
#line 9723 "CParse/parser.y"
                                                                                     {
		    (yyval.decl) = (yyvsp[-2].decl);
		    swig4ada_qualified_function_returns(&(yyval.decl).type, (yyvsp[-1].str), (yyvsp[-3].type));
                  }
#line 14834 "CParse/parser.c"
    break;

  case 393: /* notso_direct_declarator: LPAREN idcolon DSTAR direct_declarator type_qualifier RPAREN  */
#line 9727 "CParse/parser.y"
                                                                                     {
		    SwigType *t = NewStringEmpty();
		    (yyval.decl) = (yyvsp[-2].decl);
		    SwigType_add_memberpointer(t, (yyvsp[-4].str));
		    swig4ada_qualified_function_returns(&(yyval.decl).type, (yyvsp[-1].str), t);
                  }
#line 14845 "CParse/parser.c"
    break;

  case 394: /* notso_direct_declarator: LPAREN AND notso_direct_declarator RPAREN  */
#line 9733 "CParse/parser.y"
                                                                  {
		    SwigType *t = NewStringEmpty();
		    (yyval.decl) = (yyvsp[-1].decl);
		    SwigType_add_reference(t);
		    swig4ada_declares(&(yyval.decl).type, t);
                  }
#line 14856 "CParse/parser.c"
    break;

  case 395: /* notso_direct_declarator: LPAREN AND notso_direct_declarator type_qualifier RPAREN  */
#line 9739 "CParse/parser.y"
                                                                                 {
		    SwigType *t = NewStringEmpty();
		    (yyval.decl) = (yyvsp[-2].decl);
		    SwigType_add_reference(t);
		    swig4ada_qualified_function_returns(&(yyval.decl).type, (yyvsp[-1].str), t);
                  }
#line 14867 "CParse/parser.c"
    break;

  case 396: /* notso_direct_declarator: LPAREN LAND notso_direct_declarator RPAREN  */
#line 9745 "CParse/parser.y"
                                                                   {
		    SwigType *t = NewStringEmpty();
		    (yyval.decl) = (yyvsp[-1].decl);
		    SwigType_add_rvalue_reference(t);
		    swig4ada_declares(&(yyval.decl).type, t);
                  }
#line 14878 "CParse/parser.c"
    break;

  case 397: /* notso_direct_declarator: LPAREN pointer AND notso_direct_declarator type_qualifier RPAREN  */
#line 9751 "CParse/parser.y"
                                                                                         {     /* swig4ada: 'int (*const& get () const) (int);'. */
		    (yyval.decl) = (yyvsp[-2].decl);
		    SwigType_add_reference((yyvsp[-4].type));
		    swig4ada_qualified_function_returns(&(yyval.decl).type, (yyvsp[-1].str), (yyvsp[-4].type));
                  }
#line 14888 "CParse/parser.c"
    break;

  case 398: /* notso_direct_declarator: LPAREN pointer AND notso_direct_declarator RPAREN  */
#line 9756 "CParse/parser.y"
                                                                          {
		    (yyval.decl) = (yyvsp[-1].decl);
		    SwigType_add_reference((yyvsp[-3].type));
		    swig4ada_declares(&(yyval.decl).type, (yyvsp[-3].type));
                  }
#line 14898 "CParse/parser.c"
    break;

  case 399: /* notso_direct_declarator: LPAREN idcolon DSTAR declarator RPAREN  */
#line 9761 "CParse/parser.y"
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
#line 14914 "CParse/parser.c"
    break;

  case 400: /* notso_direct_declarator: LPAREN idcolon DSTAR type_qualifier declarator RPAREN  */
#line 9773 "CParse/parser.y"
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
#line 14930 "CParse/parser.c"
    break;

  case 401: /* notso_direct_declarator: LPAREN idcolon DSTAR abstract_declarator RPAREN  */
#line 9784 "CParse/parser.y"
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
#line 14945 "CParse/parser.c"
    break;

  case 402: /* notso_direct_declarator: LPAREN idcolon DSTAR type_qualifier abstract_declarator RPAREN  */
#line 9794 "CParse/parser.y"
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
#line 14961 "CParse/parser.c"
    break;

  case 403: /* notso_direct_declarator: notso_direct_declarator LBRACKET RBRACKET  */
#line 9805 "CParse/parser.y"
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
#line 14977 "CParse/parser.c"
    break;

  case 404: /* notso_direct_declarator: notso_direct_declarator LBRACKET expr RBRACKET  */
#line 9816 "CParse/parser.y"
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
#line 14993 "CParse/parser.c"
    break;

  case 405: /* notso_direct_declarator: notso_direct_declarator LPAREN parms RPAREN  */
#line 9827 "CParse/parser.y"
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
#line 15015 "CParse/parser.c"
    break;

  case 406: /* direct_declarator: idcolon  */
#line 9846 "CParse/parser.y"
                            {
                /* Note: This is non-standard C.  Template declarator is allowed to follow an identifier */
		 (yyval.decl) = default_decl;
                 (yyval.decl).id = Char((yyvsp[0].str));
                  }
#line 15025 "CParse/parser.c"
    break;

  case 407: /* direct_declarator: NOT idcolon  */
#line 9852 "CParse/parser.y"
                                {
		  (yyval.decl) = default_decl;
                  (yyval.decl).id = Char(NewStringf("~%s",(yyvsp[0].str)));
                  }
#line 15034 "CParse/parser.c"
    break;

  case 408: /* direct_declarator: LPAREN pointer direct_declarator RPAREN  */
#line 9865 "CParse/parser.y"
                                                                {
		    (yyval.decl) = (yyvsp[-1].decl);
		    if ((yyval.decl).type) {
		      SwigType_push((yyvsp[-2].type),(yyval.decl).type);
		      Delete((yyval.decl).type);
		    }
		    (yyval.decl).type = (yyvsp[-2].type);
                  }
#line 15047 "CParse/parser.c"
    break;

  case 409: /* direct_declarator: LPAREN pointer direct_declarator type_qualifier RPAREN  */
#line 9877 "CParse/parser.y"
                                                                               {
		    (yyval.decl) = (yyvsp[-2].decl);
		    swig4ada_qualified_function_returns(&(yyval.decl).type, (yyvsp[-1].str), (yyvsp[-3].type));
                  }
#line 15056 "CParse/parser.c"
    break;

  case 410: /* direct_declarator: LPAREN idcolon DSTAR direct_declarator type_qualifier RPAREN  */
#line 9882 "CParse/parser.y"
                                                                                     {
		    SwigType *t = NewStringEmpty();
		    (yyval.decl) = (yyvsp[-2].decl);
		    SwigType_add_memberpointer(t, (yyvsp[-4].str));
		    swig4ada_qualified_function_returns(&(yyval.decl).type, (yyvsp[-1].str), t);
                  }
#line 15067 "CParse/parser.c"
    break;

  case 411: /* direct_declarator: LPAREN AND direct_declarator RPAREN  */
#line 9888 "CParse/parser.y"
                                                            {     /* swig4ada: a function in the brackets returns the reference ('int (&f ()) [3];'). */
		    SwigType *t = NewStringEmpty();
                    (yyval.decl) = (yyvsp[-1].decl);
		    SwigType_add_reference(t);
		    swig4ada_declares(&(yyval.decl).type, t);
                  }
#line 15078 "CParse/parser.c"
    break;

  case 412: /* direct_declarator: LPAREN pointer AND direct_declarator type_qualifier RPAREN  */
#line 9894 "CParse/parser.y"
                                                                                   {     /* swig4ada: 'int (*const& get () const) (int);'. */
		    (yyval.decl) = (yyvsp[-2].decl);
		    SwigType_add_reference((yyvsp[-4].type));
		    swig4ada_qualified_function_returns(&(yyval.decl).type, (yyvsp[-1].str), (yyvsp[-4].type));
                  }
#line 15088 "CParse/parser.c"
    break;

  case 413: /* direct_declarator: LPAREN pointer AND direct_declarator RPAREN  */
#line 9899 "CParse/parser.y"
                                                                    {     /* swig4ada: 'int (*&r) (int)'. */
		    (yyval.decl) = (yyvsp[-1].decl);
		    SwigType_add_reference((yyvsp[-3].type));
		    swig4ada_declares(&(yyval.decl).type, (yyvsp[-3].type));
                  }
#line 15098 "CParse/parser.c"
    break;

  case 414: /* direct_declarator: LPAREN AND direct_declarator type_qualifier RPAREN  */
#line 9904 "CParse/parser.y"
                                                                           {     /* swig4ada: 'int (&f () const) [3];'. */
		    SwigType *t = NewStringEmpty();
		    (yyval.decl) = (yyvsp[-2].decl);
		    SwigType_add_reference(t);
		    swig4ada_qualified_function_returns(&(yyval.decl).type, (yyvsp[-1].str), t);
                  }
#line 15109 "CParse/parser.c"
    break;

  case 415: /* direct_declarator: LPAREN LAND direct_declarator RPAREN  */
#line 9910 "CParse/parser.y"
                                                             {     /* swig4ada: a function in the brackets returns the reference ('int (&f ()) [3];'). */
		    SwigType *t = NewStringEmpty();
                    (yyval.decl) = (yyvsp[-1].decl);
		    SwigType_add_rvalue_reference(t);
		    swig4ada_declares(&(yyval.decl).type, t);
                  }
#line 15120 "CParse/parser.c"
    break;

  case 416: /* direct_declarator: LPAREN idcolon DSTAR declarator RPAREN  */
#line 9916 "CParse/parser.y"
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
#line 15136 "CParse/parser.c"
    break;

  case 417: /* direct_declarator: LPAREN idcolon DSTAR type_qualifier declarator RPAREN  */
#line 9927 "CParse/parser.y"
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
#line 15153 "CParse/parser.c"
    break;

  case 418: /* direct_declarator: LPAREN idcolon DSTAR abstract_declarator RPAREN  */
#line 9939 "CParse/parser.y"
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
#line 15169 "CParse/parser.c"
    break;

  case 419: /* direct_declarator: LPAREN idcolon DSTAR type_qualifier abstract_declarator RPAREN  */
#line 9950 "CParse/parser.y"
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
#line 15186 "CParse/parser.c"
    break;

  case 420: /* direct_declarator: direct_declarator LBRACKET RBRACKET  */
#line 9962 "CParse/parser.y"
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
#line 15202 "CParse/parser.c"
    break;

  case 421: /* direct_declarator: direct_declarator LBRACKET expr RBRACKET  */
#line 9973 "CParse/parser.y"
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
#line 15218 "CParse/parser.c"
    break;

  case 422: /* direct_declarator: direct_declarator LPAREN parms RPAREN  */
#line 9984 "CParse/parser.y"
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
#line 15240 "CParse/parser.c"
    break;

  case 423: /* direct_declarator: OPERATOR ID LPAREN parms RPAREN  */
#line 10006 "CParse/parser.y"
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
#line 15256 "CParse/parser.c"
    break;

  case 424: /* abstract_declarator: pointer variadic_opt  */
#line 10019 "CParse/parser.y"
                                           {
		    (yyval.decl) = default_decl;
		    (yyval.decl).type = (yyvsp[-1].type);
		    if ((yyvsp[0].intvalue)) SwigType_add_variadic((yyval.decl).type);
                  }
#line 15266 "CParse/parser.c"
    break;

  case 425: /* abstract_declarator: pointer direct_abstract_declarator  */
#line 10024 "CParse/parser.y"
                                                       { 
                     (yyval.decl) = (yyvsp[0].decl);
                     SwigType_push((yyvsp[-1].type),(yyvsp[0].decl).type);
		     (yyval.decl).type = (yyvsp[-1].type);
		     Delete((yyvsp[0].decl).type);
                  }
#line 15277 "CParse/parser.c"
    break;

  case 426: /* abstract_declarator: pointer AND variadic_opt  */
#line 10030 "CParse/parser.y"
                                             {
		    (yyval.decl) = default_decl;
		    (yyval.decl).type = (yyvsp[-2].type);
		    SwigType_add_reference((yyval.decl).type);
		    if ((yyvsp[0].intvalue)) SwigType_add_variadic((yyval.decl).type);
		  }
#line 15288 "CParse/parser.c"
    break;

  case 427: /* abstract_declarator: pointer LAND variadic_opt  */
#line 10036 "CParse/parser.y"
                                              {
		    (yyval.decl) = default_decl;
		    (yyval.decl).type = (yyvsp[-2].type);
		    SwigType_add_rvalue_reference((yyval.decl).type);
		    if ((yyvsp[0].intvalue)) SwigType_add_variadic((yyval.decl).type);
		  }
#line 15299 "CParse/parser.c"
    break;

  case 428: /* abstract_declarator: pointer AND direct_abstract_declarator  */
#line 10042 "CParse/parser.y"
                                                           {
		    (yyval.decl) = (yyvsp[0].decl);
		    SwigType_add_reference((yyvsp[-2].type));
		    if ((yyval.decl).type) {
		      SwigType_push((yyvsp[-2].type),(yyval.decl).type);
		      Delete((yyval.decl).type);
		    }
		    (yyval.decl).type = (yyvsp[-2].type);
                  }
#line 15313 "CParse/parser.c"
    break;

  case 429: /* abstract_declarator: pointer LAND direct_abstract_declarator  */
#line 10051 "CParse/parser.y"
                                                            {
		    (yyval.decl) = (yyvsp[0].decl);
		    SwigType_add_rvalue_reference((yyvsp[-2].type));
		    if ((yyval.decl).type) {
		      SwigType_push((yyvsp[-2].type),(yyval.decl).type);
		      Delete((yyval.decl).type);
		    }
		    (yyval.decl).type = (yyvsp[-2].type);
                  }
#line 15327 "CParse/parser.c"
    break;

  case 431: /* abstract_declarator: AND direct_abstract_declarator  */
#line 10061 "CParse/parser.y"
                                                   {
		    (yyval.decl) = (yyvsp[0].decl);
		    (yyval.decl).type = NewStringEmpty();
		    SwigType_add_reference((yyval.decl).type);
		    if ((yyvsp[0].decl).type) {
		      SwigType_push((yyval.decl).type,(yyvsp[0].decl).type);
		      Delete((yyvsp[0].decl).type);
		    }
                  }
#line 15341 "CParse/parser.c"
    break;

  case 432: /* abstract_declarator: LAND direct_abstract_declarator  */
#line 10070 "CParse/parser.y"
                                                    {
		    (yyval.decl) = (yyvsp[0].decl);
		    (yyval.decl).type = NewStringEmpty();
		    SwigType_add_rvalue_reference((yyval.decl).type);
		    if ((yyvsp[0].decl).type) {
		      SwigType_push((yyval.decl).type,(yyvsp[0].decl).type);
		      Delete((yyvsp[0].decl).type);
		    }
                  }
#line 15355 "CParse/parser.c"
    break;

  case 433: /* abstract_declarator: AND variadic_opt  */
#line 10079 "CParse/parser.y"
                                     {
		    (yyval.decl) = default_decl;
                    (yyval.decl).type = NewStringEmpty();
		    SwigType_add_reference((yyval.decl).type);
		    if ((yyvsp[0].intvalue)) SwigType_add_variadic((yyval.decl).type);
                  }
#line 15366 "CParse/parser.c"
    break;

  case 434: /* abstract_declarator: LAND variadic_opt  */
#line 10085 "CParse/parser.y"
                                      {
		    (yyval.decl) = default_decl;
                    (yyval.decl).type = NewStringEmpty();
		    SwigType_add_rvalue_reference((yyval.decl).type);
		    if ((yyvsp[0].intvalue)) SwigType_add_variadic((yyval.decl).type);
                  }
#line 15377 "CParse/parser.c"
    break;

  case 435: /* abstract_declarator: idcolon DSTAR  */
#line 10091 "CParse/parser.y"
                                  { 
		    (yyval.decl) = default_decl;
		    (yyval.decl).type = NewStringEmpty();
                    SwigType_add_memberpointer((yyval.decl).type,(yyvsp[-1].str));
      	          }
#line 15387 "CParse/parser.c"
    break;

  case 436: /* abstract_declarator: idcolon DSTAR type_qualifier  */
#line 10096 "CParse/parser.y"
                                                 {
		    (yyval.decl) = default_decl;
		    (yyval.decl).type = NewStringEmpty();
		    SwigType_add_memberpointer((yyval.decl).type, (yyvsp[-2].str));
		    SwigType_push((yyval.decl).type, (yyvsp[0].str));
		  }
#line 15398 "CParse/parser.c"
    break;

  case 437: /* abstract_declarator: pointer idcolon DSTAR  */
#line 10102 "CParse/parser.y"
                                          { 
		    (yyval.decl) = default_decl;
		    SwigType *t = NewStringEmpty();
                    (yyval.decl).type = (yyvsp[-2].type);
		    SwigType_add_memberpointer(t,(yyvsp[-1].str));
		    SwigType_push((yyval.decl).type,t);
		    Delete(t);
                  }
#line 15411 "CParse/parser.c"
    break;

  case 438: /* abstract_declarator: pointer idcolon DSTAR direct_abstract_declarator  */
#line 10110 "CParse/parser.y"
                                                                     { 
		    (yyval.decl) = (yyvsp[0].decl);
		    SwigType_add_memberpointer((yyvsp[-3].type),(yyvsp[-2].str));
		    if ((yyval.decl).type) {
		      SwigType_push((yyvsp[-3].type),(yyval.decl).type);
		      Delete((yyval.decl).type);
		    }
		    (yyval.decl).type = (yyvsp[-3].type);
                  }
#line 15425 "CParse/parser.c"
    break;

  case 439: /* direct_abstract_declarator: direct_abstract_declarator LBRACKET RBRACKET  */
#line 10121 "CParse/parser.y"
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
#line 15441 "CParse/parser.c"
    break;

  case 440: /* direct_abstract_declarator: direct_abstract_declarator LBRACKET expr RBRACKET  */
#line 10132 "CParse/parser.y"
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
#line 15457 "CParse/parser.c"
    break;

  case 441: /* direct_abstract_declarator: LBRACKET RBRACKET  */
#line 10143 "CParse/parser.y"
                                      { 
		    (yyval.decl) = default_decl;
		    (yyval.decl).type = NewStringEmpty();
		    SwigType_add_array((yyval.decl).type,"");
                  }
#line 15467 "CParse/parser.c"
    break;

  case 442: /* direct_abstract_declarator: LBRACKET expr RBRACKET  */
#line 10148 "CParse/parser.y"
                                           { 
		    (yyval.decl) = default_decl;
		    (yyval.decl).type = NewStringEmpty();
		    SwigType_add_array((yyval.decl).type,(yyvsp[-1].dtype).val);
		  }
#line 15477 "CParse/parser.c"
    break;

  case 443: /* direct_abstract_declarator: LPAREN abstract_declarator RPAREN  */
#line 10153 "CParse/parser.y"
                                                      {
                    (yyval.decl) = (yyvsp[-1].decl);
		  }
#line 15485 "CParse/parser.c"
    break;

  case 444: /* direct_abstract_declarator: direct_abstract_declarator LPAREN parms RPAREN  */
#line 10156 "CParse/parser.y"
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
#line 15519 "CParse/parser.c"
    break;

  case 445: /* direct_abstract_declarator: direct_abstract_declarator LPAREN parms RPAREN qualifiers_of_a_type  */
#line 10185 "CParse/parser.y"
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
#line 15542 "CParse/parser.c"
    break;

  case 446: /* direct_abstract_declarator: LPAREN parms RPAREN  */
#line 10203 "CParse/parser.y"
                                        {
		    (yyval.decl) = default_decl;
                    (yyval.decl).type = NewStringEmpty();
                    SwigType_add_function((yyval.decl).type,(yyvsp[-1].pl));
		    (yyval.decl).parms = (yyvsp[-1].pl);
		    (yyval.decl).have_parms = 1;
                  }
#line 15554 "CParse/parser.c"
    break;

  case 447: /* direct_abstract_declarator: LPAREN parms RPAREN qualifiers_of_a_type  */
#line 10210 "CParse/parser.y"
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
#line 15569 "CParse/parser.c"
    break;

  case 448: /* pointer: pointer STAR type_qualifier  */
#line 10223 "CParse/parser.y"
                                             {
	     (yyval.type) = (yyvsp[-2].type);
             SwigType_add_pointer((yyval.type));
	     SwigType_push((yyval.type),(yyvsp[0].str));
           }
#line 15579 "CParse/parser.c"
    break;

  case 449: /* pointer: pointer STAR  */
#line 10228 "CParse/parser.y"
                              {
	     (yyval.type) = (yyvsp[-1].type);
	     SwigType_add_pointer((yyval.type));
	   }
#line 15588 "CParse/parser.c"
    break;

  case 450: /* pointer: STAR type_qualifier  */
#line 10232 "CParse/parser.y"
                                 {
	     (yyval.type) = NewStringEmpty();
	     SwigType_add_pointer((yyval.type));
	     SwigType_push((yyval.type),(yyvsp[0].str));
           }
#line 15598 "CParse/parser.c"
    break;

  case 451: /* pointer: STAR  */
#line 10237 "CParse/parser.y"
                  {
	     (yyval.type) = NewStringEmpty();
	     SwigType_add_pointer((yyval.type));
           }
#line 15607 "CParse/parser.c"
    break;

  case 452: /* further_member_pointer: idcolon DSTAR member_pointer_tail  */
#line 10247 "CParse/parser.y"
                                                           {
	     (yyval.type) = NewStringEmpty();
	     SwigType_add_memberpointer((yyval.type),(yyvsp[-2].str));
	     SwigType_push((yyval.type),(yyvsp[0].type));
	     Delete((yyvsp[0].type));
           }
#line 15618 "CParse/parser.c"
    break;

  case 453: /* further_member_pointer: pointer idcolon DSTAR member_pointer_tail  */
#line 10253 "CParse/parser.y"
                                                       {
	     (yyval.type) = (yyvsp[-3].type);
	     SwigType_add_memberpointer((yyval.type),(yyvsp[-2].str));
	     SwigType_push((yyval.type),(yyvsp[0].type));
	     Delete((yyvsp[0].type));
           }
#line 15629 "CParse/parser.c"
    break;

  case 455: /* member_pointer_tail: pointer AND  */
#line 10262 "CParse/parser.y"
                         {
	     (yyval.type) = (yyvsp[-1].type);
	     SwigType_add_reference((yyval.type));
           }
#line 15638 "CParse/parser.c"
    break;

  case 456: /* member_pointer_tail: pointer LAND  */
#line 10266 "CParse/parser.y"
                          {
	     (yyval.type) = (yyvsp[-1].type);
	     SwigType_add_rvalue_reference((yyval.type));
           }
#line 15647 "CParse/parser.c"
    break;

  case 457: /* member_pointer_tail: type_qualifier AND  */
#line 10270 "CParse/parser.y"
                                {
	     (yyval.type) = (yyvsp[-1].str);
	     SwigType_add_reference((yyval.type));
           }
#line 15656 "CParse/parser.c"
    break;

  case 458: /* member_pointer_tail: type_qualifier LAND  */
#line 10274 "CParse/parser.y"
                                 {     /* 'int C::* const &&' */
	     (yyval.type) = (yyvsp[-1].str);
	     SwigType_add_rvalue_reference((yyval.type));
           }
#line 15665 "CParse/parser.c"
    break;

  case 459: /* member_pointer_tail: type_qualifier pointer  */
#line 10278 "CParse/parser.y"
                                    {
	     (yyval.type) = (yyvsp[-1].str);
	     SwigType_push((yyval.type),(yyvsp[0].type));
	     Delete((yyvsp[0].type));
           }
#line 15675 "CParse/parser.c"
    break;

  case 460: /* member_pointer_tail: type_qualifier pointer AND  */
#line 10283 "CParse/parser.y"
                                        {
	     (yyval.type) = (yyvsp[-2].str);
	     SwigType_push((yyval.type),(yyvsp[-1].type));
	     SwigType_add_reference((yyval.type));
	     Delete((yyvsp[-1].type));
           }
#line 15686 "CParse/parser.c"
    break;

  case 462: /* unnamed_declarator: direct_abstract_declarator ELLIPSIS  */
#line 10292 "CParse/parser.y"
                                                 {     /* A pack of the types of functions, 'T (int)...'. */
	     (yyval.decl) = (yyvsp[-1].decl);
	     SwigType_add_variadic((yyval.decl).type);
           }
#line 15695 "CParse/parser.c"
    break;

  case 463: /* unnamed_declarator: idcolon DSTAR AND  */
#line 10296 "CParse/parser.y"
                               {     /* 'int C::*&' */
	     (yyval.decl) = default_decl;
	     (yyval.decl).type = NewStringEmpty();
	     SwigType_add_memberpointer((yyval.decl).type,(yyvsp[-2].str));
	     SwigType_add_reference((yyval.decl).type);
           }
#line 15706 "CParse/parser.c"
    break;

  case 464: /* unnamed_declarator: idcolon DSTAR LAND  */
#line 10302 "CParse/parser.y"
                                {     /* 'int C::*&&' */
	     (yyval.decl) = default_decl;
	     (yyval.decl).type = NewStringEmpty();
	     SwigType_add_memberpointer((yyval.decl).type,(yyvsp[-2].str));
	     SwigType_add_rvalue_reference((yyval.decl).type);
           }
#line 15717 "CParse/parser.c"
    break;

  case 465: /* unnamed_declarator: pointer idcolon DSTAR AND  */
#line 10308 "CParse/parser.y"
                                       {
	     (yyval.decl) = default_decl;
	     (yyval.decl).type = (yyvsp[-3].type);
	     SwigType_add_memberpointer((yyval.decl).type,(yyvsp[-2].str));
	     SwigType_add_reference((yyval.decl).type);
           }
#line 15728 "CParse/parser.c"
    break;

  case 466: /* unnamed_declarator: idcolon DSTAR direct_abstract_declarator  */
#line 10314 "CParse/parser.y"
                                                      {     /* 'int C::* [3]' */
	     (yyval.decl) = (yyvsp[0].decl);
	     SwigType *t = NewStringEmpty();
	     SwigType_add_memberpointer(t,(yyvsp[-2].str));
	     SwigType_push(t,(yyval.decl).type);
	     Delete((yyval.decl).type);
	     (yyval.decl).type = t;
           }
#line 15741 "CParse/parser.c"
    break;

  case 467: /* unnamed_declarator: idcolon DSTAR type_qualifier direct_abstract_declarator  */
#line 10322 "CParse/parser.y"
                                                                     {
	     (yyval.decl) = (yyvsp[0].decl);
	     SwigType *t = NewStringEmpty();
	     SwigType_add_memberpointer(t,(yyvsp[-3].str));
	     SwigType_push(t,(yyvsp[-1].str));
	     SwigType_push(t,(yyval.decl).type);
	     Delete((yyval.decl).type);
	     (yyval.decl).type = t;
           }
#line 15755 "CParse/parser.c"
    break;

  case 468: /* unnamed_declarator: further_member_pointer  */
#line 10331 "CParse/parser.y"
                                    {
	     (yyval.decl) = default_decl;
	     (yyval.decl).type = (yyvsp[0].type);
           }
#line 15764 "CParse/parser.c"
    break;

  case 469: /* unnamed_declarator: further_member_pointer direct_abstract_declarator  */
#line 10335 "CParse/parser.y"
                                                               {
	     (yyval.decl) = (yyvsp[0].decl);
	     SwigType_push((yyvsp[-1].type),(yyval.decl).type);
	     Delete((yyval.decl).type);
	     (yyval.decl).type = (yyvsp[-1].type);
           }
#line 15775 "CParse/parser.c"
    break;

  case 471: /* qualifiers_of_a_type: noexcept_of_a_type  */
#line 10347 "CParse/parser.y"
                                    {
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).qualifier = NewStringEmpty();
		  if ((yyvsp[0].intvalue)) swig4ada_add_noexcept((yyval.dtype).qualifier);
	       }
#line 15785 "CParse/parser.c"
    break;

  case 472: /* qualifiers_of_a_type: cv_ref_qualifier noexcept_of_a_type  */
#line 10352 "CParse/parser.y"
                                                     {
		  (yyval.dtype) = (yyvsp[-1].dtype);
		  if ((yyvsp[0].intvalue)) swig4ada_add_noexcept((yyval.dtype).qualifier);
	       }
#line 15794 "CParse/parser.c"
    break;

  case 473: /* noexcept_of_a_type: NOEXCEPT  */
#line 10358 "CParse/parser.y"
                                        { (yyval.intvalue) = 1; }
#line 15800 "CParse/parser.c"
    break;

  case 474: /* noexcept_of_a_type: NOEXCEPT LPAREN expr RPAREN  */
#line 10359 "CParse/parser.y"
                                             { (yyval.intvalue) = (yyvsp[-1].dtype).val && Equal((yyvsp[-1].dtype).val, "true"); }
#line 15806 "CParse/parser.c"
    break;

  case 475: /* cv_ref_qualifier: type_qualifier  */
#line 10363 "CParse/parser.y"
                                  {
		  (yyval.dtype).qualifier = (yyvsp[0].str);
	       }
#line 15814 "CParse/parser.c"
    break;

  case 476: /* cv_ref_qualifier: type_qualifier ref_qualifier  */
#line 10366 "CParse/parser.y"
                                              {
		  (yyval.dtype).qualifier = (yyvsp[-1].str);
		  (yyval.dtype).refqualifier = (yyvsp[0].str);
		  SwigType_push((yyval.dtype).qualifier, (yyvsp[0].str));
	       }
#line 15824 "CParse/parser.c"
    break;

  case 477: /* cv_ref_qualifier: ref_qualifier  */
#line 10371 "CParse/parser.y"
                               {
		  (yyval.dtype).qualifier = NewStringEmpty();
		  (yyval.dtype).refqualifier = (yyvsp[0].str);
		  SwigType_push((yyval.dtype).qualifier, (yyvsp[0].str));
	       }
#line 15834 "CParse/parser.c"
    break;

  case 478: /* ref_qualifier: AND  */
#line 10378 "CParse/parser.y"
                    {
	          (yyval.str) = NewStringEmpty();
	          SwigType_add_reference((yyval.str));
	       }
#line 15843 "CParse/parser.c"
    break;

  case 479: /* ref_qualifier: LAND  */
#line 10382 "CParse/parser.y"
                      {
	          (yyval.str) = NewStringEmpty();
	          SwigType_add_rvalue_reference((yyval.str));
	       }
#line 15852 "CParse/parser.c"
    break;

  case 480: /* type_qualifier: type_qualifier_raw  */
#line 10388 "CParse/parser.y"
                                    {
	          (yyval.str) = NewStringEmpty();
	          if ((yyvsp[0].id)) SwigType_add_qualifier((yyval.str),(yyvsp[0].id));
               }
#line 15861 "CParse/parser.c"
    break;

  case 481: /* type_qualifier: type_qualifier type_qualifier_raw  */
#line 10392 "CParse/parser.y"
                                                       {
		  (yyval.str) = (yyvsp[-1].str);
	          if ((yyvsp[0].id)) SwigType_add_qualifier((yyval.str),(yyvsp[0].id));
               }
#line 15870 "CParse/parser.c"
    break;

  case 482: /* type_qualifier_raw: CONST_QUAL  */
#line 10398 "CParse/parser.y"
                                 { (yyval.id) = "const"; }
#line 15876 "CParse/parser.c"
    break;

  case 483: /* type_qualifier_raw: VOLATILE  */
#line 10399 "CParse/parser.y"
                               { (yyval.id) = "volatile"; }
#line 15882 "CParse/parser.c"
    break;

  case 484: /* type_qualifier_raw: REGISTER  */
#line 10400 "CParse/parser.y"
                               { (yyval.id) = 0; }
#line 15888 "CParse/parser.c"
    break;

  case 485: /* type: rawtype  */
#line 10406 "CParse/parser.y"
                                    {
                   (yyval.type) = (yyvsp[0].type);
                   Replace((yyval.type),"typename ","", DOH_REPLACE_ANY);
                }
#line 15897 "CParse/parser.c"
    break;

  case 486: /* rawtype: type_qualifier type_right  */
#line 10412 "CParse/parser.y"
                                           {
                   (yyval.type) = (yyvsp[0].type);
	           qualify_type((yyval.type),(yyvsp[-1].str));
               }
#line 15906 "CParse/parser.c"
    break;

  case 488: /* rawtype: type_right type_qualifier  */
#line 10417 "CParse/parser.y"
                                           {
		  (yyval.type) = (yyvsp[-1].type);
	          qualify_type((yyval.type),(yyvsp[0].str));
	       }
#line 15915 "CParse/parser.c"
    break;

  case 489: /* rawtype: type_right CONSTEXPR  */
#line 10421 "CParse/parser.y"
                                      {
		  /* swig4ada: the specifiers of a declaration may come in any order, and 'constexpr' after the type is
		     as it is ahead of it. Upstream's grammar has it ahead alone, and took the other for a syntax error,
		     which ended the reading of the header. */
		  (yyval.type) = (yyvsp[-1].type);
		  constexpr_after_type = 1;
	       }
#line 15927 "CParse/parser.c"
    break;

  case 490: /* rawtype: type_qualifier type_right type_qualifier  */
#line 10428 "CParse/parser.y"
                                                                                            {
		  (yyval.type) = (yyvsp[-1].type);
	          qualify_type((yyval.type),(yyvsp[0].str));
	          qualify_type((yyval.type),(yyvsp[-2].str));
	       }
#line 15937 "CParse/parser.c"
    break;

  case 491: /* rawtype: rawtype ELLIPSIS  */
#line 10433 "CParse/parser.y"
                                      {
		  (yyval.type) = (yyvsp[-1].type);
		  SwigType_add_variadic((yyval.type));
	       }
#line 15946 "CParse/parser.c"
    break;

  case 495: /* type_right: c_enum_key idcolon  */
#line 10442 "CParse/parser.y"
                                    { (yyval.type) = NewStringf("enum %s", (yyvsp[0].str)); }
#line 15952 "CParse/parser.c"
    break;

  case 496: /* type_right: idcolon  */
#line 10444 "CParse/parser.y"
                                   {
		  (yyval.type) = (yyvsp[0].str);
               }
#line 15960 "CParse/parser.c"
    break;

  case 497: /* type_right: cpptype idcolon  */
#line 10447 "CParse/parser.y"
                                           {
		 (yyval.type) = NewStringf("%s %s", (yyvsp[-1].type), (yyvsp[0].str));
               }
#line 15968 "CParse/parser.c"
    break;

  case 499: /* type_right: TYPENAME decltype  */
#line 10451 "CParse/parser.y"
                                   { (yyval.type) = (yyvsp[0].type); }
#line 15974 "CParse/parser.c"
    break;

  case 501: /* decltype: decltype_alone NONID DCOLON idtemplatetemplate  */
#line 10457 "CParse/parser.y"
                                                                {
		 (yyval.type) = NewStringf("%s::%s", (yyvsp[-3].type), (yyvsp[0].str));
	       }
#line 15982 "CParse/parser.c"
    break;

  case 502: /* decltype: decltype_alone NONID DCOLON idtemplatetemplate idcolontail  */
#line 10460 "CParse/parser.y"
                                                                            {
		 (yyval.type) = NewStringf("%s::%s%s", (yyvsp[-4].type), (yyvsp[-1].str), (yyvsp[0].str));
		 Delete((yyvsp[0].str));
	       }
#line 15991 "CParse/parser.c"
    break;

  case 503: /* @21: %empty  */
#line 10466 "CParse/parser.y"
                                      {
		 (yyval.str) = get_raw_text_balanced('(', ')');
		 if (!(yyval.str)) {     /* swig4ada: at the line of it, and not at the end of the input. */
		   Swig_error(cparse_file, cparse_line, "Missing ')'. Reached end of input.\n");
		   Exit(EXIT_FAILURE);
		 }
	       }
#line 16003 "CParse/parser.c"
    break;

  case 504: /* @22: %empty  */
#line 10472 "CParse/parser.y"
                                 {
		 (yyval.intvalue) = bracket_depth();     /* swig4ada */
	       }
#line 16011 "CParse/parser.c"
    break;

  case 505: /* decltype_alone: DECLTYPE LPAREN @21 @22 decltypeexpr  */
#line 10474 "CParse/parser.y"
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
#line 16031 "CParse/parser.c"
    break;

  case 506: /* decltypeexpr: expr RPAREN  */
#line 10491 "CParse/parser.y"
                             {
		 /* swig4ada: a text is an array of constant characters, and 'decltype' gives a reference to it. It was taken for a pointer,
		    and the wrapper did not compile. */
		 if ((yyvsp[-1].dtype).type == T_STRING && (yyvsp[-1].dtype).stringval)
		   (yyval.type) = NewStringf("r.a(%d).q(const).char", Len((yyvsp[-1].dtype).stringval) + 1);
		 else
		   (yyval.type) = deduce_type(&(yyvsp[-1].dtype));     /* The address of a character is a T_STRING too. */
	       }
#line 16044 "CParse/parser.c"
    break;

  case 507: /* decltypeexpr: error  */
#line 10499 "CParse/parser.y"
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
#line 16064 "CParse/parser.c"
    break;

  case 508: /* primitive_type: primitive_type_list  */
#line 10516 "CParse/parser.y"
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
#line 16093 "CParse/parser.c"
    break;

  case 510: /* primitive_type_list: type_specifier primitive_type_list  */
#line 10543 "CParse/parser.y"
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
#line 16149 "CParse/parser.c"
    break;

  case 511: /* type_specifier: TYPE_INT  */
#line 10597 "CParse/parser.y"
                          { 
		    (yyval.ptype).type = NewString("int");
                    (yyval.ptype).us = 0;
               }
#line 16158 "CParse/parser.c"
    break;

  case 512: /* type_specifier: TYPE_SHORT  */
#line 10601 "CParse/parser.y"
                            { 
                    (yyval.ptype).type = NewString("short");
                    (yyval.ptype).us = 0;
                }
#line 16167 "CParse/parser.c"
    break;

  case 513: /* type_specifier: TYPE_LONG  */
#line 10605 "CParse/parser.y"
                           { 
                    (yyval.ptype).type = NewString("long");
                    (yyval.ptype).us = 0;
                }
#line 16176 "CParse/parser.c"
    break;

  case 514: /* type_specifier: TYPE_CHAR  */
#line 10609 "CParse/parser.y"
                           { 
                    (yyval.ptype).type = NewString("char");
                    (yyval.ptype).us = 0;
                }
#line 16185 "CParse/parser.c"
    break;

  case 515: /* type_specifier: TYPE_WCHAR  */
#line 10613 "CParse/parser.y"
                            { 
                    (yyval.ptype).type = NewString("wchar_t");
                    (yyval.ptype).us = 0;
                }
#line 16194 "CParse/parser.c"
    break;

  case 516: /* type_specifier: TYPE_FLOAT  */
#line 10617 "CParse/parser.y"
                            { 
                    (yyval.ptype).type = NewString("float");
                    (yyval.ptype).us = 0;
                }
#line 16203 "CParse/parser.c"
    break;

  case 517: /* type_specifier: TYPE_DOUBLE  */
#line 10621 "CParse/parser.y"
                             { 
                    (yyval.ptype).type = NewString("double");
                    (yyval.ptype).us = 0;
                }
#line 16212 "CParse/parser.c"
    break;

  case 518: /* type_specifier: TYPE_SIGNED  */
#line 10625 "CParse/parser.y"
                             { 
                    (yyval.ptype).us = NewString("signed");
                    (yyval.ptype).type = 0;
                }
#line 16221 "CParse/parser.c"
    break;

  case 519: /* type_specifier: TYPE_UNSIGNED  */
#line 10629 "CParse/parser.y"
                               { 
                    (yyval.ptype).us = NewString("unsigned");
                    (yyval.ptype).type = 0;
                }
#line 16230 "CParse/parser.c"
    break;

  case 520: /* type_specifier: TYPE_COMPLEX  */
#line 10633 "CParse/parser.y"
                              { 
                    (yyval.ptype).type = NewString("_Complex");
                    (yyval.ptype).us = 0;
                }
#line 16239 "CParse/parser.c"
    break;

  case 521: /* type_specifier: TYPE_NON_ISO_INT8  */
#line 10637 "CParse/parser.y"
                                   { 
                    (yyval.ptype).type = NewString("__int8");
                    (yyval.ptype).us = 0;
                }
#line 16248 "CParse/parser.c"
    break;

  case 522: /* type_specifier: TYPE_NON_ISO_INT16  */
#line 10641 "CParse/parser.y"
                                    { 
                    (yyval.ptype).type = NewString("__int16");
                    (yyval.ptype).us = 0;
                }
#line 16257 "CParse/parser.c"
    break;

  case 523: /* type_specifier: TYPE_NON_ISO_INT32  */
#line 10645 "CParse/parser.y"
                                    { 
                    (yyval.ptype).type = NewString("__int32");
                    (yyval.ptype).us = 0;
                }
#line 16266 "CParse/parser.c"
    break;

  case 524: /* type_specifier: TYPE_NON_ISO_INT64  */
#line 10649 "CParse/parser.y"
                                    { 
                    (yyval.ptype).type = NewString("__int64");
                    (yyval.ptype).us = 0;
                }
#line 16275 "CParse/parser.c"
    break;

  case 529: /* deleted_definition: DELETE_KW  */
#line 10664 "CParse/parser.y"
                               {
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = NewString("delete");
		  (yyval.dtype).type = T_STRING;
		}
#line 16285 "CParse/parser.c"
    break;

  case 530: /* explicit_default: DEFAULT  */
#line 10672 "CParse/parser.y"
                           {
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = NewString("default");
		  (yyval.dtype).type = T_STRING;
		}
#line 16295 "CParse/parser.c"
    break;

  case 532: /* ename: %empty  */
#line 10682 "CParse/parser.y"
                         { (yyval.id) = 0; }
#line 16301 "CParse/parser.c"
    break;

  case 539: /* enumlist: enumlist_item  */
#line 10707 "CParse/parser.y"
                                {
		  Setattr((yyvsp[0].node),"_last",(yyvsp[0].node));
		  (yyval.node) = (yyvsp[0].node);
		}
#line 16310 "CParse/parser.c"
    break;

  case 540: /* enumlist: enumlist_item DOXYGENPOSTSTRING  */
#line 10711 "CParse/parser.y"
                                                  {
		  Setattr((yyvsp[-1].node),"_last",(yyvsp[-1].node));
		  set_comment((yyvsp[-1].node), (yyvsp[0].str));
		  (yyval.node) = (yyvsp[-1].node);
		}
#line 16320 "CParse/parser.c"
    break;

  case 541: /* enumlist: enumlist_item DOXYGENSTRING  */
#line 10716 "CParse/parser.y"
                                              {
		  Setattr((yyvsp[-1].node), "_last", (yyvsp[-1].node));
		  /* Misplaced doxygen string, attach it to previous parameter, like Doxygen does */
		  set_comment((yyvsp[-1].node), (yyvsp[0].str));
		  (yyval.node) = (yyvsp[-1].node);
		}
#line 16331 "CParse/parser.c"
    break;

  case 542: /* enumlist: enumlist_item COMMA enumlist  */
#line 10722 "CParse/parser.y"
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
#line 16346 "CParse/parser.c"
    break;

  case 543: /* enumlist: enumlist_item DOXYGENPOSTSTRING COMMA enumlist  */
#line 10732 "CParse/parser.y"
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
#line 16362 "CParse/parser.c"
    break;

  case 544: /* enumlist: enumlist_item COMMA DOXYGENPOSTSTRING enumlist  */
#line 10743 "CParse/parser.y"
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
#line 16378 "CParse/parser.c"
    break;

  case 545: /* enumlist: optional_ignored_defines  */
#line 10754 "CParse/parser.y"
                                           {
		  (yyval.node) = 0;
		}
#line 16386 "CParse/parser.c"
    break;

  case 546: /* enumlist_item: optional_ignored_defines edecl_with_dox optional_ignored_defines  */
#line 10759 "CParse/parser.y"
                                                                                   {
		  (yyval.node) = (yyvsp[-1].node);
		}
#line 16394 "CParse/parser.c"
    break;

  case 548: /* edecl_with_dox: DOXYGENSTRING edecl  */
#line 10765 "CParse/parser.y"
                                      {
		  (yyval.node) = (yyvsp[0].node);
		  set_comment((yyvsp[0].node), (yyvsp[-1].str));
		}
#line 16403 "CParse/parser.c"
    break;

  case 549: /* edecl: identifier  */
#line 10771 "CParse/parser.y"
                             {
		   SwigType *type = NewSwigType(T_INT);
		   (yyval.node) = new_node("enumitem");
		   Setattr((yyval.node),"name",(yyvsp[0].id));
		   Setattr((yyval.node),"type",type);
		   SetFlag((yyval.node),"feature:immutable");
		   Delete(type);
		 }
#line 16416 "CParse/parser.c"
    break;

  case 550: /* edecl: identifier EQUAL optional_enum_value_defines etype  */
#line 10779 "CParse/parser.y"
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
#line 16438 "CParse/parser.c"
    break;

  case 551: /* etype: expr  */
#line 10798 "CParse/parser.y"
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
		       ((yyval.dtype).type != T_WCHAR) &&     /* swig4ada: 'enum { WIDE = L'a' };' is C too, and ended the run. */
		       ((yyval.dtype).type != T_UNKNOWN) && ((yyval.dtype).type != T_USER)) {
		     Swig_error(cparse_file,cparse_line,"Type error. Expecting an integral type\n");
		   }
                }
#line 16458 "CParse/parser.c"
    break;

  case 553: /* expr: type  */
#line 10818 "CParse/parser.y"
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
#line 16494 "CParse/parser.c"
    break;

  case 556: /* exprmem: idcolon ARROW ID  */
#line 10857 "CParse/parser.y"
                                  {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s->%s", (yyvsp[-2].str), (yyvsp[0].id));
	       }
#line 16503 "CParse/parser.c"
    break;

  case 557: /* exprmem: exprmem ARROW ID  */
#line 10861 "CParse/parser.y"
                                      {
		 (yyval.dtype) = (yyvsp[-2].dtype);
		 Printf((yyval.dtype).val, "->%s", (yyvsp[0].id));
	       }
#line 16512 "CParse/parser.c"
    break;

  case 558: /* exprmem: idcolon PERIOD ID  */
#line 10865 "CParse/parser.y"
                                   {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s.%s", (yyvsp[-2].str), (yyvsp[0].id));
	       }
#line 16521 "CParse/parser.c"
    break;

  case 559: /* exprmem: exprmem PERIOD ID  */
#line 10869 "CParse/parser.y"
                                       {
		 (yyval.dtype) = (yyvsp[-2].dtype);
		 Printf((yyval.dtype).val, ".%s", (yyvsp[0].id));
	       }
#line 16530 "CParse/parser.c"
    break;

  case 560: /* exprmem: exprmem LPAREN  */
#line 10873 "CParse/parser.y"
                                    {
		 if (skip_balanced('(', ')') < 0) Exit(EXIT_FAILURE);
		 (yyval.dtype) = (yyvsp[-1].dtype);
		 append_expr_from_scanner((yyval.dtype).val);
	       }
#line 16540 "CParse/parser.c"
    break;

  case 561: /* exprmem: user_literal PERIOD ID  */
#line 10878 "CParse/parser.y"
                                        {     /* swig4ada */
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).type = T_UNKNOWN;
		 (yyval.dtype).val = NewStringf("%s.%s", (yyvsp[-2].str), (yyvsp[0].id));
	       }
#line 16550 "CParse/parser.c"
    break;

  case 562: /* exprmem: LAMBDA  */
#line 10883 "CParse/parser.y"
                        {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).type = T_UNKNOWN;
		 (yyval.dtype).val = NewString((yyvsp[0].id));
		 swig4ada_part_the_brackets((yyval.dtype).val);
	       }
#line 16561 "CParse/parser.c"
    break;

  case 563: /* exprmem: NAMED_CAST less_valparms_greater opens_a_call  */
#line 10889 "CParse/parser.y"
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
#line 16580 "CParse/parser.c"
    break;

  case 564: /* exprmem: NAME_LPAREN idcolon RPAREN LPAREN  */
#line 10903 "CParse/parser.y"
                                                   {     /* swig4ada: '(L::max) ()' */
		 SwigType *qty = Swig_symbol_type_qualify((yyvsp[-2].str), 0);
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).type = T_UNKNOWN;
		 if (skip_balanced('(', ')') < 0) Exit(EXIT_FAILURE);
		 (yyval.dtype).val = NewStringf("(%s)", SwigType_namestr(qty));
		 append_expr_from_scanner((yyval.dtype).val);
		 Delete(qty);
	       }
#line 16594 "CParse/parser.c"
    break;

  case 565: /* exprmem: type opens_a_call  */
#line 10912 "CParse/parser.y"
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
#line 16624 "CParse/parser.c"
    break;

  case 566: /* exprmem: type LBRACE  */
#line 10937 "CParse/parser.y"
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
#line 16645 "CParse/parser.c"
    break;

  case 569: /* constraint_or: constraint_or LOR constraint_and  */
#line 10980 "CParse/parser.y"
                                                  {
                    (yyval.node) = Constraint_combine("or", (yyvsp[-2].node), (yyvsp[0].node));
                 }
#line 16653 "CParse/parser.c"
    break;

  case 571: /* constraint_and: constraint_and LAND constraint_primary  */
#line 10986 "CParse/parser.y"
                                                        {
                    (yyval.node) = Constraint_combine("and", (yyvsp[-2].node), (yyvsp[0].node));
                 }
#line 16661 "CParse/parser.c"
    break;

  case 572: /* constraint_primary: idcolon  */
#line 10991 "CParse/parser.y"
                             {
                    /* idcolon's value is a SwigType encoded concept-id (e.g. 'AllNumeric<(T,v.Rest)>'),
                       so it lives on a "type" attribute, not "name". */
                    (yyval.node) = Constraint_new_atom("concept-id");
                    Setattr((yyval.node), "type", (yyvsp[0].str));
                 }
#line 16672 "CParse/parser.c"
    break;

  case 573: /* @23: %empty  */
#line 10997 "CParse/parser.y"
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
#line 16692 "CParse/parser.c"
    break;

  case 574: /* constraint_primary: LPAREN @23  */
#line 11011 "CParse/parser.y"
                         {
                    (yyval.node) = (yyvsp[0].node);
                 }
#line 16700 "CParse/parser.c"
    break;

  case 575: /* constraint_primary: NUM_BOOL  */
#line 11014 "CParse/parser.y"
                          {     /* swig4ada: 'requires true', as upstream has it since its 4.6.0. */
                    (yyval.node) = Constraint_new_atom("expression");
                    Setattr((yyval.node), "value", (yyvsp[0].dtype).val);
                 }
#line 16709 "CParse/parser.c"
    break;

  case 576: /* constraint_primary: requires_expression  */
#line 11018 "CParse/parser.y"
                                     {
                    (yyval.node) = Constraint_new_atom("requires-expression");
                    appendChild((yyval.node), (yyvsp[0].node));
                 }
#line 16718 "CParse/parser.c"
    break;

  case 577: /* requires_expression: REQUIRES requirement_parameter_list_opt requirement_body  */
#line 11024 "CParse/parser.y"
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
#line 16738 "CParse/parser.c"
    break;

  case 578: /* requirement_parameter_list_opt: LPAREN parms RPAREN  */
#line 11041 "CParse/parser.y"
                                                     {
                    (yyval.pl) = (yyvsp[-1].pl);
                 }
#line 16746 "CParse/parser.c"
    break;

  case 579: /* requirement_parameter_list_opt: %empty  */
#line 11044 "CParse/parser.y"
                        {
                    (yyval.pl) = 0;
                 }
#line 16754 "CParse/parser.c"
    break;

  case 580: /* requirement_body: LBRACE  */
#line 11049 "CParse/parser.y"
                          {
                    if (skip_balanced('{', '}') < 0) Exit(EXIT_FAILURE);
                    (yyval.node) = parse_requirement_seq(scanner_ccode);
                 }
#line 16763 "CParse/parser.c"
    break;

  case 581: /* member_of_brackets: LPAREN expr RPAREN PERIOD ID  */
#line 11058 "CParse/parser.y"
                                                  {
		 (yyval.str) = NewStringf("(%s).%s", (yyvsp[-3].dtype).val, (yyvsp[0].id));
	       }
#line 16771 "CParse/parser.c"
    break;

  case 582: /* member_of_brackets: LPAREN expr RPAREN ARROW ID  */
#line 11061 "CParse/parser.y"
                                             {
		 (yyval.str) = NewStringf("(%s)->%s", (yyvsp[-3].dtype).val, (yyvsp[0].id));
	       }
#line 16779 "CParse/parser.c"
    break;

  case 583: /* member_of_brackets: member_of_brackets PERIOD ID  */
#line 11064 "CParse/parser.y"
                                                  {
		 (yyval.str) = (yyvsp[-2].str);
		 Printf((yyval.str), ".%s", (yyvsp[0].id));
	       }
#line 16788 "CParse/parser.c"
    break;

  case 584: /* member_of_brackets: member_of_brackets ARROW ID  */
#line 11068 "CParse/parser.y"
                                                 {
		 (yyval.str) = (yyvsp[-2].str);
		 Printf((yyval.str), "->%s", (yyvsp[0].id));
	       }
#line 16797 "CParse/parser.c"
    break;

  case 585: /* member_of_brackets: member_of_brackets LPAREN  */
#line 11072 "CParse/parser.y"
                                               {
		 if (skip_balanced('(', ')') < 0) Exit(EXIT_FAILURE);
		 (yyval.str) = (yyvsp[-1].str);
		 append_expr_from_scanner((yyval.str));
	       }
#line 16807 "CParse/parser.c"
    break;

  case 587: /* user_literal: string USER_LITERAL  */
#line 11081 "CParse/parser.y"
                                     {
		  (yyval.str) = NewStringf("\"%(escape)s\" %s", (yyvsp[-1].str), (yyvsp[0].str));
		  Delete((yyvsp[0].str));
	       }
#line 16816 "CParse/parser.c"
    break;

  case 588: /* user_literal: wstring USER_LITERAL  */
#line 11085 "CParse/parser.y"
                                      {
		  (yyval.str) = NewStringf("L\"%(escape)s\" %s", (yyvsp[-1].str), (yyvsp[0].str));
		  Delete((yyvsp[0].str));
	       }
#line 16825 "CParse/parser.c"
    break;

  case 591: /* exprsimple: string  */
#line 11093 "CParse/parser.y"
                        {
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).stringval = (yyvsp[0].str);
		  (yyval.dtype).val = NewStringf("\"%(escape)s\"", (yyvsp[0].str));
		  (yyval.dtype).type = T_STRING;
	       }
#line 16836 "CParse/parser.c"
    break;

  case 592: /* exprsimple: string LBRACKET  */
#line 11099 "CParse/parser.y"
                                 {     /* swig4ada: a character of a string ('enum { is_utf8 = "\u00A7"[1] == '\xA7' };'). What is in the brackets is not read. */
		  if (skip_balanced('[', ']') < 0) Exit(EXIT_FAILURE);
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = NewStringf("\"%(escape)s\"%s", (yyvsp[-1].str), scanner_ccode);
		  Clear(scanner_ccode);
		  (yyval.dtype).type = T_UNKNOWN;
	       }
#line 16848 "CParse/parser.c"
    break;

  case 593: /* exprsimple: wstring  */
#line 11106 "CParse/parser.y"
                         {
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).stringval = (yyvsp[0].str);
		  (yyval.dtype).val = NewStringf("L\"%(escape)s\"", (yyvsp[0].str));
		  (yyval.dtype).type = T_WSTRING;
	       }
#line 16859 "CParse/parser.c"
    break;

  case 594: /* exprsimple: CHARCONST  */
#line 11112 "CParse/parser.y"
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
#line 16877 "CParse/parser.c"
    break;

  case 595: /* exprsimple: WCHARCONST  */
#line 11125 "CParse/parser.y"
                            {
		  /* swig4ada: the literal is written with its own prefix ('u', 'U', 'u8'), where upstream writes each as
		   * 'L'...'': the Ada module tells a character of UTF-16 or of UTF-32 from a wide one by it. */
		  String *prefix = Getmeta((yyvsp[0].str), "prefix");
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).stringval = (yyvsp[0].str);
		  (yyval.dtype).val = NewStringf("%s'%(escape)s'", (prefix && Len(prefix)) ? Char(prefix) : "L", (yyvsp[0].str));
		  (yyval.dtype).type = T_WCHAR;
	       }
#line 16891 "CParse/parser.c"
    break;

  case 596: /* exprsimple: user_literal  */
#line 11135 "CParse/parser.y"
                              {     /* swig4ada: the call of a function, whose type and value are not known. */
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = (yyvsp[0].str);
		  (yyval.dtype).type = T_UNKNOWN;
	       }
#line 16901 "CParse/parser.c"
    break;

  case 597: /* exprsimple: SIZEOF LPAREN  */
#line 11146 "CParse/parser.y"
                               {
		  if (skip_balanced('(', ')') < 0) Exit(EXIT_FAILURE);
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = NewString("sizeof");
		  append_expr_from_scanner((yyval.dtype).val);
		  swig4ada_add_what_it_selects((yyval.dtype).val);     /* swig4ada: 'sizeof (table) [0]'. */
		  (yyval.dtype).type = T_ULONG;
               }
#line 16914 "CParse/parser.c"
    break;

  case 598: /* exprsimple: ALIGNOF LPAREN  */
#line 11155 "CParse/parser.y"
                                {
		  if (skip_balanced('(', ')') < 0) Exit(EXIT_FAILURE);
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = NewString("alignof");
		  append_expr_from_scanner((yyval.dtype).val);
		  (yyval.dtype).type = T_ULONG;
	       }
#line 16926 "CParse/parser.c"
    break;

  case 599: /* exprsimple: NOEXCEPT LPAREN  */
#line 11163 "CParse/parser.y"
                                 {
		  if (skip_balanced('(', ')') < 0) Exit(EXIT_FAILURE);
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = NewString("noexcept");
		  append_expr_from_scanner((yyval.dtype).val);
		  (yyval.dtype).type = T_BOOL;
	       }
#line 16938 "CParse/parser.c"
    break;

  case 600: /* exprsimple: SIZEOF ELLIPSIS LPAREN identifier RPAREN  */
#line 11170 "CParse/parser.y"
                                                          {
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = NewStringf("sizeof...(%s)", (yyvsp[-1].id));
		  (yyval.dtype).type = T_ULONG;
               }
#line 16948 "CParse/parser.c"
    break;

  case 601: /* exprsimple: SIZEOF exprsimple  */
#line 11180 "CParse/parser.y"
                                       {
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = NewStringf("sizeof(%s)", (yyvsp[0].dtype).val);
		  (yyval.dtype).type = T_ULONG;
	       }
#line 16958 "CParse/parser.c"
    break;

  case 604: /* valexpr: requires_expression  */
#line 11198 "CParse/parser.y"
                                     {
		    (yyval.dtype) = default_dtype;
		    (yyval.dtype).val = NewString("");
		    (yyval.dtype).type = T_BOOL;
		    Delete((yyvsp[0].node));
	       }
#line 16969 "CParse/parser.c"
    break;

  case 605: /* valexpr: INCREMENT expr  */
#line 11206 "CParse/parser.y"
                                             {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s%s", (yyvsp[-1].id), (yyvsp[0].dtype).val);
		 (yyval.dtype).type = T_UNKNOWN;
	       }
#line 16979 "CParse/parser.c"
    break;

  case 606: /* valexpr: expr INCREMENT  */
#line 11211 "CParse/parser.y"
                                    {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s%s", (yyvsp[-1].dtype).val, (yyvsp[0].id));
		 (yyval.dtype).type = T_UNKNOWN;
	       }
#line 16989 "CParse/parser.c"
    break;

  case 607: /* valexpr: LPAREN exprcomma RPAREN  */
#line 11218 "CParse/parser.y"
                                                    {
		 (yyval.dtype) = (yyvsp[-1].dtype);
		 (yyval.dtype).val = NewStringf("(%s)", (yyvsp[-1].dtype).val);
	       }
#line 16998 "CParse/parser.c"
    break;

  case 608: /* valexpr: member_of_brackets  */
#line 11224 "CParse/parser.y"
                                    {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).type = T_UNKNOWN;
		 (yyval.dtype).val = (yyvsp[0].str);
	       }
#line 17008 "CParse/parser.c"
    break;

  case 609: /* valexpr: LPAREN expr RPAREN VALUE_IN_BRACES  */
#line 11231 "CParse/parser.y"
                                                          {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).type = T_UNKNOWN;
		 (yyval.dtype).val = NewStringf("(%s) %s", (yyvsp[-2].dtype).val, (yyvsp[0].id));
	       }
#line 17018 "CParse/parser.c"
    break;

  case 610: /* valexpr: LPAREN expr RPAREN  */
#line 11238 "CParse/parser.y"
                                                {
	            (yyval.dtype) = default_dtype;
		    (yyval.dtype).val = NewStringf("(%s)",(yyvsp[-1].dtype).val);
		    (yyval.dtype).stringval = Copy((yyvsp[-1].dtype).stringval);
		    (yyval.dtype).numval = Copy((yyvsp[-1].dtype).numval);
		    (yyval.dtype).type = (yyvsp[-1].dtype).type;
		    (yyval.dtype).standard_type = (yyvsp[-1].dtype).standard_type;     /* swig4ada */
	       }
#line 17031 "CParse/parser.c"
    break;

  case 611: /* valexpr: LPAREN expr RPAREN expr  */
#line 11249 "CParse/parser.y"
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
#line 17075 "CParse/parser.c"
    break;

  case 612: /* valexpr: LPAREN expr pointer RPAREN expr  */
#line 11288 "CParse/parser.y"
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
#line 17090 "CParse/parser.c"
    break;

  case 613: /* valexpr: LPAREN expr AND RPAREN expr  */
#line 11298 "CParse/parser.y"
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
#line 17105 "CParse/parser.c"
    break;

  case 614: /* valexpr: LPAREN expr LAND RPAREN expr  */
#line 11308 "CParse/parser.y"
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
#line 17120 "CParse/parser.c"
    break;

  case 615: /* valexpr: LPAREN expr pointer AND RPAREN expr  */
#line 11318 "CParse/parser.y"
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
#line 17136 "CParse/parser.c"
    break;

  case 616: /* valexpr: LPAREN expr pointer LAND RPAREN expr  */
#line 11329 "CParse/parser.y"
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
#line 17152 "CParse/parser.c"
    break;

  case 617: /* valexpr: AND expr  */
#line 11340 "CParse/parser.y"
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
#line 17178 "CParse/parser.c"
    break;

  case 618: /* valexpr: STAR expr  */
#line 11361 "CParse/parser.y"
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
#line 17204 "CParse/parser.c"
    break;

  case 629: /* exprcomma: expr COMMA expr  */
#line 11397 "CParse/parser.y"
                                           {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s,%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = (yyvsp[0].dtype).type;
	       }
#line 17214 "CParse/parser.c"
    break;

  case 630: /* exprcomma: exprcomma COMMA expr  */
#line 11402 "CParse/parser.y"
                                                {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s,%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = (yyvsp[0].dtype).type;
	       }
#line 17224 "CParse/parser.c"
    break;

  case 631: /* exprcompound: expr ASSIGNMENT expr  */
#line 11409 "CParse/parser.y"
                                                {     /* swig4ada: likewise not worked out. */
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s%s%s", (yyvsp[-2].dtype).val, (yyvsp[-1].id), (yyvsp[0].dtype).val);
		 (yyval.dtype).type = T_UNKNOWN;
	       }
#line 17234 "CParse/parser.c"
    break;

  case 632: /* exprcompound: expr ARROWSTAR expr  */
#line 11414 "CParse/parser.y"
                                               {     /* swig4ada: upstream's scanner ends the run on a '->*'. */
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s->*%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = T_UNKNOWN;
	       }
#line 17244 "CParse/parser.c"
    break;

  case 633: /* exprcompound: expr PLUS expr  */
#line 11419 "CParse/parser.y"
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
#line 17260 "CParse/parser.c"
    break;

  case 634: /* exprcompound: expr MINUS expr  */
#line 11430 "CParse/parser.y"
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
#line 17276 "CParse/parser.c"
    break;

  case 635: /* exprcompound: expr STAR expr  */
#line 11441 "CParse/parser.y"
                                          {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s*%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
	       }
#line 17286 "CParse/parser.c"
    break;

  case 636: /* exprcompound: expr SLASH expr  */
#line 11446 "CParse/parser.y"
                                           {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s/%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
	       }
#line 17296 "CParse/parser.c"
    break;

  case 637: /* exprcompound: expr MODULO expr  */
#line 11451 "CParse/parser.y"
                                            {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s%%%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
	       }
#line 17306 "CParse/parser.c"
    break;

  case 638: /* exprcompound: expr AND expr  */
#line 11456 "CParse/parser.y"
                                         {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s&%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
	       }
#line 17316 "CParse/parser.c"
    break;

  case 639: /* exprcompound: expr OR expr  */
#line 11461 "CParse/parser.y"
                                        {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s|%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
	       }
#line 17326 "CParse/parser.c"
    break;

  case 640: /* exprcompound: expr XOR expr  */
#line 11466 "CParse/parser.y"
                                         {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s^%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
	       }
#line 17336 "CParse/parser.c"
    break;

  case 641: /* exprcompound: expr LSHIFT expr  */
#line 11471 "CParse/parser.y"
                                            {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s << %s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 17346 "CParse/parser.c"
    break;

  case 642: /* exprcompound: expr RSHIFT expr  */
#line 11476 "CParse/parser.y"
                                            {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s >> %s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 17356 "CParse/parser.c"
    break;

  case 643: /* exprcompound: expr LAND expr  */
#line 11481 "CParse/parser.y"
                                          {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s&&%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 17366 "CParse/parser.c"
    break;

  case 644: /* exprcompound: expr STAR_OPERATOR expr  */
#line 11486 "CParse/parser.y"
                                                   {     /* swig4ada: one which may not be taken for a pointer, and the next two. */
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s*%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
	       }
#line 17376 "CParse/parser.c"
    break;

  case 645: /* exprcompound: expr AND_OPERATOR expr  */
#line 11491 "CParse/parser.y"
                                                  {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s&%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
	       }
#line 17386 "CParse/parser.c"
    break;

  case 646: /* exprcompound: expr LAND_OPERATOR expr  */
#line 11496 "CParse/parser.y"
                                                   {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s&&%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 17396 "CParse/parser.c"
    break;

  case 647: /* exprcompound: expr LOR expr  */
#line 11501 "CParse/parser.y"
                                         {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s||%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 17406 "CParse/parser.c"
    break;

  case 648: /* exprcompound: expr EQUALTO expr  */
#line 11506 "CParse/parser.y"
                                             {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s==%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 17416 "CParse/parser.c"
    break;

  case 649: /* exprcompound: expr NOTEQUALTO expr  */
#line 11511 "CParse/parser.y"
                                                {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s!=%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 17426 "CParse/parser.c"
    break;

  case 650: /* exprcompound: LPAREN expr GREATERTHAN expr RPAREN  */
#line 11520 "CParse/parser.y"
                                                               {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("(%s > %s)", (yyvsp[-3].dtype).val, (yyvsp[-1].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 17436 "CParse/parser.c"
    break;

  case 651: /* exprcompound: LPAREN exprsimple LESSTHAN expr RPAREN  */
#line 11531 "CParse/parser.y"
                                                                  {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("(%s < %s)", (yyvsp[-3].dtype).val, (yyvsp[-1].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 17446 "CParse/parser.c"
    break;

  case 652: /* exprcompound: expr GREATERTHAN_OPERATOR expr  */
#line 11536 "CParse/parser.y"
                                                          {     /* swig4ada: and the next. */
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s > %s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 17456 "CParse/parser.c"
    break;

  case 653: /* exprcompound: expr LESSTHAN_OPERATOR expr  */
#line 11541 "CParse/parser.y"
                                                       {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s < %s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 17466 "CParse/parser.c"
    break;

  case 654: /* exprcompound: expr GREATERTHANOREQUALTO expr  */
#line 11546 "CParse/parser.y"
                                                          {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s >= %s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 17476 "CParse/parser.c"
    break;

  case 655: /* exprcompound: expr LESSTHANOREQUALTO expr  */
#line 11551 "CParse/parser.y"
                                                       {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s <= %s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 17486 "CParse/parser.c"
    break;

  case 656: /* exprcompound: LPAREN ELLIPSIS fold_operator expr RPAREN  */
#line 11569 "CParse/parser.y"
                                                                           {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("(...%s%s)", (yyvsp[-2].id), (yyvsp[-1].dtype).val);
		 (yyval.dtype).type = !strcmp((yyvsp[-2].id), "&&") || !strcmp((yyvsp[-2].id), "||") ? (cparse_cplusplus ? T_BOOL : T_INT) : promote_type((yyvsp[-1].dtype).type);
	       }
#line 17496 "CParse/parser.c"
    break;

  case 657: /* exprcompound: expr PLUS ELLIPSIS  */
#line 11574 "CParse/parser.y"
                                         {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s+...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 17506 "CParse/parser.c"
    break;

  case 658: /* exprcompound: expr MINUS ELLIPSIS  */
#line 11579 "CParse/parser.y"
                                          {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s-...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 17516 "CParse/parser.c"
    break;

  case 659: /* exprcompound: expr STAR ELLIPSIS  */
#line 11584 "CParse/parser.y"
                                         {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s*...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 17526 "CParse/parser.c"
    break;

  case 660: /* exprcompound: expr SLASH ELLIPSIS  */
#line 11589 "CParse/parser.y"
                                          {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s/...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 17536 "CParse/parser.c"
    break;

  case 661: /* exprcompound: expr MODULO ELLIPSIS  */
#line 11594 "CParse/parser.y"
                                           {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s%%...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 17546 "CParse/parser.c"
    break;

  case 662: /* exprcompound: expr AND ELLIPSIS  */
#line 11599 "CParse/parser.y"
                                        {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s&...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 17556 "CParse/parser.c"
    break;

  case 663: /* exprcompound: expr OR ELLIPSIS  */
#line 11604 "CParse/parser.y"
                                       {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s|...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 17566 "CParse/parser.c"
    break;

  case 664: /* exprcompound: expr XOR ELLIPSIS  */
#line 11609 "CParse/parser.y"
                                        {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s^...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 17576 "CParse/parser.c"
    break;

  case 665: /* exprcompound: expr LSHIFT ELLIPSIS  */
#line 11614 "CParse/parser.y"
                                           {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s << ...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 17586 "CParse/parser.c"
    break;

  case 666: /* exprcompound: expr RSHIFT ELLIPSIS  */
#line 11619 "CParse/parser.y"
                                           {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s >> ...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 17596 "CParse/parser.c"
    break;

  case 667: /* exprcompound: expr LAND ELLIPSIS  */
#line 11624 "CParse/parser.y"
                                         {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s&&...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 17606 "CParse/parser.c"
    break;

  case 668: /* exprcompound: expr LOR ELLIPSIS  */
#line 11629 "CParse/parser.y"
                                        {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s||...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 17616 "CParse/parser.c"
    break;

  case 669: /* exprcompound: expr EQUALTO ELLIPSIS  */
#line 11634 "CParse/parser.y"
                                            {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s==...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 17626 "CParse/parser.c"
    break;

  case 670: /* exprcompound: expr NOTEQUALTO ELLIPSIS  */
#line 11639 "CParse/parser.y"
                                               {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s!=...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 17636 "CParse/parser.c"
    break;

  case 671: /* exprcompound: LPAREN expr GREATERTHAN ELLIPSIS RPAREN  */
#line 11648 "CParse/parser.y"
                                                              {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("(%s > ...)", (yyvsp[-3].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 17646 "CParse/parser.c"
    break;

  case 672: /* exprcompound: LPAREN exprsimple LESSTHAN ELLIPSIS RPAREN  */
#line 11658 "CParse/parser.y"
                                                                 {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("(%s < %s)", (yyvsp[-3].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 17656 "CParse/parser.c"
    break;

  case 673: /* exprcompound: expr GREATERTHAN_OPERATOR ELLIPSIS  */
#line 11663 "CParse/parser.y"
                                                         {     /* swig4ada: and the next. */
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s > ...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 17666 "CParse/parser.c"
    break;

  case 674: /* exprcompound: expr LESSTHAN_OPERATOR ELLIPSIS  */
#line 11668 "CParse/parser.y"
                                                      {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s < ...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 17676 "CParse/parser.c"
    break;

  case 675: /* exprcompound: expr GREATERTHANOREQUALTO ELLIPSIS  */
#line 11673 "CParse/parser.y"
                                                         {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s >= ...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 17686 "CParse/parser.c"
    break;

  case 676: /* exprcompound: expr LESSTHANOREQUALTO ELLIPSIS  */
#line 11678 "CParse/parser.y"
                                                      {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s <= ...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 17696 "CParse/parser.c"
    break;

  case 677: /* exprcompound: expr LESSEQUALGREATER expr  */
#line 11684 "CParse/parser.y"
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
#line 17716 "CParse/parser.c"
    break;

  case 678: /* exprcompound: expr QUESTIONMARK expr COLON expr  */
#line 11699 "CParse/parser.y"
                                                                                           {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s?%s:%s", (yyvsp[-4].dtype).val, (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 /* This may not be exactly right, but is probably good enough
		  * for the purposes of parsing constant expressions. */
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type, (yyvsp[0].dtype).type);
	       }
#line 17728 "CParse/parser.c"
    break;

  case 679: /* exprcompound: MINUS expr  */
#line 11706 "CParse/parser.y"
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
#line 17759 "CParse/parser.c"
    break;

  case 680: /* exprcompound: PLUS expr  */
#line 11732 "CParse/parser.y"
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
#line 17775 "CParse/parser.c"
    break;

  case 681: /* exprcompound: NOT expr  */
#line 11743 "CParse/parser.y"
                              {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("~%s",(yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[0].dtype).type);
	       }
#line 17785 "CParse/parser.c"
    break;

  case 682: /* exprcompound: LNOT expr  */
#line 11748 "CParse/parser.y"
                               {
		 (yyval.dtype) = default_dtype;
                 (yyval.dtype).val = NewStringf("!%s", (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 17795 "CParse/parser.c"
    break;

  case 683: /* fold_operator: PLUS  */
#line 11755 "CParse/parser.y"
                     { (yyval.id) = "+"; }
#line 17801 "CParse/parser.c"
    break;

  case 684: /* fold_operator: MINUS  */
#line 11756 "CParse/parser.y"
                      { (yyval.id) = "-"; }
#line 17807 "CParse/parser.c"
    break;

  case 685: /* fold_operator: STAR  */
#line 11757 "CParse/parser.y"
                     { (yyval.id) = "*"; }
#line 17813 "CParse/parser.c"
    break;

  case 686: /* fold_operator: AND  */
#line 11758 "CParse/parser.y"
                    { (yyval.id) = "&"; }
#line 17819 "CParse/parser.c"
    break;

  case 687: /* fold_operator: OR  */
#line 11759 "CParse/parser.y"
                   { (yyval.id) = "|"; }
#line 17825 "CParse/parser.c"
    break;

  case 688: /* fold_operator: XOR  */
#line 11760 "CParse/parser.y"
                    { (yyval.id) = "^"; }
#line 17831 "CParse/parser.c"
    break;

  case 689: /* fold_operator: LAND  */
#line 11761 "CParse/parser.y"
                     { (yyval.id) = "&&"; }
#line 17837 "CParse/parser.c"
    break;

  case 690: /* fold_operator: LOR  */
#line 11762 "CParse/parser.y"
                    { (yyval.id) = "||"; }
#line 17843 "CParse/parser.c"
    break;

  case 691: /* fold_operator: LSHIFT  */
#line 11763 "CParse/parser.y"
                       { (yyval.id) = "<<"; }
#line 17849 "CParse/parser.c"
    break;

  case 692: /* fold_operator: RSHIFT  */
#line 11764 "CParse/parser.y"
                       { (yyval.id) = ">>"; }
#line 17855 "CParse/parser.c"
    break;

  case 693: /* variadic_opt: ELLIPSIS  */
#line 11767 "CParse/parser.y"
                         {
		(yyval.intvalue) = 1;
	      }
#line 17863 "CParse/parser.c"
    break;

  case 694: /* variadic_opt: %empty  */
#line 11770 "CParse/parser.y"
                       {
	        (yyval.intvalue) = 0;
	      }
#line 17871 "CParse/parser.c"
    break;

  case 696: /* $@24: %empty  */
#line 11778 "CParse/parser.y"
                        { inherit_list = 1; }
#line 17877 "CParse/parser.c"
    break;

  case 697: /* raw_inherit: COLON $@24 base_list  */
#line 11778 "CParse/parser.y"
                                                        { (yyval.bases) = (yyvsp[0].bases); inherit_list = 0; }
#line 17883 "CParse/parser.c"
    break;

  case 698: /* raw_inherit: %empty  */
#line 11779 "CParse/parser.y"
                         { (yyval.bases) = 0; }
#line 17889 "CParse/parser.c"
    break;

  case 699: /* base_list: base_specifier  */
#line 11782 "CParse/parser.y"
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
#line 17915 "CParse/parser.c"
    break;

  case 700: /* base_list: base_list COMMA base_specifier  */
#line 11804 "CParse/parser.y"
                                                    {
		   Hash *list = (yyvsp[-2].bases);
		   Node *base = (yyvsp[0].node);
		   Node *name = Getattr(base,"name");
		   Append(Getattr(list,Getattr(base,"access")),name);
		   if (Getattr(base,"virtual"))     /* swig4ada */
		     Append(Getattr(list,"virtual"),name);
                   (yyval.bases) = list;
               }
#line 17929 "CParse/parser.c"
    break;

  case 701: /* @25: %empty  */
#line 11815 "CParse/parser.y"
                                       {
		 (yyval.intvalue) = cparse_line;
	       }
#line 17937 "CParse/parser.c"
    break;

  case 702: /* base_specifier: opt_virtual @25 base_name variadic_opt  */
#line 11817 "CParse/parser.y"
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
#line 17963 "CParse/parser.c"
    break;

  case 703: /* @26: %empty  */
#line 11838 "CParse/parser.y"
                                                        {
		 (yyval.intvalue) = cparse_line;
	       }
#line 17971 "CParse/parser.c"
    break;

  case 704: /* base_specifier: opt_virtual access_specifier @26 opt_virtual base_name variadic_opt  */
#line 11840 "CParse/parser.y"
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
#line 17995 "CParse/parser.c"
    break;

  case 706: /* base_name: decltype  */
#line 11863 "CParse/parser.y"
                          {
		 (yyval.str) = (yyvsp[0].type);
	       }
#line 18003 "CParse/parser.c"
    break;

  case 707: /* access_specifier: PUBLIC  */
#line 11868 "CParse/parser.y"
                           { (yyval.id) = "public"; }
#line 18009 "CParse/parser.c"
    break;

  case 708: /* access_specifier: PRIVATE  */
#line 11869 "CParse/parser.y"
                         { (yyval.id) = "private"; }
#line 18015 "CParse/parser.c"
    break;

  case 709: /* access_specifier: PROTECTED  */
#line 11870 "CParse/parser.y"
                           { (yyval.id) = "protected"; }
#line 18021 "CParse/parser.c"
    break;

  case 710: /* templcpptype: CLASS variadic_opt  */
#line 11873 "CParse/parser.y"
                                    {
                   (yyval.type) = NewString("class");
		   if (!inherit_list) last_cpptype = (yyval.type);
		   if ((yyvsp[0].intvalue)) SwigType_add_variadic((yyval.type));
               }
#line 18031 "CParse/parser.c"
    break;

  case 711: /* templcpptype: TYPENAME variadic_opt  */
#line 11878 "CParse/parser.y"
                                       {
                   (yyval.type) = NewString("typename");
		   if (!inherit_list) last_cpptype = (yyval.type);
		   if ((yyvsp[0].intvalue)) SwigType_add_variadic((yyval.type));
               }
#line 18041 "CParse/parser.c"
    break;

  case 713: /* cpptype: STRUCT  */
#line 11886 "CParse/parser.y"
                        {
                   (yyval.type) = NewString("struct");
		   if (!inherit_list) last_cpptype = (yyval.type);
               }
#line 18050 "CParse/parser.c"
    break;

  case 714: /* cpptype: UNION  */
#line 11890 "CParse/parser.y"
                       {
                   (yyval.type) = NewString("union");
		   if (!inherit_list) last_cpptype = (yyval.type);
               }
#line 18059 "CParse/parser.c"
    break;

  case 715: /* classkey: CLASS  */
#line 11896 "CParse/parser.y"
                       {
		   if (!inherit_list) last_cpptype = NewString("class");
               }
#line 18067 "CParse/parser.c"
    break;

  case 716: /* classkey: STRUCT  */
#line 11899 "CParse/parser.y"
                        {
		   if (!inherit_list) last_cpptype = NewString("struct");
               }
#line 18075 "CParse/parser.c"
    break;

  case 717: /* classkey: UNION  */
#line 11902 "CParse/parser.y"
                       {
		   if (!inherit_list) last_cpptype = NewString("union");
               }
#line 18083 "CParse/parser.c"
    break;

  case 720: /* opt_virtual: VIRTUAL  */
#line 11911 "CParse/parser.y"
                         { virtual_base_seen = 1; this_base_virtual = 1; }
#line 18089 "CParse/parser.c"
    break;

  case 722: /* virt_specifier_seq: OVERRIDE  */
#line 11915 "CParse/parser.y"
                              {
                   (yyval.str) = 0;
	       }
#line 18097 "CParse/parser.c"
    break;

  case 723: /* virt_specifier_seq: FINAL  */
#line 11918 "CParse/parser.y"
                       {
                   (yyval.str) = NewString("1");
	       }
#line 18105 "CParse/parser.c"
    break;

  case 724: /* virt_specifier_seq: FINAL OVERRIDE  */
#line 11921 "CParse/parser.y"
                                {
                   (yyval.str) = NewString("1");
	       }
#line 18113 "CParse/parser.c"
    break;

  case 725: /* virt_specifier_seq: OVERRIDE FINAL  */
#line 11924 "CParse/parser.y"
                                {
                   (yyval.str) = NewString("1");
	       }
#line 18121 "CParse/parser.c"
    break;

  case 727: /* virt_specifier_seq_opt: %empty  */
#line 11930 "CParse/parser.y"
                        {
                   (yyval.str) = 0;
               }
#line 18129 "CParse/parser.c"
    break;

  case 728: /* requires_clause_opt: REQUIRES constraint  */
#line 11942 "CParse/parser.y"
                                          {
                   (yyval.node) = (yyvsp[0].node);
               }
#line 18137 "CParse/parser.c"
    break;

  case 729: /* requires_clause_opt: %empty  */
#line 11945 "CParse/parser.y"
                        {
                   (yyval.node) = 0;
               }
#line 18145 "CParse/parser.c"
    break;

  case 730: /* class_virt_specifier_opt: FINAL  */
#line 11950 "CParse/parser.y"
                                 {
                   (yyval.str) = NewString("1");
               }
#line 18153 "CParse/parser.c"
    break;

  case 731: /* class_virt_specifier_opt: %empty  */
#line 11953 "CParse/parser.y"
                        {
                   (yyval.str) = 0;
               }
#line 18161 "CParse/parser.c"
    break;

  case 732: /* exception_specification: THROW LPAREN parms RPAREN  */
#line 11958 "CParse/parser.y"
                                                    {
		    (yyval.dtype) = default_dtype;
                    (yyval.dtype).throws = (yyvsp[-1].pl);
                    (yyval.dtype).throwf = NewString("1");
	       }
#line 18171 "CParse/parser.c"
    break;

  case 733: /* exception_specification: NOEXCEPT  */
#line 11963 "CParse/parser.y"
                          {
		    (yyval.dtype) = default_dtype;
                    (yyval.dtype).nexcept = NewString("true");
	       }
#line 18180 "CParse/parser.c"
    break;

  case 734: /* exception_specification: virt_specifier_seq  */
#line 11967 "CParse/parser.y"
                                    {
		    (yyval.dtype) = default_dtype;
                    (yyval.dtype).final = (yyvsp[0].str);
	       }
#line 18189 "CParse/parser.c"
    break;

  case 735: /* exception_specification: THROW LPAREN parms RPAREN virt_specifier_seq  */
#line 11971 "CParse/parser.y"
                                                              {
		    (yyval.dtype) = default_dtype;
                    (yyval.dtype).throws = (yyvsp[-2].pl);
                    (yyval.dtype).throwf = NewString("1");
                    (yyval.dtype).final = (yyvsp[0].str);
	       }
#line 18200 "CParse/parser.c"
    break;

  case 736: /* exception_specification: NOEXCEPT virt_specifier_seq  */
#line 11977 "CParse/parser.y"
                                             {
		    (yyval.dtype) = default_dtype;
                    (yyval.dtype).nexcept = NewString("true");
		    (yyval.dtype).final = (yyvsp[0].str);
	       }
#line 18210 "CParse/parser.c"
    break;

  case 737: /* exception_specification: NOEXCEPT LPAREN expr RPAREN  */
#line 11982 "CParse/parser.y"
                                             {
		    (yyval.dtype) = default_dtype;
                    (yyval.dtype).nexcept = (yyvsp[-1].dtype).val;
	       }
#line 18219 "CParse/parser.c"
    break;

  case 738: /* exception_specification: NOEXCEPT LPAREN expr RPAREN virt_specifier_seq  */
#line 11986 "CParse/parser.y"
                                                                {     /* swig4ada: 'const char *what () const noexcept (true) override;', of oneTBB. */
		    (yyval.dtype) = default_dtype;
                    (yyval.dtype).nexcept = (yyvsp[-2].dtype).val;
		    (yyval.dtype).final = (yyvsp[0].str);
	       }
#line 18229 "CParse/parser.c"
    break;

  case 739: /* qualifiers_exception_specification: cv_ref_qualifier  */
#line 11993 "CParse/parser.y"
                                                      {
		    (yyval.dtype) = default_dtype;
                    (yyval.dtype).qualifier = (yyvsp[0].dtype).qualifier;
                    (yyval.dtype).refqualifier = (yyvsp[0].dtype).refqualifier;
               }
#line 18239 "CParse/parser.c"
    break;

  case 740: /* qualifiers_exception_specification: exception_specification  */
#line 11998 "CParse/parser.y"
                                         {
		    (yyval.dtype) = (yyvsp[0].dtype);
               }
#line 18247 "CParse/parser.c"
    break;

  case 741: /* qualifiers_exception_specification: cv_ref_qualifier exception_specification  */
#line 12001 "CParse/parser.y"
                                                          {
		    (yyval.dtype) = (yyvsp[0].dtype);
                    (yyval.dtype).qualifier = (yyvsp[-1].dtype).qualifier;
                    (yyval.dtype).refqualifier = (yyvsp[-1].dtype).refqualifier;
               }
#line 18257 "CParse/parser.c"
    break;

  case 743: /* cpp_const: qualifiers_exception_specification REQUIRES constraint  */
#line 12009 "CParse/parser.y"
                                                                        {
                 (yyval.dtype) = (yyvsp[-2].dtype);
                 (yyval.dtype).constraint_node = (yyvsp[0].node);
               }
#line 18266 "CParse/parser.c"
    break;

  case 744: /* cpp_const: REQUIRES constraint  */
#line 12013 "CParse/parser.y"
                                     {
                 (yyval.dtype) = default_dtype;
                 (yyval.dtype).constraint_node = (yyvsp[0].node);
               }
#line 18275 "CParse/parser.c"
    break;

  case 745: /* cpp_const: %empty  */
#line 12017 "CParse/parser.y"
                        {
                 (yyval.dtype) = default_dtype;
               }
#line 18283 "CParse/parser.c"
    break;

  case 746: /* ctor_end: cpp_const ctor_initializer SEMI  */
#line 12022 "CParse/parser.y"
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
#line 18299 "CParse/parser.c"
    break;

  case 747: /* ctor_end: cpp_const ctor_initializer LBRACE  */
#line 12033 "CParse/parser.y"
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
#line 18315 "CParse/parser.c"
    break;

  case 748: /* ctor_end: LPAREN parms RPAREN SEMI  */
#line 12044 "CParse/parser.y"
                                          { 
                    Clear(scanner_ccode); 
		    (yyval.decl) = default_decl;
                    (yyval.decl).parms = (yyvsp[-2].pl); 
                    (yyval.decl).have_parms = 1; 
               }
#line 18326 "CParse/parser.c"
    break;

  case 749: /* ctor_end: LPAREN parms RPAREN LBRACE  */
#line 12050 "CParse/parser.y"
                                            {
                    if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
		    (yyval.decl) = default_decl;
                    (yyval.decl).parms = (yyvsp[-2].pl); 
                    (yyval.decl).have_parms = 1; 
               }
#line 18337 "CParse/parser.c"
    break;

  case 750: /* ctor_end: EQUAL definetype SEMI  */
#line 12056 "CParse/parser.y"
                                       { 
		    (yyval.decl) = default_decl;
                    (yyval.decl).defarg = (yyvsp[-1].dtype).val; 
		    (yyval.decl).stringdefarg = (yyvsp[-1].dtype).stringval;
		    (yyval.decl).numdefarg = (yyvsp[-1].dtype).numval;
               }
#line 18348 "CParse/parser.c"
    break;

  case 751: /* ctor_end: exception_specification EQUAL default_delete SEMI  */
#line 12062 "CParse/parser.y"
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
#line 18365 "CParse/parser.c"
    break;

  case 758: /* mem_initializer: idcolon LPAREN  */
#line 12086 "CParse/parser.y"
                                 {
		  if (skip_balanced('(',')') < 0) Exit(EXIT_FAILURE);
		  Clear(scanner_ccode);
		}
#line 18374 "CParse/parser.c"
    break;

  case 759: /* mem_initializer: idcolon LBRACE  */
#line 12098 "CParse/parser.y"
                                 {
		  if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
		  Clear(scanner_ccode);
		}
#line 18383 "CParse/parser.c"
    break;

  case 760: /* less_valparms_greater: LESSTHAN valparms GREATERTHAN  */
#line 12104 "CParse/parser.y"
                                                      {
                     String *s = NewStringEmpty();
                     SwigType_add_template(s,(yyvsp[-1].p));
		     (yyval.str) = s;
		     scanner_last_id(1);
                }
#line 18394 "CParse/parser.c"
    break;

  case 762: /* identifier: OVERRIDE  */
#line 12114 "CParse/parser.y"
                          { (yyval.id) = Swig_copy_string("override"); }
#line 18400 "CParse/parser.c"
    break;

  case 763: /* identifier: FINAL  */
#line 12115 "CParse/parser.y"
                       { (yyval.id) = Swig_copy_string("final"); }
#line 18406 "CParse/parser.c"
    break;

  case 765: /* idstring: default_delete  */
#line 12119 "CParse/parser.y"
                                { (yyval.id) = Char((yyvsp[0].dtype).val); }
#line 18412 "CParse/parser.c"
    break;

  case 766: /* idstring: string  */
#line 12120 "CParse/parser.y"
                        { (yyval.id) = Char((yyvsp[0].str)); }
#line 18418 "CParse/parser.c"
    break;

  case 768: /* idstringopt: %empty  */
#line 12124 "CParse/parser.y"
                        { (yyval.id) = 0; }
#line 18424 "CParse/parser.c"
    break;

  case 769: /* idcolon: idtemplate idcolontail  */
#line 12127 "CParse/parser.y"
                                        { 
		 (yyval.str) = NewStringf("%s%s", (yyvsp[-1].str), (yyvsp[0].str));
		 Delete((yyvsp[0].str));
		 swig4ada_work_out_arguments((yyval.str));     /* swig4ada: and in the next three. */
               }
#line 18434 "CParse/parser.c"
    break;

  case 770: /* idcolon: NONID DCOLON idtemplatetemplate idcolontail  */
#line 12132 "CParse/parser.y"
                                                             {
		 (yyval.str) = NewStringf("::%s%s",(yyvsp[-1].str),(yyvsp[0].str));
                 Delete((yyvsp[0].str));
		 swig4ada_work_out_arguments((yyval.str));
               }
#line 18444 "CParse/parser.c"
    break;

  case 771: /* idcolon: idtemplate  */
#line 12137 "CParse/parser.y"
                            {
		 (yyval.str) = NewString((yyvsp[0].str));
		 swig4ada_work_out_arguments((yyval.str));
   	       }
#line 18453 "CParse/parser.c"
    break;

  case 772: /* idcolon: NONID DCOLON idtemplatetemplate  */
#line 12141 "CParse/parser.y"
                                                 {
		 (yyval.str) = NewStringf("::%s",(yyvsp[0].str));
		 swig4ada_work_out_arguments((yyval.str));
               }
#line 18462 "CParse/parser.c"
    break;

  case 773: /* idcolon: OPERATOR  */
#line 12145 "CParse/parser.y"
                                    {
		 (yyval.str) = (yyvsp[0].str);
	       }
#line 18470 "CParse/parser.c"
    break;

  case 774: /* idcolon: OPERATOR less_valparms_greater  */
#line 12148 "CParse/parser.y"
                                                {
		 (yyval.str) = (yyvsp[-1].str);
		 Append((yyval.str), (yyvsp[0].str));
		 Delete((yyvsp[0].str));
	       }
#line 18480 "CParse/parser.c"
    break;

  case 775: /* idcolon: NONID DCOLON OPERATOR  */
#line 12153 "CParse/parser.y"
                                       {
		 (yyval.str) = (yyvsp[0].str);
		 Insert((yyval.str), 0, "::");
               }
#line 18489 "CParse/parser.c"
    break;

  case 776: /* idcolon: NONID DCOLON OPERATOR less_valparms_greater  */
#line 12157 "CParse/parser.y"
                                                             {     /* swig4ada: and in 'idcolontail'. */
		 (yyval.str) = (yyvsp[-1].str);
		 Insert((yyval.str), 0, "::");
		 Append((yyval.str), (yyvsp[0].str));
		 Delete((yyvsp[0].str));
               }
#line 18500 "CParse/parser.c"
    break;

  case 777: /* idcolontail: DCOLON idtemplatetemplate idcolontail  */
#line 12165 "CParse/parser.y"
                                                           {
                   (yyval.str) = NewStringf("::%s%s",(yyvsp[-1].str),(yyvsp[0].str));
		   Delete((yyvsp[0].str));
               }
#line 18509 "CParse/parser.c"
    break;

  case 778: /* idcolontail: DCOLON idtemplatetemplate  */
#line 12169 "CParse/parser.y"
                                           {
                   (yyval.str) = NewStringf("::%s",(yyvsp[0].str));
               }
#line 18517 "CParse/parser.c"
    break;

  case 779: /* idcolontail: DCOLON OPERATOR  */
#line 12172 "CParse/parser.y"
                                 {
		   (yyval.str) = (yyvsp[0].str);
		   Insert((yyval.str), 0, "::");
               }
#line 18526 "CParse/parser.c"
    break;

  case 780: /* idcolontail: DCOLON OPERATOR less_valparms_greater  */
#line 12176 "CParse/parser.y"
                                                       {     /* 'L::operator<< <int>' */
		   (yyval.str) = (yyvsp[-1].str);
		   Insert((yyval.str), 0, "::");
		   Append((yyval.str), (yyvsp[0].str));
		   Delete((yyvsp[0].str));
               }
#line 18537 "CParse/parser.c"
    break;

  case 781: /* idcolontail: DCNOT idtemplate  */
#line 12182 "CParse/parser.y"
                                  {
		 (yyval.str) = NewStringf("::~%s",(yyvsp[0].str));
               }
#line 18545 "CParse/parser.c"
    break;

  case 782: /* idtemplate: identifier  */
#line 12188 "CParse/parser.y"
                           {
		(yyval.str) = NewString((yyvsp[0].id));
	      }
#line 18553 "CParse/parser.c"
    break;

  case 783: /* idtemplate: identifier less_valparms_greater  */
#line 12191 "CParse/parser.y"
                                                 {
		(yyval.str) = NewString((yyvsp[-1].id));
		Append((yyval.str), (yyvsp[0].str));
		Delete((yyvsp[0].str));
	      }
#line 18563 "CParse/parser.c"
    break;

  case 785: /* idtemplatetemplate: TEMPLATE identifier  */
#line 12199 "CParse/parser.y"
                                    {
		/* swig4ada: a template which is an argument of another, 'apply<Q::template fn>'. */
		(yyval.str) = NewString((yyvsp[0].id));
	      }
#line 18572 "CParse/parser.c"
    break;

  case 786: /* idtemplatetemplate: TEMPLATE identifier less_valparms_greater  */
#line 12203 "CParse/parser.y"
                                                          {
		(yyval.str) = NewString((yyvsp[-1].id));
		Append((yyval.str), (yyvsp[0].str));
		Delete((yyvsp[0].str));
	      }
#line 18582 "CParse/parser.c"
    break;

  case 787: /* idcolonnt: identifier idcolontailnt  */
#line 12211 "CParse/parser.y"
                                         {
		 (yyval.str) = NewStringf("%s%s", (yyvsp[-1].id), (yyvsp[0].str));
		 Delete((yyvsp[0].str));
               }
#line 18591 "CParse/parser.c"
    break;

  case 788: /* idcolonnt: NONID DCOLON identifier idcolontailnt  */
#line 12215 "CParse/parser.y"
                                                       {
		 (yyval.str) = NewStringf("::%s%s",(yyvsp[-1].id),(yyvsp[0].str));
                 Delete((yyvsp[0].str));
               }
#line 18600 "CParse/parser.c"
    break;

  case 789: /* idcolonnt: identifier  */
#line 12219 "CParse/parser.y"
                            {
		 (yyval.str) = NewString((yyvsp[0].id));
   	       }
#line 18608 "CParse/parser.c"
    break;

  case 790: /* idcolonnt: NONID DCOLON identifier  */
#line 12222 "CParse/parser.y"
                                         {
		 (yyval.str) = NewStringf("::%s",(yyvsp[0].id));
               }
#line 18616 "CParse/parser.c"
    break;

  case 791: /* idcolonnt: OPERATOR  */
#line 12225 "CParse/parser.y"
                          {
		 (yyval.str) = (yyvsp[0].str);
	       }
#line 18624 "CParse/parser.c"
    break;

  case 792: /* idcolonnt: NONID DCOLON OPERATOR  */
#line 12228 "CParse/parser.y"
                                       {
		 (yyval.str) = (yyvsp[0].str);
		 Insert((yyval.str), 0, "::");
               }
#line 18633 "CParse/parser.c"
    break;

  case 793: /* idcolontailnt: DCOLON identifier idcolontailnt  */
#line 12234 "CParse/parser.y"
                                                      {
                   (yyval.str) = NewStringf("::%s%s",(yyvsp[-1].id),(yyvsp[0].str));
		   Delete((yyvsp[0].str));
               }
#line 18642 "CParse/parser.c"
    break;

  case 794: /* idcolontailnt: DCOLON identifier  */
#line 12238 "CParse/parser.y"
                                   {
                   (yyval.str) = NewStringf("::%s",(yyvsp[0].id));
               }
#line 18650 "CParse/parser.c"
    break;

  case 795: /* idcolontailnt: DCOLON OPERATOR  */
#line 12241 "CParse/parser.y"
                                 {
		   (yyval.str) = (yyvsp[0].str);
		   Insert((yyval.str), 0, "::");
               }
#line 18659 "CParse/parser.c"
    break;

  case 796: /* idcolontailnt: DCNOT identifier  */
#line 12245 "CParse/parser.y"
                                  {
		 (yyval.str) = NewStringf("::~%s",(yyvsp[0].id));
               }
#line 18667 "CParse/parser.c"
    break;

  case 797: /* string: string STRING  */
#line 12251 "CParse/parser.y"
                                   { 
		   (yyval.str) = (yyvsp[-1].str);
		   /* swig4ada: the whole is of the prefix which a part of it has ('"a" u"b"'). */
		   if (!Getmeta((yyval.str), "prefix") && Getmeta((yyvsp[0].str), "prefix")) Setmeta((yyval.str), "prefix", Getmeta((yyvsp[0].str), "prefix"));
		   Append((yyval.str), (yyvsp[0].str));
		   Delete((yyvsp[0].str));
	       }
#line 18679 "CParse/parser.c"
    break;

  case 799: /* wstring: wstring WSTRING  */
#line 12260 "CParse/parser.y"
                                     {
		   // Concatenated wide strings: L"str1" L"str2"
		   (yyval.str) = (yyvsp[-1].str);
		   Append((yyval.str), (yyvsp[0].str));
		   Delete((yyvsp[0].str));
	       }
#line 18690 "CParse/parser.c"
    break;

  case 800: /* wstring: wstring STRING  */
#line 12266 "CParse/parser.y"
                                    {
		   // Concatenated wide string and normal string literal: L"str1" "str2" (C++11).
		   (yyval.str) = (yyvsp[-1].str);
		   Append((yyval.str), (yyvsp[0].str));
		   Delete((yyvsp[0].str));
	       }
#line 18701 "CParse/parser.c"
    break;

  case 801: /* wstring: string WSTRING  */
#line 12272 "CParse/parser.y"
                                    {
		   // Concatenated normal string and wide string literal: "str1" L"str2" (C++11).
		   (yyval.str) = (yyvsp[-1].str);
		   Append((yyval.str), (yyvsp[0].str));
		   Delete((yyvsp[0].str));
	       }
#line 18712 "CParse/parser.c"
    break;

  case 804: /* stringbrace: LBRACE  */
#line 12282 "CParse/parser.y"
                        {
		  if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
		  (yyval.str) = NewString(scanner_ccode);
               }
#line 18721 "CParse/parser.c"
    break;

  case 806: /* options: LPAREN kwargs RPAREN  */
#line 12289 "CParse/parser.y"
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
#line 18739 "CParse/parser.c"
    break;

  case 807: /* options: %empty  */
#line 12302 "CParse/parser.y"
                        { (yyval.node) = 0; }
#line 18745 "CParse/parser.c"
    break;

  case 808: /* kwargs: kwargs_builder  */
#line 12306 "CParse/parser.y"
                                {
		 (yyval.node) = (yyvsp[0].nodebuilder).node;
	       }
#line 18753 "CParse/parser.c"
    break;

  case 809: /* kwargs_builder: idstring EQUAL stringnum  */
#line 12311 "CParse/parser.y"
                                          {
		 Node *n = NewHash();
		 Setattr(n, "name", (yyvsp[-2].id));
		 Setattr(n, "value", (yyvsp[0].str));
		 Delete((yyvsp[0].str));
		 (yyval.nodebuilder).node = (yyval.nodebuilder).last = n;
	       }
#line 18765 "CParse/parser.c"
    break;

  case 810: /* kwargs_builder: kwargs_builder COMMA idstring EQUAL stringnum  */
#line 12318 "CParse/parser.y"
                                                                   {
		 (yyval.nodebuilder) = (yyvsp[-4].nodebuilder);
		 Node *n = NewHash();
		 Setattr(n, "name", (yyvsp[-2].id));
		 Setattr(n, "value", (yyvsp[0].str));
		 Delete((yyvsp[0].str));
		 set_nextSibling((yyval.nodebuilder).last, n);
		 (yyval.nodebuilder).last = n;
	       }
#line 18779 "CParse/parser.c"
    break;

  case 811: /* kwargs_builder: idstring  */
#line 12327 "CParse/parser.y"
                          {
		 Node *n = NewHash();
		 Setattr(n, "name", (yyvsp[0].id));
		 (yyval.nodebuilder).node = (yyval.nodebuilder).last = n;
	       }
#line 18789 "CParse/parser.c"
    break;

  case 812: /* kwargs_builder: kwargs_builder COMMA idstring  */
#line 12332 "CParse/parser.y"
                                                   {
		 (yyval.nodebuilder) = (yyvsp[-2].nodebuilder);
		 Node *n = NewHash();
		 Setattr(n, "name", (yyvsp[0].id));
		 set_nextSibling((yyval.nodebuilder).last, n);
		 (yyval.nodebuilder).last = n;
	       }
#line 18801 "CParse/parser.c"
    break;

  case 813: /* kwargs_builder: idstring EQUAL stringtype  */
#line 12339 "CParse/parser.y"
                                           {
		 Node *n = (yyvsp[0].node);
		 Setattr(n, "name", (yyvsp[-2].id));
		 (yyval.nodebuilder).node = (yyval.nodebuilder).last = n;
	       }
#line 18811 "CParse/parser.c"
    break;

  case 814: /* kwargs_builder: kwargs_builder COMMA idstring EQUAL stringtype  */
#line 12344 "CParse/parser.y"
                                                                    {
		 (yyval.nodebuilder) = (yyvsp[-4].nodebuilder);
		 Node *n = (yyvsp[0].node);
		 Setattr(n, "name", (yyvsp[-2].id));
		 set_nextSibling((yyval.nodebuilder).last, n);
		 (yyval.nodebuilder).last = n;
	       }
#line 18823 "CParse/parser.c"
    break;

  case 816: /* stringnum: exprnum  */
#line 12354 "CParse/parser.y"
                         {
		 (yyval.str) = (yyvsp[0].dtype).val;
               }
#line 18831 "CParse/parser.c"
    break;


#line 18835 "CParse/parser.c"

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

#line 12359 "CParse/parser.y"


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

