package c_Comments
--
--  The comment which a header or an interface file has for a declaration, as the core's scanner keeps it where it is
--  asked to ('-doxygen', '-comments'), made the lines of a comment of Ada.
--
--  It depends on neither the language object nor the swig core, and so is tested apart from the tool
--  ('Examples/ada/testsuite/unit/comments').
--
is

   function Lines_of (the_Text : in String) return String;
   --
   --  The lines of a comment, less what marks it as one in C: each but the last is ended by a line feed, and none ends
   --  in a blank. "" where the comment says nothing.
   --
   --  'the_Text' is the comment as the scanner gives it: what stands between '/**' and '*/' (or after '/*!', and after
   --  the '<' of a comment which follows its declaration), or what follows '///' and '//!' of each line of a row of
   --  them, with a line feed between two. Which of the two forms it was, the text does not say. A plain comment is
   --  given likewise ('-comments'): what stands between '/*' and '*/', or what follows the slashes of each line, and
   --  those which stand together with a line feed between two.
   --
   --  A line loses the asterisks which begin it where a blank or its end follows them, with one blank after them, as
   --  the core's own translator of such a comment takes them for the left edge of a block (so an item of a list
   --  which is marked by an asterisk loses its mark, as it does there). Text which follows them at once keeps them
   --  ('**bold**', '*word*'), but for the one asterisk of a line of a block whose every line after its first begins
   --  with one (' *</pre>'): that is its edge too. The lines which had such an edge then lose
   --  the blanks which begin them all, and so do those which had none, by themselves: the first line is not counted
   --  among either, as it follows the opening of the comment, and loses every blank which begins it. A line which
   --  is indented beyond the others stays so.
   --
   --  A line which does no more than open or close a group of members ('@{', '@}') is left out, and so are
   --  the lines of nothing which begin and end the comment, and a rule there (three or more of one of '-', '=', '*',
   --  '#', '~', '_', '+' and '/', and nothing else), by which a comment is boxed in. A tab is as many blanks as bring it to the
   --  next column of eight from the start of its line, and any other control character is a blank, as a form feed or
   --  a vertical tab would end the comment of Ada. A command which begins a line and is written with a backslash is
   --  written with '@' ('\param' is '@param'), the two being one to Doxygen, and the latter what GNATdoc reads too.
   --  A line of more characters than a compiler reads is divided, at a blank where it has one.


   function as_Ada (the_Lines : in String;   Indent : in String  := "   ";
                                             Closed : in Boolean := False) return String;
   --
   --  The lines as a comment of Ada, each after 'Indent' and ended by a line feed: '--' and two blanks ahead of a line,
   --  and '--' alone for a line of nothing. 'Closed' ends the comment with such a line, as one which stands ahead of
   --  a declaration of a package ends. "" for no lines.

end c_Comments;
