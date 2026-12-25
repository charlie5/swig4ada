package body Overriders
is

   overriding
   procedure edit (Self : in out Reverser;   text : in swig.std_Strings.std_string_Pointer)
   is
      pragma Unreferenced (Self);

      Forwards  : constant String := swig.std_Strings.to_Ada (text.all);
      Backwards :          String (Forwards'Range);
   begin
      for Each in Forwards'Range
      loop
         Backwards (Each) := Forwards (Forwards'Last - (Each - Forwards'First));
      end loop;

      swig.std_Strings.assign (text.all,  to_C (Backwards));
   end edit;


   overriding
   function revise (Self : access Reverser;   text  : in swig.std_Strings.std_string_Pointer;
                                              times : in int) return int
   is
      pragma Unreferenced (Self);

      Once : constant String := swig.std_Strings.to_Ada (text.all);
      Many :          String (1 .. Once'Length * Natural (times));
   begin
      for Each in 1 .. Natural (times)
      loop
         Many ((Each - 1) * Once'Length + 1 .. Each * Once'Length) := Once;
      end loop;

      swig.std_Strings.assign (text.all,  to_C (Many));

      return 2 * int (Many'Length);
   end revise;

end Overriders;
