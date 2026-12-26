with
     pure_places.Giver,
     interfaces.C;

package Of_Giver
--
--  A type which is derived from a class with a pure function whose place is held, and defines each function which
--  it is shown: the compiler must refuse it, as nothing defines the one which is held.
--
is
   use pure_places,
       interfaces.C;

   type Item is new Giver.Item with null record;

   overriding
   function size (Self : access Item) return int;
   pragma Convention (CPP, size);

end Of_Giver;
