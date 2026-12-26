with
     handles_c,
     interfaces.C;


package Callbacks
--
--  Functions of Ada which C calls through a pointer to a function that takes or returns a handle: no function of
--  the wrapper stands between the two, so each is given, and gives, the handle as C passes it. They are declared
--  at library level, as a function which C calls must be.
--
is
   function thrice_held (the_Cell : in handles_c.Cell) return interfaces.C.int
     with Convention => C;

   function chosen (Which : in interfaces.C.int) return handles_c.Cell
     with Convention => C;

   function next_after (the_Ticket : in handles_c.Ticket) return handles_c.Ticket
     with Convention => C;

end Callbacks;
