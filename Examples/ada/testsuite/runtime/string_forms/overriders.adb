with
     ada.Characters.handling;

package body Overriders
is
   --  What 'speak' returned last, which lasts until its next call, as a result of C++ does.
   --
   the_Reply : aliased char_array := [0 .. 255 => nul];


   overriding
   function speak (Self : access Loud;   word : in Strings.chars_ptr) return Strings.chars_ptr
   is
      pragma Unreferenced (Self);

      use ada.Characters.handling;

      the_Word : constant String := to_Upper (Strings.Value (word)) & "!";
   begin
      the_Reply (0 .. the_Word'Length) := to_C (the_Word);
      return Strings.to_chars_ptr (the_Reply'Access);
   end speak;


   overriding
   function loudness (Self : access Loud) return int
   is
      pragma Unreferenced (Self);
   begin
      return 11;
   end loudness;

end Overriders;
