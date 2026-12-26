with
     handles.Binding,
     system.Storage_Elements;


package body Callbacks
is
   use type interfaces.C.int;
   use type System.Storage_Elements.Integer_Address;


   function thrice_held (the_Cell : in handles.Cell) return interfaces.C.int
   is
   begin
      return handles.Binding.held_in (the_Cell) * 3;
   end thrice_held;



   function chosen (Which : in interfaces.C.int) return handles.Cell
   is
   begin
      return handles.Binding.cell_of (3 - Which);
   end chosen;



   function next_after (the_Ticket : in handles.Ticket) return handles.Ticket
   is
   begin
      return System.Storage_Elements.to_Address (System.Storage_Elements.to_Integer (the_Ticket) + 1);
   end next_after;

end Callbacks;
