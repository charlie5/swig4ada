/* A Bison parser, made by GNU Bison 3.8.2.  */

/* Bison interface for Yacc-like parsers in C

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

/* DO NOT RELY ON FEATURES THAT ARE NOT DOCUMENTED in the manual,
   especially those whose name start with YY_ or yy_.  They are
   private implementation details that can be changed or removed.  */

#ifndef YY_YY_CPARSE_PARSER_H_INCLUDED
# define YY_YY_CPARSE_PARSER_H_INCLUDED
/* Debug traces.  */
#ifndef YYDEBUG
# define YYDEBUG 0
#endif
#if YYDEBUG
extern int yydebug;
#endif

/* Token kinds.  */
#ifndef YYTOKENTYPE
# define YYTOKENTYPE
  enum yytokentype
  {
    YYEMPTY = -2,
    END = 0,                       /* END  */
    YYerror = 1,                   /* error  */
    YYUNDEF = 2,                   /* "invalid token"  */
    ID = 3,                        /* ID  */
    HBLOCK = 4,                    /* HBLOCK  */
    POUND = 5,                     /* POUND  */
    STRING = 6,                    /* STRING  */
    WSTRING = 7,                   /* WSTRING  */
    INCLUDE = 8,                   /* INCLUDE  */
    IMPORT = 9,                    /* IMPORT  */
    INSERT = 10,                   /* INSERT  */
    CHARCONST = 11,                /* CHARCONST  */
    WCHARCONST = 12,               /* WCHARCONST  */
    USER_LITERAL = 13,             /* USER_LITERAL  */
    TYPE_NAMED = 14,               /* TYPE_NAMED  */
    END_OF_BRACES = 15,            /* END_OF_BRACES  */
    BRACES_AND_MORE = 16,          /* BRACES_AND_MORE  */
    NUM_INT = 17,                  /* NUM_INT  */
    NUM_DOUBLE = 18,               /* NUM_DOUBLE  */
    NUM_FLOAT = 19,                /* NUM_FLOAT  */
    NUM_LONGDOUBLE = 20,           /* NUM_LONGDOUBLE  */
    NUM_UNSIGNED = 21,             /* NUM_UNSIGNED  */
    NUM_LONG = 22,                 /* NUM_LONG  */
    NUM_ULONG = 23,                /* NUM_ULONG  */
    NUM_LONGLONG = 24,             /* NUM_LONGLONG  */
    NUM_ULONGLONG = 25,            /* NUM_ULONGLONG  */
    NUM_BOOL = 26,                 /* NUM_BOOL  */
    TYPEDEF = 27,                  /* TYPEDEF  */
    TYPE_INT = 28,                 /* TYPE_INT  */
    TYPE_UNSIGNED = 29,            /* TYPE_UNSIGNED  */
    TYPE_SHORT = 30,               /* TYPE_SHORT  */
    TYPE_LONG = 31,                /* TYPE_LONG  */
    TYPE_FLOAT = 32,               /* TYPE_FLOAT  */
    TYPE_DOUBLE = 33,              /* TYPE_DOUBLE  */
    TYPE_CHAR = 34,                /* TYPE_CHAR  */
    TYPE_WCHAR = 35,               /* TYPE_WCHAR  */
    TYPE_VOID = 36,                /* TYPE_VOID  */
    TYPE_SIGNED = 37,              /* TYPE_SIGNED  */
    TYPE_BOOL = 38,                /* TYPE_BOOL  */
    TYPE_COMPLEX = 39,             /* TYPE_COMPLEX  */
    TYPE_NON_ISO_INT8 = 40,        /* TYPE_NON_ISO_INT8  */
    TYPE_NON_ISO_INT16 = 41,       /* TYPE_NON_ISO_INT16  */
    TYPE_NON_ISO_INT32 = 42,       /* TYPE_NON_ISO_INT32  */
    TYPE_NON_ISO_INT64 = 43,       /* TYPE_NON_ISO_INT64  */
    LPAREN = 44,                   /* LPAREN  */
    RPAREN = 45,                   /* RPAREN  */
    COMMA = 46,                    /* COMMA  */
    SEMI = 47,                     /* SEMI  */
    EXTERN = 48,                   /* EXTERN  */
    LBRACE = 49,                   /* LBRACE  */
    RBRACE = 50,                   /* RBRACE  */
    PERIOD = 51,                   /* PERIOD  */
    ELLIPSIS = 52,                 /* ELLIPSIS  */
    CONST_QUAL = 53,               /* CONST_QUAL  */
    VOLATILE = 54,                 /* VOLATILE  */
    REGISTER = 55,                 /* REGISTER  */
    STRUCT = 56,                   /* STRUCT  */
    UNION = 57,                    /* UNION  */
    EQUAL = 58,                    /* EQUAL  */
    SIZEOF = 59,                   /* SIZEOF  */
    ALIGNOF = 60,                  /* ALIGNOF  */
    MODULE = 61,                   /* MODULE  */
    LBRACKET = 62,                 /* LBRACKET  */
    RBRACKET = 63,                 /* RBRACKET  */
    BEGINFILE = 64,                /* BEGINFILE  */
    ENDOFFILE = 65,                /* ENDOFFILE  */
    CONSTANT = 66,                 /* CONSTANT  */
    RENAME = 67,                   /* RENAME  */
    NAMEWARN = 68,                 /* NAMEWARN  */
    EXTEND = 69,                   /* EXTEND  */
    PRAGMA = 70,                   /* PRAGMA  */
    FEATURE = 71,                  /* FEATURE  */
    VARARGS = 72,                  /* VARARGS  */
    ENUM = 73,                     /* ENUM  */
    CLASS = 74,                    /* CLASS  */
    TYPENAME = 75,                 /* TYPENAME  */
    PRIVATE = 76,                  /* PRIVATE  */
    PUBLIC = 77,                   /* PUBLIC  */
    PROTECTED = 78,                /* PROTECTED  */
    COLON = 79,                    /* COLON  */
    STATIC = 80,                   /* STATIC  */
    VIRTUAL = 81,                  /* VIRTUAL  */
    FRIEND = 82,                   /* FRIEND  */
    THROW = 83,                    /* THROW  */
    CATCH = 84,                    /* CATCH  */
    EXPLICIT = 85,                 /* EXPLICIT  */
    STATIC_ASSERT = 86,            /* STATIC_ASSERT  */
    CONSTEXPR = 87,                /* CONSTEXPR  */
    CONSTEVAL = 88,                /* CONSTEVAL  */
    THREAD_LOCAL = 89,             /* THREAD_LOCAL  */
    DECLTYPE = 90,                 /* DECLTYPE  */
    AUTO = 91,                     /* AUTO  */
    NOEXCEPT = 92,                 /* NOEXCEPT  */
    OVERRIDE = 93,                 /* OVERRIDE  */
    FINAL = 94,                    /* FINAL  */
    CONCEPT = 95,                  /* CONCEPT  */
    REQUIRES = 96,                 /* REQUIRES  */
    USING = 97,                    /* USING  */
    NAMESPACE = 98,                /* NAMESPACE  */
    NATIVE = 99,                   /* NATIVE  */
    INLINE = 100,                  /* INLINE  */
    TYPEMAP = 101,                 /* TYPEMAP  */
    ECHO = 102,                    /* ECHO  */
    APPLY = 103,                   /* APPLY  */
    CLEAR = 104,                   /* CLEAR  */
    SWIGTEMPLATE = 105,            /* SWIGTEMPLATE  */
    FRAGMENT = 106,                /* FRAGMENT  */
    WARN = 107,                    /* WARN  */
    LESSTHAN = 108,                /* LESSTHAN  */
    GREATERTHAN = 109,             /* GREATERTHAN  */
    DELETE_KW = 110,               /* DELETE_KW  */
    DEFAULT = 111,                 /* DEFAULT  */
    LESSTHAN_OPERATOR = 112,       /* LESSTHAN_OPERATOR  */
    GREATERTHAN_OPERATOR = 113,    /* GREATERTHAN_OPERATOR  */
    LAND_OPERATOR = 114,           /* LAND_OPERATOR  */
    AND_OPERATOR = 115,            /* AND_OPERATOR  */
    STAR_OPERATOR = 116,           /* STAR_OPERATOR  */
    LAMBDA = 117,                  /* LAMBDA  */
    CALL_LPAREN = 118,             /* CALL_LPAREN  */
    VALUE_LPAREN = 119,            /* VALUE_LPAREN  */
    NAME_LPAREN = 120,             /* NAME_LPAREN  */
    TYPE_EQUAL = 121,              /* TYPE_EQUAL  */
    TEMPLATE_INSTANCE = 122,       /* TEMPLATE_INSTANCE  */
    INCREMENT = 123,               /* INCREMENT  */
    ASSIGNMENT = 124,              /* ASSIGNMENT  */
    NAMED_CAST = 125,              /* NAMED_CAST  */
    VALUE_IN_BRACES = 126,         /* VALUE_IN_BRACES  */
    LESSTHANOREQUALTO = 127,       /* LESSTHANOREQUALTO  */
    GREATERTHANOREQUALTO = 128,    /* GREATERTHANOREQUALTO  */
    EQUALTO = 129,                 /* EQUALTO  */
    NOTEQUALTO = 130,              /* NOTEQUALTO  */
    LESSEQUALGREATER = 131,        /* LESSEQUALGREATER  */
    ARROW = 132,                   /* ARROW  */
    ARROWSTAR = 133,               /* ARROWSTAR  */
    QUESTIONMARK = 134,            /* QUESTIONMARK  */
    TYPES = 135,                   /* TYPES  */
    PARMS = 136,                   /* PARMS  */
    NONID = 137,                   /* NONID  */
    DSTAR = 138,                   /* DSTAR  */
    DCNOT = 139,                   /* DCNOT  */
    TEMPLATE = 140,                /* TEMPLATE  */
    OPERATOR = 141,                /* OPERATOR  */
    CONVERSIONOPERATOR = 142,      /* CONVERSIONOPERATOR  */
    PARSETYPE = 143,               /* PARSETYPE  */
    PARSEPARM = 144,               /* PARSEPARM  */
    PARSEPARMS = 145,              /* PARSEPARMS  */
    DOXYGENSTRING = 146,           /* DOXYGENSTRING  */
    DOXYGENPOSTSTRING = 147,       /* DOXYGENPOSTSTRING  */
    LOR = 148,                     /* LOR  */
    LAND = 149,                    /* LAND  */
    OR = 150,                      /* OR  */
    XOR = 151,                     /* XOR  */
    AND = 152,                     /* AND  */
    LSHIFT = 153,                  /* LSHIFT  */
    RSHIFT = 154,                  /* RSHIFT  */
    PLUS = 155,                    /* PLUS  */
    MINUS = 156,                   /* MINUS  */
    STAR = 157,                    /* STAR  */
    SLASH = 158,                   /* SLASH  */
    MODULO = 159,                  /* MODULO  */
    UMINUS = 160,                  /* UMINUS  */
    NOT = 161,                     /* NOT  */
    LNOT = 162,                    /* LNOT  */
    CAST = 163,                    /* CAST  */
    DCOLON = 164                   /* DCOLON  */
  };
  typedef enum yytokentype yytoken_kind_t;
#endif

/* Value type.  */
#if ! defined YYSTYPE && ! defined YYSTYPE_IS_DECLARED
union YYSTYPE
{
#line 3444 "CParse/parser.y"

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

#line 385 "CParse/parser.h"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;


int yyparse (void);


#endif /* !YY_YY_CPARSE_PARSER_H_INCLUDED  */
