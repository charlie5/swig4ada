with
     swig.wide_Strings,
     ada.wide_Characters.handling,
     ada.Strings.wide_unbounded;

package body Overriders
is
   use ada.Strings.wide_unbounded;

   --  The motto, which lasts as long as the program, as that of the class does.
   --
   the_Characters : aliased wchar_array  := to_C (Wide_String' ("hushed"));
   the_Motto      : aliased wstring.Item := wstring.construct (the_Characters (the_Characters'First)'Access);
   the_Heard      :         unbounded_wide_String;


   overriding
   function motto (Self : access Whisperer) return wstring.Pointer
   is
      pragma Unreferenced (Self);
   begin
      return the_Motto'Access;
   end motto;


   overriding
   procedure hear (Self : in out Whisperer;   words : in wstring.Pointer)
   is
      pragma Unreferenced (Self);

      use ada.wide_Characters.handling;
   begin
      the_Heard := to_unbounded_wide_String (to_Lower (swig.wide_Strings.to_Ada (wstring.c_str (words.all))));
   end hear;


   overriding
   function weigh (Self : access Whisperer;   words : in wstring.Pointer) return int
   is
      pragma Unreferenced (Self);
   begin
      return int (wstring.length (words.all)) / 2;
   end weigh;


   function last_Heard return Wide_String
   is
   begin
      return to_wide_String (the_Heard);
   end last_Heard;

end Overriders;
