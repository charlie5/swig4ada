with
     text_constants_c.Binding,

     swig.wide_Strings,
     swig.Pointers,
     interfaces.C.Strings,

     Checks;


procedure Tester
--
--  The constants of C which are strings, each given as a string of Ada too ('-thicken'), in the package 'Text' within
--  the package of the constant: what differs from C++. A constant which is not 'static' has a symbol, by which Ada
--  imports it; a null pointer is written in other ways; and a string may fill its array.
--
is
   use text_constants_c,
       text_constants_c.Binding,
       interfaces.C,
       Checks;

   use type interfaces.C.Strings.chars_ptr;

   Euro : constant Wide_Character := Wide_Character'Val (16#20AC#);

begin
   macros :
   begin
      check (Text.GREETING = "hello",                                           "a macro of C is the string which its literal says");
      check (Text.GREETING = String'(compiled (0)),                             "which the compiler has");
      check (Text.GREETING = interfaces.C.Strings.Value (GREETING),             "and which the pointer beside it points to");
      check (Text.TABBED = "a" & Character'Val (9) & "b",                       "one with a tab");
      check (Text.TABBED = String'(compiled (1)),                               "is what the compiler has");

      check (Text.WIDE = "wide " & Euro,                                        "a wide one is a wide string");
      check (Text.WIDE = Wide_String'(compiled_wide (0)),                       "which the compiler has");
      check (Text.WIDE = swig.wide_Strings.to_Ada (WIDE),                       "and which its pointer points to");
   end macros;


   constants_with_a_Symbol :
   begin
      check (Text.SHOWN = "has a symbol",                                       "a constant with a symbol has its string");
      check (Text.SHOWN = String'(compiled (2)),                                "which the compiler has");
      check (Text.SHOWN = interfaces.C.Strings.Value (SHOWN),                   "and which the pointer of the library points to");

      check (Text.WIDE_SHOWN = "wide, with a symbol",                           "and so has a wide one");
      check (Text.WIDE_SHOWN = Wide_String'(compiled_wide (1)),                 "which the compiler has");
      check (Text.WIDE_SHOWN = swig.wide_Strings.to_Ada (WIDE_SHOWN),           "and which the pointer of the library points to");

      check (Text.MOTTO = "festina lente",                                      "a constant which is 'static' has its string");
      check (Text.MOTTO = String'(compiled (3)),                                "which the compiler has");
   end constants_with_a_Symbol;


   null_Pointers :
   begin
      check (NOTHING = interfaces.C.Strings.Null_Ptr and Text.NOTHING = "",     "a null pointer is the string of no characters");
      check (NOTHING_2 = interfaces.C.Strings.Null_Ptr and Text.NOTHING_2 = "", "as 'NULL' is");
      check (NOTHING_3 = interfaces.C.Strings.Null_Ptr and Text.NOTHING_3 = "", "and a null which is cast");
   end null_Pointers;


   arrays :
   begin
      check (Text.banner = "banner",                                            "an array of characters is the string of its literal");
      check (Text.banner = String'(compiled (4)),                               "which the compiler has");
      check (Text.banner = to_Ada (banner),                                     "and which the array beside it holds, up to its nul");

      check (Text.filled = "abc",                                               "an array which its string fills");
      check (filled_size = 3 and filled'Length = 3,                             "has no nul, to the compiler or to Ada");
      check (Text.filled = to_Ada (filled, Trim_Nul => False),                  "and its string is the whole of it");
   end arrays;


   --  A pointer which may come to point elsewhere is a variable, and has no string in 'Text'.
   --
   check (String'(interfaces.C.Strings.Value (title)) = "a variable",           "a pointer which is no constant is a variable still");

   finish;
end Tester;
