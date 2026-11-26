with
     cpp11_variadic_function_templates.Binding,
     cpp11_variadic_function_templates.A,
     cpp11_variadic_function_templates.B,
     cpp11_variadic_function_templates.C,
     cpp11_variadic_function_templates.D,
     cpp11_variadic_function_templates.EmplaceContainer,

     interfaces.C,

     Checks;


procedure Tester
--
--  The case 'cpp11_variadic_function_templates' of upstream's suite, after its Python test: instances of variadic
--  function templates, of a member with rvalue reference parameters, and of a function of which a second template, of
--  two parameters, is the closer match where it fits.
--
is
   use cpp11_variadic_function_templates,
       cpp11_variadic_function_templates.Binding,
       interfaces.C,
       Checks;

   the_A : aliased A.Item := A.Item (A.construct);
   the_B : aliased B.Item := B.Item (B.construct);
   the_C : aliased C.Item := C.Item (C.construct);
   the_D : aliased D.Item := D.Item (D.construct);

   the_Container : constant EmplaceContainer.Item := EmplaceContainer.construct;
begin
   EmplaceContainer.emplace (the_Container, the_A'unchecked_Access);
   EmplaceContainer.emplace (the_Container, the_A'unchecked_Access, the_B'unchecked_Access);
   EmplaceContainer.emplace (the_Container, the_A'unchecked_Access, the_B'unchecked_Access, the_C'unchecked_Access);
   EmplaceContainer.emplace (the_Container, the_A'unchecked_Access, the_B'unchecked_Access, the_C'unchecked_Access, the_D'unchecked_Access);
   check (the_A.a = 100 and the_D.d = 400,                              "an instance of a variadic member template for each number of arguments");

   check (variadicmix1 = 20,                                            "an instance of a variadic function of no argument");
   check (variadicmix1 (the_A) = 20,                                    "of one");
   check (variadicmix1 (the_A, the_B) = 10,                             "and of two, where the template of two is the closer match");
   check (variadicmix1 (the_A, the_B, the_C) = 20,                      "of three");
   check (variadicmix1 (11, 22) = 10,                                   "and of two numbers");

   D.destruct_0 (the_D);
   C.destruct_0 (the_C);
   B.destruct_0 (the_B);
   A.destruct_0 (the_A);
   finish;
end Tester;
