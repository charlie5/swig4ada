with
     covariant_places.Binding,
     covariant_places.Lamp,
     covariant_places.Shade,
     covariant_places.Veiled,
     covariant_places.Dim,
     covariant_places.Stage,
     covariant_places.Arena,
     covariant_places.Hooded,
     covariant_places.Cowl,
     covariant_places.Masked,
     covariant_places.Wick,
     covariant_places.Candle,
     covariant_places.Ember,
     covariant_places.Coal,
     covariant_places.Lens,
     covariant_places.Outline,
     covariant_places.Solid,
     covariant_places.Cube,
     covariant_places.Flare,
     covariant_places.Beam,
     covariant_places.Spot,
     covariant_places.Tag,
     covariant_places.Mark,
     covariant_places.Plain,
     covariant_places.Other,
     covariant_places.Both,

     Lanterns,

     interfaces.C,

     Checks;


procedure Tester
--
--  Virtual functions whose result is of a class derived from that of the function which they override, where C++ must
--  adjust that result: the base is a second one, or is inherited virtually.
--
--  C++ gives such a function a place of its own among the virtual functions of its class, and leaves in the place of the
--  function which it overrides one that adjusts the result. So the package of the class declares the function as a new one,
--  which returns what the class returns, and overrides that of the parent in its private part, by a function of the wrapper
--  which adjusts. (The function was declared as what overrides, with no place of its own: a call of each virtual function
--  which is declared after it reached the one before, and a call with no dispatching returned a pointer which was not
--  adjusted.)
--
is
   use covariant_places,
       Checks;

   package C renames interfaces.C;

   use type C.int;

begin
   The_functions_of_a_class_which_has_four :
   declare
      the_Lamp   : aliased Lamp  .Item := Lamp  .construct;
      the_Shade  : aliased Shade .Item := Shade .construct;
      the_Veiled : aliased Veiled.Item := Veiled.construct;
   begin
      check (         Lamp  .Item'Class (the_Lamp)  .glow   = 1
             and then Lamp  .Item'Class (the_Shade) .glow   = 1
             and then Shade .Item'Class (the_Shade) .cover  = 20
             and then Shade .Item'Class (the_Shade) .trim   = 21,   "a function which is declared after those with a place of their own is the one which is called");
      check (         Veiled.Item'Class (the_Veiled).veil   = 50
             and then Shade .Item'Class (the_Veiled).trim   = 21
             and then Shade .Item'Class (the_Veiled).cover  = 20,   "and so is one of a class below");
      check (         Binding.glow_of  (the_Shade 'unchecked_Access)  = 1
             and then Binding.cover_of (the_Shade 'unchecked_Access)  = 20
             and then Binding.trim_of  (the_Shade 'unchecked_Access)  = 21
             and then Binding.veil_of  (the_Veiled'unchecked_Access)  = 50,
                                                                    "as C++ finds them");

      A_second_base :
      declare
         by_Lamp   : constant Flare.Pointer := Lamp .Item'Class (the_Shade).lit;
         by_Shade  : constant Beam .Pointer := Shade.Item'Class (the_Shade).lit;
         as_Flare  : constant Flare.Pointer := Shade.lit (the_Shade'Access);
         as_Beam   : constant Beam .Pointer := Shade.lit (the_Shade'Access);
         of_Veiled : constant Flare.Pointer := Veiled.lit (the_Veiled'Access);
      begin
         check (         Lamp.lit (the_Lamp'Access).heat  = 10
                and then by_Lamp.heat                     = 11
                and then by_Lamp.hue                      = 7,      "a call which dispatches by the parent returns what the parent returns, adjusted");
         check (         Binding.heat_of  (by_Shade)      = 11
                and then Binding.width_of (by_Shade)      = 3
                and then Beam.as_Flare (by_Shade).hue     = 7,      "and one by the class returns what the class returns");
         check (         as_Flare.heat                    = 11
                and then as_Flare.hue                     = 7,      "a call with no dispatching of the function of the parent returns a pointer which is adjusted");
         check (         Binding.heat_of  (as_Beam)       = 11
                and then Binding.width_of (as_Beam)       = 3,      "and one of the function of the class returns its own");
         check (         of_Veiled.heat                   = 11
                and then of_Veiled.hue                    = 7,      "so it is of a class below, which has both");
         check (         Binding.heat_by_lamp   (the_Shade'unchecked_Access)  = 11
                and then Binding.heat_by_shade  (the_Shade'unchecked_Access)  = 11
                and then Binding.width_by_shade (the_Shade'unchecked_Access)  = 3,
                                                                    "as C++ finds them by each place");
      end A_second_base;

      A_virtual_base :
      declare
         by_Lamp  : constant Tag .Pointer := Lamp .Item'Class (the_Shade).tag;
         by_Shade : constant Mark.Pointer := Shade.Item'Class (the_Shade).tag;
         as_Tag   : constant Tag .Pointer := Shade.tag (the_Shade'Access);
         as_Mark  : constant Mark.Pointer := Shade.tag (the_Shade'Access);
      begin
         check (         Lamp.tag (the_Lamp'Access).mark  = 10
                and then by_Lamp.mark                     = 11,     "a result whose class is inherited virtually is adjusted, by a call which dispatches by the parent");
         check (         by_Shade.more                    = 6
                and then Mark.as_Tag (by_Shade).mark      = 11,     "and is the class itself by one of the class");
         check (         as_Tag.mark                      = 11
                and then as_Mark.more                     = 6
                and then Mark.as_Tag (as_Mark).mark       = 11,     "and with no dispatching");
         check (         Binding.mark_by_lamp  (the_Shade'unchecked_Access)  = 11
                and then Binding.mark_by_shade (the_Shade'unchecked_Access)  = 11,
                                                                    "as C++ finds them by each place");
      end A_virtual_base;

      A_reference :
      declare
         by_Lamp  : constant Flare.Pointer := Lamp .Item'Class (the_Shade).shine;
         by_Shade : constant Beam .Pointer := Shade.Item'Class (the_Shade).shine;
         as_Flare : constant Flare.Pointer := Shade.shine (the_Shade'Access);
         as_Beam  : constant Beam .Pointer := Shade.shine (the_Shade'Access);
      begin
         check (         Lamp.shine (the_Lamp'Access).heat  = 15
                and then by_Lamp.heat                       = 16
                and then by_Lamp.hue                        = 7
                and then Binding.heat_of  (by_Shade)        = 16
                and then Binding.width_of (by_Shade)        = 3,    "so it is with a reference, of a function which is constant");
         check (         as_Flare.heat                      = 16
                and then as_Flare.hue                       = 7
                and then Binding.heat_of (as_Beam)          = 16,   "and with no dispatching");
         check (         Binding.shine_by_lamp  (the_Shade'unchecked_Access)  = 16
                and then Binding.shine_by_shade (the_Shade'unchecked_Access)  = 16,
                                                                    "as C++ finds them by each place");
      end A_reference;

      Classes_with_no_table :
      declare
         first_by_Lamp   : constant Plain.Pointer := Lamp .Item'Class (the_Shade).first;
         first_by_Shade  : constant Plain.Pointer := Shade.Item'Class (the_Shade).first;
         second_by_Lamp  : constant Other.Pointer := Lamp .Item'Class (the_Shade).second;
         second_by_Shade : constant Both .Pointer := Shade.Item'Class (the_Shade).second;
         as_Other        : constant Other.Pointer := Shade.second (the_Shade'Access);
         as_Both         : constant Both .Pointer := Shade.second (the_Shade'Access);
      begin
         check (         Lamp.first (the_Lamp'Access).p   = 10
                and then first_by_Lamp .p                 = 11
                and then first_by_Shade.p                 = 11,     "a result whose class is at the start of the class which is returned needs no place: the function overrides");
         check (         Lamp.second (the_Lamp'Access).o  = 10
                and then second_by_Lamp.o                 = 11,     "one whose class is not there is adjusted, by a call which dispatches by the parent");
         check (         second_by_Shade.Other.o          = 11
                and then second_by_Shade.b                = 8,      "and is the class itself by one of the class");
         check (         as_Other.o                       = 11
                and then as_Both.Other.o                  = 11
                and then as_Both.b                        = 8,      "and with no dispatching");
         check (         Binding.first_by_lamp   (the_Shade'unchecked_Access)  = 11
                and then Binding.first_by_shade  (the_Shade'unchecked_Access)  = 11
                and then Binding.second_by_lamp  (the_Shade'unchecked_Access)  = 11
                and then Binding.second_by_shade (the_Shade'unchecked_Access)  = 11,
                                                                    "as C++ finds them by each place");
      end Classes_with_no_table;
   end The_functions_of_a_class_which_has_four;


   The_classes_below_which_override_again :
   declare
      the_Dim   : aliased Dim  .Item := Dim  .construct;
      the_Stage : aliased Stage.Item := Stage.construct;
      the_Arena : aliased Arena.Item := Arena.construct;
   begin
      Without_a_further_place :
      declare
         by_Lamp  : constant Flare.Pointer := Lamp .Item'Class (the_Dim).lit;
         by_Shade : constant Beam .Pointer := Shade.Item'Class (the_Dim).lit;
         as_Flare : constant Flare.Pointer := Dim.lit (the_Dim'Access);
         as_Beam  : constant Beam .Pointer := Dim.lit (the_Dim'Access);
      begin
         check (         Dim  .Item'Class (the_Dim).low    = 30
                and then Shade.Item'Class (the_Dim).trim   = 21,    "a class which overrides again, by a result which needs no adjusting, has no further place");
         check (         by_Lamp.heat                      = 12
                and then by_Lamp.hue                       = 7
                and then Binding.heat_of (by_Shade)        = 12,    "and its function is found by both");
         check (         as_Flare.heat                     = 12
                and then as_Flare.hue                      = 7
                and then Binding.heat_of  (as_Beam)        = 12
                and then Binding.width_of (as_Beam)        = 3,     "and with no dispatching");
         check (         Binding.low_of        (the_Dim'unchecked_Access)  = 30
                and then Binding.heat_by_lamp  (the_Dim'unchecked_Access)  = 12
                and then Binding.heat_by_shade (the_Dim'unchecked_Access)  = 12,
                                                                    "as C++ finds them");
      end Without_a_further_place;

      With_a_third_place :
      declare
         by_Lamp  : constant Flare.Pointer := Lamp .Item'Class (the_Stage).lit;
         by_Shade : constant Beam .Pointer := Shade.Item'Class (the_Stage).lit;
         by_Stage : constant Spot .Pointer := Stage.Item'Class (the_Stage).lit;
         as_Flare : constant Flare.Pointer := Stage.lit (the_Stage'Access);
         as_Beam  : constant Beam .Pointer := Stage.lit (the_Stage'Access);
         as_Spot  : constant Spot .Pointer := Stage.lit (the_Stage'Access);
      begin
         check (         Stage.Item'Class (the_Stage).show  = 40
                and then Shade.Item'Class (the_Stage).trim  = 21,   "a class which overrides again, by a result which does need it, has a third place");
         check (         by_Lamp.heat                       = 13
                and then by_Lamp.hue                        = 7
                and then Binding.heat_of  (by_Shade)        = 13
                and then Binding.width_of (by_Shade)        = 3
                and then Binding.focus_of (by_Stage)        = 5
                and then Binding.heat_of (Spot.as_Beam (by_Stage))  = 13,
                                                                    "and its function is found by the three, each with its own result");
         check (         as_Flare.heat                      = 13
                and then as_Flare.hue                       = 7
                and then Binding.heat_of  (as_Beam)         = 13
                and then Binding.width_of (as_Beam)         = 3
                and then Binding.focus_of (as_Spot)         = 5,    "and with no dispatching");
         check (         Binding.show_of        (the_Stage'unchecked_Access)  = 40
                and then Binding.heat_by_lamp   (the_Stage'unchecked_Access)  = 13
                and then Binding.heat_by_shade  (the_Stage'unchecked_Access)  = 13
                and then Binding.heat_by_stage  (the_Stage'unchecked_Access)  = 13
                and then Binding.focus_by_stage (the_Stage'unchecked_Access)  = 5,
                                                                    "as C++ finds them");
      end With_a_third_place;

      Below_the_third_place :
      declare
         by_Lamp  : constant Flare.Pointer := Lamp .Item'Class (the_Arena).lit;
         by_Shade : constant Beam .Pointer := Shade.Item'Class (the_Arena).lit;
         by_Stage : constant Spot .Pointer := Stage.Item'Class (the_Arena).lit;
         as_Flare : constant Flare.Pointer := Arena.lit (the_Arena'Access);
         as_Beam  : constant Beam .Pointer := Arena.lit (the_Arena'Access);
         as_Spot  : constant Spot .Pointer := Arena.lit (the_Arena'Access);
      begin
         check (         Arena.Item'Class (the_Arena).seats  = 41
                and then Stage.Item'Class (the_Arena).show   = 40
                and then Shade.Item'Class (the_Arena).trim   = 21,  "a class below that one overrides the three by one function");
         check (         by_Lamp.heat                        = 14
                and then Binding.heat_of  (by_Shade)         = 14
                and then Binding.focus_of (by_Stage)         = 5
                and then Binding.heat_of (Spot.as_Beam (by_Stage))  = 14,
                                                                    "which is found by each");
         check (         as_Flare.heat                       = 14
                and then as_Flare.hue                        = 7
                and then Binding.heat_of  (as_Beam)          = 14
                and then Binding.focus_of (as_Spot)          = 5,   "and with no dispatching");
         check (         Binding.seats_of      (the_Arena'unchecked_Access)  = 41
                and then Binding.heat_by_lamp  (the_Arena'unchecked_Access)  = 14
                and then Binding.heat_by_shade (the_Arena'unchecked_Access)  = 14
                and then Binding.heat_by_stage (the_Arena'unchecked_Access)  = 14,
                                                                    "as C++ finds them");
      end Below_the_third_place;
   end The_classes_below_which_override_again;


   Functions_which_the_package_does_not_declare :
   declare
      the_Hooded : aliased Hooded.Item := Hooded.construct;
      the_Cowl   : aliased Cowl  .Item := Cowl  .construct;
      the_Masked : aliased Masked.Item := Masked.construct;
      the_Lens   : aliased Lens  .Item := Lens  .construct;
   begin
      check (         Hooded.Item'Class (the_Hooded).hood  = 60
             and then Hooded.Item'Class (the_Hooded).brim  = 61
             and then Lamp  .Item'Class (the_Hooded).glow  = 1,     "the place of a private function is held, and the function after it is the one which is called");
      check (         Lamp.Item'Class (the_Hooded).lit.heat  = 17
             and then Hooded.lit (the_Hooded'Access).heat    = 17
             and then Hooded.lit (the_Hooded'Access).hue     = 7,   "the private function is called by the function of the parent, with its result adjusted");

      A_public_function_below_the_private_one :
      declare
         as_Flare : constant Flare.Pointer := Cowl.lit (the_Cowl'Access);
         as_Beam  : constant Beam .Pointer := Cowl.lit (the_Cowl'Access);
      begin
         check (         Cowl  .Item'Class (the_Cowl).drape  = 62
                and then Hooded.Item'Class (the_Cowl).brim   = 61
                and then Hooded.Item'Class (the_Cowl).hood   = 60,  "a class below has its functions in their places");
         check (         Lamp.Item'Class (the_Cowl).lit.heat  = 18
                and then as_Flare.heat                        = 18
                and then as_Flare.hue                         = 7
                and then Binding.heat_of  (as_Beam)           = 18
                and then Binding.width_of (as_Beam)           = 3,  "and its public function, whose place is the one which is held, is called by either result");
         check (         Binding.drape_of     (the_Cowl  'unchecked_Access)  = 62
                and then Binding.heat_by_lamp (the_Cowl  'unchecked_Access)  = 18
                and then Binding.hood_of      (the_Hooded'unchecked_Access)  = 60
                and then Binding.brim_of      (the_Hooded'unchecked_Access)  = 61
                and then Binding.heat_by_lamp (the_Hooded'unchecked_Access)  = 17,
                                                                    "as C++ finds them");
      end A_public_function_below_the_private_one;

      check (         Masked.Item'Class (the_Masked).mask  = 70
             and then Masked.Item'Class (the_Masked).slit  = 71,    "the place of a function which the interface file ignores is held too");
      check (         Lamp.Item'Class (the_Masked).lit.heat  = 19
             and then Masked.lit (the_Masked'Access).heat    = 19
             and then Masked.lit (the_Masked'Access).hue     = 7,   "and the function is called by that of the parent");
      check (         Binding.mask_of      (the_Masked'unchecked_Access)  = 70
             and then Binding.slit_of      (the_Masked'unchecked_Access)  = 71
             and then Binding.heat_by_lamp (the_Masked'unchecked_Access)  = 19,
                                                                    "as C++ finds them");

      --  The interface is not shown the class which 'lit' of 'Lens' returns, so whether the function has a place of
      --  its own is not known, of which the tool warns. It is bound as one which has none, which is so of this one.
      --
      check (         Lens.Item'Class (the_Lens).grind         = 95
             and then Lamp.Item'Class (the_Lens).lit.heat      = 23
             and then Binding.gleam_of (Lens.lit (the_Lens'Access))  = 9
             and then Binding.grind_of (the_Lens'unchecked_Access)   = 95,
                                                                    "a function whose result is of a class which is not shown is bound as one with no place of its own");
   end Functions_which_the_package_does_not_declare;


   Pure_functions :
   declare
      the_Candle : aliased Candle.Item := Candle.construct;
      the_Coal   : aliased Coal  .Item := Coal  .construct;
      the_Cube   : aliased Cube  .Item := Cube  .construct;
   begin
      One_which_is_pure_over_one_which_is_not :
      declare
         by_Lamp  : constant Flare.Pointer := Lamp.Item'Class (the_Candle).lit;
         by_Wick  : constant Beam .Pointer := Wick.Item'Class (the_Candle).lit;
         as_Flare : constant Flare.Pointer := Candle.lit (the_Candle'Access);
         as_Beam  : constant Beam .Pointer := Candle.lit (the_Candle'Access);
      begin
         check (         Wick  .Item'Class (the_Candle).burn  = 80
                and then Candle.Item'Class (the_Candle).drip  = 81, "a pure function with a place of its own has it, and the functions after it are those which are called");
         check (         by_Lamp.heat                         = 21
                and then by_Lamp.hue                          = 7
                and then Binding.heat_of (by_Wick)            = 21, "its definition is found by both places");
         check (         as_Flare.heat                        = 21
                and then as_Flare.hue                         = 7
                and then Binding.heat_of  (as_Beam)           = 21
                and then Binding.width_of (as_Beam)           = 3,  "and with no dispatching");
         check (         Binding.burn_of      (the_Candle'unchecked_Access)  = 80
                and then Binding.drip_of      (the_Candle'unchecked_Access)  = 81
                and then Binding.heat_by_lamp (the_Candle'unchecked_Access)  = 21
                and then Binding.heat_by_wick (the_Candle'unchecked_Access)  = 21,
                                                                    "as C++ finds them");
      end One_which_is_pure_over_one_which_is_not;

      The_definition_of_a_pure_function :
      declare
         by_Ember : constant Flare.Pointer := Ember.Item'Class (the_Coal).lit;
         as_Flare : constant Flare.Pointer := Coal.lit (the_Coal'Access);
         as_Beam  : constant Beam .Pointer := Coal.lit (the_Coal'Access);
      begin
         check (         Coal.Item'Class (the_Coal).ash  = 90
                and then by_Ember.heat                   = 22
                and then by_Ember.hue                    = 7,       "a function with a place of its own defines the pure one of its parent, and the class is no abstract one");
         check (         as_Flare.heat                   = 22
                and then as_Flare.hue                    = 7
                and then Binding.heat_of  (as_Beam)      = 22
                and then Binding.width_of (as_Beam)      = 3,       "with no dispatching it returns each result");
         check (         Binding.ash_of        (the_Coal'unchecked_Access)  = 90
                and then Binding.heat_by_ember (the_Coal'unchecked_Access)  = 22
                and then Binding.heat_by_coal  (the_Coal'unchecked_Access)  = 22,
                                                                    "as C++ finds them");
      end The_definition_of_a_pure_function;

      Classes_which_are_inherited_virtually :
      declare
         by_Outline : constant Outline.Pointer := Outline.Item'Class (the_Cube).self;
         by_Solid   : constant Solid  .Pointer := Solid  .Item'Class (the_Cube).self;
         as_Outline : constant Outline.Pointer := Cube.self (the_Cube'Access);
         as_Solid   : constant Solid  .Pointer := Cube.self (the_Cube'Access);
      begin
         check (         Cube .Item'Class (the_Cube).edges  = 12
                and then Solid.Item'Class (the_Cube).faces  = 6
                and then Solid.Item'Class (the_Cube).sides  = 4,    "a class below one which is inherited virtually has its functions in their places");
         check (         by_Outline.sides                   = 4
                and then by_Solid  .faces                   = 6
                and then by_Solid  .sides                   = 4,    "its function which returns the class itself is found by both places, each pure above it");
         check (         as_Outline.sides                   = 4
                and then as_Solid  .faces                   = 6,    "and with no dispatching");
         check (         Binding.sides_by_outline (the_Cube'unchecked_Access)  = 4
                and then Binding.faces_by_solid   (the_Cube'unchecked_Access)  = 6
                and then Binding.edges_by_cube    (the_Cube'unchecked_Access)  = 12,
                                                                    "as C++ finds them");
      end Classes_which_are_inherited_virtually;
   end Pure_functions;


   Types_of_Ada_below_such_a_class :
   declare
      the_Bright : aliased Lanterns.Bright := (Veiled.construct with null record);
      the_Half   : aliased Lanterns.Half   := (Veiled.construct with null record);
      the_Staged : aliased Lanterns.Staged := (Arena .construct with null record);


      function called (as_Flare, as_Beam, as_Spot : in Natural := 0) return Boolean
      --
      --  Whether the functions of the Ada types were called so often, each, since this was last asked.
      --
      is
         Result : constant Boolean :=          Lanterns.as_Flare = as_Flare
                                      and then Lanterns.as_Beam  = as_Beam
                                      and then Lanterns.as_Spot  = as_Spot;
      begin
         Lanterns.as_Flare := 0;
         Lanterns.as_Beam  := 0;
         Lanterns.as_Spot  := 0;

         return Result;
      end called;

   begin
      One_which_overrides_both :
      declare
         by_Lamp  : Flare.Pointer;
         by_Shade : Beam .Pointer;
      begin
         check (         Binding.heat_by_lamp  (the_Bright'unchecked_Access)  = 111
                and then called (as_Flare => 1),                    "C++ reaches by the place of the parent the function of Ada which returns what the parent returns");
         check (         Binding.heat_by_shade (the_Bright'unchecked_Access)  = 211
                and then called (as_Beam => 1),                     "and by the place of the class the one which returns what the class returns");
         check (         Binding.width_by_shade (the_Bright'unchecked_Access)  = 3
                and then called (as_Beam => 1),                     "whose result is the object of the class");

         --  The two return the one object of 'Shade', so each is looked at before the other is called.
         --
         by_Lamp := Lamp.Item'Class (the_Bright).lit;

         check (         called (as_Flare => 1)
                and then by_Lamp.heat                 = 111
                and then by_Lamp.hue                  = 7,          "a call of Ada which dispatches by the parent reaches the first");

         by_Shade := Shade.Item'Class (the_Bright).lit;

         check (         called (as_Beam => 1)
                and then Binding.heat_of  (by_Shade)  = 211
                and then Binding.width_of (by_Shade)  = 3,          "and one by the class the second");

         check (         Binding.veil_of (the_Bright'unchecked_Access)  = 51
                and then Veiled.Item'Class (the_Bright).veil            = 51,
                                                                    "the function which is declared after them is overridden in its own place");
         check (         Binding.glow_of         (the_Bright'unchecked_Access)  = 1
                and then Binding.cover_of        (the_Bright'unchecked_Access)  = 20
                and then Binding.trim_of         (the_Bright'unchecked_Access)  = 21
                and then Binding.mark_by_lamp    (the_Bright'unchecked_Access)  = 11
                and then Binding.mark_by_shade   (the_Bright'unchecked_Access)  = 11
                and then Binding.shine_by_lamp   (the_Bright'unchecked_Access)  = 16
                and then Binding.shine_by_shade  (the_Bright'unchecked_Access)  = 16
                and then Binding.first_by_lamp   (the_Bright'unchecked_Access)  = 11
                and then Binding.second_by_lamp  (the_Bright'unchecked_Access)  = 11
                and then Binding.second_by_shade (the_Bright'unchecked_Access)  = 11
                and then called,                                    "and each function which the type does not override is that of its parent");
      end One_which_overrides_both;

      --  Each place has its own function: a type which overrides one of them is reached by that place alone, and C++
      --  finds the function of the class by the other.
      --
      check (         Binding.heat_by_shade (the_Half'unchecked_Access)  = 211
             and then called (as_Beam => 1),                        "a type which overrides the function of the class alone is reached by the place of the class");
      check (         Binding.heat_by_lamp (the_Half'unchecked_Access)   = 11
             and then Lamp.Item'Class (the_Half).lit.heat                = 11
             and then called,                                       "and not by that of the parent, where the function of the class is found");
      check (         Binding.veil_of (the_Half'unchecked_Access)        = 50
             and then Binding.trim_of (the_Half'unchecked_Access)        = 21,
                                                                    "its other functions are those of its parent");

      check (         Binding.heat_by_lamp  (the_Staged'unchecked_Access)  = 114
             and then called (as_Flare => 1),                       "a type below a class with three places is reached by the first");
      check (         Binding.heat_by_shade (the_Staged'unchecked_Access)  = 214
             and then called (as_Beam => 1),                        "by the second");
      check (         Binding.heat_by_stage (the_Staged'unchecked_Access)  = 314
             and then called (as_Spot => 1)
             and then Binding.focus_by_stage (the_Staged'unchecked_Access) = 5
             and then called (as_Spot => 1),                        "and by the third");
      check (         Binding.seats_of (the_Staged'unchecked_Access)  = 42
             and then Binding.show_of  (the_Staged'unchecked_Access)  = 40
             and then Binding.trim_of  (the_Staged'unchecked_Access)  = 21
             and then Arena.Item'Class (the_Staged).seats             = 42
             and then called,                                       "and its other functions are in their places");
   end Types_of_Ada_below_such_a_class;


   finish;
end Tester;
