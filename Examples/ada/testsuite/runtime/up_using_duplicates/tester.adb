with
     using_duplicates.UsedFromNS,
     using_duplicates.ContainerUsedFromNS,

     interfaces.C,

     Checks;


procedure Tester
--
--  The case 'using_duplicates' of upstream's suite, after its Python test: an instance of a template whose argument is a
--  class which a 'using' declaration brings in, twice.
--
is
   use using_duplicates,
       interfaces.C,
       Checks;

   the_Used      : UsedFromNS.Item                    := UsedFromNS.construct;
   the_Container : constant ContainerUsedFromNS.Item := ContainerUsedFromNS.construct;
begin
   the_Used.value := 42;
   ContainerUsedFromNS.set (the_Container, the_Used);

   check (ContainerUsedFromNS.get (the_Container).value = 42,           "a class which is brought in by 'using', given and taken");
   check (the_Container.item.value = 42,                                "and as a member");

   finish;
end Tester;
