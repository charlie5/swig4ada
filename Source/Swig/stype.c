/* -----------------------------------------------------------------------------
 * This file is part of SWIG, which is licensed as a whole under version 3
 * (or any later version) of the GNU General Public License. Some additional
 * terms also apply to certain portions of SWIG. The full details of the SWIG
 * license and copyrights can be found in the LICENSE and COPYRIGHT files
 * included with the SWIG source code as distributed by the SWIG developers
 * and at https://www.swig.org/legal.html.
 *
 * stype.c
 *
 * This file provides general support for datatypes that are encoded in
 * the form of simple strings.
 * ----------------------------------------------------------------------------- */

#include "swig.h"
#include "cparse.h"
#include <ctype.h>
#include <limits.h>	/* swig4ada */

/* -----------------------------------------------------------------------------
 * Synopsis
 *
 * The purpose of this module is to provide a general purpose type representation
 * based on simple text strings.
 *
 * General idea:
 *
 * Types are represented by a base type (e.g., "int") and a collection of
 * type operators applied to the base (e.g., pointers, arrays, etc...).
 *
 * Encoding:
 *
 * Types are encoded as strings of type constructors such as follows:
 *
 *        String Encoding                 C Example
 *        ---------------                 ---------
 *        p.p.int                         int **
 *        a(300).a(400).int               int [300][400]
 *        p.q(const).char                 char const *
 *
 * All type constructors are denoted by a trailing '.':
 *
 *  'p.'                = Pointer (*)
 *  'r.'                = Reference (&)
 *  'z.'                = Rvalue reference (&&)
 *  'v.'                = Variadic (...)
 *  'a(n).'             = Array of size n  [n]
 *  'f(..,..).'         = Function with arguments  (args)
 *  'q(str).'           = Qualifier, such as const or volatile (cv-qualifier)
 *  'm(cls).'           = Pointer to member (cls::*)
 *  'auto.'             = C++20 constrained placeholder marker, always paired
 *                        with a 'c(<id>)' base, e.g. 'auto.c(Numeric)'
 *                        represents 'Numeric auto'.
 *  'c(<id>)'           = Base carrying the concept-id of a C++20
 *                        constrained 'Concept auto' placeholder.
 *
 * The encoding follows the order that you might describe a type in words.
 * For example "p.a(200).int" is "A pointer to array of int's" and
 * "p.q(const).char" is "a pointer to a const char".
 *
 * This representation of types is fairly convenient because ordinary string
 * operations can be used for type manipulation. For example, a type could be
 * formed by combining two strings such as the following:
 *
 *        "p.p." + "a(400).int" = "p.p.a(400).int"
 *
 * Similarly, one could strip a 'const' declaration from a type doing something
 * like this:
 *
 *        Replace(t,"q(const).","",DOH_REPLACE_ANY)
 *
 * More examples:
 *
 *        String Encoding                     C++ Example
 *        ---------------                     -----------
 *        p.f(bool).r.q(const).long           const long & (*)(bool)
 *        m(Funcs).q(const).f(bool).long      long (Funcs::*)(bool) const
 *        r.q(const).m(Funcs).f(int).long     long (Funcs::*const &)(int)
 *        m(Funcs).z.q(const).f(bool).long    long (Funcs::*)(bool) const &&
 *
 * Function decl examples:
 *
 *        f(bool).                            long a(bool);
 *        r.f(bool).                          long b(bool) &;
 *        z.f(bool).                          long c(bool) &&;
 *        z.q(const).f(bool).                 long d(bool) const &&;
 *
 * For the most part, this module tries to minimize the use of special
 * characters (*, [, <, etc...) in its type encoding.  One reason for this
 * is that SWIG might be extended to encode data in formats such as XML
 * where you might want to do this:
 *
 *      <function>
 *         <type>p.p.int</type>
 *         ...
 *      </function>
 *
 * Or alternatively,
 *
 *      <function type="p.p.int" ...>blah</function>
 *
 * In either case, it's probably best to avoid characters such as '&', '*', or '<'.
 *
 * Why not use C syntax?  Well, C syntax is fairly complicated to parse
 * and not particularly easy to manipulate---especially for adding, deleting and
 * composing type constructors.  The string representation presented here makes
 * this pretty easy.
 *
 * Why not use a bunch of nested data structures?  Are you kidding? How
 * would that be easier to use than a few simple string operations?
 * ----------------------------------------------------------------------------- */

SwigType *NewSwigType(int t) {
  switch (t) {
  case T_BOOL:
    return NewString("bool");
  case T_UNKNOWN:
    /* Handle like T_INT since we used to just use T_INT where we now use
     * T_UNKNOWN.
     */
  case T_INT:
    return NewString("int");
  case T_UINT:
    return NewString("unsigned int");
  case T_SHORT:
    return NewString("short");
  case T_USHORT:
    return NewString("unsigned short");
  case T_LONG:
    return NewString("long");
  case T_ULONG:
    return NewString("unsigned long");
  case T_FLOAT:
    return NewString("float");
  case T_DOUBLE:
    return NewString("double");
  case T_LONGDOUBLE:
    return NewString("long double");
  case T_FLTCPLX:
    return NewString("float _Complex");
  case T_COMPLEX:
    return NewString("_Complex");
  case T_CHAR:
    return NewString("char");
  case T_SCHAR:
    return NewString("signed char");
  case T_UCHAR:
    return NewString("unsigned char");
  case T_STRING:
    {
      SwigType *t = NewString("char");
      SwigType_add_qualifier(t, "const");
      SwigType_add_pointer(t);
      return t;
    }
  case T_WCHAR:
    return NewString("wchar_t");
  case T_WSTRING:
    {
      SwigType *t = NewString("wchar_t");
      SwigType_add_pointer(t);
      return t;
    }
  case T_LONGLONG:
    return NewString("long long");
  case T_ULONGLONG:
    return NewString("unsigned long long");
  case T_VOID:
    return NewString("void");
  case T_AUTO:
    return NewString("auto");
  default:
    break;
  }
  return NewStringEmpty();
}

/* -----------------------------------------------------------------------------
 * SwigType_push()
 *
 * Push a type constructor onto the type
 * ----------------------------------------------------------------------------- */

void SwigType_push(SwigType *t, String *cons) {
  if (!cons)
    return;
  if (!Len(cons))
    return;

  if (Len(t)) {
    char *c = Char(cons);
    if (c[strlen(c) - 1] != '.')
      Insert(t, 0, ".");
  }
  Insert(t, 0, cons);
}

/* -----------------------------------------------------------------------------
 * SwigType_ispointer_return()
 *
 * Testing functions for querying a raw datatype
 * ----------------------------------------------------------------------------- */

int SwigType_ispointer_return(const SwigType *t) {
  char *c;
  int idx;
  if (!t)
    return 0;
  c = Char(t);
  idx = (int)strlen(c) - 4;
  if (idx >= 0) {
    return (strcmp(c + idx, ").p.") == 0);
  }
  return 0;
}

int SwigType_isreference_return(const SwigType *t) {
  char *c;
  int idx;
  if (!t)
    return 0;
  c = Char(t);
  idx = (int)strlen(c) - 4;
  if (idx >= 0) {
    return (strcmp(c + idx, ").r.") == 0);
  }
  return 0;
}

int SwigType_isconst(const SwigType *t) {
  char *c;
  if (!t)
    return 0;
  c = Char(t);
  if (strncmp(c, "q(", 2) == 0) {
    String *q = SwigType_parm(t);
    if (strstr(Char(q), "const")) {
      Delete(q);
      return 1;
    }
    Delete(q);
  }
  /* Hmmm. Might be const through a typedef */
  if (SwigType_issimple(t)) {
    int ret;
    SwigType *td = SwigType_typedef_resolve(t);
    if (td) {
      ret = SwigType_isconst(td);
      Delete(td);
      return ret;
    }
  }
  return 0;
}

int SwigType_ismutable(const SwigType *t) {
  int r;
  SwigType *qt = SwigType_typedef_resolve_all(t);
  if (SwigType_isreference(qt) || SwigType_isrvalue_reference(qt)) {
    Delete(SwigType_pop(qt));
  } else {
    while (SwigType_isarray(qt)) {
      Delete(SwigType_pop(qt));
    }
  }
  r = SwigType_isconst(qt);
  Delete(qt);
  return r ? 0 : 1;
}

int SwigType_isenum(const SwigType *t) {
  char *c = Char(t);
  if (!t)
    return 0;
  if (strncmp(c, "enum ", 5) == 0) {
    return 1;
  }
  return 0;
}

int SwigType_issimple(const SwigType *t) {
  char *c = Char(t);
  if (!t)
    return 0;
  while (*c) {
    if (*c == '<') {
      int nest = 1;
      c++;
      while (*c && nest) {
        if (*c == '<')
          nest++;
        if (*c == '>')
          nest--;
        c++;
      }
      c--;
    }
    if (*c == '.')
      return 0;
    c++;
  }
  return 1;
}

/* -----------------------------------------------------------------------------
 * SwigType_default_create()
 *
 * Create the default type for this datatype. This takes a type and strips it
 * down to a generic form first by resolving all typedefs.
 *
 * Rules:
 *     Pointers:              p.SWIGTYPE
 *     References:            r.SWIGTYPE
 *     Arrays no dimension:   a().SWIGTYPE
 *     Arrays with dimension: a(ANY).SWIGTYPE
 *     Member pointer:        m(CLASS).SWIGTYPE
 *     Function pointer:      f(ANY).SWIGTYPE
 *     Enums:                 enum SWIGTYPE
 *     Types:                 SWIGTYPE
 *
 * Examples (also see SwigType_default_deduce):
 *
 *  int [2][4]
 *    a(2).a(4).int
 *    a(ANY).a(ANY).SWIGTYPE
 *
 *  struct A {};
 *  typedef A *Aptr;
 *  Aptr const &
 *    r.q(const).Aptr
 *    r.q(const).p.SWIGTYPE
 *
 *  enum E {e1, e2};
 *  enum E const &
 *    r.q(const).enum E
 *    r.q(const).enum SWIGTYPE
 * ----------------------------------------------------------------------------- */

SwigType *SwigType_default_create(const SwigType *ty) {
  SwigType *r = 0;
  List *l;
  Iterator it;
  int numitems;

  if (!SwigType_isvarargs(ty)) {
    SwigType *t = SwigType_typedef_resolve_all(ty);
    r = NewStringEmpty();
    l = SwigType_split(t);
    numitems = Len(l);

    if (numitems >= 1) {
      String *last_subtype = Getitem(l, numitems - 1);
      if (SwigType_isenum(last_subtype))
        Setitem(l, numitems - 1, NewString("enum SWIGTYPE"));
      else
        Setitem(l, numitems - 1, NewString("SWIGTYPE"));
    }

    for (it = First(l); it.item; it = Next(it)) {
      String *subtype = it.item;
      if (SwigType_isarray(subtype)) {
        if (Equal(subtype, "a()."))
          Append(r, NewString("a()."));
        else
          Append(r, NewString("a(ANY)."));
      } else if (SwigType_isfunction(subtype)) {
        Append(r, NewString("f(ANY).SWIGTYPE"));
        break;
      } else if (SwigType_ismemberpointer(subtype)) {
        Append(r, NewString("m(CLASS).SWIGTYPE"));
        break;
      } else {
        Append(r, subtype);
      }
    }

    Delete(l);
    Delete(t);
  }

  return r;
}

/* -----------------------------------------------------------------------------
 * SwigType_default_deduce()
 *
 * This function implements type deduction used in the typemap matching rules
 * and is very close to the type deduction used in partial template class
 * specialization matching in that the most specialized type is always chosen.
 * SWIGTYPE is used as the generic type. The basic idea is to repeatedly call
 * this function to find a deduced type until nothing matches.
 *
 * The type t must have already been converted to the default type via a call to
 * SwigType_default_create() before calling this function.
 *
 * Example deductions (matching the examples described in SwigType_default_create),
 * where the most specialized matches are highest in the list:
 *
 *    a(ANY).a(ANY).SWIGTYPE
 *    a(ANY).a().SWIGTYPE
 *    a(ANY).p.SWIGTYPE
 *    a(ANY).SWIGTYPE
 *    a().SWIGTYPE
 *    p.SWIGTYPE
 *    SWIGTYPE
 *
 *    r.q(const).p.SWIGTYPE
 *    r.q(const).SWIGTYPE
 *    r.SWIGTYPE
 *    SWIGTYPE
 *
 *    r.q(const).enum SWIGTYPE
 *    r.enum SWIGTYPE
 *    r.SWIGTYPE
 *    SWIGTYPE
 * ----------------------------------------------------------------------------- */

SwigType *SwigType_default_deduce(const SwigType *t) {
  SwigType *r = NewStringEmpty();
  List *l;
  Iterator it;
  int numitems;

  l = SwigType_split(t);

  numitems = Len(l);
  if (numitems >= 1) {
    String *last_subtype = Getitem(l, numitems - 1);
    int is_enum = SwigType_isenum(last_subtype);

    if (numitems >= 2) {
      String *subtype = Getitem(l, numitems - 2); /* last but one */
      if (SwigType_isarray(subtype)) {
        if (is_enum) {
          /* enum deduction, enum SWIGTYPE => SWIGTYPE */
          Setitem(l, numitems - 1, NewString("SWIGTYPE"));
        } else {
          /* array deduction, a(ANY). => a(). => p. */
          String *deduced_subtype = 0;
          if (Strcmp(subtype, "a().") == 0) {
            deduced_subtype = NewString("p.");
          } else if (Strcmp(subtype, "a(ANY).") == 0) {
            deduced_subtype = NewString("a().");
          } else {
            assert(0);
          }
          Setitem(l, numitems - 2, deduced_subtype);
        }
      } else if (SwigType_ismemberpointer(subtype)) {
        /* member pointer deduction, m(CLASS). => p. */
        Setitem(l, numitems - 2, NewString("p."));
      } else if (is_enum && !SwigType_isqualifier(subtype)) {
        /* enum deduction, enum SWIGTYPE => SWIGTYPE */
        Setitem(l, numitems - 1, NewString("SWIGTYPE"));
      } else {
        /* simple type deduction, eg, r.p.p. => r.p. */
        /* also function pointers eg, p.f(ANY). => p. */
        Delitem(l, numitems - 2);
      }
    } else {
      if (is_enum) {
        /* enum deduction, enum SWIGTYPE => SWIGTYPE */
        Setitem(l, numitems - 1, NewString("SWIGTYPE"));
      } else {
        /* delete the only item, we are done with deduction */
        Delitem(l, 0);
      }
    }
  } else {
    assert(0);
  }

  for (it = First(l); it.item; it = Next(it)) {
    Append(r, it.item);
  }

  if (Len(r) == 0) {
    Delete(r);
    r = 0;
  }

  Delete(l);
  return r;
}

/* -----------------------------------------------------------------------------
 * SwigType_namestr()
 *
 * Returns a string of the base type.  Takes care of template expansions
 * ----------------------------------------------------------------------------- */

String *SwigType_namestr(const SwigType *t) {
  String *r;
  String *suffix;
  List *p;
  int i, sz;
  char *d = Char(t);
  char *c = strstr(d, "<(");

  if (!c || !strstr(c + 2, ")>"))
    return NewString(t);

  r = NewStringWithSize(d, (int)(c - d));
  if (*(c - 1) == '<')
    Putc(' ', r);
  Putc('<', r);

  p = SwigType_parmlist(c + 1);
  sz = Len(p);
  for (i = 0; i < sz; i++) {
    String *str = SwigType_str(Getitem(p, i), 0);
    /* Avoid creating a <: token, which is the same as [ in C++ - put a space after '<'. */
    if (i == 0 && Len(str))
      Putc(' ', r);
    Append(r, str);
    if ((i + 1) < sz)
      Putc(',', r);
    Delete(str);
  }
  Putc(' ', r);
  Putc('>', r);
  suffix = SwigType_templatesuffix(t);
  if (Len(suffix) > 0) {
    String *suffix_namestr = SwigType_namestr(suffix);
    Append(r, suffix_namestr);
    Delete(suffix_namestr);
  } else {
    Append(r, suffix);
  }
  Delete(suffix);
  Delete(p);
  return r;
}

/* -----------------------------------------------------------------------------
 * SwigType_hide_tag()
 *
 * swig4ada: notes a class or an enumeration whose name another declaration of its scope hides ('struct stat' beside
 * the function 'stat', or 'struct Data Data;' in a class). C++ takes the name alone for that declaration, so such a
 * type is written with its keyword wherever a type is written ('struct stat *arg1'), by with_the_keyword_of_a_hidden_tag()
 * below. The name is given with its scopes ('Content::Data'). A language module notes them, ahead of its walk of the
 * tree; where none is noted, nothing differs.
 * ----------------------------------------------------------------------------- */

static Hash *hidden_tags = 0;

void SwigType_hide_tag(const_String_or_char_ptr name, const_String_or_char_ptr keyword) {
  if (!hidden_tags)
    hidden_tags = NewHash();
  Setattr(hidden_tags, name, keyword);
}

static void with_the_keyword_of_a_hidden_tag(String *written, const SwigType *base) {
  const char *c = Char(base);
  const String *keyword;
  if (!hidden_tags || !c)
    return;
  if (c[0] == ':' && c[1] == ':')
    c += 2;
  keyword = Getattr(hidden_tags, c);
  if (keyword) {
    Insert(written, 0, " ");
    Insert(written, 0, keyword);
  }
}

/* -----------------------------------------------------------------------------
 * SwigType_note_tagless_enum()
 *
 * swig4ada: notes an enumeration which has no tag, and is named by its typedef ('typedef enum { ... } Fmt;'). The type
 * pass enters each enumeration in the type table as 'enum <name>', by which the core knows the type that the name
 * resolves to for an enumeration, and the call of a function casts each argument to its resolved type: the cast of a
 * pointer to one was written '(enum Fmt const *)', a type which neither language has (C takes 'enum Fmt' for another
 * enumeration, which is not complete, and GCC 14 refuses the pointer; C++ refuses the name of a typedef after 'enum'),
 * in upstream too. Such a type is written without the keyword wherever a type is written, by
 * without_the_keyword_of_a_tagless_enum() below. The name is given with its scopes, as the type table has it
 * ('Outer::Kind'). Where none is noted, nothing differs.
 * ----------------------------------------------------------------------------- */

static Hash *tagless_enums = 0;

void SwigType_note_tagless_enum(const_String_or_char_ptr name) {
  if (!tagless_enums)
    tagless_enums = NewHash();
  Setattr(tagless_enums, name, "1");
}

static void without_the_keyword_of_a_tagless_enum(String *written, const SwigType *base) {
  const char *c = Char(base);
  if (!tagless_enums || !c || strncmp(c, "enum ", 5) != 0)
    return;
  c += 5;
  if (c[0] == ':' && c[1] == ':')
    c += 2;
  if (Getattr(tagless_enums, c) && strncmp(Char(written), "enum ", 5) == 0)
    Delslice(written, 0, 5);
}

/* swig4ada: the next two are of upstream since 4.5.1, as are the uses of the second below: the qualifiers of the type of a function
   follow its parameters, 'const & noexcept', and one which is no member may have a 'noexcept' ('p.q(noexcept).f(int).int'). */

/* Return a qualifier element with the qualifiers of the qualifier element q, such as 'q(const noexcept).', that are 'noexcept'
   if is_noexcept is set or those that are not if it is not set, or NULL if there are none. */
static SwigType *qualifier_noexcept_part(const SwigType *q, int is_noexcept) {
  SwigType *result = 0;
  String *qualifier_list = SwigType_parm(q);
  List *words = Split(qualifier_list, ' ', INT_MAX);
  Iterator word;
  for (word = First(words); word.item; word = Next(word)) {
    if (!!Equal(word.item, "noexcept") == !!is_noexcept) {
      if (!result)
        result = NewStringEmpty();
      SwigType_add_qualifier(result, word.item);
    }
  }
  Delete(words);
  Delete(qualifier_list);
  return result;
}

/* Return the qualifiers of a function type, such as 'r.q(const noexcept).', as the text that follows its parameter list. */
static String *function_qualifiers_str(const SwigType *qualifiers) {
  String *result = NewStringEmpty();
  const char *refqualifier = 0;
  int is_noexcept = 0;
  List *elements = SwigType_split(qualifiers);
  Iterator element;
  for (element = First(elements); element.item; element = Next(element)) {
    if (SwigType_isqualifier(element.item)) {
      SwigType *cv_qualifier = qualifier_noexcept_part(element.item, 0);
      SwigType *noexcept_qualifier = qualifier_noexcept_part(element.item, 1);
      if (cv_qualifier) {
        String *cv_qualifiers = SwigType_parm(cv_qualifier);
        Printv(result, Len(result) ? " " : "", cv_qualifiers, NIL);
        Delete(cv_qualifiers);
      }
      if (noexcept_qualifier)
        is_noexcept = 1;
      Delete(cv_qualifier);
      Delete(noexcept_qualifier);
    } else if (SwigType_isreference(element.item)) {
      refqualifier = "&";
    } else if (SwigType_isrvalue_reference(element.item)) {
      refqualifier = "&&";
    }
  }
  if (refqualifier)
    Printv(result, Len(result) ? " " : "", refqualifier, NIL);
  if (is_noexcept)
    Printv(result, Len(result) ? " " : "", "noexcept", NIL);
  Delete(elements);
  return result;
}

/* -----------------------------------------------------------------------------
 * SwigType_str()
 *
 * Create a C string representation of a datatype.
 * ----------------------------------------------------------------------------- */

String *SwigType_str(const SwigType *s, const_String_or_char_ptr id) {
  String *result;
  String *element = 0;
  String *nextelement;
  String *forwardelement;
  SwigType *member_function_qualifiers = 0;
  List *elements;
  int nelements, i;

  if (id) {
    /* Stringify the id expanding templates, for example when the id is a fully qualified class template name */
    String *id_str = NewString(id); /* unfortunate copy due to current const limitations */
    result = SwigType_str(id_str, 0);
    Delete(id_str);
  } else {
    result = NewStringEmpty();
  }

  elements = SwigType_split(s);
  nelements = Len(elements);

  /* swig4ada: the type of a member function, 'int (int) const' as an argument of a template, has its qualifiers after its
     parameters. Upstream has them so for a pointer to a member alone, and wrote 'const int (int)'. */
  if (!id) {
    int ref = nelements > 2 && (SwigType_isreference(Getitem(elements, 0)) || SwigType_isrvalue_reference(Getitem(elements, 0)));
    if (nelements > ref + 1 && SwigType_isqualifier(Getitem(elements, ref)) && SwigType_isfunction(Getitem(elements, ref + 1))) {
      SwigType *function = Copy(s);
      member_function_qualifiers = SwigType_pop_function_qualifiers(function);
      Delete(function);
      for (; ref >= 0; ref--, nelements--)
        Delitem(elements, 0);
    }
  }

  if (nelements > 0) {
    element = Getitem(elements, 0);
  }
  /* Now, walk the type list and start emitting */
  for (i = 0; i < nelements; i++) {
    if (i < (nelements - 1)) {
      nextelement = Getitem(elements, i + 1);
      forwardelement = nextelement;
      if (SwigType_isqualifier(nextelement)) {
        if (i < (nelements - 2))
          forwardelement = Getitem(elements, i + 2);
      }
    } else {
      nextelement = 0;
      forwardelement = 0;
    }
    if (SwigType_isqualifier(element)) {
      if (!member_function_qualifiers && nextelement && SwigType_isfunction(nextelement)) {
        member_function_qualifiers = Copy(element);     /* swig4ada: as upstream has it since. */
      } else if (!member_function_qualifiers) {
        DOH *q = 0;
        q = SwigType_parm(element);
        Insert(result, 0, " ");
        Insert(result, 0, q);
        Delete(q);
      }
    } else if (SwigType_ispointer(element)) {
      Insert(result, 0, "*");
      if ((forwardelement) && ((SwigType_isfunction(forwardelement) || (SwigType_isarray(forwardelement))))) {
        Insert(result, 0, "(");
        Append(result, ")");
      }
    } else if (SwigType_ismemberpointer(element)) {
      String *q;
      q = SwigType_parm(element);
      Insert(result, 0, "::*");
      {
        String *of_class = SwigType_namestr(q);     /* swig4ada: 'Box< int >::*', where upstream has 'Box<(int)>::*'. */
        Insert(result, 0, of_class);
        Delete(of_class);
      }
      if ((forwardelement) && ((SwigType_isfunction(forwardelement) || (SwigType_isarray(forwardelement))))) {
        Insert(result, 0, "(");
        Append(result, ")");
      }
      {
        String *next3elements = NewStringEmpty();
        int j;
        for (j = i + 1; j < i + 4 && j < nelements; j++) {
          Append(next3elements, Getitem(elements, j));
        }
        if (SwigType_isfunction(next3elements))
          member_function_qualifiers = SwigType_pop_function_qualifiers(next3elements);
        Delete(next3elements);
      }
      Delete(q);
    } else if (SwigType_isreference(element)) {
      if (!member_function_qualifiers)
        Insert(result, 0, "&");
      if ((forwardelement) && ((SwigType_isfunction(forwardelement) || (SwigType_isarray(forwardelement))))) {
        Insert(result, 0, "(");
        Append(result, ")");
      }
    } else if (SwigType_isrvalue_reference(element)) {
      if (!member_function_qualifiers)
        Insert(result, 0, "&&");
      if ((forwardelement) && ((SwigType_isfunction(forwardelement) || (SwigType_isarray(forwardelement))))) {
        Insert(result, 0, "(");
        Append(result, ")");
      }
    } else if (SwigType_isvariadic(element)) {
      Insert(result, 0, "...");
      if ((forwardelement) && ((SwigType_isfunction(forwardelement) || (SwigType_isarray(forwardelement))))) {
        Insert(result, 0, "(");
        Append(result, ")");
      }
    } else if (strcmp(Char(element), "auto.") == 0) {
      /* C++20 constrained placeholder marker, paired with a c(<id>) base. */
      Insert(result, 0, " ");
      Insert(result, 0, "auto");
    } else if (SwigType_isarray(element)) {
      DOH *size;
      Append(result, "[");
      size = SwigType_parm(element);
      Append(result, size);
      Append(result, "]");
      Delete(size);
    } else if (SwigType_isfunction(element)) {
      DOH *parms, *p;
      int j, plen;
      Append(result, "(");
      parms = SwigType_parmlist(element);
      plen = Len(parms);
      for (j = 0; j < plen; j++) {
        p = SwigType_str(Getitem(parms, j), 0);
        Append(result, p);
        if (j < (plen - 1))
          Append(result, ",");
      }
      Append(result, ")");
      if (member_function_qualifiers) {
        String *p = function_qualifiers_str(member_function_qualifiers);
        Append(result, " ");
        Append(result, p);
        Delete(p);
        Delete(member_function_qualifiers);
        member_function_qualifiers = 0;
      }
      Delete(parms);
    } else {
      if (strcmp(Char(element), "v(...)") == 0) {
        Insert(result, 0, "...");
      } else if (SwigType_isconcept(element)) {
        /* c(<id>) base - emit just the concept-id, expanding any inner template-id. */
        String *cn = SwigType_parm(element);
        String *cn_namestr = SwigType_namestr(cn);
        Insert(result, 0, " ");
        Insert(result, 0, cn_namestr);
        Delete(cn_namestr);
        Delete(cn);
      } else {
        String *bs = SwigType_namestr(element);
        with_the_keyword_of_a_hidden_tag(bs, element);	/* swig4ada */
        without_the_keyword_of_a_tagless_enum(bs, element);	/* swig4ada */
        Insert(result, 0, " ");
        Insert(result, 0, bs);
        Delete(bs);
      }
    }
    element = nextelement;
  }
  Delete(elements);
  Chop(result);
  return result;
}

/* -----------------------------------------------------------------------------
 * SwigType_ltype(const SwigType *ty)
 *
 * Create a locally assignable type
 * ----------------------------------------------------------------------------- */

/* swig4ada: an alias within a scope which is a reference, an array or a constant of a type of which nothing is shown
 * ('namespace a { using R = inner::J &; }', of a header which is not read) is taken apart for the local, which names what the
 * alias stands for: the scope of that is not known ('a::inner::J' or '::inner::J'), and the wrapper, which is outside 'a',
 * cannot name it as 'a' does, so it did not compile, in every language. Where a language module names the templates which work
 * the local out from the alias (SwigType_ltype_traits, their prefix), the local is named by them: 'p.<prefix>element<(a::R)>::type'
 * for a reference or an array, a pointer to what it refers to or to its first element, each less its qualifiers, and
 * '<prefix>unqualified<(a::C)>::type' for a constant, and the fragment '<prefix>ltype', which declares them, is emitted. One which
 * is not public is as upstream has it, as a wrapper may not name it (SwigType_typedef_resolve_shown of typesys.c has the same rule). */

char *SwigType_ltype_traits = 0;

extern int SwigType_names_what_is_not_shown(const SwigType *t);     /* typesys.c */

static int is_named_through_the_alias(const SwigType *alias, const SwigType *resolved) {
  Node *n;
  if (!SwigType_ltype_traits || !cparse_cplusplus || !Strstr(alias, "::") || !SwigType_names_what_is_not_shown(resolved) || SwigType_names_what_is_not_shown(alias))
    return 0;
  n = Swig_symbol_clookup(alias, Swig_symbol_global_scope());
  return !(n && Getattr(n, "access") && !Equal(Getattr(n, "access"), "public"));
}

/* Whether the type is an alias which is so named (typemap.c asks, for '$1_ltype' of an array, which it works out from the type
 * that matched, less its typedefs; and SwigType_rcaststr, below, for the cast of the call). */
int SwigType_is_named_through_its_alias(const SwigType *t) {
  SwigType *all;
  int through;
  if (!SwigType_ltype_traits || !SwigType_issimple(t))
    return 0;
  all = SwigType_typedef_resolve_all(t);
  through = (SwigType_isarray(all) || SwigType_isreference(all) || SwigType_isrvalue_reference(all) || (SwigType_isconst(all) && !SwigType_issimple(all)))
            && is_named_through_the_alias(t, all);
  Delete(all);
  return through;
}

static SwigType *ltype_through_the_alias(const SwigType *alias, const SwigType *resolved) {
  if (!is_named_through_the_alias(alias, resolved))
    return 0;
  {
    String *fragment = NewStringf("%sltype", SwigType_ltype_traits);
    Swig_fragment_emit(fragment);
    Delete(fragment);
  }
  if (SwigType_isarray(resolved) || SwigType_isreference(resolved) || SwigType_isrvalue_reference(resolved))
    return NewStringf("p.%selement<(%s)>::type", SwigType_ltype_traits, alias);
  return NewStringf("%sunqualified<(%s)>::type", SwigType_ltype_traits, alias);
}

SwigType *SwigType_ltype(const SwigType *s) {
  String *result;
  String *element;
  SwigType *td, *tc = 0;
  List *elements;
  int nelements, i;
  int firstarray = 1;
  int notypeconv = 0;
  int ignore_member_function_qualifiers = 0;

  result = NewStringEmpty();
  tc = Copy(s);
  /* Nuke all leading qualifiers */
  while (SwigType_isqualifier(tc)) {
    Delete(SwigType_pop(tc));
  }
  if (SwigType_issimple(tc)) {
    /* Resolve any typedef definitions */
    SwigType *tt = Copy(tc);
    td = 0;
    while ((td = SwigType_typedef_resolve(tt))) {
      /* swig4ada: a type which is constant by a typedef that it names ('typedef const plain_t cplain_t;  typedef
         cplain_t ccplain_t;', where 'ccplain_t' is resolved to 'cplain_t') is resolved further, to the type which
         has the qualifier itself, which is then taken off. Upstream asks 'SwigType_isconst' alone, which looks
         through a typedef, and stops at 'cplain_t': the local which a wrapper is to assign was declared constant,
         and the wrapper did not compile, in every language. */
      if (td && ((SwigType_isconst(td) && !SwigType_issimple(td)) || SwigType_isarray(td) || SwigType_isreference(td) || SwigType_isrvalue_reference(td))) {
        /* We need to use the typedef type */
        SwigType *through = ltype_through_the_alias(tt, td);     /* swig4ada */
        if (through) {
          Delete(td);
          td = through;
        }
        Delete(tt);
        break;
      } else if (td) {
        Delete(tt);
        tt = td;
      }
    }
    if (td) {
      Delete(tc);
      tc = td;
    }
  }

  elements = SwigType_split(tc);
  nelements = Len(elements);

  /* Now, walk the type list and start emitting */
  for (i = 0; i < nelements; i++) {
    element = Getitem(elements, i);
    /* when we see a function, we need to preserve the following types */
    if (SwigType_isfunction(element)) {
      notypeconv = 1;
      ignore_member_function_qualifiers = 0;
    }
    if (ignore_member_function_qualifiers) {
      /* cv-qualifiers and ref-qualifiers up until the f() element have already been added */
    } else if (SwigType_isqualifier(element)) {
      /* swallow cv-qualifiers */
    } else if (SwigType_ispointer(element)) {
      Append(result, element);
      firstarray = 0;
    } else if (SwigType_ismemberpointer(element)) {
      Append(result, element);
      {
        String *next3elements = NewStringEmpty();
        int j;
        for (j = i + 1; j < i + 4 && j < nelements; j++) {
          Append(next3elements, Getitem(elements, j));
        }
        if (SwigType_isfunction(next3elements)) {
          SwigType *member_function_qualifiers = SwigType_pop_function_qualifiers(next3elements);
          /* compilers won't let us cast from a member function without qualifiers to one with qualifiers, so the qualifiers are kept in the ltype */
          if (member_function_qualifiers)
            Append(result, member_function_qualifiers);
          Delete(member_function_qualifiers);
          ignore_member_function_qualifiers = 1;
        }
        Delete(next3elements);
      }
      firstarray = 0;
    } else if (SwigType_isreference(element)) {
      if (notypeconv) {
        Append(result, element);
      } else {
        Append(result, "p.");
      }
      firstarray = 0;
    } else if (SwigType_isrvalue_reference(element)) {
      if (notypeconv) {
        Append(result, element);
      } else {
        Append(result, "p.");
      }
      firstarray = 0;
    } else if (SwigType_isarray(element) && firstarray) {
      if (notypeconv) {
        Append(result, element);
      } else {
        Append(result, "p.");
      }
      firstarray = 0;
    } else if (SwigType_isenum(element)) {
      int anonymous_enum = (Cmp(element, "enum ") == 0);
      if (notypeconv || !anonymous_enum) {
        Append(result, element);
      } else {
        Append(result, "int");
      }
    } else {
      Append(result, element);
    }
  }
  Delete(elements);
  Delete(tc);
  return result;
}

/* -----------------------------------------------------------------------------
 * SwigType_lstr()
 *
 * Produces a type-string that is suitable as a lvalue in an expression.
 * That is, a type that can be freely assigned a value without violating
 * any C assignment rules.
 *
 *      -   Qualifiers such as 'const' and 'volatile' are stripped.
 *          Except for member function cv-qualifiers and ref-qualifiers.
 *      -   Arrays are converted into a *single* pointer (i.e.,
 *          double [][] becomes double *).
 *      -   References are converted into a pointer.
 *      -   Typedef names that refer to read-only types will be replaced
 *          with an equivalent assignable version.
 * -------------------------------------------------------------------- */

String *SwigType_lstr(const SwigType *s, const_String_or_char_ptr id) {
  String *result;
  SwigType *tc;

  tc = SwigType_ltype(s);
  result = SwigType_str(tc, id);
  Delete(tc);
  return result;
}

/* -----------------------------------------------------------------------------
 * SwigType_rcaststr()
 *
 * Produces a casting string that maps the type returned by lstr() to the real
 * datatype printed by str().
 * ----------------------------------------------------------------------------- */

String *SwigType_rcaststr(const SwigType *s, const_String_or_char_ptr name) {
  String *result, *cast;
  String *element = 0;
  String *nextelement;
  String *forwardelement;
  String *member_function_qualifiers = 0;
  SwigType *td, *tc = 0;
  const SwigType *rs;
  List *elements;
  int nelements, i;
  int clear = 1;
  int firstarray = 1;
  int isreference = 0;
  int isfunction = 0;

  result = NewStringEmpty();

  /* swig4ada: a reference or an array which an alias names, where what it stands for is not shown, is cast through the alias
     (see SwigType_ltype_traits, above): to the alias for a reference, and to the local for an array, as an array is passed. */
  if (SwigType_is_named_through_its_alias(s)) {
    SwigType *all = SwigType_typedef_resolve_all(s);
    int is_a_reference = SwigType_isreference(all) || SwigType_isrvalue_reference(all);
    if (is_a_reference || SwigType_isarray(all)) {
      SwigType *as = is_a_reference ? Copy(s) : SwigType_ltype(s);
      String *as_str = SwigType_str(as, 0);
      cast = NewStringf("(%s)%s%s", as_str, (name && is_a_reference) ? "*" : "", name ? name : "");
      Delete(as_str);
      Delete(as);
      Delete(all);
      Delete(result);
      return cast;
    }
    Delete(all);
  }

  if (SwigType_isconst(s)) {
    tc = Copy(s);
    Delete(SwigType_pop(tc));
    if (SwigType_ismemberpointer(tc))
      rs = s;
    else
      rs = tc;
  } else {
    rs = s;
  }

  if ((SwigType_isconst(rs) || SwigType_isarray(rs) || SwigType_isreference(rs) || SwigType_isrvalue_reference(rs))) {
    td = 0;
  } else {
    td = SwigType_typedef_resolve(rs);
    if (td)
      td = SwigType_typedef_resolve_all(td);
  }

  if (td) {
    if ((SwigType_isconst(td) || SwigType_isarray(td) || SwigType_isreference(td) || SwigType_isrvalue_reference(td))) {
      elements = SwigType_split(td);
    } else {
      elements = SwigType_split(rs);
    }
    Delete(td);
  } else {
    elements = SwigType_split(rs);
  }
  nelements = Len(elements);
  if (nelements > 0) {
    element = Getitem(elements, 0);
  }
  /* Now, walk the type list and start emitting */
  for (i = 0; i < nelements; i++) {
    if (i < (nelements - 1)) {
      nextelement = Getitem(elements, i + 1);
      forwardelement = nextelement;
      if (SwigType_isqualifier(nextelement)) {
        if (i < (nelements - 2))
          forwardelement = Getitem(elements, i + 2);
      }
    } else {
      nextelement = 0;
      forwardelement = 0;
    }
    if (SwigType_isqualifier(element)) {
      if (!member_function_qualifiers && nextelement && SwigType_isfunction(nextelement)) {
        member_function_qualifiers = Copy(element);     /* swig4ada: as in 'SwigType_str'. */
      } else if (!member_function_qualifiers) {
        DOH *q = 0;
        q = SwigType_parm(element);
        Insert(result, 0, " ");
        Insert(result, 0, q);
        Delete(q);
        clear = 0;
      }
    } else if (SwigType_ispointer(element)) {
      Insert(result, 0, "*");
      if ((forwardelement) && ((SwigType_isfunction(forwardelement) || (SwigType_isarray(forwardelement))))) {
        Insert(result, 0, "(");
        Append(result, ")");
      }
      firstarray = 0;
    } else if (SwigType_ismemberpointer(element)) {
      String *q;
      Insert(result, 0, "::*");
      q = SwigType_parm(element);
      {
        String *of_class = SwigType_namestr(q);     /* swig4ada */
        Insert(result, 0, of_class);
        Delete(of_class);
      }
      if ((forwardelement) && ((SwigType_isfunction(forwardelement) || (SwigType_isarray(forwardelement))))) {
        Insert(result, 0, "(");
        Append(result, ")");
      }
      {
        String *next3elements = NewStringEmpty();
        int j;
        for (j = i + 1; j < i + 4 && j < nelements; j++) {
          Append(next3elements, Getitem(elements, j));
        }
        if (SwigType_isfunction(next3elements))
          member_function_qualifiers = SwigType_pop_function_qualifiers(next3elements);
        Delete(next3elements);
      }
      firstarray = 0;
      Delete(q);
    } else if (SwigType_isreference(element)) {
      if (!member_function_qualifiers) {
        Insert(result, 0, "&");
        if (!isfunction)
          isreference = 1;
      }
      if ((forwardelement) && ((SwigType_isfunction(forwardelement) || (SwigType_isarray(forwardelement))))) {
        Insert(result, 0, "(");
        Append(result, ")");
      }
    } else if (SwigType_isrvalue_reference(element)) {
      if (!member_function_qualifiers) {
        Insert(result, 0, "&&");
        if (!isfunction)
          isreference = 1;
      }
      if ((forwardelement) && ((SwigType_isfunction(forwardelement) || (SwigType_isarray(forwardelement))))) {
        Insert(result, 0, "(");
        Append(result, ")");
      }
      clear = 0;
    } else if (SwigType_isarray(element)) {
      DOH *size;
      if (firstarray && !isreference) {
        Append(result, "(*)");
        firstarray = 0;
      } else {
        Append(result, "[");
        size = SwigType_parm(element);
        Append(result, size);
        Append(result, "]");
        Delete(size);
        clear = 0;
      }
    } else if (SwigType_isfunction(element)) {
      DOH *parms, *p;
      int j, plen;
      Append(result, "(");
      parms = SwigType_parmlist(element);
      plen = Len(parms);
      for (j = 0; j < plen; j++) {
        p = SwigType_str(Getitem(parms, j), 0);
        Append(result, p);
        Delete(p);
        if (j < (plen - 1))
          Append(result, ",");
      }
      Append(result, ")");
      Delete(parms);
      if (member_function_qualifiers) {
        String *p = function_qualifiers_str(member_function_qualifiers);
        Append(result, " ");
        Append(result, p);
        Delete(p);
        Delete(member_function_qualifiers);
        member_function_qualifiers = 0;
        clear = 0;
      }
      isfunction = 1;
    } else {
      String *bs = SwigType_namestr(element);
      with_the_keyword_of_a_hidden_tag(bs, element);	/* swig4ada */
      without_the_keyword_of_a_tagless_enum(bs, element);	/* swig4ada */
      Insert(result, 0, " ");
      Insert(result, 0, bs);
      Delete(bs);
    }
    element = nextelement;
  }
  Delete(elements);
  if (clear) {
    cast = NewStringEmpty();
  } else {
    cast = NewStringf("(%s)", result);
  }
  if (name) {
    if (isreference) {
      Append(cast, "*");
    }
    Append(cast, name);
  }
  Delete(result);
  Delete(tc);
  return cast;
}

/* -----------------------------------------------------------------------------
 * SwigType_lcaststr()
 *
 * Casts a variable from the real type to the local datatype.
 * ----------------------------------------------------------------------------- */

String *SwigType_lcaststr(const SwigType *s, const_String_or_char_ptr name) {
  String *result;

  result = NewStringEmpty();
  if (name && Len(name) == 0)
    name = 0;

  if (SwigType_isarray(s)) {
    String *lstr = SwigType_lstr(s, 0);
    Printf(result, "(%s)%s", lstr, name);
    Delete(lstr);
  } else if (SwigType_isreference(s)) {
    String *str = SwigType_str(s, 0);
    Printf(result, "(%s)", str);
    Delete(str);
    if (name)
      Append(result, name);
  } else if (SwigType_isrvalue_reference(s)) {
    String *str = SwigType_str(s, 0);
    Printf(result, "(%s)", str);
    Delete(str);
    if (name)
      Append(result, name);
  } else if (SwigType_isqualifier(s)) {
    String *lstr = SwigType_lstr(s, 0);
    Printf(result, "(%s)%s", lstr, name);
    Delete(lstr);
  } else if (SwigType_ispointer(s)) {
    SwigType *sc = Copy(s);
    Delete(SwigType_pop(sc));
    if (SwigType_isqualifier(sc) && name && !Equal(name, "0")) {
      /* Only cast const pointer values (remove const in cast - they are assigned to a non-const pointer type) */
      SwigType_add_pointer(sc);
      String *lstr = SwigType_lstr(sc, 0);
      Printf(result, "(%s)%s", lstr, name);
      Delete(lstr);
    } else {
      if (name)
        Append(result, name);
    }
    Delete(sc);
  } else {
    if (name)
      Append(result, name);
  }
  return result;
}

#if 0
/* Alternative implementation for manglestr_default. Mangling is similar to the original
   except for a few subtle differences for example in templates:
    namespace foo {
      template<class T> class bar {};
      typedef int Integer;
      void test2(bar<Integer *> *x);
    }
    Mangling is more consistent and changes from
    _p_foo__barT_int_p_t to
    _p_foo__barT_p_int_t.
*/
static void mangle_stringcopy(String *destination, const char *source, int count) {
  while (count-- > 0) {
    char newc = '_';
    if (!(*source == '.' || *source == ':' || *source == ' '))
      newc = *source;
    /* TODO: occasionally '*' or numerics need converting to '_', eg in array dimensions and template expressions */
    Putc(newc, destination);
    source++;
  }
}

static void mangle_subtype(String *mangled, SwigType *s);

/* -----------------------------------------------------------------------------
 * mangle_namestr()
 *
 * Mangles a type taking care of template expansions. Similar to SwigType_namestr().
 * The type may include a trailing '.', for example "p."
 * ----------------------------------------------------------------------------- */

static void mangle_namestr(String *mangled, SwigType *t) {
  int length = Len(t);
  if (SwigType_isqualifier(t)) {
    Append(mangled, "q_");
    mangle_stringcopy(mangled, Char(t)+2, length-4);
    Append(mangled, "__");
  } else if (SwigType_ismemberpointer(t)) {
    Append(mangled, "m_");
    mangle_stringcopy(mangled, Char(t)+2, length-4);
    Append(mangled, "__");
  } else if (SwigType_isarray(t)) {
    Append(mangled, "a_");
    mangle_stringcopy(mangled, Char(t)+2, length-4);
    Append(mangled, "__");
  } else if (SwigType_isfunction(t)) {
    List *p = SwigType_parmlist(t);
    int sz = Len(p);
    int i;
    Append(mangled, "f_");
    for (i = 0; i < sz; i++) {
      mangle_subtype(mangled, Getitem(p, i));
      Putc('_', mangled);
    }
    Append(mangled, (sz > 0) ? "_" : "__");
  } else if (SwigType_isvarargs(t)) {
    Append(mangled, "___");
  } else {
    char *d = Char(t);
    char *c = strstr(d, "<(");
    if (!c || !strstr(c + 2, ")>")) {
      /* not a template type */
      mangle_stringcopy(mangled, Char(t), Len(t));
    } else {
      /* a template type */
      String *suffix;
      List *p;
      int i, sz;
      mangle_stringcopy(mangled, d, c-d);
      Putc('T', mangled);
      Putc('_', mangled);

      p = SwigType_parmlist(c + 1);
      sz = Len(p);
      for (i = 0; i < sz; i++) {
        mangle_subtype(mangled, Getitem(p, i));
        Putc('_', mangled);
      }
      Putc('t', mangled);
      suffix = SwigType_templatesuffix(t);
      if (Len(suffix) > 0) {
        mangle_namestr(mangled, suffix);
      } else {
        Append(mangled, suffix);
      }
      Delete(suffix);
      Delete(p);
    }
  }
}

static void mangle_subtype(String *mangled, SwigType *s) {
  List *elements;
  int nelements, i;

  assert(s);
  elements = SwigType_split(s);
  nelements = Len(elements);
  for (i = 0; i < nelements; i++) {
    SwigType *element = Getitem(elements, i);
    mangle_namestr(mangled, element);
  }
  Delete(elements);
}

static String *manglestr_default(const SwigType *s) {
  String *mangled = NewString("_");
  SwigType *sr = SwigType_typedef_resolve_all(s);
  SwigType *sq = SwigType_typedef_qualified(sr);
  SwigType *ss = SwigType_remove_global_scope_prefix(sq);
  SwigType *type = ss;
  SwigType *lt;

  if (SwigType_istemplate(ss)) {
    SwigType *ty = Swig_symbol_template_deftype(ss, 0);
    Delete(ss);
    ss = ty;
    type = ss;
  }

  lt = SwigType_ltype(type);

  Replace(lt, "struct ", "", DOH_REPLACE_ANY);
  Replace(lt, "class ", "", DOH_REPLACE_ANY);
  Replace(lt, "union ", "", DOH_REPLACE_ANY);
  Replace(lt, "enum ", "", DOH_REPLACE_ANY);

  mangle_subtype(mangled, lt);

  Delete(ss);
  Delete(sq);
  Delete(sr);

  return mangled;
}

#else

static String *manglestr_default(const SwigType *s) {
  char *c;
  String *result = 0;
  String *base = 0;
  SwigType *lt;
  SwigType *sr = SwigType_typedef_resolve_all(s);
  SwigType *sq = SwigType_typedef_qualified(sr);
  SwigType *ss = SwigType_remove_global_scope_prefix(sq);
  SwigType *type = ss;

  if (SwigType_istemplate(ss)) {
    SwigType *dt = Swig_symbol_template_deftype(ss, 0);
    String *ty = Swig_symbol_type_qualify(dt, 0);
    Delete(dt);
    Delete(ss);
    ss = ty;
    type = ss;
  }

  lt = SwigType_ltype(type);
  result = SwigType_prefix(lt);
  base = SwigType_base(lt);

  c = Char(result);
  while (*c) {
    if (!isalnum((int)*c))
      *c = '_';
    c++;
  }
  if (SwigType_istemplate(base)) {
    String *b = SwigType_namestr(base);
    Delete(base);
    base = b;
  }

  Replace(base, "struct ", "", DOH_REPLACE_ANY); /* This might be problematic */
  Replace(base, "class ", "", DOH_REPLACE_ANY);
  Replace(base, "union ", "", DOH_REPLACE_ANY);
  Replace(base, "enum ", "", DOH_REPLACE_ANY);

  c = Char(base);
  while (*c) {
    if (*c == '<')
      *c = 'T';
    else if (*c == '>')
      *c = 't';
    else if (*c == '*')
      *c = 'p';
    else if (*c == '[')
      *c = 'a';
    else if (*c == ']')
      *c = 'A';
    else if (*c == '&')
      *c = 'R';
    else if (*c == '(')
      *c = 'f';
    else if (*c == ')')
      *c = 'F';
    else if (!isalnum((int)*c))
      *c = '_';
    c++;
  }
  Append(result, base);
  Insert(result, 0, "_");
  Delete(lt);
  Delete(base);
  Delete(ss);
  Delete(sq);
  Delete(sr);
  return result;
}
#endif

String *SwigType_manglestr(const SwigType *s) {
#if 0
  /* Debugging checks to ensure a proper SwigType is passed in and not a stringified type */
  String *angle = Strchr(s, '<');
  if (angle && Strncmp(angle, "<(", 2) != 0)
    Printf(stderr, "SwigType_manglestr error: %s\n", s);
  else if (Strchr(s, '*') || Strchr(s, '&') || Strchr(s, '['))
    Printf(stderr, "SwigType_manglestr error: %s\n", s);
#endif
  return manglestr_default(s);
}

/* swig4ada: whether a type is one which the parser keeps as it is written, for the compiler alone to work out: a 'decltype' or a
 * 'typeof' which it did not work out, and GCC's '__underlying_type' of C++, with a qualifier ahead, or with a member of it after
 * ('decltype(f())::type'). The Ada module takes it for a type which is not known, where a typedef names it, as nothing says what
 * it is: it was a class which is declared and not defined, whose type of Ada is an address. It is called by the module alone,
 * which imports it by its name, and is declared here for that. */
int swig4ada_is_of_the_compiler_alone(const SwigType *t);
int swig4ada_is_of_the_compiler_alone(const SwigType *t) {
  static const char *words[] = {"decltype(", "__typeof__(", "__typeof_unqual__(", "__underlying_type(", 0};
  const char *c = Char(t);
  int i;
  while (strncmp(c, "q(", 2) == 0 && strchr(c, '.'))
    c = strchr(c, '.') + 1;
  for (i = 0; words[i]; i++) {
    if (strncmp(c, words[i], strlen(words[i])) == 0)
      return 1;
  }
  return 0;
}

/* swig4ada: whether the text of an argument of a template is that of an expression. A type has an operator of its own only
 * ahead of a dot ('q(const).int', 'a(3).T', 'f(int).void'), and an instance has its arguments within '<(' and ')>'. */
int SwigType_argument_is_an_expression(const String *t) {
  const char *c = Char(t);
  if (strstr(c, "...") || strncmp(c, "decltype", 8) == 0 || strncmp(c, "__underlying_type(", 18) == 0)
    return 0;
  for (; *c; c++) {
    if (strchr("+-*/%&|^~!?=>'\"", *c)) {
      return 1;
    } else if (*c == '(' || (*c == '<' && c[1] == '(')) {
      int is_type = *c == '<';
      int depth = 0;
      if (is_type)
        c++;
      do {
        if (*c == '(')
          depth++;
        else if (*c == ')')
          depth--;
      } while (*c++ && depth);
      if (depth || *c != (is_type ? '>' : '.'))
        return 1;
    } else if (*c == '<') {
      return 1;
    }
  }
  return 0;
}

/* swig4ada: whether the text of a value is an operand as it stands: a name, a number, a character, or one thing with
 * brackets ('sizeof(int)', '(a + b)'). */
static int is_an_operand(const String *t) {
  const char *c = Char(t);
  if (*c == '\'')
    return 1;
  while (isalnum((int)*c) || *c == '_' || *c == ':')
    c++;
  if (*c == '(') {
    int depth = 0;
    do {
      if (*c == '(')
        depth++;
      else if (*c == ')')
        depth--;
    } while (*c++ && depth);
  }
  return !*c;
}

/* swig4ada: puts an argument of a template in the place of its parameter within a text which may be in the name of an instance.
 * Such a name ends at a ')>', and its arguments begin at a '<(', so neither may come of it: 'g<I> ()' is 'g<decltype (f ()) > ()'. */
static void put_the_argument(String *text, const String *argument, int after, int before) {
  if (after == '<' && *Char(argument) == '(')
    Putc(' ', text);
  Append(text, argument);
  if (before == '>' && Len(argument) && Char(argument)[Len(argument) - 1] == ')')
    Putc(' ', text);
}

/* swig4ada: gives a parameter of a template its argument within the text of a value. In an expression ('R - C') the argument
 * is an operand, so one with a sign or an operator is put in brackets, and a type is written as C++ writes it ('sizeof(T)'),
 * but among the arguments of an instance, and as a scope, which are written as here. A name which another scope has is no
 * parameter. */
void SwigType_parameter_replace(String *t, const String *pat, const String *rep) {
  String *result, *operand;
  const char *c, *start;
  int depth = 0, args = 0;     /* Within how many brackets, and the depth of the outermost arguments of an instance. */
  char quote = 0;
  if (!pat || !rep || !Strstr(t, pat))
    return;
  if (Equal(t, pat) || !SwigType_argument_is_an_expression(t)) {
    if (strncmp(Char(t), "decltype", 8) != 0) {
      Replace(t, pat, rep, DOH_REPLACE_ID);
      return;
    }
    result = NewStringEmpty();
    for (start = c = Char(t); *c; c++) {
      const char *first = c;
      if (!(isalnum((int)*c) || *c == '_')) {
        Putc(*c, result);
        continue;
      }
      while (isalnum((int)c[1]) || c[1] == '_')
        c++;
      if (Len(pat) == c + 1 - first && Strncmp(pat, first, Len(pat)) == 0)
        put_the_argument(result, rep, first > start ? first[-1] : 0, c[1]);
      else
        Write(result, first, (int)(c + 1 - first));
    }
    Clear(t);
    Append(t, result);
    Delete(result);
    return;
  }
  operand = !SwigType_argument_is_an_expression(rep) ? SwigType_str(rep, 0) : is_an_operand(rep) ? Copy(rep) : NewStringf("(%s)", rep);
  result = NewStringEmpty();
  for (start = c = Char(t); *c; c++) {
    if (quote) {
      if (*c == '\\' && c[1])
        Putc(*c++, result);
      else if (*c == quote)
        quote = 0;
    } else if (*c == '\'' || *c == '"') {
      quote = *c;
    } else if (*c == '(') {
      depth++;
      if (!args && c > start && c[-1] == '<')
        args = depth;
    } else if (*c == ')') {
      if (args == depth)
        args = 0;
      depth--;
    } else if (isalnum((int)*c) || *c == '_') {
      const char *first = c;
      while (isalnum((int)c[1]) || c[1] == '_')
        c++;
      if (Len(pat) != c + 1 - first || Strncmp(pat, first, Len(pat)) != 0 || (first > start && (first[-1] == '.' || (first[-1] == ':' && first > start + 1 && first[-2] == ':')))) {
        Write(result, first, (int)(c + 1 - first));
      } else if (strncmp(c + 1, "<(", 2) == 0) {
        String *prefix = SwigType_templateprefix(rep);
        Append(result, prefix);
        Delete(prefix);
      } else {
        put_the_argument(result, args || strncmp(c + 1, "::", 2) == 0 ? rep : operand, first > start ? first[-1] : 0, c[1]);
      }
      continue;
    }
    Putc(*c, result);
  }
  Clear(t);
  Append(t, result);
  Delete(result);
  Delete(operand);
}

/* -----------------------------------------------------------------------------
 * SwigType_typename_replace()
 *
 * Replaces a typename in a type with something else.  Needed for templates.
 * Collapses duplicate const into a single const.
 * Reference collapsing probably should be implemented here.
 * Example:
 *   t=r.q(const).T pat=T rep=int           =>  r.q(const).int
 *   t=r.q(const).T pat=T rep=q(const).int  =>  r.q(const).int  (duplicate const removed)
 * ----------------------------------------------------------------------------- */

void SwigType_typename_replace(SwigType *t, String *pat, String *rep) {
  String *nt;
  int i, ilen;
  List *elem;

  if (!Strstr(t, pat))
    return;

  if (Equal(t, pat)) {
    Replace(t, pat, rep, DOH_REPLACE_ANY);
    return;
  }
  nt = NewStringEmpty();
  elem = SwigType_split(t);
  ilen = Len(elem);
  for (i = 0; i < ilen; i++) {
    String *e = Getitem(elem, i);
    if (SwigType_issimple(e)) {
      if (Equal(e, pat)) {
        /* Replaces a type of the form 'pat' with 'rep<args>' */
        if (SwigType_isconst(rep) && i > 0 && SwigType_isconst(Getitem(elem, i - 1))) {
          /* Collapse duplicate const into a single const */
          SwigType *rep_without_const = Copy(rep);
          Delete(SwigType_pop(rep_without_const));
          Replace(e, pat, rep_without_const, DOH_REPLACE_ANY);
          Delete(rep_without_const);
        } else {
          Replace(e, pat, rep, DOH_REPLACE_ANY);
        }
      } else if (SwigType_istemplate(e) && Len(e) > Len(pat) + 2 && Strncmp(e, pat, Len(pat)) == 0 && strncmp(Char(e) + Len(pat), "::", 2) == 0) {
        /* swig4ada: a template of the class which the parameter is, 'typename A::template rebind<char>'. */
        String *member = NewString(Char(e) + Len(pat));
        SwigType *owner = SwigType_base(rep);
        SwigType_typename_replace(member, pat, rep);
        Clear(e);
        Printv(e, owner, member, NIL);
        Delete(owner);
        Delete(member);
      } else if (SwigType_istemplate(e)) {
        /* Replaces a type of the form 'pat<args>' with 'rep' */
        {
          /* To match "e=TemplateTemplateT<(float)>"
           * with "pat=TemplateTemplateT"
           * we need to compare only the first part of the string e.
           */
          int len = Len(pat);

          /* Len(e) > len, not >= (because we expect at least a
           * character '<' following the template typename)
           */
          if (Len(e) > len) {
            String *firstPartOfType = NewStringWithSize(e, len);
            const char *e_as_char = Char(e);

            if (Equal(firstPartOfType, pat) && e_as_char[len] == '<') {
              String *repbase = SwigType_templateprefix(rep);
              Replace(e, pat, repbase, DOH_REPLACE_ID | DOH_REPLACE_FIRST);
              Delete(repbase);
            }
            Delete(firstPartOfType);
          }
        }

        {
          String *tsuffix;
          List *tparms = SwigType_parmlist(e);
          int j, jlen;
          String *nt = SwigType_templateprefix(e);
          Append(nt, "<(");
          jlen = Len(tparms);
          for (j = 0; j < jlen; j++) {
            if (SwigType_argument_is_an_expression(Getitem(tparms, j)))     /* swig4ada: 'R * C'. */
              SwigType_parameter_replace(Getitem(tparms, j), pat, rep);
            else
              SwigType_typename_replace(Getitem(tparms, j), pat, rep);
            Append(nt, Getitem(tparms, j));
            if (j < (jlen - 1))
              Putc(',', nt);
          }
          tsuffix = SwigType_templatesuffix(e);
          SwigType_typename_replace(tsuffix, pat, rep);
          Printf(nt, ")>%s", tsuffix);
          Delete(tsuffix);
          Clear(e);
          Append(e, nt);
          Delete(nt);
          Delete(tparms);
        }
      } else if (Swig_scopename_check(e)) {
        String *first = 0;
        String *rest = 0;
        Swig_scopename_split(e, &first, &rest);

        /* Swig_scopename_split doesn't handle :: prefix very well ... could do with a rework */
        if (Strncmp(rest, "::", 2) == 0) {
          String *tmp = NewString(Char(rest) + 2);
          Clear(rest);
          Printv(rest, tmp, NIL);
          Delete(tmp);
          assert(!first);
        }

        Clear(e);
        if (first)
          SwigType_typename_replace(first, pat, rep);
        SwigType_typename_replace(rest, pat, rep);
        Printv(e, first ? first : "", "::", rest, NIL);
        Delete(first);
        Delete(rest);
      }
    } else if (SwigType_isfunction(e)) {
      int j, jlen;
      List *fparms = SwigType_parmlist(e);
      Clear(e);
      Append(e, "f(");
      jlen = Len(fparms);
      for (j = 0; j < jlen; j++) {
        SwigType_typename_replace(Getitem(fparms, j), pat, rep);
        Append(e, Getitem(fparms, j));
        if (j < (jlen - 1))
          Putc(',', e);
      }
      Append(e, ").");
      Delete(fparms);
    } else if (SwigType_isarray(e)) {
      String *length = NewStringWithSize(Char(e) + 2, Len(e) - 4);     /* swig4ada: 'a(R - C).' */
      SwigType_parameter_replace(length, pat, rep);
      Clear(e);
      Printf(e, "a(%s).", length);
      Delete(length);
    } else if (SwigType_ismemberpointer(e)) {
      /* swig4ada: the class of the member, 'int T::*'. */
      String *scope = NewStringWithSize(Char(e) + 2, Len(e) - 4);
      SwigType_typename_replace(scope, pat, rep);
      Clear(e);
      Printf(e, "m(%s).", scope);
      Delete(scope);
    }
    Append(nt, e);
  }
  Clear(t);
  Append(t, nt);
  Delete(nt);
  Delete(elem);
}

/* -----------------------------------------------------------------------------
 * SwigType_variadic_replace()
 *
 * Replaces variadic parameter with a list of (zero or more) parameters.
 * Needed for variadic templates.
 * ----------------------------------------------------------------------------- */

void SwigType_variadic_replace(SwigType *t, Parm *unexpanded_variadic_parm, ParmList *expanded_variadic_parms) {
  String *nt;
  int i, ilen;
  List *elem;
  if (!unexpanded_variadic_parm)
    return;

  if (SwigType_isvariadic(t)) {
    /* Based on expand_variadic_parms() but input is single SwigType (t) instead of ParmList */
    String *unexpanded_name = Getattr(unexpanded_variadic_parm, "name");
    ParmList *expanded = CopyParmList(expanded_variadic_parms);
    Parm *ep = expanded;
    SwigType *fparms;
    while (ep) {
      SwigType *newtype = Copy(t);
      SwigType_del_variadic(newtype);
      Replaceid(newtype, unexpanded_name, Getattr(ep, "type"));
      Setattr(ep, "type", newtype);
      ep = nextSibling(ep);
    }
    Clear(t);
    fparms = SwigType_function_parms_only(expanded);
    Append(t, fparms);
    Delete(expanded);

    return;
  }
  nt = NewStringEmpty();
  elem = SwigType_split(t);
  ilen = Len(elem);
  for (i = 0; i < ilen; i++) {
    String *e = Getitem(elem, i);
    if (SwigType_isfunction(e)) {
      int j, jlen;
      List *fparms = SwigType_parmlist(e);
      Clear(e);
      Append(e, "f(");
      jlen = Len(fparms);
      for (j = 0; j < jlen; j++) {
        SwigType *type = Getitem(fparms, j);
        SwigType_variadic_replace(type, unexpanded_variadic_parm, expanded_variadic_parms);
        if (Len(type) > 0) {
          if (j != 0)
            Putc(',', e);
          Append(e, type);
        } else {
          assert(j == jlen - 1); /* A variadic parm was replaced with zero parms, variadic parms are only changed at the end of the list */
        }
      }
      Append(e, ").");
      Delete(fparms);
    }
    if (SwigType_istemplate(e)) {
      int j, jlen;
      List *tparms = SwigType_templateargslist(e);
      String *tprefix = SwigType_templateprefix(e);
      String *tsuffix = SwigType_templatesuffix(e);
      Clear(e);
      Append(e, tprefix);
      Append(e, "<(");
      jlen = Len(tparms);
      for (j = 0; j < jlen; j++) {
        SwigType *type = Getitem(tparms, j);
        SwigType_variadic_replace(type, unexpanded_variadic_parm, expanded_variadic_parms);
        if (Len(type) > 0) {
          if (j != 0)
            Putc(',', e);
          Append(e, type);
        } else {
          assert(j == jlen - 1); /* A variadic parm was replaced with zero parms, variadic parms are only changed at the end of the list */
        }
      }
      Append(e, ")>");
      Append(e, tsuffix);
      Delete(tparms);
    }
    Append(nt, e);
  }
  Clear(t);
  Append(t, nt);
  Delete(nt);
  Delete(elem);
}

/* -----------------------------------------------------------------------------
 * SwigType_remove_global_scope_prefix()
 *
 * Removes the unary scope operator (::) prefix indicating global scope in all
 * components of the type
 * ----------------------------------------------------------------------------- */

SwigType *SwigType_remove_global_scope_prefix(const SwigType *t) {
  SwigType *result;
  const char *type = Char(t);
  if (strncmp(type, "::", 2) == 0)
    type += 2;
  result = NewString(type);
  Replaceall(result, ".::", ".");
  Replaceall(result, "(::", "(");
  Replaceall(result, "enum ::", "enum ");
  return result;
}

/* -----------------------------------------------------------------------------
 * SwigType_check_decl()
 *
 * Checks type declarators for a match
 * ----------------------------------------------------------------------------- */

int SwigType_check_decl(const SwigType *ty, const SwigType *decl) {
  SwigType *t, *t1, *t2;
  int r;
  t = SwigType_typedef_resolve_all(ty);
  t1 = SwigType_strip_qualifiers(t);
  t2 = SwigType_prefix(t1);
  r = Equal(t2, decl);
  Delete(t);
  Delete(t1);
  Delete(t2);
  return r == 1;
}
