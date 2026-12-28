with
     pure_places.Sided_again,
     interfaces.C;

package Of_Sided_again
--
--  A type which is derived from a class that declares a pure function of its second base pure again, and defines
--  it: C++ calls that function by the table of the second base too, which the type does not replace, so the
--  compiler must refuse it, as its parent has no construction function.
--
is
   use pure_places,
       interfaces.C;

   type Item is new Sided_again.Item with null record;

   overriding
   function side (Self : access Item) return int;
   pragma Convention (CPP, side);

end Of_Sided_again;
