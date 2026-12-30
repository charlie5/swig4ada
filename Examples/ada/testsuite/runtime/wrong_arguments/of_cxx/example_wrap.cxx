//  A wrapper which is written by hand, for './check_arguments' to find what differs from the spec beside it
//  ('wrong.ads'). Each function whose name has 'same' is as the spec has it, and each other is not: the launcher
//  requires the check to report those, and no other ('expected-report').

#include <string>

struct plain { int a;  int b; };                                                  // Passed as a structure of C is.
struct made  { made () {}  made (const made&) {}  ~made () {}  int a; };          // One which C++ constructs.
struct shape { virtual ~shape () {}  virtual int sides () = 0;  int a; };         // An abstract class.
struct round : shape { virtual int sides () { return 0; } };

extern "C" {

//  As the spec has them.

int     Ada_same_number     (int a)                        { return a; }
void   *Ada_same_address    (void *a)                      { return a; }
void    Ada_same_reference  (int &a, const plain &b)       { }
void    Ada_same_string     (std::string a)                { }
plain   Ada_same_plain      ()                             { return plain (); }
made    Ada_same_made       ()                             { return made (); }
void    Ada_same_quiet      (int a) noexcept               { }

void    ada_new_same_made_0 (made *self)                   { ::new (self) made (); }      // A constructor is given its place, and gives nothing.
void    ada_new_same_made_1 (made *self, int a, made *b)   { ::new (self) made (); }
void    ada_new_same_shape  (shape *self, int a)           { ::new (self) round (); }
void    ada_destruct_made   (made *self)                   { }


//  Otherwise than the spec has them.

void    Ada_number_as_address   (int *a)                   { }
void    Ada_number_as_reference (const int &a)             { }
void    Ada_number_as_string    (std::string a)            { }
void    Ada_address_as_number   (long a)                   { }
void    Ada_address_as_plain    (plain a)                  { }
long    Ada_result_a_number     ()                         { return 0; }
plain  *Ada_result_an_address   ()                         { return 0; }
void    Ada_result_none         ()                         { }
void    Ada_one_more            (int a, int b)             { }

void    ada_new_wrong_no_place  (long a)                   { }                        // Is not given the place.
plain   ada_new_wrong_plain     (short a)                  { return plain (); }       // Returns what C++ does not construct.
made   *ada_new_wrong_pointer   (char a)                   { return 0; }
void    ada_new_wrong_argument  (made *self, long a)       { }
void    ada_new_wrong_count     (made *self, int a, int b) { }
made    ada_new_wrong_returned  (unsigned a)               { return made (); }        // Returns the object, as the function of a constructor which '%extend' adds did until 2026-12-30.

}
