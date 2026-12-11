with
     directives.Binding,
     directives.Sensor,
     directives.Reading,
     directives.Token,
     directives.Press,
     directives.Tally,
     directives.Portion,

     swig,
     interfaces.C.Strings,

     Checks;


procedure Tester
--
--  Directives which change a binding: '%rename', '%ignore', '%immutable',
--  '%apply', '%inline' and '%constant', and names which Ada cannot use as they are.
--
is
   use directives,
       directives.Binding,
       interfaces.C,
       Checks;

   use type swig.bool;

begin
   renamed :
   declare
      the_Sensor : aliased Sensor.Item := Sensor.construct (4);
      Larger     : aliased Sensor.Item := Sensor.construct (9);
   begin
      check (new_name (1) = 2,                                      "a function which is renamed");
      check (Sensor.sample (the_Sensor) = 40,                       "a member function which is renamed");
      check (Sensor.less_than (the_Sensor, Larger'unchecked_Access) = swig.bool'Val (1),   "an operator which is given a name");
      check (Sensor.element (the_Sensor, 3) = 7,                    "the index operator");
      check (Sensor.negated (the_Sensor).id = -4,                   "an operator which returns the class by value");
   end renamed;

   ignored :
   declare
      the_Sensor  : aliased Sensor.Item  := Sensor.construct (7);
      the_Reading : aliased Reading.Item := (raw => 1, hidden_detail_storage => 0, value => 2.5);
   begin
      --  An ignored member is absent from the binding, but its storage remains,
      --  so that the members which follow it are where C++ has them.
      --
      check (Sensor.sample (the_Sensor) = 70,                       "C++ sets a member which follows an ignored one");
      check (Sensor.get_Last (the_Sensor) = 70,                     "and reads it back");
      check (the_Sensor.last = 70,                                  "and Ada reads it where C++ has it");
      check (the_Reading.value = 2.5,                               "a structure with an ignored member");
      check (SHOWN_LIMIT = 6,                                       "a constant beside one which is ignored");
   end ignored;

   names :
   declare
      the_Sensor : aliased Sensor.Item := Sensor.construct (1);
   begin
      check (a_end (2) = 4,                                         "a function whose name is a reserved word of Ada");
      check (a_leading (2) = 6,                                     "a name which begins with an underscore");
      check (trailing_a (2) = 8,                                    "a name which ends with one");
      check (double_a_under (2) = 10,                               "a name with two together");
      check (Sensor.the_begin (the_Sensor) = 1,                     "a member function whose name is a reserved word");
      check (Sensor.the_type (the_Sensor) = 2,                      "and another");
   end names;

   names_of_the_later_reserved_Words :
   declare
      the_Portion : aliased Portion.Item := (the_some => 3, the_parallel => 4);
   begin
      --  'some' is a reserved word since Ada 2012, and 'parallel' since Ada 2022. (Until 2026-12-11 the tool knew
      --  neither: a declaration which C names 'some' was written by that name, in a spec which did not compile.)
      --
      check (the_some (2) = 12,                                     "a function whose name is a reserved word of Ada 2012");
      check (share_of (the_some) = 1 and Share'Pos (the_some) = 1,  "a literal of that name");
      check (portion_sum (the_Portion'unchecked_Access) = 7,        "members which are named by it, and by the word of Ada 2022");
      check (Portion.more (the_Portion, the_some => 5) = 8,         "and a parameter");

      the_parallel := 9;
      check (read_parallel = 9,                                     "a variable whose name is the reserved word of Ada 2022");
   end names_of_the_later_reserved_Words;

   others_directives :
   declare
      Sum, Product : aliased int;
      Data         : aliased swig.unsigned_char_Array := [10, 20, 200];
   begin
      check (added_here (1) = 101,                                  "a function which the interface file adds");
      check (ANSWER = 42,                                           "a constant which the interface file adds");

      output_pair (6, Sum'unchecked_Access, Product'unchecked_Access);
      check (Sum = 12 and Product = 36,                             "results through pointers, and a parameter named 'in'");

      check (sum_bytes (Data (0)'unchecked_Access, 3) = 230,        "a parameter whose typemap is applied from another type");
      check (checked (5) = 5,                                       "a plain function among them");
   end others_directives;

   new_Objects :
   declare
      use type interfaces.C.Strings.chars_ptr;
      use type Token.Pointer;

      the_Text  : constant interfaces.C.Strings.chars_ptr := new_text (4);
      a_Text    : constant interfaces.C.Strings.chars_ptr := new_text;
      the_Token : constant Token.Pointer                  := new_token (7);
      the_Press : aliased  Press.Item                     := Press.construct;
   begin
      --  The address sanitizer, which each case is run under, fails the case for an object which is not freed, and for
      --  one which is freed otherwise than it was made. (Until 2026-11-28 the 'newfree' typemap of such a function was
      --  dropped, and the binding had nothing which frees its result.)
      --
      check (String'(interfaces.C.Strings.Value (the_Text)) = "aaaa",   "a function which '%newobject' marks gives its caller a new string");
      free_new_text (the_Text);
      free_new_text (a_Text);
      check (True,                                                  "which 'free_<function>' frees as its typemap says, whichever form made it");

      check (the_Token.number = 7 and tokens_alive = 1,             "and one gives a new object of a class");
      free_new_token (the_Token);
      check (tokens_alive = 0,                                      "which a typemap of the interface file deletes");

      declare
         Printed : constant interfaces.C.Strings.chars_ptr := Press.print (the_Press);
         Stamped : constant interfaces.C.Strings.chars_ptr := Press.stamp;
      begin
         check (String'(interfaces.C.Strings.Value (Printed)) = "a" and String'(interfaces.C.Strings.Value (Stamped)) = "aaaaa",
                                                                    "a member function and a static one give new strings");
         Press.free_print (Printed);
         Press.free_stamp (Stamped);
         check (the_Press.made = 1,                                 "each of which has its own procedure in the package of its class");
      end;

      declare
         use type Tally.Pointer;
         the_Tally : constant Tally.Pointer := new_tally;
      begin
         --  (A first form of the procedure ran what the core gives for the typemap, which for such a class is the
         --  code that adds the reference: it added a second, and the object was never freed.)
         --
         check (the_Tally.references = 1 and tallies_alive = 1,     "a new object of a class which is counted has a reference for its caller");
         free_new_tally (the_Tally);
         check (tallies_alive = 0,                                  "which its procedure gives back, and the object deletes itself");
      end;
   end new_Objects;

   a_typemap_which_nothing_seeks :
   declare
      use type interfaces.C.int;

      the_Span : constant Span := 5;     -- Each is the type which its declaration gives, an 'int' and a 'short',
      the_Step : constant Step := 7;     -- and not the 'long' which a typemap of the interface names for it.
   begin
      check (wider (the_Span, the_Step) = 12 and Span'Size = interfaces.C.int'Size and Step'Size = interfaces.C.short'Size,
                                                                    "a typemap of a kind which nothing seeks changes nothing");
   end a_typemap_which_nothing_seeks;

   finish;
end Tester;
