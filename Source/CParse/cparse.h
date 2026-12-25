/* -----------------------------------------------------------------------------
 * This file is part of SWIG, which is licensed as a whole under version 3
 * (or any later version) of the GNU General Public License. Some additional
 * terms also apply to certain portions of SWIG. The full details of the SWIG
 * license and copyrights can be found in the LICENSE and COPYRIGHT files
 * included with the SWIG source code as distributed by the SWIG developers
 * and at https://www.swig.org/legal.html.
 *
 * cparse.h
 *
 * SWIG parser module.
 * ----------------------------------------------------------------------------- */

#ifndef SWIG_CPARSE_H
#define SWIG_CPARSE_H

#include "swig.h"
#include "swigwarn.h"

#ifdef __cplusplus
extern "C" {
#endif

/* cscanner.c */
extern String *cparse_file;
extern int cparse_line;
extern int cparse_cplusplus;
extern int cparse_cplusplusout;
extern int cparse_start_line;
extern String *cparse_unknown_directive;
extern int scan_doxygen_comments;

extern void Swig_cparse_cplusplus(int);
extern void Swig_cparse_cplusplusout(int);
extern void scanner_file(File *);
extern void scanner_next_token(int);
extern void cparse_end_of_braces(void);	/* swig4ada */
extern int skip_balanced(int startchar, int endchar);
  extern String *swig4ada_text_to_semicolon(void);
extern int bracket_depth(void);     /* swig4ada: and the next. */
extern int swig4ada_typeof_written(void);
extern int skip_to_bracket_depth(int depth);
extern String *get_raw_text_balanced(int startchar, int endchar);
extern void skip_decl(void);
extern Node *parse_requirement_seq(String *body_text);
extern void scanner_last_id(int);
extern void scanner_clear_rename(void);
extern void scanner_set_location(String *file, int line);
extern void scanner_set_main_input_file(String *file);
extern String *scanner_get_main_input_file(void);
extern void Swig_cparse_follow_locators(int);
extern void scanner_start_inline(String *, int);
extern String *scanner_ccode;
extern int yylex(void);
extern void cparse_pack(String *value);     /* swig4ada: notes a '#pragma pack', see 'parser.y'. */
extern void cparse_asm_label(String *text);     /* swig4ada: notes the name which '__asm__ ("...")' gives the linker, for the name which it follows. */
extern void cparse_pragma(String *text);    /* swig4ada: the same, of '_Pragma' and '__pragma'. */
extern void cparse_attribute(String *text, int is_alignas);     /* swig4ada: notes '__attribute__ ((...))' and 'alignas (...)' (1), and one of '[[...]]' (2). */
extern void cparse_token_seen(int is_class_key);                /* swig4ada: the scanner tells of each token (1 the keyword of a class, 2 'enum', 3 'typedef' or 'using', 4 ';', 5 ',', 6 a 'register' which begins a declaration, 7 the brace of a function's body, 8 'namespace'). */
extern int cparse_takes_tokens(const int *tokens, int count);     /* swig4ada: whether the parser, as it stands while it reads a token, takes these one after another. */
extern void cparse_forget_the_parameters(void);               /* swig4ada: those of the declaration which is read: at ';' and at a brace. */
/* swig4ada: what a name names, as far as it is known ('parser.y'): the sum of these, as a template may be of a type or of a function. */
#define SWIG4ADA_VALUE    1
#define SWIG4ADA_TYPE     2
#define SWIG4ADA_FUNCTION 4
#define SWIG4ADA_TEMPLATE 8
extern int swig4ada_kind_of(const char *name);
extern void swig4ada_add_what_it_selects(String *size);
extern void cparse_inline(int what);                           /* swig4ada: the scanner tells of an 'inline' (1), of braces which it passes over (2) and of a declaration which it does (0), see 'parser.y'. */
extern int cparse_is_a_template_parameter(const char *name);     /* swig4ada: whether a name is that of a parameter of the template which is being declared, see 'parser.y'. */
extern void cparse_atomic(int of_a_declaration);               /* swig4ada: the scanner tells of an '_Atomic', and whether it is of a declaration and not of a parameter, see 'parser.y'. */
extern int cparse_qualifier(int is_const, int ahead);     /* swig4ada: the scanner tells of a qualifier beside the definition of a class or an enumeration, see 'parser.y'. */

/* parser.y */
extern SwigType *Swig_cparse_type(String *);
extern Node *Swig_cparse(File *);
extern Hash *Swig_cparse_features(void);
extern void SWIG_cparse_set_compact_default_args(int defargs);
extern int SWIG_cparse_template_reduce(int treduce);

/* util.c */
extern void Swig_cparse_replace_descriptor(String *s);
extern SwigType *Swig_cparse_smartptr(Node *n);
extern Parm *Swig_cparse_parm(String *s);
extern ParmList *Swig_cparse_parms(String *s, Node *file_line_node);
extern Node *Swig_cparse_new_node(const_String_or_char_ptr tag);

/* templ.c */
extern int Swig_cparse_template_expand(Node *n, String *rname, ParmList *tparms, Symtab *tscope);
extern Node *Swig_cparse_template_locate(String *name, ParmList *tparms, String *symname, Symtab *tscope);
extern void Swig_cparse_debug_templates(int);
extern ParmList *Swig_cparse_template_parms_expand(ParmList *instantiated_parameters, Node *primary, Node *templ);
extern ParmList *Swig_cparse_template_partialargs_expand(ParmList *partially_specialized_parms, Node *primary, ParmList *templateparms);

#ifdef __cplusplus
}
#endif
#define SWIG_WARN_NODE_BEGIN(Node)                                      \
  {                                                                     \
    String *wrnfilter = Node ? Getattr(Node, "feature:warnfilter") : 0; \
    if (wrnfilter)                                                      \
    Swig_warnfilter(wrnfilter, 1)
#define SWIG_WARN_NODE_END(Node)   \
  if (wrnfilter)                   \
    Swig_warnfilter(wrnfilter, 0); \
  }

#endif
