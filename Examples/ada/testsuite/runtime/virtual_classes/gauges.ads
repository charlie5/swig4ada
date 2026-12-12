with
     virtual_classes.Metered,
     interfaces.C;

package Gauges
--
-- Types which are declared in Ada, and derived from a C++ class which defines pure virtual functions by functions
-- that the interface file ignores: one overrides nothing, and has the definitions of C++; the other overrides one of
-- them, and a function which follows them.
--
is
   use virtual_classes,
       interfaces.C;

   type Plain is new Metered.Item with null record;


   type Own is new Metered.Item with null record;

   overriding
   function reading (Self : access Own) return int;

   overriding
   function ticks   (Self : access Own) return int;

   pragma Convention (CPP, reading);
   pragma Convention (CPP, ticks);

end Gauges;
