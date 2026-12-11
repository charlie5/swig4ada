with
     standard_array_typedefs.gauge.Director,
     standard_array_typedefs.Pointers;

package Meters
--
--  A type which is declared in Ada and derived from the director of a class of C++, whose virtual functions take
--  and return a typedef of a 'std::array', and a function which is given to C++.
--
is
   use standard_array_typedefs;

   type Item is new gauge.Director.Item with
      record
         Calls : Natural := 0;
      end record;

   overriding
   function  weigh  (Self   : access Item;
                     parts  : in     triple) return real;                     -- Which takes its array by value,
   overriding
   procedure spread (Self   : in out Item;
                     by     : in     real;
                     Result : in     Pointers.triple_Pointer);                -- which returns one by value,
   overriding
   function  read   (Self   : access Item;
                     from   : in     Pointers.triple_Pointer) return real;    -- and which Ada calls through the vtable of the class.

   pragma Convention (CPP, weigh);
   pragma Convention (CPP, spread);
   pragma Convention (CPP, read);


   function smallest (the_of : in Pointers.triple_Pointer) return real;       -- Of three.

   pragma Convention (C, smallest);

end Meters;
