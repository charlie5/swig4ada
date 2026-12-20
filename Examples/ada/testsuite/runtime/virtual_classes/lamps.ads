with
     virtual_classes.Hooded,
     virtual_classes.Shaded,
     interfaces.C;

package Lamps
--
-- Lanterns whose classes are declared in Ada, below two which override a function that their packages do not show.
--
is
   use virtual_classes,
       interfaces.C;

   type Item is new Hooded.Item with null record;      -- Its 'glow' calls that of its parent.

   overriding
   function glow (Self : access Item) return int;

   pragma Convention (CPP, glow);


   type Plain is new Hooded.Item with null record;     -- It overrides nothing.


   type Bright is new Shaded.Item with null record;    -- Its 'glow' overrides a private one.

   overriding
   function glow (Self : access Bright) return int;

   pragma Convention (CPP, glow);

end Lamps;
