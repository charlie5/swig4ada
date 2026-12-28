with
     pure_places.Device,
     interfaces.C;

package Of_Device
--
--  A type which is derived from a class that inherits one base virtually beside one which it does not, and is
--  abstract by a pure function of each. It defines that of its parent, the base which is not virtual. That of the
--  virtual base, which C++ calls by the table of that base, is none of its functions: the compiler must refuse it,
--  as its parent has no construction function.
--
is
   use pure_places,
       interfaces.C;

   type Item is new Device.Item with null record;

   overriding
   function fed (Self : access Item) return int;
   pragma Convention (CPP, fed);

end Of_Device;
