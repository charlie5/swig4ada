#ifndef VARIABLE_LENGTHS_H
#define VARIABLE_LENGTHS_H

/* Parameters of C which are arrays of variable length, whose lengths name parameters ahead of them (2026-12-23;
   'parser-and-preprocessor-3.md', section 32). The wrapper declared an object of such a type, where the parameter is no name
   ('double (*arg3)[n]'), and did not compile, with nothing said. Each is a 'void *' to the wrapper, which C gives the function as
   the pointer which it takes, and an address to Ada. GCC's '-aux-info' ends on such a declaration, so the case is run without the
   check of its arguments. */

enum { n = 5 };     /* Which a parameter of its name hides. */

static double grid       (int m, int n, double a [m][n])             { return a [m - 1][n - 1]; }
static int    rows_of    (int n, int (*rows) [n])                    { return rows [1][n - 1]; }
static double cube       (int m, int n, int k, double c [m][n][k])   { return c [m - 1][n - 1][k - 1]; }
static int    with_more  (int n, int (*rows) [n + 1])                { return rows [0][n]; }
static int    through    (int n, int (**rows) [n])                   { return (*rows) [0][n - 1]; }

/* What is bound as it was: an array which is the parameter itself, whose length is none of its type (it is a pointer to its
   element), and one whose second length names no parameter. */

static int    lone       (int n, int a [n])                          { return a [n - 1]; }
static double fixed_last (int m, const double a [m][4])              { return a [m - 1][3]; }

/* What C99 has within the brackets of a parameter (2026-12-24; 'parser-and-preprocessor-3.md', section 37), each of which was a
   syntax error, which ends the run, in upstream too: a length which a prototype does not state ('[*]'), which is one of variable
   length, and 'static' and the qualifiers of the pointer, which the first length of a parameter may have. The prototypes are what
   the tool reads; the definitions, which state the lengths, are the compiler's alone. */
static int unstated       (int n, int (*rows) [*]);
static int unstated_first (int (*rows) [*], int n);
static int unstated_cube  (int n, int c [*][*][*]);
static int starred        (int n, const int a [const *]);
static int at_least       (const int a [static 3]);
static int qualified      (int n, const int a [restrict const static n]);
static int bare           (int n, int a [volatile]);

#ifndef SWIG
static int unstated       (int n, int (*rows) [n])                        { return rows [1][n - 1]; }
static int unstated_first (int (*rows) [4], int n)                        { return rows [1][n - 1]; }
static int unstated_cube  (int n, int c [n][n][n])                        { return c [n - 1][n - 1][n - 1]; }
static int starred        (int n, const int a [const n])                  { return a [n - 1]; }
static int at_least       (const int a [static 3])                        { return a [2]; }
static int qualified      (int n, const int a [restrict const static n])  { return a [n - 1]; }
static int bare           (int n, int a [volatile])                       { return a [n - 1]; }
#endif

/* Pointers to functions which take an array of variable length, as a parameter, through a typedef and as a variable
   (2026-12-24). The type of each is a pointer to a function which takes such a pointer, '[*]' to the wrapper, which declares
   one, and the address of its first element to Ada, as an array of a stated length is. Until then it was a 'void *' to the
   wrapper too, which is not the type of the parameter, and GCC 14 refused the call. */
typedef int (*row_function) (int m, int (*rows) [*]);

static int apply          (int n, int (*f) (int m, int (*rows) [m]), int (*rows) [n])   { return f (n, rows); }
static int apply_unstated (int n, int (*f) (int m, int (*rows) [*]), int (*rows) [n])   { return f (n, rows); }
static int apply_typed    (int n, row_function f, int (*rows) [n])                       { return f (n, rows); }
static int row_last       (int m, int (*rows) [m])                                       { return rows [1][m - 1]; }

int (*chosen) (int m, int (*rows) [m]) = row_last;

#endif
