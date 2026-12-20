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
    END_OF_BRACES = 14,            /* END_OF_BRACES  */
    BRACES_AND_MORE = 15,          /* BRACES_AND_MORE  */
    NUM_INT = 16,                  /* NUM_INT  */
    NUM_DOUBLE = 17,               /* NUM_DOUBLE  */
    NUM_FLOAT = 18,                /* NUM_FLOAT  */
    NUM_LONGDOUBLE = 19,           /* NUM_LONGDOUBLE  */
    NUM_UNSIGNED = 20,             /* NUM_UNSIGNED  */
    NUM_LONG = 21,                 /* NUM_LONG  */
    NUM_ULONG = 22,                /* NUM_ULONG  */
    NUM_LONGLONG = 23,             /* NUM_LONGLONG  */
    NUM_ULONGLONG = 24,            /* NUM_ULONGLONG  */
    NUM_BOOL = 25,                 /* NUM_BOOL  */
    TYPEDEF = 26,                  /* TYPEDEF  */
    TYPE_INT = 27,                 /* TYPE_INT  */
    TYPE_UNSIGNED = 28,            /* TYPE_UNSIGNED  */
    TYPE_SHORT = 29,               /* TYPE_SHORT  */
    TYPE_LONG = 30,                /* TYPE_LONG  */
    TYPE_FLOAT = 31,               /* TYPE_FLOAT  */
    TYPE_DOUBLE = 32,              /* TYPE_DOUBLE  */
    TYPE_CHAR = 33,                /* TYPE_CHAR  */
    TYPE_WCHAR = 34,               /* TYPE_WCHAR  */
    TYPE_VOID = 35,                /* TYPE_VOID  */
    TYPE_SIGNED = 36,              /* TYPE_SIGNED  */
    TYPE_BOOL = 37,                /* TYPE_BOOL  */
    TYPE_COMPLEX = 38,             /* TYPE_COMPLEX  */
    TYPE_NON_ISO_INT8 = 39,        /* TYPE_NON_ISO_INT8  */
    TYPE_NON_ISO_INT16 = 40,       /* TYPE_NON_ISO_INT16  */
    TYPE_NON_ISO_INT32 = 41,       /* TYPE_NON_ISO_INT32  */
    TYPE_NON_ISO_INT64 = 42,       /* TYPE_NON_ISO_INT64  */
    LPAREN = 43,                   /* LPAREN  */
    RPAREN = 44,                   /* RPAREN  */
    COMMA = 45,                    /* COMMA  */
    SEMI = 46,                     /* SEMI  */
    EXTERN = 47,                   /* EXTERN  */
    LBRACE = 48,                   /* LBRACE  */
    RBRACE = 49,                   /* RBRACE  */
    PERIOD = 50,                   /* PERIOD  */
    ELLIPSIS = 51,                 /* ELLIPSIS  */
    CONST_QUAL = 52,               /* CONST_QUAL  */
    VOLATILE = 53,                 /* VOLATILE  */
    REGISTER = 54,                 /* REGISTER  */
    STRUCT = 55,                   /* STRUCT  */
    UNION = 56,                    /* UNION  */
    EQUAL = 57,                    /* EQUAL  */
    SIZEOF = 58,                   /* SIZEOF  */
    ALIGNOF = 59,                  /* ALIGNOF  */
    MODULE = 60,                   /* MODULE  */
    LBRACKET = 61,                 /* LBRACKET  */
    RBRACKET = 62,                 /* RBRACKET  */
    BEGINFILE = 63,                /* BEGINFILE  */
    ENDOFFILE = 64,                /* ENDOFFILE  */
    CONSTANT = 65,                 /* CONSTANT  */
    RENAME = 66,                   /* RENAME  */
    NAMEWARN = 67,                 /* NAMEWARN  */
    EXTEND = 68,                   /* EXTEND  */
    PRAGMA = 69,                   /* PRAGMA  */
    FEATURE = 70,                  /* FEATURE  */
    VARARGS = 71,                  /* VARARGS  */
    ENUM = 72,                     /* ENUM  */
    CLASS = 73,                    /* CLASS  */
    TYPENAME = 74,                 /* TYPENAME  */
    PRIVATE = 75,                  /* PRIVATE  */
    PUBLIC = 76,                   /* PUBLIC  */
    PROTECTED = 77,                /* PROTECTED  */
    COLON = 78,                    /* COLON  */
    STATIC = 79,                   /* STATIC  */
    VIRTUAL = 80,                  /* VIRTUAL  */
    FRIEND = 81,                   /* FRIEND  */
    THROW = 82,                    /* THROW  */
    CATCH = 83,                    /* CATCH  */
    EXPLICIT = 84,                 /* EXPLICIT  */
    STATIC_ASSERT = 85,            /* STATIC_ASSERT  */
    CONSTEXPR = 86,                /* CONSTEXPR  */
    CONSTEVAL = 87,                /* CONSTEVAL  */
    THREAD_LOCAL = 88,             /* THREAD_LOCAL  */
    DECLTYPE = 89,                 /* DECLTYPE  */
    AUTO = 90,                     /* AUTO  */
    NOEXCEPT = 91,                 /* NOEXCEPT  */
    OVERRIDE = 92,                 /* OVERRIDE  */
    FINAL = 93,                    /* FINAL  */
    CONCEPT = 94,                  /* CONCEPT  */
    REQUIRES = 95,                 /* REQUIRES  */
    USING = 96,                    /* USING  */
    NAMESPACE = 97,                /* NAMESPACE  */
    NATIVE = 98,                   /* NATIVE  */
    INLINE = 99,                   /* INLINE  */
    TYPEMAP = 100,                 /* TYPEMAP  */
    ECHO = 101,                    /* ECHO  */
    APPLY = 102,                   /* APPLY  */
    CLEAR = 103,                   /* CLEAR  */
    SWIGTEMPLATE = 104,            /* SWIGTEMPLATE  */
    FRAGMENT = 105,                /* FRAGMENT  */
    WARN = 106,                    /* WARN  */
    LESSTHAN = 107,                /* LESSTHAN  */
    GREATERTHAN = 108,             /* GREATERTHAN  */
    DELETE_KW = 109,               /* DELETE_KW  */
    DEFAULT = 110,                 /* DEFAULT  */
    LESSTHAN_OPERATOR = 111,       /* LESSTHAN_OPERATOR  */
    GREATERTHAN_OPERATOR = 112,    /* GREATERTHAN_OPERATOR  */
    LAND_OPERATOR = 113,           /* LAND_OPERATOR  */
    AND_OPERATOR = 114,            /* AND_OPERATOR  */
    STAR_OPERATOR = 115,           /* STAR_OPERATOR  */
    LAMBDA = 116,                  /* LAMBDA  */
    CALL_LPAREN = 117,             /* CALL_LPAREN  */
    VALUE_LPAREN = 118,            /* VALUE_LPAREN  */
    NAME_LPAREN = 119,             /* NAME_LPAREN  */
    TYPE_EQUAL = 120,              /* TYPE_EQUAL  */
    TEMPLATE_INSTANCE = 121,       /* TEMPLATE_INSTANCE  */
    INCREMENT = 122,               /* INCREMENT  */
    ASSIGNMENT = 123,              /* ASSIGNMENT  */
    NAMED_CAST = 124,              /* NAMED_CAST  */
    VALUE_IN_BRACES = 125,         /* VALUE_IN_BRACES  */
    LESSTHANOREQUALTO = 126,       /* LESSTHANOREQUALTO  */
    GREATERTHANOREQUALTO = 127,    /* GREATERTHANOREQUALTO  */
    EQUALTO = 128,                 /* EQUALTO  */
    NOTEQUALTO = 129,              /* NOTEQUALTO  */
    LESSEQUALGREATER = 130,        /* LESSEQUALGREATER  */
    ARROW = 131,                   /* ARROW  */
    ARROWSTAR = 132,               /* ARROWSTAR  */
    QUESTIONMARK = 133,            /* QUESTIONMARK  */
    TYPES = 134,                   /* TYPES  */
    PARMS = 135,                   /* PARMS  */
    NONID = 136,                   /* NONID  */
    DSTAR = 137,                   /* DSTAR  */
    DCNOT = 138,                   /* DCNOT  */
    TEMPLATE = 139,                /* TEMPLATE  */
    OPERATOR = 140,                /* OPERATOR  */
    CONVERSIONOPERATOR = 141,      /* CONVERSIONOPERATOR  */
    PARSETYPE = 142,               /* PARSETYPE  */
    PARSEPARM = 143,               /* PARSEPARM  */
    PARSEPARMS = 144,              /* PARSEPARMS  */
    DOXYGENSTRING = 145,           /* DOXYGENSTRING  */
    DOXYGENPOSTSTRING = 146,       /* DOXYGENPOSTSTRING  */
    LOR = 147,                     /* LOR  */
    LAND = 148,                    /* LAND  */
    OR = 149,                      /* OR  */
    XOR = 150,                     /* XOR  */
    AND = 151,                     /* AND  */
    LSHIFT = 152,                  /* LSHIFT  */
    RSHIFT = 153,                  /* RSHIFT  */
    PLUS = 154,                    /* PLUS  */
    MINUS = 155,                   /* MINUS  */
    STAR = 156,                    /* STAR  */
    SLASH = 157,                   /* SLASH  */
    MODULO = 158,                  /* MODULO  */
    UMINUS = 159,                  /* UMINUS  */
    NOT = 160,                     /* NOT  */
    LNOT = 161,                    /* LNOT  */
    CAST = 162,                    /* CAST  */
    DCOLON = 163                   /* DCOLON  */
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

#line 384 "CParse/parser.h"

};
typedef union YYSTYPE YYSTYPE;
# define YYSTYPE_IS_TRIVIAL 1
# define YYSTYPE_IS_DECLARED 1
#endif


extern YYSTYPE yylval;


int yyparse (void);


#endif /* !YY_YY_CPARSE_PARSER_H_INCLUDED  */
