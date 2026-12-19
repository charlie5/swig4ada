with
     include_next.Binding,

     swig,
     interfaces.C,

     include_next.holds,
     include_next.guarded,
     include_next.read_once,

     Checks;


procedure Tester
--
--  Headers of one name in three folders of the search path, each of which includes the next of its name
--  ('#include_next', of GNU C), generated with '-includeall'.
--
is
   use include_next,
       include_next.Binding,
       swig,
       interfaces.C,
       Checks;
begin
   --  Until 2026-12-18 the directive was one which the preprocessor does not know: an error, which ended the run.
   --
   check (FROM_FIRST = 1,                                      "a header which includes the next of its name is read");
   check (FROM_SECOND = 20,                                    "the next of its name is the one of the folder which follows");
   check (FROM_THIRD = 300,                                    "and the one which that names within quotes is that of the folder after it");

   check (third_level = 300 and second_level = 320,            "what each declares is bound");
   check (first_level = 321 and levels = 321,                  "and what follows the directive in each is read after what the next declares");


   Lists :
   declare
      the_Holder  : aliased include_next.holds    .Item := (before => 1, APPLE_member => 2, PEAR_member => 3, after => 4);
      the_Guarded : aliased include_next.guarded  .Item := (held => 5);
      the_Other   : aliased include_next.read_once.Item := (held => 6);
   begin
      check (    Numbers'Enum_Rep (APPLE_NUMBER) = 3
             and Numbers'Enum_Rep (PEAR_NUMBER)  = 5
             and Numbers'Enum_Rep (LAST_NUMBER)  = 6,          "a list which is included within an enumeration gives its literals");
      check (    Again'Enum_Rep (PEAR_AGAIN) = 15
             and Again'Enum_Rep (LAST_AGAIN) = 16,             "and so it does where a comment ahead of it names a namespace");
      check (the_Holder.after = 4,                             "within a structure, its members");
      check (APPLE_times (2) = 6 and PEAR_times (2) = 10,      "and by itself, functions: it is read each time");
      check (number_table = (3, 5, 0),                         "within the value of an array, its elements");
      check (weighed (1, 2, each => 10) = 30,                  "and within the brackets of a function, its parameters");
      check (held_of (the_Guarded'unchecked_Access, the_Other'unchecked_Access) = 11,
                                                               "a header which is guarded is read once");
      check (commented = (1, 2, 3),                            "comments among the elements of an array are passed over");
      check (on_lines (0, 1) = 2 and on_lines (1, 0) = 3,      "and so are the ends of its lines");
      check (    with_marks'Length = 6
             and Character (with_marks (2)) = '"' and Character (with_marks (5)) = ascii.HT,
                                                               "what stands within quotes is as it is written");
   end Lists;

   finish;
end Tester;
