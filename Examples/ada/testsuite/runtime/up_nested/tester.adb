with
     nested.Binding,
     nested.x_t,
     nested.y_t,
     nested.a_t,
     nested.b_t,
     nested.c_t,
     nested.d_t,
     nested.OuterStructNamed,
     nested.OutSt,

     interfaces.C,

     Checks;


procedure Tester
--
--  The case 'nested' of upstream's suite, after its Python test, in C: unions nested in structures, named and not,
--  each a member of its structure, which C sets and Ada reads, and structures and unions nested more deeply. A union
--  type was not known until 2026-11-27, and each member of one was left out.
--
is
   use nested,
       nested.Binding,
       interfaces.C,
       Checks;

   the_X : aliased x_t.Item;
   the_Y : aliased y_t.Item;
   the_A : aliased a_t.Item;
   the_B : aliased b_t.Item;
   the_C : aliased c_t.Item;
   the_D : aliased d_t.Item;
begin
   set_union_values (100, the_X'unchecked_Access, the_Y'unchecked_Access, the_A'unchecked_Access,
                          the_B'unchecked_Access, the_C'unchecked_Access, the_D'unchecked_Access);

   check (the_X.duplicate_p.x = 100,                                    "a member of a named union, in a structure with no name");
   check (the_Y.duplicate_p.y = 101,                                    "another");
   check (the_A.duplicate_p.a = 102,                                    "in a named structure");
   check (the_B.duplicate_p.b = 103,                                    "another");
   check (the_C.duplicate_p.c = 104,                                    "of a union with no name");
   check (the_D.duplicate_p.d = 105,                                    "another");

   declare
      the_Outer : OuterStructNamed.Item;
      the_OutSt : OutSt.Item;
   begin
      the_Outer.inner_struct_named.dd := 1.5;
      the_Outer.inner_union_named.ff  := 7;
      check (the_Outer.inner_struct_named.dd = 1.5
         and the_Outer.inner_union_named.ff  = 7,                       "a named structure and union, each a member");

      the_OutSt.EmbedUn.NstdSt.InSt.blue := 3;
      the_OutSt.EmbedUn.NstdSt.InUn.red  := 4;
      check (the_OutSt.EmbedUn.NstdSt.InSt.blue = 3
         and the_OutSt.EmbedUn.NstdSt.InUn.red  = 4,                    "and unions and structures nested more deeply");
   end;

   finish;
end Tester;
