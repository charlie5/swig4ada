with
     text_readers.Named,
     interfaces.C;

package Heavies
--
--  A type which is declared in Ada and derived from a class of C++ whose members hold strings. The functions which
--  read those members are in a package within that of the class, and so are no primitives of it: were one a
--  primitive, this type would inherit it, and it would have a place in the table of the class which C++ has not.
--  The type is at library level, as C++ calls its function.
--
is
   use text_readers,
       interfaces.C;

   type Heavy is new Named.Item with
      record
         Load : int := 40;
      end record;

   overriding
   function weight (Self : access Heavy) return int;     -- Its load.
   pragma Convention (CPP, weight);

end Heavies;
