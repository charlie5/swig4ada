/* What a class of C++ adds to the members of a structure of C: a base, which is a member of the record by the name
   of its class, an enumeration of a class and one with a type, the characters of C++, a class within a class, a
   union with no name, classes which Ada does not make, to which a member points, and pointers to the members of a
   class. */

namespace geo
{
   enum class Axis : unsigned char { X, Y, Z };

   struct Base     { int id;  char tag; };
   struct Derived  : Base { short extra; };
   struct Twice    : Base { Derived inside;  Axis axis; };

   struct Kinds
   {
      enum Kind { none = -3, some = 7 };

      Kind      kind;
      Axis      axis;
      bool      set;
      char16_t  c16;
      char32_t  c32;
      float     ratio;
      Base      many [2][2];
      union     { int whole;  double part; };
      struct    { int first;  int second; } pair;
   };

   struct Lone     { Kinds::Kind kind; };
   struct Outer    { struct In { struct Most { Axis axis;  union { char small;  long large; } either; } most; } in;  Lone lone; };

   struct Virtual  { virtual ~Virtual ();  int value; };
   struct Guarded  { Guarded (const Guarded &);  ~Guarded ();  int value; };
   struct Pointing { Base base;  Base *plain;  Virtual *made;  Guarded *kept; };
   struct Empty    { };
   struct Reaching { int Base::*where;  void (Virtual::*how) ();  Base base; };
}

geo::Derived  *derived_of  ();
geo::Twice    *twice_of    ();
geo::Kinds    *kinds_of    ();
geo::Outer    *outer_of    ();
geo::Pointing *pointing_of ();
geo::Empty    *empty_of    ();
geo::Reaching *reaching_of ();
