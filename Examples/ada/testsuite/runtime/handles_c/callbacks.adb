with
     handles_c.Binding,
     system.Storage_Elements;


package body Callbacks
is
   use type interfaces.C.int;
   use type System.Storage_Elements.Integer_Address;


   function thrice_held (the_Cell : in handles_c.Cell) return interfaces.C.int
   is
   begin
      return handles_c.Binding.held_in (the_Cell) * 3;
   end thrice_held;



   function chosen (Which : in interfaces.C.int) return handles_c.Cell
   is
   begin
      return handles_c.Binding.cell_of (3 - Which);
   end chosen;



   function next_after (the_Ticket : in handles_c.Ticket) return handles_c.Ticket
   is
   begin
      return System.Storage_Elements.to_Address (System.Storage_Elements.to_Integer (the_Ticket) + 1);
   end next_after;

end Callbacks;
