separate (ada_Language)


function new_c_Function (Self : access Item;   the_Node       : in doh_Node;
                                               function_Name  : in unbounded_String;
                                               nameSpace      : in c_nameSpace.view;
                                               is_Destructor  : in Boolean;
                                               is_Constructor : in Boolean := False;
                                               is_Overriding  : in Boolean := False) return c_Function.view
is
   use c_Parameter.Vectors;

   the_swigType    : SwigType_Pointer  := SwigType_Pointer (doh_Copy (doh_Item (get_Attribute (the_Node, "type"))));
   parameter_list  : doh_ParmList      := doh_parmList (get_Attribute (the_Node, "parms"));
   the_Parameters  : c_Parameter.Vector;

   the_return_Type : c_Type.view;

   use type C.int;
   use type c_Type.a_c_type_Kind;
   return_by_Reference : constant Boolean :=        SwigType_isReference        (the_swigType) /= 0
                                             or else SwigType_isrvalue_reference (the_swigType) /= 0;
   return_by_Pointer   : constant Boolean := SwigType_isPointer   (the_swigType) /= 0;

   --  Through its typedefs, and no reference to what is moved: the function still holds what it refers to.
   --
   returns_a_Reference           : constant Boolean :=          get_Attribute (the_Node, "type") /= null
                                                       and then SwigType_isReference (SwigType_typedef_resolve_all (the_swigType)) /= 0;

   gives_its_Result_by_Parameter :          Boolean := False;     -- In an object of the caller, which the last parameter, 'Result', points to.

   --  A 'std::array' which is returned by value is given through a pointer to it (see 'returns_by_Parameter').
   --
   returns_an_Array    : constant Boolean :=          not is_Constructor
                                             and then not is_Destructor
                                             and then returns_a_standard_Array (Self, the_Node);
begin
   Self.current_c_Node := the_Node;
   locate (the_Node);

   freshen_current_module_Package (Self, the_Node);

   if Attribute (the_Node, "overload:ignore") /= ""
   then
      return null;   -- Wrappers not wanted for some methods where the parameters cannot be overloaded in Ada.
   end if;

   --  The parameters.
   --
   if exists (parameter_list)
   then
      if SwigType_type (SwigType_Pointer (get_Attribute (Node_Pointer (parameter_list), "type"))) = T_VOID
      then
         parameter_list := doh_parmList (next_Sibling (Node_Pointer (parameter_list)));
      end if;
   end if;

   if         not Self.c_class_Stack.is_Empty
     and then     Self.c_class_Stack.last_Element.Name /= "std"
     and then not Self.static_Flag
     and then not is_Constructor
     and then ada.Strings.fixed.Index (Attribute (the_Node, "storage"), "friend") = 0     -- A friend which is defined in a class is no member of it.
   then -- Add the class 'Self' controlling parameter.
      declare
         self_Parameter : constant c_Parameter.view := new_c_Parameter (the_name => to_unbounded_String ("Self"),
                                                                        the_type => Self.current_c_Class.all'Access);
      begin
         append (the_Parameters, self_Parameter);
      end;
   end if;

   append (the_Parameters, Self.to_c_Parameters (parameter_List, through_the_Wrapper => True));


   --  The return type.
   --
   if is_Constructor
   then
      the_return_Type := Self.current_c_Class.all'Access;

   elsif is_Destructor
   then
      the_return_Type := Self.swig_type_Map_of_c_type.Element (+"void");

   else
      declare
         use Swigg.Utility;
         virtualType : constant doh_swigType := doh_swigType (get_Attribute (the_Node, "virtual:type"));
      begin
         if exists (virtualType)
         then
            the_return_Type := Self.swig_type_Map_of_c_type.Element (+virtualType);
            dlog (+"covariant return types not supported in Ada ... proxy method will return "
                 & String'(+doh_Item (SwigType_str (SwigType_Pointer (virtualType), null))));     -- TODO: ?
         else
            strip_all_Qualifiers (doh_Item (the_swigType));

            if returns_an_Array
            then   -- Its type is not sought: the interface does not show it, and nothing is declared of it.
               the_return_Type := Self.swig_type_Map_of_c_type.Element (+"void");

            elsif      Self.accessor_member_Name /= ""
              and then SwigType_isArray (the_swigType) /= 0
            then   -- The function which returns a member which is an array returns a pointer to its first element.
               declare
                  element_Type : unbounded_String := +doh_Item (the_swigType);
               begin
                  while Index (element_Type, "a(") = 1
                  loop
                     element_Type := unbounded_Slice (element_Type, Index (element_Type, ").") + 2, Length (element_Type));
                  end loop;

                  the_return_Type := Self.demand_c_Type_for (doh_swigType (to_Doh ("p." & to_String (element_Type))));
               end;

            elsif      Self.accessor_member_Name /= ""
              and then SwigType_isArray (SwigType_typedef_resolve_all (SwigType_Pointer (the_swigType))) /= 0
            then
               --  And the function which returns a member of an array type of its own (a typedef of an array) returns
               --  a pointer to that array: the function of the wrapper gives the place of its first element, as C++
               --  gives no array by its value. (Until 2026-12-26 it was declared to return the array itself: what a
               --  program had of it was the bytes of that address, and nothing said so.)
               --
               the_return_Type := Self.demand_c_Type_for (doh_swigType (to_Doh ("p." & String'(+doh_Item (the_swigType)))));
            else
               the_return_Type := Self.demand_c_Type_for (doh_Item (the_swigType));
            end if;
         end if;
      end;
   end if;

   --  A type which C++ constructs is not returned, but replaces an object of the caller (see 'functionWrapper').
   --
   --  The type of the result may not be known yet (an instance which '%template' names after the function), and then
   --  has no pointer type: it is made with one, as 'demand_c_Type_for' makes a type which a pointer names, and the
   --  class takes that type over when it is declared.
   --
   if returns_an_Array
   then
      declare
         result_Parameter : constant c_Parameter.view
           := new_c_Parameter (the_Name => to_unbounded_String ("Result"),
                               the_Type => Self.demand_c_Type_for (doh_swigType (to_Doh ("p." & String'(+doh_Item (the_swigType))))));
      begin
         result_Parameter.is_Pointer             := True;
         result_Parameter.is_of_a_standard_Array := True;
         append (the_Parameters, result_Parameter);
         gives_its_Result_by_Parameter := True;
      end;

   elsif      Self.in_cpp_Mode
     and then not is_Constructor
     and then not is_Destructor
     and then returns_a_cpp_constructed_Type (Self, the_Node)
     and then (        pointer_of (Self, the_return_Type) /= null
               or else the_return_Type.c_type_Kind = c_Type.Unknown)
   then
      declare
         the_Pointer      : constant c_Type.view      := (if pointer_of (Self, the_return_Type) /= null
                                                          then pointer_of (Self, the_return_Type)
                                                          else Self.demand_c_Type_for (doh_swigType (to_Doh ("p." & String'(+doh_Item (the_swigType))))));
         result_Parameter : constant c_Parameter.view := new_c_Parameter (the_Name => to_unbounded_String ("Result"),
                                                                          the_Type => the_Pointer);
      begin
         result_Parameter.is_Pointer := True;
         append (the_Parameters, result_Parameter);
         gives_its_Result_by_Parameter := True;
      end;

      the_return_Type := Self.swig_type_Map_of_c_type.Element (+"void");
   end if;


   if not Self.wrapping_member_Flag
   then     -- There is no need for setter/getter functions, since the actual memeber variables are available.
      declare
         use c_nameSpace,
             c_Function;
         new_Function : constant c_Function.view := new_c_Function (function_Name,
                                                                    the_return_Type);
      begin
         new_Function.Parameters     := the_Parameters;
         new_Function.Comment_is (Comment_of (Self, the_Node));     -- Where the tool is asked to keep it ('-doxygen').
         new_Function.is_Overriding  := is_Overriding;
         new_Function.is_Constructor := is_Constructor;
         new_Function.is_Destructor  := is_Destructor;
         new_Function.is_Constant    :=          get_Attribute (the_Node, "decl") /= null
                                        and then SwigType_isconst (SwigType_Pointer (get_Attribute (the_Node, "decl"))) /= 0;

         if is_Constructor
         then
            new_Function.link_Symbol := Self.current_linkage_Symbol;
         else
            new_Function.link_Symbol := Self.current_linkage_Symbol;
         end if;

         if         Self.value_Symbol /= ""
           and then Self.value_Symbol  = new_Function.link_Symbol
         then   -- Its function of the wrapper returns a class by value, as C returns a structure (see 'functionWrapper').
            new_Function.value_Parameters := Self.value_Parameters;
            new_Function.value_Arguments  := Self.value_Arguments;
            new_Function.value_Result     := Self.value_Result;
         end if;

         new_Function.returns_an_Access := return_by_Reference or return_by_Pointer;

         new_Function.returns_a_Reference           := returns_a_Reference;
         new_Function.gives_its_Result_by_Parameter := gives_its_Result_by_Parameter;

         if the_return_Type.is_declared_and_not_Defined
         then
            new_Function.result_has_a_Typemap := has_a_result_Typemap (Node_Pointer (the_Node));
         end if;

         if    check_Attribute (the_Node, "access", "public")
         then
            new_Function.access_Mode := public_Access;

         elsif check_Attribute (the_Node, "access", "protected")
         then
            new_Function.access_Mode := protected_Access;

         elsif check_Attribute (the_Node, "access", "private")
         then
            new_Function.access_Mode := private_Access;

         else
            new_Function.access_Mode := unknown;
         end if;

         if nameSpace = Self.nameSpace_std
         then
            new_Function.is_Static   := True;
         else
            new_Function.is_Static   := Self.static_Flag;
            --  A function with a default argument is given by the core once for each number of arguments which a call
            --  may have ('virtual int f (int a, int b = 0);' as 'f (a, b)' and 'f (a)'). C++ has one virtual function,
            --  that of all its arguments. The others are not virtual in Ada either: each would be a primitive with a
            --  place of its own in the vtable, and every virtual function after it would then be out of its place.
            --
            new_Function.is_Virtual  :=          is_declared_Virtual (the_Node)
                                        and then C."=" (Self.is_smart_Pointer, 0)      -- A function of the class which a smart pointer points to
                                                                                       -- is no virtual function of the smart pointer.
                                        and then get_Attribute (the_Node, "defaultargs") = null
                                        and then Attribute (the_Node, "feature:extend") = ""      -- A function which '%extend' adds is no member, virtual or not.
                                        and then not Self.following_a_using_Declaration           -- Nor has one which a 'using' declaration names a place in the vtable.
                                        and then not is_called_through_its_Wrapper (Self, Node_Pointer (the_Node));     -- One which Ada cannot call through the vtable is no primitive.

            new_Function.is_Abstract :=          check_Attribute (the_Node, "abstract", "1")
                                        and then C."=" (Self.is_smart_Pointer, 0)      -- A smart pointer calls the function which defines it.
                                        and then get_Attribute (the_Node, "defaultargs") = null
                                        and then not Self.following_a_using_Declaration
                                        and then not is_called_through_its_Wrapper (Self, Node_Pointer (the_Node));

            --  Where the function cannot be bound, or Ada cannot tell it from another, its place is held, and a class
            --  below which declares it overrides the place holder: it is known by this. So is one which is called
            --  through its wrapper, whose place is held, and which a director of its class defines.
            --
            if is_declared_Virtual (the_Node)
            then
               new_Function.held_Key := held_Key_of (Node_Pointer (the_Node));
            end if;
         end if;

         nameSpace.add (new_Function.all'Access);
         return new_Function;
      end;
   else
      return null;
   end if;

end new_c_Function;
