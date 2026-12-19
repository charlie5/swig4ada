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


#line 3082 "CParse/parser.c"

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
  YYSYMBOL_NAMED_CAST = 117,               /* NAMED_CAST  */
  YYSYMBOL_LESSTHANOREQUALTO = 118,        /* LESSTHANOREQUALTO  */
  YYSYMBOL_GREATERTHANOREQUALTO = 119,     /* GREATERTHANOREQUALTO  */
  YYSYMBOL_EQUALTO = 120,                  /* EQUALTO  */
  YYSYMBOL_NOTEQUALTO = 121,               /* NOTEQUALTO  */
  YYSYMBOL_LESSEQUALGREATER = 122,         /* LESSEQUALGREATER  */
  YYSYMBOL_ARROW = 123,                    /* ARROW  */
  YYSYMBOL_ARROWSTAR = 124,                /* ARROWSTAR  */
  YYSYMBOL_QUESTIONMARK = 125,             /* QUESTIONMARK  */
  YYSYMBOL_TYPES = 126,                    /* TYPES  */
  YYSYMBOL_PARMS = 127,                    /* PARMS  */
  YYSYMBOL_NONID = 128,                    /* NONID  */
  YYSYMBOL_DSTAR = 129,                    /* DSTAR  */
  YYSYMBOL_DCNOT = 130,                    /* DCNOT  */
  YYSYMBOL_TEMPLATE = 131,                 /* TEMPLATE  */
  YYSYMBOL_OPERATOR = 132,                 /* OPERATOR  */
  YYSYMBOL_CONVERSIONOPERATOR = 133,       /* CONVERSIONOPERATOR  */
  YYSYMBOL_PARSETYPE = 134,                /* PARSETYPE  */
  YYSYMBOL_PARSEPARM = 135,                /* PARSEPARM  */
  YYSYMBOL_PARSEPARMS = 136,               /* PARSEPARMS  */
  YYSYMBOL_DOXYGENSTRING = 137,            /* DOXYGENSTRING  */
  YYSYMBOL_DOXYGENPOSTSTRING = 138,        /* DOXYGENPOSTSTRING  */
  YYSYMBOL_LOR = 139,                      /* LOR  */
  YYSYMBOL_LAND = 140,                     /* LAND  */
  YYSYMBOL_OR = 141,                       /* OR  */
  YYSYMBOL_XOR = 142,                      /* XOR  */
  YYSYMBOL_AND = 143,                      /* AND  */
  YYSYMBOL_LSHIFT = 144,                   /* LSHIFT  */
  YYSYMBOL_RSHIFT = 145,                   /* RSHIFT  */
  YYSYMBOL_PLUS = 146,                     /* PLUS  */
  YYSYMBOL_MINUS = 147,                    /* MINUS  */
  YYSYMBOL_STAR = 148,                     /* STAR  */
  YYSYMBOL_SLASH = 149,                    /* SLASH  */
  YYSYMBOL_MODULO = 150,                   /* MODULO  */
  YYSYMBOL_UMINUS = 151,                   /* UMINUS  */
  YYSYMBOL_NOT = 152,                      /* NOT  */
  YYSYMBOL_LNOT = 153,                     /* LNOT  */
  YYSYMBOL_CAST = 154,                     /* CAST  */
  YYSYMBOL_DCOLON = 155,                   /* DCOLON  */
  YYSYMBOL_YYACCEPT = 156,                 /* $accept  */
  YYSYMBOL_program = 157,                  /* program  */
  YYSYMBOL_interface = 158,                /* interface  */
  YYSYMBOL_declaration = 159,              /* declaration  */
  YYSYMBOL_swig_directive = 160,           /* swig_directive  */
  YYSYMBOL_extend_directive = 161,         /* extend_directive  */
  YYSYMBOL_162_1 = 162,                    /* $@1  */
  YYSYMBOL_apply_directive = 163,          /* apply_directive  */
  YYSYMBOL_clear_directive = 164,          /* clear_directive  */
  YYSYMBOL_constant_directive = 165,       /* constant_directive  */
  YYSYMBOL_echo_directive = 166,           /* echo_directive  */
  YYSYMBOL_stringtype = 167,               /* stringtype  */
  YYSYMBOL_fname = 168,                    /* fname  */
  YYSYMBOL_fragment_directive = 169,       /* fragment_directive  */
  YYSYMBOL_include_directive = 170,        /* include_directive  */
  YYSYMBOL_171_2 = 171,                    /* @2  */
  YYSYMBOL_includetype = 172,              /* includetype  */
  YYSYMBOL_inline_directive = 173,         /* inline_directive  */
  YYSYMBOL_insert_directive = 174,         /* insert_directive  */
  YYSYMBOL_module_directive = 175,         /* module_directive  */
  YYSYMBOL_native_directive = 176,         /* native_directive  */
  YYSYMBOL_pragma_directive = 177,         /* pragma_directive  */
  YYSYMBOL_pragma_arg = 178,               /* pragma_arg  */
  YYSYMBOL_pragma_lang = 179,              /* pragma_lang  */
  YYSYMBOL_rename_directive = 180,         /* rename_directive  */
  YYSYMBOL_rename_namewarn = 181,          /* rename_namewarn  */
  YYSYMBOL_feature_directive = 182,        /* feature_directive  */
  YYSYMBOL_stringbracesemi = 183,          /* stringbracesemi  */
  YYSYMBOL_featattr = 184,                 /* featattr  */
  YYSYMBOL_varargs_directive = 185,        /* varargs_directive  */
  YYSYMBOL_varargs_parms = 186,            /* varargs_parms  */
  YYSYMBOL_typemap_directive = 187,        /* typemap_directive  */
  YYSYMBOL_typemap_type = 188,             /* typemap_type  */
  YYSYMBOL_tm_list = 189,                  /* tm_list  */
  YYSYMBOL_tm_list_builder = 190,          /* tm_list_builder  */
  YYSYMBOL_typemap_parm = 191,             /* typemap_parm  */
  YYSYMBOL_types_directive = 192,          /* types_directive  */
  YYSYMBOL_template_directive = 193,       /* template_directive  */
  YYSYMBOL_warn_directive = 194,           /* warn_directive  */
  YYSYMBOL_c_declaration = 195,            /* c_declaration  */
  YYSYMBOL_196_3 = 196,                    /* $@3  */
  YYSYMBOL_197_4 = 197,                    /* $@4  */
  YYSYMBOL_c_decl = 198,                   /* c_decl  */
  YYSYMBOL_auto_declarator = 199,          /* auto_declarator  */
  YYSYMBOL_auto_type = 200,                /* auto_type  */
  YYSYMBOL_c_decl_tail = 201,              /* c_decl_tail  */
  YYSYMBOL_202_5 = 202,                    /* $@5  */
  YYSYMBOL_value_in_brackets = 203,        /* value_in_brackets  */
  YYSYMBOL_initializer = 204,              /* initializer  */
  YYSYMBOL_205_6 = 205,                    /* @6  */
  YYSYMBOL_206_7 = 206,                    /* @7  */
  YYSYMBOL_cpp_trailing_rettype = 207,     /* cpp_trailing_rettype  */
  YYSYMBOL_cpp_trailing_declarator = 208,  /* cpp_trailing_declarator  */
  YYSYMBOL_cpp_alternate_rettype = 209,    /* cpp_alternate_rettype  */
  YYSYMBOL_cpp_lambda_decl = 210,          /* cpp_lambda_decl  */
  YYSYMBOL_lambda_introducer = 211,        /* lambda_introducer  */
  YYSYMBOL_lambda_template = 212,          /* lambda_template  */
  YYSYMBOL_lambda_body = 213,              /* lambda_body  */
  YYSYMBOL_lambda_tail = 214,              /* lambda_tail  */
  YYSYMBOL_215_8 = 215,                    /* $@8  */
  YYSYMBOL_c_enum_key = 216,               /* c_enum_key  */
  YYSYMBOL_c_enum_inherit = 217,           /* c_enum_inherit  */
  YYSYMBOL_c_enum_forward_decl = 218,      /* c_enum_forward_decl  */
  YYSYMBOL_enum_closed = 219,              /* enum_closed  */
  YYSYMBOL_enum_opened = 220,              /* enum_opened  */
  YYSYMBOL_c_enum_decl = 221,              /* c_enum_decl  */
  YYSYMBOL_c_constructor_decl = 222,       /* c_constructor_decl  */
  YYSYMBOL_deduction_guide = 223,          /* deduction_guide  */
  YYSYMBOL_cpp_declaration = 224,          /* cpp_declaration  */
  YYSYMBOL_cpp_class_decl = 225,           /* cpp_class_decl  */
  YYSYMBOL_226_9 = 226,                    /* @9  */
  YYSYMBOL_227_10 = 227,                   /* $@10  */
  YYSYMBOL_228_11 = 228,                   /* @11  */
  YYSYMBOL_229_12 = 229,                   /* $@12  */
  YYSYMBOL_cpp_opt_declarators = 230,      /* cpp_opt_declarators  */
  YYSYMBOL_cpp_forward_class_decl = 231,   /* cpp_forward_class_decl  */
  YYSYMBOL_cpp_template_decl = 232,        /* cpp_template_decl  */
  YYSYMBOL_233_13 = 233,                   /* $@13  */
  YYSYMBOL_cpp_template_possible = 234,    /* cpp_template_possible  */
  YYSYMBOL_cpp_concept_decl = 235,         /* cpp_concept_decl  */
  YYSYMBOL_template_parms = 236,           /* template_parms  */
  YYSYMBOL_template_parms_builder = 237,   /* template_parms_builder  */
  YYSYMBOL_templateparameter = 238,        /* templateparameter  */
  YYSYMBOL_cpp_using_decl = 239,           /* cpp_using_decl  */
  YYSYMBOL_using_conversion = 240,         /* using_conversion  */
  YYSYMBOL_using_scope = 241,              /* using_scope  */
  YYSYMBOL_cpp_namespace_decl = 242,       /* cpp_namespace_decl  */
  YYSYMBOL_243_14 = 243,                   /* @14  */
  YYSYMBOL_244_15 = 244,                   /* @15  */
  YYSYMBOL_cpp_members = 245,              /* cpp_members  */
  YYSYMBOL_cpp_members_builder = 246,      /* cpp_members_builder  */
  YYSYMBOL_cpp_member_no_dox = 247,        /* cpp_member_no_dox  */
  YYSYMBOL_cpp_member = 248,               /* cpp_member  */
  YYSYMBOL_249_16 = 249,                   /* $@16  */
  YYSYMBOL_cpp_constructor_decl = 250,     /* cpp_constructor_decl  */
  YYSYMBOL_cpp_destructor_decl = 251,      /* cpp_destructor_decl  */
  YYSYMBOL_cpp_conversion_operator = 252,  /* cpp_conversion_operator  */
  YYSYMBOL_cpp_catch_decl = 253,           /* cpp_catch_decl  */
  YYSYMBOL_cpp_static_assert = 254,        /* cpp_static_assert  */
  YYSYMBOL_cpp_protection_decl = 255,      /* cpp_protection_decl  */
  YYSYMBOL_cpp_swig_directive = 256,       /* cpp_swig_directive  */
  YYSYMBOL_cpp_vend = 257,                 /* cpp_vend  */
  YYSYMBOL_anonymous_bitfield = 258,       /* anonymous_bitfield  */
  YYSYMBOL_anon_bitfield_type = 259,       /* anon_bitfield_type  */
  YYSYMBOL_storage_class = 260,            /* storage_class  */
  YYSYMBOL_storage_class_list = 261,       /* storage_class_list  */
  YYSYMBOL_storage_class_raw = 262,        /* storage_class_raw  */
  YYSYMBOL_parms = 263,                    /* parms  */
  YYSYMBOL_rawparms = 264,                 /* rawparms  */
  YYSYMBOL_parm_no_dox = 265,              /* parm_no_dox  */
  YYSYMBOL_parm = 266,                     /* parm  */
  YYSYMBOL_valparms = 267,                 /* valparms  */
  YYSYMBOL_valparms_builder = 268,         /* valparms_builder  */
  YYSYMBOL_valparm = 269,                  /* valparm  */
  YYSYMBOL_def_args = 270,                 /* def_args  */
  YYSYMBOL_parameter_declarator = 271,     /* parameter_declarator  */
  YYSYMBOL_plain_declarator = 272,         /* plain_declarator  */
  YYSYMBOL_declarator = 273,               /* declarator  */
  YYSYMBOL_notso_direct_declarator = 274,  /* notso_direct_declarator  */
  YYSYMBOL_direct_declarator = 275,        /* direct_declarator  */
  YYSYMBOL_abstract_declarator = 276,      /* abstract_declarator  */
  YYSYMBOL_direct_abstract_declarator = 277, /* direct_abstract_declarator  */
  YYSYMBOL_pointer = 278,                  /* pointer  */
  YYSYMBOL_further_member_pointer = 279,   /* further_member_pointer  */
  YYSYMBOL_member_pointer_tail = 280,      /* member_pointer_tail  */
  YYSYMBOL_unnamed_declarator = 281,       /* unnamed_declarator  */
  YYSYMBOL_qualifiers_of_a_type = 282,     /* qualifiers_of_a_type  */
  YYSYMBOL_noexcept_of_a_type = 283,       /* noexcept_of_a_type  */
  YYSYMBOL_cv_ref_qualifier = 284,         /* cv_ref_qualifier  */
  YYSYMBOL_ref_qualifier = 285,            /* ref_qualifier  */
  YYSYMBOL_type_qualifier = 286,           /* type_qualifier  */
  YYSYMBOL_type_qualifier_raw = 287,       /* type_qualifier_raw  */
  YYSYMBOL_type = 288,                     /* type  */
  YYSYMBOL_rawtype = 289,                  /* rawtype  */
  YYSYMBOL_type_right = 290,               /* type_right  */
  YYSYMBOL_decltype = 291,                 /* decltype  */
  YYSYMBOL_decltype_alone = 292,           /* decltype_alone  */
  YYSYMBOL_293_17 = 293,                   /* @17  */
  YYSYMBOL_294_18 = 294,                   /* @18  */
  YYSYMBOL_decltypeexpr = 295,             /* decltypeexpr  */
  YYSYMBOL_primitive_type = 296,           /* primitive_type  */
  YYSYMBOL_primitive_type_list = 297,      /* primitive_type_list  */
  YYSYMBOL_type_specifier = 298,           /* type_specifier  */
  YYSYMBOL_definetype = 299,               /* definetype  */
  YYSYMBOL_default_delete = 300,           /* default_delete  */
  YYSYMBOL_deleted_definition = 301,       /* deleted_definition  */
  YYSYMBOL_explicit_default = 302,         /* explicit_default  */
  YYSYMBOL_ename = 303,                    /* ename  */
  YYSYMBOL_constant_directives = 304,      /* constant_directives  */
  YYSYMBOL_optional_ignored_defines = 305, /* optional_ignored_defines  */
  YYSYMBOL_optional_enum_value_defines = 306, /* optional_enum_value_defines  */
  YYSYMBOL_enumlist = 307,                 /* enumlist  */
  YYSYMBOL_enumlist_item = 308,            /* enumlist_item  */
  YYSYMBOL_edecl_with_dox = 309,           /* edecl_with_dox  */
  YYSYMBOL_edecl = 310,                    /* edecl  */
  YYSYMBOL_etype = 311,                    /* etype  */
  YYSYMBOL_expr = 312,                     /* expr  */
  YYSYMBOL_opens_a_call = 313,             /* opens_a_call  */
  YYSYMBOL_exprmem = 314,                  /* exprmem  */
  YYSYMBOL_constraint = 315,               /* constraint  */
  YYSYMBOL_constraint_or = 316,            /* constraint_or  */
  YYSYMBOL_constraint_and = 317,           /* constraint_and  */
  YYSYMBOL_constraint_primary = 318,       /* constraint_primary  */
  YYSYMBOL_319_19 = 319,                   /* @19  */
  YYSYMBOL_requires_expression = 320,      /* requires_expression  */
  YYSYMBOL_requirement_parameter_list_opt = 321, /* requirement_parameter_list_opt  */
  YYSYMBOL_requirement_body = 322,         /* requirement_body  */
  YYSYMBOL_exprsimple = 323,               /* exprsimple  */
  YYSYMBOL_valexpr = 324,                  /* valexpr  */
  YYSYMBOL_exprnum = 325,                  /* exprnum  */
  YYSYMBOL_exprcompound = 326,             /* exprcompound  */
  YYSYMBOL_variadic_opt = 327,             /* variadic_opt  */
  YYSYMBOL_inherit = 328,                  /* inherit  */
  YYSYMBOL_raw_inherit = 329,              /* raw_inherit  */
  YYSYMBOL_330_20 = 330,                   /* $@20  */
  YYSYMBOL_base_list = 331,                /* base_list  */
  YYSYMBOL_base_specifier = 332,           /* base_specifier  */
  YYSYMBOL_333_21 = 333,                   /* @21  */
  YYSYMBOL_334_22 = 334,                   /* @22  */
  YYSYMBOL_base_name = 335,                /* base_name  */
  YYSYMBOL_access_specifier = 336,         /* access_specifier  */
  YYSYMBOL_templcpptype = 337,             /* templcpptype  */
  YYSYMBOL_cpptype = 338,                  /* cpptype  */
  YYSYMBOL_classkey = 339,                 /* classkey  */
  YYSYMBOL_classkeyopt = 340,              /* classkeyopt  */
  YYSYMBOL_opt_virtual = 341,              /* opt_virtual  */
  YYSYMBOL_virt_specifier_seq = 342,       /* virt_specifier_seq  */
  YYSYMBOL_virt_specifier_seq_opt = 343,   /* virt_specifier_seq_opt  */
  YYSYMBOL_requires_clause_opt = 344,      /* requires_clause_opt  */
  YYSYMBOL_class_virt_specifier_opt = 345, /* class_virt_specifier_opt  */
  YYSYMBOL_exception_specification = 346,  /* exception_specification  */
  YYSYMBOL_qualifiers_exception_specification = 347, /* qualifiers_exception_specification  */
  YYSYMBOL_cpp_const = 348,                /* cpp_const  */
  YYSYMBOL_ctor_end = 349,                 /* ctor_end  */
  YYSYMBOL_ctor_initializer = 350,         /* ctor_initializer  */
  YYSYMBOL_mem_initializer_list = 351,     /* mem_initializer_list  */
  YYSYMBOL_mem_initializer = 352,          /* mem_initializer  */
  YYSYMBOL_less_valparms_greater = 353,    /* less_valparms_greater  */
  YYSYMBOL_identifier = 354,               /* identifier  */
  YYSYMBOL_idstring = 355,                 /* idstring  */
  YYSYMBOL_idstringopt = 356,              /* idstringopt  */
  YYSYMBOL_idcolon = 357,                  /* idcolon  */
  YYSYMBOL_idcolontail = 358,              /* idcolontail  */
  YYSYMBOL_idtemplate = 359,               /* idtemplate  */
  YYSYMBOL_idtemplatetemplate = 360,       /* idtemplatetemplate  */
  YYSYMBOL_idcolonnt = 361,                /* idcolonnt  */
  YYSYMBOL_idcolontailnt = 362,            /* idcolontailnt  */
  YYSYMBOL_string = 363,                   /* string  */
  YYSYMBOL_wstring = 364,                  /* wstring  */
  YYSYMBOL_stringbrace = 365,              /* stringbrace  */
  YYSYMBOL_options = 366,                  /* options  */
  YYSYMBOL_kwargs = 367,                   /* kwargs  */
  YYSYMBOL_kwargs_builder = 368,           /* kwargs_builder  */
  YYSYMBOL_stringnum = 369                 /* stringnum  */
};
typedef enum yysymbol_kind_t yysymbol_kind_t;


/* Second part of user prologue.  */
#line 3344 "CParse/parser.y"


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


#line 3778 "CParse/parser.c"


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
#define YYFINAL  61
/* YYLAST -- Last index in YYTABLE.  */
#define YYLAST   11197

/* YYNTOKENS -- Number of terminals.  */
#define YYNTOKENS  156
/* YYNNTS -- Number of nonterminals.  */
#define YYNNTS  214
/* YYNRULES -- Number of rules.  */
#define YYNRULES  754
/* YYNSTATES -- Number of states.  */
#define YYNSTATES  1369

/* YYMAXUTOK -- Last valid token kind.  */
#define YYMAXUTOK   410


/* YYTRANSLATE(TOKEN-NUM) -- Symbol number corresponding to TOKEN-NUM
   as returned by yylex, with out-of-bounds checking.  */
#define YYTRANSLATE(YYX) YY_CAST (yysymbol_kind_t, YYX)

#if YYDEBUG
/* YYRLINE[YYN] -- Source line where rule number YYN was defined.  */
static const yytype_int16 yyrline[] =
{
       0,  3646,  3646,  3658,  3662,  3665,  3668,  3671,  3674,  3679,
    3688,  3693,  3702,  3707,  3708,  3709,  3710,  3711,  3720,  3736,
    3747,  3748,  3749,  3750,  3751,  3752,  3753,  3754,  3755,  3756,
    3757,  3758,  3759,  3760,  3761,  3762,  3763,  3764,  3765,  3772,
    3772,  3855,  3865,  3879,  3909,  3934,  3952,  3956,  3967,  3976,
    3989,  3996,  4000,  4011,  4021,  4036,  4049,  4049,  4110,  4111,
    4118,  4136,  4170,  4175,  4185,  4191,  4209,  4252,  4259,  4286,
    4292,  4299,  4300,  4303,  4304,  4311,  4357,  4403,  4414,  4417,
    4444,  4450,  4458,  4464,  4472,  4473,  4474,  4477,  4483,  4490,
    4526,  4527,  4561,  4580,  4590,  4605,  4627,  4632,  4635,  4646,
    4657,  4662,  4675,  4687,  4975,  4985,  4992,  4993,  4994,  4998,
    4998,  5041,  5047,  5066,  5066,  5088,  5095,  5195,  5246,  5310,
    5377,  5423,  5470,  5512,  5554,  5559,  5570,  5571,  5581,  5582,
    5583,  5584,  5592,  5596,  5596,  5626,  5630,  5643,  5644,  5655,
    5656,  5663,  5656,  5669,  5684,  5687,  5695,  5698,  5702,  5706,
    5710,  5714,  5717,  5724,  5725,  5726,  5727,  5731,  5732,  5736,
    5740,  5745,  5750,  5761,  5767,  5773,  5781,  5786,  5789,  5792,
    5796,  5797,  5797,  5809,  5812,  5815,  5824,  5827,  5834,  5854,
    5861,  5872,  5903,  6034,  6093,  6103,  6104,  6105,  6106,  6107,
    6108,  6117,  6214,  6117,  6406,  6453,  6406,  6626,  6627,  6644,
    6664,  6664,  6911,  6920,  6924,  6930,  6937,  6941,  6947,  6948,
    6949,  6950,  6953,  6954,  6955,  6956,  6966,  6974,  6977,  6982,
    6985,  6996,  7004,  7013,  7022,  7091,  7102,  7113,  7125,  7135,
    7147,  7182,  7192,  7198,  7198,  7256,  7256,  7278,  7305,  7308,
    7313,  7316,  7321,  7327,  7331,  7362,  7363,  7380,  7381,  7382,
    7383,  7384,  7385,  7386,  7391,  7392,  7393,  7394,  7395,  7396,
    7397,  7398,  7399,  7400,  7402,  7403,  7407,  7411,  7411,  7430,
    7470,  7511,  7532,  7555,  7579,  7604,  7629,  7637,  7644,  7651,
    7659,  7667,  7670,  7672,  7673,  7674,  7675,  7676,  7677,  7678,
    7679,  7682,  7686,  7691,  7698,  7718,  7719,  7720,  7722,  7728,
    7770,  7773,  7774,  7782,  7783,  7793,  7794,  7795,  7796,  7797,
    7798,  7799,  7806,  7818,  7819,  7823,  7828,  7834,  7841,  7848,
    7853,  7868,  7883,  7898,  7914,  7930,  7938,  7939,  7945,  7953,
    7958,  7961,  7972,  8003,  8011,  8020,  8023,  8030,  8036,  8044,
    8050,  8056,  8062,  8068,  8076,  8099,  8116,  8135,  8154,  8159,
    8167,  8176,  8185,  8189,  8198,  8209,  8217,  8228,  8243,  8255,
    8268,  8278,  8292,  8301,  8311,  8321,  8331,  8343,  8355,  8368,
    8379,  8390,  8402,  8416,  8421,  8427,  8439,  8447,  8459,  8470,
    8480,  8491,  8502,  8513,  8532,  8538,  8551,  8563,  8572,  8579,
    8586,  8597,  8609,  8620,  8632,  8643,  8654,  8676,  8689,  8694,
    8700,  8706,  8712,  8721,  8730,  8731,  8740,  8749,  8755,  8761,
    8766,  8772,  8780,  8791,  8802,  8813,  8818,  8823,  8826,  8855,
    8873,  8880,  8892,  8897,  8901,  8906,  8916,  8922,  8930,  8931,
    8935,  8939,  8944,  8952,  8953,  8957,  8963,  8969,  8977,  8986,
    8990,  9001,  9002,  9007,  9013,  9014,  9018,  9021,  9026,  9033,
    9037,  9043,  9047,  9053,  9054,  9055,  9061,  9067,  9071,  9072,
    9076,  9083,  9088,  9094,  9095,  9096,  9097,  9099,  9102,  9105,
    9110,  9111,  9114,  9120,  9126,  9120,  9144,  9147,  9164,  9190,
    9191,  9245,  9249,  9253,  9257,  9261,  9265,  9269,  9273,  9277,
    9281,  9285,  9289,  9293,  9297,  9303,  9304,  9307,  9308,  9312,
    9320,  9329,  9330,  9333,  9334,  9338,  9339,  9344,  9345,  9355,
    9359,  9364,  9370,  9380,  9391,  9402,  9407,  9412,  9413,  9419,
    9427,  9446,  9464,  9465,  9499,  9500,  9504,  9508,  9512,  9516,
    9520,  9525,  9531,  9545,  9554,  9579,  9618,  9621,  9622,  9627,
    9628,  9633,  9639,  9639,  9656,  9662,  9679,  9682,  9687,  9694,
    9695,  9696,  9702,  9708,  9721,  9736,  9744,  9752,  9759,  9769,
    9776,  9777,  9787,  9795,  9806,  9845,  9855,  9865,  9875,  9886,
    9897,  9918,  9941,  9942,  9943,  9944,  9945,  9946,  9947,  9948,
    9949,  9950,  9953,  9958,  9969,  9980,  9985,  9990,  9995, 10000,
   10005, 10010, 10015, 10020, 10025, 10030, 10035, 10040, 10045, 10050,
   10059, 10070, 10075, 10080, 10085, 10090, 10107, 10112, 10117, 10122,
   10127, 10132, 10137, 10142, 10147, 10152, 10157, 10162, 10167, 10172,
   10181, 10191, 10196, 10201, 10206, 10211, 10217, 10232, 10239, 10265,
   10276, 10281, 10288, 10291, 10296, 10299, 10299, 10300, 10303, 10325,
   10336, 10336, 10359, 10359, 10383, 10384, 10389, 10390, 10391, 10394,
   10399, 10406, 10407, 10411, 10417, 10420, 10423, 10428, 10429, 10432,
   10433, 10436, 10439, 10442, 10445, 10450, 10451, 10463, 10466, 10471,
   10474, 10479, 10484, 10488, 10492, 10498, 10503, 10509, 10514, 10517,
   10524, 10525, 10529, 10533, 10538, 10549, 10560, 10566, 10572, 10578,
   10592, 10593, 10596, 10597, 10598, 10599, 10602, 10614, 10620, 10629,
   10630, 10631, 10634, 10635, 10636, 10639, 10640, 10643, 10648, 10653,
   10657, 10661, 10664, 10669, 10673, 10681, 10685, 10688, 10692, 10698,
   10704, 10707, 10714, 10715, 10719, 10727, 10731, 10735, 10738, 10741,
   10744, 10750, 10754, 10757, 10761, 10767, 10774, 10776, 10782, 10788,
   10794, 10797, 10798, 10802, 10805, 10818, 10822, 10827, 10834, 10843,
   10848, 10855, 10860, 10869, 10870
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
  "NAMED_CAST", "LESSTHANOREQUALTO", "GREATERTHANOREQUALTO", "EQUALTO",
  "NOTEQUALTO", "LESSEQUALGREATER", "ARROW", "ARROWSTAR", "QUESTIONMARK",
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
  "c_declaration", "$@3", "$@4", "c_decl", "auto_declarator", "auto_type",
  "c_decl_tail", "$@5", "value_in_brackets", "initializer", "@6", "@7",
  "cpp_trailing_rettype", "cpp_trailing_declarator",
  "cpp_alternate_rettype", "cpp_lambda_decl", "lambda_introducer",
  "lambda_template", "lambda_body", "lambda_tail", "$@8", "c_enum_key",
  "c_enum_inherit", "c_enum_forward_decl", "enum_closed", "enum_opened",
  "c_enum_decl", "c_constructor_decl", "deduction_guide",
  "cpp_declaration", "cpp_class_decl", "@9", "$@10", "@11", "$@12",
  "cpp_opt_declarators", "cpp_forward_class_decl", "cpp_template_decl",
  "$@13", "cpp_template_possible", "cpp_concept_decl", "template_parms",
  "template_parms_builder", "templateparameter", "cpp_using_decl",
  "using_conversion", "using_scope", "cpp_namespace_decl", "@14", "@15",
  "cpp_members", "cpp_members_builder", "cpp_member_no_dox", "cpp_member",
  "$@16", "cpp_constructor_decl", "cpp_destructor_decl",
  "cpp_conversion_operator", "cpp_catch_decl", "cpp_static_assert",
  "cpp_protection_decl", "cpp_swig_directive", "cpp_vend",
  "anonymous_bitfield", "anon_bitfield_type", "storage_class",
  "storage_class_list", "storage_class_raw", "parms", "rawparms",
  "parm_no_dox", "parm", "valparms", "valparms_builder", "valparm",
  "def_args", "parameter_declarator", "plain_declarator", "declarator",
  "notso_direct_declarator", "direct_declarator", "abstract_declarator",
  "direct_abstract_declarator", "pointer", "further_member_pointer",
  "member_pointer_tail", "unnamed_declarator", "qualifiers_of_a_type",
  "noexcept_of_a_type", "cv_ref_qualifier", "ref_qualifier",
  "type_qualifier", "type_qualifier_raw", "type", "rawtype", "type_right",
  "decltype", "decltype_alone", "@17", "@18", "decltypeexpr",
  "primitive_type", "primitive_type_list", "type_specifier", "definetype",
  "default_delete", "deleted_definition", "explicit_default", "ename",
  "constant_directives", "optional_ignored_defines",
  "optional_enum_value_defines", "enumlist", "enumlist_item",
  "edecl_with_dox", "edecl", "etype", "expr", "opens_a_call", "exprmem",
  "constraint", "constraint_or", "constraint_and", "constraint_primary",
  "@19", "requires_expression", "requirement_parameter_list_opt",
  "requirement_body", "exprsimple", "valexpr", "exprnum", "exprcompound",
  "variadic_opt", "inherit", "raw_inherit", "$@20", "base_list",
  "base_specifier", "@21", "@22", "base_name", "access_specifier",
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

#define YYPACT_NINF (-1228)

#define yypact_value_is_default(Yyn) \
  ((Yyn) == YYPACT_NINF)

#define YYTABLE_NINF (-721)

#define yytable_value_is_error(Yyn) \
  0

/* YYPACT[STATE-NUM] -- Index in YYTABLE of the portion describing
   STATE-NUM.  */
static const yytype_int16 yypact[] =
{
     651,  9398,  9469,   286,   133,  8779, -1228, -1228, -1228, -1228,
   -1228, -1228, -1228, -1228, -1228, -1228, -1228, -1228, -1228, -1228,
   -1228, -1228, -1228, -1228, -1228, -1228, -1228, -1228, -1228, -1228,
      47,   101,   101,   121,  2162, -1228, -1228,   174,   157, 10169,
     329, -1228,   218, 10238, -1228,  1827,   719, -1228,   152, -1228,
   -1228,  3679, -1228,   329,   157,   219,    -9, -1228,   315, -1228,
    9746, -1228,   249, -1228, -1228, -1228,   334, -1228, -1228,    92,
     350,  9943, -1228, -1228,   350,   363,   397,   411, -1228, -1228,
   -1228,   485, -1228,   517, -1228, -1228,   298,   150,   541,   280,
     548,   637, 10307, 10307,   613,   624,   683,   655, 10583, -1228,
   -1228, -1228, -1228, -1228, -1228, -1228, -1228, -1228, -1228, -1228,
     350, -1228, -1228, -1228, -1228, -1228, -1228,  1781, -1228, -1228,
   -1228, -1228, -1228, -1228, -1228, -1228, -1228, -1228, -1228, -1228,
   -1228, -1228, -1228, -1228, -1228, -1228, -1228, -1228, -1228, 10376,
    2065, -1228, -1228, -1228, -1228, -1228, -1228, -1228,  8401,  3742,
    4482, 10514,    85,  1098,  1359,   819,   329, -1228, -1228,    43,
     167, -1228,   599,  2293,   459,    43,   611,   163,  3890, -1228,
   -1228, -1228, -1228,  2162, -1228,   819,   693, -1228, -1228, -1228,
     819,   623, -1228, -1228, -1228,  2162,   327,   365, -1228, -1228,
     770, -1228,    95, -1228,   340, -1228, 10745,   379,   340,   340,
     119, 10514,  2499,   750,    55, -1228,   757,   327,   327,   340,
    9608,  9746, -1228,   329,   329,   772,   703,   458,   412, -1228,
      61,   776,   327, -1228, -1228,   340, -1228,   833,  9746,   797,
    2840,   802,   806, -1228,   340,   683,   833,  9746, -1228, -1228,
     329,  9677,   329,   329, -1228, -1228,   329,   434,   683,  2811,
      54,   538,   340,   437,  1560,  1104,   735,   819,  3860,   329,
   10445,  4008,   160,   779,   683, -1228, -1228,  8527,  1473,  1473,
     834,   854,   672,  2331,    50, -1228, -1228, -1228, -1228, -1228,
   -1228, -1228, -1228, -1228, -1228, -1228, -1228, -1228,  8034, -1228,
   10099,   868,   875,   882, -1228, -1228, -1228,   329,   157,  8034,
    8034,  8034,  8034,  8034,  8034,   241,   874, -1228, -1228, -1228,
    3696,   312, -1228, -1228, -1228, -1228, -1228,    32,   559,   598,
   -1228,  8481,  1653,   886,  8527,  1104,   329,   678,   672, -1228,
   -1228,  1104,   678,   672, -1228,   819, -1228, -1228,  9746,  4630,
    9746, -1228,  4778,  1104,  1959,  2457,   819,   678,   672, -1228,
     810,   678,   672, -1228,  1502,   327,   157, -1228,    -9, -1228,
     831,   905, -1228,  1802,  3696,   285,   242, -1228,   819,  2162,
      63, -1228, -1228,   157,    -9,   943,  9538, -1228,   912, -1228,
   -1228,   916,   833,   329,   329, -1228, -1228,   909,   926,   938,
   -1228, -1228, -1228,   102,    43,   732,  4038, -1228, -1228, -1228,
   -1228,   329,   940,   932,   950,   954,   959, -1228,   962,    84,
     964, -1228, 10514, -1228,   970, 10514,   365, -1228,   329, -1228,
     979,   990, -1228,   996, 10307, -1228, -1228,   734, -1228, -1228,
   10307, -1228,   999, -1228,   424,   504,  1017,   535,   958,   961,
    1028, -1228, -1228,   498,  1031, -1228, -1228, -1228, -1228,   100,
    1337,  1337,   579,   659,   947,  1036,    83,  1104,  1104,  1029,
    9746,  1104,   668,   694,   949,  1382,   819,   102,  1039,  1027,
    1008,   692,   819,  8653,  1039, -1228,  1046, -1228,   763,  2499,
     833,  3320,   795,   795,  1752,   212,   901, -1228,   975,   704,
   -1228,   795,   795,   911,   965,  1980,  4438,  1003, -1228,  1056,
     241, -1228, -1228, -1228,  9746,  1069,  1078,   108,  3019, -1228,
   -1228,   997, -1228, -1228, -1228, -1228, -1228, -1228, -1228,  4926,
    5074,  8034,  8034,  8034,  5222,  5370,  5518,  5666,  8034,  8034,
    8034,  5814,  5962,  6110,  6258,  6406,  6554,  6702,  6850,  6998,
    7146,  7294,  7442, -1228,  1119,  1121,  1122,  1126, -1228, -1228,
   -1228, -1228,  1752,   741, -1228,  1002,  9746,  2702,    49,   678,
   -1228,  9746,  7590,   678,  1092, -1228,  8607,  1093, -1228, 10946,
     678,  1104,   678,   672, -1228,  1104,   678,   672, -1228,   819,
    1953,  1104,  1087,  1129,   678,   672,   166, -1228,  1679,   157,
   -1228, -1228, -1228,  3890, -1228, -1228,    -9, -1228, -1228, -1228,
    9746, -1228,  9746,   618,  1096, -1228, -1228,  2805, -1228,   340,
    1094,  9746,  1097,  1100, -1228,   969,  3425,  1106,  9746,  2499,
    1105, -1228,  1108, -1228, -1228, -1228,  2840,  8905,  1118, -1228,
    2065, 10307,  1099,  1103,  9746, -1228,   475,  1120,   340,  9746,
     261, -1228, -1228,  9677,  1071,  9677, -1228,  9746, -1228,  1980,
    2258,   632,    88, -1228,  1124,  1104,  1104,  2160,  1129,  2749,
      90,  1132,   381,  1084,  1088,   444, -1228, -1228,  1016, -1228,
     633, -1228, -1228,  1090,   304,  2660, 10814,   933,   819,  1137,
     310,    14,  1107, -1228, -1228, -1228,  1113,  1039, -1228, -1228,
    4585,   965,   819, -1228, -1228,  1143, -1228, -1228,  1102, -1228,
    1059,   741,  1150,  1153,  2293,  1980,  1066,  8330,  7738,  4186,
    4334,  8182,   368,  7886,   327,  1156, -1228, -1228,  1158, -1228,
   -1228,  2469, -1228,  2469,  5768,  3019,   997, -1228,  2469, -1228,
    2469, -1228,  3161, -1228,  3161,  2635, -1228, 11047, -1228,  5620,
   -1228,  5768, -1228,  5916, -1228,  6064, -1228,  3019, -1228,  1628,
   -1228,  1628, -1228,   574, -1228,   574, -1228,   997, -1228,   997,
   -1228,   997, -1228, -1228, -1228, -1228,  1070,  1062,  1163,  1034,
     965, -1228,  1980,  1167, -1228, 10999,  1995, -1228,   704, -1228,
     678,   678,  1104,  1161,  1291,   678,   672, -1228,  2749,   678,
    1104,  1104,   678, -1228, -1228,   678,   672,   531, -1228, -1228,
   -1228, -1228, -1228, -1228, -1228,   833,  9746,  9031, -1228, -1228,
     504, -1228,  1159, -1228,  1173, -1228, -1228, -1228, -1228,   833,
    1162,   199,  1179,   391, -1228,  1039, -1228, -1228,  1172, -1228,
   -1228,  9157, 10514,   910,  9746, -1228,  1181,  1074, -1228,   465,
    1130, -1228,  1184,  1188, -1228, -1228, -1228,  1197, -1228,   833,
   -1228,  1134,   444,  1147, -1228,  1199, -1228,  1980,  1039,   442,
    1980, -1228,  1291,  1202,  9746,  8034, -1228, -1228, -1228, -1228,
   -1228,  1110,  1111, -1228, -1228, -1228, -1228, -1228,   444, -1228,
   -1228, 10514,  1204, -1228,  1149,  1211, -1228, -1228, -1228,  2398,
    3001,  8034, -1228,   570, -1228, -1228,  1216, -1228,   937,  3600,
    1214,   493, -1228,   819,  8034, -1228, -1228, -1228, -1228,  1131,
    1222,  1223,  1382, -1228,  1228,  4733,  8034,  8034, 10514,  8034,
    1230,  1234,  1235,  4881,  1238, -1228, -1228,  8034,  1351, -1228,
    1435, -1228, -1228,  1239,  1245,  1980, -1228, -1228, -1228, -1228,
     678,  1104,  1104,   678,   678,   678,   678, -1228,  1249, -1228,
    2805,   633,  3600,  2805,   340,  1251, -1228,  1039,  1252, -1228,
   -1228,  2499,   221, -1228, 10307, -1228,  1256,   633,   115,   327,
     274, -1228,  3890,   306, -1228,  9746,   867, -1228, -1228,  3021,
     478,  9283,  1257, -1228,  1980,  9746,  1260,  5029, -1228,   444,
     444, -1228,    37,   410, -1228, -1228,  1071, -1228,  1242,  9746,
    4038, 10514,  1253,  1233, -1228,  1262,  3696, -1228, -1228, -1228,
   -1228, -1228, -1228,  1107, -1228, -1228, -1228,   398, -1228, -1228,
   -1228,  1264,  1246,  1247,  1248, 10851, -1228, -1228, -1228, -1228,
   -1228, -1228, -1228, -1228, -1228, -1228, -1228, -1228, -1228, -1228,
   -1228, -1228, -1228, -1228, -1228, -1228,  1271,  9829,  1182, -1228,
   -1228, -1228, -1228, -1228, -1228, -1228, -1228,  2837, -1228, -1228,
   -1228, 10514,  5177,  2104, -1228, -1228,  2749, -1228, -1228, -1228,
   -1228, -1228,  8034,  8034, -1228, -1228, -1228,  5472, -1228,   425,
   -1228, -1228,  1285,  1288,   678,   678,   944, -1228, -1228,    43,
    1289,   833,  1179,  2036,   261, -1228,  1295, -1228,  1298, -1228,
   -1228, -1228,   465, -1228, -1228,   465,  1241, -1228, -1228,  1302,
     282,   329,    92,   329, 10664, -1228, -1228, -1228, -1228, -1228,
   -1228, -1228, -1228, -1228, 10012, -1228,  1303, -1228, -1228,  1309,
      37, -1228,  1111, -1228, -1228,   627, -1228, -1228, -1228,   672,
     689,   688,  1242, -1228,    52,  1306,   138,  1312,  1315,  1071,
     524,   329,   993, -1228,  3468,  2499, -1228, -1228,   101, -1228,
    1107, -1228, -1228, -1228, -1228, -1228, -1228, 10950, -1228, -1228,
    1284,  1292, 10514,   327,  1296,  4156,  1311,   369,  3600,    37,
   -1228, -1228, -1228, -1228, -1228, -1228,  1323,  1327, -1228, -1228,
   -1228,  1039, -1228, -1228, -1228, -1228, -1228,  1335,  1345, -1228,
      43,  1336,  1340,  9677,  3860, -1228, -1228, -1228,   570, -1228,
   -1228,   672,  9746, -1228,   661, -1228,   327,  1242, -1228,  1341,
   -1228,     7, -1228,  1347,  1000, -1228,  1349,  1354,  1356,  1355,
     773, -1228, -1228, -1228, -1228,  5325,  1039, -1228,   398,  3600,
    3422,   173,  1364,  8034,  8653, -1228,  1362,   627, -1228, -1228,
    1367, -1228, -1228, -1228, 10514,   444,  1301,  1358, -1228,  1372,
   -1228, -1228, -1228, -1228, -1228,  1242,  4288,  1242, -1228,  1242,
   -1228, -1228, -1228, -1228,   329, -1228, -1228, -1228, -1228,   627,
     101,  1368, -1228, -1228,  1039,  9746,  1375,  1376,   125,  9746,
    3274,  1377, -1228,   570, -1228,  2840,  1378,  1071,  3172,  1039,
    1381, -1228,  8034, -1228,  1039, -1228, -1228,  1379,   570, -1228,
   -1228,   627,  1387,  9746,  9746,  9746,  1389,  1393, -1228,  2398,
    3422, -1228,  1392, -1228, -1228,   227, -1228, -1228,  3696,   627,
   -1228, -1228,   570,  1039,  1396,  1400,  1401,  9746,  1039, -1228,
   -1228, -1228, 10514,   661,   570, -1228, -1228,   847,  1039,  1039,
    1039,  1403, -1228,  1071, -1228, -1228, -1228, -1228,  4038, -1228,
   -1228, -1228,  1039,  1404,  1407, -1228,   661, -1228, -1228
};

/* YYDEFACT[STATE-NUM] -- Default reduction number in state STATE-NUM.
   Performed when YYTABLE does not specify something else to do.  Zero
   means the default is an error.  */
static const yytype_int16 yydefact[] =
{
      12,     0,     0,     0,     0,     0,     4,   699,   481,   489,
     482,   483,   486,   487,   484,   485,   465,   488,   464,   490,
     491,   492,   493,   494,   325,   453,   454,   455,   652,   653,
     173,   633,   633,     0,   340,   700,   701,     0,   711,     0,
       0,   326,     0,     0,   451,   340,   458,   469,   470,   463,
     478,   479,   651,     0,   720,   467,   709,     6,     0,     8,
     319,     1,    17,    62,    58,    59,     0,   306,    16,   303,
     745,     0,    78,    79,   745,    74,     0,     0,   305,   307,
     308,     0,   309,     0,   310,   311,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    10,
      11,     9,    13,    20,    21,    22,    23,    24,    25,    26,
     745,    27,    28,    29,    30,    31,    32,     0,    33,    34,
      35,    36,    37,    38,    14,   105,   111,   107,   106,    18,
     108,    15,   185,   186,   187,   188,   189,   190,   115,     0,
     299,   301,   175,   174,   632,   649,   650,   473,   319,     0,
       0,     0,   711,   633,   633,   425,     0,   343,   321,   340,
     352,   433,   404,   633,   439,   340,   384,     0,   329,   712,
     327,   466,     3,   340,   452,   457,   467,   462,   320,   460,
     459,     0,   480,   468,   721,   340,     0,     0,   707,     5,
       0,   312,   313,    19,     0,   736,     0,   304,     0,     0,
       0,     0,     0,   456,   720,   467,   658,     0,     0,     0,
     319,   319,   277,     0,     0,     0,     0,     0,   709,   235,
     720,     0,     0,    60,    61,     0,    48,    49,   319,     0,
     348,     0,    96,    97,   706,     0,   104,   319,   155,   154,
       0,   218,     0,     0,   162,   153,     0,   157,     0,     0,
       0,     0,     0,   352,     0,     0,   384,   128,     0,   502,
       0,     0,   637,   467,   303,   302,   474,   319,   633,   633,
       0,     0,   404,   633,   467,   740,   553,   554,   572,   573,
     574,   575,   576,   577,   578,   579,   580,   581,     0,   339,
       0,     0,     0,   547,   499,   500,   531,     0,     0,     0,
       0,     0,     0,     0,     0,   523,   335,   496,   497,   498,
     495,   550,   562,   560,   522,   549,   561,   467,   551,   552,
     415,     0,   336,     0,   319,   632,     0,   354,   406,   408,
     373,   632,   353,   405,   407,   424,   385,   341,   319,     0,
     319,   434,     0,   632,   633,   633,   423,   349,   399,   398,
     373,   355,   440,   342,   409,     0,   713,   722,   710,   332,
       0,   328,   330,   456,     0,   522,   467,   323,   461,   340,
       0,   322,   719,   717,   716,     0,   319,   315,   314,   703,
     702,     0,   704,     0,     0,   735,   109,   749,     0,   746,
      66,    47,    46,     0,   340,   352,     0,   655,   656,   654,
     657,     0,     0,    70,    88,     0,     0,    90,     0,     0,
       0,   226,     0,   225,     0,     0,   232,    12,     0,   233,
       0,     0,    95,     0,     0,    99,   345,   352,   346,    42,
       0,   705,     0,    52,     0,    51,     0,     0,     0,     0,
     217,   219,   224,   651,     0,   156,   202,   159,   158,     0,
       0,     0,     0,   702,     0,     0,     0,     0,     0,     0,
     319,     0,     0,     0,   373,     0,   130,     0,   683,   126,
     177,   720,   129,   319,   683,   635,     0,   634,   468,     0,
     304,     0,   633,   633,   633,   467,     0,   384,     0,   420,
     417,   633,   633,     0,   384,   409,     0,   560,   555,     0,
       0,   559,   556,   557,   319,     0,     0,     0,   570,   629,
     628,   571,   630,   631,   524,   535,   525,   534,   338,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   530,     0,     0,     0,     0,   739,   738,
     737,   416,   633,   439,   337,     0,   319,   633,   467,   366,
     374,   319,     0,   365,     0,   394,     0,     0,   413,     0,
     362,   632,   351,   403,   401,   632,   350,   402,   400,   422,
     411,     0,     0,   435,   356,   437,   428,   426,   410,   723,
     714,   708,   698,     0,   334,   324,   471,   718,   715,     7,
     319,   316,   319,     0,     0,   205,    12,     0,   744,     0,
       0,   319,     0,     0,    73,     0,     0,     0,     0,     0,
       0,   228,     0,   230,   231,   227,   348,     0,     0,    12,
     300,     0,   100,     0,   319,    98,     0,     0,     0,     0,
       0,   161,   160,   218,   668,     0,   221,   319,    56,     0,
       0,     0,     0,    75,     0,     0,     0,     0,     0,     0,
       0,     0,   672,   661,   662,     0,   450,   449,   677,   448,
     446,   673,   678,   680,     0,     0,     0,     0,   131,     0,
     467,   340,   660,   194,   199,   669,   637,   683,   477,   475,
       0,     0,   409,   389,   388,   444,   421,   442,   441,   386,
       0,   411,     0,     0,   633,   410,   384,   563,     0,     0,
       0,   425,     0,     0,     0,     0,   548,   545,     0,   532,
     623,   603,   622,   602,   596,   595,   594,   625,   605,   624,
     604,   618,   598,   619,   599,   626,   582,     0,   617,   597,
     616,   593,   612,   589,   613,   590,   611,   588,   614,   591,
     615,   592,   606,   583,   607,   584,   608,   585,   609,   586,
     610,   587,   529,   527,   528,   526,     0,   409,     0,     0,
     373,   375,   409,     0,   381,     0,   396,   395,   418,   414,
     364,   363,     0,     0,   436,   357,   412,   427,     0,   367,
       0,     0,   361,   429,   430,   358,   438,   431,   724,   331,
     472,   318,   317,    64,    65,    63,   319,     0,   751,   754,
     753,   747,   750,    44,     0,    43,    39,    72,    69,    71,
       0,   753,    88,     0,    91,   683,   276,   229,     0,   236,
     237,     0,     0,     0,   319,    41,     0,     0,   729,   727,
       0,    55,     0,     0,   743,    85,   742,     0,   102,   741,
      84,     0,     0,   200,   220,     0,    12,     0,   683,     0,
       0,   396,     0,     0,   319,     0,   675,   664,   663,   542,
     682,   536,   537,   539,   544,   541,   679,   447,     0,   122,
     120,     0,     0,   166,   168,     0,   176,   178,   180,   683,
       0,     0,   140,     0,   139,   659,   636,   638,   640,     0,
       0,     0,   476,   410,     0,   443,   387,   390,   392,   373,
       0,     0,   409,   564,     0,     0,     0,     0,   424,     0,
       0,     0,     0,     0,     0,   546,   533,     0,   411,   435,
     410,   397,   376,     0,     0,   410,   383,   382,   344,   419,
     368,     0,     0,   360,   359,   372,   371,   432,     0,   110,
       0,   396,     0,     0,     0,     0,    82,   683,     0,   112,
     234,     0,   720,    93,     0,    92,     0,   396,     0,     0,
       0,   725,   329,     0,    50,   319,     0,   667,   113,   300,
       0,     0,     0,    77,     0,   319,     0,     0,   543,     0,
       0,   681,   666,   144,   125,   167,   668,   124,   506,   319,
       0,     0,   678,   691,   183,     0,   143,   141,   136,   133,
     132,   135,   116,   660,   647,   646,   648,     0,   642,   242,
     263,     0,     0,     0,     0,   300,   288,   289,   282,   290,
     261,   257,   286,   281,   283,   284,   285,   287,   262,   258,
     259,   245,   252,   251,   255,   254,     0,   300,   264,   243,
     246,   247,   250,   256,   248,   249,   260,     0,   191,   123,
     121,     0,     0,   411,   391,   393,   410,   620,   600,   567,
     566,   565,     0,     0,   621,   601,   558,   627,   436,     0,
     377,   379,     0,     0,   370,   369,     0,   752,   748,   340,
       0,   753,    88,     0,     0,    89,     0,    67,     0,   101,
     347,   730,   728,   734,   733,   732,     0,    53,    54,     0,
     340,     0,   303,     0,     0,   208,   215,   209,   212,   211,
     201,   214,   210,   213,     0,   203,     0,    57,    76,     0,
     671,   676,   538,   540,   665,   340,   150,   149,   145,   151,
     146,     0,   503,   505,   515,     0,   509,     0,     0,   668,
       0,     0,     0,   117,     0,     0,   639,   645,   633,   644,
     660,   267,   279,   278,   280,   265,   195,   300,   244,   266,
     465,   464,     0,     0,     0,     0,   463,   467,     0,   666,
     445,   569,   568,   378,   380,   206,     0,     0,    40,    87,
      83,   683,    80,    68,    94,   726,   731,     0,     0,   223,
     340,     0,     0,   218,     0,   204,   127,   674,     0,   148,
     147,   152,   319,   169,     0,   504,     0,   506,   517,   519,
     179,   506,   511,   510,     0,   688,     0,     0,   690,   692,
       0,   684,   685,   138,   142,     0,   683,   641,     0,     0,
       0,     0,     0,     0,   319,   253,     0,   340,   207,    45,
       0,   103,    86,   222,     0,     0,     0,   126,   119,     0,
     171,   170,   165,   518,   516,   508,     0,   506,   512,   506,
     686,   687,   184,   689,     0,   694,   696,   697,   137,   340,
     633,     0,   197,   196,   683,   319,     0,     0,     0,   319,
       0,     0,   192,     0,    81,   348,     0,   668,     0,   683,
       0,   507,     0,   181,   683,   514,   513,   693,     0,   643,
     268,   340,     0,   319,   319,   319,     0,     0,   294,   683,
       0,   118,     0,   216,   200,     0,   172,   520,   521,   340,
     695,   134,     0,   683,     0,     0,     0,   319,   683,   269,
     193,   114,     0,     0,     0,   198,   275,     0,   683,   683,
     683,     0,   270,   668,   163,   182,   291,   293,     0,   273,
     272,   271,   683,     0,     0,   274,     0,   292,   164
};

/* YYPGOTO[NTERM-NUM].  */
static const yytype_int16 yypgoto[] =
{
   -1228, -1228,  -407, -1228, -1228, -1228, -1228,     9,    27,    24,
      53,  -571, -1228,    60,    66, -1228, -1228, -1228,    67, -1228,
   -1228,    69, -1228, -1228,    72, -1228,    73,  -772,  -774,    76,
   -1228,    78, -1228,  -368, -1228,   -86,    82,    86,    98,    99,
   -1228, -1228,   467, -1228,   332, -1116, -1228, -1228, -1050, -1228,
   -1228,   390, -1228,  1265, -1228, -1228, -1228, -1008, -1227, -1228,
     -72, -1228, -1228, -1228, -1228, -1228, -1228,   474, -1228,    18,
   -1228, -1228, -1228, -1228,   140,    23,    65, -1228, -1228, -1228,
    -623, -1228,   817,   105, -1228, -1228, -1228, -1228, -1228,  -908,
   -1228,  -965,   416, -1228,   487, -1228,   488,   117, -1228, -1228,
   -1228,  -599, -1228, -1228,    10, -1228,  1324,   -41, -1228,  1433,
      16,   501, -1228,   881,   -83,     8,  -619,  1338,  2069,    39,
     -53,  1514,    89,   -29,  -556,  -226,   700,   781,  -458,   812,
      -1,   240,   -31,   421,   -16,   -96, -1228, -1228, -1228, -1228,
     -85,  1429, -1228,  -375,  -138, -1228, -1228, -1228, -1067,   271,
   -1228,  -723, -1228, -1228,   276, -1228,  2028,   988, -1228,  -815,
   -1228,   507,   510, -1228,  -632, -1228, -1228,   761,  -160,  -577,
   -1228,    22,   815, -1228, -1228, -1228,   489, -1228, -1228,   266,
   -1228,  -238,   -89, -1228, -1228,   346,  -628,   330,  -949, -1228,
    -646,   736,  -433,   197, -1228, -1228,   243,     5,  1630,   -26,
   -1228,  1114,  -294,   -74,  -115, -1228,  -388,  1412, -1228,   685,
      40,  -200, -1228,  -570
};

/* YYDEFGOTO[NTERM-NUM].  */
static const yytype_int16 yydefgoto[] =
{
       0,     4,     5,   101,   102,   103,   952,  1026,  1027,  1028,
    1029,   433,   434,  1030,  1031,   856,   110,   111,  1032,   113,
     114,  1033,   818,   208,  1034,   117,  1035,   848,   617,  1036,
     406,  1037,   421,   231,   232,   233,  1038,  1039,  1040,  1041,
     606,  1111,   125,   468,   258,  1012,  1155,  1234,   893,  1007,
    1154,   992,  1138,   242,   126,   884,   996,  1214,  1262,  1300,
      40,   677,   127,  1266,   998,   128,   129,   130,   131,  1042,
    1178,  1320,   899,  1240,  1283,  1043,  1044,   979,  1120,  1121,
     439,   440,   441,  1045,   215,   216,   136,   629,   417,  1046,
    1047,  1048,  1049,  1239,  1050,  1051,  1052,  1053,   138,  1054,
    1055,  1346,  1056,  1174,  1057,   140,   141,   270,   191,    41,
     192,   360,   361,   362,   157,   178,   425,   159,   347,   253,
     161,   272,   254,   255,   587,   165,   696,   697,   668,   669,
     201,    44,   305,   203,    46,    47,    48,   266,   481,   689,
      49,    50,    51,   306,   379,   308,   309,   470,  1143,  1144,
    1302,  1145,  1146,  1217,  1218,  1327,   310,   517,   311,   870,
     871,   872,   873,   988,   312,   505,   717,   313,   314,   315,
     316,   349,   476,   477,   682,   896,   897,  1017,  1160,  1158,
    1018,    52,    53,   400,   401,   898,   671,  1135,   853,   686,
     672,   673,  1347,  1004,  1152,  1228,  1229,   184,    54,   387,
     432,   317,   188,    56,   374,   840,   971,   318,   319,   850,
     199,   388,   389,   811
};

/* YYTABLE[YYPACT[STATE-NUM]] -- What to do in state STATE-NUM.  If
   positive, shift that token.  If negative, reduce the rule whose
   number is the opposite.  If YYTABLE_NINF, syntax error.  */
static const yytype_int16 yytable[] =
{
      43,    43,   244,   443,   428,   164,   229,   828,   365,   246,
     627,   307,   218,   245,   104,   139,   164,    42,    58,   190,
     851,   612,   876,   132,   787,   422,   243,   175,   133,   106,
     809,   698,   105,   874,   866,   674,   808,   977,    43,   809,
     202,   681,   158,   169,  1090,   180,   822,  1141,   955,   455,
     262,   956,   358,   145,   146,     7,   633,     7,   107,    43,
    1165,   230,   230,   991,   591,   108,     7,   259,   890,    71,
     134,   109,   112,   160,   115,  1215,   337,   116,   118,   546,
     598,   119,   353,   120,   160,  1208,     7,   121,   323,   891,
     771,   122,  1258,   357,   456,   271,   554,   149,   195,   142,
     244,   787,   457,   123,   124,     7,   385,   384,   261,   396,
     135,   245,   372,   357,   206,   418,  1354,   143,     7,   391,
     322,   186,   137,   163,   243,   663,   664,   621,   892,   771,
     151,   863,   622,    61,   163,   185,   185,   376,   260,  1368,
      35,    36,    35,    36,   164,  1267,   187,    43,   514,   144,
     248,    35,    36,     7,   335,   547,   164,   169,   168,   151,
     648,   147,   392,     7,   168,  1315,     7,    43,   381,   407,
     408,    35,    36,   390,   368,   329,   334,  1321,   772,   495,
    1221,   367,    37,   404,   359,   175,    38,   423,   168,  1216,
      35,    36,  1331,   371,   355,   219,   436,  1293,  1301,   807,
    1226,   164,  1165,    35,    36,   385,   326,   338,   431,    43,
      43,    37,   160,  1285,   271,    38,  1345,   860,   172,   649,
     874,   516,   831,   196,   160,   339,   459,    43,  1355,  1308,
      37,   155,   377,   378,    38,   475,    43,   273,    35,    36,
      43,   395,   450,  1002,   175,   451,   874,  1101,    35,    36,
     155,    35,    36,  -704,   901,   596,   466,   442,   307,   500,
     168,  1332,   163,   833,  1097,   844,    43,   195,  1316,   427,
    1246,   271,  1213,   346,   163,  1222,  1223,     7,    37,  1344,
     181,   514,    38,   174,   223,     7,   515,    59,    37,   546,
     329,   334,    38,   553,   355,   356,   357,   564,   185,   567,
     885,     7,   800,   507,   845,   185,   846,   486,   488,   793,
    1107,   610,   493,  1286,   346,   189,  1287,  1343,  1189,   163,
     698,   155,  1192,    43,   168,   224,    60,  -333,   185,   167,
       7,  1281,     7,   594,   164,   601,   149,    43,   452,    43,
     164,   692,   357,     7,   635,   579,   195,   879,  1324,   880,
    1342,  1108,   543,   588,   516,  1366,   484,   874,   874,   544,
     646,   590,    35,    36,  1134,   547,   574,   578,     7,   213,
      35,    36,   787,   809,   194,    43,   809,   595,   597,  1087,
    1088,   624,   193,  1092,   626,   385,    35,    36,   847,  -333,
     198,   214,   958,   230,     7,   844,   185,   195,   151,   230,
     428,     7,   160,   207,  1363,   443,  1104,   443,   160,   919,
      37,   552,  1245,   557,    38,    35,    36,    35,    36,   654,
     174,   865,    45,    45,   386,   982,    37,   881,    35,    36,
      38,   393,   679,   365,   845,   545,   846,   209,   842,   649,
    1296,   174,   703,   586,  -298,   294,   295,     7,   385,   981,
     267,   210,   163,    35,    36,   479,  1003,    37,   163,    43,
      45,    38,     7,   715,   659,   637,   638,   670,   150,   663,
     664,   678,    43,   670,    25,    26,    27,   460,     7,    35,
      36,    45,   452,    33,   869,   983,    35,    36,   670,   486,
     488,   493,   700,  1089,   705,   339,   355,   373,  1268,   324,
     174,   413,  1207,    43,   329,   334,   414,   787,   920,  1100,
     385,   921,   415,   574,   578,   768,   346,   150,   847,    37,
     773,  1125,  1126,   152,  1094,   211,    37,    25,    26,    27,
      38,   250,    35,    36,   251,   293,  1059,   307,  1060,   155,
    -340,     7,   186,   156,  1305,   651,  1306,    35,    36,   639,
    1136,  1134,   149,  1137,   586,    43,   452,   212,   155,   801,
      43,   802,   452,    35,    36,   385,   548,   416,   794,    45,
     814,  1008,    37,   155,   447,   174,    38,   448,   456,   788,
    1256,   222,     7,   812,   704,   712,   458,    37,   225,   363,
     820,    38,    43,   836,   798,   969,   703,   164,   894,    43,
     230,    43,  -340,   837,   549,   550,   855,   838,   174,   359,
      43,   326,  1009,  1010,   151,  1011,  1061,    43,   666,   393,
     970,   667,   803,   874,   195,  1148,    35,    36,  1186,   294,
     295,    45,    45,    43,   824,     7,   104,   139,    43,   340,
     832,   226,    43,   195,    43,   132,    43,   341,   857,    45,
     133,   106,   911,   234,   105,   843,   788,   342,    45,   442,
     886,   442,    45,   804,   235,   427,    37,    35,    36,   586,
      38,     7,   456,  1002,   947,   641,  1322,   797,   642,   346,
     107,   149,    25,    26,    27,   523,   670,   108,    45,   195,
     326,   903,   134,   109,   112,   237,   115,     7,   529,   116,
     118,  1260,   891,   119,  1261,   120,   174,    37,   456,   121,
     918,   152,   340,   122,  1195,   163,   655,  1196,   561,   934,
      35,    36,   540,   541,   542,   123,   124,   346,  1212,   267,
     342,   156,   135,  1213,   456,  -501,   562,  -501,   704,  1352,
     354,   892,   656,   151,   137,    45,   586,   150,   797,  1359,
    1360,  1361,   307,    25,    26,    27,    35,    36,  1250,    45,
      37,    45,   168,  1365,    38,   948,   930,  -501,    25,    26,
      27,   935,   611,   666,   634,   670,   667,   670,   370,   369,
     346,   267,    35,    36,   326,     1,     2,     3,  -720,  -720,
     339,   695,   339,   966,   704,   168,    37,    45,   177,   150,
      38,   961,   179,  1279,   911,    43,   684,   934,  -670,   397,
     398,   375,   365,  1276,  -720,   411,   104,   139,  1277,   174,
     326,   419,    37,   986,   670,   132,    38,   399,   174,  1209,
     133,   106,  1210,    43,   105,   267,   412,   346,  -670,   385,
     104,   139,   424,   144,   666,   429,   326,   667,   430,   132,
     993,  1311,   685,   150,   133,   106,   586,   670,   105,   984,
     107,   704,   307,    43,   465,   479,  1325,   108,    25,    26,
      27,  1329,   134,   109,   112,   489,   115,   797,  1098,   116,
     118,    45,  1083,   119,   107,   120,  1003,  1110,   670,   121,
    1356,   108,  1357,   122,    45,   490,   134,   109,   112,   174,
     115,  1358,   175,   116,   118,   123,   124,   119,   502,   120,
     174,  1066,   135,   121,   844,   503,   195,   122,   174,    28,
      29,  1157,   504,   885,   137,    45,   556,  1079,   820,   123,
     124,  1083,   518,   230,  1109,   592,   135,    31,    32,   580,
     174,   460,   693,   599,  1129,   174,   704,   593,   137,   704,
     670,   460,   699,   963,   602,   846,   670,   603,  1147,   339,
      25,    26,    27,   607,   964,   443,   670,   608,   262,   339,
    1149,    43,  1176,   817,    43,   195,   887,    45,   888,   670,
     609,   614,    45,  1364,    43,   259,   615,  1185,   359,  1124,
     104,   139,   616,    25,    26,    27,   618,  1117,    43,   132,
     619,   586,  1118,   620,   133,   106,  1187,   623,   105,  1014,
    1015,  1016,  1227,   625,   363,   460,   694,   586,   244,   797,
     630,    45,  1142,    45,   704,   246,  1175,  1199,   174,   245,
     993,   631,    45,   339,   107,   262,  1231,   632,  1232,    45,
     636,   108,   243,  1270,  1119,  1271,   134,   109,   112,   497,
     115,   501,   894,   116,   118,    45,   260,   119,   640,   120,
      45,   643,   788,   121,    45,   644,    45,   122,    45,   428,
     645,   647,   653,   704,   561,   932,   649,   650,   657,   123,
     124,   675,  1140,   676,   666,   670,   135,   667,    25,    26,
      27,   683,   562,  1175,   701,   661,   714,   174,   137,  1242,
     906,     7,   267,   662,   663,   664,   713,     7,    25,    26,
      27,    25,    26,    27,   716,    55,    55,  1253,   661,   718,
     150,   529,   762,   260,   763,   764,   662,   663,   664,   765,
     665,   767,     7,   776,   778,   790,   806,   813,   324,   834,
     815,  1241,  1157,   174,   456,   816,   325,   823,   166,   835,
     826,   827,   586,    55,   171,   797,   150,   176,   174,   166,
     307,   830,   852,   841,   894,   861,  1142,   183,   797,   456,
     174,  1259,   864,   867,    55,   174,   868,   791,   889,   666,
    1237,   878,   667,   904,   895,   205,    35,    36,   475,   695,
     670,   907,    35,    36,   908,   912,   894,   925,   926,   928,
     217,   221,    43,  1291,   931,   929,   205,   205,   936,   941,
     155,    43,   247,   950,   951,   959,   953,    35,    36,   442,
     307,   954,   967,  1295,   174,   973,    37,    45,   894,   968,
      38,   256,    37,   972,   974,   670,    38,   975,   976,   978,
     980,  1142,   985,    43,  1312,  1142,   894,   994,  1317,   989,
     326,   990,   995,   263,   997,    45,   326,    37,  1013,  1058,
    1063,    38,   274,  1064,  1065,   205,   164,   330,   330,  1067,
     336,  1072,  1334,  1335,  1336,  1073,  1074,   350,   330,  1076,
    1080,   326,   366,   670,    43,    45,  1081,   166,    43,  1142,
    1086,  1142,  1093,  1142,     7,  1095,  1351,  1099,   670,   166,
    1128,  1130,  1309,   670,    71,  1153,   174,  1150,  1151,  1161,
     247,  1353,    43,    43,    43,   205,   256,  1166,   670,   174,
    1169,  1162,  1163,  1164,    55,    55,  1183,   409,   410,  1184,
    1288,   456,   670,   452,   427,  1188,    43,   670,  1193,   942,
       7,  1194,    55,  1198,   166,  1197,  1205,   670,   670,   670,
    1206,    55,  1220,  1224,   437,    55,   444,   445,  1225,  -297,
     446,   670,     7,   454,   330,   330,  1248,  -296,   464,   330,
    1249,  1243,   256,   171,   205,   256,   478,   393,  1251,    35,
      36,   485,   487,   487,   163,     7,  -295,   494,  1252,  1269,
    1254,   267,  1272,   363,  1255,  1265,    45,  1273,  1274,   324,
      25,    26,    27,  1275,  1289,  1297,    45,   331,  1292,   150,
    1294,   506,  1298,  1299,  1310,  1313,  1314,   150,  1319,    37,
      45,  1323,   456,    38,  1326,    35,    36,  1330,  1333,  1337,
     581,    25,    26,    27,  1338,  1341,   555,  1348,   558,   330,
     560,  1349,  1350,   326,  1362,   330,  1115,    35,    36,  1213,
    1367,  1179,    55,  1116,    55,   252,  1204,   330,   330,   330,
    1340,   383,   854,  1168,   265,    37,  1122,  1123,   330,   152,
      35,    36,   170,  1106,   799,   267,     7,   166,   939,   905,
     182,   197,   877,   166,    25,    26,    27,    37,  1264,   156,
      55,    38,  1263,   150,  1078,   719,  1132,   604,   605,   155,
    1133,   900,  1156,   227,  1280,     7,  1238,   454,   236,  1247,
      37,   326,   938,   148,    38,   613,  1339,  1307,   965,     0,
       0,   144,   582,     0,     0,   658,   205,     0,     0,   205,
     155,   150,   628,     0,   326,     0,     0,     0,   205,     0,
     394,     0,   324,     0,   205,     0,     0,     0,   162,     0,
     581,    25,    26,    27,     0,     0,     0,     0,     0,   162,
     150,    35,    36,     7,   487,   487,   487,     0,   426,     0,
     652,   330,   330,     0,    55,   330,   330,   330,   794,   330,
       0,   660,     0,   155,     0,     0,     0,   680,     0,     0,
      35,    36,     0,   256,     0,     0,   469,     0,   691,   474,
     456,    37,     0,     0,     0,   152,   382,     0,   461,   706,
     382,   382,     0,     0,     0,     0,     0,     0,    55,     0,
       0,   382,     0,     0,    45,   156,     0,     0,     0,     0,
      37,     0,     0,    45,    38,     0,     0,   382,     0,     0,
       0,     0,   582,     0,     0,   583,   382,   435,    35,    36,
     155,     0,     0,     0,   326,     0,     7,     0,     0,     0,
     449,   382,     0,     0,   382,    45,   766,   328,   333,     0,
      55,   770,     0,     0,     0,    55,   480,   348,   352,     0,
       0,     0,     7,     0,     0,   330,     0,   162,    37,   330,
       0,     0,    38,   267,   330,   330,     0,   330,     0,   162,
     462,   204,   330,   463,     0,     0,    45,   366,   346,     0,
      45,   150,   326,     0,    55,     0,    55,   220,     0,   324,
       0,     0,     0,     0,     0,    55,     0,     0,    25,    26,
      27,     0,    55,   256,    45,    45,    45,   150,     0,   523,
     166,    35,    36,     0,   162,   205,     0,     0,    55,     0,
       0,     0,   529,    55,     0,     7,     0,    55,    45,    55,
       0,    55,     0,   706,   256,   330,     0,    35,    36,   330,
     330,   330,   330,   330,   538,   539,   540,   541,   542,   875,
       0,    37,   328,   333,     7,    38,     0,   348,     0,     0,
     205,     0,   267,   482,     0,     0,   483,     0,     0,     0,
     144,   155,     0,     0,     0,     7,     0,    37,     0,     0,
     150,    38,     0,     0,     0,     0,     0,   687,   909,   706,
       0,   249,   794,     0,   380,     0,     0,   155,   380,   380,
       7,   326,     0,   702,     0,     0,   162,   402,   403,   380,
      35,    36,   148,     0,  -340,     0,     0,     0,     0,     0,
     177,     0,   420,     0,     0,   380,   149,     0,   573,   577,
     150,     0,     0,     0,   380,     0,     0,   148,   585,    35,
      36,     0,     0,     0,     0,   177,     0,   162,     0,   453,
      37,   149,   380,   162,    38,   150,   706,     0,     0,   471,
      35,    36,   491,     0,     0,   492,   330,     0,   330,     0,
     346,     0,   330,     0,   330,   330,  -340,     0,     0,    37,
       0,     0,     0,   152,     0,    35,    36,     0,   151,     0,
      55,   250,     0,     0,   251,     0,     0,     0,     0,   155,
      37,     0,     0,   156,   152,     0,     0,   256,     0,     0,
       0,     0,   153,   151,     0,   154,   205,     0,    55,     0,
     155,     0,     0,     0,   156,    37,     7,   825,     0,   152,
       0,     0,     7,     0,   426,     0,   875,   153,     0,     0,
     154,   706,     0,     0,   706,   155,   330,     0,    55,   156,
       0,     0,     0,     7,     0,   589,     0,   702,   858,     0,
       0,     0,   875,   324,     0,   205,   328,   333,   348,   324,
       0,   782,    25,    26,    27,   573,   577,   571,     0,     0,
       0,   150,     0,     0,     0,   805,     0,   150,     0,   810,
     148,   382,     0,     0,     0,     0,   330,   819,   821,    25,
      26,    27,   205,     0,     0,     0,     0,     0,   150,     7,
       0,    35,    36,   910,    25,    26,    27,    35,    36,   706,
     382,     0,   849,     0,     0,   330,   330,     0,     0,     0,
       0,     0,   859,     0,     0,     0,   348,   352,    35,    36,
       0,   348,     0,     0,   661,   256,   393,     0,   205,  1190,
       0,    37,   662,   663,   664,    38,   366,    37,    67,    55,
       0,    38,     0,   783,   786,     0,   784,     0,   706,    55,
       0,   155,   796,   875,   875,   326,     0,     7,    37,   264,
     933,   326,   152,    55,     0,   205,     0,     0,     0,     0,
     153,     0,     0,   154,    35,    36,     0,     0,   155,     0,
       0,  1159,   156,     0,     0,   666,     0,     0,   667,     0,
     162,    78,    79,    80,   324,     0,    82,     0,    84,    85,
       0,     0,   782,    25,    26,    27,     0,     0,     0,     0,
       0,   957,   150,     7,    37,     7,     0,     0,   152,     0,
       0,  1177,     0,     0,     0,   205,   250,   330,   321,   251,
     330,     0,     0,     0,   155,     0,     0,     0,   156,     0,
       0,     0,    35,    36,     0,   910,   364,     0,   933,     0,
     456,     0,   148,     0,     0,     0,     0,   256,   782,    25,
      26,    27,     0,     0,     0,   786,   149,     0,   348,     0,
     150,     0,   327,   332,  1200,  1201,     0,  1202,   247,     0,
       0,     0,    37,   351,     0,   849,    38,     0,   263,   380,
       0,     0,     0,     0,   783,   849,   380,   862,    35,    36,
      35,    36,   155,     0,     0,     0,   326,     0,     0,     0,
       0,     7,     0,     0,   195,  1230,   839,     0,   380,   256,
       0,     0,     0,  1082,     0,     0,     0,     0,   151,     0,
       0,   585,     0,     0,     0,     0,   205,     0,    37,   256,
      37,     0,    38,     0,   152,     0,     7,     0,   393,  1096,
     783,     0,   153,   862,     0,   154,     0,     0,   155,     0,
     155,     0,   326,     0,   156,     0,   496,    55,   256,   327,
     332,     0,  1082,     0,   351,     0,    55,   508,   509,   510,
     511,   512,   513,   324,     7,     0,     0,     0,     0,     0,
       0,   343,     0,     0,   924,     0,    35,    36,     0,     0,
       0,   150,  1159,     0,   256,     0,     0,     0,   680,     0,
       0,     0,   810,     0,     0,  1091,   382,   566,   205,   875,
     569,   148,     0,     0,     0,     0,     0,     0,     0,   144,
     256,    35,    36,     0,     0,     0,    37,     0,  1230,   150,
     152,     0,     0,     0,   559,     0,     0,     0,   250,    55,
     563,   251,     0,    55,     0,     0,   155,     0,     0,   166,
     156,     0,   570,   572,   576,     0,     0,     0,     0,    35,
      36,    37,     0,   584,     0,    38,     0,    55,    55,    55,
       0,  1191,     0,   344,   256,     0,   345,     0,   999,     0,
       0,   346,   786,     0,   796,   326,     0,    25,    26,    27,
       0,    55,  1000,     0,     0,     0,   205,     0,     0,    37,
       7,     0,   962,   152,     0,     0,     0,     0,     0,     0,
       0,   491,     0,     0,   492,     0,     0,   661,     0,   346,
       0,     0,     0,   156,     0,   662,   663,   664,     0,   665,
       0,     0,     0,  1236,     0,     0,     0,   324,     0,     0,
       0,     0,     7,     0,     0,   575,   849,  1139,     0,   690,
       0,     0,     0,   474,     0,   150,     0,     0,     0,     0,
       0,  1001,     0,     0,   480,     0,   559,   563,     0,     0,
     570,   572,   576,     0,   584,     0,     0,     0,   666,   393,
       0,   667,  1257,     0,     0,    35,    36,   721,   723,   724,
     725,   726,   728,   730,   732,   734,   735,   736,   737,   739,
     741,   743,   745,   747,   749,   751,   753,   755,   757,   759,
     761,     0,     0,     0,     0,     0,     0,   786,  1284,     0,
     523,     0,     0,     0,   380,    37,     0,    35,    36,    38,
     775,   528,     0,   529,     0,     0,     0,     0,  1102,  1103,
    1105,     0,     0,     0,  1304,     0,     0,     0,     0,   326,
       0,     0,     0,   536,   537,   538,   539,   540,   541,   542,
       0,   364,     0,     0,     0,     0,   769,    37,     0,     0,
       0,   152,     0,   426,     0,     0,     0,     0,     0,   250,
     780,     0,   251,     0,   781,     0,     0,   155,     0,   785,
     789,   156,   792,     0,  1211,     0,     0,   795,  1284,     0,
       0,   882,     0,     7,     0,     0,   195,   275,     0,     0,
       0,   276,   277,   278,   279,   280,   281,   282,   283,   284,
     285,   286,   287,     0,     8,     9,    10,    11,    12,    13,
      14,    15,    16,    17,    18,    19,    20,    21,    22,    23,
     288,     0,     0,     0,     0,     7,     0,     0,     0,    25,
      26,    27,    28,    29,     0,   290,   291,     0,   883,     0,
     769,     0,     0,     0,   780,   781,   785,   792,   795,    30,
      31,    32,     0,     0,     0,   913,   915,   741,   747,   757,
       0,   923,   324,     0,     0,    33,   523,   292,    35,    36,
     144,   293,     7,     0,     0,     0,     0,     0,     0,   529,
     150,     0,     0,     0,     0,   294,   295,     0,     0,     0,
       0,     0,   296,     0,  1219,   297,     0,   298,     0,   536,
     537,   538,   539,   540,   541,   542,     0,     0,    37,   456,
      35,    36,    38,     0,     0,     0,     0,     0,    25,    26,
      27,     0,     0,   299,     0,     0,   300,   301,   302,   162,
       0,   195,   303,   304,     7,     0,     0,   195,   278,   279,
     280,   281,   282,   283,   284,   285,   286,   287,     0,     0,
      37,     0,     0,     0,    38,     0,     0,    35,    36,     0,
       7,     0,   491,     7,     0,   492,  1219,     0,     0,     0,
     346,   940,     0,   943,   326,     0,     0,   944,     0,   945,
     946,     8,     9,    10,    11,    12,    13,    14,    15,  1170,
      17,  1171,    19,    20,    21,    22,    23,    37,     0,     0,
     148,    38,     0,     0,     0,     0,    25,    26,    27,    28,
      29,     0,   794,   987,     0,     0,     0,   155,   150,    35,
      36,   326,     0,     0,     0,     0,    30,    31,    32,     0,
       0,     0,     0,     0,     0,     0,   294,   295,     0,  1006,
       0,     0,    33,   257,     0,    35,    36,     0,    35,    36,
       0,   943,  1062,     0,     0,     0,     0,     0,     0,    37,
       0,     0,     0,    38,  1069,  1070,     0,  1071,     0,     0,
       0,   450,     0,     0,   451,  1077,     0,     0,     0,   155,
       0,     0,     0,     0,     0,    37,     0,     0,    37,    38,
    1172,     0,   152,     0,     0,     0,     0,     0,     0,     0,
     153,   584,     0,   154,     0,     0,     0,     0,   155,  1173,
       0,     0,   156,     0,     0,     0,     0,     0,     0,     0,
     364,     0,  1005,     0,     7,     0,     0,   195,   275,     0,
    1084,  1085,   276,   277,   278,   279,   280,   281,   282,   283,
     284,   285,   286,   287,     0,     8,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      23,   288,     0,     0,    67,     0,   289,     0,     0,     0,
      25,    26,    27,    28,    29,     0,   290,   291,     0,     0,
       0,     0,     0,     0,     0,  1112,     0,     0,     0,     0,
      30,    31,    32,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    33,     0,   292,    35,
      36,     0,   293,     0,     0,     0,     0,    78,    79,    80,
    1181,  1182,    82,     0,    84,    85,   294,   295,     0,     0,
       0,  1113,     0,   296,     0,     0,   297,     0,   298,     0,
       0,     0,     0,     0,     0,     0,   519,   520,     0,    37,
     523,     0,   785,    38,     0,   795,     0,   524,   525,   526,
     527,   528,     0,   529,   299,     0,     0,   300,   301,   302,
       0,     0,  1114,   303,   304,     0,     0,     0,     0,     0,
       0,     0,     0,   536,   537,   538,   539,   540,   541,   542,
       0,     0,     0,   882,     0,     7,     0,     0,   195,   275,
       0,     0,  1235,   276,   277,   278,   279,   280,   281,   282,
     283,   284,   285,   286,   287,     0,     8,     9,    10,    11,
      12,    13,    14,    15,    16,    17,    18,    19,    20,    21,
      22,    23,   288,     0,     0,     0,     0,     0,     0,     0,
       0,    25,    26,    27,    28,    29,     0,   290,   291,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    30,    31,    32,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    33,     0,   292,
      35,    36,     0,   293,     0,     0,     0,     0,   519,   520,
       0,  1290,   523,     0,     0,     0,     0,   294,   295,   524,
     525,     0,     0,   528,   296,   529,     0,   297,     0,   298,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      37,     0,     0,     0,    38,   536,   537,   538,   539,   540,
     541,   542,     0,     0,     0,   299,     0,  1318,   300,   301,
     302,   688,     0,     7,   303,   304,   195,   275,     0,     0,
    1328,   276,   277,   278,   279,   280,   281,   282,   283,   284,
     285,   286,   287,     0,     8,     9,    10,    11,    12,    13,
      14,    15,    16,    17,    18,    19,    20,    21,    22,    23,
     288,     0,     0,     0,     0,     0,     0,     0,     0,    25,
      26,    27,    28,    29,     0,   290,   291,     0,     0,     0,
       0,   519,   520,   521,   522,   523,     0,     0,     0,    30,
      31,    32,   524,   525,   526,   527,   528,     0,   529,   530,
       0,     0,     0,     0,     0,    33,     0,   292,    35,    36,
       0,   293,     0,   531,   532,   533,   534,   535,   536,   537,
     538,   539,   540,   541,   542,     7,     0,     0,     7,     0,
       0,   195,   296,     0,     0,   297,     0,   298,   278,   279,
     280,   281,   282,   283,   284,   285,   286,   287,    37,     0,
       0,     0,    38,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   393,   299,     0,  1282,   300,   301,   302,  1233,
       0,     7,   303,   304,   195,   275,     0,     0,     0,   276,
     277,   278,   279,   280,   281,   282,   283,   284,   285,   286,
     287,     0,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    23,   288,     0,
      35,    36,     0,    35,    36,     0,     0,    25,    26,    27,
      28,    29,     0,   290,   291,     0,     0,     0,     0,     0,
     294,   295,     0,     0,     0,     0,     0,    30,    31,    32,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      37,     0,     0,    33,   152,   292,    35,    36,     0,   293,
       0,     0,   250,     0,     0,   251,     0,     0,     0,     0,
     155,     0,     0,     0,   156,     0,     0,     0,     0,     0,
     296,     0,     0,   297,     0,   298,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    37,     0,     0,     0,
      38,  1019,     0,  -300,    63,     0,     0,     0,    64,    65,
      66,   299,     0,     0,   300,   301,   302,     0,     0,     0,
     303,   304,     0,    67,  -300,  -300,  -300,  -300,  -300,  -300,
    -300,  -300,  -300,  -300,  -300,  -300,  -300,  -300,  -300,  -300,
       0,     0,     0,  1020,    69,     0,  -240,     0,     0,  -300,
    -300,  -300,  -300,  -300,     0,     0,     0,     0,     0,     0,
       0,     0,    71,    72,    73,  1021,    75,    76,    77,  -300,
    -300,  -300,  1022,  1023,  1024,     0,    78,    79,    80,     0,
      81,    82,    83,    84,    85,  -300,  -300,     0,  -300,  -300,
       0,     0,    86,     0,     0,     0,    90,    91,    92,    93,
      94,    95,    96,     8,     9,    10,    11,    12,    13,    14,
      15,     0,    17,     0,    19,    20,    21,    22,    23,     0,
       0,     0,     0,     0,     0,     0,    97,     0,  -300,     0,
       0,    98,  -300,  -300,     0,     0,     0,  1025,     0,     0,
       0,     0,     0,     0,     0,     7,     0,     0,   195,   275,
       0,     0,  -300,   276,   277,   278,   279,   280,   281,   282,
     283,   284,   285,   286,   287,     0,     8,     9,    10,    11,
      12,    13,    14,    15,    16,    17,    18,    19,    20,    21,
      22,    23,   288,     0,     0,     0,     0,   289,     0,     0,
       0,    25,    26,    27,    28,    29,     0,   290,   291,     0,
       0,     0,     0,   519,   520,   521,   522,   523,     0,     0,
       0,    30,    31,    32,   524,   525,   526,   527,   528,     0,
     529,   530,     0,     0,     0,     0,     0,    33,     0,   292,
      35,    36,     0,   293,     0,   531,   532,   533,   534,   535,
     536,   537,   538,   539,   540,   541,   542,   294,   295,     0,
       0,     0,     0,     0,   296,     0,     0,   297,     0,   298,
       0,     0,     0,     7,     0,     0,     0,     0,     0,     0,
      37,     0,     0,     0,    38,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   299,     0,     0,   300,   301,
     302,     0,     0,     7,   303,   304,   195,   275,     0,     0,
     467,   276,   277,   278,   279,   280,   281,   282,   283,   284,
     285,   286,   287,     0,     8,     9,    10,    11,    12,    13,
      14,    15,    16,    17,    18,    19,    20,    21,    22,    23,
     288,     0,     0,     0,     0,     0,     0,     0,    24,    25,
      26,    27,    28,    29,     0,   290,   291,     0,    35,    36,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    30,
      31,    32,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    33,    34,   292,    35,    36,
       0,   293,     0,     0,     0,     0,     0,     0,    37,     0,
       0,     0,   152,     0,     0,     0,     0,     0,     0,     0,
     250,     0,   296,   251,     0,   297,     0,   298,   155,     0,
       0,     7,   156,     0,     0,     0,     0,     0,    37,     0,
       0,     0,    38,     0,     0,     0,     0,    39,     0,     0,
       0,     0,     0,   299,     0,     0,   300,   301,   302,     0,
       0,     7,   303,   304,   195,   275,     0,     0,   473,   276,
     277,   278,   279,   280,   281,   282,   283,   284,   285,   286,
     287,     0,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    23,   288,     0,
       0,     0,     0,     0,     0,     0,     0,    25,    26,    27,
      28,    29,     0,   290,   291,     0,    35,    36,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    30,    31,    32,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    33,     0,   292,    35,    36,     0,   293,
       0,     0,     0,     0,     0,     0,    37,     0,     0,     0,
     152,     0,     0,   294,   295,     0,     0,     0,   250,     0,
     296,   251,     0,   297,     0,   298,   155,     0,     0,     7,
     156,     0,     0,     0,     0,     0,    37,     0,     0,     0,
      38,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   299,     0,     0,   300,   301,   302,     0,     0,     7,
     303,   304,   195,   275,     0,     0,  1244,   276,   277,   278,
     279,   280,   281,   282,   283,   284,   285,   286,   287,     0,
       8,     9,    10,    11,    12,    13,    14,    15,    16,    17,
      18,    19,    20,    21,    22,    23,   288,   916,     0,     0,
       0,     0,     0,     0,   740,    25,    26,    27,    28,    29,
       0,   290,   291,     0,    35,    36,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    30,    31,    32,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    33,     0,   292,    35,    36,     0,   293,     0,     0,
       0,     0,     0,     0,    37,     0,     0,     0,   152,     0,
       0,     7,     0,     0,     0,     0,   250,     0,   296,   251,
       0,   297,     0,   298,   155,     0,     0,     0,   156,     0,
       0,     0,     0,     0,    37,     0,     0,     0,    38,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   393,   299,
       0,  1303,   300,   301,   302,     0,     0,     7,   303,   304,
     195,   275,     0,     0,     0,   276,   277,   278,   279,   280,
     281,   282,   283,   284,   285,   286,   287,     0,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,   288,   917,    35,    36,     0,     0,
       0,     0,   746,    25,    26,    27,    28,    29,     0,   290,
     291,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    30,    31,    32,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    37,     0,     0,    33,
     152,   292,    35,    36,     0,   293,     0,     0,   250,     0,
       0,   251,     0,     0,     0,     0,   155,     0,     0,     0,
     156,     0,     0,     0,     0,     0,   296,     0,     0,   297,
       0,   298,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    37,     0,     0,     0,    38,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   299,     0,   707,
     300,   301,   302,     0,     0,     7,   303,   304,   195,   275,
       0,     0,     0,   276,   277,   278,   279,   280,   281,   282,
     283,   284,   285,   286,   287,     0,     8,     9,    10,    11,
      12,    13,    14,    15,    16,    17,    18,    19,    20,    21,
      22,    23,   288,     0,     0,     0,     0,     0,     0,     0,
       0,    25,    26,    27,    28,    29,     0,   290,   291,     0,
       0,   320,   708,     0,     0,   519,   520,   521,   522,   523,
       0,    30,    31,    32,     0,     0,   524,   525,   526,   527,
     528,     0,   529,   530,     0,     0,     0,    33,     0,   292,
      35,    36,     0,   293,     0,     0,     0,   531,   709,   533,
     534,   710,   536,   537,   538,   539,   711,   541,   542,     0,
       0,     0,     0,     0,   296,     0,     0,   297,     0,   298,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      37,     0,     0,     0,    38,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   299,   902,     0,   300,   301,
     302,     0,     0,     7,   303,   304,   195,   275,     0,     0,
       0,   276,   277,   278,   279,   280,   281,   282,   283,   284,
     285,   286,   287,     0,     8,     9,    10,    11,    12,    13,
      14,    15,    16,    17,    18,    19,    20,    21,    22,    23,
     288,     0,     0,     0,     0,     0,     0,     0,     0,    25,
      26,    27,    28,    29,     0,   290,   291,     0,     0,   565,
       0,     0,   519,   520,   521,   522,   523,     0,     0,    30,
      31,    32,     0,   524,   525,   526,   527,   528,     0,   529,
     530,     0,     0,     0,     0,    33,     0,   292,    35,    36,
       0,   293,     0,     0,   531,   532,   533,   534,   535,   536,
     537,   538,   539,   540,   541,   542,     0,     0,     0,     0,
       0,     0,   296,     0,     0,   297,     0,   298,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    37,     0,
       0,     0,    38,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   299,  1068,     0,   300,   301,   302,     0,
       0,     7,   303,   304,   195,   275,     0,     0,     0,   276,
     277,   278,   279,   280,   281,   282,   283,   284,   285,   286,
     287,     0,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    23,   288,     0,
       0,     0,     0,     0,     0,     0,     0,    25,    26,    27,
      28,    29,     0,   290,   291,     0,     0,   568,     0,     0,
     519,   520,   521,   522,   523,     0,     0,    30,    31,    32,
       0,   524,   525,   526,   527,   528,     0,   529,   530,     0,
       0,     0,     0,    33,     0,   292,    35,    36,     0,   293,
       0,     0,   531,   532,   533,   534,   535,   536,   537,   538,
     539,   540,   541,   542,     0,     0,     0,     0,     0,     0,
     296,     0,     0,   297,     0,   298,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    37,     0,     0,     0,
      38,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   299,  1075,     0,   300,   301,   302,     0,     0,     7,
     303,   304,   195,   275,     0,     0,     0,   276,   277,   278,
     279,   280,   281,   282,   283,   284,   285,   286,   287,     0,
       8,     9,    10,    11,    12,    13,    14,    15,    16,    17,
      18,    19,    20,    21,    22,    23,   288,     0,     0,     0,
       0,     0,     0,     0,   720,    25,    26,    27,    28,    29,
       0,   290,   291,     0,     0,     0,     0,     0,   519,   520,
     521,   522,   523,     0,     0,    30,    31,    32,     0,   524,
     525,   526,   527,   528,     0,   529,   530,     0,     0,     0,
       0,    33,     0,   292,    35,    36,     0,   293,     0,     0,
     531,   532,   533,   534,   535,   536,   537,   538,   539,   540,
     541,   542,     0,     0,     0,     0,     0,     0,   296,     0,
       0,   297,     0,   298,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    37,     0,     0,     0,    38,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   299,
    1131,     0,   300,   301,   302,     0,     0,     7,   303,   304,
     195,   275,     0,     0,     0,   276,   277,   278,   279,   280,
     281,   282,   283,   284,   285,   286,   287,     0,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,   288,     0,     0,     0,     0,     0,
       0,     0,   722,    25,    26,    27,    28,    29,     0,   290,
     291,     0,     0,     0,     0,     0,   519,   520,   521,   522,
     523,     0,     0,    30,    31,    32,     0,   524,   525,   526,
     527,   528,     0,   529,   530,     0,     0,     0,     0,    33,
       0,   292,    35,    36,     0,   293,     0,     0,   531,   532,
     533,   534,   535,   536,   537,   538,   539,   540,   541,   542,
       0,     0,     0,     0,     0,     0,   296,     0,     0,   297,
       0,   298,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    37,     0,     0,     0,    38,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   299,  1180,     0,
     300,   301,   302,     0,     0,     7,   303,   304,   195,   275,
       0,     0,     0,   276,   277,   278,   279,   280,   281,   282,
     283,   284,   285,   286,   287,     0,     8,     9,    10,    11,
      12,    13,    14,    15,    16,    17,    18,    19,    20,    21,
      22,    23,   288,     0,     0,     0,     0,     0,     0,     0,
     727,    25,    26,    27,    28,    29,     0,   290,   291,     0,
       0,     0,     0,     0,   519,   520,   521,   522,   523,     0,
       0,    30,    31,    32,     0,   524,   525,   526,   527,   528,
       0,   529,   530,     0,     0,     0,     0,    33,     0,   292,
      35,    36,     0,   293,     0,     0,   531,   532,   533,   534,
     535,   536,   537,   538,   539,   540,   541,   542,     0,     0,
       0,     0,     0,     0,   296,     0,     0,   297,     0,   298,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      37,     0,     0,     0,    38,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   299,  1278,     0,   300,   301,
     302,     0,     0,     7,   303,   304,   195,   275,     0,     0,
       0,   276,   277,   278,   279,   280,   281,   282,   283,   284,
     285,   286,   287,     0,     8,     9,    10,    11,    12,    13,
      14,    15,    16,    17,    18,    19,    20,    21,    22,    23,
     288,     0,     0,     0,     0,     0,     0,     0,   729,    25,
      26,    27,    28,    29,     0,   290,   291,     0,     0,     0,
       0,     0,   519,   520,   521,   522,   523,     0,     0,    30,
      31,    32,     0,   524,   525,   526,   527,   528,     0,   529,
     530,     0,     0,     0,     0,    33,     0,   292,    35,    36,
       0,   293,     0,     0,   531,   532,   533,   534,   535,   536,
     537,   538,   539,   540,   541,   542,     0,     0,     0,     0,
       0,     0,   296,     0,     0,   297,     0,   298,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    37,     0,
       0,     0,    38,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   299,     0,     0,   300,   301,   302,     0,
       0,     7,   303,   304,   195,   275,     0,     0,     0,   276,
     277,   278,   279,   280,   281,   282,   283,   284,   285,   286,
     287,     0,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    23,   288,     0,
       0,     0,     0,     0,     0,     0,   731,    25,    26,    27,
      28,    29,     0,   290,   291,     0,     0,     0,     0,   519,
     520,   521,   522,   523,     0,     0,     0,    30,    31,    32,
     524,   525,   526,   527,   528,     0,   529,     0,     0,     0,
       0,     0,     0,    33,     0,   292,    35,    36,     0,   293,
       0,   531,   532,   533,   534,   535,   536,   537,   538,   539,
     540,   541,   542,     0,     0,     0,     0,     0,     0,     0,
     296,     0,     0,   297,     0,   298,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    37,     0,     0,     0,
      38,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   299,     0,     0,   300,   301,   302,     0,     0,     7,
     303,   304,   195,   275,     0,     0,     0,   276,   277,   278,
     279,   280,   281,   282,   283,   284,   285,   286,   287,     0,
       8,     9,    10,    11,    12,    13,    14,    15,    16,    17,
      18,    19,    20,    21,    22,    23,   288,     0,     0,     0,
       0,     0,     0,     0,   733,    25,    26,    27,    28,    29,
       0,   290,   291,     0,     0,     0,     0,   519,   520,   521,
     522,   523,     0,     0,     0,    30,    31,    32,   524,   525,
     526,   527,   528,     0,   529,     0,     0,     0,     0,     0,
       0,    33,     0,   292,    35,    36,     0,   293,     0,     0,
     532,   533,   534,   535,   536,   537,   538,   539,   540,   541,
     542,     0,     0,     0,     0,     0,     0,     0,   296,     0,
       0,   297,     0,   298,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    37,     0,     0,     0,    38,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   299,
       0,     0,   300,   301,   302,     0,     0,     7,   303,   304,
     195,   275,     0,     0,     0,   276,   277,   278,   279,   280,
     281,   282,   283,   284,   285,   286,   287,     0,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,   288,     0,     0,     0,     0,     0,
       0,     0,   738,    25,    26,    27,    28,    29,     0,   290,
     291,     0,     0,     0,     0,   519,   520,     0,   522,   523,
       0,     0,     0,    30,    31,    32,   524,   525,   526,   527,
     528,     0,   529,     0,     0,     0,     0,     0,     0,    33,
       0,   292,    35,    36,     0,   293,     0,     0,     0,   533,
     534,   535,   536,   537,   538,   539,   540,   541,   542,     0,
       0,     0,     0,     0,     0,     0,   296,     0,     0,   297,
       0,   298,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    37,     0,     0,     0,    38,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   299,     0,     0,
     300,   301,   302,     0,     0,     7,   303,   304,   195,   275,
       0,     0,     0,   276,   277,   278,   279,   280,   281,   282,
     283,   284,   285,   286,   287,     0,     8,     9,    10,    11,
      12,    13,    14,    15,    16,    17,    18,    19,    20,    21,
      22,    23,   288,     0,     0,     0,     0,     0,     0,     0,
     740,    25,    26,    27,    28,    29,     0,   290,   291,     0,
       0,     0,     0,   519,   520,     0,   522,   523,     0,     0,
       0,    30,    31,    32,   524,   525,   526,   527,   528,     0,
     529,     0,     0,     0,     0,     0,     0,    33,     0,   292,
      35,    36,     0,   293,     0,     0,     0,     0,   534,   535,
     536,   537,   538,   539,   540,   541,   542,     0,     0,     0,
       0,     0,     0,     0,   296,     0,     0,   297,     0,   298,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      37,     0,     0,     0,    38,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   299,     0,     0,   300,   301,
     302,     0,     0,     7,   303,   304,   195,   275,     0,     0,
       0,   276,   277,   278,   279,   280,   281,   282,   283,   284,
     285,   286,   287,     0,     8,     9,    10,    11,    12,    13,
      14,    15,    16,    17,    18,    19,    20,    21,    22,    23,
     288,     0,     0,     0,     0,     0,     0,     0,   742,    25,
      26,    27,    28,    29,     0,   290,   291,     0,     0,     0,
       0,   519,   520,     0,   522,   523,     0,     0,     0,    30,
      31,    32,   524,   525,   526,   527,   528,     0,   529,     0,
       0,     0,     0,     0,     0,    33,     0,   292,    35,    36,
       0,   293,     0,     0,     0,     0,     0,   535,   536,   537,
     538,   539,   540,   541,   542,     0,     0,     0,     0,     0,
       0,     0,   296,     0,     0,   297,     0,   298,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    37,     0,
       0,     0,    38,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   299,     0,     0,   300,   301,   302,     0,
       0,     7,   303,   304,   195,   275,     0,     0,     0,   276,
     277,   278,   279,   280,   281,   282,   283,   284,   285,   286,
     287,     0,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    23,   288,     0,
       0,     0,     0,     0,     0,     0,   744,    25,    26,    27,
      28,    29,     0,   290,   291,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    30,    31,    32,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    33,     0,   292,    35,    36,     0,   293,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     296,     0,     0,   297,     0,   298,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    37,     0,     0,     0,
      38,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   299,     0,     0,   300,   301,   302,     0,     0,     7,
     303,   304,   195,   275,     0,     0,     0,   276,   277,   278,
     279,   280,   281,   282,   283,   284,   285,   286,   287,     0,
       8,     9,    10,    11,    12,    13,    14,    15,    16,    17,
      18,    19,    20,    21,    22,    23,   288,     0,     0,     0,
       0,     0,     0,     0,   746,    25,    26,    27,    28,    29,
       0,   290,   291,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    30,    31,    32,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    33,     0,   292,    35,    36,     0,   293,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   296,     0,
       0,   297,     0,   298,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    37,     0,     0,     0,    38,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   299,
       0,     0,   300,   301,   302,     0,     0,     7,   303,   304,
     195,   275,     0,     0,     0,   276,   277,   278,   279,   280,
     281,   282,   283,   284,   285,   286,   287,     0,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,   288,     0,     0,     0,     0,     0,
       0,     0,   748,    25,    26,    27,    28,    29,     0,   290,
     291,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    30,    31,    32,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    33,
       0,   292,    35,    36,     0,   293,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   296,     0,     0,   297,
       0,   298,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    37,     0,     0,     0,    38,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   299,     0,     0,
     300,   301,   302,     0,     0,     7,   303,   304,   195,   275,
       0,     0,     0,   276,   277,   278,   279,   280,   281,   282,
     283,   284,   285,   286,   287,     0,     8,     9,    10,    11,
      12,    13,    14,    15,    16,    17,    18,    19,    20,    21,
      22,    23,   288,     0,     0,     0,     0,     0,     0,     0,
     750,    25,    26,    27,    28,    29,     0,   290,   291,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    30,    31,    32,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    33,     0,   292,
      35,    36,     0,   293,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   296,     0,     0,   297,     0,   298,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      37,     0,     0,     0,    38,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   299,     0,     0,   300,   301,
     302,     0,     0,     7,   303,   304,   195,   275,     0,     0,
       0,   276,   277,   278,   279,   280,   281,   282,   283,   284,
     285,   286,   287,     0,     8,     9,    10,    11,    12,    13,
      14,    15,    16,    17,    18,    19,    20,    21,    22,    23,
     288,     0,     0,     0,     0,     0,     0,     0,   752,    25,
      26,    27,    28,    29,     0,   290,   291,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    30,
      31,    32,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    33,     0,   292,    35,    36,
       0,   293,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   296,     0,     0,   297,     0,   298,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    37,     0,
       0,     0,    38,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   299,     0,     0,   300,   301,   302,     0,
       0,     7,   303,   304,   195,   275,     0,     0,     0,   276,
     277,   278,   279,   280,   281,   282,   283,   284,   285,   286,
     287,     0,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    23,   288,     0,
       0,     0,     0,     0,     0,     0,   754,    25,    26,    27,
      28,    29,     0,   290,   291,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    30,    31,    32,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    33,     0,   292,    35,    36,     0,   293,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     296,     0,     0,   297,     0,   298,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    37,     0,     0,     0,
      38,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   299,     0,     0,   300,   301,   302,     0,     0,     7,
     303,   304,   195,   275,     0,     0,     0,   276,   277,   278,
     279,   280,   281,   282,   283,   284,   285,   286,   287,     0,
       8,     9,    10,    11,    12,    13,    14,    15,    16,    17,
      18,    19,    20,    21,    22,    23,   288,     0,     0,     0,
       0,     0,     0,     0,   756,    25,    26,    27,    28,    29,
       0,   290,   291,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    30,    31,    32,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    33,     0,   292,    35,    36,     0,   293,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   296,     0,
       0,   297,     0,   298,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    37,     0,     0,     0,    38,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   299,
       0,     0,   300,   301,   302,     0,     0,     7,   303,   304,
     195,   275,     0,     0,     0,   276,   277,   278,   279,   280,
     281,   282,   283,   284,   285,   286,   287,     0,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,   288,     0,     0,     0,     0,     0,
       0,     0,   758,    25,    26,    27,    28,    29,     0,   290,
     291,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    30,    31,    32,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    33,
       0,   292,    35,    36,     0,   293,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   296,     0,     0,   297,
       0,   298,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    37,     0,     0,     0,    38,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   299,     0,     0,
     300,   301,   302,     0,     0,     7,   303,   304,   195,   275,
       0,     0,     0,   276,   277,   278,   279,   280,   281,   282,
     283,   284,   285,   286,   287,     0,     8,     9,    10,    11,
      12,    13,    14,    15,    16,    17,    18,    19,    20,    21,
      22,    23,   288,     0,     0,     0,     0,     0,     0,     0,
     760,    25,    26,    27,    28,    29,     0,   290,   291,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    30,    31,    32,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    33,     0,   292,
      35,    36,     0,   293,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   296,     0,     0,   297,     0,   298,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      37,     0,     0,     0,    38,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,   299,     0,     0,   300,   301,
     302,     0,     0,     7,   303,   304,   195,   275,     0,     0,
       0,   276,   277,   278,   279,   280,   281,   282,   283,   284,
     285,   286,   287,     0,     8,     9,    10,    11,    12,    13,
      14,    15,    16,    17,    18,    19,    20,    21,    22,    23,
     288,     0,     0,     0,     0,     0,     0,     0,     0,    25,
      26,    27,    28,    29,     0,   290,   291,     0,     0,   774,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    30,
      31,    32,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    33,     0,   292,    35,    36,
       0,   293,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   296,     0,     0,   297,     0,   298,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    37,     0,
       0,     0,    38,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,   299,     0,     0,   300,   301,   302,     0,
       0,     7,   303,   304,   195,   275,     0,     0,     0,   276,
     277,   278,   279,   280,   281,   282,   283,   284,   285,   286,
     287,     0,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    23,   288,     0,
       0,     0,     0,     0,     0,     0,   914,    25,    26,    27,
      28,    29,     0,   290,   291,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    30,    31,    32,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    33,     0,   292,    35,    36,     0,   293,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
     296,     0,     0,   297,     0,   298,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    37,     0,     0,     0,
      38,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   299,     0,     0,   300,   301,   302,     0,     0,     7,
     303,   304,   195,   275,     0,     0,     0,   276,   277,   278,
     279,   280,   281,   282,   283,   284,   285,   286,   287,     0,
       8,     9,    10,    11,    12,    13,    14,    15,    16,    17,
      18,    19,    20,    21,    22,    23,   288,     0,     0,     0,
       0,     0,     0,     0,   922,    25,    26,    27,    28,    29,
       0,   290,   291,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    30,    31,    32,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    33,     0,   292,    35,    36,     0,   293,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   296,     0,
       0,   297,     0,   298,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    37,     0,     0,     0,    38,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,   299,
       0,     0,   300,   301,   302,     0,     0,     7,   303,   304,
     195,   275,     0,     0,     0,   276,   277,   278,   279,   280,
     281,   282,   283,   284,   285,   286,   287,     0,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,   288,     0,     0,     0,     0,     0,
       0,     0,     0,    25,    26,    27,    28,    29,     0,   290,
     291,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    30,    31,    32,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    33,
       0,   292,    35,    36,     0,   293,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   296,     0,     0,   297,
       0,   298,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    37,     0,     0,     0,    38,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,   299,     0,     0,
     300,   301,   302,     0,     0,     7,   303,   304,   195,   275,
       0,     0,     0,   276,   277,   278,   279,   280,   281,   282,
     283,   284,   285,   286,   287,     0,     8,     9,    10,    11,
      12,    13,    14,    15,    16,    17,    18,    19,    20,    21,
      22,    23,   288,     0,     0,     0,     0,     0,     0,     0,
     756,    25,    26,    27,    28,    29,     0,   290,   291,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    30,    31,    32,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    33,     0,   292,
      35,    36,     0,   293,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   296,     0,     0,   297,     0,   298,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      37,     0,     0,     0,    38,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   300,   301,
       0,     0,     0,     7,   303,   304,   195,   275,     0,     0,
       0,   276,   277,   278,   279,   280,   281,   282,   283,   284,
     285,   286,   287,     0,     8,     9,    10,    11,    12,    13,
      14,    15,    16,    17,    18,    19,    20,    21,    22,    23,
     288,     0,     0,     0,     0,     0,     0,     0,     0,    25,
      26,    27,    28,    29,     0,   290,   291,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    30,
      31,    32,     0,     0,     7,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    33,     0,   292,    35,    36,
       0,   293,     0,     0,     0,     8,     9,    10,    11,    12,
      13,    14,    15,    16,    17,    18,    19,    20,    21,    22,
      23,   267,   296,     0,     0,   297,     0,   298,     0,    24,
      25,    26,    27,    28,    29,     0,     0,     0,    37,   150,
       0,     0,    38,     0,     0,     0,     0,     0,     0,     0,
      30,    31,    32,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   303,   304,     0,     0,    33,    34,     0,    35,
      36,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    37,
       7,     0,     0,    38,     0,     0,     0,     0,    39,     0,
     551,   268,     0,     0,   269,     0,     0,     0,     0,   155,
       0,     8,     9,    10,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,    23,   267,     0,     0,
       0,     0,     0,     0,     0,    24,    25,    26,    27,    28,
      29,     0,     0,     0,     0,   150,     0,     0,   519,   520,
     521,   522,   523,     0,     0,     0,    30,    31,    32,   524,
     525,   526,   527,   528,     0,   529,   530,     0,     0,     0,
       0,     0,    33,    34,     0,    35,    36,     0,     0,     0,
     531,   532,   533,   534,   535,   536,   537,   538,   539,   540,
     541,   542,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    37,     7,     0,     0,    38,
       0,     0,     0,     0,    39,     0,   777,   482,     0,     0,
     483,     0,     0,     0,     0,   155,     0,     8,     9,    10,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    23,     0,     0,     0,     0,     0,     0,     0,
       0,    24,    25,    26,    27,    28,    29,     0,     0,     0,
       0,     0,     0,     0,   519,   520,   521,   522,   523,     0,
       0,     0,    30,    31,    32,   524,   525,   526,   527,   528,
       0,   529,   530,     0,     0,     0,     0,     0,    33,    34,
       0,    35,    36,     0,     0,     0,   531,   532,   533,   534,
     535,   536,   537,   538,   539,   540,   541,   542,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    -2,
      62,    37,  -300,    63,     0,    38,     0,    64,    65,    66,
      39,     0,     0,   450,     0,     0,   451,     0,     0,     0,
       0,   155,    67,  -300,  -300,  -300,  -300,  -300,  -300,  -300,
    -300,  -300,  -300,  -300,  -300,  -300,  -300,  -300,  -300,     0,
       0,     0,    68,    69,     0,     0,     0,     0,  -300,  -300,
    -300,  -300,  -300,     0,     0,     0,    70,     0,     0,     0,
       0,    71,    72,    73,    74,    75,    76,    77,  -300,  -300,
    -300,     0,     0,     0,     0,    78,    79,    80,     0,    81,
      82,    83,    84,    85,  -300,  -300,     0,  -300,  -300,     0,
       0,    86,    87,    88,    89,    90,    91,    92,    93,    94,
      95,    96,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    97,    62,  -300,  -300,    63,
      98,  -300,     0,    64,    65,    66,    99,   100,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    67,  -300,
    -300,  -300,  -300,  -300,  -300,  -300,  -300,  -300,  -300,  -300,
    -300,  -300,  -300,  -300,  -300,     0,     0,     0,    68,    69,
       0,   829,     0,     0,  -300,  -300,  -300,  -300,  -300,     0,
       0,     0,    70,     0,     0,     0,     0,    71,    72,    73,
      74,    75,    76,    77,  -300,  -300,  -300,     0,     0,     0,
       0,    78,    79,    80,     0,    81,    82,    83,    84,    85,
    -300,  -300,     0,  -300,  -300,     0,     0,    86,    87,    88,
      89,    90,    91,    92,    93,    94,    95,    96,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    97,    62,  -300,  -300,    63,    98,  -300,     0,    64,
      65,    66,    99,   100,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    67,  -300,  -300,  -300,  -300,  -300,
    -300,  -300,  -300,  -300,  -300,  -300,  -300,  -300,  -300,  -300,
    -300,     0,     0,     0,    68,    69,     0,   949,     0,     0,
    -300,  -300,  -300,  -300,  -300,     0,     0,     0,    70,     0,
       0,     0,     0,    71,    72,    73,    74,    75,    76,    77,
    -300,  -300,  -300,     0,     0,     0,     0,    78,    79,    80,
       0,    81,    82,    83,    84,    85,  -300,  -300,     0,  -300,
    -300,     0,     0,    86,    87,    88,    89,    90,    91,    92,
      93,    94,    95,    96,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    97,    62,  -300,
    -300,    63,    98,  -300,     0,    64,    65,    66,    99,   100,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      67,  -300,  -300,  -300,  -300,  -300,  -300,  -300,  -300,  -300,
    -300,  -300,  -300,  -300,  -300,  -300,  -300,     0,     0,     0,
      68,    69,     0,   960,     0,     0,  -300,  -300,  -300,  -300,
    -300,     0,     0,     0,    70,     0,     0,     0,     0,    71,
      72,    73,    74,    75,    76,    77,  -300,  -300,  -300,     0,
       0,     0,     0,    78,    79,    80,     0,    81,    82,    83,
      84,    85,  -300,  -300,     0,  -300,  -300,     0,     0,    86,
      87,    88,    89,    90,    91,    92,    93,    94,    95,    96,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    97,    62,  -300,  -300,    63,    98,  -300,
       0,    64,    65,    66,    99,   100,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,    67,  -300,  -300,  -300,
    -300,  -300,  -300,  -300,  -300,  -300,  -300,  -300,  -300,  -300,
    -300,  -300,  -300,     0,     0,     0,    68,    69,     0,     0,
       0,     0,  -300,  -300,  -300,  -300,  -300,     0,     0,     0,
      70,     0,     0,     0,  1127,    71,    72,    73,    74,    75,
      76,    77,  -300,  -300,  -300,     0,     0,     0,     0,    78,
      79,    80,     0,    81,    82,    83,    84,    85,  -300,  -300,
       0,  -300,  -300,     0,     0,    86,    87,    88,    89,    90,
      91,    92,    93,    94,    95,    96,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     6,
       0,     7,     0,     0,     0,     0,     0,     0,     0,    97,
       0,  -300,     0,     0,    98,  -300,     0,     0,     0,     0,
      99,   100,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    23,     0,     0,
       0,     0,     0,     0,     0,     0,    24,    25,    26,    27,
      28,    29,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    30,    31,    32,
      57,     0,     7,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    33,    34,     0,    35,    36,     0,     0,
       0,     0,     0,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,     0,
       0,     0,     0,     0,     0,     0,     0,    24,    25,    26,
      27,    28,    29,     0,     0,     0,    37,     0,     0,     0,
      38,     0,     0,     0,     0,    39,     0,     0,    30,    31,
      32,     7,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    33,    34,     0,    35,    36,     0,
       0,     0,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    23,     0,     0,
       0,     0,     0,     0,     0,     0,    24,    25,    26,    27,
      28,    29,     0,     0,     0,     0,     0,    37,     0,     0,
       0,    38,     0,     0,     0,     0,    39,    30,    31,    32,
       0,     7,     0,     0,     0,     0,     0,     0,     0,     0,
       0,   405,     0,    33,    34,     0,    35,    36,     0,     0,
       0,     0,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    23,     0,     0,
       0,     0,     0,     0,     0,     0,    24,    25,    26,    27,
      28,    29,     0,     0,     0,     0,    37,     0,     0,     0,
      38,     0,     0,     0,     0,    39,   600,    30,    31,    32,
       7,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    33,    34,     0,    35,    36,     0,     0,
       0,     8,     9,    10,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,    23,     0,     0,     0,
       0,     0,     0,     0,     0,    24,    25,    26,    27,    28,
      29,     0,     0,     0,     0,     0,    37,     0,     0,     0,
      38,     0,     0,     0,     0,    39,    30,    31,    32,     7,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    33,    34,     0,    35,    36,     0,     0,     0,
       8,     9,    10,    11,    12,    13,    14,    15,    16,    17,
      18,    19,    20,    21,    22,    23,     0,     0,     0,     0,
       0,     0,     0,     0,    24,    25,    26,    27,    28,    29,
       0,     0,     0,     0,     0,    37,     0,     0,   438,    38,
       0,     0,     0,     0,    39,    30,    31,    32,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    33,    34,    63,    35,    36,     0,    64,    65,    66,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    67,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,  1020,    69,    37,  -238,     0,     0,    38,     0,
       0,     0,     0,    39,     0,     0,     0,     0,     0,     0,
       0,    71,    72,    73,  1021,    75,    76,    77,     0,     0,
       0,  1022,  1023,  1024,     0,    78,    79,    80,     0,    81,
      82,    83,    84,    85,     0,     0,     0,     0,     0,     0,
       0,    86,     0,     0,     0,    90,    91,    92,    93,    94,
      95,    96,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,   200,     0,     7,     0,     0,     0,
       0,     0,     0,     0,     0,    97,     0,     0,     0,     0,
      98,     0,     0,     0,     0,     0,  1167,     8,     9,    10,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    23,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    25,    26,    27,    28,    29,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    30,    31,    32,     7,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    33,     0,
       0,    35,    36,     0,     0,     0,     8,     9,    10,    11,
      12,    13,    14,    15,    16,    17,    18,    19,    20,    21,
      22,    23,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    25,    26,    27,    28,    29,     0,     0,     0,     0,
       0,    37,     0,     0,     0,    38,     0,     0,     0,     0,
       0,    30,    31,    32,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    33,   257,     0,
      35,    36,     7,     0,     0,   195,   275,     0,     0,     0,
     276,   277,   278,   279,   280,   281,   282,   283,   284,   285,
     286,   287,     0,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,   498,
      37,     0,     0,     0,    38,  1172,     0,   499,    25,    26,
      27,    28,    29,     0,   290,   291,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,    30,    31,
      32,     0,     7,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    33,     0,   292,    35,    36,     0,
       0,     0,     0,     8,     9,    10,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    23,     0,
       0,   296,     0,     0,   297,     0,   298,    24,    25,    26,
      27,    28,    29,     0,     0,     0,     0,    37,     0,     0,
       0,    38,     0,     0,     0,     0,     0,     0,    30,    31,
      32,     7,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    33,    34,     0,    35,    36,     0,
       0,     0,     8,     9,    10,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    23,     0,     0,
       0,     0,     0,     0,     0,     0,     0,    25,    26,    27,
      28,    29,     0,     0,     0,     0,     0,    37,     0,     0,
       0,    38,     0,     0,     0,     0,     0,    30,    31,    32,
       7,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    33,   173,     0,    35,    36,     0,     0,
       0,     8,     9,    10,    11,    12,    13,    14,    15,    16,
      17,    18,    19,    20,    21,    22,    23,   228,     0,     0,
       0,     0,     0,     0,     0,     0,    25,    26,    27,    28,
      29,     0,     0,     0,     0,     0,    37,     0,     0,     0,
      38,     0,     0,     0,     0,     0,    30,    31,    32,     7,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,    33,     0,     0,    35,    36,     0,     0,     0,
       8,     9,    10,    11,    12,    13,    14,    15,    16,    17,
      18,    19,    20,    21,    22,    23,     0,     0,     0,     0,
       0,     0,     0,     0,     0,    25,    26,    27,    28,    29,
       0,     0,     0,     0,     0,    37,     0,     0,     0,    38,
       0,     0,     0,     0,     0,    30,    31,    32,     7,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,    33,   257,     0,    35,    36,     0,     0,     0,     8,
       9,    10,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    23,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    25,    26,    27,    28,    29,     0,
       0,     0,     0,     0,    37,     0,     0,     0,    38,     0,
       0,     0,     0,     0,    30,    31,    32,     7,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      33,   472,     0,    35,    36,     0,     0,     0,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    25,    26,    27,    28,    29,     0,     0,
       0,     0,     0,    37,     0,     0,     0,    38,     0,     0,
       0,     0,     0,    30,    31,    32,     7,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,    33,
       0,     0,    35,    36,     0,     0,     0,     8,     9,    10,
      11,    12,    13,    14,    15,   238,    17,   239,    19,    20,
      21,    22,    23,     0,     0,     0,     0,     0,     0,     0,
       0,     0,   240,     0,     0,    28,    29,     0,     0,     0,
       0,     0,    37,     0,     0,     0,    38,     0,     0,     0,
       0,     0,    30,    31,    32,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     7,    33,     0,
       0,    35,    36,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   241,     0,     8,     9,
      10,    11,    12,    13,    14,    15,   238,    17,   239,    19,
      20,    21,    22,    23,     0,     0,     0,     0,     0,     0,
       0,    37,     0,   240,     0,    38,    28,    29,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    30,    31,    32,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     7,    33,
       0,     0,    35,    36,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,  1203,     0,     8,
       9,    10,    11,    12,    13,    14,    15,   238,    17,   239,
      19,    20,    21,    22,    23,     0,     0,     0,     0,     0,
       0,     0,    37,     0,   240,     0,    38,    28,    29,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,    30,    31,    32,     7,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,     0,     0,
      33,     0,     0,    35,    36,     0,     0,     0,     8,     9,
      10,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    23,     0,    63,     0,     0,     0,    64,
      65,    66,     0,     0,     0,     0,    28,    29,     0,     0,
       0,     0,     0,    37,    67,     0,     0,    38,     0,     0,
       0,     0,     0,    30,    31,    32,     0,     0,     0,     0,
       0,     0,     0,     0,  1020,    69,     0,  -241,     0,    33,
       0,     0,    35,    36,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    71,    72,    73,     0,    75,    76,    77,
       0,     0,     0,  1022,  1023,  1024,     0,    78,    79,    80,
       0,    81,    82,    83,    84,    85,     0,     0,     0,     0,
       0,     0,    37,    86,     0,     0,    38,    90,    91,    92,
      93,    94,    95,    96,    63,     0,     0,     0,    64,    65,
      66,     0,     0,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,    67,     0,     0,     0,    97,     0,     0,
       0,     0,    98,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,  1020,    69,     0,  -239,     0,     0,     0,
       0,     0,     0,     0,     0,   779,     0,     0,     0,     0,
       0,     0,    71,    72,    73,     0,    75,    76,    77,     0,
       0,     0,  1022,  1023,  1024,     0,    78,    79,    80,     0,
      81,    82,    83,    84,    85,     0,     0,     0,     0,     0,
       0,     0,    86,     0,     0,     0,    90,    91,    92,    93,
      94,    95,    96,   519,   520,   521,   522,   523,   937,     0,
       0,     0,     0,     0,   524,   525,   526,   527,   528,     0,
     529,   530,     0,     0,     0,     0,    97,     0,     0,     0,
       0,    98,     0,     0,     0,   531,   532,   533,   534,   535,
     536,   537,   538,   539,   540,   541,   542,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   519,   520,   521,   522,
     523,     0,     0,     0,     0,     0,     0,   524,   525,   526,
     527,   528,   927,   529,   530,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,     0,     0,   531,   532,
     533,   534,   535,   536,   537,   538,   539,   540,   541,   542,
       0,     0,     0,     0,   519,   520,   521,   522,   523,     0,
       0,     0,     0,     0,     0,   524,   525,   526,   527,   528,
       0,   529,   530,     0,     0,     0,     0,     0,     0,     0,
       0,     0,     0,     0,     0,     0,   531,   532,   533,   534,
     535,   536,   537,   538,   539,   540,   541,   542
};

static const yytype_int16 yycheck[] =
{
       1,     2,    98,   241,   230,    34,    92,   626,   168,    98,
     417,   149,    86,    98,     5,     5,    45,     1,     2,    60,
     643,   396,   668,     5,   580,   225,    98,    43,     5,     5,
     607,   489,     5,   665,   662,   468,   607,   852,    39,   616,
      71,   474,    34,    38,   952,    46,   616,   996,   822,   249,
     139,   823,   167,    31,    32,     3,   424,     3,     5,    60,
    1025,    92,    93,   878,   358,     5,     3,   139,    54,    62,
       5,     5,     5,    34,     5,  1142,   159,     5,     5,    47,
     374,     5,   165,     5,    45,  1135,     3,     5,     3,    75,
      41,     5,  1208,   167,    40,   148,   322,    54,     6,    52,
     196,   657,    48,     5,     5,     3,     6,   196,   139,    54,
       5,   196,   186,   187,    74,    54,  1343,    70,     3,     0,
     151,   130,     5,    34,   196,    88,    89,    43,   114,    41,
     116,    41,    48,     0,    45,    86,    86,    42,   139,  1366,
      88,    89,    88,    89,   173,   138,   155,   148,    40,    48,
     110,    88,    89,     3,   155,   123,   185,   152,   103,   116,
      60,    40,    43,     3,   103,    40,     3,   168,   194,   210,
     211,    88,    89,   199,   175,   153,   154,  1293,   129,   129,
      42,   173,   128,   209,   168,   201,   132,   228,   103,   137,
      88,    89,  1308,   185,   131,    45,   237,  1247,  1265,   606,
    1149,   230,  1167,    88,    89,     6,   152,    40,   234,   210,
     211,   128,   173,    40,   267,   132,  1332,   129,     0,   129,
     852,   113,   629,   131,   185,    58,   252,   228,  1344,  1279,
     128,   148,   137,   138,   132,    75,   237,   148,    88,    89,
     241,   202,   140,   889,   260,   143,   878,   132,    88,    89,
     148,    88,    89,    54,   687,   370,   257,   241,   396,   290,
     103,  1311,   173,   631,    43,     4,   267,     6,   143,   230,
    1178,   324,    45,   148,   185,   137,   138,     3,   128,  1329,
     128,    40,   132,    43,     4,     3,    45,     1,   128,    47,
     268,   269,   132,   322,   131,   132,   370,   338,    86,   340,
     675,     3,   596,   298,    43,    86,    45,   268,   269,   143,
       4,   394,   273,   140,   148,     0,   143,  1325,  1092,   230,
     778,   148,  1094,   324,   103,    45,    40,    42,    86,   155,
       3,  1239,     3,    48,   363,   376,    54,   338,   249,   340,
     369,   129,   416,     3,   430,   346,     6,    43,  1297,    45,
     123,    45,    40,   354,   113,  1363,   267,   989,   990,    47,
     443,   356,    88,    89,   992,   123,   344,   345,     3,    71,
      88,    89,   928,   950,    40,   376,   953,   369,   373,   950,
     950,   412,   133,   953,   415,     6,    88,    89,   127,   104,
      40,    93,   825,   424,     3,     4,    86,     6,   116,   430,
     626,     3,   363,    40,  1353,   643,   132,   645,   369,    41,
     128,   322,    43,   324,   132,    88,    89,    88,    89,   460,
     180,    40,     1,     2,    45,   858,   128,   123,    88,    89,
     132,    40,   473,   593,    43,   123,    45,    40,   638,   129,
    1255,   201,   495,   354,    75,   105,   106,     3,     6,   856,
      40,    40,   363,    88,    89,    86,   889,   128,   369,   460,
      39,   132,     3,   504,   465,    41,    42,   468,    58,    88,
      89,   472,   473,   474,    49,    50,    51,    40,     3,    88,
      89,    60,   393,    85,    40,    43,    88,    89,   489,   450,
     451,   452,   493,   951,   495,    58,   131,   132,  1221,    40,
     260,    43,  1130,   504,   482,   483,    48,  1063,   140,   967,
       6,   143,    54,   491,   492,   556,   148,    58,   127,   128,
     561,    43,   980,   132,   957,    40,   128,    49,    50,    51,
     132,   140,    88,    89,   143,    91,    43,   675,    45,   148,
      42,     3,   130,   152,  1267,   456,  1269,    88,    89,    45,
     140,  1179,    54,   143,   465,   556,   467,    40,   148,   600,
     561,   602,   473,    88,    89,     6,     7,   155,   143,   148,
     611,     1,   128,   148,   140,   335,   132,   143,    40,   580,
    1203,    40,     3,   609,   495,   496,    48,   128,    40,   168,
     616,   132,   593,   634,   589,   130,   649,   626,   681,   600,
     631,   602,   104,   128,     6,     7,   647,   132,   368,   593,
     611,   152,    42,    43,   116,    45,   123,   618,   140,    40,
     155,   143,     4,  1255,     6,  1000,    88,    89,  1086,   105,
     106,   210,   211,   634,   618,     3,   627,   627,   639,    40,
     630,     4,   643,     6,   645,   627,   647,    48,   649,   228,
     627,   627,   705,    40,   627,   639,   657,    58,   237,   643,
     676,   645,   241,    45,    40,   626,   128,    88,    89,   580,
     132,     3,    40,  1319,   143,   140,  1295,   588,   143,   148,
     627,    54,    49,    50,    51,   111,   687,   627,   267,     6,
     152,   692,   627,   627,   627,    40,   627,     3,   124,   627,
     627,    40,    75,   627,    43,   627,   466,   128,    40,   627,
     711,   132,    40,   627,  1102,   626,    48,  1105,    40,   772,
      88,    89,   148,   149,   150,   627,   627,   148,    40,    40,
      58,   152,   627,    45,    40,    43,    58,    45,   649,  1338,
     129,   114,    48,   116,   627,   324,   657,    58,   659,  1348,
    1349,  1350,   890,    49,    50,    51,    88,    89,  1191,   338,
     128,   340,   103,  1362,   132,   806,   767,    75,    49,    50,
      51,   772,    40,   140,    40,   776,   143,   778,   155,    86,
     148,    40,    88,    89,   152,   134,   135,   136,   129,   130,
      58,    87,    58,   834,   705,   103,   128,   376,    48,    58,
     132,   832,    83,  1236,   857,   806,    43,   860,    45,    52,
      53,    41,   972,    40,   155,    43,   807,   807,    45,   579,
     152,    45,   128,   864,   825,   807,   132,    70,   588,   140,
     807,   807,   143,   834,   807,    40,   133,   148,    75,     6,
     831,   831,    45,    48,   140,    43,   152,   143,    42,   831,
     881,  1284,    89,    58,   831,   831,   767,   858,   831,   860,
     807,   772,  1000,   864,   129,    86,  1299,   807,    49,    50,
      51,  1304,   807,   807,   807,    41,   807,   788,   964,   807,
     807,   460,   935,   807,   831,   807,  1319,   976,   889,   807,
      43,   831,    45,   807,   473,    41,   831,   831,   831,   659,
     831,    54,   918,   831,   831,   807,   807,   831,    40,   831,
     670,   912,   807,   831,     4,    40,     6,   831,   678,    52,
      53,  1017,    40,  1298,   807,   504,    40,   928,   954,   831,
     831,   984,    58,   964,   975,   104,   831,    70,    71,   129,
     700,    40,    41,     0,   985,   705,   857,    42,   831,   860,
     951,    40,    41,    43,    42,    45,   957,    41,   999,    58,
      49,    50,    51,    54,    54,  1203,   967,    41,  1057,    58,
    1001,   972,  1057,     4,   975,     6,    43,   556,    45,   980,
      42,    41,   561,  1358,   985,  1057,    54,    43,   972,   979,
     981,   981,    42,    49,    50,    51,    42,   979,   999,   981,
      41,   912,   979,    41,   981,   981,  1089,    43,   981,    72,
      73,    74,  1150,    43,   593,    40,    41,   928,  1114,   930,
      41,   600,   998,   602,   935,  1114,  1057,  1110,   788,  1114,
    1061,    41,   611,    58,   981,  1124,    43,    41,    45,   618,
      41,   981,  1114,    43,   979,    45,   981,   981,   981,   288,
     981,   290,  1135,   981,   981,   634,  1057,   981,    41,   981,
     639,   103,  1063,   981,   643,   104,   645,   981,   647,  1295,
      42,    40,    43,   984,    40,    41,   129,    41,   129,   981,
     981,    54,   993,    75,   140,  1086,   981,   143,    49,    50,
      51,    45,    58,  1124,   129,    79,    40,   857,   981,  1173,
      41,     3,    40,    87,    88,    89,   103,     3,    49,    50,
      51,    49,    50,    51,    45,     1,     2,  1200,    79,    41,
      58,   124,     3,  1124,     3,     3,    87,    88,    89,     3,
      91,   129,     3,    41,    41,    48,    40,    43,    40,    40,
      43,  1172,  1238,   903,    40,    45,    48,    41,    34,    46,
      45,    43,  1063,    39,    40,  1066,    58,    43,   918,    45,
    1298,    43,    91,    43,  1247,    41,  1142,    53,  1079,    40,
     930,  1212,    40,    89,    60,   935,    88,    48,    41,   140,
    1158,    91,   143,    40,    77,    71,    88,    89,    75,    87,
    1191,    41,    88,    89,    41,   129,  1279,    41,    40,   129,
      86,    87,  1203,  1244,    41,   143,    92,    93,    41,    48,
     148,  1212,    98,    54,    41,    43,    54,    88,    89,  1203,
    1358,    42,    41,  1254,   984,    41,   128,   806,  1311,   155,
     132,   117,   128,   103,    46,  1236,   132,    40,   104,    92,
      41,  1217,    40,  1244,  1285,  1221,  1329,    43,  1289,   139,
     152,   140,   103,   139,    43,   834,   152,   128,    42,    45,
     129,   132,   148,    41,    41,   151,  1295,   153,   154,    41,
     156,    41,  1313,  1314,  1315,    41,    41,   163,   164,    41,
      41,   152,   168,  1284,  1285,   864,    41,   173,  1289,  1265,
      41,  1267,    41,  1269,     3,    43,  1337,    41,  1299,   185,
      43,    41,  1280,  1304,    62,    43,  1066,    54,    75,    45,
     196,  1342,  1313,  1314,  1315,   201,   202,    46,  1319,  1079,
     138,    75,    75,    75,   210,   211,    41,   213,   214,    41,
    1241,    40,  1333,  1244,  1295,    46,  1337,  1338,    43,    48,
       3,    43,   228,    41,   230,   104,    43,  1348,  1349,  1350,
      41,   237,    46,    41,   240,   241,   242,   243,    43,    75,
     246,  1362,     3,   249,   250,   251,    43,    75,   254,   255,
      43,    75,   258,   259,   260,   261,   262,    40,    43,    88,
      89,   267,   268,   269,  1295,     3,    75,   273,    43,    42,
      54,    40,    43,   972,    54,    54,   975,    43,    42,    40,
      49,    50,    51,    48,    40,   104,   985,    48,    46,    58,
      43,   297,    54,    41,    46,    40,    40,    58,    41,   128,
     999,    43,    40,   132,    43,    88,    89,    48,    41,    40,
      48,    49,    50,    51,    41,    43,   322,    41,   324,   325,
     326,    41,    41,   152,    41,   331,   979,    88,    89,    45,
      43,  1061,   338,   979,   340,   117,  1124,   343,   344,   345,
    1320,   196,   645,  1047,   140,   128,   979,   979,   354,   132,
      88,    89,    39,   972,   593,    40,     3,   363,   778,   698,
      51,    69,   670,   369,    49,    50,    51,   128,  1217,   152,
     376,   132,  1216,    58,   143,   507,   989,   383,   384,   148,
     990,   686,  1013,    91,  1238,     3,  1160,   393,    96,  1179,
     128,   152,   776,    40,   132,   401,  1319,  1274,   833,    -1,
      -1,    48,   140,    -1,    -1,   143,   412,    -1,    -1,   415,
     148,    58,   418,    -1,   152,    -1,    -1,    -1,   424,    -1,
     202,    -1,    40,    -1,   430,    -1,    -1,    -1,    34,    -1,
      48,    49,    50,    51,    -1,    -1,    -1,    -1,    -1,    45,
      58,    88,    89,     3,   450,   451,   452,    -1,   230,    -1,
     456,   457,   458,    -1,   460,   461,   462,   463,   143,   465,
      -1,   467,    -1,   148,    -1,    -1,    -1,   473,    -1,    -1,
      88,    89,    -1,   479,    -1,    -1,   258,    -1,   484,   261,
      40,   128,    -1,    -1,    -1,   132,   194,    -1,    48,   495,
     198,   199,    -1,    -1,    -1,    -1,    -1,    -1,   504,    -1,
      -1,   209,    -1,    -1,  1203,   152,    -1,    -1,    -1,    -1,
     128,    -1,    -1,  1212,   132,    -1,    -1,   225,    -1,    -1,
      -1,    -1,   140,    -1,    -1,   143,   234,   235,    88,    89,
     148,    -1,    -1,    -1,   152,    -1,     3,    -1,    -1,    -1,
     248,   249,    -1,    -1,   252,  1244,   552,   153,   154,    -1,
     556,   557,    -1,    -1,    -1,   561,   264,   163,   164,    -1,
      -1,    -1,     3,    -1,    -1,   571,    -1,   173,   128,   575,
      -1,    -1,   132,    40,   580,   581,    -1,   583,    -1,   185,
     140,    71,   588,   143,    -1,    -1,  1285,   593,   148,    -1,
    1289,    58,   152,    -1,   600,    -1,   602,    87,    -1,    40,
      -1,    -1,    -1,    -1,    -1,   611,    -1,    -1,    49,    50,
      51,    -1,   618,   619,  1313,  1314,  1315,    58,    -1,   111,
     626,    88,    89,    -1,   230,   631,    -1,    -1,   634,    -1,
      -1,    -1,   124,   639,    -1,     3,    -1,   643,  1337,   645,
      -1,   647,    -1,   649,   650,   651,    -1,    88,    89,   655,
     656,   657,   658,   659,   146,   147,   148,   149,   150,   665,
      -1,   128,   268,   269,     3,   132,    -1,   273,    -1,    -1,
     676,    -1,    40,   140,    -1,    -1,   143,    -1,    -1,    -1,
      48,   148,    -1,    -1,    -1,     3,    -1,   128,    -1,    -1,
      58,   132,    -1,    -1,    -1,    -1,    -1,   479,   704,   705,
      -1,    40,   143,    -1,   194,    -1,    -1,   148,   198,   199,
       3,   152,    -1,   495,    -1,    -1,   322,   207,   208,   209,
      88,    89,    40,    -1,    42,    -1,    -1,    -1,    -1,    -1,
      48,    -1,   222,    -1,    -1,   225,    54,    -1,   344,   345,
      58,    -1,    -1,    -1,   234,    -1,    -1,    40,   354,    88,
      89,    -1,    -1,    -1,    -1,    48,    -1,   363,    -1,   249,
     128,    54,   252,   369,   132,    58,   772,    -1,    -1,   259,
      88,    89,   140,    -1,    -1,   143,   782,    -1,   784,    -1,
     148,    -1,   788,    -1,   790,   791,   104,    -1,    -1,   128,
      -1,    -1,    -1,   132,    -1,    88,    89,    -1,   116,    -1,
     806,   140,    -1,    -1,   143,    -1,    -1,    -1,    -1,   148,
     128,    -1,    -1,   152,   132,    -1,    -1,   823,    -1,    -1,
      -1,    -1,   140,   116,    -1,   143,   832,    -1,   834,    -1,
     148,    -1,    -1,    -1,   152,   128,     3,   619,    -1,   132,
      -1,    -1,     3,    -1,   626,    -1,   852,   140,    -1,    -1,
     143,   857,    -1,    -1,   860,   148,   862,    -1,   864,   152,
      -1,    -1,    -1,     3,    -1,   355,    -1,   649,   650,    -1,
      -1,    -1,   878,    40,    -1,   881,   482,   483,   484,    40,
      -1,    48,    49,    50,    51,   491,   492,    48,    -1,    -1,
      -1,    58,    -1,    -1,    -1,   603,    -1,    58,    -1,   607,
      40,   609,    -1,    -1,    -1,    -1,   912,   615,   616,    49,
      50,    51,   918,    -1,    -1,    -1,    -1,    -1,    58,     3,
      -1,    88,    89,   705,    49,    50,    51,    88,    89,   935,
     638,    -1,   640,    -1,    -1,   941,   942,    -1,    -1,    -1,
      -1,    -1,   650,    -1,    -1,    -1,   552,   553,    88,    89,
      -1,   557,    -1,    -1,    79,   961,    40,    -1,   964,    43,
      -1,   128,    87,    88,    89,   132,   972,   128,    23,   975,
      -1,   132,    -1,   140,   580,    -1,   143,    -1,   984,   985,
      -1,   148,   588,   989,   990,   152,    -1,     3,   128,    44,
     772,   152,   132,   999,    -1,  1001,    -1,    -1,    -1,    -1,
     140,    -1,    -1,   143,    88,    89,    -1,    -1,   148,    -1,
      -1,  1017,   152,    -1,    -1,   140,    -1,    -1,   143,    -1,
     626,    76,    77,    78,    40,    -1,    81,    -1,    83,    84,
      -1,    -1,    48,    49,    50,    51,    -1,    -1,    -1,    -1,
      -1,   823,    58,     3,   128,     3,    -1,    -1,   132,    -1,
      -1,  1057,    -1,    -1,    -1,  1061,   140,  1063,   150,   143,
    1066,    -1,    -1,    -1,   148,    -1,    -1,    -1,   152,    -1,
      -1,    -1,    88,    89,    -1,   857,   168,    -1,   860,    -1,
      40,    -1,    40,    -1,    -1,    -1,    -1,  1093,    48,    49,
      50,    51,    -1,    -1,    -1,   701,    54,    -1,   704,    -1,
      58,    -1,   153,   154,  1110,  1111,    -1,  1113,  1114,    -1,
      -1,    -1,   128,   164,    -1,   823,   132,    -1,  1124,   609,
      -1,    -1,    -1,    -1,   140,   833,   616,   143,    88,    89,
      88,    89,   148,    -1,    -1,    -1,   152,    -1,    -1,    -1,
      -1,     3,    -1,    -1,     6,  1151,   636,    -1,   638,  1155,
      -1,    -1,    -1,   935,    -1,    -1,    -1,    -1,   116,    -1,
      -1,   767,    -1,    -1,    -1,    -1,  1172,    -1,   128,  1175,
     128,    -1,   132,    -1,   132,    -1,     3,    -1,    40,   961,
     140,    -1,   140,   143,    -1,   143,    -1,    -1,   148,    -1,
     148,    -1,   152,    -1,   152,    -1,   288,  1203,  1204,   250,
     251,    -1,   984,    -1,   255,    -1,  1212,   299,   300,   301,
     302,   303,   304,    40,     3,    -1,    -1,    -1,    -1,    -1,
      -1,    48,    -1,    -1,   714,    -1,    88,    89,    -1,    -1,
      -1,    58,  1238,    -1,  1240,    -1,    -1,    -1,  1244,    -1,
      -1,    -1,   950,    -1,    -1,   953,   954,   339,  1254,  1255,
     342,    40,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    48,
    1266,    88,    89,    -1,    -1,    -1,   128,    -1,  1274,    58,
     132,    -1,    -1,    -1,   325,    -1,    -1,    -1,   140,  1285,
     331,   143,    -1,  1289,    -1,    -1,   148,    -1,    -1,  1295,
     152,    -1,   343,   344,   345,    -1,    -1,    -1,    -1,    88,
      89,   128,    -1,   354,    -1,   132,    -1,  1313,  1314,  1315,
      -1,  1093,    -1,   140,  1320,    -1,   143,    -1,    40,    -1,
      -1,   148,   928,    -1,   930,   152,    -1,    49,    50,    51,
      -1,  1337,    54,    -1,    -1,    -1,  1342,    -1,    -1,   128,
       3,    -1,   832,   132,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   140,    -1,    -1,   143,    -1,    -1,    79,    -1,   148,
      -1,    -1,    -1,   152,    -1,    87,    88,    89,    -1,    91,
      -1,    -1,    -1,  1155,    -1,    -1,    -1,    40,    -1,    -1,
      -1,    -1,     3,    -1,    -1,    48,  1094,   993,    -1,   481,
      -1,    -1,    -1,  1175,    -1,    58,    -1,    -1,    -1,    -1,
      -1,   123,    -1,    -1,  1112,    -1,   457,   458,    -1,    -1,
     461,   462,   463,    -1,   465,    -1,    -1,    -1,   140,    40,
      -1,   143,  1204,    -1,    -1,    88,    89,   519,   520,   521,
     522,   523,   524,   525,   526,   527,   528,   529,   530,   531,
     532,   533,   534,   535,   536,   537,   538,   539,   540,   541,
     542,    -1,    -1,    -1,    -1,    -1,    -1,  1063,  1240,    -1,
     111,    -1,    -1,    -1,   954,   128,    -1,    88,    89,   132,
     562,   122,    -1,   124,    -1,    -1,    -1,    -1,   968,   969,
     970,    -1,    -1,    -1,  1266,    -1,    -1,    -1,    -1,   152,
      -1,    -1,    -1,   144,   145,   146,   147,   148,   149,   150,
      -1,   593,    -1,    -1,    -1,    -1,   557,   128,    -1,    -1,
      -1,   132,    -1,  1295,    -1,    -1,    -1,    -1,    -1,   140,
     571,    -1,   143,    -1,   575,    -1,    -1,   148,    -1,   580,
     581,   152,   583,    -1,  1140,    -1,    -1,   588,  1320,    -1,
      -1,     1,    -1,     3,    -1,    -1,     6,     7,    -1,    -1,
      -1,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    -1,    24,    25,    26,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    -1,    -1,    -1,    -1,     3,    -1,    -1,    -1,    49,
      50,    51,    52,    53,    -1,    55,    56,    -1,    58,    -1,
     651,    -1,    -1,    -1,   655,   656,   657,   658,   659,    69,
      70,    71,    -1,    -1,    -1,   707,   708,   709,   710,   711,
      -1,   713,    40,    -1,    -1,    85,   111,    87,    88,    89,
      48,    91,     3,    -1,    -1,    -1,    -1,    -1,    -1,   124,
      58,    -1,    -1,    -1,    -1,   105,   106,    -1,    -1,    -1,
      -1,    -1,   112,    -1,  1144,   115,    -1,   117,    -1,   144,
     145,   146,   147,   148,   149,   150,    -1,    -1,   128,    40,
      88,    89,   132,    -1,    -1,    -1,    -1,    -1,    49,    50,
      51,    -1,    -1,   143,    -1,    -1,   146,   147,   148,  1295,
      -1,     6,   152,   153,     3,    -1,    -1,     6,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    -1,    -1,
     128,    -1,    -1,    -1,   132,    -1,    -1,    88,    89,    -1,
       3,    -1,   140,     3,    -1,   143,  1216,    -1,    -1,    -1,
     148,   782,    -1,   784,   152,    -1,    -1,   788,    -1,   790,
     791,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,   128,    -1,    -1,
      40,   132,    -1,    -1,    -1,    -1,    49,    50,    51,    52,
      53,    -1,   143,   865,    -1,    -1,    -1,   148,    58,    88,
      89,   152,    -1,    -1,    -1,    -1,    69,    70,    71,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   105,   106,    -1,   891,
      -1,    -1,    85,    86,    -1,    88,    89,    -1,    88,    89,
      -1,   862,   904,    -1,    -1,    -1,    -1,    -1,    -1,   128,
      -1,    -1,    -1,   132,   916,   917,    -1,   919,    -1,    -1,
      -1,   140,    -1,    -1,   143,   927,    -1,    -1,    -1,   148,
      -1,    -1,    -1,    -1,    -1,   128,    -1,    -1,   128,   132,
     133,    -1,   132,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     140,   912,    -1,   143,    -1,    -1,    -1,    -1,   148,   152,
      -1,    -1,   152,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     972,    -1,     1,    -1,     3,    -1,    -1,     6,     7,    -1,
     941,   942,    11,    12,    13,    14,    15,    16,    17,    18,
      19,    20,    21,    22,    -1,    24,    25,    26,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,    -1,    -1,    23,    -1,    45,    -1,    -1,    -1,
      49,    50,    51,    52,    53,    -1,    55,    56,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    44,    -1,    -1,    -1,    -1,
      69,    70,    71,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    85,    -1,    87,    88,
      89,    -1,    91,    -1,    -1,    -1,    -1,    76,    77,    78,
    1072,  1073,    81,    -1,    83,    84,   105,   106,    -1,    -1,
      -1,    90,    -1,   112,    -1,    -1,   115,    -1,   117,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   107,   108,    -1,   128,
     111,    -1,  1063,   132,    -1,  1066,    -1,   118,   119,   120,
     121,   122,    -1,   124,   143,    -1,    -1,   146,   147,   148,
      -1,    -1,   131,   152,   153,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   144,   145,   146,   147,   148,   149,   150,
      -1,    -1,    -1,     1,    -1,     3,    -1,    -1,     6,     7,
      -1,    -1,  1154,    11,    12,    13,    14,    15,    16,    17,
      18,    19,    20,    21,    22,    -1,    24,    25,    26,    27,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    49,    50,    51,    52,    53,    -1,    55,    56,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    69,    70,    71,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    85,    -1,    87,
      88,    89,    -1,    91,    -1,    -1,    -1,    -1,   107,   108,
      -1,  1243,   111,    -1,    -1,    -1,    -1,   105,   106,   118,
     119,    -1,    -1,   122,   112,   124,    -1,   115,    -1,   117,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     128,    -1,    -1,    -1,   132,   144,   145,   146,   147,   148,
     149,   150,    -1,    -1,    -1,   143,    -1,    43,   146,   147,
     148,     1,    -1,     3,   152,   153,     6,     7,    -1,    -1,
    1302,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    -1,    24,    25,    26,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    49,
      50,    51,    52,    53,    -1,    55,    56,    -1,    -1,    -1,
      -1,   107,   108,   109,   110,   111,    -1,    -1,    -1,    69,
      70,    71,   118,   119,   120,   121,   122,    -1,   124,   125,
      -1,    -1,    -1,    -1,    -1,    85,    -1,    87,    88,    89,
      -1,    91,    -1,   139,   140,   141,   142,   143,   144,   145,
     146,   147,   148,   149,   150,     3,    -1,    -1,     3,    -1,
      -1,     6,   112,    -1,    -1,   115,    -1,   117,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,   128,    -1,
      -1,    -1,   132,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    40,   143,    -1,    43,   146,   147,   148,     1,
      -1,     3,   152,   153,     6,     7,    -1,    -1,    -1,    11,
      12,    13,    14,    15,    16,    17,    18,    19,    20,    21,
      22,    -1,    24,    25,    26,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    -1,
      88,    89,    -1,    88,    89,    -1,    -1,    49,    50,    51,
      52,    53,    -1,    55,    56,    -1,    -1,    -1,    -1,    -1,
     105,   106,    -1,    -1,    -1,    -1,    -1,    69,    70,    71,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     128,    -1,    -1,    85,   132,    87,    88,    89,    -1,    91,
      -1,    -1,   140,    -1,    -1,   143,    -1,    -1,    -1,    -1,
     148,    -1,    -1,    -1,   152,    -1,    -1,    -1,    -1,    -1,
     112,    -1,    -1,   115,    -1,   117,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   128,    -1,    -1,    -1,
     132,     1,    -1,     3,     4,    -1,    -1,    -1,     8,     9,
      10,   143,    -1,    -1,   146,   147,   148,    -1,    -1,    -1,
     152,   153,    -1,    23,    24,    25,    26,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      -1,    -1,    -1,    43,    44,    -1,    46,    -1,    -1,    49,
      50,    51,    52,    53,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    62,    63,    64,    65,    66,    67,    68,    69,
      70,    71,    72,    73,    74,    -1,    76,    77,    78,    -1,
      80,    81,    82,    83,    84,    85,    86,    -1,    88,    89,
      -1,    -1,    92,    -1,    -1,    -1,    96,    97,    98,    99,
     100,   101,   102,    24,    25,    26,    27,    28,    29,    30,
      31,    -1,    33,    -1,    35,    36,    37,    38,    39,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   126,    -1,   128,    -1,
      -1,   131,   132,   133,    -1,    -1,    -1,   137,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,     3,    -1,    -1,     6,     7,
      -1,    -1,   152,    11,    12,    13,    14,    15,    16,    17,
      18,    19,    20,    21,    22,    -1,    24,    25,    26,    27,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    -1,    -1,    -1,    -1,    45,    -1,    -1,
      -1,    49,    50,    51,    52,    53,    -1,    55,    56,    -1,
      -1,    -1,    -1,   107,   108,   109,   110,   111,    -1,    -1,
      -1,    69,    70,    71,   118,   119,   120,   121,   122,    -1,
     124,   125,    -1,    -1,    -1,    -1,    -1,    85,    -1,    87,
      88,    89,    -1,    91,    -1,   139,   140,   141,   142,   143,
     144,   145,   146,   147,   148,   149,   150,   105,   106,    -1,
      -1,    -1,    -1,    -1,   112,    -1,    -1,   115,    -1,   117,
      -1,    -1,    -1,     3,    -1,    -1,    -1,    -1,    -1,    -1,
     128,    -1,    -1,    -1,   132,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   143,    -1,    -1,   146,   147,
     148,    -1,    -1,     3,   152,   153,     6,     7,    -1,    -1,
      40,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    -1,    24,    25,    26,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    48,    49,
      50,    51,    52,    53,    -1,    55,    56,    -1,    88,    89,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    69,
      70,    71,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    85,    86,    87,    88,    89,
      -1,    91,    -1,    -1,    -1,    -1,    -1,    -1,   128,    -1,
      -1,    -1,   132,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     140,    -1,   112,   143,    -1,   115,    -1,   117,   148,    -1,
      -1,     3,   152,    -1,    -1,    -1,    -1,    -1,   128,    -1,
      -1,    -1,   132,    -1,    -1,    -1,    -1,   137,    -1,    -1,
      -1,    -1,    -1,   143,    -1,    -1,   146,   147,   148,    -1,
      -1,     3,   152,   153,     6,     7,    -1,    -1,    40,    11,
      12,    13,    14,    15,    16,    17,    18,    19,    20,    21,
      22,    -1,    24,    25,    26,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    49,    50,    51,
      52,    53,    -1,    55,    56,    -1,    88,    89,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    69,    70,    71,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    85,    -1,    87,    88,    89,    -1,    91,
      -1,    -1,    -1,    -1,    -1,    -1,   128,    -1,    -1,    -1,
     132,    -1,    -1,   105,   106,    -1,    -1,    -1,   140,    -1,
     112,   143,    -1,   115,    -1,   117,   148,    -1,    -1,     3,
     152,    -1,    -1,    -1,    -1,    -1,   128,    -1,    -1,    -1,
     132,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   143,    -1,    -1,   146,   147,   148,    -1,    -1,     3,
     152,   153,     6,     7,    -1,    -1,    40,    11,    12,    13,
      14,    15,    16,    17,    18,    19,    20,    21,    22,    -1,
      24,    25,    26,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    41,    -1,    -1,
      -1,    -1,    -1,    -1,    48,    49,    50,    51,    52,    53,
      -1,    55,    56,    -1,    88,    89,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    69,    70,    71,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    85,    -1,    87,    88,    89,    -1,    91,    -1,    -1,
      -1,    -1,    -1,    -1,   128,    -1,    -1,    -1,   132,    -1,
      -1,     3,    -1,    -1,    -1,    -1,   140,    -1,   112,   143,
      -1,   115,    -1,   117,   148,    -1,    -1,    -1,   152,    -1,
      -1,    -1,    -1,    -1,   128,    -1,    -1,    -1,   132,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    40,   143,
      -1,    43,   146,   147,   148,    -1,    -1,     3,   152,   153,
       6,     7,    -1,    -1,    -1,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    -1,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    41,    88,    89,    -1,    -1,
      -1,    -1,    48,    49,    50,    51,    52,    53,    -1,    55,
      56,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    69,    70,    71,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   128,    -1,    -1,    85,
     132,    87,    88,    89,    -1,    91,    -1,    -1,   140,    -1,
      -1,   143,    -1,    -1,    -1,    -1,   148,    -1,    -1,    -1,
     152,    -1,    -1,    -1,    -1,    -1,   112,    -1,    -1,   115,
      -1,   117,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   128,    -1,    -1,    -1,   132,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   143,    -1,    41,
     146,   147,   148,    -1,    -1,     3,   152,   153,     6,     7,
      -1,    -1,    -1,    11,    12,    13,    14,    15,    16,    17,
      18,    19,    20,    21,    22,    -1,    24,    25,    26,    27,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    49,    50,    51,    52,    53,    -1,    55,    56,    -1,
      -1,    59,   104,    -1,    -1,   107,   108,   109,   110,   111,
      -1,    69,    70,    71,    -1,    -1,   118,   119,   120,   121,
     122,    -1,   124,   125,    -1,    -1,    -1,    85,    -1,    87,
      88,    89,    -1,    91,    -1,    -1,    -1,   139,   140,   141,
     142,   143,   144,   145,   146,   147,   148,   149,   150,    -1,
      -1,    -1,    -1,    -1,   112,    -1,    -1,   115,    -1,   117,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     128,    -1,    -1,    -1,   132,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   143,    41,    -1,   146,   147,
     148,    -1,    -1,     3,   152,   153,     6,     7,    -1,    -1,
      -1,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    -1,    24,    25,    26,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    49,
      50,    51,    52,    53,    -1,    55,    56,    -1,    -1,    59,
      -1,    -1,   107,   108,   109,   110,   111,    -1,    -1,    69,
      70,    71,    -1,   118,   119,   120,   121,   122,    -1,   124,
     125,    -1,    -1,    -1,    -1,    85,    -1,    87,    88,    89,
      -1,    91,    -1,    -1,   139,   140,   141,   142,   143,   144,
     145,   146,   147,   148,   149,   150,    -1,    -1,    -1,    -1,
      -1,    -1,   112,    -1,    -1,   115,    -1,   117,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   128,    -1,
      -1,    -1,   132,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   143,    41,    -1,   146,   147,   148,    -1,
      -1,     3,   152,   153,     6,     7,    -1,    -1,    -1,    11,
      12,    13,    14,    15,    16,    17,    18,    19,    20,    21,
      22,    -1,    24,    25,    26,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    49,    50,    51,
      52,    53,    -1,    55,    56,    -1,    -1,    59,    -1,    -1,
     107,   108,   109,   110,   111,    -1,    -1,    69,    70,    71,
      -1,   118,   119,   120,   121,   122,    -1,   124,   125,    -1,
      -1,    -1,    -1,    85,    -1,    87,    88,    89,    -1,    91,
      -1,    -1,   139,   140,   141,   142,   143,   144,   145,   146,
     147,   148,   149,   150,    -1,    -1,    -1,    -1,    -1,    -1,
     112,    -1,    -1,   115,    -1,   117,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   128,    -1,    -1,    -1,
     132,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   143,    41,    -1,   146,   147,   148,    -1,    -1,     3,
     152,   153,     6,     7,    -1,    -1,    -1,    11,    12,    13,
      14,    15,    16,    17,    18,    19,    20,    21,    22,    -1,
      24,    25,    26,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    48,    49,    50,    51,    52,    53,
      -1,    55,    56,    -1,    -1,    -1,    -1,    -1,   107,   108,
     109,   110,   111,    -1,    -1,    69,    70,    71,    -1,   118,
     119,   120,   121,   122,    -1,   124,   125,    -1,    -1,    -1,
      -1,    85,    -1,    87,    88,    89,    -1,    91,    -1,    -1,
     139,   140,   141,   142,   143,   144,   145,   146,   147,   148,
     149,   150,    -1,    -1,    -1,    -1,    -1,    -1,   112,    -1,
      -1,   115,    -1,   117,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   128,    -1,    -1,    -1,   132,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   143,
      41,    -1,   146,   147,   148,    -1,    -1,     3,   152,   153,
       6,     7,    -1,    -1,    -1,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    -1,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    48,    49,    50,    51,    52,    53,    -1,    55,
      56,    -1,    -1,    -1,    -1,    -1,   107,   108,   109,   110,
     111,    -1,    -1,    69,    70,    71,    -1,   118,   119,   120,
     121,   122,    -1,   124,   125,    -1,    -1,    -1,    -1,    85,
      -1,    87,    88,    89,    -1,    91,    -1,    -1,   139,   140,
     141,   142,   143,   144,   145,   146,   147,   148,   149,   150,
      -1,    -1,    -1,    -1,    -1,    -1,   112,    -1,    -1,   115,
      -1,   117,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   128,    -1,    -1,    -1,   132,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   143,    41,    -1,
     146,   147,   148,    -1,    -1,     3,   152,   153,     6,     7,
      -1,    -1,    -1,    11,    12,    13,    14,    15,    16,    17,
      18,    19,    20,    21,    22,    -1,    24,    25,    26,    27,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      48,    49,    50,    51,    52,    53,    -1,    55,    56,    -1,
      -1,    -1,    -1,    -1,   107,   108,   109,   110,   111,    -1,
      -1,    69,    70,    71,    -1,   118,   119,   120,   121,   122,
      -1,   124,   125,    -1,    -1,    -1,    -1,    85,    -1,    87,
      88,    89,    -1,    91,    -1,    -1,   139,   140,   141,   142,
     143,   144,   145,   146,   147,   148,   149,   150,    -1,    -1,
      -1,    -1,    -1,    -1,   112,    -1,    -1,   115,    -1,   117,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     128,    -1,    -1,    -1,   132,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   143,    41,    -1,   146,   147,
     148,    -1,    -1,     3,   152,   153,     6,     7,    -1,    -1,
      -1,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    -1,    24,    25,    26,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    48,    49,
      50,    51,    52,    53,    -1,    55,    56,    -1,    -1,    -1,
      -1,    -1,   107,   108,   109,   110,   111,    -1,    -1,    69,
      70,    71,    -1,   118,   119,   120,   121,   122,    -1,   124,
     125,    -1,    -1,    -1,    -1,    85,    -1,    87,    88,    89,
      -1,    91,    -1,    -1,   139,   140,   141,   142,   143,   144,
     145,   146,   147,   148,   149,   150,    -1,    -1,    -1,    -1,
      -1,    -1,   112,    -1,    -1,   115,    -1,   117,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   128,    -1,
      -1,    -1,   132,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   143,    -1,    -1,   146,   147,   148,    -1,
      -1,     3,   152,   153,     6,     7,    -1,    -1,    -1,    11,
      12,    13,    14,    15,    16,    17,    18,    19,    20,    21,
      22,    -1,    24,    25,    26,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    40,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    48,    49,    50,    51,
      52,    53,    -1,    55,    56,    -1,    -1,    -1,    -1,   107,
     108,   109,   110,   111,    -1,    -1,    -1,    69,    70,    71,
     118,   119,   120,   121,   122,    -1,   124,    -1,    -1,    -1,
      -1,    -1,    -1,    85,    -1,    87,    88,    89,    -1,    91,
      -1,   139,   140,   141,   142,   143,   144,   145,   146,   147,
     148,   149,   150,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     112,    -1,    -1,   115,    -1,   117,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   128,    -1,    -1,    -1,
     132,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   143,    -1,    -1,   146,   147,   148,    -1,    -1,     3,
     152,   153,     6,     7,    -1,    -1,    -1,    11,    12,    13,
      14,    15,    16,    17,    18,    19,    20,    21,    22,    -1,
      24,    25,    26,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    40,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    48,    49,    50,    51,    52,    53,
      -1,    55,    56,    -1,    -1,    -1,    -1,   107,   108,   109,
     110,   111,    -1,    -1,    -1,    69,    70,    71,   118,   119,
     120,   121,   122,    -1,   124,    -1,    -1,    -1,    -1,    -1,
      -1,    85,    -1,    87,    88,    89,    -1,    91,    -1,    -1,
     140,   141,   142,   143,   144,   145,   146,   147,   148,   149,
     150,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   112,    -1,
      -1,   115,    -1,   117,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   128,    -1,    -1,    -1,   132,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   143,
      -1,    -1,   146,   147,   148,    -1,    -1,     3,   152,   153,
       6,     7,    -1,    -1,    -1,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    -1,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    48,    49,    50,    51,    52,    53,    -1,    55,
      56,    -1,    -1,    -1,    -1,   107,   108,    -1,   110,   111,
      -1,    -1,    -1,    69,    70,    71,   118,   119,   120,   121,
     122,    -1,   124,    -1,    -1,    -1,    -1,    -1,    -1,    85,
      -1,    87,    88,    89,    -1,    91,    -1,    -1,    -1,   141,
     142,   143,   144,   145,   146,   147,   148,   149,   150,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   112,    -1,    -1,   115,
      -1,   117,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   128,    -1,    -1,    -1,   132,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   143,    -1,    -1,
     146,   147,   148,    -1,    -1,     3,   152,   153,     6,     7,
      -1,    -1,    -1,    11,    12,    13,    14,    15,    16,    17,
      18,    19,    20,    21,    22,    -1,    24,    25,    26,    27,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    40,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      48,    49,    50,    51,    52,    53,    -1,    55,    56,    -1,
      -1,    -1,    -1,   107,   108,    -1,   110,   111,    -1,    -1,
      -1,    69,    70,    71,   118,   119,   120,   121,   122,    -1,
     124,    -1,    -1,    -1,    -1,    -1,    -1,    85,    -1,    87,
      88,    89,    -1,    91,    -1,    -1,    -1,    -1,   142,   143,
     144,   145,   146,   147,   148,   149,   150,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   112,    -1,    -1,   115,    -1,   117,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     128,    -1,    -1,    -1,   132,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   143,    -1,    -1,   146,   147,
     148,    -1,    -1,     3,   152,   153,     6,     7,    -1,    -1,
      -1,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    -1,    24,    25,    26,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    48,    49,
      50,    51,    52,    53,    -1,    55,    56,    -1,    -1,    -1,
      -1,   107,   108,    -1,   110,   111,    -1,    -1,    -1,    69,
      70,    71,   118,   119,   120,   121,   122,    -1,   124,    -1,
      -1,    -1,    -1,    -1,    -1,    85,    -1,    87,    88,    89,
      -1,    91,    -1,    -1,    -1,    -1,    -1,   143,   144,   145,
     146,   147,   148,   149,   150,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   112,    -1,    -1,   115,    -1,   117,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   128,    -1,
      -1,    -1,   132,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   143,    -1,    -1,   146,   147,   148,    -1,
      -1,     3,   152,   153,     6,     7,    -1,    -1,    -1,    11,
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
     112,    -1,    -1,   115,    -1,   117,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   128,    -1,    -1,    -1,
     132,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   143,    -1,    -1,   146,   147,   148,    -1,    -1,     3,
     152,   153,     6,     7,    -1,    -1,    -1,    11,    12,    13,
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
      -1,   115,    -1,   117,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   128,    -1,    -1,    -1,   132,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   143,
      -1,    -1,   146,   147,   148,    -1,    -1,     3,   152,   153,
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
      -1,   117,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   128,    -1,    -1,    -1,   132,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   143,    -1,    -1,
     146,   147,   148,    -1,    -1,     3,   152,   153,     6,     7,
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
      -1,    -1,    -1,    -1,   112,    -1,    -1,   115,    -1,   117,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     128,    -1,    -1,    -1,   132,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   143,    -1,    -1,   146,   147,
     148,    -1,    -1,     3,   152,   153,     6,     7,    -1,    -1,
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
      -1,    -1,   112,    -1,    -1,   115,    -1,   117,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   128,    -1,
      -1,    -1,   132,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   143,    -1,    -1,   146,   147,   148,    -1,
      -1,     3,   152,   153,     6,     7,    -1,    -1,    -1,    11,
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
     112,    -1,    -1,   115,    -1,   117,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   128,    -1,    -1,    -1,
     132,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   143,    -1,    -1,   146,   147,   148,    -1,    -1,     3,
     152,   153,     6,     7,    -1,    -1,    -1,    11,    12,    13,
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
      -1,   115,    -1,   117,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   128,    -1,    -1,    -1,   132,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   143,
      -1,    -1,   146,   147,   148,    -1,    -1,     3,   152,   153,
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
      -1,   117,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   128,    -1,    -1,    -1,   132,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   143,    -1,    -1,
     146,   147,   148,    -1,    -1,     3,   152,   153,     6,     7,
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
      -1,    -1,    -1,    -1,   112,    -1,    -1,   115,    -1,   117,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     128,    -1,    -1,    -1,   132,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   143,    -1,    -1,   146,   147,
     148,    -1,    -1,     3,   152,   153,     6,     7,    -1,    -1,
      -1,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    -1,    24,    25,    26,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    49,
      50,    51,    52,    53,    -1,    55,    56,    -1,    -1,    59,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    69,
      70,    71,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    85,    -1,    87,    88,    89,
      -1,    91,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   112,    -1,    -1,   115,    -1,   117,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   128,    -1,
      -1,    -1,   132,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   143,    -1,    -1,   146,   147,   148,    -1,
      -1,     3,   152,   153,     6,     7,    -1,    -1,    -1,    11,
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
     112,    -1,    -1,   115,    -1,   117,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   128,    -1,    -1,    -1,
     132,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   143,    -1,    -1,   146,   147,   148,    -1,    -1,     3,
     152,   153,     6,     7,    -1,    -1,    -1,    11,    12,    13,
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
      -1,   115,    -1,   117,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   128,    -1,    -1,    -1,   132,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   143,
      -1,    -1,   146,   147,   148,    -1,    -1,     3,   152,   153,
       6,     7,    -1,    -1,    -1,    11,    12,    13,    14,    15,
      16,    17,    18,    19,    20,    21,    22,    -1,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    40,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    49,    50,    51,    52,    53,    -1,    55,
      56,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    69,    70,    71,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    85,
      -1,    87,    88,    89,    -1,    91,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   112,    -1,    -1,   115,
      -1,   117,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   128,    -1,    -1,    -1,   132,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   143,    -1,    -1,
     146,   147,   148,    -1,    -1,     3,   152,   153,     6,     7,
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
      -1,    -1,    -1,    -1,   112,    -1,    -1,   115,    -1,   117,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
     128,    -1,    -1,    -1,   132,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   146,   147,
      -1,    -1,    -1,     3,   152,   153,     6,     7,    -1,    -1,
      -1,    11,    12,    13,    14,    15,    16,    17,    18,    19,
      20,    21,    22,    -1,    24,    25,    26,    27,    28,    29,
      30,    31,    32,    33,    34,    35,    36,    37,    38,    39,
      40,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    49,
      50,    51,    52,    53,    -1,    55,    56,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    69,
      70,    71,    -1,    -1,     3,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    85,    -1,    87,    88,    89,
      -1,    91,    -1,    -1,    -1,    24,    25,    26,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    40,   112,    -1,    -1,   115,    -1,   117,    -1,    48,
      49,    50,    51,    52,    53,    -1,    -1,    -1,   128,    58,
      -1,    -1,   132,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      69,    70,    71,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   152,   153,    -1,    -1,    85,    86,    -1,    88,
      89,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   128,
       3,    -1,    -1,   132,    -1,    -1,    -1,    -1,   137,    -1,
      59,   140,    -1,    -1,   143,    -1,    -1,    -1,    -1,   148,
      -1,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    48,    49,    50,    51,    52,
      53,    -1,    -1,    -1,    -1,    58,    -1,    -1,   107,   108,
     109,   110,   111,    -1,    -1,    -1,    69,    70,    71,   118,
     119,   120,   121,   122,    -1,   124,   125,    -1,    -1,    -1,
      -1,    -1,    85,    86,    -1,    88,    89,    -1,    -1,    -1,
     139,   140,   141,   142,   143,   144,   145,   146,   147,   148,
     149,   150,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   128,     3,    -1,    -1,   132,
      -1,    -1,    -1,    -1,   137,    -1,    59,   140,    -1,    -1,
     143,    -1,    -1,    -1,    -1,   148,    -1,    24,    25,    26,
      27,    28,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    48,    49,    50,    51,    52,    53,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,   107,   108,   109,   110,   111,    -1,
      -1,    -1,    69,    70,    71,   118,   119,   120,   121,   122,
      -1,   124,   125,    -1,    -1,    -1,    -1,    -1,    85,    86,
      -1,    88,    89,    -1,    -1,    -1,   139,   140,   141,   142,
     143,   144,   145,   146,   147,   148,   149,   150,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     0,
       1,   128,     3,     4,    -1,   132,    -1,     8,     9,    10,
     137,    -1,    -1,   140,    -1,    -1,   143,    -1,    -1,    -1,
      -1,   148,    23,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    -1,
      -1,    -1,    43,    44,    -1,    -1,    -1,    -1,    49,    50,
      51,    52,    53,    -1,    -1,    -1,    57,    -1,    -1,    -1,
      -1,    62,    63,    64,    65,    66,    67,    68,    69,    70,
      71,    -1,    -1,    -1,    -1,    76,    77,    78,    -1,    80,
      81,    82,    83,    84,    85,    86,    -1,    88,    89,    -1,
      -1,    92,    93,    94,    95,    96,    97,    98,    99,   100,
     101,   102,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   126,     1,   128,     3,     4,
     131,   132,    -1,     8,     9,    10,   137,   138,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    23,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    -1,    -1,    -1,    43,    44,
      -1,    46,    -1,    -1,    49,    50,    51,    52,    53,    -1,
      -1,    -1,    57,    -1,    -1,    -1,    -1,    62,    63,    64,
      65,    66,    67,    68,    69,    70,    71,    -1,    -1,    -1,
      -1,    76,    77,    78,    -1,    80,    81,    82,    83,    84,
      85,    86,    -1,    88,    89,    -1,    -1,    92,    93,    94,
      95,    96,    97,    98,    99,   100,   101,   102,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   126,     1,   128,     3,     4,   131,   132,    -1,     8,
       9,    10,   137,   138,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    23,    24,    25,    26,    27,    28,
      29,    30,    31,    32,    33,    34,    35,    36,    37,    38,
      39,    -1,    -1,    -1,    43,    44,    -1,    46,    -1,    -1,
      49,    50,    51,    52,    53,    -1,    -1,    -1,    57,    -1,
      -1,    -1,    -1,    62,    63,    64,    65,    66,    67,    68,
      69,    70,    71,    -1,    -1,    -1,    -1,    76,    77,    78,
      -1,    80,    81,    82,    83,    84,    85,    86,    -1,    88,
      89,    -1,    -1,    92,    93,    94,    95,    96,    97,    98,
      99,   100,   101,   102,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   126,     1,   128,
       3,     4,   131,   132,    -1,     8,     9,    10,   137,   138,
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
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,   126,     1,   128,     3,     4,   131,   132,
      -1,     8,     9,    10,   137,   138,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    23,    24,    25,    26,
      27,    28,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    -1,    -1,    -1,    43,    44,    -1,    -1,
      -1,    -1,    49,    50,    51,    52,    53,    -1,    -1,    -1,
      57,    -1,    -1,    -1,    61,    62,    63,    64,    65,    66,
      67,    68,    69,    70,    71,    -1,    -1,    -1,    -1,    76,
      77,    78,    -1,    80,    81,    82,    83,    84,    85,    86,
      -1,    88,    89,    -1,    -1,    92,    93,    94,    95,    96,
      97,    98,    99,   100,   101,   102,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     1,
      -1,     3,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   126,
      -1,   128,    -1,    -1,   131,   132,    -1,    -1,    -1,    -1,
     137,   138,    24,    25,    26,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    48,    49,    50,    51,
      52,    53,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    69,    70,    71,
       1,    -1,     3,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    85,    86,    -1,    88,    89,    -1,    -1,
      -1,    -1,    -1,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    48,    49,    50,
      51,    52,    53,    -1,    -1,    -1,   128,    -1,    -1,    -1,
     132,    -1,    -1,    -1,    -1,   137,    -1,    -1,    69,    70,
      71,     3,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    85,    86,    -1,    88,    89,    -1,
      -1,    -1,    24,    25,    26,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    48,    49,    50,    51,
      52,    53,    -1,    -1,    -1,    -1,    -1,   128,    -1,    -1,
      -1,   132,    -1,    -1,    -1,    -1,   137,    69,    70,    71,
      -1,     3,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    13,    -1,    85,    86,    -1,    88,    89,    -1,    -1,
      -1,    -1,    24,    25,    26,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    48,    49,    50,    51,
      52,    53,    -1,    -1,    -1,    -1,   128,    -1,    -1,    -1,
     132,    -1,    -1,    -1,    -1,   137,   138,    69,    70,    71,
       3,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    85,    86,    -1,    88,    89,    -1,    -1,
      -1,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    48,    49,    50,    51,    52,
      53,    -1,    -1,    -1,    -1,    -1,   128,    -1,    -1,    -1,
     132,    -1,    -1,    -1,    -1,   137,    69,    70,    71,     3,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    85,    86,    -1,    88,    89,    -1,    -1,    -1,
      24,    25,    26,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    48,    49,    50,    51,    52,    53,
      -1,    -1,    -1,    -1,    -1,   128,    -1,    -1,   131,   132,
      -1,    -1,    -1,    -1,   137,    69,    70,    71,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    85,    86,     4,    88,    89,    -1,     8,     9,    10,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    23,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    43,    44,   128,    46,    -1,    -1,   132,    -1,
      -1,    -1,    -1,   137,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    62,    63,    64,    65,    66,    67,    68,    -1,    -1,
      -1,    72,    73,    74,    -1,    76,    77,    78,    -1,    80,
      81,    82,    83,    84,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    92,    -1,    -1,    -1,    96,    97,    98,    99,   100,
     101,   102,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,     1,    -1,     3,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,   126,    -1,    -1,    -1,    -1,
     131,    -1,    -1,    -1,    -1,    -1,   137,    24,    25,    26,
      27,    28,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    49,    50,    51,    52,    53,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    69,    70,    71,     3,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    85,    -1,
      -1,    88,    89,    -1,    -1,    -1,    24,    25,    26,    27,
      28,    29,    30,    31,    32,    33,    34,    35,    36,    37,
      38,    39,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    49,    50,    51,    52,    53,    -1,    -1,    -1,    -1,
      -1,   128,    -1,    -1,    -1,   132,    -1,    -1,    -1,    -1,
      -1,    69,    70,    71,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    85,    86,    -1,
      88,    89,     3,    -1,    -1,     6,     7,    -1,    -1,    -1,
      11,    12,    13,    14,    15,    16,    17,    18,    19,    20,
      21,    22,    -1,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    40,
     128,    -1,    -1,    -1,   132,   133,    -1,    48,    49,    50,
      51,    52,    53,    -1,    55,    56,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    69,    70,
      71,    -1,     3,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    85,    -1,    87,    88,    89,    -1,
      -1,    -1,    -1,    24,    25,    26,    27,    28,    29,    30,
      31,    32,    33,    34,    35,    36,    37,    38,    39,    -1,
      -1,   112,    -1,    -1,   115,    -1,   117,    48,    49,    50,
      51,    52,    53,    -1,    -1,    -1,    -1,   128,    -1,    -1,
      -1,   132,    -1,    -1,    -1,    -1,    -1,    -1,    69,    70,
      71,     3,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    85,    86,    -1,    88,    89,    -1,
      -1,    -1,    24,    25,    26,    27,    28,    29,    30,    31,
      32,    33,    34,    35,    36,    37,    38,    39,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    49,    50,    51,
      52,    53,    -1,    -1,    -1,    -1,    -1,   128,    -1,    -1,
      -1,   132,    -1,    -1,    -1,    -1,    -1,    69,    70,    71,
       3,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    85,    86,    -1,    88,    89,    -1,    -1,
      -1,    24,    25,    26,    27,    28,    29,    30,    31,    32,
      33,    34,    35,    36,    37,    38,    39,    40,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    49,    50,    51,    52,
      53,    -1,    -1,    -1,    -1,    -1,   128,    -1,    -1,    -1,
     132,    -1,    -1,    -1,    -1,    -1,    69,    70,    71,     3,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    85,    -1,    -1,    88,    89,    -1,    -1,    -1,
      24,    25,    26,    27,    28,    29,    30,    31,    32,    33,
      34,    35,    36,    37,    38,    39,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    49,    50,    51,    52,    53,
      -1,    -1,    -1,    -1,    -1,   128,    -1,    -1,    -1,   132,
      -1,    -1,    -1,    -1,    -1,    69,    70,    71,     3,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    85,    86,    -1,    88,    89,    -1,    -1,    -1,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    49,    50,    51,    52,    53,    -1,
      -1,    -1,    -1,    -1,   128,    -1,    -1,    -1,   132,    -1,
      -1,    -1,    -1,    -1,    69,    70,    71,     3,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      85,    86,    -1,    88,    89,    -1,    -1,    -1,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    49,    50,    51,    52,    53,    -1,    -1,
      -1,    -1,    -1,   128,    -1,    -1,    -1,   132,    -1,    -1,
      -1,    -1,    -1,    69,    70,    71,     3,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    85,
      -1,    -1,    88,    89,    -1,    -1,    -1,    24,    25,    26,
      27,    28,    29,    30,    31,    32,    33,    34,    35,    36,
      37,    38,    39,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    49,    -1,    -1,    52,    53,    -1,    -1,    -1,
      -1,    -1,   128,    -1,    -1,    -1,   132,    -1,    -1,    -1,
      -1,    -1,    69,    70,    71,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,     3,    85,    -1,
      -1,    88,    89,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   103,    -1,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,   128,    -1,    49,    -1,   132,    52,    53,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    69,    70,    71,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,     3,    85,
      -1,    -1,    88,    89,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,   103,    -1,    24,
      25,    26,    27,    28,    29,    30,    31,    32,    33,    34,
      35,    36,    37,    38,    39,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,   128,    -1,    49,    -1,   132,    52,    53,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    69,    70,    71,     3,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      85,    -1,    -1,    88,    89,    -1,    -1,    -1,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    -1,     4,    -1,    -1,    -1,     8,
       9,    10,    -1,    -1,    -1,    -1,    52,    53,    -1,    -1,
      -1,    -1,    -1,   128,    23,    -1,    -1,   132,    -1,    -1,
      -1,    -1,    -1,    69,    70,    71,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    43,    44,    -1,    46,    -1,    85,
      -1,    -1,    88,    89,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    62,    63,    64,    -1,    66,    67,    68,
      -1,    -1,    -1,    72,    73,    74,    -1,    76,    77,    78,
      -1,    80,    81,    82,    83,    84,    -1,    -1,    -1,    -1,
      -1,    -1,   128,    92,    -1,    -1,   132,    96,    97,    98,
      99,   100,   101,   102,     4,    -1,    -1,    -1,     8,     9,
      10,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    23,    -1,    -1,    -1,   126,    -1,    -1,
      -1,    -1,   131,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    43,    44,    -1,    46,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    59,    -1,    -1,    -1,    -1,
      -1,    -1,    62,    63,    64,    -1,    66,    67,    68,    -1,
      -1,    -1,    72,    73,    74,    -1,    76,    77,    78,    -1,
      80,    81,    82,    83,    84,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    92,    -1,    -1,    -1,    96,    97,    98,    99,
     100,   101,   102,   107,   108,   109,   110,   111,    59,    -1,
      -1,    -1,    -1,    -1,   118,   119,   120,   121,   122,    -1,
     124,   125,    -1,    -1,    -1,    -1,   126,    -1,    -1,    -1,
      -1,   131,    -1,    -1,    -1,   139,   140,   141,   142,   143,
     144,   145,   146,   147,   148,   149,   150,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   107,   108,   109,   110,
     111,    -1,    -1,    -1,    -1,    -1,    -1,   118,   119,   120,
     121,   122,    75,   124,   125,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,    -1,    -1,   139,   140,
     141,   142,   143,   144,   145,   146,   147,   148,   149,   150,
      -1,    -1,    -1,    -1,   107,   108,   109,   110,   111,    -1,
      -1,    -1,    -1,    -1,    -1,   118,   119,   120,   121,   122,
      -1,   124,   125,    -1,    -1,    -1,    -1,    -1,    -1,    -1,
      -1,    -1,    -1,    -1,    -1,    -1,   139,   140,   141,   142,
     143,   144,   145,   146,   147,   148,   149,   150
};

/* YYSTOS[STATE-NUM] -- The symbol kind of the accessing symbol of
   state STATE-NUM.  */
static const yytype_int16 yystos[] =
{
       0,   134,   135,   136,   157,   158,     1,     3,    24,    25,
      26,    27,    28,    29,    30,    31,    32,    33,    34,    35,
      36,    37,    38,    39,    48,    49,    50,    51,    52,    53,
      69,    70,    71,    85,    86,    88,    89,   128,   132,   137,
     216,   265,   266,   286,   287,   289,   290,   291,   292,   296,
     297,   298,   337,   338,   354,   357,   359,     1,   266,     1,
      40,     0,     1,     4,     8,     9,    10,    23,    43,    44,
      57,    62,    63,    64,    65,    66,    67,    68,    76,    77,
      78,    80,    81,    82,    83,    84,    92,    93,    94,    95,
      96,    97,    98,    99,   100,   101,   102,   126,   131,   137,
     138,   159,   160,   161,   163,   164,   165,   166,   169,   170,
     172,   173,   174,   175,   176,   177,   180,   181,   182,   185,
     187,   192,   193,   194,   195,   198,   210,   218,   221,   222,
     223,   224,   225,   231,   232,   239,   242,   253,   254,   260,
     261,   262,    52,    70,    48,   327,   327,    40,    40,    54,
      58,   116,   132,   140,   143,   148,   152,   270,   271,   273,
     275,   276,   277,   278,   279,   281,   357,   155,   103,   353,
     265,   357,     0,    86,   287,   290,   357,    48,   271,    83,
     286,   128,   297,   357,   353,    86,   130,   155,   358,     0,
     263,   264,   266,   133,    40,     6,   131,   363,    40,   366,
       1,   286,   288,   289,   354,   357,   366,    40,   179,    40,
      40,    40,    40,    71,    93,   240,   241,   357,   359,    45,
     354,   357,    40,     4,    45,    40,     4,   363,    40,   191,
     288,   189,   190,   191,    40,    40,   363,    40,    32,    34,
      49,   103,   209,   216,   291,   296,   338,   357,   366,    40,
     140,   143,   273,   275,   278,   279,   357,    86,   200,   216,
     286,   288,   338,   357,    44,   262,   293,    40,   140,   143,
     263,   276,   277,   278,   357,     7,    11,    12,    13,    14,
      15,    16,    17,    18,    19,    20,    21,    22,    40,    45,
      55,    56,    87,    91,   105,   106,   112,   115,   117,   143,
     146,   147,   148,   152,   153,   288,   299,   300,   301,   302,
     312,   314,   320,   323,   324,   325,   326,   357,   363,   364,
      59,   312,   288,     3,    40,    48,   152,   274,   277,   327,
     357,    48,   274,   277,   327,   286,   357,   270,    40,    58,
      40,    48,    58,    48,   140,   143,   148,   274,   277,   327,
     357,   274,   277,   270,   129,   131,   132,   359,   360,   266,
     267,   268,   269,   289,   312,   324,   357,   271,   286,    86,
     155,   271,   359,   132,   360,    41,    42,   137,   138,   300,
     354,   355,   363,   209,   338,     6,    45,   355,   367,   368,
     355,     0,    43,    40,   273,   275,    54,    52,    53,    70,
     339,   340,   354,   354,   355,    13,   186,   263,   263,   357,
     357,    43,   133,    43,    48,    54,   155,   244,    54,    45,
     354,   188,   367,   263,    45,   272,   273,   275,   281,    43,
      42,   355,   356,   167,   168,   363,   263,   357,   131,   236,
     237,   238,   266,   337,   357,   357,   357,   140,   143,   363,
     140,   143,   278,   354,   357,   367,    40,    48,    48,   355,
      40,    48,   140,   143,   357,   129,   286,    40,   199,   273,
     303,   354,    86,    40,   273,    75,   328,   329,   357,    86,
     363,   294,   140,   143,   278,   357,   275,   357,   275,    41,
      41,   140,   143,   275,   357,   129,   312,   323,    40,    48,
     288,   323,    40,    40,    40,   321,   357,   353,   312,   312,
     312,   312,   312,   312,    40,    45,   113,   313,    58,   107,
     108,   109,   110,   111,   118,   119,   120,   121,   122,   124,
     125,   139,   140,   141,   142,   143,   144,   145,   146,   147,
     148,   149,   150,    40,    47,   123,    47,   123,     7,     6,
       7,    59,   278,   279,   281,   357,    40,   278,   357,   274,
     357,    40,    58,   274,   263,    59,   312,   263,    59,   312,
     274,    48,   274,   277,   327,    48,   274,   277,   327,   286,
     129,    48,   140,   143,   274,   277,   278,   280,   286,   354,
     353,   358,   104,    42,    48,   271,   360,   353,   358,     0,
     138,   263,    42,    41,   357,   357,   196,    54,    41,    42,
     270,    40,   299,   357,    41,    54,    42,   184,    42,    41,
      41,    43,    48,    43,   288,    43,   288,   158,   357,   243,
      41,    41,    41,   189,    40,   191,    41,    41,    42,    45,
      41,   140,   143,   103,   104,    42,   270,    40,    60,   129,
      41,   278,   357,    43,   263,    48,    48,   129,   143,   286,
     357,    79,    87,    88,    89,    91,   140,   143,   284,   285,
     286,   342,   346,   347,   348,    54,    75,   217,   286,   263,
     357,   348,   330,    45,    43,    89,   345,   273,     1,   295,
     312,   357,   129,    41,    41,    87,   282,   283,   284,    41,
     286,   129,   273,   276,   278,   286,   357,    41,   104,   140,
     143,   148,   278,   103,    40,   263,    45,   322,    41,   313,
      48,   312,    48,   312,   312,   312,   312,    48,   312,    48,
     312,    48,   312,    48,   312,   312,   312,   312,    48,   312,
      48,   312,    48,   312,    48,   312,    48,   312,    48,   312,
      48,   312,    48,   312,    48,   312,    48,   312,    48,   312,
      48,   312,     3,     3,     3,     3,   357,   129,   263,   274,
     357,    41,   129,   263,    59,   312,    41,    59,    41,    59,
     274,   274,    48,   140,   143,   274,   277,   280,   286,   274,
      48,    48,   274,   143,   143,   274,   277,   278,   353,   269,
     358,   263,   263,     4,    45,   363,    40,   158,   167,   325,
     363,   369,   355,    43,   263,    43,    45,     4,   178,   363,
     355,   363,   369,    41,   266,   273,    45,    43,   272,    46,
      43,   158,   260,   189,    40,    46,   263,   128,   132,   354,
     361,    43,   367,   266,     4,    43,    45,   127,   183,   363,
     365,   236,    91,   344,   238,   263,   171,   286,   273,   363,
     129,    41,   143,    41,    40,    40,   342,    89,    88,    40,
     315,   316,   317,   318,   320,   357,   346,   285,    91,    43,
      45,   123,     1,    58,   211,   299,   290,    43,    45,    41,
      54,    75,   114,   204,   270,    77,   331,   332,   341,   228,
     328,   348,    41,   286,    40,   283,    41,    41,    41,   357,
     273,   276,   129,   312,    48,   312,    41,    41,   286,    41,
     140,   143,    48,   312,   354,    41,    40,    75,   129,   143,
     286,    41,    41,   273,   276,   286,    41,    59,   347,   282,
     274,    48,    48,   274,   274,   274,   274,   143,   263,    46,
      54,    41,   162,    54,    42,   184,   183,   273,   348,    43,
      46,   288,   354,    43,    54,   365,   263,    41,   155,   130,
     155,   362,   103,    41,    46,    40,   104,   315,    92,   233,
      41,   158,   348,    43,   286,    40,   263,   312,   319,   139,
     140,   315,   207,   288,    43,   103,   212,    43,   220,    40,
      54,   123,   346,   348,   349,     1,   312,   205,     1,    42,
      43,    45,   201,    42,    72,    73,    74,   333,   336,     1,
      43,    65,    72,    73,    74,   137,   163,   164,   165,   166,
     169,   170,   174,   177,   180,   182,   185,   187,   192,   193,
     194,   195,   225,   231,   232,   239,   245,   246,   247,   248,
     250,   251,   252,   253,   255,   256,   258,   260,    45,    43,
      45,   123,   312,   129,    41,    41,   286,    41,    41,   312,
     312,   312,    41,    41,    41,    41,    41,   312,   143,   286,
      41,    41,   273,   276,   274,   274,    41,   167,   369,   284,
     245,   363,   369,    41,   348,    43,   273,    43,   191,    41,
     284,   132,   354,   354,   132,   354,   267,     4,    45,   263,
     338,   197,    44,    90,   131,   198,   223,   225,   231,   232,
     234,   235,   250,   252,   260,    43,   284,    61,    43,   263,
      41,    41,   317,   318,   342,   343,   140,   143,   208,   277,
     278,   344,   165,   304,   305,   307,   308,   263,   299,   288,
      54,    75,   350,    43,   206,   202,   332,   291,   335,   357,
     334,    45,    75,    75,    75,   247,    46,   137,   248,   138,
      32,    34,   133,   152,   259,   288,   296,   357,   226,   207,
      41,   312,   312,    41,    41,    43,   284,   270,    46,   184,
      43,   273,   183,    43,    43,   362,   362,   104,    41,   270,
     357,   357,   357,   103,   200,    43,    41,   342,   204,   140,
     143,   277,    40,    45,   213,   304,   137,   309,   310,   354,
      46,    42,   137,   138,    41,    43,   344,   300,   351,   352,
     357,    43,    45,     1,   203,   312,   273,   327,   341,   249,
     229,   288,   359,    75,    40,    43,   245,   343,    43,    43,
     348,    43,    43,   270,    54,    54,   236,   273,   201,   263,
      40,    43,   214,   310,   305,    54,   219,   138,   307,    42,
      43,    45,    43,    43,    42,    48,    40,    45,    41,   348,
     335,   245,    43,   230,   273,    40,   140,   143,   278,    40,
     312,   263,    46,   204,    43,   288,   315,   104,    54,    41,
     215,   304,   306,    43,   273,   307,   307,   352,   204,   327,
      46,   348,   263,    40,    40,    40,   143,   263,    43,    41,
     227,   201,   272,    43,   344,   348,    43,   311,   312,   348,
      48,   201,   204,    41,   263,   263,   263,    40,    41,   349,
     230,    43,   123,   213,   204,   201,   257,   348,    41,    41,
      41,   263,   257,   288,   214,   201,    43,    45,    54,   257,
     257,   257,    41,   344,   299,   257,   213,    43,   214
};

/* YYR1[RULE-NUM] -- Symbol kind of the left-hand side of rule RULE-NUM.  */
static const yytype_int16 yyr1[] =
{
       0,   156,   157,   157,   157,   157,   157,   157,   157,   158,
     158,   158,   158,   159,   159,   159,   159,   159,   159,   159,
     160,   160,   160,   160,   160,   160,   160,   160,   160,   160,
     160,   160,   160,   160,   160,   160,   160,   160,   160,   162,
     161,   163,   164,   165,   165,   165,   165,   165,   166,   166,
     167,   168,   168,   169,   169,   169,   171,   170,   172,   172,
     173,   173,   174,   174,   174,   174,   175,   176,   176,   177,
     177,   178,   178,   179,   179,   180,   180,   180,   181,   181,
     182,   182,   182,   182,   183,   183,   183,   184,   184,   185,
     186,   186,   187,   187,   187,   188,   189,   190,   190,   191,
     191,   191,   192,   193,   194,   195,   195,   195,   195,   196,
     195,   195,   195,   197,   195,   195,   198,   198,   198,   198,
     198,   198,   198,   198,   198,   198,   199,   199,   200,   200,
     200,   200,   201,   202,   201,   201,   201,   203,   203,   204,
     205,   206,   204,   204,   207,   207,   208,   208,   208,   208,
     208,   208,   208,   209,   209,   209,   209,   209,   209,   209,
     209,   209,   209,   210,   210,   210,   211,   212,   212,   213,
     214,   215,   214,   216,   216,   216,   217,   217,   218,   219,
     220,   221,   221,   222,   223,   224,   224,   224,   224,   224,
     224,   226,   227,   225,   228,   229,   225,   230,   230,   231,
     233,   232,   232,   232,   232,   232,   232,   232,   234,   234,
     234,   234,   234,   234,   234,   234,   235,   236,   236,   237,
     237,   238,   238,   238,   238,   239,   239,   239,   239,   239,
     239,   240,   241,   243,   242,   244,   242,   242,   245,   245,
     245,   245,   245,   246,   246,   247,   247,   247,   247,   247,
     247,   247,   247,   247,   247,   247,   247,   247,   247,   247,
     247,   247,   247,   247,   248,   248,   248,   249,   248,   250,
     251,   252,   252,   252,   252,   252,   253,   254,   255,   255,
     255,   256,   256,   256,   256,   256,   256,   256,   256,   256,
     256,   257,   257,   257,   258,   259,   259,   259,   259,   260,
     260,   261,   261,   262,   262,   262,   262,   262,   262,   262,
     262,   262,   263,   264,   264,   264,   264,   264,   264,   264,
     265,   265,   265,   265,   265,   265,   266,   266,   267,   267,
     268,   268,   269,   269,   269,   270,   270,   270,   270,   270,
     270,   271,   271,   271,   271,   272,   272,   272,   272,   273,
     273,   273,   273,   273,   273,   273,   273,   273,   273,   273,
     273,   273,   273,   273,   273,   273,   273,   273,   273,   273,
     273,   273,   273,   274,   274,   274,   274,   274,   274,   274,
     274,   274,   274,   274,   275,   275,   275,   275,   275,   275,
     275,   275,   275,   275,   275,   275,   275,   275,   276,   276,
     276,   276,   276,   276,   276,   276,   276,   276,   276,   276,
     276,   276,   276,   277,   277,   277,   277,   277,   277,   277,
     277,   277,   278,   278,   278,   278,   279,   279,   280,   280,
     280,   280,   280,   281,   281,   281,   281,   281,   281,   281,
     281,   282,   282,   282,   283,   283,   284,   284,   284,   285,
     285,   286,   286,   287,   287,   287,   288,   289,   289,   289,
     289,   289,   289,   290,   290,   290,   290,   290,   290,   290,
     291,   291,   291,   293,   294,   292,   295,   295,   296,   297,
     297,   298,   298,   298,   298,   298,   298,   298,   298,   298,
     298,   298,   298,   298,   298,   299,   299,   300,   300,   301,
     302,   303,   303,   304,   304,   305,   305,   306,   306,   307,
     307,   307,   307,   307,   307,   307,   308,   309,   309,   310,
     310,   311,   312,   312,   313,   313,   314,   314,   314,   314,
     314,   314,   314,   314,   314,   314,   315,   316,   316,   317,
     317,   318,   319,   318,   318,   320,   321,   321,   322,   323,
     323,   323,   323,   323,   323,   323,   323,   323,   323,   323,
     324,   324,   324,   324,   324,   324,   324,   324,   324,   324,
     324,   324,   325,   325,   325,   325,   325,   325,   325,   325,
     325,   325,   326,   326,   326,   326,   326,   326,   326,   326,
     326,   326,   326,   326,   326,   326,   326,   326,   326,   326,
     326,   326,   326,   326,   326,   326,   326,   326,   326,   326,
     326,   326,   326,   326,   326,   326,   326,   326,   326,   326,
     326,   326,   326,   326,   326,   326,   326,   326,   326,   326,
     326,   326,   327,   327,   328,   330,   329,   329,   331,   331,
     333,   332,   334,   332,   335,   335,   336,   336,   336,   337,
     337,   338,   338,   338,   339,   339,   339,   340,   340,   341,
     341,   342,   342,   342,   342,   343,   343,   344,   344,   345,
     345,   346,   346,   346,   346,   346,   346,   347,   347,   347,
     348,   348,   348,   348,   349,   349,   349,   349,   349,   349,
     350,   350,   351,   351,   351,   351,   352,   352,   353,   354,
     354,   354,   355,   355,   355,   356,   356,   357,   357,   357,
     357,   357,   357,   357,   357,   358,   358,   358,   358,   358,
     359,   359,   360,   360,   360,   361,   361,   361,   361,   361,
     361,   362,   362,   362,   362,   363,   363,   364,   364,   364,
     364,   365,   365,   365,   366,   366,   367,   368,   368,   368,
     368,   368,   368,   369,   369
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
       5,     6,     5,     6,     6,     6,     1,     6,     1,     2,
       2,     3,     1,     0,     6,     1,     1,     2,     1,     1,
       0,     0,     4,     2,     1,     2,     1,     2,     2,     1,
       1,     1,     2,     1,     1,     1,     2,     1,     2,     2,
       3,     3,     1,    13,    16,     9,     1,     1,     0,     1,
       1,     0,     3,     1,     2,     2,     2,     0,     5,     0,
       0,    10,    13,     6,     9,     1,     1,     1,     1,     1,
       1,     0,     0,    11,     0,     0,     9,     1,     4,     4,
       0,     7,     3,     7,     8,     4,     8,     9,     1,     1,
       1,     1,     1,     1,     1,     1,     5,     1,     0,     1,
       3,     2,     7,     6,     1,     3,     3,     4,     4,     5,
       4,     3,     2,     0,     6,     0,     5,     5,     1,     2,
       0,     1,     1,     1,     2,     1,     1,     1,     1,     1,
       1,     1,     1,     3,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     2,     2,     0,     5,     6,
       7,     8,     8,     8,     9,     7,     5,     2,     2,     2,
       2,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     2,     4,     2,     5,     1,     1,     1,     1,     1,
       0,     1,     2,     1,     2,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     2,     2,     3,     4,     4,     0,
       2,     2,     3,     3,     4,     1,     1,     2,     1,     0,
       1,     3,     1,     1,     2,     2,     2,     3,     3,     2,
       0,     2,     2,     1,     5,     1,     1,     5,     0,     2,
       3,     3,     1,     2,     2,     2,     3,     4,     4,     5,
       5,     4,     3,     4,     4,     3,     3,     4,     5,     6,
       6,     5,     5,     1,     2,     3,     4,     5,     6,     5,
       6,     3,     4,     4,     1,     2,     4,     5,     4,     4,
       5,     6,     5,     6,     3,     4,     4,     5,     2,     2,
       3,     3,     3,     3,     1,     2,     2,     2,     2,     2,
       3,     3,     4,     3,     4,     2,     3,     3,     4,     5,
       3,     4,     3,     2,     2,     1,     3,     4,     1,     2,
       2,     2,     3,     1,     2,     3,     4,     3,     4,     1,
       2,     1,     1,     2,     1,     4,     1,     2,     1,     1,
       1,     1,     2,     1,     1,     1,     1,     2,     1,     2,
       2,     3,     2,     1,     1,     1,     2,     1,     2,     1,
       1,     4,     5,     0,     0,     5,     2,     1,     1,     1,
       2,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     0,     1,     2,     1,     0,     1,     0,     1,
       2,     2,     3,     4,     4,     1,     3,     1,     2,     1,
       4,     1,     1,     1,     1,     1,     3,     3,     3,     3,
       2,     1,     3,     4,     2,     2,     1,     1,     3,     1,
       3,     1,     0,     2,     1,     3,     3,     0,     1,     1,
       1,     1,     1,     1,     1,     2,     2,     2,     5,     2,
       1,     1,     1,     3,     4,     5,     5,     5,     6,     6,
       2,     2,     1,     1,     1,     1,     1,     1,     1,     1,
       1,     1,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       5,     5,     3,     3,     3,     3,     3,     3,     3,     3,
       3,     3,     3,     3,     3,     3,     3,     3,     3,     3,
       5,     5,     3,     3,     3,     3,     3,     5,     2,     2,
       2,     2,     1,     0,     1,     0,     3,     0,     1,     3,
       0,     4,     0,     6,     1,     1,     1,     1,     1,     2,
       2,     1,     1,     1,     1,     1,     1,     1,     0,     1,
       0,     1,     1,     2,     2,     1,     0,     2,     0,     1,
       0,     4,     1,     1,     5,     2,     4,     1,     1,     2,
       1,     3,     2,     0,     3,     3,     4,     4,     3,     4,
       2,     0,     1,     3,     2,     4,     2,     2,     3,     1,
       1,     1,     1,     1,     1,     1,     0,     2,     4,     1,
       3,     1,     2,     3,     4,     3,     2,     2,     3,     2,
       1,     2,     1,     2,     3,     2,     4,     1,     3,     1,
       3,     3,     2,     2,     2,     2,     1,     2,     2,     2,
       1,     1,     1,     1,     3,     0,     1,     3,     5,     1,
       3,     3,     5,     1,     1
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
#line 3646 "CParse/parser.y"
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
#line 7689 "CParse/parser.c"
    break;

  case 3: /* program: PARSETYPE parm END  */
#line 3658 "CParse/parser.y"
                                    {
                 top = Copy(Getattr((yyvsp[-1].p),"type"));
		 Delete((yyvsp[-1].p));
               }
#line 7698 "CParse/parser.c"
    break;

  case 4: /* program: PARSETYPE error  */
#line 3662 "CParse/parser.y"
                                 {
                 top = 0;
               }
#line 7706 "CParse/parser.c"
    break;

  case 5: /* program: PARSEPARM parm END  */
#line 3665 "CParse/parser.y"
                                    {
                 top = (yyvsp[-1].p);
               }
#line 7714 "CParse/parser.c"
    break;

  case 6: /* program: PARSEPARM error  */
#line 3668 "CParse/parser.y"
                                 {
                 top = 0;
               }
#line 7722 "CParse/parser.c"
    break;

  case 7: /* program: PARSEPARMS LPAREN parms RPAREN END  */
#line 3671 "CParse/parser.y"
                                                    {
                 top = (yyvsp[-2].pl);
               }
#line 7730 "CParse/parser.c"
    break;

  case 8: /* program: PARSEPARMS error  */
#line 3674 "CParse/parser.y"
                                  {
                 top = 0;
               }
#line 7738 "CParse/parser.c"
    break;

  case 9: /* interface: interface declaration  */
#line 3679 "CParse/parser.y"
                                           {  
                   /* add declaration to end of linked list (the declaration isn't always a single declaration, sometimes it is a linked list itself) */
                   if (currentDeclComment != NULL) {
		     set_comment((yyvsp[0].node), currentDeclComment);
		     currentDeclComment = NULL;
                   }                                      
                   appendChild((yyvsp[-1].node),(yyvsp[0].node));
                   (yyval.node) = (yyvsp[-1].node);
               }
#line 7752 "CParse/parser.c"
    break;

  case 10: /* interface: interface DOXYGENSTRING  */
#line 3688 "CParse/parser.y"
                                             {
		   Delete(currentDeclComment);
                   currentDeclComment = (yyvsp[0].str); 
                   (yyval.node) = (yyvsp[-1].node);
               }
#line 7762 "CParse/parser.c"
    break;

  case 11: /* interface: interface DOXYGENPOSTSTRING  */
#line 3693 "CParse/parser.y"
                                                 {
                   Node *node = lastChild((yyvsp[-1].node));
                   if (node) {
                     set_comment(node, (yyvsp[0].str));
		   } else {
		     Delete((yyvsp[0].str));
		   }
                   (yyval.node) = (yyvsp[-1].node);
               }
#line 7776 "CParse/parser.c"
    break;

  case 12: /* interface: %empty  */
#line 3702 "CParse/parser.y"
                        {
                   (yyval.node) = new_node("top");
               }
#line 7784 "CParse/parser.c"
    break;

  case 16: /* declaration: SEMI  */
#line 3710 "CParse/parser.y"
                      { (yyval.node) = 0; }
#line 7790 "CParse/parser.c"
    break;

  case 17: /* declaration: error  */
#line 3711 "CParse/parser.y"
                       {
		  if (cparse_unknown_directive) {
		      Swig_error(cparse_file, cparse_line, "Unknown directive '%s'.\n", cparse_unknown_directive);
		  } else {
		      Swig_error(cparse_file, cparse_line, "Syntax error in input(1).\n");
		  }
		  Exit(EXIT_FAILURE);
               }
#line 7803 "CParse/parser.c"
    break;

  case 18: /* declaration: c_constructor_decl  */
#line 3720 "CParse/parser.y"
                                    { 
                  if ((yyval.node)) {
   		      add_symbols((yyval.node));
                  }
                  (yyval.node) = (yyvsp[0].node); 
	       }
#line 7814 "CParse/parser.c"
    break;

  case 19: /* declaration: error CONVERSIONOPERATOR  */
#line 3736 "CParse/parser.y"
                                          {
                  (yyval.node) = 0;
		  Delete((yyvsp[0].str));
                  skip_decl();
               }
#line 7824 "CParse/parser.c"
    break;

  case 39: /* $@1: %empty  */
#line 3772 "CParse/parser.y"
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
#line 7870 "CParse/parser.c"
    break;

  case 40: /* extend_directive: EXTEND options classkeyopt idcolon LBRACE $@1 cpp_members RBRACE  */
#line 3812 "CParse/parser.y"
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
#line 7912 "CParse/parser.c"
    break;

  case 41: /* apply_directive: APPLY typemap_parm LBRACE tm_list RBRACE  */
#line 3855 "CParse/parser.y"
                                                           {
                    (yyval.node) = new_node("apply");
                    Setattr((yyval.node),"pattern",Getattr((yyvsp[-3].p),"pattern"));
		    appendChild((yyval.node),(yyvsp[-1].p));
               }
#line 7922 "CParse/parser.c"
    break;

  case 42: /* clear_directive: CLEAR tm_list SEMI  */
#line 3865 "CParse/parser.y"
                                     {
		 (yyval.node) = new_node("clear");
		 appendChild((yyval.node),(yyvsp[-1].p));
               }
#line 7931 "CParse/parser.c"
    break;

  case 43: /* constant_directive: CONSTANT identifier EQUAL definetype SEMI  */
#line 3879 "CParse/parser.y"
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
#line 7966 "CParse/parser.c"
    break;

  case 44: /* constant_directive: CONSTANT type declarator def_args SEMI  */
#line 3909 "CParse/parser.y"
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
#line 7994 "CParse/parser.c"
    break;

  case 45: /* constant_directive: CONSTANT type direct_declarator LPAREN parms RPAREN cv_ref_qualifier def_args SEMI  */
#line 3934 "CParse/parser.y"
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
#line 8017 "CParse/parser.c"
    break;

  case 46: /* constant_directive: CONSTANT error SEMI  */
#line 3952 "CParse/parser.y"
                                     {
		 Swig_warning(WARN_PARSE_BAD_VALUE,cparse_file,cparse_line,"Bad constant value (ignored).\n");
		 (yyval.node) = 0;
	       }
#line 8026 "CParse/parser.c"
    break;

  case 47: /* constant_directive: CONSTANT error END  */
#line 3956 "CParse/parser.y"
                                    {
		 Swig_error(cparse_file,cparse_line,"Missing semicolon (';') after %%constant.\n");
		 Exit(EXIT_FAILURE);
	       }
#line 8035 "CParse/parser.c"
    break;

  case 48: /* echo_directive: ECHO HBLOCK  */
#line 3967 "CParse/parser.y"
                             {
		 char temp[64];
		 Replace((yyvsp[0].str),"$file",cparse_file, DOH_REPLACE_ANY);
		 snprintf(temp, sizeof(temp),"%d", cparse_line);
		 Replace((yyvsp[0].str),"$line",temp,DOH_REPLACE_ANY);
		 Printf(stderr,"%s\n", (yyvsp[0].str));
		 Delete((yyvsp[0].str));
                 (yyval.node) = 0;
	       }
#line 8049 "CParse/parser.c"
    break;

  case 49: /* echo_directive: ECHO string  */
#line 3976 "CParse/parser.y"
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
#line 8064 "CParse/parser.c"
    break;

  case 50: /* stringtype: string LBRACE parm RBRACE  */
#line 3989 "CParse/parser.y"
                                          {		 
                 (yyval.node) = NewHash();
                 Setattr((yyval.node),"value",(yyvsp[-3].str));
		 Setattr((yyval.node),"type",Getattr((yyvsp[-1].p),"type"));
               }
#line 8074 "CParse/parser.c"
    break;

  case 51: /* fname: string  */
#line 3996 "CParse/parser.y"
                       {
                 (yyval.node) = NewHash();
                 Setattr((yyval.node),"value",(yyvsp[0].str));
              }
#line 8083 "CParse/parser.c"
    break;

  case 53: /* fragment_directive: FRAGMENT LPAREN fname COMMA kwargs RPAREN HBLOCK  */
#line 4011 "CParse/parser.y"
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
#line 8098 "CParse/parser.c"
    break;

  case 54: /* fragment_directive: FRAGMENT LPAREN fname COMMA kwargs RPAREN LBRACE  */
#line 4021 "CParse/parser.y"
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
#line 8118 "CParse/parser.c"
    break;

  case 55: /* fragment_directive: FRAGMENT LPAREN fname RPAREN SEMI  */
#line 4036 "CParse/parser.y"
                                                     {
		   (yyval.node) = new_node("fragment");
		   Setattr((yyval.node),"value",Getattr((yyvsp[-2].node),"value"));
		   Setattr((yyval.node),"type",Getattr((yyvsp[-2].node),"type"));
		   Setattr((yyval.node),"emitonly","1");
		 }
#line 8129 "CParse/parser.c"
    break;

  case 56: /* @2: %empty  */
#line 4049 "CParse/parser.y"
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
#line 8144 "CParse/parser.c"
    break;

  case 57: /* include_directive: includetype options string BEGINFILE @2 interface ENDOFFILE  */
#line 4058 "CParse/parser.y"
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
#line 8199 "CParse/parser.c"
    break;

  case 58: /* includetype: INCLUDE  */
#line 4110 "CParse/parser.y"
                         { (yyval.includetype) = INCLUDE_INCLUDE; }
#line 8205 "CParse/parser.c"
    break;

  case 59: /* includetype: IMPORT  */
#line 4111 "CParse/parser.y"
                         { (yyval.includetype) = INCLUDE_IMPORT; ++import_mode;}
#line 8211 "CParse/parser.c"
    break;

  case 60: /* inline_directive: INLINE HBLOCK  */
#line 4118 "CParse/parser.y"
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
#line 8234 "CParse/parser.c"
    break;

  case 61: /* inline_directive: INLINE LBRACE  */
#line 4136 "CParse/parser.y"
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
#line 8261 "CParse/parser.c"
    break;

  case 62: /* insert_directive: HBLOCK  */
#line 4170 "CParse/parser.y"
                          {
                 (yyval.node) = new_node("insert");
		 Setattr((yyval.node),"code",(yyvsp[0].str));
		 Delete((yyvsp[0].str));
	       }
#line 8271 "CParse/parser.c"
    break;

  case 63: /* insert_directive: INSERT LPAREN idstring RPAREN string  */
#line 4175 "CParse/parser.y"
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
#line 8286 "CParse/parser.c"
    break;

  case 64: /* insert_directive: INSERT LPAREN idstring RPAREN HBLOCK  */
#line 4185 "CParse/parser.y"
                                                      {
		 (yyval.node) = new_node("insert");
		 Setattr((yyval.node),"section",(yyvsp[-2].id));
		 Setattr((yyval.node),"code",(yyvsp[0].str));
		 Delete((yyvsp[0].str));
               }
#line 8297 "CParse/parser.c"
    break;

  case 65: /* insert_directive: INSERT LPAREN idstring RPAREN LBRACE  */
#line 4191 "CParse/parser.y"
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
#line 8313 "CParse/parser.c"
    break;

  case 66: /* module_directive: MODULE options idstring  */
#line 4209 "CParse/parser.y"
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
#line 8354 "CParse/parser.c"
    break;

  case 67: /* native_directive: NATIVE LPAREN identifier RPAREN storage_class identifier SEMI  */
#line 4252 "CParse/parser.y"
                                                                                                  {
                 (yyval.node) = new_node("native");
		 Setattr((yyval.node),"name",(yyvsp[-4].id));
		 Setattr((yyval.node),"wrap:name",(yyvsp[-1].id));
		 Delete((yyvsp[-2].str));
	         add_symbols((yyval.node));
	       }
#line 8366 "CParse/parser.c"
    break;

  case 68: /* native_directive: NATIVE LPAREN identifier RPAREN storage_class type declarator SEMI  */
#line 4259 "CParse/parser.y"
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
#line 8389 "CParse/parser.c"
    break;

  case 69: /* pragma_directive: PRAGMA pragma_lang identifier EQUAL pragma_arg  */
#line 4286 "CParse/parser.y"
                                                                  {
                 (yyval.node) = new_node("pragma");
		 Setattr((yyval.node),"lang",(yyvsp[-3].id));
		 Setattr((yyval.node),"name",(yyvsp[-2].id));
		 Setattr((yyval.node),"value",(yyvsp[0].str));
	       }
#line 8400 "CParse/parser.c"
    break;

  case 70: /* pragma_directive: PRAGMA pragma_lang identifier  */
#line 4292 "CParse/parser.y"
                                              {
		(yyval.node) = new_node("pragma");
		Setattr((yyval.node),"lang",(yyvsp[-1].id));
		Setattr((yyval.node),"name",(yyvsp[0].id));
	      }
#line 8410 "CParse/parser.c"
    break;

  case 73: /* pragma_lang: LPAREN identifier RPAREN  */
#line 4303 "CParse/parser.y"
                                         { (yyval.id) = (yyvsp[-1].id); }
#line 8416 "CParse/parser.c"
    break;

  case 74: /* pragma_lang: %empty  */
#line 4304 "CParse/parser.y"
                       { (yyval.id) = "swig"; }
#line 8422 "CParse/parser.c"
    break;

  case 75: /* rename_directive: rename_namewarn declarator idstring SEMI  */
#line 4311 "CParse/parser.y"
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
#line 8473 "CParse/parser.c"
    break;

  case 76: /* rename_directive: rename_namewarn LPAREN kwargs RPAREN declarator cpp_const SEMI  */
#line 4357 "CParse/parser.y"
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
#line 8524 "CParse/parser.c"
    break;

  case 77: /* rename_directive: rename_namewarn LPAREN kwargs RPAREN string SEMI  */
#line 4403 "CParse/parser.y"
                                                                 {
		if ((yyvsp[-5].intvalue)) {
		  Swig_name_rename_add(Namespaceprefix,(yyvsp[-1].str),0,(yyvsp[-3].node),0);
		} else {
		  Swig_name_namewarn_add(Namespaceprefix,(yyvsp[-1].str),0,(yyvsp[-3].node));
		}
		(yyval.node) = 0;
		scanner_clear_rename();
              }
#line 8538 "CParse/parser.c"
    break;

  case 78: /* rename_namewarn: RENAME  */
#line 4414 "CParse/parser.y"
                         {
		    (yyval.intvalue) = 1;
                }
#line 8546 "CParse/parser.c"
    break;

  case 79: /* rename_namewarn: NAMEWARN  */
#line 4417 "CParse/parser.y"
                           {
                    (yyval.intvalue) = 0;
                }
#line 8554 "CParse/parser.c"
    break;

  case 80: /* feature_directive: FEATURE LPAREN idstring featattr RPAREN declarator cpp_const stringbracesemi  */
#line 4444 "CParse/parser.y"
                                                                                                 {
                    String *val = (yyvsp[0].str) ? NewString((yyvsp[0].str)) : NewString("1");
                    new_feature((yyvsp[-5].id), val, (yyvsp[-4].node), (yyvsp[-2].decl).id, (yyvsp[-2].decl).type, (yyvsp[-2].decl).parms, (yyvsp[-1].dtype).qualifier);
                    (yyval.node) = 0;
                    scanner_clear_rename();
                  }
#line 8565 "CParse/parser.c"
    break;

  case 81: /* feature_directive: FEATURE LPAREN idstring COMMA stringnum featattr RPAREN declarator cpp_const SEMI  */
#line 4450 "CParse/parser.y"
                                                                                                      {
                    String *val = Len((yyvsp[-5].str)) ? (yyvsp[-5].str) : 0;
                    new_feature((yyvsp[-7].id), val, (yyvsp[-4].node), (yyvsp[-2].decl).id, (yyvsp[-2].decl).type, (yyvsp[-2].decl).parms, (yyvsp[-1].dtype).qualifier);
                    (yyval.node) = 0;
                    scanner_clear_rename();
                  }
#line 8576 "CParse/parser.c"
    break;

  case 82: /* feature_directive: FEATURE LPAREN idstring featattr RPAREN stringbracesemi  */
#line 4458 "CParse/parser.y"
                                                                            {
                    String *val = (yyvsp[0].str) ? NewString((yyvsp[0].str)) : NewString("1");
                    new_feature((yyvsp[-3].id), val, (yyvsp[-2].node), 0, 0, 0, 0);
                    (yyval.node) = 0;
                    scanner_clear_rename();
                  }
#line 8587 "CParse/parser.c"
    break;

  case 83: /* feature_directive: FEATURE LPAREN idstring COMMA stringnum featattr RPAREN SEMI  */
#line 4464 "CParse/parser.y"
                                                                                 {
                    String *val = Len((yyvsp[-3].str)) ? (yyvsp[-3].str) : 0;
                    new_feature((yyvsp[-5].id), val, (yyvsp[-2].node), 0, 0, 0, 0);
                    (yyval.node) = 0;
                    scanner_clear_rename();
                  }
#line 8598 "CParse/parser.c"
    break;

  case 85: /* stringbracesemi: SEMI  */
#line 4473 "CParse/parser.y"
                       { (yyval.str) = 0; }
#line 8604 "CParse/parser.c"
    break;

  case 86: /* stringbracesemi: PARMS LPAREN parms RPAREN SEMI  */
#line 4474 "CParse/parser.y"
                                                 { (yyval.str) = (yyvsp[-2].pl); }
#line 8610 "CParse/parser.c"
    break;

  case 87: /* featattr: COMMA idstring EQUAL stringnum featattr  */
#line 4477 "CParse/parser.y"
                                                              {
		  (yyval.node) = NewHash();
		  Setattr((yyval.node),"name",(yyvsp[-3].id));
		  Setattr((yyval.node),"value",(yyvsp[-1].str));
		  if ((yyvsp[0].node)) set_nextSibling((yyval.node), (yyvsp[0].node));
		}
#line 8621 "CParse/parser.c"
    break;

  case 88: /* featattr: %empty  */
#line 4483 "CParse/parser.y"
                         {
		  (yyval.node) = 0;
		}
#line 8629 "CParse/parser.c"
    break;

  case 89: /* varargs_directive: VARARGS LPAREN varargs_parms RPAREN declarator cpp_const SEMI  */
#line 4490 "CParse/parser.y"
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
#line 8669 "CParse/parser.c"
    break;

  case 91: /* varargs_parms: NUM_INT COMMA parm  */
#line 4527 "CParse/parser.y"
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
#line 8698 "CParse/parser.c"
    break;

  case 92: /* typemap_directive: TYPEMAP LPAREN typemap_type RPAREN tm_list stringbrace  */
#line 4561 "CParse/parser.y"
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
#line 8722 "CParse/parser.c"
    break;

  case 93: /* typemap_directive: TYPEMAP LPAREN typemap_type RPAREN tm_list SEMI  */
#line 4580 "CParse/parser.y"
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
#line 8737 "CParse/parser.c"
    break;

  case 94: /* typemap_directive: TYPEMAP LPAREN typemap_type RPAREN tm_list EQUAL typemap_parm SEMI  */
#line 4590 "CParse/parser.y"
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
#line 8753 "CParse/parser.c"
    break;

  case 95: /* typemap_type: kwargs  */
#line 4605 "CParse/parser.y"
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
#line 8778 "CParse/parser.c"
    break;

  case 96: /* tm_list: tm_list_builder  */
#line 4627 "CParse/parser.y"
                                 {
		 (yyval.p) = (yyvsp[0].pbuilder).parms;
	       }
#line 8786 "CParse/parser.c"
    break;

  case 97: /* tm_list_builder: typemap_parm  */
#line 4632 "CParse/parser.y"
                              {
                 (yyval.pbuilder).parms = (yyval.pbuilder).last = (yyvsp[0].p);
	       }
#line 8794 "CParse/parser.c"
    break;

  case 98: /* tm_list_builder: tm_list_builder COMMA typemap_parm  */
#line 4635 "CParse/parser.y"
                                                        {
		 // Build a linked list in the order specified, but avoiding
		 // a right recursion rule because "Right recursion uses up
		 // space on the Bison stack in proportion to the number of
		 // elements in the sequence".
		 set_nextSibling((yyvsp[-2].pbuilder).last, (yyvsp[0].p));
		 (yyval.pbuilder).parms = (yyvsp[-2].pbuilder).parms;
		 (yyval.pbuilder).last = (yyvsp[0].p);
	       }
#line 8808 "CParse/parser.c"
    break;

  case 99: /* typemap_parm: type plain_declarator  */
#line 4646 "CParse/parser.y"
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
#line 8824 "CParse/parser.c"
    break;

  case 100: /* typemap_parm: LPAREN parms RPAREN  */
#line 4657 "CParse/parser.y"
                                     {
                  (yyval.p) = new_node("typemapitem");
		  Setattr((yyval.p),"pattern",(yyvsp[-1].pl));
		  /*		  Setattr($$,"multitype",$parms); */
               }
#line 8834 "CParse/parser.c"
    break;

  case 101: /* typemap_parm: LPAREN parms RPAREN LPAREN parms RPAREN  */
#line 4662 "CParse/parser.y"
                                                                      {
		 (yyval.p) = new_node("typemapitem");
		 Setattr((yyval.p),"pattern", (yyvsp[-4].pl));
		 /*                 Setattr($$,"multitype",$in); */
		 Setattr((yyval.p),"parms",(yyvsp[-1].pl));
               }
#line 8845 "CParse/parser.c"
    break;

  case 102: /* types_directive: TYPES LPAREN parms RPAREN stringbracesemi  */
#line 4675 "CParse/parser.y"
                                                            {
                   (yyval.node) = new_node("types");
		   Setattr((yyval.node),"parms",(yyvsp[-2].pl));
                   if ((yyvsp[0].str))
		     Setattr((yyval.node),"convcode",NewString((yyvsp[0].str)));
               }
#line 8856 "CParse/parser.c"
    break;

  case 103: /* template_directive: SWIGTEMPLATE LPAREN idstringopt RPAREN idcolonnt LESSTHAN valparms GREATERTHAN SEMI  */
#line 4687 "CParse/parser.y"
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
#line 9143 "CParse/parser.c"
    break;

  case 104: /* warn_directive: WARN string  */
#line 4975 "CParse/parser.y"
                             {
		  Swig_warning(0,cparse_file, cparse_line,"%s\n", (yyvsp[0].str));
		  (yyval.node) = 0;
               }
#line 9152 "CParse/parser.c"
    break;

  case 105: /* c_declaration: c_decl  */
#line 4985 "CParse/parser.y"
                         {
                    (yyval.node) = (yyvsp[0].node); 
                    if ((yyval.node)) {
   		      add_symbols((yyval.node));
                      default_arguments((yyval.node));
   	            }
                }
#line 9164 "CParse/parser.c"
    break;

  case 109: /* $@3: %empty  */
#line 4998 "CParse/parser.y"
                                       {
		  if (Strcmp((yyvsp[-1].str),"C") == 0) {
		    cparse_externc = 1;
		  }
		}
#line 9174 "CParse/parser.c"
    break;

  case 110: /* c_declaration: EXTERN string LBRACE $@3 interface RBRACE  */
#line 5002 "CParse/parser.y"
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
#line 9218 "CParse/parser.c"
    break;

  case 111: /* c_declaration: cpp_lambda_decl  */
#line 5041 "CParse/parser.y"
                                  {
		  (yyval.node) = (yyvsp[0].node);
		  SWIG_WARN_NODE_BEGIN((yyval.node));
		  Swig_warning(WARN_CPP11_LAMBDA, cparse_file, cparse_line, "Lambda expressions and closures are not fully supported yet.\n");
		  SWIG_WARN_NODE_END((yyval.node));
		}
#line 9229 "CParse/parser.c"
    break;

  case 112: /* c_declaration: USING idcolon EQUAL type plain_declarator SEMI  */
#line 5047 "CParse/parser.y"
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
#line 9253 "CParse/parser.c"
    break;

  case 113: /* $@4: %empty  */
#line 5066 "CParse/parser.y"
                                                                                         {
		  template_parameters = (yyvsp[-3].tparms);     /* swig4ada: as in 'cpp_template_decl'. */
		}
#line 9261 "CParse/parser.c"
    break;

  case 114: /* c_declaration: TEMPLATE LESSTHAN template_parms GREATERTHAN requires_clause_opt USING $@4 idcolon EQUAL type plain_declarator SEMI  */
#line 5068 "CParse/parser.y"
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
#line 9286 "CParse/parser.c"
    break;

  case 116: /* c_decl: storage_class type declarator cpp_const initializer c_decl_tail  */
#line 5095 "CParse/parser.y"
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
#line 9391 "CParse/parser.c"
    break;

  case 117: /* c_decl: storage_class type declarator cpp_const EQUAL error SEMI  */
#line 5195 "CParse/parser.y"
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
#line 9442 "CParse/parser.c"
    break;

  case 118: /* c_decl: storage_class idcolon AUTO declarator cpp_const ARROW cpp_trailing_rettype virt_specifier_seq_opt initializer c_decl_tail  */
#line 5246 "CParse/parser.y"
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
#line 9509 "CParse/parser.c"
    break;

  case 119: /* c_decl: storage_class auto_type auto_declarator cpp_const ARROW cpp_trailing_rettype virt_specifier_seq_opt initializer c_decl_tail  */
#line 5310 "CParse/parser.y"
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
#line 9574 "CParse/parser.c"
    break;

  case 120: /* c_decl: storage_class auto_type auto_declarator cpp_const LBRACE  */
#line 5377 "CParse/parser.y"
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
#line 9620 "CParse/parser.c"
    break;

  case 121: /* c_decl: storage_class idcolon AUTO declarator cpp_const LBRACE  */
#line 5423 "CParse/parser.y"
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
#line 9668 "CParse/parser.c"
    break;

  case 122: /* c_decl: storage_class auto_type auto_declarator cpp_const SEMI  */
#line 5470 "CParse/parser.y"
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
#line 9712 "CParse/parser.c"
    break;

  case 123: /* c_decl: storage_class idcolon AUTO declarator cpp_const SEMI  */
#line 5512 "CParse/parser.y"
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
#line 9758 "CParse/parser.c"
    break;

  case 124: /* c_decl: storage_class auto_type declarator EQUAL definetype SEMI  */
#line 5554 "CParse/parser.y"
                                                                      {
	      (yyval.node) = new_auto_variable((yyvsp[-5].str), (yyvsp[-4].str), &(yyvsp[-3].decl), &(yyvsp[-1].dtype));
	      Delete((yyvsp[-5].str));
	   }
#line 9767 "CParse/parser.c"
    break;

  case 125: /* c_decl: storage_class auto_type declarator EQUAL error SEMI  */
#line 5559 "CParse/parser.y"
                                                                 {
	      (yyval.node) = new_auto_variable((yyvsp[-5].str), (yyvsp[-4].str), &(yyvsp[-3].decl), NULL);
	      Delete((yyvsp[-5].str));
	   }
#line 9776 "CParse/parser.c"
    break;

  case 127: /* auto_declarator: LPAREN idcolon RPAREN LPAREN parms RPAREN  */
#line 5571 "CParse/parser.y"
                                                           {
		 (yyval.decl) = default_decl;
		 (yyval.decl).id = Char((yyvsp[-4].str));
		 (yyval.decl).type = NewStringEmpty();
		 SwigType_add_function((yyval.decl).type, (yyvsp[-1].pl));
		 (yyval.decl).parms = (yyvsp[-1].pl);
		 (yyval.decl).have_parms = 1;
	       }
#line 9789 "CParse/parser.c"
    break;

  case 128: /* auto_type: AUTO  */
#line 5581 "CParse/parser.y"
                      { (yyval.str) = NewStringEmpty(); }
#line 9795 "CParse/parser.c"
    break;

  case 129: /* auto_type: type_qualifier AUTO  */
#line 5582 "CParse/parser.y"
                                     { (yyval.str) = (yyvsp[-1].str); }
#line 9801 "CParse/parser.c"
    break;

  case 130: /* auto_type: AUTO type_qualifier  */
#line 5583 "CParse/parser.y"
                                     { (yyval.str) = (yyvsp[0].str); }
#line 9807 "CParse/parser.c"
    break;

  case 131: /* auto_type: type_qualifier AUTO type_qualifier  */
#line 5584 "CParse/parser.y"
                                                                   {
		  (yyval.str) = (yyvsp[-2].str);
		  Append((yyval.str), (yyvsp[0].str));
	       }
#line 9816 "CParse/parser.c"
    break;

  case 132: /* c_decl_tail: SEMI  */
#line 5592 "CParse/parser.y"
                      { 
                   (yyval.node) = 0;
                   Clear(scanner_ccode); 
               }
#line 9825 "CParse/parser.c"
    break;

  case 133: /* $@5: %empty  */
#line 5596 "CParse/parser.y"
                       {
		 swig4ada_typedef_name++;     /* swig4ada: a further name of the declaration (see 'cparse_attribute'). */
		 swig4ada_asm_name++;         /* swig4ada: and see 'cparse_asm_label'. */
	       }
#line 9834 "CParse/parser.c"
    break;

  case 134: /* c_decl_tail: COMMA $@5 declarator cpp_const initializer c_decl_tail  */
#line 5599 "CParse/parser.y"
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
#line 9866 "CParse/parser.c"
    break;

  case 135: /* c_decl_tail: LBRACE  */
#line 5626 "CParse/parser.y"
                        { 
                   if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
                   (yyval.node) = 0;
               }
#line 9875 "CParse/parser.c"
    break;

  case 136: /* c_decl_tail: error  */
#line 5630 "CParse/parser.y"
                       {
		   (yyval.node) = 0;
		   if (yychar == RPAREN) {
		       Swig_error(cparse_file, cparse_line, "Unexpected closing parenthesis (')').\n");
		   } else {
		       Swig_error(cparse_file, cparse_line, "Syntax error - possibly a missing semicolon (';').\n");
		   }
		   Exit(EXIT_FAILURE);
               }
#line 9889 "CParse/parser.c"
    break;

  case 138: /* value_in_brackets: error  */
#line 5644 "CParse/parser.y"
                      {
		(yyval.dtype) = default_dtype;
		(yyval.dtype).type = T_UNKNOWN;
		if (yychar != COMMA)
		  (yyval.dtype).val = Copy((yyvsp[(-1) - (1)].str));     /* An expression which the grammar has not, by its text. */
		if (skip_to_bracket_depth((yyvsp[-1].intvalue)) < 0) Exit(EXIT_FAILURE);
		yyclearin;
		yyerrok;
	      }
#line 9903 "CParse/parser.c"
    break;

  case 140: /* @6: %empty  */
#line 5656 "CParse/parser.y"
                                  {
		(yyval.str) = get_raw_text_balanced('(', ')');
		if (!(yyval.str)) {
		  Swig_error(cparse_file, cparse_line, "Missing ')'. Reached end of input.\n");
		  Exit(EXIT_FAILURE);
		}
		swig4ada_part_the_brackets((yyval.str));
	      }
#line 9916 "CParse/parser.c"
    break;

  case 141: /* @7: %empty  */
#line 5663 "CParse/parser.y"
                                {
		(yyval.intvalue) = bracket_depth();
	      }
#line 9924 "CParse/parser.c"
    break;

  case 142: /* initializer: VALUE_LPAREN @6 @7 value_in_brackets  */
#line 5665 "CParse/parser.y"
                                  {
		(yyval.dtype) = (yyvsp[0].dtype);
		Delete((yyvsp[-2].str));
	      }
#line 9933 "CParse/parser.c"
    break;

  case 143: /* initializer: COLON expr  */
#line 5669 "CParse/parser.y"
                           {
		(yyval.dtype) = default_dtype;
		(yyval.dtype).bitfield = (yyvsp[0].dtype).val;
	      }
#line 9942 "CParse/parser.c"
    break;

  case 144: /* cpp_trailing_rettype: type  */
#line 5684 "CParse/parser.y"
                            {
		(yyval.type) = (yyvsp[0].type);
	      }
#line 9950 "CParse/parser.c"
    break;

  case 145: /* cpp_trailing_rettype: type cpp_trailing_declarator  */
#line 5687 "CParse/parser.y"
                                             {
		(yyval.type) = (yyvsp[-1].type);
		collapse_references((yyval.type), (yyvsp[0].type));
		SwigType_push((yyval.type), (yyvsp[0].type));
		Delete((yyvsp[0].type));
	      }
#line 9961 "CParse/parser.c"
    break;

  case 146: /* cpp_trailing_declarator: pointer  */
#line 5695 "CParse/parser.y"
                                  {
		(yyval.type) = (yyvsp[0].type);
	      }
#line 9969 "CParse/parser.c"
    break;

  case 147: /* cpp_trailing_declarator: pointer AND  */
#line 5698 "CParse/parser.y"
                            {
		(yyval.type) = (yyvsp[-1].type);
		SwigType_add_reference((yyval.type));
	      }
#line 9978 "CParse/parser.c"
    break;

  case 148: /* cpp_trailing_declarator: pointer LAND  */
#line 5702 "CParse/parser.y"
                             {
		(yyval.type) = (yyvsp[-1].type);
		SwigType_add_rvalue_reference((yyval.type));
	      }
#line 9987 "CParse/parser.c"
    break;

  case 149: /* cpp_trailing_declarator: AND  */
#line 5706 "CParse/parser.y"
                    {
		(yyval.type) = NewStringEmpty();
		SwigType_add_reference((yyval.type));
	      }
#line 9996 "CParse/parser.c"
    break;

  case 150: /* cpp_trailing_declarator: LAND  */
#line 5710 "CParse/parser.y"
                     {
		(yyval.type) = NewStringEmpty();
		SwigType_add_rvalue_reference((yyval.type));
	      }
#line 10005 "CParse/parser.c"
    break;

  case 151: /* cpp_trailing_declarator: direct_abstract_declarator  */
#line 5714 "CParse/parser.y"
                                           {
		(yyval.type) = (yyvsp[0].decl).type;
	      }
#line 10013 "CParse/parser.c"
    break;

  case 152: /* cpp_trailing_declarator: pointer direct_abstract_declarator  */
#line 5717 "CParse/parser.y"
                                                   {
		(yyval.type) = (yyvsp[-1].type);
		SwigType_push((yyval.type), (yyvsp[0].decl).type);
		Delete((yyvsp[0].decl).type);
	      }
#line 10023 "CParse/parser.c"
    break;

  case 156: /* cpp_alternate_rettype: c_enum_key idcolon  */
#line 5727 "CParse/parser.y"
                                   {
		(yyval.type) = (yyvsp[0].str);
		Insert((yyval.type), 0, "enum ");
	      }
#line 10032 "CParse/parser.c"
    break;

  case 157: /* cpp_alternate_rettype: idcolon  */
#line 5731 "CParse/parser.y"
                        { (yyval.type) = (yyvsp[0].str); }
#line 10038 "CParse/parser.c"
    break;

  case 158: /* cpp_alternate_rettype: idcolon AND  */
#line 5732 "CParse/parser.y"
                            {
                (yyval.type) = (yyvsp[-1].str);
                SwigType_add_reference((yyval.type));
              }
#line 10047 "CParse/parser.c"
    break;

  case 159: /* cpp_alternate_rettype: idcolon LAND  */
#line 5736 "CParse/parser.y"
                             {
                (yyval.type) = (yyvsp[-1].str);
                SwigType_add_rvalue_reference((yyval.type));
              }
#line 10056 "CParse/parser.c"
    break;

  case 160: /* cpp_alternate_rettype: CONST_QUAL idcolon AND  */
#line 5740 "CParse/parser.y"
                                       {
                (yyval.type) = (yyvsp[-1].str);
                SwigType_add_qualifier((yyval.type), "const");
                SwigType_add_reference((yyval.type));
              }
#line 10066 "CParse/parser.c"
    break;

  case 161: /* cpp_alternate_rettype: CONST_QUAL idcolon LAND  */
#line 5745 "CParse/parser.y"
                                        {
                (yyval.type) = (yyvsp[-1].str);
                SwigType_add_qualifier((yyval.type), "const");
                SwigType_add_rvalue_reference((yyval.type));
              }
#line 10076 "CParse/parser.c"
    break;

  case 163: /* cpp_lambda_decl: storage_class auto_type declarator EQUAL lambda_introducer lambda_template requires_clause_opt LPAREN parms RPAREN cpp_const lambda_body lambda_tail  */
#line 5761 "CParse/parser.y"
                                                                                                                                                                       {
		  (yyval.node) = new_node("lambda");
		  Setattr((yyval.node),"name",(yyvsp[-10].decl).id);
		  Delete((yyvsp[-12].str));
		  add_symbols((yyval.node));
	        }
#line 10087 "CParse/parser.c"
    break;

  case 164: /* cpp_lambda_decl: storage_class auto_type declarator EQUAL lambda_introducer lambda_template requires_clause_opt LPAREN parms RPAREN cpp_const ARROW type requires_clause_opt lambda_body lambda_tail  */
#line 5767 "CParse/parser.y"
                                                                                                                                                                                                      {
		  (yyval.node) = new_node("lambda");
		  Setattr((yyval.node),"name",(yyvsp[-13].decl).id);
		  Delete((yyvsp[-15].str));
		  add_symbols((yyval.node));
		}
#line 10098 "CParse/parser.c"
    break;

  case 165: /* cpp_lambda_decl: storage_class auto_type declarator EQUAL lambda_introducer lambda_template requires_clause_opt lambda_body lambda_tail  */
#line 5773 "CParse/parser.y"
                                                                                                                                         {
		  (yyval.node) = new_node("lambda");
		  Setattr((yyval.node),"name",(yyvsp[-6].decl).id);
		  Delete((yyvsp[-8].str));
		  add_symbols((yyval.node));
		}
#line 10109 "CParse/parser.c"
    break;

  case 166: /* lambda_introducer: LBRACKET  */
#line 5781 "CParse/parser.y"
                             {
		  if (skip_balanced('[',']') < 0) Exit(EXIT_FAILURE);
	        }
#line 10117 "CParse/parser.c"
    break;

  case 167: /* lambda_template: LESSTHAN  */
#line 5786 "CParse/parser.y"
                           {
		  if (skip_balanced('<','>') < 0) Exit(EXIT_FAILURE);
		}
#line 10125 "CParse/parser.c"
    break;

  case 169: /* lambda_body: LBRACE  */
#line 5792 "CParse/parser.y"
                     {
		  if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
		}
#line 10133 "CParse/parser.c"
    break;

  case 171: /* $@8: %empty  */
#line 5797 "CParse/parser.y"
                         {
		  if (skip_balanced('(',')') < 0) Exit(EXIT_FAILURE);
		}
#line 10141 "CParse/parser.c"
    break;

  case 172: /* lambda_tail: LPAREN $@8 SEMI  */
#line 5799 "CParse/parser.y"
                       {
		}
#line 10148 "CParse/parser.c"
    break;

  case 173: /* c_enum_key: ENUM  */
#line 5809 "CParse/parser.y"
                  {
		   (yyval.id) = "enum";
	      }
#line 10156 "CParse/parser.c"
    break;

  case 174: /* c_enum_key: ENUM CLASS  */
#line 5812 "CParse/parser.y"
                           {
		   (yyval.id) = "enum class";
	      }
#line 10164 "CParse/parser.c"
    break;

  case 175: /* c_enum_key: ENUM STRUCT  */
#line 5815 "CParse/parser.y"
                            {
		   (yyval.id) = "enum struct";
	      }
#line 10172 "CParse/parser.c"
    break;

  case 176: /* c_enum_inherit: COLON type_right  */
#line 5824 "CParse/parser.y"
                                  {
                   (yyval.type) = (yyvsp[0].type);
              }
#line 10180 "CParse/parser.c"
    break;

  case 177: /* c_enum_inherit: %empty  */
#line 5827 "CParse/parser.y"
                       { (yyval.type) = 0; }
#line 10186 "CParse/parser.c"
    break;

  case 178: /* c_enum_forward_decl: storage_class c_enum_key ename c_enum_inherit SEMI  */
#line 5834 "CParse/parser.y"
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
#line 10207 "CParse/parser.c"
    break;

  case 179: /* enum_closed: %empty  */
#line 5854 "CParse/parser.y"
                     {
		   swig4ada_closed_enum = 1;
		   swig4ada_in_enum_body = 0;
	      }
#line 10216 "CParse/parser.c"
    break;

  case 180: /* enum_opened: %empty  */
#line 5861 "CParse/parser.y"
                     {
		   swig4ada_in_enum_body = 1;
	      }
#line 10224 "CParse/parser.c"
    break;

  case 181: /* c_enum_decl: storage_class c_enum_key ename c_enum_inherit LBRACE enum_opened enumlist RBRACE enum_closed SEMI  */
#line 5872 "CParse/parser.y"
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
#line 10260 "CParse/parser.c"
    break;

  case 182: /* c_enum_decl: storage_class c_enum_key ename c_enum_inherit LBRACE enum_opened enumlist RBRACE enum_closed declarator cpp_const initializer c_decl_tail  */
#line 5903 "CParse/parser.y"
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
#line 10394 "CParse/parser.c"
    break;

  case 183: /* c_constructor_decl: storage_class type LPAREN parms RPAREN ctor_end  */
#line 6034 "CParse/parser.y"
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
#line 10450 "CParse/parser.c"
    break;

  case 184: /* deduction_guide: storage_class type LPAREN parms RPAREN ARROW type requires_clause_opt SEMI  */
#line 6093 "CParse/parser.y"
                                                                                             {
                    (yyval.node) = 0;
                    Delete((yyvsp[-8].str));
                }
#line 10459 "CParse/parser.c"
    break;

  case 191: /* @9: %empty  */
#line 6117 "CParse/parser.y"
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
#line 10562 "CParse/parser.c"
    break;

  case 192: /* $@10: %empty  */
#line 6214 "CParse/parser.y"
                                          {
		   swig4ada_close_class();     /* swig4ada: the packing which holds at the closing brace. */
               }
#line 10570 "CParse/parser.c"
    break;

  case 193: /* cpp_class_decl: storage_class cpptype idcolon class_virt_specifier_opt inherit LBRACE @9 cpp_members RBRACE $@10 cpp_opt_declarators  */
#line 6216 "CParse/parser.y"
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
#line 10762 "CParse/parser.c"
    break;

  case 194: /* @11: %empty  */
#line 6406 "CParse/parser.y"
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
#line 10815 "CParse/parser.c"
    break;

  case 195: /* $@12: %empty  */
#line 6453 "CParse/parser.y"
                                        {
	       swig4ada_close_class();     /* swig4ada: the packing which holds at the closing brace. */
	     }
#line 10823 "CParse/parser.c"
    break;

  case 196: /* cpp_class_decl: storage_class cpptype inherit LBRACE @11 cpp_members RBRACE $@12 cpp_opt_declarators  */
#line 6455 "CParse/parser.y"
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
#line 10997 "CParse/parser.c"
    break;

  case 197: /* cpp_opt_declarators: SEMI  */
#line 6626 "CParse/parser.y"
                            { (yyval.node) = 0; }
#line 11003 "CParse/parser.c"
    break;

  case 198: /* cpp_opt_declarators: declarator cpp_const initializer c_decl_tail  */
#line 6627 "CParse/parser.y"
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
#line 11020 "CParse/parser.c"
    break;

  case 199: /* cpp_forward_class_decl: storage_class cpptype idcolon SEMI  */
#line 6644 "CParse/parser.y"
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
#line 11039 "CParse/parser.c"
    break;

  case 200: /* $@13: %empty  */
#line 6664 "CParse/parser.y"
                                                                                     {
		    if (currentOuterClass)
		      Setattr(currentOuterClass, "template_parameters", template_parameters);
		    template_parameters = (yyvsp[-2].tparms);
		    parsing_template_declaration = 1;
		  }
#line 11050 "CParse/parser.c"
    break;

  case 201: /* cpp_template_decl: TEMPLATE LESSTHAN template_parms GREATERTHAN requires_clause_opt $@13 cpp_template_possible  */
#line 6669 "CParse/parser.y"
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
#line 11295 "CParse/parser.c"
    break;

  case 202: /* cpp_template_decl: TEMPLATE cpptype idcolon  */
#line 6911 "CParse/parser.y"
                                           {
		  Swig_warning(WARN_PARSE_EXPLICIT_TEMPLATE, cparse_file, cparse_line, "Explicit template instantiation ignored.\n");
                  (yyval.node) = 0; 
		}
#line 11304 "CParse/parser.c"
    break;

  case 203: /* cpp_template_decl: TEMPLATE cpp_alternate_rettype idcolon LPAREN parms RPAREN SEMI  */
#line 6920 "CParse/parser.y"
                                                                                  {
			Swig_warning(WARN_PARSE_EXPLICIT_TEMPLATE, cparse_file, cparse_line, "Explicit template instantiation ignored.\n");
                  (yyval.node) = 0; 
		}
#line 11313 "CParse/parser.c"
    break;

  case 204: /* cpp_template_decl: TEMPLATE cpp_alternate_rettype idcolon LPAREN parms RPAREN cv_ref_qualifier SEMI  */
#line 6924 "CParse/parser.y"
                                                                                                   {
			Swig_warning(WARN_PARSE_EXPLICIT_TEMPLATE, cparse_file, cparse_line, "Explicit template instantiation ignored.\n");
                  (yyval.node) = 0; 
		}
#line 11322 "CParse/parser.c"
    break;

  case 205: /* cpp_template_decl: EXTERN TEMPLATE cpptype idcolon  */
#line 6930 "CParse/parser.y"
                                                  {
		  Swig_warning(WARN_PARSE_EXTERN_TEMPLATE, cparse_file, cparse_line, "Extern template ignored.\n");
                  (yyval.node) = 0; 
                }
#line 11331 "CParse/parser.c"
    break;

  case 206: /* cpp_template_decl: EXTERN TEMPLATE cpp_alternate_rettype idcolon LPAREN parms RPAREN SEMI  */
#line 6937 "CParse/parser.y"
                                                                                         {
			Swig_warning(WARN_PARSE_EXTERN_TEMPLATE, cparse_file, cparse_line, "Extern template ignored.\n");
                  (yyval.node) = 0; 
		}
#line 11340 "CParse/parser.c"
    break;

  case 207: /* cpp_template_decl: EXTERN TEMPLATE cpp_alternate_rettype idcolon LPAREN parms RPAREN cv_ref_qualifier SEMI  */
#line 6941 "CParse/parser.y"
                                                                                                          {
			Swig_warning(WARN_PARSE_EXTERN_TEMPLATE, cparse_file, cparse_line, "Extern template ignored.\n");
                  (yyval.node) = 0; 
		}
#line 11349 "CParse/parser.c"
    break;

  case 211: /* cpp_template_possible: cpp_template_decl  */
#line 6950 "CParse/parser.y"
                                    {
		  (yyval.node) = 0;
                }
#line 11357 "CParse/parser.c"
    break;

  case 216: /* cpp_concept_decl: CONCEPT idcolon EQUAL constraint SEMI  */
#line 6966 "CParse/parser.y"
                                                         {
                  (yyval.node) = new_node("concept");
                  Setattr((yyval.node), "name", (yyvsp[-3].str));
                  Setattr((yyval.node), "type", NewString("bool"));
                  Setattr((yyval.node), "constraint", (yyvsp[-1].node));
                }
#line 11368 "CParse/parser.c"
    break;

  case 217: /* template_parms: template_parms_builder  */
#line 6974 "CParse/parser.y"
                                        {
		 (yyval.tparms) = (yyvsp[0].pbuilder).parms;
	       }
#line 11376 "CParse/parser.c"
    break;

  case 218: /* template_parms: %empty  */
#line 6977 "CParse/parser.y"
                        {
		 (yyval.tparms) = 0;
	       }
#line 11384 "CParse/parser.c"
    break;

  case 219: /* template_parms_builder: templateparameter  */
#line 6982 "CParse/parser.y"
                                           {
		    (yyval.pbuilder).parms = (yyval.pbuilder).last = (yyvsp[0].p);
		  }
#line 11392 "CParse/parser.c"
    break;

  case 220: /* template_parms_builder: template_parms_builder COMMA templateparameter  */
#line 6985 "CParse/parser.y"
                                                                       {
		    // Build a linked list in the order specified, but avoiding
		    // a right recursion rule because "Right recursion uses up
		    // space on the Bison stack in proportion to the number of
		    // elements in the sequence".
		    set_nextSibling((yyvsp[-2].pbuilder).last, (yyvsp[0].p));
		    (yyval.pbuilder).parms = (yyvsp[-2].pbuilder).parms;
		    (yyval.pbuilder).last = (yyvsp[0].p);
		  }
#line 11406 "CParse/parser.c"
    break;

  case 221: /* templateparameter: templcpptype def_args  */
#line 6996 "CParse/parser.y"
                                          {
		    (yyval.p) = NewParmWithoutFileLineInfo((yyvsp[-1].type), 0);
		    Setfile((yyval.p), cparse_file);
		    Setline((yyval.p), cparse_line);
		    Setattr((yyval.p), "value", (yyvsp[0].dtype).val);
		    if ((yyvsp[0].dtype).stringval) Setattr((yyval.p), "stringval", (yyvsp[0].dtype).stringval);
		    if ((yyvsp[0].dtype).numval) Setattr((yyval.p), "numval", (yyvsp[0].dtype).numval);
		  }
#line 11419 "CParse/parser.c"
    break;

  case 222: /* templateparameter: TEMPLATE LESSTHAN template_parms GREATERTHAN cpptype idcolon def_args  */
#line 7004 "CParse/parser.y"
                                                                                          {
		    (yyval.p) = NewParmWithoutFileLineInfo(NewStringf("template< %s > %s %s", ParmList_str_defaultargs((yyvsp[-4].tparms)), (yyvsp[-2].type), (yyvsp[-1].str)), (yyvsp[-1].str));
		    swig4ada_pack_of_templates((yyval.p));     /* swig4ada: and in the next. */
		    Setfile((yyval.p), cparse_file);
		    Setline((yyval.p), cparse_line);
		    if ((yyvsp[0].dtype).val) {
		      Setattr((yyval.p), "value", (yyvsp[0].dtype).val);
		    }
		  }
#line 11433 "CParse/parser.c"
    break;

  case 223: /* templateparameter: TEMPLATE LESSTHAN template_parms GREATERTHAN cpptype def_args  */
#line 7013 "CParse/parser.y"
                                                                                  {
		    (yyval.p) = NewParmWithoutFileLineInfo(NewStringf("template< %s > %s", ParmList_str_defaultargs((yyvsp[-3].tparms)), (yyvsp[-1].type)), 0);
		    swig4ada_pack_of_templates((yyval.p));
		    Setfile((yyval.p), cparse_file);
		    Setline((yyval.p), cparse_line);
		    if ((yyvsp[0].dtype).val) {
		      Setattr((yyval.p), "value", (yyvsp[0].dtype).val);
		    }
		  }
#line 11447 "CParse/parser.c"
    break;

  case 224: /* templateparameter: parm  */
#line 7022 "CParse/parser.y"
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
#line 11517 "CParse/parser.c"
    break;

  case 225: /* cpp_using_decl: USING idcolon SEMI  */
#line 7091 "CParse/parser.y"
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
#line 11533 "CParse/parser.c"
    break;

  case 226: /* cpp_using_decl: USING using_conversion SEMI  */
#line 7102 "CParse/parser.y"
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
#line 11549 "CParse/parser.c"
    break;

  case 227: /* cpp_using_decl: USING idcolon ELLIPSIS SEMI  */
#line 7113 "CParse/parser.y"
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
#line 11566 "CParse/parser.c"
    break;

  case 228: /* cpp_using_decl: USING TYPENAME idcolon SEMI  */
#line 7125 "CParse/parser.y"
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
#line 11581 "CParse/parser.c"
    break;

  case 229: /* cpp_using_decl: USING TYPENAME idcolon ELLIPSIS SEMI  */
#line 7135 "CParse/parser.y"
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
#line 11598 "CParse/parser.c"
    break;

  case 230: /* cpp_using_decl: USING NAMESPACE idcolon SEMI  */
#line 7147 "CParse/parser.y"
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
#line 11632 "CParse/parser.c"
    break;

  case 231: /* using_conversion: using_scope CONVERSIONOPERATOR type  */
#line 7182 "CParse/parser.y"
                                                       {
                  /* The conversion type was re-fed to the scanner and is reparsed here as 'type',
                     but it is already part of the CONVERSIONOPERATOR name, so it is discarded. */
                  (yyval.str) = NewStringf("%s%s", (yyvsp[-2].str), (yyvsp[-1].str));
                  Delete((yyvsp[-2].str));
                  Delete((yyvsp[-1].str));
                  Delete((yyvsp[0].type));
             }
#line 11645 "CParse/parser.c"
    break;

  case 232: /* using_scope: idtemplate DCOLON  */
#line 7192 "CParse/parser.y"
                                 {
                  (yyval.str) = NewStringf("%s::", (yyvsp[-1].str));
                  Delete((yyvsp[-1].str));
             }
#line 11654 "CParse/parser.c"
    break;

  case 233: /* @14: %empty  */
#line 7198 "CParse/parser.y"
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
#line 11703 "CParse/parser.c"
    break;

  case 234: /* cpp_namespace_decl: NAMESPACE idcolon LBRACE @14 interface RBRACE  */
#line 7241 "CParse/parser.y"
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
#line 11723 "CParse/parser.c"
    break;

  case 235: /* @15: %empty  */
#line 7256 "CParse/parser.y"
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
#line 11741 "CParse/parser.c"
    break;

  case 236: /* cpp_namespace_decl: NAMESPACE LBRACE @15 interface RBRACE  */
#line 7268 "CParse/parser.y"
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
#line 11756 "CParse/parser.c"
    break;

  case 237: /* cpp_namespace_decl: NAMESPACE identifier EQUAL idcolon SEMI  */
#line 7278 "CParse/parser.y"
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
#line 11786 "CParse/parser.c"
    break;

  case 238: /* cpp_members: cpp_members_builder  */
#line 7305 "CParse/parser.y"
                                  {
		 (yyval.node) = (yyvsp[0].nodebuilder).node;
	       }
#line 11794 "CParse/parser.c"
    break;

  case 239: /* cpp_members: cpp_members_builder DOXYGENSTRING  */
#line 7308 "CParse/parser.y"
                                                   {
		 /* Quietly ignore misplaced doxygen string after a member, like Doxygen does */
		 (yyval.node) = (yyvsp[-1].nodebuilder).node;
		 Delete((yyvsp[0].str));
	       }
#line 11804 "CParse/parser.c"
    break;

  case 240: /* cpp_members: %empty  */
#line 7313 "CParse/parser.y"
                        {
		 (yyval.node) = 0;
	       }
#line 11812 "CParse/parser.c"
    break;

  case 241: /* cpp_members: DOXYGENSTRING  */
#line 7316 "CParse/parser.y"
                               {
		 /* Quietly ignore misplaced doxygen string in empty class, like Doxygen does */
		 (yyval.node) = 0;
		 Delete((yyvsp[0].str));
	       }
#line 11822 "CParse/parser.c"
    break;

  case 242: /* cpp_members: error  */
#line 7321 "CParse/parser.y"
                       {
		 Swig_error(cparse_file, cparse_line, "Syntax error in input(3).\n");
		 Exit(EXIT_FAILURE);
	       }
#line 11831 "CParse/parser.c"
    break;

  case 243: /* cpp_members_builder: cpp_member  */
#line 7327 "CParse/parser.y"
                                 {
	     swig4ada_number_member((yyvsp[0].node));     /* swig4ada */
	     (yyval.nodebuilder).node = (yyval.nodebuilder).last = (yyvsp[0].node);
	   }
#line 11840 "CParse/parser.c"
    break;

  case 244: /* cpp_members_builder: cpp_members_builder cpp_member  */
#line 7331 "CParse/parser.y"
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
#line 11868 "CParse/parser.c"
    break;

  case 246: /* cpp_member_no_dox: cpp_constructor_decl  */
#line 7363 "CParse/parser.y"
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
#line 11890 "CParse/parser.c"
    break;

  case 253: /* cpp_member_no_dox: storage_class idcolon SEMI  */
#line 7386 "CParse/parser.y"
                                          {
		 if ((yyvsp[-2].str) && Strstr((yyvsp[-2].str), "friend"))
		   note_a_friend((yyvsp[-1].str));	/* swig4ada: 'friend Keeper;', which names a class with no key. */
		 (yyval.node) = 0; Delete((yyvsp[-2].str));
	       }
#line 11900 "CParse/parser.c"
    break;

  case 260: /* cpp_member_no_dox: anonymous_bitfield  */
#line 7397 "CParse/parser.y"
                                  { (yyval.node) = 0; }
#line 11906 "CParse/parser.c"
    break;

  case 263: /* cpp_member_no_dox: SEMI  */
#line 7400 "CParse/parser.y"
                    { (yyval.node) = 0; }
#line 11912 "CParse/parser.c"
    break;

  case 265: /* cpp_member: DOXYGENSTRING cpp_member_no_dox  */
#line 7403 "CParse/parser.y"
                                               {
	         (yyval.node) = (yyvsp[0].node);
		 set_comment((yyvsp[0].node), (yyvsp[-1].str));
	     }
#line 11921 "CParse/parser.c"
    break;

  case 266: /* cpp_member: cpp_member_no_dox DOXYGENPOSTSTRING  */
#line 7407 "CParse/parser.y"
                                                   {
	         (yyval.node) = (yyvsp[-1].node);
		 set_comment((yyvsp[-1].node), (yyvsp[0].str));
	     }
#line 11930 "CParse/parser.c"
    break;

  case 267: /* $@16: %empty  */
#line 7411 "CParse/parser.y"
                             {
	       extendmode = 1;
	       if (cplus_mode != CPLUS_PUBLIC) {
		 Swig_error(cparse_file,cparse_line,"%%extend can only be used in a public section\n");
	       }
	     }
#line 11941 "CParse/parser.c"
    break;

  case 268: /* cpp_member: EXTEND LBRACE $@16 cpp_members RBRACE  */
#line 7416 "CParse/parser.y"
                                  {
	       extendmode = 0;
	       (yyval.node) = new_node("extend");
	       mark_nodes_as_extend((yyvsp[-1].node));
	       appendChild((yyval.node), (yyvsp[-1].node));
	     }
#line 11952 "CParse/parser.c"
    break;

  case 269: /* cpp_constructor_decl: storage_class type LPAREN parms RPAREN ctor_end  */
#line 7430 "CParse/parser.y"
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
#line 11993 "CParse/parser.c"
    break;

  case 270: /* cpp_destructor_decl: storage_class NOT idtemplate LPAREN parms RPAREN cpp_vend  */
#line 7470 "CParse/parser.y"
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
#line 12035 "CParse/parser.c"
    break;

  case 271: /* cpp_conversion_operator: storage_class CONVERSIONOPERATOR type pointer LPAREN parms RPAREN cpp_vend  */
#line 7511 "CParse/parser.y"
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
#line 12061 "CParse/parser.c"
    break;

  case 272: /* cpp_conversion_operator: storage_class CONVERSIONOPERATOR type AND LPAREN parms RPAREN cpp_vend  */
#line 7532 "CParse/parser.y"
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
#line 12089 "CParse/parser.c"
    break;

  case 273: /* cpp_conversion_operator: storage_class CONVERSIONOPERATOR type LAND LPAREN parms RPAREN cpp_vend  */
#line 7555 "CParse/parser.y"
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
#line 12117 "CParse/parser.c"
    break;

  case 274: /* cpp_conversion_operator: storage_class CONVERSIONOPERATOR type pointer AND LPAREN parms RPAREN cpp_vend  */
#line 7579 "CParse/parser.y"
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
#line 12146 "CParse/parser.c"
    break;

  case 275: /* cpp_conversion_operator: storage_class CONVERSIONOPERATOR type LPAREN parms RPAREN cpp_vend  */
#line 7604 "CParse/parser.y"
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
#line 12172 "CParse/parser.c"
    break;

  case 276: /* cpp_catch_decl: CATCH LPAREN parms RPAREN LBRACE  */
#line 7629 "CParse/parser.y"
                                                  {
                 if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
                 (yyval.node) = 0;
               }
#line 12181 "CParse/parser.c"
    break;

  case 277: /* cpp_static_assert: STATIC_ASSERT LPAREN  */
#line 7637 "CParse/parser.y"
                                         {
                if (skip_balanced('(',')') < 0) Exit(EXIT_FAILURE);
                (yyval.node) = 0;
              }
#line 12190 "CParse/parser.c"
    break;

  case 278: /* cpp_protection_decl: PUBLIC COLON  */
#line 7644 "CParse/parser.y"
                                   { 
                (yyval.node) = new_node("access");
		Setattr((yyval.node),"kind","public");
                cplus_mode = CPLUS_PUBLIC;
              }
#line 12200 "CParse/parser.c"
    break;

  case 279: /* cpp_protection_decl: PRIVATE COLON  */
#line 7651 "CParse/parser.y"
                              { 
                (yyval.node) = new_node("access");
                Setattr((yyval.node),"kind","private");
		cplus_mode = CPLUS_PRIVATE;
	      }
#line 12210 "CParse/parser.c"
    break;

  case 280: /* cpp_protection_decl: PROTECTED COLON  */
#line 7659 "CParse/parser.y"
                                { 
		(yyval.node) = new_node("access");
		Setattr((yyval.node),"kind","protected");
		cplus_mode = CPLUS_PROTECTED;
	      }
#line 12220 "CParse/parser.c"
    break;

  case 291: /* cpp_vend: cpp_const SEMI  */
#line 7682 "CParse/parser.y"
                                { 
                     Clear(scanner_ccode);
                     (yyval.dtype) = (yyvsp[-1].dtype);
               }
#line 12229 "CParse/parser.c"
    break;

  case 292: /* cpp_vend: cpp_const EQUAL definetype SEMI  */
#line 7686 "CParse/parser.y"
                                                 { 
                     Clear(scanner_ccode);
                     (yyval.dtype) = (yyvsp[-3].dtype);
                     (yyval.dtype).val = (yyvsp[-1].dtype).val;
               }
#line 12239 "CParse/parser.c"
    break;

  case 293: /* cpp_vend: cpp_const LBRACE  */
#line 7691 "CParse/parser.y"
                                  { 
                     if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
                     (yyval.dtype) = (yyvsp[-1].dtype);
               }
#line 12248 "CParse/parser.c"
    break;

  case 294: /* anonymous_bitfield: storage_class anon_bitfield_type COLON expr SEMI  */
#line 7698 "CParse/parser.y"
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
#line 12271 "CParse/parser.c"
    break;

  case 298: /* anon_bitfield_type: idcolon  */
#line 7722 "CParse/parser.y"
                         { (yyval.type) = (yyvsp[0].str); }
#line 12277 "CParse/parser.c"
    break;

  case 299: /* storage_class: storage_class_list  */
#line 7728 "CParse/parser.y"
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
#line 12324 "CParse/parser.c"
    break;

  case 300: /* storage_class: %empty  */
#line 7770 "CParse/parser.y"
                        { (yyval.str) = 0; }
#line 12330 "CParse/parser.c"
    break;

  case 302: /* storage_class_list: storage_class_list storage_class_raw  */
#line 7774 "CParse/parser.y"
                                                          {
		  if ((yyvsp[-1].intvalue) & (yyvsp[0].intvalue)) {
		    Swig_error(cparse_file, cparse_line, "Repeated storage class or type specifier '%s'\n", storage_class_string((yyvsp[0].intvalue)));
		  }
		  (yyval.intvalue) = (yyvsp[-1].intvalue) | (yyvsp[0].intvalue);
	       }
#line 12341 "CParse/parser.c"
    break;

  case 303: /* storage_class_raw: EXTERN  */
#line 7782 "CParse/parser.y"
                            { (yyval.intvalue) = SWIG_STORAGE_CLASS_EXTERN; }
#line 12347 "CParse/parser.c"
    break;

  case 304: /* storage_class_raw: EXTERN string  */
#line 7783 "CParse/parser.y"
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
#line 12362 "CParse/parser.c"
    break;

  case 305: /* storage_class_raw: STATIC  */
#line 7793 "CParse/parser.y"
                        { (yyval.intvalue) = SWIG_STORAGE_CLASS_STATIC; }
#line 12368 "CParse/parser.c"
    break;

  case 306: /* storage_class_raw: TYPEDEF  */
#line 7794 "CParse/parser.y"
                         { (yyval.intvalue) = SWIG_STORAGE_CLASS_TYPEDEF; }
#line 12374 "CParse/parser.c"
    break;

  case 307: /* storage_class_raw: VIRTUAL  */
#line 7795 "CParse/parser.y"
                         { (yyval.intvalue) = SWIG_STORAGE_CLASS_VIRTUAL; }
#line 12380 "CParse/parser.c"
    break;

  case 308: /* storage_class_raw: FRIEND  */
#line 7796 "CParse/parser.y"
                        { (yyval.intvalue) = SWIG_STORAGE_CLASS_FRIEND; }
#line 12386 "CParse/parser.c"
    break;

  case 309: /* storage_class_raw: EXPLICIT  */
#line 7797 "CParse/parser.y"
                          { (yyval.intvalue) = SWIG_STORAGE_CLASS_EXPLICIT; }
#line 12392 "CParse/parser.c"
    break;

  case 310: /* storage_class_raw: CONSTEXPR  */
#line 7798 "CParse/parser.y"
                           { (yyval.intvalue) = SWIG_STORAGE_CLASS_CONSTEXPR; }
#line 12398 "CParse/parser.c"
    break;

  case 311: /* storage_class_raw: THREAD_LOCAL  */
#line 7799 "CParse/parser.y"
                              { (yyval.intvalue) = SWIG_STORAGE_CLASS_THREAD_LOCAL; }
#line 12404 "CParse/parser.c"
    break;

  case 312: /* parms: rawparms  */
#line 7806 "CParse/parser.y"
                          {
                 Parm *p;
		 (yyval.pl) = (yyvsp[0].pl);
		 p = (yyvsp[0].pl);
                 while (p) {
		   Replace(Getattr(p,"type"),"typename ", "", DOH_REPLACE_ANY);
		   p = nextSibling(p);
                 }
               }
#line 12418 "CParse/parser.c"
    break;

  case 313: /* rawparms: parm  */
#line 7818 "CParse/parser.y"
                       { (yyval.pl) = (yyvsp[0].p); }
#line 12424 "CParse/parser.c"
    break;

  case 314: /* rawparms: parm DOXYGENPOSTSTRING  */
#line 7819 "CParse/parser.y"
                                         {
		  set_comment((yyvsp[-1].p), (yyvsp[0].str));
		  (yyval.pl) = (yyvsp[-1].p);
		}
#line 12433 "CParse/parser.c"
    break;

  case 315: /* rawparms: parm DOXYGENSTRING  */
#line 7823 "CParse/parser.y"
                                     {
		  /* Misplaced doxygen string, attach it to previous parameter, like Doxygen does */
		  set_comment((yyvsp[-1].p), (yyvsp[0].str));
		  (yyval.pl) = (yyvsp[-1].p);
		}
#line 12443 "CParse/parser.c"
    break;

  case 316: /* rawparms: parm COMMA parms  */
#line 7828 "CParse/parser.y"
                                   {
		  if ((yyvsp[0].pl)) {
		    set_nextSibling((yyvsp[-2].p), (yyvsp[0].pl));
		  }
		  (yyval.pl) = (yyvsp[-2].p);
		}
#line 12454 "CParse/parser.c"
    break;

  case 317: /* rawparms: parm DOXYGENPOSTSTRING COMMA parms  */
#line 7834 "CParse/parser.y"
                                                     {
		  if ((yyvsp[0].pl)) {
		    set_nextSibling((yyvsp[-3].p), (yyvsp[0].pl));
		  }
		  set_comment((yyvsp[-3].p), (yyvsp[-2].str));
		  (yyval.pl) = (yyvsp[-3].p);
		}
#line 12466 "CParse/parser.c"
    break;

  case 318: /* rawparms: parm COMMA DOXYGENPOSTSTRING parms  */
#line 7841 "CParse/parser.y"
                                                     {
		  if ((yyvsp[0].pl)) {
		    set_nextSibling((yyvsp[-3].p), (yyvsp[0].pl));
		  }
		  set_comment((yyvsp[-3].p), (yyvsp[-1].str));
		  (yyval.pl) = (yyvsp[-3].p);
		}
#line 12478 "CParse/parser.c"
    break;

  case 319: /* rawparms: %empty  */
#line 7848 "CParse/parser.y"
                         {
		  (yyval.pl) = 0;
		}
#line 12486 "CParse/parser.c"
    break;

  case 320: /* parm_no_dox: rawtype parameter_declarator  */
#line 7853 "CParse/parser.y"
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
#line 12506 "CParse/parser.c"
    break;

  case 321: /* parm_no_dox: AUTO parameter_declarator  */
#line 7868 "CParse/parser.y"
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
#line 12526 "CParse/parser.c"
    break;

  case 322: /* parm_no_dox: idcolon AUTO parameter_declarator  */
#line 7883 "CParse/parser.y"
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
#line 12546 "CParse/parser.c"
    break;

  case 323: /* parm_no_dox: type_qualifier AUTO parameter_declarator  */
#line 7898 "CParse/parser.y"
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
#line 12567 "CParse/parser.c"
    break;

  case 324: /* parm_no_dox: type_qualifier idcolon AUTO parameter_declarator  */
#line 7914 "CParse/parser.y"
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
#line 12588 "CParse/parser.c"
    break;

  case 325: /* parm_no_dox: ELLIPSIS  */
#line 7930 "CParse/parser.y"
                           {
		  SwigType *t = NewString("v(...)");
		  (yyval.p) = NewParmWithoutFileLineInfo(t, 0);
		  Setfile((yyval.p),cparse_file);
		  Setline((yyval.p),cparse_line);
		}
#line 12599 "CParse/parser.c"
    break;

  case 327: /* parm: DOXYGENSTRING parm_no_dox  */
#line 7939 "CParse/parser.y"
                                            {
		  (yyval.p) = (yyvsp[0].p);
		  set_comment((yyvsp[0].p), (yyvsp[-1].str));
		}
#line 12608 "CParse/parser.c"
    break;

  case 328: /* valparms: valparms_builder  */
#line 7945 "CParse/parser.y"
                            {
		 (yyval.p) = (yyvsp[0].pbuilder).parms;
                 for (Parm *p = (yyval.p); p; p = nextSibling(p)) {
		   if (Getattr(p,"type")) {
		     Replace(Getattr(p,"type"),"typename ", "", DOH_REPLACE_ANY);
		   }
                 }
	       }
#line 12621 "CParse/parser.c"
    break;

  case 329: /* valparms: %empty  */
#line 7953 "CParse/parser.y"
                        {
		 (yyval.p) = 0;
	       }
#line 12629 "CParse/parser.c"
    break;

  case 330: /* valparms_builder: valparm  */
#line 7958 "CParse/parser.y"
                           {
		    (yyval.pbuilder).parms = (yyval.pbuilder).last = (yyvsp[0].p);
		  }
#line 12637 "CParse/parser.c"
    break;

  case 331: /* valparms_builder: valparms_builder COMMA valparm  */
#line 7961 "CParse/parser.y"
                                                       {
		    // Build a linked list in the order specified, but avoiding
		    // a right recursion rule because "Right recursion uses up
		    // space on the Bison stack in proportion to the number of
		    // elements in the sequence".
		    set_nextSibling((yyvsp[-2].pbuilder).last, (yyvsp[0].p));
		    (yyval.pbuilder).parms = (yyvsp[-2].pbuilder).parms;
		    (yyval.pbuilder).last = (yyvsp[0].p);
		  }
#line 12651 "CParse/parser.c"
    break;

  case 332: /* valparm: parm  */
#line 7972 "CParse/parser.y"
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
#line 12687 "CParse/parser.c"
    break;

  case 333: /* valparm: valexpr  */
#line 8003 "CParse/parser.y"
                         {
                  (yyval.p) = NewParmWithoutFileLineInfo(0,0);
                  Setfile((yyval.p),cparse_file);
		  Setline((yyval.p),cparse_line);
		  Setattr((yyval.p),"value",(yyvsp[0].dtype).val);
		  if ((yyvsp[0].dtype).stringval) Setattr((yyval.p), "stringval", (yyvsp[0].dtype).stringval);
		  if ((yyvsp[0].dtype).numval) Setattr((yyval.p), "numval", (yyvsp[0].dtype).numval);
               }
#line 12700 "CParse/parser.c"
    break;

  case 334: /* valparm: valexpr ELLIPSIS  */
#line 8011 "CParse/parser.y"
                                  {
		  /* swig4ada: an expression which is expanded for each element of a pack, '(I + 1)...'. */
		  (yyval.p) = NewParmWithoutFileLineInfo(0,0);
		  Setfile((yyval.p),cparse_file);
		  Setline((yyval.p),cparse_line);
		  Setattr((yyval.p),"value",NewStringf("%s...", (yyvsp[-1].dtype).val));
               }
#line 12712 "CParse/parser.c"
    break;

  case 335: /* def_args: EQUAL definetype  */
#line 8020 "CParse/parser.y"
                                  { 
                 (yyval.dtype) = (yyvsp[0].dtype);
               }
#line 12720 "CParse/parser.c"
    break;

  case 336: /* def_args: TYPE_EQUAL type  */
#line 8023 "CParse/parser.y"
                                 {
		 /* swig4ada: the default of a parameter which is a type, with whatever a declarator adds to one ('class P = T *').
		    Upstream reads an expression there, so that a '*' or an '&' was a syntax error. */
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = (yyvsp[0].type);
		 (yyval.dtype).type = T_UNKNOWN;
	       }
#line 12732 "CParse/parser.c"
    break;

  case 337: /* def_args: TYPE_EQUAL type unnamed_declarator  */
#line 8030 "CParse/parser.y"
                                                    {
		 (yyval.dtype) = default_dtype;
		 SwigType_push((yyvsp[-1].type), (yyvsp[0].decl).type);
		 (yyval.dtype).val = (yyvsp[-1].type);
		 (yyval.dtype).type = T_UNKNOWN;
	       }
#line 12743 "CParse/parser.c"
    break;

  case 338: /* def_args: EQUAL definetype LBRACKET  */
#line 8036 "CParse/parser.y"
                                           {
		 if (skip_balanced('[', ']') < 0) Exit(EXIT_FAILURE);
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).type = T_UNKNOWN;
		 (yyval.dtype).val = (yyvsp[-1].dtype).val;
		 Append((yyval.dtype).val, scanner_ccode);
		 Clear(scanner_ccode);
               }
#line 12756 "CParse/parser.c"
    break;

  case 339: /* def_args: EQUAL LBRACE  */
#line 8044 "CParse/parser.y"
                              {
		 if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewString(scanner_ccode);
		 (yyval.dtype).type = T_UNKNOWN;
	       }
#line 12767 "CParse/parser.c"
    break;

  case 340: /* def_args: %empty  */
#line 8050 "CParse/parser.y"
                        {
		 (yyval.dtype) = default_dtype;
                 (yyval.dtype).type = T_UNKNOWN;
               }
#line 12776 "CParse/parser.c"
    break;

  case 341: /* parameter_declarator: declarator def_args  */
#line 8056 "CParse/parser.y"
                                           {
                 (yyval.decl) = (yyvsp[-1].decl);
		 (yyval.decl).defarg = (yyvsp[0].dtype).val;
		 (yyval.decl).stringdefarg = (yyvsp[0].dtype).stringval;
		 (yyval.decl).numdefarg = (yyvsp[0].dtype).numval;
            }
#line 12787 "CParse/parser.c"
    break;

  case 342: /* parameter_declarator: unnamed_declarator def_args  */
#line 8062 "CParse/parser.y"
                                          {     /* swig4ada: 'abstract_declarator', of upstream. */
	      (yyval.decl) = (yyvsp[-1].decl);
	      (yyval.decl).defarg = (yyvsp[0].dtype).val;
	      (yyval.decl).stringdefarg = (yyvsp[0].dtype).stringval;
	      (yyval.decl).numdefarg = (yyvsp[0].dtype).numval;
            }
#line 12798 "CParse/parser.c"
    break;

  case 343: /* parameter_declarator: def_args  */
#line 8068 "CParse/parser.y"
                       {
	      (yyval.decl) = default_decl;
	      (yyval.decl).defarg = (yyvsp[0].dtype).val;
	      (yyval.decl).stringdefarg = (yyvsp[0].dtype).stringval;
	      (yyval.decl).numdefarg = (yyvsp[0].dtype).numval;
            }
#line 12809 "CParse/parser.c"
    break;

  case 344: /* parameter_declarator: direct_declarator LPAREN parms RPAREN qualifiers_exception_specification  */
#line 8076 "CParse/parser.y"
                                                                                       {
	      SwigType *t;
	      (yyval.decl) = (yyvsp[-4].decl);
	      t = NewStringEmpty();
	      SwigType_add_function(t,(yyvsp[-2].pl));
	      if ((yyvsp[0].dtype).qualifier)
		SwigType_push(t, (yyvsp[0].dtype).qualifier);
	      if ((yyvsp[0].dtype).nexcept)
		swig4ada_add_noexcept(t);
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
#line 12835 "CParse/parser.c"
    break;

  case 345: /* plain_declarator: declarator  */
#line 8099 "CParse/parser.y"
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
#line 12857 "CParse/parser.c"
    break;

  case 346: /* plain_declarator: unnamed_declarator  */
#line 8116 "CParse/parser.y"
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
#line 12879 "CParse/parser.c"
    break;

  case 347: /* plain_declarator: direct_declarator LPAREN parms RPAREN cv_ref_qualifier  */
#line 8135 "CParse/parser.y"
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
#line 12903 "CParse/parser.c"
    break;

  case 348: /* plain_declarator: %empty  */
#line 8154 "CParse/parser.y"
                     {
	      (yyval.decl) = default_decl;
	    }
#line 12911 "CParse/parser.c"
    break;

  case 349: /* declarator: pointer notso_direct_declarator  */
#line 8159 "CParse/parser.y"
                                              {
              (yyval.decl) = (yyvsp[0].decl);
	      if ((yyval.decl).type) {
		SwigType_push((yyvsp[-1].type),(yyval.decl).type);
		Delete((yyval.decl).type);
	      }
	      (yyval.decl).type = (yyvsp[-1].type);
           }
#line 12924 "CParse/parser.c"
    break;

  case 350: /* declarator: pointer AND notso_direct_declarator  */
#line 8167 "CParse/parser.y"
                                                 {
              (yyval.decl) = (yyvsp[0].decl);
	      SwigType_add_reference((yyvsp[-2].type));
              if ((yyval.decl).type) {
		SwigType_push((yyvsp[-2].type),(yyval.decl).type);
		Delete((yyval.decl).type);
	      }
	      (yyval.decl).type = (yyvsp[-2].type);
           }
#line 12938 "CParse/parser.c"
    break;

  case 351: /* declarator: pointer LAND notso_direct_declarator  */
#line 8176 "CParse/parser.y"
                                                  {
              (yyval.decl) = (yyvsp[0].decl);
	      SwigType_add_rvalue_reference((yyvsp[-2].type));
              if ((yyval.decl).type) {
		SwigType_push((yyvsp[-2].type),(yyval.decl).type);
		Delete((yyval.decl).type);
	      }
	      (yyval.decl).type = (yyvsp[-2].type);
           }
#line 12952 "CParse/parser.c"
    break;

  case 352: /* declarator: direct_declarator  */
#line 8185 "CParse/parser.y"
                               {
              (yyval.decl) = (yyvsp[0].decl);
	      if (!(yyval.decl).type) (yyval.decl).type = NewStringEmpty();
           }
#line 12961 "CParse/parser.c"
    break;

  case 353: /* declarator: AND notso_direct_declarator  */
#line 8189 "CParse/parser.y"
                                         {
	     (yyval.decl) = (yyvsp[0].decl);
	     (yyval.decl).type = NewStringEmpty();
	     SwigType_add_reference((yyval.decl).type);
	     if ((yyvsp[0].decl).type) {
	       SwigType_push((yyval.decl).type,(yyvsp[0].decl).type);
	       Delete((yyvsp[0].decl).type);
	     }
           }
#line 12975 "CParse/parser.c"
    break;

  case 354: /* declarator: LAND notso_direct_declarator  */
#line 8198 "CParse/parser.y"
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
#line 12991 "CParse/parser.c"
    break;

  case 355: /* declarator: further_member_pointer notso_direct_declarator  */
#line 8209 "CParse/parser.y"
                                                            {     /* swig4ada: 'int C::**p', 'int C::* const &p'. */
	     (yyval.decl) = (yyvsp[0].decl);
	     if ((yyval.decl).type) {
	       SwigType_push((yyvsp[-1].type),(yyval.decl).type);
	       Delete((yyval.decl).type);
	     }
	     (yyval.decl).type = (yyvsp[-1].type);
	   }
#line 13004 "CParse/parser.c"
    break;

  case 356: /* declarator: idcolon DSTAR notso_direct_declarator  */
#line 8217 "CParse/parser.y"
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
#line 13020 "CParse/parser.c"
    break;

  case 357: /* declarator: pointer idcolon DSTAR notso_direct_declarator  */
#line 8228 "CParse/parser.y"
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
#line 13037 "CParse/parser.c"
    break;

  case 358: /* declarator: idcolon DSTAR type_qualifier notso_direct_declarator  */
#line 8243 "CParse/parser.y"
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
#line 13054 "CParse/parser.c"
    break;

  case 359: /* declarator: pointer idcolon DSTAR type_qualifier notso_direct_declarator  */
#line 8255 "CParse/parser.y"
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
#line 13072 "CParse/parser.c"
    break;

  case 360: /* declarator: pointer idcolon DSTAR AND notso_direct_declarator  */
#line 8268 "CParse/parser.y"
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
#line 13087 "CParse/parser.c"
    break;

  case 361: /* declarator: idcolon DSTAR AND notso_direct_declarator  */
#line 8278 "CParse/parser.y"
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
#line 13103 "CParse/parser.c"
    break;

  case 362: /* declarator: pointer ELLIPSIS notso_direct_declarator  */
#line 8292 "CParse/parser.y"
                                                       {
              (yyval.decl) = (yyvsp[0].decl);
	      if ((yyval.decl).type) {
		SwigType_push((yyvsp[-2].type),(yyval.decl).type);
		Delete((yyval.decl).type);
	      }
	      (yyval.decl).type = (yyvsp[-2].type);
	      SwigType_add_variadic((yyval.decl).type);
           }
#line 13117 "CParse/parser.c"
    break;

  case 363: /* declarator: pointer AND ELLIPSIS notso_direct_declarator  */
#line 8301 "CParse/parser.y"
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
#line 13132 "CParse/parser.c"
    break;

  case 364: /* declarator: pointer LAND ELLIPSIS notso_direct_declarator  */
#line 8311 "CParse/parser.y"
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
#line 13147 "CParse/parser.c"
    break;

  case 365: /* declarator: AND ELLIPSIS notso_direct_declarator  */
#line 8321 "CParse/parser.y"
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
#line 13162 "CParse/parser.c"
    break;

  case 366: /* declarator: LAND ELLIPSIS notso_direct_declarator  */
#line 8331 "CParse/parser.y"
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
#line 13179 "CParse/parser.c"
    break;

  case 367: /* declarator: idcolon DSTAR ELLIPSIS notso_direct_declarator  */
#line 8343 "CParse/parser.y"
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
#line 13196 "CParse/parser.c"
    break;

  case 368: /* declarator: pointer idcolon DSTAR ELLIPSIS notso_direct_declarator  */
#line 8355 "CParse/parser.y"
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
#line 13214 "CParse/parser.c"
    break;

  case 369: /* declarator: pointer idcolon DSTAR AND ELLIPSIS notso_direct_declarator  */
#line 8368 "CParse/parser.y"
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
#line 13230 "CParse/parser.c"
    break;

  case 370: /* declarator: pointer idcolon DSTAR LAND ELLIPSIS notso_direct_declarator  */
#line 8379 "CParse/parser.y"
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
#line 13246 "CParse/parser.c"
    break;

  case 371: /* declarator: idcolon DSTAR AND ELLIPSIS notso_direct_declarator  */
#line 8390 "CParse/parser.y"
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
#line 13263 "CParse/parser.c"
    break;

  case 372: /* declarator: idcolon DSTAR LAND ELLIPSIS notso_direct_declarator  */
#line 8402 "CParse/parser.y"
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
#line 13280 "CParse/parser.c"
    break;

  case 373: /* notso_direct_declarator: idcolon  */
#line 8416 "CParse/parser.y"
                                  {
                /* Note: This is non-standard C.  Template declarator is allowed to follow an identifier */
		 (yyval.decl) = default_decl;
                 (yyval.decl).id = Char((yyvsp[0].str));
                  }
#line 13290 "CParse/parser.c"
    break;

  case 374: /* notso_direct_declarator: NOT idcolon  */
#line 8421 "CParse/parser.y"
                                {
		  (yyval.decl) = default_decl;
                  (yyval.decl).id = Char(NewStringf("~%s",(yyvsp[0].str)));
                  }
#line 13299 "CParse/parser.c"
    break;

  case 375: /* notso_direct_declarator: LPAREN idcolon RPAREN  */
#line 8427 "CParse/parser.y"
                                         {
		  (yyval.decl) = default_decl;
                  (yyval.decl).id = Char((yyvsp[-1].str));
                  }
#line 13308 "CParse/parser.c"
    break;

  case 376: /* notso_direct_declarator: LPAREN pointer notso_direct_declarator RPAREN  */
#line 8439 "CParse/parser.y"
                                                                      {
		    (yyval.decl) = (yyvsp[-1].decl);
		    if ((yyval.decl).type) {
		      SwigType_push((yyvsp[-2].type),(yyval.decl).type);
		      Delete((yyval.decl).type);
		    }
		    (yyval.decl).type = (yyvsp[-2].type);
                  }
#line 13321 "CParse/parser.c"
    break;

  case 377: /* notso_direct_declarator: LPAREN idcolon DSTAR declarator RPAREN  */
#line 8447 "CParse/parser.y"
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
#line 13337 "CParse/parser.c"
    break;

  case 378: /* notso_direct_declarator: LPAREN idcolon DSTAR type_qualifier declarator RPAREN  */
#line 8459 "CParse/parser.y"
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
#line 13353 "CParse/parser.c"
    break;

  case 379: /* notso_direct_declarator: LPAREN idcolon DSTAR abstract_declarator RPAREN  */
#line 8470 "CParse/parser.y"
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
#line 13368 "CParse/parser.c"
    break;

  case 380: /* notso_direct_declarator: LPAREN idcolon DSTAR type_qualifier abstract_declarator RPAREN  */
#line 8480 "CParse/parser.y"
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
#line 13384 "CParse/parser.c"
    break;

  case 381: /* notso_direct_declarator: notso_direct_declarator LBRACKET RBRACKET  */
#line 8491 "CParse/parser.y"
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
#line 13400 "CParse/parser.c"
    break;

  case 382: /* notso_direct_declarator: notso_direct_declarator LBRACKET expr RBRACKET  */
#line 8502 "CParse/parser.y"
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
#line 13416 "CParse/parser.c"
    break;

  case 383: /* notso_direct_declarator: notso_direct_declarator LPAREN parms RPAREN  */
#line 8513 "CParse/parser.y"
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
#line 13438 "CParse/parser.c"
    break;

  case 384: /* direct_declarator: idcolon  */
#line 8532 "CParse/parser.y"
                            {
                /* Note: This is non-standard C.  Template declarator is allowed to follow an identifier */
		 (yyval.decl) = default_decl;
                 (yyval.decl).id = Char((yyvsp[0].str));
                  }
#line 13448 "CParse/parser.c"
    break;

  case 385: /* direct_declarator: NOT idcolon  */
#line 8538 "CParse/parser.y"
                                {
		  (yyval.decl) = default_decl;
                  (yyval.decl).id = Char(NewStringf("~%s",(yyvsp[0].str)));
                  }
#line 13457 "CParse/parser.c"
    break;

  case 386: /* direct_declarator: LPAREN pointer direct_declarator RPAREN  */
#line 8551 "CParse/parser.y"
                                                                {
		    (yyval.decl) = (yyvsp[-1].decl);
		    if ((yyval.decl).type) {
		      SwigType_push((yyvsp[-2].type),(yyval.decl).type);
		      Delete((yyval.decl).type);
		    }
		    (yyval.decl).type = (yyvsp[-2].type);
                  }
#line 13470 "CParse/parser.c"
    break;

  case 387: /* direct_declarator: LPAREN pointer direct_declarator type_qualifier RPAREN  */
#line 8563 "CParse/parser.y"
                                                                               {
		    (yyval.decl) = (yyvsp[-2].decl);
		    if ((yyval.decl).type) {
		      SwigType_push((yyval.decl).type,(yyvsp[-1].str));
		      SwigType_push((yyvsp[-3].type),(yyval.decl).type);
		      Delete((yyval.decl).type);
		    }
		    (yyval.decl).type = (yyvsp[-3].type);
                  }
#line 13484 "CParse/parser.c"
    break;

  case 388: /* direct_declarator: LPAREN AND direct_declarator RPAREN  */
#line 8572 "CParse/parser.y"
                                                            {
                    (yyval.decl) = (yyvsp[-1].decl);
		    if (!(yyval.decl).type) {
		      (yyval.decl).type = NewStringEmpty();
		    }
		    SwigType_add_reference((yyval.decl).type);
                  }
#line 13496 "CParse/parser.c"
    break;

  case 389: /* direct_declarator: LPAREN LAND direct_declarator RPAREN  */
#line 8579 "CParse/parser.y"
                                                             {
                    (yyval.decl) = (yyvsp[-1].decl);
		    if (!(yyval.decl).type) {
		      (yyval.decl).type = NewStringEmpty();
		    }
		    SwigType_add_rvalue_reference((yyval.decl).type);
                  }
#line 13508 "CParse/parser.c"
    break;

  case 390: /* direct_declarator: LPAREN idcolon DSTAR declarator RPAREN  */
#line 8586 "CParse/parser.y"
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
#line 13524 "CParse/parser.c"
    break;

  case 391: /* direct_declarator: LPAREN idcolon DSTAR type_qualifier declarator RPAREN  */
#line 8597 "CParse/parser.y"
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
#line 13541 "CParse/parser.c"
    break;

  case 392: /* direct_declarator: LPAREN idcolon DSTAR abstract_declarator RPAREN  */
#line 8609 "CParse/parser.y"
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
#line 13557 "CParse/parser.c"
    break;

  case 393: /* direct_declarator: LPAREN idcolon DSTAR type_qualifier abstract_declarator RPAREN  */
#line 8620 "CParse/parser.y"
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
#line 13574 "CParse/parser.c"
    break;

  case 394: /* direct_declarator: direct_declarator LBRACKET RBRACKET  */
#line 8632 "CParse/parser.y"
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
#line 13590 "CParse/parser.c"
    break;

  case 395: /* direct_declarator: direct_declarator LBRACKET expr RBRACKET  */
#line 8643 "CParse/parser.y"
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
#line 13606 "CParse/parser.c"
    break;

  case 396: /* direct_declarator: direct_declarator LPAREN parms RPAREN  */
#line 8654 "CParse/parser.y"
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
#line 13628 "CParse/parser.c"
    break;

  case 397: /* direct_declarator: OPERATOR ID LPAREN parms RPAREN  */
#line 8676 "CParse/parser.y"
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
#line 13644 "CParse/parser.c"
    break;

  case 398: /* abstract_declarator: pointer variadic_opt  */
#line 8689 "CParse/parser.y"
                                           {
		    (yyval.decl) = default_decl;
		    (yyval.decl).type = (yyvsp[-1].type);
		    if ((yyvsp[0].intvalue)) SwigType_add_variadic((yyval.decl).type);
                  }
#line 13654 "CParse/parser.c"
    break;

  case 399: /* abstract_declarator: pointer direct_abstract_declarator  */
#line 8694 "CParse/parser.y"
                                                       { 
                     (yyval.decl) = (yyvsp[0].decl);
                     SwigType_push((yyvsp[-1].type),(yyvsp[0].decl).type);
		     (yyval.decl).type = (yyvsp[-1].type);
		     Delete((yyvsp[0].decl).type);
                  }
#line 13665 "CParse/parser.c"
    break;

  case 400: /* abstract_declarator: pointer AND variadic_opt  */
#line 8700 "CParse/parser.y"
                                             {
		    (yyval.decl) = default_decl;
		    (yyval.decl).type = (yyvsp[-2].type);
		    SwigType_add_reference((yyval.decl).type);
		    if ((yyvsp[0].intvalue)) SwigType_add_variadic((yyval.decl).type);
		  }
#line 13676 "CParse/parser.c"
    break;

  case 401: /* abstract_declarator: pointer LAND variadic_opt  */
#line 8706 "CParse/parser.y"
                                              {
		    (yyval.decl) = default_decl;
		    (yyval.decl).type = (yyvsp[-2].type);
		    SwigType_add_rvalue_reference((yyval.decl).type);
		    if ((yyvsp[0].intvalue)) SwigType_add_variadic((yyval.decl).type);
		  }
#line 13687 "CParse/parser.c"
    break;

  case 402: /* abstract_declarator: pointer AND direct_abstract_declarator  */
#line 8712 "CParse/parser.y"
                                                           {
		    (yyval.decl) = (yyvsp[0].decl);
		    SwigType_add_reference((yyvsp[-2].type));
		    if ((yyval.decl).type) {
		      SwigType_push((yyvsp[-2].type),(yyval.decl).type);
		      Delete((yyval.decl).type);
		    }
		    (yyval.decl).type = (yyvsp[-2].type);
                  }
#line 13701 "CParse/parser.c"
    break;

  case 403: /* abstract_declarator: pointer LAND direct_abstract_declarator  */
#line 8721 "CParse/parser.y"
                                                            {
		    (yyval.decl) = (yyvsp[0].decl);
		    SwigType_add_rvalue_reference((yyvsp[-2].type));
		    if ((yyval.decl).type) {
		      SwigType_push((yyvsp[-2].type),(yyval.decl).type);
		      Delete((yyval.decl).type);
		    }
		    (yyval.decl).type = (yyvsp[-2].type);
                  }
#line 13715 "CParse/parser.c"
    break;

  case 405: /* abstract_declarator: AND direct_abstract_declarator  */
#line 8731 "CParse/parser.y"
                                                   {
		    (yyval.decl) = (yyvsp[0].decl);
		    (yyval.decl).type = NewStringEmpty();
		    SwigType_add_reference((yyval.decl).type);
		    if ((yyvsp[0].decl).type) {
		      SwigType_push((yyval.decl).type,(yyvsp[0].decl).type);
		      Delete((yyvsp[0].decl).type);
		    }
                  }
#line 13729 "CParse/parser.c"
    break;

  case 406: /* abstract_declarator: LAND direct_abstract_declarator  */
#line 8740 "CParse/parser.y"
                                                    {
		    (yyval.decl) = (yyvsp[0].decl);
		    (yyval.decl).type = NewStringEmpty();
		    SwigType_add_rvalue_reference((yyval.decl).type);
		    if ((yyvsp[0].decl).type) {
		      SwigType_push((yyval.decl).type,(yyvsp[0].decl).type);
		      Delete((yyvsp[0].decl).type);
		    }
                  }
#line 13743 "CParse/parser.c"
    break;

  case 407: /* abstract_declarator: AND variadic_opt  */
#line 8749 "CParse/parser.y"
                                     {
		    (yyval.decl) = default_decl;
                    (yyval.decl).type = NewStringEmpty();
		    SwigType_add_reference((yyval.decl).type);
		    if ((yyvsp[0].intvalue)) SwigType_add_variadic((yyval.decl).type);
                  }
#line 13754 "CParse/parser.c"
    break;

  case 408: /* abstract_declarator: LAND variadic_opt  */
#line 8755 "CParse/parser.y"
                                      {
		    (yyval.decl) = default_decl;
                    (yyval.decl).type = NewStringEmpty();
		    SwigType_add_rvalue_reference((yyval.decl).type);
		    if ((yyvsp[0].intvalue)) SwigType_add_variadic((yyval.decl).type);
                  }
#line 13765 "CParse/parser.c"
    break;

  case 409: /* abstract_declarator: idcolon DSTAR  */
#line 8761 "CParse/parser.y"
                                  { 
		    (yyval.decl) = default_decl;
		    (yyval.decl).type = NewStringEmpty();
                    SwigType_add_memberpointer((yyval.decl).type,(yyvsp[-1].str));
      	          }
#line 13775 "CParse/parser.c"
    break;

  case 410: /* abstract_declarator: idcolon DSTAR type_qualifier  */
#line 8766 "CParse/parser.y"
                                                 {
		    (yyval.decl) = default_decl;
		    (yyval.decl).type = NewStringEmpty();
		    SwigType_add_memberpointer((yyval.decl).type, (yyvsp[-2].str));
		    SwigType_push((yyval.decl).type, (yyvsp[0].str));
		  }
#line 13786 "CParse/parser.c"
    break;

  case 411: /* abstract_declarator: pointer idcolon DSTAR  */
#line 8772 "CParse/parser.y"
                                          { 
		    (yyval.decl) = default_decl;
		    SwigType *t = NewStringEmpty();
                    (yyval.decl).type = (yyvsp[-2].type);
		    SwigType_add_memberpointer(t,(yyvsp[-1].str));
		    SwigType_push((yyval.decl).type,t);
		    Delete(t);
                  }
#line 13799 "CParse/parser.c"
    break;

  case 412: /* abstract_declarator: pointer idcolon DSTAR direct_abstract_declarator  */
#line 8780 "CParse/parser.y"
                                                                     { 
		    (yyval.decl) = (yyvsp[0].decl);
		    SwigType_add_memberpointer((yyvsp[-3].type),(yyvsp[-2].str));
		    if ((yyval.decl).type) {
		      SwigType_push((yyvsp[-3].type),(yyval.decl).type);
		      Delete((yyval.decl).type);
		    }
		    (yyval.decl).type = (yyvsp[-3].type);
                  }
#line 13813 "CParse/parser.c"
    break;

  case 413: /* direct_abstract_declarator: direct_abstract_declarator LBRACKET RBRACKET  */
#line 8791 "CParse/parser.y"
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
#line 13829 "CParse/parser.c"
    break;

  case 414: /* direct_abstract_declarator: direct_abstract_declarator LBRACKET expr RBRACKET  */
#line 8802 "CParse/parser.y"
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
#line 13845 "CParse/parser.c"
    break;

  case 415: /* direct_abstract_declarator: LBRACKET RBRACKET  */
#line 8813 "CParse/parser.y"
                                      { 
		    (yyval.decl) = default_decl;
		    (yyval.decl).type = NewStringEmpty();
		    SwigType_add_array((yyval.decl).type,"");
                  }
#line 13855 "CParse/parser.c"
    break;

  case 416: /* direct_abstract_declarator: LBRACKET expr RBRACKET  */
#line 8818 "CParse/parser.y"
                                           { 
		    (yyval.decl) = default_decl;
		    (yyval.decl).type = NewStringEmpty();
		    SwigType_add_array((yyval.decl).type,(yyvsp[-1].dtype).val);
		  }
#line 13865 "CParse/parser.c"
    break;

  case 417: /* direct_abstract_declarator: LPAREN abstract_declarator RPAREN  */
#line 8823 "CParse/parser.y"
                                                      {
                    (yyval.decl) = (yyvsp[-1].decl);
		  }
#line 13873 "CParse/parser.c"
    break;

  case 418: /* direct_abstract_declarator: direct_abstract_declarator LPAREN parms RPAREN  */
#line 8826 "CParse/parser.y"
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
#line 13907 "CParse/parser.c"
    break;

  case 419: /* direct_abstract_declarator: direct_abstract_declarator LPAREN parms RPAREN qualifiers_of_a_type  */
#line 8855 "CParse/parser.y"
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
#line 13930 "CParse/parser.c"
    break;

  case 420: /* direct_abstract_declarator: LPAREN parms RPAREN  */
#line 8873 "CParse/parser.y"
                                        {
		    (yyval.decl) = default_decl;
                    (yyval.decl).type = NewStringEmpty();
                    SwigType_add_function((yyval.decl).type,(yyvsp[-1].pl));
		    (yyval.decl).parms = (yyvsp[-1].pl);
		    (yyval.decl).have_parms = 1;
                  }
#line 13942 "CParse/parser.c"
    break;

  case 421: /* direct_abstract_declarator: LPAREN parms RPAREN qualifiers_of_a_type  */
#line 8880 "CParse/parser.y"
                                                             {
		    /* swig4ada: the type of a member function, 'int (int) const'. */
		    (yyval.decl) = default_decl;
                    (yyval.decl).type = NewStringEmpty();
                    SwigType_add_function((yyval.decl).type,(yyvsp[-2].pl));
		    SwigType_push((yyval.decl).type, (yyvsp[0].dtype).qualifier);
		    (yyval.decl).parms = (yyvsp[-2].pl);
		    (yyval.decl).have_parms = 1;
                  }
#line 13956 "CParse/parser.c"
    break;

  case 422: /* pointer: pointer STAR type_qualifier  */
#line 8892 "CParse/parser.y"
                                             {
	     (yyval.type) = (yyvsp[-2].type);
             SwigType_add_pointer((yyval.type));
	     SwigType_push((yyval.type),(yyvsp[0].str));
           }
#line 13966 "CParse/parser.c"
    break;

  case 423: /* pointer: pointer STAR  */
#line 8897 "CParse/parser.y"
                              {
	     (yyval.type) = (yyvsp[-1].type);
	     SwigType_add_pointer((yyval.type));
	   }
#line 13975 "CParse/parser.c"
    break;

  case 424: /* pointer: STAR type_qualifier  */
#line 8901 "CParse/parser.y"
                                 {
	     (yyval.type) = NewStringEmpty();
	     SwigType_add_pointer((yyval.type));
	     SwigType_push((yyval.type),(yyvsp[0].str));
           }
#line 13985 "CParse/parser.c"
    break;

  case 425: /* pointer: STAR  */
#line 8906 "CParse/parser.y"
                  {
	     (yyval.type) = NewStringEmpty();
	     SwigType_add_pointer((yyval.type));
           }
#line 13994 "CParse/parser.c"
    break;

  case 426: /* further_member_pointer: idcolon DSTAR member_pointer_tail  */
#line 8916 "CParse/parser.y"
                                                           {
	     (yyval.type) = NewStringEmpty();
	     SwigType_add_memberpointer((yyval.type),(yyvsp[-2].str));
	     SwigType_push((yyval.type),(yyvsp[0].type));
	     Delete((yyvsp[0].type));
           }
#line 14005 "CParse/parser.c"
    break;

  case 427: /* further_member_pointer: pointer idcolon DSTAR member_pointer_tail  */
#line 8922 "CParse/parser.y"
                                                       {
	     (yyval.type) = (yyvsp[-3].type);
	     SwigType_add_memberpointer((yyval.type),(yyvsp[-2].str));
	     SwigType_push((yyval.type),(yyvsp[0].type));
	     Delete((yyvsp[0].type));
           }
#line 14016 "CParse/parser.c"
    break;

  case 429: /* member_pointer_tail: pointer AND  */
#line 8931 "CParse/parser.y"
                         {
	     (yyval.type) = (yyvsp[-1].type);
	     SwigType_add_reference((yyval.type));
           }
#line 14025 "CParse/parser.c"
    break;

  case 430: /* member_pointer_tail: type_qualifier AND  */
#line 8935 "CParse/parser.y"
                                {
	     (yyval.type) = (yyvsp[-1].str);
	     SwigType_add_reference((yyval.type));
           }
#line 14034 "CParse/parser.c"
    break;

  case 431: /* member_pointer_tail: type_qualifier pointer  */
#line 8939 "CParse/parser.y"
                                    {
	     (yyval.type) = (yyvsp[-1].str);
	     SwigType_push((yyval.type),(yyvsp[0].type));
	     Delete((yyvsp[0].type));
           }
#line 14044 "CParse/parser.c"
    break;

  case 432: /* member_pointer_tail: type_qualifier pointer AND  */
#line 8944 "CParse/parser.y"
                                        {
	     (yyval.type) = (yyvsp[-2].str);
	     SwigType_push((yyval.type),(yyvsp[-1].type));
	     SwigType_add_reference((yyval.type));
	     Delete((yyvsp[-1].type));
           }
#line 14055 "CParse/parser.c"
    break;

  case 434: /* unnamed_declarator: direct_abstract_declarator ELLIPSIS  */
#line 8953 "CParse/parser.y"
                                                 {     /* A pack of the types of functions, 'T (int)...'. */
	     (yyval.decl) = (yyvsp[-1].decl);
	     SwigType_add_variadic((yyval.decl).type);
           }
#line 14064 "CParse/parser.c"
    break;

  case 435: /* unnamed_declarator: idcolon DSTAR AND  */
#line 8957 "CParse/parser.y"
                               {     /* 'int C::*&' */
	     (yyval.decl) = default_decl;
	     (yyval.decl).type = NewStringEmpty();
	     SwigType_add_memberpointer((yyval.decl).type,(yyvsp[-2].str));
	     SwigType_add_reference((yyval.decl).type);
           }
#line 14075 "CParse/parser.c"
    break;

  case 436: /* unnamed_declarator: pointer idcolon DSTAR AND  */
#line 8963 "CParse/parser.y"
                                       {
	     (yyval.decl) = default_decl;
	     (yyval.decl).type = (yyvsp[-3].type);
	     SwigType_add_memberpointer((yyval.decl).type,(yyvsp[-2].str));
	     SwigType_add_reference((yyval.decl).type);
           }
#line 14086 "CParse/parser.c"
    break;

  case 437: /* unnamed_declarator: idcolon DSTAR direct_abstract_declarator  */
#line 8969 "CParse/parser.y"
                                                      {     /* 'int C::* [3]' */
	     (yyval.decl) = (yyvsp[0].decl);
	     SwigType *t = NewStringEmpty();
	     SwigType_add_memberpointer(t,(yyvsp[-2].str));
	     SwigType_push(t,(yyval.decl).type);
	     Delete((yyval.decl).type);
	     (yyval.decl).type = t;
           }
#line 14099 "CParse/parser.c"
    break;

  case 438: /* unnamed_declarator: idcolon DSTAR type_qualifier direct_abstract_declarator  */
#line 8977 "CParse/parser.y"
                                                                     {
	     (yyval.decl) = (yyvsp[0].decl);
	     SwigType *t = NewStringEmpty();
	     SwigType_add_memberpointer(t,(yyvsp[-3].str));
	     SwigType_push(t,(yyvsp[-1].str));
	     SwigType_push(t,(yyval.decl).type);
	     Delete((yyval.decl).type);
	     (yyval.decl).type = t;
           }
#line 14113 "CParse/parser.c"
    break;

  case 439: /* unnamed_declarator: further_member_pointer  */
#line 8986 "CParse/parser.y"
                                    {
	     (yyval.decl) = default_decl;
	     (yyval.decl).type = (yyvsp[0].type);
           }
#line 14122 "CParse/parser.c"
    break;

  case 440: /* unnamed_declarator: further_member_pointer direct_abstract_declarator  */
#line 8990 "CParse/parser.y"
                                                               {
	     (yyval.decl) = (yyvsp[0].decl);
	     SwigType_push((yyvsp[-1].type),(yyval.decl).type);
	     Delete((yyval.decl).type);
	     (yyval.decl).type = (yyvsp[-1].type);
           }
#line 14133 "CParse/parser.c"
    break;

  case 442: /* qualifiers_of_a_type: noexcept_of_a_type  */
#line 9002 "CParse/parser.y"
                                    {
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).qualifier = NewStringEmpty();
		  if ((yyvsp[0].intvalue)) swig4ada_add_noexcept((yyval.dtype).qualifier);
	       }
#line 14143 "CParse/parser.c"
    break;

  case 443: /* qualifiers_of_a_type: cv_ref_qualifier noexcept_of_a_type  */
#line 9007 "CParse/parser.y"
                                                     {
		  (yyval.dtype) = (yyvsp[-1].dtype);
		  if ((yyvsp[0].intvalue)) swig4ada_add_noexcept((yyval.dtype).qualifier);
	       }
#line 14152 "CParse/parser.c"
    break;

  case 444: /* noexcept_of_a_type: NOEXCEPT  */
#line 9013 "CParse/parser.y"
                                        { (yyval.intvalue) = 1; }
#line 14158 "CParse/parser.c"
    break;

  case 445: /* noexcept_of_a_type: NOEXCEPT LPAREN expr RPAREN  */
#line 9014 "CParse/parser.y"
                                             { (yyval.intvalue) = (yyvsp[-1].dtype).val && Equal((yyvsp[-1].dtype).val, "true"); }
#line 14164 "CParse/parser.c"
    break;

  case 446: /* cv_ref_qualifier: type_qualifier  */
#line 9018 "CParse/parser.y"
                                  {
		  (yyval.dtype).qualifier = (yyvsp[0].str);
	       }
#line 14172 "CParse/parser.c"
    break;

  case 447: /* cv_ref_qualifier: type_qualifier ref_qualifier  */
#line 9021 "CParse/parser.y"
                                              {
		  (yyval.dtype).qualifier = (yyvsp[-1].str);
		  (yyval.dtype).refqualifier = (yyvsp[0].str);
		  SwigType_push((yyval.dtype).qualifier, (yyvsp[0].str));
	       }
#line 14182 "CParse/parser.c"
    break;

  case 448: /* cv_ref_qualifier: ref_qualifier  */
#line 9026 "CParse/parser.y"
                               {
		  (yyval.dtype).qualifier = NewStringEmpty();
		  (yyval.dtype).refqualifier = (yyvsp[0].str);
		  SwigType_push((yyval.dtype).qualifier, (yyvsp[0].str));
	       }
#line 14192 "CParse/parser.c"
    break;

  case 449: /* ref_qualifier: AND  */
#line 9033 "CParse/parser.y"
                    {
	          (yyval.str) = NewStringEmpty();
	          SwigType_add_reference((yyval.str));
	       }
#line 14201 "CParse/parser.c"
    break;

  case 450: /* ref_qualifier: LAND  */
#line 9037 "CParse/parser.y"
                      {
	          (yyval.str) = NewStringEmpty();
	          SwigType_add_rvalue_reference((yyval.str));
	       }
#line 14210 "CParse/parser.c"
    break;

  case 451: /* type_qualifier: type_qualifier_raw  */
#line 9043 "CParse/parser.y"
                                    {
	          (yyval.str) = NewStringEmpty();
	          if ((yyvsp[0].id)) SwigType_add_qualifier((yyval.str),(yyvsp[0].id));
               }
#line 14219 "CParse/parser.c"
    break;

  case 452: /* type_qualifier: type_qualifier type_qualifier_raw  */
#line 9047 "CParse/parser.y"
                                                       {
		  (yyval.str) = (yyvsp[-1].str);
	          if ((yyvsp[0].id)) SwigType_add_qualifier((yyval.str),(yyvsp[0].id));
               }
#line 14228 "CParse/parser.c"
    break;

  case 453: /* type_qualifier_raw: CONST_QUAL  */
#line 9053 "CParse/parser.y"
                                 { (yyval.id) = "const"; }
#line 14234 "CParse/parser.c"
    break;

  case 454: /* type_qualifier_raw: VOLATILE  */
#line 9054 "CParse/parser.y"
                               { (yyval.id) = "volatile"; }
#line 14240 "CParse/parser.c"
    break;

  case 455: /* type_qualifier_raw: REGISTER  */
#line 9055 "CParse/parser.y"
                               { (yyval.id) = 0; }
#line 14246 "CParse/parser.c"
    break;

  case 456: /* type: rawtype  */
#line 9061 "CParse/parser.y"
                                    {
                   (yyval.type) = (yyvsp[0].type);
                   Replace((yyval.type),"typename ","", DOH_REPLACE_ANY);
                }
#line 14255 "CParse/parser.c"
    break;

  case 457: /* rawtype: type_qualifier type_right  */
#line 9067 "CParse/parser.y"
                                           {
                   (yyval.type) = (yyvsp[0].type);
	           qualify_type((yyval.type),(yyvsp[-1].str));
               }
#line 14264 "CParse/parser.c"
    break;

  case 459: /* rawtype: type_right type_qualifier  */
#line 9072 "CParse/parser.y"
                                           {
		  (yyval.type) = (yyvsp[-1].type);
	          qualify_type((yyval.type),(yyvsp[0].str));
	       }
#line 14273 "CParse/parser.c"
    break;

  case 460: /* rawtype: type_right CONSTEXPR  */
#line 9076 "CParse/parser.y"
                                      {
		  /* swig4ada: the specifiers of a declaration may come in any order, and 'constexpr' after the type is
		     as it is ahead of it. Upstream's grammar has it ahead alone, and took the other for a syntax error,
		     which ended the reading of the header. */
		  (yyval.type) = (yyvsp[-1].type);
		  constexpr_after_type = 1;
	       }
#line 14285 "CParse/parser.c"
    break;

  case 461: /* rawtype: type_qualifier type_right type_qualifier  */
#line 9083 "CParse/parser.y"
                                                                                            {
		  (yyval.type) = (yyvsp[-1].type);
	          qualify_type((yyval.type),(yyvsp[0].str));
	          qualify_type((yyval.type),(yyvsp[-2].str));
	       }
#line 14295 "CParse/parser.c"
    break;

  case 462: /* rawtype: rawtype ELLIPSIS  */
#line 9088 "CParse/parser.y"
                                      {
		  (yyval.type) = (yyvsp[-1].type);
		  SwigType_add_variadic((yyval.type));
	       }
#line 14304 "CParse/parser.c"
    break;

  case 466: /* type_right: c_enum_key idcolon  */
#line 9097 "CParse/parser.y"
                                    { (yyval.type) = NewStringf("enum %s", (yyvsp[0].str)); }
#line 14310 "CParse/parser.c"
    break;

  case 467: /* type_right: idcolon  */
#line 9099 "CParse/parser.y"
                                   {
		  (yyval.type) = (yyvsp[0].str);
               }
#line 14318 "CParse/parser.c"
    break;

  case 468: /* type_right: cpptype idcolon  */
#line 9102 "CParse/parser.y"
                                           {
		 (yyval.type) = NewStringf("%s %s", (yyvsp[-1].type), (yyvsp[0].str));
               }
#line 14326 "CParse/parser.c"
    break;

  case 471: /* decltype: decltype_alone NONID DCOLON idtemplatetemplate  */
#line 9111 "CParse/parser.y"
                                                                {
		 (yyval.type) = NewStringf("%s::%s", (yyvsp[-3].type), (yyvsp[0].str));
	       }
#line 14334 "CParse/parser.c"
    break;

  case 472: /* decltype: decltype_alone NONID DCOLON idtemplatetemplate idcolontail  */
#line 9114 "CParse/parser.y"
                                                                            {
		 (yyval.type) = NewStringf("%s::%s%s", (yyvsp[-4].type), (yyvsp[-1].str), (yyvsp[0].str));
		 Delete((yyvsp[0].str));
	       }
#line 14343 "CParse/parser.c"
    break;

  case 473: /* @17: %empty  */
#line 9120 "CParse/parser.y"
                                      {
		 (yyval.str) = get_raw_text_balanced('(', ')');
		 if (!(yyval.str)) {     /* swig4ada: at the line of it, and not at the end of the input. */
		   Swig_error(cparse_file, cparse_line, "Missing ')'. Reached end of input.\n");
		   Exit(EXIT_FAILURE);
		 }
	       }
#line 14355 "CParse/parser.c"
    break;

  case 474: /* @18: %empty  */
#line 9126 "CParse/parser.y"
                                 {
		 (yyval.intvalue) = bracket_depth();     /* swig4ada */
	       }
#line 14363 "CParse/parser.c"
    break;

  case 475: /* decltype_alone: DECLTYPE LPAREN @17 @18 decltypeexpr  */
#line 9128 "CParse/parser.y"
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
#line 14382 "CParse/parser.c"
    break;

  case 476: /* decltypeexpr: expr RPAREN  */
#line 9144 "CParse/parser.y"
                             {
		 (yyval.type) = deduce_type(&(yyvsp[-1].dtype));
	       }
#line 14390 "CParse/parser.c"
    break;

  case 477: /* decltypeexpr: error  */
#line 9147 "CParse/parser.y"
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
#line 14410 "CParse/parser.c"
    break;

  case 478: /* primitive_type: primitive_type_list  */
#line 9164 "CParse/parser.y"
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
#line 14439 "CParse/parser.c"
    break;

  case 480: /* primitive_type_list: type_specifier primitive_type_list  */
#line 9191 "CParse/parser.y"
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
#line 14495 "CParse/parser.c"
    break;

  case 481: /* type_specifier: TYPE_INT  */
#line 9245 "CParse/parser.y"
                          { 
		    (yyval.ptype).type = NewString("int");
                    (yyval.ptype).us = 0;
               }
#line 14504 "CParse/parser.c"
    break;

  case 482: /* type_specifier: TYPE_SHORT  */
#line 9249 "CParse/parser.y"
                            { 
                    (yyval.ptype).type = NewString("short");
                    (yyval.ptype).us = 0;
                }
#line 14513 "CParse/parser.c"
    break;

  case 483: /* type_specifier: TYPE_LONG  */
#line 9253 "CParse/parser.y"
                           { 
                    (yyval.ptype).type = NewString("long");
                    (yyval.ptype).us = 0;
                }
#line 14522 "CParse/parser.c"
    break;

  case 484: /* type_specifier: TYPE_CHAR  */
#line 9257 "CParse/parser.y"
                           { 
                    (yyval.ptype).type = NewString("char");
                    (yyval.ptype).us = 0;
                }
#line 14531 "CParse/parser.c"
    break;

  case 485: /* type_specifier: TYPE_WCHAR  */
#line 9261 "CParse/parser.y"
                            { 
                    (yyval.ptype).type = NewString("wchar_t");
                    (yyval.ptype).us = 0;
                }
#line 14540 "CParse/parser.c"
    break;

  case 486: /* type_specifier: TYPE_FLOAT  */
#line 9265 "CParse/parser.y"
                            { 
                    (yyval.ptype).type = NewString("float");
                    (yyval.ptype).us = 0;
                }
#line 14549 "CParse/parser.c"
    break;

  case 487: /* type_specifier: TYPE_DOUBLE  */
#line 9269 "CParse/parser.y"
                             { 
                    (yyval.ptype).type = NewString("double");
                    (yyval.ptype).us = 0;
                }
#line 14558 "CParse/parser.c"
    break;

  case 488: /* type_specifier: TYPE_SIGNED  */
#line 9273 "CParse/parser.y"
                             { 
                    (yyval.ptype).us = NewString("signed");
                    (yyval.ptype).type = 0;
                }
#line 14567 "CParse/parser.c"
    break;

  case 489: /* type_specifier: TYPE_UNSIGNED  */
#line 9277 "CParse/parser.y"
                               { 
                    (yyval.ptype).us = NewString("unsigned");
                    (yyval.ptype).type = 0;
                }
#line 14576 "CParse/parser.c"
    break;

  case 490: /* type_specifier: TYPE_COMPLEX  */
#line 9281 "CParse/parser.y"
                              { 
                    (yyval.ptype).type = NewString("_Complex");
                    (yyval.ptype).us = 0;
                }
#line 14585 "CParse/parser.c"
    break;

  case 491: /* type_specifier: TYPE_NON_ISO_INT8  */
#line 9285 "CParse/parser.y"
                                   { 
                    (yyval.ptype).type = NewString("__int8");
                    (yyval.ptype).us = 0;
                }
#line 14594 "CParse/parser.c"
    break;

  case 492: /* type_specifier: TYPE_NON_ISO_INT16  */
#line 9289 "CParse/parser.y"
                                    { 
                    (yyval.ptype).type = NewString("__int16");
                    (yyval.ptype).us = 0;
                }
#line 14603 "CParse/parser.c"
    break;

  case 493: /* type_specifier: TYPE_NON_ISO_INT32  */
#line 9293 "CParse/parser.y"
                                    { 
                    (yyval.ptype).type = NewString("__int32");
                    (yyval.ptype).us = 0;
                }
#line 14612 "CParse/parser.c"
    break;

  case 494: /* type_specifier: TYPE_NON_ISO_INT64  */
#line 9297 "CParse/parser.y"
                                    { 
                    (yyval.ptype).type = NewString("__int64");
                    (yyval.ptype).us = 0;
                }
#line 14621 "CParse/parser.c"
    break;

  case 499: /* deleted_definition: DELETE_KW  */
#line 9312 "CParse/parser.y"
                               {
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = NewString("delete");
		  (yyval.dtype).type = T_STRING;
		}
#line 14631 "CParse/parser.c"
    break;

  case 500: /* explicit_default: DEFAULT  */
#line 9320 "CParse/parser.y"
                           {
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = NewString("default");
		  (yyval.dtype).type = T_STRING;
		}
#line 14641 "CParse/parser.c"
    break;

  case 502: /* ename: %empty  */
#line 9330 "CParse/parser.y"
                         { (yyval.id) = 0; }
#line 14647 "CParse/parser.c"
    break;

  case 509: /* enumlist: enumlist_item  */
#line 9355 "CParse/parser.y"
                                {
		  Setattr((yyvsp[0].node),"_last",(yyvsp[0].node));
		  (yyval.node) = (yyvsp[0].node);
		}
#line 14656 "CParse/parser.c"
    break;

  case 510: /* enumlist: enumlist_item DOXYGENPOSTSTRING  */
#line 9359 "CParse/parser.y"
                                                  {
		  Setattr((yyvsp[-1].node),"_last",(yyvsp[-1].node));
		  set_comment((yyvsp[-1].node), (yyvsp[0].str));
		  (yyval.node) = (yyvsp[-1].node);
		}
#line 14666 "CParse/parser.c"
    break;

  case 511: /* enumlist: enumlist_item DOXYGENSTRING  */
#line 9364 "CParse/parser.y"
                                              {
		  Setattr((yyvsp[-1].node), "_last", (yyvsp[-1].node));
		  /* Misplaced doxygen string, attach it to previous parameter, like Doxygen does */
		  set_comment((yyvsp[-1].node), (yyvsp[0].str));
		  (yyval.node) = (yyvsp[-1].node);
		}
#line 14677 "CParse/parser.c"
    break;

  case 512: /* enumlist: enumlist_item COMMA enumlist  */
#line 9370 "CParse/parser.y"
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
#line 14692 "CParse/parser.c"
    break;

  case 513: /* enumlist: enumlist_item DOXYGENPOSTSTRING COMMA enumlist  */
#line 9380 "CParse/parser.y"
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
#line 14708 "CParse/parser.c"
    break;

  case 514: /* enumlist: enumlist_item COMMA DOXYGENPOSTSTRING enumlist  */
#line 9391 "CParse/parser.y"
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
#line 14724 "CParse/parser.c"
    break;

  case 515: /* enumlist: optional_ignored_defines  */
#line 9402 "CParse/parser.y"
                                           {
		  (yyval.node) = 0;
		}
#line 14732 "CParse/parser.c"
    break;

  case 516: /* enumlist_item: optional_ignored_defines edecl_with_dox optional_ignored_defines  */
#line 9407 "CParse/parser.y"
                                                                                   {
		  (yyval.node) = (yyvsp[-1].node);
		}
#line 14740 "CParse/parser.c"
    break;

  case 518: /* edecl_with_dox: DOXYGENSTRING edecl  */
#line 9413 "CParse/parser.y"
                                      {
		  (yyval.node) = (yyvsp[0].node);
		  set_comment((yyvsp[0].node), (yyvsp[-1].str));
		}
#line 14749 "CParse/parser.c"
    break;

  case 519: /* edecl: identifier  */
#line 9419 "CParse/parser.y"
                             {
		   SwigType *type = NewSwigType(T_INT);
		   (yyval.node) = new_node("enumitem");
		   Setattr((yyval.node),"name",(yyvsp[0].id));
		   Setattr((yyval.node),"type",type);
		   SetFlag((yyval.node),"feature:immutable");
		   Delete(type);
		 }
#line 14762 "CParse/parser.c"
    break;

  case 520: /* edecl: identifier EQUAL optional_enum_value_defines etype  */
#line 9427 "CParse/parser.y"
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
#line 14784 "CParse/parser.c"
    break;

  case 521: /* etype: expr  */
#line 9446 "CParse/parser.y"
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
#line 14803 "CParse/parser.c"
    break;

  case 523: /* expr: type  */
#line 9465 "CParse/parser.y"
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
#line 14839 "CParse/parser.c"
    break;

  case 526: /* exprmem: idcolon ARROW ID  */
#line 9504 "CParse/parser.y"
                                  {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s->%s", (yyvsp[-2].str), (yyvsp[0].id));
	       }
#line 14848 "CParse/parser.c"
    break;

  case 527: /* exprmem: exprmem ARROW ID  */
#line 9508 "CParse/parser.y"
                                      {
		 (yyval.dtype) = (yyvsp[-2].dtype);
		 Printf((yyval.dtype).val, "->%s", (yyvsp[0].id));
	       }
#line 14857 "CParse/parser.c"
    break;

  case 528: /* exprmem: idcolon PERIOD ID  */
#line 9512 "CParse/parser.y"
                                   {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s.%s", (yyvsp[-2].str), (yyvsp[0].id));
	       }
#line 14866 "CParse/parser.c"
    break;

  case 529: /* exprmem: exprmem PERIOD ID  */
#line 9516 "CParse/parser.y"
                                       {
		 (yyval.dtype) = (yyvsp[-2].dtype);
		 Printf((yyval.dtype).val, ".%s", (yyvsp[0].id));
	       }
#line 14875 "CParse/parser.c"
    break;

  case 530: /* exprmem: exprmem LPAREN  */
#line 9520 "CParse/parser.y"
                                    {
		 if (skip_balanced('(', ')') < 0) Exit(EXIT_FAILURE);
		 (yyval.dtype) = (yyvsp[-1].dtype);
		 append_expr_from_scanner((yyval.dtype).val);
	       }
#line 14885 "CParse/parser.c"
    break;

  case 531: /* exprmem: LAMBDA  */
#line 9525 "CParse/parser.y"
                        {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).type = T_UNKNOWN;
		 (yyval.dtype).val = NewString((yyvsp[0].id));
		 swig4ada_part_the_brackets((yyval.dtype).val);
	       }
#line 14896 "CParse/parser.c"
    break;

  case 532: /* exprmem: NAMED_CAST less_valparms_greater opens_a_call  */
#line 9531 "CParse/parser.y"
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
#line 14915 "CParse/parser.c"
    break;

  case 533: /* exprmem: NAME_LPAREN idcolon RPAREN LPAREN  */
#line 9545 "CParse/parser.y"
                                                   {     /* swig4ada: '(L::max) ()' */
		 SwigType *qty = Swig_symbol_type_qualify((yyvsp[-2].str), 0);
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).type = T_UNKNOWN;
		 if (skip_balanced('(', ')') < 0) Exit(EXIT_FAILURE);
		 (yyval.dtype).val = NewStringf("(%s)", SwigType_namestr(qty));
		 append_expr_from_scanner((yyval.dtype).val);
		 Delete(qty);
	       }
#line 14929 "CParse/parser.c"
    break;

  case 534: /* exprmem: type opens_a_call  */
#line 9554 "CParse/parser.y"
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
#line 14959 "CParse/parser.c"
    break;

  case 535: /* exprmem: type LBRACE  */
#line 9579 "CParse/parser.y"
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
#line 14980 "CParse/parser.c"
    break;

  case 538: /* constraint_or: constraint_or LOR constraint_and  */
#line 9622 "CParse/parser.y"
                                                  {
                    (yyval.node) = Constraint_combine("or", (yyvsp[-2].node), (yyvsp[0].node));
                 }
#line 14988 "CParse/parser.c"
    break;

  case 540: /* constraint_and: constraint_and LAND constraint_primary  */
#line 9628 "CParse/parser.y"
                                                        {
                    (yyval.node) = Constraint_combine("and", (yyvsp[-2].node), (yyvsp[0].node));
                 }
#line 14996 "CParse/parser.c"
    break;

  case 541: /* constraint_primary: idcolon  */
#line 9633 "CParse/parser.y"
                             {
                    /* idcolon's value is a SwigType encoded concept-id (e.g. 'AllNumeric<(T,v.Rest)>'),
                       so it lives on a "type" attribute, not "name". */
                    (yyval.node) = Constraint_new_atom("concept-id");
                    Setattr((yyval.node), "type", (yyvsp[0].str));
                 }
#line 15007 "CParse/parser.c"
    break;

  case 542: /* @19: %empty  */
#line 9639 "CParse/parser.y"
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
#line 15027 "CParse/parser.c"
    break;

  case 543: /* constraint_primary: LPAREN @19  */
#line 9653 "CParse/parser.y"
                         {
                    (yyval.node) = (yyvsp[0].node);
                 }
#line 15035 "CParse/parser.c"
    break;

  case 544: /* constraint_primary: requires_expression  */
#line 9656 "CParse/parser.y"
                                     {
                    (yyval.node) = Constraint_new_atom("requires-expression");
                    appendChild((yyval.node), (yyvsp[0].node));
                 }
#line 15044 "CParse/parser.c"
    break;

  case 545: /* requires_expression: REQUIRES requirement_parameter_list_opt requirement_body  */
#line 9662 "CParse/parser.y"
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
#line 15064 "CParse/parser.c"
    break;

  case 546: /* requirement_parameter_list_opt: LPAREN parms RPAREN  */
#line 9679 "CParse/parser.y"
                                                     {
                    (yyval.pl) = (yyvsp[-1].pl);
                 }
#line 15072 "CParse/parser.c"
    break;

  case 547: /* requirement_parameter_list_opt: %empty  */
#line 9682 "CParse/parser.y"
                        {
                    (yyval.pl) = 0;
                 }
#line 15080 "CParse/parser.c"
    break;

  case 548: /* requirement_body: LBRACE  */
#line 9687 "CParse/parser.y"
                          {
                    if (skip_balanced('{', '}') < 0) Exit(EXIT_FAILURE);
                    (yyval.node) = parse_requirement_seq(scanner_ccode);
                 }
#line 15089 "CParse/parser.c"
    break;

  case 551: /* exprsimple: string  */
#line 9696 "CParse/parser.y"
                        {
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).stringval = (yyvsp[0].str);
		  (yyval.dtype).val = NewStringf("\"%(escape)s\"", (yyvsp[0].str));
		  (yyval.dtype).type = T_STRING;
	       }
#line 15100 "CParse/parser.c"
    break;

  case 552: /* exprsimple: wstring  */
#line 9702 "CParse/parser.y"
                         {
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).stringval = (yyvsp[0].str);
		  (yyval.dtype).val = NewStringf("L\"%(escape)s\"", (yyvsp[0].str));
		  (yyval.dtype).type = T_WSTRING;
	       }
#line 15111 "CParse/parser.c"
    break;

  case 553: /* exprsimple: CHARCONST  */
#line 9708 "CParse/parser.y"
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
#line 15129 "CParse/parser.c"
    break;

  case 554: /* exprsimple: WCHARCONST  */
#line 9721 "CParse/parser.y"
                            {
		  /* swig4ada: the literal is written with its own prefix ('u', 'U', 'u8'), where upstream writes each as
		   * 'L'...'': the Ada module tells a character of UTF-16 or of UTF-32 from a wide one by it. */
		  String *prefix = Getmeta((yyvsp[0].str), "prefix");
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).stringval = (yyvsp[0].str);
		  (yyval.dtype).val = NewStringf("%s'%(escape)s'", (prefix && Len(prefix)) ? Char(prefix) : "L", (yyvsp[0].str));
		  (yyval.dtype).type = T_WCHAR;
	       }
#line 15143 "CParse/parser.c"
    break;

  case 555: /* exprsimple: SIZEOF LPAREN  */
#line 9736 "CParse/parser.y"
                               {
		  if (skip_balanced('(', ')') < 0) Exit(EXIT_FAILURE);
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = NewString("sizeof");
		  append_expr_from_scanner((yyval.dtype).val);
		  (yyval.dtype).type = T_ULONG;
               }
#line 15155 "CParse/parser.c"
    break;

  case 556: /* exprsimple: ALIGNOF LPAREN  */
#line 9744 "CParse/parser.y"
                                {
		  if (skip_balanced('(', ')') < 0) Exit(EXIT_FAILURE);
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = NewString("alignof");
		  append_expr_from_scanner((yyval.dtype).val);
		  (yyval.dtype).type = T_ULONG;
	       }
#line 15167 "CParse/parser.c"
    break;

  case 557: /* exprsimple: NOEXCEPT LPAREN  */
#line 9752 "CParse/parser.y"
                                 {
		  if (skip_balanced('(', ')') < 0) Exit(EXIT_FAILURE);
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = NewString("noexcept");
		  append_expr_from_scanner((yyval.dtype).val);
		  (yyval.dtype).type = T_BOOL;
	       }
#line 15179 "CParse/parser.c"
    break;

  case 558: /* exprsimple: SIZEOF ELLIPSIS LPAREN identifier RPAREN  */
#line 9759 "CParse/parser.y"
                                                          {
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = NewStringf("sizeof...(%s)", (yyvsp[-1].id));
		  (yyval.dtype).type = T_ULONG;
               }
#line 15189 "CParse/parser.c"
    break;

  case 559: /* exprsimple: SIZEOF exprsimple  */
#line 9769 "CParse/parser.y"
                                       {
		  (yyval.dtype) = default_dtype;
		  (yyval.dtype).val = NewStringf("sizeof(%s)", (yyvsp[0].dtype).val);
		  (yyval.dtype).type = T_ULONG;
	       }
#line 15199 "CParse/parser.c"
    break;

  case 562: /* valexpr: requires_expression  */
#line 9787 "CParse/parser.y"
                                     {
		    (yyval.dtype) = default_dtype;
		    (yyval.dtype).val = NewString("");
		    (yyval.dtype).type = T_BOOL;
		    Delete((yyvsp[0].node));
	       }
#line 15210 "CParse/parser.c"
    break;

  case 563: /* valexpr: LPAREN expr RPAREN  */
#line 9795 "CParse/parser.y"
                                                {
	            (yyval.dtype) = default_dtype;
		    (yyval.dtype).val = NewStringf("(%s)",(yyvsp[-1].dtype).val);
		    (yyval.dtype).stringval = Copy((yyvsp[-1].dtype).stringval);
		    (yyval.dtype).numval = Copy((yyvsp[-1].dtype).numval);
		    (yyval.dtype).type = (yyvsp[-1].dtype).type;
		    (yyval.dtype).standard_type = (yyvsp[-1].dtype).standard_type;     /* swig4ada */
	       }
#line 15223 "CParse/parser.c"
    break;

  case 564: /* valexpr: LPAREN expr RPAREN expr  */
#line 9806 "CParse/parser.y"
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
#line 15267 "CParse/parser.c"
    break;

  case 565: /* valexpr: LPAREN expr pointer RPAREN expr  */
#line 9845 "CParse/parser.y"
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
#line 15282 "CParse/parser.c"
    break;

  case 566: /* valexpr: LPAREN expr AND RPAREN expr  */
#line 9855 "CParse/parser.y"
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
#line 15297 "CParse/parser.c"
    break;

  case 567: /* valexpr: LPAREN expr LAND RPAREN expr  */
#line 9865 "CParse/parser.y"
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
#line 15312 "CParse/parser.c"
    break;

  case 568: /* valexpr: LPAREN expr pointer AND RPAREN expr  */
#line 9875 "CParse/parser.y"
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
#line 15328 "CParse/parser.c"
    break;

  case 569: /* valexpr: LPAREN expr pointer LAND RPAREN expr  */
#line 9886 "CParse/parser.y"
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
#line 15344 "CParse/parser.c"
    break;

  case 570: /* valexpr: AND expr  */
#line 9897 "CParse/parser.y"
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
#line 15370 "CParse/parser.c"
    break;

  case 571: /* valexpr: STAR expr  */
#line 9918 "CParse/parser.y"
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
#line 15396 "CParse/parser.c"
    break;

  case 582: /* exprcompound: expr ARROWSTAR expr  */
#line 9953 "CParse/parser.y"
                                               {     /* swig4ada: upstream's scanner ends the run on a '->*'. */
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s->*%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = T_UNKNOWN;
	       }
#line 15406 "CParse/parser.c"
    break;

  case 583: /* exprcompound: expr PLUS expr  */
#line 9958 "CParse/parser.y"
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
#line 15422 "CParse/parser.c"
    break;

  case 584: /* exprcompound: expr MINUS expr  */
#line 9969 "CParse/parser.y"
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
#line 15438 "CParse/parser.c"
    break;

  case 585: /* exprcompound: expr STAR expr  */
#line 9980 "CParse/parser.y"
                                          {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s*%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
	       }
#line 15448 "CParse/parser.c"
    break;

  case 586: /* exprcompound: expr SLASH expr  */
#line 9985 "CParse/parser.y"
                                           {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s/%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
	       }
#line 15458 "CParse/parser.c"
    break;

  case 587: /* exprcompound: expr MODULO expr  */
#line 9990 "CParse/parser.y"
                                            {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s%%%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
	       }
#line 15468 "CParse/parser.c"
    break;

  case 588: /* exprcompound: expr AND expr  */
#line 9995 "CParse/parser.y"
                                         {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s&%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
	       }
#line 15478 "CParse/parser.c"
    break;

  case 589: /* exprcompound: expr OR expr  */
#line 10000 "CParse/parser.y"
                                        {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s|%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
	       }
#line 15488 "CParse/parser.c"
    break;

  case 590: /* exprcompound: expr XOR expr  */
#line 10005 "CParse/parser.y"
                                         {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s^%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
	       }
#line 15498 "CParse/parser.c"
    break;

  case 591: /* exprcompound: expr LSHIFT expr  */
#line 10010 "CParse/parser.y"
                                            {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s << %s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 15508 "CParse/parser.c"
    break;

  case 592: /* exprcompound: expr RSHIFT expr  */
#line 10015 "CParse/parser.y"
                                            {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s >> %s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 15518 "CParse/parser.c"
    break;

  case 593: /* exprcompound: expr LAND expr  */
#line 10020 "CParse/parser.y"
                                          {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s&&%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 15528 "CParse/parser.c"
    break;

  case 594: /* exprcompound: expr STAR_OPERATOR expr  */
#line 10025 "CParse/parser.y"
                                                   {     /* swig4ada: one which may not be taken for a pointer, and the next two. */
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s*%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
	       }
#line 15538 "CParse/parser.c"
    break;

  case 595: /* exprcompound: expr AND_OPERATOR expr  */
#line 10030 "CParse/parser.y"
                                                  {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s&%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type,(yyvsp[0].dtype).type);
	       }
#line 15548 "CParse/parser.c"
    break;

  case 596: /* exprcompound: expr LAND_OPERATOR expr  */
#line 10035 "CParse/parser.y"
                                                   {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s&&%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 15558 "CParse/parser.c"
    break;

  case 597: /* exprcompound: expr LOR expr  */
#line 10040 "CParse/parser.y"
                                         {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s||%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 15568 "CParse/parser.c"
    break;

  case 598: /* exprcompound: expr EQUALTO expr  */
#line 10045 "CParse/parser.y"
                                             {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s==%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 15578 "CParse/parser.c"
    break;

  case 599: /* exprcompound: expr NOTEQUALTO expr  */
#line 10050 "CParse/parser.y"
                                                {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s!=%s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 15588 "CParse/parser.c"
    break;

  case 600: /* exprcompound: LPAREN expr GREATERTHAN expr RPAREN  */
#line 10059 "CParse/parser.y"
                                                               {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("(%s > %s)", (yyvsp[-3].dtype).val, (yyvsp[-1].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 15598 "CParse/parser.c"
    break;

  case 601: /* exprcompound: LPAREN exprsimple LESSTHAN expr RPAREN  */
#line 10070 "CParse/parser.y"
                                                                  {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("(%s < %s)", (yyvsp[-3].dtype).val, (yyvsp[-1].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 15608 "CParse/parser.c"
    break;

  case 602: /* exprcompound: expr GREATERTHAN_OPERATOR expr  */
#line 10075 "CParse/parser.y"
                                                          {     /* swig4ada: and the next. */
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s > %s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 15618 "CParse/parser.c"
    break;

  case 603: /* exprcompound: expr LESSTHAN_OPERATOR expr  */
#line 10080 "CParse/parser.y"
                                                       {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s < %s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 15628 "CParse/parser.c"
    break;

  case 604: /* exprcompound: expr GREATERTHANOREQUALTO expr  */
#line 10085 "CParse/parser.y"
                                                          {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s >= %s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 15638 "CParse/parser.c"
    break;

  case 605: /* exprcompound: expr LESSTHANOREQUALTO expr  */
#line 10090 "CParse/parser.y"
                                                       {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s <= %s", (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 15648 "CParse/parser.c"
    break;

  case 606: /* exprcompound: expr PLUS ELLIPSIS  */
#line 10107 "CParse/parser.y"
                                         {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s+...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 15658 "CParse/parser.c"
    break;

  case 607: /* exprcompound: expr MINUS ELLIPSIS  */
#line 10112 "CParse/parser.y"
                                          {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s-...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 15668 "CParse/parser.c"
    break;

  case 608: /* exprcompound: expr STAR ELLIPSIS  */
#line 10117 "CParse/parser.y"
                                         {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s*...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 15678 "CParse/parser.c"
    break;

  case 609: /* exprcompound: expr SLASH ELLIPSIS  */
#line 10122 "CParse/parser.y"
                                          {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s/...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 15688 "CParse/parser.c"
    break;

  case 610: /* exprcompound: expr MODULO ELLIPSIS  */
#line 10127 "CParse/parser.y"
                                           {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s%%...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 15698 "CParse/parser.c"
    break;

  case 611: /* exprcompound: expr AND ELLIPSIS  */
#line 10132 "CParse/parser.y"
                                        {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s&...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 15708 "CParse/parser.c"
    break;

  case 612: /* exprcompound: expr OR ELLIPSIS  */
#line 10137 "CParse/parser.y"
                                       {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s|...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 15718 "CParse/parser.c"
    break;

  case 613: /* exprcompound: expr XOR ELLIPSIS  */
#line 10142 "CParse/parser.y"
                                        {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s^...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 15728 "CParse/parser.c"
    break;

  case 614: /* exprcompound: expr LSHIFT ELLIPSIS  */
#line 10147 "CParse/parser.y"
                                           {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s << ...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 15738 "CParse/parser.c"
    break;

  case 615: /* exprcompound: expr RSHIFT ELLIPSIS  */
#line 10152 "CParse/parser.y"
                                           {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s >> ...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[-2].dtype).type);
	       }
#line 15748 "CParse/parser.c"
    break;

  case 616: /* exprcompound: expr LAND ELLIPSIS  */
#line 10157 "CParse/parser.y"
                                         {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s&&...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 15758 "CParse/parser.c"
    break;

  case 617: /* exprcompound: expr LOR ELLIPSIS  */
#line 10162 "CParse/parser.y"
                                        {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s||...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 15768 "CParse/parser.c"
    break;

  case 618: /* exprcompound: expr EQUALTO ELLIPSIS  */
#line 10167 "CParse/parser.y"
                                            {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s==...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 15778 "CParse/parser.c"
    break;

  case 619: /* exprcompound: expr NOTEQUALTO ELLIPSIS  */
#line 10172 "CParse/parser.y"
                                               {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s!=...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 15788 "CParse/parser.c"
    break;

  case 620: /* exprcompound: LPAREN expr GREATERTHAN ELLIPSIS RPAREN  */
#line 10181 "CParse/parser.y"
                                                              {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("(%s > ...)", (yyvsp[-3].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 15798 "CParse/parser.c"
    break;

  case 621: /* exprcompound: LPAREN exprsimple LESSTHAN ELLIPSIS RPAREN  */
#line 10191 "CParse/parser.y"
                                                                 {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("(%s < %s)", (yyvsp[-3].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 15808 "CParse/parser.c"
    break;

  case 622: /* exprcompound: expr GREATERTHAN_OPERATOR ELLIPSIS  */
#line 10196 "CParse/parser.y"
                                                         {     /* swig4ada: and the next. */
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s > ...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 15818 "CParse/parser.c"
    break;

  case 623: /* exprcompound: expr LESSTHAN_OPERATOR ELLIPSIS  */
#line 10201 "CParse/parser.y"
                                                      {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s < ...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 15828 "CParse/parser.c"
    break;

  case 624: /* exprcompound: expr GREATERTHANOREQUALTO ELLIPSIS  */
#line 10206 "CParse/parser.y"
                                                         {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s >= ...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 15838 "CParse/parser.c"
    break;

  case 625: /* exprcompound: expr LESSTHANOREQUALTO ELLIPSIS  */
#line 10211 "CParse/parser.y"
                                                      {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s <= ...", (yyvsp[-2].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 15848 "CParse/parser.c"
    break;

  case 626: /* exprcompound: expr LESSEQUALGREATER expr  */
#line 10217 "CParse/parser.y"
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
#line 15868 "CParse/parser.c"
    break;

  case 627: /* exprcompound: expr QUESTIONMARK expr COLON expr  */
#line 10232 "CParse/parser.y"
                                                                                           {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("%s?%s:%s", (yyvsp[-4].dtype).val, (yyvsp[-2].dtype).val, (yyvsp[0].dtype).val);
		 /* This may not be exactly right, but is probably good enough
		  * for the purposes of parsing constant expressions. */
		 (yyval.dtype).type = promote((yyvsp[-2].dtype).type, (yyvsp[0].dtype).type);
	       }
#line 15880 "CParse/parser.c"
    break;

  case 628: /* exprcompound: MINUS expr  */
#line 10239 "CParse/parser.y"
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
#line 15911 "CParse/parser.c"
    break;

  case 629: /* exprcompound: PLUS expr  */
#line 10265 "CParse/parser.y"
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
#line 15927 "CParse/parser.c"
    break;

  case 630: /* exprcompound: NOT expr  */
#line 10276 "CParse/parser.y"
                              {
		 (yyval.dtype) = default_dtype;
		 (yyval.dtype).val = NewStringf("~%s",(yyvsp[0].dtype).val);
		 (yyval.dtype).type = promote_type((yyvsp[0].dtype).type);
	       }
#line 15937 "CParse/parser.c"
    break;

  case 631: /* exprcompound: LNOT expr  */
#line 10281 "CParse/parser.y"
                               {
		 (yyval.dtype) = default_dtype;
                 (yyval.dtype).val = NewStringf("!%s", (yyvsp[0].dtype).val);
		 (yyval.dtype).type = cparse_cplusplus ? T_BOOL : T_INT;
	       }
#line 15947 "CParse/parser.c"
    break;

  case 632: /* variadic_opt: ELLIPSIS  */
#line 10288 "CParse/parser.y"
                         {
		(yyval.intvalue) = 1;
	      }
#line 15955 "CParse/parser.c"
    break;

  case 633: /* variadic_opt: %empty  */
#line 10291 "CParse/parser.y"
                       {
	        (yyval.intvalue) = 0;
	      }
#line 15963 "CParse/parser.c"
    break;

  case 635: /* $@20: %empty  */
#line 10299 "CParse/parser.y"
                        { inherit_list = 1; }
#line 15969 "CParse/parser.c"
    break;

  case 636: /* raw_inherit: COLON $@20 base_list  */
#line 10299 "CParse/parser.y"
                                                        { (yyval.bases) = (yyvsp[0].bases); inherit_list = 0; }
#line 15975 "CParse/parser.c"
    break;

  case 637: /* raw_inherit: %empty  */
#line 10300 "CParse/parser.y"
                         { (yyval.bases) = 0; }
#line 15981 "CParse/parser.c"
    break;

  case 638: /* base_list: base_specifier  */
#line 10303 "CParse/parser.y"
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
#line 16007 "CParse/parser.c"
    break;

  case 639: /* base_list: base_list COMMA base_specifier  */
#line 10325 "CParse/parser.y"
                                                    {
		   Hash *list = (yyvsp[-2].bases);
		   Node *base = (yyvsp[0].node);
		   Node *name = Getattr(base,"name");
		   Append(Getattr(list,Getattr(base,"access")),name);
		   if (Getattr(base,"virtual"))     /* swig4ada */
		     Append(Getattr(list,"virtual"),name);
                   (yyval.bases) = list;
               }
#line 16021 "CParse/parser.c"
    break;

  case 640: /* @21: %empty  */
#line 10336 "CParse/parser.y"
                                       {
		 (yyval.intvalue) = cparse_line;
	       }
#line 16029 "CParse/parser.c"
    break;

  case 641: /* base_specifier: opt_virtual @21 base_name variadic_opt  */
#line 10338 "CParse/parser.y"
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
#line 16055 "CParse/parser.c"
    break;

  case 642: /* @22: %empty  */
#line 10359 "CParse/parser.y"
                                                        {
		 (yyval.intvalue) = cparse_line;
	       }
#line 16063 "CParse/parser.c"
    break;

  case 643: /* base_specifier: opt_virtual access_specifier @22 opt_virtual base_name variadic_opt  */
#line 10361 "CParse/parser.y"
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
#line 16087 "CParse/parser.c"
    break;

  case 645: /* base_name: decltype  */
#line 10384 "CParse/parser.y"
                          {
		 (yyval.str) = (yyvsp[0].type);
	       }
#line 16095 "CParse/parser.c"
    break;

  case 646: /* access_specifier: PUBLIC  */
#line 10389 "CParse/parser.y"
                           { (yyval.id) = "public"; }
#line 16101 "CParse/parser.c"
    break;

  case 647: /* access_specifier: PRIVATE  */
#line 10390 "CParse/parser.y"
                         { (yyval.id) = "private"; }
#line 16107 "CParse/parser.c"
    break;

  case 648: /* access_specifier: PROTECTED  */
#line 10391 "CParse/parser.y"
                           { (yyval.id) = "protected"; }
#line 16113 "CParse/parser.c"
    break;

  case 649: /* templcpptype: CLASS variadic_opt  */
#line 10394 "CParse/parser.y"
                                    {
                   (yyval.type) = NewString("class");
		   if (!inherit_list) last_cpptype = (yyval.type);
		   if ((yyvsp[0].intvalue)) SwigType_add_variadic((yyval.type));
               }
#line 16123 "CParse/parser.c"
    break;

  case 650: /* templcpptype: TYPENAME variadic_opt  */
#line 10399 "CParse/parser.y"
                                       {
                   (yyval.type) = NewString("typename");
		   if (!inherit_list) last_cpptype = (yyval.type);
		   if ((yyvsp[0].intvalue)) SwigType_add_variadic((yyval.type));
               }
#line 16133 "CParse/parser.c"
    break;

  case 652: /* cpptype: STRUCT  */
#line 10407 "CParse/parser.y"
                        {
                   (yyval.type) = NewString("struct");
		   if (!inherit_list) last_cpptype = (yyval.type);
               }
#line 16142 "CParse/parser.c"
    break;

  case 653: /* cpptype: UNION  */
#line 10411 "CParse/parser.y"
                       {
                   (yyval.type) = NewString("union");
		   if (!inherit_list) last_cpptype = (yyval.type);
               }
#line 16151 "CParse/parser.c"
    break;

  case 654: /* classkey: CLASS  */
#line 10417 "CParse/parser.y"
                       {
		   if (!inherit_list) last_cpptype = NewString("class");
               }
#line 16159 "CParse/parser.c"
    break;

  case 655: /* classkey: STRUCT  */
#line 10420 "CParse/parser.y"
                        {
		   if (!inherit_list) last_cpptype = NewString("struct");
               }
#line 16167 "CParse/parser.c"
    break;

  case 656: /* classkey: UNION  */
#line 10423 "CParse/parser.y"
                       {
		   if (!inherit_list) last_cpptype = NewString("union");
               }
#line 16175 "CParse/parser.c"
    break;

  case 659: /* opt_virtual: VIRTUAL  */
#line 10432 "CParse/parser.y"
                         { virtual_base_seen = 1; this_base_virtual = 1; }
#line 16181 "CParse/parser.c"
    break;

  case 661: /* virt_specifier_seq: OVERRIDE  */
#line 10436 "CParse/parser.y"
                              {
                   (yyval.str) = 0;
	       }
#line 16189 "CParse/parser.c"
    break;

  case 662: /* virt_specifier_seq: FINAL  */
#line 10439 "CParse/parser.y"
                       {
                   (yyval.str) = NewString("1");
	       }
#line 16197 "CParse/parser.c"
    break;

  case 663: /* virt_specifier_seq: FINAL OVERRIDE  */
#line 10442 "CParse/parser.y"
                                {
                   (yyval.str) = NewString("1");
	       }
#line 16205 "CParse/parser.c"
    break;

  case 664: /* virt_specifier_seq: OVERRIDE FINAL  */
#line 10445 "CParse/parser.y"
                                {
                   (yyval.str) = NewString("1");
	       }
#line 16213 "CParse/parser.c"
    break;

  case 666: /* virt_specifier_seq_opt: %empty  */
#line 10451 "CParse/parser.y"
                        {
                   (yyval.str) = 0;
               }
#line 16221 "CParse/parser.c"
    break;

  case 667: /* requires_clause_opt: REQUIRES constraint  */
#line 10463 "CParse/parser.y"
                                          {
                   (yyval.node) = (yyvsp[0].node);
               }
#line 16229 "CParse/parser.c"
    break;

  case 668: /* requires_clause_opt: %empty  */
#line 10466 "CParse/parser.y"
                        {
                   (yyval.node) = 0;
               }
#line 16237 "CParse/parser.c"
    break;

  case 669: /* class_virt_specifier_opt: FINAL  */
#line 10471 "CParse/parser.y"
                                 {
                   (yyval.str) = NewString("1");
               }
#line 16245 "CParse/parser.c"
    break;

  case 670: /* class_virt_specifier_opt: %empty  */
#line 10474 "CParse/parser.y"
                        {
                   (yyval.str) = 0;
               }
#line 16253 "CParse/parser.c"
    break;

  case 671: /* exception_specification: THROW LPAREN parms RPAREN  */
#line 10479 "CParse/parser.y"
                                                    {
		    (yyval.dtype) = default_dtype;
                    (yyval.dtype).throws = (yyvsp[-1].pl);
                    (yyval.dtype).throwf = NewString("1");
	       }
#line 16263 "CParse/parser.c"
    break;

  case 672: /* exception_specification: NOEXCEPT  */
#line 10484 "CParse/parser.y"
                          {
		    (yyval.dtype) = default_dtype;
                    (yyval.dtype).nexcept = NewString("true");
	       }
#line 16272 "CParse/parser.c"
    break;

  case 673: /* exception_specification: virt_specifier_seq  */
#line 10488 "CParse/parser.y"
                                    {
		    (yyval.dtype) = default_dtype;
                    (yyval.dtype).final = (yyvsp[0].str);
	       }
#line 16281 "CParse/parser.c"
    break;

  case 674: /* exception_specification: THROW LPAREN parms RPAREN virt_specifier_seq  */
#line 10492 "CParse/parser.y"
                                                              {
		    (yyval.dtype) = default_dtype;
                    (yyval.dtype).throws = (yyvsp[-2].pl);
                    (yyval.dtype).throwf = NewString("1");
                    (yyval.dtype).final = (yyvsp[0].str);
	       }
#line 16292 "CParse/parser.c"
    break;

  case 675: /* exception_specification: NOEXCEPT virt_specifier_seq  */
#line 10498 "CParse/parser.y"
                                             {
		    (yyval.dtype) = default_dtype;
                    (yyval.dtype).nexcept = NewString("true");
		    (yyval.dtype).final = (yyvsp[0].str);
	       }
#line 16302 "CParse/parser.c"
    break;

  case 676: /* exception_specification: NOEXCEPT LPAREN expr RPAREN  */
#line 10503 "CParse/parser.y"
                                             {
		    (yyval.dtype) = default_dtype;
                    (yyval.dtype).nexcept = (yyvsp[-1].dtype).val;
	       }
#line 16311 "CParse/parser.c"
    break;

  case 677: /* qualifiers_exception_specification: cv_ref_qualifier  */
#line 10509 "CParse/parser.y"
                                                      {
		    (yyval.dtype) = default_dtype;
                    (yyval.dtype).qualifier = (yyvsp[0].dtype).qualifier;
                    (yyval.dtype).refqualifier = (yyvsp[0].dtype).refqualifier;
               }
#line 16321 "CParse/parser.c"
    break;

  case 678: /* qualifiers_exception_specification: exception_specification  */
#line 10514 "CParse/parser.y"
                                         {
		    (yyval.dtype) = (yyvsp[0].dtype);
               }
#line 16329 "CParse/parser.c"
    break;

  case 679: /* qualifiers_exception_specification: cv_ref_qualifier exception_specification  */
#line 10517 "CParse/parser.y"
                                                          {
		    (yyval.dtype) = (yyvsp[0].dtype);
                    (yyval.dtype).qualifier = (yyvsp[-1].dtype).qualifier;
                    (yyval.dtype).refqualifier = (yyvsp[-1].dtype).refqualifier;
               }
#line 16339 "CParse/parser.c"
    break;

  case 681: /* cpp_const: qualifiers_exception_specification REQUIRES constraint  */
#line 10525 "CParse/parser.y"
                                                                        {
                 (yyval.dtype) = (yyvsp[-2].dtype);
                 (yyval.dtype).constraint_node = (yyvsp[0].node);
               }
#line 16348 "CParse/parser.c"
    break;

  case 682: /* cpp_const: REQUIRES constraint  */
#line 10529 "CParse/parser.y"
                                     {
                 (yyval.dtype) = default_dtype;
                 (yyval.dtype).constraint_node = (yyvsp[0].node);
               }
#line 16357 "CParse/parser.c"
    break;

  case 683: /* cpp_const: %empty  */
#line 10533 "CParse/parser.y"
                        {
                 (yyval.dtype) = default_dtype;
               }
#line 16365 "CParse/parser.c"
    break;

  case 684: /* ctor_end: cpp_const ctor_initializer SEMI  */
#line 10538 "CParse/parser.y"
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
#line 16381 "CParse/parser.c"
    break;

  case 685: /* ctor_end: cpp_const ctor_initializer LBRACE  */
#line 10549 "CParse/parser.y"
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
#line 16397 "CParse/parser.c"
    break;

  case 686: /* ctor_end: LPAREN parms RPAREN SEMI  */
#line 10560 "CParse/parser.y"
                                          { 
                    Clear(scanner_ccode); 
		    (yyval.decl) = default_decl;
                    (yyval.decl).parms = (yyvsp[-2].pl); 
                    (yyval.decl).have_parms = 1; 
               }
#line 16408 "CParse/parser.c"
    break;

  case 687: /* ctor_end: LPAREN parms RPAREN LBRACE  */
#line 10566 "CParse/parser.y"
                                            {
                    if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
		    (yyval.decl) = default_decl;
                    (yyval.decl).parms = (yyvsp[-2].pl); 
                    (yyval.decl).have_parms = 1; 
               }
#line 16419 "CParse/parser.c"
    break;

  case 688: /* ctor_end: EQUAL definetype SEMI  */
#line 10572 "CParse/parser.y"
                                       { 
		    (yyval.decl) = default_decl;
                    (yyval.decl).defarg = (yyvsp[-1].dtype).val; 
		    (yyval.decl).stringdefarg = (yyvsp[-1].dtype).stringval;
		    (yyval.decl).numdefarg = (yyvsp[-1].dtype).numval;
               }
#line 16430 "CParse/parser.c"
    break;

  case 689: /* ctor_end: exception_specification EQUAL default_delete SEMI  */
#line 10578 "CParse/parser.y"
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
#line 16447 "CParse/parser.c"
    break;

  case 696: /* mem_initializer: idcolon LPAREN  */
#line 10602 "CParse/parser.y"
                                 {
		  if (skip_balanced('(',')') < 0) Exit(EXIT_FAILURE);
		  Clear(scanner_ccode);
		}
#line 16456 "CParse/parser.c"
    break;

  case 697: /* mem_initializer: idcolon LBRACE  */
#line 10614 "CParse/parser.y"
                                 {
		  if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
		  Clear(scanner_ccode);
		}
#line 16465 "CParse/parser.c"
    break;

  case 698: /* less_valparms_greater: LESSTHAN valparms GREATERTHAN  */
#line 10620 "CParse/parser.y"
                                                      {
                     String *s = NewStringEmpty();
                     SwigType_add_template(s,(yyvsp[-1].p));
		     (yyval.str) = s;
		     scanner_last_id(1);
                }
#line 16476 "CParse/parser.c"
    break;

  case 700: /* identifier: OVERRIDE  */
#line 10630 "CParse/parser.y"
                          { (yyval.id) = Swig_copy_string("override"); }
#line 16482 "CParse/parser.c"
    break;

  case 701: /* identifier: FINAL  */
#line 10631 "CParse/parser.y"
                       { (yyval.id) = Swig_copy_string("final"); }
#line 16488 "CParse/parser.c"
    break;

  case 703: /* idstring: default_delete  */
#line 10635 "CParse/parser.y"
                                { (yyval.id) = Char((yyvsp[0].dtype).val); }
#line 16494 "CParse/parser.c"
    break;

  case 704: /* idstring: string  */
#line 10636 "CParse/parser.y"
                        { (yyval.id) = Char((yyvsp[0].str)); }
#line 16500 "CParse/parser.c"
    break;

  case 706: /* idstringopt: %empty  */
#line 10640 "CParse/parser.y"
                        { (yyval.id) = 0; }
#line 16506 "CParse/parser.c"
    break;

  case 707: /* idcolon: idtemplate idcolontail  */
#line 10643 "CParse/parser.y"
                                        { 
		 (yyval.str) = NewStringf("%s%s", (yyvsp[-1].str), (yyvsp[0].str));
		 Delete((yyvsp[0].str));
		 swig4ada_work_out_arguments((yyval.str));     /* swig4ada: and in the next three. */
               }
#line 16516 "CParse/parser.c"
    break;

  case 708: /* idcolon: NONID DCOLON idtemplatetemplate idcolontail  */
#line 10648 "CParse/parser.y"
                                                             {
		 (yyval.str) = NewStringf("::%s%s",(yyvsp[-1].str),(yyvsp[0].str));
                 Delete((yyvsp[0].str));
		 swig4ada_work_out_arguments((yyval.str));
               }
#line 16526 "CParse/parser.c"
    break;

  case 709: /* idcolon: idtemplate  */
#line 10653 "CParse/parser.y"
                            {
		 (yyval.str) = NewString((yyvsp[0].str));
		 swig4ada_work_out_arguments((yyval.str));
   	       }
#line 16535 "CParse/parser.c"
    break;

  case 710: /* idcolon: NONID DCOLON idtemplatetemplate  */
#line 10657 "CParse/parser.y"
                                                 {
		 (yyval.str) = NewStringf("::%s",(yyvsp[0].str));
		 swig4ada_work_out_arguments((yyval.str));
               }
#line 16544 "CParse/parser.c"
    break;

  case 711: /* idcolon: OPERATOR  */
#line 10661 "CParse/parser.y"
                                    {
		 (yyval.str) = (yyvsp[0].str);
	       }
#line 16552 "CParse/parser.c"
    break;

  case 712: /* idcolon: OPERATOR less_valparms_greater  */
#line 10664 "CParse/parser.y"
                                                {
		 (yyval.str) = (yyvsp[-1].str);
		 Append((yyval.str), (yyvsp[0].str));
		 Delete((yyvsp[0].str));
	       }
#line 16562 "CParse/parser.c"
    break;

  case 713: /* idcolon: NONID DCOLON OPERATOR  */
#line 10669 "CParse/parser.y"
                                       {
		 (yyval.str) = (yyvsp[0].str);
		 Insert((yyval.str), 0, "::");
               }
#line 16571 "CParse/parser.c"
    break;

  case 714: /* idcolon: NONID DCOLON OPERATOR less_valparms_greater  */
#line 10673 "CParse/parser.y"
                                                             {     /* swig4ada: and in 'idcolontail'. */
		 (yyval.str) = (yyvsp[-1].str);
		 Insert((yyval.str), 0, "::");
		 Append((yyval.str), (yyvsp[0].str));
		 Delete((yyvsp[0].str));
               }
#line 16582 "CParse/parser.c"
    break;

  case 715: /* idcolontail: DCOLON idtemplatetemplate idcolontail  */
#line 10681 "CParse/parser.y"
                                                           {
                   (yyval.str) = NewStringf("::%s%s",(yyvsp[-1].str),(yyvsp[0].str));
		   Delete((yyvsp[0].str));
               }
#line 16591 "CParse/parser.c"
    break;

  case 716: /* idcolontail: DCOLON idtemplatetemplate  */
#line 10685 "CParse/parser.y"
                                           {
                   (yyval.str) = NewStringf("::%s",(yyvsp[0].str));
               }
#line 16599 "CParse/parser.c"
    break;

  case 717: /* idcolontail: DCOLON OPERATOR  */
#line 10688 "CParse/parser.y"
                                 {
		   (yyval.str) = (yyvsp[0].str);
		   Insert((yyval.str), 0, "::");
               }
#line 16608 "CParse/parser.c"
    break;

  case 718: /* idcolontail: DCOLON OPERATOR less_valparms_greater  */
#line 10692 "CParse/parser.y"
                                                       {     /* 'L::operator<< <int>' */
		   (yyval.str) = (yyvsp[-1].str);
		   Insert((yyval.str), 0, "::");
		   Append((yyval.str), (yyvsp[0].str));
		   Delete((yyvsp[0].str));
               }
#line 16619 "CParse/parser.c"
    break;

  case 719: /* idcolontail: DCNOT idtemplate  */
#line 10698 "CParse/parser.y"
                                  {
		 (yyval.str) = NewStringf("::~%s",(yyvsp[0].str));
               }
#line 16627 "CParse/parser.c"
    break;

  case 720: /* idtemplate: identifier  */
#line 10704 "CParse/parser.y"
                           {
		(yyval.str) = NewString((yyvsp[0].id));
	      }
#line 16635 "CParse/parser.c"
    break;

  case 721: /* idtemplate: identifier less_valparms_greater  */
#line 10707 "CParse/parser.y"
                                                 {
		(yyval.str) = NewString((yyvsp[-1].id));
		Append((yyval.str), (yyvsp[0].str));
		Delete((yyvsp[0].str));
	      }
#line 16645 "CParse/parser.c"
    break;

  case 723: /* idtemplatetemplate: TEMPLATE identifier  */
#line 10715 "CParse/parser.y"
                                    {
		/* swig4ada: a template which is an argument of another, 'apply<Q::template fn>'. */
		(yyval.str) = NewString((yyvsp[0].id));
	      }
#line 16654 "CParse/parser.c"
    break;

  case 724: /* idtemplatetemplate: TEMPLATE identifier less_valparms_greater  */
#line 10719 "CParse/parser.y"
                                                          {
		(yyval.str) = NewString((yyvsp[-1].id));
		Append((yyval.str), (yyvsp[0].str));
		Delete((yyvsp[0].str));
	      }
#line 16664 "CParse/parser.c"
    break;

  case 725: /* idcolonnt: identifier idcolontailnt  */
#line 10727 "CParse/parser.y"
                                         {
		 (yyval.str) = NewStringf("%s%s", (yyvsp[-1].id), (yyvsp[0].str));
		 Delete((yyvsp[0].str));
               }
#line 16673 "CParse/parser.c"
    break;

  case 726: /* idcolonnt: NONID DCOLON identifier idcolontailnt  */
#line 10731 "CParse/parser.y"
                                                       {
		 (yyval.str) = NewStringf("::%s%s",(yyvsp[-1].id),(yyvsp[0].str));
                 Delete((yyvsp[0].str));
               }
#line 16682 "CParse/parser.c"
    break;

  case 727: /* idcolonnt: identifier  */
#line 10735 "CParse/parser.y"
                            {
		 (yyval.str) = NewString((yyvsp[0].id));
   	       }
#line 16690 "CParse/parser.c"
    break;

  case 728: /* idcolonnt: NONID DCOLON identifier  */
#line 10738 "CParse/parser.y"
                                         {
		 (yyval.str) = NewStringf("::%s",(yyvsp[0].id));
               }
#line 16698 "CParse/parser.c"
    break;

  case 729: /* idcolonnt: OPERATOR  */
#line 10741 "CParse/parser.y"
                          {
		 (yyval.str) = (yyvsp[0].str);
	       }
#line 16706 "CParse/parser.c"
    break;

  case 730: /* idcolonnt: NONID DCOLON OPERATOR  */
#line 10744 "CParse/parser.y"
                                       {
		 (yyval.str) = (yyvsp[0].str);
		 Insert((yyval.str), 0, "::");
               }
#line 16715 "CParse/parser.c"
    break;

  case 731: /* idcolontailnt: DCOLON identifier idcolontailnt  */
#line 10750 "CParse/parser.y"
                                                      {
                   (yyval.str) = NewStringf("::%s%s",(yyvsp[-1].id),(yyvsp[0].str));
		   Delete((yyvsp[0].str));
               }
#line 16724 "CParse/parser.c"
    break;

  case 732: /* idcolontailnt: DCOLON identifier  */
#line 10754 "CParse/parser.y"
                                   {
                   (yyval.str) = NewStringf("::%s",(yyvsp[0].id));
               }
#line 16732 "CParse/parser.c"
    break;

  case 733: /* idcolontailnt: DCOLON OPERATOR  */
#line 10757 "CParse/parser.y"
                                 {
		   (yyval.str) = (yyvsp[0].str);
		   Insert((yyval.str), 0, "::");
               }
#line 16741 "CParse/parser.c"
    break;

  case 734: /* idcolontailnt: DCNOT identifier  */
#line 10761 "CParse/parser.y"
                                  {
		 (yyval.str) = NewStringf("::~%s",(yyvsp[0].id));
               }
#line 16749 "CParse/parser.c"
    break;

  case 735: /* string: string STRING  */
#line 10767 "CParse/parser.y"
                                   { 
		   (yyval.str) = (yyvsp[-1].str);
		   /* swig4ada: the whole is of the prefix which a part of it has ('"a" u"b"'). */
		   if (!Getmeta((yyval.str), "prefix") && Getmeta((yyvsp[0].str), "prefix")) Setmeta((yyval.str), "prefix", Getmeta((yyvsp[0].str), "prefix"));
		   Append((yyval.str), (yyvsp[0].str));
		   Delete((yyvsp[0].str));
	       }
#line 16761 "CParse/parser.c"
    break;

  case 737: /* wstring: wstring WSTRING  */
#line 10776 "CParse/parser.y"
                                     {
		   // Concatenated wide strings: L"str1" L"str2"
		   (yyval.str) = (yyvsp[-1].str);
		   Append((yyval.str), (yyvsp[0].str));
		   Delete((yyvsp[0].str));
	       }
#line 16772 "CParse/parser.c"
    break;

  case 738: /* wstring: wstring STRING  */
#line 10782 "CParse/parser.y"
                                    {
		   // Concatenated wide string and normal string literal: L"str1" "str2" (C++11).
		   (yyval.str) = (yyvsp[-1].str);
		   Append((yyval.str), (yyvsp[0].str));
		   Delete((yyvsp[0].str));
	       }
#line 16783 "CParse/parser.c"
    break;

  case 739: /* wstring: string WSTRING  */
#line 10788 "CParse/parser.y"
                                    {
		   // Concatenated normal string and wide string literal: "str1" L"str2" (C++11).
		   (yyval.str) = (yyvsp[-1].str);
		   Append((yyval.str), (yyvsp[0].str));
		   Delete((yyvsp[0].str));
	       }
#line 16794 "CParse/parser.c"
    break;

  case 742: /* stringbrace: LBRACE  */
#line 10798 "CParse/parser.y"
                        {
		  if (skip_balanced('{','}') < 0) Exit(EXIT_FAILURE);
		  (yyval.str) = NewString(scanner_ccode);
               }
#line 16803 "CParse/parser.c"
    break;

  case 744: /* options: LPAREN kwargs RPAREN  */
#line 10805 "CParse/parser.y"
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
#line 16821 "CParse/parser.c"
    break;

  case 745: /* options: %empty  */
#line 10818 "CParse/parser.y"
                        { (yyval.node) = 0; }
#line 16827 "CParse/parser.c"
    break;

  case 746: /* kwargs: kwargs_builder  */
#line 10822 "CParse/parser.y"
                                {
		 (yyval.node) = (yyvsp[0].nodebuilder).node;
	       }
#line 16835 "CParse/parser.c"
    break;

  case 747: /* kwargs_builder: idstring EQUAL stringnum  */
#line 10827 "CParse/parser.y"
                                          {
		 Node *n = NewHash();
		 Setattr(n, "name", (yyvsp[-2].id));
		 Setattr(n, "value", (yyvsp[0].str));
		 Delete((yyvsp[0].str));
		 (yyval.nodebuilder).node = (yyval.nodebuilder).last = n;
	       }
#line 16847 "CParse/parser.c"
    break;

  case 748: /* kwargs_builder: kwargs_builder COMMA idstring EQUAL stringnum  */
#line 10834 "CParse/parser.y"
                                                                   {
		 (yyval.nodebuilder) = (yyvsp[-4].nodebuilder);
		 Node *n = NewHash();
		 Setattr(n, "name", (yyvsp[-2].id));
		 Setattr(n, "value", (yyvsp[0].str));
		 Delete((yyvsp[0].str));
		 set_nextSibling((yyval.nodebuilder).last, n);
		 (yyval.nodebuilder).last = n;
	       }
#line 16861 "CParse/parser.c"
    break;

  case 749: /* kwargs_builder: idstring  */
#line 10843 "CParse/parser.y"
                          {
		 Node *n = NewHash();
		 Setattr(n, "name", (yyvsp[0].id));
		 (yyval.nodebuilder).node = (yyval.nodebuilder).last = n;
	       }
#line 16871 "CParse/parser.c"
    break;

  case 750: /* kwargs_builder: kwargs_builder COMMA idstring  */
#line 10848 "CParse/parser.y"
                                                   {
		 (yyval.nodebuilder) = (yyvsp[-2].nodebuilder);
		 Node *n = NewHash();
		 Setattr(n, "name", (yyvsp[0].id));
		 set_nextSibling((yyval.nodebuilder).last, n);
		 (yyval.nodebuilder).last = n;
	       }
#line 16883 "CParse/parser.c"
    break;

  case 751: /* kwargs_builder: idstring EQUAL stringtype  */
#line 10855 "CParse/parser.y"
                                           {
		 Node *n = (yyvsp[0].node);
		 Setattr(n, "name", (yyvsp[-2].id));
		 (yyval.nodebuilder).node = (yyval.nodebuilder).last = n;
	       }
#line 16893 "CParse/parser.c"
    break;

  case 752: /* kwargs_builder: kwargs_builder COMMA idstring EQUAL stringtype  */
#line 10860 "CParse/parser.y"
                                                                    {
		 (yyval.nodebuilder) = (yyvsp[-4].nodebuilder);
		 Node *n = (yyvsp[0].node);
		 Setattr(n, "name", (yyvsp[-2].id));
		 set_nextSibling((yyval.nodebuilder).last, n);
		 (yyval.nodebuilder).last = n;
	       }
#line 16905 "CParse/parser.c"
    break;

  case 754: /* stringnum: exprnum  */
#line 10870 "CParse/parser.y"
                         {
		 (yyval.str) = (yyvsp[0].dtype).val;
               }
#line 16913 "CParse/parser.c"
    break;


#line 16917 "CParse/parser.c"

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

#line 10875 "CParse/parser.y"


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

