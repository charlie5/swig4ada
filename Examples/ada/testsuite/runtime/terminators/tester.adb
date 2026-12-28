with
     terminators.Binding,
     terminators.Pointers,
     terminators.spot,
     terminators.choice,
     terminators.line,
     terminators.shape,
     terminators.account,
     terminators.the_entry,

     interfaces.C.Strings,

     Checks;


procedure Tester
--
--  Arrays which C ends by an element of zeros, each read through its pointer with no terminator stated: the default
--  terminator of the pointers of a type is the zero of that type, which for a structure names each member with the zero
--  of its own. (Until 2026-12-27 that of a structure was '(others => <>)', which gave no member a value: an array was
--  read to whatever those bytes held.)
--
is
   use terminators,
       interfaces.C,
       Checks;

   use type interfaces.C.Strings.chars_ptr,
            spot.Item;

begin
   Structures_of_Numbers :
   declare
      the_Spots : constant spot.Pointer    := Binding.spots;
      Read      : constant spot.Item_Array := spot.C_Pointers.Value (the_Spots);
   begin
      check (spot.C_Pointers.Virtual_Length (the_Spots) = 3,          "an array of structures is as long as C has it, up to its element of zeros");
      check (Read'Length = 4 and Read'First = 0,                      "and is read whole, with that element");
      check (Read (0).x = 1 and Read (0).y = 2,                       "its first element is as C has it");
      check (Read (1).x = 0 and Read (1).y = 4,                       "an element whose first member is zero does not end it");
      check (Read (2).x = 5 and Read (2).y = 0,                       "nor does one whose last member is");
      check (Read (3) = (x => 0, y => 0),                             "its last element is the one of zeros");
   end Structures_of_Numbers;


   Structures_with_Pointers :
   declare
      the_Choices : constant choice.Pointer    := Binding.choices;
      Read        : constant choice.Item_Array := choice.C_Pointers.Value (the_Choices);
   begin
      check (choice.C_Pointers.Virtual_Length (the_Choices) = 3,      "an array of structures with a string and a pointer, as 'struct option' is");
      check (String'(Strings.Value (Read (0).name)) = "alpha",        "the string of its first element");
      check (Read (1).flag /= null and Read (1).value = 98,           "the pointer and the number of its second");
      check (Read (2).name = Strings.null_Ptr and Read (2).flag /= null,
                                                                      "an element with no string and a pointer does not end it");
      check (Read (3).name = Strings.null_Ptr and Read (3).flag = null and Read (3).value = 0,
                                                                      "the element with a null string, a null pointer and zeros does");
   end Structures_with_Pointers;


   Structures_within_Structures :
   declare
      the_Lines  : constant line.Pointer     := Binding.lines;
      the_Shapes : constant shape.Pointer    := Binding.shapes;
      Read       : constant shape.Item_Array := shape.C_Pointers.Value (the_Shapes);
   begin
      check (line.C_Pointers.Virtual_Length (the_Lines) = 2,          "an array of structures which hold structures");
      check (line.C_Pointers.Value (the_Lines) (1).to.x = 5,          "an element whose first structure is of zeros does not end it");
      check (shape.C_Pointers.Virtual_Length (the_Shapes) = 2,        "an array of structures which hold an array of those");
      check (Read (0).edges (1).to.y = 4 and Read (0).centre.x = 9,   "its first element is as C has it");
      check (Read (1).edges (1).to.y = 1 and Read (1).centre.y = 0,   "an element with one number in the midst of it does not end it");
   end Structures_within_Structures;


   An_Enumeration_whose_zero_is_not_its_first :
   declare
      the_Accounts : constant account.Pointer    := Binding.accounts;
      Read         : constant account.Item_Array := account.C_Pointers.Value (the_Accounts);
   begin
      check (account.C_Pointers.Virtual_Length (the_Accounts) = 3,    "a member which is an enumeration has the literal of 0 in the terminator");
      check (Read (0).balance = owing and Read (0).owner = 0,         "so an element with the first literal and zeros does not end the array");
      check (Read (2).balance = even and Read (2).owner = 7,          "nor one with the literal of 0 and a number");
      check (Read (3).balance = even and Read (3).owner = 0,          "the one with that literal and zeros does");
   end An_Enumeration_whose_zero_is_not_its_first;


   A_Member_of_each_Kind :
   declare
      the_Entries : constant the_entry.Pointer    := Binding.entries;
      Read        : constant the_entry.Item_Array := the_entry.C_Pointers.Value (the_Entries);
   begin
      check (the_entry.C_Pointers.Virtual_Length (the_Entries) = 3,   "an array of structures with a member of each kind");
      check (Read'Length = 4,                                         "which is read whole");

      check (String'(Strings.Value (Read (0).name)) = "first" and String'(Strings.Value (Read (0).label)) = "labelled",
                                                                      "the strings of its first element");
      check (Read (0).value = 1 and Read (0).flags = 5 and Read (0).shift = -3 and Read (0).small = 200,
                                                                      "its numbers and its bit-fields");
      check (Read (0).letter = 'x' and Boolean (Read (0).truth) and Read (0).weight = 1.5 and Read (0).heavy = 2.5 and Read (0).length = 9,
                                                                      "its character, its truth and its real numbers");
      check (Read (0).balance = owed and Read (0).state = busy,       "its enumerations");
      check (Read (0).numbers.all = 1 and Read (0).step (4) = 8 and Read (0).plain (5) = 10,
                                                                      "its pointers, to a number and to a function");
      check (Read (0).next.value = 0 and Read (0).next.line.to.y = 1, "its pointer to the next element");
      check (String'(Strings.Value (Read (0).names (0))) = "named" and Read (0).names (1) = Strings.null_Ptr,
                                                                      "its array of strings");
      check (Read (0).code (0) = 'c' and Read (0).row (2) = 3 and Read (0).table (1, 1) = 4 and Read (0).triple (1) = 0.5 and Read (0).grid (0, 1) = 6,
                                                                      "its arrays, of one dimension and of two");
      check (Read (0).place.y = 7 and Read (0).corners (1).x = 8 and Read (0).line.to.y = 9,
                                                                      "its structures");

      check (Read (1).value = 0 and Read (1).line.to.y = 1,           "an element with a number in its last member alone does not end the array");
      check (Read (2).name = Strings.null_Ptr and Read (2).line.to.y = 0,
                                                                      "nor does one with a pointer in the midst of it alone");
      check (Read (3).name = Strings.null_Ptr and Read (3).value = 0, "the element of zeros does");
   end A_Member_of_each_Kind;


   Arrays_of_Arrays :
   declare
      the_Triples : constant Pointers.triple_t_Pointer := Binding.triples;
      the_Grids   : constant Pointers.grid_t_Pointer   := Binding.grids;
   begin
      check (Pointers.C_triple_t_Pointers.Virtual_Length (the_Triples) = 2,
                                                                      "an array of arrays is as long as C has it, up to its array of zeros");
      check (Pointers.C_triple_t_Pointers.Value (the_Triples) (1) (2) = 4.0,
                                                                      "an array whose last element alone is not zero does not end it");
      check (Pointers.C_grid_t_Pointers.Virtual_Length (the_Grids) = 2,
                                                                      "so is an array of arrays of two dimensions");
      check (Pointers.C_grid_t_Pointers.Value (the_Grids) (1) (1, 1) = 5,
                                                                      "whose elements are read");
   end Arrays_of_Arrays;



   Arrays_of_an_Enumeration :
   declare
      the_Balances : constant Pointers.balance_Pointer := Binding.balances;
      the_States   : constant Pointers.state_t_Pointer := Binding.states;
   begin
      check (Pointers.C_balance_Pointers.Virtual_Length (the_Balances) = 3,
                                                                      "an array of an enumeration is read to its literal of 0, which is not its first");
      check (Pointers.C_balance_Pointers.Value (the_Balances) = [owing, owed, owing, even],
                                                                      "so its first literal is an element as any other");
      check (Pointers.C_state_t_Pointers.Virtual_Length (the_States) = 2,
                                                                      "one whose first literal is 0 is read to that, as it was");
   end Arrays_of_an_Enumeration;

   finish;
end Tester;
