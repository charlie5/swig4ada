with
     hunspell.Binding,
     hunspell.c_Hunspell,
     hunspell.strings,
     hunspell.w_chars,
     hunspell.w_char,
     hunspell.Pointers,

     swig.std_Strings,
     swig.Pointers,
     interfaces.C.Strings,
     ada.Directories,
     ada.Strings.unbounded,
     System,
     ada.Text_IO,

     Traces,
     Checks;


procedure Tester
--
--  A binding to hunspell, made from its own headers: its class of C++, whose functions take and return strings and
--  vectors of strings of the standard library, and beside it its interface of C, whose functions have the names
--  which the core gives the functions of the class. The tester writes a dictionary of three words, and asks both of it.
--
is
   use hunspell,
       hunspell.Binding,
       swig.std_Strings,
       interfaces.C,
       Checks;

   use type hunspell.Pointers.Hunhandle_Pointer,
            hunspell.w_char.Pointer,
            swig.Pointers.chars_ptr_Pointer,
            swig.bool;

   package C_Strings renames interfaces.C.Strings;

   True  : constant swig.bool := swig.bool'Val (1);
   False : constant swig.bool := swig.bool'Val (0);

   Affixes : constant String := "small.aff";
   Words   : constant String := "small.dic";


   function "+" (the_Text : in String) return std_String
   is (to_std_String (to_C (the_Text)));


   procedure write_the_Dictionary
   --
   --  Three words, two of which take a plural.
   --
   is
      use ada.Text_IO;
      the_File : File_type;
   begin
      create   (the_File, out_File, Affixes);
      put_Line (the_File, "SET UTF-8");
      put_Line (the_File, "TRY esianrtolcdugmphbyfvkwz");
      put_Line (the_File, "WORDCHARS 0123456789");
      put_Line (the_File, "");
      put_Line (the_File, "SFX S Y 1");
      put_Line (the_File, "SFX S 0 s .");
      close    (the_File);

      create   (the_File, out_File, Words);
      put_Line (the_File, "3");
      put_Line (the_File, "cat/S");
      put_Line (the_File, "dog/S");
      put_Line (the_File, "bird");
      close    (the_File);
   end write_the_Dictionary;


   function is_spelt (the_Speller : in c_Hunspell.Item;   the_Word : in String) return Boolean
   is
      Word : aliased std_String := +the_Word;
   begin
      return Result : constant Boolean := c_Hunspell.spell (the_Speller, Word'unchecked_Access) = True
      do
         destruct (Word);
      end return;
   end is_spelt;


   function Image (the_Words : in hunspell.strings.Item) return String
   --
   --  The words of a vector, each after a space.
   --
   is
      use ada.Strings.unbounded;
      Result : unbounded_String;
   begin
      for Each in 0 .. Integer (hunspell.strings.size (the_Words)) - 1
      loop
         append (Result, " " & to_Ada (hunspell.strings.get (the_Words, int (Each)).all));
      end loop;

      return to_String (Result);
   end Image;

begin
   write_the_Dictionary;

   check (         String'(C_Strings.Value (c_Hunspell.get_library_version)) = C_Strings.Value (HUNSPELL_VERSION_STRING)
          and then HUNSPELL_VERSION_MAJOR = 1,                      "the version of the library is a string which a function of its class returns, and constants");

   --  The class of C++.
   --
   declare
      the_Affixes : C_Strings.chars_ptr := C_Strings.new_String (Affixes);
      the_Words   : C_Strings.chars_ptr := C_Strings.new_String (Words);
      the_Speller : aliased c_Hunspell.Item := c_Hunspell.construct (the_Affixes, the_Words);

      Cats        : aliased std_String := +"cats";
      Catz        : aliased std_String := +"catz";
      Dogs        : aliased std_String := +"dogs";
      Fish        : aliased std_String := +"fish";
      Fox         : aliased std_String := +"fox";
      Cat         : aliased std_String := +"cat";

      the_Info    : aliased int        := -1;
      the_Root    : aliased std_String := +"";
      the_List    : aliased hunspell.strings.Item := hunspell.strings.construct;
      the_Stems   : aliased hunspell.strings.Item := hunspell.strings.construct;
      Count       : aliased Natural    := 0;
   begin
      check (         to_Ada (c_Hunspell.get_dict_encoding (the_Speller).all) = "UTF-8"
             and then String'(C_Strings.Value (c_Hunspell.get_wordchars (the_Speller))) = "0123456789",
                                                                    "a speller is an object of Ada, which C++ constructs from the files of a dictionary");

      check (         w_chars.size (c_Hunspell.get_wordchars_utf16 (the_Speller).all) = 10
             and then w_chars.get  (c_Hunspell.get_wordchars_utf16 (the_Speller).all, 0).l = Character'Pos ('0'),
                                                                    "it gives a reference to a vector of a structure of two bytes, which the interface names");

      check (         is_spelt (the_Speller, "bird")
             and then is_spelt (the_Speller, "cats")
             and then not is_spelt (the_Speller, "birds")
             and then not is_spelt (the_Speller, "catz"),           "it tells a word of the dictionary, with its endings, from one which is none");

      check (         c_Hunspell.spell (the_Speller, Cats'unchecked_Access, the_Info'unchecked_Access, the_Root'unchecked_Access) = True
             and then the_Info = 0
             and then to_Ada (the_Root) = "cat",                    "and gives the root of a word through a pointer to a string");

      declare
         a_Word : C_Strings.chars_ptr := C_Strings.new_String ("dogs");
      begin
         check (c_Hunspell.spell (the_Speller, a_Word) = 1,         "the function has another form, which takes a string of C and returns a number");
         C_Strings.free (a_Word);
      end;

      c_Hunspell.suggest (the_Speller, Catz'unchecked_Access, the_List'unchecked_Access);
      check (Image (the_List) = " cat cats",                        "what it suggests for a word is returned as a vector of strings");

      c_Hunspell.stem (the_Speller, Cats'unchecked_Access, the_List'unchecked_Access);
      check (Image (the_List) = " cat",                             "so is the stem of a word");

      c_Hunspell.analyze (the_Speller, Dogs'unchecked_Access, the_List'unchecked_Access);
      check (Image (the_List) = "  st:dog fl:S",                    "and what it is made of");

      c_Hunspell.stem (the_Speller, the_List'unchecked_Access, the_Stems'unchecked_Access);
      check (Image (the_Stems) = " dog",                            "a function of the same name takes such a vector");

      check (         c_Hunspell.add (the_Speller, Fish'unchecked_Access) = 0
             and then is_spelt (the_Speller, "fish")
             and then c_Hunspell.remove (the_Speller, Fish'unchecked_Access) = 0
             and then not is_spelt (the_Speller, "fish"),           "a word is added and taken away");

      check (         c_Hunspell.add_with_affix (the_Speller, Fox'unchecked_Access, Cat'unchecked_Access) = 0
             and then is_spelt (the_Speller, "foxs"),               "and one is added with the endings of another");

      --  The library tells a procedure of Ada of each decision which it makes.
      --
      c_Hunspell.set_trace_callback (the_Speller, Traces.note'Access, Count'Address);
      check (is_spelt (the_Speller, "cats") and Count > 0,          "the library calls a procedure of Ada, with the address which was given with it");
      c_Hunspell.set_trace_callback (the_Speller, null, System.null_Address);

      hunspell.strings.destruct (the_Stems);
      hunspell.strings.destruct (the_List);
      destruct (the_Root);
      destruct (Cat);
      destruct (Fox);
      destruct (Fish);
      destruct (Dogs);
      destruct (Catz);
      destruct (Cats);

      c_Hunspell.destruct (the_Speller);
      C_Strings.free (the_Words);
      C_Strings.free (the_Affixes);
   end;

   --  The interface of C, each function of which has the name that the core gives a function of the class.
   --
   declare
      the_Affixes : C_Strings.chars_ptr := C_Strings.new_String (Affixes);
      the_Words   : C_Strings.chars_ptr := C_Strings.new_String (Words);
      Dogs        : C_Strings.chars_ptr := C_Strings.new_String ("dogs");
      Dogz        : C_Strings.chars_ptr := C_Strings.new_String ("dogz");
      Emu         : C_Strings.chars_ptr := C_Strings.new_String ("emu");

      the_Speller : constant hunspell.Pointers.Hunhandle_Pointer := Hunspell_create (the_Affixes, the_Words);
      the_List    : aliased  swig.Pointers.chars_ptr_Pointer;
      Count       :          int;
   begin
      check (         the_Speller /= null
             and then Hunspell_spell (the_Speller, Dogs) /= 0
             and then Hunspell_spell (the_Speller, Dogz)  = 0,      "a speller is made by a function of C, and is asked of a word");

      check (         String'(C_Strings.Value (Hunspell_get_dic_encoding (the_Speller))) = "UTF-8"
             and then String'(C_Strings.Value (Hunspell_get_library_version)) = C_Strings.Value (c_Hunspell.get_library_version),
                                                                    "a function of C which is named as the core names a function of the class is bound beside it");

      Count := Hunspell_suggest (the_Speller, the_List'unchecked_Access, Dogz);
      check (         Count = 2
             and then the_List /= null
             and then String'(C_Strings.Value (the_List.all)) = "dog",
                                                                    "its suggestions come back through a pointer to a list of strings");
      Hunspell_free_list (the_Speller, the_List'unchecked_Access, Count);

      check (         Hunspell_add    (the_Speller, Emu) = 0
             and then Hunspell_spell  (the_Speller, Emu) /= 0
             and then Hunspell_remove (the_Speller, Emu) = 0
             and then Hunspell_spell  (the_Speller, Emu) = 0,       "and so are the functions which add a word and take it away");

      Hunspell_destroy (the_Speller);

      C_Strings.free (Emu);
      C_Strings.free (Dogz);
      C_Strings.free (Dogs);
      C_Strings.free (the_Words);
      C_Strings.free (the_Affixes);
   end;

   ada.Directories.delete_File (Affixes);
   ada.Directories.delete_File (Words);

   finish;
end Tester;
