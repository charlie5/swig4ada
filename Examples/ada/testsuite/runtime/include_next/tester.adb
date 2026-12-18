with
     include_next.Binding,

     interfaces.C,

     Checks;


procedure Tester
--
--  Headers of one name in three folders of the search path, each of which includes the next of its name
--  ('#include_next', of GNU C), generated with '-includeall'.
--
is
   use include_next,
       include_next.Binding,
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

   finish;
end Tester;
