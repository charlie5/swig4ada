with
     interfaces.C;

package alias_Functions
--
-- Functions of Ada which C++ calls. They are at library level, as their addresses are given to C++.
--
is
   use interfaces.C;

   function Difference (Left  : in int;   Right : in short) return int   is (Left * 10 - int (Right))   with Convention => C;
   function Half       (Value : in int)                     return int   is (Value / 2)                 with Convention => C;

end alias_Functions;
