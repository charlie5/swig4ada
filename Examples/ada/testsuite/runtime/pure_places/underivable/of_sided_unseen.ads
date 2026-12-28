with
     pure_places.Sided_unseen;

package Of_Sided_unseen
--
--  A type which is derived from a class of the shape of 'Sided' whose layout is not known, so that C++ alone makes an
--  object of it. The tool gives no warning of its pure function, as the class has no construction function for its
--  layout already: the compiler must refuse the type for that, as it refuses one below 'Sided'.
--
is
   use pure_places;

   type Item is new Sided_unseen.Item with null record;

end Of_Sided_unseen;
