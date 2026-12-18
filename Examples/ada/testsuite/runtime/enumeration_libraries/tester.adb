with
     enumeration_libraries.Binding,
     enumeration_libraries.Pointers,
     enumeration_libraries.Dial,

     enumeration_libraries_safe.Binding,
     enumeration_libraries_safe.Pointers,

     swig,
     interfaces.C,

     Checks;


procedure Tester
--
--  A constant reference to an enumeration, of a module which includes another library of enumerations than the one
--  that every module has ('enumtypeunsafe.swg', which is 'enumsimple.swg'), and of a module which it imports, which
--  includes the third ('enumtypesafe.swg'). The model has such a reference as a pointer to the enumeration, and the
--  function of the wrapper takes and gives that pointer, whichever library is included. (Until 2026-12-18 the typemaps
--  of those libraries had the wrapper take and give the value: it read the low half of the address as the value, and
--  Ada took the value which was returned for an address. Found by './check_arguments' of the suite.)
--
is
   use enumeration_libraries,
       enumeration_libraries.Binding,
       enumeration_libraries_safe,
       enumeration_libraries_safe.Binding,
       interfaces,
       Checks;

   use type C.int,
            swig.bool,
            enumeration_libraries.Pointers.pitch_Pointer,
            enumeration_libraries.Pointers.Width_Pointer,
            enumeration_libraries.Dial.mark,
            enumeration_libraries.Dial.mark_Pointer,
            enumeration_libraries_safe.Pointers.tone_Pointer,
            enumeration_libraries_safe.Pointers.Grade_Pointer;

   Yes : constant swig.bool := swig.bool'Val (1);
   No  : constant swig.bool := swig.bool'Val (0);

begin
   of_the_Module :
   declare
      Sharp_one : aliased pitch := sharp;
      Flat_one  : aliased pitch := flat;
      Wide_one  : aliased Width := wide;
      Thin_one  : aliased Width := narrow;
   begin
      check (pitch_value   (Sharp_one'unchecked_Access) =  1,                               "a function takes an enumeration by a constant reference");
      check (pitch_value   (Flat_one 'unchecked_Access) = -1,                               "one whose value is negative");
      check (same_pitch    (Sharp_one'unchecked_Access) = Sharp_one'unchecked_Access,       "the reference which is returned is to the object of the caller");
      check (same_pitch    (Flat_one 'unchecked_Access).all = flat,                         "and its value is read through it");
      check (opposite      (Flat_one 'unchecked_Access) = sharp,                            "an enumeration is returned by value from one which is taken by reference");
      check (are_one_pitch (Sharp_one'unchecked_Access, Sharp_one'unchecked_Access) = Yes,  "two references to one object are one");
      check (are_one_pitch (Sharp_one'unchecked_Access, Flat_one 'unchecked_Access) = No,   "and to two objects are two");

      Sharp_one := enumeration_libraries.natural;     -- (The subtype of 'Standard' hides the literal.)
      check (pitch_value   (Sharp_one'unchecked_Access) = 0,                                "the value is read anew at each call");

      check (width_value   (Wide_one'unchecked_Access) = 200,                               "an enumeration of one byte with no sign, by a constant reference");
      check (width_value   (Thin_one'unchecked_Access) = 2,                                 "its other literal");
      check (same_width    (Wide_one'unchecked_Access) = Wide_one'unchecked_Access,         "its reference is returned");
      check (same_width    (Thin_one'unchecked_Access).all = narrow,                        "and read through");
   end of_the_Module;


   of_a_Class :
   declare
      use enumeration_libraries.Dial;

      the_Dial : aliased Dial.Item := Dial.construct;
      Over_one : aliased Dial.mark := over;
      On_one   : aliased Dial.mark := on;
      A_Pitch  : aliased pitch     := flat;
   begin
      check (marked    (the_Dial)     = the_Dial.the_at'unchecked_Access,                   "a member function returns a reference to a member of its object");
      check (marked    (the_Dial).all = on,                                                 "which the constructor set");
      check (is_at     (the_Dial, On_one  'unchecked_Access) = Yes,                         "a member function takes an enumeration of its class by a constant reference");
      check (is_at     (the_Dial, Over_one'unchecked_Access) = No,                          "and tells another literal from it");
      check (turned_to (the_Dial, Over_one'unchecked_Access) = Over_one'unchecked_Access,   "a member function returns the reference which it is given");
      check (the_Dial.the_at = over,                                                        "and has set its member from it, a literal beyond two bytes");
      check (Dial.tuned (A_Pitch'unchecked_Access) = A_Pitch'unchecked_Access,              "a static member function, of an enumeration of the module");
   end of_a_Class;


   of_the_imported_Module :
   declare
      High_one : aliased tone  := high;
      Low_one  : aliased tone  := low;
      Poor_one : aliased Grade := poor;
      Fine_one : aliased Grade := fine;
      A_Pitch  : aliased pitch := flat;
   begin
      check (tone_value   (High_one'unchecked_Access) = 9,                                  "an enumeration of the module which is imported, bound with the typesafe library");
      check (same_tone    (Low_one 'unchecked_Access) = Low_one'unchecked_Access,           "its reference is returned");
      check (same_tone    (High_one'unchecked_Access).all = high,                           "and read through");
      check (raised       (Low_one 'unchecked_Access) = mid,                                "one is returned by value");
      check (are_one_tone (High_one'unchecked_Access, High_one'unchecked_Access) = Yes,     "two references to one object are one");
      check (are_one_tone (High_one'unchecked_Access, Low_one 'unchecked_Access) = No,      "and to two objects are two");

      check (grade_value  (Poor_one'unchecked_Access) = -300,                               "an enumeration of two bytes, by a constant reference");
      check (grade_value  (Fine_one'unchecked_Access) =  300,                               "its last literal");
      check (same_grade   (Poor_one'unchecked_Access) = Poor_one'unchecked_Access,          "its reference is returned");
      check (same_grade   (Fine_one'unchecked_Access).all = fine,                           "and read through");

      check (toned_pitch  (High_one'unchecked_Access, A_Pitch'unchecked_Access) = 89,       "a function of the module takes one of each");
   end of_the_imported_Module;


   Checks.finish;
end Tester;
