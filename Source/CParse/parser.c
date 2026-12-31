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
#line 36 "CParse/parser.y"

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
#define YYMAXDEPTH 1000000     /* swig4ada: a list of literals is as deep as it is long, and Bison's 10,000 stopped one of some 3,000. */

/* -----------------------------------------------------------------------------
 *                               Externals
 * ----------------------------------------------------------------------------- */

int  yyparse(void);

/* swig4ada: the states which the parser has while it reads a token, for 'cparse_takes_tokens', below the grammar: the
   call of 'yylex' in 'yyparse' notes where they begin and end. */
static const void *swig4ada_states_first = 0;
static const void *swig4ada_states_last = 0;
#define yylex() (swig4ada_states_first = yyss, swig4ada_states_last = yyssp, yylex ())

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

/* swig4ada: whether a constraint of a member of an instance holds (1), fails (0) or is not worked out (-1). An atom which is an
   expression is worked out by the module, as an argument of a template of the type 'bool' (Swig_symbol_argument_value), in the
   scope of the template; a concept, a requires-expression and a fold are not worked out. Of 'A && B' one which fails decides,
   and of 'A || B' one which holds, as C++ has it. */
static int swig4ada_constraint_holds(Node *c, Symtab *scope) {
  String *op = Getattr(c, "op");
  String *kind = Getattr(c, "kind");
  if (!op)
    return -1;
  if (Equal(op, "and") || Equal(op, "or")) {
    int deciding = Equal(op, "and") ? 0 : 1;
    int result = !deciding;
    Node *e;
    for (e = firstChild(c); e; e = nextSibling(e)) {
      int holds = swig4ada_constraint_holds(e, scope);
      if (holds == deciding)
	return holds;
      if (holds < 0)
	result = -1;
    }
    return result;
  }
  if (kind && Equal(kind, "parens"))
    return firstChild(c) ? swig4ada_constraint_holds(firstChild(c), scope) : -1;
  if (kind && Equal(kind, "expression") && Getattr(c, "value")) {
    String *worked = Swig_symbol_argument_value(Getattr(c, "value"), "bool", scope, scope);
    int result = !worked ? -1 : Equal(worked, "true") || Equal(worked, "1") ? 1 : Equal(worked, "false") || Equal(worked, "0") ? 0 : -1;
    Delete(worked);
    return result;
  }
  return -1;
}

static int swig4ada_member_holds(Node *n, Symtab *scope) {
  Node *c = Getattr(n, "constraint");
  return c ? swig4ada_constraint_holds(c, scope) : 1;
}

static int swig4ada_alike(const String *a, const String *b) {
  return (!a && !b) || (a && b && Equal(a, b));
}

SwigType *swig4ada_type_of_an_operand(const char *text, int purpose, Symtab *scope);
int SwigType_argument_is_an_expression(const String *t);     /* Of stype.c. */
static void settle_declaration(Node *n);

/* swig4ada: the parameters of a template, each with the argument which stands for it, while the 'decltype's of an instance are worked
   out ('swig4ada_work_out_decltypes'), as the core patches no parameter within the text of one. Null otherwise. */
static Hash *swig4ada_arguments_of_the_instance = 0;

/* swig4ada: the parameters of the template which are values, each with the type which it is declared with, and its value, at the
   same time. */
static Hash *swig4ada_values_of_the_instance = 0;
static Hash *swig4ada_value_types_of_the_instance = 0;

static SwigType *swig4ada_argument_for(const String *name) {
  return swig4ada_arguments_of_the_instance ? Getattr(swig4ada_arguments_of_the_instance, name) : 0;
}

static int swig4ada_is_a_parameter_of_the_instance(const char *name) {
  return swig4ada_arguments_of_the_instance
    && (Getattr(swig4ada_arguments_of_the_instance, name) || Getattr(swig4ada_values_of_the_instance, name));
}

int cparse_is_a_template_parameter(const char *name);

/* swig4ada: whether the text of an expression names one of the parameters which 'is_one' knows: a word which is no member ('.x',
   '->x') and no part of a scoped name ('ns::T') after the first. */
static int swig4ada_names_a_parameter(const char *c, int (*is_one)(const char *)) {
  char word[256];
  int previous = ' ';
  while (*c) {
    if (*c == '"' || *c == '\'') {
      const char quote = *c++;
      while (*c && *c != quote)
	c += *c == '\\' && c[1] ? 2 : 1;
      if (*c)
	c++;
      previous = quote;
    } else if (isalpha((unsigned char) *c) || *c == '_') {
      int length = 0;
      while (isalnum((unsigned char) *c) || *c == '_') {
	if (length < 255)
	  word[length++] = *c;
	c++;
      }
      word[length] = 0;
      if (previous != '.' && previous != '>' && previous != ':' && length < 255 && is_one(word))
	return 1;
      previous = 'a';
    } else if (isdigit((unsigned char) *c)) {
      while (isalnum((unsigned char) *c) || *c == '_' || *c == '.')
	c++;
      previous = '0';
    } else {
      if (!isspace((unsigned char) *c))
	previous = *c == '>' && previous != '-' ? '<' : *c;
      c++;
    }
  }
  return 0;
}

/* swig4ada: a type whose base is a 'decltype' of the template ('decltype (std::declval<const T &> ().count ())'), worked out in the
   instance whose arguments 'swig4ada_arguments_of_the_instance' holds; or null, where it is not worked out. One which names a parameter
   of the template is given warning 344 there (at 'where'), as the template gave none. */
static SwigType *swig4ada_decltype_worked_out(const SwigType *type, Node *where) {
  const char *text = Char(type);
  const char *at = strstr(text, "decltype(");
  String *expression;
  SwigType *worked_out;
  SwigType *result;
  int depth = 0;
  const char *c;
  if (!at || (at != text && at[-1] != '.'))
    return 0;
  for (c = at + 8; *c; c++) {
    if (*c == '(')
      depth++;
    else if (*c == ')' && --depth == 0)
      break;
  }
  if (!*c || c[1])
    return 0;
  expression = NewStringWithSize(at + 9, (int)(c - at - 9));
  worked_out = swig4ada_type_of_an_operand(Char(expression), 'D', 0);
  if (worked_out && at != text && (SwigType_isreference(worked_out) || SwigType_isrvalue_reference(worked_out))) {
    /* A reference is not qualified, and a pointer to one C++ has not. */
    String *prefix = NewStringWithSize(text, (int)(at - text));
    int is_qualifiers = Strncmp(prefix, "q(", 2) == 0 && Strstr(prefix, ").") == Char(prefix) + Len(prefix) - 2;
    Delete(prefix);
    if (is_qualifiers) {
      Delete(expression);
      return worked_out;
    }
    Delete(worked_out);
    worked_out = 0;
  }
  if (!worked_out) {
    if (swig4ada_names_a_parameter(Char(expression), swig4ada_is_a_parameter_of_the_instance))
      Swig_warning(WARN_CPP11_DECLTYPE, Getfile(where), Getline(where), "Unable to deduce decltype for '%s'.\n", expression);
    Delete(expression);
    return 0;
  }
  Delete(expression);     /* The reader put the arguments in: a class of the name of a parameter which the type names is that class. */
  result = NewStringWithSize(text, (int)(at - text));
  Append(result, worked_out);
  Delete(worked_out);
  return result;
}

static void swig4ada_work_out_decltypes_of(Node *n);

/* One node, and what it holds. */
static void swig4ada_work_out_decltypes_in(Node *n) {
  SwigType *type = Getattr(n, "type");
  SwigType *worked_out = type && Strstr(type, "decltype(") ? swig4ada_decltype_worked_out(type, n) : 0;
  Parm *p;
  if (worked_out) {
    Setattr(n, "type", worked_out);
    Delete(worked_out);
    if (Equal(nodeType(n), "cdecl"))
      settle_declaration(n);
  }
  for (p = Getattr(n, "parms"); p; p = nextSibling(p)) {
    SwigType *ptype = Getattr(p, "type");
    SwigType *pworked = ptype && Strstr(ptype, "decltype(") ? swig4ada_decltype_worked_out(ptype, n) : 0;
    if (pworked) {
      String *decl = Getattr(n, "decl");
      if (decl && Strstr(decl, ptype))
	Replace(decl, ptype, pworked, DOH_REPLACE_FIRST);
      Setattr(p, "type", pworked);
      Delete(pworked);
    }
  }
  swig4ada_work_out_decltypes_of(firstChild(n));
}

/* A template among the members is not, as its own instance works its out, with parameters which are not these. */
static void swig4ada_work_out_decltypes_of(Node *n) {
  for (; n; n = nextSibling(n))
    if (!Equal(nodeType(n), "template"))
      swig4ada_work_out_decltypes_in(n);
}

/* swig4ada: the 'decltype's of an instance which name a parameter of its template ('using count_t = decltype (std::declval<T> ().count
   ());'), worked out now that each parameter stands for its argument: the template leaves them to it ('decltype_alone'), and the core
   patches no parameter within the text of one. One which is not worked out is left as it is, with warning 344. A parameter which is a
   value is one of the type which it is declared with ('swig4ada_values_of_the_instance'); a pack and a template stand for nothing. */
static void swig4ada_work_out_decltypes(Node *instance) {
  Parm *p;
  Parm *raw;
  if (!cparse_cplusplus)
    return;
  swig4ada_arguments_of_the_instance = NewHash();
  swig4ada_values_of_the_instance = NewHash();
  swig4ada_value_types_of_the_instance = NewHash();
  for (p = Getattr(instance, "templateparms"), raw = Getattr(instance, "templateparmsraw"); p; p = nextSibling(p), raw = raw ? nextSibling(raw) : 0) {
    String *name = Getattr(p, "name");
    SwigType *kind = raw ? Getattr(raw, "type") : 0;
    SwigType *value = Getattr(p, "value");
    SwigType *type = Getattr(p, "type");
    if (!name || !kind || SwigType_isvariadic(kind) || (value && SwigType_isvariadic(value)) || (type && SwigType_isvariadic(type)))
      continue;
    if (Equal(kind, "class") || Equal(kind, "typename")) {
      SwigType *argument = value ? value : type;
      if (argument && !Strstr(argument, "v."))
	Setattr(swig4ada_arguments_of_the_instance, name, argument);
    } else if (value && type && Strncmp(kind, "template", 8) != 0) {
      Setattr(swig4ada_values_of_the_instance, name, value);
      Setattr(swig4ada_value_types_of_the_instance, name, type);
    }
  }
  if (Len(swig4ada_arguments_of_the_instance) || Len(swig4ada_values_of_the_instance))
    swig4ada_work_out_decltypes_in(instance);
  Delete(swig4ada_arguments_of_the_instance);
  Delete(swig4ada_values_of_the_instance);
  Delete(swig4ada_value_types_of_the_instance);
  swig4ada_arguments_of_the_instance = 0;
  swig4ada_values_of_the_instance = 0;
  swig4ada_value_types_of_the_instance = 0;
}

/* swig4ada: whether a member is a constructor which copies or moves an object of its class: of one parameter, a reference to
   the class itself. */
static int swig4ada_copies_its_class(Node *n, Node *templ) {
  Parm *p = Getattr(n, "parms");
  SwigType *t;
  String *base;
  String *last;
  String *own;
  int copies;
  if (!Equal(nodeType(n), "constructor") || !p || nextSibling(p))
    return 0;
  t = Copy(Getattr(p, "type"));
  if (SwigType_isreference(t))
    SwigType_del_reference(t);
  else if (SwigType_isrvalue_reference(t))
    SwigType_del_rvalue_reference(t);
  else {
    Delete(t);
    return 0;
  }
  if (SwigType_isqualifier(t))
    SwigType_del_qualifier(t);
  base = SwigType_istemplate(t) ? SwigType_templateprefix(t) : Copy(t);
  last = Swig_scopename_last(base);
  own = Swig_scopename_last(Getattr(templ, "name"));
  copies = Equal(last, own);
  Delete(own);
  Delete(last);
  Delete(base);
  Delete(t);
  return copies;
}

/* swig4ada: whether a later member is a twin of one, which clashed with it in the template (warning 302): of the same kind, name
   and declarator. */
static int swig4ada_is_a_twin(Node *twin, Node *n) {
  return GetFlag(twin, "swig4ada:constrained_twin") && Equal(nodeType(twin), nodeType(n)) && swig4ada_alike(Getattr(twin, "name"), Getattr(n, "name"))
      && swig4ada_alike(Getattr(twin, "decl"), Getattr(n, "decl"));
}

static List *swig4ada_members_taken_out = 0;     /* Which hold each member that is taken out of an instance, as the tree no longer does. */

static void swig4ada_take_out(List *out, Node *n) {
  if (!GetFlag(n, "swig4ada:taken_out")) {
    SetFlag(n, "swig4ada:taken_out");
    Append(out, n);
  }
}

/* swig4ada: the members of an instance of a class template whose constraints fail in it ('Hook () requires (M != normal_link)
   { }' of 'Hook<normal_link>'), which C++ does not declare there. Each is taken out of the tree of the instance where a later member
   which clashed with it in the template (warning 302), and whose own constraint does not fail, takes its place ('Hook () requires
   (M == normal_link) = default;', of boost intrusive's generic_hook.hpp); and so is such a later member whose constraint fails, as
   whatever walks the members of a class sees one which is an error too. Where no later member takes its place, it is a member which
   is deleted, as its declaration keeps C++ from declaring a constructor or an assignment of its own. One which copies or moves an
   object of its class leaves an instance which can be neither copied nor moved, and which G++ passes in registers all the same, as
   it is not eligible: what the module knows of a class says no such thing, so the instance says it ('ada:unweighed_copy'), and the
   module leaves it to C++ to make. A constraint which is not worked out holds, as in upstream: the first of two is kept. Only where
   the module works the constraints out, as the template flags the twins only then ('swig4ada:constrained_twin', which templ.c patches
   though it is an error). */
static void swig4ada_weigh_the_constraints(Node *instance, Node *templ) {
  Symtab *scope = Getattr(templ, "symtab") ? Getattr(templ, "symtab") : Getattr(templ, "sym:symtab");
  List *out;
  Node *n;
  Iterator each;
  if (!Swig_symbol_argument_value || !Equal(nodeType(instance), "class"))
    return;
  out = NewList();
  for (n = firstChild(instance); n; n = nextSibling(n)) {
    String *kind = nodeType(n);
    Node *twin;
    Node *taker = 0;
    int holds;
    if (!(Equal(kind, "cdecl") || Equal(kind, "constructor") || Equal(kind, "destructor")) || !Getattr(n, "constraint") || Getattr(n, "error")
	|| GetFlag(n, "swig4ada:taken_out"))
      continue;
    holds = swig4ada_member_holds(n, scope);
    if (holds == -1)
      continue;
    for (twin = nextSibling(n); twin; twin = nextSibling(twin)) {
      if (swig4ada_is_a_twin(twin, n)) {
	int twin_holds = swig4ada_member_holds(twin, scope);
	if (twin_holds == 0)
	  swig4ada_take_out(out, twin);
	else if (holds == 0 && !taker)
	  taker = twin;
      }
    }
    if (holds == 1)
      continue;
    if (taker) {
      Delattr(taker, "error");
      Delattr(taker, "swig4ada:constrained_twin");
      Setattr(taker, "sym:name", Getattr(n, "sym:name"));
      swig4ada_take_out(out, n);
    } else {
      Setattr(n, "value", "delete");     /* add_symbols flags it 'deleted'. */
      Delattr(n, "code");
      if (swig4ada_copies_its_class(n, templ))
	SetFlag(instance, "ada:unweighed_copy");
    }
  }
  if (!swig4ada_members_taken_out)
    swig4ada_members_taken_out = NewList();
  for (each = First(out); each.item; each = Next(each)) {
    Append(swig4ada_members_taken_out, each.item);     /* Ahead of 'removeNode', which would else free it. */
    removeNode(each.item);
  }
  Delete(out);
}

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

/* swig4ada: a member function, or a destructor, which is marked 'override' says so on its node ("ada:override"), as one which is
   marked 'final' does by upstream's "final". C++ takes either of a virtual function alone, so a class with such a member has a
   virtual function by a base class, which a language module does not see where the interface does not show that base. Upstream
   drops the word. It is noted where it is read ('virt_specifier_seq'), and taken by the member which is numbered next, which is
   the one whose declaration it is of, as each member is numbered where it is made, read or left out. */
static int swig4ada_override_read = 0;

static void swig4ada_number_member(Node *member) {
  if (swig4ada_override_read) {
    Node *n;
    for (n = member; n; n = nextSibling(n))
      SetFlag(n, "ada:override");
    swig4ada_override_read = 0;
  }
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
      /* The list takes it as it is given ('List_set' of DOH adds no reference of its own), so it is not deleted here. */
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
     - elsewhere within the braces of a class it is of a member, whose place it changes: an alignment which is a
       number is noted on the node of the member ("ada:align", 'swig4ada_member_pending'), and for anything else
       the class is noted as one whose layout is not followed ("ada:unfollowed"), and the Ada module has C alone
       make it;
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
   failed its check of layout.)

   'vector_size (n)' makes a vector type of the compiler of what it is stated of: 'typedef float v4sf __attribute__
   ((vector_size (16)));' is of 16 bytes, aligned to 16, which the compiler passes in a register, and is no 'float'.
   A typedef, or an alias, is given "ada:vector" by the same places as its alignment ('swig4ada_typedef_..._vector'),
   and any other declaration within which it is stated (a variable, a member, or a function which takes or returns
   one) is given it by the action which gives a name its label ('swig4ada_vector_stated', kept as the labels are,
   and given to each name of the declaration, as one ahead of the names is of them all). The Ada module has no type
   for one, and leaves out what is of it. (Until 2027-01-01 the attribute was passed over, and such a typedef was
   bound as its element: libyuv's 'row.h' has thirteen.) */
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
static int swig4ada_typedef_pending_vector = 0;
static int swig4ada_typedef_all_vector = 0;
static int swig4ada_typedef_own_vector[SWIG4ADA_TYPEDEF_NAMES];
static int swig4ada_vector_stated = 0;     /* Of a declaration which is no typedef. */

static void swig4ada_forget_typedef_alignment(void) {
  int i;
  swig4ada_typedef_pending = 0;
  swig4ada_typedef_all = 0;
  swig4ada_typedef_name = 0;
  swig4ada_typedef_pending_vector = 0;
  swig4ada_typedef_all_vector = 0;
  Delete(swig4ada_typedef_pending_as);
  swig4ada_typedef_pending_as = 0;
  Delete(swig4ada_typedef_all_as);
  swig4ada_typedef_all_as = 0;
  for (i = 0; i < SWIG4ADA_TYPEDEF_NAMES; i++) {
    swig4ada_typedef_own[i] = 0;
    Delete(swig4ada_typedef_own_as[i]);
    swig4ada_typedef_own_as[i] = 0;
    swig4ada_typedef_own_vector[i] = 0;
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
  swig4ada_vector_stated = 0;     /* See 'cparse_attribute'. */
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
    if (swig4ada_vector_stated && swig4ada_asm_ended <= 1)
      SetFlag(each, "ada:vector");     /* A vector type of the compiler was stated within the declaration. */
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

/* A constructor is the declaration of no 'c_decl', so its own action gives it what its parameters stated of a vector
   type of the compiler ('Edge (float x __attribute__ ((vector_size (16))));'), which would else be given to the
   member that follows it. */
static void swig4ada_take_vector_of_constructor(Node *n) {
  if (n && swig4ada_vector_stated && swig4ada_asm_ended <= 1)
    SetFlag(n, "ada:vector");
  swig4ada_vector_stated = 0;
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

/* swig4ada: an alignment which an attribute states of a member, as a number ('int x __attribute__ ((aligned (16)));',
   'alignas (16) int x;', '_Alignas (16) int x;'), by which GCC aligns the member to that at least, and its class with
   it. It is taken as that of a typedef is: one which a comma or the semicolon follows is of the name before it alone,
   and any other is of each name of the declaration ('swig4ada_member_pending', '_own' and '_all', by the count of the
   names, 'swig4ada_asm_name'), the greatest where several are stated, and the action of the declaration gives each
   node its own ("ada:align", in bytes; 'swig4ada_take_member_alignment'). It is of the innermost class which is open
   at the attribute ('swig4ada_member_class', with the count of the open classes, 'swig4ada_member_depth'), and is
   taken by a declaration of that class alone. 'swig4ada_member_ended' is 1 once the semicolon of its declaration is
   read, and one which no action has taken by the token after that is of a member which a class declares with its
   body ('struct { int a; } x __attribute__ ((aligned (16)));'): the class is then noted as one whose layout is not
   followed ("ada:unfollowed"), as it is for an alignment of a member which is no number, and for 'packed' of one. One
   which the body of a function follows says nothing of a layout. (Until 2026-12-22 a class with any of them was not
   followed, and was made by C alone, with warning 862.) */
static int swig4ada_member_pending = 0;
static int swig4ada_member_all = 0;
static int swig4ada_member_own[SWIG4ADA_TYPEDEF_NAMES];
static Node *swig4ada_member_class = 0;
static int swig4ada_member_depth = 0;
static int swig4ada_member_ended = 0;

static void swig4ada_forget_member_alignment(int is_untaken) {
  int i;
  if (is_untaken && swig4ada_member_class)
    SetFlag(swig4ada_member_class, "ada:unfollowed");
  swig4ada_member_pending = 0;
  swig4ada_member_all = 0;
  for (i = 0; i < SWIG4ADA_TYPEDEF_NAMES; i++)
    swig4ada_member_own[i] = 0;
  swig4ada_member_class = 0;
  swig4ada_member_depth = 0;
  swig4ada_member_ended = 0;
}

void cparse_atomic(int of_a_declaration) {
  swig4ada_parm_atomic = 1;
  if (of_a_declaration) {
    swig4ada_atomic_seen = 1;
    swig4ada_atomic_depth = swig4ada_open_bodies ? Len(swig4ada_open_bodies) : 0;
  }
}

/* swig4ada: whether a name is that of a parameter of the template which is being declared, or of the class template which holds
   it, for the scanner: a member of what names one is no template where no 'template' says that it is
   ('std::numeric_limits<Integer>::digits10 < 9', of Boost's decimal). */
int cparse_is_a_template_parameter(const char *name) {
  Parm *p;
  int outer;
  for (outer = 0; outer < 2; outer++)
    for (p = outer ? (currentOuterClass ? Getattr(currentOuterClass, "template_parameters") : 0) : template_parameters; p; p = nextSibling(p)) {
      String *its_name = Getattr(p, "name");
      if (its_name && strcmp(Char(its_name), name) == 0)
	return 1;
    }
  return 0;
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
  if (swig4ada_member_pending) {
    /* The token after an attribute of a member: a comma or the semicolon, and it was of the name before it. */
    if (is_class_key == 4 || is_class_key == 5) {
      if (swig4ada_asm_name >= SWIG4ADA_TYPEDEF_NAMES)
	SetFlag(swig4ada_member_class, "ada:unfollowed");
      else if (swig4ada_member_pending > swig4ada_member_own[swig4ada_asm_name])
	swig4ada_member_own[swig4ada_asm_name] = swig4ada_member_pending;
    } else if (swig4ada_member_pending > swig4ada_member_all) {
      swig4ada_member_all = swig4ada_member_pending;
    }
    swig4ada_member_pending = 0;
  }
  if (swig4ada_member_class) {
    if (swig4ada_member_ended || open_classes < swig4ada_member_depth)
      swig4ada_forget_member_alignment(1);     /* No action took it. */
    else if (is_class_key == 4 && open_classes == swig4ada_member_depth)
      swig4ada_member_ended = 1;
    else if (is_class_key == 7 && open_classes == swig4ada_member_depth)
      swig4ada_forget_member_alignment(0);     /* Of a function. */
  }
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
  if (swig4ada_typedef_pending_vector) {
    /* Likewise of 'vector_size': of the name before it, or of each name which the typedef declares. */
    if ((is_class_key == 4 || is_class_key == 5) && swig4ada_typedef_name < SWIG4ADA_TYPEDEF_NAMES)
      swig4ada_typedef_own_vector[swig4ada_typedef_name] = 1;
    else
      swig4ada_typedef_all_vector = 1;
    swig4ada_typedef_pending_vector = 0;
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
  int vector = 0;           /* 'vector_size' is stated. */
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
        } else if ((length == 11 && strncmp(word, "vector_size", 11) == 0) || (length == 15 && strncmp(word, "__vector_size__", 15) == 0)) {
          vector = 1;
        }
      } else {
        c++;
      }
    }
  }

  if (vector) {
    /* A vector type of the compiler: of a typedef, which is told of with its alignment, or of another declaration,
       which is told of with its labels. What else the attribute states is taken as ever, below. */
    if (swig4ada_typedef_open && (swig4ada_open_bodies ? Len(swig4ada_open_bodies) : 0) == swig4ada_typedef_depth) {
      swig4ada_typedef_pending_vector = 1;
    } else {
      if (swig4ada_asm_ended)
	swig4ada_forget_asm_labels();     /* What was kept is of a declaration which has ended. */
      swig4ada_vector_stated = 1;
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
    /* Of a member: an alignment which is a number is kept for its declaration (see 'swig4ada_member_pending'). */
    int depth = Len(swig4ada_open_bodies);
    Node *the_class = Getitem(swig4ada_open_bodies, depth - 1);
    if (swig4ada_member_class && (swig4ada_member_class != the_class || swig4ada_member_depth != depth))
      swig4ada_forget_member_alignment(1);
    if (packed || unfollowed) {
      SetFlag(the_class, "ada:unfollowed");
    } else {
      swig4ada_member_class = the_class;
      swig4ada_member_depth = depth;
      if (aligned > swig4ada_member_pending)
	swig4ada_member_pending = aligned;
    }
  }
}

/* Called where a class ends, with what it declares: an alignment which an attribute of a typedef states of the
   name which the typedef gives the class ('typedef struct { ... } T __attribute__ ((aligned (16)));') makes a type
   which is aligned so and is of the size of the class, as a class which states its own alignment is not. The Ada
   module does not lay such a type out: the class is noted as one whose layout is not followed. Where the class has no
   name of its own, the name which the typedef gives it is the one by which the wrapper makes an object of it, and that
   type may be of a size which is no multiple of its alignment: it is noted as aligned by its typedef. */
static void swig4ada_take_typedef_alignment_of_class(Node *the_class, int has_no_name) {
  int i;
  int stated = swig4ada_typedef_all;
  for (i = 0; i < SWIG4ADA_TYPEDEF_NAMES; i++)
    stated = stated || swig4ada_typedef_own[i];
  if (stated && the_class) {
    SetFlag(the_class, "ada:unfollowed");
    if (has_no_name)
      SetFlag(the_class, "ada:typedef_aligned");
  }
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
      if (swig4ada_typedef_all_vector || (name < SWIG4ADA_TYPEDEF_NAMES && swig4ada_typedef_own_vector[name]))
	SetFlag(each, "ada:vector");
    }
  }
  swig4ada_forget_typedef_alignment();
}

/* Called by the action of a declaration: each name which it declares takes the alignment which an attribute states of
   it, where the declaration is of the class whose member the attribute is of (see 'swig4ada_member_pending'). */
static void swig4ada_take_member_alignment(Node *first) {
  Node *each;
  int name = 0;
  if (!swig4ada_member_class || (swig4ada_open_bodies ? Len(swig4ada_open_bodies) : 0) != swig4ada_member_depth)
    return;
  for (each = first; each; each = nextSibling(each), name++) {
    int own = name < SWIG4ADA_TYPEDEF_NAMES ? swig4ada_member_own[name] : 0;
    int stated = own > swig4ada_member_all ? own : swig4ada_member_all;
    if (stated)
      SetInt(each, "ada:align", stated);
  }
  swig4ada_forget_member_alignment(0);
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
  swig4ada_vector_stated = 0;     /* One which the head of the class states ('struct is_vec<T __attribute__ ((vector_size (8)))>') is of no member. */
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

  if (Getattr(n, "doxygen")) {
    /* swig4ada: the two are two comments, one ahead of the declaration and one after it, and the second begins a line:
       upstream joins them with nothing between. Where the first ends is noted ('ada:comment_ahead', the number of
       its characters), as each has an edge and blanks of its own which a module may take off. And the forms which a
       default argument makes of the function share the comment already, so they have what is added and are told
       where it begins: upstream gives each the second comment in the place of both. */
    String *both = Getattr(n, "doxygen");
    String *ahead = NewStringf("%d", Len(both));
    Node *each;
    Append(both, "\n");
    Append(both, comment);
    if (!Getattr(n, "ada:comment_ahead"))
      Setattr(n, "ada:comment_ahead", ahead);
    name = Getattr(n, "name");
    for (each = nextSibling(n); name && each && Getattr(each, "name") && Strcmp(Getattr(each, "name"), name) == 0; each = nextSibling(each)) {
      if (Getattr(each, "doxygen") == both && !Getattr(each, "ada:comment_ahead"))
	Setattr(each, "ada:comment_ahead", ahead);
    }
    Delete(ahead);
    return;
  } else {
    Setattr(n, "doxygen", comment);
    /* This is the first comment, populate it with @params, if any */
    p = Getattr(n, "parms");
    while (p) {
      if (Getattr(p, "doxygen") && Getattr(p, "name"))     /* swig4ada: one with no name has no line. Upstream writes '@param' alone for it, as 'Printv' ends at a name which is null. */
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

/* swig4ada: gives a declaration the comment which follows it. A plain one (the meta attribute 'ada:plain' of its
   text, which the scanner sets where a module asks for plain comments) which begins on the line of the last parameter
   of a function, whose first parameter is on a line ahead of that, is the comment of that parameter, as headers have
   it ('int a,     // the first', 'int b);    // the second'): of 872 such lines of the headers of a system, all but
   a few. It is added to the comment of the function as those of the other parameters are. One which Doxygen reads
   is the function's there, as Doxygen has it. */
static void set_comment_after(Node *n, String *comment) {
  Parm *first = n && comment && Getmeta(comment, "ada:plain") ? Getattr(n, "parms") : 0;
  Parm *last = first;
  while (last && nextSibling(last))
    last = nextSibling(last);
  if (first && last != first && Getattr(last, "name") && !Getattr(last, "doxygen")
      && Getline(last) == Getline(comment) && Getline(first) < Getline(comment)
      && Getfile(last) && Getfile(comment) && Equal(Getfile(last), Getfile(comment))) {
    String *its_own = Getattr(n, "doxygen");
    Setattr(last, "doxygen", comment);
    if (its_own && !Getattr(n, "ada:comment_ahead"))
      Printv(its_own, "\n@param ", Getattr(last, "name"), comment, NIL);
    return;
  }
  set_comment(n, comment);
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

/* swig4ada: whether a type which a declarator makes is a reference to a function ('(&) (void *)': 'r.f(p.void).'), which
   'SwigType_pop_function' takes for a function that a reference qualifies, and takes off whole. */
static int swig4ada_refers_to_a_function(SwigType *type) {
  return type && (Strncmp(type, "r.f(", 4) == 0 || Strncmp(type, "z.f(", 4) == 0);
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
    if (!SwigType_isfunction(decl) || (inclass && iscdecl && !Getattr(n, "refqualifier") && (Strncmp(decl, "r.f(", 4) == 0 || Strncmp(decl, "z.f(", 4) == 0))) {     /* swig4ada: a member which is a reference to a function is no function. */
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
	  if (Swig_symbol_argument_value && template_parameters && (Getattr(n, "constraint") || Getattr(c, "constraint")))
	    SetFlag(n, "swig4ada:constrained_twin");     /* swig4ada: which an instance may take, 'swig4ada_weigh_the_constraints' */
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


#line 4042 "CParse/parser.c"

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
  YYSYMBOL_TYPE_NAMED = 14,                /* TYPE_NAMED  */
  YYSYMBOL_END_OF_BRACES = 15,             /* END_OF_BRACES  */
  YYSYMBOL_BRACES_AND_MORE = 16,           /* BRACES_AND_MORE  */
  YYSYMBOL_NUM_INT = 17,                   /* NUM_INT  */
  YYSYMBOL_NUM_DOUBLE = 18,                /* NUM_DOUBLE  */
  YYSYMBOL_NUM_FLOAT = 19,                 /* NUM_FLOAT  */
  YYSYMBOL_NUM_LONGDOUBLE = 20,            /* NUM_LONGDOUBLE  */
  YYSYMBOL_NUM_UNSIGNED = 21,              /* NUM_UNSIGNED  */
  YYSYMBOL_NUM_LONG = 22,                  /* NUM_LONG  */
  YYSYMBOL_NUM_ULONG = 23,                 /* NUM_ULONG  */
  YYSYMBOL_NUM_LONGLONG = 24,              /* NUM_LONGLONG  */
  YYSYMBOL_NUM_ULONGLONG = 25,             /* NUM_ULONGLONG  */
  YYSYMBOL_NUM_BOOL = 26,                  /* NUM_BOOL  */
  YYSYMBOL_TYPEDEF = 27,                   /* TYPEDEF  */
  YYSYMBOL_TYPE_INT = 28,                  /* TYPE_INT  */
  YYSYMBOL_TYPE_UNSIGNED = 29,             /* TYPE_UNSIGNED  */
  YYSYMBOL_TYPE_SHORT = 30,                /* TYPE_SHORT  */
  YYSYMBOL_TYPE_LONG = 31,                 /* TYPE_LONG  */
  YYSYMBOL_TYPE_FLOAT = 32,                /* TYPE_FLOAT  */
  YYSYMBOL_TYPE_DOUBLE = 33,               /* TYPE_DOUBLE  */
  YYSYMBOL_TYPE_CHAR = 34,                 /* TYPE_CHAR  */
  YYSYMBOL_TYPE_WCHAR = 35,                /* TYPE_WCHAR  */
  YYSYMBOL_TYPE_VOID = 36,                 /* TYPE_VOID  */
  YYSYMBOL_TYPE_SIGNED = 37,               /* TYPE_SIGNED  */
  YYSYMBOL_TYPE_BOOL = 38,                 /* TYPE_BOOL  */
  YYSYMBOL_TYPE_COMPLEX = 39,              /* TYPE_COMPLEX  */
  YYSYMBOL_TYPE_NON_ISO_INT8 = 40,         /* TYPE_NON_ISO_INT8  */
  YYSYMBOL_TYPE_NON_ISO_INT16 = 41,        /* TYPE_NON_ISO_INT16  */
  YYSYMBOL_TYPE_NON_ISO_INT32 = 42,        /* TYPE_NON_ISO_INT32  */
  YYSYMBOL_TYPE_NON_ISO_INT64 = 43,        /* TYPE_NON_ISO_INT64  */
  YYSYMBOL_LPAREN = 44,                    /* LPAREN  */
  YYSYMBOL_RPAREN = 45,                    /* RPAREN  */
  YYSYMBOL_COMMA = 46,                     /* COMMA  */
  YYSYMBOL_SEMI = 47,                      /* SEMI  */
  YYSYMBOL_EXTERN = 48,                    /* EXTERN  */
  YYSYMBOL_LBRACE = 49,                    /* LBRACE  */
  YYSYMBOL_RBRACE = 50,                    /* RBRACE  */
  YYSYMBOL_PERIOD = 51,                    /* PERIOD  */
  YYSYMBOL_ELLIPSIS = 52,                  /* ELLIPSIS  */
  YYSYMBOL_CONST_QUAL = 53,                /* CONST_QUAL  */
  YYSYMBOL_VOLATILE = 54,                  /* VOLATILE  */
  YYSYMBOL_REGISTER = 55,                  /* REGISTER  */
  YYSYMBOL_STRUCT = 56,                    /* STRUCT  */
  YYSYMBOL_UNION = 57,                     /* UNION  */
  YYSYMBOL_EQUAL = 58,                     /* EQUAL  */
  YYSYMBOL_SIZEOF = 59,                    /* SIZEOF  */
  YYSYMBOL_ALIGNOF = 60,                   /* ALIGNOF  */
  YYSYMBOL_MODULE = 61,                    /* MODULE  */
  YYSYMBOL_LBRACKET = 62,                  /* LBRACKET  */
  YYSYMBOL_RBRACKET = 63,                  /* RBRACKET  */
  YYSYMBOL_BEGINFILE = 64,                 /* BEGINFILE  */
  YYSYMBOL_ENDOFFILE = 65,                 /* ENDOFFILE  */
  YYSYMBOL_CONSTANT = 66,                  /* CONSTANT  */
  YYSYMBOL_RENAME = 67,                    /* RENAME  */
  YYSYMBOL_NAMEWARN = 68,                  /* NAMEWARN  */
  YYSYMBOL_EXTEND = 69,                    /* EXTEND  */
  YYSYMBOL_PRAGMA = 70,                    /* PRAGMA  */
  YYSYMBOL_FEATURE = 71,                   /* FEATURE  */
  YYSYMBOL_VARARGS = 72,                   /* VARARGS  */
  YYSYMBOL_ENUM = 73,                      /* ENUM  */
  YYSYMBOL_CLASS = 74,                     /* CLASS  */
  YYSYMBOL_TYPENAME = 75,                  /* TYPENAME  */
  YYSYMBOL_PRIVATE = 76,                   /* PRIVATE  */
  YYSYMBOL_PUBLIC = 77,                    /* PUBLIC  */
  YYSYMBOL_PROTECTED = 78,                 /* PROTECTED  */
  YYSYMBOL_COLON = 79,                     /* COLON  */
  YYSYMBOL_STATIC = 80,                    /* STATIC  */
  YYSYMBOL_VIRTUAL = 81,                   /* VIRTUAL  */
  YYSYMBOL_FRIEND = 82,                    /* FRIEND  */
  YYSYMBOL_THROW = 83,                     /* THROW  */
  YYSYMBOL_CATCH = 84,                     /* CATCH  */
  YYSYMBOL_EXPLICIT = 85,                  /* EXPLICIT  */
  YYSYMBOL_STATIC_ASSERT = 86,             /* STATIC_ASSERT  */
  YYSYMBOL_CONSTEXPR = 87,                 /* CONSTEXPR  */
  YYSYMBOL_CONSTEVAL = 88,                 /* CONSTEVAL  */
  YYSYMBOL_THREAD_LOCAL = 89,              /* THREAD_LOCAL  */
  YYSYMBOL_DECLTYPE = 90,                  /* DECLTYPE  */
  YYSYMBOL_AUTO = 91,                      /* AUTO  */
  YYSYMBOL_NOEXCEPT = 92,                  /* NOEXCEPT  */
  YYSYMBOL_OVERRIDE = 93,                  /* OVERRIDE  */
  YYSYMBOL_FINAL = 94,                     /* FINAL  */
  YYSYMBOL_CONCEPT = 95,                   /* CONCEPT  */
  YYSYMBOL_REQUIRES = 96,                  /* REQUIRES  */
  YYSYMBOL_USING = 97,                     /* USING  */
  YYSYMBOL_NAMESPACE = 98,                 /* NAMESPACE  */
  YYSYMBOL_NATIVE = 99,                    /* NATIVE  */
  YYSYMBOL_INLINE = 100,                   /* INLINE  */
  YYSYMBOL_TYPEMAP = 101,                  /* TYPEMAP  */
  YYSYMBOL_ECHO = 102,                     /* ECHO  */
  YYSYMBOL_APPLY = 103,                    /* APPLY  */
  YYSYMBOL_CLEAR = 104,                    /* CLEAR  */
  YYSYMBOL_SWIGTEMPLATE = 105,             /* SWIGTEMPLATE  */
  YYSYMBOL_FRAGMENT = 106,                 /* FRAGMENT  */
  YYSYMBOL_WARN = 107,                     /* WARN  */
  YYSYMBOL_LESSTHAN = 108,                 /* LESSTHAN  */
  YYSYMBOL_GREATERTHAN = 109,              /* GREATERTHAN  */
  YYSYMBOL_DELETE_KW = 110,                /* DELETE_KW  */
  YYSYMBOL_DEFAULT = 111,                  /* DEFAULT  */
  YYSYMBOL_LESSTHAN_OPERATOR = 112,        /* LESSTHAN_OPERATOR  */
  YYSYMBOL_GREATERTHAN_OPERATOR = 113,     /* GREATERTHAN_OPERATOR  */
  YYSYMBOL_LAND_OPERATOR = 114,            /* LAND_OPERATOR  */
  YYSYMBOL_AND_OPERATOR = 115,             /* AND_OPERATOR  */
  YYSYMBOL_STAR_OPERATOR = 116,            /* STAR_OPERATOR  */
  YYSYMBOL_LAMBDA = 117,                   /* LAMBDA  */
  YYSYMBOL_CALL_LPAREN = 118,              /* CALL_LPAREN  */
  YYSYMBOL_VALUE_LPAREN = 119,             /* VALUE_LPAREN  */
  YYSYMBOL_NAME_LPAREN = 120,              /* NAME_LPAREN  */
  YYSYMBOL_TYPE_EQUAL = 121,               /* TYPE_EQUAL  */
  YYSYMBOL_TEMPLATE_INSTANCE = 122,        /* TEMPLATE_INSTANCE  */
  YYSYMBOL_INCREMENT = 123,                /* INCREMENT  */
  YYSYMBOL_ASSIGNMENT = 124,               /* ASSIGNMENT  */
  YYSYMBOL_NAMED_CAST = 125,               /* NAMED_CAST  */
  YYSYMBOL_VALUE_IN_BRACES = 126,          /* VALUE_IN_BRACES  */
  YYSYMBOL_LESSTHANOREQUALTO = 127,        /* LESSTHANOREQUALTO  */
  YYSYMBOL_GREATERTHANOREQUALTO = 128,     /* GREATERTHANOREQUALTO  */
  YYSYMBOL_EQUALTO = 129,                  /* EQUALTO  */
  YYSYMBOL_NOTEQUALTO = 130,               /* NOTEQUALTO  */
  YYSYMBOL_LESSEQUALGREATER = 131,         /* LESSEQUALGREATER  */
  YYSYMBOL_ARROW = 132,                    /* ARROW  */
  YYSYMBOL_ARROWSTAR = 133,                /* ARROWSTAR  */
  YYSYMBOL_QUESTIONMARK = 134,             /* QUESTIONMARK  */
  YYSYMBOL_TYPES = 135,                    /* TYPES  */
  YYSYMBOL_PARMS = 136,                    /* PARMS  */
  YYSYMBOL_NONID = 137,                    /* NONID  */
  YYSYMBOL_DSTAR = 138,                    /* DSTAR  */
  YYSYMBOL_DCNOT = 139,                    /* DCNOT  */
  YYSYMBOL_TEMPLATE = 140,                 /* TEMPLATE  */
  YYSYMBOL_OPERATOR = 141,                 /* OPERATOR  */
  YYSYMBOL_CONVERSIONOPERATOR = 142,       /* CONVERSIONOPERATOR  */
  YYSYMBOL_PARSETYPE = 143,                /* PARSETYPE  */
  YYSYMBOL_PARSEPARM = 144,                /* PARSEPARM  */
  YYSYMBOL_PARSEPARMS = 145,               /* PARSEPARMS  */
  YYSYMBOL_DOXYGENSTRING = 146,            /* DOXYGENSTRING  */
  YYSYMBOL_DOXYGENPOSTSTRING = 147,        /* DOXYGENPOSTSTRING  */
  YYSYMBOL_LOR = 148,                      /* LOR  */
  YYSYMBOL_LAND = 149,                     /* LAND  */
  YYSYMBOL_OR = 150,                       /* OR  */
  YYSYMBOL_XOR = 151,                      /* XOR  */
  YYSYMBOL_AND = 152,                      /* AND  */
  YYSYMBOL_LSHIFT = 153,                   /* LSHIFT  */
  YYSYMBOL_RSHIFT = 154,                   /* RSHIFT  */
  YYSYMBOL_PLUS = 155,                     /* PLUS  */
  YYSYMBOL_MINUS = 156,                    /* MINUS  */
  YYSYMBOL_STAR = 157,                     /* STAR  */
  YYSYMBOL_SLASH = 158,                    /* SLASH  */
  YYSYMBOL_MODULO = 159,                   /* MODULO  */
  YYSYMBOL_UMINUS = 160,                   /* UMINUS  */
  YYSYMBOL_NOT = 161,                      /* NOT  */
  YYSYMBOL_LNOT = 162,                     /* LNOT  */
  YYSYMBOL_CAST = 163,                     /* CAST  */
  YYSYMBOL_DCOLON = 164,                   /* DCOLON  */
  YYSYMBOL_YYACCEPT = 165,                 /* $accept  */
  YYSYMBOL_program = 166,                  /* program  */
  YYSYMBOL_interface = 167,                /* interface  */
  YYSYMBOL_declaration = 168,              /* declaration  */
  YYSYMBOL_swig_directive = 169,           /* swig_directive  */
  YYSYMBOL_extend_directive = 170,         /* extend_directive  */
  YYSYMBOL_171_1 = 171,                    /* $@1  */
  YYSYMBOL_apply_directive = 172,          /* apply_directive  */
  YYSYMBOL_clear_directive = 173,          /* clear_directive  */
  YYSYMBOL_constant_directive = 174,       /* constant_directive  */
  YYSYMBOL_echo_directive = 175,           /* echo_directive  */
  YYSYMBOL_stringtype = 176,               /* stringtype  */
  YYSYMBOL_fname = 177,                    /* fname  */
  YYSYMBOL_fragment_directive = 178,       /* fragment_directive  */
  YYSYMBOL_include_directive = 179,        /* include_directive  */
  YYSYMBOL_180_2 = 180,                    /* @2  */
  YYSYMBOL_includetype = 181,              /* includetype  */
  YYSYMBOL_inline_directive = 182,         /* inline_directive  */
  YYSYMBOL_insert_directive = 183,         /* insert_directive  */
  YYSYMBOL_module_directive = 184,         /* module_directive  */
  YYSYMBOL_native_directive = 185,         /* native_directive  */
  YYSYMBOL_pragma_directive = 186,         /* pragma_directive  */
  YYSYMBOL_pragma_arg = 187,               /* pragma_arg  */
  YYSYMBOL_pragma_lang = 188,              /* pragma_lang  */
  YYSYMBOL_rename_directive = 189,         /* rename_directive  */
  YYSYMBOL_rename_namewarn = 190,          /* rename_namewarn  */
  YYSYMBOL_feature_directive = 191,        /* feature_directive  */
  YYSYMBOL_stringbracesemi = 192,          /* stringbracesemi  */
  YYSYMBOL_featattr = 193,                 /* featattr  */
  YYSYMBOL_varargs_directive = 194,        /* varargs_directive  */
  YYSYMBOL_varargs_parms = 195,            /* varargs_parms  */
  YYSYMBOL_typemap_directive = 196,        /* typemap_directive  */
  YYSYMBOL_typemap_type = 197,             /* typemap_type  */
  YYSYMBOL_tm_list = 198,                  /* tm_list  */
  YYSYMBOL_tm_list_builder = 199,          /* tm_list_builder  */
  YYSYMBOL_typemap_parm = 200,             /* typemap_parm  */
  YYSYMBOL_types_directive = 201,          /* types_directive  */
  YYSYMBOL_template_directive = 202,       /* template_directive  */
  YYSYMBOL_warn_directive = 203,           /* warn_directive  */
  YYSYMBOL_c_declaration = 204,            /* c_declaration  */
  YYSYMBOL_205_3 = 205,                    /* $@3  */
  YYSYMBOL_206_4 = 206,                    /* $@4  */
  YYSYMBOL_aliased_type = 207,             /* aliased_type  */
  YYSYMBOL_c_decl = 208,                   /* c_decl  */
  YYSYMBOL_auto_type = 209,                /* auto_type  */
  YYSYMBOL_c_decl_tail = 210,              /* c_decl_tail  */
  YYSYMBOL_211_5 = 211,                    /* $@5  */
  YYSYMBOL_212_6 = 212,                    /* $@6  */
  YYSYMBOL_c_decl_after_braces = 213,      /* c_decl_after_braces  */
  YYSYMBOL_214_7 = 214,                    /* @7  */
  YYSYMBOL_215_8 = 215,                    /* $@8  */
  YYSYMBOL_value_in_brackets = 216,        /* value_in_brackets  */
  YYSYMBOL_initializer = 217,              /* initializer  */
  YYSYMBOL_218_9 = 218,                    /* @9  */
  YYSYMBOL_219_10 = 219,                   /* @10  */
  YYSYMBOL_cpp_trailing_rettype = 220,     /* cpp_trailing_rettype  */
  YYSYMBOL_cpp_trailing_declarator = 221,  /* cpp_trailing_declarator  */
  YYSYMBOL_cpp_lambda_decl = 222,          /* cpp_lambda_decl  */
  YYSYMBOL_lambda_constexpr = 223,         /* lambda_constexpr  */
  YYSYMBOL_lambda_introducer = 224,        /* lambda_introducer  */
  YYSYMBOL_lambda_template = 225,          /* lambda_template  */
  YYSYMBOL_lambda_body = 226,              /* lambda_body  */
  YYSYMBOL_lambda_tail = 227,              /* lambda_tail  */
  YYSYMBOL_228_11 = 228,                   /* $@11  */
  YYSYMBOL_c_enum_key = 229,               /* c_enum_key  */
  YYSYMBOL_c_enum_inherit = 230,           /* c_enum_inherit  */
  YYSYMBOL_c_enum_forward_decl = 231,      /* c_enum_forward_decl  */
  YYSYMBOL_enum_closed = 232,              /* enum_closed  */
  YYSYMBOL_enum_opened = 233,              /* enum_opened  */
  YYSYMBOL_c_enum_decl = 234,              /* c_enum_decl  */
  YYSYMBOL_c_constructor_decl = 235,       /* c_constructor_decl  */
  YYSYMBOL_deduction_guide = 236,          /* deduction_guide  */
  YYSYMBOL_cpp_declaration = 237,          /* cpp_declaration  */
  YYSYMBOL_cpp_class_decl = 238,           /* cpp_class_decl  */
  YYSYMBOL_239_12 = 239,                   /* @12  */
  YYSYMBOL_240_13 = 240,                   /* $@13  */
  YYSYMBOL_241_14 = 241,                   /* @14  */
  YYSYMBOL_242_15 = 242,                   /* $@15  */
  YYSYMBOL_storage_after_definition = 243, /* storage_after_definition  */
  YYSYMBOL_cpp_opt_declarators = 244,      /* cpp_opt_declarators  */
  YYSYMBOL_cpp_forward_class_decl = 245,   /* cpp_forward_class_decl  */
  YYSYMBOL_cpp_template_decl = 246,        /* cpp_template_decl  */
  YYSYMBOL_247_16 = 247,                   /* $@16  */
  YYSYMBOL_cpp_template_possible = 248,    /* cpp_template_possible  */
  YYSYMBOL_cpp_concept_decl = 249,         /* cpp_concept_decl  */
  YYSYMBOL_250_17 = 250,                   /* @17  */
  YYSYMBOL_template_parms = 251,           /* template_parms  */
  YYSYMBOL_template_parms_builder = 252,   /* template_parms_builder  */
  YYSYMBOL_templateparameter = 253,        /* templateparameter  */
  YYSYMBOL_using_declarator = 254,         /* using_declarator  */
  YYSYMBOL_using_declarators = 255,        /* using_declarators  */
  YYSYMBOL_cpp_using_decl = 256,           /* cpp_using_decl  */
  YYSYMBOL_using_conversion = 257,         /* using_conversion  */
  YYSYMBOL_using_scope = 258,              /* using_scope  */
  YYSYMBOL_cpp_namespace_decl = 259,       /* cpp_namespace_decl  */
  YYSYMBOL_260_18 = 260,                   /* @18  */
  YYSYMBOL_261_19 = 261,                   /* @19  */
  YYSYMBOL_cpp_members = 262,              /* cpp_members  */
  YYSYMBOL_cpp_members_builder = 263,      /* cpp_members_builder  */
  YYSYMBOL_cpp_member_no_dox = 264,        /* cpp_member_no_dox  */
  YYSYMBOL_cpp_member = 265,               /* cpp_member  */
  YYSYMBOL_266_20 = 266,                   /* $@20  */
  YYSYMBOL_cpp_constructor_decl = 267,     /* cpp_constructor_decl  */
  YYSYMBOL_cpp_destructor_decl = 268,      /* cpp_destructor_decl  */
  YYSYMBOL_cpp_conversion_operator = 269,  /* cpp_conversion_operator  */
  YYSYMBOL_cpp_catch_decl = 270,           /* cpp_catch_decl  */
  YYSYMBOL_cpp_static_assert = 271,        /* cpp_static_assert  */
  YYSYMBOL_cpp_protection_decl = 272,      /* cpp_protection_decl  */
  YYSYMBOL_cpp_swig_directive = 273,       /* cpp_swig_directive  */
  YYSYMBOL_cpp_vend = 274,                 /* cpp_vend  */
  YYSYMBOL_anonymous_bitfield = 275,       /* anonymous_bitfield  */
  YYSYMBOL_anon_bitfield_type = 276,       /* anon_bitfield_type  */
  YYSYMBOL_storage_class = 277,            /* storage_class  */
  YYSYMBOL_storage_class_list = 278,       /* storage_class_list  */
  YYSYMBOL_storage_class_raw = 279,        /* storage_class_raw  */
  YYSYMBOL_parms = 280,                    /* parms  */
  YYSYMBOL_rawparms = 281,                 /* rawparms  */
  YYSYMBOL_parm_no_dox = 282,              /* parm_no_dox  */
  YYSYMBOL_auto_parameter_type = 283,      /* auto_parameter_type  */
  YYSYMBOL_parm = 284,                     /* parm  */
  YYSYMBOL_valparms = 285,                 /* valparms  */
  YYSYMBOL_valparms_builder = 286,         /* valparms_builder  */
  YYSYMBOL_valparm = 287,                  /* valparm  */
  YYSYMBOL_def_args = 288,                 /* def_args  */
  YYSYMBOL_qualified_parameters = 289,     /* qualified_parameters  */
  YYSYMBOL_parameter_declarator = 290,     /* parameter_declarator  */
  YYSYMBOL_plain_declarator = 291,         /* plain_declarator  */
  YYSYMBOL_declarator = 292,               /* declarator  */
  YYSYMBOL_notso_direct_declarator = 293,  /* notso_direct_declarator  */
  YYSYMBOL_direct_declarator = 294,        /* direct_declarator  */
  YYSYMBOL_abstract_declarator = 295,      /* abstract_declarator  */
  YYSYMBOL_array_length = 296,             /* array_length  */
  YYSYMBOL_direct_abstract_declarator = 297, /* direct_abstract_declarator  */
  YYSYMBOL_pointer = 298,                  /* pointer  */
  YYSYMBOL_further_member_pointer = 299,   /* further_member_pointer  */
  YYSYMBOL_member_pointer_tail = 300,      /* member_pointer_tail  */
  YYSYMBOL_unnamed_declarator = 301,       /* unnamed_declarator  */
  YYSYMBOL_qualifiers_of_a_type = 302,     /* qualifiers_of_a_type  */
  YYSYMBOL_noexcept_of_a_type = 303,       /* noexcept_of_a_type  */
  YYSYMBOL_cv_ref_qualifier = 304,         /* cv_ref_qualifier  */
  YYSYMBOL_ref_qualifier = 305,            /* ref_qualifier  */
  YYSYMBOL_type_qualifier = 306,           /* type_qualifier  */
  YYSYMBOL_type_qualifier_raw = 307,       /* type_qualifier_raw  */
  YYSYMBOL_type = 308,                     /* type  */
  YYSYMBOL_rawtype = 309,                  /* rawtype  */
  YYSYMBOL_type_right = 310,               /* type_right  */
  YYSYMBOL_decltype = 311,                 /* decltype  */
  YYSYMBOL_decltype_alone = 312,           /* decltype_alone  */
  YYSYMBOL_313_21 = 313,                   /* @21  */
  YYSYMBOL_314_22 = 314,                   /* @22  */
  YYSYMBOL_decltypeexpr = 315,             /* decltypeexpr  */
  YYSYMBOL_primitive_type = 316,           /* primitive_type  */
  YYSYMBOL_primitive_type_list = 317,      /* primitive_type_list  */
  YYSYMBOL_type_specifier = 318,           /* type_specifier  */
  YYSYMBOL_definetype = 319,               /* definetype  */
  YYSYMBOL_default_delete = 320,           /* default_delete  */
  YYSYMBOL_deleted_definition = 321,       /* deleted_definition  */
  YYSYMBOL_explicit_default = 322,         /* explicit_default  */
  YYSYMBOL_ename = 323,                    /* ename  */
  YYSYMBOL_constant_directives = 324,      /* constant_directives  */
  YYSYMBOL_optional_ignored_defines = 325, /* optional_ignored_defines  */
  YYSYMBOL_optional_enum_value_defines = 326, /* optional_enum_value_defines  */
  YYSYMBOL_enumlist = 327,                 /* enumlist  */
  YYSYMBOL_enumlist_item = 328,            /* enumlist_item  */
  YYSYMBOL_edecl_with_dox = 329,           /* edecl_with_dox  */
  YYSYMBOL_edecl = 330,                    /* edecl  */
  YYSYMBOL_etype = 331,                    /* etype  */
  YYSYMBOL_expr = 332,                     /* expr  */
  YYSYMBOL_opens_a_call = 333,             /* opens_a_call  */
  YYSYMBOL_exprmem = 334,                  /* exprmem  */
  YYSYMBOL_constraint = 335,               /* constraint  */
  YYSYMBOL_constraint_or = 336,            /* constraint_or  */
  YYSYMBOL_constraint_and = 337,           /* constraint_and  */
  YYSYMBOL_constraint_primary = 338,       /* constraint_primary  */
  YYSYMBOL_339_23 = 339,                   /* @23  */
  YYSYMBOL_requires_expression = 340,      /* requires_expression  */
  YYSYMBOL_requirement_parameter_list_opt = 341, /* requirement_parameter_list_opt  */
  YYSYMBOL_requirement_body = 342,         /* requirement_body  */
  YYSYMBOL_member_of_brackets = 343,       /* member_of_brackets  */
  YYSYMBOL_user_literal = 344,             /* user_literal  */
  YYSYMBOL_exprsimple = 345,               /* exprsimple  */
  YYSYMBOL_valexpr = 346,                  /* valexpr  */
  YYSYMBOL_exprnum = 347,                  /* exprnum  */
  YYSYMBOL_exprcomma = 348,                /* exprcomma  */
  YYSYMBOL_exprcompound = 349,             /* exprcompound  */
  YYSYMBOL_fold_operator = 350,            /* fold_operator  */
  YYSYMBOL_variadic_opt = 351,             /* variadic_opt  */
  YYSYMBOL_inherit = 352,                  /* inherit  */
  YYSYMBOL_raw_inherit = 353,              /* raw_inherit  */
  YYSYMBOL_354_24 = 354,                   /* $@24  */
  YYSYMBOL_base_list = 355,                /* base_list  */
  YYSYMBOL_base_specifier = 356,           /* base_specifier  */
  YYSYMBOL_357_25 = 357,                   /* @25  */
  YYSYMBOL_358_26 = 358,                   /* @26  */
  YYSYMBOL_base_name = 359,                /* base_name  */
  YYSYMBOL_access_specifier = 360,         /* access_specifier  */
  YYSYMBOL_templcpptype = 361,             /* templcpptype  */
  YYSYMBOL_cpptype = 362,                  /* cpptype  */
  YYSYMBOL_classkey = 363,                 /* classkey  */
  YYSYMBOL_classkeyopt = 364,              /* classkeyopt  */
  YYSYMBOL_opt_virtual = 365,              /* opt_virtual  */
  YYSYMBOL_virt_specifier_seq = 366,       /* virt_specifier_seq  */
  YYSYMBOL_virt_specifier_seq_opt = 367,   /* virt_specifier_seq_opt  */
  YYSYMBOL_after_the_trailing_type = 368,  /* after_the_trailing_type  */
  YYSYMBOL_requires_clause_opt = 369,      /* requires_clause_opt  */
  YYSYMBOL_class_virt_specifier_opt = 370, /* class_virt_specifier_opt  */
  YYSYMBOL_exception_specification = 371,  /* exception_specification  */
  YYSYMBOL_qualifiers_exception_specification = 372, /* qualifiers_exception_specification  */
  YYSYMBOL_cpp_const = 373,                /* cpp_const  */
  YYSYMBOL_ctor_end = 374,                 /* ctor_end  */
  YYSYMBOL_ctor_initializer = 375,         /* ctor_initializer  */
  YYSYMBOL_mem_initializer_list = 376,     /* mem_initializer_list  */
  YYSYMBOL_mem_initializer = 377,          /* mem_initializer  */
  YYSYMBOL_less_valparms_greater = 378,    /* less_valparms_greater  */
  YYSYMBOL_identifier = 379,               /* identifier  */
  YYSYMBOL_idstring = 380,                 /* idstring  */
  YYSYMBOL_idstringopt = 381,              /* idstringopt  */
  YYSYMBOL_idcolon = 382,                  /* idcolon  */
  YYSYMBOL_idcolontail = 383,              /* idcolontail  */
  YYSYMBOL_idtemplate = 384,               /* idtemplate  */
  YYSYMBOL_idtemplatetemplate = 385,       /* idtemplatetemplate  */
  YYSYMBOL_idcolonnt = 386,                /* idcolonnt  */
  YYSYMBOL_idcolontailnt = 387,            /* idcolontailnt  */
  YYSYMBOL_string = 388,                   /* string  */
  YYSYMBOL_wstring = 389,                  /* wstring  */
  YYSYMBOL_stringbrace = 390,              /* stringbrace  */
  YYSYMBOL_options = 391,                  /* options  */
  YYSYMBOL_kwargs = 392,                   /* kwargs  */
  YYSYMBOL_kwargs_builder = 393,           /* kwargs_builder  */
  YYSYMBOL_stringnum = 394                 /* stringnum  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;


/* Second part of user prologue.  */
#line 4318 "CParse/parser.y"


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
 * parameter or of the result ('auto f (int a) -> decltype (a)'), and a variable of that name elsewhere was taken for it. So may
 * a 'typeof' of C ('int f (int *p, __typeof__ (*p) v)'), which was not worked out until 2026-12-23, as they were kept in C++
 * alone. */
static List *swig4ada_parameters = 0;

void cparse_forget_the_parameters(void) {
  if (swig4ada_parameters && Len(swig4ada_parameters))
    Clear(swig4ada_parameters);
}

static void swig4ada_note_a_parameter(Parm *p) {
  if (!Getattr(p, "name"))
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

/* swig4ada: 'type' less the qualifiers which stand ahead of all but its arrays, or null where it has none there. */
static SwigType *swig4ada_less_outer_qualifiers(SwigType *type, int *is_named) {
  SwigType *plain = NewStringEmpty();
  List *parts = SwigType_split(type);
  int i, is_past = 0, is_changed = 0;
  *is_named = 0;
  for (i = 0; i < Len(parts); i++) {
    String *part = Getitem(parts, i);
    if (!is_past && SwigType_isqualifier(part)) {
      is_changed = 1;
      continue;
    }
    if (!is_past && !SwigType_isarray(part)) {
      is_past = 1;
      *is_named = i == Len(parts) - 1;     /* The base itself, which may be a typedef. */
    }
    if (Len(plain))
      Append(plain, ".");
    Append(plain, part);
  }
  Delete(parts);
  if (!is_changed) {
    Delete(plain);
    return 0;
  }
  return plain;
}

/* swig4ada: what C23's 'typeof_unqual' gives of a type: the type less its outermost qualifiers, and of an array less those of its
 * element, as an array and its element are qualified alike (2026-12-23). Where a typedef has them, it is the type which the
 * typedef names, less them; any other keeps its typedefs. Until then it kept them, as a 'typeof' does. */
static SwigType *swig4ada_unqualified(SwigType *type) {
  int is_named = 0, is_reduced_named = 0;
  SwigType *plain = swig4ada_less_outer_qualifiers(type, &is_named);
  SwigType *written = plain ? plain : type;
  if (is_named) {
    SwigType *reduced = Swig_symbol_typedef_reduce(written, 0);
    SwigType *reduced_plain = swig4ada_less_outer_qualifiers(reduced, &is_reduced_named);
    Delete(reduced);
    if (reduced_plain) {
      Delete(plain);
      return reduced_plain;
    }
  }
  return written;
}

/* swig4ada: the parameter of a list ahead of 'p' which a name is, or null. */
static Parm *swig4ada_earlier_parameter(Parm *first, Parm *p, const String *name) {
  Parm *q;
  for (q = first; q && q != p; q = nextSibling(q)) {
    if (Equal(Getattr(q, "name"), name))
      return q;
  }
  return 0;
}

/* swig4ada: an lvalue of the type of a parameter which names nothing, and has no value ('(*(int *) 0)'), to stand for its name where
 * nothing is evaluated. The caller owns the result. */
static String *swig4ada_lvalue_of(Parm *p) {
  SwigType *t = Copy(Getattr(p, "type"));
  String *written, *result;
  if (SwigType_isreference(t))
    SwigType_del_reference(t);
  else if (SwigType_isrvalue_reference(t))
    SwigType_del_rvalue_reference(t);
  if (SwigType_isarray(t)) {
    SwigType_del_array(t);     /* A parameter which is an array is a pointer to its element. */
    SwigType_add_pointer(t);
  } else if (SwigType_isfunction(t)) {
    SwigType_add_pointer(t);
  }
  SwigType_add_pointer(t);
  written = SwigType_str(t, 0);
  result = NewStringf("(*(%s) 0)", written);
  Delete(written);
  Delete(t);
  return result;
}

/* swig4ada: whether a word is one whose operand is not evaluated. */
static int swig4ada_is_unevaluating(const String *word) {
  static const char *words[] = {"sizeof", "alignof", "_Alignof", "__alignof__", "__alignof", "decltype", "typeof", "__typeof__",
                                "__typeof", "typeof_unqual", "noexcept", 0};
  int i;
  for (i = 0; words[i]; i++) {
    if (Equal(word, words[i]))
      return 1;
  }
  return 0;
}

/* swig4ada: a text with each name of a parameter of a list ahead of 'p' (of no scope, and no member) in the place of an lvalue of
 * its type, or null where it names none; and whether such a name stands where it is evaluated, out of the brackets of a 'sizeof'
 * and its like. The caller owns the result. */
static String *swig4ada_less_the_parameters(const String *text, Parm *first, Parm *p, int *is_evaluated) {
  const char *c = Char(text);
  String *result = NewStringEmpty();
  int named = 0;
  int is_selected = 0;     /* What follows is a member, or within a scope ('.', '->', '::'). */
  int depth = 0;           /* Of the round brackets. */
  int unevaluated = -1;    /* The depth of the brackets of a 'sizeof' and its like which hold what is read, or -1. */
  int is_operand = 0;      /* A 'sizeof' was read, whose operand follows. */
  *is_evaluated = 0;
  while (*c) {
    if (isalpha((unsigned char) *c) || *c == '_') {
      const char *start = c;
      const char *after;
      String *name;
      Parm *q;
      while (isalnum((unsigned char) *c) || *c == '_')
	c++;
      after = c;
      while (isspace((unsigned char) *after))
	after++;
      name = NewStringWithSize(start, (int) (c - start));
      q = is_selected || (after[0] == ':' && after[1] == ':') ? 0 : swig4ada_earlier_parameter(first, p, name);
      if (q) {
	String *lvalue = swig4ada_lvalue_of(q);
	Append(result, lvalue);
	Delete(lvalue);
	named = 1;
	if (unevaluated < 0 && !is_operand)
	  *is_evaluated = 1;
      } else {
	Append(result, name);
      }
      is_operand = swig4ada_is_unevaluating(name) ? 1 : *after == '(' || *after == '.' || *after == '-' ? is_operand : 0;
      Delete(name);
      is_selected = 0;
    } else if (isdigit((unsigned char) *c)) {     /* A number, whose letters are no names ('0x1F', '10UL'). */
      while (isalnum((unsigned char) *c) || *c == '_' || *c == '.' || *c == '\'')
	Putc(*c++, result);
      is_selected = 0;
      is_operand = 0;
    } else if (*c == '"' || *c == '\'') {
      char quote = *c;
      Putc(*c++, result);
      while (*c && *c != quote) {
	if (*c == '\\' && c[1])
	  Putc(*c++, result);
	Putc(*c++, result);
      }
      if (*c)
	Putc(*c++, result);
      is_selected = 0;
      is_operand = 0;
    } else if ((c[0] == '-' && c[1] == '>') || (c[0] == ':' && c[1] == ':')) {
      Putc(*c++, result);
      Putc(*c++, result);
      is_selected = 1;
    } else {
      if (*c == '(') {
	depth++;
	if (is_operand && unevaluated < 0)
	  unevaluated = depth;
	is_operand = 0;
      } else if (*c == ')') {
	if (depth == unevaluated)
	  unevaluated = -1;
	depth--;
      }
      if (*c == '.')
	is_selected = 1;
      else if (!isspace((unsigned char) *c))
	is_selected = 0;
      if (!isspace((unsigned char) *c) && *c != '(' && *c != '*' && *c != '&' && *c != '.' && *c != '-' && *c != '>')
	is_operand = 0;
      Putc(*c++, result);
    }
  }
  if (!named) {
    Delete(result);
    return 0;
  }
  return result;
}

/* swig4ada: the lengths of the types of the parameters of a list which name a parameter ahead (2026-12-23). The wrapper declares
 * an object of the type, where no parameter is a name: 'int (*rows) [n]' was written 'int (*arg2)[n]', and the wrapper did not
 * compile, with nothing said. In C, a length which a parameter is evaluated in is that of an array of variable length, which no
 * type of the wrapper can be, and the parameter is a 'void *', which C gives the function as the pointer which it takes. Any
 * other has each name of a parameter in the place of what it is where nothing is evaluated, an lvalue of its type ('sizeof (n)'
 * is 'sizeof ((*(int *) 0))'), in C++ too, whose compiler refuses a parameter which is evaluated there. The first length of an
 * array which is the parameter itself is none of its type, which is a pointer to its element. A list is settled for each of its
 * tails too ('parm COMMA parms'), and again changes nothing. A length which the prototype does not state ('int (*rows) [*]', of
 * C99, the rule 'array_length'; 2026-12-24) is one of variable length too, of any parameter, the first among them. A length of
 * variable length is written '*' (2026-12-24), as the list may be that of the type of a pointer to a function, which the wrapper
 * declares (C takes '[*]' wherever a prototype stands, and no other length, as what it names is not in scope there); until then
 * the parameter was made a 'void *' there too, and the pointer which the wrapper declared was not of the type of the parameter that
 * it was passed as (GCC 14 refuses it). The parameter is flagged ('swig4ada:variable_length'), and is made a 'void *' where the
 * list is that of a function which is declared, whose parameters the wrapper declares as objects of its own
 * ('swig4ada_address_the_variable_lengths'). */
static void swig4ada_settle_the_lengths(Parm *first) {
  Parm *p;
  for (p = first; p; p = nextSibling(p)) {
    SwigType *type = Getattr(p, "type");
    List *parts;
    String *settled;
    int i, is_changed = 0, is_variable = 0, is_evaluated = 0;
    if (!type || !Strstr(type, "a("))
      continue;
    parts = SwigType_split(type);
    settled = NewStringEmpty();
    for (i = 0; i < Len(parts); i++) {
      String *part = Getitem(parts, i);
      String *length = i > 0 && SwigType_isarray(part) ? SwigType_array_getdim(part, 0) : 0;
      const int is_unstated = length && Equal(length, "*");
      String *less = length && !is_unstated ? swig4ada_less_the_parameters(length, first, p, &is_evaluated) : 0;
      if (is_unstated && !cparse_cplusplus) {
	Append(settled, part);
	is_variable = 1;
      } else if (less) {
	if (is_evaluated && !cparse_cplusplus) {
	  Append(settled, "a(*)");
	  is_variable = 1;
	} else {
	  Printf(settled, "a(%s)", less);
	}
	Delete(less);
	is_changed = 1;
      } else {
	Append(settled, part);
      }
      if (i + 1 < Len(parts))
	Append(settled, ".");
      Delete(length);
    }
    if (is_changed)
      Setattr(p, "type", settled);
    if (is_variable)
      Setattr(p, "swig4ada:variable_length", "1");
    Delete(settled);
    Delete(parts);
  }
}

/* swig4ada: the parameters of a function which is declared, each of which is of a type of variable length a 'void *' (see
 * 'swig4ada_settle_the_lengths'), which C gives the function as the pointer which it takes, and an address to Ada. A declaration of
 * anything else (a variable which is a pointer to a function, whose declarator keeps the parameters of its type) is left as it is. */
static ParmList *swig4ada_address_the_variable_lengths(SwigType *decl, ParmList *parms) {
  Parm *p;
  if (!decl || !SwigType_isfunction(decl))
    return parms;
  for (p = parms; p; p = nextSibling(p)) {
    if (GetFlag(p, "swig4ada:variable_length")) {
      String *pointer = NewString("p.void");
      Setattr(p, "type", pointer);
      Delete(pointer);
    }
  }
  return parms;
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
  if (swig4ada_values_of_the_instance && Getattr(swig4ada_value_types_of_the_instance, name)) {
    /* swig4ada: a parameter which is a value is one of the type which it is declared with, less its qualifiers, and not an object,
       but where that is a reference. */
    SwigType *type = Copy(Getattr(swig4ada_value_types_of_the_instance, name));
    SwigType *declared = Copy(type);
    int is_object = 0;
    Delete(name);
    if (SwigType_isreference(type)) {
      SwigType_del_reference(type);
      is_object = 1;
    } else if (SwigType_isqualifier(type)) {
      Delete(SwigType_pop(type));
      Delete(declared);
      declared = Copy(type);
    }
    swig4ada_set_operand(o, declared, type, is_object);
    return c;
  }
  if (swig4ada_arguments_of_the_instance) {
    /* swig4ada: 'T::value' and 'T (3)' in an instance, where 'T' stands for a class ('swig4ada_work_out_decltypes'). */
    char *colons = strstr(Char(name), "::");
    String *first = colons ? NewStringWithSize(Char(name), (int)(colons - Char(name))) : Copy(name);
    SwigType *argument = swig4ada_argument_for(first);
    if (argument && SwigType_issimple(argument) && !SwigType_argument_is_an_expression(argument)) {
      String *named = NewStringf("%s%s", argument, colons ? colons : "");
      Delete(name);
      name = named;
    }
    Delete(first);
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

static const char *swig4ada_read_a_word(const char *c, String *word) {
  Clear(word);
  while (isalnum((unsigned char) *c) || *c == '_')
    Putc(*c++, word);
  return c;
}

static SwigType *swig4ada_type_of_a_text(const char *c, const char **end);

/* swig4ada: a name of scopes with the arguments of its templates ('ns::Box<int, 3>::item', as the type 'ns::Box<(int,3)>::item'),
   or what a parameter of the template stands for. Null where it is of another form. */
static SwigType *swig4ada_read_a_scoped_name(const char **at) {
  const char *c = *at;
  String *name = NewStringEmpty();
  String *word = NewStringEmpty();
  int is_first = 1;
  if (c[0] == ':' && c[1] == ':') {
    Append(name, "::");
    c = swig4ada_past_blanks(c + 2);
    is_first = 0;
  }
  for (;;) {
    SwigType *argument;
    c = swig4ada_read_a_word(c, word);
    if (!Len(word))
      break;
    argument = is_first ? swig4ada_argument_for(word) : 0;
    if (argument) {
      const char *after = swig4ada_past_blanks(c);
      if (!(after[0] == ':' && after[1] == ':')) {
	Delete(word);
	Delete(name);
	*at = c;
	return Copy(argument);
      }
      if (!SwigType_issimple(argument))
	break;
      Append(name, argument);
    } else {
      Append(name, word);
    }
    is_first = 0;
    c = swig4ada_past_blanks(c);
    if (*c == '<') {
      Append(name, "<(");
      c++;
      for (;;) {
	const char *e;
	SwigType *type;
	if (swig4ada_values_of_the_instance) {
	  /* A parameter which is a value, which is its value here. */
	  String *alone = NewStringEmpty();
	  const char *after = swig4ada_past_blanks(swig4ada_read_a_word(swig4ada_past_blanks(c), alone));
	  String *value = Len(alone) && (*after == ',' || *after == '>') ? Getattr(swig4ada_values_of_the_instance, alone) : 0;
	  Delete(alone);
	  if (value) {
	    Append(name, value);
	    c = after + 1;
	    if (*after == '>')
	      break;
	    Append(name, ",");
	    continue;
	  }
	}
	type = swig4ada_type_of_a_text(c, &e);
	if (type && (*e == ',' || *e == '>')) {
	  Append(name, type);
	} else {
	  int depth = 0;
	  const char *from = swig4ada_past_blanks(c);
	  for (e = from; *e && (depth || (*e != ',' && *e != '>')); e++) {
	    if (*e == '(')
	      depth++;
	    else if (*e == ')')
	      depth--;
	    else if (*e == '<' || *e == '"' || *e == '\'' || (depth < 0))
	      break;
	  }
	  if (!(*e == ',' || *e == '>') || e == from) {
	    Delete(type);
	    Delete(word);
	    Delete(name);
	    return 0;
	  }
	  while (e > from && isspace((unsigned char) e[-1]))
	    e--;
	  Write(name, from, (int)(e - from));
	  e = swig4ada_past_blanks(e);
	}
	Delete(type);
	c = e + 1;
	if (*e == '>')
	  break;
	Append(name, ",");
      }
      Append(name, ")>");
      c = swig4ada_past_blanks(c);
    }
    if (c[0] == ':' && c[1] == ':' && (isalpha((unsigned char) *swig4ada_past_blanks(c + 2)) || *swig4ada_past_blanks(c + 2) == '_')) {
      Append(name, "::");
      c = swig4ada_past_blanks(c + 2);
      continue;
    }
    Delete(word);
    *at = c;
    return name;
  }
  Delete(word);
  Delete(name);
  return 0;
}

/* swig4ada: the type which the text of a type-id names, as the parser makes one ('const T &' is 'r.q(const).T'), with what a parameter
   of the template stands for in its place, where 'swig4ada_arguments_of_the_instance' says it; or null, where the text is of another
   form than qualifiers, a type of the language or a name of scopes with the arguments of its templates, and '*', '&' and '&&' after
   it. 'end' is where it ends: at the '>' or ',' of a list which it stands in, or at the end of the text. The parser cannot be asked
   ('Swig_cparse_type'), as it is not re-entrant. */
static SwigType *swig4ada_type_of_a_text(const char *c, const char **end) {
  static const char *const words[] = {"void", "bool", "char", "wchar_t", "char8_t", "char16_t", "char32_t", "short", "int", "long", "float",
				       "double", "signed", "unsigned", "__int128", 0};
  String *word = NewStringEmpty();
  SwigType *type = 0;
  const char *base = 0;
  int is_const = 0, is_volatile = 0, is_signed = 0, is_unsigned = 0, is_short = 0, longs = 0, has_words = 0;
  for (;;) {
    const char *after;
    int i;
    c = swig4ada_past_blanks(c);
    if (!(isalpha((unsigned char) *c) || *c == '_' || (*c == ':' && c[1] == ':')))
      break;
    after = *c == ':' ? c : swig4ada_read_a_word(c, word);
    if (*c != ':' && Equal(word, "const")) {
      is_const = 1;
    } else if (*c != ':' && Equal(word, "volatile")) {
      is_volatile = 1;
    } else if (*c != ':' && !type && !has_words && (Equal(word, "typename") || Equal(word, "struct") || Equal(word, "class") || Equal(word, "union") || Equal(word, "enum"))) {
    } else {
      for (i = 0; *c != ':' && words[i]; i++)
	if (Equal(word, words[i]))
	  break;
      if (*c != ':' && words[i]) {
	if (type)
	  goto refused;
	has_words = 1;
	if (Equal(word, "signed"))
	  is_signed = 1;
	else if (Equal(word, "unsigned"))
	  is_unsigned = 1;
	else if (Equal(word, "short"))
	  is_short = 1;
	else if (Equal(word, "long"))
	  longs++;
	else if (Equal(word, "int"))
	  ;
	else if (base)
	  goto refused;
	else
	  base = words[i];
      } else {
	if (type || has_words)
	  goto refused;
	after = c;
	type = swig4ada_read_a_scoped_name(&after);
	if (!type)
	  goto refused;
      }
    }
    c = after;
  }
  if (has_words) {
    if (!base || Strcmp(base, "char") == 0) {
      if (base && (is_short || longs))
	goto refused;
      type = NewString(base ? (is_signed ? "signed char" : is_unsigned ? "unsigned char" : "char")
		       : is_short ? (is_unsigned ? "unsigned short" : "short")
		       : longs == 1 ? (is_unsigned ? "unsigned long" : "long")
		       : longs == 2 ? (is_unsigned ? "unsigned long long" : "long long")
		       : is_unsigned ? "unsigned int" : "int");
    } else if (Strcmp(base, "double") == 0 && longs <= 1 && !is_short && !is_signed && !is_unsigned) {
      type = NewString(longs ? "long double" : "double");
    } else if (Strcmp(base, "__int128") == 0 && !is_short && !longs) {
      type = NewString(is_unsigned ? "unsigned __int128" : "__int128");
    } else if (!is_short && !longs && !is_signed && !is_unsigned) {
      type = NewString(base);
    } else {
      goto refused;
    }
  }
  if (!type)
    goto refused;
  if (is_volatile)
    SwigType_add_qualifier(type, "volatile");
  if (is_const)
    SwigType_add_qualifier(type, "const");
  for (;;) {
    c = swig4ada_past_blanks(c);
    if (*c == '*') {
      SwigType_add_pointer(type);
      c++;
    } else if (*c == '&' && c[1] == '&') {
      SwigType_add_rvalue_reference(type);
      c = swig4ada_past_blanks(c + 2);
      break;
    } else if (*c == '&') {
      SwigType_add_reference(type);
      c = swig4ada_past_blanks(c + 1);
      break;
    } else if (isalpha((unsigned char) *c)) {
      const char *after = swig4ada_read_a_word(c, word);
      if (Equal(word, "const"))
	SwigType_add_qualifier(type, "const");
      else if (Equal(word, "volatile"))
	SwigType_add_qualifier(type, "volatile");
      else
	goto refused;
      c = after;
    } else {
      break;
    }
  }
  if (*c && *c != ',' && *c != '>')
    goto refused;
  Delete(word);
  *end = c;
  return type;
refused:
  Delete(word);
  Delete(type);
  *end = c;
  return 0;
}

/* swig4ada: where the type of 'std::declval <T> ()' begins, with the mark of the outermost scope or without it, or null. */
static const char *swig4ada_after_declval(const char *c) {
  if (c[0] == ':' && c[1] == ':')
    c = swig4ada_past_blanks(c + 2);
  if (strncmp(c, "std", 3) != 0)
    return 0;
  c = swig4ada_past_blanks(c + 3);
  if (strncmp(c, "::", 2) != 0)
    return 0;
  c = swig4ada_past_blanks(c + 2);
  if (strncmp(c, "declval", 7) != 0 || isalnum((unsigned char) c[7]) || c[7] == '_')
    return 0;
  c = swig4ada_past_blanks(c + 7);
  return *c == '<' ? c + 1 : 0;
}

/* swig4ada: 'std::declval <T> ()', which is an object of the type which it is given: an lvalue where that is an lvalue reference, and
   else one which is about to end, as it returns a 'T &&'. */
static const char *swig4ada_read_a_declval(const char *c, struct swig4ada_operand *o) {
  const char *end;
  SwigType *type = swig4ada_type_of_a_text(c, &end);
  int is_object = 2;
  if (!type)
    return 0;
  end = swig4ada_past_blanks(end);
  if (*end == '>')
    end = swig4ada_past_blanks(end + 1);
  if (*end != '(' || *(end = swig4ada_past_blanks(end + 1)) != ')') {
    Delete(type);
    return 0;
  }
  if (SwigType_isreference(type)) {
    SwigType_del_reference(type);
    is_object = 1;
  } else if (SwigType_isrvalue_reference(type)) {
    SwigType_del_rvalue_reference(type);
  }
  {
    SwigType *plain = SwigType_strip_qualifiers(type);
    int is_void = Equal(plain, "void");
    Delete(plain);
    if (is_void) {
      Delete(type);
      return 0;
    }
  }
  swig4ada_set_operand(o, 0, type, is_object);
  return end + 1;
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
  } else if (cparse_cplusplus && swig4ada_after_declval(c)) {
    c = swig4ada_read_a_declval(swig4ada_after_declval(c), o);     /* swig4ada */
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

/* swig4ada: whether a 'decltype' within a template is left to each instance ('swig4ada_work_out_decltypes'): one which names a
   parameter of the template, of which a class of the name of the parameter would be taken for it, and one whose type names a class of
   such a name ('decltype (make_probe ())' of 'struct Probe', within 'template <class Probe>'), which the core would patch with the
   argument, as the name within the template is the parameter's. */
static int swig4ada_is_left_to_the_instance(const String *in_brackets) {
  SwigType *type;
  String *written;
  int names_one;
  if (!cparse_cplusplus || !(template_parameters || (currentOuterClass && Getattr(currentOuterClass, "template_parameters"))))
    return 0;
  if (swig4ada_names_a_parameter(Char(in_brackets), cparse_is_a_template_parameter))
    return 1;
  type = swig4ada_type_of_decltype(in_brackets);
  if (!type)
    return 0;
  written = SwigType_str(type, 0);
  names_one = swig4ada_names_a_parameter(Char(written), cparse_is_a_template_parameter);
  Delete(written);
  Delete(type);
  return names_one;
}

/* Whether what 'typeof' or '__typeof__' is given in its brackets is the name of a type, and no expression: 'char **', 'struct s *',
 * 'list_t', 'int (*) (int)', 'const char [3]'. It is read from the text, as a name alone does not tell the grammar which of the two
 * it begins. What is not seen to be one is left to be read as an expression ('T (3)', 'T {}', 'T::value'). */
static int swig4ada_is_the_name_of_a_type(const String *in_brackets) {
  static const char *qualifiers[] = {"const", "volatile", "restrict", "__const", "__const__", "__volatile", "__volatile__", "__restrict", "__restrict__", 0};
  static const char *words[] = {"void", "char", "short", "int", "long", "float", "double", "signed", "unsigned", "__signed", "__signed__", "_Bool", "_Complex", 0};
  static const char *keys[] = {"struct", "union", "enum", "class", "typename", 0};
  const char *c = Char(in_brackets) + 1;
  int is_one = 0;         /* Whether what has been read names a type, */
  int is_of_a_key = 0;    /* and whether the name of a tag is to come. */
  int is_declared = 0;    /* Within what follows the name: '*', '&'. */
  while (1) {
    String *word;
    int i, is_qualifier = 0, is_word = 0, is_key = 0;
    c = swig4ada_past_blanks(c);
    if (!(isalpha((unsigned char) *c) || *c == '_' || (*c == ':' && c[1] == ':'))) {
      if (is_of_a_key || !is_one)
	return 0;
      if (*c == '*' || (*c == '&' && cparse_cplusplus)) {
	is_declared = 1;
	c++;
	continue;
      }
      return *c == '[' || (*c == ')' && !c[1]) || (*c == '(' && strchr("*&", *swig4ada_past_blanks(c + 1)) && *swig4ada_past_blanks(c + 1));
    }
    word = NewStringEmpty();
    while (isalnum((unsigned char) *c) || *c == '_' || (*c == ':' && c[1] == ':')) {
      if (*c == ':')
	Putc(*c++, word);
      Putc(*c++, word);
    }
    for (i = 0; qualifiers[i]; i++)
      is_qualifier |= Equal(word, qualifiers[i]);
    for (i = 0; words[i]; i++)
      is_word |= Equal(word, words[i]);
    for (i = 0; keys[i]; i++)
      is_key |= Equal(word, keys[i]);
    if (cparse_cplusplus && (Equal(word, "bool") || Equal(word, "wchar_t")))
      is_word = 1;
    if (is_of_a_key) {
      is_of_a_key = 0;
      is_one = 1;
    } else if (is_qualifier) {
      ;
    } else if (is_declared || (is_one && !is_word)) {
      is_one = -1;
    } else if (is_word) {
      is_one = 1;
    } else if (is_key) {
      is_of_a_key = 1;
    } else {
      /* A name which is a type, and no value or template beside it ('struct stat' and the function 'stat'). */
      is_one = !swig4ada_parameter(word) && swig4ada_kind_of(Char(word)) == SWIG4ADA_TYPE ? 1 : -1;
    }
    Delete(word);
    if (is_one < 0)
      return 0;
  }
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


#line 6141 "CParse/parser.c"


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
#define YYLAST   11678

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  165
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  230
/* YYNRULES -- Number of rules.  */
#define YYNRULES  829
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  1495

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   419


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX) YY_CAST (yysymbol_kind_t, YYX)

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,  5998,  5998,  6010,  6014,  6017,  6020,  6023,  6026,  6031,
    6040,  6052,  6061,  6066,  6067,  6068,  6069,  6070,  6079,  6095,
    6106,  6107,  6108,  6109,  6110,  6111,  6112,  6113,  6114,  6115,
    6116,  6117,  6118,  6119,  6120,  6121,  6122,  6123,  6124,  6131,
    6131,  6214,  6224,  6238,  6268,  6293,  6311,  6315,  6326,  6335,
    6348,  6355,  6359,  6370,  6380,  6395,  6408,  6408,  6477,  6478,
    6485,  6503,  6537,  6542,  6552,  6558,  6576,  6619,  6626,  6653,
    6659,  6666,  6667,  6670,  6671,  6678,  6724,  6770,  6781,  6784,
    6811,  6817,  6825,  6831,  6839,  6840,  6841,  6844,  6850,  6857,
    6893,  6894,  6928,  6947,  6957,  6972,  6994,  6999,  7002,  7013,
    7025,  7030,  7043,  7055,  7346,  7356,  7363,  7364,  7365,  7369,
    7369,  7412,  7418,  7439,  7439,  7461,  7466,  7470,  7480,  7584,
    7634,  7698,  7767,  7815,  7862,  7906,  7917,  7959,  7964,  7974,
    7975,  7976,  7977,  7985,  7989,  7989,  8020,  8025,  8025,  8031,
    8044,  8047,  8050,  8047,  8086,  8087,  8098,  8099,  8106,  8099,
    8112,  8116,  8131,  8134,  8142,  8145,  8149,  8153,  8157,  8161,
    8164,  8179,  8185,  8191,  8199,  8200,  8201,  8204,  8209,  8212,
    8215,  8219,  8220,  8220,  8232,  8235,  8238,  8247,  8250,  8257,
    8277,  8284,  8295,  8326,  8461,  8520,  8530,  8531,  8532,  8533,
    8534,  8535,  8544,  8643,  8544,  8836,  8883,  8836,  9071,  9072,
    9073,  9074,  9077,  9078,  9095,  9115,  9115,  9364,  9370,  9376,
    9377,  9378,  9379,  9382,  9386,  9387,  9388,  9389,  9402,  9402,
    9415,  9418,  9423,  9426,  9437,  9445,  9454,  9463,  9540,  9551,
    9562,  9574,  9584,  9598,  9601,  9609,  9612,  9637,  9674,  9684,
    9690,  9690,  9755,  9755,  9778,  9805,  9808,  9813,  9816,  9821,
    9827,  9831,  9862,  9863,  9880,  9881,  9882,  9883,  9884,  9885,
    9886,  9891,  9892,  9893,  9894,  9895,  9896,  9897,  9902,  9903,
    9904,  9906,  9907,  9911,  9924,  9937,  9937,  9956,  9997, 10044,
   10067, 10092, 10118, 10145, 10172, 10180, 10187, 10194, 10202, 10210,
   10213, 10215, 10216, 10217, 10218, 10219, 10220, 10221, 10222, 10225,
   10229, 10234, 10241, 10251, 10252, 10253, 10255, 10261, 10305, 10308,
   10309, 10317, 10318, 10328, 10329, 10330, 10331, 10332, 10333, 10334,
   10335, 10342, 10355, 10356, 10360, 10365, 10371, 10378, 10385, 10390,
   10412, 10428, 10436, 10447, 10451, 10454, 10458, 10462, 10469, 10473,
   10480, 10488, 10493, 10496, 10507, 10547, 10555, 10564, 10567, 10574,
   10580, 10588, 10594, 10601, 10613, 10619, 10625, 10635, 10639, 10644,
   10650, 10659, 10678, 10698, 10717, 10722, 10730, 10739, 10748, 10752,
   10761, 10772, 10780, 10791, 10806, 10818, 10831, 10841, 10855, 10864,
   10874, 10884, 10894, 10906, 10918, 10931, 10942, 10953, 10965, 10979,
   10984, 10990, 11002, 11013, 11017, 11023, 11029, 11035, 11041, 11046,
   11051, 11063, 11074, 11084, 11095, 11106, 11117, 11136, 11142, 11155,
   11167, 11172, 11178, 11184, 11189, 11194, 11200, 11206, 11217, 11229,
   11240, 11252, 11263, 11274, 11296, 11309, 11314, 11320, 11326, 11332,
   11341, 11350, 11351, 11360, 11369, 11375, 11381, 11386, 11392, 11400,
   11419, 11422, 11425, 11428, 11431, 11434, 11439, 11450, 11461, 11466,
   11471, 11474, 11503, 11521, 11528, 11541, 11546, 11550, 11555, 11565,
   11571, 11579, 11580, 11584, 11588, 11592, 11596, 11601, 11609, 11610,
   11614, 11620, 11626, 11632, 11640, 11649, 11653, 11664, 11665, 11670,
   11676, 11677, 11681, 11684, 11689, 11696, 11700, 11706, 11710, 11716,
   11717, 11718, 11724, 11730, 11734, 11735, 11739, 11746, 11751, 11757,
   11758, 11759, 11760, 11762, 11765, 11768, 11769, 11774, 11775, 11778,
   11784, 11792, 11784, 11844, 11852, 11857, 11874, 11900, 11901, 11955,
   11959, 11963, 11967, 11971, 11975, 11979, 11983, 11987, 11991, 11995,
   11999, 12003, 12007, 12013, 12014, 12017, 12018, 12022, 12030, 12039,
   12040, 12043, 12044, 12048, 12049, 12054, 12055, 12065, 12069, 12074,
   12080, 12090, 12101, 12112, 12117, 12122, 12123, 12129, 12137, 12156,
   12175, 12176, 12210, 12211, 12215, 12219, 12223, 12227, 12231, 12236,
   12244, 12249, 12255, 12269, 12278, 12303, 12342, 12345, 12346, 12351,
   12352, 12357, 12363, 12363, 12380, 12384, 12390, 12407, 12410, 12415,
   12424, 12427, 12430, 12434, 12438, 12446, 12447, 12451, 12457, 12458,
   12459, 12465, 12472, 12478, 12491, 12501, 12512, 12521, 12529, 12536,
   12546, 12553, 12554, 12564, 12572, 12577, 12584, 12590, 12597, 12604,
   12615, 12654, 12664, 12674, 12684, 12695, 12706, 12727, 12750, 12751,
   12752, 12753, 12754, 12755, 12756, 12757, 12758, 12759, 12763, 12768,
   12775, 12780, 12785, 12796, 12807, 12812, 12817, 12822, 12827, 12832,
   12837, 12842, 12847, 12852, 12857, 12862, 12867, 12872, 12877, 12886,
   12897, 12902, 12907, 12912, 12917, 12935, 12940, 12945, 12950, 12955,
   12960, 12965, 12970, 12975, 12980, 12985, 12990, 12995, 13000, 13005,
   13014, 13024, 13029, 13034, 13039, 13044, 13050, 13065, 13072, 13098,
   13109, 13114, 13121, 13122, 13123, 13124, 13125, 13126, 13127, 13128,
   13129, 13130, 13133, 13136, 13141, 13144, 13144, 13145, 13148, 13170,
   13181, 13181, 13204, 13204, 13228, 13229, 13234, 13235, 13236, 13239,
   13244, 13251, 13252, 13256, 13262, 13265, 13268, 13273, 13274, 13277,
   13278, 13281, 13285, 13288, 13292, 13298, 13299, 13307, 13310, 13322,
   13325, 13330, 13333, 13338, 13343, 13347, 13351, 13357, 13362, 13366,
   13373, 13378, 13381, 13388, 13389, 13393, 13397, 13402, 13413, 13424,
   13430, 13436, 13442, 13456, 13464, 13480, 13481, 13484, 13485, 13486,
   13487, 13490, 13502, 13508, 13517, 13518, 13519, 13522, 13523, 13524,
   13527, 13528, 13531, 13536, 13541, 13545, 13549, 13552, 13557, 13561,
   13569, 13573, 13576, 13580, 13586, 13592, 13595, 13602, 13603, 13607,
   13615, 13619, 13623, 13626, 13629, 13632, 13638, 13642, 13645, 13649,
   13655, 13662, 13664, 13670, 13676, 13682, 13685, 13686, 13690, 13693,
   13706, 13710, 13715, 13722, 13731, 13736, 13743, 13748, 13757, 13758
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
  "USER_LITERAL", "TYPE_NAMED", "END_OF_BRACES", "BRACES_AND_MORE",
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
  "CATCH", "EXPLICIT", "STATIC_ASSERT", "CONSTEXPR", "CONSTEVAL",
  "THREAD_LOCAL", "DECLTYPE", "AUTO", "NOEXCEPT", "OVERRIDE", "FINAL",
  "CONCEPT", "REQUIRES", "USING", "NAMESPACE", "NATIVE", "INLINE",
  "TYPEMAP", "ECHO", "APPLY", "CLEAR", "SWIGTEMPLATE", "FRAGMENT", "WARN",
  "LESSTHAN", "GREATERTHAN", "DELETE_KW", "DEFAULT", "LESSTHAN_OPERATOR",
  "GREATERTHAN_OPERATOR", "LAND_OPERATOR", "AND_OPERATOR", "STAR_OPERATOR",
  "LAMBDA", "CALL_LPAREN", "VALUE_LPAREN", "NAME_LPAREN", "TYPE_EQUAL",
  "TEMPLATE_INSTANCE", "INCREMENT", "ASSIGNMENT", "NAMED_CAST",
  "VALUE_IN_BRACES", "LESSTHANOREQUALTO", "GREATERTHANOREQUALTO",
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
  "c_declaration", "$@3", "$@4", "aliased_type", "c_decl", "auto_type",
  "c_decl_tail", "$@5", "$@6", "c_decl_after_braces", "@7", "$@8",
  "value_in_brackets", "initializer", "@9", "@10", "cpp_trailing_rettype",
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
  "array_length", "direct_abstract_declarator", "pointer",
  "further_member_pointer", "member_pointer_tail", "unnamed_declarator",
  "qualifiers_of_a_type", "noexcept_of_a_type", "cv_ref_qualifier",
  "ref_qualifier", "type_qualifier", "type_qualifier_raw", "type",
  "rawtype", "type_right", "decltype", "decltype_alone", "@21", "@22",
  "decltypeexpr", "primitive_type", "primitive_type_list",
  "type_specifier", "definetype", "default_delete", "deleted_definition",
  "explicit_default", "ename", "constant_directives",
  "optional_ignored_defines", "optional_enum_value_defines", "enumlist",
  "enumlist_item", "edecl_with_dox", "edecl", "etype", "expr",
  "opens_a_call", "exprmem", "constraint", "constraint_or",
  "constraint_and", "constraint_primary", "@23", "requires_expression",
  "requirement_parameter_list_opt", "requirement_body",
  "member_of_brackets", "user_literal", "exprsimple", "valexpr", "exprnum",
  "exprcomma", "exprcompound", "fold_operator", "variadic_opt", "inherit",
  "raw_inherit", "$@24", "base_list", "base_specifier", "@25", "@26",
  "base_name", "access_specifier", "templcpptype", "cpptype", "classkey",
  "classkeyopt", "opt_virtual", "virt_specifier_seq",
  "virt_specifier_seq_opt", "after_the_trailing_type",
  "requires_clause_opt", "class_virt_specifier_opt",
  "exception_specification", "qualifiers_exception_specification",
  "cpp_const", "ctor_end", "ctor_initializer", "mem_initializer_list",
  "mem_initializer", "less_valparms_greater", "identifier", "idstring",
  "idstringopt", "idcolon", "idcolontail", "idtemplate",
  "idtemplatetemplate", "idcolonnt", "idcolontailnt", "string", "wstring",
  "stringbrace", "options", "kwargs", "kwargs_builder", "stringnum", YY_NULLPTR
};

static const char *
yysymbol_name (yysymbol_kind_t yysymbol)
{
  return yytname[yysymbol];
}
#endif

#define YYPACT_NINF (-1368)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-796)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
     898, 10043, 10112,   103,   118,  9435, -1368, -1368, -1368, -1368,
   -1368, -1368, -1368, -1368, -1368, -1368, -1368, -1368, -1368, -1368,
   -1368, -1368, -1368, -1368, -1368, -1368, -1368, -1368, -1368, -1368,
     574,    75,   341,   109,  1068, -1368, -1368,    12,    94, 10885,
   -1368,   486, -1368,   680,   235, 10958, -1368,  1429,   815, -1368,
     111, -1368, -1368,  3268, -1368,   486,    94,   171,   434, -1368,
     270, -1368, 10332, -1368,   214, -1368, -1368, -1368,   282, -1368,
   -1368,    88,   328, 10540, -1368, -1368,   328,   367,   379,   458,
   -1368, -1368, -1368,   472, -1368,   494, -1368, -1368, -1368,   134,
     208,   510,   285,   525,   716, 11027, 11027,   544,   559,   518,
   -1368,   578,   577, -1368, -1368, -1368, -1368, -1368, -1368, -1368,
   -1368, -1368, -1368, -1368,   328, -1368, -1368, -1368, -1368, -1368,
   -1368,  1193, -1368, -1368, -1368, -1368, -1368, -1368, -1368, -1368,
   -1368, -1368, -1368, -1368, -1368, -1368, -1368, -1368, -1368,   659,
   -1368, -1368, -1368, -1368, 11100,  1860, -1368, -1368, -1368, -1368,
   -1368, -1368, -1368, -1368,  1068,   147,  4268, -1368, -1368, -1368,
    8959,  2266,  4121,  4415, 11242,    80,   345,   347,  1068,   486,
   -1368, -1368,    43,   600, -1368,   703,  2399,   456,    43,   551,
   -1368,  1068, -1368,  1068,   527, -1368, -1368, -1368,  1068,   531,
   -1368, -1368, -1368,  1068,   289,   184, -1368, -1368,   705, -1368,
      98, -1368,   766, -1368, -1368,   598,   766,   766,   114, 11242,
    1871,   715,   254, -1368,   729,   289,   289,   766, 10256, 10332,
   -1368,   486,   486,   486, -1368, -1368,   636,   449,   475, -1368,
     300,   743,   289, -1368, -1368,   766, -1368,   789, 10332,   773,
     459,   771,   808, -1368,   766,   518,   789, 10332, 10816,   518,
     647,  1203,  2202,   766,   655,  1128,   326,   697,   398, -1368,
    1871,   486, 10958,  2729,  1025,   796,   518, -1368, -1368,   289,
      94, -1368,   434, -1368, -1368, -1368, -1368, -1368, -1368, -1368,
   -1368, -1368, -1368, -1368, -1368, -1368, -1368,  5444, 10701,   818,
     848,   852, -1368,   486,  8531,    94,  8531,  8531,  8531,  8531,
    8531,  8531, -1368,   810,   865, -1368,   107,  1757,  5397,    59,
   -1368,    89,   872, -1368,   352, -1368, -1368,   106,   769,   845,
    9028,   892,   892,   887,   900,   754,  2435,   443, -1368, -1368,
   -1368, -1368,   866, -1368, -1368, -1368,  5397, -1368,   204, -1368,
    8531,  8531,   893,  9357,  5397,  3138,   918,  9158,   326,   486,
     817,   754, -1368, -1368,   326,   827,   754, -1368,  1068, -1368,
   -1368, 10332,  4562,    43, 10332, -1368,  4709,   326,   922,  1164,
    1068,   827,   754, -1368,   837,   817,   754, -1368,  1502,  1068,
    1068,  1068,   382,  1068, -1368,    94,   434,   979, 10187, -1368,
     949, -1368, -1368,   953,   789, -1368, -1368,   955,   973,   981,
   -1368, -1368, -1368,   112,    43,   829,  4856, -1368, -1368, -1368,
   -1368,   486,   985,   978,  1008,  1010,  1013, -1368,  1019,  1020,
    1018,  1033, 11242, -1368, 11169,   184, -1368,   486, -1368,  1032,
    1045, -1368,  1052, 11027,   347, -1368, -1368,   890,  2563, -1368,
   -1368, 11027, -1368,  1058, -1368,   913,   628,  1062,  1003,  1005,
    1070, -1368, -1368,   594,   266,   426,   426,  1536,   407,   994,
    1072,   883,   326,   326,   817,  1094, 10332,   326,  2296,  2670,
     817,  1009,  2076, -1368,  1102,  3736,  1064,   406,  9227,  2930,
   -1368,  1108, -1368,   552,  1871,   789,  3690,    94, -1368, -1368,
    2027,  3790,  1050,   924, -1368,  1116,   107, -1368, -1368, -1368,
   10332,  1120,  1125,  1051,    40,  5687,  1051,  1051,     9,  1051,
    1051, -1368,  4268, -1368, -1368, -1368, -1368,  5591,  5738,  8531,
    8531,  8531, -1368,  8531,  5885,  6032,  6179,  6326,  8531,  8531,
    8531,  6473,  6620,  6767,  6914,  7061,  7208,  7355,  7502,  7649,
    7796,  7943,  8090, -1368,  1176, -1368,  1180, -1368,  1181,  1195,
    1196, -1368,  1200,  1201, -1368, -1368, -1368, -1368, -1368, -1368,
     708,   708,  3178,   464,   794, -1368,  1091,  1007, -1368,   708,
     892,  1132,  1069,  1802, -1368,  5397, -1368,  8531, -1368,  3178,
     905, -1368,  1071, 10332,  1617,  1617,  2722,   213,   817, -1368,
   10332,  5003,   817, 10332,    43,  1165, -1368,  1151, -1368,  1168,
   -1368,  1152,   817,   326,   817,   754, -1368,   326,   827,   754,
   -1368,  1068,    43,  1736,   326,  1172,  2851,   817,   754,   862,
   -1368,  2165,  1068,   434, -1368, -1368, -1368, 10332, -1368, 10332,
     674, -1368,  1398, -1368,   766,  1173, 10332,  1178,  1179, -1368,
     731,  3027,  1182, 10332,  1871,  1183, -1368, -1368, -1368, -1368,
     459,  1184,   459,  9557,  1186, -1368,  1860, 11027,  1185,  1188,
   10332,  1164, -1368,   669,  1189,   766, 10332,   216, 10816,  1139,
   10816, -1368, -1368,   426,  1802,   607,   326,   326,  2227,    57,
   -1368,  1204,   326,   326,   817,  2103,  1172,  2851,  2283,  3376,
    1212,   416,  1154,  1170,   119, -1368, -1368,  1056, -1368,   602,
   -1368, -1368,   376,    82, 11311,   734,  1221,   487,  1171,   275,
    1187, -1368, -1368, -1368,  1199,  2930, -1368, 11242, -1368,  4221,
   -1368, -1368, -1368, -1368, -1368, -1368, -1368, -1368, -1368, -1368,
   -1368,  8531,  8678,  8531,  8237,  5150,  5297,  8824,   480,  8384,
   -1368,  8531,   289,  1234, -1368, -1368,  1244, -1368, -1368, -1368,
    3321, -1368,  3321,  4070,  5687,     9,  5397, -1368,  3321, -1368,
    3321, -1368,  3201, -1368,  3201,  1591,  1051, 11519, -1368,  3646,
   -1368,  4070, -1368,  4805, -1368,  5540, -1368,  5687, -1368,  1746,
   -1368,  1746, -1368,   686, -1368,   686, -1368,     9, -1368,     9,
   -1368,     9, -1368, -1368, -1368, -1368, -1368, -1368, -1368,   708,
    1069,  1068, -1368, -1368,  1147,  1248, -1368, -1368,  1208,  1312,
   -1368,  1206,   905,  1250,   995,  1253,  2563,  1802,  1155,  5397,
    1169,  1932,  1257,   802,  1471,  1617,  1636,  1069, -1368,  1802,
    1263, -1368,  1246,  1268, -1368,  1385, -1368,  1007, -1368,   817,
     817,    43, -1368,   326,  1266,  2973,   817,   754, -1368,  2283,
     817,   326,   326,   817, -1368, -1368, -1368, -1368,   817,   754,
     -27, -1368, -1368, -1368, -1368, -1368,   789,  9679, -1368, -1368,
     628, -1368,  1271, -1368,  1286, -1368, -1368, -1368, -1368,   789,
    1274,   102,  1287,  1878, -1368,  2930, -1368,  1205, -1368, -1368,
   -1368, -1368,  9801, 11242,  1124, 10332, -1368,  1290,  1174, -1368,
     547,  1238, -1368,  1291,  1298, -1368, -1368, -1368,  1305, -1368,
     789, -1368,  1243,   119,  1256, -1368, -1368,  1802,  2930,   122,
     326,  1802, -1368,  2973,  1308, -1368,  1255,  1311, 10332,  8531,
   -1368, -1368, -1368, -1368, -1368, -1368,  1213,  1230, -1368, -1368,
   -1368, -1368, -1368,   878,   119, -1368, -1368, 11242, -1368, -1368,
   -1368,  8875,  3533,  8531, -1368,   447, -1368, -1368,  1324, -1368,
    1087,  3976,  1332,    87,  1429, -1368,  4369,  1382, -1368,  1383,
    1051,  5397,  1342,  4516,  8531,  8531, 11242,  8531,  1344,  1349,
    1362,  4663,  5397,  1364, -1368, -1368,  8531,  1068, -1368,  8531,
   -1368, -1368,  1228, -1368, -1368,  1267, -1368,  1288,  1386,  1390,
    2076,   939, -1368, -1368,  1956, -1368, -1368, -1368,  1338,  1996,
   -1368,  1399,  1391,   995,  1392,  1802, -1368, -1368,  1385, -1368,
   -1368, -1368,   817,   326,   326,   817,   817,   817,   817, -1368,
   -1368,  1398,   602,  3976,  1398,   766,  1397, -1368,  2930,  1400,
   11242, -1368,  1871,    62, -1368, 11027, -1368,  1401,   602,   110,
     289,   223, -1368,  4268,   479, -1368, 10332,   737, -1368, -1368,
    1560,  9923,  1402, -1368,  1802, -1368, -1368,  1139, -1368,  1403,
    4957, -1368,   119,   119,  1411, -1368,   929,   253,  1393, 10332,
    4856,   119, 11242,  1372,  1366,  1381, -1368,  1416, 11466, -1368,
   -1368,  1395, -1368, -1368, -1368,  1187, -1368, -1368, -1368,   897,
   -1368, -1368, -1368,  1415,  1396,  1404,  1406, 11383, -1368, -1368,
   -1368, -1368, -1368, -1368, -1368, -1368, -1368, -1368, -1368, -1368,
   -1368, -1368, -1368, -1368, -1368, -1368, -1368, -1368,  1419, 10420,
    1333, -1368, -1368, -1368, -1368, -1368, -1368, -1368, -1368,  2715,
   -1368, -1368, -1368, 11242,  1441, -1368, -1368, -1368, -1368, -1368,
    1051,  1051,  1051,  8531,  8531, -1368, -1368, -1368,  3482,  5103,
   -1368, -1368,  2002, -1368, -1368,  2283, -1368,    44, -1368, -1368,
    1455, -1368, -1368,  1476, -1368,  1444,  1445,   817,   817, -1368,
   -1368,    43,  1442,   789,  1287,  2433,   216, -1368, -1368,  1447,
   -1368,  1449, -1368, -1368, -1368,   547, -1368, -1368,   547,  1394,
   -1368, -1368,  1461,    75,   454,   486,    88,   486,  1405, -1368,
   -1368, -1368, -1368, -1368, -1368, -1368, -1368, -1368, -1368, 10609,
   -1368, -1368,   388,   911,   911,  1230, -1368, -1368,   119, -1368,
   -1368,   612, -1368, -1368, -1368,   754,   374,  1393, -1368,    85,
    1457,   228,  1467,  1473,  1474,  1139,   878,   119,   486,   742,
   -1368,  8531,  3837,  8531,  1871,  1030, -1368, -1368,    75, -1368,
    1187, -1368, -1368, -1368, -1368,  1380, -1368, 11469, -1368, -1368,
    1456,  1462, 11242,   289,  1464,  2829,  1465,   530,  3976,   929,
   -1368,  1051,  1051, -1368, -1368, -1368, -1368, -1368,  1489, -1368,
   -1368, -1368,  2930, -1368, -1368, -1368, -1368, -1368,  1493,  1498,
   -1368,    43,  1490,  1494, 10816, 10332, -1368,   377, -1368, -1368,
   -1368,   447, -1368, -1368,   754, -1368,   289,  1393, -1368,  1500,
   -1368,    24, -1368,  1501,   801, -1368,   878,  1504,  1513,  1505,
    1516,  1515,   605, -1368, -1368,  5397, -1368, -1368,  5250,  3062,
    2930, -1368, -1368, -1368, -1368,   897,  3976, -1368,    93,   265,
    1521,  8531,  9227, -1368,  1518,   612, -1368,  1522, -1368, -1368,
   -1368, 11169, -1368,  1466,  1526, -1368, -1368, -1368, -1368, -1368,
   -1368,  1393,   320,  1393, -1368,  1393, -1368, -1368,  1529, -1368,
   -1368,   878,   486, -1368, -1368, -1368, -1368, -1368,   612,  1527,
      75,  1535, -1368, -1368, -1368,  2794, 10332,  1545,  1548,   299,
   10332,  3062,  1534, -1368,   447, -1368,  1547,  1551,  1139,  1006,
    1552, -1368,  8531, -1368,  1871, -1368, -1368, -1368,  1553,  1549,
     447, -1368, -1368, -1368, -1368, -1368,  2930,  1557, 10332, 10332,
   10332,  1559,  1565, -1368,  8875,    93, -1368, -1368, -1368, -1368,
   -1368, -1368,  2930, -1368, -1368,  5397,  2930, -1368, -1368, -1368,
    1871,   612,  2930,  1569,  1570,  1576, 10332,  2930, -1368,  2794,
      51,   612,  2930,   447, -1368,   681,  2930,  2930,  2930,  1578,
   -1368, -1368, 11242,   377,   447,   612, -1368, -1368, -1368,  4856,
   -1368, -1368, -1368,  2930,  1139, -1368, -1368,   447,  1577, -1368,
    1555, -1368, -1368,   377, -1368
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int16 yydefact[] =
{
      12,     0,     0,     0,     0,     0,     4,   774,   519,   527,
     520,   521,   524,   525,   522,   523,   501,   526,   500,   528,
     529,   530,   531,   532,   332,   489,   490,   491,   722,   723,
     174,   703,   703,     0,   129,   775,   776,     0,   786,     0,
     333,     0,   338,   352,     0,     0,   487,   352,   494,   505,
     507,   499,   516,   517,   721,     0,   795,   503,   784,     6,
       0,     8,   328,     1,    17,    62,    58,    59,     0,   314,
      16,   311,   820,     0,    78,    79,   820,    74,     0,     0,
     313,   315,   316,     0,   317,     0,   318,   319,   320,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     207,     0,     0,    10,    11,     9,    13,    20,    21,    22,
      23,    24,    25,    26,   820,    27,    28,    29,    30,    31,
      32,     0,    33,    34,    35,    36,    37,    38,    14,   105,
     111,   107,   106,    18,   108,    15,   186,   187,   188,     0,
     189,   190,   191,   115,     0,   307,   309,   176,   175,   702,
     719,   506,   720,   510,   131,     0,   341,   787,   339,   502,
     328,   352,     0,     0,     0,   786,   703,   703,   458,     0,
     356,   330,   352,   368,   468,   431,   703,   475,   352,   407,
       3,   130,   488,   493,   503,   498,   329,   496,   495,     0,
     518,   504,   796,   334,     0,     0,   782,     5,     0,   321,
     322,    19,     0,   811,   208,   312,     0,     0,     0,     0,
       0,   492,   795,   503,   728,     0,     0,     0,   328,   328,
     285,     0,     0,     0,   233,   229,     0,   228,   784,   242,
     795,     0,     0,    60,    61,     0,    48,    49,   328,     0,
     364,     0,    96,    97,   781,     0,   104,   328,   221,     0,
       0,     0,     0,     0,   368,     0,     0,   407,     0,   235,
       0,   540,     0,     0,   707,   503,   311,   310,   511,     0,
     788,   797,   785,   815,   603,   604,   595,   628,   629,   630,
     631,   632,   633,   634,   635,   636,   637,     0,     0,     0,
       0,   588,   571,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   344,     0,   340,   342,   561,   492,     0,   599,
     613,   617,   605,   611,   560,   598,   612,   503,   600,   602,
     328,   703,   703,     0,     0,   431,   703,   503,   331,   351,
     537,   538,   347,   534,   535,   536,   533,   560,   503,   448,
       0,   441,     0,   445,   440,   348,     0,   328,   702,     0,
     370,   433,   435,   389,   702,   369,   432,   434,   457,   408,
     354,   328,     0,   352,   328,   469,     0,   702,   703,   703,
     456,   365,   426,   425,   389,   371,   476,   355,   436,   132,
     497,   336,     0,   335,   794,   792,   791,     0,   328,   324,
     323,   778,   777,     0,   779,   810,   109,   824,     0,   821,
      66,    47,    46,     0,   352,   368,     0,   725,   726,   724,
     727,     0,     0,    70,    88,     0,     0,    90,     0,     0,
     231,     0,     0,   230,     0,   239,    12,     0,   240,     0,
       0,    95,     0,     0,   703,    99,   361,   368,   703,   362,
      42,     0,   780,     0,    52,     0,    51,     0,     0,     0,
     220,   222,   227,   721,     0,     0,     0,     0,   777,     0,
       0,     0,     0,     0,   369,     0,   328,     0,     0,     0,
     365,   389,     0,   234,   228,   756,   178,   795,   328,   756,
     705,     0,   704,   504,     0,   312,     0,   798,   789,   783,
       0,     0,   611,     0,   606,     0,     0,   610,   607,   608,
     328,     0,     0,   614,     0,   626,   689,   688,   627,   690,
     691,   773,     0,   562,   575,   563,   574,     0,     0,     0,
       0,     0,   615,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   568,     0,   569,     0,   594,     0,     0,
       0,   346,     0,     0,   814,   596,   601,   813,   812,   597,
     703,   703,   703,   503,     0,   407,     0,   453,   450,   703,
     703,     0,   407,   436,   350,   442,   449,     0,   444,   703,
     475,   349,     0,   328,   703,   703,   703,   503,   382,   390,
     328,     0,   381,   328,   352,     0,   421,     0,   357,     0,
     446,     0,   378,   702,   367,   430,   428,   702,   366,   429,
     427,   455,   352,   438,     0,   471,   470,   372,   473,   461,
     459,   437,   337,   508,   793,   790,     7,   328,   325,   328,
       0,    12,     0,   819,     0,     0,   328,     0,     0,    73,
       0,     0,     0,     0,     0,     0,   236,   232,   237,   238,
     364,     0,   364,     0,     0,    12,   308,     0,   100,     0,
     328,   703,    98,     0,     0,     0,     0,     0,   221,   740,
       0,   224,    56,     0,     0,     0,     0,     0,     0,     0,
      75,     0,     0,     0,   366,     0,     0,     0,     0,     0,
       0,   744,   731,   732,     0,   486,   485,   750,   484,   482,
     745,   751,   753,     0,     0,     0,     0,   503,   753,   352,
     730,   195,   204,   741,   707,   756,   515,     0,   512,     0,
     799,   699,   698,   696,   697,   695,   700,   701,   692,   693,
     694,     0,   619,     0,     0,     0,     0,   458,     0,     0,
     616,     0,     0,     0,   589,   586,     0,   572,   343,   683,
     662,   682,   661,   655,   654,   653,   640,   685,   664,   684,
     663,   678,   657,   679,   658,   686,   641,     0,   677,   656,
     676,   652,   672,   648,   673,   649,   671,   647,   674,   650,
     675,   651,   666,   642,   667,   643,   668,   644,   669,   645,
     670,   646,   567,   565,   592,   593,   570,   566,   564,   703,
       0,   436,   416,   412,     0,   480,   454,   478,   477,     0,
     409,     0,   438,     0,   368,     0,   703,   437,   407,   443,
       0,   436,     0,     0,     0,   703,     0,   389,   391,   436,
       0,   404,     0,     0,   360,   423,   422,   451,   447,   380,
     379,   352,   358,     0,     0,   472,   373,   439,   460,     0,
     383,     0,     0,   377,   463,   462,   465,   464,   374,   474,
     466,   509,   327,   326,    64,    65,    63,     0,   826,   829,
     828,   822,   825,    44,     0,    43,    39,    72,    69,    71,
       0,   828,    88,     0,    91,   756,   284,     0,   112,   116,
     243,   244,     0,     0,     0,   328,    41,     0,     0,   804,
     802,     0,    55,     0,     0,   818,    85,   817,     0,   102,
     816,    84,     0,     0,   205,   223,    12,     0,   756,     0,
       0,     0,   423,     0,     0,   167,   169,     0,   328,     0,
     747,   734,   733,   584,   582,   755,   576,   577,   579,   585,
     581,   752,   483,     0,     0,   124,   122,     0,   177,   179,
     181,   756,     0,     0,   147,     0,   146,   729,   706,   708,
     710,     0,     0,     0,   352,   513,     0,     0,   618,     0,
     620,   638,     0,     0,     0,     0,   457,     0,     0,     0,
       0,     0,   639,     0,   587,   573,     0,   437,   415,     0,
     479,   414,     0,   410,   417,     0,   419,   389,     0,     0,
     436,   438,   471,   470,   437,   424,   397,   395,     0,     0,
     392,     0,     0,   368,     0,   437,   406,   405,   406,   353,
     452,   359,   384,     0,     0,   376,   375,   388,   387,   467,
     110,     0,   423,     0,     0,     0,     0,    82,   756,     0,
       0,   241,     0,   795,    93,     0,    92,     0,   423,     0,
       0,     0,   800,   341,     0,    50,   328,     0,   739,   113,
     308,     0,     0,    77,     0,   128,   168,   740,   127,     0,
       0,   583,     0,     0,     0,   754,   736,   152,   544,   328,
       0,     0,     0,   751,   753,   766,   184,     0,   150,   148,
     139,   134,   133,   137,   118,   730,   717,   716,   718,     0,
     712,   249,   270,     0,     0,     0,     0,   308,   296,   297,
     290,   298,   268,   264,   294,   289,   291,   292,   293,   295,
     269,   265,   266,   252,   259,   258,   262,   261,     0,   308,
     271,   250,   253,   254,   257,   263,   255,   256,   267,     0,
     192,   126,   123,     0,     0,   665,   590,   591,   680,   659,
     623,   622,   621,     0,     0,   681,   660,   609,   687,     0,
     413,   411,   438,   418,   420,   437,   472,     0,   396,   399,
       0,   393,   400,     0,   402,     0,     0,   386,   385,   827,
     823,   352,     0,   828,    88,     0,     0,    89,   117,     0,
      67,     0,   101,   363,   805,   803,   809,   808,   807,     0,
      53,    54,     0,   703,   352,     0,   311,     0,     0,   209,
     213,   217,   210,   214,   212,   206,   216,   211,   215,     0,
      57,    76,     0,   743,   748,   578,   580,   125,     0,   735,
     737,   352,   158,   157,   153,   159,   154,   541,   543,   553,
       0,   547,     0,     0,   755,   740,     0,     0,     0,     0,
     119,     0,     0,     0,     0,     0,   709,   715,   703,   714,
     730,   275,   287,   286,   288,   272,   196,   308,   251,   273,
     501,   500,     0,     0,     0,     0,   499,   503,     0,   736,
     514,   625,   624,   481,   398,   394,   401,   403,     0,    40,
      87,    83,   756,    80,    68,    94,   801,   806,     0,     0,
     226,   352,     0,     0,   221,   328,   170,     0,   746,   749,
     738,     0,   156,   155,   160,   542,     0,   544,   555,   557,
     180,   544,   549,   548,     0,   761,     0,     0,     0,   754,
     765,   767,     0,   757,   758,   151,   145,   149,     0,     0,
     756,   140,   141,   138,   711,     0,     0,   274,   198,     0,
       0,     0,   328,   260,     0,   352,    45,     0,   103,    86,
     225,     0,   218,     0,     0,   172,   171,   163,   121,   556,
     554,   546,   198,   544,   550,   544,   759,   760,     0,   185,
     762,     0,     0,   769,   771,   772,   144,   136,   352,     0,
     703,     0,   201,   200,   199,     0,   328,     0,     0,     0,
     328,     0,     0,   193,     0,    81,     0,     0,   740,   166,
       0,   545,     0,   182,     0,   552,   551,   763,     0,   768,
       0,   142,   713,   276,   202,   197,   756,     0,   328,   328,
     328,     0,     0,   302,   756,   198,   120,   114,   219,   205,
     164,   165,   756,   173,   558,   559,   756,   764,   770,   135,
       0,   352,   756,     0,     0,     0,   328,   756,   277,     0,
       0,   352,   756,     0,   283,     0,   756,   756,   756,     0,
     278,   194,     0,     0,     0,   352,   203,   299,   301,     0,
     281,   280,   279,   756,   740,   161,   183,     0,     0,   282,
       0,   143,   300,     0,   162
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
   -1368, -1368,  -389, -1368, -1368, -1368, -1368,    18,    21,     7,
      23,  -589, -1368,    26,    34, -1368, -1368, -1368,    37, -1368,
   -1368,    39, -1368, -1368,    41, -1368,    45,  -831,  -818,    49,
   -1368,    54, -1368,  -351, -1368,   -82,    63,    68,    72,    73,
   -1368, -1368,   271,   573,  -130, -1220, -1368, -1368, -1368, -1368,
   -1368, -1368, -1165, -1368, -1368,  -935, -1368,   575, -1368, -1368,
   -1368, -1367,  -909, -1368,  -129, -1368, -1368, -1368, -1368, -1368,
   -1368,   576, -1368,    11, -1368, -1368, -1368, -1368, -1096,   178,
      13,    15, -1368, -1368, -1368, -1368,  -663, -1368,   968,  1388,
   -1368,    76, -1368, -1368, -1368, -1368, -1368,  -973, -1368, -1033,
     515, -1368,   592, -1368,   597,    81, -1368, -1368, -1368,  -486,
   -1368, -1368,     5, -1368,  1519,   -53, -1368,   -32, -1368,    61,
     613, -1368,  1146,   -26,  -276,   -13,   231,   567,  2660,  1631,
     -68,  -277,  2348,  1613,    -7,  -568,  -171,   828,   859,  -519,
     969,    -1,  2088,   -38,   197,   -23,   -30, -1368, -1368, -1368,
   -1368,   533,  1630, -1368,  -398,  -138, -1368, -1368, -1368, -1141,
     353, -1368,  -945, -1368, -1368,   371, -1368,  2112,  1190, -1368,
    -857, -1368,   620,   622, -1368,  -623, -1368, -1368, -1368, -1368,
     839,  -131,  -565, -1368, -1368, -1368,   -28,   982, -1368, -1368,
   -1368,   604, -1368, -1368,   357, -1368,  -216,  -133, -1368, -1368,
     445,  -664, -1368,   424, -1016, -1368,  -668,  -456,  -172,   272,
   -1368, -1368,   327,     3,  1469,  -137, -1368,  1150,  -197,   -83,
    -100, -1368,  -502,    78, -1368,   814,   422,  -201, -1368,  -588
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
       0,     4,     5,   105,   106,   107,  1033,  1108,  1109,  1110,
    1111,   444,   445,  1112,  1113,   916,   114,   115,  1114,   117,
     118,  1115,   878,   216,  1116,   121,  1117,   909,   642,  1118,
     416,  1119,   430,   241,   242,   243,  1120,  1121,  1122,  1123,
     631,  1205,   651,   129,    40,  1094,  1254,  1255,  1343,  1389,
    1450,  1337,   955,  1089,  1252,  1076,  1234,   130,  1442,   926,
    1067,  1307,  1367,  1410,    41,   705,   131,  1372,  1078,   132,
     133,   134,   135,  1124,  1278,  1435,   961,  1348,  1395,  1425,
    1125,  1126,  1060,  1215,  1216,  1407,   449,   450,   451,   224,
     139,  1127,   225,   226,   141,   655,   426,  1128,  1129,  1130,
    1131,  1346,  1132,  1133,  1134,  1135,   143,  1136,  1137,  1464,
    1138,  1274,  1139,   145,   146,   323,   199,    42,    43,   200,
     303,   304,   305,   956,   363,   186,   435,   172,   470,   254,
     174,   342,   325,   255,   256,   620,   178,   806,   807,   697,
     698,   209,    46,   306,   211,    48,    49,    50,   268,   486,
     718,    51,    52,    53,   332,   391,   334,   335,   476,  1238,
    1239,  1412,  1240,  1241,  1317,  1318,  1444,   336,   516,   309,
     935,   936,   937,   938,  1071,   310,   501,   745,   311,   312,
     313,   337,   315,   493,   316,   731,   373,   481,   482,   710,
     958,   959,  1099,  1260,  1258,  1100,    54,    55,   410,   411,
     960,   700,  1230,  1231,   914,   714,   701,   708,  1465,  1086,
    1249,  1330,  1331,   192,    56,   397,   443,   338,   196,    58,
     386,   901,  1052,   318,   319,   911,   207,   398,   399,   871
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      45,    45,   151,   150,   152,   912,   228,   158,   637,   198,
     144,   264,   110,   239,   260,   261,   136,   170,   137,   702,
     138,   170,   183,   108,   333,   314,   109,   930,   111,   941,
     171,   112,   453,   154,   431,   210,   177,   653,    45,   113,
     177,   157,   116,   868,   119,   848,   120,   188,   808,   460,
     122,  1222,  1037,   882,   123,   272,  1058,   240,   240,   124,
    1182,    45,    44,    60,  1036,   393,  1311,   869,   125,   439,
     400,   939,   271,   126,  1265,   489,   869,   127,   128,   594,
     414,   140,   659,   346,   513,   597,   142,  1075,     7,   601,
      73,  1368,   324,  1473,   203,   612,  1315,    25,    26,    27,
    1306,   162,   828,   543,    61,  1188,   263,   442,   395,  1190,
     544,   384,   271,     7,   401,     7,   465,   848,    63,  1387,
    1392,   545,     7,  1493,   302,  1029,   345,   149,   395,   945,
     370,   946,   522,   547,  1141,   170,  1142,     7,   352,   357,
     548,  1393,   529,   262,   388,   933,   360,    62,   328,   205,
       7,   513,   377,   153,   177,    45,   514,   552,   515,    45,
    -779,   402,   343,   934,   164,   417,   418,   358,   157,  1063,
     156,  1373,   237,  1394,   581,   228,   155,   246,    35,    36,
     379,  1433,   380,  1472,  1436,   432,   183,     7,   156,   625,
    1404,   546,   383,   856,   447,   921,   857,   193,    47,    47,
    1449,   168,   156,    35,    36,    35,    36,   221,  1279,   222,
     204,     7,    35,    36,   947,   291,   452,    45,    45,  1143,
     905,   549,   203,  1420,  1244,   515,     7,    35,    36,  1327,
    1411,  1316,   223,   177,  1265,   180,    47,    45,   553,   183,
      35,    36,   867,  1476,   389,   390,    45,    45,   189,    37,
     496,  1194,   324,    38,  1486,   552,    37,   229,   828,    47,
      38,   455,   193,   906,   456,   907,   892,  1491,   333,   168,
     197,    37,   395,   488,  1321,    38,  1414,    35,    36,   324,
     394,   170,   623,  1083,   394,   394,  1463,   269,   270,   233,
     939,   927,     7,   352,   357,   394,  1474,   320,   504,   271,
     177,    35,    36,   703,   193,  1354,   894,   709,   595,  1396,
    1487,   599,   406,   394,   832,   163,    35,    36,   808,    45,
     183,   939,   394,   446,   269,   385,   202,   454,   394,     7,
     672,   394,   841,   952,   234,   628,   553,   598,   580,  1459,
     606,   610,   271,  1430,   485,    37,    45,  1392,     7,    38,
       7,   829,   908,   307,   953,  1293,   201,    47,   427,   662,
      45,   343,   156,    45,  1197,   343,  1290,  1413,  1393,   611,
     461,  1310,   206,  1391,  1322,  1323,  1374,   621,   635,  1019,
     622,   314,    35,    36,   649,     7,   652,    45,   624,   347,
    1329,   347,  1439,   149,   954,   240,   164,   348,  -345,   354,
    1394,     7,  1232,   240,   551,  1233,   357,   163,   156,   163,
     168,   215,  1229,   681,  1397,    47,    47,  1398,   320,    35,
      36,  1365,   168,   217,  1366,   706,   861,   671,  1415,     7,
    1416,    33,  1305,   848,   943,    47,   163,  1306,    35,    36,
      35,    36,  1179,  1180,    47,    47,  1184,   743,  1090,   939,
     939,  1431,   453,  -539,   453,  -539,   370,     7,   939,     7,
     929,  -345,     7,    37,   903,    45,   869,    38,  1490,   869,
     403,   688,   944,   222,   699,    35,    36,    45,   699,   439,
     302,   439,    37,  1200,    37,  -539,    38,   349,    38,     7,
     720,    35,    36,  1091,  1092,  1084,  1093,   872,   214,    45,
     347,   423,   218,   160,   880,   815,   349,   424,   349,   692,
     693,    45,   162,  1181,   156,   156,   219,    47,   163,    35,
      36,   163,   269,  1312,   203,   977,  1313,  1061,  1201,  1193,
     822,   370,   352,   357,   193,    37,   249,   830,   220,    38,
     833,   606,   610,   963,    47,  -795,  -795,    35,    36,    35,
      36,   333,    35,    36,   232,   193,   352,   357,    47,  1308,
    1309,    47,  1019,    37,  1485,   804,   699,   165,   834,   235,
     811,  -795,   817,   194,   862,   164,   863,  1353,   193,    35,
      36,   573,    45,   874,  1494,    47,   842,   169,   244,    45,
     343,    37,    45,    37,   848,    38,    37,    38,   195,   712,
     165,  -742,   801,   245,   395,   939,   815,   897,   166,  -306,
       7,   434,   849,   203,   194,  1229,   168,   349,   381,   240,
     169,   484,   247,    37,   939,   674,    45,    38,    45,   978,
     147,  -742,   979,   610,   395,    45,   452,   370,   452,   425,
    -352,  1363,    45,   177,   361,   177,   713,   396,   148,  1384,
       7,   403,   162,   203,  1385,    25,    26,    27,   144,    45,
     110,   893,   362,    47,   136,    45,   137,    45,   138,    45,
     162,   108,     7,   917,   109,    47,   111,   666,   864,   112,
     203,   948,  1243,     7,   849,   248,  1050,   113,   253,   378,
     116,   953,   119,  1296,   120,   382,  1297,    47,   122,   466,
      35,    36,   123,  -352,   884,   258,   259,   124,   866,   307,
     870,  1051,   394,  1039,   699,   164,   125,   362,   879,   881,
     236,   126,   203,   865,   160,   127,   128,   904,  1477,   140,
    1478,   954,   161,   164,   142,   877,   976,   203,   162,  1479,
      35,    36,   163,   394,    37,   910,  1062,   364,   165,   999,
     387,   695,   320,   919,   696,   365,   251,   330,   331,   252,
     149,  1014,    35,    36,   168,   366,  1083,   185,   169,     7,
     163,   610,   203,    35,    36,   395,   554,   404,   422,  1085,
      47,   949,   555,   950,    37,   407,   408,    47,    38,  1333,
      47,  1334,   428,    28,    29,   395,   455,   610,   364,   456,
     987,   164,   521,   409,   168,  1074,   898,   436,   992,   522,
     899,    31,  1203,   995,   333,  1021,   366,    37,   440,   529,
    1004,   165,   433,  1008,    47,  1011,    47,   475,  1015,   166,
     479,   556,   167,    47,   699,   472,   699,   168,   466,   802,
      47,   169,  1047,   540,   541,   542,   590,  1006,  1376,   999,
    1377,   557,   558,  1014,   441,  1042,   362,    47,   559,    35,
      36,   590,   498,    47,   591,    47,  1186,    47,    25,    26,
      27,   593,   144,   636,   110,  1069,   330,   331,   136,   591,
     137,   887,   138,   889,   699,   108,     7,   484,   109,   591,
     111,   362,   499,   112,    45,     7,   500,   144,   880,   110,
       7,   113,   187,   136,   116,   137,   119,   138,   120,  1077,
     108,   512,   122,   109,   964,   111,   123,   699,   112,   511,
    1064,   124,   314,   550,  1204,     7,   113,    45,   574,   116,
     125,   119,   567,   120,   660,   126,   160,   122,   170,   127,
     128,   123,   333,   140,   149,   568,   124,  1176,   142,   320,
     699,  1144,   362,   183,   163,   125,   576,   177,   664,   665,
     126,   910,   583,  1191,   127,   128,   347,   163,   140,   740,
     741,  1470,   910,   142,   603,   613,    35,    36,  1084,   626,
    1480,  1481,  1482,   320,   163,    35,    36,    33,   330,   331,
      35,    36,    25,    26,    27,   629,  1176,  1489,   630,  1165,
    1167,   163,  1077,  1202,   692,   693,   264,   240,  1170,   260,
     261,   854,  1173,   632,   855,    35,    36,   699,   633,   370,
      37,   302,   692,   693,    38,  1228,  1242,   634,     7,    37,
     639,   699,   676,   165,    37,   677,   640,   699,    38,   466,
     168,     1,     2,     3,  1245,  1341,  1342,   699,    25,    26,
      27,   715,    45,   169,   641,    45,   643,   362,   644,    37,
      25,    26,    27,    38,   645,  1219,   144,   646,   110,  1257,
     647,  1212,   136,  1213,   137,  1214,   138,   656,    45,   108,
     648,  1488,   109,   349,   111,  1237,   264,   112,   453,   260,
     657,  1166,    47,  1440,  1441,   113,   168,   658,   116,   805,
     119,  1275,   120,   663,   480,  1077,   122,   667,  1328,   870,
     123,   668,  1183,   394,   669,   124,   670,   675,    35,    36,
    1357,    25,    26,    27,   125,    47,   492,   497,   905,   126,
     203,     7,   674,   127,   128,   466,   803,   140,   262,   690,
     813,   680,   142,   704,    25,    26,    27,   685,   691,   692,
     693,    57,    57,   362,   423,  1288,   695,   711,   739,   696,
     742,   849,    37,  1096,  1097,  1098,    38,     7,  1388,   744,
     746,  1044,   461,   907,   522,   152,   466,   810,  1300,   792,
     467,  1275,  1045,   793,   794,    25,    26,    27,  1378,    57,
    1350,   159,   988,   179,   362,   184,     7,   179,   795,   796,
      25,    26,    27,   797,   798,   191,     7,   812,   347,   821,
     835,   885,    57,   837,   836,   838,   607,   436,   262,   436,
     873,    35,    36,   213,   851,   875,   163,   883,   876,   895,
    1344,   888,   886,   891,  1349,   913,   902,   250,   896,   227,
     231,   813,   918,  1418,  1237,   213,   213,   461,   931,   922,
     307,   993,  1364,    47,  1451,   462,   928,    35,    36,    25,
      26,    27,  1085,   932,   910,    37,   951,   944,   957,    38,
    1460,   257,   452,  1160,  1461,  1360,    47,   468,   480,   984,
     469,    25,    26,    27,   485,   370,    35,    36,   985,   349,
    1475,   699,   989,  1000,   265,   994,    35,    36,   996,  1402,
     805,    37,  1005,    45,    45,    38,   317,  1001,  1016,  1017,
     327,   179,  1161,  1018,   213,  1257,   353,   353,  1023,   359,
      25,    26,    27,   652,  1237,   349,   374,   353,  1237,  1031,
      37,  1032,  1034,  1035,   165,  1048,  1054,  1040,  1049,   699,
      37,   333,   251,  1427,    38,   252,  1053,  1432,  1055,  1056,
     168,    45,  1057,  1059,   169,  1065,   466,   991,  1068,   213,
     257,  1072,  1422,  1066,   349,    25,    26,    27,    57,    57,
    1095,   419,   420,   421,   362,  1453,  1454,  1455,  1237,  1073,
    1237,  1140,  1237,  1168,   998,  1146,  1147,  1148,    57,  1153,
     179,    25,    26,    27,  1154,    45,  1012,    57,    57,    45,
     459,   353,   353,  1469,   203,   471,   353,  1155,   474,  1157,
     257,   159,   213,   257,   483,   277,   278,   279,   280,   281,
     282,   283,   284,   285,   286,   699,  1162,    45,    45,    45,
    1246,  1163,     7,   699,  1484,  1164,  1172,  1174,    25,    26,
      27,   699,  1185,   502,  1171,   699,  1192,  1187,  1223,  1221,
    1038,   699,    25,    26,    27,    45,   699,   179,  1227,    73,
    1248,   699,  1247,  1250,  1261,   699,   699,   699,   690,  1266,
     563,   565,   565,   160,  1253,  1262,   572,   691,   692,   693,
    1269,   185,   699,  1263,   998,  1264,  1280,   162,  1012,  1286,
    1287,   163,  1289,   213,  1294,   582,  1295,   587,   353,   589,
    1284,    47,    47,  1298,   353,     7,  1299,  1320,    25,    26,
      27,    57,  1324,  1304,    57,   590,  1007,   353,   353,   353,
    1325,  1285,    35,    36,    25,    26,    27,  1347,   353,    25,
      26,    27,  1326,   591,   695,  -305,  1356,   696,    57,     7,
    1358,  -304,   212,  1351,  -303,  1359,   347,  1375,  1361,    47,
     164,  1379,  1362,   459,   614,    25,    26,    27,  1371,   230,
    1380,   638,  1382,  1381,   163,  1400,    37,  1383,  1403,  1405,
     165,  1409,   213,  1421,   213,  1408,  1417,   654,   166,  1434,
     403,   167,  1175,   213,   353,  1423,   168,    69,   374,  1428,
     169,   213,  1429,    47,  1437,    35,    36,    47,  1438,  1443,
    1447,  1448,  1452,  1456,  1306,   565,   565,   565,  1206,  1189,
    1457,   679,   353,   353,  1466,  1467,    57,   353,   353,   353,
       7,  1468,   353,  1483,  1492,    47,    47,    47,   707,    35,
      36,  1175,  1406,  1209,   257,  1210,  1211,  1471,   915,    37,
      80,    81,    82,    38,  1268,    84,   473,    86,    87,    88,
      57,   615,  1217,    47,   616,  1207,   176,  1218,   748,   168,
     176,   347,   317,   349,   267,  1020,  1199,   990,   942,   149,
    1370,   392,  1276,    37,   173,   392,   392,   165,   173,   163,
     590,  1010,   100,   190,   412,   413,   392,  1369,   673,    25,
      26,    27,  1225,   370,   747,  1226,   962,   169,   591,  1256,
    1208,   429,  1390,  1355,   392,  1345,  1458,   521,  1046,  1419,
      35,    36,   800,   392,   522,     0,     0,     0,     0,   458,
     565,     0,   392,   818,   529,     0,     0,     0,     0,   820,
     477,     0,     0,    57,   353,   353,   827,     0,   487,     7,
      57,     0,     0,    57,   536,   537,   538,   539,   540,   541,
     542,     0,  1292,   353,    37,     0,     0,   353,    38,     0,
       7,     0,     0,   353,   353,     0,   353,     0,     0,     0,
       0,   353,     0,   326,   176,     0,     0,    57,   349,    57,
     347,     0,     0,     0,     0,     0,    57,     0,   843,    25,
      26,    27,   173,    57,   257,     0,     0,     0,   163,     0,
     179,   160,   179,  -352,     0,     7,     0,   213,     0,   185,
      57,   353,     0,     0,     0,   162,    57,     0,    57,   163,
      57,  1340,     0,   565,   818,   257,   353,   353,   353,    35,
      36,     0,   353,   353,     0,   353,     0,   353,   353,     0,
       0,   405,   479,     0,   940,     0,   160,     0,     0,     0,
      35,    36,     0,   438,   213,    25,    26,    27,     0,     0,
       0,     0,   521,   457,   163,     0,  -352,   213,     0,   522,
       0,   437,     0,    37,     7,     0,     0,    38,   164,   529,
       0,     7,   905,     0,   203,   844,     0,    69,   845,     0,
       0,     0,     0,   168,    37,    35,    36,   349,   165,     0,
       0,   538,   539,   540,   541,   542,   166,     0,   266,   167,
       0,     0,     0,     0,   168,   403,     0,     0,   169,     0,
     176,     0,   403,     0,     0,   906,     0,   907,     0,     0,
       0,     0,     0,   562,     0,     0,     0,     0,   173,    37,
      80,    81,    82,   165,     0,    84,     0,    86,    87,    88,
       0,   166,   564,   566,   434,     0,     0,   571,   579,   168,
     586,     0,  1426,   169,    35,    36,   997,   818,     0,     0,
       0,    35,    36,     0,     0,   353,   320,     0,     0,   818,
       0,  1446,     0,     0,     0,    25,    26,    27,     0,     0,
       0,   619,     0,   353,   163,   353,     0,     0,     0,   353,
     320,   353,   353,     0,     0,     7,     0,     0,    37,    25,
      26,    27,   165,     0,   908,    37,   457,  1462,   163,   165,
     251,     0,     0,   252,     0,     0,  1426,   251,   168,     0,
     252,     0,   169,   257,     0,   168,     0,     0,     0,   169,
     590,  1169,     0,   213,     0,    57,   347,     0,     0,    25,
      26,    27,     0,     0,   843,    25,    26,    27,   591,     0,
       0,     0,     0,   940,   163,     0,     0,   818,     0,     0,
     353,   818,     0,   353,   678,     0,     0,     0,    57,     7,
       0,  1002,     0,     0,  1003,   619,   564,   566,   571,   168,
       0,   457,     0,     0,   940,    35,    36,   213,     0,     0,
       0,     0,     0,   392,   738,   856,     7,     0,   857,     0,
     392,     0,     0,   168,   179,     0,     0,     0,     0,     0,
     461,     0,     0,     0,     0,     0,   213,     0,   614,    25,
      26,    27,   900,   182,   392,     0,     0,     0,     0,    37,
       0,     0,     0,    38,     0,     0,     0,   461,     0,     0,
     353,   844,     0,     0,   923,   843,    25,    26,    27,   168,
       0,     0,     0,   349,     0,   818,     0,     0,     7,    35,
      36,     0,     0,   353,   353,   721,   722,   723,   724,   725,
     726,   727,   728,   729,   730,     0,   816,     0,     0,     0,
     213,     0,   257,     0,     0,   213,    35,    36,     0,     0,
       0,   809,     0,   317,   814,     7,    57,     0,     0,   347,
       0,   983,     0,    37,   818,     0,     0,    38,    25,    26,
      27,     0,   940,   940,     0,   686,   619,   163,   687,    57,
       7,   940,   213,   168,   860,     0,     0,   349,     0,     0,
      37,     0,   182,     0,    38,     0,   461,     0,     0,  1259,
       0,     0,   844,     0,   463,   923,     0,     0,    35,    36,
     168,     0,     0,   438,   349,   438,     0,     0,   308,     7,
       0,   461,     0,     0,     0,   344,   182,     0,     0,     0,
       0,   437,     0,   437,     0,     0,     7,   816,     0,  1277,
       0,     0,     0,   213,     0,    35,    36,   182,   619,     7,
       0,   860,    37,     0,   809,   814,    38,     0,     0,     0,
     160,     0,   353,     0,   856,   353,     0,   857,     0,     0,
      35,    36,   168,     0,   162,     0,   349,   461,   163,     0,
       0,     0,     0,     0,     0,   257,    25,    26,    27,    37,
     461,     0,     0,    38,     0,     0,     0,     0,   682,     0,
     182,     0,     0,     0,  1301,  1302,     0,  1303,     0,    35,
      36,     0,  1043,   349,    37,     0,     0,     0,    38,   265,
       0,     0,     0,     0,     0,     0,    35,    36,   940,   920,
       0,     0,     0,     0,   370,     0,     0,   164,   349,    35,
      36,   175,     0,     0,     0,   175,     0,   940,  1332,   491,
       0,     0,     7,    37,   257,     0,   503,   165,   505,   506,
     507,   508,   509,   510,     0,   166,     0,     0,   167,     0,
      37,     0,   213,   168,    38,   257,     0,   169,     0,     0,
     816,   182,   856,    37,   619,   857,     7,    38,     7,     0,
     168,     0,   816,   347,   349,     0,   182,     0,     0,     0,
       0,   367,   575,   508,    57,    57,     0,   349,     0,     0,
    1013,   163,   860,     0,     0,     0,     0,   182,   182,     0,
       0,   182,     0,     0,   344,     0,     0,   403,   344,   160,
    1291,     0,     0,     0,     0,     0,     0,   149,     0,     0,
       0,     0,    35,    36,     0,  1259,     0,   163,     0,     0,
       0,     0,   707,     0,   392,     0,     0,     0,     0,   175,
       0,   213,     0,     0,   351,   356,     0,     0,  1195,  1196,
    1198,     0,     0,     0,   372,   376,    35,    36,    35,    36,
     816,     0,  1332,     0,   816,     0,    37,     0,     0,     0,
      38,     0,     0,     0,     0,   257,    57,     0,   368,     0,
      57,   369,  1013,     0,     0,     0,   370,     0,     0,     0,
     349,     0,     0,     0,   257,     0,     7,     0,     0,     0,
      37,     0,    37,     0,   165,     0,   165,   176,    57,    57,
      57,     0,   251,     0,   569,   252,     0,   570,   175,     0,
     168,     0,   370,     0,   169,   173,   169,     0,   719,     0,
     257,     0,     0,     0,     0,     0,    57,   347,     0,   257,
       0,     0,     0,   619,   619,   367,     0,   860,     0,     0,
       0,     0,   213,     0,   308,   163,     0,     0,   816,   750,
     752,   753,   754,   755,     0,   756,   758,   760,   762,   764,
     765,   766,   767,   769,   771,   773,   775,   777,   779,   781,
     783,   785,   787,   789,   791,   175,    35,    36,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   351,
     356,     0,     0,     7,   372,     0,     0,   816,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   819,
    1236,     0,     0,   175,     0,     0,     0,     0,     0,   182,
      37,     0,     0,   344,    38,     0,     0,     0,  1319,   182,
     182,     0,   368,     0,   461,   661,   605,   609,     7,     0,
     370,     0,   683,     0,   349,     7,   618,     0,     0,     0,
       0,     0,     7,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     8,     9,    10,    11,    12,    13,    14,
      15,  1270,    17,  1271,    19,    20,    21,    22,    23,     0,
       0,     0,     0,    35,    36,     0,   347,     0,    25,    26,
      27,    28,    29,   478,   149,   619,   182,     0,   860,     0,
     860,     0,   356,     0,   163,  1319,   372,   182,    30,    31,
      32,     0,     0,     0,     0,     0,     0,     7,     0,     0,
       0,     0,     0,     0,     0,    33,    34,    37,    35,    36,
       0,    38,     0,     0,     0,    35,    36,     0,     0,     0,
       0,     0,    35,    36,     0,     0,   350,   355,     0,     0,
       0,   349,     7,     0,     0,     0,   371,   375,   403,     0,
       0,  1424,     0,   966,   970,   971,   973,   771,   777,   787,
       0,   981,    37,   982,     7,     0,    38,  1272,     0,    37,
       0,     0,     0,    38,     0,     0,    37,     0,     0,     0,
     165,   569,     0,  1352,   825,     0,  1273,     0,   251,   370,
       0,   252,     0,   349,     0,     0,   168,    35,    36,     0,
     169,     0,   182,     0,     0,   461,     0,     0,     0,   182,
       0,     0,     0,   852,     0,   182,     0,     0,   351,   356,
     372,   350,   464,     0,     0,     0,   375,   605,   609,     0,
       0,     0,    35,    36,     0,     0,     0,   372,   376,     0,
       0,    37,   351,   356,   372,   165,     0,   182,     0,     0,
       0,     0,     0,   251,    35,    36,   252,     0,     0,     0,
       0,   168,     0,     0,     0,   169,     0,     0,     0,     0,
       0,   847,  1399,     0,     0,   457,    37,     0,     0,   859,
     165,     0,     0,     0,     0,     0,     7,     0,   251,     0,
       0,   252,     0,    25,    26,    27,   168,     0,    37,     0,
     169,     0,    38,     0,     0,     0,     0,     0,   175,     0,
     175,     0,     0,     0,     0,   182,     0,     0,   588,   609,
       0,     0,   349,   690,   592,     0,     0,   461,     0,     0,
       0,     0,   691,   692,   693,  1024,   694,   602,   604,   608,
       7,     0,     0,   203,     0,     0,     0,     0,   617,     0,
       0,  1070,     0,     0,   277,   278,   279,   280,   281,   282,
     283,   284,   285,   286,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  1090,   182,  1088,    35,    36,     0,     0,
       0,     0,     0,     0,     0,   182,     0,     0,     0,   695,
     182,     0,   696,   182,     0,     0,  1150,  1151,     0,  1152,
       0,     0,   182,     0,   464,     0,   182,     0,  1158,   182,
       0,  1159,     0,   182,     0,     0,     0,     0,  1091,  1092,
      37,  1093,     0,     0,    38,     0,     0,     0,     0,     0,
      35,    36,   588,   592,     0,     0,     0,   602,   604,   684,
       0,     0,   617,     0,   349,     0,     0,   330,   331,     0,
       0,     7,     0,     0,     0,     0,     0,   609,     0,     0,
       0,     0,   182,     0,     0,     0,     0,     0,     0,     0,
     847,     0,     0,     0,   372,   308,     0,     0,     0,   618,
       0,     0,     0,   609,   517,   518,   519,   520,   521,     0,
       0,     7,   320,     0,     0,   522,   523,     0,     0,   524,
     525,   526,   527,   528,     0,   529,   530,     0,     0,     0,
     163,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     531,   532,   533,   534,   535,   536,   537,   538,   539,   540,
     541,   542,   320,     0,     0,     0,     0,     0,     0,     0,
     149,    35,    36,     0,     0,     0,     0,     0,     0,     0,
     163,     0,     0,     0,   823,   824,   826,     0,     0,     0,
       0,     0,     0,   182,     0,   182,     0,     0,   182,     0,
       0,   182,     0,   839,     0,  1281,  1282,   840,     0,     0,
       0,    35,    36,   846,   850,    37,   853,     0,     0,    38,
       0,   858,     0,     0,     0,     0,     0,   560,     0,     0,
     561,     0,     0,     0,     0,   168,     8,     9,    10,    11,
      12,    13,    14,    15,     0,    17,     0,    19,    20,    21,
      22,    23,   175,   517,   518,    37,     0,   521,     0,    38,
       0,   684,     0,     0,   522,     0,     0,   569,   524,   525,
     799,     0,   528,     0,   529,   370,   823,   824,   826,     0,
       0,     0,   839,   840,     0,   846,     0,   853,   858,   847,
       0,     0,   859,     0,   536,   537,   538,   539,   540,   541,
     542,     0,     0,  1335,  1338,  1339,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   924,     0,     7,
       0,     0,   203,   273,     0,     0,     0,   274,   275,   276,
       0,     0,     0,   277,   278,   279,   280,   281,   282,   283,
     284,   285,   286,     0,     8,     9,    10,    11,    12,    13,
      14,    15,    16,    17,    18,    19,    20,    21,    22,    23,
     287,     0,     0,     0,     0,  1235,     0,     0,     0,    25,
      26,    27,    28,    29,     0,   288,   289,   521,   925,     0,
       0,     0,     0,     0,   522,     0,     0,     0,     0,    30,
      31,    32,   528,     0,   529,     0,     0,     0,     0,     0,
       0,     0,     0,  1401,     0,     0,    33,     0,   290,    35,
      36,     0,   291,     0,   536,   537,   538,   539,   540,   541,
     542,     0,     0,     0,     0,  1009,   330,   331,     0,     0,
       0,     0,     0,   292,     0,     0,   293,     0,     0,   294,
       0,   295,     0,  1022,     0,  1025,     0,     0,     0,  1026,
     847,  1027,  1028,    37,     0,     0,     0,    38,     0,     0,
       0,     0,     0,     0,  1445,     0,     0,     0,   296,     0,
       0,   297,   298,   299,  1087,     0,     7,   300,   301,   203,
     273,     0,     0,     0,   274,   275,   276,     0,     0,     0,
     277,   278,   279,   280,   281,   282,   283,   284,   285,   286,
       0,     8,     9,    10,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,    23,   287,     0,     0,
    1009,     0,   329,  1025,  1314,     0,    25,    26,    27,    28,
      29,     0,   288,   289,   517,   518,   519,   520,   521,     0,
       0,     0,     0,     0,     0,   522,    30,    31,    32,   524,
     525,   526,   527,   528,     0,   529,     0,     0,     0,     0,
       0,     0,     0,    33,     0,   290,    35,    36,     0,   291,
     531,   532,   533,   534,   535,   536,   537,   538,   539,   540,
     541,   542,     0,   330,   331,     0,     0,     0,     0,     0,
     292,     0,     0,   293,     0,     0,   294,     0,   295,     0,
     617,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      37,     0,     0,     0,    38,     0,     0,     0,     0,     0,
       0,     0,     0,  1177,  1178,   296,     0,     0,   297,   298,
     299,   716,     0,     7,   300,   301,   203,   273,     0,     0,
       0,   274,   275,   276,   717,     0,     0,   277,   278,   279,
     280,   281,   282,   283,   284,   285,   286,     0,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,   287,     0,     0,     0,     0,     0,
       0,     0,     0,    25,    26,    27,    28,    29,     0,   288,
     289,     0,     0,     0,     0,     0,     0,     0,   517,   518,
     519,   520,   521,    30,    31,    32,     0,     0,     0,   522,
       0,     0,     0,   524,   525,   526,   527,   528,     0,   529,
      33,     0,   290,    35,    36,     0,   291,     0,     0,    25,
      26,    27,     0,     0,   689,   532,   533,   534,   535,   536,
     537,   538,   539,   540,   541,   542,     0,   292,     0,     0,
     293,     0,     0,   294,     0,   295,     0,     0,     0,   690,
       0,     0,   846,     0,     0,   858,     0,    37,   691,   692,
     693,    38,   694,     0,     0,   732,   733,     0,  1336,     0,
       7,     0,   296,   203,   273,   297,   298,   299,   274,   275,
     276,   300,   301,     0,   277,   278,   279,   280,   281,   282,
     283,   284,   285,   286,     0,     8,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      23,   287,     0,     0,     0,   695,     0,     0,   696,     0,
      25,    26,    27,    28,    29,     0,   288,   289,     0,   734,
       0,     0,   517,   518,   519,   520,   521,     0,     0,     0,
      30,    31,    32,   522,   523,     0,     0,   524,   525,   526,
     527,   528,     0,   529,   530,     0,     0,    33,     0,   290,
      35,    36,     0,   291,     0,     0,     0,     0,   531,   735,
     533,   534,   736,   536,   537,   538,   539,   737,   541,   542,
       0,     0,     0,     0,   292,     0,     0,   293,     0,     0,
     294,     0,   295,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    37,     0,     0,  1101,    38,  -308,
      65,     0,     0,     0,    66,    67,    68,     0,     0,   296,
       0,     0,   297,   298,   299,     0,     0,     0,   300,   301,
       0,     0,     0,    69,  -308,  -308,  -308,  -308,  -308,  -308,
    -308,  -308,  -308,  -308,  -308,  -308,  -308,  -308,  -308,  -308,
       0,     0,     0,  1102,    71,     0,  -247,     0,     0,  -308,
    -308,  -308,  -308,  -308,     0,     0,     0,     0,     0,     0,
       0,     0,    73,    74,    75,  1103,    77,    78,    79,  -308,
    -308,  -308,  1104,  1105,  1106,     0,    80,    81,    82,     0,
      83,    84,    85,    86,    87,    88,  -308,  -308,     0,  -308,
    -308,     0,     0,    89,     0,     0,     0,    93,    94,    95,
      96,    97,    98,    99,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   100,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   101,     0,  -308,     0,     0,   102,  -308,  -308,     0,
       0,     0,  1107,     0,     7,     0,     0,   203,   273,     0,
       0,     0,   274,   275,   276,     0,     0,  -308,   277,   278,
     279,   280,   281,   282,   283,   284,   285,   286,     0,     8,
       9,    10,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,   287,     0,     0,     0,     0,
     329,     0,     0,     0,    25,    26,    27,    28,    29,     0,
     288,   289,   517,   518,     0,   520,   521,     0,     0,     0,
       0,     0,     0,   522,    30,    31,    32,   524,   525,   526,
     527,   528,     0,   529,     0,     0,     0,     0,     0,     0,
       0,    33,     0,   290,    35,    36,     0,   291,     0,     0,
     533,   534,   535,   536,   537,   538,   539,   540,   541,   542,
       0,   330,   331,     0,     0,     0,     0,     0,   292,     0,
       0,   293,     0,     0,   294,     0,   295,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    37,     0,
       0,     0,    38,     0,     0,     0,   965,     0,     0,     0,
       0,     7,     0,   296,   203,   273,   297,   298,   299,   274,
     275,   276,   300,   301,     0,   277,   278,   279,   280,   281,
     282,   283,   284,   285,   286,     0,     8,     9,    10,    11,
      12,    13,    14,    15,    16,    17,    18,    19,    20,    21,
      22,    23,   287,     0,     0,     0,     0,     0,     0,     0,
      24,    25,    26,    27,    28,    29,     0,   288,   289,     0,
       0,     0,     0,   517,   518,   519,   520,   521,     0,     0,
       0,    30,    31,    32,   522,   523,     0,     0,   524,   525,
     526,   527,   528,     0,   529,   530,     0,     0,    33,    34,
     290,    35,    36,     0,   291,     0,     0,     0,     0,   531,
     532,   533,   534,   535,   536,   537,   538,   539,   540,   541,
     542,     0,     0,     0,     0,   292,     0,     0,   293,     0,
       0,   294,     0,   295,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    37,     0,     0,     0,    38,
       0,     0,     0,     0,  1145,     0,     0,     0,     7,     0,
     296,   203,   273,   297,   298,   299,   274,   275,   276,   300,
     301,     0,   277,   278,   279,   280,   281,   282,   283,   284,
     285,   286,     0,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,   287,
       0,     0,     0,     0,     0,     0,     0,     0,    25,    26,
      27,    28,    29,     0,   288,   289,     0,     0,   339,     0,
       0,   517,   518,   519,   520,   521,     0,     0,    30,    31,
      32,     0,   522,   523,     0,   340,   524,   525,   526,   527,
     528,     0,   529,   530,     0,    33,     0,   290,    35,    36,
       0,   291,     0,     0,     0,     0,     0,   531,   532,   533,
     534,   535,   536,   537,   538,   539,   540,   541,   542,     0,
       0,     0,   292,     0,     0,   293,     0,     0,   294,     0,
     295,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    37,     0,     0,     0,    38,     0,     0,     0,
       0,  1149,     0,     0,     0,     7,     0,   296,   203,   273,
     297,   298,   341,   274,   275,   276,   300,   301,     0,   277,
     278,   279,   280,   281,   282,   283,   284,   285,   286,     0,
       8,     9,    10,    11,    12,    13,    14,    15,    16,    17,
      18,    19,    20,    21,    22,    23,   287,     0,     0,     0,
       0,     0,     0,     0,     0,    25,    26,    27,    28,    29,
       0,   288,   289,     0,     0,   596,     0,     0,   517,   518,
     519,   520,   521,     0,     0,    30,    31,    32,     0,   522,
     523,     0,   340,   524,   525,   526,   527,   528,     0,   529,
     530,     0,    33,     0,   290,    35,    36,     0,   291,     0,
       0,     0,     0,     0,   531,   532,   533,   534,   535,   536,
     537,   538,   539,   540,   541,   542,     0,     0,     0,   292,
       0,     0,   293,     0,     0,   294,     0,   295,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    37,
       0,     0,     0,    38,     0,     0,     0,     0,  1156,     0,
       0,     0,     7,     0,   296,   203,   273,   297,   298,   341,
     274,   275,   276,   300,   301,     0,   277,   278,   279,   280,
     281,   282,   283,   284,   285,   286,     0,     8,     9,    10,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    23,   287,     0,     0,     0,     0,     0,     0,
       0,     0,    25,    26,    27,    28,    29,     0,   288,   289,
       0,     0,   600,     0,     0,   517,   518,   519,   520,   521,
       0,     0,    30,    31,    32,     0,   522,   523,     0,   340,
     524,   525,   526,   527,   528,     0,   529,   530,     0,    33,
       0,   290,    35,    36,     0,   291,     0,     0,     0,     0,
       0,   531,   532,   533,   534,   535,   536,   537,   538,   539,
     540,   541,   542,     0,     0,     0,   292,     0,     0,   293,
       0,     0,   294,     0,   295,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    37,     0,     0,     0,
      38,     0,     0,     0,     0,     0,     0,     0,     0,     7,
       0,   296,   203,   273,   297,   298,   341,   274,   275,   276,
     300,   301,     0,   277,   278,   279,   280,   281,   282,   283,
     284,   285,   286,     0,     8,     9,    10,    11,    12,    13,
      14,    15,    16,    17,    18,    19,    20,    21,    22,    23,
     287,     0,     0,     0,     0,     0,     0,     0,     0,    25,
      26,    27,    28,    29,     0,   288,   289,   517,   518,     0,
     520,   521,     0,     0,     0,     0,     0,     0,   522,    30,
      31,    32,   524,   525,   526,   527,   528,     0,   529,     0,
       0,     0,     0,     0,     0,     0,    33,     0,   290,    35,
      36,     0,   291,     0,     0,     0,   534,   535,   536,   537,
     538,   539,   540,   541,   542,     0,   330,   331,     0,     0,
       0,     0,     0,   292,     0,     0,   293,     0,     0,   294,
       0,   295,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    37,     0,     0,     0,    38,     0,     0,
       0,     0,  1224,     0,     0,     0,     7,     0,   296,   203,
     273,   297,   298,   299,   274,   275,   276,   300,   301,     0,
     277,   278,   279,   280,   281,   282,   283,   284,   285,   286,
       0,     8,     9,    10,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,    23,   287,     0,     0,
       0,     0,     0,     0,     0,     0,    25,    26,    27,    28,
      29,     0,   288,   289,     0,     0,   831,     0,     0,   517,
     518,   519,   520,   521,     0,     0,    30,    31,    32,     0,
     522,   523,     0,   340,   524,   525,   526,   527,   528,     0,
     529,   530,     0,    33,     0,   290,    35,    36,     0,   291,
       0,     0,     0,     0,     0,   531,   532,   533,   534,   535,
     536,   537,   538,   539,   540,   541,   542,     0,     0,     0,
     292,     0,     0,   293,     0,     0,   294,     0,   295,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      37,     0,     0,     0,    38,     0,     0,     0,  1283,     0,
       0,     0,     0,     7,     0,   296,   203,   273,   297,   298,
     341,   274,   275,   276,   300,   301,     0,   277,   278,   279,
     280,   281,   282,   283,   284,   285,   286,     0,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,   287,   974,     0,     0,     0,     0,
       0,     0,   770,    25,    26,    27,    28,    29,     0,   288,
     289,     0,     0,     0,     0,   517,   518,   519,   520,   521,
       0,     0,     0,    30,    31,    32,   522,   523,     0,     0,
     524,   525,   526,   527,   528,     0,   529,   530,     0,     0,
      33,     0,   290,    35,    36,     0,   291,     0,     0,     0,
       0,   531,   532,   533,   534,   535,   536,   537,   538,   539,
     540,   541,   542,     0,     0,     0,     0,   292,     0,     0,
     293,     0,     0,   294,     0,   295,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    37,     0,     0,
       0,    38,     0,     0,     0,  1386,     0,     0,     0,     0,
       7,     0,   296,   203,   273,   297,   298,   299,   274,   275,
     276,   300,   301,     0,   277,   278,   279,   280,   281,   282,
     283,   284,   285,   286,     0,     8,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      23,   287,   975,     0,     0,     0,     0,     0,     0,   776,
      25,    26,    27,    28,    29,     0,   288,   289,     0,     0,
       0,     0,   517,   518,   519,   520,   521,     0,     0,     0,
      30,    31,    32,   522,   523,     0,     0,   524,   525,   526,
     527,   528,     0,   529,   530,     0,     0,    33,     0,   290,
      35,    36,     0,   291,     0,     0,     0,     0,   531,   532,
     533,   534,   535,   536,   537,   538,   539,   540,   541,   542,
       0,     0,     0,     0,   292,     0,     0,   293,     0,     0,
     294,     0,   295,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    37,     0,     0,     0,    38,     0,
       0,     0,     0,     0,     0,     0,     0,     7,     0,   296,
     203,   273,   297,   298,   299,   274,   275,   276,   300,   301,
       0,   277,   278,   279,   280,   281,   282,   283,   284,   285,
     286,     0,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    23,   287,     0,
       0,     0,     0,     0,     0,     0,   490,    25,    26,    27,
      28,    29,     0,   288,   289,     0,     0,     0,     0,   517,
     518,   519,   520,   521,     0,     0,     0,    30,    31,    32,
     522,   523,     0,     0,   524,   525,   526,   527,   528,     0,
     529,   530,     0,     0,    33,     0,   290,    35,    36,     0,
     291,     0,     0,     0,     0,   531,   532,   533,   534,   535,
     536,   537,   538,   539,   540,   541,   542,     0,     0,     0,
       0,   292,     0,     0,   293,     0,     0,   294,     0,   295,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    37,     0,     0,     0,    38,     0,     0,     0,     0,
       0,     0,     0,     0,     7,     0,   296,   203,   273,   297,
     298,   299,   274,   275,   276,   300,   301,     0,   277,   278,
     279,   280,   281,   282,   283,   284,   285,   286,     0,     8,
       9,    10,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,   287,     0,     0,     0,     0,
       0,     0,     0,   749,    25,    26,    27,    28,    29,     0,
     288,   289,   517,   518,     0,   520,   521,     0,     0,     0,
       0,     0,     0,   522,    30,    31,    32,   524,   525,   526,
     527,   528,     0,   529,     0,     0,     0,     0,     0,     0,
       0,    33,     0,   290,    35,    36,     0,   291,     0,     0,
       0,     0,   535,   536,   537,   538,   539,   540,   541,   542,
       0,     0,     0,     0,     0,     0,     0,     0,   292,     0,
       0,   293,     0,     0,   294,     0,   295,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    37,     0,
       0,     0,    38,     0,     0,     0,     0,     0,     0,     0,
       0,     7,     0,   296,   203,   273,   297,   298,   299,   274,
     275,   276,   300,   301,     0,   277,   278,   279,   280,   281,
     282,   283,   284,   285,   286,     0,     8,     9,    10,    11,
      12,    13,    14,    15,    16,    17,    18,    19,    20,    21,
      22,    23,   287,     0,     0,     0,     0,     0,     0,     0,
     751,    25,    26,    27,    28,    29,     0,   288,   289,   517,
     518,     0,     0,   521,     0,     0,     0,     0,     0,     0,
     522,    30,    31,    32,   524,   525,   526,   527,   528,     0,
     529,     0,     0,     0,     0,     0,     0,     0,    33,     0,
     290,    35,    36,     0,   291,     0,     0,     0,     0,     0,
     536,   537,   538,   539,   540,   541,   542,     0,     0,     0,
       0,     0,     0,     0,     0,   292,     0,     0,   293,     0,
       0,   294,     0,   295,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    37,     0,     0,     0,    38,
       0,     0,     0,     0,     0,     0,     0,     0,     7,     0,
     296,   203,   273,   297,   298,   299,   274,   275,   276,   300,
     301,     0,   277,   278,   279,   280,   281,   282,   283,   284,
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
       0,     0,    37,     0,     0,     0,    38,     0,     0,     0,
       0,     0,     0,     0,     0,     7,     0,   296,   203,   273,
     297,   298,   299,   274,   275,   276,   300,   301,     0,   277,
     278,   279,   280,   281,   282,   283,   284,   285,   286,     0,
       8,     9,    10,    11,    12,    13,    14,    15,    16,    17,
      18,    19,    20,    21,    22,    23,   287,     0,     0,     0,
       0,     0,     0,     0,   759,    25,    26,    27,    28,    29,
       0,   288,   289,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    30,    31,    32,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    33,     0,   290,    35,    36,     0,   291,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   292,
       0,     0,   293,     0,     0,   294,     0,   295,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    37,
       0,     0,     0,    38,     0,     0,     0,     0,     0,     0,
       0,     0,     7,     0,   296,   203,   273,   297,   298,   299,
     274,   275,   276,   300,   301,     0,   277,   278,   279,   280,
     281,   282,   283,   284,   285,   286,     0,     8,     9,    10,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    23,   287,     0,     0,     0,     0,     0,     0,
       0,   761,    25,    26,    27,    28,    29,     0,   288,   289,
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
     300,   301,     0,   277,   278,   279,   280,   281,   282,   283,
     284,   285,   286,     0,     8,     9,    10,    11,    12,    13,
      14,    15,    16,    17,    18,    19,    20,    21,    22,    23,
     287,     0,     0,     0,     0,     0,     0,     0,   763,    25,
      26,    27,    28,    29,     0,   288,   289,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    30,
      31,    32,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    33,     0,   290,    35,
      36,     0,   291,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   292,     0,     0,   293,     0,     0,   294,
       0,   295,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    37,     0,     0,     0,    38,     0,     0,
       0,     0,     0,     0,     0,     0,     7,     0,   296,   203,
     273,   297,   298,   299,   274,   275,   276,   300,   301,     0,
     277,   278,   279,   280,   281,   282,   283,   284,   285,   286,
       0,     8,     9,    10,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,    23,   287,     0,     0,
       0,     0,     0,     0,     0,   768,    25,    26,    27,    28,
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
     299,   274,   275,   276,   300,   301,     0,   277,   278,   279,
     280,   281,   282,   283,   284,   285,   286,     0,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,   287,     0,     0,     0,     0,     0,
       0,     0,   770,    25,    26,    27,    28,    29,     0,   288,
     289,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    30,    31,    32,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      33,     0,   290,    35,    36,     0,   291,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   292,     0,     0,
     293,     0,     0,   294,     0,   295,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    37,     0,     0,
       0,    38,     0,     0,     0,     0,     0,     0,     0,     0,
       7,     0,   296,   203,   273,   297,   298,   299,   274,   275,
     276,   300,   301,     0,   277,   278,   279,   280,   281,   282,
     283,   284,   285,   286,     0,     8,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      23,   287,     0,     0,     0,     0,     0,     0,     0,   772,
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
       0,   277,   278,   279,   280,   281,   282,   283,   284,   285,
     286,     0,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    23,   287,     0,
       0,     0,     0,     0,     0,     0,   774,    25,    26,    27,
      28,    29,     0,   288,   289,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    30,    31,    32,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    33,     0,   290,    35,    36,     0,
     291,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   292,     0,     0,   293,     0,     0,   294,     0,   295,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    37,     0,     0,     0,    38,     0,     0,     0,     0,
       0,     0,     0,     0,     7,     0,   296,   203,   273,   297,
     298,   299,   274,   275,   276,   300,   301,     0,   277,   278,
     279,   280,   281,   282,   283,   284,   285,   286,     0,     8,
       9,    10,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,   287,     0,     0,     0,     0,
       0,     0,     0,   776,    25,    26,    27,    28,    29,     0,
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
     275,   276,   300,   301,     0,   277,   278,   279,   280,   281,
     282,   283,   284,   285,   286,     0,     8,     9,    10,    11,
      12,    13,    14,    15,    16,    17,    18,    19,    20,    21,
      22,    23,   287,     0,     0,     0,     0,     0,     0,     0,
     778,    25,    26,    27,    28,    29,     0,   288,   289,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    30,    31,    32,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    33,     0,
     290,    35,    36,     0,   291,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   292,     0,     0,   293,     0,
       0,   294,     0,   295,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    37,     0,     0,     0,    38,
       0,     0,     0,     0,     0,     0,     0,     0,     7,     0,
     296,   203,   273,   297,   298,   299,   274,   275,   276,   300,
     301,     0,   277,   278,   279,   280,   281,   282,   283,   284,
     285,   286,     0,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,   287,
       0,     0,     0,     0,     0,     0,     0,   780,    25,    26,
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
     297,   298,   299,   274,   275,   276,   300,   301,     0,   277,
     278,   279,   280,   281,   282,   283,   284,   285,   286,     0,
       8,     9,    10,    11,    12,    13,    14,    15,    16,    17,
      18,    19,    20,    21,    22,    23,   287,     0,     0,     0,
       0,     0,     0,     0,   782,    25,    26,    27,    28,    29,
       0,   288,   289,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    30,    31,    32,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    33,     0,   290,    35,    36,     0,   291,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   292,
       0,     0,   293,     0,     0,   294,     0,   295,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    37,
       0,     0,     0,    38,     0,     0,     0,     0,     0,     0,
       0,     0,     7,     0,   296,   203,   273,   297,   298,   299,
     274,   275,   276,   300,   301,     0,   277,   278,   279,   280,
     281,   282,   283,   284,   285,   286,     0,     8,     9,    10,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    23,   287,     0,     0,     0,     0,     0,     0,
       0,   784,    25,    26,    27,    28,    29,     0,   288,   289,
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
     300,   301,     0,   277,   278,   279,   280,   281,   282,   283,
     284,   285,   286,     0,     8,     9,    10,    11,    12,    13,
      14,    15,    16,    17,    18,    19,    20,    21,    22,    23,
     287,     0,     0,     0,     0,     0,     0,     0,   786,    25,
      26,    27,    28,    29,     0,   288,   289,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    30,
      31,    32,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    33,     0,   290,    35,
      36,     0,   291,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   292,     0,     0,   293,     0,     0,   294,
       0,   295,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    37,     0,     0,     0,    38,     0,     0,
       0,     0,     0,     0,     0,     0,     7,     0,   296,   203,
     273,   297,   298,   299,   274,   275,   276,   300,   301,     0,
     277,   278,   279,   280,   281,   282,   283,   284,   285,   286,
       0,     8,     9,    10,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,    23,   287,     0,     0,
       0,     0,     0,     0,     0,   788,    25,    26,    27,    28,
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
     299,   274,   275,   276,   300,   301,     0,   277,   278,   279,
     280,   281,   282,   283,   284,   285,   286,     0,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,   287,     0,     0,     0,     0,     0,
       0,     0,   790,    25,    26,    27,    28,    29,     0,   288,
     289,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    30,    31,    32,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      33,     0,   290,    35,    36,     0,   291,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   292,     0,     0,
     293,     0,     0,   294,     0,   295,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    37,     0,     0,
       0,    38,     0,     0,     0,     0,     0,     0,     0,     0,
       7,     0,   296,   203,   273,   297,   298,   299,   274,   275,
     276,   300,   301,     0,   277,   278,   279,   280,   281,   282,
     283,   284,   285,   286,     0,     8,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      23,   287,     0,     0,     0,     0,     0,     0,     0,   972,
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
       0,   277,   278,   279,   280,   281,   282,   283,   284,   285,
     286,     0,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    23,   287,     0,
       0,     0,     0,     0,     0,     0,   980,    25,    26,    27,
      28,    29,     0,   288,   289,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    30,    31,    32,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    33,     0,   290,    35,    36,     0,
     291,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   292,     0,     0,   293,     0,     0,   294,     0,   295,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    37,     0,     0,     0,    38,     0,     0,     0,     0,
       0,     0,     0,     0,     7,     0,   296,   203,   273,   297,
     298,   299,   274,   275,   276,   300,   301,     0,   277,   278,
     279,   280,   281,   282,   283,   284,   285,   286,     0,     8,
       9,    10,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,   287,     0,     0,     0,     0,
       0,     0,     0,     0,    25,    26,    27,    28,    29,     0,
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
     275,   276,   300,   301,     0,   277,   278,   279,   280,   281,
     282,   283,   284,   285,   286,     0,     8,     9,    10,    11,
      12,    13,    14,    15,    16,    17,    18,    19,    20,    21,
      22,    23,   287,     0,     0,     0,     0,     0,     0,   967,
       0,    25,    26,    27,    28,    29,     0,   288,   289,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    30,    31,    32,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    33,     0,
     290,    35,    36,     0,   291,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   292,     0,     0,   293,     0,
       0,   294,     0,   295,   968,     0,     0,     0,     0,     0,
     969,     0,     0,     0,     0,    37,     0,     0,     0,    38,
       0,     0,     0,     0,     0,     0,     0,     7,     0,     0,
     203,   273,     0,     0,     0,   274,   275,   276,     0,   300,
     301,   277,   278,   279,   280,   281,   282,   283,   284,   285,
     286,     0,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    23,   287,     0,
       0,     0,     0,     0,     0,     0,   786,    25,    26,    27,
      28,    29,     0,   288,   289,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    30,    31,    32,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    33,     0,   290,    35,    36,  1079,
     291,     0,     0,     0,     0,     0,     0,     0,    25,    26,
      27,     0,     0,  1080,     0,     0,     0,     0,     0,     0,
       0,   292,     0,     0,   293,     0,     0,   294,     0,   295,
       0,     0,     0,     0,     0,     0,     0,     0,   690,     0,
       0,    37,     7,     0,     0,    38,     0,   691,   692,   693,
       0,  1081,     0,     0,     0,     0,     0,     0,     0,   297,
     298,     0,     0,     0,     0,   300,   301,     8,     9,    10,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    23,   320,     0,     0,     0,  1082,     0,     0,
       0,    24,    25,    26,    27,    28,    29,     0,     0,     0,
       0,   163,     0,     0,   695,     0,     0,   696,     0,     0,
       0,     7,    30,    31,    32,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    33,
      34,     0,    35,    36,     0,     0,     8,     9,    10,    11,
      12,    13,    14,    15,    16,    17,    18,    19,    20,    21,
      22,    23,   320,     0,     0,     0,     0,     0,     0,     0,
      24,    25,    26,    27,    28,    29,     0,     0,     0,     0,
     163,     0,     0,     0,     0,     0,    37,     0,     0,     0,
      38,    30,    31,    32,     0,    39,     0,     0,   321,     0,
       0,   322,     0,     0,     0,     0,   168,     0,    33,    34,
       0,    35,    36,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     7,     0,     0,     0,    37,     0,     0,     0,    38,
       0,     0,     0,     0,    39,     0,     0,   560,     0,     0,
     561,     0,     0,     0,     0,   168,     8,     9,    10,    11,
      12,    13,    14,    15,    16,    17,    18,    19,    20,    21,
      22,    23,   320,     0,     0,     0,     0,     0,     0,     0,
      24,    25,    26,    27,    28,    29,     0,     0,     0,     0,
     163,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       7,    30,    31,    32,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    33,    34,
       0,    35,    36,     0,     0,     8,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      23,     0,     0,     0,     0,     0,     0,     0,     0,    24,
      25,    26,    27,    28,    29,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    37,     0,     0,     0,    38,
      30,    31,    32,     0,    39,     0,     0,   584,     0,     0,
     585,     0,     0,     0,     0,   168,     0,    33,    34,     0,
      35,    36,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       7,     0,     0,     0,    37,     0,     0,     0,    38,     0,
       0,     0,     0,    39,     0,     0,   455,     0,     0,   456,
       0,     0,     0,     0,   168,     8,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      23,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      25,    26,    27,    28,    29,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      30,    31,    32,     0,     0,    -2,    64,   577,  -308,    65,
       0,     0,     0,    66,    67,    68,     0,    33,     0,     0,
      35,    36,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    69,  -308,  -308,  -308,  -308,  -308,  -308,  -308,
    -308,  -308,  -308,  -308,  -308,  -308,  -308,  -308,  -308,     0,
       0,     0,    70,    71,     0,     0,     0,     0,  -308,  -308,
    -308,  -308,  -308,     0,    37,     0,    72,     0,    38,     0,
       0,    73,    74,    75,    76,    77,    78,    79,  -308,  -308,
    -308,     0,     0,     0,   578,    80,    81,    82,     0,    83,
      84,    85,    86,    87,    88,  -308,  -308,     0,  -308,  -308,
       0,     0,    89,    90,    91,    92,    93,    94,    95,    96,
      97,    98,    99,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   100,    64,     0,
    -308,    65,     0,     0,     0,    66,    67,    68,     0,     0,
     101,     0,  -308,     0,     0,   102,  -308,     0,     0,     0,
       0,   103,   104,     0,    69,  -308,  -308,  -308,  -308,  -308,
    -308,  -308,  -308,  -308,  -308,  -308,  -308,  -308,  -308,  -308,
    -308,     0,     0,     0,    70,    71,     0,   890,     0,     0,
    -308,  -308,  -308,  -308,  -308,     0,     0,     0,    72,     0,
       0,     0,     0,    73,    74,    75,    76,    77,    78,    79,
    -308,  -308,  -308,     0,     0,     0,     0,    80,    81,    82,
       0,    83,    84,    85,    86,    87,    88,  -308,  -308,     0,
    -308,  -308,     0,     0,    89,    90,    91,    92,    93,    94,
      95,    96,    97,    98,    99,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   100,
      64,     0,  -308,    65,     0,     0,     0,    66,    67,    68,
       0,     0,   101,     0,  -308,     0,     0,   102,  -308,     0,
       0,     0,     0,   103,   104,     0,    69,  -308,  -308,  -308,
    -308,  -308,  -308,  -308,  -308,  -308,  -308,  -308,  -308,  -308,
    -308,  -308,  -308,     0,     0,     0,    70,    71,     0,  1030,
       0,     0,  -308,  -308,  -308,  -308,  -308,     0,     0,     0,
      72,     0,     0,     0,     0,    73,    74,    75,    76,    77,
      78,    79,  -308,  -308,  -308,     0,     0,     0,     0,    80,
      81,    82,     0,    83,    84,    85,    86,    87,    88,  -308,
    -308,     0,  -308,  -308,     0,     0,    89,    90,    91,    92,
      93,    94,    95,    96,    97,    98,    99,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   100,    64,     0,  -308,    65,     0,     0,     0,    66,
      67,    68,     0,     0,   101,     0,  -308,     0,     0,   102,
    -308,     0,     0,     0,     0,   103,   104,     0,    69,  -308,
    -308,  -308,  -308,  -308,  -308,  -308,  -308,  -308,  -308,  -308,
    -308,  -308,  -308,  -308,  -308,     0,     0,     0,    70,    71,
       0,  1041,     0,     0,  -308,  -308,  -308,  -308,  -308,     0,
       0,     0,    72,     0,     0,     0,     0,    73,    74,    75,
      76,    77,    78,    79,  -308,  -308,  -308,     0,     0,     0,
       0,    80,    81,    82,     0,    83,    84,    85,    86,    87,
      88,  -308,  -308,     0,  -308,  -308,     0,     0,    89,    90,
      91,    92,    93,    94,    95,    96,    97,    98,    99,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   100,    64,     0,  -308,    65,     0,     0,
       0,    66,    67,    68,     0,     0,   101,     0,  -308,     0,
       0,   102,  -308,     0,     0,     0,     0,   103,   104,     0,
      69,  -308,  -308,  -308,  -308,  -308,  -308,  -308,  -308,  -308,
    -308,  -308,  -308,  -308,  -308,  -308,  -308,     0,     0,     0,
      70,    71,     0,     0,     0,     0,  -308,  -308,  -308,  -308,
    -308,     0,     0,     0,    72,     0,     0,     0,  1220,    73,
      74,    75,    76,    77,    78,    79,  -308,  -308,  -308,     0,
       0,     0,     0,    80,    81,    82,     0,    83,    84,    85,
      86,    87,    88,  -308,  -308,     0,  -308,  -308,     0,     0,
      89,    90,    91,    92,    93,    94,    95,    96,    97,    98,
      99,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     6,   100,     7,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   101,     0,
    -308,     0,     0,   102,  -308,     0,     0,     0,     0,   103,
     104,     8,     9,    10,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,    23,     0,     0,     0,
       0,     0,     0,     0,     0,    24,    25,    26,    27,    28,
      29,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    59,     0,     7,    30,    31,    32,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    33,    34,     0,    35,    36,     0,     0,
       8,     9,    10,    11,    12,    13,    14,    15,    16,    17,
      18,    19,    20,    21,    22,    23,     0,     0,     0,     0,
       0,     0,     0,     0,    24,    25,    26,    27,    28,    29,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      37,     0,     0,     0,    38,    30,    31,    32,     0,    39,
       7,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    33,    34,     0,    35,    36,     0,     0,     0,
       0,     0,     0,     0,     0,     8,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      23,     0,     0,     0,     0,     0,     0,     0,     0,    24,
      25,    26,    27,    28,    29,     0,     0,     0,     0,    37,
       0,     0,     0,    38,     0,     0,     0,     0,    39,     7,
      30,    31,    32,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   415,     0,     0,     0,    33,    34,     0,
      35,    36,     0,     0,     8,     9,    10,    11,    12,    13,
      14,    15,    16,    17,    18,    19,    20,    21,    22,    23,
       0,     0,     0,     0,     0,     0,     0,     0,    24,    25,
      26,    27,    28,    29,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    37,     0,     0,     0,    38,    30,
      31,    32,     0,    39,   627,     7,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    33,    34,     0,    35,
      36,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       8,     9,    10,    11,    12,    13,    14,    15,    16,    17,
      18,    19,    20,    21,    22,    23,     0,     0,     0,     0,
       0,     0,     0,     0,    24,    25,    26,    27,    28,    29,
       0,     0,     0,    37,     0,     0,     0,    38,     0,     0,
       0,     0,    39,     0,     0,    30,    31,    32,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    33,    34,    65,    35,    36,     0,    66,    67,
      68,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    69,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  1102,    71,    37,
    -245,     0,     0,    38,     0,     0,     0,     0,    39,     0,
       0,     0,     0,     0,     0,     0,    73,    74,    75,  1103,
      77,    78,    79,     0,     0,     0,  1104,  1105,  1106,     0,
      80,    81,    82,     0,    83,    84,    85,    86,    87,    88,
       0,     0,     0,     0,     0,     0,     0,    89,     0,     0,
       0,    93,    94,    95,    96,    97,    98,    99,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   208,   100,     7,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   101,     0,     0,     0,     0,
     102,     0,     0,     0,     0,     0,  1267,     0,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    25,    26,    27,    28,    29,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     7,    30,    31,    32,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      33,     0,     0,    35,    36,     0,     0,     8,     9,    10,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    23,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    25,    26,    27,    28,    29,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    37,     0,     0,
       0,    38,    30,    31,    32,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    33,
      34,     0,    35,    36,     7,     0,     0,   203,   273,     0,
       0,     0,   274,   275,   276,     0,     0,     0,   277,   278,
     279,   280,   281,   282,   283,   284,   285,   286,     0,     8,
       9,    10,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,   494,    37,     0,     0,     0,
      38,  1272,     0,   495,    25,    26,    27,    28,    29,     0,
     288,   289,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    30,    31,    32,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    33,     0,   290,    35,    36,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   292,     7,
       0,   293,     0,     0,     0,     0,   295,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    37,     0,
       0,     0,    38,     0,     8,     9,    10,    11,    12,    13,
      14,    15,    16,    17,    18,    19,    20,    21,    22,    23,
       0,     0,     0,     0,     0,     0,     0,     0,    24,    25,
      26,    27,    28,    29,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     7,    30,
      31,    32,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    33,    34,     0,    35,
      36,     0,     0,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,     0,
       0,     0,     0,     0,     0,     0,     0,    24,    25,    26,
      27,    28,    29,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    37,     0,     0,   448,    38,    30,    31,
      32,     7,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    33,    34,     0,    35,    36,
       0,     0,     0,     0,     0,     0,     8,     9,    10,    11,
      12,    13,    14,    15,    16,    17,    18,    19,    20,    21,
      22,    23,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    25,    26,    27,    28,    29,     0,     0,     0,     0,
       0,     0,    37,     0,     0,     0,    38,     0,     0,     0,
       7,    30,    31,    32,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    33,   181,
       0,    35,    36,     0,     0,     8,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      23,   238,     0,     0,     0,     0,     0,     0,     0,     0,
      25,    26,    27,    28,    29,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    37,     0,     0,     0,    38,
      30,    31,    32,     7,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    33,     0,     0,
      35,    36,     0,     0,     0,     0,     0,     0,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    25,    26,    27,    28,    29,     0,     0,
       0,     0,     0,     0,    37,     0,     0,     0,    38,     0,
       0,     0,     7,    30,    31,    32,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      33,    34,     0,    35,    36,     0,     0,     8,     9,    10,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    23,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    25,    26,    27,    28,    29,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    37,     0,     0,
       0,    38,    30,    31,    32,     7,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    33,
     650,     0,    35,    36,     0,     0,     0,     0,     0,     0,
       8,     9,    10,    11,    12,    13,    14,    15,    16,    17,
      18,    19,    20,    21,    22,    23,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    25,    26,    27,    28,    29,
       0,     0,     0,     0,     0,     0,    37,     0,     0,     0,
      38,     0,     0,     0,     7,    30,    31,    32,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    33,     0,     0,    35,    36,     0,     0,     8,
       9,    10,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    28,    29,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    37,
       0,     0,     0,    38,    30,    31,    32,    65,     0,     0,
       0,    66,    67,    68,     0,     0,     0,     0,     0,     0,
       0,    33,     0,     0,    35,    36,     0,     0,     0,     0,
      69,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
    1102,    71,     0,  -248,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    37,    73,
      74,    75,    38,    77,    78,    79,     0,     0,     0,  1104,
    1105,  1106,     0,    80,    81,    82,     0,    83,    84,    85,
      86,    87,    88,    65,     0,     0,     0,    66,    67,    68,
      89,     0,     0,     0,    93,    94,    95,    96,    97,    98,
      99,     0,     0,     0,     0,     0,    69,     0,     0,     0,
       0,     0,     0,     0,     0,   100,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,  1102,    71,   101,  -246,
       0,     0,     0,   102,  1251,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    73,    74,    75,     0,    77,
      78,    79,     0,     0,     0,  1104,  1105,  1106,     0,    80,
      81,    82,     0,    83,    84,    85,    86,    87,    88,     0,
       0,     0,     0,     0,     0,     0,    89,     0,     0,     0,
      93,    94,    95,    96,    97,    98,    99,     0,   517,   518,
     519,   520,   521,     0,     0,     0,     0,     0,     0,   522,
     523,   100,     0,   524,   525,   526,   527,   528,   986,   529,
     530,     0,     0,     0,   101,     0,     0,     0,     0,   102,
       0,     0,     0,     0,   531,   532,   533,   534,   535,   536,
     537,   538,   539,   540,   541,   542,     0,     0,     0,     0,
       0,   517,   518,   519,   520,   521,     0,     0,     0,     0,
       0,     0,   522,   523,     0,     0,   524,   525,   526,   527,
     528,     0,   529,   530,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   531,   532,   533,
     534,   535,   536,   537,   538,   539,   540,   541,   542
};

static const yytype_int16 yycheck[] =
{
       1,     2,    32,    31,    32,   668,    89,    39,   406,    62,
       5,   144,     5,    95,   144,   144,     5,    43,     5,   475,
       5,    47,    45,     5,   162,   156,     5,   691,     5,   697,
      43,     5,   248,    34,   235,    73,    43,   426,    39,     5,
      47,    38,     5,   632,     5,   613,     5,    48,   567,   250,
       5,  1067,   883,   641,     5,   155,   913,    95,    96,     5,
    1033,    62,     1,     2,   882,   202,  1231,   632,     5,   240,
     207,   694,   155,     5,  1107,   272,   641,     5,     5,   355,
     217,     5,   433,     3,    44,   362,     5,   944,     3,   366,
      66,  1311,   160,  1460,     6,   371,  1237,    53,    54,    55,
      49,    58,    45,    44,     1,  1040,   144,   244,     6,    47,
      51,   194,   195,     3,     0,     3,   253,   685,     0,  1339,
      27,    62,     3,  1490,   156,   152,   164,    52,     6,    47,
     157,    49,   123,    44,    47,   161,    49,     3,   166,   167,
      51,    48,   133,   144,    46,    26,   172,    44,   161,    71,
       3,    44,   178,    44,   161,   156,    49,    51,   118,   160,
      58,    47,   163,    44,   121,   218,   219,   168,   165,    47,
     108,   147,    94,    80,   345,   258,   164,    99,    93,    94,
     181,  1401,   183,   132,  1404,   238,   209,     3,   108,   386,
    1355,   132,   193,   149,   247,   138,   152,    91,     1,     2,
    1420,   157,   108,    93,    94,    93,    94,    73,  1143,    75,
     122,     3,    93,    94,   132,    96,   248,   218,   219,   132,
       4,   132,     6,  1388,  1081,   118,     3,    93,    94,  1245,
    1371,   146,    98,   240,  1267,     0,    39,   238,   132,   262,
      93,    94,   631,  1463,   146,   147,   247,   248,   137,   137,
     288,   141,   320,   141,  1474,    51,   137,    49,    45,    62,
     141,   149,    91,    47,   152,    49,   655,  1487,   406,   157,
       0,   137,     6,   270,    46,   141,  1372,    93,    94,   347,
     202,   307,   382,   951,   206,   207,  1451,   140,   141,     4,
     913,   689,     3,   321,   322,   217,  1461,    44,   295,   382,
     307,    93,    94,   475,    91,  1278,   657,   479,   361,    44,
    1475,   364,    58,   235,   591,    62,    93,    94,   837,   320,
     343,   944,   244,   245,   140,   141,    44,   249,   250,     3,
      64,   253,   608,    58,    49,   388,   132,   363,   345,  1435,
     368,   369,   425,    44,   266,   137,   347,    27,     3,   141,
       3,   138,   136,   156,    79,  1186,   142,   160,    58,   441,
     361,   362,   108,   364,   141,   366,  1184,    47,    48,   370,
      44,  1228,    44,  1346,   146,   147,  1321,   378,   404,   835,
     381,   512,    93,    94,   422,     3,   424,   388,   385,    44,
    1247,    44,  1408,    52,   119,   433,   121,    52,    46,    52,
      80,     3,   149,   441,    52,   152,   434,    62,   108,    62,
     157,    44,  1076,   466,   149,   218,   219,   152,    44,    93,
      94,    44,   157,    44,    47,   478,   623,   453,  1373,     3,
    1375,    90,    44,  1001,    58,   238,    62,    49,    93,    94,
      93,    94,  1031,  1031,   247,   248,  1034,   500,     1,  1072,
    1073,   152,   668,    47,   670,    49,   157,     3,  1081,     3,
      44,   109,     3,   137,   665,   466,  1031,   141,  1484,  1034,
      44,   472,    96,    75,   475,    93,    94,   478,   479,   650,
     512,   652,   137,     4,   137,    79,   141,   161,   141,     3,
     487,    93,    94,    46,    47,   951,    49,   634,    76,   500,
      44,    52,    44,    44,   641,   573,   161,    58,   161,    93,
      94,   512,    58,  1032,   108,   108,    44,   320,    62,    93,
      94,    62,   140,   149,     6,    45,   152,   916,    49,  1048,
     583,   157,   560,   561,    91,   137,   114,   590,    44,   141,
     593,   569,   570,   715,   347,   138,   139,    93,    94,    93,
      94,   689,    93,    94,    44,    91,   584,   585,   361,  1223,
    1224,   364,  1018,   137,  1473,   566,   567,   141,   594,    44,
     571,   164,   573,   139,   627,   121,   629,    47,    91,    93,
      94,   138,   583,   636,  1493,   388,   612,   161,    44,   590,
     591,   137,   593,   137,  1162,   141,   137,   141,   164,    47,
     141,    49,   138,    44,     6,  1228,   674,   660,   149,    79,
       3,   152,   613,     6,   139,  1279,   157,   161,    91,   657,
     161,    91,    44,   137,  1247,   138,   627,   141,   629,   149,
      56,    79,   152,   661,     6,   636,   668,   157,   670,   164,
      46,  1304,   643,   650,    44,   652,    94,    49,    74,    44,
       3,    44,    58,     6,    49,    53,    54,    55,   653,   660,
     653,   656,    62,   466,   653,   666,   653,   668,   653,   670,
      58,   653,     3,   674,   653,   478,   653,    49,     4,   653,
       6,   704,  1080,     3,   685,   108,   139,   653,   121,   138,
     653,    79,   653,  1195,   653,   164,  1198,   500,   653,    44,
      93,    94,   653,   109,   643,    46,    47,   653,   630,   512,
     632,   164,   634,   885,   715,   121,   653,    62,   640,   641,
       4,   653,     6,    49,    44,   653,   653,   666,    47,   653,
      49,   119,    52,   121,   653,     4,   737,     6,    58,    58,
      93,    94,    62,   665,   137,   667,   918,    44,   141,   817,
      45,   149,    44,   675,   152,    52,   149,   110,   111,   152,
      52,   829,    93,    94,   157,    62,  1434,    52,   161,     3,
      62,   799,     6,    93,    94,     6,     7,   210,   142,   951,
     583,    47,    13,    49,   137,    56,    57,   590,   141,    47,
     593,    49,    49,    56,    57,     6,   149,   825,    44,   152,
     801,   121,   116,    74,   157,   943,   137,   240,   809,   123,
     141,    74,    75,   814,   952,   841,    62,   137,    47,   133,
     821,   141,    49,   824,   627,   826,   629,   260,   829,   149,
     263,    62,   152,   636,   835,   138,   837,   157,    44,    45,
     643,   161,   895,   157,   158,   159,    44,    45,    47,   917,
      49,     6,     7,   921,    46,   893,    62,   660,    13,    93,
      94,    44,    44,   666,    62,   668,  1038,   670,    53,    54,
      55,    44,   867,    44,   867,   928,   110,   111,   867,    62,
     867,   650,   867,   652,   885,   867,     3,    91,   867,    62,
     867,    62,    44,   867,   895,     3,    44,   892,  1035,   892,
       3,   867,    87,   892,   867,   892,   867,   892,   867,   947,
     892,    46,   867,   892,   717,   892,   867,   918,   892,   109,
     921,   867,  1053,    51,  1057,     3,   892,   928,    62,   892,
     867,   892,    45,   892,    44,   867,    44,   892,   964,   867,
     867,   892,  1080,   867,    52,    45,   892,  1015,   867,    44,
     951,   964,    62,   976,    62,   892,    63,   964,    45,    46,
     892,   883,    44,  1045,   892,   892,    44,    62,   892,    45,
      46,  1457,   894,   892,    52,   138,    93,    94,  1434,     0,
    1466,  1467,  1468,    44,    62,    93,    94,    90,   110,   111,
      93,    94,    53,    54,    55,    46,  1064,  1483,    45,  1000,
    1001,    62,  1040,  1056,    93,    94,  1139,  1045,  1009,  1139,
    1139,   149,  1013,    58,   152,    93,    94,  1018,    45,   157,
     137,  1053,    93,    94,   141,    96,  1079,    46,     3,   137,
      45,  1032,   149,   141,   137,   152,    58,  1038,   141,    44,
     157,   143,   144,   145,  1082,    15,    16,  1048,    53,    54,
      55,   484,  1053,   161,    46,  1056,    46,    62,    45,   137,
      53,    54,    55,   141,    45,  1060,  1061,    47,  1061,  1099,
      52,  1060,  1061,  1060,  1061,  1060,  1061,    45,  1079,  1061,
      47,  1479,  1061,   161,  1061,  1078,  1219,  1061,  1304,  1219,
      45,   152,   895,    87,    88,  1061,   157,    45,  1061,    92,
    1061,  1139,  1061,    45,    79,  1143,  1061,    45,  1246,  1031,
    1061,   108,  1034,  1035,   109,  1061,    46,    45,    93,    94,
    1292,    53,    54,    55,  1061,   928,   287,   288,     4,  1061,
       6,     3,   138,  1061,  1061,    44,    45,  1061,  1139,    83,
     573,    47,  1061,    79,    53,    54,    55,   138,    92,    93,
      94,     1,     2,    62,    52,  1181,   149,    49,   108,   152,
      44,  1162,   137,    76,    77,    78,   141,     3,  1340,    49,
      45,    47,    44,    49,   123,  1203,    44,    45,  1204,     3,
      52,  1219,    58,     3,     3,    53,    54,    55,  1326,    39,
    1273,    41,    45,    43,    62,    45,     3,    47,     3,     3,
      53,    54,    55,     3,     3,    55,     3,   138,    44,   138,
      45,   644,    62,    45,    63,    63,    52,   650,  1219,   652,
      47,    93,    94,    73,    52,    47,    62,    45,    49,    44,
    1258,    47,    49,    47,  1272,    96,    47,    44,    50,    89,
      90,   674,   675,  1381,  1237,    95,    96,    44,    94,    45,
    1053,    45,  1305,  1056,  1426,    52,    44,    93,    94,    53,
      54,    55,  1434,    93,  1186,   137,    45,    96,    81,   141,
    1442,   121,  1304,    45,  1446,  1301,  1079,   149,    79,    45,
     152,    53,    54,    55,  1206,   157,    93,    94,    44,   161,
    1462,  1292,    44,   138,   144,    45,    93,    94,    45,  1352,
      92,   137,    45,  1304,  1305,   141,   156,   138,    45,    63,
     160,   161,    45,    45,   164,  1345,   166,   167,    52,   169,
      53,    54,    55,  1361,  1317,   161,   176,   177,  1321,    58,
     137,    45,    58,    46,   141,    45,    45,   132,   164,  1340,
     137,  1479,   149,  1396,   141,   152,   108,  1400,    50,    44,
     157,  1352,   109,    97,   161,    47,    44,    45,    47,   209,
     210,   148,  1390,   108,   161,    53,    54,    55,   218,   219,
      46,   221,   222,   223,    62,  1428,  1429,  1430,  1371,   149,
    1373,    49,  1375,    45,   817,     3,     3,    45,   238,    45,
     240,    53,    54,    55,    45,  1396,   829,   247,   248,  1400,
     250,   251,   252,  1456,     6,   255,   256,    45,   258,    45,
     260,   261,   262,   263,   264,    17,    18,    19,    20,    21,
      22,    23,    24,    25,    26,  1426,   138,  1428,  1429,  1430,
      58,    45,     3,  1434,  1472,    45,    45,    45,    53,    54,
      55,  1442,    45,   293,    45,  1446,    45,    47,    45,    47,
     883,  1452,    53,    54,    55,  1456,  1457,   307,    47,    66,
      79,  1462,    96,    47,    49,  1466,  1467,  1468,    83,    50,
     320,   321,   322,    44,    79,    79,   326,    92,    93,    94,
     147,    52,  1483,    79,   917,    79,    45,    58,   921,    45,
      45,    62,    50,   343,    47,   345,    47,   347,   348,   349,
      45,  1304,  1305,   109,   354,     3,    45,    50,    53,    54,
      55,   361,    45,   108,   364,    44,    45,   367,   368,   369,
      47,    45,    93,    94,    53,    54,    55,   147,   378,    53,
      54,    55,    58,    62,   149,    79,    47,   152,   388,     3,
      47,    79,    73,    79,    79,    47,    44,    46,    58,  1352,
     121,    47,    58,   403,    52,    53,    54,    55,    58,    90,
      47,   411,    46,    58,    62,    44,   137,    52,    50,    47,
     141,    45,   422,    46,   424,   109,    47,   427,   149,    45,
      44,   152,  1015,   433,   434,    50,   157,    27,   438,    44,
     161,   441,    44,  1396,    47,    93,    94,  1400,    47,    47,
      47,    52,    45,    44,    49,   455,   456,   457,    48,  1042,
      45,   461,   462,   463,    45,    45,   466,   467,   468,   469,
       3,    45,   472,    45,    47,  1428,  1429,  1430,   478,    93,
      94,  1064,  1361,  1060,   484,  1060,  1060,  1459,   670,   137,
      80,    81,    82,   141,  1129,    85,   258,    87,    88,    89,
     500,   149,  1060,  1456,   152,    95,    43,  1060,   512,   157,
      47,    44,   512,   161,   145,   837,  1053,   808,   699,    52,
    1317,   202,  1139,   137,    43,   206,   207,   141,    47,    62,
      44,    45,   122,    53,   215,   216,   217,  1316,   152,    53,
      54,    55,  1072,   157,   504,  1073,   714,   161,    62,  1095,
     140,   232,  1345,  1279,   235,  1260,  1434,   116,   894,  1382,
      93,    94,   562,   244,   123,    -1,    -1,    -1,    -1,   250,
     570,    -1,   253,   573,   133,    -1,    -1,    -1,    -1,   579,
     261,    -1,    -1,   583,   584,   585,   586,    -1,   269,     3,
     590,    -1,    -1,   593,   153,   154,   155,   156,   157,   158,
     159,    -1,  1185,   603,   137,    -1,    -1,   607,   141,    -1,
       3,    -1,    -1,   613,   614,    -1,   616,    -1,    -1,    -1,
      -1,   621,    -1,   160,   161,    -1,    -1,   627,   161,   629,
      44,    -1,    -1,    -1,    -1,    -1,   636,    -1,    52,    53,
      54,    55,   161,   643,   644,    -1,    -1,    -1,    62,    -1,
     650,    44,   652,    46,    -1,     3,    -1,   657,    -1,    52,
     660,   661,    -1,    -1,    -1,    58,   666,    -1,   668,    62,
     670,  1254,    -1,   673,   674,   675,   676,   677,   678,    93,
      94,    -1,   682,   683,    -1,   685,    -1,   687,   688,    -1,
      -1,   210,  1275,    -1,   694,    -1,    44,    -1,    -1,    -1,
      93,    94,    -1,   240,   704,    53,    54,    55,    -1,    -1,
      -1,    -1,   116,   250,    62,    -1,   109,   717,    -1,   123,
      -1,   240,    -1,   137,     3,    -1,    -1,   141,   121,   133,
      -1,     3,     4,    -1,     6,   149,    -1,    27,   152,    -1,
      -1,    -1,    -1,   157,   137,    93,    94,   161,   141,    -1,
      -1,   155,   156,   157,   158,   159,   149,    -1,    48,   152,
      -1,    -1,    -1,    -1,   157,    44,    -1,    -1,   161,    -1,
     307,    -1,    44,    -1,    -1,    47,    -1,    49,    -1,    -1,
      -1,    -1,    -1,   320,    -1,    -1,    -1,    -1,   307,   137,
      80,    81,    82,   141,    -1,    85,    -1,    87,    88,    89,
      -1,   149,   321,   322,   152,    -1,    -1,   326,   345,   157,
     347,    -1,  1395,   161,    93,    94,   816,   817,    -1,    -1,
      -1,    93,    94,    -1,    -1,   825,    44,    -1,    -1,   829,
      -1,  1414,    -1,    -1,    -1,    53,    54,    55,    -1,    -1,
      -1,   378,    -1,   843,    62,   845,    -1,    -1,    -1,   849,
      44,   851,   852,    -1,    -1,     3,    -1,    -1,   137,    53,
      54,    55,   141,    -1,   136,   137,   403,  1450,    62,   141,
     149,    -1,    -1,   152,    -1,    -1,  1459,   149,   157,    -1,
     152,    -1,   161,   883,    -1,   157,    -1,    -1,    -1,   161,
      44,    45,    -1,   893,    -1,   895,    44,    -1,    -1,    53,
      54,    55,    -1,    -1,    52,    53,    54,    55,    62,    -1,
      -1,    -1,    -1,   913,    62,    -1,    -1,   917,    -1,    -1,
     920,   921,    -1,   923,   461,    -1,    -1,    -1,   928,     3,
      -1,   149,    -1,    -1,   152,   472,   455,   456,   457,   157,
      -1,   478,    -1,    -1,   944,    93,    94,   947,    -1,    -1,
      -1,    -1,    -1,   634,   491,   149,     3,    -1,   152,    -1,
     641,    -1,    -1,   157,   964,    -1,    -1,    -1,    -1,    -1,
      44,    -1,    -1,    -1,    -1,    -1,   976,    -1,    52,    53,
      54,    55,   663,    45,   665,    -1,    -1,    -1,    -1,   137,
      -1,    -1,    -1,   141,    -1,    -1,    -1,    44,    -1,    -1,
    1000,   149,    -1,    -1,   152,    52,    53,    54,    55,   157,
      -1,    -1,    -1,   161,    -1,  1015,    -1,    -1,     3,    93,
      94,    -1,    -1,  1023,  1024,   148,   149,   150,   151,   152,
     153,   154,   155,   156,   157,    -1,   573,    -1,    -1,    -1,
    1040,    -1,  1042,    -1,    -1,  1045,    93,    94,    -1,    -1,
      -1,   570,    -1,  1053,   573,     3,  1056,    -1,    -1,    44,
      -1,   742,    -1,   137,  1064,    -1,    -1,   141,    53,    54,
      55,    -1,  1072,  1073,    -1,   149,   613,    62,   152,  1079,
       3,  1081,  1082,   157,   621,    -1,    -1,   161,    -1,    -1,
     137,    -1,   154,    -1,   141,    -1,    44,    -1,    -1,  1099,
      -1,    -1,   149,    -1,    52,   152,    -1,    -1,    93,    94,
     157,    -1,    -1,   650,   161,   652,    -1,    -1,   156,     3,
      -1,    44,    -1,    -1,    -1,   163,   188,    -1,    -1,    -1,
      -1,   650,    -1,   652,    -1,    -1,     3,   674,    -1,  1139,
      -1,    -1,    -1,  1143,    -1,    93,    94,   209,   685,     3,
      -1,   688,   137,    -1,   673,   674,   141,    -1,    -1,    -1,
      44,    -1,  1162,    -1,   149,  1165,    -1,   152,    -1,    -1,
      93,    94,   157,    -1,    58,    -1,   161,    44,    62,    -1,
      -1,    -1,    -1,    -1,    -1,  1185,    53,    54,    55,   137,
      44,    -1,    -1,   141,    -1,    -1,    -1,    -1,    52,    -1,
     262,    -1,    -1,    -1,  1204,  1205,    -1,  1207,    -1,    93,
      94,    -1,   893,   161,   137,    -1,    -1,    -1,   141,  1219,
      -1,    -1,    -1,    -1,    -1,    -1,    93,    94,  1228,   152,
      -1,    -1,    -1,    -1,   157,    -1,    -1,   121,   161,    93,
      94,    43,    -1,    -1,    -1,    47,    -1,  1247,  1248,   287,
      -1,    -1,     3,   137,  1254,    -1,   294,   141,   296,   297,
     298,   299,   300,   301,    -1,   149,    -1,    -1,   152,    -1,
     137,    -1,  1272,   157,   141,  1275,    -1,   161,    -1,    -1,
     817,   343,   149,   137,   821,   152,     3,   141,     3,    -1,
     157,    -1,   829,    44,   161,    -1,   358,    -1,    -1,    -1,
      -1,    52,   340,   341,  1304,  1305,    -1,   161,    -1,    -1,
     829,    62,   849,    -1,    -1,    -1,    -1,   379,   380,    -1,
      -1,   383,    -1,    -1,   362,    -1,    -1,    44,   366,    44,
      47,    -1,    -1,    -1,    -1,    -1,    -1,    52,    -1,    -1,
      -1,    -1,    93,    94,    -1,  1345,    -1,    62,    -1,    -1,
      -1,    -1,  1352,    -1,  1035,    -1,    -1,    -1,    -1,   161,
      -1,  1361,    -1,    -1,   166,   167,    -1,    -1,  1049,  1050,
    1051,    -1,    -1,    -1,   176,   177,    93,    94,    93,    94,
     917,    -1,  1382,    -1,   921,    -1,   137,    -1,    -1,    -1,
     141,    -1,    -1,    -1,    -1,  1395,  1396,    -1,   149,    -1,
    1400,   152,   921,    -1,    -1,    -1,   157,    -1,    -1,    -1,
     161,    -1,    -1,    -1,  1414,    -1,     3,    -1,    -1,    -1,
     137,    -1,   137,    -1,   141,    -1,   141,   964,  1428,  1429,
    1430,    -1,   149,    -1,   149,   152,    -1,   152,   240,    -1,
     157,    -1,   157,    -1,   161,   964,   161,    -1,   486,    -1,
    1450,    -1,    -1,    -1,    -1,    -1,  1456,    44,    -1,  1459,
      -1,    -1,    -1,  1000,  1001,    52,    -1,  1004,    -1,    -1,
      -1,    -1,  1472,    -1,   512,    62,    -1,    -1,  1015,   517,
     518,   519,   520,   521,    -1,   523,   524,   525,   526,   527,
     528,   529,   530,   531,   532,   533,   534,   535,   536,   537,
     538,   539,   540,   541,   542,   307,    93,    94,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   321,
     322,    -1,    -1,     3,   326,    -1,    -1,  1064,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   577,
    1077,    -1,    -1,   345,    -1,    -1,    -1,    -1,    -1,   611,
     137,    -1,    -1,   591,   141,    -1,    -1,    -1,  1239,   621,
     622,    -1,   149,    -1,    44,   152,   368,   369,     3,    -1,
     157,    -1,    52,    -1,   161,     3,   378,    -1,    -1,    -1,
      -1,    -1,     3,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    -1,
      -1,    -1,    -1,    93,    94,    -1,    44,    -1,    53,    54,
      55,    56,    57,    44,    52,  1162,   688,    -1,  1165,    -1,
    1167,    -1,   434,    -1,    62,  1316,   438,   699,    73,    74,
      75,    -1,    -1,    -1,    -1,    -1,    -1,     3,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    90,    91,   137,    93,    94,
      -1,   141,    -1,    -1,    -1,    93,    94,    -1,    -1,    -1,
      -1,    -1,    93,    94,    -1,    -1,   166,   167,    -1,    -1,
      -1,   161,     3,    -1,    -1,    -1,   176,   177,    44,    -1,
      -1,    47,    -1,   731,   732,   733,   734,   735,   736,   737,
      -1,   739,   137,   741,     3,    -1,   141,   142,    -1,   137,
      -1,    -1,    -1,   141,    -1,    -1,   137,    -1,    -1,    -1,
     141,   149,    -1,    44,   152,    -1,   161,    -1,   149,   157,
      -1,   152,    -1,   161,    -1,    -1,   157,    93,    94,    -1,
     161,    -1,   804,    -1,    -1,    44,    -1,    -1,    -1,   811,
      -1,    -1,    -1,    52,    -1,   817,    -1,    -1,   560,   561,
     562,   251,   252,    -1,    -1,    -1,   256,   569,   570,    -1,
      -1,    -1,    93,    94,    -1,    -1,    -1,   579,   580,    -1,
      -1,   137,   584,   585,   586,   141,    -1,   849,    -1,    -1,
      -1,    -1,    -1,   149,    93,    94,   152,    -1,    -1,    -1,
      -1,   157,    -1,    -1,    -1,   161,    -1,    -1,    -1,    -1,
      -1,   613,  1349,    -1,    -1,  1352,   137,    -1,    -1,   621,
     141,    -1,    -1,    -1,    -1,    -1,     3,    -1,   149,    -1,
      -1,   152,    -1,    53,    54,    55,   157,    -1,   137,    -1,
     161,    -1,   141,    -1,    -1,    -1,    -1,    -1,   650,    -1,
     652,    -1,    -1,    -1,    -1,   917,    -1,    -1,   348,   661,
      -1,    -1,   161,    83,   354,    -1,    -1,    44,    -1,    -1,
      -1,    -1,    92,    93,    94,    52,    96,   367,   368,   369,
       3,    -1,    -1,     6,    -1,    -1,    -1,    -1,   378,    -1,
      -1,   929,    -1,    -1,    17,    18,    19,    20,    21,    22,
      23,    24,    25,    26,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,     1,   976,   953,    93,    94,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   987,    -1,    -1,    -1,   149,
     992,    -1,   152,   995,    -1,    -1,   974,   975,    -1,   977,
      -1,    -1,  1004,    -1,   434,    -1,  1008,    -1,   986,  1011,
      -1,   989,    -1,  1015,    -1,    -1,    -1,    -1,    46,    47,
     137,    49,    -1,    -1,   141,    -1,    -1,    -1,    -1,    -1,
      93,    94,   462,   463,    -1,    -1,    -1,   467,   468,   469,
      -1,    -1,   472,    -1,   161,    -1,    -1,   110,   111,    -1,
      -1,     3,    -1,    -1,    -1,    -1,    -1,   799,    -1,    -1,
      -1,    -1,  1064,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     812,    -1,    -1,    -1,   816,  1053,    -1,    -1,    -1,   821,
      -1,    -1,    -1,   825,   112,   113,   114,   115,   116,    -1,
      -1,     3,    44,    -1,    -1,   123,   124,    -1,    -1,   127,
     128,   129,   130,   131,    -1,   133,   134,    -1,    -1,    -1,
      62,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     148,   149,   150,   151,   152,   153,   154,   155,   156,   157,
     158,   159,    44,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      52,    93,    94,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      62,    -1,    -1,    -1,   584,   585,   586,    -1,    -1,    -1,
      -1,    -1,    -1,  1165,    -1,  1167,    -1,    -1,  1170,    -1,
      -1,  1173,    -1,   603,    -1,  1153,  1154,   607,    -1,    -1,
      -1,    93,    94,   613,   614,   137,   616,    -1,    -1,   141,
      -1,   621,    -1,    -1,    -1,    -1,    -1,   149,    -1,    -1,
     152,    -1,    -1,    -1,    -1,   157,    28,    29,    30,    31,
      32,    33,    34,    35,    -1,    37,    -1,    39,    40,    41,
      42,    43,   964,   112,   113,   137,    -1,   116,    -1,   141,
      -1,   661,    -1,    -1,   123,    -1,    -1,   149,   127,   128,
     152,    -1,   131,    -1,   133,   157,   676,   677,   678,    -1,
      -1,    -1,   682,   683,    -1,   685,    -1,   687,   688,  1001,
      -1,    -1,  1004,    -1,   153,   154,   155,   156,   157,   158,
     159,    -1,    -1,  1251,  1252,  1253,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,     1,    -1,     3,
      -1,    -1,     6,     7,    -1,    -1,    -1,    11,    12,    13,
      -1,    -1,    -1,    17,    18,    19,    20,    21,    22,    23,
      24,    25,    26,    -1,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    43,
      44,    -1,    -1,    -1,    -1,  1077,    -1,    -1,    -1,    53,
      54,    55,    56,    57,    -1,    59,    60,   116,    62,    -1,
      -1,    -1,    -1,    -1,   123,    -1,    -1,    -1,    -1,    73,
      74,    75,   131,    -1,   133,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  1351,    -1,    -1,    90,    -1,    92,    93,
      94,    -1,    96,    -1,   153,   154,   155,   156,   157,   158,
     159,    -1,    -1,    -1,    -1,   825,   110,   111,    -1,    -1,
      -1,    -1,    -1,   117,    -1,    -1,   120,    -1,    -1,   123,
      -1,   125,    -1,   843,    -1,   845,    -1,    -1,    -1,   849,
    1162,   851,   852,   137,    -1,    -1,    -1,   141,    -1,    -1,
      -1,    -1,    -1,    -1,  1412,    -1,    -1,    -1,   152,    -1,
      -1,   155,   156,   157,     1,    -1,     3,   161,   162,     6,
       7,    -1,    -1,    -1,    11,    12,    13,    -1,    -1,    -1,
      17,    18,    19,    20,    21,    22,    23,    24,    25,    26,
      -1,    28,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    40,    41,    42,    43,    44,    -1,    -1,
     920,    -1,    49,   923,  1236,    -1,    53,    54,    55,    56,
      57,    -1,    59,    60,   112,   113,   114,   115,   116,    -1,
      -1,    -1,    -1,    -1,    -1,   123,    73,    74,    75,   127,
     128,   129,   130,   131,    -1,   133,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    90,    -1,    92,    93,    94,    -1,    96,
     148,   149,   150,   151,   152,   153,   154,   155,   156,   157,
     158,   159,    -1,   110,   111,    -1,    -1,    -1,    -1,    -1,
     117,    -1,    -1,   120,    -1,    -1,   123,    -1,   125,    -1,
    1000,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     137,    -1,    -1,    -1,   141,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,  1023,  1024,   152,    -1,    -1,   155,   156,
     157,     1,    -1,     3,   161,   162,     6,     7,    -1,    -1,
      -1,    11,    12,    13,    14,    -1,    -1,    17,    18,    19,
      20,    21,    22,    23,    24,    25,    26,    -1,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    41,    42,    43,    44,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    53,    54,    55,    56,    57,    -1,    59,
      60,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   112,   113,
     114,   115,   116,    73,    74,    75,    -1,    -1,    -1,   123,
      -1,    -1,    -1,   127,   128,   129,   130,   131,    -1,   133,
      90,    -1,    92,    93,    94,    -1,    96,    -1,    -1,    53,
      54,    55,    -1,    -1,    58,   149,   150,   151,   152,   153,
     154,   155,   156,   157,   158,   159,    -1,   117,    -1,    -1,
     120,    -1,    -1,   123,    -1,   125,    -1,    -1,    -1,    83,
      -1,    -1,  1162,    -1,    -1,  1165,    -1,   137,    92,    93,
      94,   141,    96,    -1,    -1,    45,    46,    -1,     1,    -1,
       3,    -1,   152,     6,     7,   155,   156,   157,    11,    12,
      13,   161,   162,    -1,    17,    18,    19,    20,    21,    22,
      23,    24,    25,    26,    -1,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    41,    42,
      43,    44,    -1,    -1,    -1,   149,    -1,    -1,   152,    -1,
      53,    54,    55,    56,    57,    -1,    59,    60,    -1,   109,
      -1,    -1,   112,   113,   114,   115,   116,    -1,    -1,    -1,
      73,    74,    75,   123,   124,    -1,    -1,   127,   128,   129,
     130,   131,    -1,   133,   134,    -1,    -1,    90,    -1,    92,
      93,    94,    -1,    96,    -1,    -1,    -1,    -1,   148,   149,
     150,   151,   152,   153,   154,   155,   156,   157,   158,   159,
      -1,    -1,    -1,    -1,   117,    -1,    -1,   120,    -1,    -1,
     123,    -1,   125,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   137,    -1,    -1,     1,   141,     3,
       4,    -1,    -1,    -1,     8,     9,    10,    -1,    -1,   152,
      -1,    -1,   155,   156,   157,    -1,    -1,    -1,   161,   162,
      -1,    -1,    -1,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    43,
      -1,    -1,    -1,    47,    48,    -1,    50,    -1,    -1,    53,
      54,    55,    56,    57,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    66,    67,    68,    69,    70,    71,    72,    73,
      74,    75,    76,    77,    78,    -1,    80,    81,    82,    -1,
      84,    85,    86,    87,    88,    89,    90,    91,    -1,    93,
      94,    -1,    -1,    97,    -1,    -1,    -1,   101,   102,   103,
     104,   105,   106,   107,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   122,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   135,    -1,   137,    -1,    -1,   140,   141,   142,    -1,
      -1,    -1,   146,    -1,     3,    -1,    -1,     6,     7,    -1,
      -1,    -1,    11,    12,    13,    -1,    -1,   161,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    26,    -1,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    42,    43,    44,    -1,    -1,    -1,    -1,
      49,    -1,    -1,    -1,    53,    54,    55,    56,    57,    -1,
      59,    60,   112,   113,    -1,   115,   116,    -1,    -1,    -1,
      -1,    -1,    -1,   123,    73,    74,    75,   127,   128,   129,
     130,   131,    -1,   133,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    90,    -1,    92,    93,    94,    -1,    96,    -1,    -1,
     150,   151,   152,   153,   154,   155,   156,   157,   158,   159,
      -1,   110,   111,    -1,    -1,    -1,    -1,    -1,   117,    -1,
      -1,   120,    -1,    -1,   123,    -1,   125,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   137,    -1,
      -1,    -1,   141,    -1,    -1,    -1,    45,    -1,    -1,    -1,
      -1,     3,    -1,   152,     6,     7,   155,   156,   157,    11,
      12,    13,   161,   162,    -1,    17,    18,    19,    20,    21,
      22,    23,    24,    25,    26,    -1,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    41,
      42,    43,    44,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      52,    53,    54,    55,    56,    57,    -1,    59,    60,    -1,
      -1,    -1,    -1,   112,   113,   114,   115,   116,    -1,    -1,
      -1,    73,    74,    75,   123,   124,    -1,    -1,   127,   128,
     129,   130,   131,    -1,   133,   134,    -1,    -1,    90,    91,
      92,    93,    94,    -1,    96,    -1,    -1,    -1,    -1,   148,
     149,   150,   151,   152,   153,   154,   155,   156,   157,   158,
     159,    -1,    -1,    -1,    -1,   117,    -1,    -1,   120,    -1,
      -1,   123,    -1,   125,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   137,    -1,    -1,    -1,   141,
      -1,    -1,    -1,    -1,    45,    -1,    -1,    -1,     3,    -1,
     152,     6,     7,   155,   156,   157,    11,    12,    13,   161,
     162,    -1,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    -1,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    53,    54,
      55,    56,    57,    -1,    59,    60,    -1,    -1,    63,    -1,
      -1,   112,   113,   114,   115,   116,    -1,    -1,    73,    74,
      75,    -1,   123,   124,    -1,    80,   127,   128,   129,   130,
     131,    -1,   133,   134,    -1,    90,    -1,    92,    93,    94,
      -1,    96,    -1,    -1,    -1,    -1,    -1,   148,   149,   150,
     151,   152,   153,   154,   155,   156,   157,   158,   159,    -1,
      -1,    -1,   117,    -1,    -1,   120,    -1,    -1,   123,    -1,
     125,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   137,    -1,    -1,    -1,   141,    -1,    -1,    -1,
      -1,    45,    -1,    -1,    -1,     3,    -1,   152,     6,     7,
     155,   156,   157,    11,    12,    13,   161,   162,    -1,    17,
      18,    19,    20,    21,    22,    23,    24,    25,    26,    -1,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    41,    42,    43,    44,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    53,    54,    55,    56,    57,
      -1,    59,    60,    -1,    -1,    63,    -1,    -1,   112,   113,
     114,   115,   116,    -1,    -1,    73,    74,    75,    -1,   123,
     124,    -1,    80,   127,   128,   129,   130,   131,    -1,   133,
     134,    -1,    90,    -1,    92,    93,    94,    -1,    96,    -1,
      -1,    -1,    -1,    -1,   148,   149,   150,   151,   152,   153,
     154,   155,   156,   157,   158,   159,    -1,    -1,    -1,   117,
      -1,    -1,   120,    -1,    -1,   123,    -1,   125,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   137,
      -1,    -1,    -1,   141,    -1,    -1,    -1,    -1,    45,    -1,
      -1,    -1,     3,    -1,   152,     6,     7,   155,   156,   157,
      11,    12,    13,   161,   162,    -1,    17,    18,    19,    20,
      21,    22,    23,    24,    25,    26,    -1,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      41,    42,    43,    44,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    53,    54,    55,    56,    57,    -1,    59,    60,
      -1,    -1,    63,    -1,    -1,   112,   113,   114,   115,   116,
      -1,    -1,    73,    74,    75,    -1,   123,   124,    -1,    80,
     127,   128,   129,   130,   131,    -1,   133,   134,    -1,    90,
      -1,    92,    93,    94,    -1,    96,    -1,    -1,    -1,    -1,
      -1,   148,   149,   150,   151,   152,   153,   154,   155,   156,
     157,   158,   159,    -1,    -1,    -1,   117,    -1,    -1,   120,
      -1,    -1,   123,    -1,   125,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   137,    -1,    -1,    -1,
     141,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     3,
      -1,   152,     6,     7,   155,   156,   157,    11,    12,    13,
     161,   162,    -1,    17,    18,    19,    20,    21,    22,    23,
      24,    25,    26,    -1,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    43,
      44,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    53,
      54,    55,    56,    57,    -1,    59,    60,   112,   113,    -1,
     115,   116,    -1,    -1,    -1,    -1,    -1,    -1,   123,    73,
      74,    75,   127,   128,   129,   130,   131,    -1,   133,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    90,    -1,    92,    93,
      94,    -1,    96,    -1,    -1,    -1,   151,   152,   153,   154,
     155,   156,   157,   158,   159,    -1,   110,   111,    -1,    -1,
      -1,    -1,    -1,   117,    -1,    -1,   120,    -1,    -1,   123,
      -1,   125,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   137,    -1,    -1,    -1,   141,    -1,    -1,
      -1,    -1,    45,    -1,    -1,    -1,     3,    -1,   152,     6,
       7,   155,   156,   157,    11,    12,    13,   161,   162,    -1,
      17,    18,    19,    20,    21,    22,    23,    24,    25,    26,
      -1,    28,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    40,    41,    42,    43,    44,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    53,    54,    55,    56,
      57,    -1,    59,    60,    -1,    -1,    63,    -1,    -1,   112,
     113,   114,   115,   116,    -1,    -1,    73,    74,    75,    -1,
     123,   124,    -1,    80,   127,   128,   129,   130,   131,    -1,
     133,   134,    -1,    90,    -1,    92,    93,    94,    -1,    96,
      -1,    -1,    -1,    -1,    -1,   148,   149,   150,   151,   152,
     153,   154,   155,   156,   157,   158,   159,    -1,    -1,    -1,
     117,    -1,    -1,   120,    -1,    -1,   123,    -1,   125,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     137,    -1,    -1,    -1,   141,    -1,    -1,    -1,    45,    -1,
      -1,    -1,    -1,     3,    -1,   152,     6,     7,   155,   156,
     157,    11,    12,    13,   161,   162,    -1,    17,    18,    19,
      20,    21,    22,    23,    24,    25,    26,    -1,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    41,    42,    43,    44,    45,    -1,    -1,    -1,    -1,
      -1,    -1,    52,    53,    54,    55,    56,    57,    -1,    59,
      60,    -1,    -1,    -1,    -1,   112,   113,   114,   115,   116,
      -1,    -1,    -1,    73,    74,    75,   123,   124,    -1,    -1,
     127,   128,   129,   130,   131,    -1,   133,   134,    -1,    -1,
      90,    -1,    92,    93,    94,    -1,    96,    -1,    -1,    -1,
      -1,   148,   149,   150,   151,   152,   153,   154,   155,   156,
     157,   158,   159,    -1,    -1,    -1,    -1,   117,    -1,    -1,
     120,    -1,    -1,   123,    -1,   125,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   137,    -1,    -1,
      -1,   141,    -1,    -1,    -1,    45,    -1,    -1,    -1,    -1,
       3,    -1,   152,     6,     7,   155,   156,   157,    11,    12,
      13,   161,   162,    -1,    17,    18,    19,    20,    21,    22,
      23,    24,    25,    26,    -1,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    41,    42,
      43,    44,    45,    -1,    -1,    -1,    -1,    -1,    -1,    52,
      53,    54,    55,    56,    57,    -1,    59,    60,    -1,    -1,
      -1,    -1,   112,   113,   114,   115,   116,    -1,    -1,    -1,
      73,    74,    75,   123,   124,    -1,    -1,   127,   128,   129,
     130,   131,    -1,   133,   134,    -1,    -1,    90,    -1,    92,
      93,    94,    -1,    96,    -1,    -1,    -1,    -1,   148,   149,
     150,   151,   152,   153,   154,   155,   156,   157,   158,   159,
      -1,    -1,    -1,    -1,   117,    -1,    -1,   120,    -1,    -1,
     123,    -1,   125,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   137,    -1,    -1,    -1,   141,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,     3,    -1,   152,
       6,     7,   155,   156,   157,    11,    12,    13,   161,   162,
      -1,    17,    18,    19,    20,    21,    22,    23,    24,    25,
      26,    -1,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    42,    43,    44,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    52,    53,    54,    55,
      56,    57,    -1,    59,    60,    -1,    -1,    -1,    -1,   112,
     113,   114,   115,   116,    -1,    -1,    -1,    73,    74,    75,
     123,   124,    -1,    -1,   127,   128,   129,   130,   131,    -1,
     133,   134,    -1,    -1,    90,    -1,    92,    93,    94,    -1,
      96,    -1,    -1,    -1,    -1,   148,   149,   150,   151,   152,
     153,   154,   155,   156,   157,   158,   159,    -1,    -1,    -1,
      -1,   117,    -1,    -1,   120,    -1,    -1,   123,    -1,   125,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   137,    -1,    -1,    -1,   141,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,     3,    -1,   152,     6,     7,   155,
     156,   157,    11,    12,    13,   161,   162,    -1,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    26,    -1,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    42,    43,    44,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    52,    53,    54,    55,    56,    57,    -1,
      59,    60,   112,   113,    -1,   115,   116,    -1,    -1,    -1,
      -1,    -1,    -1,   123,    73,    74,    75,   127,   128,   129,
     130,   131,    -1,   133,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    90,    -1,    92,    93,    94,    -1,    96,    -1,    -1,
      -1,    -1,   152,   153,   154,   155,   156,   157,   158,   159,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   117,    -1,
      -1,   120,    -1,    -1,   123,    -1,   125,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   137,    -1,
      -1,    -1,   141,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,     3,    -1,   152,     6,     7,   155,   156,   157,    11,
      12,    13,   161,   162,    -1,    17,    18,    19,    20,    21,
      22,    23,    24,    25,    26,    -1,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    41,
      42,    43,    44,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      52,    53,    54,    55,    56,    57,    -1,    59,    60,   112,
     113,    -1,    -1,   116,    -1,    -1,    -1,    -1,    -1,    -1,
     123,    73,    74,    75,   127,   128,   129,   130,   131,    -1,
     133,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    90,    -1,
      92,    93,    94,    -1,    96,    -1,    -1,    -1,    -1,    -1,
     153,   154,   155,   156,   157,   158,   159,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   117,    -1,    -1,   120,    -1,
      -1,   123,    -1,   125,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   137,    -1,    -1,    -1,   141,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     3,    -1,
     152,     6,     7,   155,   156,   157,    11,    12,    13,   161,
     162,    -1,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    -1,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    52,    53,    54,
      55,    56,    57,    -1,    59,    60,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    73,    74,
      75,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    90,    -1,    92,    93,    94,
      -1,    96,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   117,    -1,    -1,   120,    -1,    -1,   123,    -1,
     125,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   137,    -1,    -1,    -1,   141,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,     3,    -1,   152,     6,     7,
     155,   156,   157,    11,    12,    13,   161,   162,    -1,    17,
      18,    19,    20,    21,    22,    23,    24,    25,    26,    -1,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    41,    42,    43,    44,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    52,    53,    54,    55,    56,    57,
      -1,    59,    60,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    73,    74,    75,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    90,    -1,    92,    93,    94,    -1,    96,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   117,
      -1,    -1,   120,    -1,    -1,   123,    -1,   125,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   137,
      -1,    -1,    -1,   141,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,     3,    -1,   152,     6,     7,   155,   156,   157,
      11,    12,    13,   161,   162,    -1,    17,    18,    19,    20,
      21,    22,    23,    24,    25,    26,    -1,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      41,    42,    43,    44,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    52,    53,    54,    55,    56,    57,    -1,    59,    60,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    73,    74,    75,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    90,
      -1,    92,    93,    94,    -1,    96,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   117,    -1,    -1,   120,
      -1,    -1,   123,    -1,   125,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   137,    -1,    -1,    -1,
     141,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     3,
      -1,   152,     6,     7,   155,   156,   157,    11,    12,    13,
     161,   162,    -1,    17,    18,    19,    20,    21,    22,    23,
      24,    25,    26,    -1,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    43,
      44,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    52,    53,
      54,    55,    56,    57,    -1,    59,    60,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    73,
      74,    75,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    90,    -1,    92,    93,
      94,    -1,    96,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   117,    -1,    -1,   120,    -1,    -1,   123,
      -1,   125,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   137,    -1,    -1,    -1,   141,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,     3,    -1,   152,     6,
       7,   155,   156,   157,    11,    12,    13,   161,   162,    -1,
      17,    18,    19,    20,    21,    22,    23,    24,    25,    26,
      -1,    28,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    40,    41,    42,    43,    44,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    52,    53,    54,    55,    56,
      57,    -1,    59,    60,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    73,    74,    75,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    90,    -1,    92,    93,    94,    -1,    96,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     117,    -1,    -1,   120,    -1,    -1,   123,    -1,   125,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     137,    -1,    -1,    -1,   141,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,     3,    -1,   152,     6,     7,   155,   156,
     157,    11,    12,    13,   161,   162,    -1,    17,    18,    19,
      20,    21,    22,    23,    24,    25,    26,    -1,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    41,    42,    43,    44,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    52,    53,    54,    55,    56,    57,    -1,    59,
      60,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    73,    74,    75,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      90,    -1,    92,    93,    94,    -1,    96,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   117,    -1,    -1,
     120,    -1,    -1,   123,    -1,   125,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   137,    -1,    -1,
      -1,   141,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
       3,    -1,   152,     6,     7,   155,   156,   157,    11,    12,
      13,   161,   162,    -1,    17,    18,    19,    20,    21,    22,
      23,    24,    25,    26,    -1,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    41,    42,
      43,    44,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    52,
      53,    54,    55,    56,    57,    -1,    59,    60,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      73,    74,    75,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    90,    -1,    92,
      93,    94,    -1,    96,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   117,    -1,    -1,   120,    -1,    -1,
     123,    -1,   125,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   137,    -1,    -1,    -1,   141,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,     3,    -1,   152,
       6,     7,   155,   156,   157,    11,    12,    13,   161,   162,
      -1,    17,    18,    19,    20,    21,    22,    23,    24,    25,
      26,    -1,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    42,    43,    44,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    52,    53,    54,    55,
      56,    57,    -1,    59,    60,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    73,    74,    75,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    90,    -1,    92,    93,    94,    -1,
      96,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   117,    -1,    -1,   120,    -1,    -1,   123,    -1,   125,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   137,    -1,    -1,    -1,   141,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,     3,    -1,   152,     6,     7,   155,
     156,   157,    11,    12,    13,   161,   162,    -1,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    26,    -1,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    42,    43,    44,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    52,    53,    54,    55,    56,    57,    -1,
      59,    60,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    73,    74,    75,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    90,    -1,    92,    93,    94,    -1,    96,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   117,    -1,
      -1,   120,    -1,    -1,   123,    -1,   125,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   137,    -1,
      -1,    -1,   141,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,     3,    -1,   152,     6,     7,   155,   156,   157,    11,
      12,    13,   161,   162,    -1,    17,    18,    19,    20,    21,
      22,    23,    24,    25,    26,    -1,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    41,
      42,    43,    44,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      52,    53,    54,    55,    56,    57,    -1,    59,    60,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    73,    74,    75,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    90,    -1,
      92,    93,    94,    -1,    96,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   117,    -1,    -1,   120,    -1,
      -1,   123,    -1,   125,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   137,    -1,    -1,    -1,   141,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     3,    -1,
     152,     6,     7,   155,   156,   157,    11,    12,    13,   161,
     162,    -1,    17,    18,    19,    20,    21,    22,    23,    24,
      25,    26,    -1,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    44,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    52,    53,    54,
      55,    56,    57,    -1,    59,    60,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    73,    74,
      75,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    90,    -1,    92,    93,    94,
      -1,    96,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   117,    -1,    -1,   120,    -1,    -1,   123,    -1,
     125,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   137,    -1,    -1,    -1,   141,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,     3,    -1,   152,     6,     7,
     155,   156,   157,    11,    12,    13,   161,   162,    -1,    17,
      18,    19,    20,    21,    22,    23,    24,    25,    26,    -1,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    41,    42,    43,    44,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    52,    53,    54,    55,    56,    57,
      -1,    59,    60,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    73,    74,    75,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    90,    -1,    92,    93,    94,    -1,    96,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   117,
      -1,    -1,   120,    -1,    -1,   123,    -1,   125,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   137,
      -1,    -1,    -1,   141,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,     3,    -1,   152,     6,     7,   155,   156,   157,
      11,    12,    13,   161,   162,    -1,    17,    18,    19,    20,
      21,    22,    23,    24,    25,    26,    -1,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      41,    42,    43,    44,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    52,    53,    54,    55,    56,    57,    -1,    59,    60,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    73,    74,    75,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    90,
      -1,    92,    93,    94,    -1,    96,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   117,    -1,    -1,   120,
      -1,    -1,   123,    -1,   125,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   137,    -1,    -1,    -1,
     141,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     3,
      -1,   152,     6,     7,   155,   156,   157,    11,    12,    13,
     161,   162,    -1,    17,    18,    19,    20,    21,    22,    23,
      24,    25,    26,    -1,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    43,
      44,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    52,    53,
      54,    55,    56,    57,    -1,    59,    60,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    73,
      74,    75,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    90,    -1,    92,    93,
      94,    -1,    96,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   117,    -1,    -1,   120,    -1,    -1,   123,
      -1,   125,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   137,    -1,    -1,    -1,   141,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,     3,    -1,   152,     6,
       7,   155,   156,   157,    11,    12,    13,   161,   162,    -1,
      17,    18,    19,    20,    21,    22,    23,    24,    25,    26,
      -1,    28,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    40,    41,    42,    43,    44,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    52,    53,    54,    55,    56,
      57,    -1,    59,    60,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    73,    74,    75,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    90,    -1,    92,    93,    94,    -1,    96,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     117,    -1,    -1,   120,    -1,    -1,   123,    -1,   125,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     137,    -1,    -1,    -1,   141,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,     3,    -1,   152,     6,     7,   155,   156,
     157,    11,    12,    13,   161,   162,    -1,    17,    18,    19,
      20,    21,    22,    23,    24,    25,    26,    -1,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    41,    42,    43,    44,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    52,    53,    54,    55,    56,    57,    -1,    59,
      60,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    73,    74,    75,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      90,    -1,    92,    93,    94,    -1,    96,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   117,    -1,    -1,
     120,    -1,    -1,   123,    -1,   125,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   137,    -1,    -1,
      -1,   141,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
       3,    -1,   152,     6,     7,   155,   156,   157,    11,    12,
      13,   161,   162,    -1,    17,    18,    19,    20,    21,    22,
      23,    24,    25,    26,    -1,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    41,    42,
      43,    44,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    52,
      53,    54,    55,    56,    57,    -1,    59,    60,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      73,    74,    75,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    90,    -1,    92,
      93,    94,    -1,    96,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   117,    -1,    -1,   120,    -1,    -1,
     123,    -1,   125,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   137,    -1,    -1,    -1,   141,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,     3,    -1,   152,
       6,     7,   155,   156,   157,    11,    12,    13,   161,   162,
      -1,    17,    18,    19,    20,    21,    22,    23,    24,    25,
      26,    -1,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    42,    43,    44,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    52,    53,    54,    55,
      56,    57,    -1,    59,    60,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    73,    74,    75,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    90,    -1,    92,    93,    94,    -1,
      96,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   117,    -1,    -1,   120,    -1,    -1,   123,    -1,   125,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   137,    -1,    -1,    -1,   141,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,     3,    -1,   152,     6,     7,   155,
     156,   157,    11,    12,    13,   161,   162,    -1,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    26,    -1,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    42,    43,    44,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    53,    54,    55,    56,    57,    -1,
      59,    60,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    73,    74,    75,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    90,    -1,    92,    93,    94,    -1,    96,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   117,    -1,
      -1,   120,    -1,    -1,   123,    -1,   125,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   137,    -1,
      -1,    -1,   141,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,     3,    -1,   152,     6,     7,   155,   156,   157,    11,
      12,    13,   161,   162,    -1,    17,    18,    19,    20,    21,
      22,    23,    24,    25,    26,    -1,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    41,
      42,    43,    44,    -1,    -1,    -1,    -1,    -1,    -1,    51,
      -1,    53,    54,    55,    56,    57,    -1,    59,    60,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    73,    74,    75,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    90,    -1,
      92,    93,    94,    -1,    96,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   117,    -1,    -1,   120,    -1,
      -1,   123,    -1,   125,   126,    -1,    -1,    -1,    -1,    -1,
     132,    -1,    -1,    -1,    -1,   137,    -1,    -1,    -1,   141,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,     3,    -1,    -1,
       6,     7,    -1,    -1,    -1,    11,    12,    13,    -1,   161,
     162,    17,    18,    19,    20,    21,    22,    23,    24,    25,
      26,    -1,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    42,    43,    44,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    52,    53,    54,    55,
      56,    57,    -1,    59,    60,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    73,    74,    75,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    90,    -1,    92,    93,    94,    44,
      96,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    53,    54,
      55,    -1,    -1,    58,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   117,    -1,    -1,   120,    -1,    -1,   123,    -1,   125,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    83,    -1,
      -1,   137,     3,    -1,    -1,   141,    -1,    92,    93,    94,
      -1,    96,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   155,
     156,    -1,    -1,    -1,    -1,   161,   162,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      41,    42,    43,    44,    -1,    -1,    -1,   132,    -1,    -1,
      -1,    52,    53,    54,    55,    56,    57,    -1,    -1,    -1,
      -1,    62,    -1,    -1,   149,    -1,    -1,   152,    -1,    -1,
      -1,     3,    73,    74,    75,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    90,
      91,    -1,    93,    94,    -1,    -1,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    41,
      42,    43,    44,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      52,    53,    54,    55,    56,    57,    -1,    -1,    -1,    -1,
      62,    -1,    -1,    -1,    -1,    -1,   137,    -1,    -1,    -1,
     141,    73,    74,    75,    -1,   146,    -1,    -1,   149,    -1,
      -1,   152,    -1,    -1,    -1,    -1,   157,    -1,    90,    91,
      -1,    93,    94,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,     3,    -1,    -1,    -1,   137,    -1,    -1,    -1,   141,
      -1,    -1,    -1,    -1,   146,    -1,    -1,   149,    -1,    -1,
     152,    -1,    -1,    -1,    -1,   157,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    41,
      42,    43,    44,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      52,    53,    54,    55,    56,    57,    -1,    -1,    -1,    -1,
      62,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
       3,    73,    74,    75,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    90,    91,
      -1,    93,    94,    -1,    -1,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    41,    42,
      43,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    52,
      53,    54,    55,    56,    57,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   137,    -1,    -1,    -1,   141,
      73,    74,    75,    -1,   146,    -1,    -1,   149,    -1,    -1,
     152,    -1,    -1,    -1,    -1,   157,    -1,    90,    91,    -1,
      93,    94,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
       3,    -1,    -1,    -1,   137,    -1,    -1,    -1,   141,    -1,
      -1,    -1,    -1,   146,    -1,    -1,   149,    -1,    -1,   152,
      -1,    -1,    -1,    -1,   157,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    41,    42,
      43,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      53,    54,    55,    56,    57,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      73,    74,    75,    -1,    -1,     0,     1,    80,     3,     4,
      -1,    -1,    -1,     8,     9,    10,    -1,    90,    -1,    -1,
      93,    94,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    -1,
      -1,    -1,    47,    48,    -1,    -1,    -1,    -1,    53,    54,
      55,    56,    57,    -1,   137,    -1,    61,    -1,   141,    -1,
      -1,    66,    67,    68,    69,    70,    71,    72,    73,    74,
      75,    -1,    -1,    -1,   157,    80,    81,    82,    -1,    84,
      85,    86,    87,    88,    89,    90,    91,    -1,    93,    94,
      -1,    -1,    97,    98,    99,   100,   101,   102,   103,   104,
     105,   106,   107,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   122,     1,    -1,
       3,     4,    -1,    -1,    -1,     8,     9,    10,    -1,    -1,
     135,    -1,   137,    -1,    -1,   140,   141,    -1,    -1,    -1,
      -1,   146,   147,    -1,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    41,    42,
      43,    -1,    -1,    -1,    47,    48,    -1,    50,    -1,    -1,
      53,    54,    55,    56,    57,    -1,    -1,    -1,    61,    -1,
      -1,    -1,    -1,    66,    67,    68,    69,    70,    71,    72,
      73,    74,    75,    -1,    -1,    -1,    -1,    80,    81,    82,
      -1,    84,    85,    86,    87,    88,    89,    90,    91,    -1,
      93,    94,    -1,    -1,    97,    98,    99,   100,   101,   102,
     103,   104,   105,   106,   107,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   122,
       1,    -1,     3,     4,    -1,    -1,    -1,     8,     9,    10,
      -1,    -1,   135,    -1,   137,    -1,    -1,   140,   141,    -1,
      -1,    -1,    -1,   146,   147,    -1,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      41,    42,    43,    -1,    -1,    -1,    47,    48,    -1,    50,
      -1,    -1,    53,    54,    55,    56,    57,    -1,    -1,    -1,
      61,    -1,    -1,    -1,    -1,    66,    67,    68,    69,    70,
      71,    72,    73,    74,    75,    -1,    -1,    -1,    -1,    80,
      81,    82,    -1,    84,    85,    86,    87,    88,    89,    90,
      91,    -1,    93,    94,    -1,    -1,    97,    98,    99,   100,
     101,   102,   103,   104,   105,   106,   107,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   122,     1,    -1,     3,     4,    -1,    -1,    -1,     8,
       9,    10,    -1,    -1,   135,    -1,   137,    -1,    -1,   140,
     141,    -1,    -1,    -1,    -1,   146,   147,    -1,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    42,    43,    -1,    -1,    -1,    47,    48,
      -1,    50,    -1,    -1,    53,    54,    55,    56,    57,    -1,
      -1,    -1,    61,    -1,    -1,    -1,    -1,    66,    67,    68,
      69,    70,    71,    72,    73,    74,    75,    -1,    -1,    -1,
      -1,    80,    81,    82,    -1,    84,    85,    86,    87,    88,
      89,    90,    91,    -1,    93,    94,    -1,    -1,    97,    98,
      99,   100,   101,   102,   103,   104,   105,   106,   107,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   122,     1,    -1,     3,     4,    -1,    -1,
      -1,     8,     9,    10,    -1,    -1,   135,    -1,   137,    -1,
      -1,   140,   141,    -1,    -1,    -1,    -1,   146,   147,    -1,
      27,    28,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    40,    41,    42,    43,    -1,    -1,    -1,
      47,    48,    -1,    -1,    -1,    -1,    53,    54,    55,    56,
      57,    -1,    -1,    -1,    61,    -1,    -1,    -1,    65,    66,
      67,    68,    69,    70,    71,    72,    73,    74,    75,    -1,
      -1,    -1,    -1,    80,    81,    82,    -1,    84,    85,    86,
      87,    88,    89,    90,    91,    -1,    93,    94,    -1,    -1,
      97,    98,    99,   100,   101,   102,   103,   104,   105,   106,
     107,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,     1,   122,     3,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   135,    -1,
     137,    -1,    -1,   140,   141,    -1,    -1,    -1,    -1,   146,
     147,    28,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    40,    41,    42,    43,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    52,    53,    54,    55,    56,
      57,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,     1,    -1,     3,    73,    74,    75,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    90,    91,    -1,    93,    94,    -1,    -1,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    41,    42,    43,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    52,    53,    54,    55,    56,    57,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     137,    -1,    -1,    -1,   141,    73,    74,    75,    -1,   146,
       3,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    90,    91,    -1,    93,    94,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    41,    42,
      43,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    52,
      53,    54,    55,    56,    57,    -1,    -1,    -1,    -1,   137,
      -1,    -1,    -1,   141,    -1,    -1,    -1,    -1,   146,     3,
      73,    74,    75,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    17,    -1,    -1,    -1,    90,    91,    -1,
      93,    94,    -1,    -1,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    43,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    52,    53,
      54,    55,    56,    57,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   137,    -1,    -1,    -1,   141,    73,
      74,    75,    -1,   146,   147,     3,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    90,    91,    -1,    93,
      94,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    41,    42,    43,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    52,    53,    54,    55,    56,    57,
      -1,    -1,    -1,   137,    -1,    -1,    -1,   141,    -1,    -1,
      -1,    -1,   146,    -1,    -1,    73,    74,    75,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    90,    91,     4,    93,    94,    -1,     8,     9,
      10,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    27,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    47,    48,   137,
      50,    -1,    -1,   141,    -1,    -1,    -1,    -1,   146,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    66,    67,    68,    69,
      70,    71,    72,    -1,    -1,    -1,    76,    77,    78,    -1,
      80,    81,    82,    -1,    84,    85,    86,    87,    88,    89,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    97,    -1,    -1,
      -1,   101,   102,   103,   104,   105,   106,   107,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,     1,   122,     3,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   135,    -1,    -1,    -1,    -1,
     140,    -1,    -1,    -1,    -1,    -1,   146,    -1,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    41,    42,    43,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    53,    54,    55,    56,    57,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,     3,    73,    74,    75,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      90,    -1,    -1,    93,    94,    -1,    -1,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      41,    42,    43,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    53,    54,    55,    56,    57,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   137,    -1,    -1,
      -1,   141,    73,    74,    75,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    90,
      91,    -1,    93,    94,     3,    -1,    -1,     6,     7,    -1,
      -1,    -1,    11,    12,    13,    -1,    -1,    -1,    17,    18,
      19,    20,    21,    22,    23,    24,    25,    26,    -1,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    42,    43,    44,   137,    -1,    -1,    -1,
     141,   142,    -1,    52,    53,    54,    55,    56,    57,    -1,
      59,    60,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    73,    74,    75,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    90,    -1,    92,    93,    94,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   117,     3,
      -1,   120,    -1,    -1,    -1,    -1,   125,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   137,    -1,
      -1,    -1,   141,    -1,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    42,    43,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    52,    53,
      54,    55,    56,    57,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     3,    73,
      74,    75,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    90,    91,    -1,    93,
      94,    -1,    -1,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    41,    42,    43,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    52,    53,    54,
      55,    56,    57,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   137,    -1,    -1,   140,   141,    73,    74,
      75,     3,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    90,    91,    -1,    93,    94,
      -1,    -1,    -1,    -1,    -1,    -1,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    41,
      42,    43,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    53,    54,    55,    56,    57,    -1,    -1,    -1,    -1,
      -1,    -1,   137,    -1,    -1,    -1,   141,    -1,    -1,    -1,
       3,    73,    74,    75,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    90,    91,
      -1,    93,    94,    -1,    -1,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    41,    42,
      43,    44,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      53,    54,    55,    56,    57,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   137,    -1,    -1,    -1,   141,
      73,    74,    75,     3,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    90,    -1,    -1,
      93,    94,    -1,    -1,    -1,    -1,    -1,    -1,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    41,    42,    43,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    53,    54,    55,    56,    57,    -1,    -1,
      -1,    -1,    -1,    -1,   137,    -1,    -1,    -1,   141,    -1,
      -1,    -1,     3,    73,    74,    75,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      90,    91,    -1,    93,    94,    -1,    -1,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      41,    42,    43,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    53,    54,    55,    56,    57,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   137,    -1,    -1,
      -1,   141,    73,    74,    75,     3,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    90,
      91,    -1,    93,    94,    -1,    -1,    -1,    -1,    -1,    -1,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    41,    42,    43,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    53,    54,    55,    56,    57,
      -1,    -1,    -1,    -1,    -1,    -1,   137,    -1,    -1,    -1,
     141,    -1,    -1,    -1,     3,    73,    74,    75,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    90,    -1,    -1,    93,    94,    -1,    -1,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    42,    43,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    56,    57,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   137,
      -1,    -1,    -1,   141,    73,    74,    75,     4,    -1,    -1,
      -1,     8,     9,    10,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    90,    -1,    -1,    93,    94,    -1,    -1,    -1,    -1,
      27,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      47,    48,    -1,    50,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   137,    66,
      67,    68,   141,    70,    71,    72,    -1,    -1,    -1,    76,
      77,    78,    -1,    80,    81,    82,    -1,    84,    85,    86,
      87,    88,    89,     4,    -1,    -1,    -1,     8,     9,    10,
      97,    -1,    -1,    -1,   101,   102,   103,   104,   105,   106,
     107,    -1,    -1,    -1,    -1,    -1,    27,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   122,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    47,    48,   135,    50,
      -1,    -1,    -1,   140,    58,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    66,    67,    68,    -1,    70,
      71,    72,    -1,    -1,    -1,    76,    77,    78,    -1,    80,
      81,    82,    -1,    84,    85,    86,    87,    88,    89,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    97,    -1,    -1,    -1,
     101,   102,   103,   104,   105,   106,   107,    -1,   112,   113,
     114,   115,   116,    -1,    -1,    -1,    -1,    -1,    -1,   123,
     124,   122,    -1,   127,   128,   129,   130,   131,    79,   133,
     134,    -1,    -1,    -1,   135,    -1,    -1,    -1,    -1,   140,
      -1,    -1,    -1,    -1,   148,   149,   150,   151,   152,   153,
     154,   155,   156,   157,   158,   159,    -1,    -1,    -1,    -1,
      -1,   112,   113,   114,   115,   116,    -1,    -1,    -1,    -1,
      -1,    -1,   123,   124,    -1,    -1,   127,   128,   129,   130,
     131,    -1,   133,   134,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   148,   149,   150,
     151,   152,   153,   154,   155,   156,   157,   158,   159
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int16 yystos[] =
{
       0,   143,   144,   145,   166,   167,     1,     3,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    41,    42,    43,    52,    53,    54,    55,    56,    57,
      73,    74,    75,    90,    91,    93,    94,   137,   141,   146,
     209,   229,   282,   283,   284,   306,   307,   309,   310,   311,
     312,   316,   317,   318,   361,   362,   379,   382,   384,     1,
     284,     1,    44,     0,     1,     4,     8,     9,    10,    27,
      47,    48,    61,    66,    67,    68,    69,    70,    71,    72,
      80,    81,    82,    84,    85,    86,    87,    88,    89,    97,
      98,    99,   100,   101,   102,   103,   104,   105,   106,   107,
     122,   135,   140,   146,   147,   168,   169,   170,   172,   173,
     174,   175,   178,   179,   181,   182,   183,   184,   185,   186,
     189,   190,   191,   194,   196,   201,   202,   203,   204,   208,
     222,   231,   234,   235,   236,   237,   238,   245,   246,   255,
     256,   259,   270,   271,   277,   278,   279,    56,    74,    52,
     351,   311,   351,    44,   306,   164,   108,   378,   282,   382,
      44,    52,    58,    62,   121,   141,   149,   152,   157,   161,
     288,   290,   292,   294,   295,   297,   298,   299,   301,   382,
       0,    91,   307,   310,   382,    52,   290,    87,   306,   137,
     317,   382,   378,    91,   139,   164,   383,     0,   280,   281,
     284,   142,    44,     6,   122,   388,    44,   391,     1,   306,
     308,   309,   379,   382,   391,    44,   188,    44,    44,    44,
      44,    73,    75,    98,   254,   257,   258,   382,   384,    49,
     379,   382,    44,     4,    49,    44,     4,   388,    44,   200,
     308,   198,   199,   200,    44,    44,   388,    44,   108,   391,
      44,   149,   152,   292,   294,   298,   299,   382,    46,    47,
     209,   229,   306,   308,   362,   382,    48,   279,   313,   140,
     141,   384,   385,     7,    11,    12,    13,    17,    18,    19,
      20,    21,    22,    23,    24,    25,    26,    44,    59,    60,
      92,    96,   117,   120,   123,   125,   152,   155,   156,   157,
     161,   162,   282,   285,   286,   287,   308,   309,   332,   334,
     340,   343,   344,   345,   346,   347,   349,   382,   388,   389,
      44,   149,   152,   280,   295,   297,   298,   382,   290,    49,
     110,   111,   319,   320,   321,   322,   332,   346,   382,    63,
      80,   157,   296,   306,   332,   308,     3,    44,    52,   161,
     293,   297,   351,   382,    52,   293,   297,   351,   306,   382,
     288,    44,    62,   289,    44,    52,    62,    52,   149,   152,
     157,   293,   297,   351,   382,   293,   297,   288,   138,   306,
     306,    91,   164,   306,   384,   141,   385,    45,    46,   146,
     147,   320,   379,   380,   388,     6,    49,   380,   392,   393,
     380,     0,    47,    44,   292,   294,    58,    56,    57,    74,
     363,   364,   379,   379,   380,    17,   195,   280,   280,   382,
     382,   382,   142,    52,    58,   164,   261,    58,    49,   379,
     197,   392,   280,    49,   152,   291,   292,   294,   298,   301,
      47,    46,   380,   381,   176,   177,   388,   280,   140,   251,
     252,   253,   282,   361,   388,   149,   152,   298,   379,   382,
     392,    44,    52,    52,   293,   380,    44,    52,   149,   152,
     293,   382,   138,   254,   382,   292,   323,   379,    44,   292,
      79,   352,   353,   382,    91,   388,   314,   379,   378,   383,
      52,   332,   345,   348,    44,    52,   308,   345,    44,    44,
      44,   341,   382,   332,   378,   332,   332,   332,   332,   332,
     332,   109,    46,    44,    49,   118,   333,   112,   113,   114,
     115,   116,   123,   124,   127,   128,   129,   130,   131,   133,
     134,   148,   149,   150,   151,   152,   153,   154,   155,   156,
     157,   158,   159,    44,    51,    62,   132,    44,    51,   132,
      51,    52,    51,   132,     7,    13,    62,     6,     7,    13,
     149,   152,   298,   382,   294,   382,   294,    45,    45,   149,
     152,   294,   382,   138,    62,   332,    63,    80,   157,   298,
     299,   301,   382,    44,   149,   152,   298,   382,   293,   382,
      44,    62,   293,    44,   289,   280,    63,   296,   288,   280,
      63,   296,   293,    52,   293,   297,   351,    52,   293,   297,
     351,   306,   289,   138,    52,   149,   152,   293,   297,   298,
     300,   306,   306,   385,   378,   383,     0,   147,   280,    46,
      45,   205,    58,    45,    46,   288,    44,   319,   382,    45,
      58,    46,   193,    46,    45,    45,    47,    52,    47,   308,
      91,   207,   308,   167,   382,   260,    45,    45,    45,   198,
      44,   152,   200,    45,    45,    46,    49,    45,   108,   109,
      46,   288,    64,   152,   138,    45,   149,   152,   298,   382,
      47,   280,    52,    52,   293,   138,   149,   152,   306,    58,
      83,    92,    93,    94,    96,   149,   152,   304,   305,   306,
     366,   371,   372,   373,    79,   230,   280,   382,   372,   373,
     354,    49,    47,    94,   370,   292,     1,    14,   315,   332,
     378,   148,   149,   150,   151,   152,   153,   154,   155,   156,
     157,   350,    45,    46,   109,   149,   152,   157,   298,   108,
      45,    46,    44,   280,    49,   342,    45,   333,   287,    52,
     332,    52,   332,   332,   332,   332,   332,    52,   332,    52,
     332,    52,   332,    52,   332,   332,   332,   332,    52,   332,
      52,   332,    52,   332,    52,   332,    52,   332,    52,   332,
      52,   332,    52,   332,    52,   332,    52,   332,    52,   332,
      52,   332,     3,     3,     3,     3,     3,     3,     3,   152,
     382,   138,    45,    45,   306,    92,   302,   303,   304,   294,
      45,   306,   138,   292,   294,   295,   298,   306,   382,   332,
     382,   138,   280,   293,   293,   152,   293,   382,    45,   138,
     280,    63,   296,   280,   288,    45,    63,    45,    63,   293,
     293,   289,   288,    52,   149,   152,   293,   297,   300,   306,
     293,    52,    52,   293,   149,   152,   149,   152,   293,   297,
     298,   383,   280,   280,     4,    49,   388,   167,   176,   347,
     388,   394,   380,    47,   280,    47,    49,     4,   187,   388,
     380,   388,   394,    45,   284,   292,    49,   291,    47,   291,
      50,    47,   167,   277,   198,    44,    50,   280,   137,   141,
     379,   386,    47,   392,   284,     4,    47,    49,   136,   192,
     388,   390,   251,    96,   369,   253,   180,   306,   292,   388,
     152,   138,    45,   152,     1,    62,   224,   319,    44,    44,
     366,    94,    93,    26,    44,   335,   336,   337,   338,   340,
     382,   371,   305,    58,    96,    47,    49,   132,   310,    47,
      49,    45,    58,    79,   119,   217,   288,    81,   355,   356,
     365,   241,   352,   373,   309,    45,   332,    51,   126,   132,
     332,   332,    52,   332,    45,    45,   306,    45,   149,   152,
      52,   332,   332,   379,    45,    44,    79,   306,    45,    44,
     303,    45,   306,    45,    45,   306,    45,   382,   292,   295,
     138,   138,   149,   152,   306,    45,    45,    45,   306,   293,
      45,   306,   292,   294,   295,   306,    45,    63,    45,   372,
     302,   288,   293,    52,    52,   293,   293,   293,   293,   152,
      50,    58,    45,   171,    58,    46,   193,   192,   292,   373,
     132,    50,   308,   379,    47,    58,   390,   280,    45,   164,
     139,   164,   387,   108,    45,    50,    44,   109,   335,    97,
     247,   167,   373,    47,   306,    47,   108,   225,    47,   280,
     332,   339,   148,   149,   320,   335,   220,   308,   233,    44,
      58,    96,   132,   371,   372,   373,   374,     1,   332,   218,
       1,    46,    47,    49,   210,    46,    76,    77,    78,   357,
     360,     1,    47,    69,    76,    77,    78,   146,   172,   173,
     174,   175,   178,   179,   183,   186,   189,   191,   194,   196,
     201,   202,   203,   204,   238,   245,   246,   256,   262,   263,
     264,   265,   267,   268,   269,   270,   272,   273,   275,   277,
      49,    47,    49,   132,   290,    45,     3,     3,    45,    45,
     332,   332,   332,    45,    45,    45,    45,    45,   332,   332,
      45,    45,   138,    45,    45,   306,   152,   306,    45,    45,
     306,    45,    45,   306,    45,   292,   295,   293,   293,   176,
     394,   304,   262,   388,   394,    45,   373,    47,   220,   292,
      47,   200,    45,   304,   141,   379,   379,   141,   379,   285,
       4,    49,   280,    75,   362,   206,    48,    95,   140,   208,
     222,   236,   238,   245,   246,   248,   249,   267,   269,   277,
      65,    47,   369,    45,    45,   337,   338,    47,    96,   366,
     367,   368,   149,   152,   221,   297,   298,   174,   324,   325,
     327,   328,   280,   319,   335,   308,    58,    96,    79,   375,
      47,    58,   219,    79,   211,   212,   356,   311,   359,   382,
     358,    49,    79,    79,    79,   264,    50,   146,   265,   147,
      36,    38,   142,   161,   276,   308,   316,   382,   239,   220,
      45,   332,   332,    45,    45,    45,    45,    45,   288,    50,
     193,    47,   292,   192,    47,    47,   387,   387,   109,    45,
     288,   382,   382,   382,   108,    44,    49,   226,   366,   366,
     335,   217,   149,   152,   297,   324,   146,   329,   330,   379,
      50,    46,   146,   147,    45,    47,    58,   369,   320,   335,
     376,   377,   382,    47,    49,   332,     1,   216,   332,   332,
     292,    15,    16,   213,   351,   365,   266,   147,   242,   308,
     384,    79,    44,    47,   262,   368,    47,   373,    47,    47,
     288,    58,    58,   251,   280,    44,    47,   227,   210,   330,
     325,    58,   232,   147,   327,    46,    47,    49,   320,    47,
      47,    58,    46,    52,    44,    49,    45,   210,   373,   214,
     359,   262,    27,    48,    80,   243,    44,   149,   152,   298,
      44,   332,   280,    50,   217,    47,   207,   250,   109,    45,
     228,   324,   326,    47,   243,   327,   327,    47,   320,   377,
     217,    46,   351,    50,    47,   244,   292,   280,    44,    44,
      44,   152,   280,   210,    45,   240,   210,    47,    47,   369,
      87,    88,   223,    47,   331,   332,   292,    47,    52,   210,
     215,   373,    45,   280,   280,   280,    44,    45,   374,   243,
     373,   373,   292,   217,   274,   373,    45,    45,    45,   280,
     274,   244,   132,   226,   217,   373,   210,    47,    49,    58,
     274,   274,   274,    45,   308,   227,   210,   217,   319,   274,
     369,   210,    47,   226,   227
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int16 yyr1[] =
{
       0,   165,   166,   166,   166,   166,   166,   166,   166,   167,
     167,   167,   167,   168,   168,   168,   168,   168,   168,   168,
     169,   169,   169,   169,   169,   169,   169,   169,   169,   169,
     169,   169,   169,   169,   169,   169,   169,   169,   169,   171,
     170,   172,   173,   174,   174,   174,   174,   174,   175,   175,
     176,   177,   177,   178,   178,   178,   180,   179,   181,   181,
     182,   182,   183,   183,   183,   183,   184,   185,   185,   186,
     186,   187,   187,   188,   188,   189,   189,   189,   190,   190,
     191,   191,   191,   191,   192,   192,   192,   193,   193,   194,
     195,   195,   196,   196,   196,   197,   198,   199,   199,   200,
     200,   200,   201,   202,   203,   204,   204,   204,   204,   205,
     204,   204,   204,   206,   204,   204,   207,   207,   208,   208,
     208,   208,   208,   208,   208,   208,   208,   208,   208,   209,
     209,   209,   209,   210,   211,   210,   210,   212,   210,   210,
     213,   214,   215,   213,   216,   216,   217,   218,   219,   217,
     217,   217,   220,   220,   221,   221,   221,   221,   221,   221,
     221,   222,   222,   222,   223,   223,   223,   224,   225,   225,
     226,   227,   228,   227,   229,   229,   229,   230,   230,   231,
     232,   233,   234,   234,   235,   236,   237,   237,   237,   237,
     237,   237,   239,   240,   238,   241,   242,   238,   243,   243,
     243,   243,   244,   244,   245,   247,   246,   246,   246,   248,
     248,   248,   248,   248,   248,   248,   248,   248,   250,   249,
     251,   251,   252,   252,   253,   253,   253,   253,   254,   254,
     254,   254,   254,   255,   255,   256,   256,   256,   257,   258,
     260,   259,   261,   259,   259,   262,   262,   262,   262,   262,
     263,   263,   264,   264,   264,   264,   264,   264,   264,   264,
     264,   264,   264,   264,   264,   264,   264,   264,   264,   264,
     264,   265,   265,   265,   265,   266,   265,   267,   268,   269,
     269,   269,   269,   269,   270,   271,   272,   272,   272,   273,
     273,   273,   273,   273,   273,   273,   273,   273,   273,   274,
     274,   274,   275,   276,   276,   276,   276,   277,   277,   278,
     278,   279,   279,   279,   279,   279,   279,   279,   279,   279,
     279,   280,   281,   281,   281,   281,   281,   281,   281,   282,
     282,   282,   282,   283,   283,   283,   283,   283,   284,   284,
     285,   285,   286,   286,   287,   287,   287,   288,   288,   288,
     288,   288,   288,   289,   290,   290,   290,   290,   290,   290,
     290,   291,   291,   291,   291,   292,   292,   292,   292,   292,
     292,   292,   292,   292,   292,   292,   292,   292,   292,   292,
     292,   292,   292,   292,   292,   292,   292,   292,   292,   293,
     293,   293,   293,   293,   293,   293,   293,   293,   293,   293,
     293,   293,   293,   293,   293,   293,   293,   294,   294,   294,
     294,   294,   294,   294,   294,   294,   294,   294,   294,   294,
     294,   294,   294,   294,   294,   295,   295,   295,   295,   295,
     295,   295,   295,   295,   295,   295,   295,   295,   295,   295,
     296,   296,   296,   296,   296,   296,   297,   297,   297,   297,
     297,   297,   297,   297,   297,   298,   298,   298,   298,   299,
     299,   300,   300,   300,   300,   300,   300,   300,   301,   301,
     301,   301,   301,   301,   301,   301,   301,   302,   302,   302,
     303,   303,   304,   304,   304,   305,   305,   306,   306,   307,
     307,   307,   308,   309,   309,   309,   309,   309,   309,   310,
     310,   310,   310,   310,   310,   310,   310,   311,   311,   311,
     313,   314,   312,   315,   315,   315,   316,   317,   317,   318,
     318,   318,   318,   318,   318,   318,   318,   318,   318,   318,
     318,   318,   318,   319,   319,   320,   320,   321,   322,   323,
     323,   324,   324,   325,   325,   326,   326,   327,   327,   327,
     327,   327,   327,   327,   328,   329,   329,   330,   330,   331,
     332,   332,   333,   333,   334,   334,   334,   334,   334,   334,
     334,   334,   334,   334,   334,   334,   335,   336,   336,   337,
     337,   338,   339,   338,   338,   338,   340,   341,   341,   342,
     343,   343,   343,   343,   343,   344,   344,   344,   345,   345,
     345,   345,   345,   345,   345,   345,   345,   345,   345,   345,
     345,   346,   346,   346,   346,   346,   346,   346,   346,   346,
     346,   346,   346,   346,   346,   346,   346,   346,   347,   347,
     347,   347,   347,   347,   347,   347,   347,   347,   348,   348,
     349,   349,   349,   349,   349,   349,   349,   349,   349,   349,
     349,   349,   349,   349,   349,   349,   349,   349,   349,   349,
     349,   349,   349,   349,   349,   349,   349,   349,   349,   349,
     349,   349,   349,   349,   349,   349,   349,   349,   349,   349,
     349,   349,   349,   349,   349,   349,   349,   349,   349,   349,
     349,   349,   350,   350,   350,   350,   350,   350,   350,   350,
     350,   350,   351,   351,   352,   354,   353,   353,   355,   355,
     357,   356,   358,   356,   359,   359,   360,   360,   360,   361,
     361,   362,   362,   362,   363,   363,   363,   364,   364,   365,
     365,   366,   366,   366,   366,   367,   367,   368,   368,   369,
     369,   370,   370,   371,   371,   371,   371,   371,   371,   371,
     372,   372,   372,   373,   373,   373,   373,   374,   374,   374,
     374,   374,   374,   374,   374,   375,   375,   376,   376,   376,
     376,   377,   377,   378,   379,   379,   379,   380,   380,   380,
     381,   381,   382,   382,   382,   382,   382,   382,   382,   382,
     383,   383,   383,   383,   383,   384,   384,   385,   385,   385,
     386,   386,   386,   386,   386,   386,   387,   387,   387,   387,
     388,   388,   389,   389,   389,   389,   390,   390,   390,   391,
     391,   392,   393,   393,   393,   393,   393,   393,   394,   394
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
       1,     1,     2,     2,     3,     0,     5,     6,     7,     8,
       8,     8,     9,     7,     5,     2,     2,     2,     2,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     2,
       4,     2,     5,     1,     1,     1,     1,     1,     0,     1,
       2,     1,     2,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     2,     2,     3,     4,     4,     0,     2,
       2,     3,     1,     1,     2,     3,     3,     4,     1,     2,
       1,     0,     1,     3,     1,     1,     2,     2,     2,     3,
       3,     2,     0,     4,     2,     2,     1,     3,     4,     5,
       4,     1,     1,     5,     0,     2,     3,     3,     1,     2,
       2,     2,     3,     4,     4,     5,     5,     4,     3,     4,
       4,     3,     3,     4,     5,     6,     6,     5,     5,     1,
       2,     3,     4,     5,     6,     4,     5,     4,     6,     5,
       5,     6,     5,     6,     3,     4,     4,     1,     2,     4,
       5,     6,     4,     6,     5,     5,     4,     5,     6,     5,
       6,     3,     4,     4,     5,     2,     2,     3,     3,     3,
       3,     1,     2,     2,     2,     2,     2,     3,     3,     4,
       1,     1,     2,     3,     2,     1,     3,     4,     2,     3,
       3,     4,     5,     3,     4,     3,     2,     2,     1,     3,
       4,     1,     2,     2,     2,     2,     2,     3,     1,     2,
       3,     3,     4,     3,     4,     1,     2,     1,     1,     2,
       1,     4,     1,     2,     1,     1,     1,     1,     2,     1,
       1,     1,     1,     2,     1,     2,     2,     3,     2,     1,
       1,     1,     2,     1,     2,     1,     2,     1,     4,     5,
       0,     0,     5,     2,     4,     1,     1,     1,     2,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       0,     1,     2,     1,     0,     1,     0,     1,     2,     2,
       3,     4,     4,     1,     3,     1,     2,     1,     4,     1,
       1,     1,     1,     1,     3,     3,     3,     3,     2,     2,
       3,     1,     3,     4,     2,     2,     1,     1,     3,     1,
       3,     1,     0,     2,     1,     1,     3,     3,     0,     1,
       5,     5,     3,     3,     2,     1,     2,     2,     1,     1,
       1,     2,     1,     1,     1,     1,     2,     2,     2,     5,
       2,     1,     1,     1,     2,     2,     3,     1,     4,     3,
       4,     5,     5,     5,     6,     6,     2,     2,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     5,
       5,     3,     3,     3,     3,     5,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       5,     5,     3,     3,     3,     3,     3,     5,     2,     2,
       2,     2,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     0,     1,     0,     3,     0,     1,     3,
       0,     4,     0,     6,     1,     1,     1,     1,     1,     2,
       2,     1,     1,     1,     1,     1,     1,     1,     0,     1,
       0,     1,     1,     2,     2,     1,     0,     1,     2,     2,
       0,     1,     0,     4,     1,     1,     5,     2,     4,     5,
       1,     1,     2,     1,     3,     2,     0,     3,     3,     4,
       4,     3,     4,     5,     6,     2,     0,     1,     3,     2,
       4,     2,     2,     3,     1,     1,     1,     1,     1,     1,
       1,     0,     2,     4,     1,     3,     1,     2,     3,     4,
       3,     2,     2,     3,     2,     1,     2,     1,     2,     3,
       2,     4,     1,     3,     1,     3,     3,     2,     2,     2,
       2,     1,     2,     2,     2,     1,     1,     1,     1,     3,
       0,     1,     3,     5,     1,     3,     3,     5,     1,     1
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
#line 5998 "CParse/parser.y"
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
#line 10216 "CParse/parser.c"
    break;

  case 3: /* program: PARSETYPE parm END  */
#line 6010 "CParse/parser.y"
                                    {
                 top = Copy(Getattr((yyvsp[-1].p),"type"));
		 Delete((yyvsp[-1].p));
               }
#line 10225 "CParse/parser.c"
    break;

  case 4: /* program: PARSETYPE error  */
#line 6014 "CParse/parser.y"
                                 {
                 top = 0;
               }
#line 10233 "CParse/parser.c"
    break;

  case 5: /* program: PARSEPARM parm END  */
#line 6017 "CParse/parser.y"
                                    {
                 top = (yyvsp[-1].p);
               }
#line 10241 "CParse/parser.c"
    break;

  case 6: /* program: PARSEPARM error  */
#line 6020 "CParse/parser.y"
                                 {
                 top = 0;
               }
#line 10249 "CParse/parser.c"
    break;

  case 7: /* program: PARSEPARMS LPAREN parms RPAREN END  */
#line 6023 "CParse/parser.y"
                                                    {
                 top = (yyvsp[-2].pl);
               }
#line 10257 "CParse/parser.c"
    break;

  case 8: /* program: PARSEPARMS error  */
#line 6026 "CParse/parser.y"
                                  {
                 top = 0;
               }
#line 10265 "CParse/parser.c"
    break;

  case 9: /* interface: interface declaration  */
#line 6031 "CParse/parser.y"
                                           {  
                   /* add declaration to end of linked list (the declaration isn't always a single declaration, sometimes it is a linked list itself) */
                   if (currentDeclComment != NULL) {
		     set_comment((yyvsp[0].node), currentDeclComment);
		     currentDeclComment = NULL;
                   }                                      
                   appendChild((yyvsp[-1].node),(yyvsp[0].node));
                   (yyval.node) = (yyvsp[-1].node);
               }
#line 10279 "CParse/parser.c"
    break;

  case 10: /* interface: interface DOXYGENSTRING  */
#line 6040 "CParse/parser.y"
                                             {
		   /* swig4ada: a plain comment (the meta attribute 'ada:plain' of its text, see 'set_comment_after') does not
		      take the place of one which Doxygen reads and which waits for its declaration: that one keeps its side,
		      as it does where the two stand together, with no token between them (the scanner sees to that). */
		   if (currentDeclComment && Getmeta((yyvsp[0].str), "ada:plain") && !Getmeta(currentDeclComment, "ada:plain")) {
		     Delete((yyvsp[0].str));
		   } else {
		     Delete(currentDeclComment);
		     currentDeclComment = (yyvsp[0].str);
		   }
                   (yyval.node) = (yyvsp[-1].node);
               }
#line 10296 "CParse/parser.c"
    break;

  case 11: /* interface: interface DOXYGENPOSTSTRING  */
#line 6052 "CParse/parser.y"
                                                 {
                   Node *node = lastChild((yyvsp[-1].node));
                   if (node) {
                     set_comment_after(node, (yyvsp[0].str));     /* swig4ada: it may be of the last parameter. */
		   } else {
		     Delete((yyvsp[0].str));
		   }
                   (yyval.node) = (yyvsp[-1].node);
               }
#line 10310 "CParse/parser.c"
    break;

  case 12: /* interface: %empty  */
#line 6061 "CParse/parser.y"
                        {
                   (yyval.node) = new_node("top");
               }
#line 10318 "CParse/parser.c"
    break;

  case 16: /* declaration: SEMI  */
#line 6069 "CParse/parser.y"
                      { (yyval.node) = 0; }
#line 10324 "CParse/parser.c"
    break;

  case 17: /* declaration: error  */
#line 6070 "CParse/parser.y"
                       {
		  if (cparse_unknown_directive) {
		      Swig_error(cparse_file, cparse_line, "Unknown directive '%s'.\n", cparse_unknown_directive);
		  } else {
		      Swig_error(cparse_file, cparse_line, "Syntax error in input(1).\n");
		  }
		  Exit(EXIT_FAILURE);
               }
#line 10337 "CParse/parser.c"
    break;

  case 18: /* declaration: c_constructor_decl  */
#line 6079 "CParse/parser.y"
                                    { 
                  if ((yyval.node)) {
   		      add_symbols((yyval.node));
                  }
                  (yyval.node) = (yyvsp[0].node); 
	       }
#line 10348 "CParse/parser.c"
    break;

  case 19: /* declaration: error CONVERSIONOPERATOR  */
#line 6095 "CParse/parser.y"
                                          {
                  (yyval.node) = 0;
		  Delete((yyvsp[0].str));
                  skip_decl();
               }
#line 10358 "CParse/parser.c"
    break;

  case 39: /* $@1: %empty  */
#line 6131 "CParse/parser.y"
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
#line 10404 "CParse/parser.c"
    break;

  case 40: /* extend_directive: EXTEND options classkeyopt idcolon LBRACE $@1 cpp_members RBRACE  */
#line 6171 "CParse/parser.y"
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
#line 10446 "CParse/parser.c"
    break;

  case 41: /* apply_directive: APPLY typemap_parm LBRACE tm_list RBRACE  */
#line 6214 "CParse/parser.y"
                                                           {
                    (yyval.node) = new_node("apply");
                    Setattr((yyval.node),"pattern",Getattr((yyvsp[-3].p),"pattern"));
		    appendChild((yyval.node),(yyvsp[-1].p));
               }
#line 10456 "CParse/parser.c"
    break;

  case 42: /* clear_directive: CLEAR tm_list SEMI  */
#line 6224 "CParse/parser.y"
                                     {
		 (yyval.node) = new_node("clear");
		 appendChild((yyval.node),(yyvsp[-1].p));
               }
#line 10465 "CParse/parser.c"
    break;

  case 43: /* constant_directive: CONSTANT identifier EQUAL definetype SEMI  */
#line 6238 "CParse/parser.y"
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
#line 10500 "CParse/parser.c"
    break;

  case 44: /* constant_directive: CONSTANT type declarator def_args SEMI  */
#line 6268 "CParse/parser.y"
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
#line 10528 "CParse/parser.c"
    break;

  case 45: /* constant_directive: CONSTANT type direct_declarator LPAREN parms RPAREN cv_ref_qualifier def_args SEMI  */
#line 6293 "CParse/parser.y"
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
#line 10551 "CParse/parser.c"
    break;

  case 46: /* constant_directive: CONSTANT error SEMI  */
#line 6311 "CParse/parser.y"
                                     {
		 Swig_warning(WARN_PARSE_BAD_VALUE,cparse_file,cparse_line,"Bad constant value (ignored).\n");
		 (yyval.node) = 0;
	       }
#line 10560 "CParse/parser.c"
    break;

  case 47: /* constant_directive: CONSTANT error END  */
#line 6315 "CParse/parser.y"
                                    {
		 Swig_error(cparse_file,cparse_line,"Missing semicolon (';') after %%constant.\n");
		 Exit(EXIT_FAILURE);
	       }
#line 10569 "CParse/parser.c"
    break;

  case 48: /* echo_directive: ECHO HBLOCK  */
#line 6326 "CParse/parser.y"
                             {
		 char temp[64];
		 Replace((yyvsp[0].str),"$file",cparse_file, DOH_REPLACE_ANY);
		 snprintf(temp, sizeof(temp),"%d", cparse_line);
		 Replace((yyvsp[0].str),"$line",temp,DOH_REPLACE_ANY);
		 Printf(stderr,"%s\n", (yyvsp[0].str));
		 Delete((yyvsp[0].str));
                 (yyval.node) = 0;
	       }
#line 10583 "CParse/parser.c"
    break;

  case 49: /* echo_directive: ECHO string  */
#line 6335 "CParse/parser.y"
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
#line 10598 "CParse/parser.c"
    break;

  case 50: /* stringtype: string LBRACE parm RBRACE  */
#line 6348 "CParse/parser.y"
                                          {		 
                 (yyval.node) = NewHash();
                 Setattr((yyval.node),"value",(yyvsp[-3].str));
		 Setattr((yyval.node),"type",Getattr((yyvsp[-1].p),"type"));
               }
#line 10608 "CParse/parser.c"
    break;

  case 51: /* fname: string  */
#line 6355 "CParse/parser.y"
                       {
                 (yyval.node) = NewHash();
                 Setattr((yyval.node),"value",(yyvsp[0].str));
              }
#line 10617 "CParse/parser.c"
    break;

  case 53: /* fragment_directive: FRAGMENT LPAREN fname COMMA kwargs RPAREN HBLOCK  */
#line 6370 "CParse/parser.y"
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
#line 10632 "CParse/parser.c"
    break;

  case 54: /* fragment_directive: FRAGMENT LPAREN fname COMMA kwargs RPAREN LBRACE  */
#line 6380 "CParse/parser.y"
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
#line 10652 "CParse/parser.c"
    break;

  case 55: /* fragment_directive: FRAGMENT LPAREN fname RPAREN SEMI  */
#line 6395 "CParse/parser.y"
                                                     {
		   (yyval.node) = new_node("fragment");
		   Setattr((yyval.node),"value",Getattr((yyvsp[-2].node),"value"));
		   Setattr((yyval.node),"type",Getattr((yyvsp[-2].node),"type"));
		   Setattr((yyval.node),"emitonly","1");
		 }
#line 10663 "CParse/parser.c"
    break;

  case 56: /* @2: %empty  */
#line 6408 "CParse/parser.y"
                                                             {
		     /* swig4ada: a comment which waits for its declaration here stands ahead of this directive, in the file
		        which has the directive, and is of no declaration of the file which is read: upstream gives it to the
		        first of those (as a comment ahead of any other directive is that directive's, and is seen no more).
		        A tool which drafts an interface file writes such comments ahead of its '%include's. */
		     if (currentDeclComment) {
		       Delete(currentDeclComment);
		       currentDeclComment = NULL;
		     }
		     (yyval.loc).filename = Copy(cparse_file);
		     (yyval.loc).line = cparse_line;
		     scanner_set_location((yyvsp[-1].str),1);
                     if ((yyvsp[-2].node)) { 
		       String *maininput = Getattr((yyvsp[-2].node), "maininput");
		       if (maininput)
		         scanner_set_main_input_file(NewString(maininput));
		     }
               }
#line 10686 "CParse/parser.c"
    break;

  case 57: /* include_directive: includetype options string BEGINFILE @2 interface ENDOFFILE  */
#line 6425 "CParse/parser.y"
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
#line 10741 "CParse/parser.c"
    break;

  case 58: /* includetype: INCLUDE  */
#line 6477 "CParse/parser.y"
                         { (yyval.includetype) = INCLUDE_INCLUDE; }
#line 10747 "CParse/parser.c"
    break;

  case 59: /* includetype: IMPORT  */
#line 6478 "CParse/parser.y"
                         { (yyval.includetype) = INCLUDE_IMPORT; ++import_mode;}
#line 10753 "CParse/parser.c"
    break;

  case 60: /* inline_directive: INLINE HBLOCK  */
#line 6485 "CParse/parser.y"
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
#line 10776 "CParse/parser.c"
    break;

  case 61: /* inline_directive: INLINE LBRACE  */
#line 6503 "CParse/parser.y"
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
#line 10803 "CParse/parser.c"
    break;

  case 62: /* insert_directive: HBLOCK  */
#line 6537 "CParse/parser.y"
                          {
                 (yyval.node) = new_node("insert");
		 Setattr((yyval.node),"code",(yyvsp[0].str));
		 Delete((yyvsp[0].str));
	       }
#line 10813 "CParse/parser.c"
    break;

  case 63: /* insert_directive: INSERT LPAREN idstring RPAREN string  */
#line 6542 "CParse/parser.y"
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
#line 10828 "CParse/parser.c"
    break;

  case 64: /* insert_directive: INSERT LPAREN idstring RPAREN HBLOCK  */
#line 6552 "CParse/parser.y"
                                                      {
		 (yyval.node) = new_node("insert");
		 Setattr((yyval.node),"section",(yyvsp[-2].id));
		 Setattr((yyval.node),"code",(yyvsp[0].str));
		 Delete((yyvsp[0].str));
               }
#line 10839 "CParse/parser.c"
    break;

  case 65: /* insert_directive: INSERT LPAREN idstring RPAREN LBRACE  */
#line 6558 "CParse/parser.y"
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
#line 10855 "CParse/parser.c"
    break;

  case 66: /* module_directive: MODULE options idstring  */
#line 6576 "CParse/parser.y"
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
#line 10896 "CParse/parser.c"
    break;

  case 67: /* native_directive: NATIVE LPAREN identifier RPAREN storage_class identifier SEMI  */
#line 6619 "CParse/parser.y"
                                                                                                  {
                 (yyval.node) = new_node("native");
		 Setattr((yyval.node),"name",(yyvsp[-4].id));
		 Setattr((yyval.node),"wrap:name",(yyvsp[-1].id));
		 Delete((yyvsp[-2].str));
	         add_symbols((yyval.node));
	       }
#line 10908 "CParse/parser.c"
    break;

  case 68: /* native_directive: NATIVE LPAREN identifier RPAREN storage_class type declarator SEMI  */
#line 6626 "CParse/parser.y"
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
#line 10931 "CParse/parser.c"
    break;

  case 69: /* pragma_directive: PRAGMA pragma_lang identifier EQUAL pragma_arg  */
#line 6653 "CParse/parser.y"
                                                                  {
                 (yyval.node) = new_node("pragma");
		 Setattr((yyval.node),"lang",(yyvsp[-3].id));
		 Setattr((yyval.node),"name",(yyvsp[-2].id));
		 Setattr((yyval.node),"value",(yyvsp[0].str));
	       }
#line 10942 "CParse/parser.c"
    break;

  case 70: /* pragma_directive: PRAGMA pragma_lang identifier  */
#line 6659 "CParse/parser.y"
                                              {
		(yyval.node) = new_node("pragma");
		Setattr((yyval.node),"lang",(yyvsp[-1].id));
		Setattr((yyval.node),"name",(yyvsp[0].id));
	      }
#line 10952 "CParse/parser.c"
    break;

  case 73: /* pragma_lang: LPAREN identifier RPAREN  */
#line 6670 "CParse/parser.y"
                                         { (yyval.id) = (yyvsp[-1].id); }
#line 10958 "CParse/parser.c"
    break;

  case 74: /* pragma_lang: %empty  */
#line 6671 "CParse/parser.y"
                       { (yyval.id) = "swig"; }
#line 10964 "CParse/parser.c"
    break;

  case 75: /* rename_directive: rename_namewarn declarator idstring SEMI  */
#line 6678 "CParse/parser.y"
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
#line 11015 "CParse/parser.c"
    break;

  case 76: /* rename_directive: rename_namewarn LPAREN kwargs RPAREN declarator cpp_const SEMI  */
#line 6724 "CParse/parser.y"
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
#line 11066 "CParse/parser.c"
    break;

  case 77: /* rename_directive: rename_namewarn LPAREN kwargs RPAREN string SEMI  */
#line 6770 "CParse/parser.y"
                                                                 {
		if ((yyvsp[-5].intvalue)) {
		  Swig_name_rename_add(Namespaceprefix,(yyvsp[-1].str),0,(yyvsp[-3].node),0);
		} else {
		  Swig_name_namewarn_add(Namespaceprefix,(yyvsp[-1].str),0,(yyvsp[-3].node));
		}
		(yyval.node) = 0;
		scanner_clear_rename();
              }
#line 11080 "CParse/parser.c"
    break;

  case 78: /* rename_namewarn: RENAME  */
#line 6781 "CParse/parser.y"
                         {
		    (yyval.intvalue) = 1;
                }
#line 11088 "CParse/parser.c"
    break;

  case 79: /* rename_namewarn: NAMEWARN  */
#line 6784 "CParse/parser.y"
                           {
                    (yyval.intvalue) = 0;
                }
#line 11096 "CParse/parser.c"
    break;

  case 80: /* feature_directive: FEATURE LPAREN idstring featattr RPAREN declarator cpp_const stringbracesemi  */
#line 6811 "CParse/parser.y"
                                                                                                 {
                    String *val = (yyvsp[0].str) ? NewString((yyvsp[0].str)) : NewString("1");
                    new_feature((yyvsp[-5].id), val, (yyvsp[-4].node), (yyvsp[-2].decl).id, (yyvsp[-2].decl).type, (yyvsp[-2].decl).parms, (yyvsp[-1].dtype).qualifier);
                    (yyval.node) = 0;
                    scanner_clear_rename();
                  }
#line 11107 "CParse/parser.c"
    break;

  case 81: /* feature_directive: FEATURE LPAREN idstring COMMA stringnum featattr RPAREN declarator cpp_const SEMI  */
#line 6817 "CParse/parser.y"
                                                                                                      {
                    String *val = Len((yyvsp[-5].str)) ? (yyvsp[-5].str) : 0;
                    new_feature((yyvsp[-7].id), val, (yyvsp[-4].node), (yyvsp[-2].decl).id, (yyvsp[-2].decl).type, (yyvsp[-2].decl).parms, (yyvsp[-1].dtype).qualifier);
                    (yyval.node) = 0;
                    scanner_clear_rename();
                  }
#line 11118 "CParse/parser.c"
    break;

  case 82: /* feature_directive: FEATURE LPAREN idstring featattr RPAREN stringbracesemi  */
#line 6825 "CParse/parser.y"
                                                                            {
                    String *val = (yyvsp[0].str) ? NewString((yyvsp[0].str)) : NewString("1");
                    new_feature((yyvsp[-3].id), val, (yyvsp[-2].node), 0, 0, 0, 0);
                    (yyval.node) = 0;
                    scanner_clear_rename();
                  }
#line 11129 "CParse/parser.c"
    break;

  case 83: /* feature_directive: FEATURE LPAREN idstring COMMA stringnum featattr RPAREN SEMI  */
#line 6831 "CParse/parser.y"
                                                                                 {
                    String *val = Len((yyvsp[-3].str)) ? (yyvsp[-3].str) : 0;
                    new_feature((yyvsp[-5].id), val, (yyvsp[-2].node), 0, 0, 0, 0);
                    (yyval.node) = 0;
                    scanner_clear_rename();
                  }
#line 11140 "CParse/parser.c"
    break;

  case 85: /* stringbracesemi: SEMI  */
#line 6840 "CParse/parser.y"
                       { (yyval.str) = 0; }
#line 11146 "CParse/parser.c"
    break;

  case 86: /* stringbracesemi: PARMS LPAREN parms RPAREN SEMI  */
#line 6841 "CParse/parser.y"
                                                 { (yyval.str) = (yyvsp[-2].pl); }
#line 11152 "CParse/parser.c"
    break;

  case 87: /* featattr: COMMA idstring EQUAL stringnum featattr  */
#line 6844 "CParse/parser.y"
                                                              {
		  (yyval.node) = NewHash();
		  Setattr((yyval.node),"name",(yyvsp[-3].id));
		  Setattr((yyval.node),"value",(yyvsp[-1].str));
		  if ((yyvsp[0].node)) set_nextSibling((yyval.node), (yyvsp[0].node));
		}
#line 11163 "CParse/parser.c"
    break;

  case 88: /* featattr: %empty  */
#line 6850 "CParse/parser.y"
                         {
		  (yyval.node) = 0;
		}
#line 11171 "CParse/parser.c"
    break;

  case 89: /* varargs_directive: VARARGS LPAREN varargs_parms RPAREN declarator cpp_const SEMI  */
#line 6857 "CParse/parser.y"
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
#line 11211 "CParse/parser.c"
    break;

  case 91: /* varargs_parms: NUM_INT COMMA parm  */
#line 6894 "CParse/parser.y"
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
#line 11240 "CParse/parser.c"
    break;

  case 92: /* typemap_directive: TYPEMAP LPAREN typemap_type RPAREN tm_list stringbrace  */
#line 6928 "CParse/parser.y"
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
#line 11264 "CParse/parser.c"
    break;

  case 93: /* typemap_directive: TYPEMAP LPAREN typemap_type RPAREN tm_list SEMI  */
#line 6947 "CParse/parser.y"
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
#line 11279 "CParse/parser.c"
    break;

  case 94: /* typemap_directive: TYPEMAP LPAREN typemap_type RPAREN tm_list EQUAL typemap_parm SEMI  */
#line 6957 "CParse/parser.y"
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
#line 11295 "CParse/parser.c"
    break;

  case 95: /* typemap_type: kwargs  */
#line 6972 "CParse/parser.y"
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
#line 11320 "CParse/parser.c"
    break;

  case 96: /* tm_list: tm_list_builder  */
#line 6994 "CParse/parser.y"
                                 {
		 (yyval.p) = (yyvsp[0].pbuilder).parms;
	       }
#line 11328 "CParse/parser.c"
    break;

  case 97: /* tm_list_builder: typemap_parm  */
#line 6999 "CParse/parser.y"
                              {
                 (yyval.pbuilder).parms = (yyval.pbuilder).last = (yyvsp[0].p);
	       }
#line 11336 "CParse/parser.c"
    break;

  case 98: /* tm_list_builder: tm_list_builder COMMA typemap_parm  */
#line 7002 "CParse/parser.y"
                                                        {
		 // Build a linked list in the order specified, but avoiding
		 // a right recursion rule because "Right recursion uses up
		 // space on the Bison stack in proportion to the number of
		 // elements in the sequence".
		 set_nextSibling((yyvsp[-2].pbuilder).last, (yyvsp[0].p));
		 (yyval.pbuilder).parms = (yyvsp[-2].pbuilder).parms;
		 (yyval.pbuilder).last = (yyvsp[0].p);
	       }
#line 11350 "CParse/parser.c"
    break;

  case 99: /* typemap_parm: type plain_declarator  */
#line 7013 "CParse/parser.y"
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
#line 11367 "CParse/parser.c"
    break;

  case 100: /* typemap_parm: LPAREN parms RPAREN  */
#line 7025 "CParse/parser.y"
                                     {
                  (yyval.p) = new_node("typemapitem");
		  Setattr((yyval.p),"pattern",(yyvsp[-1].pl));
		  /*		  Setattr($$,"multitype",$parms); */
               }
#line 11377 "CParse/parser.c"
    break;

  case 101: /* typemap_parm: LPAREN parms RPAREN LPAREN parms RPAREN  */
#line 7030 "CParse/parser.y"
                                                                      {
		 (yyval.p) = new_node("typemapitem");
		 Setattr((yyval.p),"pattern", (yyvsp[-4].pl));
		 /*                 Setattr($$,"multitype",$in); */
		 Setattr((yyval.p),"parms",(yyvsp[-1].pl));
               }
#line 11388 "CParse/parser.c"
    break;

  case 102: /* types_directive: TYPES LPAREN parms RPAREN stringbracesemi  */
#line 7043 "CParse/parser.y"
                                                            {
                   (yyval.node) = new_node("types");
		   Setattr((yyval.node),"parms",(yyvsp[-2].pl));
                   if ((yyvsp[0].str))
		     Setattr((yyval.node),"convcode",NewString((yyvsp[0].str)));
               }
#line 11399 "CParse/parser.c"
    break;

  case 103: /* template_directive: SWIGTEMPLATE LPAREN idstringopt RPAREN idcolonnt LESSTHAN valparms GREATERTHAN SEMI  */
#line 7055 "CParse/parser.y"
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
                          swig4ada_work_out_decltypes(templnode);     /* swig4ada */
                          swig4ada_weigh_the_constraints(templnode, nn);     /* swig4ada */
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
#line 11689 "CParse/parser.c"
    break;

  case 104: /* warn_directive: WARN string  */
#line 7346 "CParse/parser.y"
                             {
		  Swig_warning(0,cparse_file, cparse_line,"%s\n", (yyvsp[0].str));
		  (yyval.node) = 0;
               }
#line 11698 "CParse/parser.c"
    break;

  case 105: /* c_declaration: c_decl  */
#line 7356 "CParse/parser.y"
                         {
                    (yyval.node) = (yyvsp[0].node); 
                    if ((yyval.node)) {
   		      add_symbols((yyval.node));
                      default_arguments((yyval.node));
   	            }
                }
#line 11710 "CParse/parser.c"
    break;

  case 109: /* $@3: %empty  */
#line 7369 "CParse/parser.y"
                                       {
		  if (Strcmp((yyvsp[-1].str),"C") == 0) {
		    cparse_externc = 1;
		  }
		}
#line 11720 "CParse/parser.c"
    break;

  case 110: /* c_declaration: EXTERN string LBRACE $@3 interface RBRACE  */
#line 7373 "CParse/parser.y"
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
#line 11764 "CParse/parser.c"
    break;

  case 111: /* c_declaration: cpp_lambda_decl  */
#line 7412 "CParse/parser.y"
                                  {
		  (yyval.node) = (yyvsp[0].node);
		  SWIG_WARN_NODE_BEGIN((yyval.node));
		  Swig_warning(WARN_CPP11_LAMBDA, cparse_file, cparse_line, "Lambda expressions and closures are not fully supported yet.\n");
		  SWIG_WARN_NODE_END((yyval.node));
		}
#line 11775 "CParse/parser.c"
    break;

  case 112: /* c_declaration: USING idcolon EQUAL aliased_type SEMI  */
#line 7418 "CParse/parser.y"
                                                        {     /* swig4ada: upstream has 'type plain_declarator' in the place of 'aliased_type'. */
		  /* Convert using statement to a typedef statement */
		  (yyval.node) = new_node("cdecl");
		  Setattr((yyval.node),"type",(yyvsp[-1].decl).defarg);
		  Setattr((yyval.node),"storage","typedef");
		  Setattr((yyval.node),"name",(yyvsp[-3].str));
		  /* swig4ada: an alias of a function type ('using Callback = void (const Reset&);') keeps its parameters,
		     as a typedef of one does ('typedef void Callback (const Reset&);'). 'plain_declarator' takes the
		     function off the declarator, which is right for a parameter, and the alias was one of 'void'. */
		  if ((yyvsp[-1].decl).parms && swig4ada_refers_to_a_function((yyvsp[-1].decl).type)) {
		    Setattr((yyval.node),"parms",(yyvsp[-1].decl).parms);     /* A reference to a function, as a typedef of one has them. */
		  } else if ((yyvsp[-1].decl).parms) {
		    SwigType_add_function((yyvsp[-1].decl).type, (yyvsp[-1].decl).parms);
		    Setattr((yyval.node),"kind","function");
		    Setattr((yyval.node),"parms",(yyvsp[-1].decl).parms);
		  }
		  Setattr((yyval.node),"decl",(yyvsp[-1].decl).type);
		  SetFlag((yyval.node),"typealias");
		  swig4ada_take_typedef_alignment((yyval.node), Getattr((yyval.node),"storage"));     /* swig4ada: what an attribute of the alias states. */
		  add_symbols((yyval.node));
		}
#line 11801 "CParse/parser.c"
    break;

  case 113: /* $@4: %empty  */
#line 7439 "CParse/parser.y"
                                                                                         {
		  template_parameters = (yyvsp[-3].tparms);     /* swig4ada: as in 'cpp_template_decl'. */
		}
#line 11809 "CParse/parser.c"
    break;

  case 114: /* c_declaration: TEMPLATE LESSTHAN template_parms GREATERTHAN requires_clause_opt USING $@4 idcolon EQUAL aliased_type SEMI  */
#line 7441 "CParse/parser.y"
                                                  {
		  template_parameters = currentOuterClass ? Getattr(currentOuterClass, "template_parameters") : 0;
		  /* Convert alias template to a "template" typedef statement */
		  (yyval.node) = new_node("template");
		  Setattr((yyval.node),"type",(yyvsp[-1].decl).defarg);
		  Setattr((yyval.node),"storage","typedef");
		  Setattr((yyval.node),"name",(yyvsp[-3].str));
		  if ((yyvsp[-1].decl).parms && !swig4ada_refers_to_a_function((yyvsp[-1].decl).type))     /* swig4ada: an alias of a function type, as above. */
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
#line 11834 "CParse/parser.c"
    break;

  case 116: /* aliased_type: type plain_declarator  */
#line 7466 "CParse/parser.y"
                                        {
		  (yyval.decl) = (yyvsp[0].decl);
		  (yyval.decl).defarg = (yyvsp[-1].type);
		}
#line 11843 "CParse/parser.c"
    break;

  case 117: /* aliased_type: AUTO plain_declarator ARROW cpp_trailing_rettype  */
#line 7470 "CParse/parser.y"
                                                                   {
		  (yyval.decl) = (yyvsp[-2].decl);
		  (yyval.decl).defarg = (yyvsp[0].type);
		}
#line 11852 "CParse/parser.c"
    break;

  case 118: /* c_decl: storage_class type declarator cpp_const initializer c_decl_tail  */
#line 7480 "CParse/parser.y"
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
	      Setattr((yyval.node),"parms",swig4ada_address_the_variable_lengths(decl, (yyvsp[-3].decl).parms));     /* swig4ada */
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
	      swig4ada_take_member_alignment((yyval.node));     /* swig4ada */
	      Delete((yyvsp[-5].str));
           }
#line 11961 "CParse/parser.c"
    break;

  case 119: /* c_decl: storage_class type declarator cpp_const EQUAL error SEMI  */
#line 7584 "CParse/parser.y"
                                                                      {
	      String *decl = (yyvsp[-4].decl).type;
	      (yyval.node) = new_node("cdecl");
	      decl = swig4ada_qualified_declarator((yyvsp[-4].decl).type, &(yyvsp[-3].dtype).qualifier, &(yyvsp[-3].dtype).refqualifier);     /* swig4ada */
	      Setattr((yyval.node), "refqualifier", (yyvsp[-3].dtype).refqualifier);
	      Setattr((yyval.node), "type", (yyvsp[-5].type));
	      Setattr((yyval.node), "storage", (yyvsp[-6].str));
	      Setattr((yyval.node), "name", (yyvsp[-4].decl).id);
	      Setattr((yyval.node), "decl", decl);
	      Setattr((yyval.node), "parms", swig4ada_address_the_variable_lengths(decl, (yyvsp[-4].decl).parms));     /* swig4ada */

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
#line 12011 "CParse/parser.c"
    break;

  case 120: /* c_decl: storage_class idcolon AUTO declarator cpp_const ARROW cpp_trailing_rettype after_the_trailing_type initializer c_decl_tail  */
#line 7634 "CParse/parser.y"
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
	      Setattr((yyval.node), "constraint", (yyvsp[-2].node) ? Constraint_combine("and", atom, (yyvsp[-2].node)) : atom);     /* swig4ada */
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
#line 12078 "CParse/parser.c"
    break;

  case 121: /* c_decl: storage_class auto_type declarator cpp_const ARROW cpp_trailing_rettype after_the_trailing_type initializer c_decl_tail  */
#line 7698 "CParse/parser.y"
                                                                                                                                     {
              (yyval.node) = new_node("cdecl");
	      if ((yyvsp[-2].node))
		Setattr((yyval.node), "constraint", (yyvsp[-2].node));     /* swig4ada */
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
#line 12145 "CParse/parser.c"
    break;

  case 122: /* c_decl: storage_class auto_type declarator cpp_const LBRACE  */
#line 7767 "CParse/parser.y"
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
#line 12193 "CParse/parser.c"
    break;

  case 123: /* c_decl: storage_class idcolon AUTO declarator cpp_const LBRACE  */
#line 7815 "CParse/parser.y"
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
#line 12241 "CParse/parser.c"
    break;

  case 124: /* c_decl: storage_class auto_type declarator cpp_const SEMI  */
#line 7862 "CParse/parser.y"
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
#line 12285 "CParse/parser.c"
    break;

  case 125: /* c_decl: storage_class auto_type declarator qualifiers_exception_specification EQUAL default_delete SEMI  */
#line 7906 "CParse/parser.y"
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
#line 12301 "CParse/parser.c"
    break;

  case 126: /* c_decl: storage_class idcolon AUTO declarator cpp_const SEMI  */
#line 7917 "CParse/parser.y"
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
#line 12347 "CParse/parser.c"
    break;

  case 127: /* c_decl: storage_class auto_type declarator EQUAL definetype SEMI  */
#line 7959 "CParse/parser.y"
                                                                      {
	      (yyval.node) = new_auto_variable((yyvsp[-5].str), (yyvsp[-4].str), &(yyvsp[-3].decl), &(yyvsp[-1].dtype));
	      Delete((yyvsp[-5].str));
	   }
#line 12356 "CParse/parser.c"
    break;

  case 128: /* c_decl: storage_class auto_type declarator EQUAL error SEMI  */
#line 7964 "CParse/parser.y"
                                                                 {
	      (yyval.node) = new_auto_variable((yyvsp[-5].str), (yyvsp[-4].str), &(yyvsp[-3].decl), NULL);
	      Delete((yyvsp[-5].str));
	   }
#line 12365 "CParse/parser.c"
    break;

  case 129: /* auto_type: AUTO  */
#line 7974 "CParse/parser.y"
                      { (yyval.str) = NewStringEmpty(); }
#line 12371 "CParse/parser.c"
    break;

  case 130: /* auto_type: type_qualifier AUTO  */
#line 7975 "CParse/parser.y"
                                     { (yyval.str) = (yyvsp[-1].str); }
#line 12377 "CParse/parser.c"
    break;

  case 131: /* auto_type: AUTO type_qualifier  */
#line 7976 "CParse/parser.y"
                                     { (yyval.str) = (yyvsp[0].str); }
#line 12383 "CParse/parser.c"
    break;

  case 132: /* auto_type: type_qualifier AUTO type_qualifier  */
#line 7977 "CParse/parser.y"
                                                                   {
		  (yyval.str) = (yyvsp[-2].str);
		  Append((yyval.str), (yyvsp[0].str));
	       }
#line 12392 "CParse/parser.c"
    break;

  case 133: /* c_decl_tail: SEMI  */
#line 7985 "CParse/parser.y"
                      { 
                   (yyval.node) = 0;
                   Clear(scanner_ccode); 
               }
#line 12401 "CParse/parser.c"
    break;

  case 134: /* $@5: %empty  */
#line 7989 "CParse/parser.y"
                       {
		 swig4ada_typedef_name++;     /* swig4ada: a further name of the declaration (see 'cparse_attribute'). */
		 swig4ada_asm_name++;         /* swig4ada: and see 'cparse_asm_label'. */
	       }
#line 12410 "CParse/parser.c"
    break;

  case 135: /* c_decl_tail: COMMA $@5 declarator cpp_const initializer c_decl_tail  */
#line 7992 "CParse/parser.y"
                                                                  {
		 (yyval.node) = new_node("cdecl");
		 (yyvsp[-3].decl).type = swig4ada_qualified_declarator((yyvsp[-3].decl).type, &(yyvsp[-2].dtype).qualifier, &(yyvsp[-2].dtype).refqualifier);     /* swig4ada */
		 Setattr((yyval.node),"refqualifier",(yyvsp[-2].dtype).refqualifier);
		 Setattr((yyval.node),"name",(yyvsp[-3].decl).id);
		 Setattr((yyval.node),"decl",(yyvsp[-3].decl).type);
		 Setattr((yyval.node),"parms",swig4ada_address_the_variable_lengths((yyvsp[-3].decl).type, (yyvsp[-3].decl).parms));     /* swig4ada */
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
#line 12443 "CParse/parser.c"
    break;

  case 136: /* c_decl_tail: COMMA COLON expr c_decl_tail  */
#line 8020 "CParse/parser.y"
                                                  {     /* swig4ada: a bit-field with no name (see 'swig4ada_less_unnamed_bits'). */
		 (yyval.node) = new_node("ada:bits");
		 Setattr((yyval.node),"bitfield",(yyvsp[-1].dtype).val);
		 set_nextSibling((yyval.node), (yyvsp[0].node));
	       }
#line 12453 "CParse/parser.c"
    break;

  case 137: /* $@6: %empty  */
#line 8025 "CParse/parser.y"
                        {
		 if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
		 cparse_end_of_braces();     /* swig4ada: upstream's rule ends with the closing brace. */
	       }
#line 12462 "CParse/parser.c"
    break;

  case 138: /* c_decl_tail: LBRACE $@6 c_decl_after_braces  */
#line 8028 "CParse/parser.y"
                                     {
		 (yyval.node) = (yyvsp[0].node);
	       }
#line 12470 "CParse/parser.c"
    break;

  case 139: /* c_decl_tail: error  */
#line 8031 "CParse/parser.y"
                       {
		   (yyval.node) = 0;
		   if (yychar == RPAREN) {
		       Swig_error(cparse_file, cparse_line, "Unexpected closing parenthesis (')').\n");
		   } else {
		       Swig_error(cparse_file, cparse_line, "Syntax error - possibly a missing semicolon (';').\n");
		   }
		   Exit(EXIT_FAILURE);
               }
#line 12484 "CParse/parser.c"
    break;

  case 140: /* c_decl_after_braces: END_OF_BRACES  */
#line 8044 "CParse/parser.y"
                                    {
		 (yyval.node) = 0;
	       }
#line 12492 "CParse/parser.c"
    break;

  case 141: /* @7: %empty  */
#line 8047 "CParse/parser.y"
                                      {
		 (yyval.str) = Copy(scanner_ccode);
		 Clear(scanner_ccode);
	       }
#line 12501 "CParse/parser.c"
    break;

  case 142: /* $@8: %empty  */
#line 8050 "CParse/parser.y"
                               {
		 swig4ada_typedef_name++;
		 swig4ada_asm_name++;
	       }
#line 12510 "CParse/parser.c"
    break;

  case 143: /* c_decl_after_braces: BRACES_AND_MORE @7 COMMA $@8 declarator cpp_const initializer c_decl_tail  */
#line 8053 "CParse/parser.y"
                                                                  {
		 (yyval.node) = new_node("cdecl");
		 (yyvsp[-3].decl).type = swig4ada_qualified_declarator((yyvsp[-3].decl).type, &(yyvsp[-2].dtype).qualifier, &(yyvsp[-2].dtype).refqualifier);     /* swig4ada */
		 Setattr((yyval.node),"refqualifier",(yyvsp[-2].dtype).refqualifier);
		 Setattr((yyval.node),"name",(yyvsp[-3].decl).id);
		 Setattr((yyval.node),"decl",(yyvsp[-3].decl).type);
		 Setattr((yyval.node),"parms",swig4ada_address_the_variable_lengths((yyvsp[-3].decl).type, (yyvsp[-3].decl).parms));     /* swig4ada */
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
#line 12544 "CParse/parser.c"
    break;

  case 145: /* value_in_brackets: error  */
#line 8087 "CParse/parser.y"
                      {
		(yyval.dtype) = default_dtype;
		(yyval.dtype).type = T_UNKNOWN;
		if (yychar != COMMA)
		  (yyval.dtype).val = Copy((yyvsp[(-1) - (1)].str));     /* An expression which the grammar has not, by its text. */
		if (skip_to_bracket_depth((yyvsp[-1].intvalue)) < 0) Exit(EXIT_FAILURE);
		yyclearin;
		yyerrok;
	      }
#line 12558 "CParse/parser.c"
    break;

  case 147: /* @9: %empty  */
#line 8099 "CParse/parser.y"
                                  {
		(yyval.str) = get_raw_text_balanced('(', ')');
		if (!(yyval.str)) {
		  Swig_error(cparse_file, cparse_line, "Missing ')'. Reached end of input.\n");
		  Exit(EXIT_FAILURE);
		}
		swig4ada_part_the_brackets((yyval.str));
	      }
#line 12571 "CParse/parser.c"
    break;

  case 148: /* @10: %empty  */
#line 8106 "CParse/parser.y"
                                {
		(yyval.intvalue) = bracket_depth();
	      }
#line 12579 "CParse/parser.c"
    break;

  case 149: /* initializer: VALUE_LPAREN @9 @10 value_in_brackets  */
#line 8108 "CParse/parser.y"
                                  {
		(yyval.dtype) = (yyvsp[0].dtype);
		Delete((yyvsp[-2].str));
	      }
#line 12588 "CParse/parser.c"
    break;

  case 150: /* initializer: COLON expr  */
#line 8112 "CParse/parser.y"
                           {
		(yyval.dtype) = default_dtype;
		(yyval.dtype).bitfield = (yyvsp[0].dtype).val;
	      }
#line 12597 "CParse/parser.c"
    break;

  case 151: /* initializer: COLON expr EQUAL expr  */
#line 8116 "CParse/parser.y"
                                                    {     /* swig4ada: a bit-field with an initial value, of C++20 ('bool on : 1 = false;'). */
		(yyval.dtype) = (yyvsp[0].dtype);
		(yyval.dtype).bitfield = (yyvsp[-2].dtype).val;
	      }
#line 12606 "CParse/parser.c"
    break;

  case 152: /* cpp_trailing_rettype: type  */
#line 8131 "CParse/parser.y"
                            {
		(yyval.type) = (yyvsp[0].type);
	      }
#line 12614 "CParse/parser.c"
    break;

  case 153: /* cpp_trailing_rettype: type cpp_trailing_declarator  */
#line 8134 "CParse/parser.y"
                                             {
		(yyval.type) = (yyvsp[-1].type);
		collapse_references((yyval.type), (yyvsp[0].type));
		SwigType_push((yyval.type), (yyvsp[0].type));
		Delete((yyvsp[0].type));
	      }
#line 12625 "CParse/parser.c"
    break;

  case 154: /* cpp_trailing_declarator: pointer  */
#line 8142 "CParse/parser.y"
                                  {
		(yyval.type) = (yyvsp[0].type);
	      }
#line 12633 "CParse/parser.c"
    break;

  case 155: /* cpp_trailing_declarator: pointer AND  */
#line 8145 "CParse/parser.y"
                            {
		(yyval.type) = (yyvsp[-1].type);
		SwigType_add_reference((yyval.type));
	      }
#line 12642 "CParse/parser.c"
    break;

  case 156: /* cpp_trailing_declarator: pointer LAND  */
#line 8149 "CParse/parser.y"
                             {
		(yyval.type) = (yyvsp[-1].type);
		SwigType_add_rvalue_reference((yyval.type));
	      }
#line 12651 "CParse/parser.c"
    break;

  case 157: /* cpp_trailing_declarator: AND  */
#line 8153 "CParse/parser.y"
                    {
		(yyval.type) = NewStringEmpty();
		SwigType_add_reference((yyval.type));
	      }
#line 12660 "CParse/parser.c"
    break;

  case 158: /* cpp_trailing_declarator: LAND  */
#line 8157 "CParse/parser.y"
                     {
		(yyval.type) = NewStringEmpty();
		SwigType_add_rvalue_reference((yyval.type));
	      }
#line 12669 "CParse/parser.c"
    break;

  case 159: /* cpp_trailing_declarator: direct_abstract_declarator  */
#line 8161 "CParse/parser.y"
                                           {
		(yyval.type) = (yyvsp[0].decl).type;
	      }
#line 12677 "CParse/parser.c"
    break;

  case 160: /* cpp_trailing_declarator: pointer direct_abstract_declarator  */
#line 8164 "CParse/parser.y"
                                                   {
		(yyval.type) = (yyvsp[-1].type);
		SwigType_push((yyval.type), (yyvsp[0].decl).type);
		Delete((yyvsp[0].decl).type);
	      }
#line 12687 "CParse/parser.c"
    break;

  case 161: /* cpp_lambda_decl: storage_class auto_type declarator EQUAL lambda_introducer lambda_template requires_clause_opt LPAREN parms RPAREN lambda_constexpr cpp_const lambda_body lambda_tail  */
#line 8179 "CParse/parser.y"
                                                                                                                                                                                        {
		  (yyval.node) = new_node("lambda");
		  Setattr((yyval.node),"name",(yyvsp[-11].decl).id);
		  Delete((yyvsp[-13].str));
		  add_symbols((yyval.node));
	        }
#line 12698 "CParse/parser.c"
    break;

  case 162: /* cpp_lambda_decl: storage_class auto_type declarator EQUAL lambda_introducer lambda_template requires_clause_opt LPAREN parms RPAREN lambda_constexpr cpp_const ARROW type requires_clause_opt lambda_body lambda_tail  */
#line 8185 "CParse/parser.y"
                                                                                                                                                                                                                       {
		  (yyval.node) = new_node("lambda");
		  Setattr((yyval.node),"name",(yyvsp[-14].decl).id);
		  Delete((yyvsp[-16].str));
		  add_symbols((yyval.node));
		}
#line 12709 "CParse/parser.c"
    break;

  case 163: /* cpp_lambda_decl: storage_class auto_type declarator EQUAL lambda_introducer lambda_template requires_clause_opt lambda_body lambda_tail  */
#line 8191 "CParse/parser.y"
                                                                                                                                         {
		  (yyval.node) = new_node("lambda");
		  Setattr((yyval.node),"name",(yyvsp[-6].decl).id);
		  Delete((yyvsp[-8].str));
		  add_symbols((yyval.node));
		}
#line 12720 "CParse/parser.c"
    break;

  case 167: /* lambda_introducer: LBRACKET  */
#line 8204 "CParse/parser.y"
                             {
		  if (skip_balanced('[',']') < 0) Exit(EXIT_FAILURE);
	        }
#line 12728 "CParse/parser.c"
    break;

  case 168: /* lambda_template: LESSTHAN  */
#line 8209 "CParse/parser.y"
                           {
		  if (skip_balanced('<','>') < 0) Exit(EXIT_FAILURE);
		}
#line 12736 "CParse/parser.c"
    break;

  case 170: /* lambda_body: LBRACE  */
#line 8215 "CParse/parser.y"
                     {
		  if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
		}
#line 12744 "CParse/parser.c"
    break;

  case 172: /* $@11: %empty  */
#line 8220 "CParse/parser.y"
                         {
		  if (skip_balanced('(',')') < 0) Exit(EXIT_FAILURE);
		}
#line 12752 "CParse/parser.c"
    break;

  case 173: /* lambda_tail: LPAREN $@11 SEMI  */
#line 8222 "CParse/parser.y"
                       {
		}
#line 12759 "CParse/parser.c"
    break;

  case 174: /* c_enum_key: ENUM  */
#line 8232 "CParse/parser.y"
                  {
		   (yyval.id) = "enum";
	      }
#line 12767 "CParse/parser.c"
    break;

  case 175: /* c_enum_key: ENUM CLASS  */
#line 8235 "CParse/parser.y"
                           {
		   (yyval.id) = "enum class";
	      }
#line 12775 "CParse/parser.c"
    break;

  case 176: /* c_enum_key: ENUM STRUCT  */
#line 8238 "CParse/parser.y"
                            {
		   (yyval.id) = "enum struct";
	      }
#line 12783 "CParse/parser.c"
    break;

  case 177: /* c_enum_inherit: COLON type_right  */
#line 8247 "CParse/parser.y"
                                  {
                   (yyval.type) = (yyvsp[0].type);
              }
#line 12791 "CParse/parser.c"
    break;

  case 178: /* c_enum_inherit: %empty  */
#line 8250 "CParse/parser.y"
                       { (yyval.type) = 0; }
#line 12797 "CParse/parser.c"
    break;

  case 179: /* c_enum_forward_decl: storage_class c_enum_key ename c_enum_inherit SEMI  */
#line 8257 "CParse/parser.y"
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
#line 12818 "CParse/parser.c"
    break;

  case 180: /* enum_closed: %empty  */
#line 8277 "CParse/parser.y"
                     {
		   swig4ada_closed_enum = 1;
		   swig4ada_in_enum_body = 0;
	      }
#line 12827 "CParse/parser.c"
    break;

  case 181: /* enum_opened: %empty  */
#line 8284 "CParse/parser.y"
                     {
		   swig4ada_in_enum_body = 1;
	      }
#line 12835 "CParse/parser.c"
    break;

  case 182: /* c_enum_decl: storage_class c_enum_key ename c_enum_inherit LBRACE enum_opened enumlist RBRACE enum_closed SEMI  */
#line 8295 "CParse/parser.y"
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
#line 12871 "CParse/parser.c"
    break;

  case 183: /* c_enum_decl: storage_class c_enum_key ename c_enum_inherit LBRACE enum_opened enumlist RBRACE enum_closed storage_after_definition declarator cpp_const initializer c_decl_tail  */
#line 8326 "CParse/parser.y"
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
#line 13009 "CParse/parser.c"
    break;

  case 184: /* c_constructor_decl: storage_class type LPAREN parms RPAREN ctor_end  */
#line 8461 "CParse/parser.y"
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
#line 13065 "CParse/parser.c"
    break;

  case 185: /* deduction_guide: storage_class type LPAREN parms RPAREN ARROW type requires_clause_opt SEMI  */
#line 8520 "CParse/parser.y"
                                                                                             {
                    (yyval.node) = 0;
                    Delete((yyvsp[-8].str));
                }
#line 13074 "CParse/parser.c"
    break;

  case 192: /* @12: %empty  */
#line 8544 "CParse/parser.y"
                                                                                            {
                   String *prefix;
                   List *bases = 0;
		   Node *scope = 0;
		   int errored_flag = 0;
		   String *code;
		   (yyval.node) = new_node("class");
		   Setattr((yyval.node),"kind",(yyvsp[-4].type));
		   if ((yyvsp[-2].str))
		     SetFlag((yyval.node),"final");     /* swig4ada: a class which is marked 'final' says so, as a member function does. Upstream drops the word. */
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
#line 13179 "CParse/parser.c"
    break;

  case 193: /* $@13: %empty  */
#line 8643 "CParse/parser.y"
                                          {
		   swig4ada_close_class();     /* swig4ada: the packing which holds at the closing brace. */
               }
#line 13187 "CParse/parser.c"
    break;

  case 194: /* cpp_class_decl: storage_class cpptype idcolon class_virt_specifier_opt inherit LBRACE @12 cpp_members RBRACE $@13 storage_after_definition cpp_opt_declarators  */
#line 8645 "CParse/parser.y"
                                                              {
		   Node *p;
		   SwigType *ty;
		   Symtab *cscope;
		   Node *am = 0;
		   String *scpname = 0;
		   if ((yyvsp[-1].str)) (yyvsp[-11].str) = (yyvsp[-1].str);     /* swig4ada */
		   (yyval.node) = currentOuterClass;
		   swig4ada_take_typedef_alignment_of_class((yyval.node), 0);     /* swig4ada */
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
#line 13380 "CParse/parser.c"
    break;

  case 195: /* @14: %empty  */
#line 8836 "CParse/parser.y"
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
#line 13433 "CParse/parser.c"
    break;

  case 196: /* $@15: %empty  */
#line 8883 "CParse/parser.y"
                                        {
	       swig4ada_close_class();     /* swig4ada: the packing which holds at the closing brace. */
	     }
#line 13441 "CParse/parser.c"
    break;

  case 197: /* cpp_class_decl: storage_class cpptype inherit LBRACE @14 cpp_members RBRACE $@15 storage_after_definition cpp_opt_declarators  */
#line 8885 "CParse/parser.y"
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
	       swig4ada_take_typedef_alignment_of_class((yyval.node), 1);     /* swig4ada: the class has no name of its own. */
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
#line 13628 "CParse/parser.c"
    break;

  case 198: /* storage_after_definition: %empty  */
#line 9071 "CParse/parser.y"
                                  { (yyval.str) = 0; }
#line 13634 "CParse/parser.c"
    break;

  case 199: /* storage_after_definition: STATIC  */
#line 9072 "CParse/parser.y"
                              { (yyval.str) = NewString("static"); }
#line 13640 "CParse/parser.c"
    break;

  case 200: /* storage_after_definition: EXTERN  */
#line 9073 "CParse/parser.y"
                              { (yyval.str) = NewString("extern"); }
#line 13646 "CParse/parser.c"
    break;

  case 201: /* storage_after_definition: TYPEDEF  */
#line 9074 "CParse/parser.y"
                              { (yyval.str) = NewString("typedef"); }
#line 13652 "CParse/parser.c"
    break;

  case 202: /* cpp_opt_declarators: SEMI  */
#line 9077 "CParse/parser.y"
                            { (yyval.node) = 0; }
#line 13658 "CParse/parser.c"
    break;

  case 203: /* cpp_opt_declarators: declarator cpp_const initializer c_decl_tail  */
#line 9078 "CParse/parser.y"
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
#line 13675 "CParse/parser.c"
    break;

  case 204: /* cpp_forward_class_decl: storage_class cpptype idcolon SEMI  */
#line 9095 "CParse/parser.y"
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
#line 13694 "CParse/parser.c"
    break;

  case 205: /* $@16: %empty  */
#line 9115 "CParse/parser.y"
                                                                                     {
		    if (currentOuterClass)
		      Setattr(currentOuterClass, "template_parameters", template_parameters);
		    template_parameters = (yyvsp[-2].tparms);
		    parsing_template_declaration = 1;
		  }
#line 13705 "CParse/parser.c"
    break;

  case 206: /* cpp_template_decl: TEMPLATE LESSTHAN template_parms GREATERTHAN requires_clause_opt $@16 cpp_template_possible  */
#line 9120 "CParse/parser.y"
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
#line 13950 "CParse/parser.c"
    break;

  case 207: /* cpp_template_decl: TEMPLATE_INSTANCE  */
#line 9364 "CParse/parser.y"
                                    {
		  Swig_warning(WARN_PARSE_EXPLICIT_TEMPLATE, cparse_file, cparse_line, "Explicit template instantiation ignored.\n");
                  (yyval.node) = 0; 
		}
#line 13959 "CParse/parser.c"
    break;

  case 208: /* cpp_template_decl: EXTERN TEMPLATE_INSTANCE  */
#line 9370 "CParse/parser.y"
                                           {
		  Swig_warning(WARN_PARSE_EXTERN_TEMPLATE, cparse_file, cparse_line, "Extern template ignored.\n");
                  (yyval.node) = 0; 
                }
#line 13968 "CParse/parser.c"
    break;

  case 212: /* cpp_template_possible: cpp_template_decl  */
#line 9379 "CParse/parser.y"
                                    {
		  (yyval.node) = 0;
                }
#line 13976 "CParse/parser.c"
    break;

  case 213: /* cpp_template_possible: cpp_lambda_decl  */
#line 9382 "CParse/parser.y"
                                  {     /* swig4ada: 'template <class T> auto f = [] (T a) { ... };', which is passed over as one of no template is. */
		  Swig_warning(WARN_CPP11_LAMBDA, cparse_file, cparse_line, "Lambda expressions and closures are not fully supported yet.\n");
		  (yyval.node) = 0;
                }
#line 13985 "CParse/parser.c"
    break;

  case 218: /* @17: %empty  */
#line 9402 "CParse/parser.y"
                                               {
                  String *text = swig4ada_text_to_semicolon();
                  (yyval.node) = Constraint_new_atom("expression");
                  Setattr((yyval.node), "value", text);
                  Delete(text);
                }
#line 13996 "CParse/parser.c"
    break;

  case 219: /* cpp_concept_decl: CONCEPT idcolon EQUAL @17 SEMI  */
#line 9407 "CParse/parser.y"
                                   {
                  (yyval.node) = new_node("concept");
                  Setattr((yyval.node), "name", (yyvsp[-3].str));
                  Setattr((yyval.node), "type", NewString("bool"));
                  Setattr((yyval.node), "constraint", (yyvsp[-1].node));
                }
#line 14007 "CParse/parser.c"
    break;

  case 220: /* template_parms: template_parms_builder  */
#line 9415 "CParse/parser.y"
                                        {
		 (yyval.tparms) = (yyvsp[0].pbuilder).parms;
	       }
#line 14015 "CParse/parser.c"
    break;

  case 221: /* template_parms: %empty  */
#line 9418 "CParse/parser.y"
                        {
		 (yyval.tparms) = 0;
	       }
#line 14023 "CParse/parser.c"
    break;

  case 222: /* template_parms_builder: templateparameter  */
#line 9423 "CParse/parser.y"
                                           {
		    (yyval.pbuilder).parms = (yyval.pbuilder).last = (yyvsp[0].p);
		  }
#line 14031 "CParse/parser.c"
    break;

  case 223: /* template_parms_builder: template_parms_builder COMMA templateparameter  */
#line 9426 "CParse/parser.y"
                                                                       {
		    // Build a linked list in the order specified, but avoiding
		    // a right recursion rule because "Right recursion uses up
		    // space on the Bison stack in proportion to the number of
		    // elements in the sequence".
		    set_nextSibling((yyvsp[-2].pbuilder).last, (yyvsp[0].p));
		    (yyval.pbuilder).parms = (yyvsp[-2].pbuilder).parms;
		    (yyval.pbuilder).last = (yyvsp[0].p);
		  }
#line 14045 "CParse/parser.c"
    break;

  case 224: /* templateparameter: templcpptype def_args  */
#line 9437 "CParse/parser.y"
                                          {
		    (yyval.p) = NewParmWithoutFileLineInfo((yyvsp[-1].type), 0);
		    Setfile((yyval.p), cparse_file);
		    Setline((yyval.p), cparse_line);
		    Setattr((yyval.p), "value", (yyvsp[0].dtype).val);
		    if ((yyvsp[0].dtype).stringval) Setattr((yyval.p), "stringval", (yyvsp[0].dtype).stringval);
		    if ((yyvsp[0].dtype).numval) Setattr((yyval.p), "numval", (yyvsp[0].dtype).numval);
		  }
#line 14058 "CParse/parser.c"
    break;

  case 225: /* templateparameter: TEMPLATE LESSTHAN template_parms GREATERTHAN cpptype idcolon def_args  */
#line 9445 "CParse/parser.y"
                                                                                          {
		    (yyval.p) = NewParmWithoutFileLineInfo(NewStringf("template< %s > %s %s", ParmList_str_defaultargs((yyvsp[-4].tparms)), (yyvsp[-2].type), (yyvsp[-1].str)), (yyvsp[-1].str));
		    swig4ada_pack_of_templates((yyval.p));     /* swig4ada: and in the next. */
		    Setfile((yyval.p), cparse_file);
		    Setline((yyval.p), cparse_line);
		    if ((yyvsp[0].dtype).val) {
		      Setattr((yyval.p), "value", (yyvsp[0].dtype).val);
		    }
		  }
#line 14072 "CParse/parser.c"
    break;

  case 226: /* templateparameter: TEMPLATE LESSTHAN template_parms GREATERTHAN cpptype def_args  */
#line 9454 "CParse/parser.y"
                                                                                  {
		    (yyval.p) = NewParmWithoutFileLineInfo(NewStringf("template< %s > %s", ParmList_str_defaultargs((yyvsp[-3].tparms)), (yyvsp[-1].type)), 0);
		    swig4ada_pack_of_templates((yyval.p));
		    Setfile((yyval.p), cparse_file);
		    Setline((yyval.p), cparse_line);
		    if ((yyvsp[0].dtype).val) {
		      Setattr((yyval.p), "value", (yyvsp[0].dtype).val);
		    }
		  }
#line 14086 "CParse/parser.c"
    break;

  case 227: /* templateparameter: parm_no_dox  */
#line 9463 "CParse/parser.y"
                                {
		    /* swig4ada: 'parm_no_dox', where upstream has 'parm', which takes a comment ahead of it: the parser then
		       required a parameter of a function after the comment, where a parameter of a template may be
		       'typename T = ...', and ended at a syntax error. No rule takes a comment here now, so none is offered
		       ('cparse_takes_tokens'). The parameter is noted as 'parm' notes one. */
		    Parm *p = (yyvsp[0].p);
		    String *name;
		    swig4ada_note_a_parameter(p);
		    name = Getattr(p, "name");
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
#line 14162 "CParse/parser.c"
    break;

  case 228: /* using_declarator: idcolon  */
#line 9540 "CParse/parser.y"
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
#line 14178 "CParse/parser.c"
    break;

  case 229: /* using_declarator: using_conversion  */
#line 9551 "CParse/parser.y"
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
#line 14194 "CParse/parser.c"
    break;

  case 230: /* using_declarator: idcolon ELLIPSIS  */
#line 9562 "CParse/parser.y"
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
#line 14211 "CParse/parser.c"
    break;

  case 231: /* using_declarator: TYPENAME idcolon  */
#line 9574 "CParse/parser.y"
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
#line 14226 "CParse/parser.c"
    break;

  case 232: /* using_declarator: TYPENAME idcolon ELLIPSIS  */
#line 9584 "CParse/parser.y"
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
#line 14243 "CParse/parser.c"
    break;

  case 233: /* using_declarators: USING using_declarator  */
#line 9598 "CParse/parser.y"
                                           {
                  (yyval.nodebuilder).node = (yyval.nodebuilder).last = (yyvsp[0].node);
             }
#line 14251 "CParse/parser.c"
    break;

  case 234: /* using_declarators: using_declarators COMMA using_declarator  */
#line 9601 "CParse/parser.y"
                                                            {
                  set_nextSibling((yyvsp[-2].nodebuilder).last, (yyvsp[0].node));
                  set_previousSibling((yyvsp[0].node), (yyvsp[-2].nodebuilder).last);
                  (yyval.nodebuilder).node = (yyvsp[-2].nodebuilder).node;
                  (yyval.nodebuilder).last = (yyvsp[0].node);
             }
#line 14262 "CParse/parser.c"
    break;

  case 235: /* cpp_using_decl: using_declarators SEMI  */
#line 9609 "CParse/parser.y"
                                        {
                  (yyval.node) = (yyvsp[-1].nodebuilder).node;
             }
#line 14270 "CParse/parser.c"
    break;

  case 236: /* cpp_using_decl: USING ENUM idcolon SEMI  */
#line 9612 "CParse/parser.y"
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
#line 14300 "CParse/parser.c"
    break;

  case 237: /* cpp_using_decl: USING NAMESPACE idcolon SEMI  */
#line 9637 "CParse/parser.y"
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
#line 14336 "CParse/parser.c"
    break;

  case 238: /* using_conversion: using_scope CONVERSIONOPERATOR type  */
#line 9674 "CParse/parser.y"
                                                       {
                  /* The conversion type was re-fed to the scanner and is reparsed here as 'type',
                     but it is already part of the CONVERSIONOPERATOR name, so it is discarded. */
                  (yyval.str) = NewStringf("%s%s", (yyvsp[-2].str), (yyvsp[-1].str));
                  Delete((yyvsp[-2].str));
                  Delete((yyvsp[-1].str));
                  Delete((yyvsp[0].type));
             }
#line 14349 "CParse/parser.c"
    break;

  case 239: /* using_scope: idtemplate DCOLON  */
#line 9684 "CParse/parser.y"
                                 {
                  (yyval.str) = NewStringf("%s::", (yyvsp[-1].str));
                  Delete((yyvsp[-1].str));
             }
#line 14358 "CParse/parser.c"
    break;

  case 240: /* @18: %empty  */
#line 9690 "CParse/parser.y"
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
#line 14410 "CParse/parser.c"
    break;

  case 241: /* cpp_namespace_decl: NAMESPACE idcolon LBRACE @18 interface RBRACE  */
#line 9736 "CParse/parser.y"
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
#line 14434 "CParse/parser.c"
    break;

  case 242: /* @19: %empty  */
#line 9755 "CParse/parser.y"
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
#line 14453 "CParse/parser.c"
    break;

  case 243: /* cpp_namespace_decl: NAMESPACE LBRACE @19 interface RBRACE  */
#line 9768 "CParse/parser.y"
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
#line 14468 "CParse/parser.c"
    break;

  case 244: /* cpp_namespace_decl: NAMESPACE identifier EQUAL idcolon SEMI  */
#line 9778 "CParse/parser.y"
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
#line 14498 "CParse/parser.c"
    break;

  case 245: /* cpp_members: cpp_members_builder  */
#line 9805 "CParse/parser.y"
                                  {
		 (yyval.node) = (yyvsp[0].nodebuilder).node;
	       }
#line 14506 "CParse/parser.c"
    break;

  case 246: /* cpp_members: cpp_members_builder DOXYGENSTRING  */
#line 9808 "CParse/parser.y"
                                                   {
		 /* Quietly ignore misplaced doxygen string after a member, like Doxygen does */
		 (yyval.node) = (yyvsp[-1].nodebuilder).node;
		 Delete((yyvsp[0].str));
	       }
#line 14516 "CParse/parser.c"
    break;

  case 247: /* cpp_members: %empty  */
#line 9813 "CParse/parser.y"
                        {
		 (yyval.node) = 0;
	       }
#line 14524 "CParse/parser.c"
    break;

  case 248: /* cpp_members: DOXYGENSTRING  */
#line 9816 "CParse/parser.y"
                               {
		 /* Quietly ignore misplaced doxygen string in empty class, like Doxygen does */
		 (yyval.node) = 0;
		 Delete((yyvsp[0].str));
	       }
#line 14534 "CParse/parser.c"
    break;

  case 249: /* cpp_members: error  */
#line 9821 "CParse/parser.y"
                       {
		 Swig_error(cparse_file, cparse_line, "Syntax error in input(3).\n");
		 Exit(EXIT_FAILURE);
	       }
#line 14543 "CParse/parser.c"
    break;

  case 250: /* cpp_members_builder: cpp_member  */
#line 9827 "CParse/parser.y"
                                 {
	     swig4ada_number_member((yyvsp[0].node));     /* swig4ada */
	     (yyval.nodebuilder).node = (yyval.nodebuilder).last = (yyvsp[0].node);
	   }
#line 14552 "CParse/parser.c"
    break;

  case 251: /* cpp_members_builder: cpp_members_builder cpp_member  */
#line 9831 "CParse/parser.y"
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
#line 14580 "CParse/parser.c"
    break;

  case 253: /* cpp_member_no_dox: cpp_constructor_decl  */
#line 9863 "CParse/parser.y"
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
#line 14602 "CParse/parser.c"
    break;

  case 260: /* cpp_member_no_dox: storage_class idcolon SEMI  */
#line 9886 "CParse/parser.y"
                                          {
		 if ((yyvsp[-2].str) && Strstr((yyvsp[-2].str), "friend"))
		   note_a_friend((yyvsp[-1].str));	/* swig4ada: 'friend Keeper;', which names a class with no key. */
		 (yyval.node) = 0; Delete((yyvsp[-2].str));
	       }
#line 14612 "CParse/parser.c"
    break;

  case 267: /* cpp_member_no_dox: anonymous_bitfield  */
#line 9897 "CParse/parser.y"
                                  {
	         (yyval.node) = (yyvsp[0].node);     /* swig4ada: those which follow it in its list. */
	         if ((yyval.node))
	           add_symbols((yyval.node));
	       }
#line 14622 "CParse/parser.c"
    break;

  case 270: /* cpp_member_no_dox: SEMI  */
#line 9904 "CParse/parser.y"
                    { (yyval.node) = 0; }
#line 14628 "CParse/parser.c"
    break;

  case 272: /* cpp_member: DOXYGENSTRING cpp_member_no_dox  */
#line 9907 "CParse/parser.y"
                                               {
	         (yyval.node) = (yyvsp[0].node);
		 set_comment((yyvsp[0].node), (yyvsp[-1].str));
	     }
#line 14637 "CParse/parser.c"
    break;

  case 273: /* cpp_member: cpp_member_no_dox DOXYGENPOSTSTRING  */
#line 9911 "CParse/parser.y"
                                                   {
		 /* swig4ada: the comment is of the last name which the declaration declares ('int b, c;  ///< of c'), as it
		    is at the level of a file, and as Doxygen has it. Upstream gives it to the first. The forms which a default
		    argument makes of a function follow it with its name, and have the comment from it. */
		 Node *last = (yyvsp[-1].node);
		 Node *each;
		 for (each = last ? nextSibling(last) : 0; each; each = nextSibling(each)) {
		   if (Getattr(each, "name") && Getattr(last, "name") && Strcmp(Getattr(each, "name"), Getattr(last, "name")) != 0)
		     last = each;
		 }
	         (yyval.node) = (yyvsp[-1].node);
		 set_comment_after(last, (yyvsp[0].str));
	     }
#line 14655 "CParse/parser.c"
    break;

  case 274: /* cpp_member: DOXYGENSTRING cpp_member_no_dox DOXYGENPOSTSTRING  */
#line 9924 "CParse/parser.y"
                                                                 {
		 /* swig4ada: a member with a comment ahead of it and one after it has both, as a declaration at the level
		    of a file has. Upstream has no rule for the two, so the second was passed over. */
		 Node *last = (yyvsp[-1].node);
		 Node *each;
		 for (each = last ? nextSibling(last) : 0; each; each = nextSibling(each)) {
		   if (Getattr(each, "name") && Getattr(last, "name") && Strcmp(Getattr(each, "name"), Getattr(last, "name")) != 0)
		     last = each;
		 }
	         (yyval.node) = (yyvsp[-1].node);
		 set_comment((yyvsp[-1].node), (yyvsp[-2].str));
		 set_comment_after(last, (yyvsp[0].str));
	     }
#line 14673 "CParse/parser.c"
    break;

  case 275: /* $@20: %empty  */
#line 9937 "CParse/parser.y"
                             {
	       extendmode = 1;
	       if (cplus_mode != CPLUS_PUBLIC) {
		 Swig_error(cparse_file,cparse_line,"%%extend can only be used in a public section\n");
	       }
	     }
#line 14684 "CParse/parser.c"
    break;

  case 276: /* cpp_member: EXTEND LBRACE $@20 cpp_members RBRACE  */
#line 9942 "CParse/parser.y"
                                  {
	       extendmode = 0;
	       (yyval.node) = new_node("extend");
	       mark_nodes_as_extend((yyvsp[-1].node));
	       appendChild((yyval.node), (yyvsp[-1].node));
	     }
#line 14695 "CParse/parser.c"
    break;

  case 277: /* cpp_constructor_decl: storage_class type LPAREN parms RPAREN ctor_end  */
#line 9956 "CParse/parser.y"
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
	      swig4ada_take_vector_of_constructor((yyval.node));     /* swig4ada */
	      Delete((yyvsp[-5].str));
              }
#line 14737 "CParse/parser.c"
    break;

  case 278: /* cpp_destructor_decl: storage_class NOT idtemplate LPAREN parms RPAREN cpp_vend  */
#line 9997 "CParse/parser.y"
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
	       if ((yyvsp[0].dtype).constraint_node)
		 Setattr((yyval.node), "constraint", (yyvsp[0].dtype).constraint_node);     /* swig4ada: weighed in an instance, 'swig4ada_weigh_the_constraints'. */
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
#line 14785 "CParse/parser.c"
    break;

  case 279: /* cpp_conversion_operator: storage_class CONVERSIONOPERATOR type pointer LPAREN parms RPAREN cpp_vend  */
#line 10044 "CParse/parser.y"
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
		 if ((yyvsp[0].dtype).constraint_node)
		   Setattr((yyval.node), "constraint", (yyvsp[0].dtype).constraint_node);     /* swig4ada */
		 Setattr((yyval.node),"decl",(yyvsp[-4].type));
		 Setattr((yyval.node),"parms",(yyvsp[-2].pl));
		 Setattr((yyval.node),"conversion_operator","1");
		 add_symbols((yyval.node));
		 Delete((yyvsp[-6].str));
		 Delete((yyvsp[-7].str));
              }
#line 14813 "CParse/parser.c"
    break;

  case 280: /* cpp_conversion_operator: storage_class CONVERSIONOPERATOR type AND LPAREN parms RPAREN cpp_vend  */
#line 10067 "CParse/parser.y"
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
		 if ((yyvsp[0].dtype).constraint_node)
		   Setattr((yyval.node), "constraint", (yyvsp[0].dtype).constraint_node);     /* swig4ada */
		 Setattr((yyval.node),"decl",decl);
		 Setattr((yyval.node),"parms",(yyvsp[-2].pl));
		 Setattr((yyval.node),"conversion_operator","1");
		 add_symbols((yyval.node));
		 Delete((yyvsp[-6].str));
		 Delete((yyvsp[-7].str));
	       }
#line 14843 "CParse/parser.c"
    break;

  case 281: /* cpp_conversion_operator: storage_class CONVERSIONOPERATOR type LAND LPAREN parms RPAREN cpp_vend  */
#line 10092 "CParse/parser.y"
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
		 if ((yyvsp[0].dtype).constraint_node)
		   Setattr((yyval.node), "constraint", (yyvsp[0].dtype).constraint_node);     /* swig4ada */
		 Setattr((yyval.node),"decl",decl);
		 Setattr((yyval.node),"parms",(yyvsp[-2].pl));
		 Setattr((yyval.node),"conversion_operator","1");
		 add_symbols((yyval.node));
		 Delete((yyvsp[-6].str));
		 Delete((yyvsp[-7].str));
	       }
#line 14873 "CParse/parser.c"
    break;

  case 282: /* cpp_conversion_operator: storage_class CONVERSIONOPERATOR type pointer AND LPAREN parms RPAREN cpp_vend  */
#line 10118 "CParse/parser.y"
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
		 if ((yyvsp[0].dtype).constraint_node)
		   Setattr((yyval.node), "constraint", (yyvsp[0].dtype).constraint_node);     /* swig4ada */
		 Setattr((yyval.node),"decl",decl);
		 Setattr((yyval.node),"parms",(yyvsp[-2].pl));
		 Setattr((yyval.node),"conversion_operator","1");
		 add_symbols((yyval.node));
		 Delete((yyvsp[-7].str));
		 Delete((yyvsp[-8].str));
	       }
#line 14904 "CParse/parser.c"
    break;

  case 283: /* cpp_conversion_operator: storage_class CONVERSIONOPERATOR type LPAREN parms RPAREN cpp_vend  */
#line 10145 "CParse/parser.y"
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
		if ((yyvsp[0].dtype).constraint_node)
		  Setattr((yyval.node), "constraint", (yyvsp[0].dtype).constraint_node);     /* swig4ada */
		Setattr((yyval.node),"decl",t);
		Setattr((yyval.node),"parms",(yyvsp[-2].pl));
		Setattr((yyval.node),"conversion_operator","1");
		add_symbols((yyval.node));
		Delete((yyvsp[-5].str));
		Delete((yyvsp[-6].str));
              }
#line 14932 "CParse/parser.c"
    break;

  case 284: /* cpp_catch_decl: CATCH LPAREN parms RPAREN LBRACE  */
#line 10172 "CParse/parser.y"
                                                  {
                 if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
                 (yyval.node) = 0;
               }
#line 14941 "CParse/parser.c"
    break;

  case 285: /* cpp_static_assert: STATIC_ASSERT LPAREN  */
#line 10180 "CParse/parser.y"
                                         {
                if (skip_balanced('(',')') < 0) Exit(EXIT_FAILURE);
                (yyval.node) = 0;
              }
#line 14950 "CParse/parser.c"
    break;

  case 286: /* cpp_protection_decl: PUBLIC COLON  */
#line 10187 "CParse/parser.y"
                                   { 
                (yyval.node) = new_node("access");
		Setattr((yyval.node),"kind","public");
                cplus_mode = CPLUS_PUBLIC;
              }
#line 14960 "CParse/parser.c"
    break;

  case 287: /* cpp_protection_decl: PRIVATE COLON  */
#line 10194 "CParse/parser.y"
                              { 
                (yyval.node) = new_node("access");
                Setattr((yyval.node),"kind","private");
		cplus_mode = CPLUS_PRIVATE;
	      }
#line 14970 "CParse/parser.c"
    break;

  case 288: /* cpp_protection_decl: PROTECTED COLON  */
#line 10202 "CParse/parser.y"
                                { 
		(yyval.node) = new_node("access");
		Setattr((yyval.node),"kind","protected");
		cplus_mode = CPLUS_PROTECTED;
	      }
#line 14980 "CParse/parser.c"
    break;

  case 299: /* cpp_vend: cpp_const SEMI  */
#line 10225 "CParse/parser.y"
                                { 
                     Clear(scanner_ccode);
                     (yyval.dtype) = (yyvsp[-1].dtype);
               }
#line 14989 "CParse/parser.c"
    break;

  case 300: /* cpp_vend: cpp_const EQUAL definetype SEMI  */
#line 10229 "CParse/parser.y"
                                                 { 
                     Clear(scanner_ccode);
                     (yyval.dtype) = (yyvsp[-3].dtype);
                     (yyval.dtype).val = (yyvsp[-1].dtype).val;
               }
#line 14999 "CParse/parser.c"
    break;

  case 301: /* cpp_vend: cpp_const LBRACE  */
#line 10234 "CParse/parser.y"
                                  { 
                     if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
                     (yyval.dtype) = (yyvsp[-1].dtype);
               }
#line 15008 "CParse/parser.c"
    break;

  case 302: /* anonymous_bitfield: storage_class anon_bitfield_type COLON expr c_decl_tail  */
#line 10241 "CParse/parser.y"
                                                                              {     /* swig4ada: upstream has SEMI in the place of the tail. */
                   Node *n;
                   swig4ada_note_bits((yyvsp[-1].dtype).val, (yyvsp[-3].type), cparse_line, swig4ada_next_member());
                   (yyval.node) = swig4ada_less_unnamed_bits((yyvsp[0].node), (yyvsp[-3].type), 1);
                   for (n = (yyval.node); n; n = nextSibling(n))
                     Setattr(n, "type", (yyvsp[-3].type));
                   Delete((yyvsp[-4].str));
                 }
#line 15021 "CParse/parser.c"
    break;

  case 306: /* anon_bitfield_type: idcolon  */
#line 10255 "CParse/parser.y"
                         { (yyval.type) = (yyvsp[0].str); }
#line 15027 "CParse/parser.c"
    break;

  case 307: /* storage_class: storage_class_list  */
#line 10261 "CParse/parser.y"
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
#line 15076 "CParse/parser.c"
    break;

  case 308: /* storage_class: %empty  */
#line 10305 "CParse/parser.y"
                        { (yyval.str) = 0; }
#line 15082 "CParse/parser.c"
    break;

  case 310: /* storage_class_list: storage_class_list storage_class_raw  */
#line 10309 "CParse/parser.y"
                                                          {
		  if ((yyvsp[-1].intvalue) & (yyvsp[0].intvalue)) {
		    Swig_error(cparse_file, cparse_line, "Repeated storage class or type specifier '%s'\n", storage_class_string((yyvsp[0].intvalue)));
		  }
		  (yyval.intvalue) = (yyvsp[-1].intvalue) | (yyvsp[0].intvalue);
	       }
#line 15093 "CParse/parser.c"
    break;

  case 311: /* storage_class_raw: EXTERN  */
#line 10317 "CParse/parser.y"
                            { (yyval.intvalue) = SWIG_STORAGE_CLASS_EXTERN; }
#line 15099 "CParse/parser.c"
    break;

  case 312: /* storage_class_raw: EXTERN string  */
#line 10318 "CParse/parser.y"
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
#line 15114 "CParse/parser.c"
    break;

  case 313: /* storage_class_raw: STATIC  */
#line 10328 "CParse/parser.y"
                        { (yyval.intvalue) = SWIG_STORAGE_CLASS_STATIC; }
#line 15120 "CParse/parser.c"
    break;

  case 314: /* storage_class_raw: TYPEDEF  */
#line 10329 "CParse/parser.y"
                         { (yyval.intvalue) = SWIG_STORAGE_CLASS_TYPEDEF; }
#line 15126 "CParse/parser.c"
    break;

  case 315: /* storage_class_raw: VIRTUAL  */
#line 10330 "CParse/parser.y"
                         { (yyval.intvalue) = SWIG_STORAGE_CLASS_VIRTUAL; }
#line 15132 "CParse/parser.c"
    break;

  case 316: /* storage_class_raw: FRIEND  */
#line 10331 "CParse/parser.y"
                        { (yyval.intvalue) = SWIG_STORAGE_CLASS_FRIEND; }
#line 15138 "CParse/parser.c"
    break;

  case 317: /* storage_class_raw: EXPLICIT  */
#line 10332 "CParse/parser.y"
                          { (yyval.intvalue) = SWIG_STORAGE_CLASS_EXPLICIT; }
#line 15144 "CParse/parser.c"
    break;

  case 318: /* storage_class_raw: CONSTEXPR  */
#line 10333 "CParse/parser.y"
                           { (yyval.intvalue) = SWIG_STORAGE_CLASS_CONSTEXPR; }
#line 15150 "CParse/parser.c"
    break;

  case 319: /* storage_class_raw: CONSTEVAL  */
#line 10334 "CParse/parser.y"
                           { (yyval.intvalue) = SWIG_STORAGE_CLASS_CONSTEVAL; }
#line 15156 "CParse/parser.c"
    break;

  case 320: /* storage_class_raw: THREAD_LOCAL  */
#line 10335 "CParse/parser.y"
                              { (yyval.intvalue) = SWIG_STORAGE_CLASS_THREAD_LOCAL; }
#line 15162 "CParse/parser.c"
    break;

  case 321: /* parms: rawparms  */
#line 10342 "CParse/parser.y"
                          {
                 Parm *p;
		 (yyval.pl) = (yyvsp[0].pl);
		 p = (yyvsp[0].pl);
                 while (p) {
		   Replace(Getattr(p,"type"),"typename ", "", DOH_REPLACE_ANY);
		   p = nextSibling(p);
                 }
		 swig4ada_settle_the_lengths((yyval.pl));     /* swig4ada */
               }
#line 15177 "CParse/parser.c"
    break;

  case 322: /* rawparms: parm  */
#line 10355 "CParse/parser.y"
                       { (yyval.pl) = (yyvsp[0].p); }
#line 15183 "CParse/parser.c"
    break;

  case 323: /* rawparms: parm DOXYGENPOSTSTRING  */
#line 10356 "CParse/parser.y"
                                         {
		  set_comment((yyvsp[-1].p), (yyvsp[0].str));
		  (yyval.pl) = (yyvsp[-1].p);
		}
#line 15192 "CParse/parser.c"
    break;

  case 324: /* rawparms: parm DOXYGENSTRING  */
#line 10360 "CParse/parser.y"
                                     {
		  /* Misplaced doxygen string, attach it to previous parameter, like Doxygen does */
		  set_comment((yyvsp[-1].p), (yyvsp[0].str));
		  (yyval.pl) = (yyvsp[-1].p);
		}
#line 15202 "CParse/parser.c"
    break;

  case 325: /* rawparms: parm COMMA parms  */
#line 10365 "CParse/parser.y"
                                   {
		  if ((yyvsp[0].pl)) {
		    set_nextSibling((yyvsp[-2].p), (yyvsp[0].pl));
		  }
		  (yyval.pl) = (yyvsp[-2].p);
		}
#line 15213 "CParse/parser.c"
    break;

  case 326: /* rawparms: parm DOXYGENPOSTSTRING COMMA parms  */
#line 10371 "CParse/parser.y"
                                                     {
		  if ((yyvsp[0].pl)) {
		    set_nextSibling((yyvsp[-3].p), (yyvsp[0].pl));
		  }
		  set_comment((yyvsp[-3].p), (yyvsp[-2].str));
		  (yyval.pl) = (yyvsp[-3].p);
		}
#line 15225 "CParse/parser.c"
    break;

  case 327: /* rawparms: parm COMMA DOXYGENPOSTSTRING parms  */
#line 10378 "CParse/parser.y"
                                                     {
		  if ((yyvsp[0].pl)) {
		    set_nextSibling((yyvsp[-3].p), (yyvsp[0].pl));
		  }
		  set_comment((yyvsp[-3].p), (yyvsp[-1].str));
		  (yyval.pl) = (yyvsp[-3].p);
		}
#line 15237 "CParse/parser.c"
    break;

  case 328: /* rawparms: %empty  */
#line 10385 "CParse/parser.y"
                         {
		  (yyval.pl) = 0;
		}
#line 15245 "CParse/parser.c"
    break;

  case 329: /* parm_no_dox: rawtype parameter_declarator  */
#line 10390 "CParse/parser.y"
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
#line 15272 "CParse/parser.c"
    break;

  case 330: /* parm_no_dox: auto_parameter_type parameter_declarator  */
#line 10412 "CParse/parser.y"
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
#line 15293 "CParse/parser.c"
    break;

  case 331: /* parm_no_dox: auto_parameter_type ELLIPSIS parameter_declarator  */
#line 10428 "CParse/parser.y"
                                                                    {     /* swig4ada: a pack of them, 'template <auto... N>', 'void f (auto const... a);'. */
                   SwigType *t = (yyvsp[-2].str);
                   SwigType_add_variadic(t);
                   SwigType_push(t, (yyvsp[0].decl).type);
                   (yyval.p) = NewParmWithoutFileLineInfo(t, (yyvsp[0].decl).id);
                   Setfile((yyval.p), cparse_file);
                   Setline((yyval.p), cparse_line);
                }
#line 15306 "CParse/parser.c"
    break;

  case 332: /* parm_no_dox: ELLIPSIS  */
#line 10436 "CParse/parser.y"
                           {
		  SwigType *t = NewString("v(...)");
		  (yyval.p) = NewParmWithoutFileLineInfo(t, 0);
		  Setfile((yyval.p),cparse_file);
		  Setline((yyval.p),cparse_line);
		}
#line 15317 "CParse/parser.c"
    break;

  case 333: /* auto_parameter_type: auto_type  */
#line 10447 "CParse/parser.y"
                                {
                   (yyval.str) = NewString("auto");
                   SwigType_push((yyval.str), (yyvsp[0].str));
                }
#line 15326 "CParse/parser.c"
    break;

  case 334: /* auto_parameter_type: idcolon AUTO  */
#line 10451 "CParse/parser.y"
                               {
                   (yyval.str) = NewStringf("auto.c(%s)", (yyvsp[-1].str));
                }
#line 15334 "CParse/parser.c"
    break;

  case 335: /* auto_parameter_type: idcolon AUTO type_qualifier  */
#line 10454 "CParse/parser.y"
                                              {
                   (yyval.str) = NewStringf("auto.c(%s)", (yyvsp[-2].str));
                   SwigType_push((yyval.str), (yyvsp[0].str));
                }
#line 15343 "CParse/parser.c"
    break;

  case 336: /* auto_parameter_type: type_qualifier idcolon AUTO  */
#line 10458 "CParse/parser.y"
                                              {
                   (yyval.str) = NewStringf("auto.c(%s)", (yyvsp[-1].str));
                   SwigType_push((yyval.str), (yyvsp[-2].str));
                }
#line 15352 "CParse/parser.c"
    break;

  case 337: /* auto_parameter_type: type_qualifier idcolon AUTO type_qualifier  */
#line 10462 "CParse/parser.y"
                                                                            {
                   (yyval.str) = NewStringf("auto.c(%s)", (yyvsp[-2].str));
                   SwigType_push((yyval.str), (yyvsp[0].str));
                   SwigType_push((yyval.str), (yyvsp[-3].str));
                }
#line 15362 "CParse/parser.c"
    break;

  case 338: /* parm: parm_no_dox  */
#line 10469 "CParse/parser.y"
                              {
		  (yyval.p) = (yyvsp[0].p);
		  swig4ada_note_a_parameter((yyval.p));     /* swig4ada */
		}
#line 15371 "CParse/parser.c"
    break;

  case 339: /* parm: DOXYGENSTRING parm_no_dox  */
#line 10473 "CParse/parser.y"
                                            {
		  (yyval.p) = (yyvsp[0].p);
		  set_comment((yyvsp[0].p), (yyvsp[-1].str));
		  swig4ada_note_a_parameter((yyval.p));     /* swig4ada: as is one with no comment. */
		}
#line 15381 "CParse/parser.c"
    break;

  case 340: /* valparms: valparms_builder  */
#line 10480 "CParse/parser.y"
                            {
		 (yyval.p) = (yyvsp[0].pbuilder).parms;
                 for (Parm *p = (yyval.p); p; p = nextSibling(p)) {
		   if (Getattr(p,"type")) {
		     Replace(Getattr(p,"type"),"typename ", "", DOH_REPLACE_ANY);
		   }
                 }
	       }
#line 15394 "CParse/parser.c"
    break;

  case 341: /* valparms: %empty  */
#line 10488 "CParse/parser.y"
                        {
		 (yyval.p) = 0;
	       }
#line 15402 "CParse/parser.c"
    break;

  case 342: /* valparms_builder: valparm  */
#line 10493 "CParse/parser.y"
                           {
		    (yyval.pbuilder).parms = (yyval.pbuilder).last = (yyvsp[0].p);
		  }
#line 15410 "CParse/parser.c"
    break;

  case 343: /* valparms_builder: valparms_builder COMMA valparm  */
#line 10496 "CParse/parser.y"
                                                       {
		    // Build a linked list in the order specified, but avoiding
		    // a right recursion rule because "Right recursion uses up
		    // space on the Bison stack in proportion to the number of
		    // elements in the sequence".
		    set_nextSibling((yyvsp[-2].pbuilder).last, (yyvsp[0].p));
		    (yyval.pbuilder).parms = (yyvsp[-2].pbuilder).parms;
		    (yyval.pbuilder).last = (yyvsp[0].p);
		  }
#line 15424 "CParse/parser.c"
    break;

  case 344: /* valparm: parm_no_dox  */
#line 10507 "CParse/parser.y"
                             {
		  /* swig4ada: 'parm_no_dox', where upstream has 'parm', as for a parameter of a template ('templateparameter'):
		     after a comment the parser required a parameter, where an argument may be an expression ('r_type(0)'). */
		  (yyval.p) = (yyvsp[0].p);
		  swig4ada_note_a_parameter((yyval.p));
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
#line 15469 "CParse/parser.c"
    break;

  case 345: /* valparm: valexpr  */
#line 10547 "CParse/parser.y"
                         {
                  (yyval.p) = NewParmWithoutFileLineInfo(0,0);
                  Setfile((yyval.p),cparse_file);
		  Setline((yyval.p),cparse_line);
		  Setattr((yyval.p),"value",(yyvsp[0].dtype).val);
		  if ((yyvsp[0].dtype).stringval) Setattr((yyval.p), "stringval", (yyvsp[0].dtype).stringval);
		  if ((yyvsp[0].dtype).numval) Setattr((yyval.p), "numval", (yyvsp[0].dtype).numval);
               }
#line 15482 "CParse/parser.c"
    break;

  case 346: /* valparm: valexpr ELLIPSIS  */
#line 10555 "CParse/parser.y"
                                  {
		  /* swig4ada: an expression which is expanded for each element of a pack, '(I + 1)...'. */
		  (yyval.p) = NewParmWithoutFileLineInfo(0,0);
		  Setfile((yyval.p),cparse_file);
		  Setline((yyval.p),cparse_line);
		  Setattr((yyval.p),"value",NewStringf("%s...", (yyvsp[-1].dtype).val));
               }
#line 15494 "CParse/parser.c"
    break;

  case 347: /* def_args: EQUAL definetype  */
#line 10564 "CParse/parser.y"
                                  { 
                 (yyval.dtype) = (yyvsp[0].dtype);
               }
#line 15502 "CParse/parser.c"
    break;

  case 348: /* def_args: TYPE_EQUAL type  */
#line 10567 "CParse/parser.y"
                                 {
		 /* swig4ada: the default of a parameter which is a type, with whatever a declarator adds to one ('class P = T *').
		    Upstream reads an expression there, so that a '*' or an '&' was a syntax error. */
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = (yyvsp[0].type);
		 (yyval.dtype).type = T_UNKNOWN;
	       }
#line 15514 "CParse/parser.c"
    break;

  case 349: /* def_args: TYPE_EQUAL type unnamed_declarator  */
#line 10574 "CParse/parser.y"
                                                    {
		 (yyval.dtype) = default_dtype;
		 SwigType_push((yyvsp[-1].type), (yyvsp[0].decl).type);
		 (yyval.dtype).val = (yyvsp[-1].type);
		 (yyval.dtype).type = T_UNKNOWN;
	       }
#line 15525 "CParse/parser.c"
    break;

  case 350: /* def_args: EQUAL definetype LBRACKET  */
#line 10580 "CParse/parser.y"
                                           {
		 if (skip_balanced('[', ']') < 0) Exit(EXIT_FAILURE);
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).type = T_UNKNOWN;
		 (yyval.dtype).val = (yyvsp[-1].dtype).val;
		 Append((yyval.dtype).val, scanner_ccode);
		 Clear(scanner_ccode);
               }
#line 15538 "CParse/parser.c"
    break;

  case 351: /* def_args: EQUAL LBRACE  */
#line 10588 "CParse/parser.y"
                              {
		 if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewString(scanner_ccode);
		 (yyval.dtype).type = T_UNKNOWN;
	       }
#line 15549 "CParse/parser.c"
    break;

  case 352: /* def_args: %empty  */
#line 10594 "CParse/parser.y"
                        {
		 (yyval.dtype) = default_dtype;
                 (yyval.dtype).type = T_UNKNOWN;
               }
#line 15558 "CParse/parser.c"
    break;

  case 353: /* qualified_parameters: LPAREN parms RPAREN qualifiers_exception_specification  */
#line 10601 "CParse/parser.y"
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
#line 15573 "CParse/parser.c"
    break;

  case 354: /* parameter_declarator: declarator def_args  */
#line 10613 "CParse/parser.y"
                                           {
                 (yyval.decl) = (yyvsp[-1].decl);
		 (yyval.decl).defarg = (yyvsp[0].dtype).val;
		 (yyval.decl).stringdefarg = (yyvsp[0].dtype).stringval;
		 (yyval.decl).numdefarg = (yyvsp[0].dtype).numval;
            }
#line 15584 "CParse/parser.c"
    break;

  case 355: /* parameter_declarator: unnamed_declarator def_args  */
#line 10619 "CParse/parser.y"
                                          {     /* swig4ada: 'abstract_declarator', of upstream. */
	      (yyval.decl) = (yyvsp[-1].decl);
	      (yyval.decl).defarg = (yyvsp[0].dtype).val;
	      (yyval.decl).stringdefarg = (yyvsp[0].dtype).stringval;
	      (yyval.decl).numdefarg = (yyvsp[0].dtype).numval;
            }
#line 15595 "CParse/parser.c"
    break;

  case 356: /* parameter_declarator: def_args  */
#line 10625 "CParse/parser.y"
                       {
	      (yyval.decl) = default_decl;
	      (yyval.decl).defarg = (yyvsp[0].dtype).val;
	      (yyval.decl).stringdefarg = (yyvsp[0].dtype).stringval;
	      (yyval.decl).numdefarg = (yyvsp[0].dtype).numval;
            }
#line 15606 "CParse/parser.c"
    break;

  case 357: /* parameter_declarator: direct_declarator qualified_parameters def_args  */
#line 10635 "CParse/parser.y"
                                                              {
	      (yyval.decl) = (yyvsp[-2].decl);
	      swig4ada_takes_qualified_parameters((yyval.decl), (yyvsp[-1].decl), (yyvsp[0].dtype));
	    }
#line 15615 "CParse/parser.c"
    break;

  case 358: /* parameter_declarator: pointer notso_direct_declarator qualified_parameters def_args  */
#line 10639 "CParse/parser.y"
                                                                            {
	      (yyval.decl) = (yyvsp[-2].decl);
	      swig4ada_takes_qualified_parameters((yyval.decl), (yyvsp[-1].decl), (yyvsp[0].dtype));
	      swig4ada_declares(&(yyval.decl).type, (yyvsp[-3].type));
	    }
#line 15625 "CParse/parser.c"
    break;

  case 359: /* parameter_declarator: pointer AND notso_direct_declarator qualified_parameters def_args  */
#line 10644 "CParse/parser.y"
                                                                                {
	      (yyval.decl) = (yyvsp[-2].decl);
	      swig4ada_takes_qualified_parameters((yyval.decl), (yyvsp[-1].decl), (yyvsp[0].dtype));
	      SwigType_add_reference((yyvsp[-4].type));
	      swig4ada_declares(&(yyval.decl).type, (yyvsp[-4].type));
	    }
#line 15636 "CParse/parser.c"
    break;

  case 360: /* parameter_declarator: AND notso_direct_declarator qualified_parameters def_args  */
#line 10650 "CParse/parser.y"
                                                                        {
	      SwigType *t = NewStringEmpty();
	      (yyval.decl) = (yyvsp[-2].decl);
	      swig4ada_takes_qualified_parameters((yyval.decl), (yyvsp[-1].decl), (yyvsp[0].dtype));
	      SwigType_add_reference(t);
	      swig4ada_declares(&(yyval.decl).type, t);
	    }
#line 15648 "CParse/parser.c"
    break;

  case 361: /* plain_declarator: declarator  */
#line 10659 "CParse/parser.y"
                              {
                 (yyval.decl) = (yyvsp[0].decl);
		 if (swig4ada_refers_to_a_function((yyvsp[0].decl).type)) {
		   /* swig4ada: a reference to a function is kept, with its parameters ('using f_t = R (&) (void *);'), and the next. */
		 } else if (SwigType_isfunction((yyvsp[0].decl).type)) {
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
#line 15672 "CParse/parser.c"
    break;

  case 362: /* plain_declarator: unnamed_declarator  */
#line 10678 "CParse/parser.y"
                                 {     /* swig4ada: likewise. */
              (yyval.decl) = (yyvsp[0].decl);
	      if (swig4ada_refers_to_a_function((yyvsp[0].decl).type)) {
	      } else if (SwigType_isfunction((yyvsp[0].decl).type)) {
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
#line 15695 "CParse/parser.c"
    break;

  case 363: /* plain_declarator: direct_declarator LPAREN parms RPAREN cv_ref_qualifier  */
#line 10698 "CParse/parser.y"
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
#line 15719 "CParse/parser.c"
    break;

  case 364: /* plain_declarator: %empty  */
#line 10717 "CParse/parser.y"
                     {
	      (yyval.decl) = default_decl;
	    }
#line 15727 "CParse/parser.c"
    break;

  case 365: /* declarator: pointer notso_direct_declarator  */
#line 10722 "CParse/parser.y"
                                              {
              (yyval.decl) = (yyvsp[0].decl);
	      if ((yyval.decl).type) {
		SwigType_push((yyvsp[-1].type),(yyval.decl).type);
		Delete((yyval.decl).type);
	      }
	      (yyval.decl).type = (yyvsp[-1].type);
           }
#line 15740 "CParse/parser.c"
    break;

  case 366: /* declarator: pointer AND notso_direct_declarator  */
#line 10730 "CParse/parser.y"
                                                 {
              (yyval.decl) = (yyvsp[0].decl);
	      SwigType_add_reference((yyvsp[-2].type));
              if ((yyval.decl).type) {
		SwigType_push((yyvsp[-2].type),(yyval.decl).type);
		Delete((yyval.decl).type);
	      }
	      (yyval.decl).type = (yyvsp[-2].type);
           }
#line 15754 "CParse/parser.c"
    break;

  case 367: /* declarator: pointer LAND notso_direct_declarator  */
#line 10739 "CParse/parser.y"
                                                  {
              (yyval.decl) = (yyvsp[0].decl);
	      SwigType_add_rvalue_reference((yyvsp[-2].type));
              if ((yyval.decl).type) {
		SwigType_push((yyvsp[-2].type),(yyval.decl).type);
		Delete((yyval.decl).type);
	      }
	      (yyval.decl).type = (yyvsp[-2].type);
           }
#line 15768 "CParse/parser.c"
    break;

  case 368: /* declarator: direct_declarator  */
#line 10748 "CParse/parser.y"
                               {
              (yyval.decl) = (yyvsp[0].decl);
	      if (!(yyval.decl).type) (yyval.decl).type = NewStringEmpty();
           }
#line 15777 "CParse/parser.c"
    break;

  case 369: /* declarator: AND notso_direct_declarator  */
#line 10752 "CParse/parser.y"
                                         {
	     (yyval.decl) = (yyvsp[0].decl);
	     (yyval.decl).type = NewStringEmpty();
	     SwigType_add_reference((yyval.decl).type);
	     if ((yyvsp[0].decl).type) {
	       SwigType_push((yyval.decl).type,(yyvsp[0].decl).type);
	       Delete((yyvsp[0].decl).type);
	     }
           }
#line 15791 "CParse/parser.c"
    break;

  case 370: /* declarator: LAND notso_direct_declarator  */
#line 10761 "CParse/parser.y"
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
#line 15807 "CParse/parser.c"
    break;

  case 371: /* declarator: further_member_pointer notso_direct_declarator  */
#line 10772 "CParse/parser.y"
                                                            {     /* swig4ada: 'int C::**p', 'int C::* const &p'. */
	     (yyval.decl) = (yyvsp[0].decl);
	     if ((yyval.decl).type) {
	       SwigType_push((yyvsp[-1].type),(yyval.decl).type);
	       Delete((yyval.decl).type);
	     }
	     (yyval.decl).type = (yyvsp[-1].type);
	   }
#line 15820 "CParse/parser.c"
    break;

  case 372: /* declarator: idcolon DSTAR notso_direct_declarator  */
#line 10780 "CParse/parser.y"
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
#line 15836 "CParse/parser.c"
    break;

  case 373: /* declarator: pointer idcolon DSTAR notso_direct_declarator  */
#line 10791 "CParse/parser.y"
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
#line 15853 "CParse/parser.c"
    break;

  case 374: /* declarator: idcolon DSTAR type_qualifier notso_direct_declarator  */
#line 10806 "CParse/parser.y"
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
#line 15870 "CParse/parser.c"
    break;

  case 375: /* declarator: pointer idcolon DSTAR type_qualifier notso_direct_declarator  */
#line 10818 "CParse/parser.y"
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
#line 15888 "CParse/parser.c"
    break;

  case 376: /* declarator: pointer idcolon DSTAR AND notso_direct_declarator  */
#line 10831 "CParse/parser.y"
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
#line 15903 "CParse/parser.c"
    break;

  case 377: /* declarator: idcolon DSTAR AND notso_direct_declarator  */
#line 10841 "CParse/parser.y"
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
#line 15919 "CParse/parser.c"
    break;

  case 378: /* declarator: pointer ELLIPSIS notso_direct_declarator  */
#line 10855 "CParse/parser.y"
                                                       {
              (yyval.decl) = (yyvsp[0].decl);
	      if ((yyval.decl).type) {
		SwigType_push((yyvsp[-2].type),(yyval.decl).type);
		Delete((yyval.decl).type);
	      }
	      (yyval.decl).type = (yyvsp[-2].type);
	      SwigType_add_variadic((yyval.decl).type);
           }
#line 15933 "CParse/parser.c"
    break;

  case 379: /* declarator: pointer AND ELLIPSIS notso_direct_declarator  */
#line 10864 "CParse/parser.y"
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
#line 15948 "CParse/parser.c"
    break;

  case 380: /* declarator: pointer LAND ELLIPSIS notso_direct_declarator  */
#line 10874 "CParse/parser.y"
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
#line 15963 "CParse/parser.c"
    break;

  case 381: /* declarator: AND ELLIPSIS notso_direct_declarator  */
#line 10884 "CParse/parser.y"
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
#line 15978 "CParse/parser.c"
    break;

  case 382: /* declarator: LAND ELLIPSIS notso_direct_declarator  */
#line 10894 "CParse/parser.y"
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
#line 15995 "CParse/parser.c"
    break;

  case 383: /* declarator: idcolon DSTAR ELLIPSIS notso_direct_declarator  */
#line 10906 "CParse/parser.y"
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
#line 16012 "CParse/parser.c"
    break;

  case 384: /* declarator: pointer idcolon DSTAR ELLIPSIS notso_direct_declarator  */
#line 10918 "CParse/parser.y"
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
#line 16030 "CParse/parser.c"
    break;

  case 385: /* declarator: pointer idcolon DSTAR AND ELLIPSIS notso_direct_declarator  */
#line 10931 "CParse/parser.y"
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
#line 16046 "CParse/parser.c"
    break;

  case 386: /* declarator: pointer idcolon DSTAR LAND ELLIPSIS notso_direct_declarator  */
#line 10942 "CParse/parser.y"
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
#line 16062 "CParse/parser.c"
    break;

  case 387: /* declarator: idcolon DSTAR AND ELLIPSIS notso_direct_declarator  */
#line 10953 "CParse/parser.y"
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
#line 16079 "CParse/parser.c"
    break;

  case 388: /* declarator: idcolon DSTAR LAND ELLIPSIS notso_direct_declarator  */
#line 10965 "CParse/parser.y"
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
#line 16096 "CParse/parser.c"
    break;

  case 389: /* notso_direct_declarator: idcolon  */
#line 10979 "CParse/parser.y"
                                  {
                /* Note: This is non-standard C.  Template declarator is allowed to follow an identifier */
		 (yyval.decl) = default_decl;
                 (yyval.decl).id = Char((yyvsp[0].str));
                  }
#line 16106 "CParse/parser.c"
    break;

  case 390: /* notso_direct_declarator: NOT idcolon  */
#line 10984 "CParse/parser.y"
                                {
		  (yyval.decl) = default_decl;
                  (yyval.decl).id = Char(NewStringf("~%s",(yyvsp[0].str)));
                  }
#line 16115 "CParse/parser.c"
    break;

  case 391: /* notso_direct_declarator: LPAREN idcolon RPAREN  */
#line 10990 "CParse/parser.y"
                                         {
		  (yyval.decl) = default_decl;
                  (yyval.decl).id = Char((yyvsp[-1].str));
                  }
#line 16124 "CParse/parser.c"
    break;

  case 392: /* notso_direct_declarator: LPAREN pointer notso_direct_declarator RPAREN  */
#line 11002 "CParse/parser.y"
                                                                      {
		    (yyval.decl) = (yyvsp[-1].decl);
		    if ((yyval.decl).type) {
		      SwigType_push((yyvsp[-2].type),(yyval.decl).type);
		      Delete((yyval.decl).type);
		    }
		    (yyval.decl).type = (yyvsp[-2].type);
                  }
#line 16137 "CParse/parser.c"
    break;

  case 393: /* notso_direct_declarator: LPAREN pointer notso_direct_declarator type_qualifier RPAREN  */
#line 11013 "CParse/parser.y"
                                                                                     {
		    (yyval.decl) = (yyvsp[-2].decl);
		    swig4ada_qualified_function_returns(&(yyval.decl).type, (yyvsp[-1].str), (yyvsp[-3].type));
                  }
#line 16146 "CParse/parser.c"
    break;

  case 394: /* notso_direct_declarator: LPAREN idcolon DSTAR direct_declarator type_qualifier RPAREN  */
#line 11017 "CParse/parser.y"
                                                                                     {
		    SwigType *t = NewStringEmpty();
		    (yyval.decl) = (yyvsp[-2].decl);
		    SwigType_add_memberpointer(t, (yyvsp[-4].str));
		    swig4ada_qualified_function_returns(&(yyval.decl).type, (yyvsp[-1].str), t);
                  }
#line 16157 "CParse/parser.c"
    break;

  case 395: /* notso_direct_declarator: LPAREN AND notso_direct_declarator RPAREN  */
#line 11023 "CParse/parser.y"
                                                                  {
		    SwigType *t = NewStringEmpty();
		    (yyval.decl) = (yyvsp[-1].decl);
		    SwigType_add_reference(t);
		    swig4ada_declares(&(yyval.decl).type, t);
                  }
#line 16168 "CParse/parser.c"
    break;

  case 396: /* notso_direct_declarator: LPAREN AND notso_direct_declarator type_qualifier RPAREN  */
#line 11029 "CParse/parser.y"
                                                                                 {
		    SwigType *t = NewStringEmpty();
		    (yyval.decl) = (yyvsp[-2].decl);
		    SwigType_add_reference(t);
		    swig4ada_qualified_function_returns(&(yyval.decl).type, (yyvsp[-1].str), t);
                  }
#line 16179 "CParse/parser.c"
    break;

  case 397: /* notso_direct_declarator: LPAREN LAND notso_direct_declarator RPAREN  */
#line 11035 "CParse/parser.y"
                                                                   {
		    SwigType *t = NewStringEmpty();
		    (yyval.decl) = (yyvsp[-1].decl);
		    SwigType_add_rvalue_reference(t);
		    swig4ada_declares(&(yyval.decl).type, t);
                  }
#line 16190 "CParse/parser.c"
    break;

  case 398: /* notso_direct_declarator: LPAREN pointer AND notso_direct_declarator type_qualifier RPAREN  */
#line 11041 "CParse/parser.y"
                                                                                         {     /* swig4ada: 'int (*const& get () const) (int);'. */
		    (yyval.decl) = (yyvsp[-2].decl);
		    SwigType_add_reference((yyvsp[-4].type));
		    swig4ada_qualified_function_returns(&(yyval.decl).type, (yyvsp[-1].str), (yyvsp[-4].type));
                  }
#line 16200 "CParse/parser.c"
    break;

  case 399: /* notso_direct_declarator: LPAREN pointer AND notso_direct_declarator RPAREN  */
#line 11046 "CParse/parser.y"
                                                                          {
		    (yyval.decl) = (yyvsp[-1].decl);
		    SwigType_add_reference((yyvsp[-3].type));
		    swig4ada_declares(&(yyval.decl).type, (yyvsp[-3].type));
                  }
#line 16210 "CParse/parser.c"
    break;

  case 400: /* notso_direct_declarator: LPAREN idcolon DSTAR declarator RPAREN  */
#line 11051 "CParse/parser.y"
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
#line 16226 "CParse/parser.c"
    break;

  case 401: /* notso_direct_declarator: LPAREN idcolon DSTAR type_qualifier declarator RPAREN  */
#line 11063 "CParse/parser.y"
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
#line 16242 "CParse/parser.c"
    break;

  case 402: /* notso_direct_declarator: LPAREN idcolon DSTAR abstract_declarator RPAREN  */
#line 11074 "CParse/parser.y"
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
#line 16257 "CParse/parser.c"
    break;

  case 403: /* notso_direct_declarator: LPAREN idcolon DSTAR type_qualifier abstract_declarator RPAREN  */
#line 11084 "CParse/parser.y"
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
#line 16273 "CParse/parser.c"
    break;

  case 404: /* notso_direct_declarator: notso_direct_declarator LBRACKET RBRACKET  */
#line 11095 "CParse/parser.y"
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
#line 16289 "CParse/parser.c"
    break;

  case 405: /* notso_direct_declarator: notso_direct_declarator LBRACKET array_length RBRACKET  */
#line 11106 "CParse/parser.y"
                                                                               { 
		    SwigType *t;
		    (yyval.decl) = (yyvsp[-3].decl);
		    t = NewStringEmpty();
		    SwigType_add_array(t,(yyvsp[-1].str));
		    if ((yyval.decl).type) {
		      SwigType_push(t,(yyval.decl).type);
		      Delete((yyval.decl).type);
		    }
		    (yyval.decl).type = t;
                  }
#line 16305 "CParse/parser.c"
    break;

  case 406: /* notso_direct_declarator: notso_direct_declarator LPAREN parms RPAREN  */
#line 11117 "CParse/parser.y"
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
#line 16327 "CParse/parser.c"
    break;

  case 407: /* direct_declarator: idcolon  */
#line 11136 "CParse/parser.y"
                            {
                /* Note: This is non-standard C.  Template declarator is allowed to follow an identifier */
		 (yyval.decl) = default_decl;
                 (yyval.decl).id = Char((yyvsp[0].str));
                  }
#line 16337 "CParse/parser.c"
    break;

  case 408: /* direct_declarator: NOT idcolon  */
#line 11142 "CParse/parser.y"
                                {
		  (yyval.decl) = default_decl;
                  (yyval.decl).id = Char(NewStringf("~%s",(yyvsp[0].str)));
                  }
#line 16346 "CParse/parser.c"
    break;

  case 409: /* direct_declarator: LPAREN pointer direct_declarator RPAREN  */
#line 11155 "CParse/parser.y"
                                                                {
		    (yyval.decl) = (yyvsp[-1].decl);
		    if ((yyval.decl).type) {
		      SwigType_push((yyvsp[-2].type),(yyval.decl).type);
		      Delete((yyval.decl).type);
		    }
		    (yyval.decl).type = (yyvsp[-2].type);
                  }
#line 16359 "CParse/parser.c"
    break;

  case 410: /* direct_declarator: LPAREN pointer direct_declarator type_qualifier RPAREN  */
#line 11167 "CParse/parser.y"
                                                                               {
		    (yyval.decl) = (yyvsp[-2].decl);
		    swig4ada_qualified_function_returns(&(yyval.decl).type, (yyvsp[-1].str), (yyvsp[-3].type));
                  }
#line 16368 "CParse/parser.c"
    break;

  case 411: /* direct_declarator: LPAREN idcolon DSTAR direct_declarator type_qualifier RPAREN  */
#line 11172 "CParse/parser.y"
                                                                                     {
		    SwigType *t = NewStringEmpty();
		    (yyval.decl) = (yyvsp[-2].decl);
		    SwigType_add_memberpointer(t, (yyvsp[-4].str));
		    swig4ada_qualified_function_returns(&(yyval.decl).type, (yyvsp[-1].str), t);
                  }
#line 16379 "CParse/parser.c"
    break;

  case 412: /* direct_declarator: LPAREN AND direct_declarator RPAREN  */
#line 11178 "CParse/parser.y"
                                                            {     /* swig4ada: a function in the brackets returns the reference ('int (&f ()) [3];'). */
		    SwigType *t = NewStringEmpty();
                    (yyval.decl) = (yyvsp[-1].decl);
		    SwigType_add_reference(t);
		    swig4ada_declares(&(yyval.decl).type, t);
                  }
#line 16390 "CParse/parser.c"
    break;

  case 413: /* direct_declarator: LPAREN pointer AND direct_declarator type_qualifier RPAREN  */
#line 11184 "CParse/parser.y"
                                                                                   {     /* swig4ada: 'int (*const& get () const) (int);'. */
		    (yyval.decl) = (yyvsp[-2].decl);
		    SwigType_add_reference((yyvsp[-4].type));
		    swig4ada_qualified_function_returns(&(yyval.decl).type, (yyvsp[-1].str), (yyvsp[-4].type));
                  }
#line 16400 "CParse/parser.c"
    break;

  case 414: /* direct_declarator: LPAREN pointer AND direct_declarator RPAREN  */
#line 11189 "CParse/parser.y"
                                                                    {     /* swig4ada: 'int (*&r) (int)'. */
		    (yyval.decl) = (yyvsp[-1].decl);
		    SwigType_add_reference((yyvsp[-3].type));
		    swig4ada_declares(&(yyval.decl).type, (yyvsp[-3].type));
                  }
#line 16410 "CParse/parser.c"
    break;

  case 415: /* direct_declarator: LPAREN AND direct_declarator type_qualifier RPAREN  */
#line 11194 "CParse/parser.y"
                                                                           {     /* swig4ada: 'int (&f () const) [3];'. */
		    SwigType *t = NewStringEmpty();
		    (yyval.decl) = (yyvsp[-2].decl);
		    SwigType_add_reference(t);
		    swig4ada_qualified_function_returns(&(yyval.decl).type, (yyvsp[-1].str), t);
                  }
#line 16421 "CParse/parser.c"
    break;

  case 416: /* direct_declarator: LPAREN LAND direct_declarator RPAREN  */
#line 11200 "CParse/parser.y"
                                                             {     /* swig4ada: a function in the brackets returns the reference ('int (&f ()) [3];'). */
		    SwigType *t = NewStringEmpty();
                    (yyval.decl) = (yyvsp[-1].decl);
		    SwigType_add_rvalue_reference(t);
		    swig4ada_declares(&(yyval.decl).type, t);
                  }
#line 16432 "CParse/parser.c"
    break;

  case 417: /* direct_declarator: LPAREN idcolon DSTAR declarator RPAREN  */
#line 11206 "CParse/parser.y"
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
#line 16448 "CParse/parser.c"
    break;

  case 418: /* direct_declarator: LPAREN idcolon DSTAR type_qualifier declarator RPAREN  */
#line 11217 "CParse/parser.y"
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
#line 16465 "CParse/parser.c"
    break;

  case 419: /* direct_declarator: LPAREN idcolon DSTAR abstract_declarator RPAREN  */
#line 11229 "CParse/parser.y"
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
#line 16481 "CParse/parser.c"
    break;

  case 420: /* direct_declarator: LPAREN idcolon DSTAR type_qualifier abstract_declarator RPAREN  */
#line 11240 "CParse/parser.y"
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
#line 16498 "CParse/parser.c"
    break;

  case 421: /* direct_declarator: direct_declarator LBRACKET RBRACKET  */
#line 11252 "CParse/parser.y"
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
#line 16514 "CParse/parser.c"
    break;

  case 422: /* direct_declarator: direct_declarator LBRACKET array_length RBRACKET  */
#line 11263 "CParse/parser.y"
                                                                         { 
		    SwigType *t;
		    (yyval.decl) = (yyvsp[-3].decl);
		    t = NewStringEmpty();
		    SwigType_add_array(t,(yyvsp[-1].str));
		    if ((yyval.decl).type) {
		      SwigType_push(t,(yyval.decl).type);
		      Delete((yyval.decl).type);
		    }
		    (yyval.decl).type = t;
                  }
#line 16530 "CParse/parser.c"
    break;

  case 423: /* direct_declarator: direct_declarator LPAREN parms RPAREN  */
#line 11274 "CParse/parser.y"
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
#line 16552 "CParse/parser.c"
    break;

  case 424: /* direct_declarator: OPERATOR ID LPAREN parms RPAREN  */
#line 11296 "CParse/parser.y"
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
#line 16568 "CParse/parser.c"
    break;

  case 425: /* abstract_declarator: pointer variadic_opt  */
#line 11309 "CParse/parser.y"
                                           {
		    (yyval.decl) = default_decl;
		    (yyval.decl).type = (yyvsp[-1].type);
		    if ((yyvsp[0].intvalue)) SwigType_add_variadic((yyval.decl).type);
                  }
#line 16578 "CParse/parser.c"
    break;

  case 426: /* abstract_declarator: pointer direct_abstract_declarator  */
#line 11314 "CParse/parser.y"
                                                       { 
                     (yyval.decl) = (yyvsp[0].decl);
                     SwigType_push((yyvsp[-1].type),(yyvsp[0].decl).type);
		     (yyval.decl).type = (yyvsp[-1].type);
		     Delete((yyvsp[0].decl).type);
                  }
#line 16589 "CParse/parser.c"
    break;

  case 427: /* abstract_declarator: pointer AND variadic_opt  */
#line 11320 "CParse/parser.y"
                                             {
		    (yyval.decl) = default_decl;
		    (yyval.decl).type = (yyvsp[-2].type);
		    SwigType_add_reference((yyval.decl).type);
		    if ((yyvsp[0].intvalue)) SwigType_add_variadic((yyval.decl).type);
		  }
#line 16600 "CParse/parser.c"
    break;

  case 428: /* abstract_declarator: pointer LAND variadic_opt  */
#line 11326 "CParse/parser.y"
                                              {
		    (yyval.decl) = default_decl;
		    (yyval.decl).type = (yyvsp[-2].type);
		    SwigType_add_rvalue_reference((yyval.decl).type);
		    if ((yyvsp[0].intvalue)) SwigType_add_variadic((yyval.decl).type);
		  }
#line 16611 "CParse/parser.c"
    break;

  case 429: /* abstract_declarator: pointer AND direct_abstract_declarator  */
#line 11332 "CParse/parser.y"
                                                           {
		    (yyval.decl) = (yyvsp[0].decl);
		    SwigType_add_reference((yyvsp[-2].type));
		    if ((yyval.decl).type) {
		      SwigType_push((yyvsp[-2].type),(yyval.decl).type);
		      Delete((yyval.decl).type);
		    }
		    (yyval.decl).type = (yyvsp[-2].type);
                  }
#line 16625 "CParse/parser.c"
    break;

  case 430: /* abstract_declarator: pointer LAND direct_abstract_declarator  */
#line 11341 "CParse/parser.y"
                                                            {
		    (yyval.decl) = (yyvsp[0].decl);
		    SwigType_add_rvalue_reference((yyvsp[-2].type));
		    if ((yyval.decl).type) {
		      SwigType_push((yyvsp[-2].type),(yyval.decl).type);
		      Delete((yyval.decl).type);
		    }
		    (yyval.decl).type = (yyvsp[-2].type);
                  }
#line 16639 "CParse/parser.c"
    break;

  case 432: /* abstract_declarator: AND direct_abstract_declarator  */
#line 11351 "CParse/parser.y"
                                                   {
		    (yyval.decl) = (yyvsp[0].decl);
		    (yyval.decl).type = NewStringEmpty();
		    SwigType_add_reference((yyval.decl).type);
		    if ((yyvsp[0].decl).type) {
		      SwigType_push((yyval.decl).type,(yyvsp[0].decl).type);
		      Delete((yyvsp[0].decl).type);
		    }
                  }
#line 16653 "CParse/parser.c"
    break;

  case 433: /* abstract_declarator: LAND direct_abstract_declarator  */
#line 11360 "CParse/parser.y"
                                                    {
		    (yyval.decl) = (yyvsp[0].decl);
		    (yyval.decl).type = NewStringEmpty();
		    SwigType_add_rvalue_reference((yyval.decl).type);
		    if ((yyvsp[0].decl).type) {
		      SwigType_push((yyval.decl).type,(yyvsp[0].decl).type);
		      Delete((yyvsp[0].decl).type);
		    }
                  }
#line 16667 "CParse/parser.c"
    break;

  case 434: /* abstract_declarator: AND variadic_opt  */
#line 11369 "CParse/parser.y"
                                     {
		    (yyval.decl) = default_decl;
                    (yyval.decl).type = NewStringEmpty();
		    SwigType_add_reference((yyval.decl).type);
		    if ((yyvsp[0].intvalue)) SwigType_add_variadic((yyval.decl).type);
                  }
#line 16678 "CParse/parser.c"
    break;

  case 435: /* abstract_declarator: LAND variadic_opt  */
#line 11375 "CParse/parser.y"
                                      {
		    (yyval.decl) = default_decl;
                    (yyval.decl).type = NewStringEmpty();
		    SwigType_add_rvalue_reference((yyval.decl).type);
		    if ((yyvsp[0].intvalue)) SwigType_add_variadic((yyval.decl).type);
                  }
#line 16689 "CParse/parser.c"
    break;

  case 436: /* abstract_declarator: idcolon DSTAR  */
#line 11381 "CParse/parser.y"
                                  { 
		    (yyval.decl) = default_decl;
		    (yyval.decl).type = NewStringEmpty();
                    SwigType_add_memberpointer((yyval.decl).type,(yyvsp[-1].str));
      	          }
#line 16699 "CParse/parser.c"
    break;

  case 437: /* abstract_declarator: idcolon DSTAR type_qualifier  */
#line 11386 "CParse/parser.y"
                                                 {
		    (yyval.decl) = default_decl;
		    (yyval.decl).type = NewStringEmpty();
		    SwigType_add_memberpointer((yyval.decl).type, (yyvsp[-2].str));
		    SwigType_push((yyval.decl).type, (yyvsp[0].str));
		  }
#line 16710 "CParse/parser.c"
    break;

  case 438: /* abstract_declarator: pointer idcolon DSTAR  */
#line 11392 "CParse/parser.y"
                                          { 
		    (yyval.decl) = default_decl;
		    SwigType *t = NewStringEmpty();
                    (yyval.decl).type = (yyvsp[-2].type);
		    SwigType_add_memberpointer(t,(yyvsp[-1].str));
		    SwigType_push((yyval.decl).type,t);
		    Delete(t);
                  }
#line 16723 "CParse/parser.c"
    break;

  case 439: /* abstract_declarator: pointer idcolon DSTAR direct_abstract_declarator  */
#line 11400 "CParse/parser.y"
                                                                     { 
		    (yyval.decl) = (yyvsp[0].decl);
		    SwigType_add_memberpointer((yyvsp[-3].type),(yyvsp[-2].str));
		    if ((yyval.decl).type) {
		      SwigType_push((yyvsp[-3].type),(yyval.decl).type);
		      Delete((yyval.decl).type);
		    }
		    (yyval.decl).type = (yyvsp[-3].type);
                  }
#line 16737 "CParse/parser.c"
    break;

  case 440: /* array_length: expr  */
#line 11419 "CParse/parser.y"
                      {
		 (yyval.str) = (yyvsp[0].dtype).val;
	       }
#line 16745 "CParse/parser.c"
    break;

  case 441: /* array_length: STAR  */
#line 11422 "CParse/parser.y"
                      {
		 (yyval.str) = NewString("*");
	       }
#line 16753 "CParse/parser.c"
    break;

  case 442: /* array_length: STATIC expr  */
#line 11425 "CParse/parser.y"
                             {
		 (yyval.str) = (yyvsp[0].dtype).val;
	       }
#line 16761 "CParse/parser.c"
    break;

  case 443: /* array_length: type_qualifier STATIC expr  */
#line 11428 "CParse/parser.y"
                                            {
		 (yyval.str) = (yyvsp[0].dtype).val;
	       }
#line 16769 "CParse/parser.c"
    break;

  case 444: /* array_length: type_qualifier STAR  */
#line 11431 "CParse/parser.y"
                                     {
		 (yyval.str) = NewString("*");
	       }
#line 16777 "CParse/parser.c"
    break;

  case 445: /* array_length: type_qualifier  */
#line 11434 "CParse/parser.y"
                                {
		 (yyval.str) = NewStringEmpty();
	       }
#line 16785 "CParse/parser.c"
    break;

  case 446: /* direct_abstract_declarator: direct_abstract_declarator LBRACKET RBRACKET  */
#line 11439 "CParse/parser.y"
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
#line 16801 "CParse/parser.c"
    break;

  case 447: /* direct_abstract_declarator: direct_abstract_declarator LBRACKET array_length RBRACKET  */
#line 11450 "CParse/parser.y"
                                                                                  { 
		    SwigType *t;
		    (yyval.decl) = (yyvsp[-3].decl);
		    t = NewStringEmpty();
		    SwigType_add_array(t,(yyvsp[-1].str));
		    if ((yyval.decl).type) {
		      SwigType_push(t,(yyval.decl).type);
		      Delete((yyval.decl).type);
		    }
		    (yyval.decl).type = t;
                  }
#line 16817 "CParse/parser.c"
    break;

  case 448: /* direct_abstract_declarator: LBRACKET RBRACKET  */
#line 11461 "CParse/parser.y"
                                      { 
		    (yyval.decl) = default_decl;
		    (yyval.decl).type = NewStringEmpty();
		    SwigType_add_array((yyval.decl).type,"");
                  }
#line 16827 "CParse/parser.c"
    break;

  case 449: /* direct_abstract_declarator: LBRACKET array_length RBRACKET  */
#line 11466 "CParse/parser.y"
                                                   { 
		    (yyval.decl) = default_decl;
		    (yyval.decl).type = NewStringEmpty();
		    SwigType_add_array((yyval.decl).type,(yyvsp[-1].str));
		  }
#line 16837 "CParse/parser.c"
    break;

  case 450: /* direct_abstract_declarator: LPAREN abstract_declarator RPAREN  */
#line 11471 "CParse/parser.y"
                                                      {
                    (yyval.decl) = (yyvsp[-1].decl);
		  }
#line 16845 "CParse/parser.c"
    break;

  case 451: /* direct_abstract_declarator: direct_abstract_declarator LPAREN parms RPAREN  */
#line 11474 "CParse/parser.y"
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
#line 16879 "CParse/parser.c"
    break;

  case 452: /* direct_abstract_declarator: direct_abstract_declarator LPAREN parms RPAREN qualifiers_of_a_type  */
#line 11503 "CParse/parser.y"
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
#line 16902 "CParse/parser.c"
    break;

  case 453: /* direct_abstract_declarator: LPAREN parms RPAREN  */
#line 11521 "CParse/parser.y"
                                        {
		    (yyval.decl) = default_decl;
                    (yyval.decl).type = NewStringEmpty();
                    SwigType_add_function((yyval.decl).type,(yyvsp[-1].pl));
		    (yyval.decl).parms = (yyvsp[-1].pl);
		    (yyval.decl).have_parms = 1;
                  }
#line 16914 "CParse/parser.c"
    break;

  case 454: /* direct_abstract_declarator: LPAREN parms RPAREN qualifiers_of_a_type  */
#line 11528 "CParse/parser.y"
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
#line 16929 "CParse/parser.c"
    break;

  case 455: /* pointer: pointer STAR type_qualifier  */
#line 11541 "CParse/parser.y"
                                             {
	     (yyval.type) = (yyvsp[-2].type);
             SwigType_add_pointer((yyval.type));
	     SwigType_push((yyval.type),(yyvsp[0].str));
           }
#line 16939 "CParse/parser.c"
    break;

  case 456: /* pointer: pointer STAR  */
#line 11546 "CParse/parser.y"
                              {
	     (yyval.type) = (yyvsp[-1].type);
	     SwigType_add_pointer((yyval.type));
	   }
#line 16948 "CParse/parser.c"
    break;

  case 457: /* pointer: STAR type_qualifier  */
#line 11550 "CParse/parser.y"
                                 {
	     (yyval.type) = NewStringEmpty();
	     SwigType_add_pointer((yyval.type));
	     SwigType_push((yyval.type),(yyvsp[0].str));
           }
#line 16958 "CParse/parser.c"
    break;

  case 458: /* pointer: STAR  */
#line 11555 "CParse/parser.y"
                  {
	     (yyval.type) = NewStringEmpty();
	     SwigType_add_pointer((yyval.type));
           }
#line 16967 "CParse/parser.c"
    break;

  case 459: /* further_member_pointer: idcolon DSTAR member_pointer_tail  */
#line 11565 "CParse/parser.y"
                                                           {
	     (yyval.type) = NewStringEmpty();
	     SwigType_add_memberpointer((yyval.type),(yyvsp[-2].str));
	     SwigType_push((yyval.type),(yyvsp[0].type));
	     Delete((yyvsp[0].type));
           }
#line 16978 "CParse/parser.c"
    break;

  case 460: /* further_member_pointer: pointer idcolon DSTAR member_pointer_tail  */
#line 11571 "CParse/parser.y"
                                                       {
	     (yyval.type) = (yyvsp[-3].type);
	     SwigType_add_memberpointer((yyval.type),(yyvsp[-2].str));
	     SwigType_push((yyval.type),(yyvsp[0].type));
	     Delete((yyvsp[0].type));
           }
#line 16989 "CParse/parser.c"
    break;

  case 462: /* member_pointer_tail: pointer AND  */
#line 11580 "CParse/parser.y"
                         {
	     (yyval.type) = (yyvsp[-1].type);
	     SwigType_add_reference((yyval.type));
           }
#line 16998 "CParse/parser.c"
    break;

  case 463: /* member_pointer_tail: pointer LAND  */
#line 11584 "CParse/parser.y"
                          {
	     (yyval.type) = (yyvsp[-1].type);
	     SwigType_add_rvalue_reference((yyval.type));
           }
#line 17007 "CParse/parser.c"
    break;

  case 464: /* member_pointer_tail: type_qualifier AND  */
#line 11588 "CParse/parser.y"
                                {
	     (yyval.type) = (yyvsp[-1].str);
	     SwigType_add_reference((yyval.type));
           }
#line 17016 "CParse/parser.c"
    break;

  case 465: /* member_pointer_tail: type_qualifier LAND  */
#line 11592 "CParse/parser.y"
                                 {     /* 'int C::* const &&' */
	     (yyval.type) = (yyvsp[-1].str);
	     SwigType_add_rvalue_reference((yyval.type));
           }
#line 17025 "CParse/parser.c"
    break;

  case 466: /* member_pointer_tail: type_qualifier pointer  */
#line 11596 "CParse/parser.y"
                                    {
	     (yyval.type) = (yyvsp[-1].str);
	     SwigType_push((yyval.type),(yyvsp[0].type));
	     Delete((yyvsp[0].type));
           }
#line 17035 "CParse/parser.c"
    break;

  case 467: /* member_pointer_tail: type_qualifier pointer AND  */
#line 11601 "CParse/parser.y"
                                        {
	     (yyval.type) = (yyvsp[-2].str);
	     SwigType_push((yyval.type),(yyvsp[-1].type));
	     SwigType_add_reference((yyval.type));
	     Delete((yyvsp[-1].type));
           }
#line 17046 "CParse/parser.c"
    break;

  case 469: /* unnamed_declarator: direct_abstract_declarator ELLIPSIS  */
#line 11610 "CParse/parser.y"
                                                 {     /* A pack of the types of functions, 'T (int)...'. */
	     (yyval.decl) = (yyvsp[-1].decl);
	     SwigType_add_variadic((yyval.decl).type);
           }
#line 17055 "CParse/parser.c"
    break;

  case 470: /* unnamed_declarator: idcolon DSTAR AND  */
#line 11614 "CParse/parser.y"
                               {     /* 'int C::*&' */
	     (yyval.decl) = default_decl;
	     (yyval.decl).type = NewStringEmpty();
	     SwigType_add_memberpointer((yyval.decl).type,(yyvsp[-2].str));
	     SwigType_add_reference((yyval.decl).type);
           }
#line 17066 "CParse/parser.c"
    break;

  case 471: /* unnamed_declarator: idcolon DSTAR LAND  */
#line 11620 "CParse/parser.y"
                                {     /* 'int C::*&&' */
	     (yyval.decl) = default_decl;
	     (yyval.decl).type = NewStringEmpty();
	     SwigType_add_memberpointer((yyval.decl).type,(yyvsp[-2].str));
	     SwigType_add_rvalue_reference((yyval.decl).type);
           }
#line 17077 "CParse/parser.c"
    break;

  case 472: /* unnamed_declarator: pointer idcolon DSTAR AND  */
#line 11626 "CParse/parser.y"
                                       {
	     (yyval.decl) = default_decl;
	     (yyval.decl).type = (yyvsp[-3].type);
	     SwigType_add_memberpointer((yyval.decl).type,(yyvsp[-2].str));
	     SwigType_add_reference((yyval.decl).type);
           }
#line 17088 "CParse/parser.c"
    break;

  case 473: /* unnamed_declarator: idcolon DSTAR direct_abstract_declarator  */
#line 11632 "CParse/parser.y"
                                                      {     /* 'int C::* [3]' */
	     (yyval.decl) = (yyvsp[0].decl);
	     SwigType *t = NewStringEmpty();
	     SwigType_add_memberpointer(t,(yyvsp[-2].str));
	     SwigType_push(t,(yyval.decl).type);
	     Delete((yyval.decl).type);
	     (yyval.decl).type = t;
           }
#line 17101 "CParse/parser.c"
    break;

  case 474: /* unnamed_declarator: idcolon DSTAR type_qualifier direct_abstract_declarator  */
#line 11640 "CParse/parser.y"
                                                                     {
	     (yyval.decl) = (yyvsp[0].decl);
	     SwigType *t = NewStringEmpty();
	     SwigType_add_memberpointer(t,(yyvsp[-3].str));
	     SwigType_push(t,(yyvsp[-1].str));
	     SwigType_push(t,(yyval.decl).type);
	     Delete((yyval.decl).type);
	     (yyval.decl).type = t;
           }
#line 17115 "CParse/parser.c"
    break;

  case 475: /* unnamed_declarator: further_member_pointer  */
#line 11649 "CParse/parser.y"
                                    {
	     (yyval.decl) = default_decl;
	     (yyval.decl).type = (yyvsp[0].type);
           }
#line 17124 "CParse/parser.c"
    break;

  case 476: /* unnamed_declarator: further_member_pointer direct_abstract_declarator  */
#line 11653 "CParse/parser.y"
                                                               {
	     (yyval.decl) = (yyvsp[0].decl);
	     SwigType_push((yyvsp[-1].type),(yyval.decl).type);
	     Delete((yyval.decl).type);
	     (yyval.decl).type = (yyvsp[-1].type);
           }
#line 17135 "CParse/parser.c"
    break;

  case 478: /* qualifiers_of_a_type: noexcept_of_a_type  */
#line 11665 "CParse/parser.y"
                                    {
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).qualifier = NewStringEmpty();
		  if ((yyvsp[0].intvalue)) swig4ada_add_noexcept((yyval.dtype).qualifier);
	       }
#line 17145 "CParse/parser.c"
    break;

  case 479: /* qualifiers_of_a_type: cv_ref_qualifier noexcept_of_a_type  */
#line 11670 "CParse/parser.y"
                                                     {
		  (yyval.dtype) = (yyvsp[-1].dtype);
		  if ((yyvsp[0].intvalue)) swig4ada_add_noexcept((yyval.dtype).qualifier);
	       }
#line 17154 "CParse/parser.c"
    break;

  case 480: /* noexcept_of_a_type: NOEXCEPT  */
#line 11676 "CParse/parser.y"
                                        { (yyval.intvalue) = 1; }
#line 17160 "CParse/parser.c"
    break;

  case 481: /* noexcept_of_a_type: NOEXCEPT LPAREN expr RPAREN  */
#line 11677 "CParse/parser.y"
                                             { (yyval.intvalue) = (yyvsp[-1].dtype).val && Equal((yyvsp[-1].dtype).val, "true"); }
#line 17166 "CParse/parser.c"
    break;

  case 482: /* cv_ref_qualifier: type_qualifier  */
#line 11681 "CParse/parser.y"
                                  {
		  (yyval.dtype).qualifier = (yyvsp[0].str);
	       }
#line 17174 "CParse/parser.c"
    break;

  case 483: /* cv_ref_qualifier: type_qualifier ref_qualifier  */
#line 11684 "CParse/parser.y"
                                              {
		  (yyval.dtype).qualifier = (yyvsp[-1].str);
		  (yyval.dtype).refqualifier = (yyvsp[0].str);
		  SwigType_push((yyval.dtype).qualifier, (yyvsp[0].str));
	       }
#line 17184 "CParse/parser.c"
    break;

  case 484: /* cv_ref_qualifier: ref_qualifier  */
#line 11689 "CParse/parser.y"
                               {
		  (yyval.dtype).qualifier = NewStringEmpty();
		  (yyval.dtype).refqualifier = (yyvsp[0].str);
		  SwigType_push((yyval.dtype).qualifier, (yyvsp[0].str));
	       }
#line 17194 "CParse/parser.c"
    break;

  case 485: /* ref_qualifier: AND  */
#line 11696 "CParse/parser.y"
                    {
	          (yyval.str) = NewStringEmpty();
	          SwigType_add_reference((yyval.str));
	       }
#line 17203 "CParse/parser.c"
    break;

  case 486: /* ref_qualifier: LAND  */
#line 11700 "CParse/parser.y"
                      {
	          (yyval.str) = NewStringEmpty();
	          SwigType_add_rvalue_reference((yyval.str));
	       }
#line 17212 "CParse/parser.c"
    break;

  case 487: /* type_qualifier: type_qualifier_raw  */
#line 11706 "CParse/parser.y"
                                    {
	          (yyval.str) = NewStringEmpty();
	          if ((yyvsp[0].id)) SwigType_add_qualifier((yyval.str),(yyvsp[0].id));
               }
#line 17221 "CParse/parser.c"
    break;

  case 488: /* type_qualifier: type_qualifier type_qualifier_raw  */
#line 11710 "CParse/parser.y"
                                                       {
		  (yyval.str) = (yyvsp[-1].str);
	          if ((yyvsp[0].id)) SwigType_add_qualifier((yyval.str),(yyvsp[0].id));
               }
#line 17230 "CParse/parser.c"
    break;

  case 489: /* type_qualifier_raw: CONST_QUAL  */
#line 11716 "CParse/parser.y"
                                 { (yyval.id) = "const"; }
#line 17236 "CParse/parser.c"
    break;

  case 490: /* type_qualifier_raw: VOLATILE  */
#line 11717 "CParse/parser.y"
                               { (yyval.id) = "volatile"; }
#line 17242 "CParse/parser.c"
    break;

  case 491: /* type_qualifier_raw: REGISTER  */
#line 11718 "CParse/parser.y"
                               { (yyval.id) = 0; }
#line 17248 "CParse/parser.c"
    break;

  case 492: /* type: rawtype  */
#line 11724 "CParse/parser.y"
                                    {
                   (yyval.type) = (yyvsp[0].type);
                   Replace((yyval.type),"typename ","", DOH_REPLACE_ANY);
                }
#line 17257 "CParse/parser.c"
    break;

  case 493: /* rawtype: type_qualifier type_right  */
#line 11730 "CParse/parser.y"
                                           {
                   (yyval.type) = (yyvsp[0].type);
	           qualify_type((yyval.type),(yyvsp[-1].str));
               }
#line 17266 "CParse/parser.c"
    break;

  case 495: /* rawtype: type_right type_qualifier  */
#line 11735 "CParse/parser.y"
                                           {
		  (yyval.type) = (yyvsp[-1].type);
	          qualify_type((yyval.type),(yyvsp[0].str));
	       }
#line 17275 "CParse/parser.c"
    break;

  case 496: /* rawtype: type_right CONSTEXPR  */
#line 11739 "CParse/parser.y"
                                      {
		  /* swig4ada: the specifiers of a declaration may come in any order, and 'constexpr' after the type is
		     as it is ahead of it. Upstream's grammar has it ahead alone, and took the other for a syntax error,
		     which ended the reading of the header. */
		  (yyval.type) = (yyvsp[-1].type);
		  constexpr_after_type = 1;
	       }
#line 17287 "CParse/parser.c"
    break;

  case 497: /* rawtype: type_qualifier type_right type_qualifier  */
#line 11746 "CParse/parser.y"
                                                                                            {
		  (yyval.type) = (yyvsp[-1].type);
	          qualify_type((yyval.type),(yyvsp[0].str));
	          qualify_type((yyval.type),(yyvsp[-2].str));
	       }
#line 17297 "CParse/parser.c"
    break;

  case 498: /* rawtype: rawtype ELLIPSIS  */
#line 11751 "CParse/parser.y"
                                      {
		  (yyval.type) = (yyvsp[-1].type);
		  SwigType_add_variadic((yyval.type));
	       }
#line 17306 "CParse/parser.c"
    break;

  case 502: /* type_right: c_enum_key idcolon  */
#line 11760 "CParse/parser.y"
                                    { (yyval.type) = NewStringf("enum %s", (yyvsp[0].str)); }
#line 17312 "CParse/parser.c"
    break;

  case 503: /* type_right: idcolon  */
#line 11762 "CParse/parser.y"
                                   {
		  (yyval.type) = (yyvsp[0].str);
               }
#line 17320 "CParse/parser.c"
    break;

  case 504: /* type_right: cpptype idcolon  */
#line 11765 "CParse/parser.y"
                                           {
		 (yyval.type) = NewStringf("%s %s", (yyvsp[-1].type), (yyvsp[0].str));
               }
#line 17328 "CParse/parser.c"
    break;

  case 506: /* type_right: TYPENAME decltype  */
#line 11769 "CParse/parser.y"
                                   { (yyval.type) = (yyvsp[0].type); }
#line 17334 "CParse/parser.c"
    break;

  case 508: /* decltype: decltype_alone NONID DCOLON idtemplatetemplate  */
#line 11775 "CParse/parser.y"
                                                                {
		 (yyval.type) = NewStringf("%s::%s", (yyvsp[-3].type), (yyvsp[0].str));
	       }
#line 17342 "CParse/parser.c"
    break;

  case 509: /* decltype: decltype_alone NONID DCOLON idtemplatetemplate idcolontail  */
#line 11778 "CParse/parser.y"
                                                                            {
		 (yyval.type) = NewStringf("%s::%s%s", (yyvsp[-4].type), (yyvsp[-1].str), (yyvsp[0].str));
		 Delete((yyvsp[0].str));
	       }
#line 17351 "CParse/parser.c"
    break;

  case 510: /* @21: %empty  */
#line 11784 "CParse/parser.y"
                                      {
		 (yyval.str) = get_raw_text_balanced('(', ')');
		 if (!(yyval.str)) {     /* swig4ada: at the line of it, and not at the end of the input. */
		   Swig_error(cparse_file, cparse_line, "Missing ')'. Reached end of input.\n");
		   Exit(EXIT_FAILURE);
		 }
		 if (swig4ada_typeof_written())     /* swig4ada: of the word which was read, as an expression in the brackets may have its own. */
		   Setmeta((yyval.str), "swig4ada:typeof", swig4ada_typeof_written() == 3 ? "underlying" : swig4ada_typeof_written() == 2 ? "unqual" : "1");
	       }
#line 17365 "CParse/parser.c"
    break;

  case 511: /* @22: %empty  */
#line 11792 "CParse/parser.y"
                                 {
		 (yyval.intvalue) = bracket_depth();     /* swig4ada */
		 if (swig4ada_is_the_name_of_a_type((yyvsp[0].str))) {
		   scanner_next_token(TYPE_NAMED);
		   Setmeta((yyvsp[0].str), "swig4ada:of_a_type", "1");
		 }
	       }
#line 17377 "CParse/parser.c"
    break;

  case 512: /* decltype_alone: DECLTYPE LPAREN @21 @22 decltypeexpr  */
#line 11798 "CParse/parser.y"
                              {
		 String *expr = (yyvsp[-2].str);
		 int of_typeof = Getmeta(expr, "swig4ada:typeof") != 0;     /* swig4ada */
		 int is_unqual = of_typeof && Equal(Getmeta(expr, "swig4ada:typeof"), "unqual");     /* swig4ada */
		 if (of_typeof && Equal(Getmeta(expr, "swig4ada:typeof"), "underlying")) {
		   /* swig4ada: GCC's '__underlying_type (T)', whose type the compiler alone knows, as it may differ from that which the
		      literals have: it is written as it is, as a type which nothing knows, and the brackets were read as for a 'typeof'. */
		   swig4ada_part_the_brackets(expr);
		   (yyval.type) = NewStringf("__underlying_type%s", expr);
		   of_typeof = 0;
		   is_unqual = 0;
		 } else if ((yyvsp[0].type)) {
		   (yyval.type) = (yyvsp[0].type);
		 } else if (!of_typeof && swig4ada_is_left_to_the_instance(expr)) {
		   /* swig4ada: one which names a parameter of the template, or whose type does, is left to each instance, which works it
		      out with the arguments, and says there where it is not worked out. */
		   swig4ada_part_the_brackets(expr);
		   (yyval.type) = NewStringf("decltype%s", expr);
		 } else if (((yyval.type) = swig4ada_type_of_decltype(expr))) {     /* swig4ada: the type of '*p', 'table [0]', 'p->next'. */
		 } else {
		   swig4ada_part_the_brackets(expr);     /* swig4ada */
		   /* swig4ada: C has no 'decltype', and a 'typeof' is written as it was, as it may be of a type which the tool is not shown
		      ('__typeof__ (FILE)'), of which 'decltype' is no type. */
		   (yyval.type) = NewStringf(cparse_cplusplus && !of_typeof ? "decltype%s" : is_unqual ? "__typeof_unqual__%s" : "__typeof__%s", expr);
		   of_typeof = 0;
		   is_unqual = 0;     /* The spelling of GCC, which a wrapper of C takes in every standard. */
		   /* expr includes parentheses but don't include them in the warning message. */
		   Delitem(expr, 0);
		   Delitem(expr, DOH_END);
		   Swig_warning(WARN_CPP11_DECLTYPE, cparse_file, cparse_line, "Unable to deduce decltype for '%s'.\n", expr);
		 }
		 if (of_typeof && !Getmeta(expr, "swig4ada:of_a_type") && (SwigType_isreference((yyval.type)) || SwigType_isrvalue_reference((yyval.type)))) {
		   /* swig4ada: 'typeof' of an expression gives no reference, where 'decltype' of one which is an lvalue does ('*p'), as GCC has
		      it. Of a type it gives that type ('__typeof__ (int &)'). */
		   (yyval.type) = Copy((yyval.type));
		   if (SwigType_isreference((yyval.type)))
		     SwigType_del_reference((yyval.type));
		   else
		     SwigType_del_rvalue_reference((yyval.type));
		 }
		 if (is_unqual)
		   (yyval.type) = swig4ada_unqualified((yyval.type));     /* swig4ada */
		 Delete(expr);
	       }
#line 17426 "CParse/parser.c"
    break;

  case 513: /* decltypeexpr: expr RPAREN  */
#line 11844 "CParse/parser.y"
                             {
		 /* swig4ada: a text is an array of constant characters, and 'decltype' gives a reference to it. It was taken for a pointer,
		    and the wrapper did not compile. */
		 if ((yyvsp[-1].dtype).type == T_STRING && (yyvsp[-1].dtype).stringval)
		   (yyval.type) = NewStringf("r.a(%d).q(const).char", Len((yyvsp[-1].dtype).stringval) + 1);
		 else
		   (yyval.type) = deduce_type(&(yyvsp[-1].dtype));     /* The address of a character is a T_STRING too. */
	       }
#line 17439 "CParse/parser.c"
    break;

  case 514: /* decltypeexpr: TYPE_NAMED rawtype parameter_declarator RPAREN  */
#line 11852 "CParse/parser.y"
                                                                {     /* swig4ada: 'typeof (char **)', which upstream does not read. */
		 (yyval.type) = Copy((yyvsp[-2].type));
		 collapse_references((yyval.type), (yyvsp[-1].decl).type);
		 SwigType_push((yyval.type), (yyvsp[-1].decl).type);
	       }
#line 17449 "CParse/parser.c"
    break;

  case 515: /* decltypeexpr: error  */
#line 11857 "CParse/parser.y"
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
#line 17469 "CParse/parser.c"
    break;

  case 516: /* primitive_type: primitive_type_list  */
#line 11874 "CParse/parser.y"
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
#line 17498 "CParse/parser.c"
    break;

  case 518: /* primitive_type_list: type_specifier primitive_type_list  */
#line 11901 "CParse/parser.y"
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
#line 17554 "CParse/parser.c"
    break;

  case 519: /* type_specifier: TYPE_INT  */
#line 11955 "CParse/parser.y"
                          { 
		    (yyval.ptype).type = NewString("int");
                    (yyval.ptype).us = 0;
               }
#line 17563 "CParse/parser.c"
    break;

  case 520: /* type_specifier: TYPE_SHORT  */
#line 11959 "CParse/parser.y"
                            { 
                    (yyval.ptype).type = NewString("short");
                    (yyval.ptype).us = 0;
                }
#line 17572 "CParse/parser.c"
    break;

  case 521: /* type_specifier: TYPE_LONG  */
#line 11963 "CParse/parser.y"
                           { 
                    (yyval.ptype).type = NewString("long");
                    (yyval.ptype).us = 0;
                }
#line 17581 "CParse/parser.c"
    break;

  case 522: /* type_specifier: TYPE_CHAR  */
#line 11967 "CParse/parser.y"
                           { 
                    (yyval.ptype).type = NewString("char");
                    (yyval.ptype).us = 0;
                }
#line 17590 "CParse/parser.c"
    break;

  case 523: /* type_specifier: TYPE_WCHAR  */
#line 11971 "CParse/parser.y"
                            { 
                    (yyval.ptype).type = NewString("wchar_t");
                    (yyval.ptype).us = 0;
                }
#line 17599 "CParse/parser.c"
    break;

  case 524: /* type_specifier: TYPE_FLOAT  */
#line 11975 "CParse/parser.y"
                            { 
                    (yyval.ptype).type = NewString("float");
                    (yyval.ptype).us = 0;
                }
#line 17608 "CParse/parser.c"
    break;

  case 525: /* type_specifier: TYPE_DOUBLE  */
#line 11979 "CParse/parser.y"
                             { 
                    (yyval.ptype).type = NewString("double");
                    (yyval.ptype).us = 0;
                }
#line 17617 "CParse/parser.c"
    break;

  case 526: /* type_specifier: TYPE_SIGNED  */
#line 11983 "CParse/parser.y"
                             { 
                    (yyval.ptype).us = NewString("signed");
                    (yyval.ptype).type = 0;
                }
#line 17626 "CParse/parser.c"
    break;

  case 527: /* type_specifier: TYPE_UNSIGNED  */
#line 11987 "CParse/parser.y"
                               { 
                    (yyval.ptype).us = NewString("unsigned");
                    (yyval.ptype).type = 0;
                }
#line 17635 "CParse/parser.c"
    break;

  case 528: /* type_specifier: TYPE_COMPLEX  */
#line 11991 "CParse/parser.y"
                              { 
                    (yyval.ptype).type = NewString("_Complex");
                    (yyval.ptype).us = 0;
                }
#line 17644 "CParse/parser.c"
    break;

  case 529: /* type_specifier: TYPE_NON_ISO_INT8  */
#line 11995 "CParse/parser.y"
                                   { 
                    (yyval.ptype).type = NewString("__int8");
                    (yyval.ptype).us = 0;
                }
#line 17653 "CParse/parser.c"
    break;

  case 530: /* type_specifier: TYPE_NON_ISO_INT16  */
#line 11999 "CParse/parser.y"
                                    { 
                    (yyval.ptype).type = NewString("__int16");
                    (yyval.ptype).us = 0;
                }
#line 17662 "CParse/parser.c"
    break;

  case 531: /* type_specifier: TYPE_NON_ISO_INT32  */
#line 12003 "CParse/parser.y"
                                    { 
                    (yyval.ptype).type = NewString("__int32");
                    (yyval.ptype).us = 0;
                }
#line 17671 "CParse/parser.c"
    break;

  case 532: /* type_specifier: TYPE_NON_ISO_INT64  */
#line 12007 "CParse/parser.y"
                                    { 
                    (yyval.ptype).type = NewString("__int64");
                    (yyval.ptype).us = 0;
                }
#line 17680 "CParse/parser.c"
    break;

  case 537: /* deleted_definition: DELETE_KW  */
#line 12022 "CParse/parser.y"
                               {
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = NewString("delete");
		  (yyval.dtype).type = T_STRING;
		}
#line 17690 "CParse/parser.c"
    break;

  case 538: /* explicit_default: DEFAULT  */
#line 12030 "CParse/parser.y"
                           {
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = NewString("default");
		  (yyval.dtype).type = T_STRING;
		}
#line 17700 "CParse/parser.c"
    break;

  case 540: /* ename: %empty  */
#line 12040 "CParse/parser.y"
                         { (yyval.id) = 0; }
#line 17706 "CParse/parser.c"
    break;

  case 547: /* enumlist: enumlist_item  */
#line 12065 "CParse/parser.y"
                                {
		  Setattr((yyvsp[0].node),"_last",(yyvsp[0].node));
		  (yyval.node) = (yyvsp[0].node);
		}
#line 17715 "CParse/parser.c"
    break;

  case 548: /* enumlist: enumlist_item DOXYGENPOSTSTRING  */
#line 12069 "CParse/parser.y"
                                                  {
		  Setattr((yyvsp[-1].node),"_last",(yyvsp[-1].node));
		  set_comment((yyvsp[-1].node), (yyvsp[0].str));
		  (yyval.node) = (yyvsp[-1].node);
		}
#line 17725 "CParse/parser.c"
    break;

  case 549: /* enumlist: enumlist_item DOXYGENSTRING  */
#line 12074 "CParse/parser.y"
                                              {
		  Setattr((yyvsp[-1].node), "_last", (yyvsp[-1].node));
		  /* Misplaced doxygen string, attach it to previous parameter, like Doxygen does */
		  set_comment((yyvsp[-1].node), (yyvsp[0].str));
		  (yyval.node) = (yyvsp[-1].node);
		}
#line 17736 "CParse/parser.c"
    break;

  case 550: /* enumlist: enumlist_item COMMA enumlist  */
#line 12080 "CParse/parser.y"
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
#line 17751 "CParse/parser.c"
    break;

  case 551: /* enumlist: enumlist_item DOXYGENPOSTSTRING COMMA enumlist  */
#line 12090 "CParse/parser.y"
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
#line 17767 "CParse/parser.c"
    break;

  case 552: /* enumlist: enumlist_item COMMA DOXYGENPOSTSTRING enumlist  */
#line 12101 "CParse/parser.y"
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
#line 17783 "CParse/parser.c"
    break;

  case 553: /* enumlist: optional_ignored_defines  */
#line 12112 "CParse/parser.y"
                                           {
		  (yyval.node) = 0;
		}
#line 17791 "CParse/parser.c"
    break;

  case 554: /* enumlist_item: optional_ignored_defines edecl_with_dox optional_ignored_defines  */
#line 12117 "CParse/parser.y"
                                                                                   {
		  (yyval.node) = (yyvsp[-1].node);
		}
#line 17799 "CParse/parser.c"
    break;

  case 556: /* edecl_with_dox: DOXYGENSTRING edecl  */
#line 12123 "CParse/parser.y"
                                      {
		  (yyval.node) = (yyvsp[0].node);
		  set_comment((yyvsp[0].node), (yyvsp[-1].str));
		}
#line 17808 "CParse/parser.c"
    break;

  case 557: /* edecl: identifier  */
#line 12129 "CParse/parser.y"
                             {
		   SwigType *type = NewSwigType(T_INT);
		   (yyval.node) = new_node("enumitem");
		   Setattr((yyval.node),"name",(yyvsp[0].id));
		   Setattr((yyval.node),"type",type);
		   SetFlag((yyval.node),"feature:immutable");
		   Delete(type);
		 }
#line 17821 "CParse/parser.c"
    break;

  case 558: /* edecl: identifier EQUAL optional_enum_value_defines etype  */
#line 12137 "CParse/parser.y"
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
#line 17843 "CParse/parser.c"
    break;

  case 559: /* etype: expr  */
#line 12156 "CParse/parser.y"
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
#line 17863 "CParse/parser.c"
    break;

  case 561: /* expr: type  */
#line 12176 "CParse/parser.y"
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
#line 17899 "CParse/parser.c"
    break;

  case 564: /* exprmem: idcolon ARROW ID  */
#line 12215 "CParse/parser.y"
                                  {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s->%s", (yyvsp[-2].str), (yyvsp[0].id));
	       }
#line 17908 "CParse/parser.c"
    break;

  case 565: /* exprmem: exprmem ARROW ID  */
#line 12219 "CParse/parser.y"
                                      {
		 (yyval.dtype) = (yyvsp[-2].dtype);
		 Printf((yyval.dtype).val, "->%s", (yyvsp[0].id));
	       }
#line 17917 "CParse/parser.c"
    break;

  case 566: /* exprmem: idcolon PERIOD ID  */
#line 12223 "CParse/parser.y"
                                   {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s.%s", (yyvsp[-2].str), (yyvsp[0].id));
	       }
#line 17926 "CParse/parser.c"
    break;

  case 567: /* exprmem: exprmem PERIOD ID  */
#line 12227 "CParse/parser.y"
                                       {
		 (yyval.dtype) = (yyvsp[-2].dtype);
		 Printf((yyval.dtype).val, ".%s", (yyvsp[0].id));
	       }
#line 17935 "CParse/parser.c"
    break;

  case 568: /* exprmem: exprmem LPAREN  */
#line 12231 "CParse/parser.y"
                                    {
		 if (skip_balanced('(', ')') < 0) Exit(EXIT_FAILURE);
		 (yyval.dtype) = (yyvsp[-1].dtype);
		 append_expr_from_scanner((yyval.dtype).val);
	       }
#line 17945 "CParse/parser.c"
    break;

  case 569: /* exprmem: exprmem LBRACKET  */
#line 12236 "CParse/parser.y"
                                      {     /* swig4ada: an element of what a call gives ('string<S::get()[N]...>', of Boost's Hana), which
					       stands among the arguments of a template, where the grammar reads them. What is in the
					       brackets is not read, as of a string. */
		 if (skip_balanced('[', ']') < 0) Exit(EXIT_FAILURE);
		 (yyval.dtype) = (yyvsp[-1].dtype);
		 (yyval.dtype).type = T_UNKNOWN;
		 append_expr_from_scanner((yyval.dtype).val);
	       }
#line 17958 "CParse/parser.c"
    break;

  case 570: /* exprmem: user_literal PERIOD ID  */
#line 12244 "CParse/parser.y"
                                        {     /* swig4ada */
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).type = T_UNKNOWN;
		 (yyval.dtype).val = NewStringf("%s.%s", (yyvsp[-2].str), (yyvsp[0].id));
	       }
#line 17968 "CParse/parser.c"
    break;

  case 571: /* exprmem: LAMBDA  */
#line 12249 "CParse/parser.y"
                        {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).type = T_UNKNOWN;
		 (yyval.dtype).val = NewString((yyvsp[0].id));
		 swig4ada_part_the_brackets((yyval.dtype).val);
	       }
#line 17979 "CParse/parser.c"
    break;

  case 572: /* exprmem: NAMED_CAST less_valparms_greater opens_a_call  */
#line 12255 "CParse/parser.y"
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
#line 17998 "CParse/parser.c"
    break;

  case 573: /* exprmem: NAME_LPAREN idcolon RPAREN LPAREN  */
#line 12269 "CParse/parser.y"
                                                   {     /* swig4ada: '(L::max) ()' */
		 SwigType *qty = Swig_symbol_type_qualify((yyvsp[-2].str), 0);
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).type = T_UNKNOWN;
		 if (skip_balanced('(', ')') < 0) Exit(EXIT_FAILURE);
		 (yyval.dtype).val = NewStringf("(%s)", SwigType_namestr(qty));
		 append_expr_from_scanner((yyval.dtype).val);
		 Delete(qty);
	       }
#line 18012 "CParse/parser.c"
    break;

  case 574: /* exprmem: type opens_a_call  */
#line 12278 "CParse/parser.y"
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
#line 18042 "CParse/parser.c"
    break;

  case 575: /* exprmem: type LBRACE  */
#line 12303 "CParse/parser.y"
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
#line 18063 "CParse/parser.c"
    break;

  case 578: /* constraint_or: constraint_or LOR constraint_and  */
#line 12346 "CParse/parser.y"
                                                  {
                    (yyval.node) = Constraint_combine("or", (yyvsp[-2].node), (yyvsp[0].node));
                 }
#line 18071 "CParse/parser.c"
    break;

  case 580: /* constraint_and: constraint_and LAND constraint_primary  */
#line 12352 "CParse/parser.y"
                                                        {
                    (yyval.node) = Constraint_combine("and", (yyvsp[-2].node), (yyvsp[0].node));
                 }
#line 18079 "CParse/parser.c"
    break;

  case 581: /* constraint_primary: idcolon  */
#line 12357 "CParse/parser.y"
                             {
                    /* idcolon's value is a SwigType encoded concept-id (e.g. 'AllNumeric<(T,v.Rest)>'),
                       so it lives on a "type" attribute, not "name". */
                    (yyval.node) = Constraint_new_atom("concept-id");
                    Setattr((yyval.node), "type", (yyvsp[0].str));
                 }
#line 18090 "CParse/parser.c"
    break;

  case 582: /* @23: %empty  */
#line 12363 "CParse/parser.y"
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
#line 18110 "CParse/parser.c"
    break;

  case 583: /* constraint_primary: LPAREN @23  */
#line 12377 "CParse/parser.y"
                         {
                    (yyval.node) = (yyvsp[0].node);
                 }
#line 18118 "CParse/parser.c"
    break;

  case 584: /* constraint_primary: NUM_BOOL  */
#line 12380 "CParse/parser.y"
                          {     /* swig4ada: 'requires true', as upstream has it since its 4.6.0. */
                    (yyval.node) = Constraint_new_atom("expression");
                    Setattr((yyval.node), "value", (yyvsp[0].dtype).val);
                 }
#line 18127 "CParse/parser.c"
    break;

  case 585: /* constraint_primary: requires_expression  */
#line 12384 "CParse/parser.y"
                                     {
                    (yyval.node) = Constraint_new_atom("requires-expression");
                    appendChild((yyval.node), (yyvsp[0].node));
                 }
#line 18136 "CParse/parser.c"
    break;

  case 586: /* requires_expression: REQUIRES requirement_parameter_list_opt requirement_body  */
#line 12390 "CParse/parser.y"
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
#line 18156 "CParse/parser.c"
    break;

  case 587: /* requirement_parameter_list_opt: LPAREN parms RPAREN  */
#line 12407 "CParse/parser.y"
                                                     {
                    (yyval.pl) = (yyvsp[-1].pl);
                 }
#line 18164 "CParse/parser.c"
    break;

  case 588: /* requirement_parameter_list_opt: %empty  */
#line 12410 "CParse/parser.y"
                        {
                    (yyval.pl) = 0;
                 }
#line 18172 "CParse/parser.c"
    break;

  case 589: /* requirement_body: LBRACE  */
#line 12415 "CParse/parser.y"
                          {
                    if (skip_balanced('{', '}') < 0) Exit(EXIT_FAILURE);
                    (yyval.node) = parse_requirement_seq(scanner_ccode);
                 }
#line 18181 "CParse/parser.c"
    break;

  case 590: /* member_of_brackets: LPAREN expr RPAREN PERIOD ID  */
#line 12424 "CParse/parser.y"
                                                  {
		 (yyval.str) = NewStringf("(%s).%s", (yyvsp[-3].dtype).val, (yyvsp[0].id));
	       }
#line 18189 "CParse/parser.c"
    break;

  case 591: /* member_of_brackets: LPAREN expr RPAREN ARROW ID  */
#line 12427 "CParse/parser.y"
                                             {
		 (yyval.str) = NewStringf("(%s)->%s", (yyvsp[-3].dtype).val, (yyvsp[0].id));
	       }
#line 18197 "CParse/parser.c"
    break;

  case 592: /* member_of_brackets: member_of_brackets PERIOD ID  */
#line 12430 "CParse/parser.y"
                                                  {
		 (yyval.str) = (yyvsp[-2].str);
		 Printf((yyval.str), ".%s", (yyvsp[0].id));
	       }
#line 18206 "CParse/parser.c"
    break;

  case 593: /* member_of_brackets: member_of_brackets ARROW ID  */
#line 12434 "CParse/parser.y"
                                                 {
		 (yyval.str) = (yyvsp[-2].str);
		 Printf((yyval.str), "->%s", (yyvsp[0].id));
	       }
#line 18215 "CParse/parser.c"
    break;

  case 594: /* member_of_brackets: member_of_brackets LPAREN  */
#line 12438 "CParse/parser.y"
                                               {
		 if (skip_balanced('(', ')') < 0) Exit(EXIT_FAILURE);
		 (yyval.str) = (yyvsp[-1].str);
		 append_expr_from_scanner((yyval.str));
	       }
#line 18225 "CParse/parser.c"
    break;

  case 596: /* user_literal: string USER_LITERAL  */
#line 12447 "CParse/parser.y"
                                     {
		  (yyval.str) = NewStringf("\"%(escape)s\" %s", (yyvsp[-1].str), (yyvsp[0].str));
		  Delete((yyvsp[0].str));
	       }
#line 18234 "CParse/parser.c"
    break;

  case 597: /* user_literal: wstring USER_LITERAL  */
#line 12451 "CParse/parser.y"
                                      {
		  (yyval.str) = NewStringf("L\"%(escape)s\" %s", (yyvsp[-1].str), (yyvsp[0].str));
		  Delete((yyvsp[0].str));
	       }
#line 18243 "CParse/parser.c"
    break;

  case 600: /* exprsimple: string  */
#line 12459 "CParse/parser.y"
                        {
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).stringval = (yyvsp[0].str);
		  (yyval.dtype).val = NewStringf("\"%(escape)s\"", (yyvsp[0].str));
		  (yyval.dtype).type = T_STRING;
	       }
#line 18254 "CParse/parser.c"
    break;

  case 601: /* exprsimple: string LBRACKET  */
#line 12465 "CParse/parser.y"
                                 {     /* swig4ada: a character of a string ('enum { is_utf8 = "\u00A7"[1] == '\xA7' };'). What is in the brackets is not read. */
		  if (skip_balanced('[', ']') < 0) Exit(EXIT_FAILURE);
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = NewStringf("\"%(escape)s\"%s", (yyvsp[-1].str), scanner_ccode);
		  Clear(scanner_ccode);
		  (yyval.dtype).type = T_UNKNOWN;
	       }
#line 18266 "CParse/parser.c"
    break;

  case 602: /* exprsimple: wstring  */
#line 12472 "CParse/parser.y"
                         {
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).stringval = (yyvsp[0].str);
		  (yyval.dtype).val = NewStringf("L\"%(escape)s\"", (yyvsp[0].str));
		  (yyval.dtype).type = T_WSTRING;
	       }
#line 18277 "CParse/parser.c"
    break;

  case 603: /* exprsimple: CHARCONST  */
#line 12478 "CParse/parser.y"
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
#line 18295 "CParse/parser.c"
    break;

  case 604: /* exprsimple: WCHARCONST  */
#line 12491 "CParse/parser.y"
                            {
		  /* swig4ada: the literal is written with its own prefix ('u', 'U', 'u8'), where upstream writes each as
		   * 'L'...'': the Ada module tells a character of UTF-16 or of UTF-32 from a wide one by it. */
		  String *prefix = Getmeta((yyvsp[0].str), "prefix");
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).stringval = (yyvsp[0].str);
		  (yyval.dtype).val = NewStringf("%s'%(escape)s'", (prefix && Len(prefix)) ? Char(prefix) : "L", (yyvsp[0].str));
		  (yyval.dtype).type = T_WCHAR;
	       }
#line 18309 "CParse/parser.c"
    break;

  case 605: /* exprsimple: user_literal  */
#line 12501 "CParse/parser.y"
                              {     /* swig4ada: the call of a function, whose type and value are not known. */
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = (yyvsp[0].str);
		  (yyval.dtype).type = T_UNKNOWN;
	       }
#line 18319 "CParse/parser.c"
    break;

  case 606: /* exprsimple: SIZEOF LPAREN  */
#line 12512 "CParse/parser.y"
                               {
		  if (skip_balanced('(', ')') < 0) Exit(EXIT_FAILURE);
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = NewString("sizeof");
		  append_expr_from_scanner((yyval.dtype).val);
		  swig4ada_add_what_it_selects((yyval.dtype).val);     /* swig4ada: 'sizeof (table) [0]'. */
		  (yyval.dtype).type = T_ULONG;
               }
#line 18332 "CParse/parser.c"
    break;

  case 607: /* exprsimple: ALIGNOF LPAREN  */
#line 12521 "CParse/parser.y"
                                {
		  if (skip_balanced('(', ')') < 0) Exit(EXIT_FAILURE);
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = NewString("alignof");
		  append_expr_from_scanner((yyval.dtype).val);
		  (yyval.dtype).type = T_ULONG;
	       }
#line 18344 "CParse/parser.c"
    break;

  case 608: /* exprsimple: NOEXCEPT LPAREN  */
#line 12529 "CParse/parser.y"
                                 {
		  if (skip_balanced('(', ')') < 0) Exit(EXIT_FAILURE);
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = NewString("noexcept");
		  append_expr_from_scanner((yyval.dtype).val);
		  (yyval.dtype).type = T_BOOL;
	       }
#line 18356 "CParse/parser.c"
    break;

  case 609: /* exprsimple: SIZEOF ELLIPSIS LPAREN identifier RPAREN  */
#line 12536 "CParse/parser.y"
                                                          {
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = NewStringf("sizeof...(%s)", (yyvsp[-1].id));
		  (yyval.dtype).type = T_ULONG;
               }
#line 18366 "CParse/parser.c"
    break;

  case 610: /* exprsimple: SIZEOF exprsimple  */
#line 12546 "CParse/parser.y"
                                       {
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = NewStringf("sizeof(%s)", (yyvsp[0].dtype).val);
		  (yyval.dtype).type = T_ULONG;
	       }
#line 18376 "CParse/parser.c"
    break;

  case 613: /* valexpr: requires_expression  */
#line 12564 "CParse/parser.y"
                                     {
		    (yyval.dtype) = default_dtype;
		    (yyval.dtype).val = NewString("");
		    (yyval.dtype).type = T_BOOL;
		    Delete((yyvsp[0].node));
	       }
#line 18387 "CParse/parser.c"
    break;

  case 614: /* valexpr: INCREMENT expr  */
#line 12572 "CParse/parser.y"
                                             {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s%s", (yyvsp[-1].id), (yyvsp[0].dtype).val);
		 (yyval.dtype).type = T_UNKNOWN;
	       }
#line 18397 "CParse/parser.c"
    break;

  case 615: /* valexpr: expr INCREMENT  */
#line 12577 "CParse/parser.y"
                                    {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s%s", (yyvsp[-1].dtype).val, (yyvsp[0].id));
		 (yyval.dtype).type = T_UNKNOWN;
	       }
#line 18407 "CParse/parser.c"
    break;

  case 616: /* valexpr: LPAREN exprcomma RPAREN  */
#line 12584 "CParse/parser.y"
                                                    {
		 (yyval.dtype) = (yyvsp[-1].dtype);
		 (yyval.dtype).val = NewStringf("(%s)", (yyvsp[-1].dtype).val);
	       }
#line 18416 "CParse/parser.c"
    break;

  case 617: /* valexpr: member_of_brackets  */
#line 12590 "CParse/parser.y"
                                    {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).type = T_UNKNOWN;
		 (yyval.dtype).val = (yyvsp[0].str);
	       }
#line 18426 "CParse/parser.c"
    break;

  case 618: /* valexpr: LPAREN expr RPAREN VALUE_IN_BRACES  */
#line 12597 "CParse/parser.y"
                                                          {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).type = T_UNKNOWN;
		 (yyval.dtype).val = NewStringf("(%s) %s", (yyvsp[-2].dtype).val, (yyvsp[0].id));
	       }
#line 18436 "CParse/parser.c"
    break;

  case 619: /* valexpr: LPAREN expr RPAREN  */
#line 12604 "CParse/parser.y"
                                                {
	            (yyval.dtype) = default_dtype;
		    (yyval.dtype).val = NewStringf("(%s)",(yyvsp[-1].dtype).val);
		    (yyval.dtype).stringval = Copy((yyvsp[-1].dtype).stringval);
		    (yyval.dtype).numval = Copy((yyvsp[-1].dtype).numval);
		    (yyval.dtype).type = (yyvsp[-1].dtype).type;
		    (yyval.dtype).standard_type = (yyvsp[-1].dtype).standard_type;     /* swig4ada */
	       }
#line 18449 "CParse/parser.c"
    break;

  case 620: /* valexpr: LPAREN expr RPAREN expr  */
#line 12615 "CParse/parser.y"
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
#line 18493 "CParse/parser.c"
    break;

  case 621: /* valexpr: LPAREN expr pointer RPAREN expr  */
#line 12654 "CParse/parser.y"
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
#line 18508 "CParse/parser.c"
    break;

  case 622: /* valexpr: LPAREN expr AND RPAREN expr  */
#line 12664 "CParse/parser.y"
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
#line 18523 "CParse/parser.c"
    break;

  case 623: /* valexpr: LPAREN expr LAND RPAREN expr  */
#line 12674 "CParse/parser.y"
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
#line 18538 "CParse/parser.c"
    break;

  case 624: /* valexpr: LPAREN expr pointer AND RPAREN expr  */
#line 12684 "CParse/parser.y"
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
#line 18554 "CParse/parser.c"
    break;

  case 625: /* valexpr: LPAREN expr pointer LAND RPAREN expr  */
#line 12695 "CParse/parser.y"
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
#line 18570 "CParse/parser.c"
    break;

  case 626: /* valexpr: AND expr  */
#line 12706 "CParse/parser.y"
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
#line 18596 "CParse/parser.c"
    break;

  case 627: /* valexpr: STAR expr  */
#line 12727 "CParse/parser.y"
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
#line 18622 "CParse/parser.c"
    break;

  case 638: /* exprcomma: expr COMMA expr  */
#line 12763 "CParse/parser.y"
                                           {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s,%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = (yyvsp[0].dtype).type;
	       }
#line 18632 "CParse/parser.c"
    break;

  case 639: /* exprcomma: exprcomma COMMA expr  */
#line 12768 "CParse/parser.y"
                                                {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s,%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = (yyvsp[0].dtype).type;
	       }
#line 18642 "CParse/parser.c"
    break;

  case 640: /* exprcompound: expr ASSIGNMENT expr  */
#line 12775 "CParse/parser.y"
                                                {     /* swig4ada: likewise not worked out. */
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s%s%s", (yyvsp[-2].dtype).val, (yyvsp[-1].id), (yyvsp[0].dtype).val);
		 (yyval.dtype).type = T_UNKNOWN;
	       }
#line 18652 "CParse/parser.c"
    break;

  case 641: /* exprcompound: expr ARROWSTAR expr  */
#line 12780 "CParse/parser.y"
                                               {     /* swig4ada: upstream's scanner ends the run on a '->*'. */
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s->*%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = T_UNKNOWN;
	       }
#line 18662 "CParse/parser.c"
    break;

  case 642: /* exprcompound: expr PLUS expr  */
#line 12785 "CParse/parser.y"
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
#line 18678 "CParse/parser.c"
    break;

  case 643: /* exprcompound: expr MINUS expr  */
#line 12796 "CParse/parser.y"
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
#line 18694 "CParse/parser.c"
    break;

  case 644: /* exprcompound: expr STAR expr  */
#line 12807 "CParse/parser.y"
                                          {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s*%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
	       }
#line 18704 "CParse/parser.c"
    break;

  case 645: /* exprcompound: expr SLASH expr  */
#line 12812 "CParse/parser.y"
                                           {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s/%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
	       }
#line 18714 "CParse/parser.c"
    break;

  case 646: /* exprcompound: expr MODULO expr  */
#line 12817 "CParse/parser.y"
                                            {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s%%%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
	       }
#line 18724 "CParse/parser.c"
    break;

  case 647: /* exprcompound: expr AND expr  */
#line 12822 "CParse/parser.y"
                                         {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s&%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
	       }
#line 18734 "CParse/parser.c"
    break;

  case 648: /* exprcompound: expr OR expr  */
#line 12827 "CParse/parser.y"
                                        {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s|%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
	       }
#line 18744 "CParse/parser.c"
    break;

  case 649: /* exprcompound: expr XOR expr  */
#line 12832 "CParse/parser.y"
                                         {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s^%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
	       }
#line 18754 "CParse/parser.c"
    break;

  case 650: /* exprcompound: expr LSHIFT expr  */
#line 12837 "CParse/parser.y"
                                            {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s << %s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 18764 "CParse/parser.c"
    break;

  case 651: /* exprcompound: expr RSHIFT expr  */
#line 12842 "CParse/parser.y"
                                            {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s >> %s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 18774 "CParse/parser.c"
    break;

  case 652: /* exprcompound: expr LAND expr  */
#line 12847 "CParse/parser.y"
                                          {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s&&%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 18784 "CParse/parser.c"
    break;

  case 653: /* exprcompound: expr STAR_OPERATOR expr  */
#line 12852 "CParse/parser.y"
                                                   {     /* swig4ada: one which may not be taken for a pointer, and the next two. */
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s*%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
	       }
#line 18794 "CParse/parser.c"
    break;

  case 654: /* exprcompound: expr AND_OPERATOR expr  */
#line 12857 "CParse/parser.y"
                                                  {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s&%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
	       }
#line 18804 "CParse/parser.c"
    break;

  case 655: /* exprcompound: expr LAND_OPERATOR expr  */
#line 12862 "CParse/parser.y"
                                                   {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s&&%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 18814 "CParse/parser.c"
    break;

  case 656: /* exprcompound: expr LOR expr  */
#line 12867 "CParse/parser.y"
                                         {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s||%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 18824 "CParse/parser.c"
    break;

  case 657: /* exprcompound: expr EQUALTO expr  */
#line 12872 "CParse/parser.y"
                                             {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s==%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 18834 "CParse/parser.c"
    break;

  case 658: /* exprcompound: expr NOTEQUALTO expr  */
#line 12877 "CParse/parser.y"
                                                {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s!=%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 18844 "CParse/parser.c"
    break;

  case 659: /* exprcompound: LPAREN expr GREATERTHAN expr RPAREN  */
#line 12886 "CParse/parser.y"
                                                               {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("(%s > %s)", (yyvsp[-3].dtype).val, (yyvsp[-1].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 18854 "CParse/parser.c"
    break;

  case 660: /* exprcompound: LPAREN exprsimple LESSTHAN expr RPAREN  */
#line 12897 "CParse/parser.y"
                                                                  {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("(%s < %s)", (yyvsp[-3].dtype).val, (yyvsp[-1].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 18864 "CParse/parser.c"
    break;

  case 661: /* exprcompound: expr GREATERTHAN_OPERATOR expr  */
#line 12902 "CParse/parser.y"
                                                          {     /* swig4ada: and the next. */
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s > %s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 18874 "CParse/parser.c"
    break;

  case 662: /* exprcompound: expr LESSTHAN_OPERATOR expr  */
#line 12907 "CParse/parser.y"
                                                       {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s < %s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 18884 "CParse/parser.c"
    break;

  case 663: /* exprcompound: expr GREATERTHANOREQUALTO expr  */
#line 12912 "CParse/parser.y"
                                                          {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s >= %s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 18894 "CParse/parser.c"
    break;

  case 664: /* exprcompound: expr LESSTHANOREQUALTO expr  */
#line 12917 "CParse/parser.y"
                                                       {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s <= %s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 18904 "CParse/parser.c"
    break;

  case 665: /* exprcompound: LPAREN ELLIPSIS fold_operator expr RPAREN  */
#line 12935 "CParse/parser.y"
                                                                           {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("(...%s%s)", (yyvsp[-2].id), (yyvsp[-1].dtype).val);
		 (yyval.dtype).type = !strcmp((yyvsp[-2].id), "&&") || !strcmp((yyvsp[-2].id), "||") ? (cparse_cplusplus ? T_BOOL : T_INT) : promote_type((yyvsp[-1].dtype).type);
	       }
#line 18914 "CParse/parser.c"
    break;

  case 666: /* exprcompound: expr PLUS ELLIPSIS  */
#line 12940 "CParse/parser.y"
                                         {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s+...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 18924 "CParse/parser.c"
    break;

  case 667: /* exprcompound: expr MINUS ELLIPSIS  */
#line 12945 "CParse/parser.y"
                                          {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s-...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 18934 "CParse/parser.c"
    break;

  case 668: /* exprcompound: expr STAR ELLIPSIS  */
#line 12950 "CParse/parser.y"
                                         {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s*...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 18944 "CParse/parser.c"
    break;

  case 669: /* exprcompound: expr SLASH ELLIPSIS  */
#line 12955 "CParse/parser.y"
                                          {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s/...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 18954 "CParse/parser.c"
    break;

  case 670: /* exprcompound: expr MODULO ELLIPSIS  */
#line 12960 "CParse/parser.y"
                                           {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s%%...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 18964 "CParse/parser.c"
    break;

  case 671: /* exprcompound: expr AND ELLIPSIS  */
#line 12965 "CParse/parser.y"
                                        {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s&...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 18974 "CParse/parser.c"
    break;

  case 672: /* exprcompound: expr OR ELLIPSIS  */
#line 12970 "CParse/parser.y"
                                       {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s|...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 18984 "CParse/parser.c"
    break;

  case 673: /* exprcompound: expr XOR ELLIPSIS  */
#line 12975 "CParse/parser.y"
                                        {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s^...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 18994 "CParse/parser.c"
    break;

  case 674: /* exprcompound: expr LSHIFT ELLIPSIS  */
#line 12980 "CParse/parser.y"
                                           {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s << ...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 19004 "CParse/parser.c"
    break;

  case 675: /* exprcompound: expr RSHIFT ELLIPSIS  */
#line 12985 "CParse/parser.y"
                                           {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s >> ...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 19014 "CParse/parser.c"
    break;

  case 676: /* exprcompound: expr LAND ELLIPSIS  */
#line 12990 "CParse/parser.y"
                                         {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s&&...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 19024 "CParse/parser.c"
    break;

  case 677: /* exprcompound: expr LOR ELLIPSIS  */
#line 12995 "CParse/parser.y"
                                        {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s||...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 19034 "CParse/parser.c"
    break;

  case 678: /* exprcompound: expr EQUALTO ELLIPSIS  */
#line 13000 "CParse/parser.y"
                                            {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s==...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 19044 "CParse/parser.c"
    break;

  case 679: /* exprcompound: expr NOTEQUALTO ELLIPSIS  */
#line 13005 "CParse/parser.y"
                                               {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s!=...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 19054 "CParse/parser.c"
    break;

  case 680: /* exprcompound: LPAREN expr GREATERTHAN ELLIPSIS RPAREN  */
#line 13014 "CParse/parser.y"
                                                              {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("(%s > ...)", (yyvsp[-3].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 19064 "CParse/parser.c"
    break;

  case 681: /* exprcompound: LPAREN exprsimple LESSTHAN ELLIPSIS RPAREN  */
#line 13024 "CParse/parser.y"
                                                                 {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("(%s < %s)", (yyvsp[-3].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 19074 "CParse/parser.c"
    break;

  case 682: /* exprcompound: expr GREATERTHAN_OPERATOR ELLIPSIS  */
#line 13029 "CParse/parser.y"
                                                         {     /* swig4ada: and the next. */
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s > ...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 19084 "CParse/parser.c"
    break;

  case 683: /* exprcompound: expr LESSTHAN_OPERATOR ELLIPSIS  */
#line 13034 "CParse/parser.y"
                                                      {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s < ...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 19094 "CParse/parser.c"
    break;

  case 684: /* exprcompound: expr GREATERTHANOREQUALTO ELLIPSIS  */
#line 13039 "CParse/parser.y"
                                                         {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s >= ...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 19104 "CParse/parser.c"
    break;

  case 685: /* exprcompound: expr LESSTHANOREQUALTO ELLIPSIS  */
#line 13044 "CParse/parser.y"
                                                      {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s <= ...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 19114 "CParse/parser.c"
    break;

  case 686: /* exprcompound: expr LESSEQUALGREATER expr  */
#line 13050 "CParse/parser.y"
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
#line 19134 "CParse/parser.c"
    break;

  case 687: /* exprcompound: expr QUESTIONMARK expr COLON expr  */
#line 13065 "CParse/parser.y"
                                                                                           {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s?%s:%s", (yyvsp[-4].dtype).val, (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 /* This may not be exactly right, but is probably good enough
		  * for the purposes of parsing constant expressions. */
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type, (yyvsp[0].dtype).type);
	       }
#line 19146 "CParse/parser.c"
    break;

  case 688: /* exprcompound: MINUS expr  */
#line 13072 "CParse/parser.y"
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
#line 19177 "CParse/parser.c"
    break;

  case 689: /* exprcompound: PLUS expr  */
#line 13098 "CParse/parser.y"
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
#line 19193 "CParse/parser.c"
    break;

  case 690: /* exprcompound: NOT expr  */
#line 13109 "CParse/parser.y"
                              {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("~%s",(yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[0].dtype).type);
	       }
#line 19203 "CParse/parser.c"
    break;

  case 691: /* exprcompound: LNOT expr  */
#line 13114 "CParse/parser.y"
                               {
		 (yyval.dtype) = default_dtype;
                 (yyval.dtype).val = NewStringf("!%s", (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 19213 "CParse/parser.c"
    break;

  case 692: /* fold_operator: PLUS  */
#line 13121 "CParse/parser.y"
                     { (yyval.id) = "+"; }
#line 19219 "CParse/parser.c"
    break;

  case 693: /* fold_operator: MINUS  */
#line 13122 "CParse/parser.y"
                      { (yyval.id) = "-"; }
#line 19225 "CParse/parser.c"
    break;

  case 694: /* fold_operator: STAR  */
#line 13123 "CParse/parser.y"
                     { (yyval.id) = "*"; }
#line 19231 "CParse/parser.c"
    break;

  case 695: /* fold_operator: AND  */
#line 13124 "CParse/parser.y"
                    { (yyval.id) = "&"; }
#line 19237 "CParse/parser.c"
    break;

  case 696: /* fold_operator: OR  */
#line 13125 "CParse/parser.y"
                   { (yyval.id) = "|"; }
#line 19243 "CParse/parser.c"
    break;

  case 697: /* fold_operator: XOR  */
#line 13126 "CParse/parser.y"
                    { (yyval.id) = "^"; }
#line 19249 "CParse/parser.c"
    break;

  case 698: /* fold_operator: LAND  */
#line 13127 "CParse/parser.y"
                     { (yyval.id) = "&&"; }
#line 19255 "CParse/parser.c"
    break;

  case 699: /* fold_operator: LOR  */
#line 13128 "CParse/parser.y"
                    { (yyval.id) = "||"; }
#line 19261 "CParse/parser.c"
    break;

  case 700: /* fold_operator: LSHIFT  */
#line 13129 "CParse/parser.y"
                       { (yyval.id) = "<<"; }
#line 19267 "CParse/parser.c"
    break;

  case 701: /* fold_operator: RSHIFT  */
#line 13130 "CParse/parser.y"
                       { (yyval.id) = ">>"; }
#line 19273 "CParse/parser.c"
    break;

  case 702: /* variadic_opt: ELLIPSIS  */
#line 13133 "CParse/parser.y"
                         {
		(yyval.intvalue) = 1;
	      }
#line 19281 "CParse/parser.c"
    break;

  case 703: /* variadic_opt: %empty  */
#line 13136 "CParse/parser.y"
                       {
	        (yyval.intvalue) = 0;
	      }
#line 19289 "CParse/parser.c"
    break;

  case 705: /* $@24: %empty  */
#line 13144 "CParse/parser.y"
                        { inherit_list = 1; }
#line 19295 "CParse/parser.c"
    break;

  case 706: /* raw_inherit: COLON $@24 base_list  */
#line 13144 "CParse/parser.y"
                                                        { (yyval.bases) = (yyvsp[0].bases); inherit_list = 0; }
#line 19301 "CParse/parser.c"
    break;

  case 707: /* raw_inherit: %empty  */
#line 13145 "CParse/parser.y"
                         { (yyval.bases) = 0; }
#line 19307 "CParse/parser.c"
    break;

  case 708: /* base_list: base_specifier  */
#line 13148 "CParse/parser.y"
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
#line 19333 "CParse/parser.c"
    break;

  case 709: /* base_list: base_list COMMA base_specifier  */
#line 13170 "CParse/parser.y"
                                                    {
		   Hash *list = (yyvsp[-2].bases);
		   Node *base = (yyvsp[0].node);
		   Node *name = Getattr(base,"name");
		   Append(Getattr(list,Getattr(base,"access")),name);
		   if (Getattr(base,"virtual"))     /* swig4ada */
		     Append(Getattr(list,"virtual"),name);
                   (yyval.bases) = list;
               }
#line 19347 "CParse/parser.c"
    break;

  case 710: /* @25: %empty  */
#line 13181 "CParse/parser.y"
                                       {
		 (yyval.intvalue) = cparse_line;
	       }
#line 19355 "CParse/parser.c"
    break;

  case 711: /* base_specifier: opt_virtual @25 base_name variadic_opt  */
#line 13183 "CParse/parser.y"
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
#line 19381 "CParse/parser.c"
    break;

  case 712: /* @26: %empty  */
#line 13204 "CParse/parser.y"
                                                        {
		 (yyval.intvalue) = cparse_line;
	       }
#line 19389 "CParse/parser.c"
    break;

  case 713: /* base_specifier: opt_virtual access_specifier @26 opt_virtual base_name variadic_opt  */
#line 13206 "CParse/parser.y"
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
#line 19413 "CParse/parser.c"
    break;

  case 715: /* base_name: decltype  */
#line 13229 "CParse/parser.y"
                          {
		 (yyval.str) = (yyvsp[0].type);
	       }
#line 19421 "CParse/parser.c"
    break;

  case 716: /* access_specifier: PUBLIC  */
#line 13234 "CParse/parser.y"
                           { (yyval.id) = "public"; }
#line 19427 "CParse/parser.c"
    break;

  case 717: /* access_specifier: PRIVATE  */
#line 13235 "CParse/parser.y"
                         { (yyval.id) = "private"; }
#line 19433 "CParse/parser.c"
    break;

  case 718: /* access_specifier: PROTECTED  */
#line 13236 "CParse/parser.y"
                           { (yyval.id) = "protected"; }
#line 19439 "CParse/parser.c"
    break;

  case 719: /* templcpptype: CLASS variadic_opt  */
#line 13239 "CParse/parser.y"
                                    {
                   (yyval.type) = NewString("class");
		   if (!inherit_list) last_cpptype = (yyval.type);
		   if ((yyvsp[0].intvalue)) SwigType_add_variadic((yyval.type));
               }
#line 19449 "CParse/parser.c"
    break;

  case 720: /* templcpptype: TYPENAME variadic_opt  */
#line 13244 "CParse/parser.y"
                                       {
                   (yyval.type) = NewString("typename");
		   if (!inherit_list) last_cpptype = (yyval.type);
		   if ((yyvsp[0].intvalue)) SwigType_add_variadic((yyval.type));
               }
#line 19459 "CParse/parser.c"
    break;

  case 722: /* cpptype: STRUCT  */
#line 13252 "CParse/parser.y"
                        {
                   (yyval.type) = NewString("struct");
		   if (!inherit_list) last_cpptype = (yyval.type);
               }
#line 19468 "CParse/parser.c"
    break;

  case 723: /* cpptype: UNION  */
#line 13256 "CParse/parser.y"
                       {
                   (yyval.type) = NewString("union");
		   if (!inherit_list) last_cpptype = (yyval.type);
               }
#line 19477 "CParse/parser.c"
    break;

  case 724: /* classkey: CLASS  */
#line 13262 "CParse/parser.y"
                       {
		   if (!inherit_list) last_cpptype = NewString("class");
               }
#line 19485 "CParse/parser.c"
    break;

  case 725: /* classkey: STRUCT  */
#line 13265 "CParse/parser.y"
                        {
		   if (!inherit_list) last_cpptype = NewString("struct");
               }
#line 19493 "CParse/parser.c"
    break;

  case 726: /* classkey: UNION  */
#line 13268 "CParse/parser.y"
                       {
		   if (!inherit_list) last_cpptype = NewString("union");
               }
#line 19501 "CParse/parser.c"
    break;

  case 729: /* opt_virtual: VIRTUAL  */
#line 13277 "CParse/parser.y"
                         { virtual_base_seen = 1; this_base_virtual = 1; }
#line 19507 "CParse/parser.c"
    break;

  case 731: /* virt_specifier_seq: OVERRIDE  */
#line 13281 "CParse/parser.y"
                              {
                   (yyval.str) = 0;
		   swig4ada_override_read = 1;     /* swig4ada: 'swig4ada_number_member' gives it to the node. */
	       }
#line 19516 "CParse/parser.c"
    break;

  case 732: /* virt_specifier_seq: FINAL  */
#line 13285 "CParse/parser.y"
                       {
                   (yyval.str) = NewString("1");
	       }
#line 19524 "CParse/parser.c"
    break;

  case 733: /* virt_specifier_seq: FINAL OVERRIDE  */
#line 13288 "CParse/parser.y"
                                {
                   (yyval.str) = NewString("1");
		   swig4ada_override_read = 1;     /* swig4ada */
	       }
#line 19533 "CParse/parser.c"
    break;

  case 734: /* virt_specifier_seq: OVERRIDE FINAL  */
#line 13292 "CParse/parser.y"
                                {
                   (yyval.str) = NewString("1");
		   swig4ada_override_read = 1;     /* swig4ada */
	       }
#line 19542 "CParse/parser.c"
    break;

  case 736: /* virt_specifier_seq_opt: %empty  */
#line 13299 "CParse/parser.y"
                        {
                   (yyval.str) = 0;
               }
#line 19550 "CParse/parser.c"
    break;

  case 737: /* after_the_trailing_type: virt_specifier_seq_opt  */
#line 13307 "CParse/parser.y"
                                                 {
                   (yyval.node) = 0;
               }
#line 19558 "CParse/parser.c"
    break;

  case 738: /* after_the_trailing_type: REQUIRES constraint  */
#line 13310 "CParse/parser.y"
                                     {
                   (yyval.node) = (yyvsp[0].node);
               }
#line 19566 "CParse/parser.c"
    break;

  case 739: /* requires_clause_opt: REQUIRES constraint  */
#line 13322 "CParse/parser.y"
                                          {
                   (yyval.node) = (yyvsp[0].node);
               }
#line 19574 "CParse/parser.c"
    break;

  case 740: /* requires_clause_opt: %empty  */
#line 13325 "CParse/parser.y"
                        {
                   (yyval.node) = 0;
               }
#line 19582 "CParse/parser.c"
    break;

  case 741: /* class_virt_specifier_opt: FINAL  */
#line 13330 "CParse/parser.y"
                                 {
                   (yyval.str) = NewString("1");
               }
#line 19590 "CParse/parser.c"
    break;

  case 742: /* class_virt_specifier_opt: %empty  */
#line 13333 "CParse/parser.y"
                        {
                   (yyval.str) = 0;
               }
#line 19598 "CParse/parser.c"
    break;

  case 743: /* exception_specification: THROW LPAREN parms RPAREN  */
#line 13338 "CParse/parser.y"
                                                    {
		    (yyval.dtype) = default_dtype;
                    (yyval.dtype).throws = (yyvsp[-1].pl);
                    (yyval.dtype).throwf = NewString("1");
	       }
#line 19608 "CParse/parser.c"
    break;

  case 744: /* exception_specification: NOEXCEPT  */
#line 13343 "CParse/parser.y"
                          {
		    (yyval.dtype) = default_dtype;
                    (yyval.dtype).nexcept = NewString("true");
	       }
#line 19617 "CParse/parser.c"
    break;

  case 745: /* exception_specification: virt_specifier_seq  */
#line 13347 "CParse/parser.y"
                                    {
		    (yyval.dtype) = default_dtype;
                    (yyval.dtype).final = (yyvsp[0].str);
	       }
#line 19626 "CParse/parser.c"
    break;

  case 746: /* exception_specification: THROW LPAREN parms RPAREN virt_specifier_seq  */
#line 13351 "CParse/parser.y"
                                                              {
		    (yyval.dtype) = default_dtype;
                    (yyval.dtype).throws = (yyvsp[-2].pl);
                    (yyval.dtype).throwf = NewString("1");
                    (yyval.dtype).final = (yyvsp[0].str);
	       }
#line 19637 "CParse/parser.c"
    break;

  case 747: /* exception_specification: NOEXCEPT virt_specifier_seq  */
#line 13357 "CParse/parser.y"
                                             {
		    (yyval.dtype) = default_dtype;
                    (yyval.dtype).nexcept = NewString("true");
		    (yyval.dtype).final = (yyvsp[0].str);
	       }
#line 19647 "CParse/parser.c"
    break;

  case 748: /* exception_specification: NOEXCEPT LPAREN expr RPAREN  */
#line 13362 "CParse/parser.y"
                                             {
		    (yyval.dtype) = default_dtype;
                    (yyval.dtype).nexcept = (yyvsp[-1].dtype).val;
	       }
#line 19656 "CParse/parser.c"
    break;

  case 749: /* exception_specification: NOEXCEPT LPAREN expr RPAREN virt_specifier_seq  */
#line 13366 "CParse/parser.y"
                                                                {     /* swig4ada: 'const char *what () const noexcept (true) override;', of oneTBB. */
		    (yyval.dtype) = default_dtype;
                    (yyval.dtype).nexcept = (yyvsp[-2].dtype).val;
		    (yyval.dtype).final = (yyvsp[0].str);
	       }
#line 19666 "CParse/parser.c"
    break;

  case 750: /* qualifiers_exception_specification: cv_ref_qualifier  */
#line 13373 "CParse/parser.y"
                                                      {
		    (yyval.dtype) = default_dtype;
                    (yyval.dtype).qualifier = (yyvsp[0].dtype).qualifier;
                    (yyval.dtype).refqualifier = (yyvsp[0].dtype).refqualifier;
               }
#line 19676 "CParse/parser.c"
    break;

  case 751: /* qualifiers_exception_specification: exception_specification  */
#line 13378 "CParse/parser.y"
                                         {
		    (yyval.dtype) = (yyvsp[0].dtype);
               }
#line 19684 "CParse/parser.c"
    break;

  case 752: /* qualifiers_exception_specification: cv_ref_qualifier exception_specification  */
#line 13381 "CParse/parser.y"
                                                          {
		    (yyval.dtype) = (yyvsp[0].dtype);
                    (yyval.dtype).qualifier = (yyvsp[-1].dtype).qualifier;
                    (yyval.dtype).refqualifier = (yyvsp[-1].dtype).refqualifier;
               }
#line 19694 "CParse/parser.c"
    break;

  case 754: /* cpp_const: qualifiers_exception_specification REQUIRES constraint  */
#line 13389 "CParse/parser.y"
                                                                        {
                 (yyval.dtype) = (yyvsp[-2].dtype);
                 (yyval.dtype).constraint_node = (yyvsp[0].node);
               }
#line 19703 "CParse/parser.c"
    break;

  case 755: /* cpp_const: REQUIRES constraint  */
#line 13393 "CParse/parser.y"
                                     {
                 (yyval.dtype) = default_dtype;
                 (yyval.dtype).constraint_node = (yyvsp[0].node);
               }
#line 19712 "CParse/parser.c"
    break;

  case 756: /* cpp_const: %empty  */
#line 13397 "CParse/parser.y"
                        {
                 (yyval.dtype) = default_dtype;
               }
#line 19720 "CParse/parser.c"
    break;

  case 757: /* ctor_end: cpp_const ctor_initializer SEMI  */
#line 13402 "CParse/parser.y"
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
#line 19736 "CParse/parser.c"
    break;

  case 758: /* ctor_end: cpp_const ctor_initializer LBRACE  */
#line 13413 "CParse/parser.y"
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
#line 19752 "CParse/parser.c"
    break;

  case 759: /* ctor_end: LPAREN parms RPAREN SEMI  */
#line 13424 "CParse/parser.y"
                                          { 
                    Clear(scanner_ccode); 
		    (yyval.decl) = default_decl;
                    (yyval.decl).parms = (yyvsp[-2].pl); 
                    (yyval.decl).have_parms = 1; 
               }
#line 19763 "CParse/parser.c"
    break;

  case 760: /* ctor_end: LPAREN parms RPAREN LBRACE  */
#line 13430 "CParse/parser.y"
                                            {
                    if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
		    (yyval.decl) = default_decl;
                    (yyval.decl).parms = (yyvsp[-2].pl); 
                    (yyval.decl).have_parms = 1; 
               }
#line 19774 "CParse/parser.c"
    break;

  case 761: /* ctor_end: EQUAL definetype SEMI  */
#line 13436 "CParse/parser.y"
                                       { 
		    (yyval.decl) = default_decl;
                    (yyval.decl).defarg = (yyvsp[-1].dtype).val; 
		    (yyval.decl).stringdefarg = (yyvsp[-1].dtype).stringval;
		    (yyval.decl).numdefarg = (yyvsp[-1].dtype).numval;
               }
#line 19785 "CParse/parser.c"
    break;

  case 762: /* ctor_end: exception_specification EQUAL default_delete SEMI  */
#line 13442 "CParse/parser.y"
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
#line 19802 "CParse/parser.c"
    break;

  case 763: /* ctor_end: REQUIRES constraint EQUAL default_delete SEMI  */
#line 13456 "CParse/parser.y"
                                                               {
                    Clear(scanner_ccode);     /* Of the brackets of the clause. */
		    (yyval.decl) = default_decl;
                    (yyval.decl).defarg = (yyvsp[-1].dtype).val;
		    (yyval.decl).stringdefarg = (yyvsp[-1].dtype).stringval;
		    (yyval.decl).numdefarg = (yyvsp[-1].dtype).numval;
		    (yyval.decl).constraint_node = (yyvsp[-3].node);
               }
#line 19815 "CParse/parser.c"
    break;

  case 764: /* ctor_end: qualifiers_exception_specification REQUIRES constraint EQUAL default_delete SEMI  */
#line 13464 "CParse/parser.y"
                                                                                                  {
                    Clear(scanner_ccode);
		    (yyval.decl) = default_decl;
                    (yyval.decl).defarg = (yyvsp[-1].dtype).val;
		    (yyval.decl).stringdefarg = (yyvsp[-1].dtype).stringval;
		    (yyval.decl).numdefarg = (yyvsp[-1].dtype).numval;
                    (yyval.decl).throws = (yyvsp[-5].dtype).throws;
                    (yyval.decl).throwf = (yyvsp[-5].dtype).throwf;
                    (yyval.decl).nexcept = (yyvsp[-5].dtype).nexcept;
                    (yyval.decl).final = (yyvsp[-5].dtype).final;
		    (yyval.decl).constraint_node = (yyvsp[-3].node);
                    if ((yyvsp[-5].dtype).qualifier)
                      Swig_error(cparse_file, cparse_line, "Constructor cannot have a qualifier.\n");
               }
#line 19834 "CParse/parser.c"
    break;

  case 771: /* mem_initializer: idcolon LPAREN  */
#line 13490 "CParse/parser.y"
                                 {
		  if (skip_balanced('(',')') < 0) Exit(EXIT_FAILURE);
		  Clear(scanner_ccode);
		}
#line 19843 "CParse/parser.c"
    break;

  case 772: /* mem_initializer: idcolon LBRACE  */
#line 13502 "CParse/parser.y"
                                 {
		  if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
		  Clear(scanner_ccode);
		}
#line 19852 "CParse/parser.c"
    break;

  case 773: /* less_valparms_greater: LESSTHAN valparms GREATERTHAN  */
#line 13508 "CParse/parser.y"
                                                      {
                     String *s = NewStringEmpty();
                     SwigType_add_template(s,(yyvsp[-1].p));
		     (yyval.str) = s;
		     scanner_last_id(1);
                }
#line 19863 "CParse/parser.c"
    break;

  case 775: /* identifier: OVERRIDE  */
#line 13518 "CParse/parser.y"
                          { (yyval.id) = Swig_copy_string("override"); }
#line 19869 "CParse/parser.c"
    break;

  case 776: /* identifier: FINAL  */
#line 13519 "CParse/parser.y"
                       { (yyval.id) = Swig_copy_string("final"); }
#line 19875 "CParse/parser.c"
    break;

  case 778: /* idstring: default_delete  */
#line 13523 "CParse/parser.y"
                                { (yyval.id) = Char((yyvsp[0].dtype).val); }
#line 19881 "CParse/parser.c"
    break;

  case 779: /* idstring: string  */
#line 13524 "CParse/parser.y"
                        { (yyval.id) = Char((yyvsp[0].str)); }
#line 19887 "CParse/parser.c"
    break;

  case 781: /* idstringopt: %empty  */
#line 13528 "CParse/parser.y"
                        { (yyval.id) = 0; }
#line 19893 "CParse/parser.c"
    break;

  case 782: /* idcolon: idtemplate idcolontail  */
#line 13531 "CParse/parser.y"
                                        { 
		 (yyval.str) = NewStringf("%s%s", (yyvsp[-1].str), (yyvsp[0].str));
		 Delete((yyvsp[0].str));
		 swig4ada_work_out_arguments((yyval.str));     /* swig4ada: and in the next three. */
               }
#line 19903 "CParse/parser.c"
    break;

  case 783: /* idcolon: NONID DCOLON idtemplatetemplate idcolontail  */
#line 13536 "CParse/parser.y"
                                                             {
		 (yyval.str) = NewStringf("::%s%s",(yyvsp[-1].str),(yyvsp[0].str));
                 Delete((yyvsp[0].str));
		 swig4ada_work_out_arguments((yyval.str));
               }
#line 19913 "CParse/parser.c"
    break;

  case 784: /* idcolon: idtemplate  */
#line 13541 "CParse/parser.y"
                            {
		 (yyval.str) = NewString((yyvsp[0].str));
		 swig4ada_work_out_arguments((yyval.str));
   	       }
#line 19922 "CParse/parser.c"
    break;

  case 785: /* idcolon: NONID DCOLON idtemplatetemplate  */
#line 13545 "CParse/parser.y"
                                                 {
		 (yyval.str) = NewStringf("::%s",(yyvsp[0].str));
		 swig4ada_work_out_arguments((yyval.str));
               }
#line 19931 "CParse/parser.c"
    break;

  case 786: /* idcolon: OPERATOR  */
#line 13549 "CParse/parser.y"
                                    {
		 (yyval.str) = (yyvsp[0].str);
	       }
#line 19939 "CParse/parser.c"
    break;

  case 787: /* idcolon: OPERATOR less_valparms_greater  */
#line 13552 "CParse/parser.y"
                                                {
		 (yyval.str) = (yyvsp[-1].str);
		 Append((yyval.str), (yyvsp[0].str));
		 Delete((yyvsp[0].str));
	       }
#line 19949 "CParse/parser.c"
    break;

  case 788: /* idcolon: NONID DCOLON OPERATOR  */
#line 13557 "CParse/parser.y"
                                       {
		 (yyval.str) = (yyvsp[0].str);
		 Insert((yyval.str), 0, "::");
               }
#line 19958 "CParse/parser.c"
    break;

  case 789: /* idcolon: NONID DCOLON OPERATOR less_valparms_greater  */
#line 13561 "CParse/parser.y"
                                                             {     /* swig4ada: and in 'idcolontail'. */
		 (yyval.str) = (yyvsp[-1].str);
		 Insert((yyval.str), 0, "::");
		 Append((yyval.str), (yyvsp[0].str));
		 Delete((yyvsp[0].str));
               }
#line 19969 "CParse/parser.c"
    break;

  case 790: /* idcolontail: DCOLON idtemplatetemplate idcolontail  */
#line 13569 "CParse/parser.y"
                                                           {
                   (yyval.str) = NewStringf("::%s%s",(yyvsp[-1].str),(yyvsp[0].str));
		   Delete((yyvsp[0].str));
               }
#line 19978 "CParse/parser.c"
    break;

  case 791: /* idcolontail: DCOLON idtemplatetemplate  */
#line 13573 "CParse/parser.y"
                                           {
                   (yyval.str) = NewStringf("::%s",(yyvsp[0].str));
               }
#line 19986 "CParse/parser.c"
    break;

  case 792: /* idcolontail: DCOLON OPERATOR  */
#line 13576 "CParse/parser.y"
                                 {
		   (yyval.str) = (yyvsp[0].str);
		   Insert((yyval.str), 0, "::");
               }
#line 19995 "CParse/parser.c"
    break;

  case 793: /* idcolontail: DCOLON OPERATOR less_valparms_greater  */
#line 13580 "CParse/parser.y"
                                                       {     /* 'L::operator<< <int>' */
		   (yyval.str) = (yyvsp[-1].str);
		   Insert((yyval.str), 0, "::");
		   Append((yyval.str), (yyvsp[0].str));
		   Delete((yyvsp[0].str));
               }
#line 20006 "CParse/parser.c"
    break;

  case 794: /* idcolontail: DCNOT idtemplate  */
#line 13586 "CParse/parser.y"
                                  {
		 (yyval.str) = NewStringf("::~%s",(yyvsp[0].str));
               }
#line 20014 "CParse/parser.c"
    break;

  case 795: /* idtemplate: identifier  */
#line 13592 "CParse/parser.y"
                           {
		(yyval.str) = NewString((yyvsp[0].id));
	      }
#line 20022 "CParse/parser.c"
    break;

  case 796: /* idtemplate: identifier less_valparms_greater  */
#line 13595 "CParse/parser.y"
                                                 {
		(yyval.str) = NewString((yyvsp[-1].id));
		Append((yyval.str), (yyvsp[0].str));
		Delete((yyvsp[0].str));
	      }
#line 20032 "CParse/parser.c"
    break;

  case 798: /* idtemplatetemplate: TEMPLATE identifier  */
#line 13603 "CParse/parser.y"
                                    {
		/* swig4ada: a template which is an argument of another, 'apply<Q::template fn>'. */
		(yyval.str) = NewString((yyvsp[0].id));
	      }
#line 20041 "CParse/parser.c"
    break;

  case 799: /* idtemplatetemplate: TEMPLATE identifier less_valparms_greater  */
#line 13607 "CParse/parser.y"
                                                          {
		(yyval.str) = NewString((yyvsp[-1].id));
		Append((yyval.str), (yyvsp[0].str));
		Delete((yyvsp[0].str));
	      }
#line 20051 "CParse/parser.c"
    break;

  case 800: /* idcolonnt: identifier idcolontailnt  */
#line 13615 "CParse/parser.y"
                                         {
		 (yyval.str) = NewStringf("%s%s", (yyvsp[-1].id), (yyvsp[0].str));
		 Delete((yyvsp[0].str));
               }
#line 20060 "CParse/parser.c"
    break;

  case 801: /* idcolonnt: NONID DCOLON identifier idcolontailnt  */
#line 13619 "CParse/parser.y"
                                                       {
		 (yyval.str) = NewStringf("::%s%s",(yyvsp[-1].id),(yyvsp[0].str));
                 Delete((yyvsp[0].str));
               }
#line 20069 "CParse/parser.c"
    break;

  case 802: /* idcolonnt: identifier  */
#line 13623 "CParse/parser.y"
                            {
		 (yyval.str) = NewString((yyvsp[0].id));
   	       }
#line 20077 "CParse/parser.c"
    break;

  case 803: /* idcolonnt: NONID DCOLON identifier  */
#line 13626 "CParse/parser.y"
                                         {
		 (yyval.str) = NewStringf("::%s",(yyvsp[0].id));
               }
#line 20085 "CParse/parser.c"
    break;

  case 804: /* idcolonnt: OPERATOR  */
#line 13629 "CParse/parser.y"
                          {
		 (yyval.str) = (yyvsp[0].str);
	       }
#line 20093 "CParse/parser.c"
    break;

  case 805: /* idcolonnt: NONID DCOLON OPERATOR  */
#line 13632 "CParse/parser.y"
                                       {
		 (yyval.str) = (yyvsp[0].str);
		 Insert((yyval.str), 0, "::");
               }
#line 20102 "CParse/parser.c"
    break;

  case 806: /* idcolontailnt: DCOLON identifier idcolontailnt  */
#line 13638 "CParse/parser.y"
                                                      {
                   (yyval.str) = NewStringf("::%s%s",(yyvsp[-1].id),(yyvsp[0].str));
		   Delete((yyvsp[0].str));
               }
#line 20111 "CParse/parser.c"
    break;

  case 807: /* idcolontailnt: DCOLON identifier  */
#line 13642 "CParse/parser.y"
                                   {
                   (yyval.str) = NewStringf("::%s",(yyvsp[0].id));
               }
#line 20119 "CParse/parser.c"
    break;

  case 808: /* idcolontailnt: DCOLON OPERATOR  */
#line 13645 "CParse/parser.y"
                                 {
		   (yyval.str) = (yyvsp[0].str);
		   Insert((yyval.str), 0, "::");
               }
#line 20128 "CParse/parser.c"
    break;

  case 809: /* idcolontailnt: DCNOT identifier  */
#line 13649 "CParse/parser.y"
                                  {
		 (yyval.str) = NewStringf("::~%s",(yyvsp[0].id));
               }
#line 20136 "CParse/parser.c"
    break;

  case 810: /* string: string STRING  */
#line 13655 "CParse/parser.y"
                                   { 
		   (yyval.str) = (yyvsp[-1].str);
		   /* swig4ada: the whole is of the prefix which a part of it has ('"a" u"b"'). */
		   if (!Getmeta((yyval.str), "prefix") && Getmeta((yyvsp[0].str), "prefix")) Setmeta((yyval.str), "prefix", Getmeta((yyvsp[0].str), "prefix"));
		   Append((yyval.str), (yyvsp[0].str));
		   Delete((yyvsp[0].str));
	       }
#line 20148 "CParse/parser.c"
    break;

  case 812: /* wstring: wstring WSTRING  */
#line 13664 "CParse/parser.y"
                                     {
		   // Concatenated wide strings: L"str1" L"str2"
		   (yyval.str) = (yyvsp[-1].str);
		   Append((yyval.str), (yyvsp[0].str));
		   Delete((yyvsp[0].str));
	       }
#line 20159 "CParse/parser.c"
    break;

  case 813: /* wstring: wstring STRING  */
#line 13670 "CParse/parser.y"
                                    {
		   // Concatenated wide string and normal string literal: L"str1" "str2" (C++11).
		   (yyval.str) = (yyvsp[-1].str);
		   Append((yyval.str), (yyvsp[0].str));
		   Delete((yyvsp[0].str));
	       }
#line 20170 "CParse/parser.c"
    break;

  case 814: /* wstring: string WSTRING  */
#line 13676 "CParse/parser.y"
                                    {
		   // Concatenated normal string and wide string literal: "str1" L"str2" (C++11).
		   (yyval.str) = (yyvsp[-1].str);
		   Append((yyval.str), (yyvsp[0].str));
		   Delete((yyvsp[0].str));
	       }
#line 20181 "CParse/parser.c"
    break;

  case 817: /* stringbrace: LBRACE  */
#line 13686 "CParse/parser.y"
                        {
		  if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
		  (yyval.str) = NewString(scanner_ccode);
               }
#line 20190 "CParse/parser.c"
    break;

  case 819: /* options: LPAREN kwargs RPAREN  */
#line 13693 "CParse/parser.y"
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
#line 20208 "CParse/parser.c"
    break;

  case 820: /* options: %empty  */
#line 13706 "CParse/parser.y"
                        { (yyval.node) = 0; }
#line 20214 "CParse/parser.c"
    break;

  case 821: /* kwargs: kwargs_builder  */
#line 13710 "CParse/parser.y"
                                {
		 (yyval.node) = (yyvsp[0].nodebuilder).node;
	       }
#line 20222 "CParse/parser.c"
    break;

  case 822: /* kwargs_builder: idstring EQUAL stringnum  */
#line 13715 "CParse/parser.y"
                                          {
		 Node *n = NewHash();
		 Setattr(n, "name", (yyvsp[-2].id));
		 Setattr(n, "value", (yyvsp[0].str));
		 Delete((yyvsp[0].str));
		 (yyval.nodebuilder).node = (yyval.nodebuilder).last = n;
	       }
#line 20234 "CParse/parser.c"
    break;

  case 823: /* kwargs_builder: kwargs_builder COMMA idstring EQUAL stringnum  */
#line 13722 "CParse/parser.y"
                                                                   {
		 (yyval.nodebuilder) = (yyvsp[-4].nodebuilder);
		 Node *n = NewHash();
		 Setattr(n, "name", (yyvsp[-2].id));
		 Setattr(n, "value", (yyvsp[0].str));
		 Delete((yyvsp[0].str));
		 set_nextSibling((yyval.nodebuilder).last, n);
		 (yyval.nodebuilder).last = n;
	       }
#line 20248 "CParse/parser.c"
    break;

  case 824: /* kwargs_builder: idstring  */
#line 13731 "CParse/parser.y"
                          {
		 Node *n = NewHash();
		 Setattr(n, "name", (yyvsp[0].id));
		 (yyval.nodebuilder).node = (yyval.nodebuilder).last = n;
	       }
#line 20258 "CParse/parser.c"
    break;

  case 825: /* kwargs_builder: kwargs_builder COMMA idstring  */
#line 13736 "CParse/parser.y"
                                                   {
		 (yyval.nodebuilder) = (yyvsp[-2].nodebuilder);
		 Node *n = NewHash();
		 Setattr(n, "name", (yyvsp[0].id));
		 set_nextSibling((yyval.nodebuilder).last, n);
		 (yyval.nodebuilder).last = n;
	       }
#line 20270 "CParse/parser.c"
    break;

  case 826: /* kwargs_builder: idstring EQUAL stringtype  */
#line 13743 "CParse/parser.y"
                                           {
		 Node *n = (yyvsp[0].node);
		 Setattr(n, "name", (yyvsp[-2].id));
		 (yyval.nodebuilder).node = (yyval.nodebuilder).last = n;
	       }
#line 20280 "CParse/parser.c"
    break;

  case 827: /* kwargs_builder: kwargs_builder COMMA idstring EQUAL stringtype  */
#line 13748 "CParse/parser.y"
                                                                    {
		 (yyval.nodebuilder) = (yyvsp[-4].nodebuilder);
		 Node *n = (yyvsp[0].node);
		 Setattr(n, "name", (yyvsp[-2].id));
		 set_nextSibling((yyval.nodebuilder).last, n);
		 (yyval.nodebuilder).last = n;
	       }
#line 20292 "CParse/parser.c"
    break;

  case 829: /* stringnum: exprnum  */
#line 13758 "CParse/parser.y"
                         {
		 (yyval.str) = (yyvsp[0].dtype).val;
               }
#line 20300 "CParse/parser.c"
    break;


#line 20304 "CParse/parser.c"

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

#line 13763 "CParse/parser.y"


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

/* swig4ada: whether the parser takes these tokens one after another, where it stands: whether each is shifted, after
   the reductions which the parser makes ahead of it, with no syntax error. It is asked by the scanner while the
   parser reads a token ('yylex' of 'cscanner.c'), of the comments which stand ahead of the token that follows and
   of that token, as the grammar takes a comment in some places alone.

   It does what 'yyparse' does with a token, by the tables of the parser, on the states which that had when it asked
   for the token. None of those is changed: the states which the tokens would put on them are kept here, and those of
   the parser are counted off from their end. Where it cannot follow the parser (more states than it keeps), it says
   that the tokens are taken, and the parser says what it has to. */
int cparse_takes_tokens(const int *tokens, int count) {
  const yy_state_t *first = (const yy_state_t *) swig4ada_states_first;
  const yy_state_t *last = (const yy_state_t *) swig4ada_states_last;     /* The last of the parser's own which is still there. */
  yy_state_t made[512];     /* Those which are put on them. */
  int made_count = 0;
  int at = 0;
  int steps = 0;

  if (!first)
    return 1;

  while (at < count) {
    int state = made_count ? made[made_count - 1] : *last;
    int symbol = tokens[at] <= 0 ? YYSYMBOL_YYEOF : YYTRANSLATE(tokens[at]);
    int n = yypact[state];
    int rule = -1;     /* The rule by which it reduces, once that is known. */

    if (++steps > 100000 || made_count == 512)
      return 1;

    if (!yypact_value_is_default(n)) {
      n += symbol;
      if (0 <= n && n <= YYLAST && yycheck[n] == symbol) {
	n = yytable[n];
	if (n > 0) {     /* It is shifted. */
	  made[made_count++] = (yy_state_t) n;
	  at++;
	  continue;
	}
	if (yytable_value_is_error(n))
	  return 0;
	rule = -n;
      }
    }
    if (rule < 0)
      rule = yydefact[state];
    if (rule == 0)
      return 0;     /* A syntax error. */

    {
      int length = yyr2[rule];
      int left = yyr1[rule] - YYNTOKENS;
      int below;
      int go;
      while (length > 0 && made_count > 0) {
	made_count--;
	length--;
      }
      if (length > last - first)
	return 1;
      last -= length;
      below = made_count ? made[made_count - 1] : *last;
      go = yypgoto[left] + below;
      made[made_count++] = (yy_state_t) (0 <= go && go <= YYLAST && yycheck[go] == below ? yytable[go] : yydefgoto[left]);
    }
  }
  return 1;
}
