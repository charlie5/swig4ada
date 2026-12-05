package body Transfers
is

   function receive (Buffer   : in interfaces.C.Strings.chars_ptr;
                     Size     : in size_t;
                     Count    : in size_t;
                     the_Data : in swig.void_ptr) return size_t
   is
      pragma Unreferenced (the_Data);

      the_Text : constant String := interfaces.C.Strings.Value (Buffer, Size * Count);
   begin
      Calls := Calls + 1;
      Received (Length + 1 .. Length + the_Text'Length) := the_Text;
      Length := Length + the_Text'Length;

      return Size * Count;
   end receive;

end Transfers;
