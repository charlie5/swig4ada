with
     virtual_classes.Tuned,
     interfaces.C;

package Tunings
--
-- A tuning whose class is declared in Ada. It defines the pure function of its C++ class, whose name is that of
-- another but for its case, by the name which the binding gives it.
--
is
   use virtual_classes,
       interfaces.C;

   type Item is new Tuned.Item with null record;

   overriding
   function the_Pitch (Self : access Item) return int;

   pragma Convention (CPP, the_Pitch);

end Tunings;
