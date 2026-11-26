with
     using_member.AA,
     using_member.B,
     using_member.BB,
     using_member.CC,
     using_member.DD,

     swig,
     interfaces.C,

     Checks;


procedure Tester
--
--  The case 'using_member' of upstream's suite, after its Python test: 'using' declarations of overloads of a base,
--  named through a 'using' of the base in its namespace, beside an overload of the class, and renamed: the declaration
--  brings in the overloads where they keep their name ('CC', 'DD'), and not where the class renames its own and not
--  theirs ('BB', whose overloads of the base are reached through it).
--
is
   use using_member,
       interfaces.C,
       Checks;

   True  : constant swig.bool := swig.bool'Val (1);

   the_B  : constant B .Item := B .construct;
   the_BB : constant BB.Item := BB.construct;
   the_CC : constant CC.Item := CC.construct;
   the_DD : constant DD.Item := DD.construct;
begin
   check (B.get (the_B, int'(1)) = 10 and B.get (the_B, double'(1.0)) = 20,
          "an overload of the base which 'using' names, beside that of the class");

   check (AA.greater (BB.as_AA (the_BB).all, int'(1))       = 0
      and AA.greater (BB.as_AA (the_BB).all, C_float'(1.0)) = 1,      "the renamed overloads of the base, through it");
   check (BB.great (the_BB, True) = 2,                                  "and the overload of the class");

   check (CC.greater (the_CC, int'(10)) = 0 and CC.greater (the_CC, C_float'(10.0)) = 1,
          "the overloads of the base, renamed as the class renames its own");
   check (CC.greater (the_CC, True) = 20,                               "and that of the class");

   check (DD.greater (the_DD, int'(10)) = 0 and DD.greater (the_DD, C_float'(10.0)) = 1,
          "and where the class renames its own otherwise");
   check (DD.greaterstill (the_DD, True) = 30,                          "its own, by its name");

   finish;
end Tester;
