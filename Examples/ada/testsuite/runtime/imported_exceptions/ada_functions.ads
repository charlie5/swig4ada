with
     interfaces.C;

package ada_Functions
--
-- Functions of Ada which C++ calls, each of which throws an object that Ada makes. They are at library level, as
-- their addresses are given to C++.
--
is
   use interfaces.C;

   procedure throws_a_Marked      (the_Code : in int)   with Convention => C;     -- An object of a class of the imported module.
   procedure throws_a_From_marked (the_Code : in int)   with Convention => C;     -- One of a class of the module, derived from it.
   procedure throws_an_Own        (the_Code : in int)   with Convention => C;     -- One of a class which is not derived from it.

end ada_Functions;
