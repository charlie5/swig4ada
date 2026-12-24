/* The expansion of macros, where upstream's preprocessor expands them otherwise than a compiler does: each of what they expand
   to is a function, a constant or a string here, whose value the compiler has too. */

#include <string.h>

#define STRING_OF(text)  #text
#define STRING(text)     STRING_OF (text)


/* An argument is put in the place of its parameter once. What it holds is no parameter, though it have the name of one; and
   nothing within a string or a character constant of the body is a parameter. (Upstream replaced the parameters one after
   another, in what it had put in for the earlier ones too, and within character constants.) */

#define SUM_OF(a, b)         ((a) * 10 + (b))
#define CODE_OF(a, b, c, d)  ((a) | ((b) << 8) | ((c) << 16) | ((d) << 24))
#define LETTER_b(a, b)       ((a) * 1000 + (b) + 'b' - 'a')
#define LENGTH_OF(a, b)      (sizeof ("a, b") + (a) + (b))
#define NAME_OF(a, b)        a##_##b
#define TEXT_OF(a, b)        #a "-" #b
#define SWAPPED(a, b)        SUM_OF (b, a)

const int b = 2;
const int a = 7;

inline int  sum_in_c     ()  { return SUM_OF  (b, 1); }              /* 21, and not 11. */
inline int  swapped_in_c ()  { return SWAPPED (a, b); }              /* 27. */
const int   SUM_OF_B       = SUM_OF  (b, 1);
const int   SWAPPED_SUM    = SWAPPED (a, b);
const int   CODE           = CODE_OF ('d', 'm', 'b', '1');
const int   LETTER_OF_B    = LETTER_b (b, a);
const int   LENGTH_OF_B    = LENGTH_OF (b, 1);
inline int  code_in_c      ()  { return CODE;        }
inline int  letter_in_c    ()  { return LETTER_OF_B; }
inline int  length_in_c    ()  { return LENGTH_OF_B; }
inline int  NAME_OF (b, a) ()  { return 5; }                         /* 'b_a' */
#define A_TEXT_OF_B  TEXT_OF (b, a)                                  /* "b-a" */


/* A line which goes on, to one which holds a comment alone. (Upstream kept the backslash, and a string which was made of the
   value was never closed.) */

#define TEN     10 \
/**/
#define ELEVEN  11 \
\
/* A first comment, */ \
/* and a second. */
#define TEN_AS_TEXT     STRING (TEN)
#define ELEVEN_AS_TEXT  STRING (ELEVEN)

inline int  ten_and_eleven ()  { return TEN + ELEVEN; }


/* A raw string, which holds quotes, brackets, backslashes and the beginning of a comment. (Upstream took the first quote of it
   for its end, and all the quotes of the file which followed were out of step: the comments below were read as code.) */

inline bool  is_punct (char c)
{
  static const char *p = R"(!"#$%&'()*+,-./:;<=>?@[\]^_`{|}~)";
  return strchr (p, c) != 0;
}

/// Replaces each '_' with a blank.

#define RAW_LENGTH  (sizeof (R"=(a)"b\)=") - 1)                       /* Of 'a)"b\': 5. */
#define AS_IT_IS(x) x

inline int          raw_length     ()  { return RAW_LENGTH; }
inline const char  *a_raw_argument ()  { return AS_IT_IS (R"(an "argument", and (a comma)"); }


/* A macro which expands to the name of a function-like one, whose arguments follow it. (Upstream did not call it.) */

#define NODE_OF(p)     int p
#define WITHIN(a)      a
#define PICK           WITHIN (NODE_OF)
#define TWICE_OF(x)    ((x) * 2)
#define DOUBLED        TWICE_OF
#define THE_OTHER      DOUBLED
#define DEFERRED(x)    WITHIN (TWICE_OF) (x)

inline PICK (picked) (int x)  { return THE_OTHER (x + 1); }
const int  DOUBLED_VALUE   = DOUBLED (21);
const int  DEFERRED_VALUE  = DEFERRED (4);
const int  NESTED_VALUE    = THE_OTHER (THE_OTHER (THE_OTHER (1)));   /* 8 */


/* The arguments of a call which go on over lines, or have a comment ahead of them. (The name which an expansion ends in was
   not called, and the lines of an argument were counted again at each level of a call within another: those of the sequence
   below, which Boost's preprocessor has the form of, were doubled by each of its elements.) */

#define JOIN(a, b)     JOIN_NOW (a, b)
#define JOIN_NOW(a, b) a##b
#define CHOOSE(n, a)   CHOOSE_NOW (n, a)
#define CHOOSE_NOW(n, a)  CHOOSE_##n (a)
#define CHOOSE_1(a)    a
#define ONE_OF(a)      1
#define GIVE(name)     inline int given_##name () { return sizeof (#name); }  GIVE_TOO
#define GIVE_TOO(name) inline int given_##name () { return sizeof (#name) + 10; }  GIVE
#define GIVE_END
#define GIVE_TOO_END
#define GIVE_ALL(sequence)  JOIN (GIVE sequence, _END)

inline CHOOSE (ONE_OF (any
                      ), NODE_OF) (chosen) ()  { return 31; }
inline WITHIN (NODE_OF
              ) /* Which is the name. */
              (commented) ()  { return 32; }
const int  TWICE_7  = TWICE_OF  /* It is called. */  (7);
const int  TWICE_8  = TWICE_OF  // So is it here.
                      (8);
#define OVER_LINES    STRING_OF (one   and \
                                 two)

inline const char *text_over_lines ()  { return STRING_OF (one
                                                      and   two); }

GIVE_ALL ((a)
          (bb)
          (ccc)
          (dddd)
          (eeeee)
          (ffffff)
          (ggggggg)
          (hhhhhhhh)
          (iiiiiiiii)
          (jjjjjjjjjj)
          (kkkkkkkkkkk)
          (llllllllllll)
          (mmmmmmmmmmmmm)
          (nnnnnnnnnnnnnn)
          (ooooooooooooooo)
          (pppppppppppppppp)
          (qqqqqqqqqqqqqqqqq)
          (rrrrrrrrrrrrrrrrrr)
          (sssssssssssssssssss)
          (tttttttttttttttttttt)
          (uuuuuuuuuuuuuuuuuuuuu)
          (vvvvvvvvvvvvvvvvvvvvvv))

inline int  on_its_own_line (struct Not_known a);                     /* The warning of this names its line. */


/* And all which follows is read. */

inline int  after_the_macros ()  { return 99; }


/* '#' of an argument which holds a string or a character, and a macro whose value begins on the line after its name. */

#define AS_TEXT(x)          #x
#define AS_TEXT_OF(x)       AS_TEXT (x)
#define JOINED(a, b)        #a "/" #b

#define ON_THE_NEXT_LINE \
   list20.hpp
#define NUMBER_ON_THE_NEXT_LINE \
                             20

inline const char *quoted_text ()       { return AS_TEXT (say ("a\n", 'b', '"', '\\')); }
inline const char *quoted_joined ()     { return JOINED ("p", q r); }
inline const char *header_named ()      { return AS_TEXT_OF (b/ON_THE_NEXT_LINE); }

#define QUOTED_CONSTANT     AS_TEXT ("a" 'c')
#define HEADER_CONSTANT     AS_TEXT_OF (b/ON_THE_NEXT_LINE)

inline int compared_with (const char *text)
{
  return !__builtin_strcmp (text, QUOTED_CONSTANT) ? 1 : !__builtin_strcmp (text, HEADER_CONSTANT) ? 2 : 0;
}


/* Macros which are the size of an expression, of a name with no brackets, or of a text, and one among names. */

struct Sized_point { int x, y; };

inline short         size_table  [3][5] = {};
inline Sized_point   size_points [4]    = {};
enum { SIZE_COUNT = 3 };

#define SIZE_OF_TABLE     sizeof size_table
#define ROWS_OF_TABLE     (sizeof (size_table) / sizeof (size_table [0]))
#define SIZE_OF_LONG      sizeof (1L)
#define SIZE_OF_SIZE      sizeof (sizeof (int))
#define SIZE_OF_TEXT      sizeof "abc"
#define SIZES_OF_INT      (SIZE_COUNT * sizeof (int))
#define SIZE_OF_POINTS    (sizeof size_points / sizeof (size_points [0]))
#define SIZES_OF_POINT    (SIZE_COUNT * sizeof (struct Sized_point))

inline unsigned long size_as_compiled (int which)
{
   const unsigned long sizes [] = {SIZE_OF_TABLE, ROWS_OF_TABLE, SIZE_OF_LONG, SIZE_OF_SIZE, SIZE_OF_TEXT, SIZES_OF_INT, SIZE_OF_POINTS, SIZES_OF_POINT};
   return sizes [which];
}


/* The name of a macro, within its own expansion, joined to another word by '##': the word which is made is a new one, and a macro
   where one has its name (Boost's 'BOOST_PP_REPEAT', within another). */

#define GLUED(a, b)       GLUED_I (a, b)
#define GLUED_I(a, b)     a ## b
#define IN_USE_ROUND(n)   6
#define ROUND(n)          GLUED (IN_USE_, ROUND (n))

inline int joined_of () { return ROUND (2); }
#ifdef SWIG
%constant int joined_by_the_tool = ROUND (2);
#endif

/* The word 'defined', which is an operator in a conditional alone. */

#define KEYWORD(word)   keyword_ ## word
enum keyword_t { KEYWORD (defined) = 4, KEYWORD (other) };


/* A macro whose text begins a call which what follows the macro ends (Boost's 'BOOST_MPL_PP_IS_SEQ' is made of one). */

#define GROUPED_0(x)          GROUPED_1 (x
#define GROUPED_ALWAYS_0(x)   0
#define GROUPED_GROUPED_0     GROUPED_ALWAYS_0 (
#define GROUPED_GROUPED_1(x)  1
#define A_CLOSING_BRACKET()   )
#define IS_GROUPED(what)      GLUED (GROUPED_, GROUPED_0 what A_CLOSING_BRACKET ())
#define NEGATED(x)            (-(x))
#define BEGIN_NEGATED         NEGATED (

inline int grouped_of (int which)
{
   return which == 0 ? IS_GROUPED (int) : which == 1 ? IS_GROUPED ((int)) : which == 2 ? IS_GROUPED ((1) (2)) : BEGIN_NEGATED 3);
}
#ifdef SWIG
%constant int not_grouped    = IS_GROUPED (int);
%constant int is_grouped     = IS_GROUPED ((int));
%constant int grouped_twice  = IS_GROUPED ((1) (2));
%constant int begun_and_done = BEGIN_NEGATED 3);
#endif


/* A macro of SWIG's own ('%define') whose text is the name of a macro with parameters, which is called with the
   arguments that follow it, as a '#define' of it is: gnulib's 'uninorm.h' ends a declaration with
   '_GL_ATTRIBUTE_DEALLOC (uninorm_filter_free, 1)', a macro of another. Until 2026-12-23 the name was left, and what
   followed it was not read. The compiler is given a '#define' of each. */

#define PICKED_SECOND(a, b)   (b)
#define ATTRIBUTE_OF(f, i)

#ifdef SWIG
%define PICK_BY_PERCENT   PICKED_SECOND %enddef
%define DEALLOCATED_BY    ATTRIBUTE_OF %enddef
#else
#define PICK_BY_PERCENT   PICKED_SECOND
#define DEALLOCATED_BY    ATTRIBUTE_OF
#endif

struct Released
{
  int count DEALLOCATED_BY (picked_by_percent, 1);
};

inline int picked_by_percent ()   { return PICK_BY_PERCENT (2, 32); }
#ifdef SWIG
%constant int picked_by_the_tool = PICK_BY_PERCENT (3, 33);
#endif


/* Raw strings whose text ends in a ')' (2026-12-25, Qt's QtCore/qstringview.h:191), and one whose false endings span lines. (Upstream
   gave back one character less than it had read after the bracket, and a string of the first two forms did not end there:
   "Unterminated string".) Each constant is held against what C++ has of it. */

const char *const raw_bracket   = R"(x))";
const char *const raw_delimited = R"d(x))d";
const char *const raw_lines     = R"x(a)"
)y"
))x";

inline const char *raw_bracket_of_cpp   ()   { return raw_bracket; }
inline const char *raw_delimited_of_cpp ()   { return raw_delimited; }
inline const char *raw_lines_of_cpp     ()   { return raw_lines; }
