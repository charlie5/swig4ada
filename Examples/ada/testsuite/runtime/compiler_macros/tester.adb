with
     compiler_macros.Binding,
     compiler_macros.Cm_packed,
     compiler_macros.Cm_aligned,
     compiler_macros.Cm_worded,
     compiler_macros.Cm_failure,
     compiler_macros.Cm_typed,

     interfaces.C,

     Checks;


procedure Tester
--
--  A header which asks whether GCC compiles it, generated with '-compiler-macros': the tool then takes the branch which the
--  compiler of the wrapper takes.
--
is
   use compiler_macros,
       compiler_macros.Binding,
       interfaces.C,
       Checks;
begin
   Attributes_which_a_header_has_for_GCC :
   declare
      the_Packed  : aliased Cm_packed .Item := (tag => 'p',  value => 40,  after => char'Val (2));
      the_Aligned : aliased Cm_aligned.Item;
   begin
      check (Cm_packed.Item'Object_Size / 8 = Integer (size_of_packed),    "a structure which a macro of the header packs for GCC");
      check (packed_sum (the_Packed'unchecked_Access) = 42,                "and C++ reads its members where Ada wrote them");

      the_Aligned.value := 50;
      the_Aligned.after := char'Val (3);

      check (Cm_aligned.Item'Object_Size / 8 = Integer (size_of_aligned),  "one which such a macro aligns");
      check (aligned_sum (the_Aligned'unchecked_Access) = 53,              "and its members are where C++ has them");
      check (cm_longer (1) = 2 ** 33,                                      "a typedef behind the word for an extension");
   end Attributes_which_a_header_has_for_GCC;


   The_platform_of_GCC :
   declare
      the_Worded : aliased Cm_worded.Item := (tag => 'w',  word => 60,  after => char'Val (4));
   begin
      check (Cm_worded.Item'Object_Size / 8 = Integer (size_of_worded),    "a branch of GCC's which asks for the size of an address");
      check (worded_sum (the_Worded'unchecked_Access) = 64,                "and the type which it names by a macro of GCC's");
   end The_platform_of_GCC;


   What_GCC_may_be_asked_to_do_without :
   declare
      the_Failure : constant Cm_failure.Item := Cm_failure.construct (7);
      the_Typed   : aliased  Cm_typed  .Item;
   begin
      check (CM_BOTH_ARE_TOLD = both_are_told and both_are_told = 1,       "exceptions and the types of objects are told of");
      check (Cm_failure.Item'Object_Size / 8 = Integer (size_of_failure),  "a class for exceptions is the one which GCC compiles");
      check (Cm_failure.code (the_Failure) = 7,                            "and is made and asked");

      the_Typed.after := char'Val (5);

      check (Cm_typed.Item'Object_Size / 8 = Integer (size_of_typed)
             and typed_after (the_Typed'unchecked_Access) = 5,             "and so is one which holds the type of an object");
   end What_GCC_may_be_asked_to_do_without;


   What_is_told_of_the_compiler :
   begin
      check (CM_IS_CPP = compiled_is_cpp and compiled_is_cpp = 1,          "the macros which G++ has for C++ are told of");
      check (CM_VERSION >= 4 and compiled_version >= 4,                    "and the version of the compiler which built the tool");
      check (CM_AS_GIVEN = 77,                                             "one which the command line defines is as it was given");
      check (after_the_macros = 99,                                        "what follows a header's own definition of one is bound");
   end What_is_told_of_the_compiler;


   Checks.finish;
end Tester;
