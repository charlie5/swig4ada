with
     pure_places.Runner,
     interfaces.C;

package Of_Runner
--
--  A type which is derived from a class with a pure function whose place is held, and defines each function which
--  it is shown: the compiler must refuse it, as nothing defines the one which is held.
--
is
   use pure_places,
       interfaces.C;

   type Item is new Runner.Item with null record;

   overriding
   function size (Self : access Item) return int;
   pragma Convention (CPP, size);

end Of_Runner;
