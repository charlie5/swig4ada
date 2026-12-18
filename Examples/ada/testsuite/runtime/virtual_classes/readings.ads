with
     virtual_classes.Reading,
     interfaces.C;

package Readings
--
-- A reading whose class is declared in Ada, and derived from an abstract C++ class which declares its copy
-- constructor protected and leaves it to C++.
--
-- The part of its object which is the abstract class is made by a constructor of that class: the one which takes
-- a level, or the copy constructor.
--
is
   use virtual_classes,
       interfaces.C;

   type Item is new Reading.Item with
      record
         Factor : aliased int;
      end record;

   overriding
   function scaled (Self : access Item) return int;

   pragma Convention (CPP, scaled);

end Readings;
