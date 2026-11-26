with
     director_comparison_operators.Foo.Director,
     swig;

package Comparers
--
--  A class which is declared in Ada and derived from the director of 'Foo', which defines its four pure virtual
--  comparison operators (renamed), and inherits the function which the director makes the call of.
--
is
   use director_comparison_operators;

   type Same is new Foo.Director.Item with null record;     -- Each is equal to each.

   overriding function EqualEqual       (Self : access Same;   arg_1 : in Foo.Pointer) return swig.bool;
   overriding function GreaterThanEqual (Self : access Same;   arg_1 : in Foo.Pointer) return swig.bool;
   overriding function LessThanEqual    (Self : access Same;   arg_1 : in Foo.Pointer) return swig.bool;
   overriding function NotEqual         (Self : access Same;   arg_1 : in Foo.Pointer) return swig.bool;

   pragma Convention (CPP, EqualEqual);
   pragma Convention (CPP, GreaterThanEqual);
   pragma Convention (CPP, LessThanEqual);
   pragma Convention (CPP, NotEqual);

end Comparers;
