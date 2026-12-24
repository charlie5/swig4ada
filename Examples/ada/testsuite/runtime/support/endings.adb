with
     ada.Command_Line,
     ada.Containers.indefinite_Vectors,
     ada.Strings.fixed,
     ada.Text_IO,
     interfaces.C;

package body Endings
is
   package string_Vectors is new ada.Containers.indefinite_Vectors (Positive, String);

   the_Lines  : string_Vectors.Vector;
   the_Status : Integer := -1;


   procedure run_again (Argument : in String)
   is
      use ada.Text_IO,
          interfaces.C;

      function system (Command : in char_array) return int   with Import, Convention => C, External_Name => "system";

      the_Log  : constant String := "ending-" & Argument & ".log";
      Marker   : constant String := "status of the run: ";
      Unused   : int;
      the_File : File_Type;
   begin
      the_Lines.clear;
      the_Status := -1;

      --  The shell is asked how the program ended, which it says after what the program wrote. A program which an
      --  exception ends frees nothing, so the sanitizer is not to report what it has not freed, nor to end it by that.
      --
      Unused := system (to_C (  "ulimit -c 0; ASAN_OPTIONS=detect_leaks=0 '" & ada.Command_Line.Command_Name & "' " & Argument
                              & " > " & the_Log & " 2>&1; echo """ & Marker & "$?"" >> " & the_Log));

      open (the_File, in_File, the_Log);

      while not end_of_File (the_File)
      loop
         declare
            the_Line : constant String := get_Line (the_File);
         begin
            if         the_Line'Length > Marker'Length
              and then the_Line (the_Line'First .. the_Line'First + Marker'Length - 1) = Marker
            then
               the_Status := Integer'Value (the_Line (the_Line'First + Marker'Length .. the_Line'Last));
            else
               the_Lines.append (the_Line);
            end if;
         end;
      end loop;

      close (the_File);
   end run_again;



   function Status return Integer
   is (the_Status);



   function Lines_with (Text : in String) return Natural
   is
      Count : Natural := 0;
   begin
      for Each of the_Lines
      loop
         if ada.Strings.fixed.Index (Each, Text) /= 0
         then
            Count := Count + 1;
         end if;
      end loop;

      return Count;
   end Lines_with;



   function Lines return Natural
   is (Natural (the_Lines.Length));

end Endings;
