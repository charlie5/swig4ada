separate (ada_Language)


procedure process_all_Modules (Self : in out ada_Language.item)
is

   procedure resolve_function_Pointers (the_Module : in swig_Module.swig_Module_view)
   --
   --  Makes a function pointer type of each unknown type which is a pointer to a function (such as
   --  the type of the parameter in 'int do_op (int (*op)(int, int))', which has no typedef).
   --
   --  A parameter of such a function, or its result, may itself be a pointer to a function which nothing has named
   --  before ('int (*xTokenize) (void*, int (*xToken) (void*, int))', a callback which is given a callback). Its type is
   --  made when the parameters are, as a type of this module, and so follows this one in the module: it is resolved in
   --  its turn, as the types are gone through to the last which is made. The transformer gives the outer type its Ada
   --  type once the inner one has its own, whatever their order ('add_ada_Type_for_each_c_Type').
   --
   is
      use c_Type;

      the_Types : c_Type.Vector renames the_Module.C.new_c_Types;


      procedure resolve (the_c_Type : in c_Type.view)
      --
      --  Resolves the type, where it is such a type.
      --
      is
         the_doh_swigType : constant doh_Swigtype     := doh_Swigtype (-to_String (the_c_Type.Name));
         Pad              :          SwigType_Pointer := SwigType_Pointer (doh_Copy (the_doh_swigType));
      begin
         if        the_c_Type.is_Ignored
           or else the_c_Type.c_type_Kind /= Unknown
         then
            return;
         end if;

         if not is_a_function_Pointer (the_doh_swigType)
         then
            dlog ("Unable to transform unknown C type: " & the_c_Type.Name);
            return;
         end if;

         Pad := SwigType_del_Pointer (Pad);

         declare
            raw_swigType           : constant doh_SwigType := doh_Copy     (Doh_Pointer (Pad));
            the_Function           : constant doh_SwigType := doh_SwigType (SwigType_pop_function (SwigType_Pointer (raw_swigType)));
            its_Qualifiers         : constant SwigType_Pointer := SwigType_pop_function_Qualifiers (SwigType_Pointer (the_Function)) with Unreferenced;
            --
            --  'noexcept', of which the core would take the parameters ('p.q(noexcept).f(int).int'). (Until 2026-12-19 no such pointer was bound.)

            function_return_Type   : constant doh_SwigType := doh_Copy     (raw_swigType);
            function_Parameters    : constant doh_ParmList := doh_ParmList (SwigType_function_parms (SwigType_Pointer (the_Function),
                                                                            null));
            new_c_Function         : c_Function.view;
            new_c_function_Pointer : c_Type.view;
         begin
            --  The parameters are made from the type, and are of no place: they are given the place at which
            --  the type was first named. The core has a place for each parameter list which typemaps are
            --  sought for, and says it where it reports the typemaps which are used ('-debug-tmused'). (Until
            --  2026-11-29 they had none, and with that option the run ended on an assertion of the core.)
            --
            if the_c_Type.its_File /= ""
            then
               declare
                  Each : Node_Pointer := Node_Pointer (function_Parameters);
               begin
                  while Each /= null
                  loop
                     DohSetfile (DOH_Pointer (Each), DOH_Pointer (to_Doh (the_c_Type.its_File)));
                     DohSetline (DOH_Pointer (Each), C.int (the_c_Type.its_Line));
                     Each := next_Sibling (Each);
                  end loop;
               end;
            end if;

            --  The result is sought as the type of a parameter is: it may be a type which nothing has named before, a
            --  pointer to a function among them ('void (*(*xDlSym) (sqlite3_vfs*, void*, const char*)) (void)'). (Until
            --  2026-12-05 it was taken from the map of the types, which raises for one that it has not.)
            --
            new_c_Function            := c_function.new_c_Function   (to_unbounded_String ("anonymous"),
                                                                      Self.demand_c_Type_for (doh_swigType (as_passed_with_no_Wrapper (Self'Access, SwigType_Pointer (function_return_Type)))));
            new_c_Function.Parameters := Self.to_c_Parameters        (function_Parameters);

            note_what_no_Wrapper_asks_of (Self'Access, SwigType_Pointer (function_return_Type), held_as => new_c_Function.return_Type);

            new_c_function_Pointer    := c_type.new_function_Pointer (Namespace         =>  Self.current_c_Namespace,
                                                                      Name              => +the_doh_swigType,
                                                                      accessed_Function =>  new_c_Function);
            the_c_Type.become (new_c_function_Pointer.all);
         end;
      end resolve;


      Index : Positive := 1;

   begin
      Self.resolving_Module := the_Module;

      while Index <= the_Types.last_Index     -- Which grows, as types are made for those which are resolved.
      loop
         resolve (the_Types.Element (Index));
         Index := Index + 1;
      end loop;

      Self.resolving_Module := null;
   end resolve_function_Pointers;



   procedure process (the_Module : in swig_Module.swig_Module_view)
   is
      new_ada_subPrograms                  : ada_subProgram.vector;
      the_ada_subprogram_Map_of_c_function : swig_Module.ada_subprogram_Maps_of_c_function.Map;
   begin
      Transformer.transform (From                                       => the_Module.C,
                             Self                                       => Self,
                             name_Map_of_c_type                         => Self.name_Map_of_c_type,
                             name_Map_of_ada_type                       => Self.name_Map_of_ada_type,
                             c_type_Map_of_ada_type                     => Self.c_type_Map_of_ada_type,
                             incomplete_access_to_Type_i_c_pointer_List => Self.incomplete_access_to_Type_i_c_pointer_List,
                             c_type_Map_of_ada_subprogram               => Self.c_type_Map_of_ada_subprogram,
                             new_ada_subPrograms                        => new_ada_subPrograms,
                             the_ada_subprogram_Map_of_c_function       => the_ada_subprogram_Map_of_c_function,
                             c_namespace_Map_of_ada_Package             => Self.c_namespace_Map_of_ada_Package,

                             Result => the_Module.Ada);
   end process;

begin
   --  Each function by which a smart pointer reads or sets a member is told which member of the model that is, now
   --  that every class has its members ('accessed_Member' of 'c_Function', which the transformer asks).
   --
   for Each of Self.reaching_Functions
   loop
      if Self.Members_made.contains (Each.the_Member)
      then
         Each.the_Function.accessed_Member := Self.Members_made.Element (Each.the_Member);
      end if;
   end loop;

   --  The function pointers of every module are resolved ahead of the pruning, which would otherwise remove them
   --  and the functions which use them.
   --
   for each_Module of Self.new_Modules
   loop
      resolve_function_Pointers (each_Module);
   end loop;

   resolve_function_Pointers (Self.Module_top'unchecked_Access);

   --  Prune out unknown C types and declarations which depend on such, of every module, ahead of the transforming of
   --  any: an imported module is transformed from the model which its own run had of it.
   --
   Self.prune_unknown_C_Types;

   --  Process imported modules. What there is to say of one, its own run said.
   --
   declare
      use swig_Module.module_Vectors;
      Cursor : swig_Module.module_vectors.Cursor := Self.new_Modules.First;
      Quiet  : Logger.Silence (Wanted => True) with Unreferenced;
   begin
      while has_Element (Cursor)
      loop
         dlog ("Transforming module: '" & Element (Cursor).Name & "'");

         -- Set the 'std' C namespace mapping to this modules top level Ada package.
         --
         Self.c_namespace_Map_of_ada_Package.include (Self.nameSpace_std,
                                                      Element (Cursor).Ada.Package_top);
         process (Element (Cursor));
         next             (Cursor);
      end loop;
   end;

   --  Process the main module.
   --
   log (+"");
   log (+"");
   log (+"Transforming the main module.");

   -- Set the 'std' C namespace mapping to our top level module top Ada package.
   --
   Self.c_namespace_Map_of_ada_Package.include (Self.nameSpace_std,
                                                Self.Module_top.Ada.Package_top);
   process (Self.Module_top'unchecked_Access);
end process_all_Modules;
