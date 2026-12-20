with
     re2.Binding,
     re2.c_RE2,
     re2.Options,
     re2.Arg,
     re2.Set,
     re2.ErrorInfo,
     re2.string_view,
     re2.int_Vector,
     re2.named_Groups,
     re2.DFAStateCacheResetCallback_pointer,
     re2.DFASearchFailureCallback_pointer,

     Hooks,

     swig.std_Strings,
     interfaces.C.Strings,

     Checks;


procedure Tester
--
--  A binding to RE2, made from its own headers: an expression which is compiled in an object that Ada declares, and
--  which can be neither copied nor moved; the views of strings which it takes and fills; the strings, the vector and
--  the map of the standard library which it writes to and gives; a set of expressions; and the procedures of Ada
--  which RE2 calls when its automaton runs out of room.
--
is
   use re2,
       re2.Binding,
       interfaces.C,
       Checks;

   use type swig.bool,
            interfaces.Integer_64,
            c_RE2.ErrorCode,
            Set.ErrorKind,
            DFAStateCacheResetCallback_pointer.Item,
            DFASearchFailureCallback_pointer  .Item;

   package Strings renames swig.std_Strings;

   No : constant swig.bool := swig.bool'Val (0);


   --  A view of a string is the pointer to its characters and their number: it is made of a text which outlasts it,
   --  and read by its number, as its characters need end with no nul.
   --
   function View (the_Text : access char_array) return string_view.Item
   is (string_view.construct (interfaces.C.Strings.to_chars_ptr (the_Text.all'unrestricted_Access)));

   function "+" (the_View : in string_view.Item) return String
   is (interfaces.C.Strings.Value (string_view.data (the_View),
                                   string_view.size (the_View)));

   Address  : aliased char_array := to_C ("(\w+)@(\w+)\.com");
   Mail     : aliased char_array := to_C ("write to user@example.com today");
   Swapped  : aliased char_array := to_C ("\2:\1");
   Starred  : aliased char_array := to_C ("*");
   Dotted   : aliased char_array := to_C ("1.5");

   Setting  : aliased char_array := to_C ("(\w+):(\d+)");
   Width    : aliased char_array := to_C ("width:42");

   Dated    : aliased char_array := to_C ("(?P<year>\d+)-(?P<month>\d+)");
   Unclosed : aliased char_array := to_C ("a(b");
   Word     : aliased char_array := to_C ("hello");
   Shout    : aliased char_array := to_C ("HELLO WORLD");

   Foo      : aliased char_array := to_C ("foo");
   Bar      : aliased char_array := to_C ("ba+r");
   Baar     : aliased char_array := to_C ("a baar b");

begin
   an_Expression :
   declare
      the_RE : aliased c_RE2.Item := c_RE2.construct (View (Address'Access));
   begin
      --  An expression is 152 bytes of C++, with three bit-fields, a string and three flags of Abseil among its
      --  private members: its record is laid out by the tool, and the wrapper checks it against the class.
      --
      check (c_RE2.ok (the_RE) /= No,                                 "an expression is compiled in an object which Ada declares");
      check (Strings.to_Ada (c_RE2.pattern (the_RE).all) = "(\w+)@(\w+)\.com",
                                                                      "and gives its pattern, a string of the standard library");
      check (c_RE2.NumberOfCapturingGroups (the_RE) = 2,              "and the number of its groups");
      check (c_RE2.error_code (the_RE) = c_RE2.NoError,               "and no error, which C++ reads from a bit-field");

      matching :
      declare
         Found : aliased string_view.Item_Array (0 .. 2);
      begin
         check (c_RE2.Match (the_RE, View (Mail'Access),
                             0, Mail'Length - 1,
                             c_RE2.UNANCHORED,
                             Found (0)'unchecked_Access, 3) /= No,    "it finds a match in a text which is given as a view");
         check (+Found (0) = "user@example.com",                      "and fills an array of views which Ada declares: the whole of the match");
         check (+Found (1) = "user",                                  "its first group");
         check (+Found (2) = "example",                               "and its second, each a part of the text and ended by no nul");
      end matching;

      rewriting :
      declare
         the_Text : aliased Strings.std_String := Strings.to_std_String (to_C ("user@example.com and admin@example.com"));
         Quoted   : aliased Strings.std_String := Strings.to_std_String;
         Taken    : aliased Strings.std_String := Strings.to_std_String;
      begin
         check (c_RE2.Replace (the_Text'unchecked_Access, the_RE'unchecked_Access, View (Swapped'Access)) /= No,
                                                                      "the first match in a string of the caller is replaced");
         check (Strings.to_Ada (the_Text) = "example:user and admin@example.com",
                                                                      "by a rewriting of its groups");
         check (c_RE2.GlobalReplace (the_Text'unchecked_Access, the_RE'unchecked_Access, View (Starred'Access)) = 1,
                                                                      "and every match which is left, of which there is one");
         check (Strings.to_Ada (the_Text) = "example:user and *",     "which leaves the string so");

         check (c_RE2.Extract (View (Mail'Access), the_RE'unchecked_Access, View (Swapped'Access), Taken'unchecked_Access) /= No,
                                                                      "a match is taken out of a text");
         check (Strings.to_Ada (Taken) = "example:user",              "into another string of the caller");

         c_RE2.QuoteMeta (View (Dotted'Access), Quoted'unchecked_Access);
         check (Strings.to_Ada (Quoted) = "1\.5",                     "and a function which returns a string by value gives it in the string of the caller");

         Strings.destruct (the_Text);
         Strings.destruct (Quoted);
         Strings.destruct (Taken);
      end rewriting;

      c_RE2.destruct (the_RE);
   end an_Expression;

   what_a_Match_fills :
   declare
      the_RE     : aliased c_RE2.Item         := c_RE2.construct (View (Setting'Access));
      the_Name   : aliased Strings.std_String := Strings.to_std_String;
      the_Number : aliased int                := 0;

      --  An argument of a match is made from the pointer to what it fills, by a constructor which the interface file
      --  adds for each type, as C++ chooses an instance of a constructor template by that type.
      --
      name_Arg   : aliased Arg.Item := Arg.construct (the_Name  'unchecked_Access);
      number_Arg : aliased Arg.Item := Arg.construct (the_Number'unchecked_Access);

      the_Args   : aliased Arg.Pointer_Array (0 .. 1) := [name_Arg  'unchecked_Access,
                                                          number_Arg'unchecked_Access];
   begin
      check (c_RE2.FullMatchN (View (Width'Access), the_RE'unchecked_Access, the_Args (0)'unchecked_Access, 2) /= No,
                                                                      "a match is given an array of pointers to its arguments");
      check (Strings.to_Ada (the_Name) = "width",                     "and fills a string of Ada's through the first");
      check (the_Number = 42,                                         "and a number through the second, which RE2 reads from the text");

      Strings.destruct (the_Name);
      c_RE2  .destruct (the_RE);
   end what_a_Match_fills;

   the_Groups_of_an_Expression :
   declare
      the_RE : aliased c_RE2.Item         := c_RE2.construct (View (Dated'Access));
      Month  : aliased Strings.std_String := Strings.to_std_String (to_C ("month"));
      Fanout : aliased int_Vector.Item    := int_Vector.construct;

      Groups : constant named_Groups.Pointer := c_RE2.NamedCapturingGroups (the_RE);
   begin
      check (named_Groups.size (Groups.all) = 2,                      "the groups of an expression by their names are a map of the standard library");
      check (named_Groups.get  (Groups.all, Month'unchecked_Access).all = 2,
                                                                      "which gives the number of a group by its name");
      check (c_RE2.ProgramFanout (the_RE, Fanout'unchecked_Access) >= 0,
                                                                      "and a vector of the caller is written to");
      check (int_Vector.size (Fanout) > 0,                            "which then holds the numbers");

      int_Vector.destruct (Fanout);
      Strings   .destruct (Month);
      c_RE2     .destruct (the_RE);
   end the_Groups_of_an_Expression;

   the_Options_of_an_Expression :
   declare
      Quietly : aliased Options.Item := Options.construct (Quiet);     -- A plain record, which a constructor of C++ gives.
      Loosely : aliased Options.Item := Options.construct;
   begin
      Options.set_case_sensitive (Loosely, No);

      declare
         Broken   : aliased c_RE2.Item := c_RE2.construct (View (Unclosed'Access), Quietly'unchecked_Access);
         any_Case : aliased c_RE2.Item := c_RE2.construct (View (Word'Access),     Loosely'unchecked_Access);
      begin
         check (c_RE2.ok (Broken) = No,                               "an expression which cannot be compiled says so");
         check (c_RE2.error_code (Broken) = c_RE2.ErrorMissingParen,  "and why, by a literal of an enumeration which is held in a bit-field");
         check (Strings.to_Ada (c_RE2.error (Broken).all) /= "",      "and in words");
         check (Options.log_errors (c_RE2.options (Broken).all) = No, "the options which it was given are a member of it, which is reached by reference");

         check (c_RE2.PartialMatchN (View (Shout'Access), any_Case'unchecked_Access, null, 0) /= No,
                                                                      "and an option which Ada set is followed");
         c_RE2.destruct (Broken);
         c_RE2.destruct (any_Case);
      end;
   end the_Options_of_an_Expression;

   a_Set_of_Expressions :
   declare
      the_Options : aliased Options.Item       := Options.construct;
      the_Set     : aliased Set.Item           := Set.construct (the_Options'unchecked_Access, c_RE2.UNANCHORED);
      the_Error   : aliased Strings.std_String := Strings.to_std_String;
      Matched     : aliased int_Vector.Item    := int_Vector.construct;
      the_Info    : aliased ErrorInfo.Item     := (kind => Set.kInconsistent);
   begin
      --  A set can only be moved, and holds a vector of pairs, which it names by a typedef of its own, and a pointer
      --  which owns its program. A function of it takes a pointer to a structure which is nested in it, and which
      --  has a member of an enumeration of the set. (Until 2026-11-29 the specs of the two named each other, and
      --  did not compile.)
      --
      check (Set.Add (the_Set, View (Foo'Access), the_Error'unchecked_Access) = 0,     "an expression is added to a set which Ada declares");
      check (Set.Add (the_Set, View (Bar'Access), the_Error'unchecked_Access) = 1,     "and another");
      check (Set.Size (the_Set) = 2,                                                   "which then has two");
      check (Set.Compile (the_Set) /= No,                                              "and is compiled");

      check (Set.Match (the_Set, View (Baar'Access), Matched'unchecked_Access, the_Info'Access) /= No,
                                                                                       "it matches a text");
      check (int_Vector.size (Matched) = 1 and then int_Vector.get (Matched, 0).all = 1,
                                                                                       "and gives the numbers of the expressions which matched, in a vector of the caller");
      check (the_Info.kind = Set.kNoError,                                             "and what went wrong, which is nothing, in a structure of the caller");

      int_Vector.destruct (Matched);
      Strings   .destruct (the_Error);
      Set       .destruct (the_Set);
   end a_Set_of_Expressions;

   what_RE2_calls :
   declare
      --  A text of forty thousand letters, each an 'a' or a 'b', which an expression that asks for a 'c' sixteen
      --  letters after an 'a' cannot match: its automaton has too many states for the room which it is given.
      --
      the_Text : aliased char_array := [0 .. 40_000 => 'a'];
      Seed     : interfaces.Unsigned_32 := 1;

      Ending   : aliased char_array := to_C ("(a|b)*a(a|b){16}c");
      Tightly  : aliased Options.Item := Options.construct (Quiet);

      use type interfaces.Unsigned_32;
   begin
      for Each of the_Text
      loop
         Seed := Seed * 1_103_515_245 + 12_345;
         Each := (if (interfaces.Shift_Right (Seed, 16) and 1) = 1 then 'a' else 'b');
      end loop;

      the_Text (the_Text'Last) := nul;

      --  The hooks of RE2 are declared by an alias of a function type ('using Callback = void (const T&);'), and
      --  take a pointer to it. (Until 2026-11-29 the parser of the core took the parameters off such an alias, in
      --  every language, so that it was one of 'void', and no procedure of Ada could be given.)
      --
      SetDFAStateCacheResetHook (Hooks.on_Reset'Access);
      SetDFASearchFailureHook   (Hooks.on_Failure'Access);

      check (GetDFAStateCacheResetHook = Hooks.on_Reset'Access,       "a procedure of Ada is given as a hook, and is the one which is held");
      check (GetDFASearchFailureHook   = Hooks.on_Failure'Access,     "as is another");

      Options.set_max_mem (Tightly, 2 ** 16);

      declare
         the_RE : aliased c_RE2.Item := c_RE2.construct (View (Ending'Access), Tightly'unchecked_Access);
      begin
         check (c_RE2.PartialMatchN (View (the_Text'Access), the_RE'unchecked_Access, null, 0) = No,
                                                                      "an expression with too little room finds no match, by its slower means");
         check (Hooks.Resets   >= 1,                                  "and RE2 called the procedure of Ada when it emptied its automaton");
         check (Hooks.Budget    > 0,                                  "with a structure which says how much room it had");
         check (Hooks.Failures >= 1,                                  "and the other when the automaton gave up");
         check (Hooks.is_Told,                                        "the expression is in a variable of which each thread has its own");

         c_RE2.destruct (the_RE);
      end;

      SetDFAStateCacheResetHook (null);
      SetDFASearchFailureHook   (null);
   end what_RE2_calls;

   finish;
end Tester;
