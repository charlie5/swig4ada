with
     macro_forms.Binding,
     macro_forms.Released,

     swig,
     interfaces.C.Strings,

     Checks;


procedure Tester
--
--  The expansion of macros, where the core's preprocessor was unlike a compiler: an argument which holds the name of a
--  parameter, a line which goes on to a comment, a raw string, and a macro which names another that is then called.
--  (Found by the GUI of the tool, 2026-12-19, which drafts an interface of any header of a machine.)
--
is
   use macro_forms,
       macro_forms.Binding,
       interfaces,
       Checks;

   use type C.int,
            C.unsigned_long,
            swig.bool;


   function Text (Pointer : in C.Strings.chars_ptr) return String
     renames C.Strings.Value;

begin
   an_Argument_is_put_in_once :
   begin
      check (sum_in_c    = 21,                                       "an argument of the name of a later parameter is put in, and not replaced again");
      check (SUM_OF_B    = 21,                                       "in a constant, too");
      check (swapped_in_c = 27   and SWAPPED_SUM = 27,               "where the parameters of two macros cross");

      check (CODE        = code_in_c,                                "a character constant which is an argument is kept as it is");
      check (CODE        = 16#3162_6D64#,                            "to the value which its four letters have");
      check (LETTER_OF_B = letter_in_c   and LETTER_OF_B = 2_008,    "a character constant of the body is none of its parameters");
      check (LENGTH_OF_B = length_in_c   and LENGTH_OF_B = 8,        "nor is what a string of the body holds");

      check (b_a         = 5,                                        "two arguments are joined to a name");
      check (Text (A_TEXT_OF_B) = "b-a",                             "and each is made a string");
   end an_Argument_is_put_in_once;


   a_Line_which_goes_on_to_a_Comment :
   begin
      check (TEN = 10   and ELEVEN = 11   and ten_and_eleven = 21,   "a line which goes on to a comment has the value before it");
      check (Text (TEN_AS_TEXT)    = "10",                           "which is made a string");
      check (Text (ELEVEN_AS_TEXT) = "11",                           "where an empty line and two comments follow");
   end a_Line_which_goes_on_to_a_Comment;


   a_raw_String :
   begin
      check (Boolean (is_punct (C.char'('"')))   and Boolean (is_punct (C.char'('\'))),   "a raw string holds a quote, and what follows it");
      check (not Boolean (is_punct (C.char'('a'))),                                       "and no more than that");
      check (raw_length                  = 5,                                             "one with a delimiter ends at that");
      check (Text (a_raw_argument)       = "an ""argument"", and (a comma",               "and one is the argument of a macro");
   end a_raw_String;


   the_Name_of_a_Macro :
   begin
      check (picked (4)     = 10,                                    "a macro which expands to the name of another calls that with what follows");
      check (DOUBLED_VALUE  = 42,                                    "in a constant, too");
      check (DEFERRED_VALUE = 8,                                     "where an argument names the macro");
      check (NESTED_VALUE   = 8,                                     "and where one call stands in another");
   end the_Name_of_a_Macro;


   Arguments_over_Lines :
   begin
      check (chosen = 31,                                            "the name of a macro is called where the arguments which gave it go over lines");
      check (commented = 32,                                         "and where a comment stands ahead of what it is called with");
      check (TWICE_7 = 14   and TWICE_8 = 16,                        "as any macro is");
      check (Text (OVER_LINES) = "one and two",                      "an argument which goes over lines is made a string of one line");
      check (Text (text_over_lines) = "one and two",                 "in a function, too");
      check (given_a = 2   and given_bb = 13   and given_ccc = 4,    "a sequence with an element on each line is gone through");
      check (given_vvvvvvvvvvvvvvvvvvvvvv = 33,                      "to its end");
   end Arguments_over_Lines;


   Strings_of_Arguments :
   declare
      use C.Strings;
      quoted : chars_ptr := new_String (Text (QUOTED_CONSTANT));
      header : chars_ptr := new_String (Text (HEADER_CONSTANT));
   begin
      check (Text (QUOTED_CONSTANT) = """a"" 'c'" and compared_with (quoted) = 1,
                                                                     "an argument which holds a string is made a string as C makes it");
      check (Text (HEADER_CONSTANT) = "b/list20.hpp" and compared_with (header) = 2,
                                                                     "and a macro whose value begins on the next line has no blank ahead of it");
      check (NUMBER_ON_THE_NEXT_LINE = 20,                           "as a number has none");
      check (Text (quoted_text) = "say (""a\n"", 'b', '""', '\\')",  "which is what C++ has too");
      free (quoted);
      free (header);
   end Strings_of_Arguments;


   Sizes_of_Expressions :
   begin
      check (SIZE_OF_TABLE  = size_as_compiled (0),                  "the size of a variable, with no brackets");
      check (ROWS_OF_TABLE  = size_as_compiled (1),                  "the elements of an array, by the size of the first");
      check (SIZE_OF_LONG   = size_as_compiled (2),                  "the size of a number");
      check (SIZE_OF_SIZE   = size_as_compiled (3),                  "that of a size");
      check (SIZE_OF_TEXT   = size_as_compiled (4),                  "and that of a text");
      check (SIZES_OF_INT   = size_as_compiled (5),                  "a size among names");
      check (SIZE_OF_POINTS = size_as_compiled (6),                  "the elements of an array of structures, which the wrapper gives");
      check (SIZES_OF_POINT = size_as_compiled (7),                  "as it does the size of one among names");
   end Sizes_of_Expressions;


   check (after_the_macros = 99,                                     "what follows them all is bound");


   check (joined_by_the_tool = joined_of and joined_of = 6,   "a macro within its own expansion, joined to another word");
   check (keyword_t'Enum_Rep (keyword_defined) = 4,           "the word 'defined' outside a conditional");


   check (not_grouped    = grouped_of (0) and not_grouped   = 0,    "a macro whose text begins a call which what follows ends");
   check (is_grouped     = grouped_of (1) and is_grouped    = 1,    "and one which tells brackets by it");
   check (grouped_twice  = grouped_of (2) and grouped_twice = 1,    "and two pairs of them");
   check (begun_and_done = grouped_of (3),                          "and a call which the text of the header ends");


   a_Define_of_SWIG_whose_Text_is_called :
   declare
      the_Released : Released.Item;
   begin
      the_Released.count := 41;

      check (picked_by_the_tool = 33 and picked_by_percent = 32,     "a '%define' whose text names a macro with parameters is called with what follows it");
      check (the_Released.count = 41,                                "and the member which one follows, with what it is called with, is read");
   end a_Define_of_SWIG_whose_Text_is_called;


   raw_Strings_which_end_in_a_Bracket :
   begin
      check (Text (raw_bracket)   = "x)" and Text (raw_bracket_of_cpp)   = "x)",   "a raw string whose text ends in a bracket");
      check (Text (raw_delimited) = "x)" and Text (raw_delimited_of_cpp) = "x)",   "and one with a delimiter");
      check (    Text (raw_lines) = "a)""" & ASCII.LF & ")y""" & ASCII.LF & ")"
             and Text (raw_lines) = Text (raw_lines_of_cpp),                       "and one whose false endings are on several lines");
   end raw_Strings_which_end_in_a_Bracket;


   Checks.finish;
end Tester;
