with
     virtual_classes.Waged,
     interfaces.C;

package Wages
--
-- A wage whose class is declared in Ada. It overrides both of the functions of its C++ class whose names differ by
-- their case alone, each by the name which the binding gives it.
--
is
   use virtual_classes,
       interfaces.C;

   type Item is new Waged.Item with null record;

   overriding
   function pay     (Self : access Item) return int;

   overriding
   function the_Pay (Self : access Item) return int;

   pragma Convention (CPP, pay);
   pragma Convention (CPP, the_Pay);

end Wages;
