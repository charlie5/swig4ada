with
     constants.Far_seer,
     constants.Tagless_holder,
     constants.Pointers,

     interfaces.C;


package Seers
--
--  A type which is declared in Ada and derived from a class of C++, whose virtual functions take and return an
--  enumeration of eight bytes, and a function which is given to C++; and another, whose virtual function takes a
--  pointer and a reference to an enumeration which has no tag, with a function which C++ calls with them.
--
is
   use constants;

   type Item is new Far_seer.Item with
      record
         Calls : Natural := 0;
      end record;

   overriding
   function seen   (Self  : access Item;
                    given : in     By_int64) return By_int64;

   overriding
   function seen_u (Self  : access Item;
                    given : in     By_uint64) return By_uint64;

   pragma Convention (CPP, seen);
   pragma Convention (CPP, seen_u);


   function other_far (given : in By_int64) return By_int64;

   pragma Convention (C, other_far);


   type Weigher is new Tagless_holder.Item with
      record
         Calls : Natural := 0;
      end record;

   overriding
   function weighed (Self : access Weigher;
                     list : in     Tagless_holder.Choice_Pointer;
                     by   : in     constants.Pointers.Near_Pointer) return interfaces.C.int;

   pragma Convention (CPP, weighed);


   function weigh (Each : in constants.Pointers.Tagless_Pointer;
                   By   : in Tagless_holder.Choice_Pointer) return interfaces.C.int;

   pragma Convention (C, weigh);

end Seers;
