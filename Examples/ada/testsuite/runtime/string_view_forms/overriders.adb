with
     interfaces.C.Strings,
     ada.Strings.unbounded;

package body Overriders
is
   use ada.Strings.unbounded;

   --  The motto, which lasts as long as the program, as that of the class does: a view of the first six of the
   --  characters.
   --
   the_Characters : aliased char_array       := to_C ("hushed, with more which the view leaves out");
   the_Motto      : aliased string_view.Item := string_view.construct (interfaces.C.Strings.to_chars_ptr (the_Characters'Access),  6);
   the_Weighed    :         unbounded_String;


   overriding
   function weigh (Self : access Whisperer;   words : in string_view.Pointer) return int
   is
      pragma Unreferenced (Self);
   begin
      the_Weighed := to_unbounded_String (String' (string_view.data (words.all)));     -- As many characters as the view counts.

      return int (string_view.size (words.all)) / 2;
   end weigh;


   overriding
   function motto (Self : access Whisperer) return string_view.Pointer
   is
      pragma Unreferenced (Self);
   begin
      return the_Motto'Access;
   end motto;


   function last_Weighed return String
   is
   begin
      return to_String (the_Weighed);
   end last_Weighed;

end Overriders;
