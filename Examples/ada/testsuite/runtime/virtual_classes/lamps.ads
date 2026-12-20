with
     virtual_classes.Hooded,
     virtual_classes.Shaded,
     virtual_classes.Smoky,
     virtual_classes.Flame,
     interfaces.C;

package Lamps
--
-- Lanterns whose classes are declared in Ada, below three which override a function that their packages do not show.
--
is
   use virtual_classes,
       interfaces.C;

   type Item is new Hooded.Item with null record;      -- Its 'glow' overrides one which is ignored.

   overriding
   function glow (Self : access Item) return int;

   pragma Convention (CPP, glow);


   type Plain is new Hooded.Item with null record;     -- It overrides nothing.


   type Bright is new Shaded.Item with null record;    -- Its 'glow' overrides a private one.

   overriding
   function glow (Self : access Bright) return int;

   pragma Convention (CPP, glow);


   type Sooty is new Smoky.Item with null record;      -- Its 'lit' calls that of its parent, which is not bound as it returns a class which is not known.

   overriding
   function lit (Self : access Sooty) return Flame.Pointer;

   pragma Convention (CPP, lit);


   Count : Natural := 0;                               -- Of the calls of that 'lit'.

end Lamps;
