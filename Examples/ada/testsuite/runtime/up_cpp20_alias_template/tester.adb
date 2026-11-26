with
     cpp20_alias_template.Binding,
     cpp20_alias_template.BoxInt,

     interfaces.C,

     Checks;


procedure Tester
--
--  The case 'cpp20_alias_template' of upstream's suite, after its Python test: functions which return instances of
--  alias templates whose parameters are constrained by concepts of C++20 (one of them not shown to SWIG), each of
--  which is the instance of the template which it names.
--
is
   use cpp20_alias_template,
       cpp20_alias_template.Binding,
       interfaces.C,
       Checks;

   Plain  : constant BoxInt.Item := make_plain  (10);
   Num    : constant BoxInt.Item := make_num    (10);
   Req    : constant BoxInt.Item := make_req    (10);
   Unseen : constant BoxInt.Item := make_unseen (10);
begin
   check (BoxInt.get (Plain) = 10,                                      "an alias template");
   check (BoxInt.get (Num) = 10,                                        "one whose parameter is constrained by a concept");
   check (BoxInt.get (Req) = 10,                                        "and by a requires clause");
   check (BoxInt.get (Unseen) = 10,                                     "and by a concept which SWIG is not shown");

   BoxInt.set (Plain, 42);
   check (BoxInt.get (Plain) = 42,                                      "and which is set");

   finish;
end Tester;
