with
     moves.Freight,
     interfaces.C;

package Freights
--
--  A type which is declared in Ada and derived from an abstract class of C++ whose move constructor stands ahead of
--  its copy constructor. It is at library level, as C++ calls its function.
--
is
   use moves,
       interfaces.C;

   type Item is new Freight.item with null record;

   overriding
   function load (Self : access Item) return int;     -- Its weight, and 100 more.

   pragma Convention (CPP, load);

end Freights;
