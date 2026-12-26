with
     commented_example.Binding,
     commented_example.Room,

     interfaces.C,
     ada.Containers.indefinite_Vectors,
     ada.Strings.fixed,
     ada.Strings.unbounded,
     ada.Command_Line,
     ada.Text_IO;


procedure Tester
--
--  Exercises a binding which is generated with '-comments', or with '-doxygen': each declaration of a spec has
--  ahead of it the comment which the header has for it, and the binding itself is what it is without the option.
--
--  The specs are read as text, for their comments. Which option the binding was generated with is the argument of
--  the program, as the builder gives it ('-comments' where there is none).
--
is
   use commented_example,
       commented_example.Binding,
       ada.Strings.unbounded,
       ada.Text_IO;

   use type interfaces.C.int,
            interfaces.C.double;

   package line_Vectors is new ada.Containers.indefinite_Vectors (Positive, String);

   the_top_Spec     : constant String := "commented_example.ads";
   the_binding_Spec : constant String := "commented_example-binding.ads";
   the_room_Spec    : constant String := "commented_example-room.ads";

   with_Plain : constant Boolean :=        ada.Command_Line.Argument_Count = 0
                                   or else ada.Command_Line.Argument (1)  /= "-doxygen";
   Failures   :          Natural := 0;


   procedure check (Condition : in Boolean;   What : in String)
   --
   --  Says whether a result is as it should be, and notes one which is not, so that the tester ends with a
   --  failure status.
   --
   is
   begin
      if Condition
      then
         put_Line ("   ok      " & What);
      else
         put_Line ("   FAILED  " & What);
         Failures := Failures + 1;
      end if;
   end check;


   function begins_with (Line : in String;   Text : in String) return Boolean
   is (         Line'Length >= Text'Length
       and then Line (Line'First .. Line'First + Text'Length - 1) = Text);


   function Lines_of (Spec : in String) return line_Vectors.Vector
   --
   --  The lines of a spec, each less the blanks around it, and with one blank wherever it has several ahead of its
   --  comment: a spec is read so as the tool writes it, and as it is once it is pretty printed.
   --
   is
      function squeezed (Line : in String) return String
      is
         Comment : constant Natural := ada.Strings.fixed.Index (Line, "--");
         Last    : constant Natural := (if Comment = 0 then Line'Last else Comment - 1);
         Result  :          unbounded_String;
      begin
         for i in Line'First .. Last
         loop
            if Line (i) /= ' ' or else i = Line'First or else Line (i - 1) /= ' '
            then
               append (Result, Line (i));
            end if;
         end loop;

         return to_String (Result) & Line (Last + 1 .. Line'Last);
      end squeezed;

      File   : File_Type;
      Result : line_Vectors.Vector;
   begin
      open (File, in_File, Spec);

      while not end_of_File (File)
      loop
         declare
            Line : constant String := ada.Strings.fixed.Trim (get_Line (File), ada.Strings.Both);
         begin
            Result.append (squeezed (Line));
         end;
      end loop;

      close (File);
      return Result;
   end Lines_of;


   function Comment_of (Spec : in String;   Declaration : in String) return String
   --
   --  The comment which stands ahead of the declaration of a spec whose line begins so, its lines parted by ' / ',
   --  or nothing. A line of a comment of the header begins with two hyphens and two blanks, where one of the tool's
   --  own has one blank, and that of the first literal of an enumeration follows the bracket which opens them.
   --
   is
      Bracket : constant String              := "(--  ";
      Lines   : constant line_Vectors.Vector := Lines_of (Spec);
      Result  :          unbounded_String;
   begin
      for i in Lines.first_Index .. Lines.last_Index
      loop
         if begins_with (Lines.Element (i), Declaration)
         then
            for j in reverse Lines.first_Index .. i - 1
            loop
               declare
                  Whole : constant String  := Lines.Element (j);
                  Open  : constant Natural := ada.Strings.fixed.Index (Whole, Bracket);
                  Line  : constant String  := (if Open /= 0 then Whole (Open + 1 .. Whole'Last)
                                                            else Whole);
               begin
                  if begins_with (Line, "--  ")
                  then
                     Result := Line (Line'First + 4 .. Line'Last) & (if Result = "" then "" else " / ") & Result;

                  elsif Line /= "--"     -- The line of nothing which ends a comment.
                  then
                     exit;
                  end if;

                  exit when Open /= 0;     -- What stands ahead of the bracket is of the enumeration.
               end;
            end loop;

            exit;
         end if;
      end loop;

      return to_String (Result);
   end Comment_of;


   function is_in_a_Spec (Text : in String) return Boolean
   --
   --  Whether a spec of the binding has the text.
   --
   is
      function has_it (Spec : in String) return Boolean
      is
      begin
         for Line of Lines_of (Spec)
         loop
            if ada.Strings.fixed.Index (Line, Text) /= 0
            then
               return True;
            end if;
         end loop;

         return False;
      end has_it;

   begin
      return         has_it (the_top_Spec)
             or else has_it (the_binding_Spec)
             or else has_it (the_room_Spec);
   end is_in_a_Spec;


   procedure show (Spec : in String;   Declaration : in String)
   --
   --  Prints the comment of a declaration, each of its lines on one of its own.
   --
   is
      Comment : constant String  := Comment_of (Spec, Declaration);
      First   :          Natural := Comment'First;
   begin
      put_Line (Declaration);

      if Comment = ""
      then
         put_Line ("      (no comment)");
      end if;

      while First <= Comment'Last
      loop
         declare
            Next : constant Natural := ada.Strings.fixed.Index (Comment, " / ", From => First);
            Last : constant Natural := (if Next = 0 then Comment'Last else Next - 1);
         begin
            put_Line ("      --  " & Comment (First .. Last));
            First := Last + 4;
         end;
      end loop;
   end show;

begin
   put_Line ("The binding was generated with '" & (if with_Plain then "-comments" else "-doxygen") & "'.");
   new_Line;


   --  The binding itself is what it is without the option.
   --
   declare
      the_Rooms : aliased Room.Item_Array := [0 => (number => 1, warmth => 18.5, heating => Stove),
                                              1 => (number => 2, warmth =>  3.0, heating => Unheated),
                                              2 => (number => 3, warmth => 21.0, heating => Radiator)];
   begin
      check (MAX_ROOMS = 8,                                                        "a constant");
      check (wanted_warmth (the_Rooms (0)'unchecked_Access, 12) = 20.0,            "a function");
      check (shortfall     (the_Rooms (0)'unchecked_Access, 12) = 1.5,             "and another");
      check (rooms_heated_by (the_Rooms (0)'unchecked_Access, 3, Stove) = 1,       "a function which takes an array and a literal");
      check (rooms_in_danger (the_Rooms (0)'unchecked_Access, 3) = 1,              "one which reads a variable of the library");

      set_warmth (the_Rooms (1)'unchecked_Access, 9.0);
      check (the_Rooms (1).warmth = 9.0,                                           "a member is set by the library");

      frost_line := 10.0;
      check (rooms_in_danger (the_Rooms (0)'unchecked_Access, 3) = 1,              "and the variable is set from Ada");
   end;

   new_Line;


   --  The comments which Doxygen reads ('/** */', '///'), which each option writes.
   --
   show (the_binding_Spec, "function wanted_warmth");
   show (the_room_Spec,    "type Item is");
   new_Line;

   check (Comment_of (the_top_Spec,     "type Heating is") = "How a room is heated.",                           "the comment of an enumeration");
   check (    Comment_of (the_top_Spec, "Unheated")        = "nothing burns"
          and Comment_of (the_top_Spec, "Stove")           = "wood, which someone must carry in",               "and of each of its literals");
   check (Comment_of (the_room_Spec,    "type Item is")    = "A room of the house. / Its warmth is in degrees Celsius.",
                                                                                                                "of a class");
   check (Comment_of (the_room_Spec,    "number ")         = "as it is on the door",                            "and of its member");
   check (Comment_of (the_binding_Spec, "function wanted_warmth")
          =   "The warmth which a room is to have. / @param room   the room"
            & " / @param hour   the hour of the day, from 0 to 23 / @return       the warmth, in degrees Celsius",
                                                                                                                "of a function, with its parameters and its result");
   check (Comment_of (the_top_Spec,     "frost_line :")    = "The warmth below which the pipes are in danger.", "and of a variable");
   new_Line;


   --  The plain comments ('/* */', '//'), which '-comments' alone writes: each is of a declaration by its place.
   --
   show (the_binding_Spec, "function shortfall");
   show (the_binding_Spec, "function rooms_heated_by");
   show (the_binding_Spec, "procedure set_warmth");
   new_Line;

   if with_Plain
   then
      check (Comment_of (the_top_Spec,     "MAX_ROOMS :") = "the most rooms which a house may have",            "a plain comment after a constant on its line");
      check (Comment_of (the_top_Spec,     "Radiator")    = "hot water, from the cellar",                       "after a literal");
      check (Comment_of (the_room_Spec,    "warmth ")     = "as it was last measured",                          "and after a member");
      check (Comment_of (the_binding_Spec, "function shortfall")
             = "How much warmer a room is to be made, / which is nothing where it is warm enough.",             "one on the lines ahead of a function");
      check (Comment_of (the_binding_Spec, "function rooms_heated_by")
             =   "The number of the rooms which are heated in one way."
               & " / (A comment below its declaration, with a blank line after it.)",                           "one below a function, which a blank line follows");
      check (Comment_of (the_binding_Spec, "procedure set_warmth")
             = "Notes what a thermometer shows. / @param warmth in degrees Celsius",                            "and one after the last parameter, beside the comment of its function");
   else
      check (    Comment_of (the_top_Spec,     "MAX_ROOMS :")              = ""
             and Comment_of (the_top_Spec,     "Radiator")                 = ""
             and Comment_of (the_room_Spec,    "warmth ")                  = ""
             and Comment_of (the_binding_Spec, "function shortfall")       = ""
             and Comment_of (the_binding_Spec, "function rooms_heated_by") = "",                                "no plain comment is written with '-doxygen'");
      check (Comment_of (the_binding_Spec, "procedure set_warmth") = "Notes what a thermometer shows.",         "beside one which Doxygen reads, either");
   end if;

   new_Line;


   --  What neither option writes.
   --
   check (    Comment_of (the_binding_Spec, "function rooms_in_danger") = ""
          and Comment_of (the_room_Spec,    "heating ")                 = "",                                   "a declaration which has no comment in the header has none");
   check (not is_in_a_Spec ("The warmth of a house"),                                                           "a heading, with a blank line on both sides, is of no declaration");
   check (    not is_in_a_Spec ("opyright")
          and not is_in_a_Spec ("public domain"),                                                               "and the notice which leads the header is in no spec");

   if Failures /= 0
   then
      ada.Command_Line.set_exit_Status (ada.Command_Line.Failure);
   end if;
end Tester;
