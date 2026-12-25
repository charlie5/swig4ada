with
     constructor_forms.Binding,
     constructor_forms.Label,
     constructor_forms.Plain,
     constructor_forms.Counted,
     constructor_forms.Named,
     constructor_forms.Person,
     constructor_forms.Ranked,
     constructor_forms.Wide,
     constructor_forms.Viewed,
     constructor_forms.Twice,
     constructor_forms.Smith,
     constructor_forms.Bellows,
     constructor_forms.Anvil,
     constructor_forms.Forge,
     constructor_forms.Odd,
     constructor_forms.Sealed,

     Overriders,

     swig.std_Strings,
     interfaces.C.Strings,
     ada.Strings.fixed,
     ada.Characters.latin_1,
     ada.unchecked_Deallocation,

     Checks;


procedure Tester
--
--  The forms of constructors which take a string of Ada ('-thicken'): each is a function of the package 'Forge'
--  within the package of its class, and gives an object its first value as the constructor does. A class which C++
--  constructs must be built where the object is, and once, by the constructor which takes the string: so each object
--  is asked whether it is where it was built, and the constructions are counted.
--
is
   use constructor_forms,
       constructor_forms.Binding,
       interfaces.C,
       Checks;

   Long : constant String    := ada.Strings.fixed."*" (40, "abcdefghij");
   Nul  : constant Character := ada.Characters.latin_1.NUL;
   No   : constant swig.bool := swig.bool'Val (0);

   Blocks_at_first : constant int := live_blocks;
   Made            :          int := constructions;


   function made_one return Boolean
   --
   --  Whether one object, and no more, was constructed since this was last asked.
   --
   is
      Now : constant int := constructions;
   begin
      return Result : constant Boolean := Now = Made + 1
      do
         Made := Now;
      end return;
   end made_one;

begin
   a_structure_which_is_passed_as_any :
   declare
      the_Label : aliased Label.Item := Label.Forge.construct ("tag");
   begin
      check (the_Label.length = 3,                                      "a structure with a constructor is given its value by a form");
      check (to_Ada (the_Label.text) = "tag",                           "with the string which the form was given");
      check (first_of (the_Label'unchecked_Access) = Character'Pos ('t'),   "and C++ reads it");

      the_Label := Label.Forge.construct ("another which is too long");
      check (the_Label.length = 15,                                     "such an object is assigned to, as its record is not limited");
   end a_structure_which_is_passed_as_any;


   a_class_with_no_virtual_Function :
   declare
      type View is access all Plain.Item;
      procedure free is new ada.unchecked_Deallocation (Plain.Item, View);

      type Pair is limited
         record
            Count : Integer;
            Held  : aliased Plain.Item;
         end record;

      function returned (Name : in String) return Plain.Item
      is
      begin
         return Plain.Forge.construct (Name);
      end returned;

   begin
      declare
         the_Object : aliased Plain.Item := Plain.Forge.construct ("ann");
      begin
         check (made_one,                                               "an object is given its first value by a form, and is constructed once");
         check (Plain.title (the_Object) = "ann",                       "with the string which the form was given");
         check (Plain.is_here (the_Object) /= No,                       "where the object is declared");

         Plain.destruct_0 (the_Object);
         check (live_objects = 0,                                       "and is destructed as any other");
      end;

      declare
         the_Object : aliased Plain.Item := Plain.Forge.construct (Long);
      begin
         check (made_one and Plain.title (the_Object) = Long,           "a long string is given");
         Plain.destruct_0 (the_Object);
      end;

      declare
         the_Object : aliased Plain.Item := Plain.Forge.construct ("");
      begin
         check (made_one and Plain.title (the_Object) = "",             "and an empty one");
         Plain.destruct_0 (the_Object);
      end;

      declare
         the_Object : View := new Plain.Item' (Plain.Forge.construct ("bea"));
      begin
         check (made_one,                                               "an allocator is given the form, and the object is constructed once");
         check (Plain.title (the_Object.all) = "bea",                   "with its string");
         check (Plain.is_here (the_Object.all) /= No,                   "where it is allocated");

         Plain.destruct_0 (the_Object.all);
         free (the_Object);
      end;

      declare
         the_Pair : aliased Pair := (Count => 1,   Held => Plain.Forge.construct ("cat"));
      begin
         check (made_one,                                               "a component of an aggregate is given the form, and is constructed once");
         check (Plain.title (the_Pair.Held) = "cat",                    "with its string");
         check (Plain.is_here (the_Pair.Held) /= No,                    "where the component is");
         check (the_Pair.Count = 1,                                     "beside the other components");

         Plain.destruct_0 (the_Pair.Held);
      end;

      declare
         the_Object : aliased Plain.Item := returned ("dee");
      begin
         check (made_one,                                               "a function of Ada returns what the form gives, and the object is constructed once");
         check (Plain.title (the_Object) = "dee",                       "with its string");
         check (Plain.is_here (the_Object) /= No,                       "where the caller of that function declares it");

         Plain.destruct_0 (the_Object);
      end;

      check (live_objects = 0,                                          "each is destructed");
   end a_class_with_no_virtual_Function;


   a_class_with_a_default_Constructor :
   declare
      type View is access all Counted.Item;
      procedure free is new ada.unchecked_Deallocation (Counted.Item, View);

      type Pair is limited
         record
            Count : Integer;
            Held  : aliased Counted.Item;
         end record;

      function returned (Name : in String) return Counted.Item
      is
      begin
         return Counted.Forge.construct (Name, 4);
      end returned;

   begin
      declare
         the_Object : aliased Counted.Item := Counted.Forge.construct ("ann", 3);
      begin
         check (made_one,                                               "a class with a default constructor is constructed once, by the constructor which the form is of");
         check (Counted.title (the_Object) = "ann",                     "which takes a string of C++");
         check (the_Object.times = 3,                                   "and what else it is given");
         check (Counted.is_here (the_Object) /= No,                     "where the object is declared");

         Counted.destruct_0 (the_Object);
      end;

      declare
         the_Object : aliased Counted.Item := Counted.Forge.construct ("bob");
      begin
         check (made_one and the_Object.times = 1,                      "the constructor with its default argument has a form too");
         check (Counted.title (the_Object) = "bob",                     "which takes the string");
         Counted.destruct_0 (the_Object);
      end;

      declare
         the_Object : aliased Counted.Item := Counted.Forge.construct ("up", "on");
      begin
         check (made_one and the_Object.times = 2,                      "a constructor which takes a string of C and one of C++ has a form of two strings");
         check (Counted.title (the_Object) = "upon",                    "which gives it both");
         Counted.destruct_0 (the_Object);
      end;

      declare
         the_Object : aliased Counted.Item := Counted.Forge.construct (Long, 1);
      begin
         check (made_one and Counted.title (the_Object) = Long,         "a long string is given");
         Counted.destruct_0 (the_Object);
      end;

      declare
         the_Object : View := new Counted.Item' (Counted.Forge.construct ("cat", 5));
      begin
         check (made_one,                                               "an allocator constructs once");
         check (Counted.title (the_Object.all) = "cat" and the_Object.times = 5,   "what it is given");
         check (Counted.is_here (the_Object.all) /= No,                 "where it is allocated");

         Counted.destruct_0 (the_Object.all);
         free (the_Object);
      end;

      declare
         the_Pair : aliased Pair := (Count => 1,   Held => Counted.Forge.construct ("dee", 6));
      begin
         check (made_one,                                               "a component of an aggregate is constructed once");
         check (Counted.title (the_Pair.Held) = "dee" and the_Pair.Held.times = 6,   "with what it is given");
         check (Counted.is_here (the_Pair.Held) /= No,                  "where the component is");

         Counted.destruct_0 (the_Pair.Held);
      end;

      declare
         the_Object : aliased Counted.Item := returned ("eve");
      begin
         check (made_one,                                               "what a function of Ada returns is constructed once");
         check (Counted.title (the_Object) = "eve" and the_Object.times = 4,   "with what it is given");
         check (Counted.is_here (the_Object) /= No,                     "where its caller declares it");

         Counted.destruct_0 (the_Object);
      end;

      declare
         the_Object : aliased Counted.Item := Counted.construct;
      begin
         check (made_one and Counted.title (the_Object) = "nobody",     "the default constructor is as it was");
         Counted.destruct_0 (the_Object);
      end;

      check (live_objects = 0,                                          "each is destructed");
   end a_class_with_a_default_Constructor;


   a_class_with_virtual_Functions :
   declare
      type View       is access all Named.Item;
      type class_View is access all Named.Item'Class;
      type heavy_View is access all Overriders.Heavy;

      procedure free is new ada.unchecked_Deallocation (Named.Item,       View);
      procedure free is new ada.unchecked_Deallocation (Overriders.Heavy, heavy_View);

      type Pair is limited
         record
            Count : Integer;
            Held  : aliased Named.Item;
         end record;

      function returned (Name : in String) return Named.Item
      is
      begin
         return Named.Forge.construct (Name);
      end returned;

   begin
      declare
         the_Object : aliased Named.Item := Named.Forge.construct ("ann");
      begin
         check (made_one,                                               "a class with virtual functions is constructed once by a form");
         check (Named.title (the_Object'Access) = "ann",                "with its string");
         check (Named.is_here (the_Object'Access) /= No,                "where the object is declared");
         check (Named.weight (the_Object'Access) = 1,                   "Ada calls its virtual function");
         check (weigh (the_Object'unchecked_Access) = 1,                "and so does C++");

         Named.destruct_0 (the_Object);
      end;

      declare
         the_Object : View := new Named.Item' (Named.Forge.construct ("bea"));
      begin
         check (made_one,                                               "an allocator constructs once");
         check (Named.title (the_Object) = "bea",                       "with its string");
         check (Named.is_here (the_Object) /= No,                       "where it is allocated");
         check (weigh (the_Object.all'unchecked_Access) = 1,                 "and C++ calls its virtual function");

         Named.destruct_0 (the_Object.all);
         free (the_Object);
      end;

      declare
         the_Pair : aliased Pair := (Count => 1,   Held => Named.Forge.construct ("cat"));
      begin
         check (made_one,                                               "a component of an aggregate is constructed once");
         check (Named.title (the_Pair.Held'Access) = "cat",             "with its string");
         check (Named.is_here (the_Pair.Held'Access) /= No,             "where the component is");
         check (weigh (the_Pair.Held'unchecked_Access) = 1,             "and C++ calls its virtual function");

         Named.destruct_0 (the_Pair.Held);
      end;

      declare
         the_Object : aliased Named.Item := returned ("dee");
      begin
         check (made_one,                                               "what a function of Ada returns is constructed once");
         check (Named.title (the_Object'Access) = "dee",                "with its string");
         check (Named.is_here (the_Object'Access) /= No,                "where its caller declares it");
         check (weigh (the_Object'unchecked_Access) = 1,                "and C++ calls its virtual function");

         Named.destruct_0 (the_Object);
      end;

      a_type_of_Ada :
      declare
         the_Heavy : aliased Overriders.Heavy := (Named.Forge.construct ("eve") with Load => 9);
      begin
         check (made_one,                                               "the parent of an aggregate of a type of Ada is constructed once by a form");
         check (Named.title (the_Heavy'Access) = "eve",                 "with its string");
         check (Named.is_here (the_Heavy'Access) /= No,                 "where the object is declared");
         check (the_Heavy.Load = 9,                                     "beside what the type adds");
         check (Overriders.weight (the_Heavy'Access) = 9,               "Ada calls the override of the type");
         check (weigh (the_Heavy'unchecked_Access) = 9,                 "and so does C++");

         Named.destruct_0 (Named.Item (the_Heavy));
      end a_type_of_Ada;

      declare
         the_Heavy : heavy_View := new Overriders.Heavy' (Named.Forge.construct ("fay") with Load => 11);
      begin
         check (made_one,                                               "an allocator of such an aggregate constructs once");
         check (Named.title (the_Heavy) = "fay",                        "with its string");
         check (Named.is_here (the_Heavy) /= No,                        "where it is allocated");
         check (weigh (the_Heavy.all'unchecked_Access) = 11,                 "and C++ calls the override");

         Named.destruct_0 (Named.Item (the_Heavy.all));
         free (the_Heavy);
      end;

      declare
         the_Heavy : constant class_View := new Overriders.Heavy' (Named.Forge.construct ("gus") with Load => 13);
         its_Own   :          heavy_View := heavy_View (the_Heavy);
      begin
         check (made_one,                                               "one which is held by a class-wide pointer is constructed once");
         check (Named.title (the_Heavy) = "gus",                        "with its string");
         check (Named.weight (the_Heavy) = 13,                          "a dispatching call of Ada reaches the override");
         check (weigh (the_Heavy.all'unchecked_Access) = 13,                 "and so does C++");

         Named.destruct_0 (Named.Item (the_Heavy.all));
         free (its_Own);
      end;

      check (live_objects = 0,                                          "each is destructed");
   end a_class_with_virtual_Functions;


   a_derived_Class :
   declare
      the_Person : aliased Person.Item := Person.Forge.construct ("hal", 33);
      first_Made : constant Boolean    := made_one;
      the_Other  : aliased Person.Item := Person.Forge.construct ("ida");
   begin
      check (first_Made,                                                "a class which is derived from one with virtual functions is constructed once by a form");
      check (Named.title (the_Person'Access) = "hal",                   "with its string");
      check (Person.age (the_Person'Access) = 33,                       "and what else it is given");
      check (Named.is_here (the_Person'Access) /= No,                   "where the object is declared");
      check (weigh (the_Person'unchecked_Access) = 2,                   "and C++ calls the function of the derived class");

      check (made_one,                                                  "its constructor which takes a string of C++ has a form too");
      check (Named.title (the_Other'Access) = "ida",                    "which gives it the string");
      check (Person.age (the_Other'Access) = 0,                         "and is the constructor of one argument");

      Person.destruct_0 (the_Person);
      Person.destruct_0 (the_Other);
      check (live_objects = 0,                                          "each is destructed");
   end a_derived_Class;


   virtual_functions_and_a_default_Constructor :
   declare
      type View        is access all Ranked.Item;
      type class_View  is access all Ranked.Item'Class;
      type raised_View is access all Overriders.Raised;

      procedure free is new ada.unchecked_Deallocation (Ranked.Item,       View);
      procedure free is new ada.unchecked_Deallocation (Overriders.Raised, raised_View);

      type Pair is limited
         record
            Count : Integer;
            Held  : aliased Ranked.Item;
         end record;

      function returned (Name : in String) return Ranked.Item
      is
      begin
         return Ranked.Forge.construct (Name, 4);
      end returned;

   begin
      declare
         the_Object : aliased Ranked.Item := Ranked.Forge.construct ("ann", 3);
      begin
         check (made_one,                                               "a class with virtual functions and a default constructor is constructed once");
         check (Ranked.title (the_Object'Access) = "ann",               "with its string");
         check (Ranked.is_here (the_Object'Access) /= No,               "where the object is declared");
         check (rank_of (the_Object'unchecked_Access) = 3,              "and C++ calls its virtual function");

         Ranked.destruct_0 (the_Object);
      end;

      declare
         the_Object : View := new Ranked.Item' (Ranked.Forge.construct ("bea", 5));
      begin
         check (made_one,                                               "an allocator constructs once");
         check (Ranked.title (the_Object) = "bea",                      "with its string");
         check (Ranked.is_here (the_Object) /= No,                      "where it is allocated");
         check (rank_of (the_Object.all'unchecked_Access) = 5,              "and C++ calls its virtual function");

         Ranked.destruct_0 (the_Object.all);
         free (the_Object);
      end;

      declare
         the_Pair : aliased Pair := (Count => 1,   Held => Ranked.Forge.construct ("cat", 6));
      begin
         check (made_one,                                               "a component of an aggregate is constructed once");
         check (Ranked.title (the_Pair.Held'Access) = "cat",            "with its string");
         check (Ranked.is_here (the_Pair.Held'Access) /= No,            "where the component is");
         check (rank_of (the_Pair.Held'unchecked_Access) = 6,           "and C++ calls its virtual function");

         Ranked.destruct_0 (the_Pair.Held);
      end;

      declare
         the_Object : aliased Ranked.Item := returned ("dee");
      begin
         check (made_one,                                               "what a function of Ada returns is constructed once");
         check (Ranked.title (the_Object'Access) = "dee",               "with its string");
         check (Ranked.is_here (the_Object'Access) /= No,               "where its caller declares it");
         check (rank_of (the_Object'unchecked_Access) = 4,              "and C++ calls its virtual function");

         Ranked.destruct_0 (the_Object);
      end;

      declare
         the_Raised : aliased Overriders.Raised := (Ranked.Forge.construct ("eve", 7) with null record);
      begin
         check (made_one,                                               "the parent of an aggregate of a type of Ada is constructed once");
         check (Ranked.title (the_Raised'Access) = "eve",               "with its string");
         check (Ranked.is_here (the_Raised'Access) /= No,               "where the object is declared");
         check (rank_of (the_Raised'unchecked_Access) = 17,             "and C++ calls the override of the type");

         Ranked.destruct_0 (Ranked.Item (the_Raised));
      end;

      declare
         the_Raised : constant class_View := new Overriders.Raised' (Ranked.Forge.construct ("fay", 8) with null record);
         its_Own    :          raised_View := raised_View (the_Raised);
      begin
         check (made_one,                                               "an allocator of such an aggregate constructs once");
         check (Ranked.title (the_Raised) = "fay",                      "with its string");
         check (Ranked.rank (the_Raised) = 18,                          "a dispatching call of Ada reaches the override");
         check (rank_of (the_Raised.all'unchecked_Access) = 18,             "and so does C++");

         Ranked.destruct_0 (Ranked.Item (the_Raised.all));
         free (its_Own);
      end;

      check (live_objects = 0,                                          "each is destructed");
   end virtual_functions_and_a_default_Constructor;


   strings_of_wide_Characters :
   declare
      Euro  : constant Wide_Character      := Wide_Character'Val (16#20AC#);
      Smile : constant Wide_Wide_Character := Wide_Wide_Character'Val (16#1F600#);

      of_C      : aliased Wide.Item := Wide.Forge.construct (Wide_String' ("wide" & Euro));
      first     : constant Boolean  := made_one;
      of_Cpp    : aliased Wide.Item := Wide.Forge.construct (Wide_Wide_String' ("ab" & Smile));
      second    : constant Boolean  := made_one;
      of_UTF_16 : aliased Wide.Item := Wide.Forge.construct (Wide_String' ("x" & Euro),  3);
      third     : constant Boolean  := made_one;
   begin
      check (first,                                                     "a constructor which takes a string of wide characters of C has a form which takes a 'Wide_String'");
      check (Wide.length (of_C) = 5,                                    "which gives it each character");
      check (Wide.code_at (of_C, 4) = 16#20AC#,                         "one beyond 255 among them");
      check (Wide.is_here (of_C) /= No,                                 "and builds the object where it is declared");

      check (second,                                                    "one which takes a string of UTF-32 of C++ has a form which takes a 'Wide_Wide_String'");
      check (Wide.length (of_Cpp) = 3,                                  "which gives it each character");
      check (Wide.code_at (of_Cpp, 2) = 16#1F600#,                      "one beyond 16 bits among them");
      check (Wide.is_here (of_Cpp) /= No,                               "and builds the object where it is declared");

      check (third,                                                     "one which takes a string of UTF-16 of C has a form which takes a 'Wide_String'");
      check (Wide.length (of_UTF_16) = 6,                               "with what else it takes");
      check (Wide.code_at (of_UTF_16, 5) = 16#20AC#,                    "and gives it each character");

      Wide.destruct_0 (of_C);
      Wide.destruct_0 (of_Cpp);
      Wide.destruct_0 (of_UTF_16);
      check (live_objects = 0,                                          "each is destructed");
   end strings_of_wide_Characters;


   the_view_of_a_String :
   declare
      by_Value     : aliased Viewed.Item := Viewed.Forge.construct ("ab" & Nul & "cd");
      first        : constant Boolean    := made_one;
      by_Reference : aliased Viewed.Item := Viewed.Forge.construct ("xyz", 2);
      second       : constant Boolean    := made_one;
   begin
      check (first,                                                     "a constructor which takes the view of a string by value has a form which takes a 'String'");
      check (Viewed.length (by_Value) = 5,                              "which gives it as many characters as the string has");
      check (Viewed.code_at (by_Value, 2) = 0,                          "a nul among them");
      check (Viewed.is_here (by_Value) /= No,                           "and builds the object where it is declared");

      check (second,                                                    "and so has one which takes a view by a reference to a constant");
      check (Viewed.length (by_Reference) = 6,                          "with what else it takes");
      check (Viewed.code_at (by_Reference, 5) = Character'Pos ('z'),    "and gives it each character");

      Viewed.destruct_0 (by_Value);
      Viewed.destruct_0 (by_Reference);
      check (live_objects = 0,                                          "each is destructed");
   end the_view_of_a_String;


   forms_which_Ada_could_not_tell_apart :
   declare
      the_Words : aliased char_array := to_C ("of C++");
      the_Text  : aliased swig.std_Strings.std_String
                := swig.std_Strings.to_std_String (the_Words);

      the_First : aliased Twice.Item := Twice.Forge.construct ("of C");
      first     : constant Boolean   := made_one;
      the_Later : aliased Twice.Item := Twice.construct (the_Text'unchecked_Access);
      second    : constant Boolean   := made_one;
   begin
      check (first and the_First.which = 1,                             "of two constructors whose forms would be one declaration, the first has the form");
      check (Twice.title (the_First) = "of C",                          "which gives it the string");
      check (second and the_Later.which = 2,                            "and the later is called as it is without the option");
      check (Twice.title (the_Later) = "of C++",                        "with a string of C++");

      Twice.destruct_0 (the_First);
      Twice.destruct_0 (the_Later);
      swig.std_Strings.destruct (the_Text);
      check (live_objects = 0,                                          "each is destructed");
   end forms_which_Ada_could_not_tell_apart;


   names_which_are_taken :
   declare
      the_Smith : aliased Smith.Item := Smith.the_Forge.construct ("anvil");
      first     : constant Boolean   := made_one;
      the_Odd   : aliased Odd.Item   := Odd.Forge.construct (Result => "a",   Shell => "b",   Object => "c",   the_Shell => "d");
      second    : constant Boolean   := made_one;
      the_Other : aliased Odd.Item   := Odd.Forge.construct (interfaces => "n",   the_standard => 7);
      third     : constant Boolean   := made_one;

      the_Bellows : aliased Bellows.Item := Bellows.the_Forge.construct ("blow");
      fourth      : constant Boolean     := made_one;
      the_Anvil   : aliased Anvil.Item   := Anvil.Forge.construct ("strike");
      fifth       : constant Boolean     := made_one;
      the_Nested  : aliased Forge.Item   := Forge.Forge.construct ("glow");
      sixth       : constant Boolean     := made_one;
   begin
      check (first and Smith.title (the_Smith) = "anvil",               "a class with a function 'forge' has its forms in the package 'the_Forge'");
      check (Smith.forge (the_Smith) = 5,                               "and the function is as it was");

      check (second and Odd.title (the_Odd) = "abcd",                   "parameters of the names which the body of a form declares are given, each by its name");
      check (third and Odd.title (the_Other) = "n7",                    "and so is one of the name of a package which the body names");

      check (fourth and Bellows.title (the_Bellows) = "blow",           "a class with a literal 'Forge' has its forms in the package 'the_Forge' too");
      check (fifth and Anvil.title (the_Anvil) = "strike",              "a class with a class 'Forge' within it has its forms in the package 'Forge'");
      check (sixth and Forge.title (the_Nested) = "glow",               "and so has that class, whose own package has the name");

      Bellows.destruct_0 (the_Bellows);
      Anvil.destruct_0 (the_Anvil);
      Forge.destruct_0 (the_Nested);
      Smith.destruct_0 (the_Smith);
      Odd.destruct_0 (the_Odd);
      Odd.destruct_0 (the_Other);
      check (live_objects = 0,                                          "each is destructed");
   end names_which_are_taken;


   a_class_which_Cpp_alone_makes :
   declare
      the_Sealed : constant Sealed.Pointer := Sealed.new_Item ("locked");
      the_Words  : aliased  char_array     := to_C ("bolted");
      the_Other  : constant Sealed.Pointer := Sealed.new_Item (interfaces.C.Strings.to_chars_ptr (the_Words'unchecked_Access));
   begin
      check (Sealed.title (the_Sealed.all) = "locked",                  "the function which makes an object of a class that C++ alone makes has its form beside it");
      check (Sealed.title (the_Other.all) = "bolted",                   "and is itself as it was");

      Sealed.delete (the_Sealed);
      Sealed.delete (the_Other);
      Made := constructions;
      check (live_objects = 0,                                          "each is deleted");
   end a_class_which_Cpp_alone_makes;


   check (live_blocks = Blocks_at_first,                                "the forms leave no block of C++ behind");

   finish;
end Tester;
