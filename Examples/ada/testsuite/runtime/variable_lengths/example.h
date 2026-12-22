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

#endif
