with
     text_derived.Pupil,
     interfaces.C;

package Heavies
--
--  A type which is declared in Ada and derived from a class of C++ which adds members that hold strings to its base.
--  The forms which read those members, and the procedures which set them, are no primitives of the class: were one
--  a primitive, this type would inherit it, and it would have a place in the table of the class which C++ has not.
--  Each takes an object of the class or of one which is derived from it, so one of this type too.
--
is
   use text_derived,
       interfaces.C;

   type Heavy is new Pupil.Item with
      record
         Load : int := 40;
      end record;

end Heavies;
