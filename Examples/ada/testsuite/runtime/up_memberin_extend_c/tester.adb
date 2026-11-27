with
     memberin_extend_c.Person,

     interfaces.C.Strings,

     Checks;


procedure Tester
--
--  The case 'memberin_extend_c' of upstream's suite, after its Python test, in C: the example of the manual, a member which
--  '%extend' adds to a structure, read and set by functions which the interface file defines ('Person_name_get' and
--  '_set'), which make it upper case. The interface file shows SWIG the structure with no data member, so its record has
--  none, and the object is the storage of the structure of C.
--
is
   use memberin_extend_c,
       interfaces.C,
       interfaces.C.Strings,
       Checks;

   Storage    : aliased char_array (1 .. 50) := (others => nul);     -- 'char name[50];'
   the_Person : Person.Item with Import, Address => Storage'Address;

   Name       : chars_ptr := new_String ("Fred Bloggs");
begin
   Person.set_name (the_Person, Name);
   check (String'(Value (Person.name (the_Person))) = "FRED BLOGGS",     "a member which '%extend' adds, set and read by functions");
   check (to_Ada (Storage, trim_Nul => True) = "FRED BLOGGS",           "which set the member which SWIG is not shown");

   free (Name);
   finish;
end Tester;
