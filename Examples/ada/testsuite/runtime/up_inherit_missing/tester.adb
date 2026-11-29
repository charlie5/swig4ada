with
     inherit_missing.Binding,
     inherit_missing.Pointers,
     inherit_missing.Bar,
     inherit_missing.Spam,

     interfaces.C.Strings,
     ada.unchecked_Conversion,
     System,

     Checks;


procedure Tester
--
--  The case 'inherit_missing' of upstream's suite, after its Python test: a class whose base class
--  is declared and never given to SWIG, and a class which is derived from it. The base is known
--  only by a pointer, so an object of a derived class is given as one by its address.
--
is
   use inherit_missing,
       inherit_missing.Binding,
       interfaces.C.Strings,
       Checks;

   function as_Foo is new ada.unchecked_Conversion (System.Address, Pointers.Foo_Pointer);

   the_Foo  : constant Pointers.Foo_Pointer := new_Foo;
   --  'Bar' is derived from a class which the tool is not shown, so its layout is not known, nor that of 'Spam',
   --  which is derived from it: C++ alone makes an object of either. (Until 2026-11-29 each was constructed in an
   --  object which Ada declared, of a record which had nothing of the base.)
   --
   the_Bar  : constant Bar .Pointer         := Bar .new_Item;
   the_Spam : constant Spam.Pointer         := Spam.new_Item;
   as_Bar   : constant Bar .Pointer         := Bar.Pointer (the_Spam);
begin
   check (String'(Value (do_blah (the_Foo)))                  = "Foo::blah",    "the function of the base which is not known");
   check (String'(Value (do_blah (as_Foo (the_Bar .all'Address)))) = "Bar::blah",    "that of a class which is derived from it, called by C++ through the base");
   check (String'(Value (do_blah (as_Foo (the_Spam.all'Address)))) = "Spam::blah",   "and of a class derived from that");
   check (String'(Value (as_Bar.blah))                        = "Spam::blah",   "which Ada dispatches to as well");

   delete_Foo (the_Foo);
   Spam.delete (the_Spam);
   Bar .delete (the_Bar);
   finish;
end Tester;
