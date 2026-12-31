/* -----------------------------------------------------------------------------
 * This file is part of SWIG, which is licensed as a whole under version 3 
 * (or any later version) of the GNU General Public License. Some additional
 * terms also apply to certain portions of SWIG. The full details of the SWIG
 * license and copyrights can be found in the LICENSE and COPYRIGHT files
 * included with the SWIG source code as distributed by the SWIG developers
 * and at https://www.swig.org/legal.html.
 *
 * parser.y
 *
 * Bison parser for SWIG.   The grammar is a somewhat broken subset of C/C++.
 * This file is a bit of a mess and probably needs to be rewritten at
 * some point.  Beware.
 * ----------------------------------------------------------------------------- */

%require "3.5"

/* There are a small number of known shift-reduce conflicts in this file, fail
   compilation if any more are introduced.

   Please don't increase the number of the conflicts if at all possible. And if
   you really have no choice but to do it, make sure you clearly document each
   new conflict in this file.

   swig4ada: the thirteenth is 'exprmem LBRACKET', an element of what a call gives, against what follows an expression; it is a
   shift, as that of 'string LBRACKET' is.
 */
%expect 13

/* Make the internal token numbers the same as the external token numbers
 * which saves Bison generating a lookup table to map between them, giving
 * a smaller and faster generated parser.
 */
%define api.token.raw

%{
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

%}

%union {
  const char  *id;
  List  *bases;
  struct Define {
    // The value of the expression as C/C++ code.
    String *val;
    // If type is a string or char type, this is the actual value of that
    // string or char type as a String (in cases where SWIG can determine
    // it - currently that means for literals).  This is useful in cases where
    // we want to emit a string or character literal in the target language -
    // we could just try emitting the C/C++ code for the literal, but that
    // won't always be correct in most target languages.
    //
    // SWIG's scanner reads the string or character literal in the source code
    // and interprets quoting and escape sequences.  Concatenation of adjacent
    // string literals is currently handled here in the parser (though
    // technically it should happen before parsing).
    //
    // stringval holds the actual value of the string (from the scanner,
    // taking into account concatenation of adjacent string literals).
    // Then val is created by escaping stringval using SWIG's %(escape)s
    // Printf specification, and adding the appropriate quotes (and
    // an L-prefix for wide literals).  So val is also a C/C++ source
    // representation of the string, but may not be the same representation
    // as in the source code (it should be equivalent though).
    //
    // Some examples:
    //
    // C/C++ source  stringval   val       Notes
    // ------------- ----------- --------- -------
    // "bar"         bar         "bar"
    // "b\x61r"      bar         "bar"
    // "b\141r"      bar         "bar"
    // "b" "ar"      bar         "bar"
    // u8"bar"       bar         "bar"     C++11
    // R"bar"        bar         "bar"     C++11
    // "\228\22"     "8"         "\"8\""
    // "\\\"\'"      \"'         "\\\"\'"
    // R"(\"')"      \"'         "\\\"\'"  C++11
    // L"bar"        bar         L"bar"
    // L"b" L"ar"    bar         L"bar"
    // L"b" "ar"     bar         L"bar"    C++11
    // "b" L"ar"     bar         L"bar"    C++11
    // 'x'           x           'x'
    // '\"'          "           '\"'
    // '\42'         "           '\"'
    // '\042'        "           '\"'
    // '\x22'        "           '\"'
    //
    // Zero bytes are allowed in stringval (DOH's String can hold a string
    // with embedded zero bytes), but handling may currently be buggy in
    // places.
    String *stringval;
    // If type is an integer or boolean type, this is the actual value of that
    // type as a base 10 integer in a String (in cases where SWIG can determine
    // this value - currently that means for literals).  This is useful in
    // cases where we want to emit an integer or boolean literal in the target
    // language - we could just try emitting the C/C++ code for the literal,
    // but that won't always be correct in most target languages.
    //
    // SWIG doesn't attempt to evaluate constant expressions, except that it
    // can handle unary - (because a negative integer literal is actually
    // syntactically unary minus applied to a positive integer literal),
    // unary + (for consistency with unary -) and parentheses (because
    // literals in #define are often in parentheses).  These operators are
    // handled in the parser so whitespace is also handled within such
    // expressions.
    //
    // Some examples:
    //
    // C/C++ source  numval      val       Notes
    // ------------- ----------- --------- -------
    // 123           123         123
    // 0x7b          123         0x7b
    // 0x7B          123         0x7B
    // 0173          123         0173
    // 0b1111011     123         0b1111011 C++14
    // -10           -10         -10	   numval not set for unsigned type
    // -0x00a        -10         -0x00a    numval not set for unsigned type
    // -012          -10         -012      numval not set for unsigned type
    // -0b1010       -10         -0b1010   C++14; numval not set for unsigned
    // (42)          42          (42)
    // +42           42          +42
    // +(42)         42          +(42)
    // -(42)         -42         -(42)     numval not set for unsigned type
    // (-(42))       -42         (-(42))   numval not set for unsigned type
    // false         0           false
    // (false)       0           (false)
    // true          1           true
    // (true)        1           (true)
    String *numval;
    int     type;
    /* The type code for the argument when the top level operator is unary.
     * This is useful because our grammar parses cases such as (7)*6 as a
     * cast applied to an unary operator.
     */
    int	    unary_arg_type;
    /* swig4ada: the type code of an expression which is the name of a standard type ('unsigned', 'short'), or of one
     * in brackets, which is then a cast where an operator with a unary form follows it ('(unsigned) -1' is parsed as
     * '(unsigned)' less 1); 0 for any other.
     */
    int     standard_type;
    String *qualifier;
    String *refqualifier;
    String *bitfield;
    Parm   *throws;
    String *throwf;
    String *nexcept;
    String *final;
    /* C++20 trailing requires-clause attached to this declaration's qualifiers, as a structured constraint subtree. */
    Node *constraint_node;
  } dtype;
  struct {
    String *filename;
    int   line;
  } loc;
  struct Decl {
    char      *id;
    SwigType  *type;
    String    *defarg;
    String    *stringdefarg;
    String    *numdefarg;
    ParmList  *parms;
    short      have_parms;
    ParmList  *throws;
    String    *throwf;
    String    *nexcept;
    String    *final;
    /* C++20 trailing requires-clause on a constructor. */
    Node      *constraint_node;
  } decl;
  Parm         *tparms;
  struct {
    String     *method;
    Hash       *kwargs;
  } tmap;
  struct {
    String     *type;
    String     *us;
  } ptype;
  SwigType     *type;
  String       *str;
  Parm         *p;
  ParmList     *pl;
  int           intvalue;
  enum { INCLUDE_INCLUDE, INCLUDE_IMPORT } includetype;
  Node         *node;
  struct {
    Parm       *parms;
    Parm       *last;
  } pbuilder;
  struct {
    Node       *node;
    Node       *last;
  } nodebuilder;
};

/* Define special token END for end of input. */
%token END 0

%token <id> ID
%token <str> HBLOCK
%token <id> POUND 
%token <str> STRING WSTRING
%token INCLUDE IMPORT INSERT
%token <str> CHARCONST WCHARCONST
%token <str> USER_LITERAL     /* swig4ada: a literal with a suffix which a program defines. */
%token TYPE_NAMED     /* swig4ada: see 'swig4ada_is_the_name_of_a_type'. */
%token END_OF_BRACES BRACES_AND_MORE     /* swig4ada: see 'cparse_end_of_braces'. */
%token <dtype> NUM_INT NUM_DOUBLE NUM_FLOAT NUM_LONGDOUBLE NUM_UNSIGNED NUM_LONG NUM_ULONG NUM_LONGLONG NUM_ULONGLONG NUM_BOOL
%token TYPEDEF
%token <type> TYPE_INT TYPE_UNSIGNED TYPE_SHORT TYPE_LONG TYPE_FLOAT TYPE_DOUBLE TYPE_CHAR TYPE_WCHAR TYPE_VOID TYPE_SIGNED TYPE_BOOL TYPE_COMPLEX TYPE_NON_ISO_INT8 TYPE_NON_ISO_INT16 TYPE_NON_ISO_INT32 TYPE_NON_ISO_INT64
%token LPAREN RPAREN COMMA SEMI EXTERN LBRACE RBRACE PERIOD ELLIPSIS
%token CONST_QUAL VOLATILE REGISTER STRUCT UNION EQUAL SIZEOF ALIGNOF MODULE LBRACKET RBRACKET
%token BEGINFILE ENDOFFILE
%token CONSTANT
%token RENAME NAMEWARN EXTEND PRAGMA FEATURE VARARGS
%token ENUM
%token CLASS TYPENAME PRIVATE PUBLIC PROTECTED COLON STATIC VIRTUAL FRIEND THROW CATCH EXPLICIT
%token STATIC_ASSERT CONSTEXPR CONSTEVAL THREAD_LOCAL DECLTYPE AUTO NOEXCEPT /* C++11 keywords */
%token OVERRIDE FINAL /* C++11 identifiers with special meaning */
%token CONCEPT REQUIRES /* C++20 keywords */
%token USING
%token NAMESPACE
%token NATIVE INLINE
%token TYPEMAP ECHO APPLY CLEAR SWIGTEMPLATE FRAGMENT
%token WARN 
%token LESSTHAN GREATERTHAN DELETE_KW DEFAULT
/* swig4ada: those which are operators, as the scanner tells, where the grammar would have a bracket or a declarator. */
%token LESSTHAN_OPERATOR GREATERTHAN_OPERATOR LAND_OPERATOR AND_OPERATOR STAR_OPERATOR
%token <id> LAMBDA         /* swig4ada: the whole text of one. */
/* swig4ada: the '(' of a call or a cast, where the type of a function could stand; that of the value of a variable; and that of the name
   of a function which is called. And the '=' after which a type stands. */
%token CALL_LPAREN VALUE_LPAREN NAME_LPAREN TYPE_EQUAL
%token TEMPLATE_INSTANCE   /* swig4ada: the whole of an explicit instantiation, less its ';'. */
%token <id> INCREMENT ASSIGNMENT     /* swig4ada: '++' and '--'; '+=' and its like, and a '=' which is an operator. */
%token <id> NAMED_CAST     /* swig4ada: 'static_cast' and its like. */
%token <id> VALUE_IN_BRACES     /* swig4ada: the braces of '(T) {1, 2}', with their text. */
%token LESSTHANOREQUALTO GREATERTHANOREQUALTO EQUALTO NOTEQUALTO LESSEQUALGREATER
%token ARROW ARROWSTAR     /* swig4ada: the second. */
%token QUESTIONMARK
%token TYPES PARMS
%token NONID DSTAR DCNOT
%token TEMPLATE
%token <str> OPERATOR
%token <str> CONVERSIONOPERATOR
%token PARSETYPE PARSEPARM PARSEPARMS

%token <str> DOXYGENSTRING
%token <str> DOXYGENPOSTSTRING

%right ASSIGNMENT
%left  QUESTIONMARK
%left  LOR
%left  LAND LAND_OPERATOR
%left  OR
%left  XOR
%left  AND AND_OPERATOR
%left  EQUALTO NOTEQUALTO
/* We don't currently allow < and > in any context where the associativity or
 * precedence matters and Bison warns about that.
 */
%left  /* GREATERTHAN LESSTHAN */ GREATERTHANOREQUALTO LESSTHANOREQUALTO GREATERTHAN_OPERATOR LESSTHAN_OPERATOR
%left  LESSEQUALGREATER
%left  LSHIFT RSHIFT
%left  PLUS MINUS
%left  STAR SLASH MODULO STAR_OPERATOR
%left  ARROWSTAR
%precedence UMINUS NOT LNOT CAST
%left  INCREMENT
%token DCOLON

%type <node>     program interface declaration swig_directive ;

/* SWIG directives */
%type <node>     extend_directive apply_directive clear_directive constant_directive ;
%type <node>     echo_directive fragment_directive include_directive inline_directive ;
%type <node>     insert_directive module_directive native_directive ;
%type <node>     pragma_directive rename_directive feature_directive varargs_directive typemap_directive ;
%type <node>     types_directive template_directive warn_directive ;

/* C declarations */
%type <node>     c_declaration c_decl c_decl_tail c_decl_after_braces c_enum_decl c_enum_forward_decl c_constructor_decl deduction_guide;
%type <type>     c_enum_inherit;
%type <node>     enumlist enumlist_item edecl_with_dox edecl;
%type <id>       c_enum_key fold_operator;

/* C++ declarations */
%type <node>     cpp_declaration cpp_class_decl cpp_forward_class_decl cpp_template_decl;
%type <node>     cpp_members cpp_member cpp_member_no_dox;
%type <node>     anonymous_bitfield;
%type <nodebuilder> cpp_members_builder using_declarators;
%type <node>     cpp_constructor_decl cpp_destructor_decl cpp_protection_decl cpp_conversion_operator cpp_static_assert cpp_concept_decl;
%type <node>     cpp_swig_directive cpp_template_possible cpp_opt_declarators ;
%type <node>     cpp_using_decl using_declarator cpp_namespace_decl cpp_catch_decl cpp_lambda_decl;
%type <node>     kwargs options;
%type <nodebuilder> kwargs_builder;

/* Misc */
%type <id>       identifier;
%type <dtype>    initializer cpp_const exception_specification cv_ref_qualifier qualifiers_of_a_type qualifiers_exception_specification;
%type <str>      storage_class storage_after_definition;
%type <intvalue> storage_class_raw storage_class_list;
%type <pl>       parms rawparms varargs_parms ;
%type <p>        parm_no_dox parm valparm valparms;
%type <pbuilder> valparms_builder;
%type <p>        typemap_parm tm_list;
%type <pbuilder> tm_list_builder;
%type <p>        templateparameter ;
%type <type>     templcpptype cpptype;
%type            classkey classkeyopt;
%type <id>       access_specifier;
%type <node>     base_specifier;
%type <intvalue> variadic_opt noexcept_of_a_type;
%type <type>     type rawtype type_right anon_bitfield_type decltype decltype_alone decltypeexpr cpp_trailing_rettype cpp_trailing_declarator;
%type <bases>    base_list inherit raw_inherit;
%type <dtype>    definetype def_args etype default_delete deleted_definition explicit_default;
%type <dtype>    value_in_brackets expr exprnum exprsimple exprcompound exprcomma valexpr exprmem;
%type <id>       ename ;
%type <str>      less_valparms_greater;
%type <str>      type_qualifier auto_type auto_parameter_type;
%type <str>      array_length;
%type <str>      ref_qualifier;
%type <node>     requires_clause_opt after_the_trailing_type;
%type <node>     constraint constraint_or constraint_and constraint_primary;
%type <node>     requires_expression requirement_body;
%type <pl>       requirement_parameter_list_opt;
%type <id>       type_qualifier_raw;
%type <id>       idstring idstringopt;
%type <id>       pragma_lang;
%type <str>      pragma_arg;
%type <includetype> includetype;
%type <type>     pointer further_member_pointer member_pointer_tail primitive_type;
%type <decl>     declarator direct_declarator notso_direct_declarator parameter_declarator qualified_parameters plain_declarator;
%type <decl>     abstract_declarator unnamed_declarator direct_abstract_declarator ctor_end;
%type <decl>     aliased_type;
%type <tmap>     typemap_type;
%type <str>      base_name idcolon idcolontail idcolonnt idcolontailnt idtemplate idtemplatetemplate stringbrace stringbracesemi;
%type <str>      using_conversion using_scope;
%type <str>      string stringnum wstring user_literal member_of_brackets;
%type <tparms>   template_parms;
%type <pbuilder> template_parms_builder;
%type <dtype>    cpp_vend;
%type <intvalue> rename_namewarn;
%type <ptype>    type_specifier primitive_type_list ;
%type <node>     fname stringtype;
%type <node>     featattr;
%type            lambda_introducer lambda_body lambda_template lambda_tail;
%type <str>      virt_specifier_seq virt_specifier_seq_opt;
%type <str>      class_virt_specifier_opt;

%{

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

%}

%%

/* ======================================================================
 *                          High-level Interface file
 *
 * An interface is just a sequence of declarations which may be SWIG directives
 * or normal C declarations.
 * ====================================================================== */

program        :  interface {
                   if (!classes) classes = NewHash();
		   Setattr($interface,"classes",classes); 
		   Setattr($interface,"name",ModuleName);
		   
		   if ((!module_node) && ModuleName) {
		     module_node = new_node("module");
		     Setattr(module_node,"name",ModuleName);
		   }
		   Setattr($interface,"module",module_node);
	           top = $interface;
               }
               | PARSETYPE parm END {
                 top = Copy(Getattr($parm,"type"));
		 Delete($parm);
               }
               | PARSETYPE error {
                 top = 0;
               }
               | PARSEPARM parm END {
                 top = $parm;
               }
               | PARSEPARM error {
                 top = 0;
               }
               | PARSEPARMS LPAREN parms RPAREN END {
                 top = $parms;
               }
               | PARSEPARMS error {
                 top = 0;
               }
               ;

interface      : interface[in] declaration {  
                   /* add declaration to end of linked list (the declaration isn't always a single declaration, sometimes it is a linked list itself) */
                   if (currentDeclComment != NULL) {
		     set_comment($declaration, currentDeclComment);
		     currentDeclComment = NULL;
                   }                                      
                   appendChild($in,$declaration);
                   $$ = $in;
               }
               | interface[in] DOXYGENSTRING {
		   /* swig4ada: a plain comment (the meta attribute 'ada:plain' of its text, see 'set_comment_after') does not
		      take the place of one which Doxygen reads and which waits for its declaration: that one keeps its side,
		      as it does where the two stand together, with no token between them (the scanner sees to that). */
		   if (currentDeclComment && Getmeta($DOXYGENSTRING, "ada:plain") && !Getmeta(currentDeclComment, "ada:plain")) {
		     Delete($DOXYGENSTRING);
		   } else {
		     Delete(currentDeclComment);
		     currentDeclComment = $DOXYGENSTRING;
		   }
                   $$ = $in;
               }
               | interface[in] DOXYGENPOSTSTRING {
                   Node *node = lastChild($in);
                   if (node) {
                     set_comment_after(node, $DOXYGENPOSTSTRING);     /* swig4ada: it may be of the last parameter. */
		   } else {
		     Delete($DOXYGENPOSTSTRING);
		   }
                   $$ = $in;
               }
               | %empty {
                   $$ = new_node("top");
               }
               ;

declaration    : swig_directive
               | c_declaration
               | cpp_declaration
               | SEMI { $$ = 0; }
               | error {
		  if (cparse_unknown_directive) {
		      Swig_error(cparse_file, cparse_line, "Unknown directive '%s'.\n", cparse_unknown_directive);
		  } else {
		      Swig_error(cparse_file, cparse_line, "Syntax error in input(1).\n");
		  }
		  Exit(EXIT_FAILURE);
               }
/* Out of class constructor/destructor declarations */
               | c_constructor_decl { 
                  if ($$) {
   		      add_symbols($$);
                  }
                  $$ = $c_constructor_decl; 
	       }              

/* Out of class conversion operator.  For example:
     inline A::operator char *() const { ... }.

   This is nearly impossible to parse normally.  We just let the
   first part generate a syntax error and then resynchronize on the
   CONVERSIONOPERATOR token---discarding the rest of the definition. Ugh.

 */

               | error CONVERSIONOPERATOR {
                  $$ = 0;
		  Delete($CONVERSIONOPERATOR);
                  skip_decl();
               }
               ;

/* ======================================================================
 *                           SWIG DIRECTIVES 
 * ====================================================================== */
  
swig_directive : extend_directive
               | apply_directive
 	       | clear_directive
               | constant_directive
               | echo_directive
               | fragment_directive
               | include_directive
               | inline_directive
               | insert_directive
               | module_directive
               | native_directive
               | pragma_directive
               | rename_directive
               | feature_directive
               | varargs_directive
               | typemap_directive
               | types_directive
               | template_directive
               | warn_directive
               ;

/* ------------------------------------------------------------
   %extend classname { ... } 
   ------------------------------------------------------------ */

extend_directive : EXTEND options classkeyopt idcolon LBRACE {
               Node *cls;
	       String *clsname;
	       extendmode = 1;
	       cplus_mode = CPLUS_PUBLIC;
	       if (!classes) classes = NewHash();
	       if (!classes_typedefs) classes_typedefs = NewHash();
	       clsname = make_class_name($idcolon);
	       cls = Getattr(classes,clsname);
	       if (!cls) {
	         cls = Getattr(classes_typedefs, clsname);
		 if (!cls) {
		   /* No previous definition. Create a new scope */
		   Node *am = Getattr(Swig_extend_hash(),clsname);
		   if (!am) {
		     Swig_symbol_newscope();
		     Swig_symbol_setscopename($idcolon);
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
		   Swig_warning(WARN_PARSE_EXTEND_NAME, cparse_file, cparse_line, "Deprecated %%extend name used - the %s name '%s' should be used instead of the typedef name '%s'.\n", Getattr(cls, "kind"), SwigType_namestr(Getattr(cls, "name")), $idcolon);
		   SWIG_WARN_NODE_END(cls);
		 }
	       } else {
		 /* Previous class definition.  Use its symbol table */
		 prev_symtab = Swig_symbol_setscope(Getattr(cls,"symtab"));
		 current_class = cls;
	       }
	       Classprefix = NewString($idcolon);
	       Namespaceprefix= Swig_symbol_qualifiedscopename(0);
	       Delete(clsname);
	     } cpp_members RBRACE {
               String *clsname;
	       extendmode = 0;
               $$ = new_node("extend");
	       Setattr($$,"symtab",Swig_symbol_popscope());
	       if (prev_symtab) {
		 Swig_symbol_setscope(prev_symtab);
	       }
	       Namespaceprefix = Swig_symbol_qualifiedscopename(0);
               clsname = make_class_name($idcolon);
	       Setattr($$,"name",clsname);

	       mark_nodes_as_extend($cpp_members);
	       if (current_class) {
		 /* We add the extension to the previously defined class */
		 appendChild($$, $cpp_members);
		 appendChild(current_class,$$);
	       } else {
		 /* We store the extensions in the extensions hash */
		 Node *am = Getattr(Swig_extend_hash(),clsname);
		 if (am) {
		   /* Append the members to the previous extend methods */
		   appendChild(am, $cpp_members);
		 } else {
		   appendChild($$, $cpp_members);
		   Setattr(Swig_extend_hash(),clsname,$$);
		   Swig_symbol_key_waits(Swig_extend_hash(), clsname);     /* swig4ada */
		 }
	       }
	       current_class = 0;
	       Delete(Classprefix);
	       Delete(clsname);
	       Classprefix = 0;
	       prev_symtab = 0;
	       $$ = 0;

	     }
             ;

/* ------------------------------------------------------------
   %apply
   ------------------------------------------------------------ */

apply_directive : APPLY typemap_parm LBRACE tm_list RBRACE {
                    $$ = new_node("apply");
                    Setattr($$,"pattern",Getattr($typemap_parm,"pattern"));
		    appendChild($$,$tm_list);
               };

/* ------------------------------------------------------------
   %clear
   ------------------------------------------------------------ */

clear_directive : CLEAR tm_list SEMI {
		 $$ = new_node("clear");
		 appendChild($$,$tm_list);
               }
               ;

/* ------------------------------------------------------------
   %constant name = value;
   %constant type name = value;

   Note: Source/Preprocessor/cpp.c injects `%constant X = Y;` for
   each `#define X Y` so that's handled here too.
   ------------------------------------------------------------ */

constant_directive :  CONSTANT identifier EQUAL definetype SEMI {
		 SwigType *type = NewSwigType($definetype.type);
		 if (Preprocessor_superseded($identifier, cparse_file, cparse_line)) {
		   /* swig4ada: the constant of a '#define' whose macro is defined again later ('#define LIMIT 10',
		      '#undef LIMIT', '#define LIMIT 20') is not made: the constant of a macro is that of its last
		      definition, which a program that includes the header has. Upstream keeps the first, and warns
		      of the later (302). */
		   Delete(type);
		   $$ = 0;
		 } else if (Len(type) > 0) {
		   $$ = new_node("constant");
		   Setattr($$, "name", $identifier);
		   Setattr($$, "type", type);
		   Setattr($$, "value", $definetype.val);
		   if ($definetype.stringval) Setattr($$, "stringval", $definetype.stringval);
		   /* swig4ada: a string of UTF-16 or of UTF-32 says so by its prefix ('u' or 'U'), which the scanner
		      puts on the token: the type which the core makes of the value is that of a narrow string. */
		   if ($definetype.stringval && Getmeta($definetype.stringval, "prefix")) Setattr($$, "ada:prefix", Getmeta($definetype.stringval, "prefix"));
		   if ($definetype.numval) Setattr($$, "numval", $definetype.numval);
		   Setattr($$, "storage", "%constant");
		   SetFlag($$, "feature:immutable");
		   SetFlag($$, "typefromvalue");     /* swig4ada: the type is the one which the core makes of the value (a '#define', or a
						        '%constant' with no type), which need not be the type which C gives the value. */
		   swig4ada_add_constant($$);     /* swig4ada: 'add_symbols', but within the braces of an enumeration. */
		   Delete(type);
		 } else {
		   Swig_warning(WARN_PARSE_UNSUPPORTED_VALUE, cparse_file, cparse_line, "Unsupported constant value (ignored)\n");
		   $$ = 0;
		 }
	       }
               | CONSTANT type declarator def_args SEMI {
		 if (Preprocessor_superseded($declarator.id, cparse_file, cparse_line)) {
		   $$ = 0;     /* swig4ada: likewise, of a macro whose value is an expression of names. */
		 } else {
		 SwigType_push($type, $declarator.type);
		 /* Sneaky callback function trick */
		 if (SwigType_isfunction($type)) {
		   SwigType_add_pointer($type);
		 }
		 $$ = new_node("constant");
		 Setattr($$, "name", $declarator.id);
		 Setattr($$, "type", $type);
		 Setattr($$, "value", $def_args.val);
		 if ($def_args.stringval) Setattr($$, "stringval", $def_args.stringval);
		 if ($def_args.numval) Setattr($$, "numval", $def_args.numval);
		 Setattr($$, "storage", "%constant");
		 SetFlag($$, "feature:immutable");
		 /* swig4ada: the parameters of a constant which is a function are kept, for their names, which the type
		    has not: the Ada module binds the function by them where the interface declares it nowhere else. */
		 if ($declarator.have_parms && $declarator.parms) Setattr($$, "ada:parms", $declarator.parms);
		 swig4ada_add_constant($$);     /* swig4ada: 'add_symbols', but within the braces of an enumeration. */
		 }
               }
	       /* Member function pointers with qualifiers. eg.
	         %constant short (Funcs::*pmf)(bool) const = &Funcs::F; */
	       | CONSTANT type direct_declarator LPAREN parms RPAREN cv_ref_qualifier def_args SEMI {
		 SwigType_add_function($type, $parms);
		 SwigType_push($type, $cv_ref_qualifier.qualifier);
		 SwigType_push($type, $direct_declarator.type);
		 /* Sneaky callback function trick */
		 if (SwigType_isfunction($type)) {
		   SwigType_add_pointer($type);
		 }
		 $$ = new_node("constant");
		 Setattr($$, "name", $direct_declarator.id);
		 Setattr($$, "type", $type);
		 Setattr($$, "value", $def_args.val);
		 if ($def_args.stringval) Setattr($$, "stringval", $def_args.stringval);
		 if ($def_args.numval) Setattr($$, "numval", $def_args.numval);
		 Setattr($$, "storage", "%constant");
		 SetFlag($$, "feature:immutable");
		 add_symbols($$);
	       }
               | CONSTANT error SEMI {
		 Swig_warning(WARN_PARSE_BAD_VALUE,cparse_file,cparse_line,"Bad constant value (ignored).\n");
		 $$ = 0;
	       }
	       | CONSTANT error END {
		 Swig_error(cparse_file,cparse_line,"Missing semicolon (';') after %%constant.\n");
		 Exit(EXIT_FAILURE);
	       }
               ;

/* ------------------------------------------------------------
   %echo "text"
   %echo %{ ... %}
   ------------------------------------------------------------ */

echo_directive : ECHO HBLOCK {
		 char temp[64];
		 Replace($HBLOCK,"$file",cparse_file, DOH_REPLACE_ANY);
		 snprintf(temp, sizeof(temp),"%d", cparse_line);
		 Replace($HBLOCK,"$line",temp,DOH_REPLACE_ANY);
		 Printf(stderr,"%s\n", $HBLOCK);
		 Delete($HBLOCK);
                 $$ = 0;
	       }
               | ECHO string {
		 char temp[64];
		 String *s = $string;
		 Replace(s,"$file",cparse_file, DOH_REPLACE_ANY);
		 snprintf(temp, sizeof(temp),"%d", cparse_line);
		 Replace(s,"$line",temp,DOH_REPLACE_ANY);
		 Printf(stderr,"%s\n", s);
		 Delete(s);
                 $$ = 0;
               }
               ;

/* fragment keyword arguments */
stringtype    : string LBRACE parm RBRACE {		 
                 $$ = NewHash();
                 Setattr($$,"value",$string);
		 Setattr($$,"type",Getattr($parm,"type"));
               }
               ;

fname         : string {
                 $$ = NewHash();
                 Setattr($$,"value",$string);
              }
              | stringtype
              ;

/* ------------------------------------------------------------
   %fragment(name, section) %{ ... %}
   %fragment("name" {type}, "section") %{ ... %}
   %fragment("name", "section", fragment="fragment1", fragment="fragment2") %{ ... %}
   Also as above but using { ... }
   %fragment("name");
   ------------------------------------------------------------ */

fragment_directive: FRAGMENT LPAREN fname COMMA kwargs RPAREN HBLOCK {
                   Hash *p = $kwargs;
		   $$ = new_node("fragment");
		   Setattr($$,"value",Getattr($fname,"value"));
		   Setattr($$,"type",Getattr($fname,"type"));
		   Setattr($$,"section",Getattr(p,"name"));
		   Setattr($$,"kwargs",nextSibling(p));
		   Setattr($$,"code",$HBLOCK);
		   Delete($HBLOCK);
                 }
                 | FRAGMENT LPAREN fname COMMA kwargs RPAREN LBRACE {
		   Hash *p = $kwargs;
		   String *code;
		   if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
		   $$ = new_node("fragment");
		   Setattr($$,"value",Getattr($fname,"value"));
		   Setattr($$,"type",Getattr($fname,"type"));
		   Setattr($$,"section",Getattr(p,"name"));
		   Setattr($$,"kwargs",nextSibling(p));
		   Delitem(scanner_ccode,0);
		   Delitem(scanner_ccode,DOH_END);
		   code = Copy(scanner_ccode);
		   Setattr($$,"code",code);
		   Delete(code);
                 }
                 | FRAGMENT LPAREN fname RPAREN SEMI {
		   $$ = new_node("fragment");
		   Setattr($$,"value",Getattr($fname,"value"));
		   Setattr($$,"type",Getattr($fname,"type"));
		   Setattr($$,"emitonly","1");
		 }
                 ;

/* ------------------------------------------------------------
   %includefile(option1="xyz", ...) "filename" [ declarations ] 
   %importfile(option1="xyz", ...) "filename" [ declarations ]
   ------------------------------------------------------------ */

include_directive: includetype options string BEGINFILE <loc>{
		     /* swig4ada: a comment which waits for its declaration here stands ahead of this directive, in the file
		        which has the directive, and is of no declaration of the file which is read: upstream gives it to the
		        first of those (as a comment ahead of any other directive is that directive's, and is seen no more).
		        A tool which drafts an interface file writes such comments ahead of its '%include's. */
		     if (currentDeclComment) {
		       Delete(currentDeclComment);
		       currentDeclComment = NULL;
		     }
		     $$.filename = Copy(cparse_file);
		     $$.line = cparse_line;
		     scanner_set_location($string,1);
                     if ($options) { 
		       String *maininput = Getattr($options, "maininput");
		       if (maininput)
		         scanner_set_main_input_file(NewString(maininput));
		     }
               }[loc] interface ENDOFFILE {
                     String *mname = 0;
                     $$ = $interface;
		     scanner_set_location($loc.filename, $loc.line + 1);
		     Delete($loc.filename);
		     switch ($includetype) {
		       case INCLUDE_INCLUDE:
			 set_nodeType($$, "include");
			 break;
		       case INCLUDE_IMPORT:
			 mname = $options ? Getattr($options, "module") : 0;
			 set_nodeType($$, "import");
			 if (import_mode) --import_mode;
			 break;
		     }
		     
		     Setattr($$,"name",$string);
		     /* Search for the module (if any) */
		     {
			 Node *n = firstChild($$);
			 while (n) {
			     if (Strcmp(nodeType(n),"module") == 0) {
			         if (mname) {
				   Setattr(n,"name", mname);
				   mname = 0;
				 }
				 Setattr($$,"module",Getattr(n,"name"));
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
                           Setattr(mnode,"options",$options);
			   appendChild(nint,mnode);
			   Delete(mnode);
			   appendChild(nint,firstChild($$));
			   $$ = nint;
			   Setattr($$,"module",mname);
			 }
		     }
		     Setattr($$,"options",$options);
               }
               ;

includetype    : INCLUDE { $$ = INCLUDE_INCLUDE; }
	       | IMPORT  { $$ = INCLUDE_IMPORT; ++import_mode;}
	       ;

/* ------------------------------------------------------------
   %inline %{ ... %}
   ------------------------------------------------------------ */

inline_directive : INLINE HBLOCK {
                 String *cpps;
		 if (Namespaceprefix) {
		   Swig_error(cparse_file, cparse_start_line, "%%inline directive inside a namespace is disallowed.\n");
		   $$ = 0;
		 } else {
		   $$ = new_node("insert");
		   Setattr($$,"code",$HBLOCK);
		   /* Need to run through the preprocessor */
		   Seek($HBLOCK,0,SEEK_SET);
		   Setline($HBLOCK,cparse_start_line);
		   Setfile($HBLOCK,cparse_file);
		   cpps = Preprocessor_parse($HBLOCK);
		   scanner_start_inline(cpps, cparse_start_line);
		   Delete(cpps);
		 }
		 Delete($HBLOCK);
	       }
               | INLINE LBRACE {
                 String *cpps;
		 int start_line = cparse_line;
		 if (Namespaceprefix) {
		   Swig_error(cparse_file, cparse_start_line, "%%inline directive inside a namespace is disallowed.\n");
		 }
		 if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
		 if (Namespaceprefix) {
		   $$ = 0;
		 } else {
		   String *code;
                   $$ = new_node("insert");
		   Delitem(scanner_ccode,0);
		   Delitem(scanner_ccode,DOH_END);
		   code = Copy(scanner_ccode);
		   Setattr($$,"code", code);
		   Delete(code);		   
		   cpps=Copy(scanner_ccode);
		   scanner_start_inline(cpps, start_line);
		   Delete(cpps);
		 }
               }
                ;

/* ------------------------------------------------------------
   %{ ... %}
   %insert(section) "filename"
   %insert("section") "filename"
   %insert(section) %{ ... %}
   %insert("section") %{ ... %}
   %insert(section) { ... }
   %insert("section") { ... }
   ------------------------------------------------------------ */

insert_directive : HBLOCK {
                 $$ = new_node("insert");
		 Setattr($$,"code",$HBLOCK);
		 Delete($HBLOCK);
	       }
               | INSERT LPAREN idstring RPAREN string {
		 String *code = NewStringEmpty();
		 $$ = new_node("insert");
		 Setattr($$,"section",$idstring);
		 Setattr($$,"code",code);
		 if (Swig_insert_file($string,code) < 0) {
		   Swig_error(cparse_file, cparse_line, "Couldn't find '%s'.\n", $string);
		   $$ = 0;
		 } 
               }
               | INSERT LPAREN idstring RPAREN HBLOCK {
		 $$ = new_node("insert");
		 Setattr($$,"section",$idstring);
		 Setattr($$,"code",$HBLOCK);
		 Delete($HBLOCK);
               }
               | INSERT LPAREN idstring RPAREN LBRACE {
		 String *code;
		 if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
		 $$ = new_node("insert");
		 Setattr($$,"section",$idstring);
		 Delitem(scanner_ccode,0);
		 Delitem(scanner_ccode,DOH_END);
		 code = Copy(scanner_ccode);
		 Setattr($$,"code", code);
		 Delete(code);
	       }
               ;
      
/* ------------------------------------------------------------
    %module modname
    %module "modname"
   ------------------------------------------------------------ */

module_directive: MODULE options idstring {
                 $$ = new_node("module");
		 if ($options) {
		   Setattr($$,"options",$options);
		   if (Getattr($options,"directors")) {
		     Wrapper_director_mode_set(1);
		     if (!cparse_cplusplus) {
		       Swig_error(cparse_file, cparse_line, "Directors are not supported for C code and require the -c++ option\n");
		     }
		   } 
		   if (Getattr($options,"dirprot")) {
		     Wrapper_director_protected_mode_set(1);
		   } 
		   if (Getattr($options,"allprotected")) {
		     Wrapper_all_protected_mode_set(1);
		   } 
		   if (Getattr($options,"templatereduce")) {
		     template_reduce = 1;
		   }
		   if (Getattr($options,"notemplatereduce")) {
		     template_reduce = 0;
		   }
		 }
		 if (!ModuleName) ModuleName = NewString($idstring);
		 if (!import_mode) {
		   /* first module included, we apply global
		      ModuleName, which can be modify by -module */
		   String *mname = Copy(ModuleName);
		   Setattr($$,"name",mname);
		   Delete(mname);
		 } else { 
		   /* import mode, we just pass the idstring */
		   Setattr($$,"name",$idstring);   
		 }		 
		 if (!module_node) module_node = $$;
	       }
               ;

/* ------------------------------------------------------------
   %native(scriptname) name;
   %native(scriptname) type name (parms);
   ------------------------------------------------------------ */

native_directive : NATIVE LPAREN identifier[name] RPAREN storage_class identifier[wrap_name] SEMI {
                 $$ = new_node("native");
		 Setattr($$,"name",$name);
		 Setattr($$,"wrap:name",$wrap_name);
		 Delete($storage_class);
	         add_symbols($$);
	       }
               | NATIVE LPAREN identifier RPAREN storage_class type declarator SEMI {
		 if (!SwigType_isfunction($declarator.type)) {
		   Swig_error(cparse_file,cparse_line,"%%native declaration '%s' is not a function.\n", $declarator.id);
		   $$ = 0;
		 } else {
		     Delete(SwigType_pop_function($declarator.type));
		     /* Need check for function here */
		     SwigType_push($type,$declarator.type);
		     $$ = new_node("native");
	             Setattr($$,"name",$identifier);
		     Setattr($$,"wrap:name",$declarator.id);
		     Setattr($$,"type",$type);
		     Setattr($$,"parms",$declarator.parms);
		     Setattr($$,"decl",$declarator.type);
		 }
		 Delete($storage_class);
	         add_symbols($$);
	       }
               ;

/* ------------------------------------------------------------
   %pragma(lang) name=value
   %pragma(lang) name
   %pragma name = value
   %pragma name
   ------------------------------------------------------------ */

pragma_directive : PRAGMA pragma_lang identifier EQUAL pragma_arg {
                 $$ = new_node("pragma");
		 Setattr($$,"lang",$pragma_lang);
		 Setattr($$,"name",$identifier);
		 Setattr($$,"value",$pragma_arg);
	       }
              | PRAGMA pragma_lang identifier {
		$$ = new_node("pragma");
		Setattr($$,"lang",$pragma_lang);
		Setattr($$,"name",$identifier);
	      }
              ;

pragma_arg    : string
              | HBLOCK
              ;

pragma_lang   : LPAREN identifier RPAREN { $$ = $identifier; }
              | %empty { $$ = "swig"; }
              ;

/* ------------------------------------------------------------
   %rename(newname) identifier;
   ------------------------------------------------------------ */

rename_directive : rename_namewarn declarator idstring SEMI {
                SwigType *t = $declarator.type;
		Hash *kws = NewHash();
		String *fixname;
		fixname = feature_identifier_fix($declarator.id);
		Setattr(kws,"name",$idstring);
		if (!Len(t)) t = 0;
		/* Special declarator check */
		if (t) {
		  if (SwigType_isfunction(t)) {
		    SwigType *decl = SwigType_pop_function(t);
		    if (SwigType_ispointer(t)) {
		      String *nname = NewStringf("*%s",fixname);
		      if ($rename_namewarn) {
			Swig_name_rename_add(Namespaceprefix, nname,decl,kws,$declarator.parms);
		      } else {
			Swig_name_namewarn_add(Namespaceprefix,nname,decl,kws);
		      }
		      Delete(nname);
		    } else {
		      if ($rename_namewarn) {
			Swig_name_rename_add(Namespaceprefix,(fixname),decl,kws,$declarator.parms);
		      } else {
			Swig_name_namewarn_add(Namespaceprefix,(fixname),decl,kws);
		      }
		    }
		    Delete(decl);
		  } else if (SwigType_ispointer(t)) {
		    String *nname = NewStringf("*%s",fixname);
		    if ($rename_namewarn) {
		      Swig_name_rename_add(Namespaceprefix,(nname),0,kws,$declarator.parms);
		    } else {
		      Swig_name_namewarn_add(Namespaceprefix,(nname),0,kws);
		    }
		    Delete(nname);
		  }
		} else {
		  if ($rename_namewarn) {
		    Swig_name_rename_add(Namespaceprefix,(fixname),0,kws,$declarator.parms);
		  } else {
		    Swig_name_namewarn_add(Namespaceprefix,(fixname),0,kws);
		  }
		}
                $$ = 0;
		scanner_clear_rename();
              }
              | rename_namewarn LPAREN kwargs RPAREN declarator cpp_const SEMI {
		String *fixname;
		Hash *kws = $kwargs;
		SwigType *t = $declarator.type;
		fixname = feature_identifier_fix($declarator.id);
		if (!Len(t)) t = 0;
		/* Special declarator check */
		if (t) {
		  if ($cpp_const.qualifier) SwigType_push(t,$cpp_const.qualifier);
		  if (SwigType_isfunction(t)) {
		    SwigType *decl = SwigType_pop_function(t);
		    if (SwigType_ispointer(t)) {
		      String *nname = NewStringf("*%s",fixname);
		      if ($rename_namewarn) {
			Swig_name_rename_add(Namespaceprefix, nname,decl,kws,$declarator.parms);
		      } else {
			Swig_name_namewarn_add(Namespaceprefix,nname,decl,kws);
		      }
		      Delete(nname);
		    } else {
		      if ($rename_namewarn) {
			Swig_name_rename_add(Namespaceprefix,(fixname),decl,kws,$declarator.parms);
		      } else {
			Swig_name_namewarn_add(Namespaceprefix,(fixname),decl,kws);
		      }
		    }
		    Delete(decl);
		  } else if (SwigType_ispointer(t)) {
		    String *nname = NewStringf("*%s",fixname);
		    if ($rename_namewarn) {
		      Swig_name_rename_add(Namespaceprefix,(nname),0,kws,$declarator.parms);
		    } else {
		      Swig_name_namewarn_add(Namespaceprefix,(nname),0,kws);
		    }
		    Delete(nname);
		  }
		} else {
		  if ($rename_namewarn) {
		    Swig_name_rename_add(Namespaceprefix,(fixname),0,kws,$declarator.parms);
		  } else {
		    Swig_name_namewarn_add(Namespaceprefix,(fixname),0,kws);
		  }
		}
                $$ = 0;
		scanner_clear_rename();
              }
              | rename_namewarn LPAREN kwargs RPAREN string SEMI {
		if ($rename_namewarn) {
		  Swig_name_rename_add(Namespaceprefix,$string,0,$kwargs,0);
		} else {
		  Swig_name_namewarn_add(Namespaceprefix,$string,0,$kwargs);
		}
		$$ = 0;
		scanner_clear_rename();
              }
              ;

rename_namewarn : RENAME {
		    $$ = 1;
                } 
                | NAMEWARN {
                    $$ = 0;
                };


/* ------------------------------------------------------------
   Feature targeting a symbol name (non-global feature):

     %feature(featurename) name "val";
     %feature(featurename, val) name;

   where "val" could instead be the other bracket types, that is,
   { val } or %{ val %} or indeed omitted whereupon it defaults to "1".
   Or, the global feature which does not target a symbol name:

     %feature(featurename) "val";
     %feature(featurename, val);

   An empty val (empty string) clears the feature.
   Any number of feature attributes can optionally be added, for example
   a non-global feature with 2 attributes:

     %feature(featurename, attrib1="attribval1", attrib2="attribval2") name "val";
     %feature(featurename, val, attrib1="attribval1", attrib2="attribval2") name;
   ------------------------------------------------------------ */

                  /* Non-global feature */
feature_directive : FEATURE LPAREN idstring featattr RPAREN declarator cpp_const stringbracesemi {
                    String *val = $stringbracesemi ? NewString($stringbracesemi) : NewString("1");
                    new_feature($idstring, val, $featattr, $declarator.id, $declarator.type, $declarator.parms, $cpp_const.qualifier);
                    $$ = 0;
                    scanner_clear_rename();
                  }
                  | FEATURE LPAREN idstring COMMA stringnum featattr RPAREN declarator cpp_const SEMI {
                    String *val = Len($stringnum) ? $stringnum : 0;
                    new_feature($idstring, val, $featattr, $declarator.id, $declarator.type, $declarator.parms, $cpp_const.qualifier);
                    $$ = 0;
                    scanner_clear_rename();
                  }

                  /* Global feature */
                  | FEATURE LPAREN idstring featattr RPAREN stringbracesemi {
                    String *val = $stringbracesemi ? NewString($stringbracesemi) : NewString("1");
                    new_feature($idstring, val, $featattr, 0, 0, 0, 0);
                    $$ = 0;
                    scanner_clear_rename();
                  }
                  | FEATURE LPAREN idstring COMMA stringnum featattr RPAREN SEMI {
                    String *val = Len($stringnum) ? $stringnum : 0;
                    new_feature($idstring, val, $featattr, 0, 0, 0, 0);
                    $$ = 0;
                    scanner_clear_rename();
                  }
                  ;

stringbracesemi : stringbrace
                | SEMI { $$ = 0; }
                | PARMS LPAREN parms RPAREN SEMI { $$ = $parms; } 
                ;

featattr        : COMMA idstring EQUAL stringnum featattr[in] {
		  $$ = NewHash();
		  Setattr($$,"name",$idstring);
		  Setattr($$,"value",$stringnum);
		  if ($in) set_nextSibling($$, $in);
		}
		| %empty {
		  $$ = 0;
		}
		;

/* %varargs() directive. */

varargs_directive : VARARGS LPAREN varargs_parms RPAREN declarator cpp_const SEMI {
                 Parm *val;
		 String *name;
		 SwigType *t;
		 if (Namespaceprefix) name = NewStringf("%s::%s", Namespaceprefix, $declarator.id);
		 else name = NewString($declarator.id);
		 val = $varargs_parms;
		 if ($declarator.parms) {
		   Setmeta(val,"parms",$declarator.parms);
		 }
		 t = $declarator.type;
		 if (!Len(t)) t = 0;
		 if (t) {
		   if ($cpp_const.qualifier) SwigType_push(t,$cpp_const.qualifier);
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
		 $$ = 0;
              };

varargs_parms   : parms
                | NUM_INT COMMA parm { 
		  int i;
		  int n;
		  Parm *p;
		  n = atoi(Char($NUM_INT.val));
		  if (n <= 0) {
		    Swig_error(cparse_file, cparse_line,"Argument count in %%varargs must be positive.\n");
		    $$ = 0;
		  } else {
		    String *name = Getattr($parm, "name");
		    $$ = Copy($parm);
		    if (name)
		      Setattr($$, "name", NewStringf("%s%d", name, n));
		    for (i = 1; i < n; i++) {
		      p = Copy($parm);
		      name = Getattr(p, "name");
		      if (name)
		        Setattr(p, "name", NewStringf("%s%d", name, n-i));
		      set_nextSibling(p,$$);
		      Delete($$);
		      $$ = p;
		    }
		  }
                }
               ;


/* ------------------------------------------------------------
   %typemap(method) type { ... }
   %typemap(method) type "..."
   %typemap(method) type;    - typemap deletion
   %typemap(method) type1,type2,... = type;    - typemap copy
   ------------------------------------------------------------ */

typemap_directive :  TYPEMAP LPAREN typemap_type RPAREN tm_list stringbrace {
		   $$ = 0;
		   if ($typemap_type.method) {
		     String *code = 0;
		     $$ = new_node("typemap");
		     Setattr($$,"method",$typemap_type.method);
		     if ($typemap_type.kwargs) {
		       ParmList *kw = $typemap_type.kwargs;
                       code = remove_block(kw, $stringbrace);
		       Setattr($$,"kwargs", $typemap_type.kwargs);
		     }
		     code = code ? code : NewString($stringbrace);
		     Setattr($$,"code", code);
		     Delete(code);
		     appendChild($$,$tm_list);
		     Delete($typemap_type.kwargs);
		     Delete($typemap_type.method);
		   }
	       }
               | TYPEMAP LPAREN typemap_type RPAREN tm_list SEMI {
		 $$ = 0;
		 if ($typemap_type.method) {
		   $$ = new_node("typemap");
		   Setattr($$,"method",$typemap_type.method);
		   appendChild($$,$tm_list);
		   Delete($typemap_type.method);
		 }
		 Delete($typemap_type.kwargs);
	       }
               | TYPEMAP LPAREN typemap_type RPAREN tm_list EQUAL typemap_parm SEMI {
		   $$ = 0;
		   if ($typemap_type.method) {
		     $$ = new_node("typemapcopy");
		     Setattr($$,"method",$typemap_type.method);
		     Setattr($$,"pattern", Getattr($typemap_parm,"pattern"));
		     appendChild($$,$tm_list);
		     Delete($typemap_type.method);
		   }
		   Delete($typemap_type.kwargs);
	       }
               ;

/* typemap method and optional kwargs */

typemap_type   : kwargs {
		 String *name = Getattr($kwargs, "name");
		 Hash *p = nextSibling($kwargs);
		 $$.method = name;
		 $$.kwargs = p;
		 if (Getattr($kwargs, "value")) {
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
               ;

tm_list        : tm_list_builder {
		 $$ = $tm_list_builder.parms;
	       }
               ;

tm_list_builder: typemap_parm {
                 $$.parms = $$.last = $typemap_parm;
	       }
	       | tm_list_builder[in] COMMA typemap_parm {
		 // Build a linked list in the order specified, but avoiding
		 // a right recursion rule because "Right recursion uses up
		 // space on the Bison stack in proportion to the number of
		 // elements in the sequence".
		 set_nextSibling($in.last, $typemap_parm);
		 $$.parms = $in.parms;
		 $$.last = $typemap_parm;
	       }
               ;

typemap_parm   : type plain_declarator {
                  Parm *parm;
		  swig4ada_note_a_typemap_for($type);     /* swig4ada */
		  SwigType_push($type,$plain_declarator.type);
		  $$ = new_node("typemapitem");
		  parm = NewParmWithoutFileLineInfo($type,$plain_declarator.id);
		  Setattr($$,"pattern",parm);
		  Setattr($$,"parms", $plain_declarator.parms);
		  Delete(parm);
		  /*		  $$ = NewParmWithoutFileLineInfo($type,$plain_declarator.id);
				  Setattr($$,"parms",$plain_declarator.parms); */
                }
               | LPAREN parms RPAREN {
                  $$ = new_node("typemapitem");
		  Setattr($$,"pattern",$parms);
		  /*		  Setattr($$,"multitype",$parms); */
               }
               | LPAREN parms[pattern] RPAREN LPAREN parms[in] RPAREN {
		 $$ = new_node("typemapitem");
		 Setattr($$,"pattern", $pattern);
		 /*                 Setattr($$,"multitype",$in); */
		 Setattr($$,"parms",$in);
               }
               ;

/* ------------------------------------------------------------
   %types(parmlist); 
   %types(parmlist) %{ ... %}
   ------------------------------------------------------------ */

types_directive : TYPES LPAREN parms RPAREN stringbracesemi {
                   $$ = new_node("types");
		   Setattr($$,"parms",$parms);
                   if ($stringbracesemi)
		     Setattr($$,"convcode",NewString($stringbracesemi));
               }
               ;

/* ------------------------------------------------------------
   %template(name) tname<args>;
   ------------------------------------------------------------ */

template_directive: SWIGTEMPLATE LPAREN idstringopt RPAREN idcolonnt LESSTHAN valparms GREATERTHAN SEMI {
                  Parm *p;
		  Node *n = 0;
		  Node *outer_class = currentOuterClass;
		  Symtab *tscope = 0;
		  String *symname = $idstringopt ? NewString($idstringopt) : 0;
		  int errored_flag = 0;
		  String *idcolonnt;

		  $$ = 0;

		  tscope = Swig_symbol_current();          /* Get the current scope */

		  swig4ada_take_the_keywords_off($valparms);     /* swig4ada */
		  if (symname)     /* swig4ada */
		    swig4ada_follow_an_alias($idcolonnt, &$valparms);

		  /* If the class name is qualified, we need to create or lookup namespace entries */
		  idcolonnt = resolve_create_node_scope($idcolonnt, 0, &errored_flag);

		  if (!errored_flag) {
		    if (nscope_inner && Strcmp(nodeType(nscope_inner), "class") == 0)
		      outer_class = nscope_inner;

		    /*
		      We use the new namespace entry 'nscope' only to
		      emit the template node. The template parameters are
		      resolved in the current 'tscope'.

		      This is closer to the C++ (typedef) behavior.
		    */
		    swig4ada_work_out_instance(idcolonnt, $valparms, tscope);     /* swig4ada: and what a directive says of it. */
		    Swig_symbol_keys_worked_out();
		    n = Swig_cparse_template_locate(idcolonnt, $valparms, symname, tscope);
		  }

		  /* Patch the argument types to respect namespaces */
		  p = $valparms;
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
			  ParmList *temparms = Swig_cparse_template_parms_expand($valparms, primary_template, nn);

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
                            if (nscope) $$ = nscope;
                          }
                        } else {
                          /* global namespace */
                          if (!linklistend) {
                            $$ = templnode;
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
               ;

/* ------------------------------------------------------------
   %warn "text"
   ------------------------------------------------------------ */

warn_directive : WARN string {
		  Swig_warning(0,cparse_file, cparse_line,"%s\n", $string);
		  $$ = 0;
               }
               ;

/* ======================================================================
 *                              C Parsing
 * ====================================================================== */

c_declaration   : c_decl {
                    $$ = $c_decl; 
                    if ($$) {
   		      add_symbols($$);
                      default_arguments($$);
   	            }
                }
                | c_enum_decl
                | c_enum_forward_decl
                | deduction_guide

/* An extern C type declaration, disable cparse_cplusplus if needed. */

                | EXTERN string LBRACE {
		  if (Strcmp($string,"C") == 0) {
		    cparse_externc = 1;
		  }
		} interface RBRACE {
		  cparse_externc = 0;
		  if (Strcmp($string,"C") == 0) {
		    Node *n = firstChild($interface);
		    $$ = new_node("extern");
		    Setattr($$,"name",$string);
		    appendChild($$,n);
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
		    if (!Equal($string,"C++")) {
		      Swig_warning(WARN_PARSE_UNDEFINED_EXTERN,cparse_file, cparse_line,"Unrecognized extern type \"%s\".\n", $string);
		    }
		    $$ = new_node("extern");
		    Setattr($$,"name",$string);
		    appendChild($$,firstChild($interface));
		  }
                }
                | cpp_lambda_decl {
		  $$ = $cpp_lambda_decl;
		  SWIG_WARN_NODE_BEGIN($$);
		  Swig_warning(WARN_CPP11_LAMBDA, cparse_file, cparse_line, "Lambda expressions and closures are not fully supported yet.\n");
		  SWIG_WARN_NODE_END($$);
		}
                | USING idcolon EQUAL aliased_type SEMI {     /* swig4ada: upstream has 'type plain_declarator' in the place of 'aliased_type'. */
		  /* Convert using statement to a typedef statement */
		  $$ = new_node("cdecl");
		  Setattr($$,"type",$aliased_type.defarg);
		  Setattr($$,"storage","typedef");
		  Setattr($$,"name",$idcolon);
		  /* swig4ada: an alias of a function type ('using Callback = void (const Reset&);') keeps its parameters,
		     as a typedef of one does ('typedef void Callback (const Reset&);'). 'plain_declarator' takes the
		     function off the declarator, which is right for a parameter, and the alias was one of 'void'. */
		  if ($aliased_type.parms && swig4ada_refers_to_a_function($aliased_type.type)) {
		    Setattr($$,"parms",$aliased_type.parms);     /* A reference to a function, as a typedef of one has them. */
		  } else if ($aliased_type.parms) {
		    SwigType_add_function($aliased_type.type, $aliased_type.parms);
		    Setattr($$,"kind","function");
		    Setattr($$,"parms",$aliased_type.parms);
		  }
		  Setattr($$,"decl",$aliased_type.type);
		  SetFlag($$,"typealias");
		  swig4ada_take_typedef_alignment($$, Getattr($$,"storage"));     /* swig4ada: what an attribute of the alias states. */
		  add_symbols($$);
		}
                | TEMPLATE LESSTHAN template_parms GREATERTHAN requires_clause_opt USING {
		  template_parameters = $template_parms;     /* swig4ada: as in 'cpp_template_decl'. */
		} idcolon EQUAL aliased_type SEMI {
		  template_parameters = currentOuterClass ? Getattr(currentOuterClass, "template_parameters") : 0;
		  /* Convert alias template to a "template" typedef statement */
		  $$ = new_node("template");
		  Setattr($$,"type",$aliased_type.defarg);
		  Setattr($$,"storage","typedef");
		  Setattr($$,"name",$idcolon);
		  if ($aliased_type.parms && !swig4ada_refers_to_a_function($aliased_type.type))     /* swig4ada: an alias of a function type, as above. */
		    SwigType_add_function($aliased_type.type, $aliased_type.parms);
		  Setattr($$,"decl",$aliased_type.type);
		  Setattr($$,"templateparms",$template_parms);
		  Setattr($$,"templatetype","cdecl");
		  SetFlag($$,"aliastemplate");
		  Swig_symbol_alias_type = Swig_cparse_template_alias;     /* swig4ada: and an instance of it is the type which it is. */
		  if (currentOuterClass)
		    Setattr($$,"ada:outer_parameters",Getattr(currentOuterClass, "template_parameters"));
		  if ($requires_clause_opt)
		    Setattr($$, "constraint", $requires_clause_opt);
		  add_symbols($$);
		}
                | cpp_static_assert
                ;

/* swig4ada: what an alias names: its declarator, with the type beside that in 'defarg'. The result of a function may follow its
   parameters ('using parse = auto (*) (Context &) -> const char *;', of fmt), which was a syntax error. */
aliased_type    : type plain_declarator {
		  $$ = $plain_declarator;
		  $$.defarg = $type;
		}
                | AUTO plain_declarator ARROW cpp_trailing_rettype {
		  $$ = $plain_declarator;
		  $$.defarg = $cpp_trailing_rettype;
		}
                ;

/* ------------------------------------------------------------
   A C global declaration of some kind (may be variable, function, typedef, etc.)
   ------------------------------------------------------------ */

c_decl  : storage_class type declarator cpp_const initializer c_decl_tail {
	      String *decl = $declarator.type;
              $$ = new_node("cdecl");
	      swig4ada_typedef_is_noexcept($storage_class, $declarator.type, $cpp_const.nexcept, &$cpp_const.qualifier);     /* swig4ada */
	      decl = swig4ada_qualified_declarator($declarator.type, &$cpp_const.qualifier, &$cpp_const.refqualifier);     /* swig4ada */
	      Setattr($$,"refqualifier",$cpp_const.refqualifier);
	      Setattr($$,"type",$type);
	      Setattr($$,"storage",$storage_class);
	      if (constexpr_after_type) {
		/* swig4ada: a 'constexpr' which followed the type (see the rule of 'rawtype'). */
		String *storage = $storage_class ? NewStringf("%s constexpr", $storage_class) : NewString("constexpr");
		Setattr($$,"storage",storage);
		Delete(storage);
		constexpr_after_type = 0;
	      }
	      Setattr($$,"name",$declarator.id);
	      Setattr($$,"decl",decl);
	      Setattr($$,"parms",swig4ada_address_the_variable_lengths(decl, $declarator.parms));     /* swig4ada */
	      settle_declaration($$);
	      Setattr($$,"value",$initializer.val);
	      swig4ada_take_value_in_braces($$, $c_decl_tail);     /* swig4ada */
	      if ($initializer.stringval) Setattr($$, "stringval", $initializer.stringval);
	      if ($initializer.numval) Setattr($$, "numval", $initializer.numval);
	      Setattr($$,"throws",$cpp_const.throws);
	      Setattr($$,"throw",$cpp_const.throwf);
	      Setattr($$,"noexcept",$cpp_const.nexcept);
	      Setattr($$,"final",$cpp_const.final);
              if ($cpp_const.constraint_node)
                Setattr($$, "constraint", $cpp_const.constraint_node);
	      if ($initializer.val && $initializer.type) {
		/* store initializer type as it might be different to the declared type */
		SwigType *valuetype = NewSwigType($initializer.type);
		if (Len(valuetype) > 0) {
		  Setattr($$, "valuetype", valuetype);
		} else {
		  /* If we can't determine the initializer type use the declared type. */
		  Setattr($$, "valuetype", $type);
		}
		Delete(valuetype);
	      }
	      $c_decl_tail = swig4ada_less_unnamed_bits($c_decl_tail, $type, 0);     /* swig4ada */
	      if (!$c_decl_tail) {
		if (Len(scanner_ccode)) {
		  String *code = Copy(scanner_ccode);
		  Setattr($$,"code",code);
		  Delete(code);
		}
	      } else {
		Node *n = $c_decl_tail;
		/* Inherit attributes */
		while (n) {
		  String *type = Copy($type);
		  Setattr(n,"type",type);
		  Setattr(n,"storage",$storage_class);
		  settle_declaration(n);
		  n = nextSibling(n);
		  Delete(type);
		}
	      }
	      if ($initializer.bitfield) {
		Setattr($$,"bitfield", $initializer.bitfield);
	      }
	      swig4ada_note_definitions($$);     /* swig4ada */
	      swig4ada_note_definitions($c_decl_tail);

	      $c_decl_tail = swig4ada_less_definitions($c_decl_tail);     /* swig4ada */
	      if ($declarator.id) {
		/* Ignore all scoped declarations, could be 1. out of class function definition 2. friend function declaration 3. ... */
		String *p = Swig_scopename_prefix($declarator.id);
		if (p) {
		  /* This is a special case. If the scope name of the declaration exactly
		     matches that of the declaration, then we will allow it. Otherwise, delete. */
		  if ((Namespaceprefix && Strcmp(p, Namespaceprefix) == 0) ||
		      (Classprefix && Strcmp(p, Classprefix) == 0)) {
		    String *lstr = Swig_scopename_last($declarator.id);
		    Setattr($$, "name", lstr);
		    Delete(lstr);
		    set_nextSibling($$, $c_decl_tail);
		  } else {
		    Delete($$);
		    $$ = $c_decl_tail;
		  }
		  Delete(p);
		} else if (Strncmp($declarator.id, "::", 2) == 0) {
		  /* global scope declaration/definition ignored */
		  Delete($$);
		  $$ = $c_decl_tail;
		} else {
		  set_nextSibling($$, $c_decl_tail);
		}
	      } else {
		Swig_error(cparse_file, cparse_line, "Missing symbol name for global declaration\n");
		$$ = 0;
	      }

	      if ($cpp_const.qualifier && $storage_class && Strstr($storage_class, "static"))
		Swig_error(cparse_file, cparse_line, "Static function %s cannot have a qualifier.\n", Swig_name_decl($$));
              /* C++20 abbreviated function template: any parm typed 'auto' becomes an invented type template parameter. */
              if ($$) promote_abbreviated_template($$);
	      swig4ada_take_asm_labels($$);     /* swig4ada */
	      swig4ada_take_typedef_alignment($$, $storage_class);     /* swig4ada */
	      swig4ada_take_member_alignment($$);     /* swig4ada */
	      Delete($storage_class);
           }
	   | storage_class type declarator cpp_const EQUAL error SEMI {
	      String *decl = $declarator.type;
	      $$ = new_node("cdecl");
	      decl = swig4ada_qualified_declarator($declarator.type, &$cpp_const.qualifier, &$cpp_const.refqualifier);     /* swig4ada */
	      Setattr($$, "refqualifier", $cpp_const.refqualifier);
	      Setattr($$, "type", $type);
	      Setattr($$, "storage", $storage_class);
	      Setattr($$, "name", $declarator.id);
	      Setattr($$, "decl", decl);
	      Setattr($$, "parms", swig4ada_address_the_variable_lengths(decl, $declarator.parms));     /* swig4ada */

	      /* Set dummy value to avoid adding in code for handling missing value in later stages */
	      Setattr($$, "value", "*parse error*");
	      SetFlag($$, "valueignored");

	      Setattr($$, "throws", $cpp_const.throws);
	      Setattr($$, "throw", $cpp_const.throwf);
	      Setattr($$, "noexcept", $cpp_const.nexcept);
	      Setattr($$, "final", $cpp_const.final);

	      if ($declarator.id) {
		/* Ignore all scoped declarations, could be 1. out of class function definition 2. friend function declaration 3. ... */
		String *p = Swig_scopename_prefix($declarator.id);
		if (p) {
		  if ((Namespaceprefix && Strcmp(p, Namespaceprefix) == 0) ||
		      (Classprefix && Strcmp(p, Classprefix) == 0)) {
		    String *lstr = Swig_scopename_last($declarator.id);
		    Setattr($$, "name", lstr);
		    Delete(lstr);
		  } else {
		    Delete($$);
		    $$ = 0;
		  }
		  Delete(p);
		} else if (Strncmp($declarator.id, "::", 2) == 0) {
		  /* global scope declaration/definition ignored */
		  Delete($$);
		  $$ = 0;
		}
	      }

	      if ($cpp_const.qualifier && $storage_class && Strstr($storage_class, "static"))
		Swig_error(cparse_file, cparse_line, "Static function %s cannot have a qualifier.\n", Swig_name_decl($$));
	      Delete($storage_class);
	   }
           /* C++20 abbreviated function template with a constrained auto return type
            * combined with an explicit trailing return type, e.g.
            *   Numeric auto fn(int x) -> int { return x; }
            * The trailing return type is what SWIG wraps; the concept-id is captured as a
            * 'concept-id' atom on the 'constraint' attribute for downstream inspection. */
           | storage_class idcolon AUTO declarator cpp_const ARROW cpp_trailing_rettype after_the_trailing_type initializer c_decl_tail {
              Node *atom;
              $$ = new_node("cdecl");
	      $declarator.type = swig4ada_qualified_declarator($declarator.type, &$cpp_const.qualifier, &$cpp_const.refqualifier);     /* swig4ada */
	      Setattr($$,"refqualifier",$cpp_const.refqualifier);
	      Setattr($$,"type",$cpp_trailing_rettype);
	      Setattr($$,"storage",$storage_class);
	      Setattr($$,"name",$declarator.id);
	      Setattr($$,"decl",$declarator.type);
	      Setattr($$,"parms",$declarator.parms);
	      Setattr($$,"throws",$cpp_const.throws);
	      Setattr($$,"throw",$cpp_const.throwf);
	      Setattr($$,"noexcept",$cpp_const.nexcept);
	      Setattr($$,"final",$cpp_const.final);
	      atom = Constraint_new_atom("concept-id");
	      Setattr(atom, "type", $idcolon);
	      Setattr($$, "constraint", $after_the_trailing_type ? Constraint_combine("and", atom, $after_the_trailing_type) : atom);     /* swig4ada */
	      if (!$c_decl_tail) {
		if (Len(scanner_ccode)) {
		  String *code = Copy(scanner_ccode);
		  Setattr($$,"code",code);
		  Delete(code);
		}
	      } else {
		Node *n = $c_decl_tail;
		while (n) {
		  String *type = Copy($cpp_trailing_rettype);
		  Setattr(n,"type",type);
		  Setattr(n,"storage",$storage_class);
		  n = nextSibling(n);
		  Delete(type);
		}
	      }

	      if ($declarator.id) {
		String *p = Swig_scopename_prefix($declarator.id);
		if (p) {
		  if ((Namespaceprefix && Strcmp(p, Namespaceprefix) == 0) ||
		      (Classprefix && Strcmp(p, Classprefix) == 0)) {
		    String *lstr = Swig_scopename_last($declarator.id);
		    Setattr($$,"name",lstr);
		    Delete(lstr);
		    set_nextSibling($$, $c_decl_tail);
		  } else {
		    Delete($$);
		    $$ = $c_decl_tail;
		  }
		  Delete(p);
		} else if (Strncmp($declarator.id, "::", 2) == 0) {
		  Delete($$);
		  $$ = $c_decl_tail;
		}
	      } else {
		set_nextSibling($$, $c_decl_tail);
	      }

	      if ($cpp_const.qualifier && $storage_class && Strstr($storage_class, "static"))
		Swig_error(cparse_file, cparse_line, "Static function %s cannot have a qualifier.\n", Swig_name_decl($$));
              /* Promote any 'auto' / 'Concept auto' parm to an invented type template parameter. */
              if ($$) promote_abbreviated_template($$);
	      Delete($storage_class);
           }
           /* Alternate function syntax introduced in C++11:
              auto funcName(int x, int y) -> int; */
           | storage_class auto_type declarator cpp_const ARROW cpp_trailing_rettype after_the_trailing_type initializer c_decl_tail {
              $$ = new_node("cdecl");
	      if ($after_the_trailing_type)
		Setattr($$, "constraint", $after_the_trailing_type);     /* swig4ada */
	      $declarator.type = swig4ada_qualified_declarator($declarator.type, &$cpp_const.qualifier, &$cpp_const.refqualifier);     /* swig4ada */
	      Setattr($$,"refqualifier",$cpp_const.refqualifier);
	      Setattr($$,"type",$cpp_trailing_rettype);
	      Setattr($$,"storage",$storage_class);
	      Setattr($$,"name",$declarator.id);
	      Setattr($$,"decl",$declarator.type);
	      Setattr($$,"parms",$declarator.parms);
	      Setattr($$,"throws",$cpp_const.throws);
	      Setattr($$,"throw",$cpp_const.throwf);
	      Setattr($$,"noexcept",$cpp_const.nexcept);
	      Setattr($$,"final",$cpp_const.final);
	      if (!$c_decl_tail) {
		if (Len(scanner_ccode)) {
		  String *code = Copy(scanner_ccode);
		  Setattr($$,"code",code);
		  Delete(code);
		}
	      } else {
		Node *n = $c_decl_tail;
		while (n) {
		  String *type = Copy($cpp_trailing_rettype);
		  Setattr(n,"type",type);
		  Setattr(n,"storage",$storage_class);
		  n = nextSibling(n);
		  Delete(type);
		}
	      }

	      if ($declarator.id) {
		/* Ignore all scoped declarations, could be 1. out of class function definition 2. friend function declaration 3. ... */
		String *p = Swig_scopename_prefix($declarator.id);
		if (p) {
		  if ((Namespaceprefix && Strcmp(p, Namespaceprefix) == 0) ||
		      (Classprefix && Strcmp(p, Classprefix) == 0)) {
		    String *lstr = Swig_scopename_last($declarator.id);
		    Setattr($$,"name",lstr);
		    Delete(lstr);
		    set_nextSibling($$, $c_decl_tail);
		  } else {
		    Delete($$);
		    $$ = $c_decl_tail;
		  }
		  Delete(p);
		} else if (Strncmp($declarator.id, "::", 2) == 0) {
		  /* global scope declaration/definition ignored */
		  Delete($$);
		  $$ = $c_decl_tail;
		}
	      } else {
		set_nextSibling($$, $c_decl_tail);
	      }

	      if ($cpp_const.qualifier && $storage_class && Strstr($storage_class, "static"))
		Swig_error(cparse_file, cparse_line, "Static function %s cannot have a qualifier.\n", Swig_name_decl($$));
              /* Promote any 'auto' / 'Concept auto' parm to an invented type template parameter. */
              if ($$) promote_abbreviated_template($$);
	      Delete($storage_class);
           }
           /* C++14 allows the trailing return type to be omitted.  It's
            * probably not feasible for SWIG to deduce it but we should
            * at least support parsing this so that the rest of an API
            * can be wrapped.  This also means you can provide declaration
            * with an explicit return type in the interface file for SWIG
            * to wrap.
            */
	   | storage_class auto_type declarator cpp_const LBRACE {
	      if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);

              $$ = new_node("cdecl");
	      $declarator.type = swig4ada_qualified_declarator($declarator.type, &$cpp_const.qualifier, &$cpp_const.refqualifier);     /* swig4ada */
	      Setattr($$, "refqualifier", $cpp_const.refqualifier);
	      Setattr($$, "type", NewString("auto"));
	      Setattr($$, "storage", $storage_class);
	      Setattr($$, "name", $declarator.id);
	      Setattr($$, "decl", $declarator.type);
	      Setattr($$, "parms", $declarator.parms);
	      if (!$declarator.have_parms && (Len($declarator.type) == 0 || swig4ada_is_of_a_pointer($declarator.type)))     /* swig4ada: 'auto size {5};' */
		swig4ada_deduce_from_braces($$, $auto_type);
	      Setattr($$, "throws", $cpp_const.throws);
	      Setattr($$, "throw", $cpp_const.throwf);
	      Setattr($$, "noexcept", $cpp_const.nexcept);
	      Setattr($$, "final", $cpp_const.final);

	      if ($declarator.id) {
		/* Ignore all scoped declarations, could be 1. out of class function definition 2. friend function declaration 3. ... */
		String *p = Swig_scopename_prefix($declarator.id);
		if (p) {
		  if ((Namespaceprefix && Strcmp(p, Namespaceprefix) == 0) ||
		      (Classprefix && Strcmp(p, Classprefix) == 0)) {
		    String *lstr = Swig_scopename_last($declarator.id);
		    Setattr($$, "name", lstr);
		    Delete(lstr);
		  } else {
		    Delete($$);
		    $$ = 0;
		  }
		  Delete(p);
		} else if (Strncmp($declarator.id, "::", 2) == 0) {
		  /* global scope declaration/definition ignored */
		  Delete($$);
		  $$ = 0;
		}
	      }

	      if ($cpp_const.qualifier && $storage_class && Strstr($storage_class, "static"))
		Swig_error(cparse_file, cparse_line, "Static function %s cannot have a qualifier.\n", Swig_name_decl($$));
	      Delete($storage_class);
	   }
	   /* C++20 abbreviated function template with a constrained auto return type,
	    * e.g. 'Numeric auto fn(int x) { return x; }'.  Parses identically to the plain
	    * 'auto' return form above and inherits the same warn and ignore behaviour when
	    * SWIG cannot deduce the return type; the concept-id is preserved on the
	    * 'constraint' attribute as a 'concept-id' atom for downstream inspection. */
	   | storage_class idcolon AUTO declarator cpp_const LBRACE {
	      Node *atom;
	      if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);

              $$ = new_node("cdecl");
	      $declarator.type = swig4ada_qualified_declarator($declarator.type, &$cpp_const.qualifier, &$cpp_const.refqualifier);     /* swig4ada */
	      Setattr($$, "refqualifier", $cpp_const.refqualifier);
	      Setattr($$, "type", NewString("auto"));
	      Setattr($$, "storage", $storage_class);
	      Setattr($$, "name", $declarator.id);
	      Setattr($$, "decl", $declarator.type);
	      Setattr($$, "parms", $declarator.parms);
	      Setattr($$, "throws", $cpp_const.throws);
	      Setattr($$, "throw", $cpp_const.throwf);
	      Setattr($$, "noexcept", $cpp_const.nexcept);
	      Setattr($$, "final", $cpp_const.final);
	      atom = Constraint_new_atom("concept-id");
	      Setattr(atom, "type", $idcolon);
	      Setattr($$, "constraint", atom);

	      if ($declarator.id) {
		String *p = Swig_scopename_prefix($declarator.id);
		if (p) {
		  if ((Namespaceprefix && Strcmp(p, Namespaceprefix) == 0) ||
		      (Classprefix && Strcmp(p, Classprefix) == 0)) {
		    String *lstr = Swig_scopename_last($declarator.id);
		    Setattr($$, "name", lstr);
		    Delete(lstr);
		  } else {
		    Delete($$);
		    $$ = 0;
		  }
		  Delete(p);
		} else if (Strncmp($declarator.id, "::", 2) == 0) {
		  Delete($$);
		  $$ = 0;
		}
	      }

	      if ($cpp_const.qualifier && $storage_class && Strstr($storage_class, "static"))
		Swig_error(cparse_file, cparse_line, "Static function %s cannot have a qualifier.\n", Swig_name_decl($$));
	      Delete($storage_class);
	   }
	   // C++14.  Like the previous case but a declaration rather than a
	   // definition.  A C++ compiler will deduce the return type when it
	   // sees the corresponding definition, but SWIG may never see that
	   // definition.
	   | storage_class auto_type declarator cpp_const SEMI {
	      $$ = new_node("cdecl");
	      $declarator.type = swig4ada_qualified_declarator($declarator.type, &$cpp_const.qualifier, &$cpp_const.refqualifier);     /* swig4ada */
	      Setattr($$, "refqualifier", $cpp_const.refqualifier);
	      Setattr($$, "type", NewString("auto"));
	      Setattr($$, "storage", $storage_class);
	      Setattr($$, "name", $declarator.id);
	      Setattr($$, "decl", $declarator.type);
	      Setattr($$, "parms", $declarator.parms);
	      Setattr($$, "throws", $cpp_const.throws);
	      Setattr($$, "throw", $cpp_const.throwf);
	      Setattr($$, "noexcept", $cpp_const.nexcept);
	      Setattr($$, "final", $cpp_const.final);

	      if ($declarator.id) {
		/* Ignore all scoped declarations, could be 1. out of class function definition 2. friend function declaration 3. ... */
		String *p = Swig_scopename_prefix($declarator.id);
		if (p) {
		  if ((Namespaceprefix && Strcmp(p, Namespaceprefix) == 0) ||
		      (Classprefix && Strcmp(p, Classprefix) == 0)) {
		    String *lstr = Swig_scopename_last($declarator.id);
		    Setattr($$, "name", lstr);
		    Delete(lstr);
		  } else {
		    Delete($$);
		    $$ = 0;
		  }
		  Delete(p);
		} else if (Strncmp($declarator.id, "::", 2) == 0) {
		  /* global scope declaration/definition ignored */
		  Delete($$);
		  $$ = 0;
		}
	      }

	      if ($cpp_const.qualifier && $storage_class && Strstr($storage_class, "static"))
		Swig_error(cparse_file, cparse_line, "Static function %s cannot have a qualifier.\n", Swig_name_decl($$));
	      Delete($storage_class);
	   }
	   /* C++20 abbreviated function template with a constrained auto return type,
	    * declaration form, e.g. 'Numeric auto fn(int x);'.  Inherits the same warn and ignore
	    * behaviour as the plain 'auto fn(...)' declaration above. */
	   /* swig4ada: 'auto operator<=> (const S&) const = default;', of C++20, a syntax error, upstream. Its type is deduced, so it is
	      left out as any such function is. */
	   | storage_class auto_type declarator qualifiers_exception_specification EQUAL default_delete SEMI {
	      $$ = new_node("cdecl");
	      $declarator.type = swig4ada_qualified_declarator($declarator.type, &$qualifiers_exception_specification.qualifier, &$qualifiers_exception_specification.refqualifier);
	      Setattr($$, "type", NewString("auto"));
	      Setattr($$, "storage", $storage_class);
	      Setattr($$, "name", $declarator.id);
	      Setattr($$, "decl", $declarator.type);
	      Setattr($$, "parms", $declarator.parms);
	      Setattr($$, "value", $default_delete.val);
	      Delete($storage_class);
	   }
	   | storage_class idcolon AUTO declarator cpp_const SEMI {
	      Node *atom;
	      $$ = new_node("cdecl");
	      $declarator.type = swig4ada_qualified_declarator($declarator.type, &$cpp_const.qualifier, &$cpp_const.refqualifier);     /* swig4ada */
	      Setattr($$, "refqualifier", $cpp_const.refqualifier);
	      Setattr($$, "type", NewString("auto"));
	      Setattr($$, "storage", $storage_class);
	      Setattr($$, "name", $declarator.id);
	      Setattr($$, "decl", $declarator.type);
	      Setattr($$, "parms", $declarator.parms);
	      Setattr($$, "throws", $cpp_const.throws);
	      Setattr($$, "throw", $cpp_const.throwf);
	      Setattr($$, "noexcept", $cpp_const.nexcept);
	      Setattr($$, "final", $cpp_const.final);
	      atom = Constraint_new_atom("concept-id");
	      Setattr(atom, "type", $idcolon);
	      Setattr($$, "constraint", atom);

	      if ($declarator.id) {
		String *p = Swig_scopename_prefix($declarator.id);
		if (p) {
		  if ((Namespaceprefix && Strcmp(p, Namespaceprefix) == 0) ||
		      (Classprefix && Strcmp(p, Classprefix) == 0)) {
		    String *lstr = Swig_scopename_last($declarator.id);
		    Setattr($$, "name", lstr);
		    Delete(lstr);
		  } else {
		    Delete($$);
		    $$ = 0;
		  }
		  Delete(p);
		} else if (Strncmp($declarator.id, "::", 2) == 0) {
		  Delete($$);
		  $$ = 0;
		}
	      }

	      if ($cpp_const.qualifier && $storage_class && Strstr($storage_class, "static"))
		Swig_error(cparse_file, cparse_line, "Static function %s cannot have a qualifier.\n", Swig_name_decl($$));
	      Delete($storage_class);
	   }
	   /* C++11 auto variable declaration. */
	   | storage_class auto_type declarator EQUAL definetype SEMI {
	      $$ = new_auto_variable($storage_class, $auto_type, &$declarator, &$definetype);
	      Delete($storage_class);
	   }
	   /* C++11 auto variable declaration for which we can't parse the initialiser. */
	   | storage_class auto_type declarator EQUAL error SEMI {
	      $$ = new_auto_variable($storage_class, $auto_type, &$declarator, NULL);
	      Delete($storage_class);
	   }
	   ;

/* swig4ada: 'auto', with the qualifiers which may stand on either side of it ('const auto size = 5;').  Upstream's grammar
   has the word alone, and took a qualifier beside it for a syntax error, which ended the reading of the header.  The value
   is the qualifiers, which a variable has.  A function is left out where its type is to be deduced, whatever they are. */

auto_type      : AUTO { $$ = NewStringEmpty(); }
               | type_qualifier AUTO { $$ = $type_qualifier; }
               | AUTO type_qualifier { $$ = $type_qualifier; }
               | type_qualifier[before] AUTO type_qualifier[after] {
		  $$ = $before;
		  Append($$, $after);
	       }
               ;

/* Allow lists of variables and functions to be built up */

c_decl_tail    : SEMI { 
                   $$ = 0;
                   Clear(scanner_ccode); 
               }
               | COMMA {
		 swig4ada_typedef_name++;     /* swig4ada: a further name of the declaration (see 'cparse_attribute'). */
		 swig4ada_asm_name++;         /* swig4ada: and see 'cparse_asm_label'. */
	       } declarator cpp_const initializer c_decl_tail[in] {
		 $$ = new_node("cdecl");
		 $declarator.type = swig4ada_qualified_declarator($declarator.type, &$cpp_const.qualifier, &$cpp_const.refqualifier);     /* swig4ada */
		 Setattr($$,"refqualifier",$cpp_const.refqualifier);
		 Setattr($$,"name",$declarator.id);
		 Setattr($$,"decl",$declarator.type);
		 Setattr($$,"parms",swig4ada_address_the_variable_lengths($declarator.type, $declarator.parms));     /* swig4ada */
		 Setattr($$,"value",$initializer.val);
		 swig4ada_take_value_in_braces($$, $in);     /* swig4ada */
		 if ($initializer.stringval) Setattr($$, "stringval", $initializer.stringval);
		 if ($initializer.numval) Setattr($$, "numval", $initializer.numval);
		 Setattr($$,"throws",$cpp_const.throws);
		 Setattr($$,"throw",$cpp_const.throwf);
		 Setattr($$,"noexcept",$cpp_const.nexcept);
		 Setattr($$,"final",$cpp_const.final);
		 if ($initializer.bitfield) {
		   Setattr($$,"bitfield", $initializer.bitfield);
		 }
		 if (!$in) {
		   if (Len(scanner_ccode)) {
		     String *code = Copy(scanner_ccode);
		     Setattr($$,"code",code);
		     Delete(code);
		   }
		 } else {
		   set_nextSibling($$, $in);
		 }
	       }
               | COMMA COLON expr c_decl_tail[in] {     /* swig4ada: a bit-field with no name (see 'swig4ada_less_unnamed_bits'). */
		 $$ = new_node("ada:bits");
		 Setattr($$,"bitfield",$expr.val);
		 set_nextSibling($$, $in);
	       }
               | LBRACE {
		 if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
		 cparse_end_of_braces();     /* swig4ada: upstream's rule ends with the closing brace. */
	       } c_decl_after_braces {
		 $$ = $c_decl_after_braces;
	       }
               | error {
		   $$ = 0;
		   if (yychar == RPAREN) {
		       Swig_error(cparse_file, cparse_line, "Unexpected closing parenthesis (')').\n");
		   } else {
		       Swig_error(cparse_file, cparse_line, "Syntax error - possibly a missing semicolon (';').\n");
		   }
		   Exit(EXIT_FAILURE);
               }
              ;

/* swig4ada: what follows a body, or a value in braces ('int a {1}, b {2};', where the comma was a syntax error). The text of the
   value is handed to the declarator which it is of by the node of the next. */
c_decl_after_braces : END_OF_BRACES {
		 $$ = 0;
	       }
	       | BRACES_AND_MORE <str>{
		 $$ = Copy(scanner_ccode);
		 Clear(scanner_ccode);
	       }[braces] COMMA {
		 swig4ada_typedef_name++;
		 swig4ada_asm_name++;
	       } declarator cpp_const initializer c_decl_tail[in] {
		 $$ = new_node("cdecl");
		 $declarator.type = swig4ada_qualified_declarator($declarator.type, &$cpp_const.qualifier, &$cpp_const.refqualifier);     /* swig4ada */
		 Setattr($$,"refqualifier",$cpp_const.refqualifier);
		 Setattr($$,"name",$declarator.id);
		 Setattr($$,"decl",$declarator.type);
		 Setattr($$,"parms",swig4ada_address_the_variable_lengths($declarator.type, $declarator.parms));     /* swig4ada */
		 Setattr($$,"value",$initializer.val);
		 swig4ada_take_value_in_braces($$, $in);     /* swig4ada */
		 if ($initializer.stringval) Setattr($$, "stringval", $initializer.stringval);
		 if ($initializer.numval) Setattr($$, "numval", $initializer.numval);
		 Setattr($$,"throws",$cpp_const.throws);
		 Setattr($$,"throw",$cpp_const.throwf);
		 Setattr($$,"noexcept",$cpp_const.nexcept);
		 Setattr($$,"final",$cpp_const.final);
		 if ($initializer.bitfield) {
		   Setattr($$,"bitfield", $initializer.bitfield);
		 }
		 if (!$in) {
		   if (Len(scanner_ccode)) {
		     String *code = Copy(scanner_ccode);
		     Setattr($$,"code",code);
		     Delete(code);
		   }
		 } else {
		   set_nextSibling($$, $in);
		 }
		 Setattr($$,"ada:braces",$braces);
	       }
	       ;

/* swig4ada: the value of a variable in round brackets ('const int size (10);', 'T x ((y));'), which was a syntax error. One which
   is of more than one part is of a class, and is not kept. */
value_in_brackets : expr RPAREN
	      | error {
		$$ = default_dtype;
		$$.type = T_UNKNOWN;
		if (yychar != COMMA)
		  $$.val = Copy($<str>-1);     /* An expression which the grammar has not, by its text. */
		if (skip_to_bracket_depth($<intvalue>0) < 0) Exit(EXIT_FAILURE);
		yyclearin;
		yyerrok;
	      }
	      ;

initializer   : def_args
	      | VALUE_LPAREN <str>{
		$$ = get_raw_text_balanced('(', ')');
		if (!$$) {
		  Swig_error(cparse_file, cparse_line, "Missing ')'. Reached end of input.\n");
		  Exit(EXIT_FAILURE);
		}
		swig4ada_part_the_brackets($$);
	      }[text] <intvalue>{
		$$ = bracket_depth();
	      } value_in_brackets {
		$$ = $value_in_brackets;
		Delete($text);
	      }
	      | COLON expr {
		$$ = default_dtype;
		$$.bitfield = $expr.val;
	      }
	      | COLON expr[width] EQUAL expr[value] {     /* swig4ada: a bit-field with an initial value, of C++20 ('bool on : 1 = false;'). */
		$$ = $value;
		$$.bitfield = $width.val;
	      }
              ;

/* swig4ada: the type which follows the arrow of a function ('auto data () const -> const char*;'). It is a type with
   what a declarator with no name adds to one: pointers, a reference, and within brackets whatever such a declarator
   may be. Upstream has the few forms of 'cpp_alternate_rettype' alone (a name, a reference to one, a type of the
   language, an enumeration), and every other was a syntax error, which ended the run: a pointer above all, a
   qualifier, and the keyword of a class.

   It is not 'abstract_declarator', which may begin with a name, for a pointer to a member ('C::*'): 'final' and
   'override', which may follow the type, are names to the grammar, and would be taken for the start of one. A
   pointer to a member is read within brackets. */
cpp_trailing_rettype : type {
		$$ = $type;
	      }
	      | type cpp_trailing_declarator {
		$$ = $type;
		collapse_references($$, $cpp_trailing_declarator);
		SwigType_push($$, $cpp_trailing_declarator);
		Delete($cpp_trailing_declarator);
	      }
	      ;

cpp_trailing_declarator : pointer {
		$$ = $pointer;
	      }
	      | pointer AND {
		$$ = $pointer;
		SwigType_add_reference($$);
	      }
	      | pointer LAND {
		$$ = $pointer;
		SwigType_add_rvalue_reference($$);
	      }
	      | AND {
		$$ = NewStringEmpty();
		SwigType_add_reference($$);
	      }
	      | LAND {
		$$ = NewStringEmpty();
		SwigType_add_rvalue_reference($$);
	      }
	      | direct_abstract_declarator {
		$$ = $direct_abstract_declarator.type;
	      }
	      | pointer direct_abstract_declarator {
		$$ = $pointer;
		SwigType_push($$, $direct_abstract_declarator.type);
		Delete($direct_abstract_declarator.type);
	      }
	      ;

/* ------------------------------------------------------------
   Lambda functions and expressions, such as:
   auto myFunc = [] { return something; };
   auto myFunc = [](int x, int y) { return x+y; };
   auto myFunc = [](int x, int y) -> int { return x+y; };
   auto myFunc = [](int x, int y) throw() -> int { return x+y; };
   auto six = [](int x, int y) { return x+y; }(4, 2);
   ------------------------------------------------------------ */
cpp_lambda_decl : storage_class auto_type declarator EQUAL lambda_introducer lambda_template requires_clause_opt LPAREN parms RPAREN lambda_constexpr cpp_const lambda_body lambda_tail {
		  $$ = new_node("lambda");
		  Setattr($$,"name",$declarator.id);
		  Delete($storage_class);
		  add_symbols($$);
	        }
                | storage_class auto_type declarator EQUAL lambda_introducer lambda_template requires_clause_opt LPAREN parms RPAREN lambda_constexpr cpp_const ARROW type requires_clause_opt lambda_body lambda_tail {
		  $$ = new_node("lambda");
		  Setattr($$,"name",$declarator.id);
		  Delete($storage_class);
		  add_symbols($$);
		}
                | storage_class auto_type declarator EQUAL lambda_introducer lambda_template requires_clause_opt lambda_body lambda_tail {
		  $$ = new_node("lambda");
		  Setattr($$,"name",$declarator.id);
		  Delete($storage_class);
		  add_symbols($$);
		}
                ;

lambda_constexpr : CONSTEXPR     /* swig4ada: '[] (int a) constexpr { ... }'. The scanner passes 'mutable' over. */
		| CONSTEVAL
		| %empty
		;

lambda_introducer : LBRACKET {
		  if (skip_balanced('[',']') < 0) Exit(EXIT_FAILURE);
	        }
		;

lambda_template : LESSTHAN {
		  if (skip_balanced('<','>') < 0) Exit(EXIT_FAILURE);
		}
		| %empty
		;

lambda_body : LBRACE {
		  if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
		}

lambda_tail :	SEMI
		| LPAREN {
		  if (skip_balanced('(',')') < 0) Exit(EXIT_FAILURE);
		} SEMI {
		}
		;

/* ------------------------------------------------------------
   enum
   or
   enum class
   ------------------------------------------------------------ */

c_enum_key : ENUM {
		   $$ = "enum";
	      }
	      | ENUM CLASS {
		   $$ = "enum class";
	      }
	      | ENUM STRUCT {
		   $$ = "enum struct";
	      }
	      ;

/* ------------------------------------------------------------
   base enum type (eg. unsigned short)
   ------------------------------------------------------------ */

c_enum_inherit : COLON type_right {
                   $$ = $type_right;
              }
              | %empty { $$ = 0; }
              ;
/* ------------------------------------------------------------
   enum [class] Name;
   enum [class] Name [: base_type];
   ------------------------------------------------------------ */

c_enum_forward_decl : storage_class c_enum_key ename c_enum_inherit SEMI {
		   SwigType *ty = 0;
		   int scopedenum = $ename && !Equal($c_enum_key, "enum");
		   $$ = new_node("enumforward");
		   ty = NewStringf("enum %s", $ename);
		   Setattr($$,"enumkey",$c_enum_key);
		   if (scopedenum)
		     SetFlag($$, "scopedenum");
		   Setattr($$,"name",$ename);
		   Setattr($$, "enumbase", $c_enum_inherit);
		   Setattr($$,"type",ty);
		   Setattr($$,"sym:weak", "1");
		   Delete($storage_class);
		   swig4ada_take_enum_packing(0);     /* swig4ada: none is kept for a later enumeration. */
		   add_symbols($$);
	      }
              ;

/* swig4ada: the closing brace of an enumeration, which an attribute may follow. It is reduced before the token
   after the brace is read, as it is all that may follow the brace. */
enum_closed : %empty {
		   swig4ada_closed_enum = 1;
		   swig4ada_in_enum_body = 0;
	      }
	      ;

/* swig4ada: the opening brace of an enumeration: see 'swig4ada_in_enum_body'. */
enum_opened : %empty {
		   swig4ada_in_enum_body = 1;
	      }
	      ;

/* ------------------------------------------------------------
   enum [class] Name [: base_type] { ... };
   or
   enum [class] Name [: base_type] { ... } MyEnum [= ...];
 * ------------------------------------------------------------ */

c_enum_decl :  storage_class c_enum_key ename c_enum_inherit LBRACE enum_opened enumlist RBRACE enum_closed SEMI {
		  SwigType *ty = 0;
		  int scopedenum = $ename && !Equal($c_enum_key, "enum");
		  $$ = new_enum_node($c_enum_inherit);
		  swig4ada_take_enum_packing($$);     /* swig4ada */
		  ty = NewStringf("enum %s", $ename);
		  Setattr($$,"enumkey",$c_enum_key);
		  if (scopedenum)
		    SetFlag($$, "scopedenum");
		  Setattr($$,"name",$ename);
		  Setattr($$,"type",ty);
		  appendChild($$,$enumlist);
		  add_symbols($$);      /* Add to tag space */

		  if (scopedenum) {
		    Swig_symbol_newscope();
		    Swig_symbol_setscopename($ename);
		    Delete(Namespaceprefix);
		    Namespaceprefix = Swig_symbol_qualifiedscopename(0);
		  }

		  add_symbols($enumlist);      /* Add enum values to appropriate enum or enum class scope */

		  if (scopedenum) {
		    Setattr($$,"symtab", Swig_symbol_popscope());
		    Delete(Namespaceprefix);
		    Namespaceprefix = Swig_symbol_qualifiedscopename(0);
		  }
		  swig4ada_take_enum_body_constants($$, $enumlist);     /* swig4ada */
		  Delete($storage_class);
               }
	       | storage_class c_enum_key ename c_enum_inherit LBRACE enum_opened enumlist RBRACE enum_closed storage_after_definition declarator cpp_const initializer c_decl_tail {
		 if ($storage_after_definition) $storage_class = $storage_after_definition;     /* swig4ada */
		 Node *n;
		 SwigType *ty = 0;
		 String   *unnamed = 0;
		 int       unnamedinstance = 0;
		 int scopedenum = $ename && !Equal($c_enum_key, "enum");
		 /* swig4ada: the declarator which names the enumeration, where upstream takes the first. */
		 String   *named_by = swig4ada_name_of_a_typedef_enum($storage_class, $declarator.id, $declarator.type, $c_decl_tail);

		 $$ = new_enum_node($c_enum_inherit);
		 swig4ada_take_enum_packing($$);     /* swig4ada */
		 Setattr($$,"enumkey",$c_enum_key);
		 if (scopedenum)
		   SetFlag($$, "scopedenum");
		 if ($ename) {
		   Setattr($$,"name",$ename);
		   ty = NewStringf("enum %s", $ename);
		   if (GetFlag($$, "ada:const")) {
		     /* swig4ada: a qualifier stood beside the definition (see 'cparse_qualifier'). */
		     Delete(ty);
		     ty = NewStringf("q(const).enum %s", $ename);
		     Delattr($$, "ada:const");
		   }
		 } else if ($declarator.id) {
		   unnamed = make_unnamed();
		   ty = NewStringf("enum %s", unnamed);
		   Setattr($$,"unnamed",unnamed);
                   /* name is not set for unnamed enum instances, e.g. enum { foo } Instance; */
		   if ($storage_class && Cmp($storage_class,"typedef") == 0) {
		     if (named_by)	/* swig4ada: none where each declarator is a pointer or an array: it has no name then. */
		       Setattr($$,"name",named_by);
                   } else {
                     unnamedinstance = 1;
                   }
		   Setattr($$,"storage",$storage_class);
		 }
		 if (named_by) {	/* swig4ada (upstream: 'if ($declarator.id && Cmp($storage_class,"typedef") == 0)', and the first declarator). */
		   Setattr($$,"tdname",named_by);
                   Setattr($$,"allows_typedef","1");
                 }
		 appendChild($$,$enumlist);
		 n = new_node("cdecl");
		 Setattr(n,"type",ty);
		 Setattr(n,"name",$declarator.id);
		 Setattr(n,"storage",$storage_class);
		 Setattr(n,"decl",$declarator.type);
		 Setattr(n,"parms",$declarator.parms);
		 Setattr(n,"unnamed",unnamed);
		 /* swig4ada: what follows the first declarator, which upstream drops ('enum kind { A, B } is_a : 2;' took an int). */
		 if ($initializer.bitfield) Setattr(n, "bitfield", $initializer.bitfield);
		 $c_decl_tail = swig4ada_less_unnamed_bits($c_decl_tail, ty, 0);

                 if (unnamedinstance) {
		   SwigType *cty = NewString("enum ");
		   Setattr($$,"type",cty);
		   SetFlag($$,"unnamedinstance");
		   SetFlag(n,"unnamedinstance");
		   Delete(cty);
                 }
		 if ($c_decl_tail) {
		   Node *p = $c_decl_tail;
		   set_nextSibling(n,p);
		   while (p) {
		     SwigType *cty = Copy(ty);
		     Setattr(p,"type",cty);
		     Setattr(p,"unnamed",unnamed);
		     Setattr(p,"storage",$storage_class);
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
                 if (named_by && $ename) {	/* swig4ada (upstream: the first declarator, whatever it declares). */
		   String *name = NewString(named_by);
                   Setattr($$, "parser:makename", name);
		   Delete(name);
                 }

		 add_symbols($$);       /* Add enum to tag space */
		 set_nextSibling($$,n);
		 Delete(n);

		 if (scopedenum) {
		   Swig_symbol_newscope();
		   Swig_symbol_setscopename($ename);
		   Delete(Namespaceprefix);
		   Namespaceprefix = Swig_symbol_qualifiedscopename(0);
		 }

		 add_symbols($enumlist);      /* Add enum values to appropriate enum or enum class scope */

		 if (scopedenum) {
		   Setattr($$,"symtab", Swig_symbol_popscope());
		   Delete(Namespaceprefix);
		   Namespaceprefix = Swig_symbol_qualifiedscopename(0);
		 }

	         add_symbols(n);
		 swig4ada_take_enum_body_constants($$, $enumlist);     /* swig4ada */
		 Delete($storage_class);
		 Delete(unnamed);
		 Delete(named_by);	/* swig4ada */
	       }
               ;

c_constructor_decl : storage_class type LPAREN parms RPAREN ctor_end {
                   /* This is a sick hack.  If the ctor_end has parameters,
                      and the parms parameter only has 1 parameter, this
                      could be a declaration of the form:

                         type (id)(parms)

			 Otherwise it's an error. */
                    int err = 0;
                    $$ = 0;

		    if ((ParmList_len($parms) == 1) && (!Swig_scopename_check($type))) {
		      SwigType *ty = Getattr($parms,"type");
		      String *name = Getattr($parms,"name");
		      err = 1;
		      if (!name) {
			$$ = new_node("cdecl");
			Setattr($$,"type",$type);
			Setattr($$,"storage",$storage_class);
			Setattr($$,"name",ty);

			if ($ctor_end.have_parms) {
			  SwigType *decl = NewStringEmpty();
			  SwigType_add_function(decl,$ctor_end.parms);
			  Setattr($$,"decl",decl);
			  Setattr($$,"parms",$ctor_end.parms);
			  if (Len(scanner_ccode)) {
			    String *code = Copy(scanner_ccode);
			    Setattr($$,"code",code);
			    Delete(code);
			  }
			}
			if ($ctor_end.defarg)
			  Setattr($$, "value", $ctor_end.defarg);
			if ($ctor_end.stringdefarg)
			  Setattr($$, "stringval", $ctor_end.stringdefarg);
			if ($ctor_end.numdefarg)
			  Setattr($$, "numval", $ctor_end.numdefarg);
			Setattr($$,"throws",$ctor_end.throws);
			Setattr($$,"throw",$ctor_end.throwf);
			Setattr($$,"noexcept",$ctor_end.nexcept);
			Setattr($$,"final",$ctor_end.final);
			err = 0;
		      }
		    }
		    Delete($storage_class);
		    if (err) {
		      Swig_error(cparse_file,cparse_line,"Syntax error in input(2).\n");
		      Exit(EXIT_FAILURE);
		    }
                }
                ;

/* C++17 deduction-guide ([temp.deduct.guide]).  A user-defined deduction guide for class template
 * argument deduction, e.g. 'Box(T) -> Box<T>;' or, when itself generic, written under a template
 * head: 'template<typename T> Box(T) -> Box<T>;'.  A deduction guide is not a function, has no
 * body and emits no symbol - it only steers argument deduction at compile time - so there is
 * nothing for SWIG to wrap.  Parse it and discard it.  The optional 'explicit' specifier is
 * absorbed by storage_class and the C++20 trailing requires-clause by requires_clause_opt. */
deduction_guide : storage_class type LPAREN parms RPAREN ARROW type requires_clause_opt SEMI {
                    $$ = 0;
                    Delete($storage_class);
                }
                ;

/* ======================================================================
 *                       C++ Support
 * ====================================================================== */

cpp_declaration : cpp_class_decl
                | cpp_forward_class_decl
                | cpp_template_decl
                | cpp_using_decl
                | cpp_namespace_decl
                | cpp_catch_decl
                ;


/* A simple class/struct/union definition */

/* Note that class_virt_specifier_opt for supporting final classes introduces one shift-reduce conflict
   with C style variable declarations, such as: struct X final; */

cpp_class_decl: storage_class cpptype idcolon class_virt_specifier_opt inherit LBRACE <node>{
                   String *prefix;
                   List *bases = 0;
		   Node *scope = 0;
		   int errored_flag = 0;
		   String *code;
		   $$ = new_node("class");
		   Setattr($$,"kind",$cpptype);
		   if ($class_virt_specifier_opt)
		     SetFlag($$,"final");     /* swig4ada: a class which is marked 'final' says so, as a member function does. Upstream drops the word. */
		   if ($inherit) {
		     Setattr($$,"baselist", Getattr($inherit,"public"));
		     Setattr($$,"protectedbaselist", Getattr($inherit,"protected"));
		     Setattr($$,"privatebaselist", Getattr($inherit,"private"));
		     Setattr($$,"virtualbaselist", Getattr($inherit,"virtual"));     /* swig4ada */
		   }
		   Setattr($$,"allows_typedef","1");
		   if (virtual_base_seen)
		     SetFlag($$, "has_virtual_base");
		   virtual_base_seen = 0;

		   /* Temporary unofficial symtab for use until add_symbols() adds "sym:symtab" */
		   Setattr($$, "unofficial:symtab", Swig_symbol_current());
		  
		   /* If the class name is qualified.  We need to create or lookup namespace/scope entries */
		   scope = resolve_create_node_scope($idcolon, 1, &errored_flag);
		   /* save nscope_inner to the class - it may be overwritten in nested classes*/
		   Setattr($$, "nested:innerscope", nscope_inner);
		   Setattr($$, "nested:nscope", nscope);
		   Setfile(scope,cparse_file);
		   Setline(scope,cparse_line);
		   Setattr($$, "name", scope);

		   if (currentOuterClass) {
		     SetFlag($$, "nested");
		     Setattr($$, "nested:outer", currentOuterClass);
		     set_access_mode($$);
		   }
		   Swig_features_get(Swig_cparse_features(), Namespaceprefix, Getattr($$, "name"), 0, $$);
		   /* save yyrename to the class attribute, to be used later in add_symbols()*/
		   Setattr($$, "class_rename", make_name($$, scope, 0));
		   Setattr($$, "Classprefix", scope);
		   Classprefix = NewString(scope);
		   /* Deal with inheritance  */
		   if ($inherit)
		     bases = Swig_make_inherit_list(scope, Getattr($inherit, "public"), Namespaceprefix);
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
                   if (Strcmp($cpptype, "class") == 0) {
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
		   currentOuterClass = $$;
		   swig4ada_open_class($$);     /* swig4ada */
		   if (cparse_cplusplusout) {
		     /* save the structure declaration to declare it in global scope for C++ to see */
		     code = get_raw_text_balanced('{', '}');
		     Setattr($$, "code", code);
		     Delete(code);
		   }
               }[node] cpp_members RBRACE {
		   swig4ada_close_class();     /* swig4ada: the packing which holds at the closing brace. */
               } storage_after_definition cpp_opt_declarators {
		   Node *p;
		   SwigType *ty;
		   Symtab *cscope;
		   Node *am = 0;
		   String *scpname = 0;
		   if ($storage_after_definition) $storage_class = $storage_after_definition;     /* swig4ada */
		   $$ = currentOuterClass;
		   swig4ada_take_typedef_alignment_of_class($$, 0);     /* swig4ada */
		   currentOuterClass = Getattr($$, "nested:outer");
		   nscope_inner = Getattr($$, "nested:innerscope");
		   nscope = Getattr($$, "nested:nscope");
		   Delattr($$, "nested:innerscope");
		   Delattr($$, "nested:nscope");
		   if (nscope_inner && Strcmp(nodeType(nscope_inner), "class") == 0) { /* actual parent class for this class */
		     Node* forward_declaration = Swig_symbol_clookup_no_inherit(Getattr($$,"name"), Getattr(nscope_inner, "symtab"));
		     if (forward_declaration) {
		       Setattr($$, "access", Getattr(forward_declaration, "access"));
		     }
		     Setattr($$, "nested:outer", nscope_inner);
		     SetFlag($$, "nested");
                   }
		   if (!currentOuterClass)
		     inclass = 0;
		   cscope = Getattr($$, "unofficial:symtab");
		   Delattr($$, "unofficial:symtab");
		   
		   /* Check for pure-abstract class */
		   Setattr($$,"abstracts", pure_abstracts($cpp_members));
		   
		   /* This bit of code merges in a previously defined %extend directive (if any) */
		   {
		     String *clsname = Swig_symbol_qualifiedscopename(0);
		     am = Getattr(Swig_extend_hash(), clsname);
		     if (am) {
		       Swig_extend_merge($$, am);
		       Delattr(Swig_extend_hash(), clsname);
		     }
		     Delete(clsname);
		   }
		   if (!classes) classes = NewHash();
		   scpname = Swig_symbol_qualifiedscopename(0);
		   Setattr(classes, scpname, $$);

		   appendChild($$, $cpp_members);
		   
		   if (am) 
		     Swig_extend_append_previous($$, am);

		   p = $cpp_opt_declarators;
		   if (p && !nscope_inner) {
		     /* swig4ada: in C the members which a nested structure with a name declares ('struct W { int a; } w;')
			were made children of the outer class here, at once, and so ahead of the members which were read
			before them, which are its children only once it is closed: they are handed on as the value of the
			rule, below, and take their place among the members, and their number. */
		     if (cparse_cplusplus || !currentOuterClass)
		      appendSibling($$, p);
		   }
		   
		   if (nscope_inner) {
		     ty = NewString(scpname); /* if the class is declared out of scope, let the declarator use fully qualified type*/
		   } else if (cparse_cplusplus && !cparse_externc) {
		     ty = NewString(Getattr($node, "name"));
		   } else {
		     ty = NewStringf("%s %s", $cpptype, Getattr($node, "name"));
		   }
		   if (GetFlag($$, "ada:const")) {
		     /* swig4ada: a qualifier stood beside the definition (see 'cparse_qualifier'). */
		     SwigType *constant = NewStringf("q(const).%s", ty);
		     Delete(ty);
		     ty = constant;
		     Delattr($$, "ada:const");
		   }
		   while (p) {
		     Setattr(p, "storage", $storage_class);
		     Setattr(p, "type" ,ty);
		     if (!cparse_cplusplus && currentOuterClass && (!Getattr(currentOuterClass, "name"))) {
		       SetFlag(p, "hasconsttype");
		     }
		     p = nextSibling(p);
		   }
		   if ($cpp_opt_declarators && Cmp($storage_class,"typedef") == 0)
		     add_typedef_name($$, $cpp_opt_declarators, Getattr($node, "name"), cscope, scpname);
		   Delete(scpname);

		   if (cplus_mode != CPLUS_PUBLIC) {
		   /* we 'open' the class at the end, to allow %template
		      to add new members */
		     Node *pa = new_node("access");
		     Setattr(pa, "kind", "public");
		     cplus_mode = CPLUS_PUBLIC;
		     appendChild($$, pa);
		     Delete(pa);
		   }
		   if (currentOuterClass)
		     restore_access_mode($$);
		   Setattr($$, "symtab", Swig_symbol_popscope());
		   Classprefix = Getattr($$, "Classprefix");
		   Delattr($$, "Classprefix");
		   Delete(Namespaceprefix);
		   Namespaceprefix = Swig_symbol_qualifiedscopename(0);
		   if (cplus_mode == CPLUS_PRIVATE && !cparse_keep_private_nested) {     /* swig4ada: unless it is kept. */
		     $$ = 0; /* skip private nested classes */
		   } else if (cparse_cplusplus && currentOuterClass && ignore_nested_classes && !GetFlag($$, "feature:flatnested")) {
		     /* Nested classes are not supported by this target language. Keep the fully parsed
		        class node but mark it to be ignored, rather than discarding it and substituting a
		        forward class declaration. This leaves the real class (with its symbol table and
		        members) available for name resolution while suppressing its wrapping. */
		     yyrename = Copy(Getattr($$, "class_rename"));
		     add_symbols($$);
		     add_symbols($cpp_opt_declarators);
		     Delattr($$, "class_rename");
		     /* add_symbols() above applies any %ignore the user requested. */
		     {
		       int user_ignored = GetFlag($$, "feature:ignore");
		       /* Warn only if not already being ignored and this is the outermost unsupported nesting level. */
		       if (!user_ignored && (!currentOuterClass || !GetFlag(currentOuterClass, "nested"))) {
		         SWIG_WARN_NODE_BEGIN($$);
		         Swig_warning(WARN_PARSE_NAMED_NESTED_CLASS, cparse_file, cparse_line, "Nested %s not currently supported (%s ignored)\n", $cpptype, SwigType_namestr(Getattr($node, "name")));
		         SWIG_WARN_NODE_END($$);
		       }
		       SetFlag($$, "feature:ignore");
		       /* Mark as auto-ignored (not via the user's %ignore) so that a %template attempt on a
		          nested template class can still be reported as unusable (Warning 331). */
		       if (!user_ignored)
		         SetFlag($$, "nested:ignore");
		       /* Apply the same flags to all members so a member (eg a nested enum) used in a wrapped
		          signature is ignored consistently, as it was when this class was a forward declaration. */
		       mark_nested_ignore($$, !user_ignored);
		     }
		   } else if (nscope_inner) {
		     /* this is tricky */
		     /* we add the declaration in the original namespace */
		     if (Strcmp(nodeType(nscope_inner), "class") == 0 && cparse_cplusplus && ignore_nested_classes && !GetFlag($$, "feature:flatnested"))
		       $$ = nested_forward_declaration($storage_class, $cpptype, Getattr($node, "name"), Copy(Getattr($node, "name")), $cpp_opt_declarators);
		     appendChild(nscope_inner, $$);
		     Swig_symbol_setscope(Getattr(nscope_inner, "symtab"));
		     Delete(Namespaceprefix);
		     Namespaceprefix = Swig_symbol_qualifiedscopename(0);
		     yyrename = Copy(Getattr($$, "class_rename"));
		     add_symbols($$);
		     Delattr($$, "class_rename");
		     /* but the variable definition in the current scope */
		     Swig_symbol_setscope(cscope);
		     Delete(Namespaceprefix);
		     Namespaceprefix = Swig_symbol_qualifiedscopename(0);
		     add_symbols($cpp_opt_declarators);
		     if (nscope) {
		       $$ = nscope; /* here we return recreated namespace tower instead of the class itself */
		       if ($cpp_opt_declarators) {
			 appendSibling($$, $cpp_opt_declarators);
		       }
		     } else if (!SwigType_istemplate(ty) && template_parameters == 0) { /* for template we need the class itself */
		       $$ = $cpp_opt_declarators;
		     }
		   } else {
		     Delete(yyrename);
		     yyrename = 0;
		     if (!cparse_cplusplus && currentOuterClass) { /* nested C structs go into global scope*/
		       Node *outer = currentOuterClass;
		       while (Getattr(outer, "nested:outer"))
			 outer = Getattr(outer, "nested:outer");
		       appendSibling(outer, $$);
		       Swig_symbol_setscope(cscope); /* declaration goes in the parent scope */
		       add_symbols($cpp_opt_declarators);
		       set_scope_to_global();
		       Delete(Namespaceprefix);
		       Namespaceprefix = Swig_symbol_qualifiedscopename(0);
		       yyrename = Copy(Getattr($$, "class_rename"));
		       add_symbols($$);
		       if (!cparse_cplusplusout)
			 Delattr($$, "nested:outer");
		       Delattr($$, "class_rename");
		       $$ = $cpp_opt_declarators;     /* swig4ada: where upstream hands nothing on (see above). */
		     } else {
		       yyrename = Copy(Getattr($$, "class_rename"));
		       add_symbols($$);
		       add_symbols($cpp_opt_declarators);
		       Delattr($$, "class_rename");
		     }
		   }
		   Delete(ty);
		   Swig_symbol_setscope(cscope);
		   Delete(Namespaceprefix);
		   Namespaceprefix = Swig_symbol_qualifiedscopename(0);
		   Classprefix = currentOuterClass ? Getattr(currentOuterClass, "Classprefix") : 0;
		   Delete($storage_class);
	       }

/* An unnamed struct, possibly with a typedef */

             | storage_class cpptype inherit LBRACE <node>{
	       String *unnamed;
	       String *code;
	       unnamed = make_unnamed();
	       $$ = new_node("class");
	       Setattr($$,"kind",$cpptype);
	       if ($inherit) {
		 Setattr($$,"baselist", Getattr($inherit,"public"));
		 Setattr($$,"protectedbaselist", Getattr($inherit,"protected"));
		 Setattr($$,"privatebaselist", Getattr($inherit,"private"));
		 Setattr($$,"virtualbaselist", Getattr($inherit,"virtual"));     /* swig4ada */
	       }
	       Setattr($$,"storage",$storage_class);
	       Setattr($$,"unnamed",unnamed);
	       Setattr($$,"allows_typedef","1");
	       if (virtual_base_seen)
		 SetFlag($$, "has_virtual_base");
	       virtual_base_seen = 0;

	       /* Temporary unofficial symtab for use until add_symbols() adds "sym:symtab" */
	       Setattr($$, "unofficial:symtab", Swig_symbol_current());

	       if (currentOuterClass) {
		 SetFlag($$, "nested");
		 Setattr($$, "nested:outer", currentOuterClass);
		 set_access_mode($$);
	       }
	       Swig_features_get(Swig_cparse_features(), Namespaceprefix, 0, 0, $$);
	       /* save yyrename to the class attribute, to be used later in add_symbols()*/
	       Setattr($$, "class_rename", make_name($$,0,0));
	       if (Strcmp($cpptype, "class") == 0) {
		 cplus_mode = CPLUS_PRIVATE;
	       } else {
		 cplus_mode = CPLUS_PUBLIC;
	       }
	       Swig_symbol_newscope();
	       cparse_start_line = cparse_line;
	       currentOuterClass = $$;
	       swig4ada_open_class($$);     /* swig4ada */
	       inclass = 1;
	       Classprefix = 0;
	       Delete(Namespaceprefix);
	       Namespaceprefix = Swig_symbol_qualifiedscopename(0);
	       /* save the structure declaration to make a typedef for it later*/
	       code = get_raw_text_balanced('{', '}');
	       Setattr($$, "code", code);
	       Delete(code);
	     }[node] cpp_members RBRACE {
	       swig4ada_close_class();     /* swig4ada: the packing which holds at the closing brace. */
	     } storage_after_definition cpp_opt_declarators {
	       String *unnamed;
               List *bases = 0;
	       String *name = 0;
	       Node *n;
	       Symtab *cscope;
	       Classprefix = 0;
	       (void)$node;
	       if ($storage_after_definition) $storage_class = $storage_after_definition;     /* swig4ada */
	       $$ = currentOuterClass;
	       swig4ada_take_typedef_alignment_of_class($$, 1);     /* swig4ada: the class has no name of its own. */
	       currentOuterClass = Getattr($$, "nested:outer");
	       if (!currentOuterClass)
		 inclass = 0;
	       else
		 restore_access_mode($$);

	       cscope = Getattr($$, "unofficial:symtab");
	       Delattr($$, "unofficial:symtab");

	       unnamed = Getattr($$,"unnamed");
               /* Check for pure-abstract class */
	       Setattr($$,"abstracts", pure_abstracts($cpp_members));
	       n = $cpp_opt_declarators;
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
			 && (!(GetFlag($$, "feature:flatnested") || cparse_keep_unnamed_nested) || !($storage_class && Equal($storage_class, "typedef")))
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
		   Setattr($$, "unnamed_nested:members", declared);
		   Setattr($$, "unnamed_nested:line", line);
		   SetInt($$, "unnamed_nested:member", swig4ada_next_member());     /* swig4ada: its place among the members. */
		   SetInt($$, "unnamed_nested:number", swig4ada_next_unnamed());
		   if ($storage_class && Strstr($storage_class, "static"))
		     SetFlag($$, "unnamed_nested:static");     /* swig4ada: no object of the outer class holds its members. */
		   Setattr($$, "symtab", Swig_symbol_current());     /* swig4ada: its scope, in which a class within it seeks the types of its members. */
		   Delete(declared);
		   Delete(line);
		   appendChild($$, $cpp_members);
		   if (!cparse_cplusplus)
		     swig4ada_keep_unnamed_members($$);     /* swig4ada: those within it which a member declares. */
		   enumerations = swig4ada_enumerations_of($$, cscope);
		   Append(kept, $$);
		 }
		 name = n ? Copy(Getattr(n, "name")) : 0;
		 $$ = nested_forward_declaration($storage_class, $cpptype, 0, name, n);
		 if (enumerations) {
		   Swig_symbol_setscope(cscope);
		   Delete(Namespaceprefix);
		   Namespaceprefix = Swig_symbol_qualifiedscopename(0);
		   add_symbols(enumerations);
		   if ($$)
		     appendSibling($$, enumerations);
		   else
		     $$ = enumerations;
		 }
	       } else if (n) {
	         appendSibling($$,n);
		 /* If a proper typedef name was given, we'll use it to set the scope name */
		 name = try_to_find_a_name_for_unnamed_structure($storage_class, n);
		 if (name) {
		   String *scpname = 0;
		   SwigType *ty;
		   Setattr($$,"tdname",name);
		   Setattr($$,"name",name);
		   Swig_symbol_setscopename(name);
		   if ($inherit)
		     bases = Swig_make_inherit_list(name,Getattr($inherit,"public"),Namespaceprefix);
		   Swig_inherit_base_symbols(bases);

		     /* If a proper name was given, we use that as the typedef, not unnamed */
		   Clear(unnamed);
		   Append(unnamed, name);
		   if (cparse_cplusplus && !cparse_externc) {
		     ty = NewString(name);
		   } else {
		     ty = NewStringf("%s %s", $cpptype,name);
		   }
		   while (n) {
		     Setattr(n,"storage",$storage_class);
		     /* swig4ada: in C a further name of the structure is one of what the typedef names, which need not be what
			'struct name' is ('typedef struct { long b; } node, *node_ptr;' beside 'struct node { int a; };'). */
		     Setattr(n, "type", !cparse_cplusplus && !Equal(Getattr(n, "name"), name) ? name : ty);
		     if (!cparse_cplusplus && currentOuterClass && (!Getattr(currentOuterClass, "name"))) {
		       SetFlag(n,"hasconsttype");
		     }
		     n = nextSibling(n);
		   }
		   n = $cpp_opt_declarators;

		   /* Check for previous extensions */
		   {
		     String *clsname = Swig_symbol_qualifiedscopename(0);
		     Node *am = Getattr(Swig_extend_hash(),clsname);
		     if (am) {
		       /* Merge the extension into the symbol table */
		       Swig_extend_merge($$,am);
		       Swig_extend_append_previous($$,am);
		       Delattr(Swig_extend_hash(),clsname);
		     }
		     Delete(clsname);
		   }
		   if (!classes) classes = NewHash();
		   scpname = Swig_symbol_qualifiedscopename(0);
		   Setattr(classes,scpname,$$);
		   Delete(scpname);
		 } else { /* no suitable name was found for a struct */
		   Setattr($$, "nested:unnamed", Getattr(n, "name")); /* save the name of the first declarator for later use in name generation*/
		   if (currentOuterClass)
		     SetInt($$, "unnamed_nested:number", swig4ada_next_unnamed());     /* swig4ada */
		   while (n) { /* attach unnamed struct to the declarators, so that they would receive proper type later*/
		     Setattr(n, "nested:unnamedtype", $$);
		     Setattr(n, "storage", $storage_class);
		     n = nextSibling(n);
		   }
		   n = $cpp_opt_declarators;
		   Swig_symbol_setscopename("<unnamed>");
		 }
		 appendChild($$,$cpp_members);
		 /* Pop the scope */
		 Setattr($$,"symtab",Swig_symbol_popscope());
		 if (name) {
		   Delete(yyrename);
		   yyrename = Copy(Getattr($$, "class_rename"));
		   Delete(Namespaceprefix);
		   Namespaceprefix = Swig_symbol_qualifiedscopename(0);
		   add_symbols($$);
		   add_symbols(n);
		   Delattr($$, "class_rename");
		 } else if (swig4ada_are_nameless_pointers($storage_class, n)) {     /* swig4ada */
		   Delete(Namespaceprefix);
		   Namespaceprefix = Swig_symbol_qualifiedscopename(0);
		   Delete($$);
		   $$ = n;
		   add_symbols(n);
		 } else if (cparse_cplusplus)
		   $$ = 0; /* ignore unnamed structs for C++ */
		   Delete(unnamed);
	       } else { /* unnamed struct without declarator*/
		 Swig_symbol_popscope();
	         Delete(Namespaceprefix);
		 Namespaceprefix = Swig_symbol_qualifiedscopename(0);
		 add_symbols($cpp_members);
		 Delete($$);
		 $$ = $cpp_members; /* pass member list to outer class/namespace (instead of self)*/
	       }
	       Swig_symbol_setscope(cscope);
	       Delete(Namespaceprefix);
	       Namespaceprefix = Swig_symbol_qualifiedscopename(0);
	       Classprefix = currentOuterClass ? Getattr(currentOuterClass, "Classprefix") : 0;
	       Delete($storage_class);
              }
             ;

/* swig4ada: a storage class may follow the definition of a type ('struct S { int a; } static s;', '} typedef S_t;'), as it may
   follow the name of one. */
storage_after_definition : %empty { $$ = 0; }
		    | STATIC  { $$ = NewString("static"); }
		    | EXTERN  { $$ = NewString("extern"); }
		    | TYPEDEF { $$ = NewString("typedef"); }
		    ;

cpp_opt_declarators :  SEMI { $$ = 0; }
                    |  declarator cpp_const initializer c_decl_tail {
                        $$ = new_node("cdecl");
                        Setattr($$,"name",$declarator.id);
                        Setattr($$,"decl",$declarator.type);
                        Setattr($$,"parms",$declarator.parms);
			set_nextSibling($$, $c_decl_tail);
			/* swig4ada: an atomic class which is defined where a member of a class declares it ('_Atomic struct
			   { char a [8]; } t;'): the class which holds it is not followed (see 'cparse_atomic'). */
			if (swig4ada_atomic_seen == 2 && swig4ada_open_bodies && Len(swig4ada_open_bodies))
			  SetFlag(Getitem(swig4ada_open_bodies, Len(swig4ada_open_bodies) - 1), "ada:unfollowed");
			swig4ada_take_asm_labels($$);     /* swig4ada */
                    }
                    ;
/* ------------------------------------------------------------
   class Name;
   ------------------------------------------------------------ */

cpp_forward_class_decl : storage_class cpptype idcolon SEMI {
	      if ($storage_class && Strstr($storage_class, "friend")) {
		/* Ignore */
		note_a_friend($idcolon);	/* swig4ada */
                $$ = 0; 
	      } else {
		$$ = new_node("classforward");
		Setattr($$,"kind",$cpptype);
		Setattr($$,"name",$idcolon);
		Setattr($$,"sym:weak", "1");
		add_symbols($$);
	      }
	      Delete($storage_class);
             }
             ;

/* ------------------------------------------------------------
   template<...> decl
   ------------------------------------------------------------ */

cpp_template_decl : TEMPLATE LESSTHAN template_parms GREATERTHAN requires_clause_opt {
		    if (currentOuterClass)
		      Setattr(currentOuterClass, "template_parameters", template_parameters);
		    template_parameters = $template_parms;
		    parsing_template_declaration = 1;
		  } cpp_template_possible {
			String *tname = 0;
			int     error = 0;

			/* check if we get a namespace node with a class declaration, and retrieve the class */
			Symtab *cscope = Swig_symbol_current();
			Symtab *sti = 0;
			Node *ntop = $cpp_template_possible;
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
			  $$ = ni;
			} else {
			  $$ = $cpp_template_possible;
			}

			if ($$) tname = Getattr($$,"name");
			
			/* Check if the class is a template specialization */
			if (($$) && (Strchr(tname,'<')) && (!is_operator(tname))) {
			  /* If a specialization.  Check if defined. */
			  Node *tempn = 0;
			  {
			    String *tbase = SwigType_templateprefix(tname);
			    tempn = Swig_symbol_clookup_local(tbase,0);
			    if (!tempn || (Strcmp(nodeType(tempn),"template") != 0)) {
			      SWIG_WARN_NODE_BEGIN(tempn);
			      Swig_warning(WARN_PARSE_TEMPLATE_SP_UNDEF, Getfile($$),Getline($$),"Specialization of non-template '%s'.\n", tbase);
			      SWIG_WARN_NODE_END(tempn);
			      tempn = 0;
			      error = 1;
			    }
			    Delete(tbase);
			  }
			  Setattr($$,"specialization","1");
			  Setattr($$,"templatetype",nodeType($$));
			  set_nodeType($$,"template");
			  /* Template partial specialization */
			  if (tempn && ($template_parms) && ($$)) {
			    ParmList *primary_templateparms = Getattr(tempn, "templateparms");
			    String *targs = SwigType_templateargs(tname); /* tname contains name and specialized template parameters, for example: X<(p.T,TT)> */
			    List *tlist = SwigType_parmlist(targs);
			    int specialization_parms_len = Len(tlist);
			    /* swig4ada: a pack of the primary template takes any number of arguments, or none. Upstream counts it as one. */
			    int has_pack = ParmList_variadic_parm(primary_templateparms) != 0;
			    if (specialization_parms_len < ParmList_numrequired(primary_templateparms) - has_pack) {
			      /* swig4ada: as where a declaration of the template which gives its defaults was not read. Upstream has it an
				 error, which ended the run, where it reads a full specialization ('template <> struct X<int>') of as few. */
			      SWIG_WARN_NODE_BEGIN($$);
			      Swig_warning(WARN_PARSE_TEMPLATE_SP_UNDEF, Getfile($$), Getline($$), "Specialization '%s' has fewer arguments than the template, whose defaults are not known. Ignored.\n", SwigType_namestr(tname));
			      SWIG_WARN_NODE_END($$);
			      error = 1;
			    }
			    if (!Getattr($$,"sym:weak")) {
			      Setattr($$,"sym:typename","1");
			    }
			    Setattr($$, "primarytemplate", tempn);
			    Setattr($$, "templateparms", $template_parms);
			    Delattr($$, "specialization");
			    Setattr($$, "partialspecialization", "1");
			    
			    if (!has_pack && specialization_parms_len > ParmList_len(primary_templateparms)) {
			      Swig_error(Getfile($$), Getline($$), "Template partial specialization has more arguments than primary template %d %d.\n", specialization_parms_len, ParmList_len(primary_templateparms));
			      
			    } else if (!error) {
			      /* Create a specialized name with template parameters replaced with $ variables, such as, X<(T1,p.T2) => X<($1,p.$2)> */
			      Parm *p = $template_parms;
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
			      Setattr($$,"partialargs",ffname);
			      Swig_symbol_cadd(ffname,$$);
			    }
			    Delete(tlist);
			    Delete(targs);
			  } else {
			    /* An explicit template specialization */
			    /* add default args from primary (unspecialized) template */
			    String *ty = Swig_symbol_template_deftype(tname,0);
			    String *fname = Swig_symbol_type_qualify(ty,0);
			    Swig_symbol_cadd(fname,$$);
			    Delete(ty);
			    Delete(fname);
			  }
			} else if ($$) {
			  ParmList *invented = Getattr($$, "templateparms");
			  if (invented && Equal(nodeType($$), "template")) {
			    /* The inner cdecl was already promoted to a template by promote_abbreviated_template
			     * (its parms contain auto / Concept auto), so it already has templatetype, nodeType
			     * and a templateparms list of invented __dummy_auto_N__ parms.  Per C++20 [dcl.fct]/19
			     * the invented type template parameters are appended to the explicit template parameter
			     * list, so merge here rather than overwriting (which would orphan the invented parms
			     * and trigger an infinite recursion in cparse_template_expand).  The nodeType check
			     * keeps us out of this branch when the templateparms attribute was propagated from a
			     * matching forward declaration onto an out of line nested class definition - that case
			     * has nodeType "class", and the else branch correctly overwrites with $template_parms. */
			    Setattr($$, "templateparms", ParmList_join($template_parms, invented));
			  } else {
			    Setattr($$, "templatetype", nodeType($$));
			    set_nodeType($$, "template");
			    Setattr($$, "templateparms", $template_parms);
			  }
			  if (!Getattr($$,"sym:weak")) {
			    Setattr($$,"sym:typename","1");
			  }
			  add_symbols($$);
			  default_arguments($$);
			  /* We also place a fully parameterized version in the symbol table */
			  {
			    Parm *p;
			    String *fname = NewStringf("%s<(", Getattr($$,"name"));
			    p = $template_parms;
			    while (p) {
			      String *n = Getattr(p,"name");
			      if (!n) n = Getattr(p,"type");
			      Append(fname,n);
			      p = nextSibling(p);
			      if (p) Putc(',',fname);
			    }
			    Append(fname,")>");
			    Swig_symbol_cadd(fname,$$);
			  }
			}
                        /* Attach prefix requires-clause subtree (e.g. 'template<T> requires C<T>') to the
                           inner template node's "constraint" attribute.  If a trailing requires-clause is
                           already present on the cdecl (set by c_decl), conjoin the two structurally into
                           a single op="and" constraint subtree per [temp.constr.decl]. */
                        if (ni && $requires_clause_opt) {
                          Node *trailing = Getattr(ni, "constraint");
                          Node *combined;
                          if (trailing) {
                            Delattr(ni, "constraint");
                            combined = Constraint_combine("and", $requires_clause_opt, trailing);
                          } else {
                            combined = $requires_clause_opt;
                          }
                          Setattr(ni, "constraint", combined);
                        }
			$$ = ntop;
			Swig_symbol_setscope(cscope);
			Delete(Namespaceprefix);
			Namespaceprefix = Swig_symbol_qualifiedscopename(0);
			Swig_symbol_keys_worked_out();     /* swig4ada: those which name an instance of this template. */
			if (error || (nscope_inner && Strcmp(nodeType(nscope_inner), "class") == 0)) {
			  $$ = 0;
			}
			if (currentOuterClass)
			  template_parameters = Getattr(currentOuterClass, "template_parameters");
			else
			  template_parameters = 0;
			parsing_template_declaration = 0;
                }

		/* Explicit instantiation definition, of a template of a class or of a function. */
		/* swig4ada: nothing is kept of one, so the scanner passes over it, whatever its form. Upstream's rules have a class,
		   and a function which returns one word and is not qualified. The semicolon is read as an empty declaration. */
                | TEMPLATE_INSTANCE {
		  Swig_warning(WARN_PARSE_EXPLICIT_TEMPLATE, cparse_file, cparse_line, "Explicit template instantiation ignored.\n");
                  $$ = 0; 
		}

		/* Explicit instantiation declaration (extern template) */
		| EXTERN TEMPLATE_INSTANCE {
		  Swig_warning(WARN_PARSE_EXTERN_TEMPLATE, cparse_file, cparse_line, "Extern template ignored.\n");
                  $$ = 0; 
                }
		;

cpp_template_possible:  c_decl
                | cpp_class_decl
                | cpp_constructor_decl
                | cpp_template_decl {
		  $$ = 0;
                }
                | cpp_lambda_decl {     /* swig4ada: 'template <class T> auto f = [] (T a) { ... };', which is passed over as one of no template is. */
		  Swig_warning(WARN_CPP11_LAMBDA, cparse_file, cparse_line, "Lambda expressions and closures are not fully supported yet.\n");
		  $$ = 0;
                }
                | cpp_forward_class_decl
                | cpp_conversion_operator
                | cpp_concept_decl
                | deduction_guide
                ;

/* ------------------------------------------------------------
   C++20 concept declaration: "concept Name = constraint-expression;".
   Always appears after a template head, so attached via cpp_template_possible.
   The wrapping cpp_template_decl rule converts the resulting node to a
   "template" node with templatetype "concept", and registers it in the symbol
   table.  The constraint subtree is stored in the "constraint" attribute.
   ------------------------------------------------------------ */
/* swig4ada: the constraint of a concept is any expression of a logical 'or' ('!A<T> && sizeof (T) > 1', 'true'), where that of a
   requires-clause is one of primaries, which is all that the rules of 'constraint' read. Nothing evaluates it, so it is kept as its
   text. (Upstream: 'CONCEPT idcolon EQUAL constraint SEMI', for which the others were syntax errors.) */
cpp_concept_decl : CONCEPT idcolon EQUAL <node>{
                  String *text = swig4ada_text_to_semicolon();
                  $$ = Constraint_new_atom("expression");
                  Setattr($$, "value", text);
                  Delete(text);
                }[constraint] SEMI {
                  $$ = new_node("concept");
                  Setattr($$, "name", $idcolon);
                  Setattr($$, "type", NewString("bool"));
                  Setattr($$, "constraint", $constraint);
                }
                ;

template_parms : template_parms_builder {
		 $$ = $template_parms_builder.parms;
	       }
	       | %empty {
		 $$ = 0;
	       }
	       ;

template_parms_builder : templateparameter {
		    $$.parms = $$.last = $templateparameter;
		  }
		  | template_parms_builder[in] COMMA templateparameter {
		    // Build a linked list in the order specified, but avoiding
		    // a right recursion rule because "Right recursion uses up
		    // space on the Bison stack in proportion to the number of
		    // elements in the sequence".
		    set_nextSibling($in.last, $templateparameter);
		    $$.parms = $in.parms;
		    $$.last = $templateparameter;
		  }
		  ;

templateparameter : templcpptype def_args {
		    $$ = NewParmWithoutFileLineInfo($templcpptype, 0);
		    Setfile($$, cparse_file);
		    Setline($$, cparse_line);
		    Setattr($$, "value", $def_args.val);
		    if ($def_args.stringval) Setattr($$, "stringval", $def_args.stringval);
		    if ($def_args.numval) Setattr($$, "numval", $def_args.numval);
		  }
		  | TEMPLATE LESSTHAN template_parms GREATERTHAN cpptype idcolon def_args {
		    $$ = NewParmWithoutFileLineInfo(NewStringf("template< %s > %s %s", ParmList_str_defaultargs($template_parms), $cpptype, $idcolon), $idcolon);
		    swig4ada_pack_of_templates($$);     /* swig4ada: and in the next. */
		    Setfile($$, cparse_file);
		    Setline($$, cparse_line);
		    if ($def_args.val) {
		      Setattr($$, "value", $def_args.val);
		    }
		  }
		  | TEMPLATE LESSTHAN template_parms GREATERTHAN cpptype def_args {
		    $$ = NewParmWithoutFileLineInfo(NewStringf("template< %s > %s", ParmList_str_defaultargs($template_parms), $cpptype), 0);
		    swig4ada_pack_of_templates($$);
		    Setfile($$, cparse_file);
		    Setline($$, cparse_line);
		    if ($def_args.val) {
		      Setattr($$, "value", $def_args.val);
		    }
		  }
		  | parm_no_dox {
		    /* swig4ada: 'parm_no_dox', where upstream has 'parm', which takes a comment ahead of it: the parser then
		       required a parameter of a function after the comment, where a parameter of a template may be
		       'typename T = ...', and ended at a syntax error. No rule takes a comment here now, so none is offered
		       ('cparse_takes_tokens'). The parameter is noted as 'parm' notes one. */
		    Parm *p = $parm_no_dox;
		    String *name;
		    swig4ada_note_a_parameter(p);
		    name = Getattr(p, "name");
		    $$ = $parm_no_dox;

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
                  ;

/* Namespace support */

/* swig4ada: a using declaration may have several names ('using A::f, B::g;', of C++17), each of which is a declaration of its
   own, as each declarator of 'int a, b;' is. Upstream reads one, and has these rules for the whole of the declaration. */
using_declarator : idcolon {
                  String *uname = Swig_symbol_type_qualify($idcolon,0);
                  /* Possible TODO: In testcase using_member_multiple_inherit class Susing3, uname is "Susing1::usingmethod" instead of "Susing2::usingmethod" */
		  String *name = Swig_scopename_last($idcolon);
                  $$ = new_node("using");
		  Setattr($$,"uname",uname);
		  Setattr($$,"name", name);
		  Delete(uname);
		  Delete(name);
		  add_symbols($$);
             }
             | using_conversion {
                  /* Inherited conversion operator, e.g. "using Base::operator int;". */
                  String *uname = Swig_symbol_type_qualify($using_conversion, 0);
                  String *name = Swig_scopename_last($using_conversion);
                  $$ = new_node("using");
                  Setattr($$, "uname", uname);
                  Setattr($$, "name", name);
                  Delete(uname);
                  Delete(name);
                  add_symbols($$);
             }
             | idcolon ELLIPSIS {
                  /* C++17 pack expansion in a using-declaration, e.g. "using Ts::operator()...;" */
                  String *uname = Swig_symbol_type_qualify($idcolon, 0);
                  String *name  = Swig_scopename_last($idcolon);
                  $$ = new_node("using");
                  Setattr($$, "uname", uname);
                  Setattr($$, "name", name);
                  SetFlag($$, "pack");
                  Delete(uname);
                  Delete(name);
                  add_symbols($$);
             }
	     | TYPENAME idcolon {
		  String *uname = Swig_symbol_type_qualify($idcolon,0);
		  String *name = Swig_scopename_last($idcolon);
		  $$ = new_node("using");
		  Setattr($$,"uname",uname);
		  Setattr($$,"name", name);
		  Delete(uname);
		  Delete(name);
		  add_symbols($$);
	     }
             | TYPENAME idcolon ELLIPSIS {
                  /* C++17 member type pack expansion, e.g. "using typename Ts::type...;" */
                  String *uname = Swig_symbol_type_qualify($idcolon, 0);
                  String *name  = Swig_scopename_last($idcolon);
                  $$ = new_node("using");
                  Setattr($$, "uname", uname);
                  Setattr($$, "name", name);
                  SetFlag($$, "pack");
                  Delete(uname);
                  Delete(name);
                  add_symbols($$);
             }
             ;

using_declarators : USING using_declarator {
                  $$.node = $$.last = $using_declarator;
             }
             | using_declarators[in] COMMA using_declarator {
                  set_nextSibling($in.last, $using_declarator);
                  set_previousSibling($using_declarator, $in.last);
                  $$.node = $in.node;
                  $$.last = $using_declarator;
             }
             ;

cpp_using_decl : using_declarators SEMI {
                  $$ = $using_declarators.node;
             }
             | USING ENUM idcolon SEMI {     /* swig4ada: 'using enum n::colour;', of C++20: a using declaration of each of its literals. */
                  Node *n = Swig_symbol_clookup_resolve_typedef($idcolon, 0);
                  Node *last = 0;
                  $$ = 0;
                  if (!n || !Equal(nodeType(n), "enum")) {
                    Swig_warning(WARN_PARSE_USING_UNDEF, cparse_file, cparse_line, "Nothing known about '%s'.\n", SwigType_namestr($idcolon));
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
                        $$ = each;
                      last = each;
                      Delete(uname);
                      Delete(scope);
                    }
                  }
             }
             | USING NAMESPACE idcolon SEMI {
	       Node *n = Swig_symbol_clookup($idcolon,0);
	       if (!n) {
		 /* swig4ada: a warning, where upstream has an error, as of a 'using' declaration of a name which is not known: the
		    header of the C++ library which declares it is seldom shown ('using namespace std::placeholders;'). */
		 Swig_warning(WARN_PARSE_USING_UNDEF, cparse_file, cparse_line, "Nothing known about namespace '%s'.\n", SwigType_namestr($idcolon));
		 $$ = 0;
	       } else {

		 while (Strcmp(nodeType(n),"using") == 0) {
		   n = Getattr(n,"node");
		 }
		 if (n) {
		   if (Strcmp(nodeType(n),"namespace") == 0) {
		     Symtab *current = Swig_symbol_current();
		     Symtab *symtab = Getattr(n,"symtab");
		     $$ = new_node("using");
		     Setattr($$,"node",n);
		     Setattr($$,"namespace", $idcolon);
		     if (current != symtab) {
		       Swig_symbol_inherit(symtab);
		     }
		   } else {
		     Swig_error(cparse_file, cparse_line, "'%s' is not a namespace.\n", SwigType_namestr($idcolon));
		     $$ = 0;
		   }
		 } else {
		   $$ = 0;
		 }
	       }
             }
             ;

/* An inherited conversion operator named in a using-declaration, e.g. "Base::operator int". The
   scope qualifier is kept separate from the shared idcolon rule because the CONVERSIONOPERATOR
   token (and the scanner re-feeding its conversion type) does not fit idcolon: idcolon would
   greedily consume the trailing scope qualifier and never reach CONVERSIONOPERATOR. */
using_conversion : using_scope CONVERSIONOPERATOR type {
                  /* The conversion type was re-fed to the scanner and is reparsed here as 'type',
                     but it is already part of the CONVERSIONOPERATOR name, so it is discarded. */
                  $$ = NewStringf("%s%s", $using_scope, $CONVERSIONOPERATOR);
                  Delete($using_scope);
                  Delete($CONVERSIONOPERATOR);
                  Delete($type);
             }
             ;

using_scope  : idtemplate DCOLON {
                  $$ = NewStringf("%s::", $idtemplate);
                  Delete($idtemplate);
             }
             ;

cpp_namespace_decl : NAMESPACE idcolon LBRACE <node>{
                Hash *h;
		Node *parent_ns = 0;
		List *scopes = Swig_scopename_tolist($idcolon);
		int ilen = Len(scopes);
		int i;

/*
Printf(stdout, "==== Namespace %s creation...\n", $idcolon);
*/
		$$ = 0;
		for (i = 0; i < ilen; i++) {
		  Node *ns = new_node("namespace");
		  Symtab *current_symtab = Swig_symbol_current();
		  String *scopename = Getitem(scopes, i);
		  Setattr(ns, "name", scopename);
		  $$ = ns;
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
		  SetFlag($$, "ada:inline_namespace");
		swig4ada_inline_namespace = swig4ada_inline_seen = 0;
             }[node] interface RBRACE {
		Node *n = $node;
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
		appendChild($node, firstChild($interface));
		Delete($interface);
		$$ = top_ns;
             } 
             | NAMESPACE LBRACE <node>{
	       Hash *h;
	       swig4ada_inline_namespace = 0;     /* swig4ada: one with no name is seen from the scope around it as it is. */
	       $$ = Swig_symbol_current();
	       h = Swig_symbol_clookup("    ",0);
	       if (h && (Strcmp(nodeType(h),"namespace") == 0)) {
		 Swig_symbol_setscope(Getattr(h,"symtab"));
	       } else {
		 Swig_symbol_newscope();
		 /* we don't use "__unnamed__", but a long 'empty' name */
		 Swig_symbol_setscopename("    ");
	       }
	       Namespaceprefix = 0;
             }[node] interface RBRACE {
	       $$ = $interface;
	       set_nodeType($$,"namespace");
	       Setattr($$,"unnamed","1");
	       Setattr($$,"symtab", Swig_symbol_popscope());
	       Swig_symbol_setscope($node);
	       Delete(Namespaceprefix);
	       Namespaceprefix = Swig_symbol_qualifiedscopename(0);
	       add_symbols($$);
             }
             | NAMESPACE identifier EQUAL idcolon SEMI {
	       /* Namespace alias */
	       Node *n;
	       $$ = new_node("namespace");
	       Setattr($$,"name",$identifier);
	       Setattr($$,"alias",$idcolon);
	       n = Swig_symbol_clookup($idcolon,0);
	       if (!n) {
		 Swig_warning(WARN_PARSE_USING_UNDEF, cparse_file, cparse_line, "Nothing known about namespace '%s'.\n", SwigType_namestr($idcolon));     /* swig4ada: likewise. */
		 $$ = 0;
	       } else {
		 if (Strcmp(nodeType(n),"namespace") != 0) {
		   Swig_error(cparse_file, cparse_line, "'%s' is not a namespace\n", SwigType_namestr($idcolon));
		   $$ = 0;
		 } else {
		   while (Getattr(n,"alias")) {
		     n = Getattr(n,"namespace");
		   }
		   Setattr($$,"namespace",n);
		   add_symbols($$);
		   /* Set up a scope alias */
		   Swig_symbol_alias($identifier,Getattr(n,"symtab"));
		 }
	       }
             }
             ;

cpp_members : cpp_members_builder {
		 $$ = $cpp_members_builder.node;
	       }
	       | cpp_members_builder DOXYGENSTRING {
		 /* Quietly ignore misplaced doxygen string after a member, like Doxygen does */
		 $$ = $cpp_members_builder.node;
		 Delete($DOXYGENSTRING);
	       }
	       | %empty {
		 $$ = 0;
	       }
	       | DOXYGENSTRING {
		 /* Quietly ignore misplaced doxygen string in empty class, like Doxygen does */
		 $$ = 0;
		 Delete($DOXYGENSTRING);
	       }
	       | error {
		 Swig_error(cparse_file, cparse_line, "Syntax error in input(3).\n");
		 Exit(EXIT_FAILURE);
	       }
	       ;

cpp_members_builder : cpp_member {
	     swig4ada_number_member($cpp_member);     /* swig4ada */
	     $$.node = $$.last = $cpp_member;
	   }
	   | cpp_members_builder[in] cpp_member {
	     // Build a linked list in the order specified, but avoiding
	     // a right recursion rule because "Right recursion uses up
	     // space on the Bison stack in proportion to the number of
	     // elements in the sequence".
	     swig4ada_number_member($cpp_member);     /* swig4ada */
	     if ($cpp_member) {
	       if ($in.node) {
		 Node *last = $in.last;
		 /* Advance to the last sibling. */
		 for (Node *p = last; p; p = nextSibling(p)) {
		   last = p;
		 }
		 set_nextSibling(last, $cpp_member);
		 set_previousSibling($cpp_member, last);
		 $$.node = $in.node;
	       } else {
		 $$.node = $$.last = $cpp_member;
	       }
	     } else {
	       $$ = $in;
	     }
	   }
	   ;

/* ======================================================================
 *                         C++ Class members
 * ====================================================================== */

/* A class member.  May be data or a function. Static or virtual as well */

cpp_member_no_dox : c_declaration
             | cpp_constructor_decl { 
                 $$ = $cpp_constructor_decl; 
		 if (extendmode && current_class) {
		   String *symname;
		   symname= make_name($$,Getattr($$,"name"), Getattr($$,"decl"));
		   if (Strcmp(symname,Getattr($$,"name")) == 0) {
		     /* No renaming operation.  Set name to class name */
		     Delete(yyrename);
		     yyrename = NewString(Getattr(current_class,"sym:name"));
		   } else {
		     Delete(yyrename);
		     yyrename = symname;
		   }
		 }
		 add_symbols($$);
                 default_arguments($$);
             }
             | cpp_destructor_decl
             | cpp_protection_decl
             | cpp_swig_directive
             | cpp_conversion_operator
             | cpp_forward_class_decl
	     | cpp_class_decl
             | storage_class idcolon SEMI {
		 if ($storage_class && Strstr($storage_class, "friend"))
		   note_a_friend($idcolon);	/* swig4ada: 'friend Keeper;', which names a class with no key. */
		 $$ = 0; Delete($storage_class);
	       }
             | cpp_using_decl
             | cpp_template_decl
             | cpp_catch_decl
	     | include_directive
             | template_directive
             | warn_directive
             | anonymous_bitfield {
	         $$ = $anonymous_bitfield;     /* swig4ada: those which follow it in its list. */
	         if ($$)
	           add_symbols($$);
	       }
             | fragment_directive
             | types_directive
             | SEMI { $$ = 0; }

cpp_member   : cpp_member_no_dox
             | DOXYGENSTRING cpp_member_no_dox {
	         $$ = $cpp_member_no_dox;
		 set_comment($cpp_member_no_dox, $DOXYGENSTRING);
	     }
             | cpp_member_no_dox DOXYGENPOSTSTRING {
		 /* swig4ada: the comment is of the last name which the declaration declares ('int b, c;  ///< of c'), as it
		    is at the level of a file, and as Doxygen has it. Upstream gives it to the first. The forms which a default
		    argument makes of a function follow it with its name, and have the comment from it. */
		 Node *last = $cpp_member_no_dox;
		 Node *each;
		 for (each = last ? nextSibling(last) : 0; each; each = nextSibling(each)) {
		   if (Getattr(each, "name") && Getattr(last, "name") && Strcmp(Getattr(each, "name"), Getattr(last, "name")) != 0)
		     last = each;
		 }
	         $$ = $cpp_member_no_dox;
		 set_comment_after(last, $DOXYGENPOSTSTRING);
	     }
             | DOXYGENSTRING cpp_member_no_dox DOXYGENPOSTSTRING {
		 /* swig4ada: a member with a comment ahead of it and one after it has both, as a declaration at the level
		    of a file has. Upstream has no rule for the two, so the second was passed over. */
		 Node *last = $cpp_member_no_dox;
		 Node *each;
		 for (each = last ? nextSibling(last) : 0; each; each = nextSibling(each)) {
		   if (Getattr(each, "name") && Getattr(last, "name") && Strcmp(Getattr(each, "name"), Getattr(last, "name")) != 0)
		     last = each;
		 }
	         $$ = $cpp_member_no_dox;
		 set_comment($cpp_member_no_dox, $DOXYGENSTRING);
		 set_comment_after(last, $DOXYGENPOSTSTRING);
	     }
	     | EXTEND LBRACE {
	       extendmode = 1;
	       if (cplus_mode != CPLUS_PUBLIC) {
		 Swig_error(cparse_file,cparse_line,"%%extend can only be used in a public section\n");
	       }
	     } cpp_members RBRACE {
	       extendmode = 0;
	       $$ = new_node("extend");
	       mark_nodes_as_extend($cpp_members);
	       appendChild($$, $cpp_members);
	     }
             ;

/* Possibly a constructor */
/* Note: the use of 'type' is here to resolve a shift-reduce conflict.  For example:
            typedef Foo ();
            typedef Foo (*ptr)();
*/
  
cpp_constructor_decl : storage_class type LPAREN parms RPAREN ctor_end {
	      /* Cannot be a constructor declaration/definition if parsed as a friend destructor/constructor
	         or a badly declared friend function without return type */
	      int isfriend = Strstr($storage_class, "friend") != NULL;
	      if (!isfriend && (inclass || extendmode)) {
	        String *name = SwigType_templateprefix($type); /* A constructor can optionally be declared with template parameters before C++20, strip these off */
		SwigType *decl = NewStringEmpty();
		$$ = new_node("constructor");
		Setattr($$,"storage",$storage_class);
		Setattr($$, "name", name);
		Setattr($$,"parms",$parms);
		SwigType_add_function(decl,$parms);
		Setattr($$,"decl",decl);
		Setattr($$,"throws",$ctor_end.throws);
		Setattr($$,"throw",$ctor_end.throwf);
		Setattr($$,"noexcept",$ctor_end.nexcept);
		Setattr($$,"final",$ctor_end.final);
		if ($ctor_end.constraint_node)
		  Setattr($$, "constraint", $ctor_end.constraint_node);
		if (Len(scanner_ccode)) {
		  String *code = Copy(scanner_ccode);
		  Setattr($$,"code",code);
		  Delete(code);
		}
		SetFlag($$,"feature:new");
		if ($ctor_end.defarg)
		  Setattr($$, "value", $ctor_end.defarg);
		if ($ctor_end.stringdefarg)
		  Setattr($$, "stringval", $ctor_end.stringdefarg);
		if ($ctor_end.numdefarg)
		  Setattr($$, "numval", $ctor_end.numdefarg);
	      } else {
		$$ = 0;
              }
	      swig4ada_take_vector_of_constructor($$);     /* swig4ada */
	      Delete($storage_class);
              }
              ;

/* A destructor */

cpp_destructor_decl : storage_class NOT idtemplate LPAREN parms RPAREN cpp_vend {
	       String *name = SwigType_templateprefix($idtemplate); /* A destructor can optionally be declared with template parameters before C++20, strip these off */
	       Insert(name, 0, "~");
	       $$ = new_node("destructor");
	       Setattr($$, "storage", $storage_class);
	       Setattr($$, "name", name);
	       Delete(name);
	       if (Len(scanner_ccode)) {
		 String *code = Copy(scanner_ccode);
		 Setattr($$, "code", code);
		 Delete(code);
	       }
	       {
		 String *decl = NewStringEmpty();
		 SwigType_add_function(decl, $parms);
		 Setattr($$, "decl", decl);
		 Delete(decl);
	       }
	       Setattr($$, "throws", $cpp_vend.throws);
	       Setattr($$, "throw", $cpp_vend.throwf);
	       Setattr($$, "noexcept", $cpp_vend.nexcept);
	       Setattr($$, "final", $cpp_vend.final);
	       if ($cpp_vend.constraint_node)
		 Setattr($$, "constraint", $cpp_vend.constraint_node);     /* swig4ada: weighed in an instance, 'swig4ada_weigh_the_constraints'. */
	       if ($cpp_vend.val) {
		 if (Equal($cpp_vend.val, "0")) {
		   /* swig4ada: one whose class has a base is virtual where that of the base is, with the word or without it
		      ('~D () override = 0;'), and C++ allows it nowhere else. */
		   if (!$storage_class && currentOuterClass && Getattr(currentOuterClass, "baselist"))
		     Setattr($$, "storage", "virtual");
		   else if (!Strstr($storage_class, "virtual"))
		     Swig_error(cparse_file, cparse_line, "Destructor %s uses a pure specifier but is not virtual.\n", Swig_name_decl($$));
		 } else if (!(Equal($cpp_vend.val, "delete") || Equal($cpp_vend.val, "default"))) {
		   Swig_error(cparse_file, cparse_line, "Destructor %s has an invalid pure specifier, only = 0 is allowed.\n", Swig_name_decl($$));
		 }
		 Setattr($$, "value", $cpp_vend.val);
	       }
	       /* TODO: check all storage decl-specifiers are valid */
	       if ($cpp_vend.qualifier)
		 Swig_error(cparse_file, cparse_line, "Destructor %s %s cannot have a qualifier.\n", Swig_name_decl($$), SwigType_str($cpp_vend.qualifier, 0));
	       add_symbols($$);
	       Delete($storage_class);
	      }
              ;


/* C++ type conversion operator */
cpp_conversion_operator : storage_class CONVERSIONOPERATOR type pointer LPAREN parms RPAREN cpp_vend {
                 $$ = new_node("cdecl");
                 Setattr($$,"type",$type);
		 Setattr($$,"name",$CONVERSIONOPERATOR);
		 Setattr($$,"storage",$storage_class);

		 SwigType_add_function($pointer,$parms);
		 if ($cpp_vend.qualifier) {
		   SwigType_push($pointer,$cpp_vend.qualifier);
		 }
		 if ($cpp_vend.val) {
		   Setattr($$,"value",$cpp_vend.val);
		 }
		 Setattr($$,"refqualifier",$cpp_vend.refqualifier);
		 if ($cpp_vend.constraint_node)
		   Setattr($$, "constraint", $cpp_vend.constraint_node);     /* swig4ada */
		 Setattr($$,"decl",$pointer);
		 Setattr($$,"parms",$parms);
		 Setattr($$,"conversion_operator","1");
		 add_symbols($$);
		 Delete($CONVERSIONOPERATOR);
		 Delete($storage_class);
              }
               | storage_class CONVERSIONOPERATOR type AND LPAREN parms RPAREN cpp_vend {
		 SwigType *decl;
                 $$ = new_node("cdecl");
                 Setattr($$,"type",$type);
		 Setattr($$,"name",$CONVERSIONOPERATOR);
		 Setattr($$,"storage",$storage_class);
		 decl = NewStringEmpty();
		 SwigType_add_reference(decl);
		 SwigType_add_function(decl,$parms);
		 if ($cpp_vend.qualifier) {
		   SwigType_push(decl,$cpp_vend.qualifier);
		 }
		 if ($cpp_vend.val) {
		   Setattr($$,"value",$cpp_vend.val);
		 }
		 Setattr($$,"refqualifier",$cpp_vend.refqualifier);
		 if ($cpp_vend.constraint_node)
		   Setattr($$, "constraint", $cpp_vend.constraint_node);     /* swig4ada */
		 Setattr($$,"decl",decl);
		 Setattr($$,"parms",$parms);
		 Setattr($$,"conversion_operator","1");
		 add_symbols($$);
		 Delete($CONVERSIONOPERATOR);
		 Delete($storage_class);
	       }
               | storage_class CONVERSIONOPERATOR type LAND LPAREN parms RPAREN cpp_vend {
		 SwigType *decl;
                 $$ = new_node("cdecl");
                 Setattr($$,"type",$type);
		 Setattr($$,"name",$CONVERSIONOPERATOR);
		 Setattr($$,"storage",$storage_class);
		 decl = NewStringEmpty();
		 SwigType_add_rvalue_reference(decl);
		 SwigType_add_function(decl,$parms);
		 if ($cpp_vend.qualifier) {
		   SwigType_push(decl,$cpp_vend.qualifier);
		 }
		 if ($cpp_vend.val) {
		   Setattr($$,"value",$cpp_vend.val);
		 }
		 Setattr($$,"refqualifier",$cpp_vend.refqualifier);
		 if ($cpp_vend.constraint_node)
		   Setattr($$, "constraint", $cpp_vend.constraint_node);     /* swig4ada */
		 Setattr($$,"decl",decl);
		 Setattr($$,"parms",$parms);
		 Setattr($$,"conversion_operator","1");
		 add_symbols($$);
		 Delete($CONVERSIONOPERATOR);
		 Delete($storage_class);
	       }

               | storage_class CONVERSIONOPERATOR type pointer AND LPAREN parms RPAREN cpp_vend {
		 SwigType *decl;
                 $$ = new_node("cdecl");
                 Setattr($$,"type",$type);
		 Setattr($$,"name",$CONVERSIONOPERATOR);
		 Setattr($$,"storage",$storage_class);
		 decl = NewStringEmpty();
		 SwigType_add_pointer(decl);
		 SwigType_add_reference(decl);
		 SwigType_add_function(decl,$parms);
		 if ($cpp_vend.qualifier) {
		   SwigType_push(decl,$cpp_vend.qualifier);
		 }
		 if ($cpp_vend.val) {
		   Setattr($$,"value",$cpp_vend.val);
		 }
		 Setattr($$,"refqualifier",$cpp_vend.refqualifier);
		 if ($cpp_vend.constraint_node)
		   Setattr($$, "constraint", $cpp_vend.constraint_node);     /* swig4ada */
		 Setattr($$,"decl",decl);
		 Setattr($$,"parms",$parms);
		 Setattr($$,"conversion_operator","1");
		 add_symbols($$);
		 Delete($CONVERSIONOPERATOR);
		 Delete($storage_class);
	       }

              | storage_class CONVERSIONOPERATOR type LPAREN parms RPAREN cpp_vend {
		String *t = NewStringEmpty();
		$$ = new_node("cdecl");
		Setattr($$,"type",$type);
		Setattr($$,"name",$CONVERSIONOPERATOR);
		 Setattr($$,"storage",$storage_class);
		SwigType_add_function(t,$parms);
		if ($cpp_vend.qualifier) {
		  SwigType_push(t,$cpp_vend.qualifier);
		}
		if ($cpp_vend.val) {
		  Setattr($$,"value",$cpp_vend.val);
		}
		Setattr($$,"refqualifier",$cpp_vend.refqualifier);
		if ($cpp_vend.constraint_node)
		  Setattr($$, "constraint", $cpp_vend.constraint_node);     /* swig4ada */
		Setattr($$,"decl",t);
		Setattr($$,"parms",$parms);
		Setattr($$,"conversion_operator","1");
		add_symbols($$);
		Delete($CONVERSIONOPERATOR);
		Delete($storage_class);
              }
              ;

/* isolated catch clause. */

cpp_catch_decl : CATCH LPAREN parms RPAREN LBRACE {
                 if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
                 $$ = 0;
               }
               ;

/* static_assert(bool, const char*); (C++11)
 * static_assert(bool); (C++17) */
cpp_static_assert : STATIC_ASSERT LPAREN {
                if (skip_balanced('(',')') < 0) Exit(EXIT_FAILURE);
                $$ = 0;
              }
              ;

/* public: */
cpp_protection_decl : PUBLIC COLON { 
                $$ = new_node("access");
		Setattr($$,"kind","public");
                cplus_mode = CPLUS_PUBLIC;
              }

/* private: */
              | PRIVATE COLON { 
                $$ = new_node("access");
                Setattr($$,"kind","private");
		cplus_mode = CPLUS_PRIVATE;
	      }

/* protected: */

              | PROTECTED COLON { 
		$$ = new_node("access");
		Setattr($$,"kind","protected");
		cplus_mode = CPLUS_PROTECTED;
	      }
              ;
/* These directives can be included inside a class definition */

cpp_swig_directive: pragma_directive

/* A constant (includes #defines) inside a class */
             | constant_directive

             | rename_directive
             | feature_directive
             | varargs_directive
             | insert_directive
             | typemap_directive
             | apply_directive
             | clear_directive
             | echo_directive
             ;

cpp_vend       : cpp_const SEMI { 
                     Clear(scanner_ccode);
                     $$ = $cpp_const;
               }
               | cpp_const EQUAL definetype SEMI { 
                     Clear(scanner_ccode);
                     $$ = $cpp_const;
                     $$.val = $definetype.val;
               }
               | cpp_const LBRACE { 
                     if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
                     $$ = $cpp_const;
               }
               ;


anonymous_bitfield :  storage_class anon_bitfield_type COLON expr c_decl_tail {     /* swig4ada: upstream has SEMI in the place of the tail. */
                   Node *n;
                   swig4ada_note_bits($expr.val, $anon_bitfield_type, cparse_line, swig4ada_next_member());
                   $$ = swig4ada_less_unnamed_bits($c_decl_tail, $anon_bitfield_type, 1);
                   for (n = $$; n; n = nextSibling(n))
                     Setattr(n, "type", $anon_bitfield_type);
                   Delete($storage_class);
                 };

/* Equals type_right without the ENUM keyword and cpptype (templates etc.): */
anon_bitfield_type : primitive_type
               | TYPE_BOOL
               | TYPE_VOID

               | idcolon { $$ = $idcolon; }
               ;

/* ====================================================================== 
 *                       PRIMITIVES
 * ====================================================================== */
storage_class  : storage_class_list {
		 String *r = NewStringEmpty();

		 /* Check for invalid combinations. */
		 if (multiple_bits_set($storage_class_list & (SWIG_STORAGE_CLASS_EXTERN |
					     SWIG_STORAGE_CLASS_STATIC))) {
		   Swig_error(cparse_file, cparse_line, "Storage class can't be both 'static' and 'extern'");
		 }
		 if (multiple_bits_set($storage_class_list & (SWIG_STORAGE_CLASS_EXTERNC |
					     SWIG_STORAGE_CLASS_EXTERN |
					     SWIG_STORAGE_CLASS_EXTERNCPP))) {
		   Swig_error(cparse_file, cparse_line, "Declaration can only be one of 'extern', 'extern \"C\"' and 'extern \"C++\"'");
		 }

		 if ($storage_class_list & SWIG_STORAGE_CLASS_TYPEDEF) {
		   Append(r, "typedef ");
		 } else {
		   if ($storage_class_list & SWIG_STORAGE_CLASS_EXTERNC)
		     Append(r, "externc ");
		   if ($storage_class_list & (SWIG_STORAGE_CLASS_EXTERN|SWIG_STORAGE_CLASS_EXTERNCPP))
		     Append(r, "extern ");
		   if ($storage_class_list & SWIG_STORAGE_CLASS_STATIC)
		     Append(r, "static ");
		 }
		 if ($storage_class_list & SWIG_STORAGE_CLASS_VIRTUAL)
		   Append(r, "virtual ");
		 if ($storage_class_list & SWIG_STORAGE_CLASS_FRIEND)
		   Append(r, "friend ");
		 if ($storage_class_list & SWIG_STORAGE_CLASS_EXPLICIT)
		   Append(r, "explicit ");
		 if ($storage_class_list & SWIG_STORAGE_CLASS_CONSTEXPR)
		   Append(r, "constexpr ");
		 if ($storage_class_list & SWIG_STORAGE_CLASS_CONSTEVAL)
		   Append(r, "consteval ");
		 if ($storage_class_list & SWIG_STORAGE_CLASS_THREAD_LOCAL)
		   Append(r, "thread_local ");
		 if (Len(r) == 0) {
		   Delete(r);
		   $$ = 0;
		 } else {
		   Chop(r);
		   $$ = r;
		 }
	       }
	       | %empty { $$ = 0; }
	       ;

storage_class_list: storage_class_raw
	       | storage_class_list[in] storage_class_raw {
		  if ($in & $storage_class_raw) {
		    Swig_error(cparse_file, cparse_line, "Repeated storage class or type specifier '%s'\n", storage_class_string($storage_class_raw));
		  }
		  $$ = $in | $storage_class_raw;
	       }
	       ;

storage_class_raw  : EXTERN { $$ = SWIG_STORAGE_CLASS_EXTERN; }
	       | EXTERN string {
		   if (Strcmp($string,"C") == 0) {
		     $$ = SWIG_STORAGE_CLASS_EXTERNC;
		   } else if (Strcmp($string,"C++") == 0) {
		     $$ = SWIG_STORAGE_CLASS_EXTERNCPP;
		   } else {
		     Swig_warning(WARN_PARSE_UNDEFINED_EXTERN,cparse_file, cparse_line,"Unrecognized extern type \"%s\".\n", $string);
		     $$ = 0;
		   }
	       }
	       | STATIC { $$ = SWIG_STORAGE_CLASS_STATIC; }
	       | TYPEDEF { $$ = SWIG_STORAGE_CLASS_TYPEDEF; }
	       | VIRTUAL { $$ = SWIG_STORAGE_CLASS_VIRTUAL; }
	       | FRIEND { $$ = SWIG_STORAGE_CLASS_FRIEND; }
	       | EXPLICIT { $$ = SWIG_STORAGE_CLASS_EXPLICIT; }
	       | CONSTEXPR { $$ = SWIG_STORAGE_CLASS_CONSTEXPR; }
	       | CONSTEVAL { $$ = SWIG_STORAGE_CLASS_CONSTEVAL; }
	       | THREAD_LOCAL { $$ = SWIG_STORAGE_CLASS_THREAD_LOCAL; }
	       ;

/* ------------------------------------------------------------------------------
   Function parameter lists
   ------------------------------------------------------------------------------ */

parms          : rawparms {
                 Parm *p;
		 $$ = $rawparms;
		 p = $rawparms;
                 while (p) {
		   Replace(Getattr(p,"type"),"typename ", "", DOH_REPLACE_ANY);
		   p = nextSibling(p);
                 }
		 swig4ada_settle_the_lengths($$);     /* swig4ada */
               }
    	       ;

/* rawparms constructs parameter lists and deal with quirks of doxygen post strings (after the parameter's comma */
rawparms	: parm { $$ = $parm; }
		| parm DOXYGENPOSTSTRING {
		  set_comment($parm, $DOXYGENPOSTSTRING);
		  $$ = $parm;
		}
		| parm DOXYGENSTRING {
		  /* Misplaced doxygen string, attach it to previous parameter, like Doxygen does */
		  set_comment($parm, $DOXYGENSTRING);
		  $$ = $parm;
		}
		| parm COMMA parms {
		  if ($parms) {
		    set_nextSibling($parm, $parms);
		  }
		  $$ = $parm;
		}
		| parm DOXYGENPOSTSTRING COMMA parms {
		  if ($parms) {
		    set_nextSibling($parm, $parms);
		  }
		  set_comment($parm, $DOXYGENPOSTSTRING);
		  $$ = $parm;
		}
		| parm COMMA DOXYGENPOSTSTRING parms {
		  if ($parms) {
		    set_nextSibling($parm, $parms);
		  }
		  set_comment($parm, $DOXYGENPOSTSTRING);
		  $$ = $parm;
		}
		| %empty {
		  $$ = 0;
		}
		;

parm_no_dox	: rawtype parameter_declarator {
		   const char *its_name = $parameter_declarator.id;
		   SwigType *written = Copy($rawtype);     /* swig4ada: the type as it is, where what stands in brackets is no name. */
		   SwigType_push(written, $parameter_declarator.type);
		   swig4ada_name_a_parameter_in_brackets($parameter_declarator.type, &$parameter_declarator.id, $parameter_declarator.parms);
                   collapse_references($rawtype,$parameter_declarator.type);
                   SwigType_push($rawtype,$parameter_declarator.type);
		   $$ = NewParmWithoutFileLineInfo($rawtype,$parameter_declarator.id);
		   Setfile($$,cparse_file);
		   Setline($$,cparse_line);
		   if ($parameter_declarator.id != its_name)     /* swig4ada: see 'valparm'. */
		     Setattr($$, "ada:written", written);
		   Delete(written);
		   if (swig4ada_parm_atomic)	/* swig4ada: see 'cparse_atomic'. */
		     SetFlag($$, "ada:atomic");
		   if ($parameter_declarator.defarg)
		     Setattr($$, "value", $parameter_declarator.defarg);
		   if ($parameter_declarator.stringdefarg)
		     Setattr($$, "stringval", $parameter_declarator.stringdefarg);
		   if ($parameter_declarator.numdefarg)
		     Setattr($$, "numval", $parameter_declarator.numdefarg);
		}
                | auto_parameter_type parameter_declarator {
                   /* C++14 generic lambda / C++20 abbreviated function template parm, in any of the spellings of the placeholder, e.g.
                    * 'auto x', 'const auto& x', 'auto const& x', 'Numeric auto x'.  Placed in parm_no_dox rather than type_right so it
                    * does not collide with the 'storage_class auto_type declarator ...' rules. */
                   SwigType *t = $auto_parameter_type;
                   SwigType_push(t, $parameter_declarator.type);
                   $$ = NewParmWithoutFileLineInfo(t, $parameter_declarator.id);
                   Setfile($$, cparse_file);
                   Setline($$, cparse_line);
                   if ($parameter_declarator.defarg)
                     Setattr($$, "value", $parameter_declarator.defarg);
                   if ($parameter_declarator.stringdefarg)
                     Setattr($$, "stringval", $parameter_declarator.stringdefarg);
                   if ($parameter_declarator.numdefarg)
                     Setattr($$, "numval", $parameter_declarator.numdefarg);
                }
                | auto_parameter_type ELLIPSIS parameter_declarator {     /* swig4ada: a pack of them, 'template <auto... N>', 'void f (auto const... a);'. */
                   SwigType *t = $auto_parameter_type;
                   SwigType_add_variadic(t);
                   SwigType_push(t, $parameter_declarator.type);
                   $$ = NewParmWithoutFileLineInfo(t, $parameter_declarator.id);
                   Setfile($$, cparse_file);
                   Setline($$, cparse_line);
                }
                | ELLIPSIS {
		  SwigType *t = NewString("v(...)");
		  $$ = NewParmWithoutFileLineInfo(t, 0);
		  Setfile($$,cparse_file);
		  Setline($$,cparse_line);
		}
		;

/* swig4ada: the type of a parameter which is 'auto', with the qualifiers which may stand on either side of the word ('auto const& x')
   and the concept which may constrain it ('Numeric auto const& x').  Upstream's 4.5.1 reads a qualifier ahead of the word alone, by a
   rule of 'parm_no_dox' for each form; its 4.6.0 has one rule for the word, as here. */
auto_parameter_type : auto_type {
                   $$ = NewString("auto");
                   SwigType_push($$, $auto_type);
                }
                | idcolon AUTO {
                   $$ = NewStringf("auto.c(%s)", $idcolon);
                }
                | idcolon AUTO type_qualifier {
                   $$ = NewStringf("auto.c(%s)", $idcolon);
                   SwigType_push($$, $type_qualifier);
                }
                | type_qualifier idcolon AUTO {
                   $$ = NewStringf("auto.c(%s)", $idcolon);
                   SwigType_push($$, $type_qualifier);
                }
                | type_qualifier[before] idcolon AUTO type_qualifier[after] {
                   $$ = NewStringf("auto.c(%s)", $idcolon);
                   SwigType_push($$, $after);
                   SwigType_push($$, $before);
                }
                ;

parm		: parm_no_dox {
		  $$ = $parm_no_dox;
		  swig4ada_note_a_parameter($$);     /* swig4ada */
		}
		| DOXYGENSTRING parm_no_dox {
		  $$ = $parm_no_dox;
		  set_comment($parm_no_dox, $DOXYGENSTRING);
		  swig4ada_note_a_parameter($$);     /* swig4ada: as is one with no comment. */
		}
		;

valparms : valparms_builder {
		 $$ = $valparms_builder.parms;
                 for (Parm *p = $$; p; p = nextSibling(p)) {
		   if (Getattr(p,"type")) {
		     Replace(Getattr(p,"type"),"typename ", "", DOH_REPLACE_ANY);
		   }
                 }
	       }
	       | %empty {
		 $$ = 0;
	       }
	       ;

valparms_builder : valparm {
		    $$.parms = $$.last = $valparm;
		  }
		  | valparms_builder[in] COMMA valparm {
		    // Build a linked list in the order specified, but avoiding
		    // a right recursion rule because "Right recursion uses up
		    // space on the Bison stack in proportion to the number of
		    // elements in the sequence".
		    set_nextSibling($in.last, $valparm);
		    $$.parms = $in.parms;
		    $$.last = $valparm;
		  }
		  ;

valparm        : parm_no_dox {
		  /* swig4ada: 'parm_no_dox', where upstream has 'parm', as for a parameter of a template ('templateparameter'):
		     after a comment the parser required a parameter, where an argument may be an expression ('r_type(0)'). */
		  $$ = $parm_no_dox;
		  swig4ada_note_a_parameter($$);
		  /* swig4ada: an argument of a template has no name, so 'void (error_code)' is a function, whatever is known of the word. */
		  if (Getattr($parm_no_dox, "ada:written")) {
		    Setattr($parm_no_dox, "type", Getattr($parm_no_dox, "ada:written"));
		    Delattr($parm_no_dox, "ada:written");
		    Delattr($parm_no_dox, "name");
		  }
		  {
		    /* We need to make a possible adjustment for integer parameters. */
		    SwigType *type;
		    Node     *n = 0;

		    while (!n) {
		      type = Getattr($parm_no_dox,"type");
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
			    Setattr($parm_no_dox,"type",v);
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
               | valexpr {
                  $$ = NewParmWithoutFileLineInfo(0,0);
                  Setfile($$,cparse_file);
		  Setline($$,cparse_line);
		  Setattr($$,"value",$valexpr.val);
		  if ($valexpr.stringval) Setattr($$, "stringval", $valexpr.stringval);
		  if ($valexpr.numval) Setattr($$, "numval", $valexpr.numval);
               }
               | valexpr ELLIPSIS {
		  /* swig4ada: an expression which is expanded for each element of a pack, '(I + 1)...'. */
		  $$ = NewParmWithoutFileLineInfo(0,0);
		  Setfile($$,cparse_file);
		  Setline($$,cparse_line);
		  Setattr($$,"value",NewStringf("%s...", $valexpr.val));
               }
               ;

def_args       : EQUAL definetype { 
                 $$ = $definetype;
               }
	       | TYPE_EQUAL type {
		 /* swig4ada: the default of a parameter which is a type, with whatever a declarator adds to one ('class P = T *').
		    Upstream reads an expression there, so that a '*' or an '&' was a syntax error. */
		 $$ = default_dtype;
		 $$.val = $type;
		 $$.type = T_UNKNOWN;
	       }
	       | TYPE_EQUAL type unnamed_declarator {
		 $$ = default_dtype;
		 SwigType_push($type, $unnamed_declarator.type);
		 $$.val = $type;
		 $$.type = T_UNKNOWN;
	       }
	       | EQUAL definetype LBRACKET {
		 if (skip_balanced('[', ']') < 0) Exit(EXIT_FAILURE);
		 $$ = default_dtype;
		 $$.type = T_UNKNOWN;
		 $$.val = $definetype.val;
		 Append($$.val, scanner_ccode);
		 Clear(scanner_ccode);
               }
               | EQUAL LBRACE {
		 if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
		 $$ = default_dtype;
		 $$.val = NewString(scanner_ccode);
		 $$.type = T_UNKNOWN;
	       }
               | %empty {
		 $$ = default_dtype;
                 $$.type = T_UNKNOWN;
               }
               ;

/* swig4ada: the parameters of a function to which a parameter points, with the qualifiers after them. */
qualified_parameters : LPAREN parms RPAREN qualifiers_exception_specification {
	      $$ = default_decl;
	      $$.parms = $parms;
	      $$.type = NewStringEmpty();
	      SwigType_add_function($$.type, $parms);
	      if ($qualifiers_exception_specification.qualifier)
		SwigType_push($$.type, $qualifiers_exception_specification.qualifier);
	      if ($qualifiers_exception_specification.nexcept)
		swig4ada_add_noexcept($$.type);
	    }
            ;

parameter_declarator : declarator def_args {
                 $$ = $declarator;
		 $$.defarg = $def_args.val;
		 $$.stringdefarg = $def_args.stringval;
		 $$.numdefarg = $def_args.numval;
            }
            | unnamed_declarator def_args {     /* swig4ada: 'abstract_declarator', of upstream. */
	      $$ = $unnamed_declarator;
	      $$.defarg = $def_args.val;
	      $$.stringdefarg = $def_args.stringval;
	      $$.numdefarg = $def_args.numval;
            }
            | def_args {
	      $$ = default_decl;
	      $$.defarg = $def_args.val;
	      $$.stringdefarg = $def_args.stringval;
	      $$.numdefarg = $def_args.numval;
            }
	    /* Member function pointers with qualifiers. eg.
	      int f(short (Funcs::*parm)(bool) const);
	      swig4ada: and of a function which returns a pointer or a reference ('const char *(Funcs::*parm) () const'), where upstream
	      has the first rule alone, and took the others for syntax errors. */
	    | direct_declarator qualified_parameters def_args {
	      $$ = $direct_declarator;
	      swig4ada_takes_qualified_parameters($$, $qualified_parameters, $def_args);
	    }
	    | pointer notso_direct_declarator qualified_parameters def_args {
	      $$ = $notso_direct_declarator;
	      swig4ada_takes_qualified_parameters($$, $qualified_parameters, $def_args);
	      swig4ada_declares(&$$.type, $pointer);
	    }
	    | pointer AND notso_direct_declarator qualified_parameters def_args {
	      $$ = $notso_direct_declarator;
	      swig4ada_takes_qualified_parameters($$, $qualified_parameters, $def_args);
	      SwigType_add_reference($pointer);
	      swig4ada_declares(&$$.type, $pointer);
	    }
	    | AND notso_direct_declarator qualified_parameters def_args {
	      SwigType *t = NewStringEmpty();
	      $$ = $notso_direct_declarator;
	      swig4ada_takes_qualified_parameters($$, $qualified_parameters, $def_args);
	      SwigType_add_reference(t);
	      swig4ada_declares(&$$.type, t);
	    }
            ;

plain_declarator : declarator {
                 $$ = $declarator;
		 if (swig4ada_refers_to_a_function($declarator.type)) {
		   /* swig4ada: a reference to a function is kept, with its parameters ('using f_t = R (&) (void *);'), and the next. */
		 } else if (SwigType_isfunction($declarator.type)) {
		   Delete(SwigType_pop_function($declarator.type));
		 } else if (SwigType_isarray($declarator.type)) {
		   SwigType *ta = SwigType_pop_arrays($declarator.type);
		   if (SwigType_isfunction($declarator.type)) {
		     Delete(SwigType_pop_function($declarator.type));
		   } else {
		     $$.parms = 0;
		   }
		   SwigType_push($declarator.type,ta);
		   Delete(ta);
		 } else {
		   $$.parms = 0;
		 }
            }
            | unnamed_declarator {     /* swig4ada: likewise. */
              $$ = $unnamed_declarator;
	      if (swig4ada_refers_to_a_function($unnamed_declarator.type)) {
	      } else if (SwigType_isfunction($unnamed_declarator.type)) {
		Delete(SwigType_pop_function($unnamed_declarator.type));
	      } else if (SwigType_isarray($unnamed_declarator.type)) {
		SwigType *ta = SwigType_pop_arrays($unnamed_declarator.type);
		if (SwigType_isfunction($unnamed_declarator.type)) {
		  Delete(SwigType_pop_function($unnamed_declarator.type));
		} else {
		  $$.parms = 0;
		}
		SwigType_push($unnamed_declarator.type,ta);
		Delete(ta);
	      } else {
		$$.parms = 0;
	      }
            }
	    /* Member function pointers with qualifiers. eg.
	      int f(short (Funcs::*parm)(bool) const) */
	    | direct_declarator LPAREN parms RPAREN cv_ref_qualifier {
	      SwigType *t;
	      $$ = $direct_declarator;
	      t = NewStringEmpty();
	      SwigType_add_function(t, $parms);
	      if ($cv_ref_qualifier.qualifier)
	        SwigType_push(t, $cv_ref_qualifier.qualifier);
	      if (!$$.have_parms) {
		$$.parms = $parms;
		$$.have_parms = 1;
	      }
	      if (!$$.type) {
		$$.type = t;
	      } else {
		SwigType_push(t, $$.type);
		Delete($$.type);
		$$.type = t;
	      }
	    }
            | %empty {
	      $$ = default_decl;
	    }
            ;

declarator :  pointer notso_direct_declarator {
              $$ = $notso_direct_declarator;
	      if ($$.type) {
		SwigType_push($pointer,$$.type);
		Delete($$.type);
	      }
	      $$.type = $pointer;
           }
           | pointer AND notso_direct_declarator {
              $$ = $notso_direct_declarator;
	      SwigType_add_reference($pointer);
              if ($$.type) {
		SwigType_push($pointer,$$.type);
		Delete($$.type);
	      }
	      $$.type = $pointer;
           }
           | pointer LAND notso_direct_declarator {
              $$ = $notso_direct_declarator;
	      SwigType_add_rvalue_reference($pointer);
              if ($$.type) {
		SwigType_push($pointer,$$.type);
		Delete($$.type);
	      }
	      $$.type = $pointer;
           }
           | direct_declarator {
              $$ = $direct_declarator;
	      if (!$$.type) $$.type = NewStringEmpty();
           }
           | AND notso_direct_declarator {
	     $$ = $notso_direct_declarator;
	     $$.type = NewStringEmpty();
	     SwigType_add_reference($$.type);
	     if ($notso_direct_declarator.type) {
	       SwigType_push($$.type,$notso_direct_declarator.type);
	       Delete($notso_direct_declarator.type);
	     }
           }
           | LAND notso_direct_declarator {
	     /* Introduced in C++11, move operator && */
             /* Adds one S/R conflict */
	     $$ = $notso_direct_declarator;
	     $$.type = NewStringEmpty();
	     SwigType_add_rvalue_reference($$.type);
	     if ($notso_direct_declarator.type) {
	       SwigType_push($$.type,$notso_direct_declarator.type);
	       Delete($notso_direct_declarator.type);
	     }
           }
           | further_member_pointer notso_direct_declarator {     /* swig4ada: 'int C::**p', 'int C::* const &p'. */
	     $$ = $notso_direct_declarator;
	     if ($$.type) {
	       SwigType_push($further_member_pointer,$$.type);
	       Delete($$.type);
	     }
	     $$.type = $further_member_pointer;
	   }
           | idcolon DSTAR notso_direct_declarator { 
	     SwigType *t = NewStringEmpty();

	     $$ = $notso_direct_declarator;
	     SwigType_add_memberpointer(t,$idcolon);
	     if ($$.type) {
	       SwigType_push(t,$$.type);
	       Delete($$.type);
	     }
	     $$.type = t;
	     } 
           | pointer idcolon DSTAR notso_direct_declarator { 
	     SwigType *t = NewStringEmpty();
	     $$ = $notso_direct_declarator;
	     SwigType_add_memberpointer(t,$idcolon);
	     SwigType_push($pointer,t);
	     if ($$.type) {
	       SwigType_push($pointer,$$.type);
	       Delete($$.type);
	     }
	     $$.type = $pointer;
	     Delete(t);
	   }
           /* swig4ada: a pointer to a member which is qualified ('int Fixed::* const which;'), as a member, a variable
              or a parameter with a name. Upstream has the qualifier where the declarator has no name, and within
              brackets, alone: with a name it was a syntax error. */
           | idcolon DSTAR type_qualifier notso_direct_declarator {
	     SwigType *t = NewStringEmpty();

	     $$ = $notso_direct_declarator;
	     SwigType_add_memberpointer(t,$idcolon);
	     SwigType_push(t,$type_qualifier);
	     if ($$.type) {
	       SwigType_push(t,$$.type);
	       Delete($$.type);
	     }
	     $$.type = t;
	   }
           | pointer idcolon DSTAR type_qualifier notso_direct_declarator {
	     SwigType *t = NewStringEmpty();
	     $$ = $notso_direct_declarator;
	     SwigType_add_memberpointer(t,$idcolon);
	     SwigType_push(t,$type_qualifier);
	     SwigType_push($pointer,t);
	     if ($$.type) {
	       SwigType_push($pointer,$$.type);
	       Delete($$.type);
	     }
	     $$.type = $pointer;
	     Delete(t);
	   }
           | pointer idcolon DSTAR AND notso_direct_declarator { 
	     $$ = $notso_direct_declarator;
	     SwigType_add_memberpointer($pointer,$idcolon);
	     SwigType_add_reference($pointer);
	     if ($$.type) {
	       SwigType_push($pointer,$$.type);
	       Delete($$.type);
	     }
	     $$.type = $pointer;
	   }
           | idcolon DSTAR AND notso_direct_declarator { 
	     SwigType *t = NewStringEmpty();
	     $$ = $notso_direct_declarator;
	     SwigType_add_memberpointer(t,$idcolon);
	     SwigType_add_reference(t);
	     if ($$.type) {
	       SwigType_push(t,$$.type);
	       Delete($$.type);
	     } 
	     $$.type = t;
	   }
           
           /* Variadic versions eg. MyClasses&... myIds */
           
           |  pointer ELLIPSIS notso_direct_declarator {
              $$ = $notso_direct_declarator;
	      if ($$.type) {
		SwigType_push($pointer,$$.type);
		Delete($$.type);
	      }
	      $$.type = $pointer;
	      SwigType_add_variadic($$.type);
           }
           | pointer AND ELLIPSIS notso_direct_declarator {
              $$ = $notso_direct_declarator;
	      SwigType_add_reference($pointer);
              if ($$.type) {
		SwigType_push($pointer,$$.type);
		Delete($$.type);
	      }
	      $$.type = $pointer;
	      SwigType_add_variadic($$.type);
           }
           | pointer LAND ELLIPSIS notso_direct_declarator {
              $$ = $notso_direct_declarator;
	      SwigType_add_rvalue_reference($pointer);
              if ($$.type) {
		SwigType_push($pointer,$$.type);
		Delete($$.type);
	      }
	      $$.type = $pointer;
	      SwigType_add_variadic($$.type);
           }
           | AND ELLIPSIS notso_direct_declarator {
	     $$ = $notso_direct_declarator;
	     $$.type = NewStringEmpty();
	     SwigType_add_reference($$.type);
	     SwigType_add_variadic($$.type);
	     if ($notso_direct_declarator.type) {
	       SwigType_push($$.type,$notso_direct_declarator.type);
	       Delete($notso_direct_declarator.type);
	     }
           }
           | LAND ELLIPSIS notso_direct_declarator {
	     /* Introduced in C++11, move operator && */
             /* Adds one S/R conflict */
	     $$ = $notso_direct_declarator;
	     $$.type = NewStringEmpty();
	     SwigType_add_rvalue_reference($$.type);
	     SwigType_add_variadic($$.type);
	     if ($notso_direct_declarator.type) {
	       SwigType_push($$.type,$notso_direct_declarator.type);
	       Delete($notso_direct_declarator.type);
	     }
           }
           | idcolon DSTAR ELLIPSIS notso_direct_declarator {
	     SwigType *t = NewStringEmpty();

	     $$ = $notso_direct_declarator;
	     SwigType_add_memberpointer(t,$idcolon);
	     SwigType_add_variadic(t);
	     if ($$.type) {
	       SwigType_push(t,$$.type);
	       Delete($$.type);
	     }
	     $$.type = t;
	     } 
           | pointer idcolon DSTAR ELLIPSIS notso_direct_declarator {
	     SwigType *t = NewStringEmpty();
	     $$ = $notso_direct_declarator;
	     SwigType_add_memberpointer(t,$idcolon);
	     SwigType_add_variadic(t);
	     SwigType_push($pointer,t);
	     if ($$.type) {
	       SwigType_push($pointer,$$.type);
	       Delete($$.type);
	     }
	     $$.type = $pointer;
	     Delete(t);
	   }
           | pointer idcolon DSTAR AND ELLIPSIS notso_direct_declarator {
	     $$ = $notso_direct_declarator;
	     SwigType_add_memberpointer($pointer,$idcolon);
	     SwigType_add_reference($pointer);
	     SwigType_add_variadic($pointer);
	     if ($$.type) {
	       SwigType_push($pointer,$$.type);
	       Delete($$.type);
	     }
	     $$.type = $pointer;
	   }
           | pointer idcolon DSTAR LAND ELLIPSIS notso_direct_declarator {
	     $$ = $notso_direct_declarator;
	     SwigType_add_memberpointer($pointer,$idcolon);
	     SwigType_add_rvalue_reference($pointer);
	     SwigType_add_variadic($pointer);
	     if ($$.type) {
	       SwigType_push($pointer,$$.type);
	       Delete($$.type);
	     }
	     $$.type = $pointer;
	   }
           | idcolon DSTAR AND ELLIPSIS notso_direct_declarator {
	     SwigType *t = NewStringEmpty();
	     $$ = $notso_direct_declarator;
	     SwigType_add_memberpointer(t,$idcolon);
	     SwigType_add_reference(t);
	     SwigType_add_variadic(t);
	     if ($$.type) {
	       SwigType_push(t,$$.type);
	       Delete($$.type);
	     } 
	     $$.type = t;
	   }
           | idcolon DSTAR LAND ELLIPSIS notso_direct_declarator {
	     SwigType *t = NewStringEmpty();
	     $$ = $notso_direct_declarator;
	     SwigType_add_memberpointer(t,$idcolon);
	     SwigType_add_rvalue_reference(t);
	     SwigType_add_variadic(t);
	     if ($$.type) {
	       SwigType_push(t,$$.type);
	       Delete($$.type);
	     } 
	     $$.type = t;
	   }
           ;

notso_direct_declarator : idcolon {
                /* Note: This is non-standard C.  Template declarator is allowed to follow an identifier */
		 $$ = default_decl;
                 $$.id = Char($idcolon);
                  }
                  | NOT idcolon {
		  $$ = default_decl;
                  $$.id = Char(NewStringf("~%s",$idcolon));
                  }

/* This generates a shift-reduce conflict with constructors */
                 | LPAREN idcolon RPAREN {
		  $$ = default_decl;
                  $$.id = Char($idcolon);
                  }

/*
                  | LPAREN AND idcolon RPAREN {
		     $$ = default_decl;
                     $$.id = Char($idcolon);
                  }
*/
/* Technically, this should be LPAREN declarator RPAREN, but we get reduce/reduce conflicts */
                  | LPAREN pointer notso_direct_declarator[in] RPAREN {
		    $$ = $in;
		    if ($$.type) {
		      SwigType_push($pointer,$$.type);
		      Delete($$.type);
		    }
		    $$.type = $pointer;
                  }
                  /* swig4ada: the next six, as 'direct_declarator' has them: a function which is qualified and returns a pointer to
                     another ('int *(*f () const) ()', 'int *(C::*f () const) ()'), and a reference to a function which returns a
                     pointer ('int *(&f) (int)'). */
                  | LPAREN pointer notso_direct_declarator[in] type_qualifier RPAREN {
		    $$ = $in;
		    swig4ada_qualified_function_returns(&$$.type, $type_qualifier, $pointer);
                  }
                  | LPAREN idcolon DSTAR direct_declarator[in] type_qualifier RPAREN {
		    SwigType *t = NewStringEmpty();
		    $$ = $in;
		    SwigType_add_memberpointer(t, $idcolon);
		    swig4ada_qualified_function_returns(&$$.type, $type_qualifier, t);
                  }
                  | LPAREN AND notso_direct_declarator[in] RPAREN {
		    SwigType *t = NewStringEmpty();
		    $$ = $in;
		    SwigType_add_reference(t);
		    swig4ada_declares(&$$.type, t);
                  }
                  | LPAREN AND notso_direct_declarator[in] type_qualifier RPAREN {
		    SwigType *t = NewStringEmpty();
		    $$ = $in;
		    SwigType_add_reference(t);
		    swig4ada_qualified_function_returns(&$$.type, $type_qualifier, t);
                  }
                  | LPAREN LAND notso_direct_declarator[in] RPAREN {
		    SwigType *t = NewStringEmpty();
		    $$ = $in;
		    SwigType_add_rvalue_reference(t);
		    swig4ada_declares(&$$.type, t);
                  }
                  | LPAREN pointer AND notso_direct_declarator[in] type_qualifier RPAREN {     /* swig4ada: 'int (*const& get () const) (int);'. */
		    $$ = $in;
		    SwigType_add_reference($pointer);
		    swig4ada_qualified_function_returns(&$$.type, $type_qualifier, $pointer);
                  }
                  | LPAREN pointer AND notso_direct_declarator[in] RPAREN {
		    $$ = $in;
		    SwigType_add_reference($pointer);
		    swig4ada_declares(&$$.type, $pointer);
                  }
                  | LPAREN idcolon DSTAR declarator[in] RPAREN {     /* swig4ada: 'declarator', for 'int * (C::**f)'. */
		    SwigType *t;
		    $$ = $in;
		    t = NewStringEmpty();
		    SwigType_add_memberpointer(t,$idcolon);
		    if ($$.type) {
		      SwigType_push(t,$$.type);
		      Delete($$.type);
		    }
		    $$.type = t;
		    }
                  /* swig4ada: the next three, as 'direct_declarator' has them: 'int * (C::* const *f)', 'int * (C::**)'. */
                  | LPAREN idcolon DSTAR type_qualifier declarator[in] RPAREN {
		    SwigType *t = NewStringEmpty();
		    $$ = $in;
		    SwigType_add_memberpointer(t,$idcolon);
		    SwigType_push(t, $type_qualifier);
		    if ($$.type) {
		      SwigType_push(t,$$.type);
		      Delete($$.type);
		    }
		    $$.type = t;
		    }
                  | LPAREN idcolon DSTAR abstract_declarator[in] RPAREN {
		    SwigType *t = NewStringEmpty();
		    $$ = $in;
		    SwigType_add_memberpointer(t,$idcolon);
		    if ($$.type) {
		      SwigType_push(t,$$.type);
		      Delete($$.type);
		    }
		    $$.type = t;
		    }
                  | LPAREN idcolon DSTAR type_qualifier abstract_declarator[in] RPAREN {
		    SwigType *t = NewStringEmpty();
		    $$ = $in;
		    SwigType_add_memberpointer(t,$idcolon);
		    SwigType_push(t, $type_qualifier);
		    if ($$.type) {
		      SwigType_push(t,$$.type);
		      Delete($$.type);
		    }
		    $$.type = t;
		    }
                  | notso_direct_declarator[in] LBRACKET RBRACKET { 
		    SwigType *t;
		    $$ = $in;
		    t = NewStringEmpty();
		    SwigType_add_array(t,"");
		    if ($$.type) {
		      SwigType_push(t,$$.type);
		      Delete($$.type);
		    }
		    $$.type = t;
                  }
                  | notso_direct_declarator[in] LBRACKET array_length RBRACKET { 
		    SwigType *t;
		    $$ = $in;
		    t = NewStringEmpty();
		    SwigType_add_array(t,$array_length);
		    if ($$.type) {
		      SwigType_push(t,$$.type);
		      Delete($$.type);
		    }
		    $$.type = t;
                  }
                  | notso_direct_declarator[in] LPAREN parms RPAREN {
		    SwigType *t;
                    $$ = $in;
		    t = NewStringEmpty();
		    SwigType_add_function(t,$parms);
		    if (!$$.have_parms) {
		      $$.parms = $parms;
		      $$.have_parms = 1;
		    }
		    if (!$$.type) {
		      $$.type = t;
		    } else {
		      SwigType_push(t, $$.type);
		      Delete($$.type);
		      $$.type = t;
		    }
		  }
                  ;

direct_declarator : idcolon {
                /* Note: This is non-standard C.  Template declarator is allowed to follow an identifier */
		 $$ = default_decl;
                 $$.id = Char($idcolon);
                  }
                  
                  | NOT idcolon {
		  $$ = default_decl;
                  $$.id = Char(NewStringf("~%s",$idcolon));
                  }

/* This generate a shift-reduce conflict with constructors */
/*
                  | LPAREN idcolon RPAREN {
		  $$ = default_decl;
                  $$.id = Char($idcolon);
                  }
*/
/* Technically, this should be LPAREN declarator RPAREN, but we get reduce/reduce conflicts */
                  | LPAREN pointer direct_declarator[in] RPAREN {
		    $$ = $in;
		    if ($$.type) {
		      SwigType_push($pointer,$$.type);
		      Delete($$.type);
		    }
		    $$.type = $pointer;
                  }
                  /* swig4ada: a member function which is qualified, and returns a pointer to an array or to a function,
                     so that its qualifier stands within the brackets of the declarator ('int (*rows () const) [3];').
                     Upstream has the qualifier after the whole of a declarator alone: this was a syntax error. The
                     qualifier is put on the function, as it is after a declarator ('q(const).f().p.a(3).'). */
                  | LPAREN pointer direct_declarator[in] type_qualifier RPAREN {
		    $$ = $in;
		    swig4ada_qualified_function_returns(&$$.type, $type_qualifier, $pointer);
                  }
                  /* And one which returns a pointer to a member function ('bool (A::*own () const) () const;'). */
                  | LPAREN idcolon DSTAR direct_declarator[in] type_qualifier RPAREN {
		    SwigType *t = NewStringEmpty();
		    $$ = $in;
		    SwigType_add_memberpointer(t, $idcolon);
		    swig4ada_qualified_function_returns(&$$.type, $type_qualifier, t);
                  }
                  | LPAREN AND direct_declarator[in] RPAREN {     /* swig4ada: a function in the brackets returns the reference ('int (&f ()) [3];'). */
		    SwigType *t = NewStringEmpty();
                    $$ = $in;
		    SwigType_add_reference(t);
		    swig4ada_declares(&$$.type, t);
                  }
                  | LPAREN pointer AND direct_declarator[in] type_qualifier RPAREN {     /* swig4ada: 'int (*const& get () const) (int);'. */
		    $$ = $in;
		    SwigType_add_reference($pointer);
		    swig4ada_qualified_function_returns(&$$.type, $type_qualifier, $pointer);
                  }
                  | LPAREN pointer AND direct_declarator[in] RPAREN {     /* swig4ada: 'int (*&r) (int)'. */
		    $$ = $in;
		    SwigType_add_reference($pointer);
		    swig4ada_declares(&$$.type, $pointer);
                  }
                  | LPAREN AND direct_declarator[in] type_qualifier RPAREN {     /* swig4ada: 'int (&f () const) [3];'. */
		    SwigType *t = NewStringEmpty();
		    $$ = $in;
		    SwigType_add_reference(t);
		    swig4ada_qualified_function_returns(&$$.type, $type_qualifier, t);
                  }
                  | LPAREN LAND direct_declarator[in] RPAREN {     /* swig4ada: a function in the brackets returns the reference ('int (&f ()) [3];'). */
		    SwigType *t = NewStringEmpty();
                    $$ = $in;
		    SwigType_add_rvalue_reference(t);
		    swig4ada_declares(&$$.type, t);
                  }
                  | LPAREN idcolon DSTAR declarator RPAREN {
		    SwigType *t;
		    $$ = $declarator;
		    t = NewStringEmpty();
		    SwigType_add_memberpointer(t,$idcolon);
		    if ($$.type) {
		      SwigType_push(t,$$.type);
		      Delete($$.type);
		    }
		    $$.type = t;
		  }
                  | LPAREN idcolon DSTAR type_qualifier declarator RPAREN {
		    SwigType *t;
		    $$ = $declarator;
		    t = NewStringEmpty();
		    SwigType_add_memberpointer(t, $idcolon);
		    SwigType_push(t, $type_qualifier);
		    if ($$.type) {
		      SwigType_push(t, $$.type);
		      Delete($$.type);
		    }
		    $$.type = t;
		  }
                  | LPAREN idcolon DSTAR abstract_declarator RPAREN {
		    SwigType *t;
		    $$ = $abstract_declarator;
		    t = NewStringEmpty();
		    SwigType_add_memberpointer(t, $idcolon);
		    if ($$.type) {
		      SwigType_push(t, $$.type);
		      Delete($$.type);
		    }
		    $$.type = t;
		  }
                  | LPAREN idcolon DSTAR type_qualifier abstract_declarator RPAREN {
		    SwigType *t;
		    $$ = $abstract_declarator;
		    t = NewStringEmpty();
		    SwigType_add_memberpointer(t, $idcolon);
		    SwigType_push(t, $type_qualifier);
		    if ($$.type) {
		      SwigType_push(t, $$.type);
		      Delete($$.type);
		    }
		    $$.type = t;
		  }
                  | direct_declarator[in] LBRACKET RBRACKET { 
		    SwigType *t;
		    $$ = $in;
		    t = NewStringEmpty();
		    SwigType_add_array(t,"");
		    if ($$.type) {
		      SwigType_push(t,$$.type);
		      Delete($$.type);
		    }
		    $$.type = t;
                  }
                  | direct_declarator[in] LBRACKET array_length RBRACKET { 
		    SwigType *t;
		    $$ = $in;
		    t = NewStringEmpty();
		    SwigType_add_array(t,$array_length);
		    if ($$.type) {
		      SwigType_push(t,$$.type);
		      Delete($$.type);
		    }
		    $$.type = t;
                  }
                  | direct_declarator[in] LPAREN parms RPAREN {
		    SwigType *t;
                    $$ = $in;
		    t = NewStringEmpty();
		    SwigType_add_function(t,$parms);
		    if (!$$.have_parms) {
		      $$.parms = $parms;
		      $$.have_parms = 1;
		    }
		    if (!$$.type) {
		      $$.type = t;
		    } else {
		      SwigType_push(t, $$.type);
		      Delete($$.type);
		      $$.type = t;
		    }
		  }
                 /* User-defined string literals. eg.
                    int operator""_mySuffix(const char* val, int length) {...}
                    The whitespace form 'operator "" _suffix' is deprecated by CWG2521 (applied to
                    C++23), so SWIG emits the joined form: 'operator ""_suffix'. */
		 /* This produces one S/R conflict. */
                 | OPERATOR ID LPAREN parms RPAREN {
		    $$ = default_decl;
		    SwigType *t;
		    Append($OPERATOR, $ID);
		    $$.id = Char($OPERATOR);
		    t = NewStringEmpty();
		    SwigType_add_function(t,$parms);
		    $$.parms = $parms;
		    $$.have_parms = 1;
		    $$.type = t;
		  }
                  ;

abstract_declarator : pointer variadic_opt {
		    $$ = default_decl;
		    $$.type = $pointer;
		    if ($variadic_opt) SwigType_add_variadic($$.type);
                  }
                  | pointer direct_abstract_declarator { 
                     $$ = $direct_abstract_declarator;
                     SwigType_push($pointer,$direct_abstract_declarator.type);
		     $$.type = $pointer;
		     Delete($direct_abstract_declarator.type);
                  }
                  | pointer AND variadic_opt {
		    $$ = default_decl;
		    $$.type = $pointer;
		    SwigType_add_reference($$.type);
		    if ($variadic_opt) SwigType_add_variadic($$.type);
		  }
                  | pointer LAND variadic_opt {
		    $$ = default_decl;
		    $$.type = $pointer;
		    SwigType_add_rvalue_reference($$.type);
		    if ($variadic_opt) SwigType_add_variadic($$.type);
		  }
                  | pointer AND direct_abstract_declarator {
		    $$ = $direct_abstract_declarator;
		    SwigType_add_reference($pointer);
		    if ($$.type) {
		      SwigType_push($pointer,$$.type);
		      Delete($$.type);
		    }
		    $$.type = $pointer;
                  }
                  | pointer LAND direct_abstract_declarator {
		    $$ = $direct_abstract_declarator;
		    SwigType_add_rvalue_reference($pointer);
		    if ($$.type) {
		      SwigType_push($pointer,$$.type);
		      Delete($$.type);
		    }
		    $$.type = $pointer;
                  }
                  | direct_abstract_declarator
                  | AND direct_abstract_declarator {
		    $$ = $direct_abstract_declarator;
		    $$.type = NewStringEmpty();
		    SwigType_add_reference($$.type);
		    if ($direct_abstract_declarator.type) {
		      SwigType_push($$.type,$direct_abstract_declarator.type);
		      Delete($direct_abstract_declarator.type);
		    }
                  }
                  | LAND direct_abstract_declarator {
		    $$ = $direct_abstract_declarator;
		    $$.type = NewStringEmpty();
		    SwigType_add_rvalue_reference($$.type);
		    if ($direct_abstract_declarator.type) {
		      SwigType_push($$.type,$direct_abstract_declarator.type);
		      Delete($direct_abstract_declarator.type);
		    }
                  }
                  | AND variadic_opt {
		    $$ = default_decl;
                    $$.type = NewStringEmpty();
		    SwigType_add_reference($$.type);
		    if ($variadic_opt) SwigType_add_variadic($$.type);
                  }
                  | LAND variadic_opt {
		    $$ = default_decl;
                    $$.type = NewStringEmpty();
		    SwigType_add_rvalue_reference($$.type);
		    if ($variadic_opt) SwigType_add_variadic($$.type);
                  }
                  | idcolon DSTAR { 
		    $$ = default_decl;
		    $$.type = NewStringEmpty();
                    SwigType_add_memberpointer($$.type,$idcolon);
      	          }
                  | idcolon DSTAR type_qualifier {
		    $$ = default_decl;
		    $$.type = NewStringEmpty();
		    SwigType_add_memberpointer($$.type, $idcolon);
		    SwigType_push($$.type, $type_qualifier);
		  }
                  | pointer idcolon DSTAR { 
		    $$ = default_decl;
		    SwigType *t = NewStringEmpty();
                    $$.type = $pointer;
		    SwigType_add_memberpointer(t,$idcolon);
		    SwigType_push($$.type,t);
		    Delete(t);
                  }
                  | pointer idcolon DSTAR direct_abstract_declarator { 
		    $$ = $direct_abstract_declarator;
		    SwigType_add_memberpointer($pointer,$idcolon);
		    if ($$.type) {
		      SwigType_push($pointer,$$.type);
		      Delete($$.type);
		    }
		    $$.type = $pointer;
                  }
                  ;

/* swig4ada: the length of an array in a declarator: an expression, or '*', the length of an array of variable length which a
   prototype does not state ('int sum (int n, int (*rows) [*]);', of C99), and the first length of a parameter with the
   qualifiers of its pointer and 'static' ('int a [static 10]', 'int a [restrict static n]', 'int a [volatile]'), each of which
   was a syntax error, in upstream too (2026-12-24). The type of the first is 'a(*)', which 'swig4ada_settle_the_lengths' takes
   for one of variable length; the qualifiers and 'static' are dropped, as the first length of a parameter is no part of its type,
   which is a pointer to its element ('restrict' is dropped by the scanner). A qualifier ahead of an expression is read by 'expr',
   as the type of a cast is, after 'static' too (that the length is no cast changes nothing, as it is dropped; a rule of its own
   for 'static const n' would conflict with that of 'static n'). */
array_length   : expr {
		 $$ = $expr.val;
	       }
	       | STAR {
		 $$ = NewString("*");
	       }
	       | STATIC expr {
		 $$ = $expr.val;
	       }
	       | type_qualifier STATIC expr {
		 $$ = $expr.val;
	       }
	       | type_qualifier STAR {
		 $$ = NewString("*");
	       }
	       | type_qualifier {
		 $$ = NewStringEmpty();
	       }
	       ;

direct_abstract_declarator : direct_abstract_declarator[in] LBRACKET RBRACKET { 
		    SwigType *t;
		    $$ = $in;
		    t = NewStringEmpty();
		    SwigType_add_array(t,"");
		    if ($$.type) {
		      SwigType_push(t,$$.type);
		      Delete($$.type);
		    }
		    $$.type = t;
                  }
                  | direct_abstract_declarator[in] LBRACKET array_length RBRACKET { 
		    SwigType *t;
		    $$ = $in;
		    t = NewStringEmpty();
		    SwigType_add_array(t,$array_length);
		    if ($$.type) {
		      SwigType_push(t,$$.type);
		      Delete($$.type);
		    }
		    $$.type = t;
                  }
                  | LBRACKET RBRACKET { 
		    $$ = default_decl;
		    $$.type = NewStringEmpty();
		    SwigType_add_array($$.type,"");
                  }
                  | LBRACKET array_length RBRACKET { 
		    $$ = default_decl;
		    $$.type = NewStringEmpty();
		    SwigType_add_array($$.type,$array_length);
		  }
                  | LPAREN abstract_declarator RPAREN {
                    $$ = $abstract_declarator;
		  }
                  | direct_abstract_declarator[in] LPAREN parms RPAREN {
		    SwigType *t;
                    $$ = $in;
		    {
		      /* swig4ada: 'int (callback_fn) (void *detail)' is a parameter 'callback_fn', and not a function
			 which takes a 'callback_fn' and returns a function. */
		      char *name = swig4ada_name_in_brackets($$.id, $$.type, $$.parms);
		      if (name) {
			$$.id = name;
			Delete($$.type);
			$$.type = 0;
			$$.parms = 0;
			$$.have_parms = 0;
		      }
		    }
		    t = NewStringEmpty();
                    SwigType_add_function(t,$parms);
		    if (!$$.type) {
		      $$.type = t;
		    } else {
		      SwigType_push(t,$$.type);
		      Delete($$.type);
		      $$.type = t;
		    }
		    if (!$$.have_parms) {
		      $$.parms = $parms;
		      $$.have_parms = 1;
		    }
		  }
                  | direct_abstract_declarator[in] LPAREN parms RPAREN qualifiers_of_a_type {
		    SwigType *t;
                    $$ = $in;
		    t = NewStringEmpty();
                    SwigType_add_function(t,$parms);
		    SwigType_push(t, $qualifiers_of_a_type.qualifier);
		    if (!$$.type) {
		      $$.type = t;
		    } else {
		      SwigType_push(t,$$.type);
		      Delete($$.type);
		      $$.type = t;
		    }
		    if (!$$.have_parms) {
		      $$.parms = $parms;
		      $$.have_parms = 1;
		    }
		  }
                  | LPAREN parms RPAREN {
		    $$ = default_decl;
                    $$.type = NewStringEmpty();
                    SwigType_add_function($$.type,$parms);
		    $$.parms = $parms;
		    $$.have_parms = 1;
                  }
                  | LPAREN parms RPAREN qualifiers_of_a_type {
		    /* swig4ada: the type of a member function, 'int (int) const'. */
		    $$ = default_decl;
                    $$.type = NewStringEmpty();
                    SwigType_add_function($$.type,$parms);
		    swig4ada_part_the_ref_qualifier($qualifiers_of_a_type.qualifier);
		    SwigType_push($$.type, $qualifiers_of_a_type.qualifier);
		    $$.parms = $parms;
		    $$.have_parms = 1;
                  }
                  ;


pointer    : pointer[in] STAR type_qualifier {
	     $$ = $in;
             SwigType_add_pointer($$);
	     SwigType_push($$,$type_qualifier);
           }
	   | pointer[in] STAR {
	     $$ = $in;
	     SwigType_add_pointer($$);
	   }
	   | STAR type_qualifier {
	     $$ = NewStringEmpty();
	     SwigType_add_pointer($$);
	     SwigType_push($$,$type_qualifier);
           }
           | STAR {
	     $$ = NewStringEmpty();
	     SwigType_add_pointer($$);
           }
           ;

/* swig4ada: a pointer to a member to which there is a pointer, or a reference to a constant one: 'int C::**',
   'int *C::* const *' and 'int C::* const &'. Each was a syntax error. 'abstract_declarator' stands within brackets too,
   where what follows the pointer to a member is read by the rules of these, so that such a one with no name has a place of
   its own beside it. */
further_member_pointer : idcolon DSTAR member_pointer_tail {
	     $$ = NewStringEmpty();
	     SwigType_add_memberpointer($$,$idcolon);
	     SwigType_push($$,$member_pointer_tail);
	     Delete($member_pointer_tail);
           }
           | pointer idcolon DSTAR member_pointer_tail {
	     $$ = $pointer;
	     SwigType_add_memberpointer($$,$idcolon);
	     SwigType_push($$,$member_pointer_tail);
	     Delete($member_pointer_tail);
           }
           ;

member_pointer_tail : pointer
           | pointer AND {
	     $$ = $pointer;
	     SwigType_add_reference($$);
           }
           | pointer LAND {
	     $$ = $pointer;
	     SwigType_add_rvalue_reference($$);
           }
           | type_qualifier AND {
	     $$ = $type_qualifier;
	     SwigType_add_reference($$);
           }
           | type_qualifier LAND {     /* 'int C::* const &&' */
	     $$ = $type_qualifier;
	     SwigType_add_rvalue_reference($$);
           }
           | type_qualifier pointer {
	     $$ = $type_qualifier;
	     SwigType_push($$,$pointer);
	     Delete($pointer);
           }
           | type_qualifier pointer AND {
	     $$ = $type_qualifier;
	     SwigType_push($$,$pointer);
	     SwigType_add_reference($$);
	     Delete($pointer);
           }
           ;

unnamed_declarator : abstract_declarator
           | direct_abstract_declarator ELLIPSIS {     /* A pack of the types of functions, 'T (int)...'. */
	     $$ = $direct_abstract_declarator;
	     SwigType_add_variadic($$.type);
           }
           | idcolon DSTAR AND {     /* 'int C::*&' */
	     $$ = default_decl;
	     $$.type = NewStringEmpty();
	     SwigType_add_memberpointer($$.type,$idcolon);
	     SwigType_add_reference($$.type);
           }
           | idcolon DSTAR LAND {     /* 'int C::*&&' */
	     $$ = default_decl;
	     $$.type = NewStringEmpty();
	     SwigType_add_memberpointer($$.type,$idcolon);
	     SwigType_add_rvalue_reference($$.type);
           }
           | pointer idcolon DSTAR AND {
	     $$ = default_decl;
	     $$.type = $pointer;
	     SwigType_add_memberpointer($$.type,$idcolon);
	     SwigType_add_reference($$.type);
           }
           | idcolon DSTAR direct_abstract_declarator {     /* 'int C::* [3]' */
	     $$ = $direct_abstract_declarator;
	     SwigType *t = NewStringEmpty();
	     SwigType_add_memberpointer(t,$idcolon);
	     SwigType_push(t,$$.type);
	     Delete($$.type);
	     $$.type = t;
           }
           | idcolon DSTAR type_qualifier direct_abstract_declarator {
	     $$ = $direct_abstract_declarator;
	     SwigType *t = NewStringEmpty();
	     SwigType_add_memberpointer(t,$idcolon);
	     SwigType_push(t,$type_qualifier);
	     SwigType_push(t,$$.type);
	     Delete($$.type);
	     $$.type = t;
           }
           | further_member_pointer {
	     $$ = default_decl;
	     $$.type = $further_member_pointer;
           }
           | further_member_pointer direct_abstract_declarator {
	     $$ = $direct_abstract_declarator;
	     SwigType_push($further_member_pointer,$$.type);
	     Delete($$.type);
	     $$.type = $further_member_pointer;
           }
           ;

/* swig4ada: what follows the parameters of the type of a function, which may be 'noexcept' since C++17 ('using F = void (int)
   noexcept (true);'): a syntax error, upstream. 'noexcept (false)' says nothing, and one of a condition is not said of the type,
   as it is not known: a function of either kind may be given where the type has none. */
qualifiers_of_a_type : cv_ref_qualifier
               | noexcept_of_a_type {
		  $$ = default_dtype;
		  $$.qualifier = NewStringEmpty();
		  if ($noexcept_of_a_type) swig4ada_add_noexcept($$.qualifier);
	       }
               | cv_ref_qualifier noexcept_of_a_type {
		  $$ = $cv_ref_qualifier;
		  if ($noexcept_of_a_type) swig4ada_add_noexcept($$.qualifier);
	       }
	       ;

noexcept_of_a_type : NOEXCEPT %expect 1 { $$ = 1; }
	       | NOEXCEPT LPAREN expr RPAREN { $$ = $expr.val && Equal($expr.val, "true"); }
	       ;

/* cv-qualifier plus C++11 ref-qualifier for non-static member functions */
cv_ref_qualifier : type_qualifier {
		  $$.qualifier = $type_qualifier;
	       }
	       | type_qualifier ref_qualifier {
		  $$.qualifier = $type_qualifier;
		  $$.refqualifier = $ref_qualifier;
		  SwigType_push($$.qualifier, $ref_qualifier);
	       }
	       | ref_qualifier {
		  $$.qualifier = NewStringEmpty();
		  $$.refqualifier = $ref_qualifier;
		  SwigType_push($$.qualifier, $ref_qualifier);
	       }
	       ;

ref_qualifier : AND {
	          $$ = NewStringEmpty();
	          SwigType_add_reference($$);
	       }
	       | LAND {
	          $$ = NewStringEmpty();
	          SwigType_add_rvalue_reference($$);
	       }
	       ;

type_qualifier : type_qualifier_raw {
	          $$ = NewStringEmpty();
	          if ($type_qualifier_raw) SwigType_add_qualifier($$,$type_qualifier_raw);
               }
               | type_qualifier[in] type_qualifier_raw {
		  $$ = $in;
	          if ($type_qualifier_raw) SwigType_add_qualifier($$,$type_qualifier_raw);
               }
               ;

type_qualifier_raw :  CONST_QUAL { $$ = "const"; }
                   |  VOLATILE { $$ = "volatile"; }
                   |  REGISTER { $$ = 0; }
                   ;

/* Data type must be a built in type or an identifier for user-defined types
   This type can be preceded by a modifier. */

type            : rawtype %expect 5 {
                   $$ = $rawtype;
                   Replace($$,"typename ","", DOH_REPLACE_ANY);
                }
                ;

rawtype        : type_qualifier type_right {
                   $$ = $type_right;
	           qualify_type($$,$type_qualifier);
               }
	       | type_right
               | type_right type_qualifier {
		  $$ = $type_right;
	          qualify_type($$,$type_qualifier);
	       }
               | type_right CONSTEXPR {
		  /* swig4ada: the specifiers of a declaration may come in any order, and 'constexpr' after the type is
		     as it is ahead of it. Upstream's grammar has it ahead alone, and took the other for a syntax error,
		     which ended the reading of the header. */
		  $$ = $type_right;
		  constexpr_after_type = 1;
	       }
               | type_qualifier[type_qualifier1] type_right type_qualifier[type_qualifier2] {
		  $$ = $type_right;
	          qualify_type($$,$type_qualifier2);
	          qualify_type($$,$type_qualifier1);
	       }
	       | rawtype[in] ELLIPSIS {
		  $$ = $in;
		  SwigType_add_variadic($$);
	       }
               ;

type_right     : primitive_type
               | TYPE_BOOL
               | TYPE_VOID
               | c_enum_key idcolon { $$ = NewStringf("enum %s", $idcolon); }

               | idcolon %expect 1 {
		  $$ = $idcolon;
               }
               | cpptype idcolon %expect 1 {
		 $$ = NewStringf("%s %s", $cpptype, $idcolon);
               }
               | decltype
               | TYPENAME decltype { $$ = $decltype; }     /* swig4ada: 'typename decltype (f (0))::type' */
               ;

/* swig4ada: a member of the type which 'decltype' gives ('decltype (f (0))::value'): upstream read it for a type and the name which
   is declared with it, so that it could be no operand. */
decltype       : decltype_alone %expect 1
               | decltype_alone NONID DCOLON idtemplatetemplate {
		 $$ = NewStringf("%s::%s", $decltype_alone, $idtemplatetemplate);
	       }
               | decltype_alone NONID DCOLON idtemplatetemplate idcolontail {
		 $$ = NewStringf("%s::%s%s", $decltype_alone, $idtemplatetemplate, $idcolontail);
		 Delete($idcolontail);
	       }
	       ;

decltype_alone : DECLTYPE LPAREN <str>{
		 $$ = get_raw_text_balanced('(', ')');
		 if (!$$) {     /* swig4ada: at the line of it, and not at the end of the input. */
		   Swig_error(cparse_file, cparse_line, "Missing ')'. Reached end of input.\n");
		   Exit(EXIT_FAILURE);
		 }
		 if (swig4ada_typeof_written())     /* swig4ada: of the word which was read, as an expression in the brackets may have its own. */
		   Setmeta($$, "swig4ada:typeof", swig4ada_typeof_written() == 3 ? "underlying" : swig4ada_typeof_written() == 2 ? "unqual" : "1");
	       }[expr] <intvalue>{
		 $$ = bracket_depth();     /* swig4ada */
		 if (swig4ada_is_the_name_of_a_type($expr)) {
		   scanner_next_token(TYPE_NAMED);
		   Setmeta($expr, "swig4ada:of_a_type", "1");
		 }
	       } decltypeexpr {
		 String *expr = $expr;
		 int of_typeof = Getmeta(expr, "swig4ada:typeof") != 0;     /* swig4ada */
		 int is_unqual = of_typeof && Equal(Getmeta(expr, "swig4ada:typeof"), "unqual");     /* swig4ada */
		 if (of_typeof && Equal(Getmeta(expr, "swig4ada:typeof"), "underlying")) {
		   /* swig4ada: GCC's '__underlying_type (T)', whose type the compiler alone knows, as it may differ from that which the
		      literals have: it is written as it is, as a type which nothing knows, and the brackets were read as for a 'typeof'. */
		   swig4ada_part_the_brackets(expr);
		   $$ = NewStringf("__underlying_type%s", expr);
		   of_typeof = 0;
		   is_unqual = 0;
		 } else if ($decltypeexpr) {
		   $$ = $decltypeexpr;
		 } else if (!of_typeof && swig4ada_is_left_to_the_instance(expr)) {
		   /* swig4ada: one which names a parameter of the template, or whose type does, is left to each instance, which works it
		      out with the arguments, and says there where it is not worked out. */
		   swig4ada_part_the_brackets(expr);
		   $$ = NewStringf("decltype%s", expr);
		 } else if (($$ = swig4ada_type_of_decltype(expr))) {     /* swig4ada: the type of '*p', 'table [0]', 'p->next'. */
		 } else {
		   swig4ada_part_the_brackets(expr);     /* swig4ada */
		   /* swig4ada: C has no 'decltype', and a 'typeof' is written as it was, as it may be of a type which the tool is not shown
		      ('__typeof__ (FILE)'), of which 'decltype' is no type. */
		   $$ = NewStringf(cparse_cplusplus && !of_typeof ? "decltype%s" : is_unqual ? "__typeof_unqual__%s" : "__typeof__%s", expr);
		   of_typeof = 0;
		   is_unqual = 0;     /* The spelling of GCC, which a wrapper of C takes in every standard. */
		   /* expr includes parentheses but don't include them in the warning message. */
		   Delitem(expr, 0);
		   Delitem(expr, DOH_END);
		   Swig_warning(WARN_CPP11_DECLTYPE, cparse_file, cparse_line, "Unable to deduce decltype for '%s'.\n", expr);
		 }
		 if (of_typeof && !Getmeta(expr, "swig4ada:of_a_type") && (SwigType_isreference($$) || SwigType_isrvalue_reference($$))) {
		   /* swig4ada: 'typeof' of an expression gives no reference, where 'decltype' of one which is an lvalue does ('*p'), as GCC has
		      it. Of a type it gives that type ('__typeof__ (int &)'). */
		   $$ = Copy($$);
		   if (SwigType_isreference($$))
		     SwigType_del_reference($$);
		   else
		     SwigType_del_rvalue_reference($$);
		 }
		 if (is_unqual)
		   $$ = swig4ada_unqualified($$);     /* swig4ada */
		 Delete(expr);
	       }
	       ;

decltypeexpr   : expr RPAREN {
		 /* swig4ada: a text is an array of constant characters, and 'decltype' gives a reference to it. It was taken for a pointer,
		    and the wrapper did not compile. */
		 if ($expr.type == T_STRING && $expr.stringval)
		   $$ = NewStringf("r.a(%d).q(const).char", Len($expr.stringval) + 1);
		 else
		   $$ = deduce_type(&$expr);     /* The address of a character is a T_STRING too. */
	       }
	       | TYPE_NAMED rawtype parameter_declarator RPAREN {     /* swig4ada: 'typeof (char **)', which upstream does not read. */
		 $$ = Copy($rawtype);
		 collapse_references($$, $parameter_declarator.type);
		 SwigType_push($$, $parameter_declarator.type);
	       }
	       | error {
		 /* Avoid a parse error if we can't parse the expression
		  * decltype() is applied to.
		  *
		  * Set $$ to 0 here to trigger the decltype rule above to
		  * issue a warning.
		  *
		  * swig4ada: what is passed over ends with the bracket which closes that of 'decltype', whose depth is below this
		  * rule on the stack. Upstream read up to the next closing bracket, and then on to the one which closed another.
		  */
		 $$ = 0;
		 if (skip_to_bracket_depth($<intvalue>0) < 0) Exit(EXIT_FAILURE);
		 yyclearin;
		 yyerrok;
	       }
	       ;

primitive_type : primitive_type_list {
		 String *type = $primitive_type_list.type;
		 if (!type) type = NewString("int");
		 if ($primitive_type_list.us) {
		   $$ = NewStringf("%s %s", $primitive_type_list.us, type);
		   Delete($primitive_type_list.us);
                   Delete(type);
		 } else {
                   $$ = type;
		 }
		 if (Cmp($$,"signed int") == 0) {
		   Delete($$);
		   $$ = NewString("int");
                 } else if (Cmp($$,"signed long") == 0) {
		   Delete($$);
                   $$ = NewString("long");
                 } else if (Cmp($$,"signed short") == 0) {
		   Delete($$);
		   $$ = NewString("short");
		 } else if (Cmp($$,"signed long long") == 0) {
		   Delete($$);
		   $$ = NewString("long long");
		 }
               }
               ;

primitive_type_list : type_specifier
               | type_specifier primitive_type_list[in] {
                    if ($type_specifier.us && $in.us) {
		      Swig_error(cparse_file, cparse_line, "Extra %s specifier.\n", $in.us);
		    }
                    $$ = $in;
                    if ($type_specifier.us) $$.us = $type_specifier.us;
		    if ($type_specifier.type) {
		      if (!$in.type) $$.type = $type_specifier.type;
		      else {
			int err = 0;
			if ((Cmp($type_specifier.type,"long") == 0)) {
			  if ((Cmp($in.type,"long") == 0) || (Strncmp($in.type,"double",6) == 0)) {
			    $$.type = NewStringf("long %s", $in.type);
			  } else if (Cmp($in.type,"int") == 0) {
			    $$.type = $type_specifier.type;
			  } else {
			    err = 1;
			  }
			} else if ((Cmp($type_specifier.type,"short")) == 0) {
			  if (Cmp($in.type,"int") == 0) {
			    $$.type = $type_specifier.type;
			  } else {
			    err = 1;
			  }
			} else if (Cmp($type_specifier.type,"int") == 0) {
			  $$.type = $in.type;
			} else if (Cmp($type_specifier.type,"double") == 0) {
			  if (Cmp($in.type,"long") == 0) {
			    $$.type = NewString("long double");
			  } else if (Cmp($in.type,"_Complex") == 0) {
			    $$.type = NewString("double _Complex");
			  } else {
			    err = 1;
			  }
			} else if (Cmp($type_specifier.type,"float") == 0) {
			  if (Cmp($in.type,"_Complex") == 0) {
			    $$.type = NewString("float _Complex");
			  } else {
			    err = 1;
			  }
			} else if (Cmp($type_specifier.type,"_Complex") == 0) {
			  $$.type = NewStringf("%s _Complex", $in.type);
			} else {
			  err = 1;
			}
			if (err) {
			  Swig_error(cparse_file, cparse_line, "Extra %s specifier.\n", $type_specifier.type);
			}
		      }
		    }
               }
               ; 


type_specifier : TYPE_INT { 
		    $$.type = NewString("int");
                    $$.us = 0;
               }
               | TYPE_SHORT { 
                    $$.type = NewString("short");
                    $$.us = 0;
                }
               | TYPE_LONG { 
                    $$.type = NewString("long");
                    $$.us = 0;
                }
               | TYPE_CHAR { 
                    $$.type = NewString("char");
                    $$.us = 0;
                }
               | TYPE_WCHAR { 
                    $$.type = NewString("wchar_t");
                    $$.us = 0;
                }
               | TYPE_FLOAT { 
                    $$.type = NewString("float");
                    $$.us = 0;
                }
               | TYPE_DOUBLE { 
                    $$.type = NewString("double");
                    $$.us = 0;
                }
               | TYPE_SIGNED { 
                    $$.us = NewString("signed");
                    $$.type = 0;
                }
               | TYPE_UNSIGNED { 
                    $$.us = NewString("unsigned");
                    $$.type = 0;
                }
               | TYPE_COMPLEX { 
                    $$.type = NewString("_Complex");
                    $$.us = 0;
                }
               | TYPE_NON_ISO_INT8 { 
                    $$.type = NewString("__int8");
                    $$.us = 0;
                }
               | TYPE_NON_ISO_INT16 { 
                    $$.type = NewString("__int16");
                    $$.us = 0;
                }
               | TYPE_NON_ISO_INT32 { 
                    $$.type = NewString("__int32");
                    $$.us = 0;
                }
               | TYPE_NON_ISO_INT64 { 
                    $$.type = NewString("__int64");
                    $$.us = 0;
                }
               ;

definetype     : expr
               | default_delete
               ;

default_delete : deleted_definition
                | explicit_default
		;

/* For C++ deleted definition '= delete' */
deleted_definition : DELETE_KW {
		  $$ = default_dtype;
		  $$.val = NewString("delete");
		  $$.type = T_STRING;
		}
		;

/* For C++ explicitly defaulted functions '= default' */
explicit_default : DEFAULT {
		  $$ = default_dtype;
		  $$.val = NewString("default");
		  $$.type = T_STRING;
		}
		;

/* Some stuff for handling enums */

ename          :  identifier
	       |  %empty { $$ = 0; }
	       ;

constant_directives : constant_directive
		| constant_directive constant_directives
		;

optional_ignored_defines
		: constant_directives
		| %empty
		;

/* swig4ada: the '#define's which stand between the '=' and the value of an enumerator ('swig4ada_in_enum_body'). */
optional_enum_value_defines
		: constant_directives
		| %empty
		;

/* Enum lists - any #define macros (constant directives) within the enum list are ignored. Trailing commas accepted. */

/*
   Note that "_last" attribute is not supposed to be set on the last enum element, as might be expected from its name, but on the _first_ one, and _only_ on it,
   so we propagate it back to the first item while parsing and reset it on all the subsequent ones.
 */

enumlist	: enumlist_item {
		  Setattr($enumlist_item,"_last",$enumlist_item);
		  $$ = $enumlist_item;
		}
		| enumlist_item DOXYGENPOSTSTRING {
		  Setattr($enumlist_item,"_last",$enumlist_item);
		  set_comment($enumlist_item, $DOXYGENPOSTSTRING);
		  $$ = $enumlist_item;
		}
		| enumlist_item DOXYGENSTRING {
		  Setattr($enumlist_item, "_last", $enumlist_item);
		  /* Misplaced doxygen string, attach it to previous parameter, like Doxygen does */
		  set_comment($enumlist_item, $DOXYGENSTRING);
		  $$ = $enumlist_item;
		}
		| enumlist_item COMMA enumlist[in] {
		  if ($in) {
		    set_nextSibling($enumlist_item, $in);
		    Setattr($enumlist_item,"_last",Getattr($in,"_last"));
		    Setattr($in,"_last",NULL);
		  } else {
		    Setattr($enumlist_item,"_last",$enumlist_item);
		  }
		  $$ = $enumlist_item;
		}
		| enumlist_item DOXYGENPOSTSTRING COMMA enumlist[in] {
		  if ($in) {
		    set_nextSibling($enumlist_item, $in);
		    Setattr($enumlist_item,"_last",Getattr($in,"_last"));
		    Setattr($in,"_last",NULL);
		  } else {
		    Setattr($enumlist_item,"_last",$enumlist_item);
		  }
		  set_comment($enumlist_item, $DOXYGENPOSTSTRING);
		  $$ = $enumlist_item;
		}
		| enumlist_item COMMA DOXYGENPOSTSTRING enumlist[in] {
		  if ($in) {
		    set_nextSibling($enumlist_item, $in);
		    Setattr($enumlist_item,"_last",Getattr($in,"_last"));
		    Setattr($in,"_last",NULL);
		  } else {
		    Setattr($enumlist_item,"_last",$enumlist_item);
		  }
		  set_comment($enumlist_item, $DOXYGENPOSTSTRING);
		  $$ = $enumlist_item;
		}
		| optional_ignored_defines {
		  $$ = 0;
		}
		;

enumlist_item	: optional_ignored_defines edecl_with_dox optional_ignored_defines {
		  $$ = $edecl_with_dox;
		}
		;

edecl_with_dox	: edecl
		| DOXYGENSTRING edecl {
		  $$ = $edecl;
		  set_comment($edecl, $DOXYGENSTRING);
		}
		;

edecl          :  identifier {
		   SwigType *type = NewSwigType(T_INT);
		   $$ = new_node("enumitem");
		   Setattr($$,"name",$identifier);
		   Setattr($$,"type",type);
		   SetFlag($$,"feature:immutable");
		   Delete(type);
		 }
                 | identifier EQUAL optional_enum_value_defines etype {
		   /* swig4ada: 'optional_enum_value_defines', for a '#define' which stands ahead of the value. */
		   SwigType *type = NewSwigType($etype.type == T_BOOL ? T_BOOL : ($etype.type == T_CHAR ? T_CHAR : T_INT));
		   $$ = new_node("enumitem");
		   Setattr($$,"name",$identifier);
		   Setattr($$,"type",type);
		   SetFlag($$,"feature:immutable");
		   Setattr($$,"enumvalue", $etype.val);
		   if ($etype.stringval) {
		     Setattr($$, "enumstringval", $etype.stringval);
		   }
		   if ($etype.numval) {
		     Setattr($$, "enumnumval", $etype.numval);
		   }
		   Setattr($$,"value",$identifier);
		   Delete(type);
                 }
                 ;

etype            : expr {
                   $$ = $expr;
		   /* We get T_USER here for a typedef - unfortunately we can't
		    * currently resolve typedefs at this stage of parsing. */
		   if (($$.type != T_INT) && ($$.type != T_UINT) &&
		       ($$.type != T_LONG) && ($$.type != T_ULONG) &&
		       ($$.type != T_LONGLONG) && ($$.type != T_ULONGLONG) &&
		       ($$.type != T_SHORT) && ($$.type != T_USHORT) &&
		       ($$.type != T_SCHAR) && ($$.type != T_UCHAR) &&
		       ($$.type != T_CHAR) && ($$.type != T_BOOL) &&
		       ($$.type != T_WCHAR) &&     /* swig4ada: 'enum { WIDE = L'a' };' is C too, and ended the run. */
		       ($$.type != T_UNKNOWN) && ($$.type != T_USER)) {
		     Swig_error(cparse_file,cparse_line,"Type error. Expecting an integral type\n");
		   }
                }
               ;

/* Arithmetic expressions.  Used for constants, C++ templates, and other cool stuff. */

expr           : valexpr
               | type %expect 1 {
		 Node *n;
		 $$ = default_dtype;
		 $$.val = $type;
		 $$.type = T_UNKNOWN;
		 {
		   int code = SwigType_type($type);     /* swig4ada */
		   if (code != T_USER && code != T_UNKNOWN && code != T_VOID && code != T_STRING && code != T_WSTRING
		       && !SwigType_ispointer($type) && !SwigType_isreference($type) && !SwigType_isrvalue_reference($type)
		       && !SwigType_isarray($type) && !SwigType_isqualifier($type) && !SwigType_isfunction($type))
		     $$.standard_type = code;
		 }
		 /* Check if value is in scope */
		 n = Swig_symbol_clookup($type,0);
		 if (n) {
                   /* A band-aid for enum values used in expressions. */
                   if (Strcmp(nodeType(n),"enumitem") == 0) {
                     String *q = Swig_symbol_qualified(n);
                     if (q) {
                       $$.val = NewStringf("%s::%s", q, Getattr(n,"name"));
		       $$.type = SwigType_type(Getattr(n, "type"));
                       Delete(q);
                     }
		   } else {
		     SwigType *type = Getattr(n, "type");
		     if (type) {
		       $$.type = SwigType_type(type);
		     }
		   }
		 }
               }
	       ;

/* swig4ada: the scanner tells the second where the arguments of a template stand, as a function type could be meant there. */
opens_a_call   : LPAREN
               | CALL_LPAREN
               ;

/* member access expressions and function calls */
exprmem        : idcolon ARROW ID {
		 $$ = default_dtype;
		 $$.val = NewStringf("%s->%s", $idcolon, $ID);
	       }
	       | exprmem[in] ARROW ID {
		 $$ = $in;
		 Printf($$.val, "->%s", $ID);
	       }
	       | idcolon PERIOD ID {
		 $$ = default_dtype;
		 $$.val = NewStringf("%s.%s", $idcolon, $ID);
	       }
	       | exprmem[in] PERIOD ID {
		 $$ = $in;
		 Printf($$.val, ".%s", $ID);
	       }
	       | exprmem[in] LPAREN {
		 if (skip_balanced('(', ')') < 0) Exit(EXIT_FAILURE);
		 $$ = $in;
		 append_expr_from_scanner($$.val);
	       }
	       | exprmem[in] LBRACKET {     /* swig4ada: an element of what a call gives ('string<S::get()[N]...>', of Boost's Hana), which
					       stands among the arguments of a template, where the grammar reads them. What is in the
					       brackets is not read, as of a string. */
		 if (skip_balanced('[', ']') < 0) Exit(EXIT_FAILURE);
		 $$ = $in;
		 $$.type = T_UNKNOWN;
		 append_expr_from_scanner($$.val);
	       }
	       | user_literal PERIOD ID {     /* swig4ada */
		 $$ = default_dtype;
		 $$.type = T_UNKNOWN;
		 $$.val = NewStringf("%s.%s", $user_literal, $ID);
	       }
	       | LAMBDA {
		 $$ = default_dtype;
		 $$.type = T_UNKNOWN;
		 $$.val = NewString($LAMBDA);
		 swig4ada_part_the_brackets($$.val);
	       }
	       | NAMED_CAST less_valparms_greater opens_a_call {
		 /* swig4ada: upstream takes 'static_cast<int>' for a type, and in the arguments of a template, where a type may
		  * stand, 'static_cast<int> (3)' for a function which returns it. */
		 String *cast = NewStringf("%s%s", $NAMED_CAST, $less_valparms_greater);
		 String *qty = Swig_symbol_type_qualify(cast, 0);
		 if (skip_balanced('(', ')') < 0) Exit(EXIT_FAILURE);
		 $$ = default_dtype;
		 $$.type = T_UNKNOWN;
		 $$.val = SwigType_namestr(qty);
		 append_expr_from_scanner($$.val);
		 Delete(qty);
		 Delete(cast);
		 Delete($less_valparms_greater);
	       }
	       | NAME_LPAREN idcolon RPAREN LPAREN {     /* swig4ada: '(L::max) ()' */
		 SwigType *qty = Swig_symbol_type_qualify($idcolon, 0);
		 $$ = default_dtype;
		 $$.type = T_UNKNOWN;
		 if (skip_balanced('(', ')') < 0) Exit(EXIT_FAILURE);
		 $$.val = NewStringf("(%s)", SwigType_namestr(qty));
		 append_expr_from_scanner($$.val);
		 Delete(qty);
	       }
	       | type opens_a_call {
		 $$ = default_dtype;
		 if (skip_balanced('(', ')') < 0) Exit(EXIT_FAILURE);

		 String *qty = Swig_symbol_type_qualify($type, 0);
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
		 $$.type = SwigType_type(qty);
		 if ($$.type == T_USER) $$.type = T_UNKNOWN;
		 $$.unary_arg_type = 0;

		 $$.val = qty;
		 append_expr_from_scanner($$.val);
	       }
	       | type LBRACE {
		 /* swig4ada: 'Cmp {}', 'long {3}'. As upstream has it since 4.6.0. */
		 String *qty;
		 if (skip_balanced('{', '}') < 0) Exit(EXIT_FAILURE);
		 $$ = default_dtype;
		 qty = Swig_symbol_type_qualify($type, 0);
		 if (SwigType_istemplate(qty)) {
		   String *nstr = SwigType_namestr(qty);
		   Delete(qty);
		   qty = nstr;
		 }
		 $$.type = SwigType_type(qty);
		 if ($$.type == T_USER) $$.type = T_UNKNOWN;
		 $$.val = qty;
		 append_expr_from_scanner($$.val);
	       }
	       ;

/* ------------------------------------------------------------
   C++20 constraint-expression and requires-expression productions.

   The constraint grammar has its own logical-or / logical-and / primary
   layering, distinct from the regular C++ expression grammar (which uses
   '||' and '&&' too but reaches them through valexpr).  Keeping the two
   subgrammars disjoint avoids shift/reduce conflicts: nothing in the
   constraint subgrammar reduces from valexpr or vice versa.

   constraint_primary uses idcolon directly for concept-ids; idcolon's
   existing 'identifier less_valparms_greater' alternative covers
   concept-id template-argument-lists like 'Numeric<T>' without needing
   a separate LESSTHAN production here.

   The requirement-body of a requires-expression is captured opaquely at
   the scanner level: SWIG does not need to evaluate the individual
   requirements, and reusing valexpr inside the requirement grammar
   would reintroduce expression vs constraint conflicts.  parse_requirement_seq()
   in cscanner.c walks the captured text and returns a chain of structured
   "requirement" nodes (kind="simple"/"type"/"compound"/"nested").
   ------------------------------------------------------------ */
constraint     : constraint_or
               ;

constraint_or  : constraint_and
               | constraint_or LOR constraint_and {
                    $$ = Constraint_combine("or", $1, $3);
                 }
               ;

constraint_and : constraint_primary
               | constraint_and LAND constraint_primary {
                    $$ = Constraint_combine("and", $1, $3);
                 }
               ;

constraint_primary : idcolon {
                    /* idcolon's value is a SwigType encoded concept-id (e.g. 'AllNumeric<(T,v.Rest)>'),
                       so it lives on a "type" attribute, not "name". */
                    $$ = Constraint_new_atom("concept-id");
                    Setattr($$, "type", $idcolon);
                 }
               | LPAREN <node>{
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
                    $$ = Constraint_new_atom("expression");
                    Setattr($$, "value", captured);
                    Delete(captured);
                 }[atom] {
                    $$ = $atom;
                 }
               | NUM_BOOL {     /* swig4ada: 'requires true', as upstream has it since its 4.6.0. */
                    $$ = Constraint_new_atom("expression");
                    Setattr($$, "value", $NUM_BOOL.val);
                 }
               | requires_expression {
                    $$ = Constraint_new_atom("requires-expression");
                    appendChild($$, $requires_expression);
                 }
               ;

requires_expression : REQUIRES requirement_parameter_list_opt requirement_body {
                    $$ = Constraint_new_requires_expression();
                    if ($requirement_parameter_list_opt)
                      Setattr($$, "parms", $requirement_parameter_list_opt);
                    {
                      Node *r = $requirement_body;
                      while (r) {
                        Node *next = nextSibling(r);
                        set_nextSibling(r, 0);
                        set_previousSibling(r, 0);
                        appendChild($$, r);
                        r = next;
                      }
                    }
                 }
               ;

requirement_parameter_list_opt : LPAREN parms RPAREN {
                    $$ = $parms;
                 }
               | %empty {
                    $$ = 0;
                 }
               ;

requirement_body : LBRACE {
                    if (skip_balanced('{', '}') < 0) Exit(EXIT_FAILURE);
                    $$ = parse_requirement_seq(scanner_ccode);
                 }
               ;

/* Non-compound expression */
/* swig4ada: a member of what is in brackets ('(origin + step).x', '(12_km).count ()'), and what follows it. It is no 'exprmem', which
   may follow 'sizeof' with no brackets of its own. */
member_of_brackets : LPAREN expr RPAREN PERIOD ID {
		 $$ = NewStringf("(%s).%s", $expr.val, $ID);
	       }
	       | LPAREN expr RPAREN ARROW ID {
		 $$ = NewStringf("(%s)->%s", $expr.val, $ID);
	       }
	       | member_of_brackets[in] PERIOD ID {
		 $$ = $in;
		 Printf($$, ".%s", $ID);
	       }
	       | member_of_brackets[in] ARROW ID {
		 $$ = $in;
		 Printf($$, "->%s", $ID);
	       }
	       | member_of_brackets[in] LPAREN {
		 if (skip_balanced('(', ')') < 0) Exit(EXIT_FAILURE);
		 $$ = $in;
		 append_expr_from_scanner($$);
	       }
	       ;

/* swig4ada: the last of several strings which stand side by side may have the suffix, which is then of them all. */
user_literal   : USER_LITERAL
	       | string USER_LITERAL {
		  $$ = NewStringf("\"%(escape)s\" %s", $string, $USER_LITERAL);
		  Delete($USER_LITERAL);
	       }
	       | wstring USER_LITERAL {
		  $$ = NewStringf("L\"%(escape)s\" %s", $wstring, $USER_LITERAL);
		  Delete($USER_LITERAL);
	       }
	       ;

exprsimple     : exprnum
               | exprmem
               | string {
		  $$ = default_dtype;
		  $$.stringval = $string;
		  $$.val = NewStringf("\"%(escape)s\"", $string);
		  $$.type = T_STRING;
	       }
	       | string LBRACKET {     /* swig4ada: a character of a string ('enum { is_utf8 = "\u00A7"[1] == '\xA7' };'). What is in the brackets is not read. */
		  if (skip_balanced('[', ']') < 0) Exit(EXIT_FAILURE);
		  $$ = default_dtype;
		  $$.val = NewStringf("\"%(escape)s\"%s", $string, scanner_ccode);
		  Clear(scanner_ccode);
		  $$.type = T_UNKNOWN;
	       }
	       | wstring {
		  $$ = default_dtype;
		  $$.stringval = $wstring;
		  $$.val = NewStringf("L\"%(escape)s\"", $wstring);
		  $$.type = T_WSTRING;
	       }
	       | CHARCONST {
		  $$ = default_dtype;
		  $$.val = NewStringf("'%(escape)s'", $CHARCONST);
		  if (Len($CHARCONST) > 1) {
		    /* A multicharacter constant, e.g. 'ab', has type int per the C and
		     * C++ standards (unlike a single-character literal, which has type
		     * char in C++). Its value is implementation-defined. */
		    $$.type = T_INT;
		  } else {
		    $$.stringval = $CHARCONST;
		    $$.type = T_CHAR;
		  }
	       }
	       | WCHARCONST {
		  /* swig4ada: the literal is written with its own prefix ('u', 'U', 'u8'), where upstream writes each as
		   * 'L'...'': the Ada module tells a character of UTF-16 or of UTF-32 from a wide one by it. */
		  String *prefix = Getmeta($WCHARCONST, "prefix");
		  $$ = default_dtype;
		  $$.stringval = $WCHARCONST;
		  $$.val = NewStringf("%s'%(escape)s'", (prefix && Len(prefix)) ? Char(prefix) : "L", $WCHARCONST);
		  $$.type = T_WCHAR;
	       }

	       | user_literal {     /* swig4ada: the call of a function, whose type and value are not known. */
		  $$ = default_dtype;
		  $$.val = $user_literal;
		  $$.type = T_UNKNOWN;
	       }

	       /* In sizeof(X) X can be a type or expression.  We don't actually
		* need to parse X as the type of sizeof is always size_t (which
		* SWIG handles as T_ULONG), so we just skip to the closing ')' and
		* grab the skipped text to use in the value of the expression.
		*/
	       | SIZEOF LPAREN {
		  if (skip_balanced('(', ')') < 0) Exit(EXIT_FAILURE);
		  $$ = default_dtype;
		  $$.val = NewString("sizeof");
		  append_expr_from_scanner($$.val);
		  swig4ada_add_what_it_selects($$.val);     /* swig4ada: 'sizeof (table) [0]'. */
		  $$.type = T_ULONG;
               }
	       /* alignof(T) always has type size_t. */
	       | ALIGNOF LPAREN {
		  if (skip_balanced('(', ')') < 0) Exit(EXIT_FAILURE);
		  $$ = default_dtype;
		  $$.val = NewString("alignof");
		  append_expr_from_scanner($$.val);
		  $$.type = T_ULONG;
	       }
	       /* noexcept(X) always has type bool. */
	       | NOEXCEPT LPAREN {
		  if (skip_balanced('(', ')') < 0) Exit(EXIT_FAILURE);
		  $$ = default_dtype;
		  $$.val = NewString("noexcept");
		  append_expr_from_scanner($$.val);
		  $$.type = T_BOOL;
	       }
	       | SIZEOF ELLIPSIS LPAREN identifier RPAREN {
		  $$ = default_dtype;
		  $$.val = NewStringf("sizeof...(%s)", $identifier);
		  $$.type = T_ULONG;
               }
	       /* `sizeof expr` without parentheses is valid for an expression,
		* but not for a type.  This doesn't support `sizeof x` (or
		* `sizeof <unaryop> x` but that's unlikely to be seen in real
		* code).
		*/
	       | SIZEOF exprsimple[in] {
		  $$ = default_dtype;
		  $$.val = NewStringf("sizeof(%s)", $in.val);
		  $$.type = T_ULONG;
	       }
               ;

valexpr        : exprsimple
	       | exprcompound

/* ------------------------------------------------------------
   C++20 requires-expression as a primary.  The structured node is built by
   the requires_expression production but its children do not affect the
   value position semantics: SWIG cannot evaluate the requirement body, so
   the val rendered for downstream is an empty string typed as bool, and
   the C++ compiler decides at instantiation time whether the expression
   is true or false.
   ------------------------------------------------------------ */
               | requires_expression {
		    $$ = default_dtype;
		    $$.val = NewString("");
		    $$.type = T_BOOL;
		    Delete($requires_expression);
	       }

/* swig4ada: an operator which changes its operand: its value is not worked out. */
               | INCREMENT expr %prec UMINUS {
		 $$ = default_dtype;
		 $$.val = NewStringf("%s%s", $INCREMENT, $expr.val);
		 $$.type = T_UNKNOWN;
	       }
               | expr[in] INCREMENT {
		 $$ = default_dtype;
		 $$.val = NewStringf("%s%s", $in.val, $INCREMENT);
		 $$.type = T_UNKNOWN;
	       }

/* swig4ada: the comma operator, which stands in brackets: '((void) T::is_small, true)'. */
               | LPAREN exprcomma RPAREN %prec CAST {
		 $$ = $exprcomma;
		 $$.val = NewStringf("(%s)", $exprcomma.val);
	       }

/* swig4ada: a member of what is in brackets. */
               | member_of_brackets {
		 $$ = default_dtype;
		 $$.type = T_UNKNOWN;
		 $$.val = $member_of_brackets;
	       }

/* swig4ada: an object which is made where it is used ('(stamp) {0U, 1U}'), which was a syntax error. */
               | LPAREN expr[type] RPAREN VALUE_IN_BRACES {
		 $$ = default_dtype;
		 $$.type = T_UNKNOWN;
		 $$.val = NewStringf("(%s) %s", $type.val, $VALUE_IN_BRACES);
	       }

/* grouping */
               |  LPAREN expr RPAREN %prec CAST {
	            $$ = default_dtype;
		    $$.val = NewStringf("(%s)",$expr.val);
		    $$.stringval = Copy($expr.stringval);
		    $$.numval = Copy($expr.numval);
		    $$.type = $expr.type;
		    $$.standard_type = $expr.standard_type;     /* swig4ada */
	       }

/* A few common casting operations */

               | LPAREN expr[lhs] RPAREN expr[rhs] %prec CAST {
		 int cast_type_code = SwigType_type($lhs.val);
		 $$ = $rhs;
		 $$.unary_arg_type = 0;
		 if ($rhs.type != T_STRING) {
		   switch ($lhs.type) {
		     case T_FLOAT:
		     case T_DOUBLE:
		     case T_LONGDOUBLE:
		     case T_FLTCPLX:
		     case T_DBLCPLX:
		       $$.val = NewStringf("(%s)%s", $lhs.val, $rhs.val); /* SwigType_str and decimal points don't mix! */
		       break;
		     default:
		       $$.val = NewStringf("(%s) %s", SwigType_str($lhs.val,0), $rhs.val);
		       break;
		   }
		   $$.stringval = 0;
		   $$.numval = 0;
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
		   $$.type = cast_type_code;
		 } else if ($rhs.type == 0 || $rhs.unary_arg_type == 0) {
		   /* Not one of the cases above, so we know this is a cast. */
		   $$.type = cast_type_code;
		 } else {
		   $$.type = promote($lhs.type, $rhs.unary_arg_type);
		 }
 	       }
               | LPAREN expr[lhs] pointer RPAREN expr[rhs] %prec CAST {
                 $$ = $rhs;
		 $$.unary_arg_type = 0;
		 if ($rhs.type != T_STRING) {
		   SwigType_push($lhs.val,$pointer);
		   $$.val = NewStringf("(%s) %s", SwigType_str($lhs.val,0), $rhs.val);
		   $$.stringval = 0;
		   $$.numval = 0;
		 }
 	       }
               | LPAREN expr[lhs] AND RPAREN expr[rhs] %prec CAST {
                 $$ = $rhs;
		 $$.unary_arg_type = 0;
		 if ($rhs.type != T_STRING) {
		   SwigType_add_reference($lhs.val);
		   $$.val = NewStringf("(%s) %s", SwigType_str($lhs.val,0), $rhs.val);
		   $$.stringval = 0;
		   $$.numval = 0;
		 }
 	       }
               | LPAREN expr[lhs] LAND RPAREN expr[rhs] %prec CAST {
                 $$ = $rhs;
		 $$.unary_arg_type = 0;
		 if ($rhs.type != T_STRING) {
		   SwigType_add_rvalue_reference($lhs.val);
		   $$.val = NewStringf("(%s) %s", SwigType_str($lhs.val,0), $rhs.val);
		   $$.stringval = 0;
		   $$.numval = 0;
		 }
 	       }
               | LPAREN expr[lhs] pointer AND RPAREN expr[rhs] %prec CAST {
                 $$ = $rhs;
		 $$.unary_arg_type = 0;
		 if ($rhs.type != T_STRING) {
		   SwigType_push($lhs.val,$pointer);
		   SwigType_add_reference($lhs.val);
		   $$.val = NewStringf("(%s) %s", SwigType_str($lhs.val,0), $rhs.val);
		   $$.stringval = 0;
		   $$.numval = 0;
		 }
 	       }
               | LPAREN expr[lhs] pointer LAND RPAREN expr[rhs] %prec CAST {
                 $$ = $rhs;
		 $$.unary_arg_type = 0;
		 if ($rhs.type != T_STRING) {
		   SwigType_push($lhs.val,$pointer);
		   SwigType_add_rvalue_reference($lhs.val);
		   $$.val = NewStringf("(%s) %s", SwigType_str($lhs.val,0), $rhs.val);
		   $$.stringval = 0;
		   $$.numval = 0;
		 }
 	       }
               | AND expr {
		 $$ = $expr;
		 $$.val = NewStringf("&%s", $expr.val);
		 $$.stringval = 0;
		 $$.numval = 0;
		 /* Record the type code for expr so we can properly handle
		  * cases such as (6)&7 which get parsed using this rule then
		  * the rule for a C-style cast.
		  */
		 $$.unary_arg_type = $expr.type;
		 switch ($$.type) {
		   case T_CHAR:
		     $$.type = T_STRING;
		     break;
		   case T_WCHAR:
		     $$.type = T_WSTRING;
		     break;
		   default:
		     $$.type = T_POINTER;
		 }
	       }
               | STAR expr {
		 $$ = $expr;
		 $$.val = NewStringf("*%s", $expr.val);
		 $$.stringval = 0;
		 $$.numval = 0;
		 /* Record the type code for expr so we can properly handle
		  * cases such as (6)*7 which get parsed using this rule then
		  * the rule for a C-style cast.
		  */
		 $$.unary_arg_type = $expr.type;
		 switch ($$.type) {
		   case T_STRING:
		     $$.type = T_CHAR;
		     break;
		   case T_WSTRING:
		     $$.type = T_WCHAR;
		     break;
		   default:
		     $$.type = T_UNKNOWN;
		 }
	       }
	       ;

exprnum        :  NUM_INT
               |  NUM_DOUBLE
               |  NUM_FLOAT
               |  NUM_LONGDOUBLE
               |  NUM_UNSIGNED
               |  NUM_LONG
               |  NUM_ULONG
               |  NUM_LONGLONG
               |  NUM_ULONGLONG
               |  NUM_BOOL
               ;

/* swig4ada: the value and the type are those of the last. */
exprcomma      : expr[lhs] COMMA expr[rhs] {
		 $$ = default_dtype;
		 $$.val = NewStringf("%s,%s", $lhs.val, $rhs.val);
		 $$.type = $rhs.type;
	       }
               | exprcomma[lhs] COMMA expr[rhs] {
		 $$ = default_dtype;
		 $$.val = NewStringf("%s,%s", $lhs.val, $rhs.val);
		 $$.type = $rhs.type;
	       }
	       ;

exprcompound   : expr[lhs] ASSIGNMENT expr[rhs] {     /* swig4ada: likewise not worked out. */
		 $$ = default_dtype;
		 $$.val = NewStringf("%s%s%s", $lhs.val, $ASSIGNMENT, $rhs.val);
		 $$.type = T_UNKNOWN;
	       }
               | expr[lhs] ARROWSTAR expr[rhs] {     /* swig4ada: upstream's scanner ends the run on a '->*'. */
		 $$ = default_dtype;
		 $$.val = NewStringf("%s->*%s", $lhs.val, $rhs.val);
		 $$.type = T_UNKNOWN;
	       }
               | expr[lhs] PLUS expr[rhs] {
		 $$ = default_dtype;
		 if ($lhs.val && Char($lhs.val)[0] == '(' && $lhs.standard_type) {
		   /* swig4ada: a standard type in brackets is a cast of the operand with its sign, of that type. */
		   $$.val = NewStringf("%s +%s", $lhs.val, $rhs.val);
		   $$.type = $lhs.standard_type;
		 } else {
		   $$.val = NewStringf("%s+%s", $lhs.val, $rhs.val);
		   $$.type = promote($lhs.type,$rhs.type);
		 }
	       }
               | expr[lhs] MINUS expr[rhs] {
		 $$ = default_dtype;
		 if ($lhs.val && Char($lhs.val)[0] == '(' && $lhs.standard_type) {
		   /* swig4ada: likewise. */
		   $$.val = NewStringf("%s -%s", $lhs.val, $rhs.val);
		   $$.type = $lhs.standard_type;
		 } else {
		   $$.val = NewStringf("%s-%s", $lhs.val, $rhs.val);
		   $$.type = promote($lhs.type,$rhs.type);
		 }
	       }
               | expr[lhs] STAR expr[rhs] {
		 $$ = default_dtype;
		 $$.val = NewStringf("%s*%s", $lhs.val, $rhs.val);
		 $$.type = promote($lhs.type,$rhs.type);
	       }
               | expr[lhs] SLASH expr[rhs] {
		 $$ = default_dtype;
		 $$.val = NewStringf("%s/%s", $lhs.val, $rhs.val);
		 $$.type = promote($lhs.type,$rhs.type);
	       }
               | expr[lhs] MODULO expr[rhs] {
		 $$ = default_dtype;
		 $$.val = NewStringf("%s%%%s", $lhs.val, $rhs.val);
		 $$.type = promote($lhs.type,$rhs.type);
	       }
               | expr[lhs] AND expr[rhs] {
		 $$ = default_dtype;
		 $$.val = NewStringf("%s&%s", $lhs.val, $rhs.val);
		 $$.type = promote($lhs.type,$rhs.type);
	       }
               | expr[lhs] OR expr[rhs] {
		 $$ = default_dtype;
		 $$.val = NewStringf("%s|%s", $lhs.val, $rhs.val);
		 $$.type = promote($lhs.type,$rhs.type);
	       }
               | expr[lhs] XOR expr[rhs] {
		 $$ = default_dtype;
		 $$.val = NewStringf("%s^%s", $lhs.val, $rhs.val);
		 $$.type = promote($lhs.type,$rhs.type);
	       }
               | expr[lhs] LSHIFT expr[rhs] {
		 $$ = default_dtype;
		 $$.val = NewStringf("%s << %s", $lhs.val, $rhs.val);
		 $$.type = promote_type($lhs.type);
	       }
               | expr[lhs] RSHIFT expr[rhs] {
		 $$ = default_dtype;
		 $$.val = NewStringf("%s >> %s", $lhs.val, $rhs.val);
		 $$.type = promote_type($lhs.type);
	       }
               | expr[lhs] LAND expr[rhs] {
		 $$ = default_dtype;
		 $$.val = NewStringf("%s&&%s", $lhs.val, $rhs.val);
		 $$.type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
               | expr[lhs] STAR_OPERATOR expr[rhs] {     /* swig4ada: one which may not be taken for a pointer, and the next two. */
		 $$ = default_dtype;
		 $$.val = NewStringf("%s*%s", $lhs.val, $rhs.val);
		 $$.type = promote($lhs.type,$rhs.type);
	       }
               | expr[lhs] AND_OPERATOR expr[rhs] {
		 $$ = default_dtype;
		 $$.val = NewStringf("%s&%s", $lhs.val, $rhs.val);
		 $$.type = promote($lhs.type,$rhs.type);
	       }
               | expr[lhs] LAND_OPERATOR expr[rhs] {
		 $$ = default_dtype;
		 $$.val = NewStringf("%s&&%s", $lhs.val, $rhs.val);
		 $$.type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
               | expr[lhs] LOR expr[rhs] {
		 $$ = default_dtype;
		 $$.val = NewStringf("%s||%s", $lhs.val, $rhs.val);
		 $$.type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
               | expr[lhs] EQUALTO expr[rhs] {
		 $$ = default_dtype;
		 $$.val = NewStringf("%s==%s", $lhs.val, $rhs.val);
		 $$.type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
               | expr[lhs] NOTEQUALTO expr[rhs] {
		 $$ = default_dtype;
		 $$.val = NewStringf("%s!=%s", $lhs.val, $rhs.val);
		 $$.type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
	       /* Trying to parse `>` in the general case results in conflicts
		* in the parser, but all user-reported cases are actually inside
		* parentheses and we can handle that case.
		*/
	       | LPAREN expr[lhs] GREATERTHAN expr[rhs] RPAREN {
		 $$ = default_dtype;
		 $$.val = NewStringf("(%s > %s)", $lhs.val, $rhs.val);
		 $$.type = cparse_cplusplus ? T_BOOL : T_INT;
	       }

	       /* Similarly for `<` except trying to handle exprcompound on the
		* left side gives a shift/reduce conflict, so also restrict
		* handling to non-compound subexpressions there.  Again this
		* covers all user-reported cases.
		*/
               | LPAREN exprsimple[lhs] LESSTHAN expr[rhs] RPAREN {
		 $$ = default_dtype;
		 $$.val = NewStringf("(%s < %s)", $lhs.val, $rhs.val);
		 $$.type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
               | expr[lhs] GREATERTHAN_OPERATOR expr[rhs] {     /* swig4ada: and the next. */
		 $$ = default_dtype;
		 $$.val = NewStringf("%s > %s", $lhs.val, $rhs.val);
		 $$.type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
               | expr[lhs] LESSTHAN_OPERATOR expr[rhs] {
		 $$ = default_dtype;
		 $$.val = NewStringf("%s < %s", $lhs.val, $rhs.val);
		 $$.type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
               | expr[lhs] GREATERTHANOREQUALTO expr[rhs] {
		 $$ = default_dtype;
		 $$.val = NewStringf("%s >= %s", $lhs.val, $rhs.val);
		 $$.type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
               | expr[lhs] LESSTHANOREQUALTO expr[rhs] {
		 $$ = default_dtype;
		 $$.val = NewStringf("%s <= %s", $lhs.val, $rhs.val);
		 $$.type = cparse_cplusplus ? T_BOOL : T_INT;
	       }

	       // C++17 fold expressions.
	       //
	       // We don't handle unary left fold currently, since the obvious
	       // approach introduces shift/reduce conflicts.  (Binary folds
	       // should be handled by composition of expressions.)
	       //
	       // Fold expressions using the following operators are not
	       // currently handled (because we don't actually seem to handle
	       // these operators in expressions at all!):
	       //
	       // = += -= *= /= %= ^= &= |= <<= >>= , .* ->*.
	       /* swig4ada: the fold whose pack is on its right, with no other operand, which C++ has in brackets alone ('(... + N)'). */
	       | LPAREN ELLIPSIS fold_operator expr[rhs] RPAREN %prec CAST {
		 $$ = default_dtype;
		 $$.val = NewStringf("(...%s%s)", $fold_operator, $rhs.val);
		 $$.type = !strcmp($fold_operator, "&&") || !strcmp($fold_operator, "||") ? (cparse_cplusplus ? T_BOOL : T_INT) : promote_type($rhs.type);
	       }
	       | expr[lhs] PLUS ELLIPSIS {
		 $$ = default_dtype;
		 $$.val = NewStringf("%s+...", $lhs.val);
		 $$.type = promote_type($lhs.type);
	       }
	       | expr[lhs] MINUS ELLIPSIS {
		 $$ = default_dtype;
		 $$.val = NewStringf("%s-...", $lhs.val);
		 $$.type = promote_type($lhs.type);
	       }
	       | expr[lhs] STAR ELLIPSIS {
		 $$ = default_dtype;
		 $$.val = NewStringf("%s*...", $lhs.val);
		 $$.type = promote_type($lhs.type);
	       }
	       | expr[lhs] SLASH ELLIPSIS {
		 $$ = default_dtype;
		 $$.val = NewStringf("%s/...", $lhs.val);
		 $$.type = promote_type($lhs.type);
	       }
	       | expr[lhs] MODULO ELLIPSIS {
		 $$ = default_dtype;
		 $$.val = NewStringf("%s%%...", $lhs.val);
		 $$.type = promote_type($lhs.type);
	       }
	       | expr[lhs] AND ELLIPSIS {
		 $$ = default_dtype;
		 $$.val = NewStringf("%s&...", $lhs.val);
		 $$.type = promote_type($lhs.type);
	       }
	       | expr[lhs] OR ELLIPSIS {
		 $$ = default_dtype;
		 $$.val = NewStringf("%s|...", $lhs.val);
		 $$.type = promote_type($lhs.type);
	       }
	       | expr[lhs] XOR ELLIPSIS {
		 $$ = default_dtype;
		 $$.val = NewStringf("%s^...", $lhs.val);
		 $$.type = promote_type($lhs.type);
	       }
	       | expr[lhs] LSHIFT ELLIPSIS {
		 $$ = default_dtype;
		 $$.val = NewStringf("%s << ...", $lhs.val);
		 $$.type = promote_type($lhs.type);
	       }
	       | expr[lhs] RSHIFT ELLIPSIS {
		 $$ = default_dtype;
		 $$.val = NewStringf("%s >> ...", $lhs.val);
		 $$.type = promote_type($lhs.type);
	       }
	       | expr[lhs] LAND ELLIPSIS {
		 $$ = default_dtype;
		 $$.val = NewStringf("%s&&...", $lhs.val);
		 $$.type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
	       | expr[lhs] LOR ELLIPSIS {
		 $$ = default_dtype;
		 $$.val = NewStringf("%s||...", $lhs.val);
		 $$.type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
	       | expr[lhs] EQUALTO ELLIPSIS {
		 $$ = default_dtype;
		 $$.val = NewStringf("%s==...", $lhs.val);
		 $$.type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
	       | expr[lhs] NOTEQUALTO ELLIPSIS {
		 $$ = default_dtype;
		 $$.val = NewStringf("%s!=...", $lhs.val);
		 $$.type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
	       /* Trying to parse `>` in the general case results in conflicts
		* in the parser, but all user-reported cases are actually inside
		* parentheses and we can handle that case.
		*/
	       | LPAREN expr[lhs] GREATERTHAN ELLIPSIS RPAREN {
		 $$ = default_dtype;
		 $$.val = NewStringf("(%s > ...)", $lhs.val);
		 $$.type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
	       /* Similarly for `<` except trying to handle exprcompound on the
		* left side gives a shift/reduce conflict, so also restrict
		* handling to non-compound subexpressions there.  Again this
		* covers all user-reported cases.
		*/
	       | LPAREN exprsimple[lhs] LESSTHAN ELLIPSIS RPAREN {
		 $$ = default_dtype;
		 $$.val = NewStringf("(%s < %s)", $lhs.val);
		 $$.type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
	       | expr[lhs] GREATERTHAN_OPERATOR ELLIPSIS {     /* swig4ada: and the next. */
		 $$ = default_dtype;
		 $$.val = NewStringf("%s > ...", $lhs.val);
		 $$.type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
	       | expr[lhs] LESSTHAN_OPERATOR ELLIPSIS {
		 $$ = default_dtype;
		 $$.val = NewStringf("%s < ...", $lhs.val);
		 $$.type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
	       | expr[lhs] GREATERTHANOREQUALTO ELLIPSIS {
		 $$ = default_dtype;
		 $$.val = NewStringf("%s >= ...", $lhs.val);
		 $$.type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
	       | expr[lhs] LESSTHANOREQUALTO ELLIPSIS {
		 $$ = default_dtype;
		 $$.val = NewStringf("%s <= ...", $lhs.val);
		 $$.type = cparse_cplusplus ? T_BOOL : T_INT;
	       }

	       | expr[lhs] LESSEQUALGREATER expr[rhs] {
		 $$ = default_dtype;
		 $$.val = NewStringf("%s <=> %s", $lhs.val, $rhs.val);
		 /* `<=>` returns one of `std::strong_ordering`,
		  * `std::partial_ordering` or `std::weak_ordering`.  The main
		  * thing to do with the return value in this context is to
		  * compare it with another ordering of the same type or
		  * with a literal 0.  We set .type = T_USER here which does
		  * what we want for the comparison operators, and also means
		  * that deduce_type() won't deduce a type for this (which is
		  * better than it deducing the wrong type).
		  */
		 $$.type = T_USER;
		 $$.unary_arg_type = 0;
	       }
	       | expr[expr1] QUESTIONMARK expr[expr2] COLON expr[expr3] %prec QUESTIONMARK {
		 $$ = default_dtype;
		 $$.val = NewStringf("%s?%s:%s", $expr1.val, $expr2.val, $expr3.val);
		 /* This may not be exactly right, but is probably good enough
		  * for the purposes of parsing constant expressions. */
		 $$.type = promote($expr2.type, $expr3.type);
	       }
               | MINUS expr[in] %prec UMINUS {
		 $$ = default_dtype;
		 $$.val = NewStringf("-%s",$in.val);
		 if ($in.numval) {
		   switch ($in.type) {
		     case T_CHAR: // Unsigned on some architectures.
		     case T_UCHAR:
		     case T_USHORT:
		     case T_UINT:
		     case T_ULONG:
		     case T_ULONGLONG:
		       // Avoid negative numval with an unsigned type.
		       break;
		     default:
		       $$.numval = NewStringf("-%s", $in.numval);
		       break;
		   }
		   Delete($in.numval);
		 }
		 $$.type = promote_type($in.type);
		 /* Record the type code for expr so we can properly handle
		  * cases such as (6)-7 which get parsed using this rule then
		  * the rule for a C-style cast.
		  */
		 $$.unary_arg_type = $in.type;
	       }
               | PLUS expr[in] %prec UMINUS {
		 $$ = default_dtype;
                 $$.val = NewStringf("+%s",$in.val);
		 $$.numval = $in.numval;
		 $$.type = promote_type($in.type);
		 /* Record the type code for expr so we can properly handle
		  * cases such as (6)+7 which get parsed using this rule then
		  * the rule for a C-style cast.
		  */
		 $$.unary_arg_type = $in.type;
	       }
               | NOT expr[in] {
		 $$ = default_dtype;
		 $$.val = NewStringf("~%s",$in.val);
		 $$.type = promote_type($in.type);
	       }
               | LNOT expr[in] {
		 $$ = default_dtype;
                 $$.val = NewStringf("!%s", $in.val);
		 $$.type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
               ;

fold_operator : PLUS { $$ = "+"; }
              | MINUS { $$ = "-"; }
              | STAR { $$ = "*"; }
              | AND { $$ = "&"; }
              | OR { $$ = "|"; }
              | XOR { $$ = "^"; }
              | LAND { $$ = "&&"; }
              | LOR { $$ = "||"; }
              | LSHIFT { $$ = "<<"; }
              | RSHIFT { $$ = ">>"; }
              ;

variadic_opt  : ELLIPSIS {
		$$ = 1;
	      }
	      | %empty {
	        $$ = 0;
	      }
	      ;

inherit        : raw_inherit
               ;

raw_inherit     : COLON { inherit_list = 1; } base_list { $$ = $base_list; inherit_list = 0; }
                | %empty { $$ = 0; }
                ;

base_list      : base_specifier {
		   Hash *list = NewHash();
		   Node *base = $base_specifier;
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
	           $$ = list;
               }

               | base_list[in] COMMA base_specifier {
		   Hash *list = $in;
		   Node *base = $base_specifier;
		   Node *name = Getattr(base,"name");
		   Append(Getattr(list,Getattr(base,"access")),name);
		   if (Getattr(base,"virtual"))     /* swig4ada */
		     Append(Getattr(list,"virtual"),name);
                   $$ = list;
               }
               ;

base_specifier : opt_virtual <intvalue>{
		 $$ = cparse_line;
	       }[line] base_name variadic_opt {
		 $$ = NewHash();
		 Setfile($$, cparse_file);
		 Setline($$, $line);
		 Setattr($$, "name", $base_name);
		 Setfile($base_name, cparse_file);
		 Setline($base_name, $line);
                 if (last_cpptype && (Strcmp(last_cpptype,"struct") != 0)) {
		   Setattr($$,"access","private");
		   Swig_warning(WARN_PARSE_NO_ACCESS, Getfile($$), Getline($$), "No access specifier given for base class '%s' (ignored).\n", SwigType_namestr($base_name));
                 } else {
		   Setattr($$,"access","public");
		 }
		 if ($variadic_opt) {
		   SwigType_add_variadic(Getattr($$, "name"));
		 }
		 if (this_base_virtual) {     /* swig4ada */
		   Setattr($$, "virtual", "1");
		   this_base_virtual = 0;
		 }
               }
	       | opt_virtual access_specifier <intvalue>{
		 $$ = cparse_line;
	       }[line] opt_virtual base_name variadic_opt {
		 $$ = NewHash();
		 Setfile($$, cparse_file);
		 Setline($$, $line);
		 Setattr($$, "name", $base_name);
		 Setfile($base_name, cparse_file);
		 Setline($base_name, $line);
		 Setattr($$, "access", $access_specifier);
		 if (Strcmp($access_specifier, "public") != 0) {
		   Swig_warning(WARN_PARSE_PRIVATE_INHERIT, Getfile($$), Getline($$), "%s inheritance from base '%s' (ignored).\n", $access_specifier, SwigType_namestr($base_name));
		 }
		 if ($variadic_opt) {
		   SwigType_add_variadic(Getattr($$, "name"));
		 }
		 if (this_base_virtual) {     /* swig4ada */
		   Setattr($$, "virtual", "1");
		   this_base_virtual = 0;
		 }
               }
               ;

/* swig4ada: a base class may be the type which a 'decltype' gives. */
base_name      : idcolon
               | decltype {
		 $$ = $decltype;
	       }
               ;

access_specifier :  PUBLIC { $$ = "public"; }
               | PRIVATE { $$ = "private"; }
               | PROTECTED { $$ = "protected"; }
               ;

templcpptype   : CLASS variadic_opt {
                   $$ = NewString("class");
		   if (!inherit_list) last_cpptype = $$;
		   if ($variadic_opt) SwigType_add_variadic($$);
               }
               | TYPENAME variadic_opt {
                   $$ = NewString("typename");
		   if (!inherit_list) last_cpptype = $$;
		   if ($variadic_opt) SwigType_add_variadic($$);
               }
               ;

cpptype        : templcpptype
               | STRUCT {
                   $$ = NewString("struct");
		   if (!inherit_list) last_cpptype = $$;
               }
               | UNION {
                   $$ = NewString("union");
		   if (!inherit_list) last_cpptype = $$;
               }
               ;

classkey       : CLASS {
		   if (!inherit_list) last_cpptype = NewString("class");
               }
               | STRUCT {
		   if (!inherit_list) last_cpptype = NewString("struct");
               }
               | UNION {
		   if (!inherit_list) last_cpptype = NewString("union");
               }
               ;

classkeyopt    : classkey
               | %empty
               ;

opt_virtual    : VIRTUAL { virtual_base_seen = 1; this_base_virtual = 1; }
               | %empty
               ;

virt_specifier_seq : OVERRIDE {
                   $$ = 0;
		   swig4ada_override_read = 1;     /* swig4ada: 'swig4ada_number_member' gives it to the node. */
	       }
	       | FINAL {
                   $$ = NewString("1");
	       }
	       | FINAL OVERRIDE {
                   $$ = NewString("1");
		   swig4ada_override_read = 1;     /* swig4ada */
	       }
	       | OVERRIDE FINAL {
                   $$ = NewString("1");
		   swig4ada_override_read = 1;     /* swig4ada */
	       }
               ;

virt_specifier_seq_opt : virt_specifier_seq
               | %empty {
                   $$ = 0;
               }
               ;

/* swig4ada: what follows the type after the arrow of a function: 'final' and 'override', or a requires-clause, which a virtual
   function cannot have ('auto f () -> int requires C<T>;', and libcudacxx's '_CCCL_TRAILING_REQUIRES (void) (...)' in C++20),
   which was a syntax error. The clause is kept as a requires-clause ahead of the arrow is kept, and nothing reads 'final' here. */
after_the_trailing_type : virt_specifier_seq_opt {
                   $$ = 0;
               }
               | REQUIRES constraint {
                   $$ = $constraint;
               }
               ;

/* ------------------------------------------------------------
   Optional C++20 prefix requires-clause that may appear between the closing
   '>' of a template parameter list and the constrained declaration.  The
   constraint expression is parsed structurally as a constraint subtree, so
   the wrapping cpp_template_decl rule can attach it to the resulting node.
   Returns NULL when no clause is present.
   ------------------------------------------------------------ */
requires_clause_opt : REQUIRES constraint {
                   $$ = $constraint;
               }
               | %empty {
                   $$ = 0;
               }
               ;

class_virt_specifier_opt : FINAL {
                   $$ = NewString("1");
               }
               | %empty {
                   $$ = 0;
               }
               ;

exception_specification : THROW LPAREN parms RPAREN {
		    $$ = default_dtype;
                    $$.throws = $parms;
                    $$.throwf = NewString("1");
	       }
	       | NOEXCEPT {
		    $$ = default_dtype;
                    $$.nexcept = NewString("true");
	       }
	       | virt_specifier_seq {
		    $$ = default_dtype;
                    $$.final = $virt_specifier_seq;
	       }
	       | THROW LPAREN parms RPAREN virt_specifier_seq {
		    $$ = default_dtype;
                    $$.throws = $parms;
                    $$.throwf = NewString("1");
                    $$.final = $virt_specifier_seq;
	       }
	       | NOEXCEPT virt_specifier_seq {
		    $$ = default_dtype;
                    $$.nexcept = NewString("true");
		    $$.final = $virt_specifier_seq;
	       }
	       | NOEXCEPT LPAREN expr RPAREN {
		    $$ = default_dtype;
                    $$.nexcept = $expr.val;
	       }
	       | NOEXCEPT LPAREN expr RPAREN virt_specifier_seq {     /* swig4ada: 'const char *what () const noexcept (true) override;', of oneTBB. */
		    $$ = default_dtype;
                    $$.nexcept = $expr.val;
		    $$.final = $virt_specifier_seq;
	       }
	       ;	

qualifiers_exception_specification : cv_ref_qualifier {
		    $$ = default_dtype;
                    $$.qualifier = $cv_ref_qualifier.qualifier;
                    $$.refqualifier = $cv_ref_qualifier.refqualifier;
               }
               | exception_specification {
		    $$ = $exception_specification;
               }
               | cv_ref_qualifier exception_specification {
		    $$ = $exception_specification;
                    $$.qualifier = $cv_ref_qualifier.qualifier;
                    $$.refqualifier = $cv_ref_qualifier.refqualifier;
               }
               ;

cpp_const      : qualifiers_exception_specification
               | qualifiers_exception_specification REQUIRES constraint {
                 $$ = $qualifiers_exception_specification;
                 $$.constraint_node = $constraint;
               }
               | REQUIRES constraint {
                 $$ = default_dtype;
                 $$.constraint_node = $constraint;
               }
               | %empty {
                 $$ = default_dtype;
               }
               ;

ctor_end       : cpp_const ctor_initializer SEMI {
                    Clear(scanner_ccode);
		    $$ = default_decl;
		    $$.throws = $cpp_const.throws;
		    $$.throwf = $cpp_const.throwf;
		    $$.nexcept = $cpp_const.nexcept;
		    $$.final = $cpp_const.final;
		    $$.constraint_node = $cpp_const.constraint_node;
                    if ($cpp_const.qualifier)
                      Swig_error(cparse_file, cparse_line, "Constructor cannot have a qualifier.\n");
               }
               | cpp_const ctor_initializer LBRACE {
                    if ($cpp_const.qualifier)
                      Swig_error(cparse_file, cparse_line, "Constructor cannot have a qualifier.\n");
                    if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
		    $$ = default_decl;
                    $$.throws = $cpp_const.throws;
                    $$.throwf = $cpp_const.throwf;
                    $$.nexcept = $cpp_const.nexcept;
                    $$.final = $cpp_const.final;
		    $$.constraint_node = $cpp_const.constraint_node;
               }
               | LPAREN parms RPAREN SEMI { 
                    Clear(scanner_ccode); 
		    $$ = default_decl;
                    $$.parms = $parms; 
                    $$.have_parms = 1; 
               }
               | LPAREN parms RPAREN LBRACE {
                    if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
		    $$ = default_decl;
                    $$.parms = $parms; 
                    $$.have_parms = 1; 
               }
               | EQUAL definetype SEMI { 
		    $$ = default_decl;
                    $$.defarg = $definetype.val; 
		    $$.stringdefarg = $definetype.stringval;
		    $$.numdefarg = $definetype.numval;
               }
               | exception_specification EQUAL default_delete SEMI {
		    $$ = default_decl;
                    $$.defarg = $default_delete.val;
		    $$.stringdefarg = $default_delete.stringval;
		    $$.numdefarg = $default_delete.numval;
                    $$.throws = $exception_specification.throws;
                    $$.throwf = $exception_specification.throwf;
                    $$.nexcept = $exception_specification.nexcept;
                    $$.final = $exception_specification.final;
                    if ($exception_specification.qualifier)
                      Swig_error(cparse_file, cparse_line, "Constructor cannot have a qualifier.\n");
               }
               /* swig4ada: a requires-clause ahead of '= default' or '= delete' ('hook () requires (M == normal) = default;', of boost
                  intrusive's generic_hook.hpp), which was a syntax error. The clause is kept as it is ahead of a body or a ';'. */
               | REQUIRES constraint EQUAL default_delete SEMI {
                    Clear(scanner_ccode);     /* Of the brackets of the clause. */
		    $$ = default_decl;
                    $$.defarg = $default_delete.val;
		    $$.stringdefarg = $default_delete.stringval;
		    $$.numdefarg = $default_delete.numval;
		    $$.constraint_node = $constraint;
               }
               | qualifiers_exception_specification REQUIRES constraint EQUAL default_delete SEMI {
                    Clear(scanner_ccode);
		    $$ = default_decl;
                    $$.defarg = $default_delete.val;
		    $$.stringdefarg = $default_delete.stringval;
		    $$.numdefarg = $default_delete.numval;
                    $$.throws = $qualifiers_exception_specification.throws;
                    $$.throwf = $qualifiers_exception_specification.throwf;
                    $$.nexcept = $qualifiers_exception_specification.nexcept;
                    $$.final = $qualifiers_exception_specification.final;
		    $$.constraint_node = $constraint;
                    if ($qualifiers_exception_specification.qualifier)
                      Swig_error(cparse_file, cparse_line, "Constructor cannot have a qualifier.\n");
               }
               ;

ctor_initializer : COLON mem_initializer_list
               | %empty
               ;

mem_initializer_list : mem_initializer
               | mem_initializer_list COMMA mem_initializer
               | mem_initializer ELLIPSIS
               | mem_initializer_list COMMA mem_initializer ELLIPSIS
               ;

mem_initializer : idcolon LPAREN {
		  if (skip_balanced('(',')') < 0) Exit(EXIT_FAILURE);
		  Clear(scanner_ccode);
		}
                /* Uniform initialization in C++11.
		   Example:
                   struct MyStruct {
                     MyStruct(int x, double y) : x_{x}, y_{y} {}
                     int x_;
                     double y_;
                   };
                */
                | idcolon LBRACE {
		  if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
		  Clear(scanner_ccode);
		}
                ;

less_valparms_greater : LESSTHAN valparms GREATERTHAN {
                     String *s = NewStringEmpty();
                     SwigType_add_template(s,$valparms);
		     $$ = s;
		     scanner_last_id(1);
                }
		;

/* Identifiers including the C++11 identifiers with special meaning */
identifier     : ID
	       | OVERRIDE { $$ = Swig_copy_string("override"); }
	       | FINAL { $$ = Swig_copy_string("final"); }
	       ;

idstring       : identifier
               | default_delete { $$ = Char($default_delete.val); }
               | string { $$ = Char($string); }
               ;

idstringopt    : idstring
               | %empty { $$ = 0; }
               ;

idcolon        : idtemplate idcolontail { 
		 $$ = NewStringf("%s%s", $idtemplate, $idcolontail);
		 Delete($idcolontail);
		 swig4ada_work_out_arguments($$);     /* swig4ada: and in the next three. */
               }
               | NONID DCOLON idtemplatetemplate idcolontail {
		 $$ = NewStringf("::%s%s",$idtemplatetemplate,$idcolontail);
                 Delete($idcolontail);
		 swig4ada_work_out_arguments($$);
               }
               | idtemplate {
		 $$ = NewString($idtemplate);
		 swig4ada_work_out_arguments($$);
   	       }
               | NONID DCOLON idtemplatetemplate {
		 $$ = NewStringf("::%s",$idtemplatetemplate);
		 swig4ada_work_out_arguments($$);
               }
               | OPERATOR %expect 1 {
		 $$ = $OPERATOR;
	       }
               | OPERATOR less_valparms_greater {
		 $$ = $OPERATOR;
		 Append($$, $less_valparms_greater);
		 Delete($less_valparms_greater);
	       }
               | NONID DCOLON OPERATOR {
		 $$ = $OPERATOR;
		 Insert($$, 0, "::");
               }
               | NONID DCOLON OPERATOR less_valparms_greater {     /* swig4ada: and in 'idcolontail'. */
		 $$ = $OPERATOR;
		 Insert($$, 0, "::");
		 Append($$, $less_valparms_greater);
		 Delete($less_valparms_greater);
               }
               ;

idcolontail    : DCOLON idtemplatetemplate idcolontail[in] {
                   $$ = NewStringf("::%s%s",$idtemplatetemplate,$in);
		   Delete($in);
               }
               | DCOLON idtemplatetemplate {
                   $$ = NewStringf("::%s",$idtemplatetemplate);
               }
               | DCOLON OPERATOR {
		   $$ = $OPERATOR;
		   Insert($$, 0, "::");
               }
               | DCOLON OPERATOR less_valparms_greater {     /* 'L::operator<< <int>' */
		   $$ = $OPERATOR;
		   Insert($$, 0, "::");
		   Append($$, $less_valparms_greater);
		   Delete($less_valparms_greater);
               }
               | DCNOT idtemplate {
		 $$ = NewStringf("::~%s",$idtemplate);
               }
               ;


idtemplate    : identifier {
		$$ = NewString($identifier);
	      }
	      | identifier less_valparms_greater {
		$$ = NewString($identifier);
		Append($$, $less_valparms_greater);
		Delete($less_valparms_greater);
	      }
              ;

idtemplatetemplate : idtemplate
	      | TEMPLATE identifier {
		/* swig4ada: a template which is an argument of another, 'apply<Q::template fn>'. */
		$$ = NewString($identifier);
	      }
	      | TEMPLATE identifier less_valparms_greater {
		$$ = NewString($identifier);
		Append($$, $less_valparms_greater);
		Delete($less_valparms_greater);
	      }
              ;

/* Identifier, but no templates */
idcolonnt     : identifier idcolontailnt {
		 $$ = NewStringf("%s%s", $identifier, $idcolontailnt);
		 Delete($idcolontailnt);
               }
               | NONID DCOLON identifier idcolontailnt {
		 $$ = NewStringf("::%s%s",$identifier,$idcolontailnt);
                 Delete($idcolontailnt);
               }
               | identifier {
		 $$ = NewString($identifier);
   	       }     
               | NONID DCOLON identifier {
		 $$ = NewStringf("::%s",$identifier);
               }
               | OPERATOR {
		 $$ = $OPERATOR;
	       }
               | NONID DCOLON OPERATOR {
		 $$ = $OPERATOR;
		 Insert($$, 0, "::");
               }
               ;

idcolontailnt   : DCOLON identifier idcolontailnt[in] {
                   $$ = NewStringf("::%s%s",$identifier,$in);
		   Delete($in);
               }
               | DCOLON identifier {
                   $$ = NewStringf("::%s",$identifier);
               }
               | DCOLON OPERATOR {
		   $$ = $OPERATOR;
		   Insert($$, 0, "::");
               }
               | DCNOT identifier {
		 $$ = NewStringf("::~%s",$identifier);
               }
               ;

/* Concatenated strings */
string	       : string[in] STRING { 
		   $$ = $in;
		   /* swig4ada: the whole is of the prefix which a part of it has ('"a" u"b"'). */
		   if (!Getmeta($$, "prefix") && Getmeta($STRING, "prefix")) Setmeta($$, "prefix", Getmeta($STRING, "prefix"));
		   Append($$, $STRING);
		   Delete($STRING);
	       }
	       | STRING
	       ; 
wstring	       : wstring[in] WSTRING {
		   // Concatenated wide strings: L"str1" L"str2"
		   $$ = $in;
		   Append($$, $WSTRING);
		   Delete($WSTRING);
	       }
	       | wstring[in] STRING {
		   // Concatenated wide string and normal string literal: L"str1" "str2" (C++11).
		   $$ = $in;
		   Append($$, $STRING);
		   Delete($STRING);
	       }
	       | string[in] WSTRING {
		   // Concatenated normal string and wide string literal: "str1" L"str2" (C++11).
		   $$ = $in;
		   Append($$, $WSTRING);
		   Delete($WSTRING);
	       }
	       | WSTRING
	       ;

stringbrace    : string
               | LBRACE {
		  if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
		  $$ = NewString(scanner_ccode);
               }
              | HBLOCK
               ;

options        : LPAREN kwargs RPAREN {
                  Hash *n;
                  $$ = NewHash();
                  n = $kwargs;
                  while(n) {
                     String *name, *value;
                     name = Getattr(n,"name");
                     value = Getattr(n,"value");
		     if (!value) value = (String *) "1";
                     Setattr($$,name, value);
		     n = nextSibling(n);
		  }
               }   
               | %empty { $$ = 0; };

 
/* Keyword arguments */
kwargs	       : kwargs_builder {
		 $$ = $kwargs_builder.node;
	       }
	       ;

kwargs_builder : idstring EQUAL stringnum {
		 Node *n = NewHash();
		 Setattr(n, "name", $idstring);
		 Setattr(n, "value", $stringnum);
		 Delete($stringnum);
		 $$.node = $$.last = n;
	       }
	       | kwargs_builder[in] COMMA idstring EQUAL stringnum {
		 $$ = $in;
		 Node *n = NewHash();
		 Setattr(n, "name", $idstring);
		 Setattr(n, "value", $stringnum);
		 Delete($stringnum);
		 set_nextSibling($$.last, n);
		 $$.last = n;
	       }
	       | idstring {
		 Node *n = NewHash();
		 Setattr(n, "name", $idstring);
		 $$.node = $$.last = n;
	       }
	       | kwargs_builder[in] COMMA idstring {
		 $$ = $in;
		 Node *n = NewHash();
		 Setattr(n, "name", $idstring);
		 set_nextSibling($$.last, n);
		 $$.last = n;
	       }
	       | idstring EQUAL stringtype {
		 Node *n = $stringtype;
		 Setattr(n, "name", $idstring);
		 $$.node = $$.last = n;
	       }
	       | kwargs_builder[in] COMMA idstring EQUAL stringtype {
		 $$ = $in;
		 Node *n = $stringtype;
		 Setattr(n, "name", $idstring);
		 set_nextSibling($$.last, n);
		 $$.last = n;
	       }
	       ;

stringnum      : string
               | exprnum {
		 $$ = $exprnum.val;
               }
               ;

%%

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
