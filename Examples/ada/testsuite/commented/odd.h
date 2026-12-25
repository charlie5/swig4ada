//
//  Comments which Doxygen reads, where SWIG's grammar has no rule for one, and beside them those which it takes.
//
//  A header is not refused for such a comment: the one which stands where none is taken is passed over, as a plain
//  comment is, and each declaration is bound as it is without the option.
//

/** Places, the last of which the tool is not shown. */
enum Place
{
  Near,     ///< at hand
  Far,      ///< out of reach
  /** One which is hidden, and whose remark has no literal. */
#ifndef SWIG
  Nowhere
#endif
};

int both,        ///< the first of two
    of_them;     ///< the second of two

struct Opened {  ///< A remark after the brace of a structure.
  int first;     ///< its first member
  int left, /**< A remark between two names. */ right; /**< of the right one */
  /** A remark at the end of a structure. */
};

/// Takes nothing.
void none ( /** A remark where no parameter is. */ );

int valued /**< A remark ahead of a value. */ = 3;

typedef struct /** A remark ahead of a tag. */ Tagged { int tag; } Tagged_t;

int after_all () /**< A remark after a declarator. */;

template <class T /**< A remark of a parameter of a template. */> class Box { public: T held; };

class Marked
{
public:          ///< A remark after an access specifier.
  int shown;     ///< the member which is shown
};

/**
 * Scales a number.
 * \return the number, scaled
 */
int scale (int number /**< what is scaled */,
           int by     /**< by how much */
           /** A remark after the last parameter. */);

namespace yard
{
  /// The gates of the yard.
  int gates;
  /** A remark at the end of a namespace. */
}

/** A remark at the end of the file. */
