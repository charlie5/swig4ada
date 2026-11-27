with
     virtual_classes.Ring,
     interfaces.C;

package Seals
--
-- A ring whose class is declared in Ada, and derived from a C++ class which has functions that take an object of
-- the class by value: its overrides are in the places which C++ calls.
--
is
   use virtual_classes,
       interfaces.C;

   type Item is new Ring.Item with null record;

   overriding
   function joined (Self : access Item;   other : in Ring.Item'Class) return int;

   overriding
   function last   (Self : access Item) return int;

   pragma Convention (CPP, joined);
   pragma Convention (CPP, last);

end Seals;
