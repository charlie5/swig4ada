with
     inherited.Graded,
     interfaces.C;

package Grades
--
-- A class which is declared in Ada, and derived from an abstract class of C++ which has no constructor of its own: its
-- parent is constructed by one which that class inherits from its base.
--
-- That class has a pure function which Ada cannot define, 'clone_', whose place a place holder has. The place holder
-- is abstract, so the compiler asks for it: the type overrides it by a procedure which does nothing, and by that says
-- that C++ is never to call the function of an object of this type. (Until 2026-12-27 the place holder was not
-- abstract, and the type was taken with nothing said.)
--
is
   use inherited,
       interfaces.C;

   type Item is new Graded.Item with null record;

   overriding
   function count (Self : access Item) return int;

   pragma Convention (CPP, count);

   overriding
   procedure unbound_virtual_1 (Self : in out Item) is null;

   pragma Convention (CPP, unbound_virtual_1);

end Grades;
