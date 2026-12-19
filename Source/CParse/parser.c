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


#line 3273 "CParse/parser.c"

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
  YYSYMBOL_CALL_LPAREN = 113,              /* CALL_LPAREN  */
  YYSYMBOL_VALUE_LPAREN = 114,             /* VALUE_LPAREN  */
  YYSYMBOL_NAME_LPAREN = 115,              /* NAME_LPAREN  */
  YYSYMBOL_TYPE_EQUAL = 116,               /* TYPE_EQUAL  */
  YYSYMBOL_TEMPLATE_INSTANCE = 117,        /* TEMPLATE_INSTANCE  */
  YYSYMBOL_INCREMENT = 118,                /* INCREMENT  */
  YYSYMBOL_ASSIGNMENT = 119,               /* ASSIGNMENT  */
  YYSYMBOL_NAMED_CAST = 120,               /* NAMED_CAST  */
  YYSYMBOL_LESSTHANOREQUALTO = 121,        /* LESSTHANOREQUALTO  */
  YYSYMBOL_GREATERTHANOREQUALTO = 122,     /* GREATERTHANOREQUALTO  */
  YYSYMBOL_EQUALTO = 123,                  /* EQUALTO  */
  YYSYMBOL_NOTEQUALTO = 124,               /* NOTEQUALTO  */
  YYSYMBOL_LESSEQUALGREATER = 125,         /* LESSEQUALGREATER  */
  YYSYMBOL_ARROW = 126,                    /* ARROW  */
  YYSYMBOL_ARROWSTAR = 127,                /* ARROWSTAR  */
  YYSYMBOL_QUESTIONMARK = 128,             /* QUESTIONMARK  */
  YYSYMBOL_TYPES = 129,                    /* TYPES  */
  YYSYMBOL_PARMS = 130,                    /* PARMS  */
  YYSYMBOL_NONID = 131,                    /* NONID  */
  YYSYMBOL_DSTAR = 132,                    /* DSTAR  */
  YYSYMBOL_DCNOT = 133,                    /* DCNOT  */
  YYSYMBOL_TEMPLATE = 134,                 /* TEMPLATE  */
  YYSYMBOL_OPERATOR = 135,                 /* OPERATOR  */
  YYSYMBOL_CONVERSIONOPERATOR = 136,       /* CONVERSIONOPERATOR  */
  YYSYMBOL_PARSETYPE = 137,                /* PARSETYPE  */
  YYSYMBOL_PARSEPARM = 138,                /* PARSEPARM  */
  YYSYMBOL_PARSEPARMS = 139,               /* PARSEPARMS  */
  YYSYMBOL_DOXYGENSTRING = 140,            /* DOXYGENSTRING  */
  YYSYMBOL_DOXYGENPOSTSTRING = 141,        /* DOXYGENPOSTSTRING  */
  YYSYMBOL_LOR = 142,                      /* LOR  */
  YYSYMBOL_LAND = 143,                     /* LAND  */
  YYSYMBOL_OR = 144,                       /* OR  */
  YYSYMBOL_XOR = 145,                      /* XOR  */
  YYSYMBOL_AND = 146,                      /* AND  */
  YYSYMBOL_LSHIFT = 147,                   /* LSHIFT  */
  YYSYMBOL_RSHIFT = 148,                   /* RSHIFT  */
  YYSYMBOL_PLUS = 149,                     /* PLUS  */
  YYSYMBOL_MINUS = 150,                    /* MINUS  */
  YYSYMBOL_STAR = 151,                     /* STAR  */
  YYSYMBOL_SLASH = 152,                    /* SLASH  */
  YYSYMBOL_MODULO = 153,                   /* MODULO  */
  YYSYMBOL_UMINUS = 154,                   /* UMINUS  */
  YYSYMBOL_NOT = 155,                      /* NOT  */
  YYSYMBOL_LNOT = 156,                     /* LNOT  */
  YYSYMBOL_CAST = 157,                     /* CAST  */
  YYSYMBOL_DCOLON = 158,                   /* DCOLON  */
  YYSYMBOL_YYACCEPT = 159,                 /* $accept  */
  YYSYMBOL_program = 160,                  /* program  */
  YYSYMBOL_interface = 161,                /* interface  */
  YYSYMBOL_declaration = 162,              /* declaration  */
  YYSYMBOL_swig_directive = 163,           /* swig_directive  */
  YYSYMBOL_extend_directive = 164,         /* extend_directive  */
  YYSYMBOL_165_1 = 165,                    /* $@1  */
  YYSYMBOL_apply_directive = 166,          /* apply_directive  */
  YYSYMBOL_clear_directive = 167,          /* clear_directive  */
  YYSYMBOL_constant_directive = 168,       /* constant_directive  */
  YYSYMBOL_echo_directive = 169,           /* echo_directive  */
  YYSYMBOL_stringtype = 170,               /* stringtype  */
  YYSYMBOL_fname = 171,                    /* fname  */
  YYSYMBOL_fragment_directive = 172,       /* fragment_directive  */
  YYSYMBOL_include_directive = 173,        /* include_directive  */
  YYSYMBOL_174_2 = 174,                    /* @2  */
  YYSYMBOL_includetype = 175,              /* includetype  */
  YYSYMBOL_inline_directive = 176,         /* inline_directive  */
  YYSYMBOL_insert_directive = 177,         /* insert_directive  */
  YYSYMBOL_module_directive = 178,         /* module_directive  */
  YYSYMBOL_native_directive = 179,         /* native_directive  */
  YYSYMBOL_pragma_directive = 180,         /* pragma_directive  */
  YYSYMBOL_pragma_arg = 181,               /* pragma_arg  */
  YYSYMBOL_pragma_lang = 182,              /* pragma_lang  */
  YYSYMBOL_rename_directive = 183,         /* rename_directive  */
  YYSYMBOL_rename_namewarn = 184,          /* rename_namewarn  */
  YYSYMBOL_feature_directive = 185,        /* feature_directive  */
  YYSYMBOL_stringbracesemi = 186,          /* stringbracesemi  */
  YYSYMBOL_featattr = 187,                 /* featattr  */
  YYSYMBOL_varargs_directive = 188,        /* varargs_directive  */
  YYSYMBOL_varargs_parms = 189,            /* varargs_parms  */
  YYSYMBOL_typemap_directive = 190,        /* typemap_directive  */
  YYSYMBOL_typemap_type = 191,             /* typemap_type  */
  YYSYMBOL_tm_list = 192,                  /* tm_list  */
  YYSYMBOL_tm_list_builder = 193,          /* tm_list_builder  */
  YYSYMBOL_typemap_parm = 194,             /* typemap_parm  */
  YYSYMBOL_types_directive = 195,          /* types_directive  */
  YYSYMBOL_template_directive = 196,       /* template_directive  */
  YYSYMBOL_warn_directive = 197,           /* warn_directive  */
  YYSYMBOL_c_declaration = 198,            /* c_declaration  */
  YYSYMBOL_199_3 = 199,                    /* $@3  */
  YYSYMBOL_200_4 = 200,                    /* $@4  */
  YYSYMBOL_c_decl = 201,                   /* c_decl  */
  YYSYMBOL_auto_type = 202,                /* auto_type  */
  YYSYMBOL_c_decl_tail = 203,              /* c_decl_tail  */
  YYSYMBOL_204_5 = 204,                    /* $@5  */
  YYSYMBOL_value_in_brackets = 205,        /* value_in_brackets  */
  YYSYMBOL_initializer = 206,              /* initializer  */
  YYSYMBOL_207_6 = 207,                    /* @6  */
  YYSYMBOL_208_7 = 208,                    /* @7  */
  YYSYMBOL_cpp_trailing_rettype = 209,     /* cpp_trailing_rettype  */
  YYSYMBOL_cpp_trailing_declarator = 210,  /* cpp_trailing_declarator  */
  YYSYMBOL_cpp_lambda_decl = 211,          /* cpp_lambda_decl  */
  YYSYMBOL_lambda_constexpr = 212,         /* lambda_constexpr  */
  YYSYMBOL_lambda_introducer = 213,        /* lambda_introducer  */
  YYSYMBOL_lambda_template = 214,          /* lambda_template  */
  YYSYMBOL_lambda_body = 215,              /* lambda_body  */
  YYSYMBOL_lambda_tail = 216,              /* lambda_tail  */
  YYSYMBOL_217_8 = 217,                    /* $@8  */
  YYSYMBOL_c_enum_key = 218,               /* c_enum_key  */
  YYSYMBOL_c_enum_inherit = 219,           /* c_enum_inherit  */
  YYSYMBOL_c_enum_forward_decl = 220,      /* c_enum_forward_decl  */
  YYSYMBOL_enum_closed = 221,              /* enum_closed  */
  YYSYMBOL_enum_opened = 222,              /* enum_opened  */
  YYSYMBOL_c_enum_decl = 223,              /* c_enum_decl  */
  YYSYMBOL_c_constructor_decl = 224,       /* c_constructor_decl  */
  YYSYMBOL_deduction_guide = 225,          /* deduction_guide  */
  YYSYMBOL_cpp_declaration = 226,          /* cpp_declaration  */
  YYSYMBOL_cpp_class_decl = 227,           /* cpp_class_decl  */
  YYSYMBOL_228_9 = 228,                    /* @9  */
  YYSYMBOL_229_10 = 229,                   /* $@10  */
  YYSYMBOL_230_11 = 230,                   /* @11  */
  YYSYMBOL_231_12 = 231,                   /* $@12  */
  YYSYMBOL_cpp_opt_declarators = 232,      /* cpp_opt_declarators  */
  YYSYMBOL_cpp_forward_class_decl = 233,   /* cpp_forward_class_decl  */
  YYSYMBOL_cpp_template_decl = 234,        /* cpp_template_decl  */
  YYSYMBOL_235_13 = 235,                   /* $@13  */
  YYSYMBOL_cpp_template_possible = 236,    /* cpp_template_possible  */
  YYSYMBOL_cpp_concept_decl = 237,         /* cpp_concept_decl  */
  YYSYMBOL_238_14 = 238,                   /* @14  */
  YYSYMBOL_template_parms = 239,           /* template_parms  */
  YYSYMBOL_template_parms_builder = 240,   /* template_parms_builder  */
  YYSYMBOL_templateparameter = 241,        /* templateparameter  */
  YYSYMBOL_using_declarator = 242,         /* using_declarator  */
  YYSYMBOL_using_declarators = 243,        /* using_declarators  */
  YYSYMBOL_cpp_using_decl = 244,           /* cpp_using_decl  */
  YYSYMBOL_using_conversion = 245,         /* using_conversion  */
  YYSYMBOL_using_scope = 246,              /* using_scope  */
  YYSYMBOL_cpp_namespace_decl = 247,       /* cpp_namespace_decl  */
  YYSYMBOL_248_15 = 248,                   /* @15  */
  YYSYMBOL_249_16 = 249,                   /* @16  */
  YYSYMBOL_cpp_members = 250,              /* cpp_members  */
  YYSYMBOL_cpp_members_builder = 251,      /* cpp_members_builder  */
  YYSYMBOL_cpp_member_no_dox = 252,        /* cpp_member_no_dox  */
  YYSYMBOL_cpp_member = 253,               /* cpp_member  */
  YYSYMBOL_254_17 = 254,                   /* $@17  */
  YYSYMBOL_cpp_constructor_decl = 255,     /* cpp_constructor_decl  */
  YYSYMBOL_cpp_destructor_decl = 256,      /* cpp_destructor_decl  */
  YYSYMBOL_cpp_conversion_operator = 257,  /* cpp_conversion_operator  */
  YYSYMBOL_cpp_catch_decl = 258,           /* cpp_catch_decl  */
  YYSYMBOL_cpp_static_assert = 259,        /* cpp_static_assert  */
  YYSYMBOL_cpp_protection_decl = 260,      /* cpp_protection_decl  */
  YYSYMBOL_cpp_swig_directive = 261,       /* cpp_swig_directive  */
  YYSYMBOL_cpp_vend = 262,                 /* cpp_vend  */
  YYSYMBOL_anonymous_bitfield = 263,       /* anonymous_bitfield  */
  YYSYMBOL_anon_bitfield_type = 264,       /* anon_bitfield_type  */
  YYSYMBOL_storage_class = 265,            /* storage_class  */
  YYSYMBOL_storage_class_list = 266,       /* storage_class_list  */
  YYSYMBOL_storage_class_raw = 267,        /* storage_class_raw  */
  YYSYMBOL_parms = 268,                    /* parms  */
  YYSYMBOL_rawparms = 269,                 /* rawparms  */
  YYSYMBOL_parm_no_dox = 270,              /* parm_no_dox  */
  YYSYMBOL_auto_parameter_type = 271,      /* auto_parameter_type  */
  YYSYMBOL_parm = 272,                     /* parm  */
  YYSYMBOL_valparms = 273,                 /* valparms  */
  YYSYMBOL_valparms_builder = 274,         /* valparms_builder  */
  YYSYMBOL_valparm = 275,                  /* valparm  */
  YYSYMBOL_def_args = 276,                 /* def_args  */
  YYSYMBOL_qualified_parameters = 277,     /* qualified_parameters  */
  YYSYMBOL_parameter_declarator = 278,     /* parameter_declarator  */
  YYSYMBOL_plain_declarator = 279,         /* plain_declarator  */
  YYSYMBOL_declarator = 280,               /* declarator  */
  YYSYMBOL_notso_direct_declarator = 281,  /* notso_direct_declarator  */
  YYSYMBOL_direct_declarator = 282,        /* direct_declarator  */
  YYSYMBOL_abstract_declarator = 283,      /* abstract_declarator  */
  YYSYMBOL_direct_abstract_declarator = 284, /* direct_abstract_declarator  */
  YYSYMBOL_pointer = 285,                  /* pointer  */
  YYSYMBOL_further_member_pointer = 286,   /* further_member_pointer  */
  YYSYMBOL_member_pointer_tail = 287,      /* member_pointer_tail  */
  YYSYMBOL_unnamed_declarator = 288,       /* unnamed_declarator  */
  YYSYMBOL_qualifiers_of_a_type = 289,     /* qualifiers_of_a_type  */
  YYSYMBOL_noexcept_of_a_type = 290,       /* noexcept_of_a_type  */
  YYSYMBOL_cv_ref_qualifier = 291,         /* cv_ref_qualifier  */
  YYSYMBOL_ref_qualifier = 292,            /* ref_qualifier  */
  YYSYMBOL_type_qualifier = 293,           /* type_qualifier  */
  YYSYMBOL_type_qualifier_raw = 294,       /* type_qualifier_raw  */
  YYSYMBOL_type = 295,                     /* type  */
  YYSYMBOL_rawtype = 296,                  /* rawtype  */
  YYSYMBOL_type_right = 297,               /* type_right  */
  YYSYMBOL_decltype = 298,                 /* decltype  */
  YYSYMBOL_decltype_alone = 299,           /* decltype_alone  */
  YYSYMBOL_300_18 = 300,                   /* @18  */
  YYSYMBOL_301_19 = 301,                   /* @19  */
  YYSYMBOL_decltypeexpr = 302,             /* decltypeexpr  */
  YYSYMBOL_primitive_type = 303,           /* primitive_type  */
  YYSYMBOL_primitive_type_list = 304,      /* primitive_type_list  */
  YYSYMBOL_type_specifier = 305,           /* type_specifier  */
  YYSYMBOL_definetype = 306,               /* definetype  */
  YYSYMBOL_default_delete = 307,           /* default_delete  */
  YYSYMBOL_deleted_definition = 308,       /* deleted_definition  */
  YYSYMBOL_explicit_default = 309,         /* explicit_default  */
  YYSYMBOL_ename = 310,                    /* ename  */
  YYSYMBOL_constant_directives = 311,      /* constant_directives  */
  YYSYMBOL_optional_ignored_defines = 312, /* optional_ignored_defines  */
  YYSYMBOL_optional_enum_value_defines = 313, /* optional_enum_value_defines  */
  YYSYMBOL_enumlist = 314,                 /* enumlist  */
  YYSYMBOL_enumlist_item = 315,            /* enumlist_item  */
  YYSYMBOL_edecl_with_dox = 316,           /* edecl_with_dox  */
  YYSYMBOL_edecl = 317,                    /* edecl  */
  YYSYMBOL_etype = 318,                    /* etype  */
  YYSYMBOL_expr = 319,                     /* expr  */
  YYSYMBOL_opens_a_call = 320,             /* opens_a_call  */
  YYSYMBOL_exprmem = 321,                  /* exprmem  */
  YYSYMBOL_constraint = 322,               /* constraint  */
  YYSYMBOL_constraint_or = 323,            /* constraint_or  */
  YYSYMBOL_constraint_and = 324,           /* constraint_and  */
  YYSYMBOL_constraint_primary = 325,       /* constraint_primary  */
  YYSYMBOL_326_20 = 326,                   /* @20  */
  YYSYMBOL_requires_expression = 327,      /* requires_expression  */
  YYSYMBOL_requirement_parameter_list_opt = 328, /* requirement_parameter_list_opt  */
  YYSYMBOL_requirement_body = 329,         /* requirement_body  */
  YYSYMBOL_exprsimple = 330,               /* exprsimple  */
  YYSYMBOL_valexpr = 331,                  /* valexpr  */
  YYSYMBOL_exprnum = 332,                  /* exprnum  */
  YYSYMBOL_exprcomma = 333,                /* exprcomma  */
  YYSYMBOL_exprcompound = 334,             /* exprcompound  */
  YYSYMBOL_fold_operator = 335,            /* fold_operator  */
  YYSYMBOL_variadic_opt = 336,             /* variadic_opt  */
  YYSYMBOL_inherit = 337,                  /* inherit  */
  YYSYMBOL_raw_inherit = 338,              /* raw_inherit  */
  YYSYMBOL_339_21 = 339,                   /* $@21  */
  YYSYMBOL_base_list = 340,                /* base_list  */
  YYSYMBOL_base_specifier = 341,           /* base_specifier  */
  YYSYMBOL_342_22 = 342,                   /* @22  */
  YYSYMBOL_343_23 = 343,                   /* @23  */
  YYSYMBOL_base_name = 344,                /* base_name  */
  YYSYMBOL_access_specifier = 345,         /* access_specifier  */
  YYSYMBOL_templcpptype = 346,             /* templcpptype  */
  YYSYMBOL_cpptype = 347,                  /* cpptype  */
  YYSYMBOL_classkey = 348,                 /* classkey  */
  YYSYMBOL_classkeyopt = 349,              /* classkeyopt  */
  YYSYMBOL_opt_virtual = 350,              /* opt_virtual  */
  YYSYMBOL_virt_specifier_seq = 351,       /* virt_specifier_seq  */
  YYSYMBOL_virt_specifier_seq_opt = 352,   /* virt_specifier_seq_opt  */
  YYSYMBOL_requires_clause_opt = 353,      /* requires_clause_opt  */
  YYSYMBOL_class_virt_specifier_opt = 354, /* class_virt_specifier_opt  */
  YYSYMBOL_exception_specification = 355,  /* exception_specification  */
  YYSYMBOL_qualifiers_exception_specification = 356, /* qualifiers_exception_specification  */
  YYSYMBOL_cpp_const = 357,                /* cpp_const  */
  YYSYMBOL_ctor_end = 358,                 /* ctor_end  */
  YYSYMBOL_ctor_initializer = 359,         /* ctor_initializer  */
  YYSYMBOL_mem_initializer_list = 360,     /* mem_initializer_list  */
  YYSYMBOL_mem_initializer = 361,          /* mem_initializer  */
  YYSYMBOL_less_valparms_greater = 362,    /* less_valparms_greater  */
  YYSYMBOL_identifier = 363,               /* identifier  */
  YYSYMBOL_idstring = 364,                 /* idstring  */
  YYSYMBOL_idstringopt = 365,              /* idstringopt  */
  YYSYMBOL_idcolon = 366,                  /* idcolon  */
  YYSYMBOL_idcolontail = 367,              /* idcolontail  */
  YYSYMBOL_idtemplate = 368,               /* idtemplate  */
  YYSYMBOL_idtemplatetemplate = 369,       /* idtemplatetemplate  */
  YYSYMBOL_idcolonnt = 370,                /* idcolonnt  */
  YYSYMBOL_idcolontailnt = 371,            /* idcolontailnt  */
  YYSYMBOL_string = 372,                   /* string  */
  YYSYMBOL_wstring = 373,                  /* wstring  */
  YYSYMBOL_stringbrace = 374,              /* stringbrace  */
  YYSYMBOL_options = 375,                  /* options  */
  YYSYMBOL_kwargs = 376,                   /* kwargs  */
  YYSYMBOL_kwargs_builder = 377,           /* kwargs_builder  */
  YYSYMBOL_stringnum = 378                 /* stringnum  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;


/* Second part of user prologue.  */
#line 3539 "CParse/parser.y"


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


#line 3978 "CParse/parser.c"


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
#define YYLAST   11331

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  159
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  220
/* YYNRULES -- Number of rules.  */
#define YYNRULES  782
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  1412

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   413


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX) YY_CAST (yysymbol_kind_t, YYX)

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,  3841,  3841,  3853,  3857,  3860,  3863,  3866,  3869,  3874,
    3883,  3888,  3897,  3902,  3903,  3904,  3905,  3906,  3915,  3931,
    3942,  3943,  3944,  3945,  3946,  3947,  3948,  3949,  3950,  3951,
    3952,  3953,  3954,  3955,  3956,  3957,  3958,  3959,  3960,  3967,
    3967,  4050,  4060,  4074,  4104,  4129,  4147,  4151,  4162,  4171,
    4184,  4191,  4195,  4206,  4216,  4231,  4244,  4244,  4305,  4306,
    4313,  4331,  4365,  4370,  4380,  4386,  4404,  4447,  4454,  4481,
    4487,  4494,  4495,  4498,  4499,  4506,  4552,  4598,  4609,  4612,
    4639,  4645,  4653,  4659,  4667,  4668,  4669,  4672,  4678,  4685,
    4721,  4722,  4756,  4775,  4785,  4800,  4822,  4827,  4830,  4841,
    4853,  4858,  4871,  4883,  5171,  5181,  5188,  5189,  5190,  5194,
    5194,  5237,  5243,  5262,  5262,  5284,  5291,  5392,  5442,  5506,
    5573,  5619,  5666,  5710,  5721,  5763,  5768,  5778,  5779,  5780,
    5781,  5789,  5793,  5793,  5823,  5827,  5840,  5841,  5852,  5853,
    5860,  5853,  5866,  5881,  5884,  5892,  5895,  5899,  5903,  5907,
    5911,  5914,  5929,  5935,  5941,  5949,  5950,  5953,  5958,  5961,
    5964,  5968,  5969,  5969,  5981,  5984,  5987,  5996,  5999,  6006,
    6026,  6033,  6044,  6075,  6206,  6265,  6275,  6276,  6277,  6278,
    6279,  6280,  6289,  6386,  6289,  6578,  6625,  6578,  6804,  6805,
    6822,  6842,  6842,  7091,  7097,  7103,  7104,  7105,  7106,  7109,
    7113,  7114,  7115,  7116,  7129,  7129,  7142,  7145,  7150,  7153,
    7164,  7172,  7181,  7190,  7261,  7272,  7283,  7295,  7305,  7319,
    7322,  7330,  7333,  7358,  7393,  7403,  7409,  7409,  7467,  7467,
    7489,  7516,  7519,  7524,  7527,  7532,  7538,  7542,  7573,  7574,
    7591,  7592,  7593,  7594,  7595,  7596,  7597,  7602,  7603,  7604,
    7605,  7606,  7607,  7608,  7609,  7610,  7611,  7613,  7614,  7618,
    7622,  7622,  7641,  7681,  7726,  7747,  7770,  7794,  7819,  7844,
    7852,  7859,  7866,  7874,  7882,  7885,  7887,  7888,  7889,  7890,
    7891,  7892,  7893,  7894,  7897,  7901,  7906,  7913,  7933,  7934,
    7935,  7937,  7943,  7985,  7988,  7989,  7997,  7998,  8008,  8009,
    8010,  8011,  8012,  8013,  8014,  8021,  8033,  8034,  8038,  8043,
    8049,  8056,  8063,  8068,  8090,  8106,  8114,  8125,  8129,  8132,
    8136,  8140,  8147,  8148,  8154,  8162,  8167,  8170,  8181,  8218,
    8226,  8235,  8238,  8245,  8251,  8259,  8265,  8272,  8284,  8290,
    8296,  8306,  8310,  8315,  8321,  8330,  8347,  8366,  8385,  8390,
    8398,  8407,  8416,  8420,  8429,  8440,  8448,  8459,  8474,  8486,
    8499,  8509,  8523,  8532,  8542,  8552,  8562,  8574,  8586,  8599,
    8610,  8621,  8633,  8647,  8652,  8658,  8670,  8681,  8685,  8691,
    8697,  8703,  8709,  8714,  8726,  8737,  8747,  8758,  8769,  8780,
    8799,  8805,  8818,  8830,  8835,  8841,  8847,  8852,  8858,  8864,
    8875,  8887,  8898,  8910,  8921,  8932,  8954,  8967,  8972,  8978,
    8984,  8990,  8999,  9008,  9009,  9018,  9027,  9033,  9039,  9044,
    9050,  9058,  9069,  9080,  9091,  9096,  9101,  9104,  9133,  9151,
    9158,  9171,  9176,  9180,  9185,  9195,  9201,  9209,  9210,  9214,
    9218,  9223,  9231,  9232,  9236,  9242,  9248,  9256,  9265,  9269,
    9280,  9281,  9286,  9292,  9293,  9297,  9300,  9305,  9312,  9316,
    9322,  9326,  9332,  9333,  9334,  9340,  9346,  9350,  9351,  9355,
    9362,  9367,  9373,  9374,  9375,  9376,  9378,  9381,  9384,  9385,
    9390,  9391,  9394,  9400,  9406,  9400,  9424,  9427,  9444,  9470,
    9471,  9525,  9529,  9533,  9537,  9541,  9545,  9549,  9553,  9557,
    9561,  9565,  9569,  9573,  9577,  9583,  9584,  9587,  9588,  9592,
    9600,  9609,  9610,  9613,  9614,  9618,  9619,  9624,  9625,  9635,
    9639,  9644,  9650,  9660,  9671,  9682,  9687,  9692,  9693,  9699,
    9707,  9726,  9744,  9745,  9779,  9780,  9784,  9788,  9792,  9796,
    9800,  9805,  9811,  9825,  9834,  9859,  9898,  9901,  9902,  9907,
    9908,  9913,  9919,  9919,  9936,  9940,  9946,  9963,  9966,  9971,
    9978,  9979,  9980,  9986,  9992, 10005, 10020, 10028, 10036, 10043,
   10053, 10060, 10061, 10071, 10079, 10084, 10091, 10097, 10108, 10147,
   10157, 10167, 10177, 10188, 10199, 10220, 10243, 10244, 10245, 10246,
   10247, 10248, 10249, 10250, 10251, 10252, 10256, 10261, 10268, 10273,
   10278, 10289, 10300, 10305, 10310, 10315, 10320, 10325, 10330, 10335,
   10340, 10345, 10350, 10355, 10360, 10365, 10370, 10379, 10390, 10395,
   10400, 10405, 10410, 10428, 10433, 10438, 10443, 10448, 10453, 10458,
   10463, 10468, 10473, 10478, 10483, 10488, 10493, 10498, 10507, 10517,
   10522, 10527, 10532, 10537, 10543, 10558, 10565, 10591, 10602, 10607,
   10614, 10615, 10616, 10617, 10618, 10619, 10620, 10621, 10622, 10623,
   10626, 10629, 10634, 10637, 10637, 10638, 10641, 10663, 10674, 10674,
   10697, 10697, 10721, 10722, 10727, 10728, 10729, 10732, 10737, 10744,
   10745, 10749, 10755, 10758, 10761, 10766, 10767, 10770, 10771, 10774,
   10777, 10780, 10783, 10788, 10789, 10801, 10804, 10809, 10812, 10817,
   10822, 10826, 10830, 10836, 10841, 10847, 10852, 10855, 10862, 10863,
   10867, 10871, 10876, 10887, 10898, 10904, 10910, 10916, 10930, 10931,
   10934, 10935, 10936, 10937, 10940, 10952, 10958, 10967, 10968, 10969,
   10972, 10973, 10974, 10977, 10978, 10981, 10986, 10991, 10995, 10999,
   11002, 11007, 11011, 11019, 11023, 11026, 11030, 11036, 11042, 11045,
   11052, 11053, 11057, 11065, 11069, 11073, 11076, 11079, 11082, 11088,
   11092, 11095, 11099, 11105, 11112, 11114, 11120, 11126, 11132, 11135,
   11136, 11140, 11143, 11156, 11160, 11165, 11172, 11181, 11186, 11193,
   11198, 11207, 11208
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
  "LAMBDA", "CALL_LPAREN", "VALUE_LPAREN", "NAME_LPAREN", "TYPE_EQUAL",
  "TEMPLATE_INSTANCE", "INCREMENT", "ASSIGNMENT", "NAMED_CAST",
  "LESSTHANOREQUALTO", "GREATERTHANOREQUALTO", "EQUALTO", "NOTEQUALTO",
  "LESSEQUALGREATER", "ARROW", "ARROWSTAR", "QUESTIONMARK", "TYPES",
  "PARMS", "NONID", "DSTAR", "DCNOT", "TEMPLATE", "OPERATOR",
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
  "c_declaration", "$@3", "$@4", "c_decl", "auto_type", "c_decl_tail",
  "$@5", "value_in_brackets", "initializer", "@6", "@7",
  "cpp_trailing_rettype", "cpp_trailing_declarator", "cpp_lambda_decl",
  "lambda_constexpr", "lambda_introducer", "lambda_template",
  "lambda_body", "lambda_tail", "$@8", "c_enum_key", "c_enum_inherit",
  "c_enum_forward_decl", "enum_closed", "enum_opened", "c_enum_decl",
  "c_constructor_decl", "deduction_guide", "cpp_declaration",
  "cpp_class_decl", "@9", "$@10", "@11", "$@12", "cpp_opt_declarators",
  "cpp_forward_class_decl", "cpp_template_decl", "$@13",
  "cpp_template_possible", "cpp_concept_decl", "@14", "template_parms",
  "template_parms_builder", "templateparameter", "using_declarator",
  "using_declarators", "cpp_using_decl", "using_conversion", "using_scope",
  "cpp_namespace_decl", "@15", "@16", "cpp_members", "cpp_members_builder",
  "cpp_member_no_dox", "cpp_member", "$@17", "cpp_constructor_decl",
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
  "decltype", "decltype_alone", "@18", "@19", "decltypeexpr",
  "primitive_type", "primitive_type_list", "type_specifier", "definetype",
  "default_delete", "deleted_definition", "explicit_default", "ename",
  "constant_directives", "optional_ignored_defines",
  "optional_enum_value_defines", "enumlist", "enumlist_item",
  "edecl_with_dox", "edecl", "etype", "expr", "opens_a_call", "exprmem",
  "constraint", "constraint_or", "constraint_and", "constraint_primary",
  "@20", "requires_expression", "requirement_parameter_list_opt",
  "requirement_body", "exprsimple", "valexpr", "exprnum", "exprcomma",
  "exprcompound", "fold_operator", "variadic_opt", "inherit",
  "raw_inherit", "$@21", "base_list", "base_specifier", "@22", "@23",
  "base_name", "access_specifier", "templcpptype", "cpptype", "classkey",
  "classkeyopt", "opt_virtual", "virt_specifier_seq",
  "virt_specifier_seq_opt", "requires_clause_opt",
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

#define YYPACT_NINF (-1281)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-749)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
     408,  9713,  9785,   263,   111,  9079, -1281, -1281, -1281, -1281,
   -1281, -1281, -1281, -1281, -1281, -1281, -1281, -1281, -1281, -1281,
   -1281, -1281, -1281, -1281, -1281, -1281, -1281, -1281, -1281, -1281,
     358,   225,   412,   249,   938, -1281, -1281,   -41,   257, 10546,
   -1281,   141, -1281,  1944,   383, 10615, -1281,  2139,   701, -1281,
     264, -1281, -1281,  6374, -1281,   141,   257,   313,   120, -1281,
     426, -1281, 10075, -1281,   280, -1281, -1281, -1281,   409, -1281,
   -1281,    83,   424, 10275, -1281, -1281,   424,   472,   498,   519,
   -1281, -1281, -1281,   528, -1281,   552, -1281, -1281,   384,   119,
     586,   325,   596,   598, 10684, 10684,   602,   648,   570, -1281,
     662,   608, -1281, -1281, -1281, -1281, -1281, -1281, -1281, -1281,
   -1281, -1281, -1281,   424, -1281, -1281, -1281, -1281, -1281, -1281,
    2212, -1281, -1281, -1281, -1281, -1281, -1281, -1281, -1281, -1281,
   -1281, -1281, -1281, -1281, -1281, -1281, -1281, -1281,   692, -1281,
   -1281, -1281, -1281, 10753,   915, -1281, -1281, -1281, -1281, -1281,
   -1281, -1281, -1281,   938,   105,  3588, -1281, -1281, -1281,  8563,
    2107,  3739,  4343, 10822,    80,    79,   363,   938,   141, -1281,
   -1281,   212,   444, -1281,   571,  1951,   502,   212,   609, -1281,
     938, -1281,   938,   638, -1281, -1281, -1281,   938,   588, -1281,
   -1281, -1281,   938,   224,   159, -1281, -1281,   719, -1281,   181,
   -1281,   999, -1281, -1281,   335,   999,   999,   319, 10822,  3278,
     706,    37, -1281,    51,   224,   224,   999,  9931, 10075, -1281,
     141,   141,   141, -1281, -1281,   634,   567,   429, -1281,    56,
     730,   224, -1281, -1281,   999, -1281,   773, 10075,   747,  1521,
     754,   782, -1281,   999,   570,   773, 10075, 10003,   570,  2474,
     628,  1663,   999,   543,  1329,   132,   698,   228, -1281,  3278,
     141, 10615,  3415,   255,   752,   570, -1281, -1281,   224,   257,
   -1281,   120, -1281, -1281, -1281, -1281, -1281, -1281, -1281, -1281,
   -1281, -1281, -1281, -1281, -1281,  4494, 10433,   800,   807,   817,
   -1281,   141,  8118,   257,  8118,  8118,  8118,  8118,  8118,  8118,
   -1281,   756,   823, -1281,   414,  1468,  5354,   158, -1281, -1281,
      48, -1281, -1281,   299,   799,   810,  8692,   379,   379,   826,
     833,   592,  2410,    77, -1281, -1281, -1281, -1281,   818, -1281,
   -1281, -1281,  5354, -1281,    99, -1281,  8904,  8603,   844,  8821,
     132,   141,   607,   592, -1281, -1281,   132,   637,   592, -1281,
     938, -1281, -1281, 10075,  4645,   212, 10075, -1281,  4796,   132,
    1126,  2750,   938,   637,   592, -1281,   758,   607,   592, -1281,
    1681,   938,   938,   938,    81,   938, -1281,   257,   120,   897,
    9857, -1281,   858, -1281, -1281,   862,   773, -1281, -1281,   851,
     880,   882, -1281, -1281, -1281,   702,   212,   640,  3890, -1281,
   -1281, -1281, -1281,   141,   898,   873,   899,   907,   911, -1281,
     914,   918,   910,   919, 10822, -1281, 10822,   159, -1281,   141,
   -1281,   924,   926, -1281,   927, 10684,   363, -1281, -1281,   686,
    2806, -1281, -1281, 10684, -1281,   932, -1281,   809,   339,   936,
     878,   891,   942, -1281, -1281,   346,    71,  1123,  1123,  1332,
     368,   874,   966,  1145,   132,   132,   607,   968, 10075,   132,
    2195,  2283,   607,   877,  2371, -1281,   964,  1861,   946,   510,
    8950,  1677, -1281,   972, -1281,   333,  3278,   773,  2650,   257,
   -1281, -1281,  2973,  3543,   916,   828, -1281,   985,   414, -1281,
   -1281, -1281, 10075,   984,  1014,   940,    28,  6109,   940,   940,
     -11,   940,   940, -1281,  3588, -1281, -1281, -1281, -1281,  4947,
    5098,  8118,  8118,  8118, -1281,  8118,  5249,  5400,  5551,  5702,
    8118,  8118,  8118,  5853,  6004,  6155,  6306,  6457,  6608,  6759,
    6910,  7061,  7212,  7363,  7514, -1281,  1053,  1056, -1281,  1058,
    1065, -1281, -1281, -1281,   626,   626,  8622,   156,   681, -1281,
    1155,   471, -1281,   626,   379,  1244,   939,   680, -1281, -1281,
    8622,   697, -1281,   951, 10075,  3158,  3158,  2813,    65,   607,
   -1281, 10075,  7665,   607, 10075,   212,  1043, -1281, 11027, -1281,
    1045, -1281, 11074,   607,   132,   607,   592, -1281,   132,   637,
     592, -1281,   938,   212,  1850,   132,  1041,  2743,   607,   592,
     124, -1281,  1120,   938,   120, -1281, -1281, -1281, 10075, -1281,
   10075,   703, -1281,  3054, -1281,   999,  1047, 10075,  1050,  1052,
   -1281,   695,  3847,  1054, 10075,  3278,  1055, -1281, -1281, -1281,
   -1281,  1521,  9208,  1064, -1281,   915, 10684,  1068,  1063, 10075,
    2750, -1281,   536,  1069,   999, 10075,    89, 10003,  1022, 10003,
   -1281, -1281,  1123,   680,  1527,   132,   132,  1938,    39, -1281,
    1073,   132,   132,   607,  2480,  2743,   246,  2994,  1075,   262,
    1030,  1033,   401, -1281, -1281,   944, -1281,   431, -1281, -1281,
     420,   216, 10891,   721,  1081,   179,  1036,   390,  1051, -1281,
   -1281, -1281,  1059,  1677, -1281, -1281,  4147, -1281, -1281, -1281,
   -1281, -1281, -1281, -1281, -1281, -1281, -1281, -1281,  8118,  8420,
    8118,  7816,  4041,  4192,  8269,    92,  7967, -1281,  8118,   224,
    1097, -1281, -1281,  1102, -1281, -1281, -1281,  2828, -1281,  2828,
    2765,  6109,   -11,  5354, -1281,  2828, -1281,  2828, -1281,  3879,
   -1281,  3879,  2492,   940, 11178, -1281,  5656, -1281,  2765, -1281,
    5807, -1281,  5958, -1281,  6109, -1281,  1274, -1281,  1274, -1281,
     886, -1281,   886, -1281,   -11, -1281,   -11, -1281,   -11, -1281,
   -1281, -1281, -1281,   626,   939,   938, -1281, -1281,  1449,  1103,
   -1281, -1281,  1067,   737, -1281,  1509,   697,  1104,   763,  1110,
    2806,   680,  1023,  1026,   722,  1118,   778,  1463,  3158,  1704,
     939, -1281,   680,  1124, -1281, 11127,  1127, -1281,  1924, -1281,
     471, -1281,   607,   607,   212, -1281,   132,  1113,  3402,   607,
     592, -1281,   246,   607,   132,   132,   607, -1281, -1281,   607,
     592,   174, -1281, -1281, -1281, -1281, -1281,   773,  9337, -1281,
   -1281,   339, -1281,  1122, -1281,  1139, -1281, -1281, -1281, -1281,
     773,  1128,   348,  1125,  1645, -1281,  1677, -1281,  1121, -1281,
   -1281,  9466, 10822,   606, 10075, -1281,  1140,  1025, -1281,   439,
    1082, -1281,  1150,  1146, -1281, -1281, -1281,  1154, -1281,   773,
   -1281,  1093,   401,  1115, -1281, -1281,   680,  1677,   470,   132,
     680, -1281,  3402,  1167, -1281,  1114,  1173, 10075,  8118, -1281,
   -1281, -1281, -1281, -1281, -1281,  1077,  1078, -1281, -1281, -1281,
   -1281, -1281,   788,   401, -1281, -1281, 10822, -1281, -1281, -1281,
    8742,  3152,  8118, -1281,   619, -1281, -1281,  1180, -1281,   979,
    3443,  1178,   294, -1281,  4298,   940,  5354,  1183,  4449,  8118,
    8118, 10822,  8118,  1184,  1188,  1204,  4600,  5354,  1205, -1281,
   -1281,  8118,   938, -1281,  8118, -1281, -1281, -1281, -1281,  1536,
   -1281,  1116,  1206,  1212,  2371,  1307, -1281,  1664, -1281, -1281,
   -1281,  1551,   803, -1281,  1590,  1215,   763,  1221,   680, -1281,
   -1281,  1924, -1281, -1281, -1281,   607,   132,   132,   607,   607,
     607,   607, -1281, -1281,  3054,   431,  3443,  3054,   999,  1224,
   -1281,  1677,  1226, -1281, -1281,  3278,    33, -1281, 10684, -1281,
    1232,   431,    97,   224,   238, -1281,  3588,   361, -1281, 10075,
     729, -1281, -1281,  3758,  9595,  1234, -1281,   680, -1281, -1281,
    1022, -1281,  1241,  4751, -1281,   401,   401,  1246, -1281,   820,
     438,  1228, 10075,  3890, 10822,  1238,  1230, -1281,  1261,  5354,
   -1281, -1281, -1281, -1281, -1281, -1281,  1051, -1281, -1281, -1281,
     344, -1281, -1281, -1281,  1262,  1231,  1233,  1236, 10931, -1281,
   -1281, -1281, -1281, -1281, -1281, -1281, -1281, -1281, -1281, -1281,
   -1281, -1281, -1281, -1281, -1281, -1281, -1281, -1281, -1281,  1263,
   10158,  1174, -1281, -1281, -1281, -1281, -1281, -1281, -1281, -1281,
    8492, -1281, -1281, -1281, 10822, -1281, -1281, -1281,   940,   940,
     940,  8118,  8118, -1281, -1281, -1281,  5505,  4902, -1281,  2003,
   -1281, -1281,   246, -1281,   389, -1281, -1281, -1281, -1281,  1657,
   -1281,  1276,  1278,   607,   607, -1281, -1281,   212,  1277,   773,
    1125,  2338,    89, -1281,  1285, -1281,  1286, -1281, -1281, -1281,
     439, -1281, -1281,   439,  1235, -1281, -1281,  1292,   225,   740,
     141,    83,   141,  1240, -1281, -1281, -1281, -1281, -1281, -1281,
   -1281, -1281, -1281, -1281, 10344, -1281, -1281,    69,   820, -1281,
    1078, -1281, -1281, -1281,   580, -1281, -1281, -1281,   592,   794,
    1228, -1281,    72,  1299,   306,  1297,  1303,  1022,   788,   141,
     743, -1281,  3308,  3278, -1281, -1281,   225, -1281,  1051, -1281,
   -1281, -1281, -1281, -1281, -1281, 11030, -1281, -1281,  1273,  1287,
   10822,   224,  1288,  4011,  1289,   500,  3443,   820,   940,   940,
   -1281, -1281, -1281, -1281,  1309, -1281, -1281, -1281,  1677, -1281,
   -1281, -1281, -1281, -1281,  1317,  1325, -1281,   212,  1316,  1319,
   10003, 10075, -1281,   526, -1281,   619, -1281, -1281,   592, -1281,
     224,  1228, -1281,  1321, -1281,    12, -1281,  1338,   765, -1281,
    1328,  1339,  1349,  1345,   416, -1281, -1281, -1281, -1281,  5053,
    1677, -1281,   344,  3443,  2461,   109,  1354,  8118,  8950, -1281,
    1350,   580, -1281,  1355, -1281, -1281, -1281, 10822, -1281,  1295,
    1362, -1281, -1281, -1281, -1281, -1281, -1281,  1228,  2839,  1228,
   -1281,  1228, -1281, -1281, -1281, -1281,   141, -1281, -1281, -1281,
   -1281,   580,   225,  1359, -1281, -1281,  1677, 10075,  1368,  1370,
      31, 10075,  5203,  1371, -1281,   619, -1281,  1521,  1372,  1022,
    1330,  1373, -1281,  8118, -1281,  1677, -1281, -1281,  1374,   619,
   -1281, -1281,   580,  1378, 10075, 10075, 10075,  1391,  1392, -1281,
    8742,  2461, -1281,  1389, -1281, -1281, -1281,  1677, -1281, -1281,
    5354,   580, -1281, -1281,   619,  1677,  1396,  1402,  1403, 10075,
    1677, -1281, -1281, -1281,   206,   619, -1281, -1281,   713,  1677,
    1677,  1677,  1405, -1281, 10822,   526, -1281, -1281, -1281,  3890,
   -1281, -1281, -1281,  1677,  1022, -1281,  1406, -1281,  1407, -1281,
     526, -1281
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int16 yydefact[] =
{
      12,     0,     0,     0,     0,     0,     4,   727,   491,   499,
     492,   493,   496,   497,   494,   495,   474,   498,   473,   500,
     501,   502,   503,   504,   316,   462,   463,   464,   680,   681,
     164,   661,   661,     0,   127,   728,   729,     0,   739,     0,
     317,     0,   322,   336,     0,     0,   460,   336,   467,   478,
     480,   472,   488,   489,   679,     0,   748,   476,   737,     6,
       0,     8,   312,     1,    17,    62,    58,    59,     0,   299,
      16,   296,   773,     0,    78,    79,   773,    74,     0,     0,
     298,   300,   301,     0,   302,     0,   303,   304,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   193,
       0,     0,    10,    11,     9,    13,    20,    21,    22,    23,
      24,    25,    26,   773,    27,    28,    29,    30,    31,    32,
       0,    33,    34,    35,    36,    37,    38,    14,   105,   111,
     107,   106,    18,   108,    15,   176,   177,   178,     0,   179,
     180,   181,   115,     0,   292,   294,   166,   165,   660,   677,
     479,   678,   483,   129,     0,   325,   740,   323,   475,   312,
     336,     0,     0,     0,   739,   661,   661,   434,     0,   340,
     314,   336,   352,   442,   413,   661,   448,   336,   390,     3,
     128,   461,   466,   476,   471,   313,   469,   468,     0,   490,
     477,   749,   318,     0,     0,   735,     5,     0,   305,   306,
      19,     0,   764,   194,   297,     0,     0,     0,     0,     0,
     465,   748,   476,   686,     0,     0,     0,   312,   312,   270,
       0,     0,     0,   219,   215,     0,   214,   737,   228,   748,
       0,     0,    60,    61,     0,    48,    49,   312,     0,   348,
       0,    96,    97,   734,     0,   104,   312,   207,     0,     0,
       0,     0,     0,   352,     0,     0,   390,     0,   221,     0,
     512,     0,     0,   665,   476,   296,   295,   484,     0,   741,
     750,   738,   768,   564,   565,   586,   587,   588,   589,   590,
     591,   592,   593,   594,   595,     0,     0,     0,     0,   558,
     541,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     328,     0,   324,   326,   533,   465,     0,   561,   573,   571,
     532,   560,   572,   476,   562,   563,   312,   661,   661,     0,
       0,   413,   661,   476,   315,   335,   509,   510,   331,   506,
     507,   508,   505,   532,   476,   424,     0,   332,     0,   312,
     660,     0,   354,   415,   417,   373,   660,   353,   414,   416,
     433,   391,   338,   312,     0,   336,   312,   443,     0,   660,
     661,   661,   432,   349,   408,   407,   373,   355,   449,   339,
     418,   130,   470,   320,     0,   319,   747,   745,   744,     0,
     312,   308,   307,   731,   730,     0,   732,   763,   109,   777,
       0,   774,    66,    47,    46,     0,   336,   352,     0,   683,
     684,   682,   685,     0,     0,    70,    88,     0,     0,    90,
       0,     0,   217,     0,     0,   216,     0,   225,    12,     0,
     226,     0,     0,    95,     0,     0,   661,    99,   345,   352,
     661,   346,    42,     0,   733,     0,    52,     0,    51,     0,
       0,     0,   206,   208,   213,   679,     0,     0,     0,     0,
     730,     0,     0,     0,     0,     0,   353,     0,   312,     0,
       0,     0,   349,   373,     0,   220,   214,   711,   168,   748,
     312,   711,   663,     0,   662,   477,     0,   297,     0,   751,
     742,   736,     0,     0,   571,     0,   566,     0,     0,   570,
     567,   568,   312,     0,     0,   574,     0,   584,   647,   646,
     585,   648,   649,   726,     0,   534,   545,   535,   544,     0,
       0,     0,     0,     0,   575,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   540,     0,     0,   330,     0,
       0,   767,   766,   765,   661,   661,   661,   476,     0,   390,
       0,   429,   426,   661,   661,     0,   390,   418,   334,   425,
     661,   448,   333,     0,   312,   661,   661,   661,   476,   366,
     374,   312,     0,   365,   312,   336,     0,   403,     0,   341,
       0,   422,     0,   362,   660,   351,   412,   410,   660,   350,
     411,   409,   431,   336,   420,     0,     0,   444,   356,   446,
     437,   435,   419,   321,   481,   746,   743,     7,   312,   309,
     312,     0,    12,     0,   772,     0,     0,   312,     0,     0,
      73,     0,     0,     0,     0,     0,     0,   222,   218,   223,
     224,   348,     0,     0,    12,   293,     0,   100,     0,   312,
     661,    98,     0,     0,     0,     0,     0,   207,   696,     0,
     210,    56,     0,     0,     0,     0,     0,     0,     0,    75,
       0,     0,     0,   350,     0,     0,     0,     0,     0,   700,
     689,   690,     0,   459,   458,   705,   457,   455,   701,   706,
     708,     0,     0,     0,     0,   476,   708,   336,   688,   185,
     190,   697,   665,   711,   487,   485,     0,   752,   657,   656,
     654,   655,   653,   658,   659,   650,   651,   652,     0,   577,
       0,     0,     0,     0,   434,     0,     0,   576,     0,     0,
       0,   559,   556,     0,   542,   327,   641,   620,   640,   619,
     613,   612,   611,   598,   643,   622,   642,   621,   636,   615,
     637,   616,   644,   599,     0,   635,   614,   634,   610,   630,
     606,   631,   607,   629,   605,   632,   608,   633,   609,   624,
     600,   625,   601,   626,   602,   627,   603,   628,   604,   539,
     537,   538,   536,   661,     0,   418,   398,   395,     0,   453,
     430,   451,   450,     0,   392,     0,   420,     0,   352,     0,
     661,   419,   390,     0,   418,     0,     0,     0,   661,     0,
     373,   375,   418,     0,   387,     0,     0,   344,   405,   404,
     427,   423,   364,   363,   336,   342,     0,     0,   445,   357,
     421,   436,     0,   367,     0,     0,   361,   438,   439,   358,
     447,   440,   482,   311,   310,    64,    65,    63,     0,   779,
     782,   781,   775,   778,    44,     0,    43,    39,    72,    69,
      71,     0,   781,    88,     0,    91,   711,   269,     0,   229,
     230,     0,     0,     0,   312,    41,     0,     0,   757,   755,
       0,    55,     0,     0,   771,    85,   770,     0,   102,   769,
      84,     0,     0,   191,   209,    12,     0,   711,     0,     0,
       0,   405,     0,     0,   157,   159,     0,   312,     0,   703,
     692,   691,   554,   552,   710,   546,   547,   549,   555,   551,
     707,   456,     0,     0,   122,   120,     0,   167,   169,   171,
     711,     0,     0,   139,     0,   138,   687,   664,   666,   668,
       0,     0,     0,   486,     0,   578,   596,     0,     0,     0,
       0,   433,     0,     0,     0,     0,     0,   597,     0,   557,
     543,     0,   419,   397,     0,   452,   396,   393,   399,     0,
     401,   373,     0,     0,   418,   420,   444,   419,   406,   381,
     379,     0,     0,   376,     0,     0,   352,     0,   419,   389,
     388,   389,   337,   428,   343,   368,     0,     0,   360,   359,
     372,   371,   441,   110,     0,   405,     0,     0,     0,     0,
      82,   711,     0,   112,   227,     0,   748,    93,     0,    92,
       0,   405,     0,     0,     0,   753,   325,     0,    50,   312,
       0,   695,   113,   293,     0,     0,    77,     0,   126,   158,
     696,   125,     0,     0,   553,     0,     0,     0,   709,   694,
     143,   516,   312,     0,     0,   706,   719,   174,     0,   142,
     140,   135,   132,   131,   134,   116,   688,   675,   674,   676,
       0,   670,   235,   256,     0,     0,     0,     0,   293,   281,
     282,   275,   283,   254,   250,   279,   274,   276,   277,   278,
     280,   255,   251,   252,   238,   245,   244,   248,   247,     0,
     293,   257,   236,   239,   240,   243,   249,   241,   242,   253,
       0,   182,   124,   121,     0,   623,   638,   617,   581,   580,
     579,     0,     0,   639,   618,   569,   645,     0,   394,   420,
     400,   402,   419,   445,     0,   380,   382,   377,   383,     0,
     385,     0,     0,   370,   369,   780,   776,   336,     0,   781,
      88,     0,     0,    89,     0,    67,     0,   101,   347,   758,
     756,   762,   761,   760,     0,    53,    54,     0,   661,   336,
       0,   296,     0,     0,   195,   199,   203,   196,   200,   198,
     192,   202,   197,   201,     0,    57,    76,     0,   699,   704,
     548,   550,   123,   693,   336,   149,   148,   144,   150,   145,
     513,   515,   525,     0,   519,     0,     0,   696,     0,     0,
       0,   117,     0,     0,   667,   673,   661,   672,   688,   260,
     272,   271,   273,   258,   186,   293,   237,   259,   474,   473,
       0,     0,     0,     0,   472,   476,     0,   694,   583,   582,
     454,   378,   384,   386,     0,    40,    87,    83,   711,    80,
      68,    94,   754,   759,     0,     0,   212,   336,     0,     0,
     207,   312,   160,     0,   702,     0,   147,   146,   151,   514,
       0,   516,   527,   529,   170,   516,   521,   520,     0,   716,
       0,     0,   718,   720,     0,   712,   713,   137,   141,     0,
     711,   669,     0,     0,     0,     0,     0,     0,   312,   246,
       0,   336,    45,     0,   103,    86,   211,     0,   204,     0,
       0,   162,   161,   154,   119,   528,   526,   518,     0,   516,
     522,   516,   714,   715,   175,   717,     0,   722,   724,   725,
     136,   336,   661,     0,   188,   187,   711,   312,     0,     0,
       0,   312,     0,     0,   183,     0,    81,   348,     0,   696,
     156,     0,   517,     0,   172,   711,   524,   523,   721,     0,
     671,   261,   336,     0,   312,   312,   312,     0,     0,   287,
     711,     0,   118,     0,   205,   191,   155,   711,   163,   530,
     531,   336,   723,   133,     0,   711,     0,     0,     0,   312,
     711,   262,   184,   114,     0,     0,   189,   268,     0,   711,
     711,   711,     0,   263,     0,     0,   173,   284,   286,     0,
     266,   265,   264,   711,   696,   152,     0,   267,     0,   285,
       0,   153
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
   -1281, -1281,  -390, -1281, -1281, -1281, -1281,    11,    21,     3,
      41,  -581, -1281,    50,    53, -1281, -1281, -1281,    54, -1281,
   -1281,    57, -1281, -1281,    61, -1281,    68,  -811,  -800,    74,
   -1281,    82, -1281,  -362, -1281,   -76,    87,    93,    96,   108,
   -1281, -1281,   425,  -134, -1161, -1281, -1281, -1115, -1281, -1281,
     350, -1281,   427, -1281, -1281, -1281, -1209, -1280, -1281,  -129,
   -1281, -1281, -1281, -1281, -1281, -1281,   433, -1281,    40, -1281,
   -1281, -1281, -1281,    98,    43,    49, -1281, -1281, -1281, -1281,
    -628, -1281,   812,  1208, -1281,   113, -1281, -1281, -1281, -1281,
   -1281,  -947, -1281, -1011,   372, -1281,   446, -1281,   447,   115,
   -1281, -1281, -1281,  -203, -1281, -1281,    24, -1281,  1333,   362,
   -1281,  1440, -1281,    63,   465, -1281,   978,    13,  -275,    27,
    -610,  1229,  2268,   -13,   289,   -37,  1227,   -36,  -567,  -235,
     676,   710,  -512,   816,    -1,  1869,   -58,   486,   -28,   -30,
   -1281, -1281, -1281, -1281,   394,  1442, -1281,  -385,  -136, -1281,
   -1281, -1281, -1112,   236, -1281, -1166, -1281, -1281,   241, -1281,
    1875,  1010, -1281,  -801, -1281,   474,   475, -1281,  -605, -1281,
   -1281,   631,  -133,  -582, -1281, -1281, -1281,   125,   815, -1281,
   -1281, -1281,   459, -1281, -1281,   235, -1281,  -242,  -140, -1281,
   -1281,   310,  -645,   292,  -986, -1281,  -663,  -444,   129,   160,
   -1281, -1281,   207,    14,  1712,   -51, -1281,   981,  -230,   -68,
    -103, -1281,  -523,  1603, -1281,   666,   485,  -199, -1281,  -580
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
       0,     4,     5,   104,   105,   106,   996,  1069,  1070,  1071,
    1072,   436,   437,  1073,  1074,   885,   113,   114,  1075,   116,
     117,  1076,   849,   215,  1077,   120,  1078,   878,   623,  1079,
     408,  1080,   422,   240,   241,   242,  1081,  1082,  1083,  1084,
     612,  1160,   128,    40,  1055,  1203,  1278,   924,  1050,  1202,
    1039,  1187,   129,  1367,   895,  1030,  1253,  1303,  1341,    41,
     683,   130,  1308,  1041,   131,   132,   133,   134,  1085,  1226,
    1361,   930,  1284,  1325,  1086,  1087,  1023,  1170,  1171,  1338,
     441,   442,   443,   223,   138,  1088,   224,   225,   140,   634,
     418,  1089,  1090,  1091,  1092,  1283,  1093,  1094,  1095,  1096,
     142,  1097,  1098,  1387,  1099,  1222,  1100,   144,   145,   319,
     198,    42,    43,   199,   301,   302,   303,   925,   355,   185,
     427,   171,   462,   253,   173,   321,   254,   255,   601,   177,
     780,   781,   675,   676,   208,    46,   304,   210,    48,    49,
      50,   267,   478,   695,    51,    52,    53,   328,   383,   330,
     331,   468,  1191,  1192,  1343,  1193,  1194,  1261,  1262,  1369,
     332,   508,   307,   904,   905,   906,   907,  1034,   308,   493,
     722,   309,   333,   311,   485,   312,   708,   365,   473,   474,
     688,   927,   928,  1060,  1208,  1206,  1061,    54,    55,   402,
     403,   929,   678,  1184,   883,   692,   679,   686,  1388,  1047,
    1200,  1272,  1273,   191,    56,   389,   435,   334,   195,    58,
     378,   870,  1015,   314,   315,   880,   206,   390,   391,   842
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      45,    45,   150,   263,   431,   445,   174,   176,   109,   259,
     174,   176,   910,   618,   260,   209,   107,   182,   238,   881,
     227,   858,   310,   680,   899,   329,   108,   821,   632,   143,
     172,   840,   839,   153,   172,   423,   239,   239,    45,   782,
     840,   481,   853,  1000,  1177,   135,   110,   187,   136,  1138,
     452,   271,   156,   999,   137,   111,   169,  1213,   112,   115,
     169,    45,   118,   638,    44,    60,   119,   908,   505,  1255,
     170,  1356,   575,   121,    73,     7,  1145,   387,  1259,   122,
     801,  1021,     7,   338,     7,   262,   270,   123,   593,   202,
    -329,   398,   124,   874,  1304,   202,   538,   821,   125,  1310,
       7,   126,   562,   399,   400,   337,   801,   514,     7,  1251,
     419,    63,  1038,   127,  1252,  1405,   521,   154,   139,   339,
     141,   401,     7,   174,   176,   376,   270,   340,   343,   348,
    1411,   651,   875,   942,   876,     7,   155,   162,   364,   368,
     155,   507,   261,  1346,     7,  1347,   539,   172,   606,  1327,
     385,   192,  -329,  1309,    45,   392,   149,   151,    45,   155,
      35,    36,     7,   192,   228,   406,   350,    35,    36,    35,
      36,   890,   453,   169,  1362,  1395,  1335,  1357,   156,   371,
     182,   372,   362,   155,   352,    35,    36,   324,  1373,   227,
     369,   375,   434,    35,    36,  1342,   397,   802,   535,  1410,
     203,   457,   174,   176,  1213,   536,  1349,    35,    36,   557,
      37,  1270,  1260,  1386,    38,   268,    45,    45,   300,   877,
      35,    36,   838,   380,  1396,   540,   429,     7,   488,    35,
      36,     7,  1149,   182,   341,   943,    45,  1374,   944,   268,
     269,     7,   192,   362,   861,    45,    45,    35,    36,     7,
      37,  1252,  1328,   193,    38,  1329,  1385,  1045,     7,   914,
     167,   915,   329,    37,    61,   192,   161,    38,   174,   176,
     827,   604,    37,   148,   863,   362,    38,   908,   194,  1290,
     343,   348,   896,   480,   537,   364,   453,   341,   775,   152,
     344,   349,   172,   268,   377,    25,    26,    27,   782,   221,
     174,   561,   898,    62,   548,   550,   270,   496,   908,   555,
     444,   653,    35,    36,   814,    45,    35,    36,   169,   393,
     992,   381,   382,   586,   590,   362,    35,    36,   163,   232,
     472,  1239,  1394,   599,    35,    36,  1323,  1102,    45,  1103,
    1236,   387,   916,    35,    36,   387,   539,     7,  1265,   270,
     670,   671,    45,  1365,   387,    45,   630,   641,   631,    37,
     155,   592,   394,    38,   982,  1155,     7,   239,   579,   602,
     233,   310,   603,  1152,   832,   239,   690,    37,  -698,    45,
     388,    38,     7,   179,   645,   192,    37,     7,  -336,   348,
      38,   605,   828,   364,  1183,   188,   431,   167,   821,   192,
     161,   341,  -732,   339,     7,   445,  1156,   445,  -698,   616,
     146,   346,   840,  1135,  1136,   840,   200,  1140,  1408,   159,
    1104,   162,   691,   902,   197,   540,   196,   148,   147,    33,
     908,   908,    35,    36,   548,   550,   555,   162,    25,    26,
      27,   903,   344,   349,   921,   872,  1266,  1267,   320,   201,
    -336,    35,    36,   220,   505,   221,  1318,    45,   650,   506,
     148,  1319,   163,   666,   205,   922,   677,    35,    36,    45,
     677,   155,    35,    36,   912,    37,   387,   222,   316,    38,
      25,    26,    27,  1137,   353,   587,   591,    47,    47,    35,
      36,    45,   289,   697,    37,  1024,   162,    33,    38,  1148,
    -748,  -748,   354,    45,   923,     7,   163,   343,   348,   364,
      37,   913,   214,  1026,   164,    37,   586,   590,   341,    38,
      25,    26,    27,   364,   368,    47,  -748,   507,   343,   348,
     364,   329,    37,  1254,   168,   828,    38,   982,   216,     7,
     167,   783,   339,  1289,   788,     1,     2,     3,    47,   778,
     677,   349,   821,  -511,   785,  -511,   791,   820,   779,   217,
     162,   213,   193,    45,   843,   830,  1301,   300,   218,  1302,
      45,   851,  1013,    45,   673,  -291,   202,   674,   239,   409,
     410,  1185,  1183,   458,  1186,  -511,   476,   417,   807,   167,
      35,    36,   219,   822,   174,   176,   681,  1014,   248,   424,
     687,   354,   235,   590,   202,   320,   815,    45,   439,    45,
     874,   356,   202,   155,   673,   415,    45,   674,   429,   357,
    1051,   416,  1299,    45,    35,    36,   231,  1242,   320,   358,
    1243,     7,   356,    37,   161,   109,   234,    38,    45,   783,
     788,   305,   243,   107,    45,    47,    45,   571,    45,  1007,
     358,   876,   886,   108,   917,   922,   143,   341,  1196,   862,
    1008,  1052,  1053,   822,  1054,   572,   316,   867,   453,   344,
     349,   868,   135,   110,   148,   136,   454,   574,   587,   591,
     617,   137,   111,     7,   162,   112,   115,   855,   244,   118,
     344,   349,   677,   119,   923,   572,   163,  1045,   354,   848,
     121,   202,   246,    47,    47,     7,   122,   835,   873,   202,
     444,   247,   444,   941,   123,   576,    35,    36,   580,   124,
     159,   458,   776,    47,   373,   125,   639,  1363,   126,    25,
      26,    27,    47,    47,   257,   258,   590,   316,   162,   354,
     127,   370,   609,     7,   354,   139,   374,   141,   836,   820,
      25,    26,    27,   364,   184,   162,  1397,   599,  1398,    37,
     379,   590,   316,    38,   918,   591,   919,  1399,    35,    36,
     414,    25,    26,    27,   952,   420,  1037,   458,   956,   387,
     162,    28,    29,   341,   186,   329,  1275,   959,  1276,   976,
      35,    36,   425,   967,   161,   354,   971,   432,   974,    31,
    1158,   978,    47,   458,  1005,   387,   541,   677,  1312,   677,
    1313,    37,    25,    26,    27,   164,   542,   543,   571,   969,
     660,   354,   932,   165,   433,    47,   426,   984,    35,    36,
     464,   167,   684,    37,   316,   168,   572,    38,   476,    47,
     490,   109,    47,   571,  1126,   447,   789,   491,   448,   107,
     643,   644,   162,   167,   720,   677,   163,   492,  1040,   108,
     503,   572,   143,    45,   109,   504,    47,   551,   966,   717,
     718,    37,   107,   167,   552,    38,   558,   976,   135,   110,
    1159,   136,   108,   310,   564,   143,   677,   137,   111,  1027,
     594,   112,   115,   326,   327,   118,    45,   607,   591,   119,
     610,   135,   110,   611,   136,   613,   121,   329,   670,   671,
     137,   111,   122,   182,   112,   115,   484,   489,   118,   677,
     123,   614,   119,   591,   615,   124,   795,   621,   820,   121,
     830,   125,  1146,   803,   126,   122,   806,  1256,    69,   620,
    1257,   622,   789,   123,    47,   362,   127,   851,   124,   624,
     239,   139,   625,   141,   125,   626,    47,   126,   628,   265,
     263,   627,   629,  1122,  1124,   635,   259,   636,   637,   127,
     833,   260,   834,   642,   139,  1129,   141,   646,    47,   845,
     677,   647,    57,    57,   649,  1002,  1197,    25,    26,    27,
     305,    80,    81,    82,   677,   648,    84,   513,    86,    87,
     677,   866,     7,  1188,   514,   202,   653,   654,   445,   664,
     677,   659,   415,   521,  1406,    45,  1025,   689,    45,   716,
      57,   682,   158,   668,   178,   719,   183,   109,   178,   721,
    1205,   669,   670,   671,   263,   107,   190,   532,   533,   534,
     259,    45,  1223,    57,  1190,   108,  1040,  1174,   143,  1046,
      47,  1057,  1058,  1059,   212,   723,   769,    47,   514,   770,
      47,   771,  1271,  1167,   135,   110,  1168,   136,   772,   226,
     230,   786,  1169,   137,   111,   212,   212,   112,   115,   300,
     963,   118,   820,   794,   808,   119,   810,    35,    36,   824,
     844,   977,   121,   846,    47,   854,    47,   847,   122,   261,
     857,   256,   431,    47,   326,   327,   123,   860,   864,   865,
      47,   124,   871,   882,   891,   897,  1223,   125,   822,   900,
     126,   901,   920,     7,   264,    47,     7,   913,   926,     7,
    1142,    47,   127,    47,   472,    47,   313,   139,   949,   141,
     323,   178,   950,   954,   212,   958,   345,   345,     7,   351,
    1234,   960,  1258,  1286,   779,   964,   366,   345,   965,   968,
     339,   986,  1285,   395,  1003,   979,   339,   998,   981,    25,
      26,    27,  1246,   261,   584,   963,   994,  1393,   162,   977,
     995,  1011,   997,  1012,   162,  1016,  1400,  1401,  1402,   212,
     256,  1017,  1018,  1190,  1019,   458,   777,  1020,    57,    57,
    1407,   411,   412,   413,    25,    26,    27,  1022,    35,    36,
    1028,    35,    36,   354,    35,    36,  1031,  1029,    57,  1035,
     178,  1036,  1056,  1101,  1106,  1111,  1010,    57,    57,  1112,
     451,   345,   345,    35,    36,   463,   345,   677,   466,  1337,
     256,   158,   212,   256,   475,  1113,  1115,  1120,  1119,    45,
      45,    37,  1205,  1121,    37,    38,  1128,    37,   164,  1032,
    1296,    38,  1130,   329,  1190,  1141,   828,  1132,  1190,  1143,
     175,   167,   494,  1147,   175,   341,    37,  1176,   168,   677,
      38,   341,  1178,   151,   458,   784,   178,    45,   655,  1182,
      73,   656,  1198,    25,    26,    27,   167,   547,   549,   549,
     174,   176,   354,   556,  1201,  1199,  1210,  1209,  1211,  1214,
    1190,  1212,  1190,   444,  1190,  1217,  1132,  1232,   563,  1233,
     568,   345,   570,  1235,   429,   677,    45,   345,  1240,  1241,
      45,  1281,     7,  1245,    57,     7,  1404,    57,  1268,  1244,
     345,   345,   345,  1250,   677,  1264,  1269,   316,  -290,   252,
      47,   345,  1292,    45,    45,    45,    25,    26,    27,   677,
    1294,    57,  -289,  1287,  -288,   162,   677,  1293,  1295,   453,
    1297,  1314,   395,  1298,   677,  1307,   451,   459,    45,   677,
    1311,  1157,  1315,    47,   619,   513,   322,   175,   677,   677,
     677,  1316,   514,  1317,  1331,   212,  1334,   212,  1336,  1339,
     633,   521,   677,  1340,  1195,  1351,   212,   345,  1354,  1321,
    1355,   366,  1360,  1366,   212,  1364,  1368,    35,    36,  1375,
      35,    36,  1372,   530,   531,   532,   533,   534,   549,   549,
     549,  1379,  1383,  1380,   658,   345,   345,  1389,   396,    57,
     345,   345,   345,  1390,  1391,   345,  1403,  1350,  1164,  1409,
    1165,   685,  1252,  1123,  1227,  1352,  1166,   256,   167,  1382,
      37,   884,  1216,    37,    38,   465,   430,   164,   428,  1172,
    1173,     7,   460,    57,  1371,   461,   449,   266,   652,   157,
     362,  1154,   725,   362,   341,   313,   983,   168,   467,  1046,
     953,   471,   955,   911,  1224,   189,  1384,  1306,    25,    26,
      27,  1305,   305,   571,   970,    47,   724,   931,   159,  1180,
    -336,  1181,    25,    26,    27,  1204,   184,  1322,  1282,  1291,
    1381,   572,   161,  1348,     7,     0,   162,   774,    47,  1009,
       7,     0,   175,   202,     0,   549,     0,     0,   792,     0,
       0,   793,     0,   546,     0,    57,   345,   345,   800,     0,
     957,     0,    57,     0,     0,    57,    35,    36,    25,    26,
      27,   159,     0,     0,   560,   345,   567,   395,     0,   345,
       0,     0,  -336,     0,     0,   345,   345,  1118,   345,   162,
       0,     0,     0,   345,   163,    25,    26,    27,     0,    57,
       0,    57,  1125,     0,     0,     0,     0,   600,    57,    37,
      25,    26,    27,   164,     0,    57,   256,     0,     0,    35,
      36,   165,   178,  1300,   166,    35,    36,   212,     0,   167,
      57,   345,   449,   168,     0,     0,    57,     0,    57,     0,
      57,  1127,     0,   549,   792,   256,   345,   345,   345,    25,
      26,    27,   345,   345,     0,   345,   345,   345,     7,   874,
    1333,   202,    37,   909,     0,     0,   164,     0,    37,     0,
       0,     0,   164,   212,   165,     0,     7,   426,     0,     0,
     250,     0,   167,   251,   204,     0,   168,     0,   167,     0,
     657,     0,   168,     0,     7,   395,     0,     0,   875,  1353,
     876,   600,     0,  1358,     0,     0,   236,   449,  1231,     0,
       0,   245,     0,   453,   316,   693,    25,    26,    27,     0,
     715,   455,     0,    25,    26,    27,  1376,  1377,  1378,     0,
       0,   339,   162,     0,     0,     0,    25,    26,    27,   595,
      25,    26,    27,    35,    36,     0,    47,    47,     0,   162,
       0,  1392,     0,     0,   571,   973,     0,     0,     0,     0,
       0,    35,    36,    25,    26,    27,   668,     0,     0,     0,
       0,     0,   572,     0,   669,   670,   671,     0,   672,    35,
      36,   961,   792,     0,    47,   877,    37,     0,     0,   345,
     164,     0,     0,   792,   790,   211,   787,     0,   250,     0,
       0,   251,     0,     0,    37,     0,   167,   345,    38,   345,
     168,   229,     0,   345,   386,   345,   345,     0,   386,   386,
     828,     0,    37,    47,     0,   167,    38,    47,   341,   386,
     673,   600,     0,   674,   596,     0,     0,   597,     0,   831,
       0,     0,   167,     0,     0,   256,   341,   386,     0,     0,
      47,    47,    47,   212,     0,    57,   386,   438,     0,     0,
       0,   446,   386,     7,   856,   386,     0,     0,   430,     0,
     428,     0,     0,   909,     0,    47,     0,   792,   477,     0,
     345,   792,     0,   345,     0,     0,     0,     0,    57,     0,
     790,     0,   787,   887,     0,     0,     0,     0,     0,     0,
     339,   600,     0,   831,   909,     0,     0,   212,   816,    25,
      26,    27,     0,     0,     0,     0,     0,     0,   162,     0,
      25,    26,    27,   384,   181,   667,     0,   384,   384,     0,
       0,     0,   212,     0,     0,     0,   404,   405,   384,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    35,    36,
     668,     7,     0,   421,     0,   345,   384,     7,   669,   670,
     671,     0,   672,     0,     7,   384,     0,     0,     0,   792,
       0,   450,     0,     0,   384,     0,     0,   345,   345,     0,
       0,     0,   469,    25,    26,    27,     0,     0,   453,     0,
     479,    37,     0,     0,   159,    38,   256,     0,     0,   212,
       0,   339,   160,   817,     0,     0,   818,   313,   161,   359,
      57,   167,   162,   668,   673,   341,     7,   674,   792,   162,
       0,   669,   670,   671,     0,     0,   909,   909,   790,     0,
     962,   600,   181,    57,     0,   212,    35,    36,     0,   790,
     306,   975,    35,    36,     0,     0,     0,   336,     0,    35,
      36,  1207,     0,   339,     0,     0,     0,     0,     0,   831,
       0,   816,    25,    26,    27,     0,   181,     0,     0,     0,
     163,   162,     0,     0,     0,     0,     0,   673,     0,    37,
     674,     0,     0,    38,     0,    37,     0,   181,     0,   164,
       0,  1225,    37,  1001,   889,   212,    38,   165,     0,   362,
     166,    35,    36,   341,   360,   167,     0,   361,     0,   168,
     345,     0,   362,   345,     0,     0,   341,     0,     0,     0,
       7,     0,     0,   790,     0,   962,     0,   790,     0,   975,
       0,     0,   256,     0,     0,     0,     0,     0,     0,     0,
     181,     0,     0,     0,    37,     0,     0,     0,    38,     0,
    1247,  1248,     7,  1249,     0,     0,   817,   159,     0,   892,
       0,     0,     0,     0,   167,   264,     0,     0,   341,     0,
     483,   161,     0,     0,     0,   162,     0,   495,     0,   497,
     498,   499,   500,   501,   502,     0,     0,     0,     0,   159,
    1274,     0,     0,     0,   256,     0,     0,   184,     0,     0,
       0,   600,   600,   161,   831,    35,    36,   162,     7,     0,
       0,   212,     0,     0,   256,   790,     0,  1131,     0,     0,
       0,     0,     0,     0,   837,     7,   841,     0,   386,   181,
       0,     0,     0,   163,   850,   852,     0,    35,    36,   578,
       0,    57,    57,   582,  1144,   453,     0,     0,    37,     0,
     181,   181,   164,   661,   181,     0,     0,   386,     0,   879,
     165,     0,   249,   166,   790,   163,  1131,   888,   167,     0,
       0,     0,   168,  1207,     0,   256,     0,  1189,     0,   685,
      37,     0,     0,     0,   164,     0,     0,     0,   212,     0,
       0,     0,   165,    35,    36,   166,     7,     0,     0,   256,
     167,     0,     0,     0,   168,     0,     0,  1274,     0,     0,
      35,    36,     0,     0,     0,     0,     0,     0,    57,     0,
       0,     0,    57,     0,     0,     0,     0,     0,   178,     0,
       0,     0,     0,   453,     0,     0,    37,   384,     0,     0,
      38,   662,     0,     0,   384,    57,    57,    57,     0,     0,
       0,     7,   256,    37,     0,     0,   600,   164,     0,   831,
     341,   831,     0,   696,   869,   250,   384,     0,   251,     0,
      57,     0,     0,   167,     0,     0,     0,   168,     0,     0,
    1238,    35,    36,     0,     7,   212,     0,     0,   395,   306,
       0,  1237,     0,     0,   727,   729,   730,   731,   732,     0,
     733,   735,   737,   739,   741,   742,   743,   744,   746,   748,
     750,   752,   754,   756,   758,   760,   762,   764,   766,   768,
       0,   453,     0,     7,    37,     0,     0,     0,    38,   595,
      25,    26,    27,     0,     0,     0,    35,    36,     0,     0,
       0,   948,  1280,   342,   347,     0,     0,     0,   341,     0,
       0,     0,     0,   363,   367,     0,     0,   805,     0,     0,
     159,     0,   471,     0,     0,     0,     0,   879,   148,    35,
      36,   181,     0,     0,     7,     0,   879,     0,   162,    37,
       0,   181,   181,   164,     0,     0,     0,     7,     0,     0,
     202,   250,     0,     7,   251,     0,     0,     0,     0,   167,
       0,     0,     0,   168,     0,     0,     0,     0,    35,    36,
       0,   395,    37,     0,  1324,     0,    38,     0,     0,     0,
       0,     0,  1330,  1326,   596,   449,     0,   665,   342,   456,
     453,     0,   167,   367,     0,     0,   341,     0,   816,    25,
      26,    27,     0,     0,     0,   181,     0,  1345,     0,     0,
       0,    37,     0,     0,     0,   164,   181,     0,     0,    35,
      36,     0,     0,   553,     0,     0,   554,     0,     0,     0,
       0,   362,    35,    36,   430,   168,   428,     0,    35,    36,
       0,     0,     0,     0,  1006,     0,     0,     0,     0,   326,
     327,     0,     0,   934,   935,   936,   938,   748,   754,   764,
    1326,   946,    37,   947,     0,     0,   164,   841,     0,     0,
    1139,   386,     0,   513,   250,    37,     0,   251,   569,    38,
     514,    37,   167,     0,   573,    38,   168,   447,     0,   521,
     448,     0,     0,   817,     0,   167,   892,   583,   585,   589,
       0,   167,     0,     0,     0,   341,     0,     0,   598,   528,
     529,   530,   531,   532,   533,   534,     0,   181,     0,     0,
       0,   694,     0,     7,   181,     0,   202,   272,     0,     0,
     181,   273,   274,   275,   276,   277,   278,   279,   280,   281,
     282,   283,   284,     0,     8,     9,    10,    11,    12,    13,
      14,    15,    16,    17,    18,    19,    20,    21,    22,    23,
     285,   181,     0,     0,   456,     0,     0,     0,     0,    25,
      26,    27,    28,    29,     0,   286,   287,     0,     0,     0,
     384,     0,     0,     0,     0,     0,     0,     0,     0,    30,
      31,    32,   569,   573,  1150,  1151,  1153,   583,   585,   663,
       0,     0,   598,     0,     0,    33,     0,   288,    35,    36,
       0,   289,     0,     0,     0,   879,     7,     0,     0,     0,
       0,     0,     0,     7,     0,   181,     0,     0,     0,     0,
       0,     0,   290,     0,   477,   291,     0,     0,   292,     0,
     293,     0,     0,  1033,     0,     0,     0,     0,     0,     0,
       0,    37,     0,   453,     0,    38,     0,     0,     0,     0,
     339,   825,     0,     0,     0,     0,   294,  1049,   588,   295,
     296,   297,     0,     0,     0,   298,   299,     0,   162,     7,
     181,     0,     0,     0,  1108,  1109,     7,  1110,     0,     0,
       0,   181,     0,     0,     0,     0,  1116,     0,   181,  1117,
       0,    35,    36,   796,   797,   799,   181,     0,    35,    36,
     181,     0,     7,   181,     0,     0,   339,   181,     0,     0,
       0,     0,   812,   339,   359,     0,   813,     0,     0,     0,
       0,   148,   819,   823,   162,   826,     0,     0,     0,     0,
     829,   162,   509,   510,    37,   512,   513,     0,    38,   395,
       0,    37,  1344,   514,     0,    38,   516,   517,   518,   519,
     520,   306,   521,     0,    35,    36,   181,     0,   341,     0,
       0,    35,    36,     0,  1263,   341,     0,     0,   663,   525,
     526,   527,   528,   529,   530,   531,   532,   533,   534,     0,
       0,     0,     0,   796,   797,   799,     0,    35,    36,   812,
     813,     0,   819,   826,   829,     0,     0,    37,     0,   513,
       0,    38,     0,     0,    37,     0,   514,     0,    38,   360,
       0,     0,   640,   520,     0,   521,   553,   362,     0,   798,
       0,   341,     0,     0,   362,     0,     0,     0,   341,     0,
      37,     0,  1263,     0,   164,   528,   529,   530,   531,   532,
     533,   534,   250,     0,     0,   251,  1228,  1229,     0,     0,
     167,   181,     0,   181,   168,   893,     0,     7,   181,     0,
     202,   272,     0,     0,     0,   273,   274,   275,   276,   277,
     278,   279,   280,   281,   282,   283,   284,     0,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,   285,     0,     0,     0,     0,     0,
       0,     0,     0,    25,    26,    27,    28,    29,     0,   286,
     287,     0,   894,     0,     0,     0,     0,     0,     0,     0,
     202,     0,     0,    30,    31,    32,   972,   275,   276,   277,
     278,   279,   280,   281,   282,   283,   284,  1279,     0,    33,
       0,   288,    35,    36,   985,   289,   988,     0,     0,     0,
     989,     0,   990,   991,     0,     0,     0,     0,     0,   326,
     327,     0,     0,     0,     0,     0,   290,     0,     0,   291,
       0,     0,   292,     0,   293,   698,   699,   700,   701,   702,
     703,   704,   705,   706,   707,    37,     0,     0,     0,    38,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     294,     0,     0,   295,   296,   297,     0,     0,     0,   298,
     299,     0,     0,  1048,     0,     7,     0,   972,   202,   272,
     988,     7,  1332,   273,   274,   275,   276,   277,   278,   279,
     280,   281,   282,   283,   284,     0,     8,     9,    10,    11,
      12,    13,    14,    15,    16,    17,    18,    19,    20,    21,
      22,    23,   285,     0,     0,     0,     0,   325,   339,     0,
       0,    25,    26,    27,    28,    29,   148,   286,   287,     0,
       0,     0,     0,     0,     0,     0,   162,     0,  1370,     0,
       0,    30,    31,    32,     0,     0,     0,     0,     0,     0,
       0,     0,   598,     0,     0,     0,     0,    33,     0,   288,
      35,    36,     0,   289,     0,     0,    35,    36,     0,     0,
       0,     0,     0,     0,  1133,  1134,     0,   326,   327,     0,
       0,     0,     0,     0,   290,     0,     0,   291,     0,     0,
     292,     0,   293,     0,     0,     0,     0,     0,     0,     0,
       0,     7,     0,    37,     0,     0,     0,    38,     0,    37,
       0,     0,     0,    38,     0,     0,     0,     0,   294,     0,
       0,   295,   296,   297,     0,     0,     0,   298,   299,  1277,
       0,     7,     0,   341,   202,   272,     0,     0,   395,   273,
     274,   275,   276,   277,   278,   279,   280,   281,   282,   283,
     284,     0,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    23,   285,     0,
       0,     0,     0,     0,     0,     0,     0,    25,    26,    27,
      28,    29,     0,   286,   287,     0,    35,    36,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    30,    31,    32,
       0,     0,     0,     0,     0,     0,     0,   819,     0,     0,
     829,     0,     0,    33,     0,   288,    35,    36,     0,   289,
       0,     0,     0,     0,     0,     7,     0,     0,     0,    37,
       0,     0,     0,   164,     0,     0,     0,     0,     7,     0,
     290,   250,     0,   291,   251,     0,   292,     0,   293,   167,
       0,     0,     0,   168,     0,     0,     0,     0,     0,    37,
       0,     0,   453,    38,  1062,     0,  -293,    65,     0,     0,
     987,    66,    67,    68,   294,   470,     0,   295,   296,   297,
       0,     0,     0,   298,   299,     0,    69,  -293,  -293,  -293,
    -293,  -293,  -293,  -293,  -293,  -293,  -293,  -293,  -293,  -293,
    -293,  -293,  -293,     0,     0,     0,  1063,    71,     0,  -233,
      35,    36,  -293,  -293,  -293,  -293,  -293,     0,     0,     0,
       0,     0,     0,    35,    36,    73,    74,    75,  1064,    77,
      78,    79,  -293,  -293,  -293,  1065,  1066,  1067,     0,    80,
      81,    82,     0,    83,    84,    85,    86,    87,  -293,  -293,
       0,  -293,  -293,    37,     0,    88,     0,    38,     0,    92,
      93,    94,    95,    96,    97,    98,    37,     0,     0,     0,
     164,     0,     0,     0,     0,     0,     0,   341,   250,     0,
      99,   251,     0,     0,     0,     0,   167,     0,     0,     0,
     168,     0,   100,     0,  -293,     0,     0,   101,  -293,  -293,
       0,     0,     0,  1068,   709,   710,     0,     0,     0,     0,
       0,     7,     0,     0,   202,   272,     0,     0,  -293,   273,
     274,   275,   276,   277,   278,   279,   280,   281,   282,   283,
     284,     0,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    23,   285,     0,
       0,     0,     0,     0,     0,     0,    24,    25,    26,    27,
      28,    29,     0,   286,   287,     0,     0,   711,     0,     0,
     509,   510,   511,   512,   513,     0,     0,    30,    31,    32,
       0,   514,   515,     0,   516,   517,   518,   519,   520,     0,
     521,   522,     0,    33,    34,   288,    35,    36,     0,   289,
       0,     0,     0,     0,     0,   523,   712,   525,   526,   713,
     528,   529,   530,   531,   714,   533,   534,     0,     0,     0,
     290,     0,     0,   291,     0,     0,   292,     0,   293,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    37,
       0,     0,     0,    38,     0,     0,     0,     0,    39,     0,
       0,     0,     0,     0,   294,     0,     0,   295,   296,   297,
       0,     0,     7,   298,   299,   202,   272,     0,     0,     0,
     273,   274,   275,   276,   277,   278,   279,   280,   281,   282,
     283,   284,     0,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,   285,
       0,    69,     0,     0,   325,     0,     0,     0,    25,    26,
      27,    28,    29,     0,   286,   287,     0,     0,     0,     0,
       0,     0,  1161,     0,     0,     0,     0,     0,    30,    31,
      32,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    33,     0,   288,    35,    36,     0,
     289,     0,     0,     0,    80,    81,    82,     0,     0,    84,
       0,    86,    87,     0,   326,   327,     0,     0,  1162,     0,
       7,   290,     0,   202,   291,     0,     0,   292,     0,   293,
     275,   276,   277,   278,   279,   280,   281,   282,   283,   284,
      37,     0,     0,     0,    38,    99,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   294,     0,     0,   295,   296,
     297,     0,  1163,     7,   298,   299,   202,   272,     0,     0,
       0,   273,   274,   275,   276,   277,   278,   279,   280,   281,
     282,   283,   284,     0,     8,     9,    10,    11,    12,    13,
      14,    15,    16,    17,    18,    19,    20,    21,    22,    23,
     285,     0,     0,     0,     0,    35,    36,     0,     0,    25,
      26,    27,    28,    29,     0,   286,   287,     0,     0,     0,
       0,     0,   326,   327,     0,     0,     0,     0,     0,    30,
      31,    32,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    33,     0,   288,    35,    36,
       0,   289,     0,     0,     0,     0,   509,   510,     0,     0,
     513,     0,     0,     0,     0,   326,   327,   514,     0,     0,
     516,   517,   290,     0,   520,   291,   521,     0,   292,     0,
     293,     0,     0,     0,     7,     0,     0,     0,     0,     0,
       0,    37,     0,     0,     0,    38,   528,   529,   530,   531,
     532,   533,   534,     0,     0,     0,   294,     0,     0,   295,
     296,   297,     0,     0,     7,   298,   299,   202,   272,     0,
       0,  1288,   273,   274,   275,   276,   277,   278,   279,   280,
     281,   282,   283,   284,     0,     8,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      23,   285,   939,     0,     0,     0,     0,     0,     0,   747,
      25,    26,    27,    28,    29,     0,   286,   287,     0,    35,
      36,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      30,    31,    32,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    33,     0,   288,    35,
      36,     0,   289,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    37,     0,     0,     0,   164,     0,     0,     0,
       0,     0,     0,   290,   250,     0,   291,   251,     0,   292,
       0,   293,   167,     0,     0,     0,   168,     0,     0,     0,
       0,     0,    37,     0,     0,     0,    38,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   294,   933,     0,
     295,   296,   297,     0,     0,     7,   298,   299,   202,   272,
       0,     0,     0,   273,   274,   275,   276,   277,   278,   279,
     280,   281,   282,   283,   284,     0,     8,     9,    10,    11,
      12,    13,    14,    15,    16,    17,    18,    19,    20,    21,
      22,    23,   285,   940,     0,     0,     0,     0,     0,     0,
     753,    25,    26,    27,    28,    29,     0,   286,   287,     0,
       0,     0,     0,     0,   509,   510,   511,   512,   513,     0,
       0,    30,    31,    32,     0,   514,   515,     0,   516,   517,
     518,   519,   520,     0,   521,   522,     0,    33,     0,   288,
      35,    36,     0,   289,     0,     0,     0,     0,     0,   523,
     524,   525,   526,   527,   528,   529,   530,   531,   532,   533,
     534,     0,     0,     0,   290,     0,     0,   291,     0,     0,
     292,     0,   293,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    37,     0,     0,     0,    38,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   294,  1105,
       0,   295,   296,   297,     0,     0,     7,   298,   299,   202,
     272,     0,     0,     0,   273,   274,   275,   276,   277,   278,
     279,   280,   281,   282,   283,   284,     0,     8,     9,    10,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    23,   285,     0,     0,     0,     0,     0,     0,
       0,     0,    25,    26,    27,    28,    29,     0,   286,   287,
       0,     0,   335,     0,     0,   509,   510,   511,   512,   513,
       0,     0,    30,    31,    32,     0,   514,   515,     0,   516,
     517,   518,   519,   520,     0,   521,   522,     0,    33,     0,
     288,    35,    36,     0,   289,     0,     0,     0,     0,     0,
     523,   524,   525,   526,   527,   528,   529,   530,   531,   532,
     533,   534,     0,     0,     0,   290,     0,     0,   291,     0,
       0,   292,     0,   293,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    37,     0,     0,     0,    38,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   294,
    1107,     0,   295,   296,   297,     0,     0,     7,   298,   299,
     202,   272,     0,     0,     0,   273,   274,   275,   276,   277,
     278,   279,   280,   281,   282,   283,   284,     0,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,   285,     0,     0,     0,     0,     0,
       0,     0,   482,    25,    26,    27,    28,    29,     0,   286,
     287,     0,     0,     0,     0,     0,   509,   510,   511,   512,
     513,     0,     0,    30,    31,    32,     0,   514,   515,     0,
     516,   517,   518,   519,   520,     0,   521,   522,     0,    33,
       0,   288,    35,    36,     0,   289,     0,     0,     0,     0,
       0,   523,   524,   525,   526,   527,   528,   529,   530,   531,
     532,   533,   534,     0,     0,     0,   290,     0,     0,   291,
       0,     0,   292,     0,   293,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    37,     0,     0,     0,    38,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     294,  1114,     0,   295,   296,   297,     0,     0,     7,   298,
     299,   202,   272,     0,     0,     0,   273,   274,   275,   276,
     277,   278,   279,   280,   281,   282,   283,   284,     0,     8,
       9,    10,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,   285,     0,     0,     0,     0,
       0,     0,     0,     0,    25,    26,    27,    28,    29,     0,
     286,   287,     0,     0,   577,     0,     0,   509,   510,   511,
     512,   513,     0,     0,    30,    31,    32,     0,   514,   515,
       0,   516,   517,   518,   519,   520,     0,   521,   522,     0,
      33,     0,   288,    35,    36,     0,   289,     0,     0,     0,
       0,     0,   523,   524,   525,   526,   527,   528,   529,   530,
     531,   532,   533,   534,     0,     0,     0,   290,     0,     0,
     291,     0,     0,   292,     0,   293,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    37,     0,     0,     0,
      38,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   294,  1179,     0,   295,   296,   297,     0,     0,     7,
     298,   299,   202,   272,     0,     0,     0,   273,   274,   275,
     276,   277,   278,   279,   280,   281,   282,   283,   284,     0,
       8,     9,    10,    11,    12,    13,    14,    15,    16,    17,
      18,    19,    20,    21,    22,    23,   285,     0,     0,     0,
       0,     0,     0,     0,     0,    25,    26,    27,    28,    29,
       0,   286,   287,     0,     0,   581,     0,     0,   509,   510,
     511,   512,   513,     0,     0,    30,    31,    32,     0,   514,
     515,     0,   516,   517,   518,   519,   520,     0,   521,   522,
       0,    33,     0,   288,    35,    36,     0,   289,     0,     0,
       0,     0,     0,   523,   524,   525,   526,   527,   528,   529,
     530,   531,   532,   533,   534,     0,     0,     0,   290,     0,
       0,   291,     0,     0,   292,     0,   293,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    37,     0,     0,
       0,    38,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   294,  1230,     0,   295,   296,   297,     0,     0,
       7,   298,   299,   202,   272,     0,     0,     0,   273,   274,
     275,   276,   277,   278,   279,   280,   281,   282,   283,   284,
       0,     8,     9,    10,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,    23,   285,     0,     0,
       0,     0,     0,     0,     0,   726,    25,    26,    27,    28,
      29,     0,   286,   287,     0,     0,     0,     0,     0,   509,
     510,   511,   512,   513,     0,     0,    30,    31,    32,     0,
     514,   515,     0,   516,   517,   518,   519,   520,     0,   521,
     522,     0,    33,     0,   288,    35,    36,     0,   289,     0,
       0,     0,     0,     0,   523,   524,   525,   526,   527,   528,
     529,   530,   531,   532,   533,   534,     0,     0,     0,   290,
       0,     0,   291,     0,     0,   292,     0,   293,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    37,     0,
       0,     0,    38,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   294,  1320,     0,   295,   296,   297,     0,
       0,     7,   298,   299,   202,   272,     0,     0,     0,   273,
     274,   275,   276,   277,   278,   279,   280,   281,   282,   283,
     284,     0,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    23,   285,     0,
       0,     0,     0,     0,     0,     0,   728,    25,    26,    27,
      28,    29,     0,   286,   287,     0,     0,     0,     0,     0,
     509,   510,   511,   512,   513,     0,     0,    30,    31,    32,
       0,   514,   515,     0,   516,   517,   518,   519,   520,     0,
     521,   522,     0,    33,     0,   288,    35,    36,     0,   289,
       0,     0,     0,     0,     0,   523,   524,   525,   526,   527,
     528,   529,   530,   531,   532,   533,   534,     0,     0,     0,
     290,     0,     0,   291,     0,     0,   292,     0,   293,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    37,
       0,     0,     0,    38,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   294,     0,  1359,   295,   296,   297,
       0,     0,     7,   298,   299,   202,   272,     0,     0,     0,
     273,   274,   275,   276,   277,   278,   279,   280,   281,   282,
     283,   284,     0,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,   285,
       0,     0,     0,     0,     0,     0,     0,   734,    25,    26,
      27,    28,    29,     0,   286,   287,     0,     0,     0,     0,
     509,   510,   511,   512,   513,     0,     0,     0,    30,    31,
      32,   514,   515,     0,   516,   517,   518,   519,   520,     0,
     521,   522,     0,     0,    33,     0,   288,    35,    36,     0,
     289,     0,     0,     0,     0,   523,   524,   525,   526,   527,
     528,   529,   530,   531,   532,   533,   534,     0,     0,     0,
       0,   290,     0,     0,   291,     0,     0,   292,     0,   293,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      37,     0,     0,     0,    38,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   294,     0,     0,   295,   296,
     297,     0,     0,     7,   298,   299,   202,   272,     0,     0,
       0,   273,   274,   275,   276,   277,   278,   279,   280,   281,
     282,   283,   284,     0,     8,     9,    10,    11,    12,    13,
      14,    15,    16,    17,    18,    19,    20,    21,    22,    23,
     285,     0,     0,     0,     0,     0,     0,     0,   736,    25,
      26,    27,    28,    29,     0,   286,   287,     0,     0,     0,
       0,   509,   510,   511,   512,   513,     0,     0,     0,    30,
      31,    32,   514,   515,     0,   516,   517,   518,   519,   520,
       0,   521,   522,     0,     0,    33,     0,   288,    35,    36,
       0,   289,     0,     0,     0,     0,   523,   524,   525,   526,
     527,   528,   529,   530,   531,   532,   533,   534,     0,     0,
       0,     0,   290,     0,     0,   291,     0,     0,   292,     0,
     293,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    37,     0,     0,     0,    38,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   294,     0,     0,   295,
     296,   297,     0,     0,     7,   298,   299,   202,   272,     0,
       0,     0,   273,   274,   275,   276,   277,   278,   279,   280,
     281,   282,   283,   284,     0,     8,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      23,   285,     0,     0,     0,     0,     0,     0,     0,   738,
      25,    26,    27,    28,    29,     0,   286,   287,     0,     0,
       0,     0,   509,   510,   511,   512,   513,     0,     0,     0,
      30,    31,    32,   514,     0,     0,   516,   517,   518,   519,
     520,     0,   521,     0,     0,     0,    33,     0,   288,    35,
      36,     0,   289,     0,     0,     0,     0,   523,   524,   525,
     526,   527,   528,   529,   530,   531,   532,   533,   534,     0,
       0,     0,     0,   290,     0,     0,   291,     0,     0,   292,
       0,   293,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    37,     0,     0,     0,    38,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   294,     0,     0,
     295,   296,   297,     0,     0,     7,   298,   299,   202,   272,
       0,     0,     0,   273,   274,   275,   276,   277,   278,   279,
     280,   281,   282,   283,   284,     0,     8,     9,    10,    11,
      12,    13,    14,    15,    16,    17,    18,    19,    20,    21,
      22,    23,   285,     0,     0,     0,     0,     0,     0,     0,
     740,    25,    26,    27,    28,    29,     0,   286,   287,     0,
       0,     0,     0,   509,   510,   511,   512,   513,     0,     0,
       0,    30,    31,    32,   514,     0,     0,   516,   517,   518,
     519,   520,     0,   521,     0,     0,     0,    33,     0,   288,
      35,    36,     0,   289,     0,     0,     0,     0,     0,   524,
     525,   526,   527,   528,   529,   530,   531,   532,   533,   534,
       0,     0,     0,     0,   290,     0,     0,   291,     0,     0,
     292,     0,   293,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    37,     0,     0,     0,    38,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   294,     0,
       0,   295,   296,   297,     0,     0,     7,   298,   299,   202,
     272,     0,     0,     0,   273,   274,   275,   276,   277,   278,
     279,   280,   281,   282,   283,   284,     0,     8,     9,    10,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    23,   285,     0,     0,     0,     0,     0,     0,
       0,   745,    25,    26,    27,    28,    29,     0,   286,   287,
       0,     0,     0,     0,   509,   510,     0,   512,   513,     0,
       0,     0,    30,    31,    32,   514,     0,     0,   516,   517,
     518,   519,   520,     0,   521,     0,     0,     0,    33,     0,
     288,    35,    36,     0,   289,     0,     0,     0,     0,     0,
       0,     0,   526,   527,   528,   529,   530,   531,   532,   533,
     534,     0,     0,     0,     0,   290,     0,     0,   291,     0,
       0,   292,     0,   293,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    37,     0,     0,     0,    38,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   294,
       0,     0,   295,   296,   297,     0,     0,     7,   298,   299,
     202,   272,     0,     0,     0,   273,   274,   275,   276,   277,
     278,   279,   280,   281,   282,   283,   284,     0,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,   285,     0,     0,     0,     0,     0,
       0,     0,   747,    25,    26,    27,    28,    29,     0,   286,
     287,     0,     0,     0,     0,   509,   510,     0,   512,   513,
       0,     0,     0,    30,    31,    32,   514,     0,     0,   516,
     517,   518,   519,   520,     0,   521,     0,     0,     0,    33,
       0,   288,    35,    36,     0,   289,     0,     0,     0,     0,
       0,     0,     0,     0,   527,   528,   529,   530,   531,   532,
     533,   534,     0,     0,     0,     0,   290,     0,     0,   291,
       0,     0,   292,     0,   293,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    37,     0,     0,     0,    38,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     294,     0,     0,   295,   296,   297,     0,     0,     7,   298,
     299,   202,   272,     0,     0,     0,   273,   274,   275,   276,
     277,   278,   279,   280,   281,   282,   283,   284,     0,     8,
       9,    10,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,   285,     0,     0,     0,     0,
       0,     0,     0,   749,    25,    26,    27,    28,    29,     0,
     286,   287,     0,     0,     0,     0,   509,   510,     0,     0,
     513,     0,     0,     0,    30,    31,    32,   514,     0,     0,
     516,   517,   518,   519,   520,     0,   521,     0,     0,     0,
      33,     0,   288,    35,    36,     0,   289,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   528,   529,   530,   531,
     532,   533,   534,     0,     0,     0,     0,   290,     0,     0,
     291,     0,     0,   292,     0,   293,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    37,     0,     0,     0,
      38,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   294,     0,     0,   295,   296,   297,     0,     0,     7,
     298,   299,   202,   272,     0,     0,     0,   273,   274,   275,
     276,   277,   278,   279,   280,   281,   282,   283,   284,     0,
       8,     9,    10,    11,    12,    13,    14,    15,    16,    17,
      18,    19,    20,    21,    22,    23,   285,     0,     0,     0,
       0,     0,     0,     0,   751,    25,    26,    27,    28,    29,
       0,   286,   287,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    30,    31,    32,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    33,     0,   288,    35,    36,     0,   289,     8,     9,
      10,    11,    12,    13,    14,    15,     0,    17,     0,    19,
      20,    21,    22,    23,     0,     0,     0,     0,   290,     0,
       0,   291,     0,     0,   292,     0,   293,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    37,     0,     0,
       0,    38,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   294,     0,     0,   295,   296,   297,     0,     0,
       7,   298,   299,   202,   272,     0,     0,     0,   273,   274,
     275,   276,   277,   278,   279,   280,   281,   282,   283,   284,
       0,     8,     9,    10,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,    23,   285,     0,     0,
       0,     0,     0,     0,     0,   753,    25,    26,    27,    28,
      29,     0,   286,   287,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    30,    31,    32,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    33,     0,   288,    35,    36,     0,   289,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   290,
       0,     0,   291,     0,     0,   292,     0,   293,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    37,     0,
       0,     0,    38,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   294,     0,     0,   295,   296,   297,     0,
       0,     7,   298,   299,   202,   272,     0,     0,     0,   273,
     274,   275,   276,   277,   278,   279,   280,   281,   282,   283,
     284,     0,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    23,   285,     0,
       0,     0,     0,     0,     0,     0,   755,    25,    26,    27,
      28,    29,     0,   286,   287,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    30,    31,    32,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    33,     0,   288,    35,    36,     0,   289,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     290,     0,     0,   291,     0,     0,   292,     0,   293,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    37,
       0,     0,     0,    38,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   294,     0,     0,   295,   296,   297,
       0,     0,     7,   298,   299,   202,   272,     0,     0,     0,
     273,   274,   275,   276,   277,   278,   279,   280,   281,   282,
     283,   284,     0,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,   285,
       0,     0,     0,     0,     0,     0,     0,   757,    25,    26,
      27,    28,    29,     0,   286,   287,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    30,    31,
      32,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    33,     0,   288,    35,    36,     0,
     289,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   290,     0,     0,   291,     0,     0,   292,     0,   293,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      37,     0,     0,     0,    38,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   294,     0,     0,   295,   296,
     297,     0,     0,     7,   298,   299,   202,   272,     0,     0,
       0,   273,   274,   275,   276,   277,   278,   279,   280,   281,
     282,   283,   284,     0,     8,     9,    10,    11,    12,    13,
      14,    15,    16,    17,    18,    19,    20,    21,    22,    23,
     285,     0,     0,     0,     0,     0,     0,     0,   759,    25,
      26,    27,    28,    29,     0,   286,   287,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    30,
      31,    32,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    33,     0,   288,    35,    36,
       0,   289,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   290,     0,     0,   291,     0,     0,   292,     0,
     293,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    37,     0,     0,     0,    38,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   294,     0,     0,   295,
     296,   297,     0,     0,     7,   298,   299,   202,   272,     0,
       0,     0,   273,   274,   275,   276,   277,   278,   279,   280,
     281,   282,   283,   284,     0,     8,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      23,   285,     0,     0,     0,     0,     0,     0,     0,   761,
      25,    26,    27,    28,    29,     0,   286,   287,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      30,    31,    32,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    33,     0,   288,    35,
      36,     0,   289,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   290,     0,     0,   291,     0,     0,   292,
       0,   293,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    37,     0,     0,     0,    38,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   294,     0,     0,
     295,   296,   297,     0,     0,     7,   298,   299,   202,   272,
       0,     0,     0,   273,   274,   275,   276,   277,   278,   279,
     280,   281,   282,   283,   284,     0,     8,     9,    10,    11,
      12,    13,    14,    15,    16,    17,    18,    19,    20,    21,
      22,    23,   285,     0,     0,     0,     0,     0,     0,     0,
     763,    25,    26,    27,    28,    29,     0,   286,   287,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    30,    31,    32,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    33,     0,   288,
      35,    36,     0,   289,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   290,     0,     0,   291,     0,     0,
     292,     0,   293,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    37,     0,     0,     0,    38,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   294,     0,
       0,   295,   296,   297,     0,     0,     7,   298,   299,   202,
     272,     0,     0,     0,   273,   274,   275,   276,   277,   278,
     279,   280,   281,   282,   283,   284,     0,     8,     9,    10,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    23,   285,     0,     0,     0,     0,     0,     0,
       0,   765,    25,    26,    27,    28,    29,     0,   286,   287,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    30,    31,    32,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    33,     0,
     288,    35,    36,     0,   289,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   290,     0,     0,   291,     0,
       0,   292,     0,   293,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    37,     0,     0,     0,    38,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   294,
       0,     0,   295,   296,   297,     0,     0,     7,   298,   299,
     202,   272,     0,     0,     0,   273,   274,   275,   276,   277,
     278,   279,   280,   281,   282,   283,   284,     0,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,   285,     0,     0,     0,     0,     0,
       0,     0,   767,    25,    26,    27,    28,    29,     0,   286,
     287,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    30,    31,    32,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    33,
       0,   288,    35,    36,     0,   289,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   290,     0,     0,   291,
       0,     0,   292,     0,   293,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    37,     0,     0,     0,    38,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     294,     0,     0,   295,   296,   297,     0,     0,     7,   298,
     299,   202,   272,     0,     0,     0,   273,   274,   275,   276,
     277,   278,   279,   280,   281,   282,   283,   284,     0,     8,
       9,    10,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,   285,     0,     0,     0,     0,
       0,     0,     0,     0,    25,    26,    27,    28,    29,     0,
     286,   287,     0,     0,   804,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    30,    31,    32,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      33,     0,   288,    35,    36,     0,   289,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   290,     0,     0,
     291,     0,     0,   292,     0,   293,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    37,     0,     0,     0,
      38,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   294,     0,     0,   295,   296,   297,     0,     0,     7,
     298,   299,   202,   272,     0,     0,     0,   273,   274,   275,
     276,   277,   278,   279,   280,   281,   282,   283,   284,     0,
       8,     9,    10,    11,    12,    13,    14,    15,    16,    17,
      18,    19,    20,    21,    22,    23,   285,     0,     0,     0,
       0,     0,     0,     0,   937,    25,    26,    27,    28,    29,
       0,   286,   287,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    30,    31,    32,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    33,     0,   288,    35,    36,     0,   289,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   290,     0,
       0,   291,     0,     0,   292,     0,   293,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    37,     0,     0,
       0,    38,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   294,     0,     0,   295,   296,   297,     0,     0,
       7,   298,   299,   202,   272,     0,     0,     0,   273,   274,
     275,   276,   277,   278,   279,   280,   281,   282,   283,   284,
       0,     8,     9,    10,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,    23,   285,     0,     0,
       0,     0,     0,     0,     0,   945,    25,    26,    27,    28,
      29,     0,   286,   287,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    30,    31,    32,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    33,     0,   288,    35,    36,     0,   289,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   290,
       0,     0,   291,     0,     0,   292,     0,   293,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    37,     0,
       0,     0,    38,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   294,     0,     0,   295,   296,   297,     0,
       0,     7,   298,   299,   202,   272,     0,     0,     0,   273,
     274,   275,   276,   277,   278,   279,   280,   281,   282,   283,
     284,     0,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    23,   285,     0,
       0,     0,     0,     0,     0,     0,     0,    25,    26,    27,
      28,    29,     0,   286,   287,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    30,    31,    32,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    33,     0,   288,    35,    36,     0,   289,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     290,     0,     0,   291,     0,     0,   292,     0,   293,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    37,
       0,     0,     0,    38,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   294,     0,     0,   295,   296,   297,
       0,     0,     7,   298,   299,   202,   272,     0,     0,     0,
     273,   274,   275,   276,   277,   278,   279,   280,   281,   282,
     283,   284,     0,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,   285,
       0,     0,     0,     0,     0,     0,     0,   763,    25,    26,
      27,    28,    29,     0,   286,   287,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    30,    31,
      32,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    33,     0,   288,    35,    36,     0,
     289,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   290,     0,     0,   291,     0,     0,   292,     0,   293,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      37,     0,     0,     0,    38,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   295,   296,
       0,     0,     0,     7,   298,   299,   202,   272,     0,     0,
       0,   273,   274,   275,   276,   277,   278,   279,   280,   281,
     282,   283,   284,     0,     8,     9,    10,    11,    12,    13,
      14,    15,    16,    17,    18,    19,    20,    21,    22,    23,
     285,     0,     0,     0,     0,     0,     0,     0,     0,    25,
      26,    27,    28,    29,     0,   286,   287,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    30,
      31,    32,     0,     0,     0,     7,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    33,     0,   288,    35,    36,
       0,   289,     0,     0,     0,     0,     8,     9,    10,    11,
      12,    13,    14,    15,  1218,    17,  1219,    19,    20,    21,
      22,    23,   290,     0,     0,   291,     0,     0,   292,     0,
     293,    25,    26,    27,    28,    29,     0,     0,     0,     0,
       0,    37,     0,     0,     0,    38,     0,     0,     0,     0,
       0,    30,    31,    32,     0,     0,     7,     0,     0,     0,
       0,     0,     0,     0,     0,   298,   299,    33,    34,     0,
      35,    36,     0,     0,     0,     0,     0,     8,     9,    10,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    23,   316,     0,     0,     7,     0,     0,     0,
       0,    24,    25,    26,    27,    28,    29,     0,     0,     0,
       0,   162,     0,    37,     0,     7,     0,    38,  1220,     0,
       0,     0,    30,    31,    32,     0,     0,     0,     0,     0,
       0,     0,     0,   316,     0,     0,     0,  1221,    33,    34,
       0,    35,    36,     0,     0,     0,     0,     0,     0,     0,
       0,   162,   316,     0,     0,     0,     0,     0,     0,     0,
     148,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     162,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    35,    36,     0,    37,     7,     0,     0,    38,     0,
       0,     0,     0,    39,     0,     0,   317,     0,     0,   318,
      35,    36,     0,     0,   167,     0,     8,     9,    10,    11,
      12,    13,    14,    15,    16,    17,    18,    19,    20,    21,
      22,    23,   316,     0,    37,     0,     0,     0,    38,     0,
      24,    25,    26,    27,    28,    29,   544,     0,     0,   545,
     162,     0,     0,    37,   167,     0,     0,    38,     0,     0,
       0,    30,    31,    32,     0,   553,     0,     0,   773,     0,
       0,     0,     0,   362,     0,     0,     0,    33,    34,     0,
      35,    36,  1042,     0,     0,     0,     0,     0,     0,     0,
       0,    25,    26,    27,     0,     0,  1043,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   668,     0,    37,     7,     0,     0,    38,     0,   669,
     670,   671,    39,   672,     0,   544,     0,     0,   545,     0,
       0,     0,     0,   167,     0,     8,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      23,   316,     0,     0,     0,     0,     0,     0,  1044,    24,
      25,    26,    27,    28,    29,     0,     0,     0,     0,   162,
       0,     0,     0,     0,     0,   673,     0,     0,   674,     0,
      30,    31,    32,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    33,    34,     0,    35,
      36,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    37,     7,     0,     0,    38,     0,     0,     0,
       0,    39,     0,   559,   565,     0,     0,   566,     0,     0,
       0,     0,   167,     0,     8,     9,    10,    11,    12,    13,
      14,    15,    16,    17,    18,    19,    20,    21,    22,    23,
       0,     0,     0,     0,     0,     0,     0,     0,    24,    25,
      26,    27,    28,    29,     0,     0,     0,     0,     0,     0,
       0,   509,   510,   511,   512,   513,     0,     0,     0,    30,
      31,    32,   514,   515,     0,   516,   517,   518,   519,   520,
       0,   521,   522,     0,     0,    33,    34,     0,    35,    36,
       0,     0,     0,     0,     0,     0,   523,   524,   525,   526,
     527,   528,   529,   530,   531,   532,   533,   534,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    -2,
      64,    37,  -293,    65,     0,    38,     0,    66,    67,    68,
      39,     0,     0,   447,     0,     0,   448,     0,     0,     0,
       0,   167,    69,  -293,  -293,  -293,  -293,  -293,  -293,  -293,
    -293,  -293,  -293,  -293,  -293,  -293,  -293,  -293,  -293,     0,
       0,     0,    70,    71,     0,     0,     0,     0,  -293,  -293,
    -293,  -293,  -293,     0,     0,     0,    72,     0,     0,     0,
       0,    73,    74,    75,    76,    77,    78,    79,  -293,  -293,
    -293,     0,     0,     0,     0,    80,    81,    82,     0,    83,
      84,    85,    86,    87,  -293,  -293,     0,  -293,  -293,     0,
       0,    88,    89,    90,    91,    92,    93,    94,    95,    96,
      97,    98,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    99,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   100,    64,
    -293,  -293,    65,   101,  -293,     0,    66,    67,    68,   102,
     103,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    69,  -293,  -293,  -293,  -293,  -293,  -293,  -293,  -293,
    -293,  -293,  -293,  -293,  -293,  -293,  -293,  -293,     0,     0,
       0,    70,    71,     0,   859,     0,     0,  -293,  -293,  -293,
    -293,  -293,     0,     0,     0,    72,     0,     0,     0,     0,
      73,    74,    75,    76,    77,    78,    79,  -293,  -293,  -293,
       0,     0,     0,     0,    80,    81,    82,     0,    83,    84,
      85,    86,    87,  -293,  -293,     0,  -293,  -293,     0,     0,
      88,    89,    90,    91,    92,    93,    94,    95,    96,    97,
      98,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    99,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   100,    64,  -293,
    -293,    65,   101,  -293,     0,    66,    67,    68,   102,   103,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      69,  -293,  -293,  -293,  -293,  -293,  -293,  -293,  -293,  -293,
    -293,  -293,  -293,  -293,  -293,  -293,  -293,     0,     0,     0,
      70,    71,     0,   993,     0,     0,  -293,  -293,  -293,  -293,
    -293,     0,     0,     0,    72,     0,     0,     0,     0,    73,
      74,    75,    76,    77,    78,    79,  -293,  -293,  -293,     0,
       0,     0,     0,    80,    81,    82,     0,    83,    84,    85,
      86,    87,  -293,  -293,     0,  -293,  -293,     0,     0,    88,
      89,    90,    91,    92,    93,    94,    95,    96,    97,    98,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    99,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   100,    64,  -293,  -293,
      65,   101,  -293,     0,    66,    67,    68,   102,   103,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    69,
    -293,  -293,  -293,  -293,  -293,  -293,  -293,  -293,  -293,  -293,
    -293,  -293,  -293,  -293,  -293,  -293,     0,     0,     0,    70,
      71,     0,  1004,     0,     0,  -293,  -293,  -293,  -293,  -293,
       0,     0,     0,    72,     0,     0,     0,     0,    73,    74,
      75,    76,    77,    78,    79,  -293,  -293,  -293,     0,     0,
       0,     0,    80,    81,    82,     0,    83,    84,    85,    86,
      87,  -293,  -293,     0,  -293,  -293,     0,     0,    88,    89,
      90,    91,    92,    93,    94,    95,    96,    97,    98,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    99,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   100,    64,  -293,  -293,    65,
     101,  -293,     0,    66,    67,    68,   102,   103,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    69,  -293,
    -293,  -293,  -293,  -293,  -293,  -293,  -293,  -293,  -293,  -293,
    -293,  -293,  -293,  -293,  -293,     0,     0,     0,    70,    71,
       0,     0,     0,     0,  -293,  -293,  -293,  -293,  -293,     0,
       0,     0,    72,     0,     0,     0,  1175,    73,    74,    75,
      76,    77,    78,    79,  -293,  -293,  -293,     0,     0,     0,
       0,    80,    81,    82,     0,    83,    84,    85,    86,    87,
    -293,  -293,     0,  -293,  -293,     0,     0,    88,    89,    90,
      91,    92,    93,    94,    95,    96,    97,    98,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    99,     0,     6,     0,     7,     0,     0,     0,
       0,     0,     0,     0,   100,     0,  -293,     0,     0,   101,
    -293,     0,     0,     0,     0,   102,   103,     8,     9,    10,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    23,     0,     0,     0,     0,     0,     0,     0,
       0,    24,    25,    26,    27,    28,    29,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    30,    31,    32,     0,    59,     0,     7,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    33,    34,
       0,    35,    36,     0,     0,     0,     0,     0,     0,     8,
       9,    10,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,     0,     0,     0,     0,     0,
       0,     0,     0,    24,    25,    26,    27,    28,    29,     0,
       0,     0,     0,     0,    37,     0,     0,     0,    38,     0,
       0,     0,     0,    39,    30,    31,    32,     0,     0,     0,
       7,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      33,    34,     0,    35,    36,     0,     0,     0,     0,     0,
       0,     8,     9,    10,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,    23,     0,     0,     0,
       0,     0,     0,     0,     0,    24,    25,    26,    27,    28,
      29,     0,     0,     0,     0,     0,    37,     0,     0,     0,
      38,     0,     0,     0,     0,    39,    30,    31,    32,     0,
       0,     0,     0,     0,     7,     0,     0,     0,     0,     0,
       0,     0,    33,    34,   407,    35,    36,     0,     0,     0,
       0,     0,     0,     0,     0,     8,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      23,     0,     0,     0,     0,     0,     0,     0,     0,    24,
      25,    26,    27,    28,    29,     0,     0,     0,    37,     0,
       0,     0,    38,     0,     0,     0,     0,    39,   608,     0,
      30,    31,    32,     0,     0,     0,     7,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    33,    34,     0,    35,
      36,     0,     0,     0,     0,     0,     0,     8,     9,    10,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    23,     0,     0,     0,     0,     0,     0,     0,
       0,    24,    25,    26,    27,    28,    29,     0,     0,     0,
       0,     0,    37,     0,     0,     0,    38,     0,     0,     0,
       0,    39,    30,    31,    32,     0,     0,     0,     7,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    33,    34,
       0,    35,    36,     0,     0,     0,     0,     0,     0,     8,
       9,    10,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,     0,     0,     0,     0,     0,
       0,     0,     0,    24,    25,    26,    27,    28,    29,     0,
       0,     0,     0,     0,    37,     0,     0,   440,    38,     0,
       0,     0,     0,    39,    30,    31,    32,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      33,    34,    65,    35,    36,     0,    66,    67,    68,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    69,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,  1063,    71,     0,  -231,     0,    37,     0,     0,     0,
      38,     0,     0,     0,     0,    39,     0,     0,     0,     0,
      73,    74,    75,  1064,    77,    78,    79,     0,     0,     0,
    1065,  1066,  1067,     0,    80,    81,    82,     0,    83,    84,
      85,    86,    87,     0,     0,     0,     0,     0,     0,     0,
      88,     0,     0,     0,    92,    93,    94,    95,    96,    97,
      98,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    99,   207,     0,     7,     0,
       0,     0,     0,     0,     0,     0,     0,   100,     0,     0,
       0,     0,   101,     0,     0,     0,     0,     0,  1215,     8,
       9,    10,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    25,    26,    27,    28,    29,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    30,    31,    32,     7,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      33,     0,     0,    35,    36,     0,     0,     0,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    25,    26,    27,    28,    29,     0,     0,
       0,     0,     0,     0,     0,     0,    37,     0,     0,     0,
      38,     0,     0,    30,    31,    32,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    33,
      34,     0,    35,    36,     0,     0,     7,     0,     0,   202,
     272,     0,     0,     0,   273,   274,   275,   276,   277,   278,
     279,   280,   281,   282,   283,   284,     0,     8,     9,    10,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    23,   486,     0,    37,     0,     0,     0,    38,
    1220,   487,    25,    26,    27,    28,    29,     0,   286,   287,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    30,    31,    32,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    33,     0,
     288,    35,    36,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   290,     0,     0,   291,     7,
       0,     0,     0,   293,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    37,     0,     0,     0,    38,     0,
       8,     9,    10,    11,    12,    13,    14,    15,    16,    17,
      18,    19,    20,    21,    22,    23,     0,     0,     0,     0,
       0,     0,     0,     0,    24,    25,    26,    27,    28,    29,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    30,    31,    32,     7,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    33,    34,     0,    35,    36,     0,     0,     0,     8,
       9,    10,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    25,    26,    27,    28,    29,     0,
       0,     0,     0,     0,     0,     0,     0,    37,     0,     0,
       0,    38,     0,     0,    30,    31,    32,     7,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      33,   180,     0,    35,    36,     0,     0,     0,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,   237,     0,     0,     0,     0,     0,
       0,     0,     0,    25,    26,    27,    28,    29,     0,     0,
       0,     0,     0,     0,     0,     0,    37,     0,     0,     0,
      38,     0,     0,    30,    31,    32,     7,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    33,
       0,     0,    35,    36,     0,     0,     0,     8,     9,    10,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    23,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    25,    26,    27,    28,    29,     0,     0,     0,
       0,     0,     0,     0,     0,    37,     0,     0,     0,    38,
       0,     0,    30,    31,    32,     7,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    33,    34,
       0,    35,    36,     0,     0,     0,     8,     9,    10,    11,
      12,    13,    14,    15,    16,    17,    18,    19,    20,    21,
      22,    23,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    25,    26,    27,    28,    29,     0,     0,     0,     0,
       0,     0,     0,     0,    37,     0,     0,     0,    38,     0,
       0,    30,    31,    32,     7,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    33,     0,     0,
      35,    36,     0,     0,     0,     8,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      23,     0,     0,     0,     0,    65,     0,     0,     0,    66,
      67,    68,     0,    28,    29,     0,     0,     0,     0,     0,
       0,     0,     0,    37,    69,     0,     0,    38,     0,     0,
      30,    31,    32,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,  1063,    71,    33,  -234,     0,    35,
      36,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    73,    74,    75,     0,    77,    78,    79,
       0,     0,     0,  1065,  1066,  1067,     0,    80,    81,    82,
       0,    83,    84,    85,    86,    87,     0,     0,     0,     0,
       0,     0,    37,    88,     0,     0,    38,    92,    93,    94,
      95,    96,    97,    98,    65,     0,     0,     0,    66,    67,
      68,     0,     0,     0,     0,     0,     0,     0,    99,     0,
       0,     0,     0,    69,     0,     0,     0,     0,     0,     0,
     100,     0,     0,     0,     0,   101,     0,     0,     0,     0,
       0,     0,     0,  1063,    71,     0,  -232,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   809,     0,     0,     0,
       0,     0,    73,    74,    75,     0,    77,    78,    79,     0,
       0,     0,  1065,  1066,  1067,     0,    80,    81,    82,     0,
      83,    84,    85,    86,    87,     0,     0,     0,     0,     0,
       0,     0,    88,     0,     0,     0,    92,    93,    94,    95,
      96,    97,    98,   811,   509,   510,   511,   512,   513,     0,
       0,     0,     0,     0,     0,   514,   515,    99,   516,   517,
     518,   519,   520,     0,   521,   522,     0,     0,     0,   100,
       0,     0,     0,     0,   101,     0,     0,     0,     0,   523,
     524,   525,   526,   527,   528,   529,   530,   531,   532,   533,
     534,   509,   510,   511,   512,   513,   980,     0,     0,     0,
       0,     0,   514,   515,     0,   516,   517,   518,   519,   520,
       0,   521,   522,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   523,   524,   525,   526,
     527,   528,   529,   530,   531,   532,   533,   534,     0,     0,
       0,     0,     0,     0,   509,   510,   511,   512,   513,     0,
       0,     0,     0,     0,     0,   514,   515,     0,   516,   517,
     518,   519,   520,   951,   521,   522,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   523,
     524,   525,   526,   527,   528,   529,   530,   531,   532,   533,
     534,     0,     0,     0,     0,   509,   510,   511,   512,   513,
       0,     0,     0,     0,     0,     0,   514,   515,     0,   516,
     517,   518,   519,   520,     0,   521,   522,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     523,   524,   525,   526,   527,   528,   529,   530,   531,   532,
     533,   534
};

static const yytype_int16 yycheck[] =
{
       1,     2,    32,   143,   239,   247,    43,    43,     5,   143,
      47,    47,   675,   398,   143,    73,     5,    45,    94,   647,
      88,   631,   155,   467,   669,   161,     5,   594,   418,     5,
      43,   613,   613,    34,    47,   234,    94,    95,    39,   551,
     622,   271,   622,   854,  1030,     5,     5,    48,     5,   996,
     249,   154,    38,   853,     5,     5,    43,  1068,     5,     5,
      47,    62,     5,   425,     1,     2,     5,   672,    40,  1184,
      43,    40,   347,     5,    62,     3,    43,     6,  1190,     5,
      41,   882,     3,     3,     3,   143,   154,     5,   363,     6,
      42,    54,     5,     4,  1255,     6,    48,   664,     5,  1265,
       3,     5,   337,    52,    53,   163,    41,   118,     3,    40,
      54,     0,   913,     5,    45,  1395,   127,   158,     5,    40,
       5,    70,     3,   160,   160,   193,   194,    48,   165,   166,
    1410,    60,    43,    41,    45,     3,   103,    58,   175,   176,
     103,   113,   143,  1309,     3,  1311,    47,   160,   378,    40,
     201,    86,   104,   141,   155,   206,    31,    32,   159,   103,
      88,    89,     3,    86,    45,   216,   167,    88,    89,    88,
      89,   132,    40,   160,  1335,  1384,  1291,   146,   164,   180,
     208,   182,   151,   103,   171,    88,    89,   160,  1349,   257,
     177,   192,   243,    88,    89,  1307,   209,   132,    40,  1408,
     117,   252,   239,   239,  1215,    47,  1321,    88,    89,   132,
     131,  1197,   140,  1374,   135,   134,   217,   218,   155,   130,
      88,    89,   612,    42,  1385,   126,   239,     3,   286,    88,
      89,     3,   135,   261,   155,   143,   237,  1352,   146,   134,
     135,     3,    86,   151,   634,   246,   247,    88,    89,     3,
     131,    45,   143,   133,   135,   146,  1371,   920,     3,    43,
     151,    45,   398,   131,     1,    86,    54,   135,   305,   305,
     146,   374,   131,    48,   636,   151,   135,   882,   158,  1226,
     317,   318,   667,   269,   126,   322,    40,   155,   132,    40,
     165,   166,   305,   134,   135,    49,    50,    51,   810,    71,
     337,   337,    40,    40,   317,   318,   374,   293,   913,   322,
     247,   132,    88,    89,   589,   316,    88,    89,   305,     0,
     146,   140,   141,   360,   361,   151,    88,    89,   116,     4,
      75,  1142,   126,   370,    88,    89,  1283,    43,   339,    45,
    1140,     6,   126,    88,    89,     6,    47,     3,    42,   417,
      88,    89,   353,  1339,     6,   356,   414,   433,   416,   131,
     103,   362,    43,   135,   808,     4,     3,   425,   355,   370,
      45,   504,   373,   135,   604,   433,    43,   131,    45,   380,
      45,   135,     3,     0,    45,    86,   131,     3,    42,   426,
     135,   377,   146,   430,  1039,   131,   631,   151,   965,    86,
      54,   155,    54,    40,     3,   647,    45,   649,    75,   396,
      52,    48,   994,   994,   994,   997,   136,   997,  1404,    40,
     126,    58,    89,    22,    62,   126,     0,    48,    70,    85,
    1035,  1036,    88,    89,   447,   448,   449,    58,    49,    50,
      51,    40,   317,   318,    54,   644,   140,   141,   159,    40,
     104,    88,    89,    69,    40,    71,    40,   458,   445,    45,
      48,    45,   116,   464,    40,    75,   467,    88,    89,   470,
     471,   103,    88,    89,    54,   131,     6,    93,    40,   135,
      49,    50,    51,   995,    40,   360,   361,     1,     2,    88,
      89,   492,    91,   479,   131,   885,    58,    85,   135,  1011,
     132,   133,    58,   504,   114,     3,   116,   544,   545,   546,
     131,    91,    40,    43,   135,   131,   553,   554,   155,   135,
      49,    50,    51,   560,   561,    39,   158,   113,   565,   566,
     567,   667,   131,  1178,   155,   146,   135,   981,    40,     3,
     151,   554,    40,    43,   557,   137,   138,   139,    62,   550,
     551,   426,  1119,    43,   555,    45,   557,   594,    87,    40,
      58,    76,   133,   564,   615,   602,    40,   504,    40,    43,
     571,   622,   133,   574,   143,    75,     6,   146,   636,   217,
     218,   143,  1227,    40,   146,    75,    86,   158,   575,   151,
      88,    89,    40,   594,   631,   631,   467,   158,   113,   237,
     471,    58,     4,   640,     6,   316,   593,   608,   246,   610,
       4,    40,     6,   103,   143,    48,   617,   146,   631,    48,
       1,    54,  1250,   624,    88,    89,    40,  1150,   339,    58,
    1153,     3,    40,   131,    54,   632,    40,   135,   639,   652,
     653,   155,    40,   632,   645,   159,   647,    40,   649,    43,
      58,    45,   653,   632,   682,    75,   632,   155,  1043,   635,
      54,    42,    43,   664,    45,    58,    40,   131,    40,   544,
     545,   135,   632,   632,    48,   632,    48,    40,   553,   554,
      40,   632,   632,     3,    58,   632,   632,   624,    40,   632,
     565,   566,   693,   632,   114,    58,   116,  1360,    58,     4,
     632,     6,    40,   217,   218,     3,   632,     4,   645,     6,
     647,   103,   649,   714,   632,   353,    88,    89,   356,   632,
      40,    40,    41,   237,    86,   632,    40,  1337,   632,    49,
      50,    51,   246,   247,    42,    43,   773,    40,    58,    58,
     632,   132,   380,     3,    58,   632,   158,   632,    45,   786,
      49,    50,    51,   790,    48,    58,    43,   794,    45,   131,
      41,   798,    40,   135,    43,   640,    45,    54,    88,    89,
     136,    49,    50,    51,   775,    45,   912,    40,    41,     6,
      58,    52,    53,   155,    83,   921,    43,   788,    45,   802,
      88,    89,    45,   794,    54,    58,   797,    43,   799,    70,
      71,   802,   316,    40,   862,     6,     7,   808,    43,   810,
      45,   131,    49,    50,    51,   135,     6,     7,    40,    41,
     458,    58,   693,   143,    42,   339,   146,   814,    88,    89,
     132,   151,   470,   131,    40,   155,    58,   135,    86,   353,
      40,   838,   356,    40,    41,   143,   557,    40,   146,   838,
      41,    42,    58,   151,   492,   856,   116,    40,   916,   838,
     104,    58,   838,   864,   861,    42,   380,    41,   146,    41,
      42,   131,   861,   151,    41,   135,    58,   890,   838,   838,
    1020,   838,   861,  1016,    40,   861,   887,   838,   838,   890,
     132,   838,   838,   105,   106,   838,   897,     0,   773,   838,
      42,   861,   861,    41,   861,    54,   838,  1043,    88,    89,
     861,   861,   838,   941,   861,   861,   285,   286,   861,   920,
     838,    41,   861,   798,    42,   838,   564,    54,   965,   861,
     967,   838,  1008,   571,   838,   861,   574,   143,    23,    41,
     146,    42,   653,   861,   458,   151,   838,   998,   861,    42,
    1008,   838,    41,   838,   861,    41,   470,   861,    48,    44,
    1100,    43,    43,   964,   965,    41,  1100,    41,    41,   861,
     608,  1100,   610,    41,   861,   976,   861,    41,   492,   617,
     981,   103,     1,     2,    42,   856,  1044,    49,    50,    51,
     504,    76,    77,    78,   995,   104,    81,   111,    83,    84,
    1001,   639,     3,  1040,   118,     6,   132,    41,  1250,   132,
    1011,    43,    48,   127,  1399,  1016,   887,    45,  1019,   103,
      39,    75,    41,    79,    43,    40,    45,  1024,    47,    45,
    1060,    87,    88,    89,  1174,  1024,    55,   151,   152,   153,
    1174,  1042,  1100,    62,  1041,  1024,  1104,  1023,  1024,   920,
     564,    72,    73,    74,    73,    41,     3,   571,   118,     3,
     574,     3,  1198,  1023,  1024,  1024,  1023,  1024,     3,    88,
      89,   132,  1023,  1024,  1024,    94,    95,  1024,  1024,  1016,
     791,  1024,  1119,   132,    41,  1024,    41,    88,    89,    48,
      43,   802,  1024,    43,   608,    41,   610,    45,  1024,  1100,
      45,   120,  1337,   617,   105,   106,  1024,    43,    40,    46,
     624,  1024,    43,    91,    41,    40,  1174,  1024,  1119,    89,
    1024,    88,    41,     3,   143,   639,     3,    91,    77,     3,
    1001,   645,  1024,   647,    75,   649,   155,  1024,    41,  1024,
     159,   160,    40,    40,   163,    41,   165,   166,     3,   168,
    1137,    41,  1189,  1221,    87,   132,   175,   176,   132,    41,
      40,    48,  1220,    40,    43,    41,    40,    42,    41,    49,
      50,    51,  1159,  1174,    48,   886,    54,  1380,    58,   890,
      41,    41,    54,   158,    58,   103,  1389,  1390,  1391,   208,
     209,    41,    46,  1190,    40,    40,    41,   104,   217,   218,
    1403,   220,   221,   222,    49,    50,    51,    92,    88,    89,
      43,    88,    89,    58,    88,    89,    43,   103,   237,   142,
     239,   143,    42,    45,    41,    41,   864,   246,   247,    41,
     249,   250,   251,    88,    89,   254,   255,  1238,   257,  1297,
     259,   260,   261,   262,   263,    41,    41,    41,   132,  1250,
    1251,   131,  1282,    41,   131,   135,    41,   131,   135,   897,
    1247,   135,    41,  1399,  1261,    41,   146,   978,  1265,    43,
      43,   151,   291,    41,    47,   155,   131,    43,   155,  1280,
     135,   155,    41,  1158,    40,    41,   305,  1288,   143,    43,
      62,   146,    54,    49,    50,    51,   151,   316,   317,   318,
    1337,  1337,    58,   322,    43,    75,    75,    45,    75,    46,
    1307,    75,  1309,  1250,  1311,   141,  1027,    41,   337,    41,
     339,   340,   341,    46,  1337,  1326,  1327,   346,    43,    43,
    1331,  1206,     3,    41,   353,     3,  1394,   356,    41,   104,
     359,   360,   361,   103,  1345,    46,    43,    40,    75,   120,
     864,   370,    43,  1354,  1355,  1356,    49,    50,    51,  1360,
      43,   380,    75,    75,    75,    58,  1367,  1238,    43,    40,
      54,    43,    40,    54,  1375,    54,   395,    48,  1379,  1380,
      42,  1019,    43,   897,   403,   111,   159,   160,  1389,  1390,
    1391,    42,   118,    48,    40,   414,    46,   416,    43,   104,
     419,   127,  1403,    41,  1042,    46,   425,   426,    40,  1280,
      40,   430,    41,    83,   433,    43,    43,    88,    89,    41,
      88,    89,    48,   149,   150,   151,   152,   153,   447,   448,
     449,    40,    43,    41,   453,   454,   455,    41,   209,   458,
     459,   460,   461,    41,    41,   464,    41,  1322,  1023,    43,
    1023,   470,    45,   146,  1104,  1326,  1023,   476,   151,  1361,
     131,   649,  1090,   131,   135,   257,   239,   135,   239,  1023,
    1023,     3,   143,   492,  1345,   146,   249,   144,   146,    39,
     151,  1016,   504,   151,   155,   504,   810,   155,   259,  1360,
      41,   262,   782,   677,  1100,    53,  1367,  1261,    49,    50,
      51,  1260,  1016,    40,    41,  1019,   496,   692,    40,  1035,
      42,  1036,    49,    50,    51,  1056,    48,  1282,  1208,  1227,
    1360,    58,    54,  1316,     3,    -1,    58,   546,  1042,   863,
       3,    -1,   305,     6,    -1,   554,    -1,    -1,   557,    -1,
      -1,   560,    -1,   316,    -1,   564,   565,   566,   567,    -1,
      41,    -1,   571,    -1,    -1,   574,    88,    89,    49,    50,
      51,    40,    -1,    -1,   337,   584,   339,    40,    -1,   588,
      -1,    -1,   104,    -1,    -1,   594,   595,    41,   597,    58,
      -1,    -1,    -1,   602,   116,    49,    50,    51,    -1,   608,
      -1,   610,    41,    -1,    -1,    -1,    -1,   370,   617,   131,
      49,    50,    51,   135,    -1,   624,   625,    -1,    -1,    88,
      89,   143,   631,  1251,   146,    88,    89,   636,    -1,   151,
     639,   640,   395,   155,    -1,    -1,   645,    -1,   647,    -1,
     649,    41,    -1,   652,   653,   654,   655,   656,   657,    49,
      50,    51,   661,   662,    -1,   664,   665,   666,     3,     4,
    1288,     6,   131,   672,    -1,    -1,   135,    -1,   131,    -1,
      -1,    -1,   135,   682,   143,    -1,     3,   146,    -1,    -1,
     143,    -1,   151,   146,    71,    -1,   155,    -1,   151,    -1,
     453,    -1,   155,    -1,     3,    40,    -1,    -1,    43,  1327,
      45,   464,    -1,  1331,    -1,    -1,    93,   470,    41,    -1,
      -1,    98,    -1,    40,    40,   476,    49,    50,    51,    -1,
     483,    48,    -1,    49,    50,    51,  1354,  1355,  1356,    -1,
      -1,    40,    58,    -1,    -1,    -1,    49,    50,    51,    48,
      49,    50,    51,    88,    89,    -1,  1250,  1251,    -1,    58,
      -1,  1379,    -1,    -1,    40,    41,    -1,    -1,    -1,    -1,
      -1,    88,    89,    49,    50,    51,    79,    -1,    -1,    -1,
      -1,    -1,    58,    -1,    87,    88,    89,    -1,    91,    88,
      89,   790,   791,    -1,  1288,   130,   131,    -1,    -1,   798,
     135,    -1,    -1,   802,   557,    73,   557,    -1,   143,    -1,
      -1,   146,    -1,    -1,   131,    -1,   151,   816,   135,   818,
     155,    89,    -1,   822,   201,   824,   825,    -1,   205,   206,
     146,    -1,   131,  1327,    -1,   151,   135,  1331,   155,   216,
     143,   594,    -1,   146,   143,    -1,    -1,   146,    -1,   602,
      -1,    -1,   151,    -1,    -1,   854,   155,   234,    -1,    -1,
    1354,  1355,  1356,   862,    -1,   864,   243,   244,    -1,    -1,
      -1,   248,   249,     3,   625,   252,    -1,    -1,   631,    -1,
     631,    -1,    -1,   882,    -1,  1379,    -1,   886,   265,    -1,
     889,   890,    -1,   892,    -1,    -1,    -1,    -1,   897,    -1,
     653,    -1,   653,   654,    -1,    -1,    -1,    -1,    -1,    -1,
      40,   664,    -1,   666,   913,    -1,    -1,   916,    48,    49,
      50,    51,    -1,    -1,    -1,    -1,    -1,    -1,    58,    -1,
      49,    50,    51,   201,    45,    54,    -1,   205,   206,    -1,
      -1,    -1,   941,    -1,    -1,    -1,   214,   215,   216,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    88,    89,
      79,     3,    -1,   231,    -1,   964,   234,     3,    87,    88,
      89,    -1,    91,    -1,     3,   243,    -1,    -1,    -1,   978,
      -1,   249,    -1,    -1,   252,    -1,    -1,   986,   987,    -1,
      -1,    -1,   260,    49,    50,    51,    -1,    -1,    40,    -1,
     268,   131,    -1,    -1,    40,   135,  1005,    -1,    -1,  1008,
      -1,    40,    48,   143,    -1,    -1,   146,  1016,    54,    48,
    1019,   151,    58,    79,   143,   155,     3,   146,  1027,    58,
      -1,    87,    88,    89,    -1,    -1,  1035,  1036,   791,    -1,
     791,   794,   153,  1042,    -1,  1044,    88,    89,    -1,   802,
     155,   802,    88,    89,    -1,    -1,    -1,   162,    -1,    88,
      89,  1060,    -1,    40,    -1,    -1,    -1,    -1,    -1,   822,
      -1,    48,    49,    50,    51,    -1,   187,    -1,    -1,    -1,
     116,    58,    -1,    -1,    -1,    -1,    -1,   143,    -1,   131,
     146,    -1,    -1,   135,    -1,   131,    -1,   208,    -1,   135,
      -1,  1100,   131,   854,   146,  1104,   135,   143,    -1,   151,
     146,    88,    89,   155,   143,   151,    -1,   146,    -1,   155,
    1119,    -1,   151,  1122,    -1,    -1,   155,    -1,    -1,    -1,
       3,    -1,    -1,   886,    -1,   886,    -1,   890,    -1,   890,
      -1,    -1,  1141,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     261,    -1,    -1,    -1,   131,    -1,    -1,    -1,   135,    -1,
    1159,  1160,     3,  1162,    -1,    -1,   143,    40,    -1,   146,
      -1,    -1,    -1,    -1,   151,  1174,    -1,    -1,   155,    -1,
     285,    54,    -1,    -1,    -1,    58,    -1,   292,    -1,   294,
     295,   296,   297,   298,   299,    -1,    -1,    -1,    -1,    40,
    1199,    -1,    -1,    -1,  1203,    -1,    -1,    48,    -1,    -1,
      -1,   964,   965,    54,   967,    88,    89,    58,     3,    -1,
      -1,  1220,    -1,    -1,  1223,   978,    -1,   978,    -1,    -1,
      -1,    -1,    -1,    -1,   611,     3,   613,    -1,   615,   350,
      -1,    -1,    -1,   116,   621,   622,    -1,    88,    89,   354,
      -1,  1250,  1251,   358,  1005,    40,    -1,    -1,   131,    -1,
     371,   372,   135,    48,   375,    -1,    -1,   644,    -1,   646,
     143,    -1,    40,   146,  1027,   116,  1027,   654,   151,    -1,
      -1,    -1,   155,  1282,    -1,  1284,    -1,  1040,    -1,  1288,
     131,    -1,    -1,    -1,   135,    -1,    -1,    -1,  1297,    -1,
      -1,    -1,   143,    88,    89,   146,     3,    -1,    -1,  1308,
     151,    -1,    -1,    -1,   155,    -1,    -1,  1316,    -1,    -1,
      88,    89,    -1,    -1,    -1,    -1,    -1,    -1,  1327,    -1,
      -1,    -1,  1331,    -1,    -1,    -1,    -1,    -1,  1337,    -1,
      -1,    -1,    -1,    40,    -1,    -1,   131,   615,    -1,    -1,
     135,    48,    -1,    -1,   622,  1354,  1355,  1356,    -1,    -1,
      -1,     3,  1361,   131,    -1,    -1,  1119,   135,    -1,  1122,
     155,  1124,    -1,   478,   642,   143,   644,    -1,   146,    -1,
    1379,    -1,    -1,   151,    -1,    -1,    -1,   155,    -1,    -1,
    1141,    88,    89,    -1,     3,  1394,    -1,    -1,    40,   504,
      -1,    43,    -1,    -1,   509,   510,   511,   512,   513,    -1,
     515,   516,   517,   518,   519,   520,   521,   522,   523,   524,
     525,   526,   527,   528,   529,   530,   531,   532,   533,   534,
      -1,    40,    -1,     3,   131,    -1,    -1,    -1,   135,    48,
      49,    50,    51,    -1,    -1,    -1,    88,    89,    -1,    -1,
      -1,   719,  1203,   165,   166,    -1,    -1,    -1,   155,    -1,
      -1,    -1,    -1,   175,   176,    -1,    -1,   572,    -1,    -1,
      40,    -1,  1223,    -1,    -1,    -1,    -1,   854,    48,    88,
      89,   592,    -1,    -1,     3,    -1,   863,    -1,    58,   131,
      -1,   602,   603,   135,    -1,    -1,    -1,     3,    -1,    -1,
       6,   143,    -1,     3,   146,    -1,    -1,    -1,    -1,   151,
      -1,    -1,    -1,   155,    -1,    -1,    -1,    -1,    88,    89,
      -1,    40,   131,    -1,    43,    -1,   135,    -1,    -1,    -1,
      -1,    -1,  1285,  1284,   143,  1288,    -1,   146,   250,   251,
      40,    -1,   151,   255,    -1,    -1,   155,    -1,    48,    49,
      50,    51,    -1,    -1,    -1,   666,    -1,  1308,    -1,    -1,
      -1,   131,    -1,    -1,    -1,   135,   677,    -1,    -1,    88,
      89,    -1,    -1,   143,    -1,    -1,   146,    -1,    -1,    -1,
      -1,   151,    88,    89,  1337,   155,  1337,    -1,    88,    89,
      -1,    -1,    -1,    -1,   862,    -1,    -1,    -1,    -1,   105,
     106,    -1,    -1,   708,   709,   710,   711,   712,   713,   714,
    1361,   716,   131,   718,    -1,    -1,   135,   994,    -1,    -1,
     997,   998,    -1,   111,   143,   131,    -1,   146,   340,   135,
     118,   131,   151,    -1,   346,   135,   155,   143,    -1,   127,
     146,    -1,    -1,   143,    -1,   151,   146,   359,   360,   361,
      -1,   151,    -1,    -1,    -1,   155,    -1,    -1,   370,   147,
     148,   149,   150,   151,   152,   153,    -1,   778,    -1,    -1,
      -1,     1,    -1,     3,   785,    -1,     6,     7,    -1,    -1,
     791,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    -1,    24,    25,    26,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,   822,    -1,    -1,   426,    -1,    -1,    -1,    -1,    49,
      50,    51,    52,    53,    -1,    55,    56,    -1,    -1,    -1,
     998,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    69,
      70,    71,   454,   455,  1012,  1013,  1014,   459,   460,   461,
      -1,    -1,   464,    -1,    -1,    85,    -1,    87,    88,    89,
      -1,    91,    -1,    -1,    -1,  1142,     3,    -1,    -1,    -1,
      -1,    -1,    -1,     3,    -1,   886,    -1,    -1,    -1,    -1,
      -1,    -1,   112,    -1,  1161,   115,    -1,    -1,   118,    -1,
     120,    -1,    -1,   898,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   131,    -1,    40,    -1,   135,    -1,    -1,    -1,    -1,
      40,    48,    -1,    -1,    -1,    -1,   146,   922,    48,   149,
     150,   151,    -1,    -1,    -1,   155,   156,    -1,    58,     3,
     941,    -1,    -1,    -1,   939,   940,     3,   942,    -1,    -1,
      -1,   952,    -1,    -1,    -1,    -1,   951,    -1,   959,   954,
      -1,    88,    89,   565,   566,   567,   967,    -1,    88,    89,
     971,    -1,     3,   974,    -1,    -1,    40,   978,    -1,    -1,
      -1,    -1,   584,    40,    48,    -1,   588,    -1,    -1,    -1,
      -1,    48,   594,   595,    58,   597,    -1,    -1,    -1,    -1,
     602,    58,   107,   108,   131,   110,   111,    -1,   135,    40,
      -1,   131,    43,   118,    -1,   135,   121,   122,   123,   124,
     125,  1016,   127,    -1,    88,    89,  1027,    -1,   155,    -1,
      -1,    88,    89,    -1,  1192,   155,    -1,    -1,   640,   144,
     145,   146,   147,   148,   149,   150,   151,   152,   153,    -1,
      -1,    -1,    -1,   655,   656,   657,    -1,    88,    89,   661,
     662,    -1,   664,   665,   666,    -1,    -1,   131,    -1,   111,
      -1,   135,    -1,    -1,   131,    -1,   118,    -1,   135,   143,
      -1,    -1,   146,   125,    -1,   127,   143,   151,    -1,   146,
      -1,   155,    -1,    -1,   151,    -1,    -1,    -1,   155,    -1,
     131,    -1,  1260,    -1,   135,   147,   148,   149,   150,   151,
     152,   153,   143,    -1,    -1,   146,  1111,  1112,    -1,    -1,
     151,  1122,    -1,  1124,   155,     1,    -1,     3,  1129,    -1,
       6,     7,    -1,    -1,    -1,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    -1,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    49,    50,    51,    52,    53,    -1,    55,
      56,    -1,    58,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
       6,    -1,    -1,    69,    70,    71,   798,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,  1202,    -1,    85,
      -1,    87,    88,    89,   816,    91,   818,    -1,    -1,    -1,
     822,    -1,   824,   825,    -1,    -1,    -1,    -1,    -1,   105,
     106,    -1,    -1,    -1,    -1,    -1,   112,    -1,    -1,   115,
      -1,    -1,   118,    -1,   120,   142,   143,   144,   145,   146,
     147,   148,   149,   150,   151,   131,    -1,    -1,    -1,   135,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     146,    -1,    -1,   149,   150,   151,    -1,    -1,    -1,   155,
     156,    -1,    -1,     1,    -1,     3,    -1,   889,     6,     7,
     892,     3,  1287,    11,    12,    13,    14,    15,    16,    17,
      18,    19,    20,    21,    22,    -1,    24,    25,    26,    27,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    -1,    -1,    -1,    -1,    45,    40,    -1,
      -1,    49,    50,    51,    52,    53,    48,    55,    56,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    58,    -1,  1343,    -1,
      -1,    69,    70,    71,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   964,    -1,    -1,    -1,    -1,    85,    -1,    87,
      88,    89,    -1,    91,    -1,    -1,    88,    89,    -1,    -1,
      -1,    -1,    -1,    -1,   986,   987,    -1,   105,   106,    -1,
      -1,    -1,    -1,    -1,   112,    -1,    -1,   115,    -1,    -1,
     118,    -1,   120,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,     3,    -1,   131,    -1,    -1,    -1,   135,    -1,   131,
      -1,    -1,    -1,   135,    -1,    -1,    -1,    -1,   146,    -1,
      -1,   149,   150,   151,    -1,    -1,    -1,   155,   156,     1,
      -1,     3,    -1,   155,     6,     7,    -1,    -1,    40,    11,
      12,    13,    14,    15,    16,    17,    18,    19,    20,    21,
      22,    -1,    24,    25,    26,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    49,    50,    51,
      52,    53,    -1,    55,    56,    -1,    88,    89,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    69,    70,    71,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,  1119,    -1,    -1,
    1122,    -1,    -1,    85,    -1,    87,    88,    89,    -1,    91,
      -1,    -1,    -1,    -1,    -1,     3,    -1,    -1,    -1,   131,
      -1,    -1,    -1,   135,    -1,    -1,    -1,    -1,     3,    -1,
     112,   143,    -1,   115,   146,    -1,   118,    -1,   120,   151,
      -1,    -1,    -1,   155,    -1,    -1,    -1,    -1,    -1,   131,
      -1,    -1,    40,   135,     1,    -1,     3,     4,    -1,    -1,
      48,     8,     9,    10,   146,    40,    -1,   149,   150,   151,
      -1,    -1,    -1,   155,   156,    -1,    23,    24,    25,    26,
      27,    28,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    -1,    -1,    -1,    43,    44,    -1,    46,
      88,    89,    49,    50,    51,    52,    53,    -1,    -1,    -1,
      -1,    -1,    -1,    88,    89,    62,    63,    64,    65,    66,
      67,    68,    69,    70,    71,    72,    73,    74,    -1,    76,
      77,    78,    -1,    80,    81,    82,    83,    84,    85,    86,
      -1,    88,    89,   131,    -1,    92,    -1,   135,    -1,    96,
      97,    98,    99,   100,   101,   102,   131,    -1,    -1,    -1,
     135,    -1,    -1,    -1,    -1,    -1,    -1,   155,   143,    -1,
     117,   146,    -1,    -1,    -1,    -1,   151,    -1,    -1,    -1,
     155,    -1,   129,    -1,   131,    -1,    -1,   134,   135,   136,
      -1,    -1,    -1,   140,    41,    42,    -1,    -1,    -1,    -1,
      -1,     3,    -1,    -1,     6,     7,    -1,    -1,   155,    11,
      12,    13,    14,    15,    16,    17,    18,    19,    20,    21,
      22,    -1,    24,    25,    26,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    48,    49,    50,    51,
      52,    53,    -1,    55,    56,    -1,    -1,   104,    -1,    -1,
     107,   108,   109,   110,   111,    -1,    -1,    69,    70,    71,
      -1,   118,   119,    -1,   121,   122,   123,   124,   125,    -1,
     127,   128,    -1,    85,    86,    87,    88,    89,    -1,    91,
      -1,    -1,    -1,    -1,    -1,   142,   143,   144,   145,   146,
     147,   148,   149,   150,   151,   152,   153,    -1,    -1,    -1,
     112,    -1,    -1,   115,    -1,    -1,   118,    -1,   120,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   131,
      -1,    -1,    -1,   135,    -1,    -1,    -1,    -1,   140,    -1,
      -1,    -1,    -1,    -1,   146,    -1,    -1,   149,   150,   151,
      -1,    -1,     3,   155,   156,     6,     7,    -1,    -1,    -1,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    -1,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      -1,    23,    -1,    -1,    45,    -1,    -1,    -1,    49,    50,
      51,    52,    53,    -1,    55,    56,    -1,    -1,    -1,    -1,
      -1,    -1,    44,    -1,    -1,    -1,    -1,    -1,    69,    70,
      71,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    85,    -1,    87,    88,    89,    -1,
      91,    -1,    -1,    -1,    76,    77,    78,    -1,    -1,    81,
      -1,    83,    84,    -1,   105,   106,    -1,    -1,    90,    -1,
       3,   112,    -1,     6,   115,    -1,    -1,   118,    -1,   120,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
     131,    -1,    -1,    -1,   135,   117,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   146,    -1,    -1,   149,   150,
     151,    -1,   134,     3,   155,   156,     6,     7,    -1,    -1,
      -1,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    -1,    24,    25,    26,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    -1,    -1,    -1,    -1,    88,    89,    -1,    -1,    49,
      50,    51,    52,    53,    -1,    55,    56,    -1,    -1,    -1,
      -1,    -1,   105,   106,    -1,    -1,    -1,    -1,    -1,    69,
      70,    71,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    85,    -1,    87,    88,    89,
      -1,    91,    -1,    -1,    -1,    -1,   107,   108,    -1,    -1,
     111,    -1,    -1,    -1,    -1,   105,   106,   118,    -1,    -1,
     121,   122,   112,    -1,   125,   115,   127,    -1,   118,    -1,
     120,    -1,    -1,    -1,     3,    -1,    -1,    -1,    -1,    -1,
      -1,   131,    -1,    -1,    -1,   135,   147,   148,   149,   150,
     151,   152,   153,    -1,    -1,    -1,   146,    -1,    -1,   149,
     150,   151,    -1,    -1,     3,   155,   156,     6,     7,    -1,
      -1,    40,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    -1,    24,    25,    26,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    41,    -1,    -1,    -1,    -1,    -1,    -1,    48,
      49,    50,    51,    52,    53,    -1,    55,    56,    -1,    88,
      89,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      69,    70,    71,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    85,    -1,    87,    88,
      89,    -1,    91,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   131,    -1,    -1,    -1,   135,    -1,    -1,    -1,
      -1,    -1,    -1,   112,   143,    -1,   115,   146,    -1,   118,
      -1,   120,   151,    -1,    -1,    -1,   155,    -1,    -1,    -1,
      -1,    -1,   131,    -1,    -1,    -1,   135,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   146,    41,    -1,
     149,   150,   151,    -1,    -1,     3,   155,   156,     6,     7,
      -1,    -1,    -1,    11,    12,    13,    14,    15,    16,    17,
      18,    19,    20,    21,    22,    -1,    24,    25,    26,    27,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    41,    -1,    -1,    -1,    -1,    -1,    -1,
      48,    49,    50,    51,    52,    53,    -1,    55,    56,    -1,
      -1,    -1,    -1,    -1,   107,   108,   109,   110,   111,    -1,
      -1,    69,    70,    71,    -1,   118,   119,    -1,   121,   122,
     123,   124,   125,    -1,   127,   128,    -1,    85,    -1,    87,
      88,    89,    -1,    91,    -1,    -1,    -1,    -1,    -1,   142,
     143,   144,   145,   146,   147,   148,   149,   150,   151,   152,
     153,    -1,    -1,    -1,   112,    -1,    -1,   115,    -1,    -1,
     118,    -1,   120,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   131,    -1,    -1,    -1,   135,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   146,    41,
      -1,   149,   150,   151,    -1,    -1,     3,   155,   156,     6,
       7,    -1,    -1,    -1,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,    -1,    24,    25,    26,
      27,    28,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    40,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    49,    50,    51,    52,    53,    -1,    55,    56,
      -1,    -1,    59,    -1,    -1,   107,   108,   109,   110,   111,
      -1,    -1,    69,    70,    71,    -1,   118,   119,    -1,   121,
     122,   123,   124,   125,    -1,   127,   128,    -1,    85,    -1,
      87,    88,    89,    -1,    91,    -1,    -1,    -1,    -1,    -1,
     142,   143,   144,   145,   146,   147,   148,   149,   150,   151,
     152,   153,    -1,    -1,    -1,   112,    -1,    -1,   115,    -1,
      -1,   118,    -1,   120,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   131,    -1,    -1,    -1,   135,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   146,
      41,    -1,   149,   150,   151,    -1,    -1,     3,   155,   156,
       6,     7,    -1,    -1,    -1,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    -1,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    48,    49,    50,    51,    52,    53,    -1,    55,
      56,    -1,    -1,    -1,    -1,    -1,   107,   108,   109,   110,
     111,    -1,    -1,    69,    70,    71,    -1,   118,   119,    -1,
     121,   122,   123,   124,   125,    -1,   127,   128,    -1,    85,
      -1,    87,    88,    89,    -1,    91,    -1,    -1,    -1,    -1,
      -1,   142,   143,   144,   145,   146,   147,   148,   149,   150,
     151,   152,   153,    -1,    -1,    -1,   112,    -1,    -1,   115,
      -1,    -1,   118,    -1,   120,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   131,    -1,    -1,    -1,   135,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     146,    41,    -1,   149,   150,   151,    -1,    -1,     3,   155,
     156,     6,     7,    -1,    -1,    -1,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    -1,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    49,    50,    51,    52,    53,    -1,
      55,    56,    -1,    -1,    59,    -1,    -1,   107,   108,   109,
     110,   111,    -1,    -1,    69,    70,    71,    -1,   118,   119,
      -1,   121,   122,   123,   124,   125,    -1,   127,   128,    -1,
      85,    -1,    87,    88,    89,    -1,    91,    -1,    -1,    -1,
      -1,    -1,   142,   143,   144,   145,   146,   147,   148,   149,
     150,   151,   152,   153,    -1,    -1,    -1,   112,    -1,    -1,
     115,    -1,    -1,   118,    -1,   120,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   131,    -1,    -1,    -1,
     135,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   146,    41,    -1,   149,   150,   151,    -1,    -1,     3,
     155,   156,     6,     7,    -1,    -1,    -1,    11,    12,    13,
      14,    15,    16,    17,    18,    19,    20,    21,    22,    -1,
      24,    25,    26,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    49,    50,    51,    52,    53,
      -1,    55,    56,    -1,    -1,    59,    -1,    -1,   107,   108,
     109,   110,   111,    -1,    -1,    69,    70,    71,    -1,   118,
     119,    -1,   121,   122,   123,   124,   125,    -1,   127,   128,
      -1,    85,    -1,    87,    88,    89,    -1,    91,    -1,    -1,
      -1,    -1,    -1,   142,   143,   144,   145,   146,   147,   148,
     149,   150,   151,   152,   153,    -1,    -1,    -1,   112,    -1,
      -1,   115,    -1,    -1,   118,    -1,   120,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   131,    -1,    -1,
      -1,   135,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   146,    41,    -1,   149,   150,   151,    -1,    -1,
       3,   155,   156,     6,     7,    -1,    -1,    -1,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      -1,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    48,    49,    50,    51,    52,
      53,    -1,    55,    56,    -1,    -1,    -1,    -1,    -1,   107,
     108,   109,   110,   111,    -1,    -1,    69,    70,    71,    -1,
     118,   119,    -1,   121,   122,   123,   124,   125,    -1,   127,
     128,    -1,    85,    -1,    87,    88,    89,    -1,    91,    -1,
      -1,    -1,    -1,    -1,   142,   143,   144,   145,   146,   147,
     148,   149,   150,   151,   152,   153,    -1,    -1,    -1,   112,
      -1,    -1,   115,    -1,    -1,   118,    -1,   120,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   131,    -1,
      -1,    -1,   135,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   146,    41,    -1,   149,   150,   151,    -1,
      -1,     3,   155,   156,     6,     7,    -1,    -1,    -1,    11,
      12,    13,    14,    15,    16,    17,    18,    19,    20,    21,
      22,    -1,    24,    25,    26,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    48,    49,    50,    51,
      52,    53,    -1,    55,    56,    -1,    -1,    -1,    -1,    -1,
     107,   108,   109,   110,   111,    -1,    -1,    69,    70,    71,
      -1,   118,   119,    -1,   121,   122,   123,   124,   125,    -1,
     127,   128,    -1,    85,    -1,    87,    88,    89,    -1,    91,
      -1,    -1,    -1,    -1,    -1,   142,   143,   144,   145,   146,
     147,   148,   149,   150,   151,   152,   153,    -1,    -1,    -1,
     112,    -1,    -1,   115,    -1,    -1,   118,    -1,   120,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   131,
      -1,    -1,    -1,   135,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   146,    -1,    43,   149,   150,   151,
      -1,    -1,     3,   155,   156,     6,     7,    -1,    -1,    -1,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    -1,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    48,    49,    50,
      51,    52,    53,    -1,    55,    56,    -1,    -1,    -1,    -1,
     107,   108,   109,   110,   111,    -1,    -1,    -1,    69,    70,
      71,   118,   119,    -1,   121,   122,   123,   124,   125,    -1,
     127,   128,    -1,    -1,    85,    -1,    87,    88,    89,    -1,
      91,    -1,    -1,    -1,    -1,   142,   143,   144,   145,   146,
     147,   148,   149,   150,   151,   152,   153,    -1,    -1,    -1,
      -1,   112,    -1,    -1,   115,    -1,    -1,   118,    -1,   120,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     131,    -1,    -1,    -1,   135,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   146,    -1,    -1,   149,   150,
     151,    -1,    -1,     3,   155,   156,     6,     7,    -1,    -1,
      -1,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    -1,    24,    25,    26,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    48,    49,
      50,    51,    52,    53,    -1,    55,    56,    -1,    -1,    -1,
      -1,   107,   108,   109,   110,   111,    -1,    -1,    -1,    69,
      70,    71,   118,   119,    -1,   121,   122,   123,   124,   125,
      -1,   127,   128,    -1,    -1,    85,    -1,    87,    88,    89,
      -1,    91,    -1,    -1,    -1,    -1,   142,   143,   144,   145,
     146,   147,   148,   149,   150,   151,   152,   153,    -1,    -1,
      -1,    -1,   112,    -1,    -1,   115,    -1,    -1,   118,    -1,
     120,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   131,    -1,    -1,    -1,   135,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   146,    -1,    -1,   149,
     150,   151,    -1,    -1,     3,   155,   156,     6,     7,    -1,
      -1,    -1,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    -1,    24,    25,    26,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    48,
      49,    50,    51,    52,    53,    -1,    55,    56,    -1,    -1,
      -1,    -1,   107,   108,   109,   110,   111,    -1,    -1,    -1,
      69,    70,    71,   118,    -1,    -1,   121,   122,   123,   124,
     125,    -1,   127,    -1,    -1,    -1,    85,    -1,    87,    88,
      89,    -1,    91,    -1,    -1,    -1,    -1,   142,   143,   144,
     145,   146,   147,   148,   149,   150,   151,   152,   153,    -1,
      -1,    -1,    -1,   112,    -1,    -1,   115,    -1,    -1,   118,
      -1,   120,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   131,    -1,    -1,    -1,   135,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   146,    -1,    -1,
     149,   150,   151,    -1,    -1,     3,   155,   156,     6,     7,
      -1,    -1,    -1,    11,    12,    13,    14,    15,    16,    17,
      18,    19,    20,    21,    22,    -1,    24,    25,    26,    27,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      48,    49,    50,    51,    52,    53,    -1,    55,    56,    -1,
      -1,    -1,    -1,   107,   108,   109,   110,   111,    -1,    -1,
      -1,    69,    70,    71,   118,    -1,    -1,   121,   122,   123,
     124,   125,    -1,   127,    -1,    -1,    -1,    85,    -1,    87,
      88,    89,    -1,    91,    -1,    -1,    -1,    -1,    -1,   143,
     144,   145,   146,   147,   148,   149,   150,   151,   152,   153,
      -1,    -1,    -1,    -1,   112,    -1,    -1,   115,    -1,    -1,
     118,    -1,   120,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   131,    -1,    -1,    -1,   135,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   146,    -1,
      -1,   149,   150,   151,    -1,    -1,     3,   155,   156,     6,
       7,    -1,    -1,    -1,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,    -1,    24,    25,    26,
      27,    28,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    40,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    48,    49,    50,    51,    52,    53,    -1,    55,    56,
      -1,    -1,    -1,    -1,   107,   108,    -1,   110,   111,    -1,
      -1,    -1,    69,    70,    71,   118,    -1,    -1,   121,   122,
     123,   124,   125,    -1,   127,    -1,    -1,    -1,    85,    -1,
      87,    88,    89,    -1,    91,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   145,   146,   147,   148,   149,   150,   151,   152,
     153,    -1,    -1,    -1,    -1,   112,    -1,    -1,   115,    -1,
      -1,   118,    -1,   120,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   131,    -1,    -1,    -1,   135,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   146,
      -1,    -1,   149,   150,   151,    -1,    -1,     3,   155,   156,
       6,     7,    -1,    -1,    -1,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    -1,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    48,    49,    50,    51,    52,    53,    -1,    55,
      56,    -1,    -1,    -1,    -1,   107,   108,    -1,   110,   111,
      -1,    -1,    -1,    69,    70,    71,   118,    -1,    -1,   121,
     122,   123,   124,   125,    -1,   127,    -1,    -1,    -1,    85,
      -1,    87,    88,    89,    -1,    91,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   146,   147,   148,   149,   150,   151,
     152,   153,    -1,    -1,    -1,    -1,   112,    -1,    -1,   115,
      -1,    -1,   118,    -1,   120,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   131,    -1,    -1,    -1,   135,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     146,    -1,    -1,   149,   150,   151,    -1,    -1,     3,   155,
     156,     6,     7,    -1,    -1,    -1,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    -1,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    48,    49,    50,    51,    52,    53,    -1,
      55,    56,    -1,    -1,    -1,    -1,   107,   108,    -1,    -1,
     111,    -1,    -1,    -1,    69,    70,    71,   118,    -1,    -1,
     121,   122,   123,   124,   125,    -1,   127,    -1,    -1,    -1,
      85,    -1,    87,    88,    89,    -1,    91,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   147,   148,   149,   150,
     151,   152,   153,    -1,    -1,    -1,    -1,   112,    -1,    -1,
     115,    -1,    -1,   118,    -1,   120,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   131,    -1,    -1,    -1,
     135,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   146,    -1,    -1,   149,   150,   151,    -1,    -1,     3,
     155,   156,     6,     7,    -1,    -1,    -1,    11,    12,    13,
      14,    15,    16,    17,    18,    19,    20,    21,    22,    -1,
      24,    25,    26,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    48,    49,    50,    51,    52,    53,
      -1,    55,    56,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    69,    70,    71,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    85,    -1,    87,    88,    89,    -1,    91,    24,    25,
      26,    27,    28,    29,    30,    31,    -1,    33,    -1,    35,
      36,    37,    38,    39,    -1,    -1,    -1,    -1,   112,    -1,
      -1,   115,    -1,    -1,   118,    -1,   120,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   131,    -1,    -1,
      -1,   135,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   146,    -1,    -1,   149,   150,   151,    -1,    -1,
       3,   155,   156,     6,     7,    -1,    -1,    -1,    11,    12,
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
      -1,    -1,   115,    -1,    -1,   118,    -1,   120,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   131,    -1,
      -1,    -1,   135,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   146,    -1,    -1,   149,   150,   151,    -1,
      -1,     3,   155,   156,     6,     7,    -1,    -1,    -1,    11,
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
     112,    -1,    -1,   115,    -1,    -1,   118,    -1,   120,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   131,
      -1,    -1,    -1,   135,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   146,    -1,    -1,   149,   150,   151,
      -1,    -1,     3,   155,   156,     6,     7,    -1,    -1,    -1,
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
      -1,   112,    -1,    -1,   115,    -1,    -1,   118,    -1,   120,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     131,    -1,    -1,    -1,   135,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   146,    -1,    -1,   149,   150,
     151,    -1,    -1,     3,   155,   156,     6,     7,    -1,    -1,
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
      -1,    -1,   112,    -1,    -1,   115,    -1,    -1,   118,    -1,
     120,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   131,    -1,    -1,    -1,   135,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   146,    -1,    -1,   149,
     150,   151,    -1,    -1,     3,   155,   156,     6,     7,    -1,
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
      -1,    -1,    -1,   112,    -1,    -1,   115,    -1,    -1,   118,
      -1,   120,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   131,    -1,    -1,    -1,   135,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   146,    -1,    -1,
     149,   150,   151,    -1,    -1,     3,   155,   156,     6,     7,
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
      -1,    -1,    -1,    -1,   112,    -1,    -1,   115,    -1,    -1,
     118,    -1,   120,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   131,    -1,    -1,    -1,   135,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   146,    -1,
      -1,   149,   150,   151,    -1,    -1,     3,   155,   156,     6,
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
      -1,    -1,    -1,    -1,    -1,   112,    -1,    -1,   115,    -1,
      -1,   118,    -1,   120,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   131,    -1,    -1,    -1,   135,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   146,
      -1,    -1,   149,   150,   151,    -1,    -1,     3,   155,   156,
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
      -1,    -1,    -1,    -1,    -1,    -1,   112,    -1,    -1,   115,
      -1,    -1,   118,    -1,   120,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   131,    -1,    -1,    -1,   135,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     146,    -1,    -1,   149,   150,   151,    -1,    -1,     3,   155,
     156,     6,     7,    -1,    -1,    -1,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    -1,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    40,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    49,    50,    51,    52,    53,    -1,
      55,    56,    -1,    -1,    59,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    69,    70,    71,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      85,    -1,    87,    88,    89,    -1,    91,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   112,    -1,    -1,
     115,    -1,    -1,   118,    -1,   120,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   131,    -1,    -1,    -1,
     135,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   146,    -1,    -1,   149,   150,   151,    -1,    -1,     3,
     155,   156,     6,     7,    -1,    -1,    -1,    11,    12,    13,
      14,    15,    16,    17,    18,    19,    20,    21,    22,    -1,
      24,    25,    26,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    48,    49,    50,    51,    52,    53,
      -1,    55,    56,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    69,    70,    71,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    85,    -1,    87,    88,    89,    -1,    91,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   112,    -1,
      -1,   115,    -1,    -1,   118,    -1,   120,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   131,    -1,    -1,
      -1,   135,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   146,    -1,    -1,   149,   150,   151,    -1,    -1,
       3,   155,   156,     6,     7,    -1,    -1,    -1,    11,    12,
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
      -1,    -1,   115,    -1,    -1,   118,    -1,   120,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   131,    -1,
      -1,    -1,   135,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   146,    -1,    -1,   149,   150,   151,    -1,
      -1,     3,   155,   156,     6,     7,    -1,    -1,    -1,    11,
      12,    13,    14,    15,    16,    17,    18,    19,    20,    21,
      22,    -1,    24,    25,    26,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    49,    50,    51,
      52,    53,    -1,    55,    56,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    69,    70,    71,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    85,    -1,    87,    88,    89,    -1,    91,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     112,    -1,    -1,   115,    -1,    -1,   118,    -1,   120,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   131,
      -1,    -1,    -1,   135,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   146,    -1,    -1,   149,   150,   151,
      -1,    -1,     3,   155,   156,     6,     7,    -1,    -1,    -1,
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
      -1,   112,    -1,    -1,   115,    -1,    -1,   118,    -1,   120,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     131,    -1,    -1,    -1,   135,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   149,   150,
      -1,    -1,    -1,     3,   155,   156,     6,     7,    -1,    -1,
      -1,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    -1,    24,    25,    26,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    49,
      50,    51,    52,    53,    -1,    55,    56,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    69,
      70,    71,    -1,    -1,    -1,     3,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    85,    -1,    87,    88,    89,
      -1,    91,    -1,    -1,    -1,    -1,    24,    25,    26,    27,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,   112,    -1,    -1,   115,    -1,    -1,   118,    -1,
     120,    49,    50,    51,    52,    53,    -1,    -1,    -1,    -1,
      -1,   131,    -1,    -1,    -1,   135,    -1,    -1,    -1,    -1,
      -1,    69,    70,    71,    -1,    -1,     3,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   155,   156,    85,    86,    -1,
      88,    89,    -1,    -1,    -1,    -1,    -1,    24,    25,    26,
      27,    28,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    40,    -1,    -1,     3,    -1,    -1,    -1,
      -1,    48,    49,    50,    51,    52,    53,    -1,    -1,    -1,
      -1,    58,    -1,   131,    -1,     3,    -1,   135,   136,    -1,
      -1,    -1,    69,    70,    71,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    40,    -1,    -1,    -1,   155,    85,    86,
      -1,    88,    89,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    58,    40,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      48,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      58,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    88,    89,    -1,   131,     3,    -1,    -1,   135,    -1,
      -1,    -1,    -1,   140,    -1,    -1,   143,    -1,    -1,   146,
      88,    89,    -1,    -1,   151,    -1,    24,    25,    26,    27,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    -1,   131,    -1,    -1,    -1,   135,    -1,
      48,    49,    50,    51,    52,    53,   143,    -1,    -1,   146,
      58,    -1,    -1,   131,   151,    -1,    -1,   135,    -1,    -1,
      -1,    69,    70,    71,    -1,   143,    -1,    -1,   146,    -1,
      -1,    -1,    -1,   151,    -1,    -1,    -1,    85,    86,    -1,
      88,    89,    40,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    49,    50,    51,    -1,    -1,    54,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    79,    -1,   131,     3,    -1,    -1,   135,    -1,    87,
      88,    89,   140,    91,    -1,   143,    -1,    -1,   146,    -1,
      -1,    -1,    -1,   151,    -1,    24,    25,    26,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    -1,    -1,    -1,    -1,    -1,    -1,   126,    48,
      49,    50,    51,    52,    53,    -1,    -1,    -1,    -1,    58,
      -1,    -1,    -1,    -1,    -1,   143,    -1,    -1,   146,    -1,
      69,    70,    71,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    85,    86,    -1,    88,
      89,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   131,     3,    -1,    -1,   135,    -1,    -1,    -1,
      -1,   140,    -1,    59,   143,    -1,    -1,   146,    -1,    -1,
      -1,    -1,   151,    -1,    24,    25,    26,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    48,    49,
      50,    51,    52,    53,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   107,   108,   109,   110,   111,    -1,    -1,    -1,    69,
      70,    71,   118,   119,    -1,   121,   122,   123,   124,   125,
      -1,   127,   128,    -1,    -1,    85,    86,    -1,    88,    89,
      -1,    -1,    -1,    -1,    -1,    -1,   142,   143,   144,   145,
     146,   147,   148,   149,   150,   151,   152,   153,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     0,
       1,   131,     3,     4,    -1,   135,    -1,     8,     9,    10,
     140,    -1,    -1,   143,    -1,    -1,   146,    -1,    -1,    -1,
      -1,   151,    23,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    -1,
      -1,    -1,    43,    44,    -1,    -1,    -1,    -1,    49,    50,
      51,    52,    53,    -1,    -1,    -1,    57,    -1,    -1,    -1,
      -1,    62,    63,    64,    65,    66,    67,    68,    69,    70,
      71,    -1,    -1,    -1,    -1,    76,    77,    78,    -1,    80,
      81,    82,    83,    84,    85,    86,    -1,    88,    89,    -1,
      -1,    92,    93,    94,    95,    96,    97,    98,    99,   100,
     101,   102,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   117,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   129,     1,
     131,     3,     4,   134,   135,    -1,     8,     9,    10,   140,
     141,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    23,    24,    25,    26,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    -1,    -1,
      -1,    43,    44,    -1,    46,    -1,    -1,    49,    50,    51,
      52,    53,    -1,    -1,    -1,    57,    -1,    -1,    -1,    -1,
      62,    63,    64,    65,    66,    67,    68,    69,    70,    71,
      -1,    -1,    -1,    -1,    76,    77,    78,    -1,    80,    81,
      82,    83,    84,    85,    86,    -1,    88,    89,    -1,    -1,
      92,    93,    94,    95,    96,    97,    98,    99,   100,   101,
     102,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   117,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   129,     1,   131,
       3,     4,   134,   135,    -1,     8,     9,    10,   140,   141,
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
      -1,    -1,    -1,    -1,   117,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   129,     1,   131,     3,
       4,   134,   135,    -1,     8,     9,    10,   140,   141,    -1,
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
      -1,    -1,    -1,   117,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   129,     1,   131,     3,     4,
     134,   135,    -1,     8,     9,    10,   140,   141,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    -1,    -1,    -1,    43,    44,
      -1,    -1,    -1,    -1,    49,    50,    51,    52,    53,    -1,
      -1,    -1,    57,    -1,    -1,    -1,    61,    62,    63,    64,
      65,    66,    67,    68,    69,    70,    71,    -1,    -1,    -1,
      -1,    76,    77,    78,    -1,    80,    81,    82,    83,    84,
      85,    86,    -1,    88,    89,    -1,    -1,    92,    93,    94,
      95,    96,    97,    98,    99,   100,   101,   102,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   117,    -1,     1,    -1,     3,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   129,    -1,   131,    -1,    -1,   134,
     135,    -1,    -1,    -1,    -1,   140,   141,    24,    25,    26,
      27,    28,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    48,    49,    50,    51,    52,    53,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    69,    70,    71,    -1,     1,    -1,     3,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    85,    86,
      -1,    88,    89,    -1,    -1,    -1,    -1,    -1,    -1,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    48,    49,    50,    51,    52,    53,    -1,
      -1,    -1,    -1,    -1,   131,    -1,    -1,    -1,   135,    -1,
      -1,    -1,    -1,   140,    69,    70,    71,    -1,    -1,    -1,
       3,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      85,    86,    -1,    88,    89,    -1,    -1,    -1,    -1,    -1,
      -1,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    48,    49,    50,    51,    52,
      53,    -1,    -1,    -1,    -1,    -1,   131,    -1,    -1,    -1,
     135,    -1,    -1,    -1,    -1,   140,    69,    70,    71,    -1,
      -1,    -1,    -1,    -1,     3,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    85,    86,    13,    88,    89,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    24,    25,    26,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    48,
      49,    50,    51,    52,    53,    -1,    -1,    -1,   131,    -1,
      -1,    -1,   135,    -1,    -1,    -1,    -1,   140,   141,    -1,
      69,    70,    71,    -1,    -1,    -1,     3,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    85,    86,    -1,    88,
      89,    -1,    -1,    -1,    -1,    -1,    -1,    24,    25,    26,
      27,    28,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    48,    49,    50,    51,    52,    53,    -1,    -1,    -1,
      -1,    -1,   131,    -1,    -1,    -1,   135,    -1,    -1,    -1,
      -1,   140,    69,    70,    71,    -1,    -1,    -1,     3,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    85,    86,
      -1,    88,    89,    -1,    -1,    -1,    -1,    -1,    -1,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    48,    49,    50,    51,    52,    53,    -1,
      -1,    -1,    -1,    -1,   131,    -1,    -1,   134,   135,    -1,
      -1,    -1,    -1,   140,    69,    70,    71,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      85,    86,     4,    88,    89,    -1,     8,     9,    10,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    23,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    43,    44,    -1,    46,    -1,   131,    -1,    -1,    -1,
     135,    -1,    -1,    -1,    -1,   140,    -1,    -1,    -1,    -1,
      62,    63,    64,    65,    66,    67,    68,    -1,    -1,    -1,
      72,    73,    74,    -1,    76,    77,    78,    -1,    80,    81,
      82,    83,    84,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      92,    -1,    -1,    -1,    96,    97,    98,    99,   100,   101,
     102,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   117,     1,    -1,     3,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   129,    -1,    -1,
      -1,    -1,   134,    -1,    -1,    -1,    -1,    -1,   140,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    49,    50,    51,    52,    53,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    69,    70,    71,     3,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      85,    -1,    -1,    88,    89,    -1,    -1,    -1,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    49,    50,    51,    52,    53,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   131,    -1,    -1,    -1,
     135,    -1,    -1,    69,    70,    71,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    85,
      86,    -1,    88,    89,    -1,    -1,     3,    -1,    -1,     6,
       7,    -1,    -1,    -1,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,    -1,    24,    25,    26,
      27,    28,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    40,    -1,   131,    -1,    -1,    -1,   135,
     136,    48,    49,    50,    51,    52,    53,    -1,    55,    56,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    69,    70,    71,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    85,    -1,
      87,    88,    89,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   112,    -1,    -1,   115,     3,
      -1,    -1,    -1,   120,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   131,    -1,    -1,    -1,   135,    -1,
      24,    25,    26,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    48,    49,    50,    51,    52,    53,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    69,    70,    71,     3,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    85,    86,    -1,    88,    89,    -1,    -1,    -1,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    49,    50,    51,    52,    53,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   131,    -1,    -1,
      -1,   135,    -1,    -1,    69,    70,    71,     3,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      85,    86,    -1,    88,    89,    -1,    -1,    -1,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    49,    50,    51,    52,    53,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   131,    -1,    -1,    -1,
     135,    -1,    -1,    69,    70,    71,     3,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    85,
      -1,    -1,    88,    89,    -1,    -1,    -1,    24,    25,    26,
      27,    28,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    49,    50,    51,    52,    53,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   131,    -1,    -1,    -1,   135,
      -1,    -1,    69,    70,    71,     3,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    85,    86,
      -1,    88,    89,    -1,    -1,    -1,    24,    25,    26,    27,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    49,    50,    51,    52,    53,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   131,    -1,    -1,    -1,   135,    -1,
      -1,    69,    70,    71,     3,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    85,    -1,    -1,
      88,    89,    -1,    -1,    -1,    24,    25,    26,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    -1,    -1,    -1,    -1,     4,    -1,    -1,    -1,     8,
       9,    10,    -1,    52,    53,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   131,    23,    -1,    -1,   135,    -1,    -1,
      69,    70,    71,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    43,    44,    85,    46,    -1,    88,
      89,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    62,    63,    64,    -1,    66,    67,    68,
      -1,    -1,    -1,    72,    73,    74,    -1,    76,    77,    78,
      -1,    80,    81,    82,    83,    84,    -1,    -1,    -1,    -1,
      -1,    -1,   131,    92,    -1,    -1,   135,    96,    97,    98,
      99,   100,   101,   102,     4,    -1,    -1,    -1,     8,     9,
      10,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   117,    -1,
      -1,    -1,    -1,    23,    -1,    -1,    -1,    -1,    -1,    -1,
     129,    -1,    -1,    -1,    -1,   134,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    43,    44,    -1,    46,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    59,    -1,    -1,    -1,
      -1,    -1,    62,    63,    64,    -1,    66,    67,    68,    -1,
      -1,    -1,    72,    73,    74,    -1,    76,    77,    78,    -1,
      80,    81,    82,    83,    84,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    92,    -1,    -1,    -1,    96,    97,    98,    99,
     100,   101,   102,    59,   107,   108,   109,   110,   111,    -1,
      -1,    -1,    -1,    -1,    -1,   118,   119,   117,   121,   122,
     123,   124,   125,    -1,   127,   128,    -1,    -1,    -1,   129,
      -1,    -1,    -1,    -1,   134,    -1,    -1,    -1,    -1,   142,
     143,   144,   145,   146,   147,   148,   149,   150,   151,   152,
     153,   107,   108,   109,   110,   111,    59,    -1,    -1,    -1,
      -1,    -1,   118,   119,    -1,   121,   122,   123,   124,   125,
      -1,   127,   128,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   142,   143,   144,   145,
     146,   147,   148,   149,   150,   151,   152,   153,    -1,    -1,
      -1,    -1,    -1,    -1,   107,   108,   109,   110,   111,    -1,
      -1,    -1,    -1,    -1,    -1,   118,   119,    -1,   121,   122,
     123,   124,   125,    75,   127,   128,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   142,
     143,   144,   145,   146,   147,   148,   149,   150,   151,   152,
     153,    -1,    -1,    -1,    -1,   107,   108,   109,   110,   111,
      -1,    -1,    -1,    -1,    -1,    -1,   118,   119,    -1,   121,
     122,   123,   124,   125,    -1,   127,   128,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     142,   143,   144,   145,   146,   147,   148,   149,   150,   151,
     152,   153
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int16 yystos[] =
{
       0,   137,   138,   139,   160,   161,     1,     3,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    48,    49,    50,    51,    52,    53,
      69,    70,    71,    85,    86,    88,    89,   131,   135,   140,
     202,   218,   270,   271,   272,   293,   294,   296,   297,   298,
     299,   303,   304,   305,   346,   347,   363,   366,   368,     1,
     272,     1,    40,     0,     1,     4,     8,     9,    10,    23,
      43,    44,    57,    62,    63,    64,    65,    66,    67,    68,
      76,    77,    78,    80,    81,    82,    83,    84,    92,    93,
      94,    95,    96,    97,    98,    99,   100,   101,   102,   117,
     129,   134,   140,   141,   162,   163,   164,   166,   167,   168,
     169,   172,   173,   175,   176,   177,   178,   179,   180,   183,
     184,   185,   188,   190,   195,   196,   197,   198,   201,   211,
     220,   223,   224,   225,   226,   227,   233,   234,   243,   244,
     247,   258,   259,   265,   266,   267,    52,    70,    48,   336,
     298,   336,    40,   293,   158,   103,   362,   270,   366,    40,
      48,    54,    58,   116,   135,   143,   146,   151,   155,   276,
     278,   280,   282,   283,   284,   285,   286,   288,   366,     0,
      86,   294,   297,   366,    48,   278,    83,   293,   131,   304,
     366,   362,    86,   133,   158,   367,     0,   268,   269,   272,
     136,    40,     6,   117,   372,    40,   375,     1,   293,   295,
     296,   363,   366,   375,    40,   182,    40,    40,    40,    40,
      69,    71,    93,   242,   245,   246,   366,   368,    45,   363,
     366,    40,     4,    45,    40,     4,   372,    40,   194,   295,
     192,   193,   194,    40,    40,   372,    40,   103,   375,    40,
     143,   146,   280,   282,   285,   286,   366,    42,    43,   202,
     218,   293,   295,   347,   366,    44,   267,   300,   134,   135,
     368,   369,     7,    11,    12,    13,    14,    15,    16,    17,
      18,    19,    20,    21,    22,    40,    55,    56,    87,    91,
     112,   115,   118,   120,   146,   149,   150,   151,   155,   156,
     272,   273,   274,   275,   295,   296,   319,   321,   327,   330,
     331,   332,   334,   366,   372,   373,    40,   143,   146,   268,
     283,   284,   285,   366,   278,    45,   105,   106,   306,   307,
     308,   309,   319,   331,   366,    59,   319,   295,     3,    40,
      48,   155,   281,   284,   336,   366,    48,   281,   284,   336,
     293,   366,   276,    40,    58,   277,    40,    48,    58,    48,
     143,   146,   151,   281,   284,   336,   366,   281,   284,   276,
     132,   293,   293,    86,   158,   293,   368,   135,   369,    41,
      42,   140,   141,   307,   363,   364,   372,     6,    45,   364,
     376,   377,   364,     0,    43,    40,   280,   282,    54,    52,
      53,    70,   348,   349,   363,   363,   364,    13,   189,   268,
     268,   366,   366,   366,   136,    48,    54,   158,   249,    54,
      45,   363,   191,   376,   268,    45,   146,   279,   280,   282,
     285,   288,    43,    42,   364,   365,   170,   171,   372,   268,
     134,   239,   240,   241,   272,   346,   372,   143,   146,   285,
     363,   366,   376,    40,    48,    48,   281,   364,    40,    48,
     143,   146,   281,   366,   132,   242,   366,   280,   310,   363,
      40,   280,    75,   337,   338,   366,    86,   372,   301,   363,
     362,   367,    48,   319,   330,   333,    40,    48,   295,   330,
      40,    40,    40,   328,   366,   319,   362,   319,   319,   319,
     319,   319,   319,   104,    42,    40,    45,   113,   320,   107,
     108,   109,   110,   111,   118,   119,   121,   122,   123,   124,
     125,   127,   128,   142,   143,   144,   145,   146,   147,   148,
     149,   150,   151,   152,   153,    40,    47,   126,    48,    47,
     126,     7,     6,     7,   143,   146,   285,   366,   282,   366,
     282,    41,    41,   143,   146,   282,   366,   132,    58,    59,
     285,   286,   288,   366,    40,   143,   146,   285,   366,   281,
     366,    40,    58,   281,    40,   277,   268,    59,   319,   276,
     268,    59,   319,   281,    48,   281,   284,   336,    48,   281,
     284,   336,   293,   277,   132,    48,   143,   146,   281,   284,
     285,   287,   293,   293,   369,   362,   367,     0,   141,   268,
      42,    41,   199,    54,    41,    42,   276,    40,   306,   366,
      41,    54,    42,   187,    42,    41,    41,    43,    48,    43,
     295,   295,   161,   366,   248,    41,    41,    41,   192,    40,
     146,   194,    41,    41,    42,    45,    41,   103,   104,    42,
     276,    60,   146,   132,    41,   143,   146,   285,   366,    43,
     268,    48,    48,   281,   132,   146,   293,    54,    79,    87,
      88,    89,    91,   143,   146,   291,   292,   293,   351,   355,
     356,   357,    75,   219,   268,   366,   356,   357,   339,    45,
      43,    89,   354,   280,     1,   302,   319,   362,   142,   143,
     144,   145,   146,   147,   148,   149,   150,   151,   335,    41,
      42,   104,   143,   146,   151,   285,   103,    41,    42,    40,
     268,    45,   329,    41,   320,   275,    48,   319,    48,   319,
     319,   319,   319,   319,    48,   319,    48,   319,    48,   319,
      48,   319,   319,   319,   319,    48,   319,    48,   319,    48,
     319,    48,   319,    48,   319,    48,   319,    48,   319,    48,
     319,    48,   319,    48,   319,    48,   319,    48,   319,     3,
       3,     3,     3,   146,   366,   132,    41,    41,   293,    87,
     289,   290,   291,   282,    41,   293,   132,   280,   282,   283,
     285,   293,   366,   366,   132,   268,   281,   281,   146,   281,
     366,    41,   132,   268,    59,   319,   268,   276,    41,    59,
      41,    59,   281,   281,   277,   276,    48,   143,   146,   281,
     284,   287,   293,   281,    48,    48,   281,   146,   146,   281,
     284,   285,   367,   268,   268,     4,    45,   372,   161,   170,
     332,   372,   378,   364,    43,   268,    43,    45,     4,   181,
     372,   364,   372,   378,    41,   272,   280,    45,   279,    46,
      43,   161,   265,   192,    40,    46,   268,   131,   135,   363,
     370,    43,   376,   272,     4,    43,    45,   130,   186,   372,
     374,   239,    91,   353,   241,   174,   293,   280,   372,   146,
     132,    41,   146,     1,    58,   213,   306,    40,    40,   351,
      89,    88,    22,    40,   322,   323,   324,   325,   327,   366,
     355,   292,    54,    91,    43,    45,   126,   297,    43,    45,
      41,    54,    75,   114,   206,   276,    77,   340,   341,   350,
     230,   337,   357,    41,   319,   319,   319,    48,   319,    41,
      41,   293,    41,   143,   146,    48,   319,   319,   363,    41,
      40,    75,   293,    41,    40,   290,    41,    41,    41,   293,
      41,   366,   280,   283,   132,   132,   146,   293,    41,    41,
      41,   293,   281,    41,   293,   280,   282,   283,   293,    41,
      59,    41,   356,   289,   276,   281,    48,    48,   281,   281,
     281,   281,   146,    46,    54,    41,   165,    54,    42,   187,
     186,   280,   357,    43,    46,   295,   363,    43,    54,   374,
     268,    41,   158,   133,   158,   371,   103,    41,    46,    40,
     104,   322,    92,   235,   161,   357,    43,   293,    43,   103,
     214,    43,   268,   319,   326,   142,   143,   307,   322,   209,
     295,   222,    40,    54,   126,   355,   357,   358,     1,   319,
     207,     1,    42,    43,    45,   203,    42,    72,    73,    74,
     342,   345,     1,    43,    65,    72,    73,    74,   140,   166,
     167,   168,   169,   172,   173,   177,   180,   183,   185,   188,
     190,   195,   196,   197,   198,   227,   233,   234,   244,   250,
     251,   252,   253,   255,   256,   257,   258,   260,   261,   263,
     265,    45,    43,    45,   126,    41,    41,    41,   319,   319,
     319,    41,    41,    41,    41,    41,   319,   319,    41,   132,
      41,    41,   293,   146,   293,    41,    41,    41,    41,   293,
      41,   280,   283,   281,   281,   170,   378,   291,   250,   372,
     378,    41,   357,    43,   280,    43,   194,    41,   291,   135,
     363,   363,   135,   363,   273,     4,    45,   268,    71,   347,
     200,    44,    90,   134,   201,   211,   225,   227,   233,   234,
     236,   237,   255,   257,   265,    61,    43,   353,    41,    41,
     324,   325,    43,   351,   352,   143,   146,   210,   284,   285,
     168,   311,   312,   314,   315,   268,   306,   295,    54,    75,
     359,    43,   208,   204,   341,   298,   344,   366,   343,    45,
      75,    75,    75,   252,    46,   140,   253,   141,    32,    34,
     136,   155,   264,   295,   303,   366,   228,   209,   319,   319,
      41,    41,    41,    41,   276,    46,   187,    43,   280,   186,
      43,    43,   371,   371,   104,    41,   276,   366,   366,   366,
     103,    40,    45,   215,   351,   206,   143,   146,   284,   311,
     140,   316,   317,   363,    46,    42,   140,   141,    41,    43,
     353,   307,   360,   361,   366,    43,    45,     1,   205,   319,
     280,   336,   350,   254,   231,   295,   368,    75,    40,    43,
     250,   352,    43,   357,    43,    43,   276,    54,    54,   239,
     268,    40,    43,   216,   203,   317,   312,    54,   221,   141,
     314,    42,    43,    45,    43,    43,    42,    48,    40,    45,
      41,   357,   344,   250,    43,   232,   280,    40,   143,   146,
     285,    40,   319,   268,    46,   206,    43,   295,   238,   104,
      41,   217,   311,   313,    43,   280,   314,   314,   361,   206,
     336,    46,   357,   268,    40,    40,    40,   146,   268,    43,
      41,   229,   203,   279,    43,   353,    83,   212,    43,   318,
     319,   357,    48,   203,   206,    41,   268,   268,   268,    40,
      41,   358,   232,    43,   357,   206,   203,   262,   357,    41,
      41,    41,   268,   262,   126,   215,   203,    43,    45,    54,
     262,   262,   262,    41,   295,   216,   306,   262,   353,    43,
     215,   216
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int16 yyr1[] =
{
       0,   159,   160,   160,   160,   160,   160,   160,   160,   161,
     161,   161,   161,   162,   162,   162,   162,   162,   162,   162,
     163,   163,   163,   163,   163,   163,   163,   163,   163,   163,
     163,   163,   163,   163,   163,   163,   163,   163,   163,   165,
     164,   166,   167,   168,   168,   168,   168,   168,   169,   169,
     170,   171,   171,   172,   172,   172,   174,   173,   175,   175,
     176,   176,   177,   177,   177,   177,   178,   179,   179,   180,
     180,   181,   181,   182,   182,   183,   183,   183,   184,   184,
     185,   185,   185,   185,   186,   186,   186,   187,   187,   188,
     189,   189,   190,   190,   190,   191,   192,   193,   193,   194,
     194,   194,   195,   196,   197,   198,   198,   198,   198,   199,
     198,   198,   198,   200,   198,   198,   201,   201,   201,   201,
     201,   201,   201,   201,   201,   201,   201,   202,   202,   202,
     202,   203,   204,   203,   203,   203,   205,   205,   206,   207,
     208,   206,   206,   209,   209,   210,   210,   210,   210,   210,
     210,   210,   211,   211,   211,   212,   212,   213,   214,   214,
     215,   216,   217,   216,   218,   218,   218,   219,   219,   220,
     221,   222,   223,   223,   224,   225,   226,   226,   226,   226,
     226,   226,   228,   229,   227,   230,   231,   227,   232,   232,
     233,   235,   234,   234,   234,   236,   236,   236,   236,   236,
     236,   236,   236,   236,   238,   237,   239,   239,   240,   240,
     241,   241,   241,   241,   242,   242,   242,   242,   242,   243,
     243,   244,   244,   244,   245,   246,   248,   247,   249,   247,
     247,   250,   250,   250,   250,   250,   251,   251,   252,   252,
     252,   252,   252,   252,   252,   252,   252,   252,   252,   252,
     252,   252,   252,   252,   252,   252,   252,   253,   253,   253,
     254,   253,   255,   256,   257,   257,   257,   257,   257,   258,
     259,   260,   260,   260,   261,   261,   261,   261,   261,   261,
     261,   261,   261,   261,   262,   262,   262,   263,   264,   264,
     264,   264,   265,   265,   266,   266,   267,   267,   267,   267,
     267,   267,   267,   267,   267,   268,   269,   269,   269,   269,
     269,   269,   269,   270,   270,   270,   270,   271,   271,   271,
     271,   271,   272,   272,   273,   273,   274,   274,   275,   275,
     275,   276,   276,   276,   276,   276,   276,   277,   278,   278,
     278,   278,   278,   278,   278,   279,   279,   279,   279,   280,
     280,   280,   280,   280,   280,   280,   280,   280,   280,   280,
     280,   280,   280,   280,   280,   280,   280,   280,   280,   280,
     280,   280,   280,   281,   281,   281,   281,   281,   281,   281,
     281,   281,   281,   281,   281,   281,   281,   281,   281,   281,
     282,   282,   282,   282,   282,   282,   282,   282,   282,   282,
     282,   282,   282,   282,   282,   282,   282,   283,   283,   283,
     283,   283,   283,   283,   283,   283,   283,   283,   283,   283,
     283,   283,   284,   284,   284,   284,   284,   284,   284,   284,
     284,   285,   285,   285,   285,   286,   286,   287,   287,   287,
     287,   287,   288,   288,   288,   288,   288,   288,   288,   288,
     289,   289,   289,   290,   290,   291,   291,   291,   292,   292,
     293,   293,   294,   294,   294,   295,   296,   296,   296,   296,
     296,   296,   297,   297,   297,   297,   297,   297,   297,   297,
     298,   298,   298,   300,   301,   299,   302,   302,   303,   304,
     304,   305,   305,   305,   305,   305,   305,   305,   305,   305,
     305,   305,   305,   305,   305,   306,   306,   307,   307,   308,
     309,   310,   310,   311,   311,   312,   312,   313,   313,   314,
     314,   314,   314,   314,   314,   314,   315,   316,   316,   317,
     317,   318,   319,   319,   320,   320,   321,   321,   321,   321,
     321,   321,   321,   321,   321,   321,   322,   323,   323,   324,
     324,   325,   326,   325,   325,   325,   327,   328,   328,   329,
     330,   330,   330,   330,   330,   330,   330,   330,   330,   330,
     330,   331,   331,   331,   331,   331,   331,   331,   331,   331,
     331,   331,   331,   331,   331,   331,   332,   332,   332,   332,
     332,   332,   332,   332,   332,   332,   333,   333,   334,   334,
     334,   334,   334,   334,   334,   334,   334,   334,   334,   334,
     334,   334,   334,   334,   334,   334,   334,   334,   334,   334,
     334,   334,   334,   334,   334,   334,   334,   334,   334,   334,
     334,   334,   334,   334,   334,   334,   334,   334,   334,   334,
     334,   334,   334,   334,   334,   334,   334,   334,   334,   334,
     335,   335,   335,   335,   335,   335,   335,   335,   335,   335,
     336,   336,   337,   339,   338,   338,   340,   340,   342,   341,
     343,   341,   344,   344,   345,   345,   345,   346,   346,   347,
     347,   347,   348,   348,   348,   349,   349,   350,   350,   351,
     351,   351,   351,   352,   352,   353,   353,   354,   354,   355,
     355,   355,   355,   355,   355,   356,   356,   356,   357,   357,
     357,   357,   358,   358,   358,   358,   358,   358,   359,   359,
     360,   360,   360,   360,   361,   361,   362,   363,   363,   363,
     364,   364,   364,   365,   365,   366,   366,   366,   366,   366,
     366,   366,   366,   367,   367,   367,   367,   367,   368,   368,
     369,   369,   369,   370,   370,   370,   370,   370,   370,   371,
     371,   371,   371,   372,   372,   373,   373,   373,   373,   374,
     374,   374,   375,   375,   376,   377,   377,   377,   377,   377,
     377,   378,   378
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
       3,     1,     0,     6,     1,     1,     2,     1,     1,     0,
       0,     4,     2,     1,     2,     1,     2,     2,     1,     1,
       1,     2,    14,    17,     9,     1,     0,     1,     1,     0,
       1,     1,     0,     3,     1,     2,     2,     2,     0,     5,
       0,     0,    10,    13,     6,     9,     1,     1,     1,     1,
       1,     1,     0,     0,    11,     0,     0,     9,     1,     4,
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
       1,     1,     1,     1,     1,     1,     1,     2,     2,     3,
       4,     4,     0,     2,     2,     3,     1,     1,     2,     3,
       3,     4,     1,     2,     1,     0,     1,     3,     1,     1,
       2,     2,     2,     3,     3,     2,     0,     4,     2,     2,
       1,     3,     4,     5,     4,     1,     1,     5,     0,     2,
       3,     3,     1,     2,     2,     2,     3,     4,     4,     5,
       5,     4,     3,     4,     4,     3,     3,     4,     5,     6,
       6,     5,     5,     1,     2,     3,     4,     5,     6,     4,
       5,     4,     5,     5,     6,     5,     6,     3,     4,     4,
       1,     2,     4,     5,     6,     4,     5,     5,     4,     5,
       6,     5,     6,     3,     4,     4,     5,     2,     2,     3,
       3,     3,     3,     1,     2,     2,     2,     2,     2,     3,
       3,     4,     3,     4,     2,     3,     3,     4,     5,     3,
       4,     3,     2,     2,     1,     3,     4,     1,     2,     2,
       2,     3,     1,     2,     3,     4,     3,     4,     1,     2,
       1,     1,     2,     1,     4,     1,     2,     1,     1,     1,
       1,     2,     1,     1,     1,     1,     2,     1,     2,     2,
       3,     2,     1,     1,     1,     2,     1,     2,     1,     2,
       1,     4,     5,     0,     0,     5,     2,     1,     1,     1,
       2,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     0,     1,     2,     1,     0,     1,     0,     1,
       2,     2,     3,     4,     4,     1,     3,     1,     2,     1,
       4,     1,     1,     1,     1,     1,     3,     3,     3,     3,
       2,     1,     3,     4,     2,     2,     1,     1,     3,     1,
       3,     1,     0,     2,     1,     1,     3,     3,     0,     1,
       1,     1,     1,     1,     1,     1,     2,     2,     2,     5,
       2,     1,     1,     1,     2,     2,     3,     3,     4,     5,
       5,     5,     6,     6,     2,     2,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     5,     5,     3,
       3,     3,     3,     5,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     5,     5,
       3,     3,     3,     3,     3,     5,     2,     2,     2,     2,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     0,     1,     0,     3,     0,     1,     3,     0,     4,
       0,     6,     1,     1,     1,     1,     1,     2,     2,     1,
       1,     1,     1,     1,     1,     1,     0,     1,     0,     1,
       1,     2,     2,     1,     0,     2,     0,     1,     0,     4,
       1,     1,     5,     2,     4,     1,     1,     2,     1,     3,
       2,     0,     3,     3,     4,     4,     3,     4,     2,     0,
       1,     3,     2,     4,     2,     2,     3,     1,     1,     1,
       1,     1,     1,     1,     0,     2,     4,     1,     3,     1,
       2,     3,     4,     3,     2,     2,     3,     2,     1,     2,
       1,     2,     3,     2,     4,     1,     3,     1,     3,     3,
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
#line 3841 "CParse/parser.y"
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
#line 7944 "CParse/parser.c"
    break;

  case 3: /* program: PARSETYPE parm END  */
#line 3853 "CParse/parser.y"
                                    {
                 top = Copy(Getattr((yyvsp[-1].p),"type"));
		 Delete((yyvsp[-1].p));
               }
#line 7953 "CParse/parser.c"
    break;

  case 4: /* program: PARSETYPE error  */
#line 3857 "CParse/parser.y"
                                 {
                 top = 0;
               }
#line 7961 "CParse/parser.c"
    break;

  case 5: /* program: PARSEPARM parm END  */
#line 3860 "CParse/parser.y"
                                    {
                 top = (yyvsp[-1].p);
               }
#line 7969 "CParse/parser.c"
    break;

  case 6: /* program: PARSEPARM error  */
#line 3863 "CParse/parser.y"
                                 {
                 top = 0;
               }
#line 7977 "CParse/parser.c"
    break;

  case 7: /* program: PARSEPARMS LPAREN parms RPAREN END  */
#line 3866 "CParse/parser.y"
                                                    {
                 top = (yyvsp[-2].pl);
               }
#line 7985 "CParse/parser.c"
    break;

  case 8: /* program: PARSEPARMS error  */
#line 3869 "CParse/parser.y"
                                  {
                 top = 0;
               }
#line 7993 "CParse/parser.c"
    break;

  case 9: /* interface: interface declaration  */
#line 3874 "CParse/parser.y"
                                           {  
                   /* add declaration to end of linked list (the declaration isn't always a single declaration, sometimes it is a linked list itself) */
                   if (currentDeclComment != NULL) {
		     set_comment((yyvsp[0].node), currentDeclComment);
		     currentDeclComment = NULL;
                   }                                      
                   appendChild((yyvsp[-1].node),(yyvsp[0].node));
                   (yyval.node) = (yyvsp[-1].node);
               }
#line 8007 "CParse/parser.c"
    break;

  case 10: /* interface: interface DOXYGENSTRING  */
#line 3883 "CParse/parser.y"
                                             {
		   Delete(currentDeclComment);
                   currentDeclComment = (yyvsp[0].str); 
                   (yyval.node) = (yyvsp[-1].node);
               }
#line 8017 "CParse/parser.c"
    break;

  case 11: /* interface: interface DOXYGENPOSTSTRING  */
#line 3888 "CParse/parser.y"
                                                 {
                   Node *node = lastChild((yyvsp[-1].node));
                   if (node) {
                     set_comment(node, (yyvsp[0].str));
		   } else {
		     Delete((yyvsp[0].str));
		   }
                   (yyval.node) = (yyvsp[-1].node);
               }
#line 8031 "CParse/parser.c"
    break;

  case 12: /* interface: %empty  */
#line 3897 "CParse/parser.y"
                        {
                   (yyval.node) = new_node("top");
               }
#line 8039 "CParse/parser.c"
    break;

  case 16: /* declaration: SEMI  */
#line 3905 "CParse/parser.y"
                      { (yyval.node) = 0; }
#line 8045 "CParse/parser.c"
    break;

  case 17: /* declaration: error  */
#line 3906 "CParse/parser.y"
                       {
		  if (cparse_unknown_directive) {
		      Swig_error(cparse_file, cparse_line, "Unknown directive '%s'.\n", cparse_unknown_directive);
		  } else {
		      Swig_error(cparse_file, cparse_line, "Syntax error in input(1).\n");
		  }
		  Exit(EXIT_FAILURE);
               }
#line 8058 "CParse/parser.c"
    break;

  case 18: /* declaration: c_constructor_decl  */
#line 3915 "CParse/parser.y"
                                    { 
                  if ((yyval.node)) {
   		      add_symbols((yyval.node));
                  }
                  (yyval.node) = (yyvsp[0].node); 
	       }
#line 8069 "CParse/parser.c"
    break;

  case 19: /* declaration: error CONVERSIONOPERATOR  */
#line 3931 "CParse/parser.y"
                                          {
                  (yyval.node) = 0;
		  Delete((yyvsp[0].str));
                  skip_decl();
               }
#line 8079 "CParse/parser.c"
    break;

  case 39: /* $@1: %empty  */
#line 3967 "CParse/parser.y"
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
#line 8125 "CParse/parser.c"
    break;

  case 40: /* extend_directive: EXTEND options classkeyopt idcolon LBRACE $@1 cpp_members RBRACE  */
#line 4007 "CParse/parser.y"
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
#line 8167 "CParse/parser.c"
    break;

  case 41: /* apply_directive: APPLY typemap_parm LBRACE tm_list RBRACE  */
#line 4050 "CParse/parser.y"
                                                           {
                    (yyval.node) = new_node("apply");
                    Setattr((yyval.node),"pattern",Getattr((yyvsp[-3].p),"pattern"));
		    appendChild((yyval.node),(yyvsp[-1].p));
               }
#line 8177 "CParse/parser.c"
    break;

  case 42: /* clear_directive: CLEAR tm_list SEMI  */
#line 4060 "CParse/parser.y"
                                     {
		 (yyval.node) = new_node("clear");
		 appendChild((yyval.node),(yyvsp[-1].p));
               }
#line 8186 "CParse/parser.c"
    break;

  case 43: /* constant_directive: CONSTANT identifier EQUAL definetype SEMI  */
#line 4074 "CParse/parser.y"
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
#line 8221 "CParse/parser.c"
    break;

  case 44: /* constant_directive: CONSTANT type declarator def_args SEMI  */
#line 4104 "CParse/parser.y"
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
#line 8249 "CParse/parser.c"
    break;

  case 45: /* constant_directive: CONSTANT type direct_declarator LPAREN parms RPAREN cv_ref_qualifier def_args SEMI  */
#line 4129 "CParse/parser.y"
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
#line 8272 "CParse/parser.c"
    break;

  case 46: /* constant_directive: CONSTANT error SEMI  */
#line 4147 "CParse/parser.y"
                                     {
		 Swig_warning(WARN_PARSE_BAD_VALUE,cparse_file,cparse_line,"Bad constant value (ignored).\n");
		 (yyval.node) = 0;
	       }
#line 8281 "CParse/parser.c"
    break;

  case 47: /* constant_directive: CONSTANT error END  */
#line 4151 "CParse/parser.y"
                                    {
		 Swig_error(cparse_file,cparse_line,"Missing semicolon (';') after %%constant.\n");
		 Exit(EXIT_FAILURE);
	       }
#line 8290 "CParse/parser.c"
    break;

  case 48: /* echo_directive: ECHO HBLOCK  */
#line 4162 "CParse/parser.y"
                             {
		 char temp[64];
		 Replace((yyvsp[0].str),"$file",cparse_file, DOH_REPLACE_ANY);
		 snprintf(temp, sizeof(temp),"%d", cparse_line);
		 Replace((yyvsp[0].str),"$line",temp,DOH_REPLACE_ANY);
		 Printf(stderr,"%s\n", (yyvsp[0].str));
		 Delete((yyvsp[0].str));
                 (yyval.node) = 0;
	       }
#line 8304 "CParse/parser.c"
    break;

  case 49: /* echo_directive: ECHO string  */
#line 4171 "CParse/parser.y"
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
#line 8319 "CParse/parser.c"
    break;

  case 50: /* stringtype: string LBRACE parm RBRACE  */
#line 4184 "CParse/parser.y"
                                          {		 
                 (yyval.node) = NewHash();
                 Setattr((yyval.node),"value",(yyvsp[-3].str));
		 Setattr((yyval.node),"type",Getattr((yyvsp[-1].p),"type"));
               }
#line 8329 "CParse/parser.c"
    break;

  case 51: /* fname: string  */
#line 4191 "CParse/parser.y"
                       {
                 (yyval.node) = NewHash();
                 Setattr((yyval.node),"value",(yyvsp[0].str));
              }
#line 8338 "CParse/parser.c"
    break;

  case 53: /* fragment_directive: FRAGMENT LPAREN fname COMMA kwargs RPAREN HBLOCK  */
#line 4206 "CParse/parser.y"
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
#line 8353 "CParse/parser.c"
    break;

  case 54: /* fragment_directive: FRAGMENT LPAREN fname COMMA kwargs RPAREN LBRACE  */
#line 4216 "CParse/parser.y"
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
#line 8373 "CParse/parser.c"
    break;

  case 55: /* fragment_directive: FRAGMENT LPAREN fname RPAREN SEMI  */
#line 4231 "CParse/parser.y"
                                                     {
		   (yyval.node) = new_node("fragment");
		   Setattr((yyval.node),"value",Getattr((yyvsp[-2].node),"value"));
		   Setattr((yyval.node),"type",Getattr((yyvsp[-2].node),"type"));
		   Setattr((yyval.node),"emitonly","1");
		 }
#line 8384 "CParse/parser.c"
    break;

  case 56: /* @2: %empty  */
#line 4244 "CParse/parser.y"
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
#line 8399 "CParse/parser.c"
    break;

  case 57: /* include_directive: includetype options string BEGINFILE @2 interface ENDOFFILE  */
#line 4253 "CParse/parser.y"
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
#line 8454 "CParse/parser.c"
    break;

  case 58: /* includetype: INCLUDE  */
#line 4305 "CParse/parser.y"
                         { (yyval.includetype) = INCLUDE_INCLUDE; }
#line 8460 "CParse/parser.c"
    break;

  case 59: /* includetype: IMPORT  */
#line 4306 "CParse/parser.y"
                         { (yyval.includetype) = INCLUDE_IMPORT; ++import_mode;}
#line 8466 "CParse/parser.c"
    break;

  case 60: /* inline_directive: INLINE HBLOCK  */
#line 4313 "CParse/parser.y"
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
#line 8489 "CParse/parser.c"
    break;

  case 61: /* inline_directive: INLINE LBRACE  */
#line 4331 "CParse/parser.y"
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
#line 8516 "CParse/parser.c"
    break;

  case 62: /* insert_directive: HBLOCK  */
#line 4365 "CParse/parser.y"
                          {
                 (yyval.node) = new_node("insert");
		 Setattr((yyval.node),"code",(yyvsp[0].str));
		 Delete((yyvsp[0].str));
	       }
#line 8526 "CParse/parser.c"
    break;

  case 63: /* insert_directive: INSERT LPAREN idstring RPAREN string  */
#line 4370 "CParse/parser.y"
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
#line 8541 "CParse/parser.c"
    break;

  case 64: /* insert_directive: INSERT LPAREN idstring RPAREN HBLOCK  */
#line 4380 "CParse/parser.y"
                                                      {
		 (yyval.node) = new_node("insert");
		 Setattr((yyval.node),"section",(yyvsp[-2].id));
		 Setattr((yyval.node),"code",(yyvsp[0].str));
		 Delete((yyvsp[0].str));
               }
#line 8552 "CParse/parser.c"
    break;

  case 65: /* insert_directive: INSERT LPAREN idstring RPAREN LBRACE  */
#line 4386 "CParse/parser.y"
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
#line 8568 "CParse/parser.c"
    break;

  case 66: /* module_directive: MODULE options idstring  */
#line 4404 "CParse/parser.y"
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
#line 8609 "CParse/parser.c"
    break;

  case 67: /* native_directive: NATIVE LPAREN identifier RPAREN storage_class identifier SEMI  */
#line 4447 "CParse/parser.y"
                                                                                                  {
                 (yyval.node) = new_node("native");
		 Setattr((yyval.node),"name",(yyvsp[-4].id));
		 Setattr((yyval.node),"wrap:name",(yyvsp[-1].id));
		 Delete((yyvsp[-2].str));
	         add_symbols((yyval.node));
	       }
#line 8621 "CParse/parser.c"
    break;

  case 68: /* native_directive: NATIVE LPAREN identifier RPAREN storage_class type declarator SEMI  */
#line 4454 "CParse/parser.y"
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
#line 8644 "CParse/parser.c"
    break;

  case 69: /* pragma_directive: PRAGMA pragma_lang identifier EQUAL pragma_arg  */
#line 4481 "CParse/parser.y"
                                                                  {
                 (yyval.node) = new_node("pragma");
		 Setattr((yyval.node),"lang",(yyvsp[-3].id));
		 Setattr((yyval.node),"name",(yyvsp[-2].id));
		 Setattr((yyval.node),"value",(yyvsp[0].str));
	       }
#line 8655 "CParse/parser.c"
    break;

  case 70: /* pragma_directive: PRAGMA pragma_lang identifier  */
#line 4487 "CParse/parser.y"
                                              {
		(yyval.node) = new_node("pragma");
		Setattr((yyval.node),"lang",(yyvsp[-1].id));
		Setattr((yyval.node),"name",(yyvsp[0].id));
	      }
#line 8665 "CParse/parser.c"
    break;

  case 73: /* pragma_lang: LPAREN identifier RPAREN  */
#line 4498 "CParse/parser.y"
                                         { (yyval.id) = (yyvsp[-1].id); }
#line 8671 "CParse/parser.c"
    break;

  case 74: /* pragma_lang: %empty  */
#line 4499 "CParse/parser.y"
                       { (yyval.id) = "swig"; }
#line 8677 "CParse/parser.c"
    break;

  case 75: /* rename_directive: rename_namewarn declarator idstring SEMI  */
#line 4506 "CParse/parser.y"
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
#line 8728 "CParse/parser.c"
    break;

  case 76: /* rename_directive: rename_namewarn LPAREN kwargs RPAREN declarator cpp_const SEMI  */
#line 4552 "CParse/parser.y"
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
#line 8779 "CParse/parser.c"
    break;

  case 77: /* rename_directive: rename_namewarn LPAREN kwargs RPAREN string SEMI  */
#line 4598 "CParse/parser.y"
                                                                 {
		if ((yyvsp[-5].intvalue)) {
		  Swig_name_rename_add(Namespaceprefix,(yyvsp[-1].str),0,(yyvsp[-3].node),0);
		} else {
		  Swig_name_namewarn_add(Namespaceprefix,(yyvsp[-1].str),0,(yyvsp[-3].node));
		}
		(yyval.node) = 0;
		scanner_clear_rename();
              }
#line 8793 "CParse/parser.c"
    break;

  case 78: /* rename_namewarn: RENAME  */
#line 4609 "CParse/parser.y"
                         {
		    (yyval.intvalue) = 1;
                }
#line 8801 "CParse/parser.c"
    break;

  case 79: /* rename_namewarn: NAMEWARN  */
#line 4612 "CParse/parser.y"
                           {
                    (yyval.intvalue) = 0;
                }
#line 8809 "CParse/parser.c"
    break;

  case 80: /* feature_directive: FEATURE LPAREN idstring featattr RPAREN declarator cpp_const stringbracesemi  */
#line 4639 "CParse/parser.y"
                                                                                                 {
                    String *val = (yyvsp[0].str) ? NewString((yyvsp[0].str)) : NewString("1");
                    new_feature((yyvsp[-5].id), val, (yyvsp[-4].node), (yyvsp[-2].decl).id, (yyvsp[-2].decl).type, (yyvsp[-2].decl).parms, (yyvsp[-1].dtype).qualifier);
                    (yyval.node) = 0;
                    scanner_clear_rename();
                  }
#line 8820 "CParse/parser.c"
    break;

  case 81: /* feature_directive: FEATURE LPAREN idstring COMMA stringnum featattr RPAREN declarator cpp_const SEMI  */
#line 4645 "CParse/parser.y"
                                                                                                      {
                    String *val = Len((yyvsp[-5].str)) ? (yyvsp[-5].str) : 0;
                    new_feature((yyvsp[-7].id), val, (yyvsp[-4].node), (yyvsp[-2].decl).id, (yyvsp[-2].decl).type, (yyvsp[-2].decl).parms, (yyvsp[-1].dtype).qualifier);
                    (yyval.node) = 0;
                    scanner_clear_rename();
                  }
#line 8831 "CParse/parser.c"
    break;

  case 82: /* feature_directive: FEATURE LPAREN idstring featattr RPAREN stringbracesemi  */
#line 4653 "CParse/parser.y"
                                                                            {
                    String *val = (yyvsp[0].str) ? NewString((yyvsp[0].str)) : NewString("1");
                    new_feature((yyvsp[-3].id), val, (yyvsp[-2].node), 0, 0, 0, 0);
                    (yyval.node) = 0;
                    scanner_clear_rename();
                  }
#line 8842 "CParse/parser.c"
    break;

  case 83: /* feature_directive: FEATURE LPAREN idstring COMMA stringnum featattr RPAREN SEMI  */
#line 4659 "CParse/parser.y"
                                                                                 {
                    String *val = Len((yyvsp[-3].str)) ? (yyvsp[-3].str) : 0;
                    new_feature((yyvsp[-5].id), val, (yyvsp[-2].node), 0, 0, 0, 0);
                    (yyval.node) = 0;
                    scanner_clear_rename();
                  }
#line 8853 "CParse/parser.c"
    break;

  case 85: /* stringbracesemi: SEMI  */
#line 4668 "CParse/parser.y"
                       { (yyval.str) = 0; }
#line 8859 "CParse/parser.c"
    break;

  case 86: /* stringbracesemi: PARMS LPAREN parms RPAREN SEMI  */
#line 4669 "CParse/parser.y"
                                                 { (yyval.str) = (yyvsp[-2].pl); }
#line 8865 "CParse/parser.c"
    break;

  case 87: /* featattr: COMMA idstring EQUAL stringnum featattr  */
#line 4672 "CParse/parser.y"
                                                              {
		  (yyval.node) = NewHash();
		  Setattr((yyval.node),"name",(yyvsp[-3].id));
		  Setattr((yyval.node),"value",(yyvsp[-1].str));
		  if ((yyvsp[0].node)) set_nextSibling((yyval.node), (yyvsp[0].node));
		}
#line 8876 "CParse/parser.c"
    break;

  case 88: /* featattr: %empty  */
#line 4678 "CParse/parser.y"
                         {
		  (yyval.node) = 0;
		}
#line 8884 "CParse/parser.c"
    break;

  case 89: /* varargs_directive: VARARGS LPAREN varargs_parms RPAREN declarator cpp_const SEMI  */
#line 4685 "CParse/parser.y"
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
#line 8924 "CParse/parser.c"
    break;

  case 91: /* varargs_parms: NUM_INT COMMA parm  */
#line 4722 "CParse/parser.y"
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
#line 8953 "CParse/parser.c"
    break;

  case 92: /* typemap_directive: TYPEMAP LPAREN typemap_type RPAREN tm_list stringbrace  */
#line 4756 "CParse/parser.y"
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
#line 8977 "CParse/parser.c"
    break;

  case 93: /* typemap_directive: TYPEMAP LPAREN typemap_type RPAREN tm_list SEMI  */
#line 4775 "CParse/parser.y"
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
#line 8992 "CParse/parser.c"
    break;

  case 94: /* typemap_directive: TYPEMAP LPAREN typemap_type RPAREN tm_list EQUAL typemap_parm SEMI  */
#line 4785 "CParse/parser.y"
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
#line 9008 "CParse/parser.c"
    break;

  case 95: /* typemap_type: kwargs  */
#line 4800 "CParse/parser.y"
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
#line 9033 "CParse/parser.c"
    break;

  case 96: /* tm_list: tm_list_builder  */
#line 4822 "CParse/parser.y"
                                 {
		 (yyval.p) = (yyvsp[0].pbuilder).parms;
	       }
#line 9041 "CParse/parser.c"
    break;

  case 97: /* tm_list_builder: typemap_parm  */
#line 4827 "CParse/parser.y"
                              {
                 (yyval.pbuilder).parms = (yyval.pbuilder).last = (yyvsp[0].p);
	       }
#line 9049 "CParse/parser.c"
    break;

  case 98: /* tm_list_builder: tm_list_builder COMMA typemap_parm  */
#line 4830 "CParse/parser.y"
                                                        {
		 // Build a linked list in the order specified, but avoiding
		 // a right recursion rule because "Right recursion uses up
		 // space on the Bison stack in proportion to the number of
		 // elements in the sequence".
		 set_nextSibling((yyvsp[-2].pbuilder).last, (yyvsp[0].p));
		 (yyval.pbuilder).parms = (yyvsp[-2].pbuilder).parms;
		 (yyval.pbuilder).last = (yyvsp[0].p);
	       }
#line 9063 "CParse/parser.c"
    break;

  case 99: /* typemap_parm: type plain_declarator  */
#line 4841 "CParse/parser.y"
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
#line 9080 "CParse/parser.c"
    break;

  case 100: /* typemap_parm: LPAREN parms RPAREN  */
#line 4853 "CParse/parser.y"
                                     {
                  (yyval.p) = new_node("typemapitem");
		  Setattr((yyval.p),"pattern",(yyvsp[-1].pl));
		  /*		  Setattr($$,"multitype",$parms); */
               }
#line 9090 "CParse/parser.c"
    break;

  case 101: /* typemap_parm: LPAREN parms RPAREN LPAREN parms RPAREN  */
#line 4858 "CParse/parser.y"
                                                                      {
		 (yyval.p) = new_node("typemapitem");
		 Setattr((yyval.p),"pattern", (yyvsp[-4].pl));
		 /*                 Setattr($$,"multitype",$in); */
		 Setattr((yyval.p),"parms",(yyvsp[-1].pl));
               }
#line 9101 "CParse/parser.c"
    break;

  case 102: /* types_directive: TYPES LPAREN parms RPAREN stringbracesemi  */
#line 4871 "CParse/parser.y"
                                                            {
                   (yyval.node) = new_node("types");
		   Setattr((yyval.node),"parms",(yyvsp[-2].pl));
                   if ((yyvsp[0].str))
		     Setattr((yyval.node),"convcode",NewString((yyvsp[0].str)));
               }
#line 9112 "CParse/parser.c"
    break;

  case 103: /* template_directive: SWIGTEMPLATE LPAREN idstringopt RPAREN idcolonnt LESSTHAN valparms GREATERTHAN SEMI  */
#line 4883 "CParse/parser.y"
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
#line 9399 "CParse/parser.c"
    break;

  case 104: /* warn_directive: WARN string  */
#line 5171 "CParse/parser.y"
                             {
		  Swig_warning(0,cparse_file, cparse_line,"%s\n", (yyvsp[0].str));
		  (yyval.node) = 0;
               }
#line 9408 "CParse/parser.c"
    break;

  case 105: /* c_declaration: c_decl  */
#line 5181 "CParse/parser.y"
                         {
                    (yyval.node) = (yyvsp[0].node); 
                    if ((yyval.node)) {
   		      add_symbols((yyval.node));
                      default_arguments((yyval.node));
   	            }
                }
#line 9420 "CParse/parser.c"
    break;

  case 109: /* $@3: %empty  */
#line 5194 "CParse/parser.y"
                                       {
		  if (Strcmp((yyvsp[-1].str),"C") == 0) {
		    cparse_externc = 1;
		  }
		}
#line 9430 "CParse/parser.c"
    break;

  case 110: /* c_declaration: EXTERN string LBRACE $@3 interface RBRACE  */
#line 5198 "CParse/parser.y"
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
#line 9474 "CParse/parser.c"
    break;

  case 111: /* c_declaration: cpp_lambda_decl  */
#line 5237 "CParse/parser.y"
                                  {
		  (yyval.node) = (yyvsp[0].node);
		  SWIG_WARN_NODE_BEGIN((yyval.node));
		  Swig_warning(WARN_CPP11_LAMBDA, cparse_file, cparse_line, "Lambda expressions and closures are not fully supported yet.\n");
		  SWIG_WARN_NODE_END((yyval.node));
		}
#line 9485 "CParse/parser.c"
    break;

  case 112: /* c_declaration: USING idcolon EQUAL type plain_declarator SEMI  */
#line 5243 "CParse/parser.y"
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
#line 9509 "CParse/parser.c"
    break;

  case 113: /* $@4: %empty  */
#line 5262 "CParse/parser.y"
                                                                                         {
		  template_parameters = (yyvsp[-3].tparms);     /* swig4ada: as in 'cpp_template_decl'. */
		}
#line 9517 "CParse/parser.c"
    break;

  case 114: /* c_declaration: TEMPLATE LESSTHAN template_parms GREATERTHAN requires_clause_opt USING $@4 idcolon EQUAL type plain_declarator SEMI  */
#line 5264 "CParse/parser.y"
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
#line 9542 "CParse/parser.c"
    break;

  case 116: /* c_decl: storage_class type declarator cpp_const initializer c_decl_tail  */
#line 5291 "CParse/parser.y"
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
#line 9648 "CParse/parser.c"
    break;

  case 117: /* c_decl: storage_class type declarator cpp_const EQUAL error SEMI  */
#line 5392 "CParse/parser.y"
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
#line 9698 "CParse/parser.c"
    break;

  case 118: /* c_decl: storage_class idcolon AUTO declarator cpp_const ARROW cpp_trailing_rettype virt_specifier_seq_opt initializer c_decl_tail  */
#line 5442 "CParse/parser.y"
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
#line 9765 "CParse/parser.c"
    break;

  case 119: /* c_decl: storage_class auto_type declarator cpp_const ARROW cpp_trailing_rettype virt_specifier_seq_opt initializer c_decl_tail  */
#line 5506 "CParse/parser.y"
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
#line 9830 "CParse/parser.c"
    break;

  case 120: /* c_decl: storage_class auto_type declarator cpp_const LBRACE  */
#line 5573 "CParse/parser.y"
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
#line 9876 "CParse/parser.c"
    break;

  case 121: /* c_decl: storage_class idcolon AUTO declarator cpp_const LBRACE  */
#line 5619 "CParse/parser.y"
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
#line 9924 "CParse/parser.c"
    break;

  case 122: /* c_decl: storage_class auto_type declarator cpp_const SEMI  */
#line 5666 "CParse/parser.y"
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
#line 9968 "CParse/parser.c"
    break;

  case 123: /* c_decl: storage_class auto_type declarator qualifiers_exception_specification EQUAL default_delete SEMI  */
#line 5710 "CParse/parser.y"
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
#line 9984 "CParse/parser.c"
    break;

  case 124: /* c_decl: storage_class idcolon AUTO declarator cpp_const SEMI  */
#line 5721 "CParse/parser.y"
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
#line 10030 "CParse/parser.c"
    break;

  case 125: /* c_decl: storage_class auto_type declarator EQUAL definetype SEMI  */
#line 5763 "CParse/parser.y"
                                                                      {
	      (yyval.node) = new_auto_variable((yyvsp[-5].str), (yyvsp[-4].str), &(yyvsp[-3].decl), &(yyvsp[-1].dtype));
	      Delete((yyvsp[-5].str));
	   }
#line 10039 "CParse/parser.c"
    break;

  case 126: /* c_decl: storage_class auto_type declarator EQUAL error SEMI  */
#line 5768 "CParse/parser.y"
                                                                 {
	      (yyval.node) = new_auto_variable((yyvsp[-5].str), (yyvsp[-4].str), &(yyvsp[-3].decl), NULL);
	      Delete((yyvsp[-5].str));
	   }
#line 10048 "CParse/parser.c"
    break;

  case 127: /* auto_type: AUTO  */
#line 5778 "CParse/parser.y"
                      { (yyval.str) = NewStringEmpty(); }
#line 10054 "CParse/parser.c"
    break;

  case 128: /* auto_type: type_qualifier AUTO  */
#line 5779 "CParse/parser.y"
                                     { (yyval.str) = (yyvsp[-1].str); }
#line 10060 "CParse/parser.c"
    break;

  case 129: /* auto_type: AUTO type_qualifier  */
#line 5780 "CParse/parser.y"
                                     { (yyval.str) = (yyvsp[0].str); }
#line 10066 "CParse/parser.c"
    break;

  case 130: /* auto_type: type_qualifier AUTO type_qualifier  */
#line 5781 "CParse/parser.y"
                                                                   {
		  (yyval.str) = (yyvsp[-2].str);
		  Append((yyval.str), (yyvsp[0].str));
	       }
#line 10075 "CParse/parser.c"
    break;

  case 131: /* c_decl_tail: SEMI  */
#line 5789 "CParse/parser.y"
                      { 
                   (yyval.node) = 0;
                   Clear(scanner_ccode); 
               }
#line 10084 "CParse/parser.c"
    break;

  case 132: /* $@5: %empty  */
#line 5793 "CParse/parser.y"
                       {
		 swig4ada_typedef_name++;     /* swig4ada: a further name of the declaration (see 'cparse_attribute'). */
		 swig4ada_asm_name++;         /* swig4ada: and see 'cparse_asm_label'. */
	       }
#line 10093 "CParse/parser.c"
    break;

  case 133: /* c_decl_tail: COMMA $@5 declarator cpp_const initializer c_decl_tail  */
#line 5796 "CParse/parser.y"
                                                                  {
		 (yyval.node) = new_node("cdecl");
		 (yyvsp[-3].decl).type = swig4ada_qualified_declarator((yyvsp[-3].decl).type, &(yyvsp[-2].dtype).qualifier, &(yyvsp[-2].dtype).refqualifier);     /* swig4ada */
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
#line 10125 "CParse/parser.c"
    break;

  case 134: /* c_decl_tail: LBRACE  */
#line 5823 "CParse/parser.y"
                        { 
                   if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
                   (yyval.node) = 0;
               }
#line 10134 "CParse/parser.c"
    break;

  case 135: /* c_decl_tail: error  */
#line 5827 "CParse/parser.y"
                       {
		   (yyval.node) = 0;
		   if (yychar == RPAREN) {
		       Swig_error(cparse_file, cparse_line, "Unexpected closing parenthesis (')').\n");
		   } else {
		       Swig_error(cparse_file, cparse_line, "Syntax error - possibly a missing semicolon (';').\n");
		   }
		   Exit(EXIT_FAILURE);
               }
#line 10148 "CParse/parser.c"
    break;

  case 137: /* value_in_brackets: error  */
#line 5841 "CParse/parser.y"
                      {
		(yyval.dtype) = default_dtype;
		(yyval.dtype).type = T_UNKNOWN;
		if (yychar != COMMA)
		  (yyval.dtype).val = Copy((yyvsp[(-1) - (1)].str));     /* An expression which the grammar has not, by its text. */
		if (skip_to_bracket_depth((yyvsp[-1].intvalue)) < 0) Exit(EXIT_FAILURE);
		yyclearin;
		yyerrok;
	      }
#line 10162 "CParse/parser.c"
    break;

  case 139: /* @6: %empty  */
#line 5853 "CParse/parser.y"
                                  {
		(yyval.str) = get_raw_text_balanced('(', ')');
		if (!(yyval.str)) {
		  Swig_error(cparse_file, cparse_line, "Missing ')'. Reached end of input.\n");
		  Exit(EXIT_FAILURE);
		}
		swig4ada_part_the_brackets((yyval.str));
	      }
#line 10175 "CParse/parser.c"
    break;

  case 140: /* @7: %empty  */
#line 5860 "CParse/parser.y"
                                {
		(yyval.intvalue) = bracket_depth();
	      }
#line 10183 "CParse/parser.c"
    break;

  case 141: /* initializer: VALUE_LPAREN @6 @7 value_in_brackets  */
#line 5862 "CParse/parser.y"
                                  {
		(yyval.dtype) = (yyvsp[0].dtype);
		Delete((yyvsp[-2].str));
	      }
#line 10192 "CParse/parser.c"
    break;

  case 142: /* initializer: COLON expr  */
#line 5866 "CParse/parser.y"
                           {
		(yyval.dtype) = default_dtype;
		(yyval.dtype).bitfield = (yyvsp[0].dtype).val;
	      }
#line 10201 "CParse/parser.c"
    break;

  case 143: /* cpp_trailing_rettype: type  */
#line 5881 "CParse/parser.y"
                            {
		(yyval.type) = (yyvsp[0].type);
	      }
#line 10209 "CParse/parser.c"
    break;

  case 144: /* cpp_trailing_rettype: type cpp_trailing_declarator  */
#line 5884 "CParse/parser.y"
                                             {
		(yyval.type) = (yyvsp[-1].type);
		collapse_references((yyval.type), (yyvsp[0].type));
		SwigType_push((yyval.type), (yyvsp[0].type));
		Delete((yyvsp[0].type));
	      }
#line 10220 "CParse/parser.c"
    break;

  case 145: /* cpp_trailing_declarator: pointer  */
#line 5892 "CParse/parser.y"
                                  {
		(yyval.type) = (yyvsp[0].type);
	      }
#line 10228 "CParse/parser.c"
    break;

  case 146: /* cpp_trailing_declarator: pointer AND  */
#line 5895 "CParse/parser.y"
                            {
		(yyval.type) = (yyvsp[-1].type);
		SwigType_add_reference((yyval.type));
	      }
#line 10237 "CParse/parser.c"
    break;

  case 147: /* cpp_trailing_declarator: pointer LAND  */
#line 5899 "CParse/parser.y"
                             {
		(yyval.type) = (yyvsp[-1].type);
		SwigType_add_rvalue_reference((yyval.type));
	      }
#line 10246 "CParse/parser.c"
    break;

  case 148: /* cpp_trailing_declarator: AND  */
#line 5903 "CParse/parser.y"
                    {
		(yyval.type) = NewStringEmpty();
		SwigType_add_reference((yyval.type));
	      }
#line 10255 "CParse/parser.c"
    break;

  case 149: /* cpp_trailing_declarator: LAND  */
#line 5907 "CParse/parser.y"
                     {
		(yyval.type) = NewStringEmpty();
		SwigType_add_rvalue_reference((yyval.type));
	      }
#line 10264 "CParse/parser.c"
    break;

  case 150: /* cpp_trailing_declarator: direct_abstract_declarator  */
#line 5911 "CParse/parser.y"
                                           {
		(yyval.type) = (yyvsp[0].decl).type;
	      }
#line 10272 "CParse/parser.c"
    break;

  case 151: /* cpp_trailing_declarator: pointer direct_abstract_declarator  */
#line 5914 "CParse/parser.y"
                                                   {
		(yyval.type) = (yyvsp[-1].type);
		SwigType_push((yyval.type), (yyvsp[0].decl).type);
		Delete((yyvsp[0].decl).type);
	      }
#line 10282 "CParse/parser.c"
    break;

  case 152: /* cpp_lambda_decl: storage_class auto_type declarator EQUAL lambda_introducer lambda_template requires_clause_opt LPAREN parms RPAREN lambda_constexpr cpp_const lambda_body lambda_tail  */
#line 5929 "CParse/parser.y"
                                                                                                                                                                                        {
		  (yyval.node) = new_node("lambda");
		  Setattr((yyval.node),"name",(yyvsp[-11].decl).id);
		  Delete((yyvsp[-13].str));
		  add_symbols((yyval.node));
	        }
#line 10293 "CParse/parser.c"
    break;

  case 153: /* cpp_lambda_decl: storage_class auto_type declarator EQUAL lambda_introducer lambda_template requires_clause_opt LPAREN parms RPAREN lambda_constexpr cpp_const ARROW type requires_clause_opt lambda_body lambda_tail  */
#line 5935 "CParse/parser.y"
                                                                                                                                                                                                                       {
		  (yyval.node) = new_node("lambda");
		  Setattr((yyval.node),"name",(yyvsp[-14].decl).id);
		  Delete((yyvsp[-16].str));
		  add_symbols((yyval.node));
		}
#line 10304 "CParse/parser.c"
    break;

  case 154: /* cpp_lambda_decl: storage_class auto_type declarator EQUAL lambda_introducer lambda_template requires_clause_opt lambda_body lambda_tail  */
#line 5941 "CParse/parser.y"
                                                                                                                                         {
		  (yyval.node) = new_node("lambda");
		  Setattr((yyval.node),"name",(yyvsp[-6].decl).id);
		  Delete((yyvsp[-8].str));
		  add_symbols((yyval.node));
		}
#line 10315 "CParse/parser.c"
    break;

  case 157: /* lambda_introducer: LBRACKET  */
#line 5953 "CParse/parser.y"
                             {
		  if (skip_balanced('[',']') < 0) Exit(EXIT_FAILURE);
	        }
#line 10323 "CParse/parser.c"
    break;

  case 158: /* lambda_template: LESSTHAN  */
#line 5958 "CParse/parser.y"
                           {
		  if (skip_balanced('<','>') < 0) Exit(EXIT_FAILURE);
		}
#line 10331 "CParse/parser.c"
    break;

  case 160: /* lambda_body: LBRACE  */
#line 5964 "CParse/parser.y"
                     {
		  if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
		}
#line 10339 "CParse/parser.c"
    break;

  case 162: /* $@8: %empty  */
#line 5969 "CParse/parser.y"
                         {
		  if (skip_balanced('(',')') < 0) Exit(EXIT_FAILURE);
		}
#line 10347 "CParse/parser.c"
    break;

  case 163: /* lambda_tail: LPAREN $@8 SEMI  */
#line 5971 "CParse/parser.y"
                       {
		}
#line 10354 "CParse/parser.c"
    break;

  case 164: /* c_enum_key: ENUM  */
#line 5981 "CParse/parser.y"
                  {
		   (yyval.id) = "enum";
	      }
#line 10362 "CParse/parser.c"
    break;

  case 165: /* c_enum_key: ENUM CLASS  */
#line 5984 "CParse/parser.y"
                           {
		   (yyval.id) = "enum class";
	      }
#line 10370 "CParse/parser.c"
    break;

  case 166: /* c_enum_key: ENUM STRUCT  */
#line 5987 "CParse/parser.y"
                            {
		   (yyval.id) = "enum struct";
	      }
#line 10378 "CParse/parser.c"
    break;

  case 167: /* c_enum_inherit: COLON type_right  */
#line 5996 "CParse/parser.y"
                                  {
                   (yyval.type) = (yyvsp[0].type);
              }
#line 10386 "CParse/parser.c"
    break;

  case 168: /* c_enum_inherit: %empty  */
#line 5999 "CParse/parser.y"
                       { (yyval.type) = 0; }
#line 10392 "CParse/parser.c"
    break;

  case 169: /* c_enum_forward_decl: storage_class c_enum_key ename c_enum_inherit SEMI  */
#line 6006 "CParse/parser.y"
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
#line 10413 "CParse/parser.c"
    break;

  case 170: /* enum_closed: %empty  */
#line 6026 "CParse/parser.y"
                     {
		   swig4ada_closed_enum = 1;
		   swig4ada_in_enum_body = 0;
	      }
#line 10422 "CParse/parser.c"
    break;

  case 171: /* enum_opened: %empty  */
#line 6033 "CParse/parser.y"
                     {
		   swig4ada_in_enum_body = 1;
	      }
#line 10430 "CParse/parser.c"
    break;

  case 172: /* c_enum_decl: storage_class c_enum_key ename c_enum_inherit LBRACE enum_opened enumlist RBRACE enum_closed SEMI  */
#line 6044 "CParse/parser.y"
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
#line 10466 "CParse/parser.c"
    break;

  case 173: /* c_enum_decl: storage_class c_enum_key ename c_enum_inherit LBRACE enum_opened enumlist RBRACE enum_closed declarator cpp_const initializer c_decl_tail  */
#line 6075 "CParse/parser.y"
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
#line 10600 "CParse/parser.c"
    break;

  case 174: /* c_constructor_decl: storage_class type LPAREN parms RPAREN ctor_end  */
#line 6206 "CParse/parser.y"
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
#line 10656 "CParse/parser.c"
    break;

  case 175: /* deduction_guide: storage_class type LPAREN parms RPAREN ARROW type requires_clause_opt SEMI  */
#line 6265 "CParse/parser.y"
                                                                                             {
                    (yyval.node) = 0;
                    Delete((yyvsp[-8].str));
                }
#line 10665 "CParse/parser.c"
    break;

  case 182: /* @9: %empty  */
#line 6289 "CParse/parser.y"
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
#line 10768 "CParse/parser.c"
    break;

  case 183: /* $@10: %empty  */
#line 6386 "CParse/parser.y"
                                          {
		   swig4ada_close_class();     /* swig4ada: the packing which holds at the closing brace. */
               }
#line 10776 "CParse/parser.c"
    break;

  case 184: /* cpp_class_decl: storage_class cpptype idcolon class_virt_specifier_opt inherit LBRACE @9 cpp_members RBRACE $@10 cpp_opt_declarators  */
#line 6388 "CParse/parser.y"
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
#line 10968 "CParse/parser.c"
    break;

  case 185: /* @11: %empty  */
#line 6578 "CParse/parser.y"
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
#line 11021 "CParse/parser.c"
    break;

  case 186: /* $@12: %empty  */
#line 6625 "CParse/parser.y"
                                        {
	       swig4ada_close_class();     /* swig4ada: the packing which holds at the closing brace. */
	     }
#line 11029 "CParse/parser.c"
    break;

  case 187: /* cpp_class_decl: storage_class cpptype inherit LBRACE @11 cpp_members RBRACE $@12 cpp_opt_declarators  */
#line 6627 "CParse/parser.y"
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
		 } else if (swig4ada_are_nameless_pointers((yyvsp[-8].str), n)) {     /* swig4ada */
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
#line 11209 "CParse/parser.c"
    break;

  case 188: /* cpp_opt_declarators: SEMI  */
#line 6804 "CParse/parser.y"
                            { (yyval.node) = 0; }
#line 11215 "CParse/parser.c"
    break;

  case 189: /* cpp_opt_declarators: declarator cpp_const initializer c_decl_tail  */
#line 6805 "CParse/parser.y"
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
#line 11232 "CParse/parser.c"
    break;

  case 190: /* cpp_forward_class_decl: storage_class cpptype idcolon SEMI  */
#line 6822 "CParse/parser.y"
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
#line 11251 "CParse/parser.c"
    break;

  case 191: /* $@13: %empty  */
#line 6842 "CParse/parser.y"
                                                                                     {
		    if (currentOuterClass)
		      Setattr(currentOuterClass, "template_parameters", template_parameters);
		    template_parameters = (yyvsp[-2].tparms);
		    parsing_template_declaration = 1;
		  }
#line 11262 "CParse/parser.c"
    break;

  case 192: /* cpp_template_decl: TEMPLATE LESSTHAN template_parms GREATERTHAN requires_clause_opt $@13 cpp_template_possible  */
#line 6847 "CParse/parser.y"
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
#line 11507 "CParse/parser.c"
    break;

  case 193: /* cpp_template_decl: TEMPLATE_INSTANCE  */
#line 7091 "CParse/parser.y"
                                    {
		  Swig_warning(WARN_PARSE_EXPLICIT_TEMPLATE, cparse_file, cparse_line, "Explicit template instantiation ignored.\n");
                  (yyval.node) = 0; 
		}
#line 11516 "CParse/parser.c"
    break;

  case 194: /* cpp_template_decl: EXTERN TEMPLATE_INSTANCE  */
#line 7097 "CParse/parser.y"
                                           {
		  Swig_warning(WARN_PARSE_EXTERN_TEMPLATE, cparse_file, cparse_line, "Extern template ignored.\n");
                  (yyval.node) = 0; 
                }
#line 11525 "CParse/parser.c"
    break;

  case 198: /* cpp_template_possible: cpp_template_decl  */
#line 7106 "CParse/parser.y"
                                    {
		  (yyval.node) = 0;
                }
#line 11533 "CParse/parser.c"
    break;

  case 199: /* cpp_template_possible: cpp_lambda_decl  */
#line 7109 "CParse/parser.y"
                                  {     /* swig4ada: 'template <class T> auto f = [] (T a) { ... };', which is passed over as one of no template is. */
		  Swig_warning(WARN_CPP11_LAMBDA, cparse_file, cparse_line, "Lambda expressions and closures are not fully supported yet.\n");
		  (yyval.node) = 0;
                }
#line 11542 "CParse/parser.c"
    break;

  case 204: /* @14: %empty  */
#line 7129 "CParse/parser.y"
                                               {
                  String *text = swig4ada_text_to_semicolon();
                  (yyval.node) = Constraint_new_atom("expression");
                  Setattr((yyval.node), "value", text);
                  Delete(text);
                }
#line 11553 "CParse/parser.c"
    break;

  case 205: /* cpp_concept_decl: CONCEPT idcolon EQUAL @14 SEMI  */
#line 7134 "CParse/parser.y"
                                   {
                  (yyval.node) = new_node("concept");
                  Setattr((yyval.node), "name", (yyvsp[-3].str));
                  Setattr((yyval.node), "type", NewString("bool"));
                  Setattr((yyval.node), "constraint", (yyvsp[-1].node));
                }
#line 11564 "CParse/parser.c"
    break;

  case 206: /* template_parms: template_parms_builder  */
#line 7142 "CParse/parser.y"
                                        {
		 (yyval.tparms) = (yyvsp[0].pbuilder).parms;
	       }
#line 11572 "CParse/parser.c"
    break;

  case 207: /* template_parms: %empty  */
#line 7145 "CParse/parser.y"
                        {
		 (yyval.tparms) = 0;
	       }
#line 11580 "CParse/parser.c"
    break;

  case 208: /* template_parms_builder: templateparameter  */
#line 7150 "CParse/parser.y"
                                           {
		    (yyval.pbuilder).parms = (yyval.pbuilder).last = (yyvsp[0].p);
		  }
#line 11588 "CParse/parser.c"
    break;

  case 209: /* template_parms_builder: template_parms_builder COMMA templateparameter  */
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
#line 11602 "CParse/parser.c"
    break;

  case 210: /* templateparameter: templcpptype def_args  */
#line 7164 "CParse/parser.y"
                                          {
		    (yyval.p) = NewParmWithoutFileLineInfo((yyvsp[-1].type), 0);
		    Setfile((yyval.p), cparse_file);
		    Setline((yyval.p), cparse_line);
		    Setattr((yyval.p), "value", (yyvsp[0].dtype).val);
		    if ((yyvsp[0].dtype).stringval) Setattr((yyval.p), "stringval", (yyvsp[0].dtype).stringval);
		    if ((yyvsp[0].dtype).numval) Setattr((yyval.p), "numval", (yyvsp[0].dtype).numval);
		  }
#line 11615 "CParse/parser.c"
    break;

  case 211: /* templateparameter: TEMPLATE LESSTHAN template_parms GREATERTHAN cpptype idcolon def_args  */
#line 7172 "CParse/parser.y"
                                                                                          {
		    (yyval.p) = NewParmWithoutFileLineInfo(NewStringf("template< %s > %s %s", ParmList_str_defaultargs((yyvsp[-4].tparms)), (yyvsp[-2].type), (yyvsp[-1].str)), (yyvsp[-1].str));
		    swig4ada_pack_of_templates((yyval.p));     /* swig4ada: and in the next. */
		    Setfile((yyval.p), cparse_file);
		    Setline((yyval.p), cparse_line);
		    if ((yyvsp[0].dtype).val) {
		      Setattr((yyval.p), "value", (yyvsp[0].dtype).val);
		    }
		  }
#line 11629 "CParse/parser.c"
    break;

  case 212: /* templateparameter: TEMPLATE LESSTHAN template_parms GREATERTHAN cpptype def_args  */
#line 7181 "CParse/parser.y"
                                                                                  {
		    (yyval.p) = NewParmWithoutFileLineInfo(NewStringf("template< %s > %s", ParmList_str_defaultargs((yyvsp[-3].tparms)), (yyvsp[-1].type)), 0);
		    swig4ada_pack_of_templates((yyval.p));
		    Setfile((yyval.p), cparse_file);
		    Setline((yyval.p), cparse_line);
		    if ((yyvsp[0].dtype).val) {
		      Setattr((yyval.p), "value", (yyvsp[0].dtype).val);
		    }
		  }
#line 11643 "CParse/parser.c"
    break;

  case 213: /* templateparameter: parm  */
#line 7190 "CParse/parser.y"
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
#line 11713 "CParse/parser.c"
    break;

  case 214: /* using_declarator: idcolon  */
#line 7261 "CParse/parser.y"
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
#line 11729 "CParse/parser.c"
    break;

  case 215: /* using_declarator: using_conversion  */
#line 7272 "CParse/parser.y"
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
#line 11745 "CParse/parser.c"
    break;

  case 216: /* using_declarator: idcolon ELLIPSIS  */
#line 7283 "CParse/parser.y"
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
#line 11762 "CParse/parser.c"
    break;

  case 217: /* using_declarator: TYPENAME idcolon  */
#line 7295 "CParse/parser.y"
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
#line 11777 "CParse/parser.c"
    break;

  case 218: /* using_declarator: TYPENAME idcolon ELLIPSIS  */
#line 7305 "CParse/parser.y"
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
#line 11794 "CParse/parser.c"
    break;

  case 219: /* using_declarators: USING using_declarator  */
#line 7319 "CParse/parser.y"
                                           {
                  (yyval.nodebuilder).node = (yyval.nodebuilder).last = (yyvsp[0].node);
             }
#line 11802 "CParse/parser.c"
    break;

  case 220: /* using_declarators: using_declarators COMMA using_declarator  */
#line 7322 "CParse/parser.y"
                                                            {
                  set_nextSibling((yyvsp[-2].nodebuilder).last, (yyvsp[0].node));
                  set_previousSibling((yyvsp[0].node), (yyvsp[-2].nodebuilder).last);
                  (yyval.nodebuilder).node = (yyvsp[-2].nodebuilder).node;
                  (yyval.nodebuilder).last = (yyvsp[0].node);
             }
#line 11813 "CParse/parser.c"
    break;

  case 221: /* cpp_using_decl: using_declarators SEMI  */
#line 7330 "CParse/parser.y"
                                        {
                  (yyval.node) = (yyvsp[-1].nodebuilder).node;
             }
#line 11821 "CParse/parser.c"
    break;

  case 222: /* cpp_using_decl: USING ENUM idcolon SEMI  */
#line 7333 "CParse/parser.y"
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
#line 11851 "CParse/parser.c"
    break;

  case 223: /* cpp_using_decl: USING NAMESPACE idcolon SEMI  */
#line 7358 "CParse/parser.y"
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
#line 11885 "CParse/parser.c"
    break;

  case 224: /* using_conversion: using_scope CONVERSIONOPERATOR type  */
#line 7393 "CParse/parser.y"
                                                       {
                  /* The conversion type was re-fed to the scanner and is reparsed here as 'type',
                     but it is already part of the CONVERSIONOPERATOR name, so it is discarded. */
                  (yyval.str) = NewStringf("%s%s", (yyvsp[-2].str), (yyvsp[-1].str));
                  Delete((yyvsp[-2].str));
                  Delete((yyvsp[-1].str));
                  Delete((yyvsp[0].type));
             }
#line 11898 "CParse/parser.c"
    break;

  case 225: /* using_scope: idtemplate DCOLON  */
#line 7403 "CParse/parser.y"
                                 {
                  (yyval.str) = NewStringf("%s::", (yyvsp[-1].str));
                  Delete((yyvsp[-1].str));
             }
#line 11907 "CParse/parser.c"
    break;

  case 226: /* @15: %empty  */
#line 7409 "CParse/parser.y"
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
#line 11956 "CParse/parser.c"
    break;

  case 227: /* cpp_namespace_decl: NAMESPACE idcolon LBRACE @15 interface RBRACE  */
#line 7452 "CParse/parser.y"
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
#line 11976 "CParse/parser.c"
    break;

  case 228: /* @16: %empty  */
#line 7467 "CParse/parser.y"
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
#line 11994 "CParse/parser.c"
    break;

  case 229: /* cpp_namespace_decl: NAMESPACE LBRACE @16 interface RBRACE  */
#line 7479 "CParse/parser.y"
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
#line 12009 "CParse/parser.c"
    break;

  case 230: /* cpp_namespace_decl: NAMESPACE identifier EQUAL idcolon SEMI  */
#line 7489 "CParse/parser.y"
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
#line 12039 "CParse/parser.c"
    break;

  case 231: /* cpp_members: cpp_members_builder  */
#line 7516 "CParse/parser.y"
                                  {
		 (yyval.node) = (yyvsp[0].nodebuilder).node;
	       }
#line 12047 "CParse/parser.c"
    break;

  case 232: /* cpp_members: cpp_members_builder DOXYGENSTRING  */
#line 7519 "CParse/parser.y"
                                                   {
		 /* Quietly ignore misplaced doxygen string after a member, like Doxygen does */
		 (yyval.node) = (yyvsp[-1].nodebuilder).node;
		 Delete((yyvsp[0].str));
	       }
#line 12057 "CParse/parser.c"
    break;

  case 233: /* cpp_members: %empty  */
#line 7524 "CParse/parser.y"
                        {
		 (yyval.node) = 0;
	       }
#line 12065 "CParse/parser.c"
    break;

  case 234: /* cpp_members: DOXYGENSTRING  */
#line 7527 "CParse/parser.y"
                               {
		 /* Quietly ignore misplaced doxygen string in empty class, like Doxygen does */
		 (yyval.node) = 0;
		 Delete((yyvsp[0].str));
	       }
#line 12075 "CParse/parser.c"
    break;

  case 235: /* cpp_members: error  */
#line 7532 "CParse/parser.y"
                       {
		 Swig_error(cparse_file, cparse_line, "Syntax error in input(3).\n");
		 Exit(EXIT_FAILURE);
	       }
#line 12084 "CParse/parser.c"
    break;

  case 236: /* cpp_members_builder: cpp_member  */
#line 7538 "CParse/parser.y"
                                 {
	     swig4ada_number_member((yyvsp[0].node));     /* swig4ada */
	     (yyval.nodebuilder).node = (yyval.nodebuilder).last = (yyvsp[0].node);
	   }
#line 12093 "CParse/parser.c"
    break;

  case 237: /* cpp_members_builder: cpp_members_builder cpp_member  */
#line 7542 "CParse/parser.y"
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
#line 12121 "CParse/parser.c"
    break;

  case 239: /* cpp_member_no_dox: cpp_constructor_decl  */
#line 7574 "CParse/parser.y"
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
#line 12143 "CParse/parser.c"
    break;

  case 246: /* cpp_member_no_dox: storage_class idcolon SEMI  */
#line 7597 "CParse/parser.y"
                                          {
		 if ((yyvsp[-2].str) && Strstr((yyvsp[-2].str), "friend"))
		   note_a_friend((yyvsp[-1].str));	/* swig4ada: 'friend Keeper;', which names a class with no key. */
		 (yyval.node) = 0; Delete((yyvsp[-2].str));
	       }
#line 12153 "CParse/parser.c"
    break;

  case 253: /* cpp_member_no_dox: anonymous_bitfield  */
#line 7608 "CParse/parser.y"
                                  { (yyval.node) = 0; }
#line 12159 "CParse/parser.c"
    break;

  case 256: /* cpp_member_no_dox: SEMI  */
#line 7611 "CParse/parser.y"
                    { (yyval.node) = 0; }
#line 12165 "CParse/parser.c"
    break;

  case 258: /* cpp_member: DOXYGENSTRING cpp_member_no_dox  */
#line 7614 "CParse/parser.y"
                                               {
	         (yyval.node) = (yyvsp[0].node);
		 set_comment((yyvsp[0].node), (yyvsp[-1].str));
	     }
#line 12174 "CParse/parser.c"
    break;

  case 259: /* cpp_member: cpp_member_no_dox DOXYGENPOSTSTRING  */
#line 7618 "CParse/parser.y"
                                                   {
	         (yyval.node) = (yyvsp[-1].node);
		 set_comment((yyvsp[-1].node), (yyvsp[0].str));
	     }
#line 12183 "CParse/parser.c"
    break;

  case 260: /* $@17: %empty  */
#line 7622 "CParse/parser.y"
                             {
	       extendmode = 1;
	       if (cplus_mode != CPLUS_PUBLIC) {
		 Swig_error(cparse_file,cparse_line,"%%extend can only be used in a public section\n");
	       }
	     }
#line 12194 "CParse/parser.c"
    break;

  case 261: /* cpp_member: EXTEND LBRACE $@17 cpp_members RBRACE  */
#line 7627 "CParse/parser.y"
                                  {
	       extendmode = 0;
	       (yyval.node) = new_node("extend");
	       mark_nodes_as_extend((yyvsp[-1].node));
	       appendChild((yyval.node), (yyvsp[-1].node));
	     }
#line 12205 "CParse/parser.c"
    break;

  case 262: /* cpp_constructor_decl: storage_class type LPAREN parms RPAREN ctor_end  */
#line 7641 "CParse/parser.y"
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
#line 12246 "CParse/parser.c"
    break;

  case 263: /* cpp_destructor_decl: storage_class NOT idtemplate LPAREN parms RPAREN cpp_vend  */
#line 7681 "CParse/parser.y"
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
#line 12292 "CParse/parser.c"
    break;

  case 264: /* cpp_conversion_operator: storage_class CONVERSIONOPERATOR type pointer LPAREN parms RPAREN cpp_vend  */
#line 7726 "CParse/parser.y"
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
#line 12318 "CParse/parser.c"
    break;

  case 265: /* cpp_conversion_operator: storage_class CONVERSIONOPERATOR type AND LPAREN parms RPAREN cpp_vend  */
#line 7747 "CParse/parser.y"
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
#line 12346 "CParse/parser.c"
    break;

  case 266: /* cpp_conversion_operator: storage_class CONVERSIONOPERATOR type LAND LPAREN parms RPAREN cpp_vend  */
#line 7770 "CParse/parser.y"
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
#line 12374 "CParse/parser.c"
    break;

  case 267: /* cpp_conversion_operator: storage_class CONVERSIONOPERATOR type pointer AND LPAREN parms RPAREN cpp_vend  */
#line 7794 "CParse/parser.y"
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
#line 12403 "CParse/parser.c"
    break;

  case 268: /* cpp_conversion_operator: storage_class CONVERSIONOPERATOR type LPAREN parms RPAREN cpp_vend  */
#line 7819 "CParse/parser.y"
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
#line 12429 "CParse/parser.c"
    break;

  case 269: /* cpp_catch_decl: CATCH LPAREN parms RPAREN LBRACE  */
#line 7844 "CParse/parser.y"
                                                  {
                 if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
                 (yyval.node) = 0;
               }
#line 12438 "CParse/parser.c"
    break;

  case 270: /* cpp_static_assert: STATIC_ASSERT LPAREN  */
#line 7852 "CParse/parser.y"
                                         {
                if (skip_balanced('(',')') < 0) Exit(EXIT_FAILURE);
                (yyval.node) = 0;
              }
#line 12447 "CParse/parser.c"
    break;

  case 271: /* cpp_protection_decl: PUBLIC COLON  */
#line 7859 "CParse/parser.y"
                                   { 
                (yyval.node) = new_node("access");
		Setattr((yyval.node),"kind","public");
                cplus_mode = CPLUS_PUBLIC;
              }
#line 12457 "CParse/parser.c"
    break;

  case 272: /* cpp_protection_decl: PRIVATE COLON  */
#line 7866 "CParse/parser.y"
                              { 
                (yyval.node) = new_node("access");
                Setattr((yyval.node),"kind","private");
		cplus_mode = CPLUS_PRIVATE;
	      }
#line 12467 "CParse/parser.c"
    break;

  case 273: /* cpp_protection_decl: PROTECTED COLON  */
#line 7874 "CParse/parser.y"
                                { 
		(yyval.node) = new_node("access");
		Setattr((yyval.node),"kind","protected");
		cplus_mode = CPLUS_PROTECTED;
	      }
#line 12477 "CParse/parser.c"
    break;

  case 284: /* cpp_vend: cpp_const SEMI  */
#line 7897 "CParse/parser.y"
                                { 
                     Clear(scanner_ccode);
                     (yyval.dtype) = (yyvsp[-1].dtype);
               }
#line 12486 "CParse/parser.c"
    break;

  case 285: /* cpp_vend: cpp_const EQUAL definetype SEMI  */
#line 7901 "CParse/parser.y"
                                                 { 
                     Clear(scanner_ccode);
                     (yyval.dtype) = (yyvsp[-3].dtype);
                     (yyval.dtype).val = (yyvsp[-1].dtype).val;
               }
#line 12496 "CParse/parser.c"
    break;

  case 286: /* cpp_vend: cpp_const LBRACE  */
#line 7906 "CParse/parser.y"
                                  { 
                     if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
                     (yyval.dtype) = (yyvsp[-1].dtype);
               }
#line 12505 "CParse/parser.c"
    break;

  case 287: /* anonymous_bitfield: storage_class anon_bitfield_type COLON expr SEMI  */
#line 7913 "CParse/parser.y"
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
#line 12528 "CParse/parser.c"
    break;

  case 291: /* anon_bitfield_type: idcolon  */
#line 7937 "CParse/parser.y"
                         { (yyval.type) = (yyvsp[0].str); }
#line 12534 "CParse/parser.c"
    break;

  case 292: /* storage_class: storage_class_list  */
#line 7943 "CParse/parser.y"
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
#line 12581 "CParse/parser.c"
    break;

  case 293: /* storage_class: %empty  */
#line 7985 "CParse/parser.y"
                        { (yyval.str) = 0; }
#line 12587 "CParse/parser.c"
    break;

  case 295: /* storage_class_list: storage_class_list storage_class_raw  */
#line 7989 "CParse/parser.y"
                                                          {
		  if ((yyvsp[-1].intvalue) & (yyvsp[0].intvalue)) {
		    Swig_error(cparse_file, cparse_line, "Repeated storage class or type specifier '%s'\n", storage_class_string((yyvsp[0].intvalue)));
		  }
		  (yyval.intvalue) = (yyvsp[-1].intvalue) | (yyvsp[0].intvalue);
	       }
#line 12598 "CParse/parser.c"
    break;

  case 296: /* storage_class_raw: EXTERN  */
#line 7997 "CParse/parser.y"
                            { (yyval.intvalue) = SWIG_STORAGE_CLASS_EXTERN; }
#line 12604 "CParse/parser.c"
    break;

  case 297: /* storage_class_raw: EXTERN string  */
#line 7998 "CParse/parser.y"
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
#line 12619 "CParse/parser.c"
    break;

  case 298: /* storage_class_raw: STATIC  */
#line 8008 "CParse/parser.y"
                        { (yyval.intvalue) = SWIG_STORAGE_CLASS_STATIC; }
#line 12625 "CParse/parser.c"
    break;

  case 299: /* storage_class_raw: TYPEDEF  */
#line 8009 "CParse/parser.y"
                         { (yyval.intvalue) = SWIG_STORAGE_CLASS_TYPEDEF; }
#line 12631 "CParse/parser.c"
    break;

  case 300: /* storage_class_raw: VIRTUAL  */
#line 8010 "CParse/parser.y"
                         { (yyval.intvalue) = SWIG_STORAGE_CLASS_VIRTUAL; }
#line 12637 "CParse/parser.c"
    break;

  case 301: /* storage_class_raw: FRIEND  */
#line 8011 "CParse/parser.y"
                        { (yyval.intvalue) = SWIG_STORAGE_CLASS_FRIEND; }
#line 12643 "CParse/parser.c"
    break;

  case 302: /* storage_class_raw: EXPLICIT  */
#line 8012 "CParse/parser.y"
                          { (yyval.intvalue) = SWIG_STORAGE_CLASS_EXPLICIT; }
#line 12649 "CParse/parser.c"
    break;

  case 303: /* storage_class_raw: CONSTEXPR  */
#line 8013 "CParse/parser.y"
                           { (yyval.intvalue) = SWIG_STORAGE_CLASS_CONSTEXPR; }
#line 12655 "CParse/parser.c"
    break;

  case 304: /* storage_class_raw: THREAD_LOCAL  */
#line 8014 "CParse/parser.y"
                              { (yyval.intvalue) = SWIG_STORAGE_CLASS_THREAD_LOCAL; }
#line 12661 "CParse/parser.c"
    break;

  case 305: /* parms: rawparms  */
#line 8021 "CParse/parser.y"
                          {
                 Parm *p;
		 (yyval.pl) = (yyvsp[0].pl);
		 p = (yyvsp[0].pl);
                 while (p) {
		   Replace(Getattr(p,"type"),"typename ", "", DOH_REPLACE_ANY);
		   p = nextSibling(p);
                 }
               }
#line 12675 "CParse/parser.c"
    break;

  case 306: /* rawparms: parm  */
#line 8033 "CParse/parser.y"
                       { (yyval.pl) = (yyvsp[0].p); }
#line 12681 "CParse/parser.c"
    break;

  case 307: /* rawparms: parm DOXYGENPOSTSTRING  */
#line 8034 "CParse/parser.y"
                                         {
		  set_comment((yyvsp[-1].p), (yyvsp[0].str));
		  (yyval.pl) = (yyvsp[-1].p);
		}
#line 12690 "CParse/parser.c"
    break;

  case 308: /* rawparms: parm DOXYGENSTRING  */
#line 8038 "CParse/parser.y"
                                     {
		  /* Misplaced doxygen string, attach it to previous parameter, like Doxygen does */
		  set_comment((yyvsp[-1].p), (yyvsp[0].str));
		  (yyval.pl) = (yyvsp[-1].p);
		}
#line 12700 "CParse/parser.c"
    break;

  case 309: /* rawparms: parm COMMA parms  */
#line 8043 "CParse/parser.y"
                                   {
		  if ((yyvsp[0].pl)) {
		    set_nextSibling((yyvsp[-2].p), (yyvsp[0].pl));
		  }
		  (yyval.pl) = (yyvsp[-2].p);
		}
#line 12711 "CParse/parser.c"
    break;

  case 310: /* rawparms: parm DOXYGENPOSTSTRING COMMA parms  */
#line 8049 "CParse/parser.y"
                                                     {
		  if ((yyvsp[0].pl)) {
		    set_nextSibling((yyvsp[-3].p), (yyvsp[0].pl));
		  }
		  set_comment((yyvsp[-3].p), (yyvsp[-2].str));
		  (yyval.pl) = (yyvsp[-3].p);
		}
#line 12723 "CParse/parser.c"
    break;

  case 311: /* rawparms: parm COMMA DOXYGENPOSTSTRING parms  */
#line 8056 "CParse/parser.y"
                                                     {
		  if ((yyvsp[0].pl)) {
		    set_nextSibling((yyvsp[-3].p), (yyvsp[0].pl));
		  }
		  set_comment((yyvsp[-3].p), (yyvsp[-1].str));
		  (yyval.pl) = (yyvsp[-3].p);
		}
#line 12735 "CParse/parser.c"
    break;

  case 312: /* rawparms: %empty  */
#line 8063 "CParse/parser.y"
                         {
		  (yyval.pl) = 0;
		}
#line 12743 "CParse/parser.c"
    break;

  case 313: /* parm_no_dox: rawtype parameter_declarator  */
#line 8068 "CParse/parser.y"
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
#line 12770 "CParse/parser.c"
    break;

  case 314: /* parm_no_dox: auto_parameter_type parameter_declarator  */
#line 8090 "CParse/parser.y"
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
#line 12791 "CParse/parser.c"
    break;

  case 315: /* parm_no_dox: auto_parameter_type ELLIPSIS parameter_declarator  */
#line 8106 "CParse/parser.y"
                                                                    {     /* swig4ada: a pack of them, 'template <auto... N>', 'void f (auto const... a);'. */
                   SwigType *t = (yyvsp[-2].str);
                   SwigType_add_variadic(t);
                   SwigType_push(t, (yyvsp[0].decl).type);
                   (yyval.p) = NewParmWithoutFileLineInfo(t, (yyvsp[0].decl).id);
                   Setfile((yyval.p), cparse_file);
                   Setline((yyval.p), cparse_line);
                }
#line 12804 "CParse/parser.c"
    break;

  case 316: /* parm_no_dox: ELLIPSIS  */
#line 8114 "CParse/parser.y"
                           {
		  SwigType *t = NewString("v(...)");
		  (yyval.p) = NewParmWithoutFileLineInfo(t, 0);
		  Setfile((yyval.p),cparse_file);
		  Setline((yyval.p),cparse_line);
		}
#line 12815 "CParse/parser.c"
    break;

  case 317: /* auto_parameter_type: auto_type  */
#line 8125 "CParse/parser.y"
                                {
                   (yyval.str) = NewString("auto");
                   SwigType_push((yyval.str), (yyvsp[0].str));
                }
#line 12824 "CParse/parser.c"
    break;

  case 318: /* auto_parameter_type: idcolon AUTO  */
#line 8129 "CParse/parser.y"
                               {
                   (yyval.str) = NewStringf("auto.c(%s)", (yyvsp[-1].str));
                }
#line 12832 "CParse/parser.c"
    break;

  case 319: /* auto_parameter_type: idcolon AUTO type_qualifier  */
#line 8132 "CParse/parser.y"
                                              {
                   (yyval.str) = NewStringf("auto.c(%s)", (yyvsp[-2].str));
                   SwigType_push((yyval.str), (yyvsp[0].str));
                }
#line 12841 "CParse/parser.c"
    break;

  case 320: /* auto_parameter_type: type_qualifier idcolon AUTO  */
#line 8136 "CParse/parser.y"
                                              {
                   (yyval.str) = NewStringf("auto.c(%s)", (yyvsp[-1].str));
                   SwigType_push((yyval.str), (yyvsp[-2].str));
                }
#line 12850 "CParse/parser.c"
    break;

  case 321: /* auto_parameter_type: type_qualifier idcolon AUTO type_qualifier  */
#line 8140 "CParse/parser.y"
                                                                            {
                   (yyval.str) = NewStringf("auto.c(%s)", (yyvsp[-2].str));
                   SwigType_push((yyval.str), (yyvsp[0].str));
                   SwigType_push((yyval.str), (yyvsp[-3].str));
                }
#line 12860 "CParse/parser.c"
    break;

  case 323: /* parm: DOXYGENSTRING parm_no_dox  */
#line 8148 "CParse/parser.y"
                                            {
		  (yyval.p) = (yyvsp[0].p);
		  set_comment((yyvsp[0].p), (yyvsp[-1].str));
		}
#line 12869 "CParse/parser.c"
    break;

  case 324: /* valparms: valparms_builder  */
#line 8154 "CParse/parser.y"
                            {
		 (yyval.p) = (yyvsp[0].pbuilder).parms;
                 for (Parm *p = (yyval.p); p; p = nextSibling(p)) {
		   if (Getattr(p,"type")) {
		     Replace(Getattr(p,"type"),"typename ", "", DOH_REPLACE_ANY);
		   }
                 }
	       }
#line 12882 "CParse/parser.c"
    break;

  case 325: /* valparms: %empty  */
#line 8162 "CParse/parser.y"
                        {
		 (yyval.p) = 0;
	       }
#line 12890 "CParse/parser.c"
    break;

  case 326: /* valparms_builder: valparm  */
#line 8167 "CParse/parser.y"
                           {
		    (yyval.pbuilder).parms = (yyval.pbuilder).last = (yyvsp[0].p);
		  }
#line 12898 "CParse/parser.c"
    break;

  case 327: /* valparms_builder: valparms_builder COMMA valparm  */
#line 8170 "CParse/parser.y"
                                                       {
		    // Build a linked list in the order specified, but avoiding
		    // a right recursion rule because "Right recursion uses up
		    // space on the Bison stack in proportion to the number of
		    // elements in the sequence".
		    set_nextSibling((yyvsp[-2].pbuilder).last, (yyvsp[0].p));
		    (yyval.pbuilder).parms = (yyvsp[-2].pbuilder).parms;
		    (yyval.pbuilder).last = (yyvsp[0].p);
		  }
#line 12912 "CParse/parser.c"
    break;

  case 328: /* valparm: parm  */
#line 8181 "CParse/parser.y"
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
#line 12954 "CParse/parser.c"
    break;

  case 329: /* valparm: valexpr  */
#line 8218 "CParse/parser.y"
                         {
                  (yyval.p) = NewParmWithoutFileLineInfo(0,0);
                  Setfile((yyval.p),cparse_file);
		  Setline((yyval.p),cparse_line);
		  Setattr((yyval.p),"value",(yyvsp[0].dtype).val);
		  if ((yyvsp[0].dtype).stringval) Setattr((yyval.p), "stringval", (yyvsp[0].dtype).stringval);
		  if ((yyvsp[0].dtype).numval) Setattr((yyval.p), "numval", (yyvsp[0].dtype).numval);
               }
#line 12967 "CParse/parser.c"
    break;

  case 330: /* valparm: valexpr ELLIPSIS  */
#line 8226 "CParse/parser.y"
                                  {
		  /* swig4ada: an expression which is expanded for each element of a pack, '(I + 1)...'. */
		  (yyval.p) = NewParmWithoutFileLineInfo(0,0);
		  Setfile((yyval.p),cparse_file);
		  Setline((yyval.p),cparse_line);
		  Setattr((yyval.p),"value",NewStringf("%s...", (yyvsp[-1].dtype).val));
               }
#line 12979 "CParse/parser.c"
    break;

  case 331: /* def_args: EQUAL definetype  */
#line 8235 "CParse/parser.y"
                                  { 
                 (yyval.dtype) = (yyvsp[0].dtype);
               }
#line 12987 "CParse/parser.c"
    break;

  case 332: /* def_args: TYPE_EQUAL type  */
#line 8238 "CParse/parser.y"
                                 {
		 /* swig4ada: the default of a parameter which is a type, with whatever a declarator adds to one ('class P = T *').
		    Upstream reads an expression there, so that a '*' or an '&' was a syntax error. */
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = (yyvsp[0].type);
		 (yyval.dtype).type = T_UNKNOWN;
	       }
#line 12999 "CParse/parser.c"
    break;

  case 333: /* def_args: TYPE_EQUAL type unnamed_declarator  */
#line 8245 "CParse/parser.y"
                                                    {
		 (yyval.dtype) = default_dtype;
		 SwigType_push((yyvsp[-1].type), (yyvsp[0].decl).type);
		 (yyval.dtype).val = (yyvsp[-1].type);
		 (yyval.dtype).type = T_UNKNOWN;
	       }
#line 13010 "CParse/parser.c"
    break;

  case 334: /* def_args: EQUAL definetype LBRACKET  */
#line 8251 "CParse/parser.y"
                                           {
		 if (skip_balanced('[', ']') < 0) Exit(EXIT_FAILURE);
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).type = T_UNKNOWN;
		 (yyval.dtype).val = (yyvsp[-1].dtype).val;
		 Append((yyval.dtype).val, scanner_ccode);
		 Clear(scanner_ccode);
               }
#line 13023 "CParse/parser.c"
    break;

  case 335: /* def_args: EQUAL LBRACE  */
#line 8259 "CParse/parser.y"
                              {
		 if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewString(scanner_ccode);
		 (yyval.dtype).type = T_UNKNOWN;
	       }
#line 13034 "CParse/parser.c"
    break;

  case 336: /* def_args: %empty  */
#line 8265 "CParse/parser.y"
                        {
		 (yyval.dtype) = default_dtype;
                 (yyval.dtype).type = T_UNKNOWN;
               }
#line 13043 "CParse/parser.c"
    break;

  case 337: /* qualified_parameters: LPAREN parms RPAREN qualifiers_exception_specification  */
#line 8272 "CParse/parser.y"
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
#line 13058 "CParse/parser.c"
    break;

  case 338: /* parameter_declarator: declarator def_args  */
#line 8284 "CParse/parser.y"
                                           {
                 (yyval.decl) = (yyvsp[-1].decl);
		 (yyval.decl).defarg = (yyvsp[0].dtype).val;
		 (yyval.decl).stringdefarg = (yyvsp[0].dtype).stringval;
		 (yyval.decl).numdefarg = (yyvsp[0].dtype).numval;
            }
#line 13069 "CParse/parser.c"
    break;

  case 339: /* parameter_declarator: unnamed_declarator def_args  */
#line 8290 "CParse/parser.y"
                                          {     /* swig4ada: 'abstract_declarator', of upstream. */
	      (yyval.decl) = (yyvsp[-1].decl);
	      (yyval.decl).defarg = (yyvsp[0].dtype).val;
	      (yyval.decl).stringdefarg = (yyvsp[0].dtype).stringval;
	      (yyval.decl).numdefarg = (yyvsp[0].dtype).numval;
            }
#line 13080 "CParse/parser.c"
    break;

  case 340: /* parameter_declarator: def_args  */
#line 8296 "CParse/parser.y"
                       {
	      (yyval.decl) = default_decl;
	      (yyval.decl).defarg = (yyvsp[0].dtype).val;
	      (yyval.decl).stringdefarg = (yyvsp[0].dtype).stringval;
	      (yyval.decl).numdefarg = (yyvsp[0].dtype).numval;
            }
#line 13091 "CParse/parser.c"
    break;

  case 341: /* parameter_declarator: direct_declarator qualified_parameters def_args  */
#line 8306 "CParse/parser.y"
                                                              {
	      (yyval.decl) = (yyvsp[-2].decl);
	      swig4ada_takes_qualified_parameters((yyval.decl), (yyvsp[-1].decl), (yyvsp[0].dtype));
	    }
#line 13100 "CParse/parser.c"
    break;

  case 342: /* parameter_declarator: pointer notso_direct_declarator qualified_parameters def_args  */
#line 8310 "CParse/parser.y"
                                                                            {
	      (yyval.decl) = (yyvsp[-2].decl);
	      swig4ada_takes_qualified_parameters((yyval.decl), (yyvsp[-1].decl), (yyvsp[0].dtype));
	      swig4ada_declares(&(yyval.decl).type, (yyvsp[-3].type));
	    }
#line 13110 "CParse/parser.c"
    break;

  case 343: /* parameter_declarator: pointer AND notso_direct_declarator qualified_parameters def_args  */
#line 8315 "CParse/parser.y"
                                                                                {
	      (yyval.decl) = (yyvsp[-2].decl);
	      swig4ada_takes_qualified_parameters((yyval.decl), (yyvsp[-1].decl), (yyvsp[0].dtype));
	      SwigType_add_reference((yyvsp[-4].type));
	      swig4ada_declares(&(yyval.decl).type, (yyvsp[-4].type));
	    }
#line 13121 "CParse/parser.c"
    break;

  case 344: /* parameter_declarator: AND notso_direct_declarator qualified_parameters def_args  */
#line 8321 "CParse/parser.y"
                                                                        {
	      SwigType *t = NewStringEmpty();
	      (yyval.decl) = (yyvsp[-2].decl);
	      swig4ada_takes_qualified_parameters((yyval.decl), (yyvsp[-1].decl), (yyvsp[0].dtype));
	      SwigType_add_reference(t);
	      swig4ada_declares(&(yyval.decl).type, t);
	    }
#line 13133 "CParse/parser.c"
    break;

  case 345: /* plain_declarator: declarator  */
#line 8330 "CParse/parser.y"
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
#line 13155 "CParse/parser.c"
    break;

  case 346: /* plain_declarator: unnamed_declarator  */
#line 8347 "CParse/parser.y"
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
#line 13177 "CParse/parser.c"
    break;

  case 347: /* plain_declarator: direct_declarator LPAREN parms RPAREN cv_ref_qualifier  */
#line 8366 "CParse/parser.y"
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
#line 13201 "CParse/parser.c"
    break;

  case 348: /* plain_declarator: %empty  */
#line 8385 "CParse/parser.y"
                     {
	      (yyval.decl) = default_decl;
	    }
#line 13209 "CParse/parser.c"
    break;

  case 349: /* declarator: pointer notso_direct_declarator  */
#line 8390 "CParse/parser.y"
                                              {
              (yyval.decl) = (yyvsp[0].decl);
	      if ((yyval.decl).type) {
		SwigType_push((yyvsp[-1].type),(yyval.decl).type);
		Delete((yyval.decl).type);
	      }
	      (yyval.decl).type = (yyvsp[-1].type);
           }
#line 13222 "CParse/parser.c"
    break;

  case 350: /* declarator: pointer AND notso_direct_declarator  */
#line 8398 "CParse/parser.y"
                                                 {
              (yyval.decl) = (yyvsp[0].decl);
	      SwigType_add_reference((yyvsp[-2].type));
              if ((yyval.decl).type) {
		SwigType_push((yyvsp[-2].type),(yyval.decl).type);
		Delete((yyval.decl).type);
	      }
	      (yyval.decl).type = (yyvsp[-2].type);
           }
#line 13236 "CParse/parser.c"
    break;

  case 351: /* declarator: pointer LAND notso_direct_declarator  */
#line 8407 "CParse/parser.y"
                                                  {
              (yyval.decl) = (yyvsp[0].decl);
	      SwigType_add_rvalue_reference((yyvsp[-2].type));
              if ((yyval.decl).type) {
		SwigType_push((yyvsp[-2].type),(yyval.decl).type);
		Delete((yyval.decl).type);
	      }
	      (yyval.decl).type = (yyvsp[-2].type);
           }
#line 13250 "CParse/parser.c"
    break;

  case 352: /* declarator: direct_declarator  */
#line 8416 "CParse/parser.y"
                               {
              (yyval.decl) = (yyvsp[0].decl);
	      if (!(yyval.decl).type) (yyval.decl).type = NewStringEmpty();
           }
#line 13259 "CParse/parser.c"
    break;

  case 353: /* declarator: AND notso_direct_declarator  */
#line 8420 "CParse/parser.y"
                                         {
	     (yyval.decl) = (yyvsp[0].decl);
	     (yyval.decl).type = NewStringEmpty();
	     SwigType_add_reference((yyval.decl).type);
	     if ((yyvsp[0].decl).type) {
	       SwigType_push((yyval.decl).type,(yyvsp[0].decl).type);
	       Delete((yyvsp[0].decl).type);
	     }
           }
#line 13273 "CParse/parser.c"
    break;

  case 354: /* declarator: LAND notso_direct_declarator  */
#line 8429 "CParse/parser.y"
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
#line 13289 "CParse/parser.c"
    break;

  case 355: /* declarator: further_member_pointer notso_direct_declarator  */
#line 8440 "CParse/parser.y"
                                                            {     /* swig4ada: 'int C::**p', 'int C::* const &p'. */
	     (yyval.decl) = (yyvsp[0].decl);
	     if ((yyval.decl).type) {
	       SwigType_push((yyvsp[-1].type),(yyval.decl).type);
	       Delete((yyval.decl).type);
	     }
	     (yyval.decl).type = (yyvsp[-1].type);
	   }
#line 13302 "CParse/parser.c"
    break;

  case 356: /* declarator: idcolon DSTAR notso_direct_declarator  */
#line 8448 "CParse/parser.y"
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
#line 13318 "CParse/parser.c"
    break;

  case 357: /* declarator: pointer idcolon DSTAR notso_direct_declarator  */
#line 8459 "CParse/parser.y"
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
#line 13335 "CParse/parser.c"
    break;

  case 358: /* declarator: idcolon DSTAR type_qualifier notso_direct_declarator  */
#line 8474 "CParse/parser.y"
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
#line 13352 "CParse/parser.c"
    break;

  case 359: /* declarator: pointer idcolon DSTAR type_qualifier notso_direct_declarator  */
#line 8486 "CParse/parser.y"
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
#line 13370 "CParse/parser.c"
    break;

  case 360: /* declarator: pointer idcolon DSTAR AND notso_direct_declarator  */
#line 8499 "CParse/parser.y"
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
#line 13385 "CParse/parser.c"
    break;

  case 361: /* declarator: idcolon DSTAR AND notso_direct_declarator  */
#line 8509 "CParse/parser.y"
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
#line 13401 "CParse/parser.c"
    break;

  case 362: /* declarator: pointer ELLIPSIS notso_direct_declarator  */
#line 8523 "CParse/parser.y"
                                                       {
              (yyval.decl) = (yyvsp[0].decl);
	      if ((yyval.decl).type) {
		SwigType_push((yyvsp[-2].type),(yyval.decl).type);
		Delete((yyval.decl).type);
	      }
	      (yyval.decl).type = (yyvsp[-2].type);
	      SwigType_add_variadic((yyval.decl).type);
           }
#line 13415 "CParse/parser.c"
    break;

  case 363: /* declarator: pointer AND ELLIPSIS notso_direct_declarator  */
#line 8532 "CParse/parser.y"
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
#line 13430 "CParse/parser.c"
    break;

  case 364: /* declarator: pointer LAND ELLIPSIS notso_direct_declarator  */
#line 8542 "CParse/parser.y"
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
#line 13445 "CParse/parser.c"
    break;

  case 365: /* declarator: AND ELLIPSIS notso_direct_declarator  */
#line 8552 "CParse/parser.y"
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
#line 13460 "CParse/parser.c"
    break;

  case 366: /* declarator: LAND ELLIPSIS notso_direct_declarator  */
#line 8562 "CParse/parser.y"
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
#line 13477 "CParse/parser.c"
    break;

  case 367: /* declarator: idcolon DSTAR ELLIPSIS notso_direct_declarator  */
#line 8574 "CParse/parser.y"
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
#line 13494 "CParse/parser.c"
    break;

  case 368: /* declarator: pointer idcolon DSTAR ELLIPSIS notso_direct_declarator  */
#line 8586 "CParse/parser.y"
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
#line 13512 "CParse/parser.c"
    break;

  case 369: /* declarator: pointer idcolon DSTAR AND ELLIPSIS notso_direct_declarator  */
#line 8599 "CParse/parser.y"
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
#line 13528 "CParse/parser.c"
    break;

  case 370: /* declarator: pointer idcolon DSTAR LAND ELLIPSIS notso_direct_declarator  */
#line 8610 "CParse/parser.y"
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
#line 13544 "CParse/parser.c"
    break;

  case 371: /* declarator: idcolon DSTAR AND ELLIPSIS notso_direct_declarator  */
#line 8621 "CParse/parser.y"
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
#line 13561 "CParse/parser.c"
    break;

  case 372: /* declarator: idcolon DSTAR LAND ELLIPSIS notso_direct_declarator  */
#line 8633 "CParse/parser.y"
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
#line 13578 "CParse/parser.c"
    break;

  case 373: /* notso_direct_declarator: idcolon  */
#line 8647 "CParse/parser.y"
                                  {
                /* Note: This is non-standard C.  Template declarator is allowed to follow an identifier */
		 (yyval.decl) = default_decl;
                 (yyval.decl).id = Char((yyvsp[0].str));
                  }
#line 13588 "CParse/parser.c"
    break;

  case 374: /* notso_direct_declarator: NOT idcolon  */
#line 8652 "CParse/parser.y"
                                {
		  (yyval.decl) = default_decl;
                  (yyval.decl).id = Char(NewStringf("~%s",(yyvsp[0].str)));
                  }
#line 13597 "CParse/parser.c"
    break;

  case 375: /* notso_direct_declarator: LPAREN idcolon RPAREN  */
#line 8658 "CParse/parser.y"
                                         {
		  (yyval.decl) = default_decl;
                  (yyval.decl).id = Char((yyvsp[-1].str));
                  }
#line 13606 "CParse/parser.c"
    break;

  case 376: /* notso_direct_declarator: LPAREN pointer notso_direct_declarator RPAREN  */
#line 8670 "CParse/parser.y"
                                                                      {
		    (yyval.decl) = (yyvsp[-1].decl);
		    if ((yyval.decl).type) {
		      SwigType_push((yyvsp[-2].type),(yyval.decl).type);
		      Delete((yyval.decl).type);
		    }
		    (yyval.decl).type = (yyvsp[-2].type);
                  }
#line 13619 "CParse/parser.c"
    break;

  case 377: /* notso_direct_declarator: LPAREN pointer notso_direct_declarator type_qualifier RPAREN  */
#line 8681 "CParse/parser.y"
                                                                                     {
		    (yyval.decl) = (yyvsp[-2].decl);
		    swig4ada_qualified_function_returns(&(yyval.decl).type, (yyvsp[-1].str), (yyvsp[-3].type));
                  }
#line 13628 "CParse/parser.c"
    break;

  case 378: /* notso_direct_declarator: LPAREN idcolon DSTAR direct_declarator type_qualifier RPAREN  */
#line 8685 "CParse/parser.y"
                                                                                     {
		    SwigType *t = NewStringEmpty();
		    (yyval.decl) = (yyvsp[-2].decl);
		    SwigType_add_memberpointer(t, (yyvsp[-4].str));
		    swig4ada_qualified_function_returns(&(yyval.decl).type, (yyvsp[-1].str), t);
                  }
#line 13639 "CParse/parser.c"
    break;

  case 379: /* notso_direct_declarator: LPAREN AND notso_direct_declarator RPAREN  */
#line 8691 "CParse/parser.y"
                                                                  {
		    SwigType *t = NewStringEmpty();
		    (yyval.decl) = (yyvsp[-1].decl);
		    SwigType_add_reference(t);
		    swig4ada_declares(&(yyval.decl).type, t);
                  }
#line 13650 "CParse/parser.c"
    break;

  case 380: /* notso_direct_declarator: LPAREN AND notso_direct_declarator type_qualifier RPAREN  */
#line 8697 "CParse/parser.y"
                                                                                 {
		    SwigType *t = NewStringEmpty();
		    (yyval.decl) = (yyvsp[-2].decl);
		    SwigType_add_reference(t);
		    swig4ada_qualified_function_returns(&(yyval.decl).type, (yyvsp[-1].str), t);
                  }
#line 13661 "CParse/parser.c"
    break;

  case 381: /* notso_direct_declarator: LPAREN LAND notso_direct_declarator RPAREN  */
#line 8703 "CParse/parser.y"
                                                                   {
		    SwigType *t = NewStringEmpty();
		    (yyval.decl) = (yyvsp[-1].decl);
		    SwigType_add_rvalue_reference(t);
		    swig4ada_declares(&(yyval.decl).type, t);
                  }
#line 13672 "CParse/parser.c"
    break;

  case 382: /* notso_direct_declarator: LPAREN pointer AND notso_direct_declarator RPAREN  */
#line 8709 "CParse/parser.y"
                                                                          {
		    (yyval.decl) = (yyvsp[-1].decl);
		    SwigType_add_reference((yyvsp[-3].type));
		    swig4ada_declares(&(yyval.decl).type, (yyvsp[-3].type));
                  }
#line 13682 "CParse/parser.c"
    break;

  case 383: /* notso_direct_declarator: LPAREN idcolon DSTAR declarator RPAREN  */
#line 8714 "CParse/parser.y"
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
#line 13698 "CParse/parser.c"
    break;

  case 384: /* notso_direct_declarator: LPAREN idcolon DSTAR type_qualifier declarator RPAREN  */
#line 8726 "CParse/parser.y"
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
#line 13714 "CParse/parser.c"
    break;

  case 385: /* notso_direct_declarator: LPAREN idcolon DSTAR abstract_declarator RPAREN  */
#line 8737 "CParse/parser.y"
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
#line 13729 "CParse/parser.c"
    break;

  case 386: /* notso_direct_declarator: LPAREN idcolon DSTAR type_qualifier abstract_declarator RPAREN  */
#line 8747 "CParse/parser.y"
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
#line 13745 "CParse/parser.c"
    break;

  case 387: /* notso_direct_declarator: notso_direct_declarator LBRACKET RBRACKET  */
#line 8758 "CParse/parser.y"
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
#line 13761 "CParse/parser.c"
    break;

  case 388: /* notso_direct_declarator: notso_direct_declarator LBRACKET expr RBRACKET  */
#line 8769 "CParse/parser.y"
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
#line 13777 "CParse/parser.c"
    break;

  case 389: /* notso_direct_declarator: notso_direct_declarator LPAREN parms RPAREN  */
#line 8780 "CParse/parser.y"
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
#line 13799 "CParse/parser.c"
    break;

  case 390: /* direct_declarator: idcolon  */
#line 8799 "CParse/parser.y"
                            {
                /* Note: This is non-standard C.  Template declarator is allowed to follow an identifier */
		 (yyval.decl) = default_decl;
                 (yyval.decl).id = Char((yyvsp[0].str));
                  }
#line 13809 "CParse/parser.c"
    break;

  case 391: /* direct_declarator: NOT idcolon  */
#line 8805 "CParse/parser.y"
                                {
		  (yyval.decl) = default_decl;
                  (yyval.decl).id = Char(NewStringf("~%s",(yyvsp[0].str)));
                  }
#line 13818 "CParse/parser.c"
    break;

  case 392: /* direct_declarator: LPAREN pointer direct_declarator RPAREN  */
#line 8818 "CParse/parser.y"
                                                                {
		    (yyval.decl) = (yyvsp[-1].decl);
		    if ((yyval.decl).type) {
		      SwigType_push((yyvsp[-2].type),(yyval.decl).type);
		      Delete((yyval.decl).type);
		    }
		    (yyval.decl).type = (yyvsp[-2].type);
                  }
#line 13831 "CParse/parser.c"
    break;

  case 393: /* direct_declarator: LPAREN pointer direct_declarator type_qualifier RPAREN  */
#line 8830 "CParse/parser.y"
                                                                               {
		    (yyval.decl) = (yyvsp[-2].decl);
		    swig4ada_qualified_function_returns(&(yyval.decl).type, (yyvsp[-1].str), (yyvsp[-3].type));
                  }
#line 13840 "CParse/parser.c"
    break;

  case 394: /* direct_declarator: LPAREN idcolon DSTAR direct_declarator type_qualifier RPAREN  */
#line 8835 "CParse/parser.y"
                                                                                     {
		    SwigType *t = NewStringEmpty();
		    (yyval.decl) = (yyvsp[-2].decl);
		    SwigType_add_memberpointer(t, (yyvsp[-4].str));
		    swig4ada_qualified_function_returns(&(yyval.decl).type, (yyvsp[-1].str), t);
                  }
#line 13851 "CParse/parser.c"
    break;

  case 395: /* direct_declarator: LPAREN AND direct_declarator RPAREN  */
#line 8841 "CParse/parser.y"
                                                            {     /* swig4ada: a function in the brackets returns the reference ('int (&f ()) [3];'). */
		    SwigType *t = NewStringEmpty();
                    (yyval.decl) = (yyvsp[-1].decl);
		    SwigType_add_reference(t);
		    swig4ada_declares(&(yyval.decl).type, t);
                  }
#line 13862 "CParse/parser.c"
    break;

  case 396: /* direct_declarator: LPAREN pointer AND direct_declarator RPAREN  */
#line 8847 "CParse/parser.y"
                                                                    {     /* swig4ada: 'int (*&r) (int)'. */
		    (yyval.decl) = (yyvsp[-1].decl);
		    SwigType_add_reference((yyvsp[-3].type));
		    swig4ada_declares(&(yyval.decl).type, (yyvsp[-3].type));
                  }
#line 13872 "CParse/parser.c"
    break;

  case 397: /* direct_declarator: LPAREN AND direct_declarator type_qualifier RPAREN  */
#line 8852 "CParse/parser.y"
                                                                           {     /* swig4ada: 'int (&f () const) [3];'. */
		    SwigType *t = NewStringEmpty();
		    (yyval.decl) = (yyvsp[-2].decl);
		    SwigType_add_reference(t);
		    swig4ada_qualified_function_returns(&(yyval.decl).type, (yyvsp[-1].str), t);
                  }
#line 13883 "CParse/parser.c"
    break;

  case 398: /* direct_declarator: LPAREN LAND direct_declarator RPAREN  */
#line 8858 "CParse/parser.y"
                                                             {     /* swig4ada: a function in the brackets returns the reference ('int (&f ()) [3];'). */
		    SwigType *t = NewStringEmpty();
                    (yyval.decl) = (yyvsp[-1].decl);
		    SwigType_add_rvalue_reference(t);
		    swig4ada_declares(&(yyval.decl).type, t);
                  }
#line 13894 "CParse/parser.c"
    break;

  case 399: /* direct_declarator: LPAREN idcolon DSTAR declarator RPAREN  */
#line 8864 "CParse/parser.y"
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
#line 13910 "CParse/parser.c"
    break;

  case 400: /* direct_declarator: LPAREN idcolon DSTAR type_qualifier declarator RPAREN  */
#line 8875 "CParse/parser.y"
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
#line 13927 "CParse/parser.c"
    break;

  case 401: /* direct_declarator: LPAREN idcolon DSTAR abstract_declarator RPAREN  */
#line 8887 "CParse/parser.y"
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
#line 13943 "CParse/parser.c"
    break;

  case 402: /* direct_declarator: LPAREN idcolon DSTAR type_qualifier abstract_declarator RPAREN  */
#line 8898 "CParse/parser.y"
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
#line 13960 "CParse/parser.c"
    break;

  case 403: /* direct_declarator: direct_declarator LBRACKET RBRACKET  */
#line 8910 "CParse/parser.y"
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
#line 13976 "CParse/parser.c"
    break;

  case 404: /* direct_declarator: direct_declarator LBRACKET expr RBRACKET  */
#line 8921 "CParse/parser.y"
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
#line 13992 "CParse/parser.c"
    break;

  case 405: /* direct_declarator: direct_declarator LPAREN parms RPAREN  */
#line 8932 "CParse/parser.y"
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
#line 14014 "CParse/parser.c"
    break;

  case 406: /* direct_declarator: OPERATOR ID LPAREN parms RPAREN  */
#line 8954 "CParse/parser.y"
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
#line 14030 "CParse/parser.c"
    break;

  case 407: /* abstract_declarator: pointer variadic_opt  */
#line 8967 "CParse/parser.y"
                                           {
		    (yyval.decl) = default_decl;
		    (yyval.decl).type = (yyvsp[-1].type);
		    if ((yyvsp[0].intvalue)) SwigType_add_variadic((yyval.decl).type);
                  }
#line 14040 "CParse/parser.c"
    break;

  case 408: /* abstract_declarator: pointer direct_abstract_declarator  */
#line 8972 "CParse/parser.y"
                                                       { 
                     (yyval.decl) = (yyvsp[0].decl);
                     SwigType_push((yyvsp[-1].type),(yyvsp[0].decl).type);
		     (yyval.decl).type = (yyvsp[-1].type);
		     Delete((yyvsp[0].decl).type);
                  }
#line 14051 "CParse/parser.c"
    break;

  case 409: /* abstract_declarator: pointer AND variadic_opt  */
#line 8978 "CParse/parser.y"
                                             {
		    (yyval.decl) = default_decl;
		    (yyval.decl).type = (yyvsp[-2].type);
		    SwigType_add_reference((yyval.decl).type);
		    if ((yyvsp[0].intvalue)) SwigType_add_variadic((yyval.decl).type);
		  }
#line 14062 "CParse/parser.c"
    break;

  case 410: /* abstract_declarator: pointer LAND variadic_opt  */
#line 8984 "CParse/parser.y"
                                              {
		    (yyval.decl) = default_decl;
		    (yyval.decl).type = (yyvsp[-2].type);
		    SwigType_add_rvalue_reference((yyval.decl).type);
		    if ((yyvsp[0].intvalue)) SwigType_add_variadic((yyval.decl).type);
		  }
#line 14073 "CParse/parser.c"
    break;

  case 411: /* abstract_declarator: pointer AND direct_abstract_declarator  */
#line 8990 "CParse/parser.y"
                                                           {
		    (yyval.decl) = (yyvsp[0].decl);
		    SwigType_add_reference((yyvsp[-2].type));
		    if ((yyval.decl).type) {
		      SwigType_push((yyvsp[-2].type),(yyval.decl).type);
		      Delete((yyval.decl).type);
		    }
		    (yyval.decl).type = (yyvsp[-2].type);
                  }
#line 14087 "CParse/parser.c"
    break;

  case 412: /* abstract_declarator: pointer LAND direct_abstract_declarator  */
#line 8999 "CParse/parser.y"
                                                            {
		    (yyval.decl) = (yyvsp[0].decl);
		    SwigType_add_rvalue_reference((yyvsp[-2].type));
		    if ((yyval.decl).type) {
		      SwigType_push((yyvsp[-2].type),(yyval.decl).type);
		      Delete((yyval.decl).type);
		    }
		    (yyval.decl).type = (yyvsp[-2].type);
                  }
#line 14101 "CParse/parser.c"
    break;

  case 414: /* abstract_declarator: AND direct_abstract_declarator  */
#line 9009 "CParse/parser.y"
                                                   {
		    (yyval.decl) = (yyvsp[0].decl);
		    (yyval.decl).type = NewStringEmpty();
		    SwigType_add_reference((yyval.decl).type);
		    if ((yyvsp[0].decl).type) {
		      SwigType_push((yyval.decl).type,(yyvsp[0].decl).type);
		      Delete((yyvsp[0].decl).type);
		    }
                  }
#line 14115 "CParse/parser.c"
    break;

  case 415: /* abstract_declarator: LAND direct_abstract_declarator  */
#line 9018 "CParse/parser.y"
                                                    {
		    (yyval.decl) = (yyvsp[0].decl);
		    (yyval.decl).type = NewStringEmpty();
		    SwigType_add_rvalue_reference((yyval.decl).type);
		    if ((yyvsp[0].decl).type) {
		      SwigType_push((yyval.decl).type,(yyvsp[0].decl).type);
		      Delete((yyvsp[0].decl).type);
		    }
                  }
#line 14129 "CParse/parser.c"
    break;

  case 416: /* abstract_declarator: AND variadic_opt  */
#line 9027 "CParse/parser.y"
                                     {
		    (yyval.decl) = default_decl;
                    (yyval.decl).type = NewStringEmpty();
		    SwigType_add_reference((yyval.decl).type);
		    if ((yyvsp[0].intvalue)) SwigType_add_variadic((yyval.decl).type);
                  }
#line 14140 "CParse/parser.c"
    break;

  case 417: /* abstract_declarator: LAND variadic_opt  */
#line 9033 "CParse/parser.y"
                                      {
		    (yyval.decl) = default_decl;
                    (yyval.decl).type = NewStringEmpty();
		    SwigType_add_rvalue_reference((yyval.decl).type);
		    if ((yyvsp[0].intvalue)) SwigType_add_variadic((yyval.decl).type);
                  }
#line 14151 "CParse/parser.c"
    break;

  case 418: /* abstract_declarator: idcolon DSTAR  */
#line 9039 "CParse/parser.y"
                                  { 
		    (yyval.decl) = default_decl;
		    (yyval.decl).type = NewStringEmpty();
                    SwigType_add_memberpointer((yyval.decl).type,(yyvsp[-1].str));
      	          }
#line 14161 "CParse/parser.c"
    break;

  case 419: /* abstract_declarator: idcolon DSTAR type_qualifier  */
#line 9044 "CParse/parser.y"
                                                 {
		    (yyval.decl) = default_decl;
		    (yyval.decl).type = NewStringEmpty();
		    SwigType_add_memberpointer((yyval.decl).type, (yyvsp[-2].str));
		    SwigType_push((yyval.decl).type, (yyvsp[0].str));
		  }
#line 14172 "CParse/parser.c"
    break;

  case 420: /* abstract_declarator: pointer idcolon DSTAR  */
#line 9050 "CParse/parser.y"
                                          { 
		    (yyval.decl) = default_decl;
		    SwigType *t = NewStringEmpty();
                    (yyval.decl).type = (yyvsp[-2].type);
		    SwigType_add_memberpointer(t,(yyvsp[-1].str));
		    SwigType_push((yyval.decl).type,t);
		    Delete(t);
                  }
#line 14185 "CParse/parser.c"
    break;

  case 421: /* abstract_declarator: pointer idcolon DSTAR direct_abstract_declarator  */
#line 9058 "CParse/parser.y"
                                                                     { 
		    (yyval.decl) = (yyvsp[0].decl);
		    SwigType_add_memberpointer((yyvsp[-3].type),(yyvsp[-2].str));
		    if ((yyval.decl).type) {
		      SwigType_push((yyvsp[-3].type),(yyval.decl).type);
		      Delete((yyval.decl).type);
		    }
		    (yyval.decl).type = (yyvsp[-3].type);
                  }
#line 14199 "CParse/parser.c"
    break;

  case 422: /* direct_abstract_declarator: direct_abstract_declarator LBRACKET RBRACKET  */
#line 9069 "CParse/parser.y"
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
#line 14215 "CParse/parser.c"
    break;

  case 423: /* direct_abstract_declarator: direct_abstract_declarator LBRACKET expr RBRACKET  */
#line 9080 "CParse/parser.y"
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
#line 14231 "CParse/parser.c"
    break;

  case 424: /* direct_abstract_declarator: LBRACKET RBRACKET  */
#line 9091 "CParse/parser.y"
                                      { 
		    (yyval.decl) = default_decl;
		    (yyval.decl).type = NewStringEmpty();
		    SwigType_add_array((yyval.decl).type,"");
                  }
#line 14241 "CParse/parser.c"
    break;

  case 425: /* direct_abstract_declarator: LBRACKET expr RBRACKET  */
#line 9096 "CParse/parser.y"
                                           { 
		    (yyval.decl) = default_decl;
		    (yyval.decl).type = NewStringEmpty();
		    SwigType_add_array((yyval.decl).type,(yyvsp[-1].dtype).val);
		  }
#line 14251 "CParse/parser.c"
    break;

  case 426: /* direct_abstract_declarator: LPAREN abstract_declarator RPAREN  */
#line 9101 "CParse/parser.y"
                                                      {
                    (yyval.decl) = (yyvsp[-1].decl);
		  }
#line 14259 "CParse/parser.c"
    break;

  case 427: /* direct_abstract_declarator: direct_abstract_declarator LPAREN parms RPAREN  */
#line 9104 "CParse/parser.y"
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
#line 14293 "CParse/parser.c"
    break;

  case 428: /* direct_abstract_declarator: direct_abstract_declarator LPAREN parms RPAREN qualifiers_of_a_type  */
#line 9133 "CParse/parser.y"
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
#line 14316 "CParse/parser.c"
    break;

  case 429: /* direct_abstract_declarator: LPAREN parms RPAREN  */
#line 9151 "CParse/parser.y"
                                        {
		    (yyval.decl) = default_decl;
                    (yyval.decl).type = NewStringEmpty();
                    SwigType_add_function((yyval.decl).type,(yyvsp[-1].pl));
		    (yyval.decl).parms = (yyvsp[-1].pl);
		    (yyval.decl).have_parms = 1;
                  }
#line 14328 "CParse/parser.c"
    break;

  case 430: /* direct_abstract_declarator: LPAREN parms RPAREN qualifiers_of_a_type  */
#line 9158 "CParse/parser.y"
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
#line 14343 "CParse/parser.c"
    break;

  case 431: /* pointer: pointer STAR type_qualifier  */
#line 9171 "CParse/parser.y"
                                             {
	     (yyval.type) = (yyvsp[-2].type);
             SwigType_add_pointer((yyval.type));
	     SwigType_push((yyval.type),(yyvsp[0].str));
           }
#line 14353 "CParse/parser.c"
    break;

  case 432: /* pointer: pointer STAR  */
#line 9176 "CParse/parser.y"
                              {
	     (yyval.type) = (yyvsp[-1].type);
	     SwigType_add_pointer((yyval.type));
	   }
#line 14362 "CParse/parser.c"
    break;

  case 433: /* pointer: STAR type_qualifier  */
#line 9180 "CParse/parser.y"
                                 {
	     (yyval.type) = NewStringEmpty();
	     SwigType_add_pointer((yyval.type));
	     SwigType_push((yyval.type),(yyvsp[0].str));
           }
#line 14372 "CParse/parser.c"
    break;

  case 434: /* pointer: STAR  */
#line 9185 "CParse/parser.y"
                  {
	     (yyval.type) = NewStringEmpty();
	     SwigType_add_pointer((yyval.type));
           }
#line 14381 "CParse/parser.c"
    break;

  case 435: /* further_member_pointer: idcolon DSTAR member_pointer_tail  */
#line 9195 "CParse/parser.y"
                                                           {
	     (yyval.type) = NewStringEmpty();
	     SwigType_add_memberpointer((yyval.type),(yyvsp[-2].str));
	     SwigType_push((yyval.type),(yyvsp[0].type));
	     Delete((yyvsp[0].type));
           }
#line 14392 "CParse/parser.c"
    break;

  case 436: /* further_member_pointer: pointer idcolon DSTAR member_pointer_tail  */
#line 9201 "CParse/parser.y"
                                                       {
	     (yyval.type) = (yyvsp[-3].type);
	     SwigType_add_memberpointer((yyval.type),(yyvsp[-2].str));
	     SwigType_push((yyval.type),(yyvsp[0].type));
	     Delete((yyvsp[0].type));
           }
#line 14403 "CParse/parser.c"
    break;

  case 438: /* member_pointer_tail: pointer AND  */
#line 9210 "CParse/parser.y"
                         {
	     (yyval.type) = (yyvsp[-1].type);
	     SwigType_add_reference((yyval.type));
           }
#line 14412 "CParse/parser.c"
    break;

  case 439: /* member_pointer_tail: type_qualifier AND  */
#line 9214 "CParse/parser.y"
                                {
	     (yyval.type) = (yyvsp[-1].str);
	     SwigType_add_reference((yyval.type));
           }
#line 14421 "CParse/parser.c"
    break;

  case 440: /* member_pointer_tail: type_qualifier pointer  */
#line 9218 "CParse/parser.y"
                                    {
	     (yyval.type) = (yyvsp[-1].str);
	     SwigType_push((yyval.type),(yyvsp[0].type));
	     Delete((yyvsp[0].type));
           }
#line 14431 "CParse/parser.c"
    break;

  case 441: /* member_pointer_tail: type_qualifier pointer AND  */
#line 9223 "CParse/parser.y"
                                        {
	     (yyval.type) = (yyvsp[-2].str);
	     SwigType_push((yyval.type),(yyvsp[-1].type));
	     SwigType_add_reference((yyval.type));
	     Delete((yyvsp[-1].type));
           }
#line 14442 "CParse/parser.c"
    break;

  case 443: /* unnamed_declarator: direct_abstract_declarator ELLIPSIS  */
#line 9232 "CParse/parser.y"
                                                 {     /* A pack of the types of functions, 'T (int)...'. */
	     (yyval.decl) = (yyvsp[-1].decl);
	     SwigType_add_variadic((yyval.decl).type);
           }
#line 14451 "CParse/parser.c"
    break;

  case 444: /* unnamed_declarator: idcolon DSTAR AND  */
#line 9236 "CParse/parser.y"
                               {     /* 'int C::*&' */
	     (yyval.decl) = default_decl;
	     (yyval.decl).type = NewStringEmpty();
	     SwigType_add_memberpointer((yyval.decl).type,(yyvsp[-2].str));
	     SwigType_add_reference((yyval.decl).type);
           }
#line 14462 "CParse/parser.c"
    break;

  case 445: /* unnamed_declarator: pointer idcolon DSTAR AND  */
#line 9242 "CParse/parser.y"
                                       {
	     (yyval.decl) = default_decl;
	     (yyval.decl).type = (yyvsp[-3].type);
	     SwigType_add_memberpointer((yyval.decl).type,(yyvsp[-2].str));
	     SwigType_add_reference((yyval.decl).type);
           }
#line 14473 "CParse/parser.c"
    break;

  case 446: /* unnamed_declarator: idcolon DSTAR direct_abstract_declarator  */
#line 9248 "CParse/parser.y"
                                                      {     /* 'int C::* [3]' */
	     (yyval.decl) = (yyvsp[0].decl);
	     SwigType *t = NewStringEmpty();
	     SwigType_add_memberpointer(t,(yyvsp[-2].str));
	     SwigType_push(t,(yyval.decl).type);
	     Delete((yyval.decl).type);
	     (yyval.decl).type = t;
           }
#line 14486 "CParse/parser.c"
    break;

  case 447: /* unnamed_declarator: idcolon DSTAR type_qualifier direct_abstract_declarator  */
#line 9256 "CParse/parser.y"
                                                                     {
	     (yyval.decl) = (yyvsp[0].decl);
	     SwigType *t = NewStringEmpty();
	     SwigType_add_memberpointer(t,(yyvsp[-3].str));
	     SwigType_push(t,(yyvsp[-1].str));
	     SwigType_push(t,(yyval.decl).type);
	     Delete((yyval.decl).type);
	     (yyval.decl).type = t;
           }
#line 14500 "CParse/parser.c"
    break;

  case 448: /* unnamed_declarator: further_member_pointer  */
#line 9265 "CParse/parser.y"
                                    {
	     (yyval.decl) = default_decl;
	     (yyval.decl).type = (yyvsp[0].type);
           }
#line 14509 "CParse/parser.c"
    break;

  case 449: /* unnamed_declarator: further_member_pointer direct_abstract_declarator  */
#line 9269 "CParse/parser.y"
                                                               {
	     (yyval.decl) = (yyvsp[0].decl);
	     SwigType_push((yyvsp[-1].type),(yyval.decl).type);
	     Delete((yyval.decl).type);
	     (yyval.decl).type = (yyvsp[-1].type);
           }
#line 14520 "CParse/parser.c"
    break;

  case 451: /* qualifiers_of_a_type: noexcept_of_a_type  */
#line 9281 "CParse/parser.y"
                                    {
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).qualifier = NewStringEmpty();
		  if ((yyvsp[0].intvalue)) swig4ada_add_noexcept((yyval.dtype).qualifier);
	       }
#line 14530 "CParse/parser.c"
    break;

  case 452: /* qualifiers_of_a_type: cv_ref_qualifier noexcept_of_a_type  */
#line 9286 "CParse/parser.y"
                                                     {
		  (yyval.dtype) = (yyvsp[-1].dtype);
		  if ((yyvsp[0].intvalue)) swig4ada_add_noexcept((yyval.dtype).qualifier);
	       }
#line 14539 "CParse/parser.c"
    break;

  case 453: /* noexcept_of_a_type: NOEXCEPT  */
#line 9292 "CParse/parser.y"
                                        { (yyval.intvalue) = 1; }
#line 14545 "CParse/parser.c"
    break;

  case 454: /* noexcept_of_a_type: NOEXCEPT LPAREN expr RPAREN  */
#line 9293 "CParse/parser.y"
                                             { (yyval.intvalue) = (yyvsp[-1].dtype).val && Equal((yyvsp[-1].dtype).val, "true"); }
#line 14551 "CParse/parser.c"
    break;

  case 455: /* cv_ref_qualifier: type_qualifier  */
#line 9297 "CParse/parser.y"
                                  {
		  (yyval.dtype).qualifier = (yyvsp[0].str);
	       }
#line 14559 "CParse/parser.c"
    break;

  case 456: /* cv_ref_qualifier: type_qualifier ref_qualifier  */
#line 9300 "CParse/parser.y"
                                              {
		  (yyval.dtype).qualifier = (yyvsp[-1].str);
		  (yyval.dtype).refqualifier = (yyvsp[0].str);
		  SwigType_push((yyval.dtype).qualifier, (yyvsp[0].str));
	       }
#line 14569 "CParse/parser.c"
    break;

  case 457: /* cv_ref_qualifier: ref_qualifier  */
#line 9305 "CParse/parser.y"
                               {
		  (yyval.dtype).qualifier = NewStringEmpty();
		  (yyval.dtype).refqualifier = (yyvsp[0].str);
		  SwigType_push((yyval.dtype).qualifier, (yyvsp[0].str));
	       }
#line 14579 "CParse/parser.c"
    break;

  case 458: /* ref_qualifier: AND  */
#line 9312 "CParse/parser.y"
                    {
	          (yyval.str) = NewStringEmpty();
	          SwigType_add_reference((yyval.str));
	       }
#line 14588 "CParse/parser.c"
    break;

  case 459: /* ref_qualifier: LAND  */
#line 9316 "CParse/parser.y"
                      {
	          (yyval.str) = NewStringEmpty();
	          SwigType_add_rvalue_reference((yyval.str));
	       }
#line 14597 "CParse/parser.c"
    break;

  case 460: /* type_qualifier: type_qualifier_raw  */
#line 9322 "CParse/parser.y"
                                    {
	          (yyval.str) = NewStringEmpty();
	          if ((yyvsp[0].id)) SwigType_add_qualifier((yyval.str),(yyvsp[0].id));
               }
#line 14606 "CParse/parser.c"
    break;

  case 461: /* type_qualifier: type_qualifier type_qualifier_raw  */
#line 9326 "CParse/parser.y"
                                                       {
		  (yyval.str) = (yyvsp[-1].str);
	          if ((yyvsp[0].id)) SwigType_add_qualifier((yyval.str),(yyvsp[0].id));
               }
#line 14615 "CParse/parser.c"
    break;

  case 462: /* type_qualifier_raw: CONST_QUAL  */
#line 9332 "CParse/parser.y"
                                 { (yyval.id) = "const"; }
#line 14621 "CParse/parser.c"
    break;

  case 463: /* type_qualifier_raw: VOLATILE  */
#line 9333 "CParse/parser.y"
                               { (yyval.id) = "volatile"; }
#line 14627 "CParse/parser.c"
    break;

  case 464: /* type_qualifier_raw: REGISTER  */
#line 9334 "CParse/parser.y"
                               { (yyval.id) = 0; }
#line 14633 "CParse/parser.c"
    break;

  case 465: /* type: rawtype  */
#line 9340 "CParse/parser.y"
                                    {
                   (yyval.type) = (yyvsp[0].type);
                   Replace((yyval.type),"typename ","", DOH_REPLACE_ANY);
                }
#line 14642 "CParse/parser.c"
    break;

  case 466: /* rawtype: type_qualifier type_right  */
#line 9346 "CParse/parser.y"
                                           {
                   (yyval.type) = (yyvsp[0].type);
	           qualify_type((yyval.type),(yyvsp[-1].str));
               }
#line 14651 "CParse/parser.c"
    break;

  case 468: /* rawtype: type_right type_qualifier  */
#line 9351 "CParse/parser.y"
                                           {
		  (yyval.type) = (yyvsp[-1].type);
	          qualify_type((yyval.type),(yyvsp[0].str));
	       }
#line 14660 "CParse/parser.c"
    break;

  case 469: /* rawtype: type_right CONSTEXPR  */
#line 9355 "CParse/parser.y"
                                      {
		  /* swig4ada: the specifiers of a declaration may come in any order, and 'constexpr' after the type is
		     as it is ahead of it. Upstream's grammar has it ahead alone, and took the other for a syntax error,
		     which ended the reading of the header. */
		  (yyval.type) = (yyvsp[-1].type);
		  constexpr_after_type = 1;
	       }
#line 14672 "CParse/parser.c"
    break;

  case 470: /* rawtype: type_qualifier type_right type_qualifier  */
#line 9362 "CParse/parser.y"
                                                                                            {
		  (yyval.type) = (yyvsp[-1].type);
	          qualify_type((yyval.type),(yyvsp[0].str));
	          qualify_type((yyval.type),(yyvsp[-2].str));
	       }
#line 14682 "CParse/parser.c"
    break;

  case 471: /* rawtype: rawtype ELLIPSIS  */
#line 9367 "CParse/parser.y"
                                      {
		  (yyval.type) = (yyvsp[-1].type);
		  SwigType_add_variadic((yyval.type));
	       }
#line 14691 "CParse/parser.c"
    break;

  case 475: /* type_right: c_enum_key idcolon  */
#line 9376 "CParse/parser.y"
                                    { (yyval.type) = NewStringf("enum %s", (yyvsp[0].str)); }
#line 14697 "CParse/parser.c"
    break;

  case 476: /* type_right: idcolon  */
#line 9378 "CParse/parser.y"
                                   {
		  (yyval.type) = (yyvsp[0].str);
               }
#line 14705 "CParse/parser.c"
    break;

  case 477: /* type_right: cpptype idcolon  */
#line 9381 "CParse/parser.y"
                                           {
		 (yyval.type) = NewStringf("%s %s", (yyvsp[-1].type), (yyvsp[0].str));
               }
#line 14713 "CParse/parser.c"
    break;

  case 479: /* type_right: TYPENAME decltype  */
#line 9385 "CParse/parser.y"
                                   { (yyval.type) = (yyvsp[0].type); }
#line 14719 "CParse/parser.c"
    break;

  case 481: /* decltype: decltype_alone NONID DCOLON idtemplatetemplate  */
#line 9391 "CParse/parser.y"
                                                                {
		 (yyval.type) = NewStringf("%s::%s", (yyvsp[-3].type), (yyvsp[0].str));
	       }
#line 14727 "CParse/parser.c"
    break;

  case 482: /* decltype: decltype_alone NONID DCOLON idtemplatetemplate idcolontail  */
#line 9394 "CParse/parser.y"
                                                                            {
		 (yyval.type) = NewStringf("%s::%s%s", (yyvsp[-4].type), (yyvsp[-1].str), (yyvsp[0].str));
		 Delete((yyvsp[0].str));
	       }
#line 14736 "CParse/parser.c"
    break;

  case 483: /* @18: %empty  */
#line 9400 "CParse/parser.y"
                                      {
		 (yyval.str) = get_raw_text_balanced('(', ')');
		 if (!(yyval.str)) {     /* swig4ada: at the line of it, and not at the end of the input. */
		   Swig_error(cparse_file, cparse_line, "Missing ')'. Reached end of input.\n");
		   Exit(EXIT_FAILURE);
		 }
	       }
#line 14748 "CParse/parser.c"
    break;

  case 484: /* @19: %empty  */
#line 9406 "CParse/parser.y"
                                 {
		 (yyval.intvalue) = bracket_depth();     /* swig4ada */
	       }
#line 14756 "CParse/parser.c"
    break;

  case 485: /* decltype_alone: DECLTYPE LPAREN @18 @19 decltypeexpr  */
#line 9408 "CParse/parser.y"
                              {
		 String *expr = (yyvsp[-2].str);
		 if ((yyvsp[0].type)) {
		   (yyval.type) = (yyvsp[0].type);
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
#line 14775 "CParse/parser.c"
    break;

  case 486: /* decltypeexpr: expr RPAREN  */
#line 9424 "CParse/parser.y"
                             {
		 (yyval.type) = deduce_type(&(yyvsp[-1].dtype));
	       }
#line 14783 "CParse/parser.c"
    break;

  case 487: /* decltypeexpr: error  */
#line 9427 "CParse/parser.y"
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
#line 14803 "CParse/parser.c"
    break;

  case 488: /* primitive_type: primitive_type_list  */
#line 9444 "CParse/parser.y"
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
#line 14832 "CParse/parser.c"
    break;

  case 490: /* primitive_type_list: type_specifier primitive_type_list  */
#line 9471 "CParse/parser.y"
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
#line 14888 "CParse/parser.c"
    break;

  case 491: /* type_specifier: TYPE_INT  */
#line 9525 "CParse/parser.y"
                          { 
		    (yyval.ptype).type = NewString("int");
                    (yyval.ptype).us = 0;
               }
#line 14897 "CParse/parser.c"
    break;

  case 492: /* type_specifier: TYPE_SHORT  */
#line 9529 "CParse/parser.y"
                            { 
                    (yyval.ptype).type = NewString("short");
                    (yyval.ptype).us = 0;
                }
#line 14906 "CParse/parser.c"
    break;

  case 493: /* type_specifier: TYPE_LONG  */
#line 9533 "CParse/parser.y"
                           { 
                    (yyval.ptype).type = NewString("long");
                    (yyval.ptype).us = 0;
                }
#line 14915 "CParse/parser.c"
    break;

  case 494: /* type_specifier: TYPE_CHAR  */
#line 9537 "CParse/parser.y"
                           { 
                    (yyval.ptype).type = NewString("char");
                    (yyval.ptype).us = 0;
                }
#line 14924 "CParse/parser.c"
    break;

  case 495: /* type_specifier: TYPE_WCHAR  */
#line 9541 "CParse/parser.y"
                            { 
                    (yyval.ptype).type = NewString("wchar_t");
                    (yyval.ptype).us = 0;
                }
#line 14933 "CParse/parser.c"
    break;

  case 496: /* type_specifier: TYPE_FLOAT  */
#line 9545 "CParse/parser.y"
                            { 
                    (yyval.ptype).type = NewString("float");
                    (yyval.ptype).us = 0;
                }
#line 14942 "CParse/parser.c"
    break;

  case 497: /* type_specifier: TYPE_DOUBLE  */
#line 9549 "CParse/parser.y"
                             { 
                    (yyval.ptype).type = NewString("double");
                    (yyval.ptype).us = 0;
                }
#line 14951 "CParse/parser.c"
    break;

  case 498: /* type_specifier: TYPE_SIGNED  */
#line 9553 "CParse/parser.y"
                             { 
                    (yyval.ptype).us = NewString("signed");
                    (yyval.ptype).type = 0;
                }
#line 14960 "CParse/parser.c"
    break;

  case 499: /* type_specifier: TYPE_UNSIGNED  */
#line 9557 "CParse/parser.y"
                               { 
                    (yyval.ptype).us = NewString("unsigned");
                    (yyval.ptype).type = 0;
                }
#line 14969 "CParse/parser.c"
    break;

  case 500: /* type_specifier: TYPE_COMPLEX  */
#line 9561 "CParse/parser.y"
                              { 
                    (yyval.ptype).type = NewString("_Complex");
                    (yyval.ptype).us = 0;
                }
#line 14978 "CParse/parser.c"
    break;

  case 501: /* type_specifier: TYPE_NON_ISO_INT8  */
#line 9565 "CParse/parser.y"
                                   { 
                    (yyval.ptype).type = NewString("__int8");
                    (yyval.ptype).us = 0;
                }
#line 14987 "CParse/parser.c"
    break;

  case 502: /* type_specifier: TYPE_NON_ISO_INT16  */
#line 9569 "CParse/parser.y"
                                    { 
                    (yyval.ptype).type = NewString("__int16");
                    (yyval.ptype).us = 0;
                }
#line 14996 "CParse/parser.c"
    break;

  case 503: /* type_specifier: TYPE_NON_ISO_INT32  */
#line 9573 "CParse/parser.y"
                                    { 
                    (yyval.ptype).type = NewString("__int32");
                    (yyval.ptype).us = 0;
                }
#line 15005 "CParse/parser.c"
    break;

  case 504: /* type_specifier: TYPE_NON_ISO_INT64  */
#line 9577 "CParse/parser.y"
                                    { 
                    (yyval.ptype).type = NewString("__int64");
                    (yyval.ptype).us = 0;
                }
#line 15014 "CParse/parser.c"
    break;

  case 509: /* deleted_definition: DELETE_KW  */
#line 9592 "CParse/parser.y"
                               {
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = NewString("delete");
		  (yyval.dtype).type = T_STRING;
		}
#line 15024 "CParse/parser.c"
    break;

  case 510: /* explicit_default: DEFAULT  */
#line 9600 "CParse/parser.y"
                           {
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = NewString("default");
		  (yyval.dtype).type = T_STRING;
		}
#line 15034 "CParse/parser.c"
    break;

  case 512: /* ename: %empty  */
#line 9610 "CParse/parser.y"
                         { (yyval.id) = 0; }
#line 15040 "CParse/parser.c"
    break;

  case 519: /* enumlist: enumlist_item  */
#line 9635 "CParse/parser.y"
                                {
		  Setattr((yyvsp[0].node),"_last",(yyvsp[0].node));
		  (yyval.node) = (yyvsp[0].node);
		}
#line 15049 "CParse/parser.c"
    break;

  case 520: /* enumlist: enumlist_item DOXYGENPOSTSTRING  */
#line 9639 "CParse/parser.y"
                                                  {
		  Setattr((yyvsp[-1].node),"_last",(yyvsp[-1].node));
		  set_comment((yyvsp[-1].node), (yyvsp[0].str));
		  (yyval.node) = (yyvsp[-1].node);
		}
#line 15059 "CParse/parser.c"
    break;

  case 521: /* enumlist: enumlist_item DOXYGENSTRING  */
#line 9644 "CParse/parser.y"
                                              {
		  Setattr((yyvsp[-1].node), "_last", (yyvsp[-1].node));
		  /* Misplaced doxygen string, attach it to previous parameter, like Doxygen does */
		  set_comment((yyvsp[-1].node), (yyvsp[0].str));
		  (yyval.node) = (yyvsp[-1].node);
		}
#line 15070 "CParse/parser.c"
    break;

  case 522: /* enumlist: enumlist_item COMMA enumlist  */
#line 9650 "CParse/parser.y"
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
#line 15085 "CParse/parser.c"
    break;

  case 523: /* enumlist: enumlist_item DOXYGENPOSTSTRING COMMA enumlist  */
#line 9660 "CParse/parser.y"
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
#line 15101 "CParse/parser.c"
    break;

  case 524: /* enumlist: enumlist_item COMMA DOXYGENPOSTSTRING enumlist  */
#line 9671 "CParse/parser.y"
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
#line 15117 "CParse/parser.c"
    break;

  case 525: /* enumlist: optional_ignored_defines  */
#line 9682 "CParse/parser.y"
                                           {
		  (yyval.node) = 0;
		}
#line 15125 "CParse/parser.c"
    break;

  case 526: /* enumlist_item: optional_ignored_defines edecl_with_dox optional_ignored_defines  */
#line 9687 "CParse/parser.y"
                                                                                   {
		  (yyval.node) = (yyvsp[-1].node);
		}
#line 15133 "CParse/parser.c"
    break;

  case 528: /* edecl_with_dox: DOXYGENSTRING edecl  */
#line 9693 "CParse/parser.y"
                                      {
		  (yyval.node) = (yyvsp[0].node);
		  set_comment((yyvsp[0].node), (yyvsp[-1].str));
		}
#line 15142 "CParse/parser.c"
    break;

  case 529: /* edecl: identifier  */
#line 9699 "CParse/parser.y"
                             {
		   SwigType *type = NewSwigType(T_INT);
		   (yyval.node) = new_node("enumitem");
		   Setattr((yyval.node),"name",(yyvsp[0].id));
		   Setattr((yyval.node),"type",type);
		   SetFlag((yyval.node),"feature:immutable");
		   Delete(type);
		 }
#line 15155 "CParse/parser.c"
    break;

  case 530: /* edecl: identifier EQUAL optional_enum_value_defines etype  */
#line 9707 "CParse/parser.y"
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
#line 15177 "CParse/parser.c"
    break;

  case 531: /* etype: expr  */
#line 9726 "CParse/parser.y"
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
#line 15196 "CParse/parser.c"
    break;

  case 533: /* expr: type  */
#line 9745 "CParse/parser.y"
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
#line 15232 "CParse/parser.c"
    break;

  case 536: /* exprmem: idcolon ARROW ID  */
#line 9784 "CParse/parser.y"
                                  {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s->%s", (yyvsp[-2].str), (yyvsp[0].id));
	       }
#line 15241 "CParse/parser.c"
    break;

  case 537: /* exprmem: exprmem ARROW ID  */
#line 9788 "CParse/parser.y"
                                      {
		 (yyval.dtype) = (yyvsp[-2].dtype);
		 Printf((yyval.dtype).val, "->%s", (yyvsp[0].id));
	       }
#line 15250 "CParse/parser.c"
    break;

  case 538: /* exprmem: idcolon PERIOD ID  */
#line 9792 "CParse/parser.y"
                                   {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s.%s", (yyvsp[-2].str), (yyvsp[0].id));
	       }
#line 15259 "CParse/parser.c"
    break;

  case 539: /* exprmem: exprmem PERIOD ID  */
#line 9796 "CParse/parser.y"
                                       {
		 (yyval.dtype) = (yyvsp[-2].dtype);
		 Printf((yyval.dtype).val, ".%s", (yyvsp[0].id));
	       }
#line 15268 "CParse/parser.c"
    break;

  case 540: /* exprmem: exprmem LPAREN  */
#line 9800 "CParse/parser.y"
                                    {
		 if (skip_balanced('(', ')') < 0) Exit(EXIT_FAILURE);
		 (yyval.dtype) = (yyvsp[-1].dtype);
		 append_expr_from_scanner((yyval.dtype).val);
	       }
#line 15278 "CParse/parser.c"
    break;

  case 541: /* exprmem: LAMBDA  */
#line 9805 "CParse/parser.y"
                        {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).type = T_UNKNOWN;
		 (yyval.dtype).val = NewString((yyvsp[0].id));
		 swig4ada_part_the_brackets((yyval.dtype).val);
	       }
#line 15289 "CParse/parser.c"
    break;

  case 542: /* exprmem: NAMED_CAST less_valparms_greater opens_a_call  */
#line 9811 "CParse/parser.y"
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
#line 15308 "CParse/parser.c"
    break;

  case 543: /* exprmem: NAME_LPAREN idcolon RPAREN LPAREN  */
#line 9825 "CParse/parser.y"
                                                   {     /* swig4ada: '(L::max) ()' */
		 SwigType *qty = Swig_symbol_type_qualify((yyvsp[-2].str), 0);
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).type = T_UNKNOWN;
		 if (skip_balanced('(', ')') < 0) Exit(EXIT_FAILURE);
		 (yyval.dtype).val = NewStringf("(%s)", SwigType_namestr(qty));
		 append_expr_from_scanner((yyval.dtype).val);
		 Delete(qty);
	       }
#line 15322 "CParse/parser.c"
    break;

  case 544: /* exprmem: type opens_a_call  */
#line 9834 "CParse/parser.y"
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
#line 15352 "CParse/parser.c"
    break;

  case 545: /* exprmem: type LBRACE  */
#line 9859 "CParse/parser.y"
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
#line 15373 "CParse/parser.c"
    break;

  case 548: /* constraint_or: constraint_or LOR constraint_and  */
#line 9902 "CParse/parser.y"
                                                  {
                    (yyval.node) = Constraint_combine("or", (yyvsp[-2].node), (yyvsp[0].node));
                 }
#line 15381 "CParse/parser.c"
    break;

  case 550: /* constraint_and: constraint_and LAND constraint_primary  */
#line 9908 "CParse/parser.y"
                                                        {
                    (yyval.node) = Constraint_combine("and", (yyvsp[-2].node), (yyvsp[0].node));
                 }
#line 15389 "CParse/parser.c"
    break;

  case 551: /* constraint_primary: idcolon  */
#line 9913 "CParse/parser.y"
                             {
                    /* idcolon's value is a SwigType encoded concept-id (e.g. 'AllNumeric<(T,v.Rest)>'),
                       so it lives on a "type" attribute, not "name". */
                    (yyval.node) = Constraint_new_atom("concept-id");
                    Setattr((yyval.node), "type", (yyvsp[0].str));
                 }
#line 15400 "CParse/parser.c"
    break;

  case 552: /* @20: %empty  */
#line 9919 "CParse/parser.y"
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
#line 15420 "CParse/parser.c"
    break;

  case 553: /* constraint_primary: LPAREN @20  */
#line 9933 "CParse/parser.y"
                         {
                    (yyval.node) = (yyvsp[0].node);
                 }
#line 15428 "CParse/parser.c"
    break;

  case 554: /* constraint_primary: NUM_BOOL  */
#line 9936 "CParse/parser.y"
                          {     /* swig4ada: 'requires true', as upstream has it since its 4.6.0. */
                    (yyval.node) = Constraint_new_atom("expression");
                    Setattr((yyval.node), "value", (yyvsp[0].dtype).val);
                 }
#line 15437 "CParse/parser.c"
    break;

  case 555: /* constraint_primary: requires_expression  */
#line 9940 "CParse/parser.y"
                                     {
                    (yyval.node) = Constraint_new_atom("requires-expression");
                    appendChild((yyval.node), (yyvsp[0].node));
                 }
#line 15446 "CParse/parser.c"
    break;

  case 556: /* requires_expression: REQUIRES requirement_parameter_list_opt requirement_body  */
#line 9946 "CParse/parser.y"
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
#line 15466 "CParse/parser.c"
    break;

  case 557: /* requirement_parameter_list_opt: LPAREN parms RPAREN  */
#line 9963 "CParse/parser.y"
                                                     {
                    (yyval.pl) = (yyvsp[-1].pl);
                 }
#line 15474 "CParse/parser.c"
    break;

  case 558: /* requirement_parameter_list_opt: %empty  */
#line 9966 "CParse/parser.y"
                        {
                    (yyval.pl) = 0;
                 }
#line 15482 "CParse/parser.c"
    break;

  case 559: /* requirement_body: LBRACE  */
#line 9971 "CParse/parser.y"
                          {
                    if (skip_balanced('{', '}') < 0) Exit(EXIT_FAILURE);
                    (yyval.node) = parse_requirement_seq(scanner_ccode);
                 }
#line 15491 "CParse/parser.c"
    break;

  case 562: /* exprsimple: string  */
#line 9980 "CParse/parser.y"
                        {
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).stringval = (yyvsp[0].str);
		  (yyval.dtype).val = NewStringf("\"%(escape)s\"", (yyvsp[0].str));
		  (yyval.dtype).type = T_STRING;
	       }
#line 15502 "CParse/parser.c"
    break;

  case 563: /* exprsimple: wstring  */
#line 9986 "CParse/parser.y"
                         {
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).stringval = (yyvsp[0].str);
		  (yyval.dtype).val = NewStringf("L\"%(escape)s\"", (yyvsp[0].str));
		  (yyval.dtype).type = T_WSTRING;
	       }
#line 15513 "CParse/parser.c"
    break;

  case 564: /* exprsimple: CHARCONST  */
#line 9992 "CParse/parser.y"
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
#line 15531 "CParse/parser.c"
    break;

  case 565: /* exprsimple: WCHARCONST  */
#line 10005 "CParse/parser.y"
                            {
		  /* swig4ada: the literal is written with its own prefix ('u', 'U', 'u8'), where upstream writes each as
		   * 'L'...'': the Ada module tells a character of UTF-16 or of UTF-32 from a wide one by it. */
		  String *prefix = Getmeta((yyvsp[0].str), "prefix");
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).stringval = (yyvsp[0].str);
		  (yyval.dtype).val = NewStringf("%s'%(escape)s'", (prefix && Len(prefix)) ? Char(prefix) : "L", (yyvsp[0].str));
		  (yyval.dtype).type = T_WCHAR;
	       }
#line 15545 "CParse/parser.c"
    break;

  case 566: /* exprsimple: SIZEOF LPAREN  */
#line 10020 "CParse/parser.y"
                               {
		  if (skip_balanced('(', ')') < 0) Exit(EXIT_FAILURE);
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = NewString("sizeof");
		  append_expr_from_scanner((yyval.dtype).val);
		  (yyval.dtype).type = T_ULONG;
               }
#line 15557 "CParse/parser.c"
    break;

  case 567: /* exprsimple: ALIGNOF LPAREN  */
#line 10028 "CParse/parser.y"
                                {
		  if (skip_balanced('(', ')') < 0) Exit(EXIT_FAILURE);
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = NewString("alignof");
		  append_expr_from_scanner((yyval.dtype).val);
		  (yyval.dtype).type = T_ULONG;
	       }
#line 15569 "CParse/parser.c"
    break;

  case 568: /* exprsimple: NOEXCEPT LPAREN  */
#line 10036 "CParse/parser.y"
                                 {
		  if (skip_balanced('(', ')') < 0) Exit(EXIT_FAILURE);
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = NewString("noexcept");
		  append_expr_from_scanner((yyval.dtype).val);
		  (yyval.dtype).type = T_BOOL;
	       }
#line 15581 "CParse/parser.c"
    break;

  case 569: /* exprsimple: SIZEOF ELLIPSIS LPAREN identifier RPAREN  */
#line 10043 "CParse/parser.y"
                                                          {
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = NewStringf("sizeof...(%s)", (yyvsp[-1].id));
		  (yyval.dtype).type = T_ULONG;
               }
#line 15591 "CParse/parser.c"
    break;

  case 570: /* exprsimple: SIZEOF exprsimple  */
#line 10053 "CParse/parser.y"
                                       {
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = NewStringf("sizeof(%s)", (yyvsp[0].dtype).val);
		  (yyval.dtype).type = T_ULONG;
	       }
#line 15601 "CParse/parser.c"
    break;

  case 573: /* valexpr: requires_expression  */
#line 10071 "CParse/parser.y"
                                     {
		    (yyval.dtype) = default_dtype;
		    (yyval.dtype).val = NewString("");
		    (yyval.dtype).type = T_BOOL;
		    Delete((yyvsp[0].node));
	       }
#line 15612 "CParse/parser.c"
    break;

  case 574: /* valexpr: INCREMENT expr  */
#line 10079 "CParse/parser.y"
                                             {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s%s", (yyvsp[-1].id), (yyvsp[0].dtype).val);
		 (yyval.dtype).type = T_UNKNOWN;
	       }
#line 15622 "CParse/parser.c"
    break;

  case 575: /* valexpr: expr INCREMENT  */
#line 10084 "CParse/parser.y"
                                    {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s%s", (yyvsp[-1].dtype).val, (yyvsp[0].id));
		 (yyval.dtype).type = T_UNKNOWN;
	       }
#line 15632 "CParse/parser.c"
    break;

  case 576: /* valexpr: LPAREN exprcomma RPAREN  */
#line 10091 "CParse/parser.y"
                                                    {
		 (yyval.dtype) = (yyvsp[-1].dtype);
		 (yyval.dtype).val = NewStringf("(%s)", (yyvsp[-1].dtype).val);
	       }
#line 15641 "CParse/parser.c"
    break;

  case 577: /* valexpr: LPAREN expr RPAREN  */
#line 10097 "CParse/parser.y"
                                                {
	            (yyval.dtype) = default_dtype;
		    (yyval.dtype).val = NewStringf("(%s)",(yyvsp[-1].dtype).val);
		    (yyval.dtype).stringval = Copy((yyvsp[-1].dtype).stringval);
		    (yyval.dtype).numval = Copy((yyvsp[-1].dtype).numval);
		    (yyval.dtype).type = (yyvsp[-1].dtype).type;
		    (yyval.dtype).standard_type = (yyvsp[-1].dtype).standard_type;     /* swig4ada */
	       }
#line 15654 "CParse/parser.c"
    break;

  case 578: /* valexpr: LPAREN expr RPAREN expr  */
#line 10108 "CParse/parser.y"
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
#line 15698 "CParse/parser.c"
    break;

  case 579: /* valexpr: LPAREN expr pointer RPAREN expr  */
#line 10147 "CParse/parser.y"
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
#line 15713 "CParse/parser.c"
    break;

  case 580: /* valexpr: LPAREN expr AND RPAREN expr  */
#line 10157 "CParse/parser.y"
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
#line 15728 "CParse/parser.c"
    break;

  case 581: /* valexpr: LPAREN expr LAND RPAREN expr  */
#line 10167 "CParse/parser.y"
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
#line 15743 "CParse/parser.c"
    break;

  case 582: /* valexpr: LPAREN expr pointer AND RPAREN expr  */
#line 10177 "CParse/parser.y"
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
#line 15759 "CParse/parser.c"
    break;

  case 583: /* valexpr: LPAREN expr pointer LAND RPAREN expr  */
#line 10188 "CParse/parser.y"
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
#line 15775 "CParse/parser.c"
    break;

  case 584: /* valexpr: AND expr  */
#line 10199 "CParse/parser.y"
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
#line 15801 "CParse/parser.c"
    break;

  case 585: /* valexpr: STAR expr  */
#line 10220 "CParse/parser.y"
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
#line 15827 "CParse/parser.c"
    break;

  case 596: /* exprcomma: expr COMMA expr  */
#line 10256 "CParse/parser.y"
                                           {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s,%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = (yyvsp[0].dtype).type;
	       }
#line 15837 "CParse/parser.c"
    break;

  case 597: /* exprcomma: exprcomma COMMA expr  */
#line 10261 "CParse/parser.y"
                                                {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s,%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = (yyvsp[0].dtype).type;
	       }
#line 15847 "CParse/parser.c"
    break;

  case 598: /* exprcompound: expr ASSIGNMENT expr  */
#line 10268 "CParse/parser.y"
                                                {     /* swig4ada: likewise not worked out. */
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s%s%s", (yyvsp[-2].dtype).val, (yyvsp[-1].id), (yyvsp[0].dtype).val);
		 (yyval.dtype).type = T_UNKNOWN;
	       }
#line 15857 "CParse/parser.c"
    break;

  case 599: /* exprcompound: expr ARROWSTAR expr  */
#line 10273 "CParse/parser.y"
                                               {     /* swig4ada: upstream's scanner ends the run on a '->*'. */
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s->*%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = T_UNKNOWN;
	       }
#line 15867 "CParse/parser.c"
    break;

  case 600: /* exprcompound: expr PLUS expr  */
#line 10278 "CParse/parser.y"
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
#line 15883 "CParse/parser.c"
    break;

  case 601: /* exprcompound: expr MINUS expr  */
#line 10289 "CParse/parser.y"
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
#line 15899 "CParse/parser.c"
    break;

  case 602: /* exprcompound: expr STAR expr  */
#line 10300 "CParse/parser.y"
                                          {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s*%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
	       }
#line 15909 "CParse/parser.c"
    break;

  case 603: /* exprcompound: expr SLASH expr  */
#line 10305 "CParse/parser.y"
                                           {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s/%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
	       }
#line 15919 "CParse/parser.c"
    break;

  case 604: /* exprcompound: expr MODULO expr  */
#line 10310 "CParse/parser.y"
                                            {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s%%%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
	       }
#line 15929 "CParse/parser.c"
    break;

  case 605: /* exprcompound: expr AND expr  */
#line 10315 "CParse/parser.y"
                                         {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s&%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
	       }
#line 15939 "CParse/parser.c"
    break;

  case 606: /* exprcompound: expr OR expr  */
#line 10320 "CParse/parser.y"
                                        {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s|%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
	       }
#line 15949 "CParse/parser.c"
    break;

  case 607: /* exprcompound: expr XOR expr  */
#line 10325 "CParse/parser.y"
                                         {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s^%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
	       }
#line 15959 "CParse/parser.c"
    break;

  case 608: /* exprcompound: expr LSHIFT expr  */
#line 10330 "CParse/parser.y"
                                            {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s << %s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 15969 "CParse/parser.c"
    break;

  case 609: /* exprcompound: expr RSHIFT expr  */
#line 10335 "CParse/parser.y"
                                            {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s >> %s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 15979 "CParse/parser.c"
    break;

  case 610: /* exprcompound: expr LAND expr  */
#line 10340 "CParse/parser.y"
                                          {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s&&%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 15989 "CParse/parser.c"
    break;

  case 611: /* exprcompound: expr STAR_OPERATOR expr  */
#line 10345 "CParse/parser.y"
                                                   {     /* swig4ada: one which may not be taken for a pointer, and the next two. */
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s*%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
	       }
#line 15999 "CParse/parser.c"
    break;

  case 612: /* exprcompound: expr AND_OPERATOR expr  */
#line 10350 "CParse/parser.y"
                                                  {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s&%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
	       }
#line 16009 "CParse/parser.c"
    break;

  case 613: /* exprcompound: expr LAND_OPERATOR expr  */
#line 10355 "CParse/parser.y"
                                                   {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s&&%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 16019 "CParse/parser.c"
    break;

  case 614: /* exprcompound: expr LOR expr  */
#line 10360 "CParse/parser.y"
                                         {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s||%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 16029 "CParse/parser.c"
    break;

  case 615: /* exprcompound: expr EQUALTO expr  */
#line 10365 "CParse/parser.y"
                                             {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s==%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 16039 "CParse/parser.c"
    break;

  case 616: /* exprcompound: expr NOTEQUALTO expr  */
#line 10370 "CParse/parser.y"
                                                {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s!=%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 16049 "CParse/parser.c"
    break;

  case 617: /* exprcompound: LPAREN expr GREATERTHAN expr RPAREN  */
#line 10379 "CParse/parser.y"
                                                               {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("(%s > %s)", (yyvsp[-3].dtype).val, (yyvsp[-1].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 16059 "CParse/parser.c"
    break;

  case 618: /* exprcompound: LPAREN exprsimple LESSTHAN expr RPAREN  */
#line 10390 "CParse/parser.y"
                                                                  {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("(%s < %s)", (yyvsp[-3].dtype).val, (yyvsp[-1].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 16069 "CParse/parser.c"
    break;

  case 619: /* exprcompound: expr GREATERTHAN_OPERATOR expr  */
#line 10395 "CParse/parser.y"
                                                          {     /* swig4ada: and the next. */
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s > %s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 16079 "CParse/parser.c"
    break;

  case 620: /* exprcompound: expr LESSTHAN_OPERATOR expr  */
#line 10400 "CParse/parser.y"
                                                       {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s < %s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 16089 "CParse/parser.c"
    break;

  case 621: /* exprcompound: expr GREATERTHANOREQUALTO expr  */
#line 10405 "CParse/parser.y"
                                                          {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s >= %s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 16099 "CParse/parser.c"
    break;

  case 622: /* exprcompound: expr LESSTHANOREQUALTO expr  */
#line 10410 "CParse/parser.y"
                                                       {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s <= %s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 16109 "CParse/parser.c"
    break;

  case 623: /* exprcompound: LPAREN ELLIPSIS fold_operator expr RPAREN  */
#line 10428 "CParse/parser.y"
                                                                           {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("(...%s%s)", (yyvsp[-2].id), (yyvsp[-1].dtype).val);
		 (yyval.dtype).type = !strcmp((yyvsp[-2].id), "&&") || !strcmp((yyvsp[-2].id), "||") ? (cparse_cplusplus ? T_BOOL : T_INT) : promote_type((yyvsp[-1].dtype).type);
	       }
#line 16119 "CParse/parser.c"
    break;

  case 624: /* exprcompound: expr PLUS ELLIPSIS  */
#line 10433 "CParse/parser.y"
                                         {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s+...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 16129 "CParse/parser.c"
    break;

  case 625: /* exprcompound: expr MINUS ELLIPSIS  */
#line 10438 "CParse/parser.y"
                                          {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s-...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 16139 "CParse/parser.c"
    break;

  case 626: /* exprcompound: expr STAR ELLIPSIS  */
#line 10443 "CParse/parser.y"
                                         {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s*...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 16149 "CParse/parser.c"
    break;

  case 627: /* exprcompound: expr SLASH ELLIPSIS  */
#line 10448 "CParse/parser.y"
                                          {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s/...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 16159 "CParse/parser.c"
    break;

  case 628: /* exprcompound: expr MODULO ELLIPSIS  */
#line 10453 "CParse/parser.y"
                                           {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s%%...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 16169 "CParse/parser.c"
    break;

  case 629: /* exprcompound: expr AND ELLIPSIS  */
#line 10458 "CParse/parser.y"
                                        {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s&...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 16179 "CParse/parser.c"
    break;

  case 630: /* exprcompound: expr OR ELLIPSIS  */
#line 10463 "CParse/parser.y"
                                       {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s|...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 16189 "CParse/parser.c"
    break;

  case 631: /* exprcompound: expr XOR ELLIPSIS  */
#line 10468 "CParse/parser.y"
                                        {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s^...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 16199 "CParse/parser.c"
    break;

  case 632: /* exprcompound: expr LSHIFT ELLIPSIS  */
#line 10473 "CParse/parser.y"
                                           {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s << ...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 16209 "CParse/parser.c"
    break;

  case 633: /* exprcompound: expr RSHIFT ELLIPSIS  */
#line 10478 "CParse/parser.y"
                                           {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s >> ...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 16219 "CParse/parser.c"
    break;

  case 634: /* exprcompound: expr LAND ELLIPSIS  */
#line 10483 "CParse/parser.y"
                                         {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s&&...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 16229 "CParse/parser.c"
    break;

  case 635: /* exprcompound: expr LOR ELLIPSIS  */
#line 10488 "CParse/parser.y"
                                        {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s||...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 16239 "CParse/parser.c"
    break;

  case 636: /* exprcompound: expr EQUALTO ELLIPSIS  */
#line 10493 "CParse/parser.y"
                                            {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s==...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 16249 "CParse/parser.c"
    break;

  case 637: /* exprcompound: expr NOTEQUALTO ELLIPSIS  */
#line 10498 "CParse/parser.y"
                                               {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s!=...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 16259 "CParse/parser.c"
    break;

  case 638: /* exprcompound: LPAREN expr GREATERTHAN ELLIPSIS RPAREN  */
#line 10507 "CParse/parser.y"
                                                              {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("(%s > ...)", (yyvsp[-3].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 16269 "CParse/parser.c"
    break;

  case 639: /* exprcompound: LPAREN exprsimple LESSTHAN ELLIPSIS RPAREN  */
#line 10517 "CParse/parser.y"
                                                                 {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("(%s < %s)", (yyvsp[-3].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 16279 "CParse/parser.c"
    break;

  case 640: /* exprcompound: expr GREATERTHAN_OPERATOR ELLIPSIS  */
#line 10522 "CParse/parser.y"
                                                         {     /* swig4ada: and the next. */
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s > ...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 16289 "CParse/parser.c"
    break;

  case 641: /* exprcompound: expr LESSTHAN_OPERATOR ELLIPSIS  */
#line 10527 "CParse/parser.y"
                                                      {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s < ...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 16299 "CParse/parser.c"
    break;

  case 642: /* exprcompound: expr GREATERTHANOREQUALTO ELLIPSIS  */
#line 10532 "CParse/parser.y"
                                                         {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s >= ...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 16309 "CParse/parser.c"
    break;

  case 643: /* exprcompound: expr LESSTHANOREQUALTO ELLIPSIS  */
#line 10537 "CParse/parser.y"
                                                      {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s <= ...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 16319 "CParse/parser.c"
    break;

  case 644: /* exprcompound: expr LESSEQUALGREATER expr  */
#line 10543 "CParse/parser.y"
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
#line 16339 "CParse/parser.c"
    break;

  case 645: /* exprcompound: expr QUESTIONMARK expr COLON expr  */
#line 10558 "CParse/parser.y"
                                                                                           {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s?%s:%s", (yyvsp[-4].dtype).val, (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 /* This may not be exactly right, but is probably good enough
		  * for the purposes of parsing constant expressions. */
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type, (yyvsp[0].dtype).type);
	       }
#line 16351 "CParse/parser.c"
    break;

  case 646: /* exprcompound: MINUS expr  */
#line 10565 "CParse/parser.y"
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
#line 16382 "CParse/parser.c"
    break;

  case 647: /* exprcompound: PLUS expr  */
#line 10591 "CParse/parser.y"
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
#line 16398 "CParse/parser.c"
    break;

  case 648: /* exprcompound: NOT expr  */
#line 10602 "CParse/parser.y"
                              {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("~%s",(yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[0].dtype).type);
	       }
#line 16408 "CParse/parser.c"
    break;

  case 649: /* exprcompound: LNOT expr  */
#line 10607 "CParse/parser.y"
                               {
		 (yyval.dtype) = default_dtype;
                 (yyval.dtype).val = NewStringf("!%s", (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 16418 "CParse/parser.c"
    break;

  case 650: /* fold_operator: PLUS  */
#line 10614 "CParse/parser.y"
                     { (yyval.id) = "+"; }
#line 16424 "CParse/parser.c"
    break;

  case 651: /* fold_operator: MINUS  */
#line 10615 "CParse/parser.y"
                      { (yyval.id) = "-"; }
#line 16430 "CParse/parser.c"
    break;

  case 652: /* fold_operator: STAR  */
#line 10616 "CParse/parser.y"
                     { (yyval.id) = "*"; }
#line 16436 "CParse/parser.c"
    break;

  case 653: /* fold_operator: AND  */
#line 10617 "CParse/parser.y"
                    { (yyval.id) = "&"; }
#line 16442 "CParse/parser.c"
    break;

  case 654: /* fold_operator: OR  */
#line 10618 "CParse/parser.y"
                   { (yyval.id) = "|"; }
#line 16448 "CParse/parser.c"
    break;

  case 655: /* fold_operator: XOR  */
#line 10619 "CParse/parser.y"
                    { (yyval.id) = "^"; }
#line 16454 "CParse/parser.c"
    break;

  case 656: /* fold_operator: LAND  */
#line 10620 "CParse/parser.y"
                     { (yyval.id) = "&&"; }
#line 16460 "CParse/parser.c"
    break;

  case 657: /* fold_operator: LOR  */
#line 10621 "CParse/parser.y"
                    { (yyval.id) = "||"; }
#line 16466 "CParse/parser.c"
    break;

  case 658: /* fold_operator: LSHIFT  */
#line 10622 "CParse/parser.y"
                       { (yyval.id) = "<<"; }
#line 16472 "CParse/parser.c"
    break;

  case 659: /* fold_operator: RSHIFT  */
#line 10623 "CParse/parser.y"
                       { (yyval.id) = ">>"; }
#line 16478 "CParse/parser.c"
    break;

  case 660: /* variadic_opt: ELLIPSIS  */
#line 10626 "CParse/parser.y"
                         {
		(yyval.intvalue) = 1;
	      }
#line 16486 "CParse/parser.c"
    break;

  case 661: /* variadic_opt: %empty  */
#line 10629 "CParse/parser.y"
                       {
	        (yyval.intvalue) = 0;
	      }
#line 16494 "CParse/parser.c"
    break;

  case 663: /* $@21: %empty  */
#line 10637 "CParse/parser.y"
                        { inherit_list = 1; }
#line 16500 "CParse/parser.c"
    break;

  case 664: /* raw_inherit: COLON $@21 base_list  */
#line 10637 "CParse/parser.y"
                                                        { (yyval.bases) = (yyvsp[0].bases); inherit_list = 0; }
#line 16506 "CParse/parser.c"
    break;

  case 665: /* raw_inherit: %empty  */
#line 10638 "CParse/parser.y"
                         { (yyval.bases) = 0; }
#line 16512 "CParse/parser.c"
    break;

  case 666: /* base_list: base_specifier  */
#line 10641 "CParse/parser.y"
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
#line 16538 "CParse/parser.c"
    break;

  case 667: /* base_list: base_list COMMA base_specifier  */
#line 10663 "CParse/parser.y"
                                                    {
		   Hash *list = (yyvsp[-2].bases);
		   Node *base = (yyvsp[0].node);
		   Node *name = Getattr(base,"name");
		   Append(Getattr(list,Getattr(base,"access")),name);
		   if (Getattr(base,"virtual"))     /* swig4ada */
		     Append(Getattr(list,"virtual"),name);
                   (yyval.bases) = list;
               }
#line 16552 "CParse/parser.c"
    break;

  case 668: /* @22: %empty  */
#line 10674 "CParse/parser.y"
                                       {
		 (yyval.intvalue) = cparse_line;
	       }
#line 16560 "CParse/parser.c"
    break;

  case 669: /* base_specifier: opt_virtual @22 base_name variadic_opt  */
#line 10676 "CParse/parser.y"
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
#line 16586 "CParse/parser.c"
    break;

  case 670: /* @23: %empty  */
#line 10697 "CParse/parser.y"
                                                        {
		 (yyval.intvalue) = cparse_line;
	       }
#line 16594 "CParse/parser.c"
    break;

  case 671: /* base_specifier: opt_virtual access_specifier @23 opt_virtual base_name variadic_opt  */
#line 10699 "CParse/parser.y"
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
#line 16618 "CParse/parser.c"
    break;

  case 673: /* base_name: decltype  */
#line 10722 "CParse/parser.y"
                          {
		 (yyval.str) = (yyvsp[0].type);
	       }
#line 16626 "CParse/parser.c"
    break;

  case 674: /* access_specifier: PUBLIC  */
#line 10727 "CParse/parser.y"
                           { (yyval.id) = "public"; }
#line 16632 "CParse/parser.c"
    break;

  case 675: /* access_specifier: PRIVATE  */
#line 10728 "CParse/parser.y"
                         { (yyval.id) = "private"; }
#line 16638 "CParse/parser.c"
    break;

  case 676: /* access_specifier: PROTECTED  */
#line 10729 "CParse/parser.y"
                           { (yyval.id) = "protected"; }
#line 16644 "CParse/parser.c"
    break;

  case 677: /* templcpptype: CLASS variadic_opt  */
#line 10732 "CParse/parser.y"
                                    {
                   (yyval.type) = NewString("class");
		   if (!inherit_list) last_cpptype = (yyval.type);
		   if ((yyvsp[0].intvalue)) SwigType_add_variadic((yyval.type));
               }
#line 16654 "CParse/parser.c"
    break;

  case 678: /* templcpptype: TYPENAME variadic_opt  */
#line 10737 "CParse/parser.y"
                                       {
                   (yyval.type) = NewString("typename");
		   if (!inherit_list) last_cpptype = (yyval.type);
		   if ((yyvsp[0].intvalue)) SwigType_add_variadic((yyval.type));
               }
#line 16664 "CParse/parser.c"
    break;

  case 680: /* cpptype: STRUCT  */
#line 10745 "CParse/parser.y"
                        {
                   (yyval.type) = NewString("struct");
		   if (!inherit_list) last_cpptype = (yyval.type);
               }
#line 16673 "CParse/parser.c"
    break;

  case 681: /* cpptype: UNION  */
#line 10749 "CParse/parser.y"
                       {
                   (yyval.type) = NewString("union");
		   if (!inherit_list) last_cpptype = (yyval.type);
               }
#line 16682 "CParse/parser.c"
    break;

  case 682: /* classkey: CLASS  */
#line 10755 "CParse/parser.y"
                       {
		   if (!inherit_list) last_cpptype = NewString("class");
               }
#line 16690 "CParse/parser.c"
    break;

  case 683: /* classkey: STRUCT  */
#line 10758 "CParse/parser.y"
                        {
		   if (!inherit_list) last_cpptype = NewString("struct");
               }
#line 16698 "CParse/parser.c"
    break;

  case 684: /* classkey: UNION  */
#line 10761 "CParse/parser.y"
                       {
		   if (!inherit_list) last_cpptype = NewString("union");
               }
#line 16706 "CParse/parser.c"
    break;

  case 687: /* opt_virtual: VIRTUAL  */
#line 10770 "CParse/parser.y"
                         { virtual_base_seen = 1; this_base_virtual = 1; }
#line 16712 "CParse/parser.c"
    break;

  case 689: /* virt_specifier_seq: OVERRIDE  */
#line 10774 "CParse/parser.y"
                              {
                   (yyval.str) = 0;
	       }
#line 16720 "CParse/parser.c"
    break;

  case 690: /* virt_specifier_seq: FINAL  */
#line 10777 "CParse/parser.y"
                       {
                   (yyval.str) = NewString("1");
	       }
#line 16728 "CParse/parser.c"
    break;

  case 691: /* virt_specifier_seq: FINAL OVERRIDE  */
#line 10780 "CParse/parser.y"
                                {
                   (yyval.str) = NewString("1");
	       }
#line 16736 "CParse/parser.c"
    break;

  case 692: /* virt_specifier_seq: OVERRIDE FINAL  */
#line 10783 "CParse/parser.y"
                                {
                   (yyval.str) = NewString("1");
	       }
#line 16744 "CParse/parser.c"
    break;

  case 694: /* virt_specifier_seq_opt: %empty  */
#line 10789 "CParse/parser.y"
                        {
                   (yyval.str) = 0;
               }
#line 16752 "CParse/parser.c"
    break;

  case 695: /* requires_clause_opt: REQUIRES constraint  */
#line 10801 "CParse/parser.y"
                                          {
                   (yyval.node) = (yyvsp[0].node);
               }
#line 16760 "CParse/parser.c"
    break;

  case 696: /* requires_clause_opt: %empty  */
#line 10804 "CParse/parser.y"
                        {
                   (yyval.node) = 0;
               }
#line 16768 "CParse/parser.c"
    break;

  case 697: /* class_virt_specifier_opt: FINAL  */
#line 10809 "CParse/parser.y"
                                 {
                   (yyval.str) = NewString("1");
               }
#line 16776 "CParse/parser.c"
    break;

  case 698: /* class_virt_specifier_opt: %empty  */
#line 10812 "CParse/parser.y"
                        {
                   (yyval.str) = 0;
               }
#line 16784 "CParse/parser.c"
    break;

  case 699: /* exception_specification: THROW LPAREN parms RPAREN  */
#line 10817 "CParse/parser.y"
                                                    {
		    (yyval.dtype) = default_dtype;
                    (yyval.dtype).throws = (yyvsp[-1].pl);
                    (yyval.dtype).throwf = NewString("1");
	       }
#line 16794 "CParse/parser.c"
    break;

  case 700: /* exception_specification: NOEXCEPT  */
#line 10822 "CParse/parser.y"
                          {
		    (yyval.dtype) = default_dtype;
                    (yyval.dtype).nexcept = NewString("true");
	       }
#line 16803 "CParse/parser.c"
    break;

  case 701: /* exception_specification: virt_specifier_seq  */
#line 10826 "CParse/parser.y"
                                    {
		    (yyval.dtype) = default_dtype;
                    (yyval.dtype).final = (yyvsp[0].str);
	       }
#line 16812 "CParse/parser.c"
    break;

  case 702: /* exception_specification: THROW LPAREN parms RPAREN virt_specifier_seq  */
#line 10830 "CParse/parser.y"
                                                              {
		    (yyval.dtype) = default_dtype;
                    (yyval.dtype).throws = (yyvsp[-2].pl);
                    (yyval.dtype).throwf = NewString("1");
                    (yyval.dtype).final = (yyvsp[0].str);
	       }
#line 16823 "CParse/parser.c"
    break;

  case 703: /* exception_specification: NOEXCEPT virt_specifier_seq  */
#line 10836 "CParse/parser.y"
                                             {
		    (yyval.dtype) = default_dtype;
                    (yyval.dtype).nexcept = NewString("true");
		    (yyval.dtype).final = (yyvsp[0].str);
	       }
#line 16833 "CParse/parser.c"
    break;

  case 704: /* exception_specification: NOEXCEPT LPAREN expr RPAREN  */
#line 10841 "CParse/parser.y"
                                             {
		    (yyval.dtype) = default_dtype;
                    (yyval.dtype).nexcept = (yyvsp[-1].dtype).val;
	       }
#line 16842 "CParse/parser.c"
    break;

  case 705: /* qualifiers_exception_specification: cv_ref_qualifier  */
#line 10847 "CParse/parser.y"
                                                      {
		    (yyval.dtype) = default_dtype;
                    (yyval.dtype).qualifier = (yyvsp[0].dtype).qualifier;
                    (yyval.dtype).refqualifier = (yyvsp[0].dtype).refqualifier;
               }
#line 16852 "CParse/parser.c"
    break;

  case 706: /* qualifiers_exception_specification: exception_specification  */
#line 10852 "CParse/parser.y"
                                         {
		    (yyval.dtype) = (yyvsp[0].dtype);
               }
#line 16860 "CParse/parser.c"
    break;

  case 707: /* qualifiers_exception_specification: cv_ref_qualifier exception_specification  */
#line 10855 "CParse/parser.y"
                                                          {
		    (yyval.dtype) = (yyvsp[0].dtype);
                    (yyval.dtype).qualifier = (yyvsp[-1].dtype).qualifier;
                    (yyval.dtype).refqualifier = (yyvsp[-1].dtype).refqualifier;
               }
#line 16870 "CParse/parser.c"
    break;

  case 709: /* cpp_const: qualifiers_exception_specification REQUIRES constraint  */
#line 10863 "CParse/parser.y"
                                                                        {
                 (yyval.dtype) = (yyvsp[-2].dtype);
                 (yyval.dtype).constraint_node = (yyvsp[0].node);
               }
#line 16879 "CParse/parser.c"
    break;

  case 710: /* cpp_const: REQUIRES constraint  */
#line 10867 "CParse/parser.y"
                                     {
                 (yyval.dtype) = default_dtype;
                 (yyval.dtype).constraint_node = (yyvsp[0].node);
               }
#line 16888 "CParse/parser.c"
    break;

  case 711: /* cpp_const: %empty  */
#line 10871 "CParse/parser.y"
                        {
                 (yyval.dtype) = default_dtype;
               }
#line 16896 "CParse/parser.c"
    break;

  case 712: /* ctor_end: cpp_const ctor_initializer SEMI  */
#line 10876 "CParse/parser.y"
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
#line 16912 "CParse/parser.c"
    break;

  case 713: /* ctor_end: cpp_const ctor_initializer LBRACE  */
#line 10887 "CParse/parser.y"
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
#line 16928 "CParse/parser.c"
    break;

  case 714: /* ctor_end: LPAREN parms RPAREN SEMI  */
#line 10898 "CParse/parser.y"
                                          { 
                    Clear(scanner_ccode); 
		    (yyval.decl) = default_decl;
                    (yyval.decl).parms = (yyvsp[-2].pl); 
                    (yyval.decl).have_parms = 1; 
               }
#line 16939 "CParse/parser.c"
    break;

  case 715: /* ctor_end: LPAREN parms RPAREN LBRACE  */
#line 10904 "CParse/parser.y"
                                            {
                    if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
		    (yyval.decl) = default_decl;
                    (yyval.decl).parms = (yyvsp[-2].pl); 
                    (yyval.decl).have_parms = 1; 
               }
#line 16950 "CParse/parser.c"
    break;

  case 716: /* ctor_end: EQUAL definetype SEMI  */
#line 10910 "CParse/parser.y"
                                       { 
		    (yyval.decl) = default_decl;
                    (yyval.decl).defarg = (yyvsp[-1].dtype).val; 
		    (yyval.decl).stringdefarg = (yyvsp[-1].dtype).stringval;
		    (yyval.decl).numdefarg = (yyvsp[-1].dtype).numval;
               }
#line 16961 "CParse/parser.c"
    break;

  case 717: /* ctor_end: exception_specification EQUAL default_delete SEMI  */
#line 10916 "CParse/parser.y"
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
#line 16978 "CParse/parser.c"
    break;

  case 724: /* mem_initializer: idcolon LPAREN  */
#line 10940 "CParse/parser.y"
                                 {
		  if (skip_balanced('(',')') < 0) Exit(EXIT_FAILURE);
		  Clear(scanner_ccode);
		}
#line 16987 "CParse/parser.c"
    break;

  case 725: /* mem_initializer: idcolon LBRACE  */
#line 10952 "CParse/parser.y"
                                 {
		  if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
		  Clear(scanner_ccode);
		}
#line 16996 "CParse/parser.c"
    break;

  case 726: /* less_valparms_greater: LESSTHAN valparms GREATERTHAN  */
#line 10958 "CParse/parser.y"
                                                      {
                     String *s = NewStringEmpty();
                     SwigType_add_template(s,(yyvsp[-1].p));
		     (yyval.str) = s;
		     scanner_last_id(1);
                }
#line 17007 "CParse/parser.c"
    break;

  case 728: /* identifier: OVERRIDE  */
#line 10968 "CParse/parser.y"
                          { (yyval.id) = Swig_copy_string("override"); }
#line 17013 "CParse/parser.c"
    break;

  case 729: /* identifier: FINAL  */
#line 10969 "CParse/parser.y"
                       { (yyval.id) = Swig_copy_string("final"); }
#line 17019 "CParse/parser.c"
    break;

  case 731: /* idstring: default_delete  */
#line 10973 "CParse/parser.y"
                                { (yyval.id) = Char((yyvsp[0].dtype).val); }
#line 17025 "CParse/parser.c"
    break;

  case 732: /* idstring: string  */
#line 10974 "CParse/parser.y"
                        { (yyval.id) = Char((yyvsp[0].str)); }
#line 17031 "CParse/parser.c"
    break;

  case 734: /* idstringopt: %empty  */
#line 10978 "CParse/parser.y"
                        { (yyval.id) = 0; }
#line 17037 "CParse/parser.c"
    break;

  case 735: /* idcolon: idtemplate idcolontail  */
#line 10981 "CParse/parser.y"
                                        { 
		 (yyval.str) = NewStringf("%s%s", (yyvsp[-1].str), (yyvsp[0].str));
		 Delete((yyvsp[0].str));
		 swig4ada_work_out_arguments((yyval.str));     /* swig4ada: and in the next three. */
               }
#line 17047 "CParse/parser.c"
    break;

  case 736: /* idcolon: NONID DCOLON idtemplatetemplate idcolontail  */
#line 10986 "CParse/parser.y"
                                                             {
		 (yyval.str) = NewStringf("::%s%s",(yyvsp[-1].str),(yyvsp[0].str));
                 Delete((yyvsp[0].str));
		 swig4ada_work_out_arguments((yyval.str));
               }
#line 17057 "CParse/parser.c"
    break;

  case 737: /* idcolon: idtemplate  */
#line 10991 "CParse/parser.y"
                            {
		 (yyval.str) = NewString((yyvsp[0].str));
		 swig4ada_work_out_arguments((yyval.str));
   	       }
#line 17066 "CParse/parser.c"
    break;

  case 738: /* idcolon: NONID DCOLON idtemplatetemplate  */
#line 10995 "CParse/parser.y"
                                                 {
		 (yyval.str) = NewStringf("::%s",(yyvsp[0].str));
		 swig4ada_work_out_arguments((yyval.str));
               }
#line 17075 "CParse/parser.c"
    break;

  case 739: /* idcolon: OPERATOR  */
#line 10999 "CParse/parser.y"
                                    {
		 (yyval.str) = (yyvsp[0].str);
	       }
#line 17083 "CParse/parser.c"
    break;

  case 740: /* idcolon: OPERATOR less_valparms_greater  */
#line 11002 "CParse/parser.y"
                                                {
		 (yyval.str) = (yyvsp[-1].str);
		 Append((yyval.str), (yyvsp[0].str));
		 Delete((yyvsp[0].str));
	       }
#line 17093 "CParse/parser.c"
    break;

  case 741: /* idcolon: NONID DCOLON OPERATOR  */
#line 11007 "CParse/parser.y"
                                       {
		 (yyval.str) = (yyvsp[0].str);
		 Insert((yyval.str), 0, "::");
               }
#line 17102 "CParse/parser.c"
    break;

  case 742: /* idcolon: NONID DCOLON OPERATOR less_valparms_greater  */
#line 11011 "CParse/parser.y"
                                                             {     /* swig4ada: and in 'idcolontail'. */
		 (yyval.str) = (yyvsp[-1].str);
		 Insert((yyval.str), 0, "::");
		 Append((yyval.str), (yyvsp[0].str));
		 Delete((yyvsp[0].str));
               }
#line 17113 "CParse/parser.c"
    break;

  case 743: /* idcolontail: DCOLON idtemplatetemplate idcolontail  */
#line 11019 "CParse/parser.y"
                                                           {
                   (yyval.str) = NewStringf("::%s%s",(yyvsp[-1].str),(yyvsp[0].str));
		   Delete((yyvsp[0].str));
               }
#line 17122 "CParse/parser.c"
    break;

  case 744: /* idcolontail: DCOLON idtemplatetemplate  */
#line 11023 "CParse/parser.y"
                                           {
                   (yyval.str) = NewStringf("::%s",(yyvsp[0].str));
               }
#line 17130 "CParse/parser.c"
    break;

  case 745: /* idcolontail: DCOLON OPERATOR  */
#line 11026 "CParse/parser.y"
                                 {
		   (yyval.str) = (yyvsp[0].str);
		   Insert((yyval.str), 0, "::");
               }
#line 17139 "CParse/parser.c"
    break;

  case 746: /* idcolontail: DCOLON OPERATOR less_valparms_greater  */
#line 11030 "CParse/parser.y"
                                                       {     /* 'L::operator<< <int>' */
		   (yyval.str) = (yyvsp[-1].str);
		   Insert((yyval.str), 0, "::");
		   Append((yyval.str), (yyvsp[0].str));
		   Delete((yyvsp[0].str));
               }
#line 17150 "CParse/parser.c"
    break;

  case 747: /* idcolontail: DCNOT idtemplate  */
#line 11036 "CParse/parser.y"
                                  {
		 (yyval.str) = NewStringf("::~%s",(yyvsp[0].str));
               }
#line 17158 "CParse/parser.c"
    break;

  case 748: /* idtemplate: identifier  */
#line 11042 "CParse/parser.y"
                           {
		(yyval.str) = NewString((yyvsp[0].id));
	      }
#line 17166 "CParse/parser.c"
    break;

  case 749: /* idtemplate: identifier less_valparms_greater  */
#line 11045 "CParse/parser.y"
                                                 {
		(yyval.str) = NewString((yyvsp[-1].id));
		Append((yyval.str), (yyvsp[0].str));
		Delete((yyvsp[0].str));
	      }
#line 17176 "CParse/parser.c"
    break;

  case 751: /* idtemplatetemplate: TEMPLATE identifier  */
#line 11053 "CParse/parser.y"
                                    {
		/* swig4ada: a template which is an argument of another, 'apply<Q::template fn>'. */
		(yyval.str) = NewString((yyvsp[0].id));
	      }
#line 17185 "CParse/parser.c"
    break;

  case 752: /* idtemplatetemplate: TEMPLATE identifier less_valparms_greater  */
#line 11057 "CParse/parser.y"
                                                          {
		(yyval.str) = NewString((yyvsp[-1].id));
		Append((yyval.str), (yyvsp[0].str));
		Delete((yyvsp[0].str));
	      }
#line 17195 "CParse/parser.c"
    break;

  case 753: /* idcolonnt: identifier idcolontailnt  */
#line 11065 "CParse/parser.y"
                                         {
		 (yyval.str) = NewStringf("%s%s", (yyvsp[-1].id), (yyvsp[0].str));
		 Delete((yyvsp[0].str));
               }
#line 17204 "CParse/parser.c"
    break;

  case 754: /* idcolonnt: NONID DCOLON identifier idcolontailnt  */
#line 11069 "CParse/parser.y"
                                                       {
		 (yyval.str) = NewStringf("::%s%s",(yyvsp[-1].id),(yyvsp[0].str));
                 Delete((yyvsp[0].str));
               }
#line 17213 "CParse/parser.c"
    break;

  case 755: /* idcolonnt: identifier  */
#line 11073 "CParse/parser.y"
                            {
		 (yyval.str) = NewString((yyvsp[0].id));
   	       }
#line 17221 "CParse/parser.c"
    break;

  case 756: /* idcolonnt: NONID DCOLON identifier  */
#line 11076 "CParse/parser.y"
                                         {
		 (yyval.str) = NewStringf("::%s",(yyvsp[0].id));
               }
#line 17229 "CParse/parser.c"
    break;

  case 757: /* idcolonnt: OPERATOR  */
#line 11079 "CParse/parser.y"
                          {
		 (yyval.str) = (yyvsp[0].str);
	       }
#line 17237 "CParse/parser.c"
    break;

  case 758: /* idcolonnt: NONID DCOLON OPERATOR  */
#line 11082 "CParse/parser.y"
                                       {
		 (yyval.str) = (yyvsp[0].str);
		 Insert((yyval.str), 0, "::");
               }
#line 17246 "CParse/parser.c"
    break;

  case 759: /* idcolontailnt: DCOLON identifier idcolontailnt  */
#line 11088 "CParse/parser.y"
                                                      {
                   (yyval.str) = NewStringf("::%s%s",(yyvsp[-1].id),(yyvsp[0].str));
		   Delete((yyvsp[0].str));
               }
#line 17255 "CParse/parser.c"
    break;

  case 760: /* idcolontailnt: DCOLON identifier  */
#line 11092 "CParse/parser.y"
                                   {
                   (yyval.str) = NewStringf("::%s",(yyvsp[0].id));
               }
#line 17263 "CParse/parser.c"
    break;

  case 761: /* idcolontailnt: DCOLON OPERATOR  */
#line 11095 "CParse/parser.y"
                                 {
		   (yyval.str) = (yyvsp[0].str);
		   Insert((yyval.str), 0, "::");
               }
#line 17272 "CParse/parser.c"
    break;

  case 762: /* idcolontailnt: DCNOT identifier  */
#line 11099 "CParse/parser.y"
                                  {
		 (yyval.str) = NewStringf("::~%s",(yyvsp[0].id));
               }
#line 17280 "CParse/parser.c"
    break;

  case 763: /* string: string STRING  */
#line 11105 "CParse/parser.y"
                                   { 
		   (yyval.str) = (yyvsp[-1].str);
		   /* swig4ada: the whole is of the prefix which a part of it has ('"a" u"b"'). */
		   if (!Getmeta((yyval.str), "prefix") && Getmeta((yyvsp[0].str), "prefix")) Setmeta((yyval.str), "prefix", Getmeta((yyvsp[0].str), "prefix"));
		   Append((yyval.str), (yyvsp[0].str));
		   Delete((yyvsp[0].str));
	       }
#line 17292 "CParse/parser.c"
    break;

  case 765: /* wstring: wstring WSTRING  */
#line 11114 "CParse/parser.y"
                                     {
		   // Concatenated wide strings: L"str1" L"str2"
		   (yyval.str) = (yyvsp[-1].str);
		   Append((yyval.str), (yyvsp[0].str));
		   Delete((yyvsp[0].str));
	       }
#line 17303 "CParse/parser.c"
    break;

  case 766: /* wstring: wstring STRING  */
#line 11120 "CParse/parser.y"
                                    {
		   // Concatenated wide string and normal string literal: L"str1" "str2" (C++11).
		   (yyval.str) = (yyvsp[-1].str);
		   Append((yyval.str), (yyvsp[0].str));
		   Delete((yyvsp[0].str));
	       }
#line 17314 "CParse/parser.c"
    break;

  case 767: /* wstring: string WSTRING  */
#line 11126 "CParse/parser.y"
                                    {
		   // Concatenated normal string and wide string literal: "str1" L"str2" (C++11).
		   (yyval.str) = (yyvsp[-1].str);
		   Append((yyval.str), (yyvsp[0].str));
		   Delete((yyvsp[0].str));
	       }
#line 17325 "CParse/parser.c"
    break;

  case 770: /* stringbrace: LBRACE  */
#line 11136 "CParse/parser.y"
                        {
		  if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
		  (yyval.str) = NewString(scanner_ccode);
               }
#line 17334 "CParse/parser.c"
    break;

  case 772: /* options: LPAREN kwargs RPAREN  */
#line 11143 "CParse/parser.y"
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
#line 17352 "CParse/parser.c"
    break;

  case 773: /* options: %empty  */
#line 11156 "CParse/parser.y"
                        { (yyval.node) = 0; }
#line 17358 "CParse/parser.c"
    break;

  case 774: /* kwargs: kwargs_builder  */
#line 11160 "CParse/parser.y"
                                {
		 (yyval.node) = (yyvsp[0].nodebuilder).node;
	       }
#line 17366 "CParse/parser.c"
    break;

  case 775: /* kwargs_builder: idstring EQUAL stringnum  */
#line 11165 "CParse/parser.y"
                                          {
		 Node *n = NewHash();
		 Setattr(n, "name", (yyvsp[-2].id));
		 Setattr(n, "value", (yyvsp[0].str));
		 Delete((yyvsp[0].str));
		 (yyval.nodebuilder).node = (yyval.nodebuilder).last = n;
	       }
#line 17378 "CParse/parser.c"
    break;

  case 776: /* kwargs_builder: kwargs_builder COMMA idstring EQUAL stringnum  */
#line 11172 "CParse/parser.y"
                                                                   {
		 (yyval.nodebuilder) = (yyvsp[-4].nodebuilder);
		 Node *n = NewHash();
		 Setattr(n, "name", (yyvsp[-2].id));
		 Setattr(n, "value", (yyvsp[0].str));
		 Delete((yyvsp[0].str));
		 set_nextSibling((yyval.nodebuilder).last, n);
		 (yyval.nodebuilder).last = n;
	       }
#line 17392 "CParse/parser.c"
    break;

  case 777: /* kwargs_builder: idstring  */
#line 11181 "CParse/parser.y"
                          {
		 Node *n = NewHash();
		 Setattr(n, "name", (yyvsp[0].id));
		 (yyval.nodebuilder).node = (yyval.nodebuilder).last = n;
	       }
#line 17402 "CParse/parser.c"
    break;

  case 778: /* kwargs_builder: kwargs_builder COMMA idstring  */
#line 11186 "CParse/parser.y"
                                                   {
		 (yyval.nodebuilder) = (yyvsp[-2].nodebuilder);
		 Node *n = NewHash();
		 Setattr(n, "name", (yyvsp[0].id));
		 set_nextSibling((yyval.nodebuilder).last, n);
		 (yyval.nodebuilder).last = n;
	       }
#line 17414 "CParse/parser.c"
    break;

  case 779: /* kwargs_builder: idstring EQUAL stringtype  */
#line 11193 "CParse/parser.y"
                                           {
		 Node *n = (yyvsp[0].node);
		 Setattr(n, "name", (yyvsp[-2].id));
		 (yyval.nodebuilder).node = (yyval.nodebuilder).last = n;
	       }
#line 17424 "CParse/parser.c"
    break;

  case 780: /* kwargs_builder: kwargs_builder COMMA idstring EQUAL stringtype  */
#line 11198 "CParse/parser.y"
                                                                    {
		 (yyval.nodebuilder) = (yyvsp[-4].nodebuilder);
		 Node *n = (yyvsp[0].node);
		 Setattr(n, "name", (yyvsp[-2].id));
		 set_nextSibling((yyval.nodebuilder).last, n);
		 (yyval.nodebuilder).last = n;
	       }
#line 17436 "CParse/parser.c"
    break;

  case 782: /* stringnum: exprnum  */
#line 11208 "CParse/parser.y"
                         {
		 (yyval.str) = (yyvsp[0].dtype).val;
               }
#line 17444 "CParse/parser.c"
    break;


#line 17448 "CParse/parser.c"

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

#line 11213 "CParse/parser.y"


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

