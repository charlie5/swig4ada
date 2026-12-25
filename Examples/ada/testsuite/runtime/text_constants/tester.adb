with
     text_constants.Binding,
     text_constants.Tag,
     text_constants.Named,
     text_constants.Marked,
     text_constants.Titled,
     text_constants.Box_of_int,
     text_constants.Sealed,

     text_constants_base.Binding,
     text_constants_base.Text,

     swig.wide_Strings,
     swig.Pointers,
     interfaces.C.Strings,
     ada.Strings.fixed,

     Checks;


procedure Tester
--
--  The constants which are strings of C, each given as a string of Ada too ('-thicken'): a constant of its name, in
--  the package 'Text' within the package of the constant. Each is held against its literal, against what the
--  compiler has of the string, which a function of the header gives by its number, and against the constant beside
--  it: the pointer to its characters, or the array of them.
--
is
   use text_constants,
       text_constants.Binding,
       interfaces.C,
       Checks;

   use type interfaces.C.Strings.chars_ptr,
            swig.Pointers.wchar_t_Pointer,
            swig.Pointers.char32_t_Pointer;

   Tab   : constant Character           := Character'Val (9);
   Line  : constant Character           := Character'Val (10);

   Euro  : constant Wide_Character      := Wide_Character'Val      (16#20AC#);
   High  : constant Wide_Character      := Wide_Character'Val      (16#D83D#);      -- The two units of UTF-16
   Low   : constant Wide_Character      := Wide_Character'Val      (16#DE00#);      -- which stand for the character below.
   Smile : constant Wide_Wide_Character := Wide_Wide_Character'Val (16#1F600#);     -- A character beyond 16 bits.

   --  The module and the package of its functions each have a 'Text', the latter for the constant of a typedef, and
   --  there is a use clause for both: neither is then seen by its name alone, as with any two declarations of one
   --  name. That of the module is named here.
   --
   package Text renames text_constants.Text;

   --  A string of Ada is static, as the literal is which it is made of, also where a character of it is written by
   --  its position: a named number, which a static expression alone gives, may be made by comparing one.
   --
   greeting_is_static : constant := Boolean'Pos (Text.GREETING  = "hello");
   tabbed_is_static   : constant := Boolean'Pos (Text.TABBED    = "a" & Character'Val (9) & "b");
   euro_is_static     : constant := Boolean'Pos (Text.WIDE_EURO = Wide_Character'Val (16#20AC#) & " uro");


   procedure same (Name     : in String;   the_Text : in String;
                                           Beside   : in interfaces.C.Strings.chars_ptr;
                                           Number   : in int;
                                           Expected : in String)
   --
   --  A string of 'char': the string of Ada, the pointer beside it and the number of what the compiler has.
   --
   is
   begin
      check (the_Text = Expected,                               Name & " is the string which its literal says");
      check (the_Text = String'(compiled (Number)),             Name & " is what the compiler has");
      check (the_Text = interfaces.C.Strings.Value (Beside),    Name & " is what the pointer beside it points to");
   end same;


   procedure same (Name     : in String;   the_Text : in Wide_String;
                                           Beside   : in swig.Pointers.wchar_t_Pointer;
                                           Number   : in int;
                                           Expected : in Wide_String)
   --
   --  A string of 'wchar_t'.
   --
   is
   begin
      check (the_Text = Expected,                               Name & " is the wide string which its literal says");
      check (the_Text = Wide_String'(compiled_wide (Number)),   Name & " is what the compiler has");
      check (the_Text = swig.wide_Strings.to_Ada (Beside),      Name & " is what the pointer beside it points to");
   end same;


   procedure same (Name     : in String;   the_Text : in Wide_String;
                                           Beside   : in swig.Pointers.char16_t_Pointer;
                                           Number   : in int;
                                           Expected : in Wide_String)
   --
   --  A string of 'char16_t'.
   --
   is
   begin
      check (the_Text = Expected,                               Name & " is the string of UTF-16 which its literal says");
      check (the_Text = Wide_String'(compiled_16 (Number)),     Name & " is what the compiler has");
      check (the_Text = swig.wide_Strings.to_Ada (Beside),      Name & " is what the pointer beside it points to");
   end same;


   procedure same (Name     : in String;   the_Text : in Wide_Wide_String;
                                           Beside   : in swig.Pointers.char32_t_Pointer;
                                           Number   : in int;
                                           Expected : in Wide_Wide_String)
   --
   --  A string of 'char32_t'.
   --
   is
   begin
      check (the_Text = Expected,                                  Name & " is the string of UTF-32 which its literal says");
      check (the_Text = Wide_Wide_String'(compiled_32 (Number)),   Name & " is what the compiler has");
      check (the_Text = swig.wide_Strings.to_Ada (Beside),         Name & " is what the pointer beside it points to");
   end same;

begin
   macros_of_char :
   declare
      Long : constant String := ada.Strings.fixed."*" (30, "0123456789");
   begin
      same ("a macro",                          Text.GREETING,    GREETING,     0,  "hello");
      same ("one of no characters",             Text.EMPTY,       EMPTY,        1,  "");
      same ("one with quotes",                  Text.QUOTED,      QUOTED,       2,  "say ""hi""");
      same ("one whose name is another's",      Text.the_quoted,  the_quoted,   3,  "a name which differs by its case alone");
      same ("one with a tab",                   Text.TABBED,      TABBED,       4,  "a" & Tab & "b");
      same ("one which ends with a new line",   Text.LINES,       LINES,        5,  "one" & Line & "two" & Line);
      same ("one which is a tab alone",         Text.ONE_TAB,     ONE_TAB,      6,  [1 => Tab]);
      same ("one with bytes above 127",         Text.BYTES,       BYTES,        7,  "caf" & Character'Val (16#C3#) & Character'Val (16#A9#));
      same ("one with a universal character",   Text.UNIVERSAL,   UNIVERSAL,    8,  "caf" & Character'Val (16#C3#) & Character'Val (16#A9#));
      same ("one with escapes of numbers",      Text.HEX,         HEX,          9,  "A" & Character'Val (127) & Character'Val (255));
      same ("one of two literals",              Text.JOINED,      JOINED,      10,  "one two");
      same ("one which names another",          Text.OTHER,       OTHER,       11,  "hello");
      same ("a raw string",                     Text.RAW,         RAW,         12,  "raw ""quoted"" \n");
      same ("one with a nul",                   Text.WITH_NUL,    WITH_NUL,    13,  "ab");
      same ("one of a reserved name",           Text.the_ENTRY,   the_ENTRY,   14,  "a reserved word of Ada");
      same ("a long one",                       Text.LONG_ONE,    LONG_ONE,    15,  Long);

      check (Text.GREETING'First = 1,                                           "a string of Ada begins at one");
      check (Text.DIRECTIVE = "by a directive",                                 "a constant of a directive has its string");
      check (Text.DIRECTIVE = interfaces.C.Strings.Value (DIRECTIVE),           "which is what its pointer points to");
      check (greeting_is_static + tabbed_is_static + euro_is_static = 3,        "a string of Ada is static");
   end macros_of_char;


   macros_of_wide_characters :
   begin
      same ("a wide macro",                     Text.WIDE,         WIDE,         0,  "wide");
      same ("a wide one of no characters",      Text.WIDE_EMPTY,   WIDE_EMPTY,   1,  "");
      same ("one with a character of 16 bits",  Text.WIDE_EURO,    WIDE_EURO,    2,  Euro & " uro");
      same ("one which is that alone",          Text.WIDE_HEX,     WIDE_HEX,     3,  [1 => Euro]);
      same ("one with a character of Latin-1",  Text.WIDE_LATIN,   WIDE_LATIN,   4,  "caf" & Wide_Character'Val (16#E9#));

      same ("a macro of UTF-16",                Text.UTF_16,       UTF_16,       0,  "sixteen");
      same ("one with a surrogate pair",        Text.UTF_16_PAIR,  UTF_16_PAIR,  1,  High & Low & "!");

      same ("a macro of UTF-32",                Text.UTF_32,       UTF_32,       0,  "thirty " & Smile);

      check (Text.WIDE_DIRECTIVE = "wide, by a directive",                      "a wide constant of a directive has its string");
      check (Text.WIDE_DIRECTIVE = swig.wide_Strings.to_Ada (WIDE_DIRECTIVE),   "which is what its pointer points to");
   end macros_of_wide_characters;


   --  A 'wchar_t' is of 32 bits here, and a 'Wide_Character' of 16: a string with a character beyond those has no
   --  'Wide_String', and its constant has none in 'Text', which the tool says. The pointer is there.
   --
   a_character_beyond_a_wide_String :
   declare
      Raised : Boolean := False;
   begin
      check (smile_length = 1 and smile_first = 16#1F600#,                      "the compiler has a wide string of one character beyond 16 bits");
      check (WIDE_SMILE /= null,                                                "which has its pointer");

      begin
         declare
            the_Text : constant Wide_String := swig.wide_Strings.to_Ada (WIDE_SMILE) with Unreferenced;
         begin
            null;
         end;
      exception
         when Constraint_Error =>
            Raised := True;
      end;

      check (Raised,                                                            "and of which no wide string of Ada can be made");
   end a_character_beyond_a_wide_String;


   constant_pointers :
   begin
      same ("a constant pointer",               Text.MOTTO,        MOTTO,       16,  "festina lente");
      same ("one which is 'constexpr'",         Text.built,        built,       17,  "constexpr");
      same ("one of a typedef",                 Binding.Text.typed,  Binding.typed,  18,  "of a typedef");
      same ("one of a namespace",               Text.inner,        inner,       19,  "in a namespace");

      same ("a constant pointer to 'wchar_t'",  Text.WIDE_MOTTO,   WIDE_MOTTO,   5,  "wide motto");
      same ("one to 'char16_t'",                Text.MOTTO_16,     MOTTO_16,     2,  "motto of UTF-16");
      same ("one to 'char32_t'",                Text.MOTTO_32,     MOTTO_32,     1,  "motto of UTF-32");

      check (NOTHING = interfaces.C.Strings.Null_Ptr and Text.NOTHING = "",     "a null pointer is the string of no characters");
      check (WIDE_NOTHING = null and Text.WIDE_NOTHING = "",                    "and so is one to wide characters");
      check (NOTHING_32 = null and Text.NOTHING_32 = "",                        "and one to those of UTF-32");
      check (Text.NOTHING'Length = 0 and Text.NOTHING_32'Length = 0,            "each of no length");
   end constant_pointers;


   arrays :
   begin
      check (Text.banner = "banner",                                            "an array of characters is the string of its literal");
      check (Text.banner = String'(compiled (20)),                              "which the compiler has");
      check (Text.banner = to_Ada (banner),                                     "and which the array beside it holds, up to its nul");

      check (Text.roomy = "roomy",                                              "an array which is longer than its string");
      check (Text.roomy = String'(compiled (21)),                               "is what the compiler has");
      check (Text.roomy = to_Ada (roomy) and roomy'Length = 16,                 "and what the array holds up to its first nul");

      check (Text.nickname = "nickname",                                        "an array of a typedef");
      check (Text.nickname = String'(compiled (22)),                            "is what the compiler has");
      check (Text.nickname = to_Ada (char_array (nickname)),                    "and what the array holds");

      check (Text.wide_banner = "wide " & Euro,                                 "an array of wide characters");
      check (Text.wide_banner = Wide_String'(compiled_wide (6)),                "is what the compiler has");
      check (Text.wide_banner = to_Ada (wide_banner),                           "and what the array holds");

      check (Text.banner_16 = High & Low & "!",                                 "an array of UTF-16 has both units of a pair");
      check (Text.banner_16 = Wide_String'(compiled_16 (3)),                    "as the compiler has");
      check (Text.banner_16 = to_Ada (banner_16),                               "and as the array holds");

      check (Text.banner_32 = Smile & "!",                                      "an array of UTF-32 has the character itself");
      check (Text.banner_32 = Wide_Wide_String'(compiled_32 (2)),               "as the compiler has");
      check (Text.banner_32 = to_Ada (banner_32),                               "and as the array holds");
   end arrays;


   --  A pointer which may come to point elsewhere is a variable, and has no string in 'Text'.
   --
   check (String'(interfaces.C.Strings.Value (title)) = "a variable",           "a pointer which is no constant is a variable still");


   the_constants_of_classes :
   declare
      the_Named  : constant Named.Item := Named.Forge.construct (Named.Text.kind);
      the_Marked : aliased  Marked.Item;
   begin
      same ("the constant of a class",          Tag.Text.label,         Tag.label,        23,  "a label");
      same ("a wide one",                       Tag.Text.wide_label,    Tag.wide_label,    7,  "a wide label");

      check (Tag.Text.code = "code",                                            "an array of a class is the string of its literal");
      check (Tag.Text.code = String'(compiled (24)),                            "which the compiler has");
      check (Tag.Text.code = to_Ada (Tag.code),                                 "and which the array beside it holds");

      same ("one beside a constructor",         Named.Text.kind,        Named.kind,       25,  "named");
      check (the_Named.length = 5,                                              "and it is given to the form of that constructor");

      same ("one beside a function 'text'",     Marked.the_Text.mark,   Marked.mark,      26,  "marked");
      check (String'(Marked.text (the_Marked)) = "a function of the name",      "and the function is there, with its form");

      same ("one which is named 'TEXT'",        Titled.the_Text.TEXT,   Titled.TEXT,      27,  "a constant of the name");
      same ("one of an instance of a template", Box_of_int.Text.kind,   Box_of_int.kind,  28,  "box");
      same ("one of a class which C++ makes",   Sealed.Text.seal,       Sealed.seal,      29,  "sealed");
   end the_constants_of_classes;


   --  The module which is imported has a class 'Text', whose package is a child of the module's: the strings of the
   --  module are in 'the_Text', and those of the class in the 'Text' of its own package.
   --
   the_constants_of_an_imported_Module :
   declare
      use text_constants_base.Binding;
   begin
      check (text_constants_base.the_Text.TITLE = "of the module which is imported",                         "a constant of a module which is imported");
      check (text_constants_base.the_Text.TITLE = String'(base_compiled (0)),                                "is what the compiler has");
      check (text_constants_base.the_Text.TITLE = interfaces.C.Strings.Value (text_constants_base.TITLE),  "and what its pointer points to");

      check (text_constants_base.the_Text.WIDE_TITLE = Wide_String'(base_compiled_wide),                     "and so is a wide one");

      check (text_constants_base.Text.Text.note = "in a class of the name",                                  "the constant of a class 'Text'");
      check (text_constants_base.Text.Text.note = String'(base_compiled (1)),                                "is what the compiler has");
   end the_constants_of_an_imported_Module;

   finish;
end Tester;
