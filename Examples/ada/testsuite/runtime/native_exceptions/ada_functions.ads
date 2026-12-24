with
     interfaces.C,
     ada.Finalization;

package ada_Functions
--
-- Functions of Ada which C++ calls, each of which lets an exception out. They are at library level, as their
-- addresses are given to C++.
--
is
   use interfaces.C;

   Refused : exception;

   procedure throws_a_Failure (the_Value : in int)   with Convention => C;     -- Has C++ throw a 'Failure' of that code.
   procedure raises_Refused   (the_Value : in int)   with Convention => C;     -- Raises the exception of Ada.
   procedure throws_by_Ada    (the_Value : in int)   with Convention => C;     -- Throws a 'Failure' of that code, which Ada makes.


   --  An object of each function above, which the exception finalizes as it leaves.
   --
   type Watch is new ada.Finalization.limited_Controlled with null record;

   overriding
   procedure finalize (Self : in out Watch);

   Finalized : Natural := 0;     -- How many have been.

end ada_Functions;
