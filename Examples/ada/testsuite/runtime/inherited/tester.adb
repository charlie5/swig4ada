with
     inherited.Binding,
     inherited.Toned,
     inherited.Tint,
     inherited.Measure,
     inherited.Graded,
     inherited.Weighed,
     inherited.Printed,
     inherited.Page,
     inherited.Bound,
     inherited.Hinge,
     inherited.Fastened,
     inherited.the_Entry,
     inherited.Volume,
     inherited.Shelf,
     inherited.Paint,
     inherited.Tone_2,
     inherited.Reader,
     inherited.Span,
     inherited.Canvas,
     inherited.Sheet,
     inherited.Font,
     inherited.Composite,
     inherited.Metrics,
     inherited.Based,
     inherited.Loaded,
     inherited.Operations,
     inherited.Trees,
     inherited.Marked,
     inherited.Unseen_below,
     inherited.Unseen_defaulted,
     inherited.Unseen_declared,
     inherited.Unseen_held,
     inherited.Unseen_with,
     inherited.Unseen_left,
     inherited.Unseen_within,
     inherited.Unseen_abstract,
     inherited.Unseen_banned,
     inherited.Unseen_concrete,
     inherited.Unseen_deeper,
     inherited.Shown_below,

     Grades,

     swig.Exceptions,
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
            inherited.Surface,
            swig.bool;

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

   a_Member_whose_Class_is_not_Assigned :
   declare
      the_Fastened : aliased Fastened.Item := Fastened.construct;
      the_Hinge    : aliased Hinge.Item    := Hinge.construct;
   begin
      --  'Fastened' has a member of a class which holds a 'std::unique_ptr' and declares no assignment, which C++
      --  therefore deletes, and one of a class which holds one and declares its own. The first is read by its
      --  function and has none which sets it; the second has both. (Until 2026-12-18 the first had both too, and
      --  the wrapper did not compile.)
      --
      check (    Fastened.clasp (the_Fastened'Access).turns = 4
             and Fastened.total (the_Fastened'Access)       = 4 + 2 + 7,
                                                                   "a member whose class holds what cannot be assigned is read by its function");
      the_Hinge.swings := 20;
      Fastened.set_hinge (the_Fastened, the_Hinge'unchecked_Access);

      check (    Fastened.hinge (the_Fastened'Access).swings = 20
             and Fastened.total (the_Fastened'Access)        = 4 + 20 + 7,
                                                                   "and one whose class declares its own assignment is set");
      Hinge   .destruct_0 (the_Hinge);
      Fastened.destruct_0 (the_Fastened);
   end a_Member_whose_Class_is_not_Assigned;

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
      --  'Reader' declares 'Peek' and, after it, the virtual 'peek', which is 'the_peek', as Ada could not tell it from
      --  the first. 'Span' defines 'peek'. (Until 2026-12-06 that was declared a new virtual function, beyond the
      --  places which C++ has, and the virtual function which 'Span' declares after it was one place on: a call of
      --  either was a call of whatever lies there. Found by the devices of PoDoFo.)
      --
      check (Span.length (the_Span'Access) = 3,                     "a virtual function which follows one whose name is another's but for the case has its own place");
      check (Span.the_peek (the_Span'Access) = 4 and Reader.Peek (the_Span'Access) = 4,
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

   a_Place_which_a_Name_holds_by_another_Result :
   declare
      the_Composite : aliased Composite.Item := Composite.construct;
   begin
      --  'Font' declares 'GetGlyph', which returns a reference, and after it the virtual 'getGlyph', which returns a
      --  pointer: Ada has one type for both results, so the second is 'the_getGlyph'. 'Composite' defines 'getGlyph'.
      --  (Until 2026-12-11 what a function returns was taken for a part of its parameters, the two were not seen to
      --  be one profile, and 'getGlyph' of 'Composite' was declared a new virtual function, beyond the places which
      --  C++ has. Found by the fonts of PoDoFo 1.1.3.)
      --
      check (Composite.count (the_Composite'Access) = 30,           "a virtual function which follows one whose name is another's but for the case, with another result in C++, has its own place");
      check (         Composite.the_getGlyph (the_Composite'Access).width = 20
             and then Font.GetGlyph          (the_Composite'Access).width = 20,
                                                                    "and the function which has that place is called, by Ada and by C++");
      Composite.destruct_0 (the_Composite);
   end a_Place_which_a_Name_holds_by_another_Result;

   Places_which_are_held_for_what_is_not_Public :
   declare
      the_Loaded : aliased Loaded.Item := Loaded.construct;
   begin
      --  'Metrics' declares the protected 'export_to', and 'Based' the protected and pure 'embed', each of which takes
      --  a type that is not shown: a place holder has the place of each. 'Loaded' defines both, protected. (Until
      --  2026-12-11 each was given a place of its own there, as the core does not say of a function which is not
      --  public that it overrides: 'loaded' was called two places on, and 'Loaded' was an abstract type, of which no
      --  object could be declared. Found by the font metrics of PoDoFo 1.1.3.)
      --
      check (         Loaded.loaded (the_Loaded'Access) = 50
             and then Loaded.base   (the_Loaded'Access) = 2,        "a virtual function which follows protected ones whose places a base holds has its own place");
      check (         Metrics.exported (the_Loaded'Access) = 40
             and then Based.embedded   (the_Loaded'Access) = 60,    "and C++ calls those which have the places that are held");
      Loaded.destruct_0 (the_Loaded);
   end Places_which_are_held_for_what_is_not_Public;

   Places_of_the_second_Base_which_Ada_cannot_tell_apart :
   declare
      the_Trees : aliased Trees.Item := Trees.construct;
   begin
      --  'Trees' is derived from 'Element' and from 'Operations', and defines the two 'found' of 'Operations', one of
      --  them constant, which Ada cannot tell apart, and 'has'. (Until 2026-12-11 the 'found' which is left out had no
      --  place among those of 'Trees', as the core says that it overrides: 'has' was called at its place, and 'count'
      --  at that of 'has'. Found by the name trees of PoDoFo 1.1.3.)
      --
      check (         Trees.count (the_Trees'Access)    = 8
             and then Trees.has   (the_Trees'Access, 1) = swig.bool'Val (1)
             and then Trees.has   (the_Trees'Access, 2) = swig.bool'Val (0),
                                                                    "a virtual function which follows two of the second base that Ada cannot tell apart has its own place");
      check (         Trees.found (the_Trees'Access, 1).width = 6
             and then Operations.probed (Trees.as_Operations (the_Trees'Access)) = 6,
                                                                    "and C++ calls each through the second base");
      Trees.destruct_0 (the_Trees);
   end Places_of_the_second_Base_which_Ada_cannot_tell_apart;

   A_member_whose_name_is_a_macro :
   declare
      the_Marked : aliased Marked.Item := Marked.construct;
   begin
      --  '#define mark_lead mark_follow' stands after the class. The functions of the wrapper which get and set the
      --  member 'mark_lead' name it, and the macro is put aside for them. (Until 2026-12-18 they got and set
      --  'mark_follow'.)
      --
      check (         Marked.mark_lead   (the_Marked'Access) = 2
             and then Marked.mark_follow (the_Marked'Access) = 3,   "a member whose name is a macro by the end of the header is got as itself");

      Marked.set_mark_lead (the_Marked, 7);
      check (Marked.sum (the_Marked'Access) = 1 + 70 + 300,         "and set as itself");
      Marked.destruct_0 (the_Marked);
   end A_member_whose_name_is_a_macro;


   Conversions_which_are_brought_in :
   declare
      the_Toned : aliased inherited.Toned.item;
   begin
      check (inherited.Toned.to_level (the_Toned)       = 4,          "a conversion operator which a using declaration brings in");
      check (inherited.Toned.to_tint  (the_Toned).level = 3,          "and one to a type with a scope");
   end Conversions_which_are_brought_in;

   Constructors_of_a_base_which_is_not_shown :
   declare
      the_Declared : constant inherited.Unseen_declared.Pointer := inherited.Unseen_declared.new_Item;
      the_Shown    : constant inherited.Shown_below    .Pointer := inherited.Shown_below    .new_Item;
   begin
      check (inherited.Unseen_below   .twice (inherited.Binding.unseen_below.all) = 42,     "a class which takes the constructors of a base that is not shown is bound");
      check (inherited.Unseen_declared.twice (the_Declared.all) = 22,     "one which declares a default constructor has that");
      check (inherited.Shown_below    .twice (the_Shown   .all) = 6,      "and one whose base is shown has the one which C++ gives it");

      inherited.Unseen_declared.delete (the_Declared);
      inherited.Shown_below    .delete (the_Shown);
   end Constructors_of_a_base_which_is_not_shown;


   Default_constructors_of_which_the_compiler_alone_knows :
   declare
      use type inherited.Unseen_below    .Pointer,
               inherited.Unseen_defaulted.Pointer,
               inherited.Unseen_held     .Pointer;

      the_With   : constant inherited.Unseen_with  .Pointer := inherited.Unseen_with  .new_Item;
      the_Left   : constant inherited.Unseen_left  .Pointer := inherited.Unseen_left  .new_Item;
      the_Within : constant inherited.Unseen_within.Pointer := inherited.Unseen_within.new_Item;
   begin
      check (not swig.Exceptions.is_Pending,                      "each of them is made");
      check (inherited.Unseen_with.twice (the_With.all) = 14,     "a class which says that it has the default constructor of the compiler is made, where its base has one");
      check (inherited.Unseen_left.twice (the_Left.all) = 14,     "and one which says nothing of it");

      inherited.Unseen_within.after (the_Within).all := 5;
      check (inherited.Unseen_within.sum (the_Within.all) = 12,   "and what holds such a class");

      check (inherited.Unseen_below.new_Item = null,              "a class whose base has no default constructor is not made");
      check (swig.Exceptions.is_Pending,                          "and an exception is pending");
      swig.Exceptions.clear;

      check (         inherited.Unseen_defaulted.new_Item = null
             and then swig.Exceptions.is_Pending,                 "nor is one which says that it has that of the compiler");
      swig.Exceptions.clear;

      check (         inherited.Unseen_held.new_Item = null
             and then swig.Exceptions.is_Pending,                 "nor what holds such a class");
      swig.Exceptions.clear;

      inherited.Unseen_with  .delete (the_With);
      inherited.Unseen_left  .delete (the_Left);
      inherited.Unseen_within.delete (the_Within);
   end Default_constructors_of_which_the_compiler_alone_knows;


   Constructors_of_which_the_compiler_alone_knows_whether_they_make_an_object :
   declare
      use type inherited.Unseen_abstract.Pointer,
               inherited.Unseen_banned  .Pointer;

      the_Concrete : constant inherited.Unseen_concrete.Pointer := inherited.Unseen_concrete.new_Item (5, 2.5);
      the_Deeper   : constant inherited.Unseen_deeper  .Pointer := inherited.Unseen_deeper  .new_Item (6);
   begin
      check (not swig.Exceptions.is_Pending,                        "a class whose base is not shown is made by a constructor of its own");
      check (inherited.Unseen_concrete.sum (the_Concrete.all) = 10,  "and is whole, with what its base holds");
      check (inherited.Unseen_deeper.sum (the_Deeper.all) = 15,      "and so is one whose base is derived from such a base");

      check (inherited.Unseen_abstract.new_Item (5) = null,         "a class which its base makes abstract is not made");
      check (swig.Exceptions.is_Pending,                            "and an exception is pending");
      swig.Exceptions.clear;

      check (         inherited.Unseen_abstract.new_Item (5, 1.5) = null
             and then swig.Exceptions.is_Pending,                   "nor by another constructor");
      swig.Exceptions.clear;

      check (         inherited.Unseen_banned.new_Item (7) = null
             and then swig.Exceptions.is_Pending,                   "nor is one whose base keeps it from being made by 'new'");
      swig.Exceptions.clear;

      inherited.Unseen_concrete.delete (the_Concrete);
      inherited.Unseen_deeper  .delete (the_Deeper);
   end Constructors_of_which_the_compiler_alone_knows_whether_they_make_an_object;

   finish;
end Tester;
