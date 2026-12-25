with
     text_readers_c.Binding,
     text_readers_c.person,
     text_readers_c.person_part,
     text_readers_c.person_anonymous_2,
     text_readers_c.marked_t,
     text_readers_c.holder,

     interfaces.C.Strings,

     Checks;


procedure Tester
--
--  The variables and the members of C which hold a string, each read as a string of Ada ('-thicken') by a function
--  of its name, in the package 'Text' within the package which declares it: a structure of C is one which Ada makes,
--  and its parts and unions with no name have packages of their own.
--
is
   use text_readers_c,
       interfaces.C,
       Checks;

   use type interfaces.C.Strings.chars_ptr;

   Euro : constant Wide_Character := Wide_Character'Val (16#20AC#);

   package Text  renames text_readers_c.Text;
   package Bound renames text_readers_c.Binding.Text;

begin
   the_Variables :
   begin
      check (Text.title = "a title",                                           "a variable of C which points to a string is read as a 'String'");
      check (Text.title = interfaces.C.Strings.Value (text_readers_c.title),   "which is what the variable itself points to");
      check (Text.buffer = "",                                                 "one which is null is the string of no characters");
      check (Text.wide_title = "wide " & Euro,                                 "a pointer to wide characters is read as a 'Wide_String'");
      check (Bound.typed = "of a typedef",                                     "a variable of a typedef of the pointer is read, in the package which declares it");

      check (Text.name_buffer = "buffer",                                      "an array which is longer than its string is read up to its nul");
      check (Text.filled      = "abc",                                         "one which its string fills is read to its end");
      check (Text.nickname    = "nick",                                        "an array of a typedef is read");
      check (Text.wide_buffer = "wide",                                        "and one of wide characters");
      check (Text.version     = "1.2.3",                                       "and one whose length is not shown, up to its nul");

      text_readers_c.Binding.change;

      check (Text.title       = "another title",                               "a variable which C has changed is read as it then is");
      check (Text.buffer      = "a buffer",                                    "one which was null and no longer is");
      check (Text.name_buffer = "changed",                                     "an array which C has written into");
      check (Text.filled      = "ABC",                                         "and one which is still filled");

      text_readers_c.title := interfaces.C.Strings.new_String ("set by Ada");
      check (Text.title = "set by Ada",                                        "a variable which Ada has set is read as it then is");

      interfaces.C.Strings.free (text_readers_c.title);
      check (Text.title = "",                                                  "and as the string of no characters once Ada has freed it");
   end the_Variables;


   the_Members_of_a_Structure :
   declare
      Ann : aliased person.Item;
   begin
      text_readers_c.Binding.fill (Ann'unchecked_Access);

      check (person.Text.name      (Ann) = "ann",                              "a member which points to a string of C is read as a 'String'");
      check (person.Text.name      (Ann) = interfaces.C.Strings.Value (Ann.name),   "which is what the member itself points to");
      check (person.Text.nick      (Ann) = "",                                 "one which is null is the string of no characters");
      check (person.Text.wide_name (Ann) = "wide ann",                         "a pointer to wide characters is read as a 'Wide_String'");
      check (person.Text.typed     (Ann) = "ann, of a typedef",                "a member of a typedef of the pointer is read");
      check (person.Text.code      (Ann) = "A1",                               "an array is read up to its nul");
      check (person.Text.nickname  (Ann) = "annie",                            "one of a typedef is read");
      check (person.Text.wide_code (Ann) = "W1",                               "and one of wide characters");

      check (person_part.Text.inner (Ann.part) = "inner",                      "a member of a part with no name, in the package of the part");
      check (person_part.Text.tag   (Ann.part) = "TAGS",                       "and an array of it which is filled");
      check (person_anonymous_2.Text.line (Ann.anonymous_2) = "a line",        "a member of a union with no name, in the package of the union");

      Ann.name := interfaces.C.Strings.new_String ("bob");
      Ann.code := [others => 'x'];

      check (person.Text.name (Ann) = "bob",                                   "a member which Ada has set is read as it then is");
      check (person.Text.code (Ann) = "xxxxxxxx",                              "and so is an array which Ada has filled");

      check (String'(interfaces.C.Strings.Value (Ann.aliases (1))) = "b",      "a member which holds no string is as it was");
      check (Ann.age = 33,                                                     "and so is a number");

      interfaces.C.Strings.free (Ann.name);
   end the_Members_of_a_Structure;


   Structures_which_hold_others :
   declare
      the_Marked : aliased marked_t.Item := (label => interfaces.C.Strings.new_String ("a label"),
                                             mark  => [0 => 'M',  others => nul]);
      the_Holder : aliased holder.Item;
   begin
      check (marked_t.Text.label (the_Marked) = "a label",                     "a member of a structure which a typedef alone names");
      check (marked_t.Text.mark  (the_Marked) = "M",                           "and an array of it");

      text_readers_c.Binding.fill (the_Holder.owner'unchecked_Access);

      the_Holder.marked := the_Marked;
      the_Holder.note   := interfaces.C.Strings.null_Ptr;

      check (person.Text.name    (the_Holder.owner)  = "ann",                  "a member of a structure which another holds");
      check (marked_t.Text.label (the_Holder.marked) = "a label",              "and of a second");
      check (holder.Text.note    (the_Holder)        = "",                     "and one of the holder itself, which is null");

      interfaces.C.Strings.free (the_Marked.label);
   end Structures_which_hold_others;


   --  An array of characters holds its characters itself, and is set to a string of Ada by a procedure of 'Text'
   --  beside the function which reads it: a pointer has none.
   --
   Arrays_which_Ada_sets :
   declare
      Ann    : aliased person.Item;
      Raised : Boolean := False;
   begin
      text_readers_c.Binding.fill (Ann'unchecked_Access);

      Text.set_name_buffer ("set by Ada");

      check (Text.name_buffer = "set by Ada",                                  "a variable of C which is an array is set to a string of Ada");
      check (      text_readers_c.name_buffer (0)  = 's'
             and  text_readers_c.name_buffer (10) = nul
             and  text_readers_c.name_buffer (15) = nul,                       "with a nul in each element after it");

      Text.set_filled ("xyz");

      check (Text.filled = "xyz",                                              "one which the string fills has no nul");

      begin
         Text.set_filled ("wxyz");
      exception
         when Constraint_Error =>
            Raised := True;
      end;

      check (Raised,                                                           "and a longer string raises 'Constraint_Error'");
      check (Text.filled = "xyz",                                              "with nothing set");

      Text.set_nickname    ("nicky");
      Text.set_wide_buffer ("wide " & Euro);

      check (Text.nickname    = "nicky",                                       "an array of a typedef is set");
      check (Text.wide_buffer = "wide " & Euro,                                "and one of wide characters, to a 'Wide_String'");

      person.Text.set_code      (Ann, "B2");
      person.Text.set_nickname  (Ann, "");
      person.Text.set_wide_code (Ann, "W" & Euro);

      check (person.Text.code (Ann) = "B2" and Ann.code (2) = nul,             "a member of a structure of C is set");
      check (person.Text.nickname (Ann) = "" and Ann.nickname (0) = nul,       "one of a typedef to the string of no characters");
      check (person.Text.wide_code (Ann) = "W" & Euro,                         "and one of wide characters");

      person_part.Text.set_tag (Ann.part, "T");

      check (person_part.Text.tag (Ann.part) = "T" and Ann.part.tag (3) = nul, "a member of a part with no name is set, in the package of the part");
      check (person.Text.name (Ann) = "ann" and Ann.age = 33,                  "and what is beside them is as it was");
   end Arrays_which_Ada_sets;

   finish;
end Tester;
