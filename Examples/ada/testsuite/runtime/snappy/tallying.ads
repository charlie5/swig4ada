with
     snappy.Sink,
     interfaces.C.Strings;

package Tallying
--
-- A sink which is declared in Ada, and derived from snappy's abstract 'Sink': it keeps the bytes which snappy appends
-- to it, and counts the calls. Snappy calls its function through the vtable of the class, so the package is at
-- library level. The functions of the class which it does not override are those of C++.
--
is
   use interfaces;

   type Item is new snappy.Sink.Item with
      record
         Calls : Natural := 0;                           -- How often snappy has appended to it.
         Count : Natural := 0;                           -- The bytes which it holds.
         Bytes : String (1 .. 4096) := [others => ' '];
      end record;

   overriding
   procedure destruct_0 (Self : in out Item);
   overriding
   procedure destruct   (Self : in out Item);

   overriding
   procedure Append (Self  : in out Item;
                     bytes : in     C.Strings.chars_ptr;
                     n     : in     C.size_t);

   pragma Convention (CPP, destruct_0);
   pragma Convention (CPP, destruct);
   pragma Convention (CPP, Append);

end Tallying;
