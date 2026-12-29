with
     string_forms.Binding,
     string_forms.Named,
     string_forms.Person,
     string_forms.Node,
     string_forms.Edge,

     Overriders,

     swig,
     interfaces.C.Strings,

     Checks;


procedure Tester
--
--  The forms of subprograms which take and return a 'String' ('-thicken'): each is beside the subprogram itself,
--  which takes and returns a pointer, and has its name.
--
is
   use string_forms,
       string_forms.Binding,
       interfaces.C,
       interfaces.C.Strings,
       Checks;

   use type swig.bool;

begin
   functions :
   declare
      Shouted : constant String := shout ("quiet");
   begin
      check (greet ("world") = "hello world",                          "a string is given and one returned");
      check (Shouted = "QUIET",                                         "a pointer to characters which are not constant is a string too");
      check (Shouted'First = 1,                                         "a result begins at one");

      note ("noted");
      check (noted = "noted",                                           "a procedure takes a string");
      check (count ("abc", "de", 10) = 15,                              "two strings beside a number");
      check (padded ("abc") = 10,                                       "a function of fewer arguments has a form too");
      check (padded ("abc", 2) = 3,                                     "and the one of them all");
      check (echo ("named") = "named",                                  "a typedef of a string is one");
      check (odd_names ("a", "b", "c", "d", 5) = "a/b/c/d/5",           "parameters of the names which a body names");
      check (pick ("x") = "one x",                                      "an overload which takes a string");
      check (pick ("x", 3) = "two x3",                                  "one which takes a string and a number");
      check (pick (4) = 5,                                              "and one which takes no string, and has no such form");
   end functions;


   null_and_empty :
   declare
      Nothing_given : constant String := nothing;
      Blank_given   : constant String := blank;
   begin
      check (Nothing_given = "",                                        "a null result is the empty string");
      check (Blank_given   = "",                                        "as a result of no characters is");
      check (nothing = null_Ptr,                                        "the function itself returns the null pointer");
      check (blank  /= null_Ptr,                                        "and a pointer for a result of no characters");
      check (length_of ("") = 0,                                        "the empty string is given as a string of no characters");
      check (greet ("") = "hello ",                                     "which C++ reads as one");
   end null_and_empty;


   what_C_is_given :
   declare
      Long    : constant String (1 .. 100_000) := [others => 'x'];
      Alpha   : constant String (11 .. 36)     := "abcdefghijklmnopqrstuvwxyz";
      Marked  : constant String                := [1 => Character'Val (233), 2 => Character'Val (128), 3 => 'z'];
      Cut     : constant String                := "ab" & ASCII.NUL & "cd";
   begin
      check (length_of (Long) = 100_000,                                "a long string is given whole");
      check (echo (Long) = Long,                                        "and returned whole");
      check (echo (Alpha (13 .. 15)) = "cde",                           "a slice is given as its own characters");
      check (length_of (Alpha (13 .. 15)) = 3,                          "and ends where it ends");
      check (byte_of (Marked, 0) = 233 and byte_of (Marked, 1) = 128,   "a character above 127 is given as its byte");
      check (echo (Marked) = Marked,                                    "and returned as it");
      check (length_of (Cut) = 2,                                       "C reads a string up to its first nul");
   end what_C_is_given;


   results_which_the_caller_owns :
   declare
      First : chars_ptr := new_String ("grace");
      Last  : chars_ptr := new_String ("hopper");
      Made  : chars_ptr;
   begin
      check (live_names = 0,                                            "no result is made yet");
      check (make_name ("ada", "lovelace") = "ada lovelace",            "a result which the caller owns is returned as a string");
      check (live_names = 0,                                            "and is freed by the form which copied it");

      Made := make_name (First, Last);
      check (String'(Value (Made)) = "grace hopper",                    "the function itself returns the pointer");
      check (live_names = 1,                                            "which is the caller's to free");

      free_make_name (Made);
      check (live_names = 0,                                            "by the procedure of the function");

      free (First);
      free (Last);
   end results_which_the_caller_owns;


   the_functions_themselves :
   declare
      Name : chars_ptr := new_String ("thin");
   begin
      check (String'(Value (greet (Name))) = "hello thin",              "the function which takes a pointer is beside its form");
      check (count (Name, Name, 0) = 8,                                 "as is one which returns a number");

      note (Name);
      check (String'(Value (noted)) = "thin",                           "and a procedure");

      free (Name);
   end the_functions_themselves;


   classes :
   declare
      Name     :         chars_ptr   := new_String ("ann");
      Ann      : aliased Person.Item := Person.construct (Name);
      Ann_view : constant Named.Pointer := Ann'unchecked_Access;
   begin
      check (Ann.title = "ann",                                              "a pure virtual function has a form, which reaches the override");
      check (String'(Value (Ann.title)) = "ann",                             "the override itself returns the pointer");
      check (Ann.speak ("hi") = "ann says hi",                               "a virtual function");
      check (Ann.describe ("is ") = "is ann",                                "a function which is not virtual");
      check (Named.kind = "named",                                           "a function of the class with no object");
      check (Boolean (Ann.take ("yes")) and not Boolean (Ann.take ("no")),   "a virtual function which returns no string");
      check (Boolean (Named.Take (who => Ann_view, word => "yes")),          "a function of its name which takes the object as a pointer");
      check (Ann.echoed ("ab", 3) = "ababab",                                "a virtual function which is declared after those with a form");
      check (Ann.loudness = 2,                                               "as is one with none: each keeps its place");
      check (Ann.motto ("ada") = "ann on ada",                               "a virtual function which the derived class adds");

      check (Ann.copy_title = "ann",                                    "a member function whose result the caller owns");
      check (live_names = 0,                                            "which its form frees");

      Ann.rename ("anne");
      check (Ann.title = "anne",                                        "a procedure of the class");

      Ann.set_name ("annette");
      check (Ann.name = "annette",                                      "a member which is an array of characters is set and read as a string");

      check (have_speak (Ann_view, "ho") = "annette says ho",           "a function which takes an object and a string");

      free (Name);
   end classes;


   overrides_of_Ada :
   declare
      Name       :         chars_ptr       := new_String ("lou");
      Word       :         chars_ptr       := new_String ("psst");
      Lou        : aliased Overriders.Loud := (Person.construct (Name) with null record);
      Lou_view   : constant Named.Pointer  := Lou'unchecked_Access;
   begin
      check (Lou.speak ("hey") = "HEY!",                                "the form of a virtual function reaches an override of Ada");
      check (have_speak (Lou_view, "hey") = "HEY!",                     "as C++ does");
      check (String'(Value (Lou.speak (Word))) = "PSST!",               "the override itself takes and returns a pointer");
      check (Lou.title = "lou",                                         "what the type does not override is that of its class");
      check (Lou.echoed ("x", 2) = "xx",                                "through each place of the vtable");
      check (Lou.loudness = 11 and have_volume (Lou_view) = 11,         "an override of a function which is declared after the forms is in its place");

      free (Name);
      free (Word);
   end overrides_of_Ada;


   a_ring_of_classes :
   declare
      the_Node : constant Node.Item := (id => 7);
      the_Edge : constant Edge.Item := Node.to (the_Node, "abc");
   begin
      check (the_Edge.from = 7 and the_Edge.weight = 3,                 "a function of a structure returns another by value");
      check (Edge.far_end (the_Edge, "xy").id = 12,                          "which returns the first: one is seen through a limited view");
   end a_ring_of_classes;


   forms_which_differ_as_two_Types_of_one_Type_of_the_Model :
   begin
      check (         weighed ("abc", double'(1.0))      = 203
             and then weighed ("abc", long_double'(1.0)) = 303,         "two functions which differ as a 'double' and a 'long double' do each have their form");
      check (         flagged ("abc", wchar_t'('a'))     = 403
             and then flagged ("abc", char16_t'('a'))    = 503,         "as have two which differ as a 'wchar_t' and a 'char16_t' do");
      check (         String'(grade (double'(1.0)))      = "double"
             and then String'(grade (long_double'(1.0))) = "long double",
                                                                        "and two which return a string");
   end forms_which_differ_as_two_Types_of_one_Type_of_the_Model;

   finish;
end Tester;
