with
     compiler_macros.Binding,
     compiler_macros.Cm_packed,
     compiler_macros.Cm_aligned,
     compiler_macros.Cm_worded,
     compiler_macros.Cm_failure,
     compiler_macros.Cm_typed,
     compiler_macros.Cm_counted,
     compiler_macros.Cm_apart,
     compiler_macros.Cm_chosen,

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


   What_GCC_has_for_atomic_operations :
   declare
      the_Counted : aliased Cm_counted.Item;
      the_Orders  : constant array (0 .. 5) of Cm_order := [cm_relaxed, cm_consume, cm_acquire, cm_release, cm_acq_rel, cm_seq_cst];
   begin
      check (CM_ATOMIC_BY_BUILTINS = atomic_by_builtins
             and atomic_by_builtins = 1,                                   "a header which takes GCC's builtins for its atomic type, where the orders of memory are named, takes them");

      the_Counted.count := 30;
      the_Counted.after := char'Val (7);

      check (Cm_counted.Item'Object_Size / 8 = Integer (size_of_counted),  "and its class is the one which GCC compiles");
      check (counted_sum (the_Counted'unchecked_Access) = 37,              "whose members C++ reads where Ada wrote them");

      for Each in the_Orders'Range
      loop
         check (Cm_order'Enum_Rep (the_Orders (Each)) = order_of (int (Each))
                and order_of (int (Each)) = int (Each),                    "an order of memory has the number which GCC gives it:" & Each'Image);
      end loop;

      check (CM_HLE = compiled_hle and compiled_hle > 0,                   "and so have the two of its orders which elide a lock");
      check (CM_LOCK_FREE = compiled_lock_free and compiled_lock_free > 0, "which of its types are free of locks is told of, for nine of them");
      check (CM_OF_POINTERS = compiled_pointers and compiled_pointers > 0, "and for a pointer, with what a flag which is set holds");
      check (CM_SWAPS_EACH_WIDTH = swaps_each_width
             and swaps_each_width = 1,                                     "and the widths which its older builtins swap");
   end What_GCC_has_for_atomic_operations;


   Its_ABI_and_its_weak_symbols :
   declare
      the_Apart : aliased Cm_apart.Item;
   begin
      check (CM_ABI = compiled_abi and compiled_abi >= 1002,               "the version of the ABI of C++ is that of the compiler which built the tool");
      check (CM_WEAK = compiled_weak and compiled_weak = 1,                "that it has weak symbols is told of");
      check (1000 * CM_KEPT_APART + CM_NEARBY = compiled_apart,            "the sizes by which it keeps objects apart and together are told of");

      the_Apart.first  := char'Val (1);
      the_Apart.second := char'Val (20);
      the_Apart.after  := char'Val (50);

      check (Cm_apart.Item'Object_Size / 8 = Integer (size_of_apart),      "a class which is laid out by them is the one which GCC compiles");
      check (apart_sum (the_Apart'unchecked_Access) = 71,                  "whose members C++ reads where Ada wrote them");
   end Its_ABI_and_its_weak_symbols;


   What_the_processor_has :
   declare
      the_Chosen : aliased Cm_chosen.Item;
   begin
      check (CM_VECTOR_UNIT = compiled_vector_unit,                        "what the processor has of its vector unit is told of as the compiler has it");
      check (CM_OLDER_UNIT = compiled_older_unit,                          "and so is its older unit, and that its state is saved");
      check (CM_LATER_UNIT = 0 and compiled_later_unit = 0,                "what a compile has only where it is told a later processor is not told of");

      the_Chosen.value := 2.5;
      the_Chosen.after := char'Val (4);

      check (Cm_chosen.Item'Object_Size / 8 = Integer (size_of_chosen),    "a class which a header shapes by the processor's unit is the one which GCC compiles");
      check (chosen_sum (the_Chosen'unchecked_Access) = 6.5,               "whose members C++ reads where Ada wrote them");
   end What_the_processor_has;


   What_is_told_of_the_compiler :
   begin
      check (CM_IS_CPP = compiled_is_cpp and compiled_is_cpp = 1,          "the macros which G++ has for C++ are told of");
      check (CM_VERSION >= 4 and compiled_version >= 4,                    "and the version of the compiler which built the tool");
      check (CM_AS_GIVEN = 77,                                             "one which the command line defines is as it was given");
      check (after_the_macros = 99,                                        "what follows a header's own definition of one is bound");
   end What_is_told_of_the_compiler;


   Checks.finish;
end Tester;
