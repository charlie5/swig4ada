with
     ada.Characters.Latin_1,
     ada.Containers.Vectors,
     ada.Strings.fixed,
     ada.Strings.unbounded;


package body c_Comments
is
   use ada.Strings.unbounded;

   function "+" (From : in String) return unbounded_String
                 renames to_unbounded_String;

   LF  : constant Character := ada.Characters.Latin_1.LF;
   CR  : constant Character := ada.Characters.Latin_1.CR;
   HT  : constant Character := ada.Characters.Latin_1.HT;
   DEL : constant Character := ada.Characters.Latin_1.DEL;

   tab_Stop : constant := 8;
   Longest  : constant := 30_000;     -- The characters of a line beyond which it is divided: GNAT reads no line of more than 32,766.


   type a_Line is
      record
         Text     : unbounded_String;
         has_Edge : Boolean := False;     -- It began with the asterisks which are the left edge of a block.
      end record;

   package line_Vectors is new ada.Containers.Vectors (Positive, a_Line);



   function with_no_control_Character (the_Line : in String) return String
   --
   --  The line with each tab as the blanks which bring it to the next tab stop, and a blank for any other control
   --  character. A carriage return which ends the line is left out. A byte beyond the characters of ASCII is no
   --  control character here, whatever Latin-1 has it as: it may be a part of a character of UTF-8.
   --
   is
      Last   : constant Natural := (if         the_Line'Length > 0
                                      and then the_Line (the_Line'Last) = CR then the_Line'Last - 1
                                                                             else the_Line'Last);
      Result : unbounded_String;
   begin
      for Each in the_Line'First .. Last
      loop
         if the_Line (Each) = HT
         then
            append (Result,  ada.Strings.fixed."*" (tab_Stop - Length (Result) mod tab_Stop,  ' '));

         elsif     the_Line (Each) < ' '
           or else the_Line (Each) = DEL
         then
            append (Result,  ' ');
         else
            append (Result,  the_Line (Each));
         end if;
      end loop;

      return to_String (Result);
   end with_no_control_Character;



   function leading_Blanks (the_Text : in unbounded_String) return Natural
   --
   --  The number of the blanks which begin the text: all of them, where it has nothing else.
   --
   is
   begin
      for Each in 1 .. Length (the_Text)
      loop
         if Element (the_Text, Each) /= ' '
         then
            return Each - 1;
         end if;
      end loop;

      return Length (the_Text);
   end leading_Blanks;



   function begins_with_an_Asterisk (the_Line : in String) return Boolean
   --
   --  Whether an asterisk is the first of the line which is no blank.
   --
   is
   begin
      for Each of the_Line
      loop
         if Each /= ' '
         then
            return Each = '*';
         end if;
      end loop;

      return False;
   end begins_with_an_Asterisk;



   function less_its_Edge (the_Line : in String;   of_an_edged_Block : in Boolean) return a_Line
   --
   --  The line less the asterisks which begin it and one blank after them, where a blank or the end of the line
   --  follows them: '**bold**' and '*word*' are text, and keep theirs. In a block whose every line has such an edge
   --  ('of_an_edged_Block'), one asterisk which text follows at once is the edge too (' *</pre>').
   --
   is
      First : Natural := the_Line'First;
      Stop  : Natural;
   begin
      while      First <= the_Line'Last
        and then the_Line (First) = ' '
      loop
         First := First + 1;
      end loop;

      if        First > the_Line'Last
        or else the_Line (First) /= '*'
      then
         return (Text => +the_Line,   has_Edge => False);
      end if;

      Stop := First;

      while      Stop < the_Line'Last
        and then the_Line (Stop + 1) = '*'
      loop
         Stop := Stop + 1;
      end loop;

      if Stop = the_Line'Last
      then
         return (Text => null_unbounded_String,   has_Edge => True);

      elsif the_Line (Stop + 1) = ' '
      then
         return (Text => +the_Line (Stop + 2 .. the_Line'Last),   has_Edge => True);

      elsif      of_an_edged_Block
        and then Stop = First
      then
         return (Text => +the_Line (Stop + 1 .. the_Line'Last),   has_Edge => True);
      else
         return (Text => +the_Line,   has_Edge => False);
      end if;
   end less_its_Edge;



   function is_Empty (the_Line : in a_Line) return Boolean
   is (leading_Blanks (the_Line.Text) = Length (the_Line.Text));



   function is_a_Rule (the_Line : in a_Line) return Boolean
   --
   --  Whether the line is a rule: three or more of one character of those which rules are drawn with, and nothing
   --  else but the blanks around them.
   --
   is
      the_Text : constant String := to_String (trim (the_Line.Text, ada.Strings.Both));
   begin
      return      the_Text'Length >= 3
        and then the_Text (the_Text'First) in '-' | '=' | '*' | '#' | '~' | '_' | '+' | '/'
        and then (for all Each of the_Text => Each = the_Text (the_Text'First));
   end is_a_Rule;



   procedure divide (the_Lines : in out line_Vectors.Vector)
   --
   --  Divides each line which is longer than a compiler reads, at the last blank which it has within what one reads,
   --  or where that ends.
   --
   is
      Index : Positive := 1;
   begin
      while Index <= Natural (the_Lines.Length)
      loop
         declare
            the_Line : constant String := to_String (the_Lines (Index).Text);
            Cut      :          Natural;
         begin
            if the_Line'Length > Longest
            then
               Cut := ada.Strings.fixed.Index (the_Line (1 .. Longest),  " ",  Going => ada.Strings.Backward);

               if Cut <= 1
               then
                  Cut := Longest + 1;     -- It has no blank to be divided at.
               end if;

               the_Lines (Index).Text := trim (+the_Line (1 .. Cut - 1),  ada.Strings.Right);
               the_Lines.insert (Before   => Index + 1,
                                 New_Item => a_Line'(Text     => trim (+the_Line (Cut .. the_Line'Last),  ada.Strings.Left),
                                                     has_Edge => False));
            end if;
         end;

         Index := Index + 1;
      end loop;
   end divide;



   function Lines_of (the_Text : in String) return String
   is
      the_Lines : line_Vectors.Vector;
      Result    : unbounded_String;

      procedure gather_the_Lines
      --
      --  Each line of the text, less what would end a comment of Ada.
      --
      is
         First : Positive := the_Text'First;
      begin
         for Each in the_Text'Range
         loop
            if the_Text (Each) = LF
            then
               the_Lines.append (a_Line'(Text => +with_no_control_Character (the_Text (First .. Each - 1)),   has_Edge => False));
               First := Each + 1;
            end if;
         end loop;

         the_Lines.append (a_Line'(Text => +with_no_control_Character (the_Text (First .. the_Text'Last)),   has_Edge => False));
      end gather_the_Lines;


      procedure take_the_Edge_from_each
      --
      --  The text is that of an edged block where each line after its first which has anything begins with an
      --  asterisk, and there is such a line: the first follows what opens the comment, and has no edge to tell by.
      --
      is
         is_an_edged_Block : Boolean := False;
      begin
         for Each in 2 .. the_Lines.last_Index
         loop
            if not is_Empty (the_Lines (Each))
            then
               is_an_edged_Block := begins_with_an_Asterisk (to_String (the_Lines (Each).Text));
               exit when not is_an_edged_Block;
            end if;
         end loop;

         for Each of the_Lines
         loop
            Each := less_its_Edge (to_String (Each.Text),  is_an_edged_Block);
         end loop;
      end take_the_Edge_from_each;


      procedure leave_out_the_Marks_of_a_Group
      --
      --  A line which does no more than open or close a group of members ('@{', '@}') says nothing of a declaration.
      --
      is
      begin
         for Each of the_Lines
         loop
            if to_String (Each.Text) in "@{" | "@}" | "\{" | "\}"
            then
               Each.Text := null_unbounded_String;
            end if;
         end loop;
      end leave_out_the_Marks_of_a_Group;


      procedure take_the_shared_Blanks_from (Those_with_an_Edge : in Boolean)
      --
      --  Takes the blanks which begin every line of the kind, after the first line, from each of them.
      --
      is
         Shared : Natural := Natural'Last;
      begin
         for Each in 2 .. the_Lines.last_Index
         loop
            if         the_Lines (Each).has_Edge = Those_with_an_Edge
              and then not is_Empty (the_Lines (Each))
            then
               Shared := Natural'Min (Shared,  leading_Blanks (the_Lines (Each).Text));
            end if;
         end loop;

         for Each in 2 .. the_Lines.last_Index
         loop
            if         the_Lines (Each).has_Edge = Those_with_an_Edge
              and then not is_Empty (the_Lines (Each))
            then
               the_Lines (Each).Text := unbounded_Slice (the_Lines (Each).Text,  Shared + 1,  Length (the_Lines (Each).Text));
            end if;
         end loop;
      end take_the_shared_Blanks_from;


      procedure leave_out_the_empty_Lines_around_it
      --
      --  And the rules there, which box the comment in and say nothing ('/*------', '//======').
      --
      is
      begin
         while      not the_Lines.is_Empty
           and then (       is_Empty  (the_Lines.first_Element)
                     or else is_a_Rule (the_Lines.first_Element))
         loop
            the_Lines.delete_First;
         end loop;

         while      not the_Lines.is_Empty
           and then (       is_Empty  (the_Lines.last_Element)
                     or else is_a_Rule (the_Lines.last_Element))
         loop
            the_Lines.delete_Last;
         end loop;
      end leave_out_the_empty_Lines_around_it;


      procedure write_each_leading_Command_with_an_At
      --
      --  A command of Doxygen which begins a line, where it is written with a backslash ('\param', '\return').
      --
      is
      begin
         for Each of the_Lines
         loop
            if         Length (Each.Text) >= 2
              and then Element (Each.Text, 1) = '\'
              and then Element (Each.Text, 2) in 'a' .. 'z' | 'A' .. 'Z'
            then
               replace_Element (Each.Text, 1, '@');
            end if;
         end loop;
      end write_each_leading_Command_with_an_At;

   begin
      gather_the_Lines;
      take_the_Edge_from_each;

      the_Lines (1).Text := trim (the_Lines (1).Text, ada.Strings.Left);

      take_the_shared_Blanks_from (Those_with_an_Edge => True);
      take_the_shared_Blanks_from (Those_with_an_Edge => False);

      for Each of the_Lines
      loop
         Each.Text := trim (Each.Text, ada.Strings.Right);
      end loop;

      leave_out_the_Marks_of_a_Group;
      leave_out_the_empty_Lines_around_it;
      write_each_leading_Command_with_an_At;
      divide (the_Lines);

      for Each in 1 .. the_Lines.last_Index
      loop
         append (Result,  the_Lines (Each).Text);

         if Each < the_Lines.last_Index
         then
            append (Result,  LF);
         end if;
      end loop;

      return to_String (Result);
   end Lines_of;



   function as_Ada (the_Lines : in String;   Indent : in String  := "   ";
                                             Closed : in Boolean := False) return String
   is
      Result : unbounded_String;
      First  : Positive := the_Lines'First;

      procedure add (the_Line : in String)
      is
      begin
         append (Result,  Indent & "--" & (if the_Line = "" then "" else "  " & the_Line) & LF);
      end add;

   begin
      if the_Lines = ""
      then
         return "";
      end if;

      for Each in the_Lines'Range
      loop
         if the_Lines (Each) = LF
         then
            add (the_Lines (First .. Each - 1));
            First := Each + 1;
         end if;
      end loop;

      add (the_Lines (First .. the_Lines'Last));

      if Closed
      then
         add ("");
      end if;

      return to_String (Result);
   end as_Ada;

end c_Comments;
