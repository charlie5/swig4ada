with
     text_reached.Binding,
     text_reached.Sealed,

     interfaces.C.Strings,

     Checks;


procedure Tester
--
--  The members of a class which C++ alone makes, each reached by a function which returns a pointer to it. The
--  function of a member which holds a string, of C or of C++, has a form which returns that string as one of Ada
--  ('-thicken'): each is held against what the header gives the member, read again once C++ has changed it and once
--  Ada has, and the function itself is seen to be what it is without the option.
--
is
   use text_reached,
       text_reached.Binding,
       interfaces.C,
       Checks;

   use type interfaces.C.Strings.chars_ptr;

   Euro  : constant Wide_Character      := Wide_Character'Val      (16#20AC#);
   High  : constant Wide_Character      := Wide_Character'Val      (16#D83D#);      -- The two units of UTF-16
   Low   : constant Wide_Character      := Wide_Character'Val      (16#DE00#);      -- which stand for the character below.
   Smile : constant Wide_Wide_Character := Wide_Wide_Character'Val (16#1F600#);     -- A character beyond 16 bits.

   the_Sealed : constant Sealed.Pointer := Sealed.new_Item;

begin
   pointers_to_the_Characters_of_a_String_of_C :
   begin
      check (Sealed.name (the_Sealed) = "sealed",                              "a member which points to a string of C is read as a 'String'");
      check (  Sealed.name (the_Sealed)
             = String' (interfaces.C.Strings.Value (Sealed.name (the_Sealed).all)),   "which is what the member itself points to");
      check (Sealed.nick (the_Sealed) = "",                                    "one which is null is the string of no characters");
      check (Sealed.nick (the_Sealed).all = interfaces.C.Strings.null_Ptr,     "and the member is the null pointer");
      check (Sealed.typed (the_Sealed) = "of a typedef",                       "a member of a typedef of the pointer is read");
      check (Sealed.fixed (the_Sealed) = "fixed",                              "and one which is constant");

      check (Sealed.wide_name  (the_Sealed) = "wide " & Euro,                  "a pointer to wide characters is read as a 'Wide_String'");
      check (Sealed.name_16    (the_Sealed) = "sixteen " & High & Low,         "one of UTF-16 unit for unit, with its surrogate pair");
      check (Sealed.name_32    (the_Sealed) = "thirty-two " & Smile,           "and one of UTF-32 as a 'Wide_Wide_String'");
      check (Sealed.wide_typed (the_Sealed) = "wide, of a typedef",            "one of a typedef of the pointer to wide characters is read");
      check (Sealed.wide_null  (the_Sealed) = "",                              "a null pointer to wide characters is the string of none");
   end pointers_to_the_Characters_of_a_String_of_C;


   arrays_of_Characters :
   begin
      check (Sealed.code (the_Sealed) = "C1",                                  "an array which is longer than its string is read up to its nul");
      check (String' (Sealed.code (the_Sealed))'Length = 2,                    "and no further");
      check (Sealed.full (the_Sealed) = "full",                                "one which its string fills is read to its end");
      check (String' (Sealed.full (the_Sealed))'Length = 4,                    "and not beyond it");
      check (after_full (the_Sealed) = 'X',                                    "though what follows it is no nul");

      check (Sealed.nickname      (the_Sealed) = "nick",                       "an array of a typedef is read up to its nul");
      check (Sealed.full_nickname (the_Sealed) = "nickname",                   "or to its end");

      check (Sealed.wide_code (the_Sealed) = "wide",                           "an array of wide characters which its string fills is read to its end");
      check (Sealed.code_16   (the_Sealed) = "u16",                            "one of UTF-16 up to its nul, as a 'Wide_String'");
      check (Sealed.code_32   (the_Sealed) = "u32",                            "and one of UTF-32 as a 'Wide_Wide_String'");
      check (Sealed.units     (the_Sealed) = "unit",                           "an array of a typedef of a wide character is read to its end");
      check (Sealed.wide_nick (the_Sealed) = "wnick",                          "and a typedef of an array of wide characters up to its nul");
   end arrays_of_Characters;


   Strings_of_Cpp :
   begin
      check (Sealed.label       (the_Sealed) = "a label",                      "a member which is a 'std::string' is read as a 'String'");
      check (Sealed.typed_label (the_Sealed) = "a label of a typedef",         "and so is one of a typedef of it");
      check (Sealed.wide_label  (the_Sealed) = "a wide label " & Euro,         "a 'std::wstring' is read as a 'Wide_String'");
      check (Sealed.view (the_Sealed) = "a view" & ASCII.NUL & "of twelve",    "a view is read as many characters as it counts, a nul among them");
      check (String' (Sealed.view (the_Sealed))'Length = 16,                   "all sixteen of them");
   end Strings_of_Cpp;


   Names_which_are_taken :
   begin
      check (Sealed.the_Item    (the_Sealed) = "it",                           "the function of a member of the name of the type is prefixed, and so is its form");
      check (Sealed.the_Pointer (the_Sealed) = "pointed to",                   "and so is that of one of the name of its pointer");
   end Names_which_are_taken;


   the_Members_of_a_Union_with_no_Name :
   begin
      check (Sealed.in_union (the_Sealed) = "in the union",                    "a member of a union with no name is read from its class");
   end the_Members_of_a_Union_with_no_Name;


   what_has_no_Form :
   begin
      check (String' (interfaces.C.Strings.Value (Sealed.grid (the_Sealed))) = "ab",   "the function of an array of two dimensions is as it was");
      check (  String' (interfaces.C.Strings.Value (Sealed.aliases (the_Sealed).all))
             = "one",                                                          "and so is that of an array of pointers");
      check (Sealed.bytes (the_Sealed).all = 1,                                "that of bytes which are no characters");
      check (Sealed.age   (the_Sealed).all = 7,                                "and that of a number");
      check (hidden_Sum (the_Sealed) = 6,                                      "and the object is the whole of its class");
   end what_has_no_Form;


   once_Cpp_has_changed_them :
   begin
      rename (the_Sealed);

      check (Sealed.name      (the_Sealed) = "renamed",                        "a member which C++ has pointed elsewhere is read as it is");
      check (Sealed.nick      (the_Sealed) = "a nick",                         "one which was null is read once it is not");
      check (Sealed.typed     (the_Sealed) = "",                               "and one which has been made null is the string of no characters");
      check (Sealed.wide_name (the_Sealed) = "",                               "a pointer to a wide string of no characters is that");
      check (Sealed.wide_null (the_Sealed) = "no longer null",                 "and one which was null is read");
      check (Sealed.code      (the_Sealed) = "D1",                             "an array which C++ has written into is read as it is");
      check (Sealed.full      (the_Sealed) = "",                               "one which begins with a nul is the string of no characters");
      check (Sealed.units     (the_Sealed) = "un",                             "and one of wide characters is read up to a nul which was put in it");
      check (  Sealed.label (the_Sealed)
             = "a label which is far too long to be held within the object of its string",   "a 'std::string' which has been assigned a long text is read");
      check (Sealed.wide_label (the_Sealed) = "",                              "an empty 'std::wstring' is the string of none");
      check (Sealed.view       (the_Sealed) = "",                              "and so is the view of nothing, whose pointer is null");
      check (Sealed.in_union   (the_Sealed) = "",                              "and a null member of the union");
   end once_Cpp_has_changed_them;


   once_Ada_has_changed_them :
   declare
      the_Name : interfaces.C.Strings.chars_ptr := interfaces.C.Strings.new_String ("set by Ada");
   begin
      Sealed.name (the_Sealed).all := the_Name;
      check (Sealed.name (the_Sealed) = "set by Ada",                          "a member which Ada has set, through the pointer to it, is read as it is");

      Sealed.name (the_Sealed).all := interfaces.C.Strings.null_Ptr;
      check (Sealed.name (the_Sealed) = "",                                    "and once it is made null");
      interfaces.C.Strings.free (the_Name);

      interfaces.C.Strings.update (Sealed.code (the_Sealed),   Offset => 0,   Str => String' ("ADA"),   Check => False);
      check (Sealed.code (the_Sealed) = "ADA",                                 "an array which Ada has written into is read as it is");

      Sealed.wide_code (the_Sealed).all := wchar_t'Val (Character'Pos ('W'));
      check (Sealed.wide_code (the_Sealed) = "Wide",                           "and so is one of wide characters");
   end once_Ada_has_changed_them;


   a_Character_which_no_wide_String_holds :
   declare
      Raised : Boolean := False;
   begin
      widen (the_Sealed);

      begin
         declare
            Unused : constant Wide_String := Sealed.wide_code (the_Sealed) with Unreferenced;
         begin
            null;
         end;
      exception
         when Constraint_Error =>
            Raised := True;
      end;

      check (Raised,                                                           "an array which holds a 'wchar_t' beyond 16 bits raises 'Constraint_Error'");
   end a_Character_which_no_wide_String_holds;

   Sealed.delete (the_Sealed);

   finish;
end Tester;
