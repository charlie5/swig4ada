with
     template_default_arg_overloaded_extend.ResultSet,
     template_default_arg_overloaded_extend.SearchPoint,

     swig,
     interfaces.C.Strings,

     Checks;


procedure Tester
--
--  The case 'template_default_arg_overloaded_extend' of upstream's suite, after its Python test: overloads with default
--  arguments, which '%extend' adds to an instance of a class template and to the template itself, beside one of the
--  template. In what is added to the template, its parameter is replaced by the argument of the instance, even in a
--  string.
--
is
   use template_default_arg_overloaded_extend,
       interfaces.C,
       interfaces.C.Strings,
       Checks;

   True   : constant swig.bool        := swig.bool'Val (1);
   the_RS : constant ResultSet  .Item := ResultSet  .construct;
   the_SP : constant SearchPoint.Item := SearchPoint.construct;

   function "=" (Left : in chars_ptr;   Right : in String) return Boolean
   is (String'(Value (Left)) = Right);

begin
   check (ResultSet.go_get_method   (the_RS, 0, the_SP)      = -1,      "a function added to the instance, with its default argument");
   check (ResultSet.go_get_method   (the_RS, 0, the_SP, 100) = 100,     "and given it");
   check (ResultSet.go_get_template (the_RS, 0, the_SP)      = -2,      "a function added to the template, with its default argument");
   check (ResultSet.go_get_template (the_RS, 0, the_SP, 100) = 100,     "and given it");

   check (ResultSet.over (the_RS)     = "over(int)"
      and ResultSet.over (the_RS, 10) = "over(int)",                    "the function of the template, with and without its default");
   check (ResultSet.over (the_RS, the_SP)     = "over(giai2::SearchPoint, int)"
      and ResultSet.over (the_RS, the_SP, 10) = "over(giai2::SearchPoint, int)",          "its overload added to the instance");
   check (ResultSet.over (the_RS, True, the_SP)     = "over(bool, gaia2::SearchPoint, int)"
      and ResultSet.over (the_RS, True, the_SP, 10) = "over(bool, gaia2::SearchPoint, int)",
          "and that added to the template, with its parameter replaced");

   finish;
end Tester;
