with
     text_setters.Named,
     interfaces.C;

package Heavies
--
--  A type which is declared in Ada and derived from a class of C++ whose members hold strings. The procedures which
--  set those members are in a package within that of the class, and so are no primitives of it: were one a
--  primitive, this type would inherit it, and it would have a place in the table of the class which C++ has not.
--  Each takes an object of the class or of one which is derived from it, so one of this type too.
--
is
   use text_setters,
       interfaces.C;

   type Heavy is new Named.Item with
      record
         Load : int := 40;
      end record;

end Heavies;
