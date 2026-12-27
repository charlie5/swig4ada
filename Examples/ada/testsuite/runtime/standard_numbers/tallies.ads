with
     standard_numbers.counter,
     standard_numbers.Passage,
     swig,
     interfaces.C;

package Tallies
--
--  A type which is declared in Ada and derived from a class of C++, whose virtual functions take and return numbers
--  that the class names in the namespace 'std', and a function which is given to C++.
--
is
   use standard_numbers,
       interfaces;

   type Item is new counter.Item with
      record
         Calls : Natural := 0;
      end record;

   overriding
   function scaled (Self : access Item;
                    by   : in     C.size_t) return C.size_t;

   overriding
   function placed (Self   : access Item;
                    from   : in     Integer_64;
                    the_at : in     swig.intptr_t) return Integer_64;

   pragma Convention (CPP, scaled);
   pragma Convention (CPP, placed);


   function tripled (n : in C.size_t) return C.size_t;

   pragma Convention (C, tripled);


   --  A type which is derived from a class whose virtual function takes and returns the number which a string names
   --  within itself ('std::string::size_type', by the alias of the class), and a function of that number which is
   --  given to C++.
   --
   type Clip is new Passage.Item with
      record
         Calls : Natural := 0;
      end record;

   overriding
   function clipped (Self : access Clip;
                     most : in     C.size_t) return C.size_t;

   pragma Convention (CPP, clipped);


   function two_on (place : in C.size_t) return C.size_t;

   pragma Convention (C, two_on);

end Tallies;
