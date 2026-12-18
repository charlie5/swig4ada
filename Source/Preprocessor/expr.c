/* -----------------------------------------------------------------------------
 * This file is part of SWIG, which is licensed as a whole under version 3
 * (or any later version) of the GNU General Public License. Some additional
 * terms also apply to certain portions of SWIG. The full details of the SWIG
 * license and copyrights can be found in the LICENSE and COPYRIGHT files
 * included with the SWIG source code as distributed by the SWIG developers
 * and at https://www.swig.org/legal.html.
 *
 * expr.c
 *
 * Integer arithmetic expression evaluator used to handle expressions
 * encountered during preprocessing.
 *
 * Note that this is used for expressions in `#if` and the like, but not
 * for expressions in `#define` which SWIG wraps as constants - for those
 * we inject a `%constant` directive which is handled by the parser in
 * `Source/CParse/parser.y`.
 * ----------------------------------------------------------------------------- */

#include "swig.h"
#include "preprocessor.h"
#include <limits.h>		/* swig4ada: for the greatest signed number, below. */
#include <stddef.h>		/* swig4ada: for 'wchar_t', and the two below for 'value_of_a_character'. */
#include <string.h>
#include <ctype.h>

static Scanner *scan = 0;

typedef struct {
  /* One of the EXPR_xxx values defined below. */
  int op;
  /* op == EXPR_OP: value is the token specifying which operator.
   *
   * op == EXPR_VALUE && svalue == NULL: Numeric expression value.
   *
   * Otherwise unused.
   */
  long value;
  /* op == EXPR_VALUE: If non-NULL, string expression value; if NULL see value.
   *
   * Otherwise unused.
   */
  String *svalue;
  /* swig4ada: op == EXPR_VALUE && svalue == NULL: whether the value is unsigned, 'value' then holding its bits.
   *
   * C works a conditional out in the widest integer type, signed or unsigned: a number is unsigned where its suffix
   * says so or where it is beyond the greatest signed number, and an operator whose operands are converted to one
   * type gives an unsigned result where either is unsigned. Upstream works in 'long' alone, and takes a number
   * beyond the greatest for that one: 'ULONG_MAX > LONG_MAX' was false, 'ULONG_MAX >> 63' was 0, and '-1 < 0U' was
   * true, each of which a header may test to choose a type.
   */
  int isunsigned;
  /* swig4ada: op == EXPR_OP, of a '&&' or a '||': whether its second operand is one which C does not work out. */
  int skips;
} exprval;

#define EXPR_TOP   1
#define EXPR_VALUE 2
#define EXPR_OP    3
#define EXPR_GROUP 4
#define EXPR_COND  5	/* swig4ada: the '?' of a conditional, above its condition, while its second operand is read. */
#define EXPR_ELSE  6	/* swig4ada: the ':' of one, which holds its second operand while the third is read. */

/* Special token values used here to distinguish from SWIG_TOKEN_MINUS
 * and SWIG_TOKEN_PLUS (which we use here for a two argument versions).
 */
#define OP_UMINUS  100
#define OP_UPLUS   101

static exprval stack[256];     /* Parsing stack       */
static int sp = 0;             /* Stack pointer       */
static int prec[256];          /* Precedence rules    */
static int expr_init = 0;      /* Initialization flag */
static const char *errmsg = 0; /* Parsing error       */

/* swig4ada: how many operands are being read which C does not work out: the second operand of a conditional whose
 * condition does not hold, and the third of one whose condition holds. A division by zero within one is no error,
 * as it is none to the compiler ('#if defined STEP ? COUNT / STEP : 0', where 'STEP' is not defined). So it is with
 * the second operand of a '&&' whose first is zero, and of a '||' whose first is not ('#if !defined STEP || COUNT /
 * STEP > 2'): the operator is marked where it is put on the stack, above its first operand, which is worked out by
 * then ('note_what_is_skipped'), and the operand is read until the operator is reduced. Upstream works both out,
 * and refuses such a conditional with warning 202. */
static int unevaluated = 0;

static void note_what_is_skipped(void);

/* Initialize the precedence table for various operators.  Low values have higher precedence */
static void init_precedence(void) {
  prec[SWIG_TOKEN_NOT] = 10;
  prec[SWIG_TOKEN_LNOT] = 10;
  prec[OP_UMINUS] = 10;
  prec[OP_UPLUS] = 10;
  prec[SWIG_TOKEN_STAR] = 20;
  prec[SWIG_TOKEN_SLASH] = 20;
  prec[SWIG_TOKEN_PERCENT] = 20;
  prec[SWIG_TOKEN_PLUS] = 30;
  prec[SWIG_TOKEN_MINUS] = 30;
  prec[SWIG_TOKEN_LSHIFT] = 40;
  prec[SWIG_TOKEN_RSHIFT] = 40;
  prec[SWIG_TOKEN_LESSTHAN] = 50;
  prec[SWIG_TOKEN_GREATERTHAN] = 50;
  prec[SWIG_TOKEN_LTEQUAL] = 50;
  prec[SWIG_TOKEN_GTEQUAL] = 50;
  prec[SWIG_TOKEN_EQUALTO] = 60;
  prec[SWIG_TOKEN_NOTEQUAL] = 60;
  prec[SWIG_TOKEN_AND] = 70;
  prec[SWIG_TOKEN_XOR] = 80;
  prec[SWIG_TOKEN_OR] = 90;
  prec[SWIG_TOKEN_LAND] = 100;
  prec[SWIG_TOKEN_LOR] = 110;
  expr_init = 1;
}

#define UNARY_OP(token) (((token) == SWIG_TOKEN_NOT) || ((token) == SWIG_TOKEN_LNOT) || ((token) == OP_UMINUS) || ((token) == OP_UPLUS))

/* swig4ada: a shift, of a value which is signed or unsigned. C leaves one undefined where its count is not within
 * the bits of the value, and GCC's preprocessor, which is followed, does this: a count which is negative is a shift
 * the other way, and of one which is beyond the bits nothing of the value is left, but the sign of a signed one
 * which is shifted to the right. A signed value is shifted to the right with its sign, as GCC does it. */
static long shifted(long value, long count, int isunsigned, int left, int count_isunsigned) {
  unsigned long places = (unsigned long) count;

  if (!count_isunsigned && count < 0) {
    left = !left;
    places = 0UL - places;
  }
  if (places >= sizeof(long) * CHAR_BIT)
    return (!left && !isunsigned && value < 0) ? -1 : 0;
  if (left)
    return (long) ((unsigned long) value << places);
  if (isunsigned)
    return (long) ((unsigned long) value >> places);
  return value >> places;
}

/* Reduce a single operator on the stack */
/* return 0 on failure, 1 on success */
static int reduce_op(void) {
  long op_token = stack[sp - 1].value;
  assert(sp > 0);
  assert(stack[sp - 1].op == EXPR_OP);
  /* do some basic checking first: */
  if (stack[sp].op != EXPR_VALUE) {
    errmsg = "Right-hand side is not value";
    return 0;
  }
  if (UNARY_OP(op_token)) {
    if (stack[sp].svalue) {
      errmsg = "Syntax error: attempt to apply unary operator to string";
      return 0;
    }
  } else {
    /* binary operator: */
    if (sp == 1) {
      /* top of stack: don't attempt to use sp-2! */
      errmsg = "Missing left-hand side for binary operator";
      return 0;
    }
    if (stack[sp].op != EXPR_VALUE) {
      errmsg = "Left-hand side of binary operator is not a value";
      return 0;
    }
    if ((!stack[sp - 2].svalue) != (!stack[sp].svalue)) {
      errmsg = "Can't mix strings and integers in expression";
      return 0;
    }
  }
  if (stack[sp].svalue) {
    /* A binary string expression */
    switch (stack[sp - 1].value) {
    case SWIG_TOKEN_EQUALTO:
      stack[sp - 2].value = (Strcmp(stack[sp - 2].svalue, stack[sp].svalue) == 0);
      stack[sp - 2].isunsigned = 0;	/* swig4ada. */
      Delete(stack[sp - 2].svalue);
      Delete(stack[sp].svalue);
      sp -= 2;
      break;
    case SWIG_TOKEN_NOTEQUAL:
      stack[sp - 2].value = (Strcmp(stack[sp - 2].svalue, stack[sp].svalue) != 0);
      stack[sp - 2].isunsigned = 0;	/* swig4ada. */
      Delete(stack[sp - 2].svalue);
      Delete(stack[sp].svalue);
      sp -= 2;
      break;
    default:
      errmsg = "Syntax error: bad binary operator for strings";
      return 0;
    }
  } else {
    /* swig4ada: each operator is worked out as C works it out for values which are signed or unsigned (see
       'isunsigned' of 'exprval'). 'a' and 'b' are the operands as signed numbers, 'x' and 'y' as unsigned ones, and
       'u' says that the two are converted to an unsigned type. A sum, a difference and a product are worked out
       unsigned either way, as their bits are the same and a signed one may not overflow in C. */
    const long a = (sp >= 2) ? stack[sp - 2].value : 0;
    const long b = stack[sp].value;
    const int ua = (sp >= 2) ? stack[sp - 2].isunsigned : 0;
    const int ub = stack[sp].isunsigned;
    const int u = ua || ub;
    const unsigned long x = (unsigned long) a;
    const unsigned long y = (unsigned long) b;

    switch (op_token) {
    case SWIG_TOKEN_STAR:
      stack[sp - 2].value = (long) (x * y);
      stack[sp - 2].isunsigned = u;
      sp -= 2;
      break;
    case SWIG_TOKEN_EQUALTO:
      stack[sp - 2].value = a == b;
      stack[sp - 2].isunsigned = 0;
      sp -= 2;
      break;
    case SWIG_TOKEN_NOTEQUAL:
      stack[sp - 2].value = a != b;
      stack[sp - 2].isunsigned = 0;
      sp -= 2;
      break;
    case SWIG_TOKEN_PLUS:
      stack[sp - 2].value = (long) (x + y);
      stack[sp - 2].isunsigned = u;
      sp -= 2;
      break;
    case SWIG_TOKEN_MINUS:
      stack[sp - 2].value = (long) (x - y);
      stack[sp - 2].isunsigned = u;
      sp -= 2;
      break;
    case SWIG_TOKEN_AND:
      stack[sp - 2].value = a & b;
      stack[sp - 2].isunsigned = u;
      sp -= 2;
      break;
    case SWIG_TOKEN_LAND:
      if (stack[sp - 1].skips)
        unevaluated--;		/* swig4ada: its second operand, which was not worked out, is read. */
      stack[sp - 2].value = a && b;
      stack[sp - 2].isunsigned = 0;
      sp -= 2;
      break;
    case SWIG_TOKEN_OR:
      stack[sp - 2].value = a | b;
      stack[sp - 2].isunsigned = u;
      sp -= 2;
      break;
    case SWIG_TOKEN_LOR:
      if (stack[sp - 1].skips)
        unevaluated--;		/* swig4ada. */
      stack[sp - 2].value = a || b;
      stack[sp - 2].isunsigned = 0;
      sp -= 2;
      break;
    case SWIG_TOKEN_XOR:
      stack[sp - 2].value = a ^ b;
      stack[sp - 2].isunsigned = u;
      sp -= 2;
      break;
    case SWIG_TOKEN_LESSTHAN:
      stack[sp - 2].value = u ? (x < y) : (a < b);
      stack[sp - 2].isunsigned = 0;
      sp -= 2;
      break;
    case SWIG_TOKEN_GREATERTHAN:
      stack[sp - 2].value = u ? (x > y) : (a > b);
      stack[sp - 2].isunsigned = 0;
      sp -= 2;
      break;
    case SWIG_TOKEN_LTEQUAL:
      stack[sp - 2].value = u ? (x <= y) : (a <= b);
      stack[sp - 2].isunsigned = 0;
      sp -= 2;
      break;
    case SWIG_TOKEN_GTEQUAL:
      stack[sp - 2].value = u ? (x >= y) : (a >= b);
      stack[sp - 2].isunsigned = 0;
      sp -= 2;
      break;
    case SWIG_TOKEN_NOT:
      stack[sp - 1].value = ~b;
      stack[sp - 1].isunsigned = ub;
      sp--;
      break;
    case SWIG_TOKEN_LNOT:
      stack[sp - 1].value = !b;
      stack[sp - 1].isunsigned = 0;
      sp--;
      break;
    case OP_UMINUS:
      stack[sp - 1].value = (long) (0UL - y);
      stack[sp - 1].isunsigned = ub;
      sp--;
      break;
    case OP_UPLUS:
      stack[sp - 1].value = b;
      stack[sp - 1].isunsigned = ub;
      sp--;
      break;
    case SWIG_TOKEN_SLASH:
      if (b != 0) {
        /* The least signed number over -1 is beyond the greatest, and stops the program on some machines. */
        stack[sp - 2].value = u ? (long) (x / y) : (b == -1) ? (long) (0UL - x) : a / b;
        stack[sp - 2].isunsigned = u;
        sp -= 2;
      } else if (unevaluated) {		/* swig4ada. */
        stack[sp - 2].value = 0;
        stack[sp - 2].isunsigned = u;
        sp -= 2;
      } else {
        errmsg = "Division by zero in expression";
        return 0;
      }
      break;
    case SWIG_TOKEN_PERCENT:
      if (b != 0) {
        stack[sp - 2].value = u ? (long) (x % y) : (b == -1) ? 0 : a % b;
        stack[sp - 2].isunsigned = u;
        sp -= 2;
      } else if (unevaluated) {		/* swig4ada. */
        stack[sp - 2].value = 0;
        stack[sp - 2].isunsigned = u;
        sp -= 2;
      } else {
        errmsg = "Modulo by zero in expression";
        return 0;
      }
      break;
    case SWIG_TOKEN_LSHIFT:
      stack[sp - 2].value = shifted(a, b, ua, 1, ub);	/* Which is of the type of what is shifted. */
      stack[sp - 2].isunsigned = ua;
      sp -= 2;
      break;
    case SWIG_TOKEN_RSHIFT:
      stack[sp - 2].value = shifted(a, b, ua, 0, ub);
      stack[sp - 2].isunsigned = ua;
      sp -= 2;
      break;
    default:
      errmsg = "Syntax error: bad operator";
      return 0;
    }
  }
  stack[sp].op = EXPR_VALUE;
  stack[sp].svalue = 0; /* ensure it's not a string! */
  return 1;
}

/* -----------------------------------------------------------------------------
 * Preprocessor_expr_init()
 *
 * Initialize the expression evaluator
 * ----------------------------------------------------------------------------- */

void Preprocessor_expr_init(void) {
  if (!expr_init)
    init_precedence();
  if (!scan)
    scan = NewScanner();
}

void Preprocessor_expr_delete(void) {
  DelScanner(scan);
}

/* -----------------------------------------------------------------------------
 * Tokenizer
 * ----------------------------------------------------------------------------- */

static int expr_token(Scanner *s) {
  int t;
  while (1) {
    t = Scanner_token(s);
    if (!((t == SWIG_TOKEN_BACKSLASH) || (t == SWIG_TOKEN_ENDLINE) || (t == SWIG_TOKEN_COMMENT)))
      break;
  }
  return t;
}

/* swig4ada: a conditional ('#if defined __cplusplus ? __cplusplus >= 201402L : defined __USE_ISOC11', of the C
 * library's <features.h>), which upstream refuses, with warning 202, so that the '#if' is false.
 *
 * The '?' is kept on the stack above its condition, as a bracket is, while the second operand is read (EXPR_COND).
 * The ':' takes its place, and holds that operand while the third is read (EXPR_ELSE). The three are made one value
 * where the third ends: at a ')', at the ':' of a conditional which this one is the second operand of, and at the
 * end. Each operator of two operands binds more tightly, so it is done ahead of the '?' and is left on the stack
 * after it; and a conditional which follows a ':' is the third operand of the one before it.
 *
 * The value is that of the operand which the condition chooses, and is unsigned where either operand is, as C
 * converts the two to one type ('(1 ? -1 : 0U) > 0' holds).
 */
static void reduce_conditional(void) {
  int holds, isunsigned;
  exprval chosen;
  assert(sp > 1);
  assert(stack[sp - 1].op == EXPR_ELSE);
  holds = stack[sp - 2].value != 0;
  isunsigned = stack[sp - 1].isunsigned || stack[sp].isunsigned;
  chosen = holds ? stack[sp - 1] : stack[sp];
  if (holds)
    unevaluated--;		/* The third operand, which was not worked out, is read. */
  stack[sp - 2].value = chosen.value;
  stack[sp - 2].svalue = chosen.svalue;
  stack[sp - 2].isunsigned = chosen.svalue ? 0 : isunsigned;
  stack[sp - 2].op = EXPR_VALUE;
  sp -= 2;
}

/* swig4ada: does each operator, and each conditional whose three operands are read, which is on the stack above
 * the bracket or the '?' that is open. Returns 0 on failure, 1 on success. */
/* swig4ada: a binary operator has been put on the stack, at 'sp', above its first operand. Where it is a '&&' whose
 * first operand is zero, or a '||' whose first is not, its second is one which C does not work out. */
static void note_what_is_skipped(void) {
  long op_token = stack[sp].value;
  int first_is_a_number = (sp > 0) && (stack[sp - 1].op == EXPR_VALUE) && !stack[sp - 1].svalue;

  stack[sp].skips =    first_is_a_number
		    && (   (op_token == SWIG_TOKEN_LAND && stack[sp - 1].value == 0)
			|| (op_token == SWIG_TOKEN_LOR  && stack[sp - 1].value != 0));
  if (stack[sp].skips)
    unevaluated++;
}

static int reduce_what_is_open(void) {
  while (sp > 0) {
    if (stack[sp - 1].op == EXPR_OP) {
      if (!reduce_op())
        return 0;
    } else if (stack[sp - 1].op == EXPR_ELSE) {
      reduce_conditional();
    } else {
      break;
    }
  }
  return 1;
}

/* -----------------------------------------------------------------------------
 * Preprocessor_expr()
 *
 * Evaluates an arithmetic expression.  Returns the result and sets an error code.
 * ----------------------------------------------------------------------------- */

/* swig4ada: the value which C gives a character constant in a conditional ('#if 'A' == 65', by which a header asks
 * what the characters of the machine are). Upstream refuses it, with warning 202, so that the '#if' is false.
 *
 * The scanner hands on what stands between the quotes, with each escape made the byte which it stands for, and a
 * character beyond the plain ones as its bytes of UTF-8, or as a universal character name which it has left as it
 * is written ('\U0001F600').
 *
 * A plain constant of one character is a 'char': negative where its byte is beyond 127 and a 'char' has a sign, and
 * unsigned where it has none, as GCC has it. One of several characters is an 'int' of its last four bytes. One with
 * a prefix is the number of its character, the last where it has several: a 'wchar_t' after 'L', and unsigned after
 * 'u', 'U' and 'u8', of 16, 32 and 8 bits. The 'char' and the 'wchar_t' are those of the compiler which built the
 * tool.
 */
static long value_of_a_character(String *text, const char *prefix, int *isunsigned) {
  const unsigned char *bytes = (const unsigned char *) Char(text);
  int length = Len(text);
  unsigned long number = 0;
  int i = 0;

  if (!prefix || !*prefix) {
    if (length == 1) {
      *isunsigned = ((char) -1 > 0);
      return (long) (char) bytes[0];
    }
    for (i = (length > 4) ? length - 4 : 0; i < length; i++)
      number = (number << 8) | bytes[i];
    *isunsigned = 0;
    return (long) (int) (unsigned int) number;
  }

  while (i < length) {
    int count = (bytes[i] >= 0xF0) ? 4 : (bytes[i] >= 0xE0) ? 3 : (bytes[i] >= 0xC0) ? 2 : 1;
    int digits = (bytes[i] == '\\' && i + 1 < length) ? ((bytes[i + 1] == 'U') ? 8 : (bytes[i + 1] == 'u') ? 4 : 0) : 0;
    int whole = (count > 1) && (bytes[i] < 0xF8) && (i + count <= length);
    int named = (digits > 0) && (i + 2 + digits <= length);
    int k;

    for (k = 1; whole && k < count; k++)
      whole = (bytes[i + k] & 0xC0) == 0x80;
    for (k = 0; named && k < digits; k++)
      named = isxdigit(bytes[i + 2 + k]) != 0;

    if (whole) {			/* The bytes of UTF-8 of one character. */
      number = bytes[i] & (0xFFu >> (count + 1));
      for (k = 1; k < count; k++)
	number = (number << 6) | (bytes[i + k] & 0x3Fu);
      i += count;
    } else if (named) {			/* A universal character name. */
      char the_digits[9];
      memcpy(the_digits, bytes + i + 2, (size_t) digits);
      the_digits[digits] = 0;
      number = strtoul(the_digits, 0, 16);
      i += 2 + digits;
    } else {				/* A byte, as an escape of a number gives. */
      number = bytes[i];
      i++;
    }
  }

  if (strcmp(prefix, "L") == 0) {
    *isunsigned = ((wchar_t) -1 > 0);
    return (long) (wchar_t) number;
  }
  *isunsigned = 1;
  if (strcmp(prefix, "u") == 0)
    return (long) (number & 0xFFFFul);
  if (strcmp(prefix, "u8") == 0)
    return (long) (number & 0xFFul);
  return (long) (number & 0xFFFFFFFFul);
}

int Preprocessor_expr(DOH *s, int *error) {
  int token = 0;
  int op = 0;

  sp = 0;
  unevaluated = 0;	/* swig4ada. */
  assert(s);
  assert(scan);

  Seek(s, 0, SEEK_SET);
  /* Printf(stdout,"evaluating : '%s'\n", s); */
  *error = 0;
  Scanner_clear(scan);
  Scanner_push(scan, s);

  /* Put initial state onto the stack */
  stack[sp].op = EXPR_TOP;

  while (1) {
    /* Look at the top of the stack */
    switch (stack[sp].op) {
    case EXPR_TOP:
      /* EXPR_TOP is a place-holder which can only appear on the top of the
       * stack.  We can reduce it to any expression - a number, a string, an
       * unary operator, or another expression enclosed in parentheses.
       */
      token = expr_token(scan);
      if (!token) {
        errmsg = "Expected an expression";
        *error = 1;
        return 0;
      }
      if (token == SWIG_TOKEN_BOOL) {
        /* A boolean value.  Reduce EXPR_TOP to an EXPR_VALUE */
        String *cc = Scanner_text(scan);
        if (Strcmp(cc, "true") == 0) {
          stack[sp].value = (long)1;
        } else {
          stack[sp].value = (long)0;
        }
        stack[sp].svalue = 0;
        stack[sp].isunsigned = 0;	/* swig4ada. */
        stack[sp].op = EXPR_VALUE;
      } else if ((token == SWIG_TOKEN_INT) || (token == SWIG_TOKEN_UINT) || (token == SWIG_TOKEN_LONG) || (token == SWIG_TOKEN_ULONG)
		 || (token == SWIG_TOKEN_LONGLONG) || (token == SWIG_TOKEN_ULONGLONG)) {
        /* A number.  Reduce EXPR_TOP to an EXPR_VALUE */
        /* swig4ada: one which is a 'long long' too ('#if LLONG_MAX > 2147483647LL'), which upstream takes for a syntax
           error, so that the conditional is false, with warning 202. */
        char *c = Char(Scanner_text(scan));
        /* swig4ada: the number is read unsigned, so that one beyond the greatest signed number keeps its bits, and
           is unsigned where its suffix says so or where it is such a number. Upstream reads it signed, and takes
           one which is beyond the greatest for that one. */
        unsigned long number;
        if (c[0] == '0' && (c[1] == 'b' || c[1] == 'B')) {
          /* strtol() doesn't handle binary constants */
          number = strtoul(c + 2, 0, 2);
        } else {
          number = strtoul(c, 0, 0);
        }
        stack[sp].value = (long) number;
        stack[sp].isunsigned = (token == SWIG_TOKEN_UINT) || (token == SWIG_TOKEN_ULONG) || (token == SWIG_TOKEN_ULONGLONG)
			       || (number > (unsigned long) LONG_MAX);
        stack[sp].svalue = 0;
        stack[sp].op = EXPR_VALUE;
      } else if ((token == SWIG_TOKEN_MINUS) || (token == SWIG_TOKEN_PLUS) || (token == SWIG_TOKEN_LNOT) || (token == SWIG_TOKEN_NOT)) {
        if (token == SWIG_TOKEN_MINUS)
          token = OP_UMINUS;
        else if (token == SWIG_TOKEN_PLUS)
          token = OP_UPLUS;
        stack[sp].value = token;
        stack[sp].op = EXPR_OP;
        sp++;
        stack[sp].op = EXPR_TOP;
      } else if (token == SWIG_TOKEN_LPAREN) {
        stack[sp].op = EXPR_GROUP;
        sp++;
        stack[sp].op = EXPR_TOP;
      } else if (token == SWIG_TOKEN_ENDLINE) {
      } else if ((token == SWIG_TOKEN_CHAR) || (token == SWIG_TOKEN_WCHAR)) {
        /* swig4ada: a character constant ('value_of_a_character'), which upstream takes for a syntax error. */
        stack[sp].value = value_of_a_character(Scanner_text(scan), (token == SWIG_TOKEN_WCHAR) ? Scanner_char_prefix(scan) : 0,
					       &stack[sp].isunsigned);
        stack[sp].svalue = 0;
        stack[sp].op = EXPR_VALUE;
      } else if (token == SWIG_TOKEN_STRING) {
        stack[sp].svalue = NewString(Scanner_text(scan));
        stack[sp].isunsigned = 0;	/* swig4ada. */
        stack[sp].op = EXPR_VALUE;
      } else if (token == SWIG_TOKEN_ID) {
        int next_token = expr_token(scan);
        if (next_token == SWIG_TOKEN_LPAREN) {
          /* This is a use of an unknown function-like macro so we emit a
           * warning.
           */
          errmsg = "Use of undefined function-like macro";
          *error = 1;
          return 0;
        }
        Scanner_pushtoken(scan, next_token, Scanner_text(scan));

        /* Defined macros have been expanded already so this is an unknown
         * macro, which gets treated as zero.
         */
        stack[sp].value = 0;
        stack[sp].svalue = 0;
        stack[sp].isunsigned = 0;	/* swig4ada. */
        stack[sp].op = EXPR_VALUE;
      } else if (token == SWIG_TOKEN_FLOAT || token == SWIG_TOKEN_DOUBLE || token == SWIG_TOKEN_LONGDOUBLE) {
        errmsg = "Floating point constant in preprocessor expression";
        *error = 1;
        return 0;
      } else
        goto syntax_error;
      break;
    case EXPR_VALUE:
      /* A value is on top of the stack.  We may reduce or evaluate depending
       * on what the next token is.
       */
      token = expr_token(scan);
      if (!token) {
        /* End of input. Might have to reduce if an operator is on stack */
        while (sp > 0) {
          if (stack[sp - 1].op == EXPR_OP) {
            if (!reduce_op())
              goto reduce_error;
          } else if (stack[sp - 1].op == EXPR_ELSE) {	/* swig4ada. */
            reduce_conditional();
          } else if (stack[sp - 1].op == EXPR_COND) {	/* swig4ada. */
            goto missing_colon;
          } else if (stack[sp - 1].op == EXPR_GROUP) {
            errmsg = "Missing \')\'";
            *error = 1;
            return 0;
          } else
            goto syntax_error;
        }
        /* swig4ada: a value which is not zero is given as one where the 'int' of the result would not hold it, and so
           would be zero: '#if 1L << 32' was false. */
        return (stack[sp].value != 0 && (int) stack[sp].value == 0) ? 1 : (int) stack[sp].value;
      }
      /* swig4ada: the scanner gives a '>>' as two '>' where a '<' stands ahead of it at its depth, as it must where
         two lists of template arguments end, and upstream then refuses the whole ('#if LEAST < MOST >> 1'), with
         warning 202. Two of them after a value are a shift: nothing else may follow a '>' there but an operand. */
      if (token == SWIG_TOKEN_GREATERTHAN) {
        int next_token = expr_token(scan);
        if (next_token == SWIG_TOKEN_GREATERTHAN) {
          token = SWIG_TOKEN_RSHIFT;
        } else {
          Scanner_pushtoken(scan, next_token, Scanner_text(scan));
        }
      }
      /* Token must be an operator */
      switch (token) {
      case SWIG_TOKEN_STAR:
      case SWIG_TOKEN_EQUALTO:
      case SWIG_TOKEN_NOTEQUAL:
      case SWIG_TOKEN_PLUS:
      case SWIG_TOKEN_MINUS:
      case SWIG_TOKEN_AND:
      case SWIG_TOKEN_LAND:
      case SWIG_TOKEN_OR:
      case SWIG_TOKEN_LOR:
      case SWIG_TOKEN_XOR:
      case SWIG_TOKEN_LESSTHAN:
      case SWIG_TOKEN_GREATERTHAN:
      case SWIG_TOKEN_LTEQUAL:
      case SWIG_TOKEN_GTEQUAL:
      case SWIG_TOKEN_SLASH:
      case SWIG_TOKEN_PERCENT:
      case SWIG_TOKEN_LSHIFT:
      case SWIG_TOKEN_RSHIFT:
        if ((sp == 0) || (stack[sp - 1].op == EXPR_GROUP)
            || (stack[sp - 1].op == EXPR_COND) || (stack[sp - 1].op == EXPR_ELSE)) {	/* swig4ada: the last two. */
          /* No possibility of reduce. Push operator and expression */
          sp++;
          stack[sp].op = EXPR_OP;
          stack[sp].value = token;
          note_what_is_skipped();	/* swig4ada. */
          sp++;
          stack[sp].op = EXPR_TOP;
        } else {
          if (stack[sp - 1].op != EXPR_OP)
            goto syntax_error_expected_operator;
          op = stack[sp - 1].value; /* Previous operator */

          /* Now, depending on the precedence relationship between the last operator and the current
             we will reduce or push */

          /* swig4ada: each operator on the stack which binds as tightly as this one, or more, is reduced, and
             not the last of them alone. Upstream reduces one: of '1 + 2 * 3 == 8' the '*' is reduced when the
             '==' is met and the '+' is left, so that the whole is '1 + (6 == 8)', which is true; and a sign is
             reduced and the comparison ahead of it is not, so that 'SHRT_MIN == -32768 && SHRT_MAX == 32767'
             (of libpng's 'pngconf.h') is 'SHRT_MIN == -(32768 && ...)', which is false. */
          while ((sp > 0) && (stack[sp - 1].op == EXPR_OP)) {
            op = stack[sp - 1].value; /* Previous operator */
            if (prec[op] > prec[token])
              break;
            /* Reduce the previous operator */
            if (!reduce_op())
              goto reduce_error;
          }
          sp++;
          stack[sp].op = EXPR_OP;
          stack[sp].value = token;
          note_what_is_skipped();	/* swig4ada. */
          sp++;
          stack[sp].op = EXPR_TOP;
        }
        break;
      case SWIG_TOKEN_RPAREN:
        if (sp == 0)
          goto extra_rparen;

        /* Might have to reduce operators first */
        /* swig4ada: and conditionals ('reduce_what_is_open'). */
        if (!reduce_what_is_open())
          goto reduce_error;
        if ((sp > 0) && (stack[sp - 1].op == EXPR_COND))
          goto missing_colon;
        if ((sp == 0) || (stack[sp - 1].op != EXPR_GROUP))
          goto extra_rparen;
        stack[sp - 1].op = EXPR_VALUE;
        stack[sp - 1].value = stack[sp].value;
        stack[sp - 1].svalue = stack[sp].svalue;
        stack[sp - 1].isunsigned = stack[sp].isunsigned;	/* swig4ada. */
        sp--;
        break;
      case SWIG_TOKEN_QUESTION:
        /* swig4ada: the condition of a conditional is read ('reduce_conditional'). Each operator ahead of the '?'
           binds more tightly, and is done. Where the condition does not hold, the operand which follows is not
           worked out. */
        while ((sp > 0) && (stack[sp - 1].op == EXPR_OP)) {
          if (!reduce_op())
            goto reduce_error;
        }
        if (stack[sp].svalue)
          goto condition_is_a_string;
        if (stack[sp].value == 0)
          unevaluated++;
        sp++;
        stack[sp].op = EXPR_COND;
        sp++;
        stack[sp].op = EXPR_TOP;
        break;
      case SWIG_TOKEN_COLON:
        /* swig4ada: the second operand of a conditional is read. It is kept in the place of the '?', and where the
           condition holds, it is the third operand which is not worked out. */
        if (!reduce_what_is_open())
          goto reduce_error;
        if ((sp < 2) || (stack[sp - 1].op != EXPR_COND))
          goto colon_without_question;
        if (stack[sp - 2].value == 0)
          unevaluated--;
        else
          unevaluated++;
        stack[sp - 1] = stack[sp];
        stack[sp - 1].op = EXPR_ELSE;
        stack[sp].op = EXPR_TOP;
        break;
      case SWIG_TOKEN_COMMA:
        /* swig4ada: the comma operator, which binds less tightly than every other: what stands ahead of it, back to
           a bracket or to the '?' of a conditional, is worked out and dropped, and what follows it is the value.
           Upstream takes it for a syntax error, so that the conditional is false, with warning 202. GCC takes it,
           and says nothing of it unless it is asked to be pedantic. */
        if (!reduce_what_is_open())
          goto reduce_error;
        if (stack[sp].svalue)
          Delete(stack[sp].svalue);
        stack[sp].svalue = 0;
        stack[sp].op = EXPR_TOP;
        break;
      case SWIG_TOKEN_LTEQUALGT:
        goto spaceship_not_allowed;
      default:
        goto syntax_error_expected_operator;
        break;
      }
      break;

    default:
      Printf(stderr, "Internal error in expression evaluator.\n");
      Exit(EXIT_FAILURE);
    }
  }

syntax_error:
  errmsg = "Syntax error";
  *error = 1;
  return 0;

syntax_error_expected_operator:
  errmsg = "Syntax error: expected operator";
  *error = 1;
  return 0;

reduce_error:
  /*  errmsg has been set by reduce_op */
  *error = 1;
  return 0;

extra_rparen:
  errmsg = "Extra \')\'";
  *error = 1;
  return 0;

spaceship_not_allowed:
  errmsg = "Spaceship operator (<=>) not allowed in preprocessor expression";
  *error = 1;
  return 0;

missing_colon:			/* swig4ada: this and the two below. */
  errmsg = "Syntax error: '?' without ':'";
  *error = 1;
  return 0;

colon_without_question:
  errmsg = "Syntax error: ':' without '?'";
  *error = 1;
  return 0;

condition_is_a_string:
  errmsg = "Syntax error: the condition of '?:' is a string";
  *error = 1;
  return 0;
}

/* -----------------------------------------------------------------------------
 * Preprocessor_expr_error()
 *
 * Return error message set by the evaluator (if any)
 * ----------------------------------------------------------------------------- */

const char *Preprocessor_expr_error(void) {
  return errmsg;
}
