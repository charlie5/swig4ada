with
     pure_places.Binding,
     pure_places.Judge,
     pure_places.Fair,
     pure_places.Half_giver,
     pure_places.Half_twins,
     pure_places.Half_keeper,
     pure_places.Half_hider,
     pure_places.Half_unseen,
     pure_places.Half_runner,
     pure_places.Keeper,
     pure_places.Scale,

     Places,

     interfaces.C,

     Checks;


procedure Tester
--
--  Pure virtual functions whose place is held, as Ada cannot define them. A class of C++ which defines such a
--  function, and is abstract still by another, overrides the place holder: a type of Ada which is derived from it
--  defines that other alone, and C++'s call of the first reaches the definition of C++, by the place which Ada
--  left as it was.
--
--  A director defines such a function in C++, by one which Ada overrides: its type overrides the place holder, and a
--  type which is derived from it defines the function of the director.
--
--  That the compiler refuses a type which is derived from the class above, where the function is pure, the launcher
--  holds ('refused', the step "that a type which leaves a held pure function is refused"), and so of a type which is
--  derived from a director that leaves such a function out.
--
is
   use pure_places,
       pure_places.Binding,
       interfaces.C,
       Checks;

begin
   called_through_its_Wrapper :
   declare
      the_Judge : aliased  Places.Judge  := (Fair.construct with null record);     -- The parent part is made by its C++ constructor.
      the_Firm  : constant Judge.Pointer := new_firm;
      the_Sure  : constant Judge.Pointer := new_sure;
   begin
      check (judged_by (the_Judge'unchecked_Access, cell_of (1)) = 111,     "C++ calls its own definition of a function which takes a handle, of an object which Ada made");

      declare
         the_Report : constant Report := Fair.report (the_Judge'Access);
      begin
         check (reported_by (the_Judge'unchecked_Access) = 7,               "and of one which returns a class that the interface file alone declares");
         free_Report (the_Report);
      end;

      check (graded_by (the_Judge'unchecked_Access) = 71,                   "and the function which Ada defines");
      check (Fair.judged (the_Judge'Access, cell_of (2)) = 112,             "Ada calls the first by its function of the wrapper");

      check (judged_by (the_Firm, cell_of (0)) = 110,                       "an object which C++ made has each");
      check (graded_by (the_Firm) = 5,                                      "the one which is bound too");
      check (Judge.judged (the_Firm, cell_of (0)) = 110,                    "and by the function of the wrapper of the class above");

      check (judged_by (the_Sure, cell_of (0)) = 210,                       "a class which defines again what one above it declared pure again has its own");
      check (graded_by (the_Sure) = 6,                                      "and what follows it is in its place");

      Judge.delete (the_Firm);
      Judge.delete (the_Sure);
      Fair.destruct_0 (Fair.Item (the_Judge));
   end called_through_its_Wrapper;


   given_no_Object :
   declare
      the_Giver : aliased Places.Giver := (Half_giver.construct with null record);
   begin
      check (given_by (the_Giver'unchecked_Access) = 23,                    "C++ calls its definition of a function to which no object of the caller can be given");
      check (size_of_giver (the_Giver'unchecked_Access) = 72,               "and what Ada defines after it");

      Half_giver.destruct_0 (Half_giver.Item (the_Giver));
   end given_no_Object;


   told_from_no_Other :
   declare
      the_Twins : aliased Places.Twins := (Half_twins.construct with null record);
   begin
      check (pooled_by (the_Twins'unchecked_Access) = 31,                   "C++ calls its definition of the overload which is bound");
      check (const_pooled_by (the_Twins'unchecked_Access) = 32,             "and of the one which Ada cannot tell from it");
      check (Places.pool (the_Twins'Access).all = 31,                       "Ada calls the first, which its type inherits");
      check (size_of_twins (the_Twins'unchecked_Access) = 73,               "and what Ada defines after the two");

      Half_twins.destruct_0 (Half_twins.Item (the_Twins));
   end told_from_no_Other;


   a_private_Function :
   declare
      the_Keeper : aliased Places.Keeper := (Half_keeper.construct with null record);
   begin
      check (twice_by (the_Keeper'unchecked_Access) = 42,                   "C++ calls its definition of a private function");
      check (Keeper.twice (the_Keeper'Access) = 42,                         "and so it is where Ada calls the function which calls that one");
      check (size_of_keeper (the_Keeper'unchecked_Access) = 74,             "what Ada defines is ahead of it");

      Half_keeper.destruct_0 (Half_keeper.Item (the_Keeper));
   end a_private_Function;


   an_ignored_Function :
   declare
      the_Hider  : aliased Places.Hider  := (Half_hider .construct with null record);
      the_Unseen : aliased Places.Unseen := (Half_unseen.construct with null record);
   begin
      check (hidden_by (the_Hider'unchecked_Access) = 51,                   "C++ calls its definition of a function which the interface file ignores");
      check (size_of_hider (the_Hider'unchecked_Access) = 75,               "and what Ada defines after it");
      check (hidden_by (the_Unseen'unchecked_Access) = 52,                  "so it is where the definition is ignored too");
      check (size_of_hider (the_Unseen'unchecked_Access) = 76,              "with what Ada defines");

      Half_hider .destruct_0 (Half_hider .Item (the_Hider));
      Half_unseen.destruct_0 (Half_unseen.Item (the_Unseen));
   end an_ignored_Function;


   not_Bound :
   declare
      the_Runner : aliased Places.Runner := (Half_runner.construct with null record);
   begin
      check (run_by (the_Runner'unchecked_Access) = 64,                     "C++ calls its definition of a function which cannot be bound");
      check (size_of_runner (the_Runner'unchecked_Access) = 77,             "and what Ada defines after it");

      Half_runner.destruct_0 (Half_runner.Item (the_Runner));
   end not_Bound;


   defined_by_a_Director :
   declare
      the_Balance : aliased Places.Balance;     -- Its parent part is made by the constructor of the director.
   begin
      check (weighed_by (the_Balance'unchecked_Access, 3, 4) = 34,          "C++ calls the function which a director defines, and that one the override of Ada");
      check (unit_of (the_Balance'unchecked_Access) = 78,                   "and what Ada defines after it");

      Scale.destruct_0 (Scale.Item (the_Balance));
   end defined_by_a_Director;

   finish;
end Tester;
