with
     li_attribute.A,
     li_attribute.B,
     li_attribute.Param_i,
     li_attribute.MyFoo,
     li_attribute.MyClass,
     li_attribute.MyClassVal,
     li_attribute.MyStringyClass,

     swig.std_Strings,
     interfaces.C,

     Checks;


procedure Tester
--
--  The case 'li_attribute' of upstream's suite, after its Python test: the attributes of 'attribute.i', each a member
--  variable which '%extend' adds and whose functions call those of the class: of a number, read and set, read alone and
--  renamed, of a template instance, of a pointer, of a structure by reference and by value, and of a string.
--
is
   use li_attribute,
       swig.std_Strings,
       interfaces.C,
       Checks;

   use type A.Pointer;

   --  A structure or a string which is given by value is made by 'new' (the input's '%newobject'), which Python frees
   --  and Ada cannot, as the binding has no function which deletes it, and the check for leaks is told to pass over it.
   --
   procedure pass_over_Leaks   with Import, Convention => C, External_Name => "__lsan_disable";
   procedure look_for_Leaks    with Import, Convention => C, External_Name => "__lsan_enable";

   the_A : aliased A.Item := A.construct (1, 2, 3);
begin
   numbers :
   begin
      check (A.a (the_A) = 1,                                           "an attribute of a number");
      A.set_a (the_A, 3);
      check (A.a (the_A) = 3,                                           "which is set");

      check (A.b (the_A) = 2,                                           "an attribute of a function which returns a reference");
      A.set_b (the_A, 5);
      check (A.b (the_A) = 5 and A.d (the_A) = 5,                       "which is set, and renamed");
      check (A.c (the_A) = 3,                                           "one which is read alone");

      declare
         the_Param : constant Param_i.Item := Param_i.construct (7);
      begin
         check (Param_i.value (the_Param) = 7,                          "of a template instance");
         Param_i.set_value (the_Param, 3);
         check (Param_i.value (the_Param) = 3,                          "which is set");
      end;
   end numbers;

   pointers :
   declare
      the_B : constant B.Item := B.construct (the_A'unchecked_Access);
   begin
      check (A.c (B.a (the_B).all) = 3,                                 "an attribute of a pointer");
   end pointers;

   structures :
   declare
      the_Foo   : aliased  MyFoo.Item      := (x => 8);
      the_Class : constant MyClass.Item    := MyClass.construct;
      the_Val   : constant MyClassVal.Item := MyClassVal.construct;
   begin
      MyClass.set_Foo (the_Class, the_Foo'unchecked_Access);
      check (MyClass.Foo (the_Class).x = 8,                             "an attribute of a structure, by reference");
      MyClass.set_Foo2 (the_Class, the_Foo'unchecked_Access);
      check (MyClass.Foo2 (the_Class).x = 8,                            "and through functions of a reference");

      pass_over_Leaks;
      check (MyClassVal.ReadWriteFoo (the_Val).x = -1,                  "an attribute of a structure, by value");
      check (MyClassVal.ReadOnlyFoo (the_Val).x = -1,                   "and one which is read alone");
      MyClassVal.set_ReadWriteFoo (the_Val, the_Foo'unchecked_Access);
      check (MyClassVal.ReadWriteFoo (the_Val).x = 8,                   "which is set");
      check (MyClassVal.ReadOnlyFoo (the_Val).x = 8,                    "and read by the other");
      look_for_Leaks;
   end structures;

   strings :
   declare
      Initial     : aliased std_String := to_std_String (to_C ("initial string"));
      Changed     : aliased std_String := to_std_String (to_C ("changed string"));
      the_Stringy : MyStringyClass.Item := MyStringyClass.construct (Initial'unchecked_Access);
   begin
      pass_over_Leaks;
      check (to_Ada (MyStringyClass.ReadWriteString (the_Stringy).all) = "initial string",   "an attribute of a string");
      check (to_Ada (MyStringyClass.ReadOnlyString  (the_Stringy).all) = "initial string",   "and one which is read alone");
      MyStringyClass.set_ReadWriteString (the_Stringy, Changed'unchecked_Access);
      check (to_Ada (MyStringyClass.ReadWriteString (the_Stringy).all) = "changed string",   "which is set");
      check (to_Ada (MyStringyClass.ReadOnlyString  (the_Stringy).all) = "changed string",   "and read by the other");
      look_for_Leaks;

      MyStringyClass.destruct_0 (the_Stringy);
      destruct (Changed);
      destruct (Initial);
   end strings;

   finish;
end Tester;
