with
     refused_deletes.Leaf,
     refused_deletes.Slab,
     refused_deletes.Chip,
     refused_deletes.Stamped,
     refused_deletes.Crumb;

package Absent
--
--  What the binding must not have: a 'delete' of each class of which C++ refuses one, and what frees the result of
--  a function which gives a new object of such a class, each declared here with the profile which it would have. The
--  tester calls each by its simple name, with this package and that of the binding both made visible by a use clause:
--  a call is then of the subprogram which is declared here, where the binding has none; and where the binding has
--  one the call is ambiguous, and the tester does not compile.
--
is
   use refused_deletes;

   Deletes : Natural := 0;     -- How often a procedure was called.

   procedure delete         (Object : in Leaf   .Pointer);
   procedure delete         (Object : in Slab   .Pointer);
   procedure delete         (Object : in Chip   .Pointer);
   procedure delete         (Object : in Stamped.Pointer);
   procedure delete         (Object : in Crumb  .Pointer);

   procedure free_make_chip (Result : in Chip   .Pointer);

end Absent;
