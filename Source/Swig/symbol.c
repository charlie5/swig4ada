/* -----------------------------------------------------------------------------
 * This file is part of SWIG, which is licensed as a whole under version 3
 * (or any later version) of the GNU General Public License. Some additional
 * terms also apply to certain portions of SWIG. The full details of the SWIG
 * license and copyrights can be found in the LICENSE and COPYRIGHT files
 * included with the SWIG source code as distributed by the SWIG developers
 * and at https://www.swig.org/legal.html.
 *
 * symbol.c
 *
 * This file implements the SWIG symbol table.  See details below.
 * ----------------------------------------------------------------------------- */

#include "swig.h"
#include "cparse.h"
#include <ctype.h>

/* #define SWIG_DEBUG*/
/* -----------------------------------------------------------------------------
 * Synopsis
 *
 * This module provides symbol table management for all of SWIG.  In previous
 * releases, the management of symbols was rather haphazard.  This module tries
 * to correct that.
 *
 * All symbols are associated with simple identifiers.  For example, here are some
 * declarations that generate symbol table entries:
 *
 *  decl                                    symbol
 *  --------------                          ------------
 *  void foo(int);                          foo
 *  int  x;                                 x
 *  typedef int *blah;                      blah
 *
 * Associated with each symbol is a Hash table that can contain any set of
 * attributes that make sense for that object.  For example:
 *
 *  typedef int *blah;             ---->    "name" : 'blah'
 *                                          "type" : 'int'
 *                                          "decl" : 'p.'
 *                                       "storage" : 'typedef'
 *
 * In some cases, the symbol table needs to manage overloaded entries.  For instance,
 * overloaded functions.  In this case, a linked list is built.  The "sym:nextSibling"
 * attribute is reserved to hold a link to the next entry.  For example:
 *
 * int foo(int);            --> "name" : "foo"         "name" : "foo"
 * int foo(int,double);         "type" : "int"         "type" : "int"
 *                              "decl" : "f(int)."     "decl" : "f(int,double)."
 *                               ...                    ...
 *                   "sym:nextSibling" :  --------> "sym:nextSibling": --------> ...
 *
 * When more than one symbol has the same name, the symbol declarator is
 * used to detect duplicates.  For example, in the above case, foo(int) and
 * foo(int,double) are different because their "decl" attribute is different.
 * However, if a third declaration "foo(int)" was made, it would generate a
 * conflict (due to having a declarator that matches a previous entry).
 *
 * Structures and classes:
 *
 * C/C++ symbol tables are normally managed in a few different spaces.  The
 * most visible namespace is reserved for functions, variables, typedef, enum values
 * and such.  In C, a separate tag-space is reserved for 'struct name', 'class name',
 * and 'union name' declarations.   In SWIG, a single namespace is used for everything
 * this means that certain incompatibilities will arise with some C programs. For instance:
 *
 *        struct Foo {
 *             ...
 *        }
 *
 *        int Foo();       // Error. Name clash.  Works in C though
 *
 * Due to the unified namespace for structures, special handling is performed for
 * the following:
 *
 *        typedef struct Foo {
 *
 *        } Foo;
 *
 * In this case, the symbol table contains an entry for the structure itself.  The
 * typedef is left out of the symbol table.
 *
 * Target language vs C:
 *
 * The symbol tables are normally managed *in the namespace of the target language*.
 * This means that name-collisions can be resolved using %rename and related
 * directives.   A quirk of this is that sometimes the symbol tables need to
 * be used for C type resolution as well.  To handle this, each symbol table
 * also has a C-symbol table lurking behind the scenes.  This is used to locate
 * symbols in the C namespace.  However, this symbol table is not used for error
 * reporting nor is it used for anything else during code generation.
 *
 * Symbol table structure:
 *
 * Symbol tables themselves are a special kind of node that is organized just like
 * a normal parse tree node.  Symbol tables are organized in a tree that can be
 * traversed using the SWIG-DOM API. The following attributes names are reserved.
 *
 *     name           -- Name of the scope defined by the symbol table (if any)
 *                       This name is the C-scope name and is not affected by
 *                       %renaming operations
 *     symtab         -- Hash table mapping identifiers to nodes.
 *     csymtab        -- Hash table mapping C identifiers to nodes.
 *
 * Reserved attributes on symbol objects:
 *
 * When a symbol is placed in the symbol table, the following attributes
 * are set:
 *
 *     sym:name             -- Symbol name
 *     sym:nextSibling      -- Next symbol (if overloaded)
 *     sym:previousSibling  -- Previous symbol (if overloaded)
 *     sym:symtab           -- Symbol table object holding the symbol
 *     sym:overloaded       -- Set to the first symbol if overloaded
 *
 * These names are modeled after XML namespaces.  In particular, every attribute
 * pertaining to symbol table management is prefaced by the "sym:" prefix.
 *
 * An example dump of the parse tree showing symbol table entries for the
 * following code should clarify this:
 *
 *   namespace OuterNamespace {
 *       namespace InnerNamespace {
 *           class Class {
 *           };
 *           struct Struct {
 *               int Var;
 *           };
 *       }
 *    }
 *
 *   +++ namespace ----------------------------------------
 *   | sym:name     - "OuterNamespace"
 *   | symtab       - 0xa064bf0
 *   | sym:symtab   - 0xa041690
 *   | sym:overname - "__SWIG_0"
 *
 *         +++ namespace ----------------------------------------
 *         | sym:name     - "InnerNamespace"
 *         | symtab       - 0xa064cc0
 *         | sym:symtab   - 0xa064bf0
 *         | sym:overname - "__SWIG_0"
 *
 *               +++ class ----------------------------------------
 *               | sym:name     - "Class"
 *               | symtab       - 0xa064d80
 *               | sym:symtab   - 0xa064cc0
 *               | sym:overname - "__SWIG_0"
 *               |
 *               +++ class ----------------------------------------
 *               | sym:name     - "Struct"
 *               | symtab       - 0xa064f00
 *               | sym:symtab   - 0xa064cc0
 *               | sym:overname - "__SWIG_0"
 *
 *                     +++ cdecl ----------------------------------------
 *                     | sym:name     - "Var"
 *                     | sym:symtab   - 0xa064f00
 *                     | sym:overname - "__SWIG_0"
 *                     |
 *
 *
 * Each class and namespace has its own scope and thus a new symbol table (sym)
 * is created. The sym attribute is only set for the first entry in the symbol
 * table. The sym:symtab entry points to the symbol table in which the symbol
 * exists, so for example, Struct is in the scope OuterNamespace::InnerNamespace
 * so sym:symtab points to this symbol table (0xa064cc0).
 *
 * C symbol table, inheritance and lookup order:
 *
 * Each scope carries two parallel tables.  The "symtab" table is keyed by the
 * target language name (and is affected by %rename), with overloads chained via
 * "sym:nextSibling".  The "csymtab" table is keyed by the C/C++ name and is the
 * table used for C++ type resolution; its overloads are chained via
 * "csym:nextSibling".  All of the lookup functions below (Swig_symbol_clookup
 * and friends) search the csymtab.
 *
 * A scope may also have an "inherit" list.  This holds the symbol tables of the
 * scope's C++ base classes and of any 'using namespace' directives in effect (it
 * is not used for 'using X::y' declarations).  A separate global hash, "symtabs",
 * maps every fully qualified C scope name (for example "OuterNamespace::Class")
 * to its symbol table; this is how a qualified name is resolved to a scope.
 *
 * A name is resolved (see _symbol_lookup() and Swig_symbol_clookup()) in this
 * order: first the scope's own csymtab, then each inherited scope recursively,
 * and only if neither matches does the caller climb to the enclosing scopes
 * (via parentNode).  Note that the inherited scopes are therefore searched
 * before the enclosing scopes, which matters for names that exist in both.
 *
 * Injected-class-name:
 *
 * The C++ injected-class-name ([class]/2) makes a class' own name a public
 * member of that class, so a base class' name is a member of the base.  By
 * ordinary inheritance and member name lookup ([class.member.lookup], and
 * [class.qual] for the qualified form) that inherited member is visible from
 * within a derived class, so the base can be named there either unqualified
 * ('Base') or scope qualified through the derived class ('Derived::Base').
 * SWIG models this visibility in Swig_symbol_inherit(): when a class inherits
 * a base, the base class' name is added to the derived class' csymtab, pointing
 * at the base class node.
 * ----------------------------------------------------------------------------- */

static Hash *current = 0;        /* The current symbol table hash */
static Hash *ccurrent = 0;       /* The current c symbol table hash */
static Hash *current_symtab = 0; /* Current symbol table node */
static Hash *symtabs = 0;        /* Hash of all symbol tables by fully-qualified name */
static Hash *global_scope = 0;   /* Global scope */

/* swig4ada: set by whatever changes a table of symbols, for the answers which are kept from one question to the next ('keep_answer'
 * below): a new function which enters, removes or moves a symbol or a scope sets it too. */
static int symbols_are_changed = 0;

static int use_inherit = 1;

/* common attribute keys, to avoid calling find_key all the times */

/* -----------------------------------------------------------------------------
 * Swig_symbol_print_tables()
 *
 * Debug display of symbol tables
 * ----------------------------------------------------------------------------- */

void Swig_symbol_print_tables(Symtab *symtab) {
  if (!symtab)
    symtab = current_symtab;

  Printf(stdout, "SYMBOL TABLES start  =======================================\n");
  Swig_print_tree(symtab);
  Printf(stdout, "SYMBOL TABLES finish =======================================\n");
}

/* -----------------------------------------------------------------------------
 * Swig_symbol_print_tables_summary()
 *
 * Debug summary display of all symbol tables by fully-qualified name
 * ----------------------------------------------------------------------------- */

void Swig_symbol_print_tables_summary(void) {
  Printf(stdout, "SYMBOL TABLES SUMMARY start  =======================================\n");
  Swig_print_node(symtabs);
  Printf(stdout, "SYMBOL TABLES SUMMARY finish =======================================\n");
}

/* -----------------------------------------------------------------------------
 * symbol_print_symbols()
 * ----------------------------------------------------------------------------- */

static void symbol_print_symbols(const char *symboltabletype, const char *nextSibling) {
  Node *table = symtabs;
  Iterator ki = First(table);
  int show_pointers = 0;
  while (ki.key) {
    String *k = ki.key;
    Printf(stdout, "===================================================\n");
    Printf(stdout, "%s -\n", k);
    {
      Symtab *symtab = Getattr(Getattr(table, k), symboltabletype);
      Iterator it = First(symtab);
      while (it.key) {
        String *symname = it.key;
        Printf(stdout, "  %s (%s)", symname, nodeType(it.item));
        if (show_pointers)
          Printf(stdout, " %p", it.item);
        Printf(stdout, "\n");
        {
          Node *sibling = Getattr(it.item, nextSibling);
          while (sibling) {
            Printf(stdout, "  %s (%s)", symname, nodeType(sibling));
            if (show_pointers)
              Printf(stdout, " %p", sibling);
            Printf(stdout, "\n");
            sibling = Getattr(sibling, nextSibling);
          }
        }
        it = Next(it);
      }
    }
    ki = Next(ki);
  }
}

/* -----------------------------------------------------------------------------
 * Swig_symbol_print_symbols()
 *
 * Debug display of all the target language symbols
 * ----------------------------------------------------------------------------- */

void Swig_symbol_print_symbols(void) {
  Printf(stdout, "SYMBOLS start  =======================================\n");
  symbol_print_symbols("symtab", "sym:nextSibling");
  Printf(stdout, "SYMBOLS finish =======================================\n");
}

/* -----------------------------------------------------------------------------
 * Swig_symbol_print_csymbols()
 *
 * Debug display of all the C symbols
 * ----------------------------------------------------------------------------- */

void Swig_symbol_print_csymbols(void) {
  Printf(stdout, "CSYMBOLS start  =======================================\n");
  symbol_print_symbols("csymtab", "csym:nextSibling");
  Printf(stdout, "CSYMBOLS finish =======================================\n");
}

/* -----------------------------------------------------------------------------
 * Swig_symbol_init()
 *
 * Create a new symbol table object
 * ----------------------------------------------------------------------------- */

void Swig_symbol_init(void) {
  symbols_are_changed = 1;     /* swig4ada */

  current = NewHash();
  current_symtab = NewHash();
  ccurrent = NewHash();
  set_nodeType(current_symtab, "symboltable");
  Setattr(current_symtab, "symtab", current);
  Delete(current);
  Setattr(current_symtab, "csymtab", ccurrent);
  Delete(ccurrent);

  /* Set the global scope */
  symtabs = NewHash();
  Setattr(symtabs, "", current_symtab);
  Delete(current_symtab);
  global_scope = current_symtab;
}

/* -----------------------------------------------------------------------------
 * Swig_symbol_setscopename()
 *
 * Set the C scopename of the current symbol table.
 * ----------------------------------------------------------------------------- */

void Swig_symbol_setscopename(const_String_or_char_ptr name) {
  symbols_are_changed = 1;     /* swig4ada */
  String *qname;
  /* assert(!Getattr(current_symtab,"name")); */
  Setattr(current_symtab, "name", name);

  /* Set nested scope in parent */

  qname = Swig_symbol_qualifiedscopename(current_symtab);

  /* Save a reference to this scope */
  Setattr(symtabs, qname, current_symtab);
  Delete(qname);
}

/* -----------------------------------------------------------------------------
 * Swig_symbol_getscopename()
 *
 * Get the C scopename of the current symbol table
 * ----------------------------------------------------------------------------- */

String *Swig_symbol_getscopename(void) {
  return Getattr(current_symtab, "name");
}

/* -----------------------------------------------------------------------------
 * Swig_symbol_getscope()
 *
 * Given a fully qualified C scopename, this function returns a symbol table
 * ----------------------------------------------------------------------------- */

Symtab *Swig_symbol_getscope(const_String_or_char_ptr name) {
  if (!symtabs)
    return 0;
  if (Equal("::", (const_String_or_char_ptr)name))
    name = "";
  return Getattr(symtabs, name);
}

/* -----------------------------------------------------------------------------
 * Swig_symbol_qualifiedscopename()
 *
 * Get the fully qualified C scopename of a symbol table.  Note, this only pertains
 * to the C/C++ scope name.  It is not affected by renaming.
 * ----------------------------------------------------------------------------- */

String *Swig_symbol_qualifiedscopename(Symtab *symtab) {
  String *result = 0;
  Hash *parent;
  String *name;
  if (!symtab)
    symtab = current_symtab;
  parent = Getattr(symtab, "parentNode");
  if (parent) {
    result = Swig_symbol_qualifiedscopename(parent);
  }
  name = Getattr(symtab, "name");
  if (name) {
    if (!result) {
      result = NewStringEmpty();
    }
    if (Len(result)) {
      Printv(result, "::", name, NIL);
    } else {
      Append(result, name);
    }
  }
  return result;
}

/* -----------------------------------------------------------------------------
 * Swig_symbol_qualified_language_scopename()
 *
 * Get the fully qualified C scopename of a symbol table but using a language
 * specific separator for the scopenames. Basically the same as
 * Swig_symbol_qualifiedscopename() but using the different separator.
 * ----------------------------------------------------------------------------- */

String *Swig_symbol_qualified_language_scopename(Symtab *n) {
  /* TODO: fix for %rename to work */
  String *result = Swig_symbol_qualifiedscopename(n);
  Replaceall(result, "::", NSPACE_SEPARATOR);
  return result;
}

/* -----------------------------------------------------------------------------
 * Swig_symbol_newscope()
 *
 * Create a new scope.  Returns the newly created scope.
 * ----------------------------------------------------------------------------- */

Symtab *Swig_symbol_newscope(void) {
  Hash *n;
  Hash *hsyms, *h;
  symbols_are_changed = 1;     /* swig4ada */

  hsyms = NewHash();
  h = NewHash();

  set_nodeType(h, "symboltable");
  Setattr(h, "symtab", hsyms);
  Delete(hsyms);
  set_parentNode(h, current_symtab);

  n = lastChild(current_symtab);
  if (!n) {
    set_firstChild(current_symtab, h);
  } else {
    set_nextSibling(n, h);
    Delete(h);
  }
  set_lastChild(current_symtab, h);
  current = hsyms;
  ccurrent = NewHash();
  Setattr(h, "csymtab", ccurrent);
  Delete(ccurrent);
  current_symtab = h;
  return h;
}

/* -----------------------------------------------------------------------------
 * Swig_symbol_setscope()
 *
 * Set the current scope.  Returns the previous current scope.
 * ----------------------------------------------------------------------------- */

Symtab *Swig_symbol_setscope(Symtab *sym) {
  Symtab *ret = current_symtab;
  current_symtab = sym;
  current = Getattr(sym, "symtab");
  assert(current);
  ccurrent = Getattr(sym, "csymtab");
  assert(ccurrent);
  return ret;
}

/* -----------------------------------------------------------------------------
 * Swig_symbol_popscope()
 *
 * Pop out of the current scope.  Returns the popped scope and sets the
 * scope to the parent scope.
 * ----------------------------------------------------------------------------- */

Symtab *Swig_symbol_popscope(void) {
  Hash *h = current_symtab;
  current_symtab = Getattr(current_symtab, "parentNode");
  assert(current_symtab);
  current = Getattr(current_symtab, "symtab");
  assert(current);
  ccurrent = Getattr(current_symtab, "csymtab");
  assert(ccurrent);
  return h;
}

/* -----------------------------------------------------------------------------
 * Swig_symbol_global_scope()
 *
 * Return the symbol table for the global scope.
 * ----------------------------------------------------------------------------- */

Symtab *Swig_symbol_global_scope(void) {
  return global_scope;
}

/* -----------------------------------------------------------------------------
 * Swig_symbol_current()
 *
 * Return the current symbol table.
 * ----------------------------------------------------------------------------- */

Symtab *Swig_symbol_current(void) {
  return current_symtab;
}

/* -----------------------------------------------------------------------------
 * Swig_symbol_alias()
 *
 * Makes an alias for a symbol in the global symbol table.
 * Primarily for namespace aliases such as 'namespace X = Y;'.
 * ----------------------------------------------------------------------------- */

void Swig_symbol_alias(const_String_or_char_ptr aliasname, Symtab *s) {
  symbols_are_changed = 1;     /* swig4ada */
  String *qname = Swig_symbol_qualifiedscopename(current_symtab);
  if (qname) {
    Printf(qname, "::%s", aliasname);
  } else {
    qname = NewString(aliasname);
  }
  if (!Getattr(symtabs, qname)) {
    Setattr(symtabs, qname, s);
  }
  Delete(qname);
}

/* -----------------------------------------------------------------------------
 * Swig_symbol_inherit()
 *
 * Inherit symbols from another scope. Primarily for C++ inheritance and
 * for using directives, such as 'using namespace X;'
 * but not for using declarations, such as 'using X::A;'.
 *
 * For C++ inheritance the base class' own name is also added to the current
 * (derived) scope's C symbol table, so the base named from within the derived class
 * - unqualified ('Base') or scope qualified ('Derived::Base') - resolves to the
 * base class (the C++ injected class name, visible as an inherited member). The
 * node added is the base's entry in its enclosing scope, where every class is
 * registered.
 * ----------------------------------------------------------------------------- */

void Swig_symbol_inherit(Symtab *s) {
  int i, ilen;
  List *inherit = Getattr(current_symtab, "inherit");
  symbols_are_changed = 1;     /* swig4ada */
  if (!inherit) {
    inherit = NewList();
    Setattr(current_symtab, "inherit", inherit);
    Delete(inherit);
  }

  if (s == current_symtab) {
    Swig_warning(WARN_PARSE_REC_INHERITANCE, Getfile(s), Getline(s), "Recursive scope inheritance of '%s'.\n", Getattr(s, "name"));
    return;
  }
  assert(s != current_symtab);
  ilen = Len(inherit);
  for (i = 0; i < ilen; i++) {
    Node *n = Getitem(inherit, i);
    if (n == s)
      return; /* Already inherited */
  }
  Append(inherit, s);

  /* Add the base class' own name to the derived (current) scope's C symbol table so
     it resolves to the base class from within the derived class (the C++ injected
     class name, visible as an inherited member). The base class node is the entry
     for the base's name in the base's enclosing scope, where every class is
     registered. A 'using namespace' target is a namespace, not a class, and is
     skipped, as is a null scope (an unresolved 'using namespace'). */
  {
    String *bname = s ? Getattr(s, "name") : 0;
    Symtab *parent = s ? Getattr(s, "parentNode") : 0;
    Hash *parent_csymtab = parent ? Getattr(parent, "csymtab") : 0;
    Node *baseclass = (bname && parent_csymtab) ? Getattr(parent_csymtab, bname) : 0;
    if (baseclass && Getattr(baseclass, "symtab") == s && (Checkattr(baseclass, "nodeType", "class") || Checkattr(baseclass, "nodeType", "template"))) {
      Hash *csymtab = Getattr(current_symtab, "csymtab");
      if (csymtab && !Getattr(csymtab, bname))
        Setattr(csymtab, bname, baseclass);
    }
  }
}

static Node *symbol_no_constructor(Node *n);

/* -----------------------------------------------------------------------------
 * Swig_symbol_cadd()
 *
 * Adds a node to the C symbol table only.
 * ----------------------------------------------------------------------------- */

/* swig4ada: an enumeration which follows a typedef of it by its own tag ('typedef enum shade shade;  enum shade { DARK,
 * LIGHT };', as GNU C allows, and as C++ and C23 do where 'enum shade : short;' is ahead of both) is one type with it. It
 * takes the place of the typedef in both tables, as it has that place where it is the first, for the Ada module alone.
 * Upstream gives it no symbol, with warning 302, and it is not handed on (2026-12-19). */

int Swig_symbol_tags_apart;

static int is_an_enum_which_is_named_ahead(Node *n, Node *c) {
  SwigType *type;
  String *itself;
  int is_named;

  if (!Swig_symbol_tags_apart || !(Equal(nodeType(n), "enum") || Equal(nodeType(n), "enumforward")) || Getattr(n, "unnamed"))
    return 0;
  if (!Equal(nodeType(c), "cdecl") || !Equal(Getattr(c, "storage"), "typedef") || Len(Getattr(c, "decl")))
    return 0;
  type = SwigType_strip_qualifiers(Getattr(c, "type"));
  itself = NewStringf("enum %s", Getattr(n, "name"));
  is_named = Equal(type, itself);
  Delete(itself);
  Delete(type);
  return is_named;
}

void Swig_symbol_cadd(const_String_or_char_ptr name, Node *n) {
  Node *append = 0;
  Node *cn;
  symbols_are_changed = 1;     /* swig4ada */
  /* There are a few options for weak symbols.  A "weak" symbol
     is any symbol that can be replaced by another symbol in the C symbol
     table.  An example would be a forward class declaration.  A forward
     class sits in the symbol table until a real class declaration comes along.

     Certain symbols are marked as "sym:typename".  These are important
     symbols related to the C++ type-system and take precedence in the C
     symbol table.  An example might be code like this:

     template<class T> T foo(T x);
     int foo(int);

     In this case, the template is marked with "sym:typename" so that it
     stays in the C symbol table (so that it can be expanded using %template).
   */

  if (!name)
    return;

  if (SwigType_istemplate(name)) {
    String *cname = NewString(name);
    String *dname = Swig_symbol_template_deftype(cname, 0);
    if (!Equal(dname, name)) {
      /* Add another symbol with all template default arguments expanded, eg
       *
       * template <typename T1, typename T2 = short> struct X {};
       * %template(XInt) X<int>;
       *
       * then name=X<int>, and dname=X<int,short> so add X<int,short> here too. */
      Swig_symbol_cadd(dname, n);
    }
    Delete(dname);
    Delete(cname);
  }
#ifdef SWIG_DEBUG
  Printf(stderr, "symbol_cadd %s %p\n", name, n);
#endif
  cn = Getattr(ccurrent, name);

  if (cn && (Getattr(cn, "sym:typename"))) {
    /* The node in the C symbol table is a typename.  Do nothing */
    /* We might append the symbol at the end */
    append = n;
  } else if (cn && (Getattr(cn, "sym:weak"))) {
    /* The node in the symbol table is weak. Replace it */
    if (checkAttribute(cn, "nodeType", "template") && checkAttribute(cn, "templatetype", "classforward")) {
      /* The node is a template classforward declaration, and the
         default template parameters here take precedence. */
      ParmList *pc = Getattr(cn, "templateparms");
      ParmList *pn = Getattr(n, "templateparms");
#ifdef SWIG_DEBUG
      Printf(stderr, "found template classforward %s\n", Getattr(cn, "name"));
#endif
      while (pc && pn) {
        String *value = Getattr(pc, "value");
        if (value) {
#ifdef SWIG_DEBUG
          Printf(stderr, "add default template value %s %s\n", Getattr(pc, "name"), value);
#endif
          Setattr(pn, "value", value);
        }
        pc = nextSibling(pc);
        pn = nextSibling(pn);
      }
      Setattr(n, "templateparms", Getattr(cn, "templateparms"));
    }
    Setattr(ccurrent, name, n);

  } else if (cn && (Getattr(n, "sym:weak"))) {
    /* The node being added is weak.  Don't worry about it */
  } else if (cn && (Getattr(n, "sym:typename") || is_an_enum_which_is_named_ahead(n, cn))) {	/* swig4ada: the second. */
    /* The node being added is a typename.  We definitely add it */
    Setattr(ccurrent, name, n);
    append = cn;
  } else if (cn && (Checkattr(cn, "nodeType", "templateparm"))) {
    Swig_error(Getfile(n), Getline(n), "Declaration of '%s' shadows template parameter,\n", name);
    Swig_error(Getfile(cn), Getline(cn), "previous template parameter declaration '%s'.\n", name);
    return;
  } else if (cn && Checkattr(cn, "nodeType", "using") && Checkattr(n, "nodeType", "using") && Equal(Getattr(cn, "uname"), Getattr(n, "uname"))) {
    /* Duplicate using declaration - skip to avoid creating a spurious csym:nextSibling chain
     * that would cause Swig_symbol_clookup to bail out without resolving the using declaration. */
    return;
  } else if (cn) {
    append = n;
  } else if (!cn) {
    /* No conflict. Add the symbol */
    Setattr(ccurrent, name, n);
  }

  /* Multiple entries in the C symbol table.   We append to the symbol table */
  if (append) {
    Node *fn, *pn = 0;
    cn = Getattr(ccurrent, name);
    fn = cn;
    while (fn) {
      pn = fn;
      if (fn == append) {
        /* already added. Bail */
        return;
      }
      fn = Getattr(fn, "csym:nextSibling");
    }
    if (pn) {
      Setattr(pn, "csym:nextSibling", append);
    }
  }

  /* Special typedef handling.  When a typedef node is added to the symbol table, we
     might have to add a type alias.   This would occur if the typedef mapped to another
     scope in the system.  For example:

     class Foo {
     };

     typedef Foo OtherFoo;

     In this case, OtherFoo becomes an alias for Foo. */

  {
    Node *td = n;
    int steps = 0;     /* swig4ada */
    while (td && steps++ < 256 && ((Equal(nodeType(td), "cdecl") && Checkattr(td, "storage", "typedef")) || (Equal(nodeType(td), "using") && !Getattr(n, "namespace")))) {
      SwigType *type;
      Node *td1;
      int using_not_typedef = Equal(nodeType(td), "using");
      type = Copy(Getattr(td, using_not_typedef ? "uname" : "type"));
      SwigType_push(type, Getattr(td, "decl"));
      /* swig4ada: each name is sought where the typedef which says it stands, the first in the scope which is being read. Upstream
	 seeks them all in that scope, and went round for ever where a name of it leads back ('namespace A { typedef va_list hack; }
	 namespace B { typedef A::hack va_list; }' of kwsys, which each header of VTK has, where no 'va_list' is shown). */
      td1 = Swig_symbol_clookup_check(type, td == n ? 0 : Getattr(td, "sym:symtab"), symbol_no_constructor);

      /* Fix pathetic case #1214313:

         class Foo
         {
         };

         typedef Foo FooBar;

         class CBaz
         {
         public:
         typedef FooBar Foo;
         };

         ie, when Foo -> FooBar -> Foo, jump one scope up when possible.

       */
      if (td1) {
        String *st = 0;
        String *sn = Getattr(td, "name");
        if (Equal(nodeType(td1), "cdecl") && Checkattr(td1, "storage", "typedef"))
          st = Getattr(td1, "type");
        else if (Equal(nodeType(td1), "using") && !Getattr(td1, "namespace"))
          st = Getattr(td1, "uname");
        if (st && sn && Equal(st, sn)) {
          Symtab *sc = Getattr(current_symtab, "parentNode");
          if (sc)
            td1 = Swig_symbol_clookup_check(type, sc, symbol_no_constructor);
        }
      }

      Delete(type);
      if (td1 == td)
        break;
      td = td1;
      if (td) {
        Symtab *st = Getattr(td, "symtab");
        if (st) {
          Swig_symbol_alias(Getattr(n, "name"), st);
          break;
        }
      }
    }
  }
}

/* -----------------------------------------------------------------------------
 * Swig_symbol_add()
 *
 * Adds a node to the symbol table.  Returns the node itself if successfully
 * added.  Otherwise, it returns the symbol table entry of the conflicting node.
 *
 * Also places the symbol in a behind-the-scenes C symbol table.  This is needed
 * for namespace support, type resolution, and other issues.
 * ----------------------------------------------------------------------------- */

/* swig4ada: a class or an enumeration and a function or a variable of one name and one scope are two declarations
 * ('struct stat' and the function 'stat'): C keeps the names of tags apart from the others, and C++ lets the other
 * declaration hide the type, which is then named with its keyword. The table of a scope has one place for a name, so
 * upstream gives the later of the two no symbol (warning 302), and it is not wrapped. Where a language module binds
 * the two apart, it sets Swig_symbol_tags_apart: the place of the name is then that of the function or variable,
 * which may be overloaded and still clashes with another of its kind, and the type has its symbol with no place.
 * A template of a function or of a variable hides a type of its name as the function or the variable does. */

int Swig_symbol_tags_apart = 0;

static int is_a_tag(Node *n);
static void note_a_hidden_tag(Node *n, Node *c);

static int is_what_hides_a_tag(Node *n) {
  String *kind = nodeType(n);
  return (Equal(kind, "cdecl") && !Equal(Getattr(n, "storage"), "typedef"))
      || (Equal(kind, "template") && Equal(Getattr(n, "templatetype"), "cdecl"))
      || Equal(kind, "enumitem");	/* An enumerator ('struct thing' beside 'enum kinds { thing, other };'), since 2026-12-18. */
}

static int hides_a_tag(Node *n, Node *c) {
  return is_a_tag(n) != is_a_tag(c) && is_what_hides_a_tag(is_a_tag(n) ? c : n);
}

/* swig4ada: a typedef of C which has the name of the tag of an enumeration, or an enumeration whose tag is the name of
 * a structure, a union or an enumeration with no tag of its own which a typedef names, is another type than it ('enum
 * mode { ... };  typedef long mode;'): C keeps the names of tags apart from those of typedefs, and names the first with
 * its keyword. Each then has its symbol, as a type and a function of one name have (2026-12-19). 'typedef enum mode
 * mode;' is one type, and is as it was. A class with a tag and a typedef clash nowhere ('allows_typedef'). */

static int is_named_by_a_typedef(Node *n) {
  if (Equal(nodeType(n), "cdecl"))
    return Equal(Getattr(n, "storage"), "typedef");
  return is_a_tag(n) && Getattr(n, "unnamed") && Getattr(n, "tdname");
}

static int is_a_typedef_apart(Node *n, Node *c) {
  Node *tag, *other;
  int apart = 1;

  if (cparse_cplusplus || is_named_by_a_typedef(n) == is_named_by_a_typedef(c))
    return 0;
  other = is_named_by_a_typedef(n) ? n : c;
  tag = is_named_by_a_typedef(n) ? c : n;
  if (!is_a_tag(tag) || (!Equal(nodeType(tag), "enum") && Equal(nodeType(other), "cdecl")))
    return 0;
  if (Equal(nodeType(other), "cdecl") && !Len(Getattr(other, "decl"))) {
    SwigType *type = SwigType_strip_qualifiers(Getattr(other, "type"));
    String *itself = NewStringf("enum %s", Getattr(tag, "name"));
    apart = !Equal(type, itself);
    Delete(itself);
    Delete(type);
  }
  return apart;
}

static Node *symbol_add(const_String_or_char_ptr symname, Node *n) {
  Hash *c, *cl = 0;
  SwigType *decl, *ndecl;
  String *cstorage, *nstorage;
  int nt = 0, ct = 0;
  int pn = 0;
  int u1 = 0, u2 = 0;
  String *name, *overname;
  symbols_are_changed = 1;     /* swig4ada */

  /* See if the node has a name.  If so, we place in the C symbol table for this
     scope. We don't worry about overloading here---the primary purpose of this
     is to record information for type/name resolution for later. Conflicts
     in C namespaces are errors, but these will be caught by the C++ compiler
     when compiling the wrapper code */

  /* There are a few options for weak symbols.  A "weak" symbol
     is any symbol that can be replaced by another symbol in the C symbol
     table.  An example would be a forward class declaration.  A forward
     class sits in the symbol table until a real class declaration comes along.

     Certain symbols are marked as "sym:typename".  These are important
     symbols related to the C++ type-system and take precedence in the C
     symbol table.  An example might be code like this:

     template<class T> T foo(T x);
     int foo(int);

     In this case, the template is marked with "sym:typename" so that it
     stays in the C symbol table (so that it can be expanded using %template).
   */

  name = Getattr(n, "name");
  if (name && Len(name)) {
    Swig_symbol_cadd(name, n);
  }

  /* No symbol name defined.  We return. */
  if (!symname) {
    return n;
  }

  /* If node is ignored. We don't proceed any further */
  if (GetFlag(n, "feature:ignore"))
    return n;

  /* See if the symbol already exists in the table */
  c = Getattr(current, symname);

  /* Check for a weak symbol.  A weak symbol is allowed to be in the
     symbol table, but is silently overwritten by other symbols.  An example
     would be a forward class declaration.  For instance:

     class Foo;

     In this case, "Foo" sits in the symbol table.  However, the
     definition of Foo would replace the entry if it appeared later. */

  if (c && Getattr(c, "sym:weak")) {
    c = 0;
  }
  if (c && is_an_enum_which_is_named_ahead(n, c)) {	/* swig4ada */
    c = 0;
  }
  if (c && Swig_symbol_tags_apart && is_a_typedef_apart(n, c)) {	/* swig4ada: the place is that of the typedef. */
    if (!is_named_by_a_typedef(n)) {
      Setattr(n, "sym:symtab", current_symtab);
      Setattr(n, "sym:name", symname);
      return n;
    }
    c = 0;
  }
  if (c && Swig_symbol_tags_apart && hides_a_tag(n, c)) {	/* swig4ada */
    note_a_hidden_tag(n, c);
    if (is_a_tag(n)) {
      Setattr(n, "sym:symtab", current_symtab);
      Setattr(n, "sym:name", symname);
      return n;
    }
    c = 0;
  }
  if (c) {
    /* There is a symbol table conflict.  There are a few cases to consider here:
       (1) A conflict between a class/enum and a typedef declaration is okay.
       In this case, the symbol table entry is set to the class/enum declaration
       itself, not the typedef.
       (2) A conflict between namespaces is okay--namespaces are open
       (3) Otherwise, overloading is only allowed for functions
       (4) This special case is okay: a class template instantiated with same name as the template's name
     */

    /* Check for namespaces */
    String *ntype = Getattr(n, "nodeType");
    if ((Equal(ntype, Getattr(c, "nodeType"))) && ((Equal(ntype, "namespace")))) {
      Node *cl, *pcl = 0;
      cl = c;
      while (cl) {
        pcl = cl;
        cl = Getattr(cl, "sym:nextSibling");
      }
      Setattr(pcl, "sym:nextSibling", n);
      Setattr(n, "sym:symtab", current_symtab);
      Setattr(n, "sym:name", symname);
      Setattr(n, "sym:previousSibling", pcl);
      return n;
    }

    /* Special case: class template instantiated with same name as the template's name eg: %template(X) X<int>; */
    if (Equal(nodeType(c), "template")) {
      String *nt1 = Getattr(c, "templatetype");
      String *nt2 = nodeType(n);
      if (Equal(nt1, "class") && Equal(nt1, nt2)) {
        if (Getattr(n, "template")) {
          /* Finally check that another %template with same name doesn't already exist */
          if (!Getattr(c, "sym:nextSibling")) {
            Setattr(c, "sym:nextSibling", n);
            Setattr(n, "sym:symtab", current_symtab);
            Setattr(n, "sym:name", symname);
            Setattr(n, "sym:previousSibling", c);
            return n;
          }
        }
      }
    }

    if (Getattr(n, "allows_typedef"))
      nt = 1;
    if (Getattr(c, "allows_typedef"))
      ct = 1;
    if (nt || ct) {
      Node *td, *other;
      String *s;
      /* At least one of the nodes allows typedef overloading.  Make sure that
         both don't--this would be a conflict */

      if (nt && ct)
        return c;

      /* Figure out which node allows the typedef */
      if (nt) {
        td = n;
        other = c;
      } else {
        td = c;
        other = n;
      }
      /* Make sure the other node is a typedef */
      s = Getattr(other, "storage");
      if (!s || (!Equal(s, "typedef")))
        return c; /* No.  This is a conflict */

      /* Hmmm.  This appears to be okay.  Make sure the symbol table refers to the allow_type node */

      Setattr(n, "sym:symtab", current_symtab);
      Setattr(n, "sym:name", symname);
      if (td == n) {
        Setattr(current, symname, td);
      }
      return n;
    }

    decl = Getattr(c, "decl");
    ndecl = Getattr(n, "decl");

    {
      String *nt1, *nt2;
      nt1 = Getattr(n, "nodeType");
      if (Equal(nt1, "template"))
        nt1 = Getattr(n, "templatetype");
      nt2 = Getattr(c, "nodeType");
      if (Equal(nt2, "template"))
        nt2 = Getattr(c, "templatetype");
      if (Equal(nt1, "using"))
        u1 = 1;
      if (Equal(nt2, "using"))
        u2 = 1;

      if ((!Equal(nt1, nt2)) && !(u1 || u2))
        return c;
    }
    if (!(u1 || u2)) {
      if ((!SwigType_isfunction(decl)) || (!SwigType_isfunction(ndecl))) {
        if (Getattr(n, "template") == c) {
          /* swig4ada: an instance of a template of a variable which is given the name of the template ('%template (held) held<int>;'),
             as one of a function may be, where the two are overloads. The name is that of the instance, as the template is not wrapped. */
          Setattr(n, "sym:symtab", current_symtab);
          Setattr(n, "sym:name", symname);
          Setattr(n, "sym:overname", "__SWIG_0");
          Setattr(current, symname, n);
          return n;
        }
        /* Symbol table conflict */
        return c;
      }
    }

    /* Hmmm. Declarator seems to indicate that this is a function */
    /* Look at storage class to see if compatible */
    cstorage = Getattr(c, "storage");
    nstorage = Getattr(n, "storage");

    /* If either one is declared as typedef, forget it. We're hosed */
    if (Cmp(cstorage, "typedef") == 0) {
      return c;
    }
    if (Cmp(nstorage, "typedef") == 0) {
      return c;
    }

    /* Okay. Walk down the list of symbols and see if we get a declarator match */
    {
      String *nt = Getattr(n, "nodeType");
      int n_template = Equal(nt, "template") && Checkattr(n, "templatetype", "cdecl");
      int n_plain_cdecl = Equal(nt, "cdecl");
      Node *cn = c;
      pn = 0;
      while (cn) {
        decl = Getattr(cn, "decl");
        if (!(u1 || u2)) {
          if (Cmp(ndecl, decl) == 0) {
            /* Declarator conflict */
            /* Now check we don't have a non-templated function overloaded by a templated function with same params,
             * eg void foo(); template<typename> void foo(); */
            String *cnt = Getattr(cn, "nodeType");
            int cn_template = Equal(cnt, "template") && Checkattr(cn, "templatetype", "cdecl");
            int cn_plain_cdecl = Equal(cnt, "cdecl");
            if (!((n_template && cn_plain_cdecl) || (cn_template && n_plain_cdecl))) {
              /* found a conflict */
              return cn;
            }
          }
        }
        cl = cn;
        cn = Getattr(cn, "sym:nextSibling");
        pn++;
      }
    }
    /* Well, we made it this far.  Guess we can drop the symbol in place */
    Setattr(n, "sym:symtab", current_symtab);
    Setattr(n, "sym:name", symname);
    /* Printf(stdout,"%s %p\n", Getattr(n,"sym:overname"), current_symtab); */
    assert(!Getattr(n, "sym:overname"));
    overname = NewStringf("__SWIG_%d", pn);
    Setattr(n, "sym:overname", overname);
    /*Printf(stdout,"%s %s %s\n", symname, Getattr(n,"decl"), Getattr(n,"sym:overname")); */
    Setattr(cl, "sym:nextSibling", n);
    Setattr(n, "sym:previousSibling", cl);
    Setattr(cl, "sym:overloaded", c);
    Setattr(n, "sym:overloaded", c);
    Delete(overname);
    return n;
  }

  /* No conflict.  Just add it */
  Setattr(n, "sym:symtab", current_symtab);
  Setattr(n, "sym:name", symname);
  /* Printf(stdout,"%s\n", Getattr(n,"sym:overname")); */
  overname = NewStringf("__SWIG_%d", pn);
  Setattr(n, "sym:overname", overname);
  Delete(overname);
  /* Printf(stdout,"%s %s %s\n", symname, Getattr(n,"decl"), Getattr(n,"sym:overname")); */
  Setattr(current, symname, n);
  return n;
}

Node *Swig_symbol_add(const_String_or_char_ptr symname, Node *n) {
  Node *nn = symbol_add(symname, n);
  /* Always set the symtab to have correct scope in case of error reporting */
  if (!Getattr(n, "sym:symtab"))
    Setattr(n, "sym:symtab", current_symtab);
  return nn;
}

/* -----------------------------------------------------------------------------
 * note_a_hidden_tag()
 *
 * swig4ada: where a class or an enumeration and a variable, a function or an enumerator of one scope have one name
 * ('struct stat' and the function 'stat'), C++ takes the name alone for the second, and the type is named with its
 * keyword. Such a type is noted when the two are found to clash, so that it is written with its keyword from there on
 * (see SwigType_hide_tag() in stype.c): the code of a template which is instantiated with it is written as it is
 * parsed. A language module notes those which do not clash here (a class which is declared and not defined, or which
 * a keyword alone declares), ahead of its walk of the tree.
 * ----------------------------------------------------------------------------- */

static int is_a_tag(Node *n) {
  String *kind = nodeType(n);
  return Equal(kind, "class") || Equal(kind, "classforward") || Equal(kind, "enum");
}

static void note_a_hidden_tag(Node *n, Node *c) {
  Node *tag = is_a_tag(n) ? n : c;
  Node *other = is_a_tag(n) ? c : n;
  String *kind = nodeType(other);

  if (is_a_tag(tag) && !is_a_tag(other)
      && (Equal(kind, "enumitem") || is_what_hides_a_tag(other))
      && Getattr(tag, "name") && Getattr(other, "name")) {
    String *tag_name = Swig_scopename_last(Getattr(tag, "name"));
    String *other_name = Swig_scopename_last(Getattr(other, "name"));

    if (Equal(tag_name, other_name)) {
      String *scope = Swig_symbol_qualified(tag);
      String *name = Len(scope) ? NewStringf("%s::%s", scope, tag_name) : Copy(tag_name);
      SwigType_hide_tag(name, Equal(nodeType(tag), "enum") ? "enum" : Char(Getattr(tag, "kind")));
      Delete(name);
      Delete(scope);
    }
    Delete(other_name);
    Delete(tag_name);
  }
}

/* -----------------------------------------------------------------------------
 * Swig_symbol_conflict_warn()
 *
 * Issue warnings for node n if it conflicts with node c after calling
 * Swig_symbol_add().
 * ----------------------------------------------------------------------------- */

void Swig_symbol_conflict_warn(Node *n, Node *c, const String *symname, int inclass) {
  String *e = NewStringEmpty();
  String *en = NewStringEmpty();
  String *ec = NewStringEmpty();
  String *symname_stripped = SwigType_templateprefix(symname);
  String *n_name_stripped = SwigType_templateprefix(Getattr(n, "name"));
  String *c_name_stripped = SwigType_templateprefix(Getattr(c, "name"));
  int redefined = Swig_need_redefined_warn(n, c, inclass);
  String *n_name_decl = Swig_name_decl(n);
  String *c_name_decl = Swig_name_decl(c);
  note_a_hidden_tag(n, c);	/* swig4ada */
  if (redefined) {
    Printf(en, "Redefinition of identifier '%s'", symname_stripped);
    Printf(ec, "previous definition of '%s'", symname_stripped);
  } else {
    Printf(en, "Redundant redeclaration of identifier '%s'", symname_stripped);
    Printf(ec, "previous declaration of '%s'", symname_stripped);
  }
  if (!Equal(symname_stripped, n_name_stripped))
    Printf(en, " (Renamed from '%s')", SwigType_namestr(n_name_stripped));
  if (!Equal(symname_stripped, c_name_stripped))
    Printf(ec, " (Renamed from '%s')", SwigType_namestr(c_name_stripped));
  if (!Equal(n_name_stripped, n_name_decl))
    Printf(en, " as %s", n_name_decl);
  if (!Equal(c_name_stripped, c_name_decl))
    Printf(ec, " as %s", c_name_decl);
  Printf(en, " ignored,");
  Printf(ec, ".");
  SWIG_WARN_NODE_BEGIN(n);
  if (redefined) {
    Swig_warning(WARN_PARSE_REDEFINED, Getfile(n), Getline(n), "%s\n", en);
    Swig_warning(WARN_PARSE_REDEFINED, Getfile(c), Getline(c), "%s\n", ec);
  } else if (!Strstr(Getattr(n, "storage"), "friend") && !Strstr(Getattr(c, "storage"), "friend")) {
    Swig_warning(WARN_PARSE_REDUNDANT, Getfile(n), Getline(n), "%s\n", en);
    Swig_warning(WARN_PARSE_REDUNDANT, Getfile(c), Getline(c), "%s\n", ec);
  }
  SWIG_WARN_NODE_END(n);
  Printf(e, "%s:%d:%s\n%s:%d:%s\n", Getfile(n), Getline(n), en, Getfile(c), Getline(c), ec);
  Setattr(n, "error", e);
  Delete(c_name_decl);
  Delete(n_name_decl);
  Delete(symname_stripped);
  Delete(c_name_stripped);
  Delete(n_name_stripped);
  Delete(e);
  Delete(en);
  Delete(ec);
}

/* -----------------------------------------------------------------------------
 * symbol_lookup()
 *
 * Internal function to look up a name in the symbol table supplied in symtab.
 * It searches that scope's own csymtab and then, recursively, each inherited
 * scope; it does not climb to the enclosing scopes.  Climbing to the enclosing
 * scopes is the caller's responsibility (see the parentNode loop in
 * Swig_symbol_clookup()), so inherited scopes are searched before enclosing ones.
 *
 * This function operates in the C namespace, not the target namespace.
 *
 * The checkfunc function is an optional callback that can be used to verify a particular
 * symbol match.   This is only used in some of the more exotic parts of SWIG. For instance,
 * verifying that a class hierarchy implements all pure virtual methods.  A checkfunc may
 * return a node further down the csym:nextSibling chain than the one passed to it.
 *
 * A checkfunc tests the target symbol named by 'name', so it must not be passed when 'name'
 * is a scope qualifier rather than the target.  A namespace or class naming an enclosing or
 * inherited scope is never the target, and a checkfunc such as symbol_is_template would
 * reject it and the lookup would wrongly fail.  When resolving a qualified name, resolve the
 * scope qualifier with a null checkfunc and only apply the checkfunc to the final target
 * symbol - see symbol_lookup_qualified().
 * ----------------------------------------------------------------------------- */

static int depth_of_the_lookup = 0;     /* swig4ada: and the next, how many lookups go on in the base classes of a scope. */
static int lookups_in_bases = 0;
static int lookups_by_scope = 0;     /* swig4ada: of a name with its scope ('Base::Base'). */

static Node *_symbol_lookup(const String *name, Symtab *symtab, Node *(*checkfunc)(Node *n)) {
  Node *n;
  List *inherit;
  Hash *sym = Getattr(symtab, "csymtab");
  if (Getmark(symtab))
    return 0;
  Setmark(symtab, 1);

  n = Getattr(sym, name);

#ifdef SWIG_DEBUG
  Printf(stderr, "symbol_look %s %p %p %s\n", name, n, symtab, Getattr(symtab, "name"));
#endif

  if (n) {
    /* if checkfunc is defined.  Call it to determine a match */
    if (checkfunc) {
      Node *cn = checkfunc(n);
      if (cn) {
        Setmark(symtab, 0);
        /* Note that checkfunc can return n != cn, where cn could be a node further down the csym linked list starting at n */
        return cn;
      }
    } else {
      Setmark(symtab, 0);
      return n;
    }
  }

  if (!n && SwigType_istemplate(name)) {
    String *dname = 0;
    Setmark(symtab, 0);
    dname = Swig_symbol_template_deftype(name, symtab);
    /* swig4ada: a name whose defaults and arguments are put in is the same the next time, or the time after. One which is another
       each time was sought for ever, deeper each time, as 'V<decltype (f<int ()> ())>' was (see Swig_symbol_template_deftype()). */
    if (!Equal(dname, name) && depth_of_the_lookup < 16) {
      depth_of_the_lookup++;
      n = _symbol_lookup(dname, symtab, checkfunc);
      depth_of_the_lookup--;
    }
    Delete(dname);
    if (n)
      return n;
    Setmark(symtab, 1);
  }

  inherit = Getattr(symtab, "inherit");
  if (inherit && use_inherit) {
    int i, len;
    /* swig4ada: the name of a class stands for the class within it, ahead of what a base class has by that name ('class
       const_iterator : public Point', where 'Point' has a typedef 'const_iterator', of Qhull: the copy constructor of the first
       took the second). Upstream finds the one of the base. With its own scope ahead of it the name is that of the constructor
       ('using Base::Base;'), and no type. */
    Symtab *outer = !lookups_by_scope && Equal(Getattr(symtab, "name"), name) ? Getattr(symtab, "parentNode") : 0;
    for (n = outer ? Getattr(Getattr(outer, "csymtab"), name) : 0; n; n = Getattr(n, "csym:nextSibling")) {
      if (Equal(nodeType(n), "class") && Getattr(n, "symtab") == symtab && (!checkfunc || checkfunc(n) == n)) {
        Setmark(symtab, 0);
        return n;
      }
    }
    len = Len(inherit);
    for (i = 0; i < len; i++) {
      lookups_in_bases++;
      n = _symbol_lookup(name, Getitem(inherit, i), checkfunc);
      lookups_in_bases--;
      if (n) {
        Setmark(symtab, 0);
        return n;
      }
    }
  }

  Setmark(symtab, 0);
  return 0;
}

static Node *symbol_lookup(const_String_or_char_ptr name, Symtab *symtab, Node *(*checkfunc)(Node *n)) {
  Node *n = 0;
  if (DohCheck(name)) {
    n = _symbol_lookup(name, symtab, checkfunc);
  } else {
    String *sname = NewString(name);
    n = _symbol_lookup(sname, symtab, checkfunc);
    Delete(sname);
  }
  return n;
}

/* -----------------------------------------------------------------------------
 * symbol_lookup_qualified()
 * ----------------------------------------------------------------------------- */

static Node *symbol_lookup_qualified(const_String_or_char_ptr name, Symtab *symtab, const String *prefix, int local, Node *(*checkfunc)(Node *n)) {
  /* This is a little funky, we search by fully qualified names */

  if (!symtab)
    return 0;
  if (!prefix) {
    Node *n;
    String *bname = 0;
    String *prefix = 0;
    Swig_scopename_split(name, &prefix, &bname);
    n = symbol_lookup_qualified(bname, symtab, prefix, local, checkfunc);
    Delete(bname);
    Delete(prefix);
    return n;
  } else {
    Symtab *st;
    Node *n = 0;
    /* Make qualified name of current scope */
    String *qalloc = 0;
    String *qname = Swig_symbol_qualifiedscopename(symtab);
    const String *cqname;
    if (qname) {
      if (Len(qname)) {
        if (prefix && Len(prefix)) {
          Printv(qname, "::", prefix, NIL);
        }
      } else {
        Append(qname, prefix);
      }
      qalloc = qname;
      cqname = qname;
    } else {
      cqname = prefix;
    }
    st = Getattr(symtabs, cqname);
    /* Found a scope match */
    if (st) {
      if (!name) {
        if (qalloc)
          Delete(qalloc);
        return st;
      }
      lookups_by_scope++;     /* swig4ada */
      n = symbol_lookup(name, st, checkfunc);
      lookups_by_scope--;
    }
    if (qalloc)
      Delete(qalloc);

    if (!n) {
      if (!local) {
        Node *pn = Getattr(symtab, "parentNode");
        if (pn)
          n = symbol_lookup_qualified(name, pn, prefix, local, checkfunc);

        /* Check inherited scopes */
        if (!n) {
          List *inherit = Getattr(symtab, "inherit");
          if (inherit && use_inherit) {
            int i, len;
            len = Len(inherit);
            for (i = 0; i < len; i++) {
              /* The prefix is a scope qualifier, so resolve it without checkfunc. checkfunc filters the
                 target symbol name, but name is not part of the prefix. The checkfunc is applied to name below. */
              Node *prefix_node = symbol_lookup(prefix, Getitem(inherit, i), 0);
              if (prefix_node) {
                Node *prefix_symtab = Getattr(prefix_node, "symtab");
                if (prefix_symtab) {
                  n = symbol_lookup(name, prefix_symtab, checkfunc);
                  break;
                }
              }
            }
          }
        }
      } else {
        n = 0;
      }
    }
    return n;
  }
}

/* -----------------------------------------------------------------------------
 * symbol_scope_lookup()
 *
 * Resolve a scope qualifier that may contain typedefs naming a class/struct
 * scope and return the resolved scope's symbol table. For example, given the
 * qualifier 'UBC::Me' where both UBC and Me are typedefs for a class, this
 * returns that class's symbol table. Returns 0 if the qualifier cannot be
 * resolved to a scope.
 * ----------------------------------------------------------------------------- */

static Symtab *symbol_scope_sought(const String *qualifier, Symtab *symtab) {
  Node *n = Swig_symbol_clookup(qualifier, symtab);
  int via_typedef = 0;
  while (n) {
    Symtab *st = Getattr(n, "symtab");
    if (st)
      /* Only resolve a qualifier that is reached through a typedef. A qualifier that resolves
         directly to a class or namespace scope (for example a namespace made visible by a using
         namespace directive) is left to the normal lookup - resolving it here would produce a
         non-canonical scope name that does not match the type's registered name at runtime. */
      return via_typedef ? st : 0;
    /* Not a scope itself - if it is a typedef to a class/struct, follow the typedef target */
    if (Checkattr(n, "nodeType", "cdecl") && Checkattr(n, "storage", "typedef")) {
      SwigType *type = Getattr(n, "type");
      if (type && SwigType_issimple(type)) {
        Symtab *ntab = Getattr(n, "sym:symtab");
        Node *nn = Swig_symbol_clookup(type, ntab);
        if (!nn && SwigType_istemplate(type)) {
          /* Reduce and fully qualify the template instantiation (eg 'TBase<(IntAlias)>' to
             'TBase<(int)>', or qualify a template name imported by a using declaration). The
             %template instantiation scope is registered under its fully qualified name, so this
             lets the lookup below find it. */
          SwigType *reduced = Swig_symbol_typedef_reduce(type, ntab);
          SwigType *qualified = Swig_symbol_type_qualify(reduced, ntab);
          nn = Swig_symbol_clookup(qualified, ntab);
          Delete(qualified);
          Delete(reduced);
        }
        if (nn && nn != n) {
          n = nn;
          via_typedef = 1;
          continue;
        }
      }
    }
    break;
  }
  return 0;
}

/* swig4ada: the same, with each answer kept until the outermost call returns, as no symbol is added meanwhile. Each of a chain
 * of aliases ('using B = typename A::type; using C = T<B>; using D = typename C::type;') asks for the scope of the one before
 * it several times, and that one again for the one before: the time grew twelvefold a link, so that a dozen had no end. A scope
 * which is asked for while it is sought is none. What is found while a class looks in its bases is not kept, as that class is
 * passed over until then. One which is none only as another was still being sought is marked as "cut", for what keeps its answers
 * for longer ('keep_answer'). */
static int scopes_cut_short = 0;

static Symtab *symbol_scope_lookup(const String *qualifier, Symtab *symtab) {
  static Hash *found = 0;
  static int depth = 0;
  String *key = NewStringf("%p %s", symtab, qualifier);
  DOH *known;
  Symtab *scope;
  const int cut_short = scopes_cut_short;
  if (!depth)
    found = NewHash();
  known = Getattr(found, key);
  if (known) {
    Delete(key);
    if (DohIsString(known) && !Equal(known, "none"))
      scopes_cut_short++;
    return DohIsString(known) ? 0 : known;
  }
  Setattr(found, key, "sought");
  depth++;
  scope = symbol_scope_sought(qualifier, symtab);
  depth--;
  if (lookups_in_bases)
    Delattr(found, key);
  else if (scope)
    Setattr(found, key, scope);
  else
    Setattr(found, key, cut_short == scopes_cut_short ? "none" : "cut");
  Delete(key);
  if (!depth)
    Delete(found);
  return scope;
}

/* -----------------------------------------------------------------------------
 * symbol_clookup_typedef_scope()
 *
 * Fallback lookup for a qualified name whose scope qualifier contains typedefs,
 * such as the member 'Integer' in 'UBC::Me::Integer' where UBC and Me are
 * typedefs for a class. symbol_lookup_qualified() only matches scope qualifiers
 * against registered scope names, so it does not resolve typedefs that appear as
 * a scope qualifier. Here the qualifier is resolved to its real scope first and
 * the base name is then looked up in that scope.
 * ----------------------------------------------------------------------------- */

static Node *symbol_clookup_typedef_scope(const String *name, Symtab *symtab, Node *(*checkfunc)(Node *n)) {
  Node *n = 0;
  String *prefix = Swig_scopename_prefix(name);
  if (prefix && !SwigType_istemplate(prefix)) {
    String *base = Swig_scopename_last(name);
    String *prefixbase = Swig_scopename_last(prefix);
    /* Only resolve a typedef or namespace scope qualifier here. Skip:
       - a template instantiation qualifier (eg 'Base<T>::member'), handled elsewhere;
       - an inheriting-constructor using declaration (eg 'using Base::Base'), where the member
         name matches the qualifier.  Resolving the qualifier scope of such a declaration would
         follow the constructor using declaration back to itself; it is handled by the
         constructor logic, not as a member. */
    if (!Equal(base, prefixbase)) {
      Symtab *scope = symbol_scope_lookup(prefix, symtab);
      if (scope)
        n = symbol_lookup(base, scope, checkfunc);
    }
    Delete(prefixbase);
    Delete(base);
  }
  Delete(prefix);
  return n;
}

/* -----------------------------------------------------------------------------
 * Swig_symbol_clookup_resolve_typedef()
 *
 * This function is identical to Swig_symbol_clookup() except that it
 * additionally follows any chain of typedef declarations to the node the name
 * ultimately refers to.
 * ----------------------------------------------------------------------------- */

Node *Swig_symbol_clookup_resolve_typedef(const_String_or_char_ptr name, Symtab *n) {
  Node *s = Swig_symbol_clookup(name, n);
  while (s && Equal(nodeType(s), "cdecl")) {
    if (Checkattr(s, "storage", "typedef")) {
      Node *next = Swig_symbol_clookup(Getattr(s, "type"), Getattr(s, "sym:symtab"));
      if (next == s)
        break; /* A self-referential typedef such as 'typedef struct foo foo;'. */
      s = next;
    } else
      break;
  }
  return s;
}

/* -----------------------------------------------------------------------------
 * Swig_symbol_clookup()
 *
 * Convenience wrapper around Swig_symbol_clookup_check() with no checkfunc
 * callback.
 * ----------------------------------------------------------------------------- */

Node *Swig_symbol_clookup(const_String_or_char_ptr name, Symtab *n) {
  return Swig_symbol_clookup_check(name, n, 0);
}

/* -----------------------------------------------------------------------------
 * Swig_symbol_clookup_check()
 *
 * Look up a symbol in the symbol table. This uses the C name, not scripting
 * names. Note: If we come across a using declaration, we follow it to get the
 * real node. Any using directives are also followed (but this is implemented in
 * symbol_lookup()).
 *
 * A checkfunc callback may be supplied to determine a symbol match. The purpose
 * is to support complicated algorithms that need to examine multiple definitions
 * of the same symbol that might appear in an inheritance hierarchy.
 * ----------------------------------------------------------------------------- */

Node *Swig_symbol_clookup_check(const_String_or_char_ptr name, Symtab *n, Node *(*checkfunc)(Node *n)) {
  Hash *hsym = 0;
  Node *s = 0;

  if (!n) {
    hsym = current_symtab;
  } else {
    if (!Checkattr(n, "nodeType", "symboltable")) {
      n = Getattr(n, "sym:symtab");
    }
    assert(n);
    if (n) {
      hsym = n;
    }
  }

  if (Swig_scopename_check(name)) {
    char *cname = Char(name);
    if (strncmp(cname, "::", 2) == 0) {
      String *nname = NewString(cname + 2);
      if (Swig_scopename_check(nname)) {
        s = symbol_lookup_qualified(nname, global_scope, 0, 0, checkfunc);
      } else {
        s = symbol_lookup(nname, global_scope, checkfunc);
      }
      Delete(nname);
    } else {
      String *prefix = Swig_scopename_prefix(name);
      if (prefix) {
        s = symbol_lookup_qualified(name, hsym, 0, 0, checkfunc);
        if (!s)
          s = symbol_clookup_typedef_scope(name, hsym, checkfunc);
        Delete(prefix);
        if (!s) {
          return 0;
        }
      }
    }
  }
  if (!s) {
    while (hsym) {
      s = symbol_lookup(name, hsym, checkfunc);
      if (s)
        break;
      hsym = Getattr(hsym, "parentNode");
      if (!hsym)
        break;
    }
  }

  /* Check if s is a 'using' node */
  while (s && Checkattr(s, "nodeType", "using")) {
    if (Getattr(s, "csym:nextSibling")) {
      /* overloaded using declarations and method declarations - don't chase the using declarations up the inheritance hierarchy  */
      break;
    } else {
      String *uname = Getattr(s, "uname");
      Symtab *un = Getattr(s, "sym:symtab");
      Node *ss = (!Equal(name, uname) || (un != n)) ? Swig_symbol_clookup_check(uname, un, checkfunc) : 0; /* avoid infinity loop */
      if (!ss && !checkfunc && !GetFlag(s, "swig4ada:using_undef_said")) {	/* swig4ada: said once of a declaration, and not at each lookup of its name */
        SetFlag(s, "swig4ada:using_undef_said");
        SWIG_WARN_NODE_BEGIN(s);
        Swig_warning(WARN_PARSE_USING_UNDEF, Getfile(s), Getline(s), "Nothing known about '%s'.\n", SwigType_namestr(uname));
        SWIG_WARN_NODE_END(s);
      }
      s = ss;
    }
  }
  return s;
}

/* -----------------------------------------------------------------------------
 * Swig_symbol_clookup_local()
 *
 * Convenience wrapper around Swig_symbol_clookup_local_check() with no checkfunc
 * callback.
 * ----------------------------------------------------------------------------- */

Node *Swig_symbol_clookup_local(const_String_or_char_ptr name, Symtab *n) {
  return Swig_symbol_clookup_local_check(name, n, 0);
}

/* -----------------------------------------------------------------------------
 * Swig_symbol_clookup_local_check()
 *
 * Same as Swig_symbol_clookup_check but parent nodes are not searched, that is,
 * just this symbol table is searched.
 * ----------------------------------------------------------------------------- */

Node *Swig_symbol_clookup_local_check(const_String_or_char_ptr name, Symtab *n, Node *(*checkfunc)(Node *)) {
  Hash *hsym;
  Node *s = 0;

  if (!n) {
    hsym = current_symtab;
  } else {
    if (!Checkattr(n, "nodeType", "symboltable")) {
      n = Getattr(n, "sym:symtab");
    }
    assert(n);
    hsym = n;
  }

  if (Swig_scopename_check(name)) {
    char *cname = Char(name);
    if (strncmp(cname, "::", 2) == 0) {
      String *nname = NewString(cname + 2);
      if (Swig_scopename_check(nname)) {
        s = symbol_lookup_qualified(nname, global_scope, 0, 0, checkfunc);
      } else {
        s = symbol_lookup(nname, global_scope, checkfunc);
      }
      Delete(nname);
    } else {
      s = symbol_lookup_qualified(name, hsym, 0, 0, checkfunc);
    }
  }
  if (!s) {
    s = symbol_lookup(name, hsym, checkfunc);
  }

  /* Check if s is a 'using' node */
  while (s && Checkattr(s, "nodeType", "using")) {
    if (Getattr(s, "csym:nextSibling")) {
      /* overloaded using declarations and method declarations - don't chase the using declarations up the inheritance hierarchy  */
      break;
    } else {
      String *uname = Getattr(s, "uname");
      Symtab *un = Getattr(s, "sym:symtab");
      Node *ss = Swig_symbol_clookup_local_check(uname, un, checkfunc);
      if (!ss && !checkfunc && !GetFlag(s, "swig4ada:using_undef_said")) {	/* swig4ada: said once of a declaration, and not at each lookup of its name */
        SetFlag(s, "swig4ada:using_undef_said");
        SWIG_WARN_NODE_BEGIN(s);
        Swig_warning(WARN_PARSE_USING_UNDEF, Getfile(s), Getline(s), "Nothing known about '%s'.\n", SwigType_namestr(uname));
        SWIG_WARN_NODE_END(s);
      }
      s = ss;
    }
  }
  return s;
}

/* -----------------------------------------------------------------------------
 * Swig_symbol_clookup_no_inherit()
 *
 * Symbol lookup like Swig_symbol_clookup but does not follow using directives.
 * Using declarations are followed.
 * ----------------------------------------------------------------------------- */

Node *Swig_symbol_clookup_no_inherit(const_String_or_char_ptr name, Symtab *n) {
  Node *s = 0;
  assert(use_inherit == 1);
  use_inherit = 0;
  s = Swig_symbol_clookup(name, n);
  use_inherit = 1;
  return s;
}

/* -----------------------------------------------------------------------------
 * Swig_symbol_cscope()
 *
 * Look up a scope name.
 * ----------------------------------------------------------------------------- */

Symtab *Swig_symbol_cscope(const_String_or_char_ptr name, Symtab *symtab) {
  char *cname = Char(name);
  if (strncmp(cname, "::", 2) == 0)
    return symbol_lookup_qualified(0, global_scope, name, 0, 0);
  return symbol_lookup_qualified(0, symtab, name, 0, 0);
}

/* -----------------------------------------------------------------------------
 * Swig_symbol_remove()
 *
 * Remove a symbol. If the symbol is an overloaded function and the symbol removed
 * is not the last in the list of overloaded functions, then the overloaded
 * names (sym:overname attribute) are changed to start from zero, eg __SWIG_0.
 * ----------------------------------------------------------------------------- */

void Swig_symbol_remove(Node *n) {
  symbols_are_changed = 1;     /* swig4ada */
  Symtab *symtab;
  String *symname;
  Node *symprev;
  Node *symnext;
  Node *fixovername = 0;
  symtab = Getattr(n, "sym:symtab");  /* Get symbol table object */
  symtab = Getattr(symtab, "symtab"); /* Get actual hash table of symbols */
  symname = Getattr(n, "sym:name");
  symprev = Getattr(n, "sym:previousSibling");
  symnext = Getattr(n, "sym:nextSibling");

  /* If previous symbol, just fix the links */
  if (symprev) {
    if (symnext) {
      Setattr(symprev, "sym:nextSibling", symnext);
      fixovername = symprev; /* fix as symbol to remove is somewhere in the middle of the linked list */
    } else {
      Delattr(symprev, "sym:nextSibling");
    }
  } else {
    /* If no previous symbol, see if there is a next symbol */
    if (symnext) {
      Setattr(symtab, symname, symnext);
      fixovername = symnext; /* fix as symbol to remove is at head of linked list */
    } else {
      if (symname && (!Swig_symbol_tags_apart || Getattr(symtab, symname) == n))	/* swig4ada: a type which a function or a variable hides has no place. */
        Delattr(symtab, symname);
    }
  }
  if (symnext) {
    if (symprev) {
      Setattr(symnext, "sym:previousSibling", symprev);
    } else {
      Delattr(symnext, "sym:previousSibling");
    }
  }
  Delattr(n, "sym:symtab");
  Delattr(n, "sym:previousSibling");
  Delattr(n, "sym:nextSibling");
  Delattr(n, "csym:nextSibling");
  Delattr(n, "sym:overname");
  Delattr(n, "csym:previousSibling");
  Delattr(n, "sym:overloaded");

  Swig_symbol_fix_overname(fixovername);
}

/* -----------------------------------------------------------------------------
 * Swig_symbol_fix_overname()
 *
 * Fix/update the sym:overname attribute for all the overloaded names.
 * The sym:overname attributes are changed to start from zero, eg __SWIG_0.
 * Call this when the linked lists for overloaded methods are modified.
 * ----------------------------------------------------------------------------- */

void Swig_symbol_fix_overname(Node *n) {
  if (n) {
    Node *nn = n;
    Node *head = n;
    int pn = 0;

    /* find head of linked list */
    while (nn) {
      head = nn;
      nn = Getattr(nn, "sym:previousSibling");
    }

    /* adjust all the sym:overname strings to start from 0 and increment by one */
    nn = head;
    while (nn) {
      String *overname = NewStringf("__SWIG_%d", pn);
      Delattr(nn, "sym:overname");
      Setattr(nn, "sym:overname", overname);
      Delete(overname);
      pn++;
      nn = Getattr(nn, "sym:nextSibling");
    }
  }
}

/* -----------------------------------------------------------------------------
 * Swig_symbol_qualified()
 *
 * Return the qualified name of a symbol
 * ----------------------------------------------------------------------------- */

String *Swig_symbol_qualified(Node *n) {
  Hash *symtab;
  if (Checkattr(n, "nodeType", "symboltable")) {
    symtab = n;
  } else {
    symtab = Getattr(n, "sym:symtab");
  }
  if (!symtab)
    return NewStringEmpty();
#ifdef SWIG_DEBUG
  Printf(stderr, "symbol_qscope %s %p %s\n", Getattr(n, "name"), symtab, Getattr(symtab, "name"));
#endif
  return Swig_symbol_qualifiedscopename(symtab);
}

/* -----------------------------------------------------------------------------
 * symbol_qualified_name()
 *
 * Return a copy of a symbol's name, qualified with the symbol's scope.  TypePass patches a class name
 * with its enclosing scope once the class contents have been traversed, so the name may or may not be
 * qualified already and the scope must not be added a second time (eg 'Space::Space::Point').
 * ----------------------------------------------------------------------------- */

static String *symbol_qualified_name(Node *n) {
  String *name = Copy(Getattr(n, "name"));
  if (!Swig_scopename_check(name)) {
    String *qname = Swig_symbol_qualified(n);
    if (qname && Len(qname)) {
      Insert(name, 0, "::");
      Insert(name, 0, qname);
    }
    Delete(qname);
  }
  return name;
}

/* -----------------------------------------------------------------------------
 * Swig_symbol_isoverloaded()
 *
 * Check if a symbol is overloaded.  Returns the first symbol if so.
 * ----------------------------------------------------------------------------- */

Node *Swig_symbol_isoverloaded(Node *n) {
  return Getattr(n, "sym:overloaded");
}

/* -----------------------------------------------------------------------------
 * swig4ada: the value of an argument of a template
 *
 * An instance is known by the text of its name, so 'Arr<double, 6>', 'Arr<double, 2 * 3>' and 'Arr<double, SIX>', which
 * are one class to C++, were three here: an argument which is a value is written as C++ has it, in digits, or as 'true'
 * or 'false'. The module works it out (Swig_symbol_argument_value, of the argument, the type which its parameter is
 * declared with, and the scope of each), and returns null for what it does not: that stays as it is.
 * ----------------------------------------------------------------------------- */

String *(*Swig_symbol_argument_value)(const String *argument, const SwigType *declared, Symtab *scope, Symtab *declared_scope) = 0;

extern void Swig_symbol_keys_worked_out(void);
extern int SwigType_argument_is_an_expression(const String *t);     /* stype.c, as the next */
extern void SwigType_parameter_replace(String *t, const String *pat, const String *rep);

/* Set where a template, or the value of an argument, is not known as yet. */
static int is_not_worked_out = 0;

/* The parameters of the template which is being parsed, which hide a constant of the same name. */
ParmList *Swig_symbol_hiding_parameters = 0;

static Node *symbol_is_template(Node *n) {
  return Checkattr(n, "nodeType", "template") ? n : 0;
}

/* One which a 'using' declaration may name ('using ns::Arr;'), which the lookup follows by the same check. */
static Node *symbol_names_a_template(Node *n) {
  return Checkattr(n, "nodeType", "using") && Getattr(n, "uname") ? n : symbol_is_template(n);
}

/* Whether an expression names a parameter which hides what else has its name. */
static int names_a_parameter(const String *text) {
  Parm *p;
  for (p = Swig_symbol_hiding_parameters; p; p = nextSibling(p)) {
    String *name = Getattr(p, "name");
    const char *c = name ? Char(text) : 0;
    while (c && (c = strstr(c, Char(name)))) {
      const char *after = c + Len(name);
      if ((c == Char(text) || !(isalnum((int)c[-1]) || c[-1] == '_')) && !(isalnum((int)*after) || *after == '_'))
        return 1;
      c = after;
    }
  }
  return 0;
}

/* The value of an argument as it is written in the name of an instance, or null. The parameters and the arguments are those
 * of the instance, as one parameter may be of the type which an earlier one is given ('template <class T, T Value>'). */
String *Swig_symbol_template_argument_value(const String *argument, Parm *parameter, ParmList *parameters, ParmList *arguments, Symtab *scope,
                                            Symtab *declared_scope) {
  SwigType *declared, *plain;
  String *value;
  Parm *p, *a;
  const char *c = argument ? Char(argument) : "";
  if (!Swig_symbol_argument_value || !*c || !parameter || !Getattr(parameter, "type") || strchr(c, '$') || strstr(c, "...") || names_a_parameter(argument))
    return 0;

  declared = Copy(Getattr(parameter, "type"));
  if (SwigType_isvariadic(declared))
    SwigType_del_variadic(declared);
  if (Equal(declared, "typename") || Equal(declared, "class")) {
    /* A type which is not known ('std::size_t'), or which is a parameter, was taken for a concept. */
    Node *constraint = GetFlag(parameter, "constraint:unresolved") ? Getattr(parameter, "constraint") : 0;
    Delete(declared);
    declared = constraint ? Copy(Getattr(constraint, "type")) : 0;
  }
  if (!declared || Strncmp(declared, "template", 8) == 0) {
    Delete(declared);
    return 0;
  }
  plain = SwigType_strip_qualifiers(declared);
  Delete(declared);
  for (p = parameters, a = arguments; p && a && p != parameter; p = nextSibling(p), a = nextSibling(a)) {
    if (Getattr(p, "name") && Equal(Getattr(p, "name"), plain) && Getattr(a, "type")) {
      Delete(plain);
      plain = SwigType_strip_qualifiers(Getattr(a, "type"));
      declared_scope = scope;
      break;
    }
  }
  value = Swig_symbol_argument_value(argument, plain, scope, declared_scope);
  if (!value)
    is_not_worked_out = 1;
  Delete(plain);
  return value;
}

/* Whether an argument is an expression which names an instance ('(x ? Num<(3)>::value : y) > 2'), and so is none itself. */
int Swig_symbol_names_an_instance_within(const String *argument) {
  return strstr(Char(argument), "<(") && SwigType_argument_is_an_expression(argument);
}

/* The parameter which takes the argument after that of 'parameter': a pack takes all which are left. */
static Parm *parameter_after(Parm *parameter) {
  return parameter && Getattr(parameter, "type") && !SwigType_isvariadic(Getattr(parameter, "type")) ? nextSibling(parameter) : parameter;
}

/* The name which a text ends with ('ns::Arr', of 'f(int,p.ns::Arr'), with the arguments of the instances which it has as its
 * scope. */
static String *name_at_the_end(const String *text) {
  const char *start = Char(text);
  const char *c = start + Len(text);
  while (c > start) {
    if (isalnum((int)c[-1]) || c[-1] == '_') {
      c--;
    } else if (c - start > 1 && c[-1] == ':' && c[-2] == ':') {     /* And not the ':' of a conditional. */
      c -= 2;
    } else if (c - start > 2 && c[-1] == '>' && c[-2] == ')') {
      int depth = 0;
      c--;
      do {
        c--;
        depth += *c == ')' ? 1 : *c == '(' ? -1 : 0;
      } while (c > start && depth);
      if (c > start)
        c--;
    } else {
      break;
    }
  }
  return NewString(c);
}

/* The type which an instance of an alias of a template is ('Crate<(int)>', of 'template <class T> using Crate = Box<T>;'), which the
 * parser gives, or null where it is not known ('Swig_cparse_template_alias'). */
SwigType *(*Swig_symbol_alias_type)(Node *alias, ParmList *arguments, Symtab *scope, int is_dependent) = 0;

/* How many aliases have been followed. */
int Swig_symbol_aliases_followed = 0;

/* A type which an alias gives may be one of a reference, or of an array, where C++ has the operators ahead of it another way: a
 * reference to a reference is one ('r.r.int'), a reference takes no qualifier, and the elements of an array take that of it. */
static void settle_operators(String *type) {
  int at;
  for (at = 0; at + 3 < Len(type); at++) {
    const char *c = Char(type) + at;
    if (at && (isalnum((int)c[-1]) || c[-1] == '_'))
      continue;
    if ((strncmp(c, "r.", 2) == 0 || strncmp(c, "z.", 2) == 0) && (strncmp(c + 2, "r.", 2) == 0 || strncmp(c + 2, "z.", 2) == 0)) {
      int of_rvalue = *c == 'z' && c[2] == 'z';
      Delslice(type, at, at + 4);
      Insert(type, at, of_rvalue ? "z." : "r.");
      at--;
    } else if (strncmp(c, "q(", 2) == 0 && strstr(c, ").")) {
      int length = (int)(strstr(c, ").") - c) + 2;
      const char *next = c + length;
      if (strncmp(next, "r.", 2) == 0 || strncmp(next, "z.", 2) == 0) {
        Delslice(type, at, at + length);
        at--;
      } else if (strncmp(next, "a(", 2) == 0 && strstr(next, ").")) {
        int array = (int)(strstr(next, ").") - next) + 2;
        String *qualifier = NewStringWithSize(c, length);
        Insert(type, at + length + array, qualifier);
        Delslice(type, at, at + length);
        Delete(qualifier);
        at += array - 1;
      } else if (strncmp(next, "q(", 2) == 0 && strstr(next, ").")) {
        int second = (int)(strstr(next, ").") - next) + 2;
        String *both = NewStringWithSize(next, second);
        if (strstr(Char(both), "const") == 0 && strncmp(c, "q(const", 7) == 0)
          SwigType_add_qualifier(both, "const");
        if (strstr(Char(both), "volatile") == 0 && strstr(c, "volatile") && strstr(c, "volatile") < next)
          SwigType_add_qualifier(both, "volatile");
        Delslice(type, at, at + length + second);
        Insert(type, at, both);
        Delete(both);
        at--;
      }
    }
  }
}

/* The last part of a name ('Crate', of 'ns::Crate'). */
static const char *last_part(const String *name) {
  const char *c = Char(name);
  const char *last = strrchr(c, ':');
  return last ? last + 1 : c;
}

/* Gives the instances which a name or a type names ('ns::Arr<(double,2*3)>::item') the values of their arguments, and has the type
 * which it is in the place of each which is one of an alias. */
void Swig_symbol_template_arguments_worked_out(String *name, Symtab *scope) {
  static int aliases_within = 0;
  int followed = 0, has_followed = 0;
  String *result;
  const char *c = Char(name);
  const char *start = c;
  if (!Swig_symbol_argument_value || !strstr(c, "<("))
    return;
  result = NewStringEmpty();
  while ((c = strstr(start, "<("))) {
    const char *end = c + 1;
    int depth = 0;
    char quote = 0;
    Node *n;
    do {
      if (quote) {
        if (*end == '\\' && end[1])
          end++;
        else if (*end == quote)
          quote = 0;
      } else if (*end == '\'' || *end == '"')
        quote = *end;
      else if (*end == '(')
        depth++;
      else if (*end == ')')
        depth--;
    } while (*end++ && depth);
    if (depth || *end != '>')
      break;
    Write(result, start, (int)(c - start));
    {
      String *its_name = name_at_the_end(result);
      String *text = NewStringWithSize(c + 1, (int)(end - c - 1));
      ParmList *arguments = SwigType_function_parms(text, 0);
      ParmList *parameters;
      Parm *a, *p;
      n = Len(its_name) ? Swig_symbol_clookup_check(its_name, scope, symbol_names_a_template) : 0;
      p = parameters = n ? Getattr(n, "templateparms") : 0;
      if (!n)
        is_not_worked_out = 1;
      for (a = arguments; a; a = nextSibling(a), p = parameter_after(p)) {
        String *value = Swig_symbol_template_argument_value(Getattr(a, "type"), p, parameters, arguments, scope, n ? Getattr(n, "sym:symtab") : 0);
        if (value) {
          Setattr(a, "type", value);
          Delete(value);
        } else if (Getattr(a, "type")) {
          Swig_symbol_template_arguments_worked_out(Getattr(a, "type"), scope);
        }
      }
      if (n && GetFlag(n, "aliastemplate") && Swig_symbol_alias_type && aliases_within < 100 && !strchr(Char(text), '$') && !names_a_parameter(its_name)) {
        SwigType *type = Swig_symbol_alias_type(n, arguments, scope, names_a_parameter(text));
        if (type) {
          const char *member = end + 1;
          const char *alias = last_part(its_name);
          size_t length = strlen(alias);
          aliases_within++;
          Swig_symbol_template_arguments_worked_out(type, scope);
          aliases_within--;
          Delslice(result, Len(result) - Len(its_name), DOH_END);
          Append(result, type);
          if (strncmp(member, "::", 2) == 0 && strncmp(member + 2, alias, length) == 0 && !isalnum((int)member[length + 2]) && member[length + 2] != '_') {
            /* The constructor of the class, which 'using Crate<int>::Crate;' names by the alias. */
            String *of_class = SwigType_templateprefix(type);
            Printf(result, "::%s", last_part(of_class));
            end += length + 2;
            Delete(of_class);
          }
          Delete(type);
          followed = 1;
          Swig_symbol_aliases_followed++;
        }
      }
      if (!followed) {
        Append(result, "<(");
        for (a = arguments; a; a = nextSibling(a))
          Printf(result, "%s%s", Getattr(a, "type"), nextSibling(a) ? "," : "");
        Append(result, ")>");
      }
      Delete(arguments);
      Delete(text);
      Delete(its_name);
    }
    start = end + 1;
    has_followed |= followed;
    followed = 0;
  }
  Append(result, start);
  if (has_followed)
    settle_operators(result);
  if (!Equal(result, name)) {
    Clear(name);
    Append(name, result);
    Swig_symbol_keys_worked_out();     /* What a directive wrote so as well. */
  }
  Delete(result);
}

/* A directive which names an instance ('%rename (length) Arr<double, 2 * 3>::size;', or a typemap for one) stands ahead of the
 * template most often, and is kept in a table by the name as it is written there. Such a key is noted here, and what it has
 * in the table is moved to the name by which the instance is known, once its arguments are worked out. */
static List *waiting_keys = 0;

void Swig_symbol_key_waits(Hash *table, const String *key) {
  Hash *each;
  if (!Swig_symbol_argument_value || !key || !Strstr(key, "<("))
    return;
  if (!waiting_keys)
    waiting_keys = NewList();
  each = NewHash();
  Setattr(each, "table", table);
  Setattr(each, "key", key);
  Append(waiting_keys, each);
  Delete(each);
}

/* Adds to a table what another has and it has not. The children of a '%extend' are added to those which are there. */
static void merge_table(Hash *table, Hash *other) {
  Iterator i;
  if (Equal(nodeType(table), "extend")) {
    Node *child = firstChild(other);
    if (child)
      appendChild(table, child);
    return;
  }
  for (i = First(other); i.key; i = Next(i)) {
    DOH *there = Getattr(table, i.key);
    if (!there)
      Setattr(table, i.key, i.item);
    else if (DohIsMapping(there) && DohIsMapping(i.item))
      merge_table(there, i.item);
  }
}

void Swig_symbol_keys_worked_out(void) {
  static int is_at_it = 0;
  int i;
  if (is_at_it || !waiting_keys)
    return;
  is_at_it = 1;
  for (i = 0; i < Len(waiting_keys);) {
    Hash *each = Getitem(waiting_keys, i);
    Hash *table = Getattr(each, "table");
    String *key = Getattr(each, "key");
    String *worked = Copy(key);
    DOH *item = Getattr(table, key);
    is_not_worked_out = 0;
    Swig_symbol_template_arguments_worked_out(worked, 0);
    if (item && !Equal(worked, key)) {
      DOH *there = Getattr(table, worked);
      if (!there)
        Setattr(table, worked, item);
      else if (DohIsMapping(there) && DohIsMapping(item) && there != item)
        merge_table(there, item);
      Delattr(table, key);
      Setattr(each, "key", worked);
    }
    Delete(worked);
    if (item && is_not_worked_out)
      i++;
    else
      Delitem(waiting_keys, i);
  }
  is_at_it = 0;
}

/* -----------------------------------------------------------------------------
 * symbol_template_qualify()
 *
 * Internal function to create a fully qualified type name for templates
 * ----------------------------------------------------------------------------- */

/* swig4ada: what a name with a scope or with arguments is, is kept until the outermost call which asks for one returns, as no symbol is
 * added meanwhile. The functions below ask each other for the same names again and again: a chain of aliases in a class took twice
 * the time for each two links more ('using B = W<A>; using C = B::type;', a minute for twenty). What such a call notes beside its answer
 * is kept with it. Not kept is what is found while a class looks in its bases, or while a scope is sought which it asked for, as either
 * may be another later.
 *
 * A module which walks the tree once the tables of symbols are whole says so ('Swig_symbol_answers_last', which no header declares),
 * and the answers are then kept from one question to the next, until a table of symbols is changed ('symbols_are_changed'). A typemap
 * is sought for each parameter of each function, by each of its methods and for each form of the type, and each lookup asked afresh
 * what the same type is in full: three tenths of the time of a long run. The whole of Swig_symbol_type_qualify() is then an answer
 * too. What a lookup that is under way has an answer depend on is then in the key ('lookups_by_scope', 'depth_of_the_lookup').
 * With 2 each answer which is taken is worked out again, as it was before answers were kept for longer, and one which differs
 * is reported: the check of a change to what an answer depends on. */
static Hash *answers = 0;
static int answers_depth = 0;
int Swig_symbol_answers_last = 0;
int Swig_symbol_answers_checked = 0;       /* How many were worked out again, with 2, */
int Swig_symbol_answers_differing = 0;     /* and how many of those were not what was kept. */

static String *answer_key(const char *kind, const SwigType *type, Symtab *st) {
  const int lasting = Swig_symbol_answers_last != 0;
  if (lookups_in_bases || !(Strstr(type, "::") || Strstr(type, "<(")))
    return 0;
  return NewStringf("%s %p %p %d %d %s", kind, st ? st : current_symtab, Swig_symbol_hiding_parameters, lasting && lookups_by_scope,
                    lasting ? depth_of_the_lookup : 0, type);
}

/* Whether what is kept may be taken: within an outermost call, as ever, and by the next one where a module has the answers last and
   no table of symbols was changed since they were begun. What holds no more is forgotten. */
static int answers_hold(void) {
  if (answers && !answers_depth && (symbols_are_changed || !Swig_symbol_answers_last)) {
    Delete(answers);
    answers = 0;
  }
  return answers != 0;
}

static SwigType *kept_answer(const String *key) {
  Hash *kept = key && answers_hold() ? Getattr(answers, key) : 0;
  if (!kept)
    return 0;
  if (GetFlag(kept, "unworked"))
    is_not_worked_out = 1;
  if (GetFlag(kept, "followed"))
    Swig_symbol_aliases_followed++;
  return Copy(Getattr(kept, "type"));
}

/* Asks for an answer which is not kept, and keeps it. */
static SwigType *keep_answer(const String *key, const SwigType *type, Symtab *st, SwigType *(*ask)(const SwigType *, Symtab *)) {
  const int unworked = is_not_worked_out, followed = Swig_symbol_aliases_followed, cut_short = scopes_cut_short;
  SwigType *answer;
  if (!key)
    return ask(type, st);
  if (!answers_hold()) {
    answers = NewHash();
    symbols_are_changed = 0;
  }
  answers_depth++;
  is_not_worked_out = 0;
  answer = ask(type, st);
  if (cut_short == scopes_cut_short) {
    Hash *kept = NewHash();
    Setattr(kept, "type", answer);
    if (is_not_worked_out)
      SetFlag(kept, "unworked");
    if (followed != Swig_symbol_aliases_followed)
      SetFlag(kept, "followed");
    Setattr(answers, key, kept);
    Delete(kept);
    answer = Copy(answer);
  }
  is_not_worked_out |= unworked;
  if (!--answers_depth && (symbols_are_changed || !Swig_symbol_answers_last)) {
    Delete(answers);
    answers = 0;
  }
  return answer;
}

/* Works an answer which was taken out again, as it was worked out before answers were kept for longer, and says where the two differ.
   'kind' is null for an answer which was not kept at all until then. Everything which the asking notes is put back. */
static void check_the_answer(const String *key, const SwigType *answer, const char *kind, const SwigType *type, Symtab *st,
                             SwigType *(*ask)(const SwigType *, Symtab *)) {
  static int checking = 0;
  Hash *held = answers, *kept = Getattr(answers, key);
  const int depth = answers_depth, changed = symbols_are_changed, mode = Swig_symbol_answers_last;
  const int unworked = is_not_worked_out, followed = Swig_symbol_aliases_followed, cut_short = scopes_cut_short;
  String *key_as_it_was;
  SwigType *anew;
  if (checking)
    return;
  checking = 1;
  answers = 0;
  answers_depth = 0;
  Swig_symbol_answers_last = 0;
  is_not_worked_out = 0;
  key_as_it_was = kind ? answer_key(kind, type, st) : 0;
  anew = keep_answer(key_as_it_was, type, st, ask);
  if (cut_short == scopes_cut_short) {     /* One which was cut short says nothing. */
    Swig_symbol_answers_checked++;
    if (!Equal(anew, answer) || !is_not_worked_out != !GetFlag(kept, "unworked")
        || (followed != Swig_symbol_aliases_followed) != (GetFlag(kept, "followed") != 0)) {
      Swig_symbol_answers_differing++;
      Printf(stderr, "swig4ada: a kept answer differs: %s: kept '%s'%s%s, now '%s'%s%s\n", key, answer,
             GetFlag(kept, "unworked") ? " (not worked out)" : "", GetFlag(kept, "followed") ? " (an alias followed)" : "", anew,
             is_not_worked_out ? " (not worked out)" : "", followed != Swig_symbol_aliases_followed ? " (an alias followed)" : "");
    }
  }
  Delete(anew);
  Delete(key_as_it_was);
  Delete(answers);
  answers = held;
  answers_depth = depth;
  symbols_are_changed |= changed;
  Swig_symbol_answers_last = mode;
  is_not_worked_out = unworked;
  Swig_symbol_aliases_followed = followed;
  scopes_cut_short = cut_short;
  checking = 0;
}

/* The answer of one kind for a type: the one which is kept, or what 'ask' gives, which is then kept. One of a kind which 'lasting_alone'
   says is an answer only where a module has the answers last. */
static SwigType *answer_of(const char *kind, int lasting_alone, const SwigType *type, Symtab *st, SwigType *(*ask)(const SwigType *, Symtab *)) {
  String *key = lasting_alone && !Swig_symbol_answers_last ? 0 : answer_key(kind, type, st);
  SwigType *answer = kept_answer(key);
  if (!answer)
    answer = keep_answer(key, type, st, ask);
  else if (Swig_symbol_answers_last == 2)
    check_the_answer(key, answer, lasting_alone ? 0 : kind, type, st, ask);
  Delete(key);
  return answer;
}

/* This cache produces problems with OSS, don't active it */
/* #define SWIG_TEMPLATE_QUALIFY_CACHE */
static SwigType *symbol_template_qualified(const SwigType *e, Symtab *st) {
  String *tprefix, *tsuffix;
  SwigType *qprefix;
  String *targs;
  List *targslist;
  Node *tempn;
  Symtab *tscope;
  Iterator ti;
  Node *primary;          /* swig4ada */
  Parm *tp;
  ParmList *arguments;
#ifdef SWIG_TEMPLATE_QUALIFY_CACHE
  static Hash *qualify_cache = 0;
  String *scopetype = st ? NewStringf("%s::%s", Getattr(st, "name"), e) : NewStringf("%s::%s", Swig_symbol_getscopename(), e);
  if (!qualify_cache) {
    qualify_cache = NewHash();
  }
  if (scopetype) {
    String *cres = Getattr(qualify_cache, scopetype);
    if (cres) {
      Delete(scopetype);
      return Copy(cres);
    }
  }
#endif

  tprefix = SwigType_templateprefix(e);
  tsuffix = SwigType_templatesuffix(e);
  qprefix = Swig_symbol_type_qualify(tprefix, st);
  targs = SwigType_templateargs(e);
  targslist = SwigType_parmlist(targs);
  tempn = Swig_symbol_clookup_local(tprefix, st);
  tscope = tempn ? Getattr(tempn, "sym:symtab") : 0;
  Append(qprefix, "<(");
  primary = Swig_symbol_clookup_check(tprefix, st, symbol_names_a_template);
  tp = primary ? Getattr(primary, "templateparms") : 0;
  arguments = SwigType_function_parms(targs, 0);
  for (ti = First(targslist); ti.item;) {
    /* swig4ada: an argument which is worked out. */
    String *vparm = tp ? Swig_symbol_template_argument_value(ti.item, tp, Getattr(primary, "templateparms"), arguments, st, Getattr(primary, "sym:symtab")) : 0;
    tp = parameter_after(tp);
    if (vparm) {
      Append(qprefix, vparm);
      Delete(vparm);
      ti = Next(ti);
      if (ti.item)
        Putc(',', qprefix);
      continue;
    }
    if (Swig_symbol_names_an_instance_within(ti.item)) {     /* swig4ada */
      Append(qprefix, ti.item);
      ti = Next(ti);
      if (ti.item)
        Putc(',', qprefix);
      continue;
    }
    /* TODO: the logic here should be synchronised with that in SwigType_typedef_qualified() */
    /* TODO: ti.item might be a non-type parameter possibly within (), eg: (std::is_integral_v<(A)>||std::is_same_v<(A,node_t)>) */
    String *qparm = Swig_symbol_type_qualify(ti.item, st);
    if (tscope && (tscope != st)) {
      String *ty = Swig_symbol_type_qualify(qparm, tscope);
      Delete(qparm);
      qparm = ty;
    }

    vparm = Swig_symbol_template_param_eval(qparm, st);
    Append(qprefix, vparm);
    ti = Next(ti);
    if (ti.item) {
      Putc(',', qprefix);
    }
    Delete(qparm);
    Delete(vparm);
  }
  Append(qprefix, ")>");
  Append(qprefix, tsuffix);
  Delete(tprefix);
  Delete(tsuffix);
  Delete(targs);
  Delete(targslist);
  Delete(arguments);     /* swig4ada */
#ifdef SWIG_DEBUG
  Printf(stderr, "symbol_temp_qual %s %s\n", e, qprefix);
#endif
#ifdef SWIG_TEMPLATE_QUALIFY_CACHE
  Setattr(qualify_cache, scopetype, qprefix);
  Delete(scopetype);
#endif

  return qprefix;
}

static SwigType *symbol_template_qualify(const SwigType *e, Symtab *st) {     /* swig4ada */
  return answer_of("qualified", 0, e, st, symbol_template_qualified);
}

/* Symbol lookup check function that rejects constructor nodes, including the using
 * declaration nodes that inherit base constructors (which carry the class name).
 *
 * A constructor shares its enclosing class' name and occupies that name's slot in
 * the class' own csymtab.  A type lookup of the class name from within that scope
 * therefore finds the constructor; rejecting it lets the lookup fall through to the
 * class itself (found by climbing to the enclosing scope, or as a base class name
 * added to a derived scope by Swig_symbol_inherit()), which is what a type qualifier
 * names. */
static Node *symbol_no_constructor(Node *n) {
  return (Checkattr(n, "nodeType", "constructor") || (Checkattr(n, "nodeType", "using") && GetFlag(n, "usingctor"))) ? 0 : n;
}

/* -----------------------------------------------------------------------------
 * Swig_symbol_type_qualify()
 *
 * Create a fully qualified type name
 * Note: Does not resolve a constructor if passed in as the 'type'.
 * ----------------------------------------------------------------------------- */

static SwigType *symbol_type_qualified(const SwigType *t, Symtab *st);

SwigType *Swig_symbol_type_qualify(const SwigType *t, Symtab *st) {     /* swig4ada: an answer, where a module has the answers last. */
  return answer_of("type", 1, t, st, symbol_type_qualified);
}

static SwigType *symbol_type_qualified(const SwigType *t, Symtab *st) {
  List *elements;
  String *result = NewStringEmpty();
  int i, len;
  char *c = Char(t);
  if (strncmp(c, "::", 2) == 0) {
    Append(result, t);
    return result;
  }

  elements = SwigType_split(t);

  len = Len(elements);
  for (i = 0; i < len; i++) {
    String *e = Getitem(elements, i);
    if (SwigType_issimple(e)) {
      Node *n = 0;
      /* A scope qualifier that is a typedef resolving to a template instantiation must keep its
         template arguments during qualification.  For the C++11 alias 'using NodeIT = NodeI<LinksT>;'
         used as the qualifier in 'NodeIT::owners', rewrite it to the template-id 'NodeI<(LinksT)>::owners'
         so the template handling below preserves the arguments; otherwise the qualifier is reduced to the
         bare template name 'NodeI' and the arguments are lost, leaving template parameters unexpanded in
         the wrapped member's type. */
      String *eprefix = Swig_scopename_check(e) && !SwigType_istemplate(e) ? Swig_scopename_prefix(e) : 0;
      if (eprefix) {
        String *elast = Swig_scopename_last(e);
        String *eprefixlast = Swig_scopename_last(eprefix);
        /* Skip an inheriting-constructor using declaration (using Base::Base), where the unqualified-id
           matches the qualifier's last component.  That is handled by the constructor logic, not here. */
        if (!Equal(elast, eprefixlast)) {
          Node *pn = Swig_symbol_clookup(eprefix, st);
          if (pn && Checkattr(pn, "storage", "typedef")) {
            SwigType *pt = Getattr(pn, "type");
            if (pt && SwigType_istemplate(pt)) {
              /* Reduce typedefs in the template arguments so the qualifier names the registered
                 instantiation scope (eg 'TBase<(IntAlias)>' becomes 'TBase<(int)>').  The template-id
                 itself is kept rather than fully qualified - qualifying a bare template-id collapses it
                 back to the template name and loses the arguments again. */
              Symtab *ptab = Getattr(pn, "sym:symtab");
              SwigType *reduced = Swig_symbol_typedef_reduce(pt, ptab);
              Clear(e);
              Printf(e, "%s::%s", reduced, elast);
              Delete(reduced);
            }
          }
        }
        Delete(eprefixlast);
        Delete(elast);
        Delete(eprefix);
      }
      /* Note: the unary scope operator (::) is being removed from the template parameters here. */
      n = Swig_symbol_clookup_check(e, st, symbol_no_constructor);
      if (n) {
        String *qname = symbol_qualified_name(n);
        Clear(e);
        Append(e, qname);
        Delete(qname);
#ifdef SWIG_DEBUG
        Printf(stderr, "symbol_qual_ei %d %s %s %p\n", i, Getattr(n, "name"), e, st);
#endif
      } else if (SwigType_istemplate(e)) {
        SwigType *ty = symbol_template_qualify(e, st);
        Clear(e);
        Append(e, ty);
        Delete(ty);
      }
      if (strncmp(Char(e), "::", 2) == 0) {
        Delitem(e, 0);
        Delitem(e, 0);
      }
      Append(result, e);
    } else if (SwigType_isfunction(e)) {
      List *parms = SwigType_parmlist(e);
      String *s = NewString("f(");
      Iterator pi = First(parms);
      while (pi.item) {
        String *pf = Swig_symbol_type_qualify(pi.item, st);
        Append(s, pf);
        pi = Next(pi);
        if (pi.item) {
          Append(s, ",");
        }
        Delete(pf);
      }
      Append(s, ").");
      Append(result, s);
      Delete(parms);
      Delete(s);
    } else {
      Append(result, e);
    }
  }
  Delete(elements);
#ifdef SWIG_DEBUG
  Printf(stderr, "symbol_qualify %s %s %p %s\n", t, result, st, st ? Getattr(st, "name") : 0);
#endif

  return result;
}

/* -----------------------------------------------------------------------------
 * Swig_symbol_template_reduce()
 * Resolves template parameter types
 * For example:
 *   typedef int Int;
 *   typedef Int Integer;
 * with input:
 *   Foo<(Int,Integer)>
 * returns:
 *   Foo<(int,int)>
 * ----------------------------------------------------------------------------- */

static SwigType *Swig_symbol_template_reduce(SwigType *qt, Symtab *ntab) {
  Parm *p;
  String *templateargs = SwigType_templateargs(qt);
  List *parms = SwigType_parmlist(templateargs);
  Iterator pi = First(parms);
  String *tprefix = SwigType_templateprefix(qt);
  String *tsuffix = SwigType_templatesuffix(qt);
  String *qprefix = SwigType_typedef_qualified(tprefix);
  Append(qprefix, "<(");
  while ((p = pi.item)) {
    String *np;
    String *tp = Swig_symbol_typedef_reduce(p, ntab);
    String *qp = Swig_symbol_type_qualify(tp, ntab);
    Node *n = Swig_symbol_clookup(qp, ntab);
    if (n) {
      np = symbol_qualified_name(n);
      Delete(tp);
      tp = np;
    } else {
      np = qp;
    }
    Append(qprefix, np);
    pi = Next(pi);
    if (pi.item) {
      Append(qprefix, ",");
    }
    Delete(qp);
    Delete(tp);
  }
  Append(qprefix, ")>");
  Append(qprefix, tsuffix);
  Delete(parms);
  Delete(tprefix);
  Delete(tsuffix);
  Delete(templateargs);
  return qprefix;
}

/* -----------------------------------------------------------------------------
 * Swig_symbol_typedef_reduce()
 *
 * Chase a typedef through symbol tables looking for a match.
 * ----------------------------------------------------------------------------- */

static SwigType *symbol_typedef_reduced(const SwigType *ty, Symtab *tab);

SwigType *Swig_symbol_typedef_reduce(const SwigType *ty, Symtab *tab) {     /* swig4ada */
  return answer_of("reduced", 0, ty, tab, symbol_typedef_reduced);
}

static SwigType *symbol_typedef_reduced(const SwigType *ty, Symtab *tab) {
  SwigType *prefix, *base;
  Node *n;
  String *nt;

  base = SwigType_base(ty);
  prefix = SwigType_prefix(ty);

  n = Swig_symbol_clookup(base, tab);
  if (!n) {
    if (SwigType_istemplate(base)) {
      SwigType *qt = Swig_symbol_template_reduce(base, tab);
      Append(prefix, qt);
      Delete(qt);
#ifdef SWIG_DEBUG
      Printf(stderr, "symbol_reduce (a) %s %s\n", ty, prefix);
#endif
      Delete(base);
      return prefix;
    } else {
      Delete(prefix);
#ifdef SWIG_DEBUG
      Printf(stderr, "symbol_reduce (b) %s %s\n", ty, ty);
#endif
      return Copy(ty);
    }
  }
  nt = Getattr(n, "nodeType");
  if (Equal(nt, "using")) {
    String *uname = Getattr(n, "uname");
    if (uname) {
      n = Swig_symbol_clookup(base, Getattr(n, "sym:symtab"));
      if (!n) {
        Delete(base);
        Delete(prefix);
#ifdef SWIG_DEBUG
        Printf(stderr, "symbol_reduce (c) %s %s\n", ty, ty);
#endif
        return Copy(ty);
      }
    }
  }
  if (Equal(nt, "cdecl")) {
    String *storage = Getattr(n, "storage");
    if (storage && (Equal(storage, "typedef"))) {
      SwigType *decl;
      SwigType *rt;
      SwigType *qt;
      Symtab *ntab;
      SwigType *nt = Copy(Getattr(n, "type"));

      /* Fix for case 'typedef struct Hello hello;' */
      {
        const char *dclass[3] = {"struct ", "union ", "class "};
        int i;
        char *c = Char(nt);
        for (i = 0; i < 3; i++) {
          if (strstr(c, dclass[i]) == c) {
            Replace(nt, dclass[i], "", DOH_REPLACE_FIRST);
          }
        }
      }
      decl = Getattr(n, "decl");
      if (decl) {
        SwigType_push(nt, decl);
      }
      SwigType_push(nt, prefix);
      Delete(base);
      Delete(prefix);
      ntab = Getattr(n, "sym:symtab");
      rt = Swig_symbol_typedef_reduce(nt, ntab);
      qt = Swig_symbol_type_qualify(rt, ntab);
      if (SwigType_istemplate(qt)) {
        SwigType *qtr = Swig_symbol_template_reduce(qt, ntab);
        Delete(qt);
        qt = qtr;
      }
      Delete(nt);
      Delete(rt);
#ifdef SWIG_DEBUG
      Printf(stderr, "symbol_reduce (d) %s %s\n", qt, ty);
#endif
      return qt;
    }
  }
  Delete(base);
  Delete(prefix);
#ifdef SWIG_DEBUG
  Printf(stderr, "symbol_reduce (e) %s %s\n", ty, ty);
#endif
  return Copy(ty);
}

/* -----------------------------------------------------------------------------
 * Swig_symbol_string_qualify()
 *
 * This function takes a string and looks for identifiers.  Identifiers are
 * then qualified according to scope rules.  This function is used in a number
 * of settings including expression evaluation, scoping of conversion operators,
 * and so forth.
 * ----------------------------------------------------------------------------- */

String *Swig_symbol_string_qualify(String *s, Symtab *st) {
  int have_id = 0;
  String *id = NewStringEmpty();
  String *r = NewStringEmpty();
  char *c = Char(s);
  int first_char = 1;
  while (*c) {
    if (isalpha((int)*c) || (*c == '_') || (*c == ':') || (*c == '~' && first_char) || (isdigit((int)*c) && !first_char)) {
      Putc(*c, id);
      have_id = 1;
    } else {
      if (have_id) {
        String *qid = Swig_symbol_type_qualify(id, st);
        Append(r, qid);
        Clear(id);
        Delete(qid);
        have_id = 0;
      }
      Putc(*c, r);
    }
    first_char = (*c == ':');
    c++;
  }
  if (have_id) {
    String *qid = Swig_symbol_type_qualify(id, st);
    Append(r, qid);
    Delete(qid);
  }
  Delete(id);
  return r;
}

/* -----------------------------------------------------------------------------
 * Swig_symbol_template_defargs()
 *
 * Apply default arg from generic template default args
 * Returns a parameter list which contains missing default arguments (if any)
 * Note side effects: parms will also contain the extra parameters in its list
 * (but only if non-zero).
 * ----------------------------------------------------------------------------- */

ParmList *Swig_symbol_template_defargs(Parm *parms, Parm *targs, Symtab *tscope, Symtab *tsdecl) {
  ParmList *expandedparms = parms;
  if (Len(parms) < Len(targs)) {
    Parm *lp = parms;
    Parm *p = lp;
    Parm *tp = targs;
    while (p && tp) {
      p = nextSibling(p);
      tp = nextSibling(tp);
      if (p)
        lp = p;
    }
    while (tp) {
      String *value = Getattr(tp, "value");
      if (value) {
        Parm *cp;
        Parm *ta = targs;
        Parm *p = expandedparms;     /* swig4ada: 'parms' is none where no argument is given ('Backend<>'), and the defaults ahead of this one are here. */
        SwigType *nt = Swig_symbol_string_qualify(value, tsdecl);
        SwigType *ntq = 0;
#ifdef SWIG_DEBUG
        Printf(stderr, "value %s %s %s\n", value, nt, tsdecl ? Getattr(tsdecl, "name") : tsdecl);
#endif
        while (p && ta) {
          String *name = Getattr(ta, "name");
          String *pvalue = Getattr(p, "value");
          String *value = pvalue ? pvalue : Getattr(p, "type");
          String *ttq = Swig_symbol_type_qualify(value, tscope);
          /* value = SwigType_typedef_resolve_all(value); */
          SwigType_parameter_replace(nt, name, ttq);     /* swig4ada: in brackets, where it must be. */
          p = nextSibling(p);
          ta = nextSibling(ta);
          Delete(ttq);
        }
        ntq = Swig_symbol_type_qualify(nt, tsdecl);
        if (SwigType_istemplate(ntq)) {
          String *ty = Swig_symbol_template_deftype(ntq, tscope);
          Delete(ntq);
          ntq = ty;
        }
        {     /* swig4ada: a default which is an expression ('int M = N * 2'). */
          String *worked = Swig_symbol_template_argument_value(ntq, tp, targs, expandedparms, tsdecl, tsdecl);
          if (worked) {
            Delete(ntq);
            ntq = worked;
          }
        }
        cp = NewParmWithoutFileLineInfo(ntq, 0);
        if (lp) {
          set_nextSibling(lp, cp);
          Delete(cp);
        } else {
          expandedparms = cp;
        }
        lp = cp;
        tp = nextSibling(tp);
        Delete(nt);
        Delete(ntq);
      } else {
        tp = 0;
      }
    }
  }
  return expandedparms;
}

/* swig4ada: whether an element of a type which holds the arguments of a template is an instance, whose base has them, and not a
 * text of which a part is one: GCC's '__integer_pack(N<(L)>::value)...', of mp11's 'make_integer_sequence', whose base is what
 * follows its last dot, and has none. Such a text was taken for an instance, and the null of its arguments ended the run. */
static int is_an_instance(const SwigType *e) {
  String *base = SwigType_base(e);
  String *targs = SwigType_templateargs(base);
  int result = targs != 0;
  Delete(targs);
  Delete(base);
  return result;
}

/* -----------------------------------------------------------------------------
 * Swig_symbol_template_deftype()
 *
 * Apply default args to generic template type
 * Return input type with template args expanded to include default template args
 * ----------------------------------------------------------------------------- */

#define SWIG_TEMPLATE_DEFTYPE_CACHE
SwigType *Swig_symbol_template_deftype(const SwigType *type, Symtab *tscope) {
  String *result = NewStringEmpty();
  List *elements = SwigType_split(type);
  int len = Len(elements);
  int i;
#ifdef SWIG_TEMPLATE_DEFTYPE_CACHE
  Symtab *tscope_asked = tscope;     /* swig4ada: which is set to another below. */
  static Hash *s_cache = 0;
  Hash *scope_cache;
  /* The lookup depends on the current scope and potential namespace qualification.
     Looking up x in namespace y is not the same as looking up x::y in outer scope.
     -> we use a 2-level hash: first scope and then symbol. */
  String *scope_name = tscope ? Swig_symbol_qualifiedscopename(tscope) : Swig_symbol_qualifiedscopename(current_symtab);
  String *type_name = tscope ? NewStringf("%s::%s", Getattr(tscope, "name"), type) : NewStringf("%s::%s", Swig_symbol_getscopename(), type);
  if (!scope_name)
    scope_name = NewString("::");
  if (!s_cache) {
    s_cache = NewHash();
  }
  scope_cache = Getattr(s_cache, scope_name);
  if (scope_cache) {
    String *cres = Getattr(scope_cache, type_name);
    if (cres) {
      Append(result, cres);
#ifdef SWIG_DEBUG
      Printf(stderr, "cached deftype %s(%s) -> %s\n", type, scope_name, result);
#endif
      Delete(type_name);
      Delete(scope_name);
      return result;
    }
  } else {
    scope_cache = NewHash();
    Setattr(s_cache, scope_name, scope_cache);
    Delete(scope_name);
  }
#endif

#ifdef SWIG_DEBUG
  Printf(stderr, "finding deftype %s\n", type);
#endif

  for (i = 0; i < len; i++) {
    String *e = Getitem(elements, i);
    if (SwigType_isfunction(e)) {
      String *s = NewString("f(");
      List *parms = SwigType_parmlist(e);
      Iterator pi = First(parms);
      while (pi.item) {
        String *pf = SwigType_istemplate(e) ? Swig_symbol_template_deftype(pi.item, tscope) : Swig_symbol_type_qualify(pi.item, tscope);
        Append(s, pf);
        pi = Next(pi);
        if (pi.item) {
          Append(s, ",");
        }
        Delete(pf);
      }
      Append(s, ").");
      Append(result, s);
      Delete(s);
      Delete(parms);
    } else if (SwigType_istemplate(e) && is_an_instance(e)) {     /* swig4ada */
      String *prefix = SwigType_prefix(e);
      String *base = SwigType_base(e);
      String *tprefix = SwigType_templateprefix(base);
      String *targs = SwigType_templateargs(base);
      String *tsuffix = SwigType_templatesuffix(base);
      ParmList *tparms = SwigType_function_parms(targs, 0);
      Node *tempn = Swig_symbol_clookup_local_check(tprefix, tscope, symbol_is_template);
      if (!tempn && tsuffix && Len(tsuffix)) {
        tempn = Swig_symbol_clookup_check(tprefix, 0, symbol_is_template);
      }
#ifdef SWIG_DEBUG
      Printf(stderr, "deftype type %s %s %d\n", e, tprefix, (long)tempn);
#endif
      if (tempn) {
        ParmList *tnargs = Getattr(tempn, "templateparms");
        ParmList *expandedparms;
        Parm *p;
        Parm *tp = tnargs;             /* swig4ada: the parameter of each argument, */
        Symtab *tsused = tscope;       /* and the scope in which the arguments are written. */
        Symtab *tsdecl = Getattr(tempn, "sym:symtab");

#ifdef SWIG_DEBUG
        Printf(stderr, "deftype type %s %s %s\n", tprefix, targs, tsuffix);
#endif
        Append(tprefix, "<(");
        expandedparms = Swig_symbol_template_defargs(tparms, tnargs, tscope, tsdecl);
        p = expandedparms;
        tscope = tsdecl;
        while (p) {
          SwigType *ptype = Getattr(p, "type");
          SwigType *ttr = ptype ? ptype : Getattr(p, "value");
          int is_whole = Swig_symbol_names_an_instance_within(ttr);     /* swig4ada: which is left as it is, where it is not worked out. */
          SwigType *ttf = is_whole ? Copy(ttr) : Swig_symbol_type_qualify(ttr, tscope);
          SwigType *ttq = Swig_symbol_template_argument_value(ttr, tp, tnargs, expandedparms, tsused, tsdecl);     /* swig4ada */
          if (!ttq)
            ttq = is_whole ? Copy(ttr) : Swig_symbol_template_param_eval(ttf, tscope);
          tp = parameter_after(tp);
#ifdef SWIG_DEBUG
          Printf(stderr, "arg type %s\n", ttq);
#endif
          if (!is_whole && SwigType_istemplate(ttq)) {
            SwigType *ttd = Swig_symbol_template_deftype(ttq, tscope);
            Delete(ttq);
            ttq = ttd;
#ifdef SWIG_DEBUG
            Printf(stderr, "arg deftype %s\n", ttq);
#endif
          }
          Append(tprefix, ttq);
          p = nextSibling(p);
          if (p)
            Putc(',', tprefix);
          Delete(ttf);
          Delete(ttq);
        }
        Append(tprefix, ")>");
        Append(tprefix, tsuffix);
        Append(prefix, tprefix);
#ifdef SWIG_DEBUG
        Printf(stderr, "deftype %s %s \n", type, tprefix);
#endif
        Append(result, prefix);
      } else {
        Append(result, e);
      }
      Delete(prefix);
      Delete(base);
      Delete(tprefix);
      Delete(tsuffix);
      Delete(targs);
      Delete(tparms);
    } else {
      Append(result, e);
    }
  }
  Delete(elements);
#ifdef SWIG_TEMPLATE_DEFTYPE_CACHE
  Setattr(scope_cache, type_name, result);
  Delete(type_name);
  /* swig4ada: a name which has its defaults is its own. Whoever is given one asks again with it (Swig_symbol_cadd(), a lookup,
     Swig_features_get(), Swig_feature_set()), and one which came out otherwise each time had no end. */
  if (!Equal(result, type)) {
    String *whole_name = tscope_asked ? NewStringf("%s::%s", Getattr(tscope_asked, "name"), result) : NewStringf("%s::%s", Swig_symbol_getscopename(), result);
    if (!Getattr(scope_cache, whole_name))
      Setattr(scope_cache, whole_name, result);
    Delete(whole_name);
  }
#endif

  return result;
}

SwigType *Swig_symbol_template_param_eval(const SwigType *p, Symtab *symtab) {
  String *value = Copy(p);
  Node *lastnode = 0;
  while (1) {
    Node *n = Swig_symbol_clookup(value, symtab);
    if (n == lastnode)
      break;
    lastnode = n;
    if (n) {
      String *nt = Getattr(n, "nodeType");
      if (Equal(nt, "enumitem")) {
        /* An enum item.   Generate a fully qualified name */
        String *qn = Swig_symbol_qualified(n);
        if (qn && Len(qn)) {
          Append(qn, "::");
          Append(qn, Getattr(n, "name"));
          Delete(value);
          value = qn;
          continue;
        } else {
          Delete(qn);
          break;
        }
      } else if ((Equal(nt, "cdecl"))) {
        String *nv = Getattr(n, "value");
        if (nv) {
          Delete(value);
          value = Copy(nv);
          continue;
        }
      }
    }
    break;
  }
  return value;
}

/* -----------------------------------------------------------------------------
 * Swig_symbol_isvalid()
 *
 * Checks that s is a valid C symbol
 * ----------------------------------------------------------------------------- */

int Swig_symbol_isvalid(const String *s) {
  int valid = 0;
  const char *c = Char(s);
  if (c) {
    valid = isalpha((int)*c) || (*c == '_');
    while (valid && *++c) {
      valid = isalnum((int)*c) || (*c == '_');
    }
  }
  return valid;
}
