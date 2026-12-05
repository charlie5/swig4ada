package body Callbacks
is

   function add_to (Value : in int;   Context : in swig.void_ptr) return int
   is
      Offset : int with Import, Address => Context;
   begin
      return Value + Offset;
   end add_to;



   function open_it (the_Ledger : access c_library.ledger.Item;
                     Into       : in     c_library.reader.Pointer_Pointer) return int
   is
   begin
      the_Reader.book  := the_Ledger.all'unchecked_Access;
      the_Reader.place := 42;
      Into.all         := the_Reader'Access;

      return 0;
   end open_it;

end Callbacks;
