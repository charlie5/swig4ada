with
     strings.Binding,
     strings.Person,
     strings.Pointers,
     strings.string_view,
     strings.Token,

     swig,

     swig.std_Strings,
     interfaces.C.Strings,

     Checks;


procedure Tester
--
--  Strings of the C++ standard library: as parameters, results,
--  references and members of a class.
--
is
   use strings,
       strings.Binding,
       swig.std_Strings,
       interfaces.C,
       Checks;

begin
   parameters_and_results :
   declare
      Name   : aliased std_String := to_std_String (to_C ("world"));
      Result : aliased std_String;
   begin
      greet (Name'unchecked_Access, Result'unchecked_Access);
      check (to_Ada (Result) = "hello world",                       "a string is passed by reference and one returned by value");
      check (length_of (Result) = 11,                               "a string is passed by value");

      repeat (Name'unchecked_Access, 30, Result'unchecked_Access);
      check (Length (Result) = 150,                                 "a result too long to be held within the string itself");
      check (to_Ada (Result) (146 .. 150) = "world",                "whose characters are those which C++ made");

      destruct (Result);
      destruct (Name);
   end parameters_and_results;

   references :
   declare
      Text  : aliased std_String := to_std_String (to_C ("ab"));
      More  : aliased std_String := to_std_String (to_C ("cdef"));
   begin
      append_to (Text'unchecked_Access, More'unchecked_Access);
      check (to_Ada (Text) = "abcdef",                              "C++ changes a string of the caller through a reference");

      check (to_Ada (longest (Text'unchecked_Access, More'unchecked_Access).all) = "abcdef",   "a reference to a string is returned");
      check (longest (Text'unchecked_Access, More'unchecked_Access) = Text'unchecked_Access,  "which is the string of the caller");

      clear_it (Text'unchecked_Access);
      check (Length (Text) = 0,                                     "and through a pointer");

      destruct (More);
      destruct (Text);
   end references;

   strings_of_the_library :
   begin
      check (to_Ada (title.all) = "untitled",                       "a reference to a string of the library");
      assign (title_at.all, to_C ("named"));
      check (to_Ada (title.all) = "named",                          "which Ada changes through a pointer to it");
   end strings_of_the_library;

   members :
   declare
      Name       : aliased std_String  := to_std_String (to_C ("Ada"));
      City       : aliased std_String  := to_std_String (to_C ("London, which is a long way away"));
      the_Person : aliased Person.Item := Person.construct (Name'unchecked_Access, 36);
      Text       : aliased std_String;
   begin
      check (to_Ada (the_Person.name) = "Ada",                      "a string member, set by the constructor");
      check (the_Person.age = 36,                                   "the member between two strings");
      check (to_Ada (the_Person.city) = "nowhere",                  "and the string member after it");

      Person.move_to (the_Person, City'unchecked_Access);
      check (to_Ada (the_Person.city) = "London, which is a long way away",   "C++ changes a string member");

      Person.describe (the_Person, Text'unchecked_Access);
      check (to_Ada (Text) = "Ada of London, which is a long way away",       "a function of the class returns a string");
      check (to_Ada (Person.get_name (the_Person).all) = "Ada",     "and a reference to a member");

      assign (the_Person.name, to_C ("Countess"));
      check (Person.name_size (the_Person) = 8,                     "C++ reads a string member which Ada changed");
      check (total_length (the_Person'unchecked_Access) = 8 + 32,   "through a pointer to the object");

      destruct (Text);
      Person.destruct_0 (the_Person);
      destruct (City);
      destruct (Name);
   end members;

   a_string_by_another_Name :
   declare
      Text   : aliased std_String := to_std_String (to_C ("loud"));
      Result : aliased std_String;
   begin
      --  'string' (by 'using std::string;') and a typedef of 'std::string' are that type, so a function which
      --  returns one gives its result to an object of the caller, as one which returns a 'std::string' does.
      --
      shout (Text'unchecked_Access, Result'unchecked_Access);
      check (to_Ada (Result) = "loud!",                             "a string which is named through a 'using' declaration is returned by value");

      labelled (7, Result'unchecked_Access);
      check (to_Ada (Result) = "label 7",                           "and one which is named through a typedef");

      destruct (Result);
      destruct (Text);
   end a_string_by_another_Name;

   a_C_string_of_a_typedef_of_char :
   declare
      use interfaces.C.Strings;
      Text  : chars_ptr               := new_String ("four");
      Bytes : aliased   byte_t_Array  := [65, 66];
   begin
      check (String'(Value (motto)) = "ada",                        "a pointer to a typedef of 'char' is a 'chars_ptr', returned");
      check (count_of (Text) = 4,                                   "and passed");
      check (first_byte (strings.Pointers.byte_t_Pointer'(Bytes (0)'unchecked_Access)) = 65,
             "and one to a typedef of 'unsigned char' is a pointer to bytes");
      free (Text);
   end a_C_string_of_a_typedef_of_char;

   views_of_Strings :
   declare
      use type swig.bool;

      function "+" (the_View : in string_view.Item) return String
      is (interfaces.C.Strings.Value (string_view.data (the_View),
                                      string_view.size (the_View)));

      Text     : aliased  char_array       := to_C ("hello brave world");
      Start    : aliased  char_array       := to_C ("hello there");

      the_View : constant string_view.Item := string_view.construct (interfaces.C.Strings.to_chars_ptr (Text 'unchecked_Access));
      Hello    : constant string_view.Item := string_view.construct (interfaces.C.Strings.to_chars_ptr (Start'unchecked_Access), 5);

      Words    : aliased  string_view.Item_Array (0 .. 3);
      the_Token :         Token.Item;
   begin
      --  A view is a plain record of the pointer to some characters and their number, as GNU libstdc++ lays it out,
      --  which the wrapper checks. (Until 2026-11-29 there was no library file for it, and a function which takes
      --  one was left out: all of the matching of RE2, which takes its texts so.)
      --
      check (view_length (the_View) = 17,                           "a view of a string is passed by value");
      check (string_view.size (Hello) = 5,                          "and one is made of some of the characters of a text");
      check (+first_word (the_View) = "hello",                      "a view is returned by value, of a part of the text which no nul ends");
      check (begins_with (the_View, Hello) /= swig.bool'Val (0),    "and two are compared by C++");

      check (words_of (the_View, Words (0)'unchecked_Access, 4) = 3,   "an array of views which Ada declares is filled");
      check (+Words (1) = "brave" and +Words (2) = "world",            "each with a part of the text");

      the_Token := token_of (the_View, 7);
      check (+the_Token.text = "hello brave world",                 "a structure with a member which is a view is returned by value");
      check (the_Token.line = 7,                                    "and the member after the view is in its place");
   end views_of_Strings;

   named_from_the_outermost_Scope :     -- '::std::string', as the headers of some libraries write every name.
   declare
      Name   : aliased std_String := to_std_String (to_C ("world"));
      Result : aliased std_String;
      Short  : aliased outer_text_t;
   begin
      outer_greet (Name'unchecked_Access, Result'unchecked_Access);
      check (to_Ada (Result) = "hello world, from the outermost scope",   "a string which is named from the outermost scope is returned by value through 'Result'");

      outer_shout (Name'unchecked_Access, Short'unchecked_Access);
      check (to_Ada (Short) = "world!",                             "a typedef of one is the string, which is held within itself where it is short");
      check (outer_length (Short) = 6,                              "and one is passed by value");

      destruct (Short);
      destruct (Result);
      destruct (Name);
   end named_from_the_outermost_Scope;

   finish;
end Tester;
