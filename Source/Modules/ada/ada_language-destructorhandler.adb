separate (ada_Language)


overriding
function destructorHandler (Self : access Item;
                            N    : in     Node_Pointer) return C.int
is
   the_Node : doh_Node renames N;

   Status        :          C.int with Unreferenced;
   is_Virtual    : constant Boolean := is_declared_Virtual (the_Node);
   is_Overriding :          Boolean := False;     -- It overrides that of the parent of the Ada type.
   by_a_Base     :          Boolean := False;     -- That of a base class is virtual, so it is.

   destruct_Symbol : unbounded_String;     -- The function of the wrapper which destructs an object, where there is one.
   delete_Symbol   : unbounded_String;     -- The function of the wrapper which destructs an object and frees it, likewise.
   class_cpp_Name  : constant String := (if Self.in_cpp_Mode then +DOH_Pointer (get_Attribute (Self.getCurrentClass, "name")) else "");


   function deletes_privately return Boolean
   --
   --  Whether 'delete' of an object of the class names an 'operator delete' which is not public, as that of a class
   --  which is made only on the stack is (Bullet's 'btCollisionObjectWrapper', by 'BT_DECLARE_STACK_ONLY_OBJECT',
   --  which declares it and never defines it). An object of it is then not deleted, and the core's function of the
   --  wrapper which deletes one is not made: it would not compile, or not link. The object is destructed in its
   --  place, by the function which the module makes.
   --
   --  (Until 2026-11-28 the class alone was looked at, and not its base classes, so that the wrapper of a class
   --  whose base declares the operator did not compile.)
   --
   is (Deletion_of (Self.getCurrentClass) = Closed);


   function is_never_deleted return Boolean
   --
   --  Whether C++ refuses 'delete' of an object of the class, whoever asks: the 'operator delete' which it would call
   --  is deleted, or the class declares the operator in forms of its own alone, none of which 'delete' calls. So it
   --  is with a class which is made only in a pool, as LLVM's 'yaml::Node' is. Nothing then frees an object of it:
   --  the core's function which deletes one is not made, and 'destruct' destructs the object where it is, as
   --  'destruct_0' does.
   --
   --  (Until 2026-12-27 the function which destructs and frees was written all the same, by the operator of the
   --  class, and the wrapper did not compile.)
   --
   is (Deletion_of (Self.getCurrentClass) = Refused);


   function is_deleted_as_the_Interface_says return Boolean
   --
   --  Whether the interface file says what deletes an object of the class: a destructor which '%extend' adds, or an
   --  'unref' feature. The core's function of the wrapper then does that, and names no 'operator delete'.
   --
   is (        Attribute (the_Node, "feature:extend") /= ""
       or else String'(+doh_Item (Swig_unref_call (Self.getCurrentClass))) /= "");


   type a_Freeing is (Never, Always, Asked);


   function Freeing return a_Freeing
   --
   --  Whether 'destruct' of the class frees the object once it has destructed it, as the destructor of C++ which
   --  frees does. Only a virtual destructor has that one, and only of a class which C++ lets be deleted. Of any other
   --  class 'destruct' destructs the object where it is, as 'destruct_0' does, and programs call it so of objects
   --  which Ada declared. (Asked once the bases of the class are known to have a virtual destructor or none.)
   --
   --  Where a base class is one which the interface does not show, the tool does not see whether the destructor is
   --  virtual by it, and the compiler is asked, in the function which destructs and frees ('swig_ada_destructor_
   --  is_virtual' of the fragment 'SwigAdaFree'). No object of such a class is declared by Ada.
   --
   --  (Until 2026-12-27 the function which destructs and frees was written for any class with a table of virtual
   --  functions whose destructor the wrapper makes, whatever the destructor: 'destruct' of an object which Ada
   --  declared, of a class whose destructor is not virtual, gave its place on the stack to 'operator delete'.)
   --
   is (if    is_never_deleted                         then Never
       elsif is_Virtual or by_a_Base                  then Always
       elsif Self.current_c_Class.has_an_unknown_Base then Asked
       else                                                Never);


   function is_asked_by_its_Word return Boolean
   --
   --  Whether 'destruct' of a class in which the tool sees no virtual function asks the compiler all the same whether
   --  the destructor is virtual, and frees where it is (2026-12-28, by the user's decision, "destruct should ask the
   --  compiler for override-marked classes"). Such a class says itself that it has a virtual function: a member of
   --  it, or of a class which it is derived from, is marked 'override' or 'final', which C++ takes of a virtual
   --  function alone. The function is one by a base class which the interface does not show, and the destructor
   --  may be virtual by that base too, which the tool does not see: 'class Above : public Hidden { bool matches ()
   --  const override; };', as each class is which a macro of Clang's matchers makes.
   --
   --  It is asked only of a class which C++ lets be deleted, for all that the tool sees, and of which the interface
   --  file does not say what deletes it: 'destruct' of any other destructs the object where it is, as it did.
   --
   --  (Until then 'destruct' of such a class freed nothing, though its destructor be virtual, as that of a class
   --  with no such word still does: 'class Above : public Hidden { bool matches () const; };'.)
   --
   is (         Self.current_c_Class.says_that_it_Overrides
       and then Self.current_c_Class.has_an_unknown_Base
       and then Deletion_of (Self.getCurrentClass) in None | Open
       and then not is_deleted_as_the_Interface_says);


   function the_freeing_Function return String
   --
   --  The function of C++ by which the storage of an object of the class is freed, once it is destructed, as the
   --  destructor of C++ which frees an object frees it: by the 'operator delete' which its class has, its own or
   --  that of a base class, and else by the global one.
   --
   --    - Where the tool sees that the class has one, the compiler is asked which form of it ('swig_ada_free_by_its_
   --      class', a function of the fragment 'SwigAdaFree' of 'ada.swg', which names no other operator, so that
   --      the wrapper does not compile where that of the class cannot be reached).
   --    - Where it sees that the class has none, it is the global one, written as it always was, so that the
   --      wrapper of such a class is as it was.
   --    - Where a base class is one which the interface does not show, the tool does not see, and the compiler is
   --      asked whether the class has one ('swig_ada_free').
   --
   --  (Until 2026-11-28 the global one was called whatever the class declares, so that an object which C++ had made
   --  by the 'operator new' of its class, and which Ada destructed by a call that does not dispatch, was freed by
   --  another allocator than made it.)
   --
   is (if    Deletion_of (Self.getCurrentClass) /= None then "swig_ada_free_by_its_class"
       elsif Self.current_c_Class.has_an_unknown_Base   then "swig_ada_free"
       else                                                  "::operator delete");


   procedure bind_the_Deletion
   --
   --  The core's function of the wrapper which deletes an object of the class ('delete arg1;', or what the interface
   --  file has it do in its place: the code of an 'unref' feature, or a destructor which '%extend' adds) is bound as
   --  'delete' in the package of the class, with a pointer to the object: it is how an object which C++ made with
   --  'new' is destructed and freed, of any class which may be deleted.
   --
   --  (Until 2026-11-28 the function was written and not bound. A class with a virtual destructor has 'destruct',
   --  which frees; that of a class with none destructs the object where it is, and such a class had nothing which
   --  frees an object that C++ made.) It takes the pointer, and so is no primitive of the type of the class, and
   --  has no place among its virtual functions.
   --
   is
      the_Wrapper : constant String           := Attribute (the_Node, "wrap:name");     -- Which the core's handler leaves, where it wrote the function.
      the_Pointer : constant c_Type.view      := pointer_of (Self, Self.current_c_Class);
   begin
      if        the_Wrapper = ""
        or else the_Pointer = null
      then
         return;
      end if;

      declare
         the_Function : constant c_Function.view := c_Function.new_c_Function (+"delete",
                                                                               Self.name_Map_of_c_type.Element (+"void"));
      begin
         the_Function.Parameters.append (c_Parameter.new_c_Parameter (the_Name => +"Object",     -- Not 'Self', which a primitive of the type has.
                                                                      the_Type => the_Pointer));
         the_Function.link_Symbol   := +the_Wrapper;
         the_Function.is_in_Wrapper := True;
         the_Function.is_Static     := True;

         Self.current_c_Class.nameSpace.add (the_Function.all'Access);
      end;
   end bind_the_Deletion;

begin
   if not Self.in_cpp_Mode
   then
      --  Likewise a destructor which the interface file adds is the function 'delete_<type>'.
      --
      if         Attribute (the_Node, "feature:extend") /= ""
        and then not Self.c_class_Stack.is_Empty
        and then pointer_of (Self, Self.current_c_Class) /= null
        and then Self.name_Map_of_c_type.contains (+"void")
      then
         Self.current_c_Node := doh_Node (the_Node);
         locate (doh_Node (the_Node));
         Status              := swigMod.Language.item (Self.all).destructorHandler (the_Node);

         declare
            the_Name     : constant String := "delete_" & to_String (Self.current_c_Class.bound_Name);
            the_Function : constant c_Function.view
              := c_Function.new_c_Function (+the_Name,
                                            Self.name_Map_of_c_type.Element (+"void"));
         begin
            the_Function.Parameters.append (c_Parameter.new_c_Parameter (the_Name => +"Self",
                                                                         the_Type => pointer_of (Self, Self.current_c_Class)));
            the_Function.link_Symbol := +("Ada_" & the_Name);

            Self.current_Module.C.new_c_Functions   .append (the_Function);
            Self.current_Module.C.new_c_Declarations.append (the_Function.all'Access);
         end;
      end if;

      return SWIG_OK;
   end if;

   indent_Log;
   dlog (+"");
   dlog (+"'destructorHandler':");

   add_hidden_Virtuals (Self, before => the_Node);

   --  A destructor which the class leaves to the compiler, and which C++ deletes for what the class holds, is no
   --  destructor: the class has no 'delete' and no 'destruct'. (One which is virtual keeps its places, and is bound
   --  as it was.)
   --
   if         Attribute (the_Node, "feature:extend") = ""
     and then (        Attribute (the_Node, "value") = "default"
               or else Attribute (Self.getCurrentClass, "allocate:implicit_destructor") /= "")
     and then not is_Virtual
     and then not (for some Each of Self.current_c_Class.base_Classes => Each.has_virtual_Destructor)
     and then destructor_is_deleted (Self.getCurrentClass)
   then
      unindent_Log;
      return SWIG_OK;
   end if;

   if Self.destructor_is_Bound
   then   -- Its places are held already (a virtual destructor which is not public, then the one which the core adds).
      unindent_Log;
      return SWIG_OK;
   end if;

   Self.destructor_is_Bound := True;

   if is_Virtual
   then
      Self.current_c_Class.has_virtual_Destructor;
   end if;

   declare
      use type c_Type.view;
      the_Parent : constant c_Type.view := Self.current_c_Class.ada_Parent;     -- That of the Ada type.
   begin
      is_Overriding :=          the_Parent /= null
                       and then the_Parent.has_virtual_Destructor;

      --  The destructor is virtual where that of any base is, which need not be the parent of the Ada type (a base
      --  which the class inherits virtually is none), and then it has its place in the vtable of the class.
      --
      by_a_Base := (for some Each of Self.current_c_Class.base_Classes => Each.has_virtual_Destructor);
   end;

   if by_a_Base
   then
      --  The destructor of a class whose base has a virtual one is virtual, declared so or not, and so is that
      --  of a class which is derived from this one in turn. (Until 2026-11-23 this was noted of a destructor
      --  which is declared virtual alone, so a class two or more below one with a virtual destructor, with no
      --  destructor of its own, was given one which is not virtual, and which did not free the object.)
      --
      Self.current_c_Class.has_virtual_Destructor;
   end if;

   Self.current_c_Node := doh_Node (the_Node);
   locate (doh_Node (the_Node));

   if not (   check_Attribute (the_Node, "access", "protected")
           or check_Attribute (the_Node, "access", "private")
           or (    (deletes_privately or is_never_deleted)
               and not is_deleted_as_the_Interface_says))
   then
      --  Where a base class which the interface does not show may keep C++ from deleting an object of the class, the
      --  function of the wrapper which deletes one has the compiler say ('write_the_Call' of 'functionWrapper', which
      --  the core's handler calls, reads the attribute).
      --
      if         deletion_is_not_Known (Self.getCurrentClass)
        and then not is_deleted_as_the_Interface_says
      then
         set_Attribute (the_Node, the_asked_deletion_Mark, "1");
      end if;

      Status := swigMod.Language.item (Self.all).destructorHandler (the_node);

      bind_the_Deletion;
   end if;

   --  The destructor of a class which is not virtual is called through a function of the wrapper, as its C++
   --  symbol cannot be told from the name of the class alone (that of a template instance or of a class in a
   --  namespace, say). A virtual destructor is imported by its symbol, as it is a primitive of the tagged type.
   --
   if         not Self.current_c_Class.is_Virtual
     and then not is_Virtual
     and then not by_a_Base
     and then not (   check_Attribute (the_Node, "access", "protected")
                   or check_Attribute (the_Node, "access", "private"))
   then
      declare
         the_Class : constant String  := as_a_Type (Self, +doh_Item (SwigType_namestr (SwigType_Pointer (get_Attribute (Self.getCurrentClass, "name")))));
         the_Name  : constant String  := +DOH_Pointer (get_Attribute (Self.getCurrentClass, "name"));
         is_Asked  : constant Boolean := is_asked_by_its_Word;
      begin
         destruct_Symbol := wrapper_Symbol (Self, "ada_destruct_" & the_Name);
         delete_Symbol   := (if is_Asked then wrapper_Symbol (Self, "ada_delete_" & the_Name)
                                         else destruct_Symbol);     -- There is no deleting variant.

         print_to (DOH_Pointer (Self.f_Ada),   "extern ""C"" void " & to_String (destruct_Symbol) & " (" & the_Class & " * self)" & NL
                                             & "{"                                                                              & NL
                                             & "  typedef " & the_Class & " swig_ada_class;"                                    & NL
                                             & "  self->~swig_ada_class ();"                                                    & NL
                                             & "}"                                                                              & NL & NL);

         --  Where the class says that it has a virtual function by a base which is not shown, the compiler says whether
         --  its destructor is virtual, and where it is, the object is deleted as C++ deletes it: by the destructor of
         --  the class which the object is of, which frees it. No type of Ada is derived from such a class, which C++
         --  alone makes, so the call is a virtual one. Where C++ seeks the 'operator delete' in a base which is not
         --  shown, it is asked whether it lets the object be deleted too, as the core's function which deletes is.
         --
         if is_Asked
         then
            declare
               is_not_Known : constant Boolean := deletion_is_not_Known (Self.getCurrentClass);
               the_Deletion : constant String  := (if is_not_Known then "swig_ada_delete_asked (self);"
                                                                   else "delete self;");
            begin
               Swig_fragment_emit (to_Doh ("SwigAdaFree"));     -- Asked for here, so that a wrapper which has no use of it is as it was.

               if is_not_Known
               then
                  Swig_fragment_emit (to_Doh ("SwigAdaDeleteAsked"));
               end if;

               print_to (DOH_Pointer (Self.f_Ada),   "extern ""C"" void " & to_String (delete_Symbol) & " (" & the_Class & " * self)"   & NL
                                                   & "{"                                                                              & NL
                                                   & "  typedef " & the_Class & " swig_ada_class;"                                    & NL
                                                   & "  if (swig_ada_destructor_is_virtual (swig_ada_class)) " & the_Deletion         & NL
                                                   & "  else self->~swig_ada_class ();"                                               & NL
                                                   & "}"                                                                              & NL & NL);
            end;
         end if;
      end;

   --  The symbol of a virtual destructor cannot be made from the name of a template instance, which need not be
   --  the name by which C++ knows it: an argument may be a typedef, a default argument is left out, and the
   --  arguments of a variadic template are a pack. Such a destructor is two functions of the wrapper too. Each
   --  names the destructor of its own class, so that it is not a virtual call: the function is itself what the
   --  vtable of a type which is derived in Ada holds. A destructor which is not virtual, of a class with a table of
   --  virtual functions, is the first of the two alone ('Freeing').
   --
   --  So is a destructor which is defined in its class ('virtual ~X () {}', '~X () override = default;') or which
   --  C++ gives the class: it is inline, and a library need have no symbol for it, as C++ makes it wherever it is
   --  used (jsoncpp's 'FastWriter', whose destructor the library does not export, so that a tester which declared one
   --  did not link). The wrapper's function makes it. A destructor which is declared alone is defined in the library.
   --
   elsif      (        ada.Strings.fixed.Index (class_cpp_Name, "<") /= 0
               or else get_Attribute (the_Node, "code") /= null
               or else Attribute (the_Node, "value") = "default"
               or else Attribute (Self.getCurrentClass, "allocate:implicit_destructor") /= "")
     and then not (   check_Attribute (the_Node, "access", "protected")
                   or check_Attribute (the_Node, "access", "private"))
   then
      declare
         the_Class   : constant String    := as_a_Type (Self, +doh_Item (SwigType_namestr (SwigType_Pointer (get_Attribute (Self.getCurrentClass, "name")))));
         the_Freeing : constant a_Freeing := Freeing;
         is_Freed    : constant Boolean   := the_Freeing /= Never;
         the_Free    : constant String    := (if is_Freed then the_freeing_Function else "");
         Where       : constant String    := (if the_Freeing = Asked then "if (swig_ada_destructor_is_virtual (swig_ada_class)) "     -- The compiler says.
                                                                     else "");
      begin
         if         is_Freed
           and then the_Free /= "::operator delete"
         then
            Swig_fragment_emit (to_Doh ("SwigAdaFree"));     -- Asked for here, so that a wrapper which has no use of it is as it was.
         end if;

         destruct_Symbol := wrapper_Symbol (Self, "ada_destruct_" & class_cpp_Name);
         delete_Symbol   := (if is_Freed then wrapper_Symbol (Self, "ada_delete_" & class_cpp_Name)
                                         else destruct_Symbol);     -- There is no deleting variant.

         print_to (DOH_Pointer (Self.f_Ada),   "extern ""C"" void " & to_String (destruct_Symbol) & " (" & the_Class & " * self)" & NL
                                             & "{"                                                                              & NL
                                             & "  typedef " & the_Class & " swig_ada_class;"                                    & NL
                                             & "  self->swig_ada_class::~swig_ada_class ();"                                    & NL
                                             & "}"                                                                              & NL & NL
                                             & (if is_Freed
                                                then   "extern ""C"" void " & to_String (delete_Symbol) & " (" & the_Class & " * self)" & NL
                                                     & "{"                                                                            & NL
                                                     & "  typedef " & the_Class & " swig_ada_class;"                                  & NL
                                                     & "  self->swig_ada_class::~swig_ada_class ();"                                  & NL
                                                     & "  " & Where & the_Free & " (self);"                                           & NL
                                                     & "}"                                                                            & NL & NL
                                                else   ""));     -- One print, as each ends its text with a line.
      end;
   end if;

   -- Dummy hack destructor.
   --
   declare
      the_Destructor : constant c_Function.view := Self.new_c_Function (the_Node,
                                                                        to_unbounded_String ("destruct_0"),
                                                                        Self.current_c_Class.Namespace.all'Access,
                                                                        is_Destructor => True,
                                                                        is_Overriding => is_Overriding);
   begin
      the_Destructor.is_Static   := False;
      the_Destructor.Comment_is (null_unbounded_String);                        -- The comment of the destructor is said once, of 'destruct'.
      the_Destructor.is_Virtual  := the_Destructor.is_Virtual or by_a_Base;     -- An implicit destructor is virtual when a base class destructor is.
      the_Destructor.link_Symbol   := (if destruct_Symbol /= "" then destruct_Symbol
                                                                else +cpp_Symbol (Self, class_cpp_Name, Suffix => "D1Ev"));     -- The complete object destructor.
      the_Destructor.is_in_Wrapper := destruct_Symbol /= "";
   end;

   declare
      the_Destructor : constant c_Function.view := Self.new_c_Function (the_Node,
                                                                        to_unbounded_String ("destruct"),
                                                                        Self.current_c_Class.Namespace.all'Access,
                                                                        is_Destructor => True,
                                                                        is_Overriding => is_Overriding);
   begin
      the_Destructor.is_Static   := False;
      the_Destructor.is_Virtual  := the_Destructor.is_Virtual or by_a_Base;     -- An implicit destructor is virtual when a base class destructor is.
      the_Destructor.link_Symbol   := (if destruct_Symbol /= "" then delete_Symbol
                                       else +cpp_Symbol (Self, class_cpp_Name, Suffix => (if the_Destructor.is_Virtual then "D0Ev"      -- The deleting destructor.
                                                                                                                       else "D1Ev")));
      the_Destructor.is_in_Wrapper := destruct_Symbol /= "";
   end;

   unindent_Log;
   return SWIG_OK;
end destructorHandler;
