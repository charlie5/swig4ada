with
     pure_places.Sided_below;

package Of_Sided_below
--
--  A type which is derived from a class below one that is abstract by a pure function of its second base, and
--  which defines nothing of it either: the compiler must refuse it, as its parent has no construction function.
--
is
   use pure_places;

   type Item is new Sided_below.Item with null record;

end Of_Sided_below;
