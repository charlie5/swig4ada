with
     ada.Characters.handling,
     ada.Strings.unbounded;

package body Overriders
is
   use ada.Strings.unbounded;

   --  The motto, which lasts as long as the program, as that of the class does.
   --
   the_Motto : aliased swig.std_Strings.std_String := swig.std_Strings.to_std_String (to_C ("hushed"));
   the_Heard :         unbounded_String;


   overriding
   function motto (Self : access Whisperer) return swig.std_Strings.std_string_Pointer
   is
      pragma Unreferenced (Self);
   begin
      return the_Motto'Access;
   end motto;


   overriding
   procedure hear (Self : in out Whisperer;   words : in swig.std_Strings.std_string_Pointer)
   is
      pragma Unreferenced (Self);

      use ada.Characters.handling;
   begin
      the_Heard := to_unbounded_String (to_Lower (swig.std_Strings.to_Ada (words.all)));
   end hear;


   overriding
   function weigh (Self : access Whisperer;   words : in swig.std_Strings.std_string_Pointer) return int
   is
      pragma Unreferenced (Self);
   begin
      return int (swig.std_Strings.Length (words.all)) / 2;
   end weigh;


   function last_Heard return String
   is
   begin
      return to_String (the_Heard);
   end last_Heard;

end Overriders;
