with
     cpp17_using_typename_pack.CollectorInt,

     interfaces.C,

     Checks;


procedure Tester
--
--  The case 'cpp17_using_typename_pack' of upstream's suite, after its Python test: an instance of a class template whose
--  member type is brought in from each of a pack of bases ('using typename Bases::value_type ...;'), which its functions
--  take and return.
--
is
   use cpp17_using_typename_pack,
       interfaces.C,
       Checks;

   the_Collector : constant CollectorInt.Item := CollectorInt.construct;
begin
   check (CollectorInt.zero (the_Collector) = 0,                        "a function whose result is the type of a base of the pack");
   check (CollectorInt.echo (the_Collector, 42) = 42,                   "and one which takes it");

   finish;
end Tester;
