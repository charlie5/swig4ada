with
     c_Comments,
     ada.Characters.Latin_1,
     ada.Strings.fixed,
     ada.Strings.unbounded,
     Checks;


procedure comments_Test
--
--  Gives 'c_Comments' the text of comments as the core's scanner keeps them, and checks the lines which it makes
--  of each, and how they are written as a comment of Ada.
--
is
   use ada.Strings.unbounded,
       Checks;

   function "+" (Text : in String) return unbounded_String
     renames to_unbounded_String;

   LF : constant Character := ada.Characters.Latin_1.LF;


   function L (Text : in String) return String
   --
   --  The text with a line feed for each '|', which no row has otherwise.
   --
   is
      Result : String := Text;
   begin
      for Each of Result
      loop
         if Each = '|'
         then
            Each := LF;
         end if;
      end loop;

      return Result;
   end L;


   type Row is
      record
         Text  : unbounded_String;     -- As the scanner gives the comment, with '|' for a line feed.
         Lines : unbounded_String;     -- What is made of it, likewise.
         What  : unbounded_String;
      end record;

   the_Table : constant array (Positive range <>) of Row
     := [
         --  A block, each of whose lines begins with an asterisk.
         --
         (+"| * Add two numbers.| *| * \param a the first| * \return their sum| ",
          +"Add two numbers.||@param a the first|@return their sum",
          +"a block with an edge"),

         (+" The kind of a pet. ",
          +"The kind of a pet.",
          +"a block of one line"),

         (+"|     * Deeply indented.|     * Second line.|     ",
          +"Deeply indented.|Second line.",
          +"a block which is indented"),

         (+"| * An example:| *| *     - the first item| *       goes on| *| * And the end.| ",
          +"An example:||    - the first item|      goes on||And the end.",
          +"lines which are indented beyond the others stay so"),

         (+"| * Text.| *",
          +"Text.",
          +"a block which is closed by two asterisks"),

         (+"| ** Text of two.| ** More.| ",
          +"Text of two.|More.",
          +"an edge of two asterisks"),

         (+"| * <pre>| * code| *</pre>| ",
          +"<pre>|code|</pre>",
          +"an asterisk of the edge which text follows at once"),

         (+"This comment follows the opening.| *| ",
          +"This comment follows the opening.",
          +"text which follows what opens the block"),

         --  A block with no edge.
         --
         (+"|   Text of the block|     indented more|   and back|",
          +"Text of the block|  indented more|and back",
          +"a block with no edge loses the blanks which its lines share"),

         (+"| * with an edge|   and without| ",
          +"with an edge|and without",
          +"lines with an edge and without"),

         --  A row of lines, each a comment of its own.
         --
         (+" Brief.| More of it.",
          +"Brief.|More of it.",
          +"a row of lines"),

         (+" **bold** begins the line| and more",
          +"**bold** begins the line|and more",
          +"two asterisks which text follows are text"),

         (+" *emphasis* here",
          +"*emphasis* here",
          +"an asterisk which text follows is text"),

         (+" not an edge| *word* in a row which has other lines| more",
          +"not an edge|*word* in a row which has other lines|more",
          +"an asterisk which text follows, where not every line begins with one"),

         (+" Items:| * one| * two",
          +"Items:|one|two",
          +"an item which an asterisk marks loses its mark"),

         --  What says nothing.
         --
         (+"",                 +"",   +"no text"),
         (+"   ",              +"",   +"blanks alone"),
         (+"|  | * | *| ",     +"",   +"an edge alone"),
         (+"@{",               +"",   +"the opening of a group"),
         (+"@}",               +"",   +"the closing of a group"),
         (+" \{",              +"",   +"the opening of a group, with a backslash"),

         (+"@{| the first member of the group",
          +"the first member of the group",
          +"the opening of a group ahead of a comment"),

         (+"|| * Text.|| *| *| ",
          +"Text.",
          +"lines of nothing around the text"),

         (+" One.|| Two.",
          +"One.||Two.",
          +"a line of nothing within the text"),

         (+" trailing   | blanks  ",
          +"trailing|blanks",
          +"blanks which end a line"),

         --  The commands of Doxygen.
         --
         (+" \brief Short.| \param x the x| uses \c code| \$ is no command",
          +"@brief Short.|@param x the x|uses \c code|\$ is no command",
          +"a command which begins a line is written with '@'"),

         (+" @param x the x",
          +"@param x the x",
          +"a command which is written with '@' stays"),

         (+"@param a the first|@param b the second",
          +"@param a the first|@param b the second",
          +"the comments of parameters, as the tool gathers them"),

         --  A plain comment ('-comments'): what stands between '/*' and '*/', or after the slashes of each line.
         --
         (+"|** CAPI3REF: Closing A Database|**|** The connection is closed.|",
          +"CAPI3REF: Closing A Database||The connection is closed.",
          +"a plain block whose edge is two asterisks, from the first column"),

         (+"---------------------| * Initialise the thing.| *--------------------",
          +"Initialise the thing.",
          +"the rules which box a comment in are left out"),

         (+"***********| * Text in a box of asterisks.| ***********",
          +"Text in a box of asterisks.",
          +"a box of asterisks"),

         (+" ======| A heading within.| ======| The text.",
          +"A heading within.|======|The text.",
          +"a rule which begins the text is left out, and one within it stays"),

         (+" Section| -------| Text of it.",
          +"Section|-------|Text of it.",
          +"a rule which underlines stays"),

         (+" --| two hyphens are no rule",
          +"--|two hyphens are no rule",
          +"a rule is of three or more"),

         (+" -=-=-=-| Text.",
          +"-=-=-=-|Text.",
          +"a line of two characters in turn is no rule"),

         (+" ----",            +"",   +"a rule alone")
        ];


   procedure check_the_Characters
   is
      use ada.Characters.Latin_1;

      UTF_8 : constant String := "caf" & Character'Val (16#C3#) & Character'Val (16#A9#) & " " & Character'Val (16#85#);
   begin
      check (c_Comments.Lines_of ("x" & HT & "y")                     = "x       y",   "a tab is the blanks to the next column of eight");
      check (c_Comments.Lines_of ("one" & LF & HT & "a" & LF & HT & "  b") = "one" & LF & "a" & LF & "  b", "tabs which begin lines are blanks which they share");
      check (c_Comments.Lines_of ("a" & FF & "b")                     = "a b",         "a form feed is a blank");
      check (c_Comments.Lines_of ("a" & VT & "b")                     = "a b",         "a vertical tab is a blank");
      check (c_Comments.Lines_of ("a" & NUL & "b" & DEL & "c")        = "a b c",       "any other control character is a blank");
      check (c_Comments.Lines_of ("one" & CR & LF & " two" & CR)      = "one" & LF & "two",   "a carriage return which ends a line is left out");
      check (c_Comments.Lines_of (UTF_8)                              = UTF_8,         "the bytes of UTF-8 are kept");
   end check_the_Characters;


   procedure check_the_long_Lines
   --
   --  A line of more characters than a compiler reads is divided, and loses nothing but the blank at which it is.
   --
   is
      use ada.Strings.fixed;

      Words   : constant String := 14_000 * "word ";       -- 70,000 characters.
      Solid   : constant String := 65_000 * "x";
      Divided : constant String := c_Comments.Lines_of (Words);
      Cut     : constant String := c_Comments.Lines_of (Solid);

      function longest_Line (Text : in String) return Natural
      is
         Longest : Natural  := 0;
         First   : Positive := Text'First;
      begin
         for Each in Text'Range
         loop
            if Text (Each) = LF
            then
               Longest := Natural'Max (Longest,  Each - First);
               First   := Each + 1;
            end if;
         end loop;

         return Natural'Max (Longest,  Text'Last - First + 1);
      end longest_Line;

      function with_Blanks (Text : in String) return String
      is
         Result : String := Text;
      begin
         for Each of Result
         loop
            if Each = LF
            then
               Each := ' ';
            end if;
         end loop;

         return Result;
      end with_Blanks;

      function less_Line_Feeds (Text : in String) return String
      is
         Result : unbounded_String;
      begin
         for Each of Text
         loop
            if Each /= LF
            then
               append (Result, Each);
            end if;
         end loop;

         return to_String (Result);
      end less_Line_Feeds;

   begin
      check (longest_Line (Divided) <= 30_000,                               "a long line is divided into lines which a compiler reads");
      check (Count (Divided, [1 => LF]) = 2,                                 "into no more lines than are needed");
      check (with_Blanks (Divided) = Words (Words'First .. Words'Last - 1),  "at blanks, and loses nothing else");
      check (Index (Divided, " " & LF) = 0 and Index (Divided, LF & " ") = 0, "no blank is left beside where it is divided");

      check (longest_Line (Cut) <= 30_000,                                   "a long line with no blank is divided");
      check (Count (Cut, [1 => LF]) = 2,                                     "into no more lines than are needed");
      check (less_Line_Feeds (Cut) = Solid,                                  "and loses nothing");

      check (c_Comments.Lines_of (30_000 * "x") = String'(30_000 * "x"),     "a line which a compiler reads is not divided");
   end check_the_long_Lines;


   procedure check_the_Comment_of_Ada
   is
      Lines : constant String := "one" & LF & LF & "  two";
   begin
      check (c_Comments.as_Ada ("") = "",                                  "no lines are no comment");
      check (c_Comments.as_Ada ("", Closed => True) = "",                  "nor are they where the comment is closed");

      check (c_Comments.as_Ada ("one") = "   --  one" & LF,                "a line is a comment of Ada, after three blanks");

      check (c_Comments.as_Ada (Lines) =   "   --  one"   & LF
                                         & "   --"        & LF
                                         & "   --    two" & LF,            "a line of nothing is the two hyphens alone");

      check (c_Comments.as_Ada (Lines, Indent => "         ") =   "         --  one"   & LF
                                                                & "         --"        & LF
                                                                & "         --    two" & LF,   "each line follows the indent which is asked");

      check (c_Comments.as_Ada ("one", Closed => True) =   "   --  one" & LF
                                                         & "   --"      & LF,                 "a closed comment ends with the two hyphens alone");

      check (c_Comments.as_Ada ("one", Indent => "") = "--  one" & LF,     "no indent");
   end check_the_Comment_of_Ada;

begin
   for Each of the_Table
   loop
      declare
         Made : constant String := c_Comments.Lines_of (L (to_String (Each.Text)));
      begin
         check (Made = L (to_String (Each.Lines)),
                to_String (Each.What) & (if Made = L (to_String (Each.Lines)) then "" else ":  '" & Made & "'"));
      end;
   end loop;

   check_the_Characters;
   check_the_long_Lines;
   check_the_Comment_of_Ada;

   finish;
end comments_Test;
