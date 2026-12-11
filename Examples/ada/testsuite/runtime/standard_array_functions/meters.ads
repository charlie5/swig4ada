with
     standard_array_functions.gauge.Director,
     swig.Pointers,
     interfaces.C;

package Meters
--
--  A type which is declared in Ada and derived from the director of a class of C++, whose virtual functions take
--  and return 'std::array's, and a function which is given to C++.
--
is
   use standard_array_functions,
       interfaces.C;

   type Item is new gauge.Director.Item with
      record
         Calls : Natural := 0;
      end record;

   overriding
   function  weigh  (Self   : access Item;
                     parts  : in     swig.Pointers.double_Pointer) return double;     -- Which Ada calls through the vtable of the class.
   overriding
   function  scale  (Self   : access Item;
                     by     : in     swig.Pointers.double_Pointer) return double;     -- Which takes its 'std::array' by value,
   overriding
   procedure bounds (Self   : in out Item;
                     Result : in     swig.Pointers.double_Pointer);                   -- and which returns one by value.

   pragma Convention (CPP, weigh);
   pragma Convention (CPP, scale);
   pragma Convention (CPP, bounds);


   function smallest (the_of : in swig.Pointers.double_Pointer) return double;        -- Of three.

   pragma Convention (C, smallest);

end Meters;
