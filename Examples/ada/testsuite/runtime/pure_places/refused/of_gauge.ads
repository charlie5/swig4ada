with
     pure_places.Gauge.Director,
     pure_places.Pair,
     interfaces.C;

package Of_Gauge
--
--  A type which is derived from a director, and defines the function which the director lets Ada override: the
--  compiler must refuse it, as the director leaves another pure function out, which nothing defines.
--
is
   use pure_places,
       interfaces.C;

   type Item is new Gauge.Director.Item with null record;

   overriding
   function weigh (Self : access Item;   pair : in pure_places.Pair.Item) return int;
   pragma Convention (CPP, weigh);

end Of_Gauge;
