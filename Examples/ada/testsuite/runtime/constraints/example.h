/* The constraints of the members of an instance of a class template, which C++ weighs for each instance: a member whose
   constraint does not hold is none of that instance. */

#include <type_traits>

namespace links
{
   enum mode { normal_link, safe_link, auto_unlink };

   template <class T> concept small = sizeof (T) <= 4;

   template <mode Mode>
   struct Hook
   {
      static const int width = 3;

      /* Two default constructors and two destructors of opposite constraints (boost intrusive's generic_hook.hpp): the tool
         keeps the first of each, with warning 302, and an instance in which its constraint does not hold takes the other. */
      Hook () noexcept requires (Mode != normal_link) : kept (2) { }
      Hook () requires (Mode == normal_link) = default;
      ~Hook () requires (Mode != normal_link)   { kept = 0; }
      ~Hook () requires (Mode == normal_link) = default;

      /* Two copy constructors of opposite constraints, of which the one of 'normal_Hook' is trivial: it is passed in registers,
         as G++ counts the other in no instance. */
      Hook (const Hook & other) noexcept requires (Mode != normal_link) : kept (other.kept + 1) { }
      Hook (const Hook &) requires (Mode == normal_link) = default;

      /* A constructor which one instance alone declares: in the others it is none. */
      Hook (int k) requires (Mode == safe_link) : kept (k) { }

      /* Members which some instances alone have: by a comparison, '||', '&&', a static member and 'sizeof'. */
      int only_safe () const requires (Mode == safe_link)                         { return 100 + kept; }
      int linked    () const requires (Mode == safe_link || Mode == auto_unlink)  { return 200 + kept; }
      int both      () const requires (Mode != normal_link && width == 3)         { return 300 + kept; }
      int sized     () const requires (sizeof (int) == 4 && Mode != auto_unlink)  { return 400 + kept; }

      /* Constraints which the tool does not work out, which are kept: C++ holds each for every instance. */
      int by_concept () const requires small<int>                                 { return 500 + kept; }
      int by_trait   () const requires (std::is_integral_v<int>)                  { return 600 + kept; }

      int kept = 1;
      int value () const   { return kept * 10 + (int) Mode; }
   };

   /* Instances which are given by value, and copied by the constructor of each. */
   inline int by_value_normal (Hook<normal_link> h)   { return h.value (); }
   inline int by_value_safe   (Hook<safe_link> h)     { return h.value (); }

   /* A copy constructor alone, whose constraint does not hold in 'normal_Lone': that instance can be neither copied nor moved,
      and G++ passes it in registers all the same, as the constructor is not eligible. The tool leaves it to C++ to make. */
   template <mode Mode>
   struct Lone
   {
      Lone () = default;
      Lone (const Lone & other) requires (Mode != normal_link) : kept (other.kept + 1) { }

      int kept = 1;
      int value () const   { return kept * 10 + (int) Mode; }
   };

   inline int            by_reference_lone (const Lone<normal_link> & l)   { return l.value (); }
   inline int            by_value_lone     (Lone<normal_link> l)           { return l.value (); }     /* Which no object can be given. */
   inline int            by_value_safe_lone (Lone<safe_link> l)            { return l.value (); }
   inline Lone<normal_link> made_lone ()                                   { return Lone<normal_link> (); }     /* No copy: a prvalue. */
}
