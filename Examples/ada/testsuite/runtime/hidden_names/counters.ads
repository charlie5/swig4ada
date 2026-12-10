with
     hidden_names.reader,
     interfaces.C;

package Counters
--
-- A class which is declared in Ada, and derived from an abstract class of C++ whose name a function hides.
--
is
   use hidden_names,
       interfaces.C;

   type Item is new reader.Item with null record;

   overriding
   function next (Self : access Item) return int;

   pragma Convention (CPP, next);

end Counters;
