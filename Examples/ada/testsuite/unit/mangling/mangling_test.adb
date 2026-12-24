with
     cpp_Mangling,
     ada.Strings.unbounded,
     Checks;


procedure mangling_Test
--
--  Makes the C++ symbol of each name of a table, and checks it against the symbol which GCC gave the entity.
--  The same of the symbol of the type information of a class.
--
is
   use ada.Strings.unbounded,
       Checks;

   function "+" (Text : in String) return unbounded_String
     renames to_unbounded_String;


   type Row is
      record
         Name   : unbounded_String;     -- As swig holds it.
         Suffix : unbounded_String;     -- 'E' for a variable, 'D1Ev' and 'D0Ev' for a destructor.
         Symbol : unbounded_String;     -- As GCC gives it.
      end record;

   the_Table : constant array (Positive range <>) of Row
     := [
      (+"Shape",                                        +"D1Ev", +"_ZN5ShapeD1Ev"),
      (+"Shape::total",                                 +"E",    +"_ZN5Shape5totalE"),
      (+"Poly",                                         +"D1Ev", +"_ZN4PolyD1Ev"),
      (+"Poly",                                         +"D0Ev", +"_ZN4PolyD0Ev"),
      (+"geometry::Dimensions",                         +"E",    +"_ZN8geometry10DimensionsE"),
      (+"geometry::solid::Box",                         +"D1Ev", +"_ZN8geometry5solid3BoxD1Ev"),
      (+"geometry::solid::Box::count",                  +"E",    +"_ZN8geometry5solid3Box5countE"),
      (+"Outer::Inner",                                 +"D1Ev", +"_ZN5Outer5InnerD1Ev"),
      (+"Outer::Inner::n",                              +"E",    +"_ZN5Outer5Inner1nE"),
      (+"Source<(int)>",                                +"D1Ev", +"_ZN6SourceIiED1Ev"),
      (+"Source<(int)>::made",                          +"E",    +"_ZN6SourceIiE4madeE"),
      (+"Source<(unsigned int)>",                       +"D1Ev", +"_ZN6SourceIjED1Ev"),
      (+"Source<(unsigned long)>",                      +"D1Ev", +"_ZN6SourceImED1Ev"),
      (+"Source<(long long)>",                          +"D1Ev", +"_ZN6SourceIxED1Ev"),
      (+"Source<(bool)>",                               +"D1Ev", +"_ZN6SourceIbED1Ev"),
      (+"Source<(double)>",                             +"D1Ev", +"_ZN6SourceIdED1Ev"),
      (+"Source<(long double)>",                        +"D1Ev", +"_ZN6SourceIeED1Ev"),
      (+"Source<(_Float32)>",                           +"D1Ev", +"_ZN6SourceIDF32_ED1Ev"),      -- The real numbers which C names by their size, each a type of its own to C++.
      (+"Source<(_Float64)>::made",                     +"E",    +"_ZN6SourceIDF64_E4madeE"),
      (+"Source<(_Float32x)>",                          +"D1Ev", +"_ZN6SourceIDF32xED1Ev"),
      (+"Source<(_Float64x)>::made",                    +"E",    +"_ZN6SourceIDF64xE4madeE"),
      (+"Source<(p.q(const)._Float64)>",                +"D1Ev", +"_ZN6SourceIPKDF64_ED1Ev"),
      (+"Source<(__int128)>",                           +"D1Ev", +"_ZN6SourceInED1Ev"),          -- The integers of 128 bits of GCC.
      (+"Source<(unsigned __int128)>::made",            +"E",    +"_ZN6SourceIoE4madeE"),
      (+"Source<(p.q(const).__int128)>",                +"D1Ev", +"_ZN6SourceIPKnED1Ev"),
      (+"Source<(wchar_t)>",                            +"D1Ev", +"_ZN6SourceIwED1Ev"),
      (+"Source<(Shape)>",                              +"D1Ev", +"_ZN6SourceI5ShapeED1Ev"),
      (+"Source<(Shape)>::made",                        +"E",    +"_ZN6SourceI5ShapeE4madeE"),
      (+"Source<(p.Shape)>",                            +"D1Ev", +"_ZN6SourceIP5ShapeED1Ev"),
      (+"Source<(p.p.Shape)>",                          +"D1Ev", +"_ZN6SourceIPP5ShapeED1Ev"),
      (+"Source<(r.Shape)>",                            +"D1Ev", +"_ZN6SourceIR5ShapeED1Ev"),
      (+"Source<(z.Shape)>",                            +"D1Ev", +"_ZN6SourceIO5ShapeED1Ev"),
      (+"Source<(p.q(const).char)>",                    +"D1Ev", +"_ZN6SourceIPKcED1Ev"),
      (+"Source<(geometry::Thing)>",                    +"D1Ev", +"_ZN6SourceIN8geometry5ThingEED1Ev"),
      (+"Source<(geometry::solid::Box)>",               +"D1Ev", +"_ZN6SourceIN8geometry5solid3BoxEED1Ev"),
      (+"Source<(geometry::solid::Box)>::made",         +"E",    +"_ZN6SourceIN8geometry5solid3BoxEE4madeE"),
      (+"Source<(Source<(int)>)>",                      +"D1Ev", +"_ZN6SourceIS_IiEED1Ev"),
      (+"Source<(Pair<(Shape,p.Shape)>)>",              +"D1Ev", +"_ZN6SourceI4PairI5ShapePS1_EED1Ev"),
      (+"Pair<(int,double)>",                           +"D1Ev", +"_ZN4PairIidED1Ev"),
      (+"Pair<(Shape,Shape)>",                          +"D1Ev", +"_ZN4PairI5ShapeS0_ED1Ev"),
      (+"Pair<(Shape,p.Shape)>",                        +"D1Ev", +"_ZN4PairI5ShapePS0_ED1Ev"),
      (+"Pair<(p.Shape,p.Shape)>",                      +"D1Ev", +"_ZN4PairIP5ShapeS1_ED1Ev"),
      (+"Pair<(p.Shape,p.p.Shape)>",                    +"D1Ev", +"_ZN4PairIP5ShapePS1_ED1Ev"),
      (+"Pair<(p.q(const).Shape,p.q(const).Shape)>",    +"D1Ev", +"_ZN4PairIPK5ShapeS2_ED1Ev"),
      (+"Pair<(p.q(const).char,p.q(const).char)>",      +"D1Ev", +"_ZN4PairIPKcS1_ED1Ev"),
      (+"Pair<(geometry::Thing,geometry::Thing)>",      +"D1Ev", +"_ZN4PairIN8geometry5ThingES1_ED1Ev"),
      (+"Pair<(geometry::Thing,geometry::solid::Box)>", +"D1Ev", +"_ZN4PairIN8geometry5ThingENS0_5solid3BoxEED1Ev"),
      (+"Pair<(Source<(int)>,Source<(int)>)>",          +"D1Ev", +"_ZN4PairI6SourceIiES1_ED1Ev"),
      (+"Pair<(Outer::Inner,p.Outer::Inner)>",          +"D1Ev", +"_ZN4PairIN5Outer5InnerEPS1_ED1Ev"),
      (+"Array<(int,8)>",                               +"D1Ev", +"_ZN5ArrayIiLi8EED1Ev"),
      (+"Array<(Shape,16)>",                            +"D1Ev", +"_ZN5ArrayI5ShapeLi16EED1Ev"),
      (+"ns::Tmpl<(int)>",                              +"D1Ev", +"_ZN2ns4TmplIiED1Ev"),
      (+"ns::Tmpl<(ns::Thing)>",                        +"D1Ev", +"_ZN2ns4TmplINS_5ThingEED1Ev"),
      (+"ns::Tmpl<(ns::Tmpl<(int)>)>",                  +"D1Ev", +"_ZN2ns4TmplINS0_IiEEED1Ev"),
      (+"ns::Held<(int)>::count",                       +"E",    +"_ZN2ns4HeldIiE5countE"),
      (+"ns::Held<(ns::Thing)>::count",                 +"E",    +"_ZN2ns4HeldINS_5ThingEE5countE"),
      (+"held<(int)>",                                  +"E",    +"_Z4heldIiE"),                 -- An instance of a variable template, in no namespace.
      (+"held<(p.Shape)>",                              +"E",    +"_Z4heldIP5ShapeE"),
      (+"held<(int,3)>",                                +"E",    +"_Z4heldIiLi3EE"),
      (+"held<(geometry::Thing)>",                      +"E",    +"_Z4heldIN8geometry5ThingEE"),
      (+"ns::held<(int)>",                              +"E",    +"_ZN2ns4heldIiEE"),

      (+"Flag<((bool)1)>::n",                           +"E",    +"_ZN4FlagILb1EE1nE"),           -- Values, each of the type which is ahead of it.
      (+"Flag<((bool)0)>::n",                           +"E",    +"_ZN4FlagILb0EE1nE"),
      (+"Slots<((unsigned int)3)>::n",                  +"E",    +"_ZN5SlotsILj3EE1nE"),
      (+"Block<(int,(unsigned long)4)>::n",             +"E",    +"_ZN5BlockIiLm4EE1nE"),
      (+"Shifted<((int)-3)>::n",                        +"E",    +"_ZN7ShiftedILin3EE1nE"),
      (+"Letter<((char)97)>::n",                        +"E",    +"_ZN6LetterILc97EE1nE"),
      (+"Tinted<((Tint)1)>::n",                         +"E",    +"_ZN6TintedIL4Tint1EE1nE"),
      (+"ns::Vat<((ns::Hue)4)>::n",                     +"E",    +"_ZN2ns3VatILNS_3HueE4EE1nE"),
      (+"Cell<(Flag<((bool)1)>)>::n",                   +"E",    +"_ZN4CellI4FlagILb1EEE1nE"),
      (+"held<((bool)1)>",                              +"E",    +"_Z4heldILb1EE"),
      (+"Mix<({int,char})>::n",                         +"E",    +"_ZN3MixIJicEE1nE"),            -- Packs.
      (+"Mix<({})>::n",                                 +"E",    +"_ZN3MixIJEE1nE"),
      (+"Mix<(int,{(int)1,(int)2})>::n",                +"E",    +"_ZN3MixIiJLi1ELi2EEE1nE"),
      (+"Cell<(char8_t)>::n",                           +"E",    +"_ZN4CellIDuE1nE")
        ];

   --  Names whose symbol is not made, for which nothing must be given: a wrong symbol would fail only when the program is linked.
   --
   the_Refused : constant array (Positive range <>) of unbounded_String
     := [+"",
         +"std::vector<(int)>",               -- The standard library, whose names are abbreviated.
         +"Source<(std::string)>",
         +"Array<(int,-1)>",                  -- A negative number.
         +"Source<(a(4).int)>",               -- An array.
         +"Source<(f(int).int)>",             -- A function.
         +"Source<(int)",                     -- Not well formed.
         +"Source<((bool)true)>",             -- A value which is no number.
         +"Source<((bool))>",
         +"Source<((int)-)>",
         +"Source<({int)>",
         +"operator +"];

   --  The type information of a class, by which an exception of Ada stands for it where C++ throws it. A class of
   --  'std' is dealt with where it is said to be one which the standard library declares by that name.
   --
   type type_info_Row is
      record
         Name        : unbounded_String;     -- As swig holds it.
         is_Standard : Boolean;              -- Whether it is said to be of the standard library.
         Symbol      : unbounded_String;     -- As GCC gives it, or null where none is made.
      end record;

   the_type_info_Table : constant array (Positive range <>) of type_info_Row
     := [
      (+"Failure",                                      False, +"_ZTI7Failure"),
      (+"Outer::Inner",                                 False, +"_ZTIN5Outer5InnerE"),
      (+"geometry::Item",                               False, +"_ZTIN8geometry4ItemE"),
      (+"geometry::solid::Box",                         False, +"_ZTIN8geometry5solid3BoxE"),
      (+"geometry::solid::Box::Lid",                    False, +"_ZTIN8geometry5solid3Box3LidE"),
      (+"Carrier<(int)>",                               False, +"_ZTI7CarrierIiE"),
      (+"Carrier<(unsigned long)>",                     False, +"_ZTI7CarrierImE"),
      (+"Carrier<(Carrier<(int)>)>",                    False, +"_ZTI7CarrierIS_IiEE"),
      (+"geometry::Source<(int)>",                      False, +"_ZTIN8geometry6SourceIiEE"),
      (+"geometry::Source<(geometry::Item)>",           False, +"_ZTIN8geometry6SourceINS_4ItemEEE"),
      (+"Pair<(geometry::Item,geometry::Item)>",        False, +"_ZTI4PairIN8geometry4ItemES1_E"),
      (+"std::exception",                               True,  +"_ZTISt9exception"),
      (+"std::runtime_error",                           True,  +"_ZTISt13runtime_error"),
      (+"std::invalid_argument",                        True,  +"_ZTISt16invalid_argument"),
      (+"std::bad_cast",                                True,  +"_ZTISt8bad_cast"),
      (+"Failure",                                      True,  +"_ZTI7Failure"),                  -- Said of a class which is not of 'std', it changes nothing.
      (+"std::exception",                               False, +""),                              -- Not said to be the class of that name.
      (+"std::wstring",                                 False, +""),                              -- A typedef of an instance, in the library.
      (+"std::vector<(int)>",                           True,  +""),                              -- A template of 'std', whose arguments have defaults.
      (+"std::filesystem::filesystem_error",            True,  +""),                              -- In a namespace of 'std', where a namespace of the ABI may be.
      (+"std::ios_base::failure",                       True,  +""),                              -- Within a class of 'std', with a tag of the ABI.
      (+"std",                                          True,  +""),
      (+"Carrier<(std::runtime_error)>",                True,  +""),                              -- An argument of 'std'.
      (+"",                                             False, +"")
        ];

begin
   for Each of the_type_info_Table
   loop
      declare
         Name   : constant String := to_String (Each.Name);
         Actual : constant String := cpp_Mangling.type_Info_Symbol (Name, is_of_the_standard_Library => Each.is_Standard);
      begin
         check (Actual = Each.Symbol,
                "the type information of '" & Name & "'" & (if Each.is_Standard then ", of the standard library," else "")
                & (if Each.Symbol = "" then " is given no symbol" else " is '" & to_String (Each.Symbol) & "'")
                & (if Actual = Each.Symbol then "" else ", and not '" & Actual & "'"));
      end;
   end loop;

   for Each of the_Table
   loop
      declare
         Name   : constant String := to_String (Each.Name);
         Actual : constant String := cpp_Mangling.Symbol (Name, to_String (Each.Suffix));
      begin
         check (Actual = Each.Symbol,
                "'" & Name & "' with '" & to_String (Each.Suffix) & "' is '" & to_String (Each.Symbol) & "'"
                & (if Actual = Each.Symbol then "" else ", and not '" & Actual & "'"));
      end;
   end loop;

   for Each of the_Refused
   loop
      check (cpp_Mangling.Symbol (to_String (Each), "D1Ev") = "",
             "'" & to_String (Each) & "' is given no symbol");
   end loop;

   finish;
end mangling_Test;
