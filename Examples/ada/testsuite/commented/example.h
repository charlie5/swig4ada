//
//  Declarations of each kind which is given the comment of its header ('-doxygen'), for './check_commented': what
//  is expected of each is in 'expected-comments'. A comment which Doxygen does not read is one which is not kept.
//

#include <string>

/** The largest number of pets. */
#define MAX_PETS 16

/* A plain remark, of the least number. */
#define MIN_PETS 1

/// The name of the house.
#define HOUSE "Lace"


/**
 * The kind of a pet.
 *
 * It says what the pet does.
 */
enum Kind
{
  Cat,     ///< it purrs
  Dog,     /**< it barks */
  Fish     // A plain remark, of the fish.
};


/// Marks, of which two are one value.
enum Mark
{
  Unset = 0,     ///< nothing is marked
  None  = 0,     ///< another name of it
  Set   = 1      ///< something is marked
};


/** A count of things. */
typedef int Count;

/** What is called for each pet. */
typedef int (*Visitor) (int age);


//! The total so far.
extern int total;

/// The oldest which a pet may be.
const int oldest = 40;


/**
 * A pet of the house.
 */
struct Pet
{
  int   age;        ///< in years
  float weight;     // A plain remark, of the weight.

  /// What it is called.
  const char * name;

  /**
   * Makes it older.
   * \param years how many years
   * \return the new age
   */
  int grow (int years) { age += years;   return age; }
};


/**
 * Adds two numbers.
 *
 *     add (1, 2) = 3
 *
 * \param a the first
 * \param b the second
 * \return their sum
 */
inline int add (int a, int b) { return a + b; }


// A plain remark, of the difference.
inline int sub (int a /**< what is taken from */,
                int b /**< what is taken */) { return a - b; }


/// Greets by a name.
inline int greet (const char * name) { return name ? 1 : 0; }


/** A shape, which is drawn. */
class Shape
{
public:
  /** Makes a shape of no size. */
  Shape () : size (0) {}

  /** Makes a shape of a size.
   *  @param size how large
   */
  Shape (int size) : size (size) {}

  /// Ends the shape.
  virtual ~Shape () {}

  /// The area of the shape.
  virtual double area () const { return 0.0; }

  /// Moves it along.
  void move (int by) { size += by; }

  /// Moves it along and up.
  void move (int along, int up) { size += along + up; }

  /// How many shapes there are.
  static int count;

  /// Makes it none.
  static void clear () { count = 0; }

  int size;     ///< how large it is
};

int Shape::count = 0;


/// A round shape.
class Circle : public Shape
{
public:
  /// The area of the circle.
  virtual double area () const { return 3.0; }

  double radius;     ///< from its middle
};


#ifndef SWIG
class Hidden
{
public:
  int below;
};
#endif

/** A class whose base is not shown. */
class Veiled : public Hidden
{
public:
  /** Makes one of a depth. */
  Veiled (int depth) : depth (depth) {}

  int depth;     ///< how deep it is
};


namespace house
{
  /// The rooms of the house.
  extern int rooms;

  /// Counts the rooms.
  inline int count_rooms () { return rooms; }
}

int total        = 0;
int house::rooms = 0;
