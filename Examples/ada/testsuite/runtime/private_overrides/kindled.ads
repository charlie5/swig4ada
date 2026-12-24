with
     private_overrides.Shade,
     private_overrides.Stoked,
     private_overrides.Oven,
     private_overrides.Flare,
     private_overrides.Token,
     swig.Pointers,
     interfaces.C;

package Kindled
--
-- Lamps whose classes are declared in Ada, below classes which override by functions that are private.
--
is
   use private_overrides,
       interfaces.C;

   type Bright is new Shade.Item with null record;     -- Each function of it overrides a private one, and calls that of its parent.

   overriding
   function  glow (Self : access Bright)                           return int;
   overriding
   function  glow (Self : access Bright;   n : in int)             return int;
   overriding
   function  lit  (Self : access Bright)                           return Flare.Pointer;
   overriding
   function  take (Self : access Bright;   by_value     : in Token.Item;
                                           by_reference : in Token.Pointer;
                                           counted      : in swig.Pointers.int_Pointer) return int;
   overriding
   procedure trim (Self : in out Bright;   length : in swig.Pointers.int_Pointer);
   overriding
   function  dial  (Self : access Bright)                          return swig.Pointers.int_Pointer;
   overriding
   function  spark (Self : access Bright)                          return Flare.Pointer;
   overriding
   function  tint (Self : access Bright;   n : in int)             return int;
   overriding
   function  tone (Self : access Bright;   n : in int)             return int;

   pragma Convention (CPP, glow);
   pragma Convention (CPP, lit);
   pragma Convention (CPP, take);
   pragma Convention (CPP, trim);
   pragma Convention (CPP, dial);
   pragma Convention (CPP, spark);
   pragma Convention (CPP, tint);
   pragma Convention (CPP, tone);


   type Plain is new Shade.Item with null record;      -- It overrides nothing.


   type Banked is new Stoked.Item with null record;    -- Its 'warm' overrides the private definition of a pure function.

   overriding
   function warm (Self : access Banked) return int;

   pragma Convention (CPP, warm);


   type Fired is new Oven.Item with null record;       -- And one which a class that is abstract still defines, two classes above.

   overriding
   function warm (Self : access Fired) return int;

   pragma Convention (CPP, warm);


   Calls : Natural := 0;                               -- Of the functions of these types. One which is called once must not come to be called again.

end Kindled;
