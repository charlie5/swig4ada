with
     default_args_c.Binding,
     default_args_c.FooStruct,
     default_args_c.StaticStruct,

     swig.Pointers,
     interfaces.C,

     Checks;


procedure Tester
--
--  The case 'default_args_c' of upstream's suite, after its Python test, in C: functions with default arguments,
--  of the module, which '%extend' adds to a structure, and which it adds as static functions. In C a function has
--  one form, of all its arguments, whose defaults are given in Ada, so that the caller may leave them out.
--
is
   use default_args_c,
       default_args_c.Binding,
       interfaces.C,
       Checks;

   the_Foo : constant FooStruct.Item := (num => 0);
   Number  : aliased  int            := 1;
begin
   check (foo1 = 1,                                                     "a function with its default argument, '42 || 3'");
   check (foo43 = 43,                                                   "and another, '42 | 3'");
   check (foo1 (42) = 42,                                               "and given it");

   FooStruct.no_arg  (the_Foo);
   FooStruct.one_req (the_Foo, Number'unchecked_Access);
   FooStruct.one_opt (the_Foo);
   FooStruct.one_opt (the_Foo, null);
   FooStruct.two_arg (the_Foo, Number'unchecked_Access);
   FooStruct.two_arg (the_Foo, Number'unchecked_Access, null);
   check (True,                                                         "the functions which '%extend' adds to a structure, with and without their defaults");

   StaticStruct.no_arg;
   StaticStruct.one_req (Number'unchecked_Access);
   StaticStruct.one_opt;
   StaticStruct.one_opt (null);
   StaticStruct.two_arg (Number'unchecked_Access);
   StaticStruct.two_arg (Number'unchecked_Access, null);
   check (True,                                                         "and the static functions which it adds");

   global_opts1;
   global_opts1 (null);
   global_opts2 (Number'unchecked_Access);
   global_opts2 (Number'unchecked_Access, null);
   check (True,                                                         "and two functions of the module");

   finish;
end Tester;
