with
     kept_storage.Binding,
     kept_storage.Coded,
     kept_storage.Viewed,
     kept_storage.Named_so,
     kept_storage.Indexed,
     kept_storage.Stored,
     kept_storage.Room,
     kept_storage.Counted,
     kept_storage.Various,
     kept_storage.Shared,
     kept_storage.Sharer,
     kept_storage.Category,
     kept_storage.Hider,
     kept_storage.Locale,
     kept_storage.Nothing,
     kept_storage.Aligned,
     kept_storage.Own,
     kept_storage.Below,
     kept_storage.Hidden_new,
     kept_storage.Placed,
     kept_storage.With_a_table,

     interfaces.C.Strings,
     System,

     Checks;


procedure Tester
--
--  Members whose type the interface does not show, and whose size is known. The wrapper checks that each record has the layout of its
--  class; the checks are that an object which Ada declares is whole for C++, and that what follows such a member is where C++ has it.
--
is
   use kept_storage,
       kept_storage.Binding,
       Checks;

   package C renames interfaces.C;

   use type C.int,
            C.short,
            C.unsigned_long,
            C.unsigned_char;

begin
   Small_Values :
   declare
      the_Coded   : aliased Coded  .Item := coded_of (10);
      the_Viewed  : aliased Viewed .Item := viewed_of (C.To_C ('x'));
      the_Indexed :         Indexed.Item := Indexed.construct;
   begin
      check (the_Coded.before = 10 and the_Coded.after = 11,      "what is about a 'std::error_code' is where C++ has it");
      check (coded_sum (the_Coded'unchecked_Access) = 21,         "and an object which holds one is given back");
      check (the_Viewed.after = 5,                                "a member after three views of strings");
      check (viewed_sum (the_Viewed'unchecked_Access) = 17,       "which the object keeps");
      check (the_Indexed.after = 22,                              "a member after a 'std::type_index'");
      check (Named_so.Item'Size = 24 * 8,                         "one which a typedef names");
   end Small_Values;


   Sizes_of_them :
   declare
      the_Stored : aliased Stored.Item := stored_of (100);
      the_Room   : aliased Room  .Item := Room.construct;
   begin
      check (Stored.Item'Size = 24 * 8,                           "a length which is the size of a 'std::error_code'");
      check (the_Stored.flags = 100 and flags_of (the_Stored'unchecked_Access) = 109,
                                                                  "what follows a union of that length");
      check (the_Room.last = 8,                                   "what follows a union which holds a view of a string");
      check (last_of (the_Room'unchecked_Access) = 8,             "as C++ has it");
   end Sizes_of_them;


   Atomic_Numbers :
   declare
      the_Counted : aliased Counted.Item := Counted.construct;
      the_Various : aliased Various.Item := Various.construct;
      the_Shared  : aliased Shared .Item := Shared .construct;
      the_Sharer  : aliased Sharer .Item := Sharer .construct;
   begin
      check (the_Counted.last = 4,                                "what follows an atomic number, a truth value and a flag");
      check (last_of_counted (the_Counted'unchecked_Access) = 4,  "as C++ has it");
      check (the_Various.last = 5,                                "what follows atomic numbers of twelve types");
      check (last_of_various (the_Various'unchecked_Access) = 5,  "as C++ has it");

      Shared.retain (the_Shared);
      check (Shared.use_count (the_Shared'unchecked_Access) = 2,  "an object of Ada counts its references");
      check (the_Shared.tail = 6,                                 "and what follows the count is where it is");
      check (Sharer.kind (the_Sharer'unchecked_Access) = 7,       "a class which is derived from one");
   end Atomic_Numbers;


   Lengths_within_an_unnamed_Union :
   declare
      the_Category : aliased Category.Item := Category.construct;
      the_Hider    : Hider.Item;
   begin
      check (the_Category.after = 12,                             "what follows a union whose length a constant of the class gives");
      check (after_of (the_Category'unchecked_Access) = 12,       "as C++ has it");
      check (Hider.Item'Size = Integer (size_of_hider) * 8,       "a constant of the class hides one which is declared outside it");
      check (the_Hider.held.v'Length = 8,                         "in a structure with no name");
      check (the_Hider.held.the_in.w'Length = 7,                  "and in one which that one holds");
   end Lengths_within_an_unnamed_Union;


   Pointers_to_what_a_Keyword_names :
   declare
      the_Locale  : aliased Locale .Item;
      the_Nothing : aliased Nothing.Item := Nothing.construct;
   begin
      the_Locale.last         := 13;
      the_Locale.names (1, 2) := interfaces.C.Strings.null_Ptr;
      check (Locale.Item'Size = Integer (size_of_locale) * 8,     "a structure with an array of pointers to one which a keyword alone names");
      check (last_of_locale (the_Locale'unchecked_Access) = 13,   "what follows it is where C++ has it");

      check (the_Nothing.last = 9,                                "what follows members of the type of the null pointer");
      check (last_of_nothing (the_Nothing'unchecked_Access) = 9,  "as C++ has it");
      check (takes_null (system.null_Address) = 1,                "a function takes one");
   end Pointers_to_what_a_Keyword_names;


   Lengths_which_are_Alignments :
   begin
      check (Aligned.Item'Size = Integer (size_of_aligned) * 8,   "a class whose members are as long as an alignment is");
   end Lengths_which_are_Alignments;


   Classes_which_new_does_not_make :
   declare
      the_Own    :         Own         .Item := Own         .construct;
      the_Other  :         Own         .Item := Own         .construct (44);
      the_Below  :         Below       .Item := Below       .construct;
      the_Hidden :         Hidden_new  .Item := Hidden_new  .construct;
      the_Placed :         Placed      .Item := Placed      .construct;
      the_Virt   : aliased With_a_table.Item := With_a_table.construct;
   begin
      check (the_Own.n = 4 and the_Other.n = 44,                  "a class whose 'operator new' is deleted has its constructors");
      check (the_Below.m = 2,                                     "and so has one which is derived from it");
      check (the_Hidden.n = 5,                                    "one whose 'operator new' is private");
      check (the_Placed.n = 6,                                    "one which has that of a place alone");
      check (With_a_table.f (the_Virt'unchecked_Access) = 31,     "and one with virtual functions");
   end Classes_which_new_does_not_make;


   Checks.finish;
end Tester;
