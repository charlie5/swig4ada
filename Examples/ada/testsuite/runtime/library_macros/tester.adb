with
     library_macros.Binding,
     library_macros.Lm_shape,

     interfaces.C,

     Checks;


procedure Tester
--
--  A header which asks what the C++ library of the compiler has, generated with '-compiler-macros -std=c++17': the tool
--  then takes the branch which the compiler of the wrapper takes. Each constant is what the tool read, and each function
--  what G++ compiled.
--
is
   use library_macros,
       library_macros.Binding,
       interfaces.C,
       Checks;
begin
   Ahead_of_the_includes_of_the_header :
   begin
      check (LM_EARLY_EXCHANGE = compiled_early_exchange and compiled_early_exchange = 1,   "a macro of what every wrapper includes first is there from the start");
      check (LM_EARLY_ANY      = compiled_early_any      and compiled_early_any      = 1,   "and one of what the interface file says that its code includes");
      check (LM_EARLY_OPTIONAL = compiled_early_optional and compiled_early_optional = 0,   "one of a header which nothing has included yet is not");
   end Ahead_of_the_includes_of_the_header;


   At_an_include :
   begin
      check (LM_VARIANT     = compiled_variant     and compiled_variant     = 0,            "an '#include' which is not read defines nothing");
      check (LM_OPTIONAL    = compiled_optional    and compiled_optional    = 1,            "a header of the library defines its macro where it is included");
      check (LM_OPTIONAL_IS = compiled_optional_is and compiled_optional_is >= 201606,      "with the value which the library gives it");
      check (LM_SPAN        = compiled_span        and compiled_span        = 0,            "a header which has nothing at the standard defines nothing");
   end At_an_include;


   A_class_which_is_laid_out_by_a_macro :
   declare
      the_Shape : aliased Lm_shape.Item;
   begin
      the_Shape.narrow := 42;

      check (Lm_shape.Item'Object_Size / 8 = Integer (lm_size_of_shape),        "a class is laid out by the branch which the compiler takes");
      check (lm_narrow (the_Shape'unchecked_Access) = 42,                       "and C++ reads its member where Ada wrote it");
   end A_class_which_is_laid_out_by_a_macro;


   Whether_the_compiler_has_a_header :
   begin
      check (LM_FILESYSTEM_AHEAD = compiled_filesystem_ahead and compiled_filesystem_ahead = 0,   "a macro of a header which is not yet included");
      check (LM_HAS_VERSION      = compiled_has_version      and compiled_has_version      = 1,   "the compiler has a header of its library");
      check (LM_HAS_ABSENT       = compiled_has_absent       and compiled_has_absent       = 0,   "and has not one which is nowhere");
      check (LM_FILESYSTEM       = compiled_filesystem       and compiled_filesystem       = 1,   "<version> has every macro of the library");
   end Whether_the_compiler_has_a_header;


   Checks.finish;
end Tester;
