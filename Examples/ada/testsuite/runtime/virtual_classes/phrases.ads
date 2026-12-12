with
     virtual_classes.Spoken,
     virtual_classes.Summed,
     interfaces.C;

package Phrases
--
-- Classes which are declared in Ada, and derived from C++ classes which have a virtual operator that the interface
-- gives no name: each override is in the place which C++ calls, after the place which the operator holds.
--
is
   use virtual_classes,
       interfaces.C;

   type Item is new Spoken.Item with null record;

   overriding
   function last  (Self : access Item) return int;

   pragma Convention (CPP, last);


   type Sum is new Summed.Item with null record;

   overriding
   function extra (Self : access Sum) return int;

   pragma Convention (CPP, extra);

end Phrases;
