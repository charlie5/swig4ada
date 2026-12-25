package body Reversed
is
   the_Name : constant interfaces.C.Strings.chars_ptr := interfaces.C.Strings.new_String ("swig4ada.Reversed");     -- LevelDB keeps the pointer.


   overriding
   function Compare (Self : access Item;   a : in Slice.Pointer;
                                           b : in Slice.Pointer) return int
   is
      Left  : constant String := Slice.ToString (a.all);     -- The form, which gives every character of the slice.
      Right : constant String := Slice.ToString (b.all);
   begin
      Self.Calls := Self.Calls + 1;

      return (if    Left > Right then -1
              elsif Left < Right then  1
              else                     0);
   end Compare;



   overriding
   function Name (Self : access Item) return interfaces.C.Strings.chars_ptr
   is
      pragma Unreferenced (Self);
   begin
      return the_Name;
   end Name;



   overriding
   procedure FindShortestSeparator (Self : in out Item;   start : in swig.std_Strings.std_string_Pointer;
                                                          limit : in Slice.Pointer)
   is
   begin
      null;     -- The key is left as it is, which LevelDB allows.
   end FindShortestSeparator;



   overriding
   procedure FindShortSuccessor (Self : in out Item;   key : in swig.std_Strings.std_string_Pointer)
   is
   begin
      null;
   end FindShortSuccessor;

end Reversed;
