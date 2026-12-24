with
     private_overrides.Binding,
     private_overrides.Lamp,
     private_overrides.Shade,
     private_overrides.Dim,
     private_overrides.Veiled,
     private_overrides.Hearth,
     private_overrides.Stoked,
     private_overrides.Oven,
     private_overrides.Flare,
     private_overrides.Token,

     Kindled,

     interfaces.C,
     System,

     Checks;


procedure Tester
--
--  Virtual functions which a class overrides by ones that are private, in a binding whose wrapper is compiled with access
--  closed ('-faccess-control'), as that of a program outside the suite is.
--
--  The package of such a class overrides each in its private part, by a function of the wrapper which calls the function of
--  the class itself, by its address. A type of Ada below the class may therefore override the function and call that of its
--  parent. (The wrapper made a virtual call, as no call may name a private function, and that call found the function of Ada
--  again, with no end.)
--
is
   use private_overrides,
       Checks;

   package C renames interfaces.C;

   use type C.int;

   Counted : aliased C.int := 0;


   function called_once return Boolean
   --
   --  Whether one function of the Ada types was called, once, since this was last asked.
   --
   is
      Result : constant Boolean := Kindled.Calls = 1;
   begin
      Kindled.Calls := 0;
      return Result;
   end called_once;

begin
   The_functions_of_the_class_itself :
   declare
      use type System.Address;

      the_Lamp   : aliased Lamp  .Item  := Lamp  .construct;
      the_Shade  : aliased Shade .Item  := Shade .construct;
      the_Dim    : aliased Dim   .Item  := Dim   .construct;
      the_Veiled : aliased Veiled.Item  := Veiled.construct;

      a_Token    : aliased Token .Item  := Token.construct (2);
      one_Token  : aliased Token .Item  := Token.construct (3);
      Length     : aliased C.int        := 1;
   begin
      check (         Lamp .glow (the_Lamp 'Access)     = 1
             and then Lamp .glow (the_Lamp 'Access, 3)  = 3
             and then Shade.glow (the_Shade'Access)     = 2
             and then Shade.glow (the_Shade'Access, 3)  = 30,   "a private function which overrides is the one which is called, and so is its overload which is constant");
      check (         Lamp.Item'Class (the_Shade).glow      = 2
             and then Lamp.Item'Class (the_Shade).glow (3)  = 30
             and then Shade.Item'Class (the_Shade).cover    = 20,
                                                                "a call which dispatches finds them, and the function after them");
      check (         Binding.lamp_glow    (the_Shade'unchecked_Access)     = 2
             and then Binding.lamp_glow_of (the_Shade'unchecked_Access, 3)  = 30,
                                                                "as C++ does");

      check (         Shade.lit (the_Shade'Access).heat                         = 42
             and then Flare.Item'Class (Shade.lit (the_Shade'Access).all).hue   = 8
             and then Shade.lit (the_Shade'Access).all'Address                  = Shade.beam (the_Shade'Access).all'Address
             and then Binding.lamp_hue (the_Shade'unchecked_Access)             = 8,
                                                                "one which returns a class that is derived from what the function of the base returns gives its result as that of the base");

      Counted := 0;
      check (         Shade.take (the_Shade'Access, a_Token, one_Token'unchecked_Access, Counted'unchecked_Access)   = 203
             and then Counted                                                                                         = 10
             and then a_Token.value                                                                                   = 2,
                                                                "one which takes a class by value, a reference and a pointer is given each");

      Shade.trim (the_Shade, Length'unchecked_Access);
      check (Length = 11,                                       "one which is constant and returns nothing changes what it is given by a reference");

      check (         Lamp .dial (the_Lamp 'Access).all                         = 5
             and then Shade.dial (the_Shade'Access).all                         = 6
             and then Flare.Item'Class (Shade.spark (the_Shade'Access).all).hue  = 8
             and then Shade.spark (the_Shade'Access).heat                       = 42
             and then Binding.lamp_dial  (the_Shade'unchecked_Access)           = 6
             and then Binding.lamp_spark (the_Shade'unchecked_Access)           = 8,
                                                                "one which returns a reference gives what it refers to, of a number and of a class which is derived");

      check (         Lamp .tint (the_Lamp 'Access, 1)  = 2
             and then Shade.tint (the_Shade'Access, 1)  = 11,   "of two which differ in being constant alone, the one which is not constant is reached");
      check (         Lamp .tone (the_Lamp 'Access, 1)  = 5
             and then Shade.tone (the_Shade'Access, 1)  = 41
             and then Binding.lamp_tone (the_Shade'unchecked_Access, 1)   = 41,
                                                                "or the constant one, where that is the one which is bound");

      check (         Dim.glow (the_Dim'Access)             = 4
             and then Lamp.Item'Class (the_Dim).glow        = 4
             and then Shade.glow (Shade.Item (the_Dim)'Access)   = 2,
                                                                "a call with no dispatching reaches the function of the class which is named, below which another overrides it");
      check (         Veiled.glow (the_Veiled'Access)       = 2
             and then Veiled.Item'Class (the_Veiled).veil   = 50
             and then Binding.lamp_glow (the_Veiled'unchecked_Access)   = 2,
                                                                "a class below which does not override has that of its base, and its own function has its place");
   end The_functions_of_the_class_itself;


   A_type_of_Ada_which_overrides_and_calls_its_parent :
   declare
      use type System.Address;
      use type Flare.Pointer;

      the_Bright : aliased Kindled.Bright := (Shade.construct with null record);
      the_Plain  : aliased Kindled.Plain  := (Shade.construct with null record);

      a_Token    : aliased Token.Item     := Token.construct (2);
      one_Token  : aliased Token.Item     := Token.construct (3);
      Length     : aliased C.int          := 1;
   begin
      Kindled.Calls := 0;

      check (         Kindled.glow (the_Bright'Access)                       = 102
             and then called_once,                              "its function calls the private one of its parent, and is not called again");
      check (         Binding.lamp_glow (the_Bright'unchecked_Access)        = 102
             and then called_once,                              "nor where C++ calls it");
      check (         Kindled.glow (the_Bright'Access, 3)                    = 1030
             and then called_once
             and then Binding.lamp_glow_of (the_Bright'unchecked_Access, 3)  = 1030
             and then called_once,                              "so it is with the overload which is constant");

      check (         Kindled.lit (the_Bright'Access)                       /= null
             and then called_once
             and then Kindled.lit (the_Bright'Access).heat                   = 42
             and then called_once
             and then Kindled.lit (the_Bright'Access).all'Address            = Shade.beam (the_Bright'Access).all'Address
             and then called_once
             and then Binding.lamp_hue (the_Bright'unchecked_Access)         = 8
             and then called_once,                              "with one which returns a class that is derived from what the function of the base returns");

      Counted := 0;
      check (         Kindled.take (the_Bright'Access, a_Token, one_Token'unchecked_Access, Counted'unchecked_Access)   = 208
             and then called_once
             and then Counted                                                                                            = 10
             and then Binding.lamp_take (the_Bright'unchecked_Access, 2, 3, Counted'unchecked_Access)                    = 208
             and then called_once
             and then Counted                                                                                            = 20,
                                                                "with one which takes a class by value, a reference and a pointer");

      Kindled.trim (the_Bright, Length'unchecked_Access);
      check (         Length                                                 = 111
             and then called_once
             and then Binding.lamp_trim (the_Bright'unchecked_Access, 1)     = 111
             and then called_once,                              "with one which returns nothing");

      check (         Kindled.dial (the_Bright'Access).all                   = 6
             and then called_once
             and then Kindled.spark (the_Bright'Access).heat                 = 42
             and then called_once
             and then Binding.lamp_dial  (the_Bright'unchecked_Access)       = 6
             and then called_once
             and then Binding.lamp_spark (the_Bright'unchecked_Access)       = 8
             and then called_once,                              "with one which returns a reference");

      check (         Kindled.tint (the_Bright'Access, 1)                    = 1011
             and then called_once
             and then Binding.lamp_tint (the_Bright'unchecked_Access, 1)     = 1011
             and then called_once,                              "with one which another differs from in being constant alone");
      check (         Kindled.tone (the_Bright'Access, 1)                    = 1041
             and then called_once
             and then Binding.lamp_tone (the_Bright'unchecked_Access, 1)     = 1041
             and then called_once,                              "and with the constant one of two");

      check (         Shade.glow (Shade.Item (the_Bright)'Access)            = 2
             and then Kindled.Calls                                          = 0,
                                                                "a call of the function of its parent with no dispatching does not reach its own");
      check (         Lamp.Item'Class (the_Bright).glow                      = 102
             and then called_once
             and then Shade.Item'Class (the_Bright).cover                    = 20,
                                                                "and one which dispatches does");

      check (         Kindled.glow (the_Plain'Access)                        = 2
             and then Kindled.glow (the_Plain'Access, 3)                     = 30
             and then Binding.lamp_glow (the_Plain'unchecked_Access)         = 2
             and then Binding.lamp_tone (the_Plain'unchecked_Access, 1)      = 41
             and then Kindled.Calls                                          = 0,
                                                                "a type of Ada which overrides nothing has the functions of its parent");

      Shade.destruct_0 (Shade.Item (the_Bright));
      Shade.destruct_0 (Shade.Item (the_Plain));
   end A_type_of_Ada_which_overrides_and_calls_its_parent;


   The_private_definition_of_a_pure_function :
   declare
      the_Stoked : aliased Stoked .Item   := Stoked.construct;
      the_Oven   : aliased Oven   .Item   := Oven  .construct;
      the_Banked : aliased Kindled.Banked := (Stoked.construct with null record);
      the_Fired  : aliased Kindled.Fired  := (Oven  .construct with null record);
   begin
      Kindled.Calls := 0;

      check (         Stoked.warm (the_Stoked'Access)                        = 6
             and then Hearth.Item'Class (the_Stoked).warm                    = 6
             and then Hearth.Item'Class (the_Stoked).soot                    = 60
             and then Binding.hearth_warm (the_Stoked'unchecked_Access)      = 6,
                                                                "a private definition of a pure function is called");
      check (         Kindled.warm (the_Banked'Access)                       = 106
             and then called_once
             and then Binding.hearth_warm (the_Banked'unchecked_Access)      = 106
             and then called_once,                              "a type of Ada overrides it, and calls that of its parent");
      check (         Stoked.warm (Stoked.Item (the_Banked)'Access)          = 6
             and then Kindled.Calls                                          = 0,
                                                                "which a call with no dispatching reaches alone");

      check (         Oven.warm (the_Oven'Access)                            = 9
             and then Oven.fire (the_Oven'Access)                            = 70
             and then Binding.hearth_warm (the_Oven'unchecked_Access)        = 9,
                                                                "so is that of a class which is abstract still, from a class below it");
      check (         Kindled.warm (the_Fired'Access)                        = 109
             and then called_once
             and then Binding.hearth_warm (the_Fired'unchecked_Access)       = 109
             and then called_once,                              "which a type of Ada overrides, and calls, too");

      Stoked.destruct_0 (Stoked.Item (the_Banked));
      Oven  .destruct_0 (Oven  .Item (the_Fired));
   end The_private_definition_of_a_pure_function;


   finish;
end Tester;
