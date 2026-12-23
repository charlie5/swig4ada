with
     swig.Pointers,
     interfaces.C;

package ada_Functions
--
-- A function of Ada which C calls. It is at library level, as its address is given to C.
--
is
   use interfaces.C;

   function first_of (Length : in int;   Rows : in swig.Pointers.int_Pointer) return int     with Convention => C;
   --
   --  The first element of the rows by a hundred, with the length of a row.

end ada_Functions;
