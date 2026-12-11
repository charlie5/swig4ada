with
     constants.Far_seer;


package Seers
--
--  A type which is declared in Ada and derived from a class of C++, whose virtual functions take and return an
--  enumeration of eight bytes, and a function which is given to C++.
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

end Seers;
