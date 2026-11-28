with
     typedef_funcptr.Binding,

     Operations,

     interfaces.C,

     Checks;


procedure Tester
--
--  The case 'typedef_funcptr' of upstream's suite, after its Python test: functions which take a pointer to a function,
--  of a type with no typedef whose parameters are a typedef, and of two typedefs of such a type, each given a function
--  of Ada, which C++ calls, and then the functions of C++ which the constants of the input name, as upstream's
--  test gives them ('%constant int addf (int x, int y);', of a function which the interface declares nowhere else:
--  it was left out until 2026-11-28).
--
is
   use typedef_funcptr,
       typedef_funcptr.Binding,
       interfaces.C,
       Checks;
begin
   check (do_op (100, 10, Operations.add'Access)      = 110,            "a pointer to a function of a type with no typedef");
   check (do_op (100, 10, Operations.subtract'Access) = 90,             "and another function");

   check (do_op_typedef_int     (100, 10, Operations.add'Access)      = 110
      and do_op_typedef_int     (100, 10, Operations.subtract'Access) = 90,     "of a typedef of the type");

   check (do_op_typedef_Integer (100, 10, Operations.add'Access)      = 110
      and do_op_typedef_Integer (100, 10, Operations.subtract'Access) = 90,     "and of one whose parameters are a typedef");

   check (do_op (100, 10, addf'Access) = 110,                           "a function of C++ which a constant of the interface names is given");
   check (do_op (100, 10, subf'Access) = 90,                            "and another");

   check (do_op_typedef_int     (100, 10, addf'Access) = 110
      and do_op_typedef_int     (100, 10, subf'Access) = 90,            "to a function which takes a typedef of the type");

   check (do_op_typedef_Integer (100, 10, addf'Access) = 110
      and do_op_typedef_Integer (100, 10, subf'Access) = 90,            "and one whose parameters are a typedef");

   check (addf (3, 4) = 7 and subf (3, 4) = -1,                         "each is a function of the binding, which Ada calls too");

   finish;
end Tester;
