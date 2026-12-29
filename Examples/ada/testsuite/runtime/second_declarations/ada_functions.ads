with
     interfaces.C;

package ada_Functions
--
-- A function of Ada which C++ calls. It is at library level, as its address is given to C++.
--
is
   use interfaces.C;

   function plus_one (Number : in int) return int   with Convention => C;

end ada_Functions;
