with
     standard_arrays.shape,
     interfaces.C;

package Boxes
--
-- A class which is declared in Ada, and derived from a class of C++ which has a member that is a 'std::array'.
--
is
   use standard_arrays,
       interfaces.C;

   type Item is new shape.Item with null record;

   overriding
   function area (Self : access Item) return double;

   pragma Convention (CPP, area);

end Boxes;
