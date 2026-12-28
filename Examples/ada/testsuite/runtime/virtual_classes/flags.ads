with
     virtual_classes.Flagged,
     interfaces.C,
     swig;

package Flags
--
-- A flag whose class is declared in Ada. It overrides both of the functions of its C++ class which have one name, of
-- which one takes a 'bool' and the other an 'unsigned char': Ada tells the two apart, as 'swig.bool' is a Boolean.
--
is
   use virtual_classes,
       interfaces.C;

   type Item is new Flagged.Item with null record;

   overriding
   function mark (Self : access Item;   b : in swig.bool)     return int;

   overriding
   function mark (Self : access Item;   n : in unsigned_char) return int;

   pragma Convention (CPP, mark);

end Flags;
