with
     pure_places.Sided;

package Of_Sided
--
--  A type which is derived from a class that is abstract by a pure function of its second base alone. Nothing which
--  the package of the class shows is left for it to define, and nothing which it could define is what C++ calls by
--  the table of that base: the compiler must refuse it, as its parent has no construction function.
--
is
   use pure_places;

   type Item is new Sided.Item with null record;

end Of_Sided;
