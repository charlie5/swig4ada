with
     inherited.Graded,
     interfaces.C;

package Grades
--
-- A class which is declared in Ada, and derived from an abstract class of C++ which has no constructor of its own: its
-- parent is constructed by one which that class inherits from its base.
--
is
   use inherited,
       interfaces.C;

   type Item is new Graded.Item with null record;

   overriding
   function count (Self : access Item) return int;

   pragma Convention (CPP, count);

end Grades;
