with
     covariant_places.Veiled,
     covariant_places.Arena,
     covariant_places.Flare,
     covariant_places.Beam,
     covariant_places.Spot,
     interfaces.C;

package Lanterns
--
-- Lamps whose classes are declared in Ada, below classes with a function that has a place of its own for what it returns.
--
-- Such a function is two functions of one name to Ada, which differ in what they return: the one which the class
-- declares, and the one which it has from its parent, each with a place among the virtual functions. C++ calls a lamp by
-- either, as the class is by which it knows the lamp, so a type of Ada overrides both.
--
is
   use covariant_places,
       interfaces.C;

   type Bright is new Veiled.Item with null record;     -- It overrides both, and the function which is declared after them.

   overriding
   function lit  (Self : access Bright) return Flare.Pointer;
   overriding
   function lit  (Self : access Bright) return Beam.Pointer;
   overriding
   function veil (Self : access Bright) return int;

   pragma Convention (CPP, lit);
   pragma Convention (CPP, veil);


   type Half is new Veiled.Item with null record;       -- It overrides the one which 'Shade' declares alone.

   overriding
   function lit (Self : access Half) return Beam.Pointer;

   pragma Convention (CPP, lit);


   type Staged is new Arena.Item with null record;      -- It overrides the three which 'Arena' has.

   overriding
   function lit   (Self : access Staged) return Flare.Pointer;
   overriding
   function lit   (Self : access Staged) return Beam.Pointer;
   overriding
   function lit   (Self : access Staged) return Spot.Pointer;
   overriding
   function seats (Self : access Staged) return int;

   pragma Convention (CPP, lit);
   pragma Convention (CPP, seats);


   --  How often each function of these types was called, by what it returns.
   --
   as_Flare,
   as_Beam,
   as_Spot  : Natural := 0;

end Lanterns;
