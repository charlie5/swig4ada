with
     inherited.Binding,
     inherited.Measure,
     inherited.Graded,
     inherited.Weighed,
     inherited.Printed,
     inherited.Page,
     inherited.Bound,
     inherited.the_Entry,
     inherited.Volume,
     inherited.Shelf,
     inherited.Paint,
     inherited.Tone_2,
     inherited.Reader,
     inherited.Span,
     inherited.Canvas,
     inherited.Sheet,

     Grades,

     interfaces.C,

     Checks;


procedure Tester
--
--  What a class has from its base classes: constructors which a using declaration inherits, places in the vtable
--  which a place holder of a base holds, and the packages which a base and what it names need of each other.
--
is
   use inherited,
       inherited.Binding,
       interfaces.C,
       Checks;

   use type inherited.Weighed.Pointer,
            inherited.Surface;

begin
   inherited_Constructors :
   declare
      One    : aliased Weighed.Item := Weighed.construct (7);
      Scaled : aliased Weighed.Item := Weighed.construct (7, 3);
      Ours   : aliased Grades .Item := (Graded.construct (5) with null record);
   begin
      --  'Weighed' has 'using Graded::Graded;', and 'Graded', which is abstract, 'using Measure::Measure;' in its
      --  private part. (Until 2026-12-06 neither had a constructor of those: the core gave a using declaration in a
      --  private part no symbol, and the Ada module took 'Graded' to have a default constructor, which C++ does not
      --  give it, so that the wrapper did not compile. Found by 'XmpValue' of Exiv2.)
      --
      check (Measure.kind (One'Access) = 7 and One.count = 3,      "a class is constructed by a constructor which it inherits from the base of its base, by two using declarations");
      check (Measure.kind (Scaled'Access) = 21,                    "and by the other one which that base has");
      check (Graded.twice (Ours'Access) = 10 and count_of (Ours'unchecked_Access) = 44,
                                                                   "an abstract class which inherits its constructors is the parent of a type of Ada, and C++ dispatches to that type");

      --  'clone_ ()' is private and pure in 'Measure', protected in 'Graded' and in 'Weighed': its place is held by the
      --  place holder of 'Measure'. (Until 2026-12-06 that of 'Graded' was a new primitive, with a place of its own, so
      --  that every virtual function after it was one place out. Found by 'StringValueBase' of Exiv2.)
      --
      check (One.after = 99 and after_of (One'unchecked_Access) = 99 and grade_of (One'unchecked_Access) = 7,
                                                                   "a virtual function which follows one that overrides a private function of a base is in its place, for Ada and for C++");
      declare
         the_Copy : constant Weighed.Pointer := Weighed.copied (One'Access);
      begin
         check (the_Copy /= null and then (Measure.kind (the_Copy) = 7 and the_Copy.after = 99),
                                                                   "and the function which overrides it is called, as one which is not virtual, and C++ dispatches it");
         Weighed.delete (the_Copy);
      end;

      Graded .destruct_0 (Graded.Item (Ours));
      Weighed.destruct_0 (Scaled);
      Weighed.destruct_0 (One);
   end inherited_Constructors;

   a_defined_Function_which_is_not_Bound :
   declare
      the_Page : aliased Page.Item := Page.construct;
   begin
      --  'Printed::print (Stream&)' is pure, and takes a type which is not shown; 'Page' defines it. (Until 2026-12-06
      --  'Page' was an abstract type of Ada, of which no object could be declared. Found by 'DateValue' of Exiv2.)
      --
      check (print_of (the_Page'unchecked_Access) = 30,             "a class which defines a pure virtual function that cannot be bound is one of which Ada declares an object, which C++ calls that function of");
      check (the_Page.before = 1 and the_Page.after = 20,          "and the virtual functions about it are in their places");

      Page.destruct_0 (the_Page);
   end a_defined_Function_which_is_not_Bound;

   a_Member_which_is_not_Assigned :
   declare
      the_Bound : aliased Bound.Item := Bound.construct;
   begin
      --  'Bound' has a member which is a 'std::unique_ptr', and is derived from a class with virtual functions, so its
      --  members are reached by functions. (Until 2026-12-05 that member was given functions which copy and assign
      --  it, and the wrapper did not compile. Found by 'RemoteIo' of Exiv2.)
      --
      check (Bound.held (the_Bound'Access) = 11 and Bound.plain (the_Bound'Access) = 6,
                                                                   "a class with a member which cannot be copied is bound, and the member beside it is read by its function");
      Bound.set_plain (the_Bound, 60);
      check (Bound.held (the_Bound'Access) = 65,                   "and set");

      Bound.destruct_0 (the_Bound);
   end a_Member_which_is_not_Assigned;

   a_Ring_through_a_Base :
   declare
      the_Volume : aliased Volume.Item := Volume.construct;
      the_Shelf  : aliased Shelf .Item := Shelf.construct;
   begin
      --  'Entry' takes a pointer to a 'Shelf', which takes a pointer to a 'Volume', which is derived from 'Entry'.
      --  (Until 2026-12-05 each of the three packages was given the whole of the next, and none compiled. Found by
      --  'Metadatum' of Exiv2.)
      --
      Shelf.add (the_Shelf, the_Volume'unchecked_Access);
      check (the_Shelf.total = 5 and the_Volume.size = 5,          "a class takes a pointer to one which is derived from a class that names it in turn");
      check (the_Entry.listed (the_Volume'Access, the_Shelf'Access) = 10,
                                                                   "and the base takes a pointer to that class, of which its package has a limited view");
      Shelf .destruct   (the_Shelf);
      Volume.destruct_0 (the_Volume);
   end a_Ring_through_a_Base;

   a_Package_of_the_Name_of_a_Literal :
   declare
      the_Paint : aliased  Paint .Item := Paint.construct;
      the_Tone  : constant Tone_2.Item := Paint.toned (the_Paint);
   begin
      --  'Paint::Tone' is a structure, and 'tone' a literal of the enumeration 'Surface'. (Until 2026-12-05 the package of
      --  the first was 'inherited.Tone', which the literal hides, and neither spec compiled. Found by 'DateValue::Date'
      --  of Exiv2.)
      --
      check (the_Tone.depth = 4 and the_Tone.surface = tone,        "a structure which is nested in a class, and has the name of a literal, has a package of another name");

      Paint.destruct (the_Paint);
   end a_Package_of_the_Name_of_a_Literal;

   a_Place_which_a_Name_holds :
   declare
      the_Span : aliased Span.Item := Span.construct;
   begin
      --  'Reader' declares 'Peek' and, after it, the virtual 'peek', which Ada cannot tell from it: the place of the
      --  second is held. 'Span' defines 'peek'. (Until 2026-12-06 that was declared a new virtual function, beyond the
      --  places which C++ has, and the virtual function which 'Span' declares after it was one place on: a call of
      --  either was a call of whatever lies there. Found by the devices of PoDoFo.)
      --
      check (Span.length (the_Span'Access) = 3,                     "a virtual function which follows one whose place a name holds has its own place");
      check (Span.peek (the_Span'Access) = 4 and Reader.Peek (the_Span'Access) = 4,
                                                                    "and the function which has that place is called, by Ada and by C++");
      Span.destruct_0 (the_Span);
   end a_Place_which_a_Name_holds;

   a_Place_of_the_second_Base :
   declare
      the_Sheet : aliased Sheet.Item := Sheet.construct;
   begin
      --  'Sheet' is derived from 'Element' and from 'Canvas', and defines privately the 'contents' which 'Canvas'
      --  declares pure. (Until 2026-12-06 that function had no place among those of 'Sheet', so 'after', which
      --  follows it, was called at the place of 'contents', and gave 5. Found by the pages of PoDoFo.)
      --
      check (Sheet.after (the_Sheet'Access) = 9,                    "a virtual function which follows a private one of the second base has its own place");
      check (Canvas.drawn (Sheet.as_Canvas (the_Sheet'Access)) = 12,
                                                                    "and C++ calls the private one through the second base");
      Sheet.destruct_0 (the_Sheet);
   end a_Place_of_the_second_Base;

   finish;
end Tester;
