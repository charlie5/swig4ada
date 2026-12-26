/* Copyright (c) 2026, whoever made this sample.  All rights reserved: a notice which leads its
   file and stands against the first declaration of it, and is the comment of none. */
extern int first_of_all;

//
//  Plain comments, which Doxygen does not read ('-comments'), for './check_commented': what is expected of each is
//  in 'expected-plain-comments'. Nothing in one says what it is of, so its place does: a remark is of a declaration,
//  and a heading of none.
//

/* A plain heading, with a blank line on both sides. */

// A plain remark, of the speed:
// in knots.
//
// It is never below nothing.
extern int speed;

/*
** A plain remark, of the distance,
** with an edge of two asterisks.
*/
extern int distance;

/*---------------------------------------------------
 * A plain remark, of the depth, in a box.
 *--------------------------------------------------*/
extern int depth;

#define FIRST_CODE 1     /* A plain remark, of the first code. */
#define NEXT_CODE  2     // A plain remark, of the next code.
#define LAST_CODE  3
/* A plain remark, of the last code, below it. */

/* A plain remark, of the colours. */
enum Colour
{
  Red,       /* A plain remark: as blood. */
  Green,     // A plain remark: as grass.
  /* A plain remark: as the sky. */
  Blue
};

/* A plain remark, of the carton. */
struct Carton
{
  int width;      /* A plain remark: how wide. */
  /* A plain remark: how tall. */
  int height;
};   // A plain heading which names what is closed.

int measure (int what);
/*
     A plain remark, of measuring: below it,
   as zlib has each.
*/

int weigh (int what);     /* A plain remark, of weighing, */
/* which goes on below it. */

int gauge (int what);
/* A plain heading below the gauging: after its blank line stands a comment which Doxygen reads, so it is of none. */

/** Read by Doxygen, of sounding. */
int sound (int what);
// A plain heading below the sounding, which the mark of a group follows after its blank line: of none either.

//@{
/** Read by Doxygen, of plumbing. */
int plumb (int what);
//@}

extern int above_it;
/* A plain remark, of the one below it. */
extern int below_it;

/// Read by Doxygen, of the sum.
// A plain heading beside it, which gives way.
int sum_of (int a, int b);

/* A plain remark, ahead of the limit, */
extern int limit;     /* and after it. */

/* A plain remark, of what gives the notice of copyright of the sample. */
const char * notice ();

inline int one () { return 1; }     // A plain remark, of one.

inline int two ()
{
  return 2;
}     // A plain heading after a body of several lines.

/* A plain remark, of scaling. */
int scale_it (int number,     /* A plain remark, of what is scaled. */
              int by);        /* A plain remark, of by how much. */

int shift_it (int number,
              int by);        // A plain remark, of the shift.

int on_one_line (int a, int b);     // A plain remark, of the function on one line.

int unnamed (int *     /* A plain heading, of a parameter with no name. */,
             long      /* A plain heading, of another. */);

namespace shed
{
  // A plain remark, of the tools.
  extern int tools;
}     // A plain heading which names the namespace.

class Crate
{
public:
  // A plain remark, of the lid.
  int lid;

  /* A plain remark, of opening it. */
  void open () {}     // A plain remark after it too.

  //@{
  /*!
      @brief Read by Doxygen, of closing it: indented, where nothing after it is.
             And its second line.
   */
  void close ();
  //@}

  //@{
  /// Read by Doxygen, of filling it.
  int fill (int amount = 1);     // A plain remark after the filling.
  //@}
};

/* A plain heading: the parameters and the arguments of a template, ahead of which a comment is of no declaration. */

struct Seal { typedef int Value; };

template <typename Kind,
          // A plain heading, of a parameter of a template whose default is a type of a class.
          typename Held = typename Kind::Value,
          // A plain heading, of a parameter of a template which is a number.
          int count = 2>
struct Sealed { Held held [count]; };

template <typename T, T low, T high> struct Bounded { T held; };

typedef unsigned bound_t;

typedef Bounded<bound_t,
                // A plain heading, of an argument of a template which is a value.
                bound_t (0),
                // A plain heading, of another.
                bound_t (9)> bounded_t;

/** Read by Doxygen, of the first thing of the pen: it waits for it past the brace. */
namespace pen
{
  // A plain heading, which gives way to the comment that waits.
  int latch_of_it ();

  // A plain remark, of the next thing of the pen.
  int bolt_of_it ();
}

/**
 *    Read by Doxygen, of the height: indented more than what is below it.
 *      Its second line.
 */
extern int height_of_it;
/* A plain remark below the height. */

/* A plain heading at the end of the file. */
