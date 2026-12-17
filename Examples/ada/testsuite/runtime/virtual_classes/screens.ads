with
     virtual_classes.Riddled,
     interfaces.C;

package Screens
--
-- A type which is declared in Ada, and derived from a C++ class which overrides, with no 'virtual', a virtual function
-- of a base class that the interface file ignores: it overrides that function in turn.
--
is
   use virtual_classes,
       interfaces.C;

   type Item is new Riddled.Item with null record;

   overriding
   function sift (Self : access Item) return int;

   pragma Convention (CPP, sift);

end Screens;
