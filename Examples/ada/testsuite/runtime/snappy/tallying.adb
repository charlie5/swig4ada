package body Tallying
is

   overriding
   procedure destruct_0 (Self : in out Item)
   is
   begin
      null;     -- The sink is an object of Ada, which C++ never destructs.
   end destruct_0;



   overriding
   procedure destruct (Self : in out Item)
   is
   begin
      null;
   end destruct;



   overriding
   procedure Append (Self  : in out Item;
                     bytes : in     C.Strings.chars_ptr;
                     n     : in     C.size_t)
   is
      use type C.size_t;
      the_Bytes : constant C.char_array := C.Strings.Value (bytes, n);     -- 'n' characters, whatever they are.
   begin
      Self.Calls := Self.Calls + 1;

      for Each of the_Bytes
      loop
         Self.Count              := Self.Count + 1;
         Self.Bytes (Self.Count) := C.to_Ada (Each);
      end loop;
   end Append;

end Tallying;
