with
     pure_places.Twins,
     swig.Pointers,
     interfaces.C;

package Of_Twins
--
--  A type which is derived from a class with a pure function whose place is held, and defines each function which
--  it is shown: the compiler must refuse it, as nothing defines the one which is held.
--
is
   use pure_places,
       interfaces.C;

   type Item is new Twins.Item with null record;

   overriding
   function pool (Self : access Item) return swig.Pointers.int_Pointer;
   pragma Convention (CPP, pool);

   overriding
   function size (Self : access Item) return int;
   pragma Convention (CPP, size);

end Of_Twins;
