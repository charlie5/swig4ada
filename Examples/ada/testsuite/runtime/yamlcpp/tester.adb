with
     yamlcpp.Binding,
     yamlcpp.Node,
     yamlcpp.Nodes,
     yamlcpp.Mark,
     yamlcpp.Emitter,
     yamlcpp.const_value_iterator,
     yamlcpp.value_iterator,
     yamlcpp.iterator_value,
     yamlcpp.Ints,
     yamlcpp.Counts,
     yamlcpp.int_conversion,
     yamlcpp.bool_conversion,
     yamlcpp.string_conversion,
     yamlcpp.ints_conversion,
     yamlcpp.counts_conversion,
     yamlcpp.IntList,
     yamlcpp.list_conversion,
     ada.Strings.unbounded,

     swig.std_Strings,
     swig.Exceptions,
     interfaces.C.Strings,
     ada.Strings.fixed,

     Checks;


procedure Tester
--
--  A binding to yaml-cpp, made from its own headers: a node, which holds a shared pointer to the memory of its document,
--  is loaded from text and written out again, an emitter writes a scalar, and a document which is not well formed is
--  refused by an exception of the library's, which is derived from 'std::runtime_error'.
--
is
   use yamlcpp,
       yamlcpp.Binding,
       swig.std_Strings,
       Checks;

   use type interfaces.C.int,
            interfaces.C.unsigned,
            interfaces.C.double,
            interfaces.C.size_t,
            swig.bool,
            Emitter.Pointer,
            Node.Pointer;

   subtype chars_ptr is interfaces.C.Strings.chars_ptr;

   function new_String (Text : in String)    return chars_ptr renames interfaces.C.Strings.new_String;
   procedure free      (Item : in out chars_ptr)          renames interfaces.C.Strings.free;
   function Value      (Item : in chars_ptr) return String renames interfaces.C.Strings.Value;
begin
   check (Node   .Item'Size / 8 = size_of_node,     "a node has the size of its class, its shared pointer among its members");
   check (Mark   .Item'Size / 8 = size_of_mark,     "and so has a mark");
   check (Emitter.Item'Size / 8 = size_of_emitter,  "and an emitter");

   loading :
   declare
      Text     :         chars_ptr := new_String ("name: ada" & ASCII.LF & "list: [1, 2, 3]" & ASCII.LF);
      Document : aliased Node.Item;
      Written  : aliased std_String;
   begin
      Load (Text, Document'unchecked_Access);
      check (not swig.Exceptions.is_Pending,         "a document is loaded from text, into a node which Ada declares");
      check (Boolean (Node.IsMap (Document)),        "a map");
      check (Node.size (Document) = 2,               "of two members");
      check (Node.the_Type (Document) = Map,         "whose type is told by an enumeration of a namespace");
      check (Boolean (Node.IsDefined (Document)),    "and which is defined");

      Dump (Document'unchecked_Access, Written'unchecked_Access);
      check (ada.Strings.fixed.Index (to_Ada (Written), "name: ada") /= 0,
             "the node is written out again, as text which is returned by value");

      destruct (Written);
      Node.destruct_0 (Document);
      free (Text);
   end loading;

   the_member_Templates :
   declare
      --  Instances of the member templates of a node, which the interface names: a child is found by its key or its
      --  index ('operator[]'), its value is read as a number or a string ('as'), a node is made from a value, and a
      --  value is appended to a sequence ('push_back').
      --
      Text     :         chars_ptr := new_String ("name: ada" & ASCII.LF & "list: [1, 2, 3]" & ASCII.LF & "pi: 3.5" & ASCII.LF);
      Document : aliased Node.Item;

      Name_Key : aliased std_String := to_std_String (interfaces.C.to_C ("name"));
      List_Key : aliased std_String := to_std_String (interfaces.C.to_C ("list"));
      Pi_Key   : aliased std_String := to_std_String (interfaces.C.to_C ("pi"));
      Index    : aliased interfaces.C.int := 1;
      Seven    : aliased interfaces.C.int := 7;
      Four     : aliased interfaces.C.int := 4;

      Name     : aliased Node.Item;
      List     : aliased Node.Item;
      Second   : aliased Node.Item;
      Pi       : aliased Node.Item;
      Again    : aliased Node.Item;
      Its_Text : aliased std_String;
      Built    : aliased Node.Item := Node.construct (Seven'unchecked_Access);
   begin
      Load (Text, Document'unchecked_Access);

      Node.child (Document, Name_Key'unchecked_Access, Name'unchecked_Access);
      Node.as_string (Name, Its_Text'unchecked_Access);
      check (to_Ada (Its_Text) = "ada",              "a child is found by its key, and read as a string, by instances of member templates");

      Node.child (Document, List_Key'unchecked_Access, List'unchecked_Access);
      Node.child (List, Index'unchecked_Access, Second'unchecked_Access);
      check (Node.as_int (Second) = 2,               "an element is found by its index, and read as a number");

      Node.child (Document, Pi_Key'unchecked_Access, Pi'unchecked_Access);
      check (Node.as_double (Pi) = 3.5,              "and as a real number");

      check (Node.as_int (Built) = 7,                "a node is made from a value, by an instance of its constructor template");

      Node.push_back (List, Four'unchecked_Access);
      Node.child (Document, List_Key'unchecked_Access, Again'unchecked_Access);
      check (Node.size (Again) = 4,                  "a value is appended to a sequence, which is a part of its document");

      iterating :
      declare
         --  A sequence is walked by its iterators, which C++ makes and Ada declares, and the elements are added up.
         --  The key of each element of a map is reached through the pair of nodes of which an 'iterator_value' is
         --  made.
         --
         use ada.Strings.unbounded;
         use type const_value_iterator.Pointer;

         First, Last : aliased const_value_iterator.Item;     -- Of the sequence.
         Key,   Done : aliased const_value_iterator.Item;     -- Of the map. (An iterator which is destructed is not used again:
                                                             -- 'the_begin' replaces the object which it is given.)
         Same        :         const_value_iterator.Pointer;
         Sum         :         interfaces.C.int := 0;
         Count       :         Natural          := 0;
         Keys        :         unbounded_String;
      begin
         Node.the_begin (Again, First'unchecked_Access);
         Node.a_end     (Again, Last 'unchecked_Access);

         while const_value_iterator.differs_from (First, Last'unchecked_Access)
         loop
            declare
               Element : aliased iterator_value.Item;
            begin
               const_value_iterator.current (First, Element'unchecked_Access);
               Sum   := Sum + Node.as_int (Element.Node);
               Count := Count + 1;
               iterator_value.destruct_0 (Element);
            end;

            Same := const_value_iterator.next (First);

            if Count = 1
            then
               check (Same = First'unchecked_Access, "the iterator advances, and gives itself back");
            end if;
         end loop;

         check (Count = 4 and Sum = 1 + 2 + 3 + 4,   "a sequence is walked by its iterators, which Ada declares");
         check (Boolean (const_value_iterator.same_as (First, Last'unchecked_Access)),
                "until the first is the same as the last");

         const_value_iterator.destruct_0 (Last);
         const_value_iterator.destruct_0 (First);

         Node.the_begin (Document, Key 'unchecked_Access);
         Node.a_end     (Document, Done'unchecked_Access);

         while const_value_iterator.differs_from (Key, Done'unchecked_Access)
         loop
            declare
               Element : aliased iterator_value.Item;
            begin
               const_value_iterator.current (Key, Element'unchecked_Access);
               Node.as_string (Element.key_value.first, Its_Text'unchecked_Access);
               append (Keys, to_Ada (Its_Text) & " ");
               iterator_value.destruct_0 (Element);
            end;

            Same := const_value_iterator.next (Key);
         end loop;

         check (to_String (Keys) = "name list pi ",  "a map is walked, and the key of each element read: " & to_String (Keys));

         const_value_iterator.destruct_0 (Done);
         const_value_iterator.destruct_0 (Key);
      end iterating;

      changing_through_an_Iterator :
      declare
         --  The iterators which are not 'const' ('mutable_begin' and 'mutable_end') give elements which are parts of
         --  the document, so that a value which is assigned to one ('assign') changes the document. Each element of
         --  the sequence is doubled.
         --
         use type value_iterator.Pointer;

         First, Last : aliased value_iterator.Item;
         Same        :         value_iterator.Pointer;
         Changed     :         Node.Pointer;
         Fourth      : aliased Node.Item;
         Index       : aliased interfaces.C.int := 3;
         Count       :         Natural          := 0;
      begin
         Node.mutable_begin (Again, First'unchecked_Access);
         Node.mutable_end   (Again, Last 'unchecked_Access);

         while value_iterator.differs_from (First, Last'unchecked_Access)
         loop
            declare
               Element : aliased iterator_value.Item;
               Doubled : aliased interfaces.C.int;
            begin
               value_iterator.current (First, Element'unchecked_Access);
               Doubled := 2 * Node.as_int (Element.Node);
               Changed := Node.assign (Element.Node, Doubled'unchecked_Access);
               Count   := Count + 1;
               iterator_value.destruct_0 (Element);
            end;

            Same := value_iterator.next (First);
         end loop;

         check (Count = 4 and Same = First'unchecked_Access,
                "a sequence is walked by the iterators which are not 'const', which give themselves back");
         check (Boolean (value_iterator.same_as (First, Last'unchecked_Access)),
                "until the first is the same as the last");

         Node.child (Document, List_Key'unchecked_Access, List'unchecked_Access);
         Node.child (List, Index'unchecked_Access, Fourth'unchecked_Access);
         check (Node.as_int (Fourth) = 8,           "and a value which is assigned to an element is in the document");

         Node.destruct_0 (Fourth);
         value_iterator.destruct_0 (Last);
         value_iterator.destruct_0 (First);
      end changing_through_an_Iterator;

      assigning_through_an_Element :
      declare
         --  The overload of 'operator[]' which is not 'const' ('element') gives a node which is a part of its
         --  document, so that a value which is assigned to it ('assign', of 'operator=') changes the document.
         --
         Rust     : aliased std_String       := to_std_String (interfaces.C.to_C ("rust"));
         Year_Key : aliased std_String       := to_std_String (interfaces.C.to_C ("year"));
         Year     : aliased interfaces.C.int := 1983;
         Slot     : aliased Node.Item;
         New_Slot : aliased Node.Item;
         Read     : aliased Node.Item;
         Same     :         Node.Pointer;
      begin
         Node.element (Document, Name_Key'unchecked_Access, Slot'unchecked_Access);
         Same := Node.assign (Slot, Rust'unchecked_Access);
         check (Same = Slot'unchecked_Access,         "a value is assigned to the node which an element gives, which gives itself back");

         Node.child     (Document, Name_Key'unchecked_Access, Read'unchecked_Access);
         Node.as_string (Read, Its_Text'unchecked_Access);
         check (to_Ada (Its_Text) = "rust",           "and the document has it");

         Node.element (Document, Year_Key'unchecked_Access, New_Slot'unchecked_Access);
         Same := Node.assign (New_Slot, Year'unchecked_Access);
         check (Node.size (Document) = 4,             "an element of a key which the map has not is added to it");

         Node.destruct_0 (Read);
         Node.destruct_0 (New_Slot);
         Node.destruct_0 (Slot);
         destruct (Year_Key);
         destruct (Rust);
      end assigning_through_an_Element;

      destruct (Its_Text);
      destruct (Pi_Key);
      destruct (List_Key);
      destruct (Name_Key);
      Node.destruct_0 (Built);
      Node.destruct_0 (Again);
      Node.destruct_0 (Pi);
      Node.destruct_0 (Second);
      Node.destruct_0 (List);
      Node.destruct_0 (Name);
      Node.destruct_0 (Document);
      free (Text);
   end the_member_Templates;

   the_Conversions :
   declare
      --  The conversions of a value to and from a node, which 'as' and the constructor template of a node use: an
      --  instance of the class template 'convert' for each type, whose 'encode' makes a node of a value and whose
      --  'decode' reads a node into a value and says whether it could. Those of a vector and a map are instances of
      --  partial specialisations which name the allocator of the container.
      --
      Text       :         chars_ptr := new_String (  "list: [1, 2, 3]"      & ASCII.LF
                                                    & "counts: {a: 1, b: 2}" & ASCII.LF
                                                    & "flag: true"           & ASCII.LF
                                                    & "name: ada"            & ASCII.LF);
      Document   : aliased Node.Item;

      List_Key   : aliased std_String := to_std_String (interfaces.C.to_C ("list"));
      Counts_Key : aliased std_String := to_std_String (interfaces.C.to_C ("counts"));
      Flag_Key   : aliased std_String := to_std_String (interfaces.C.to_C ("flag"));
      Name_Key   : aliased std_String := to_std_String (interfaces.C.to_C ("name"));
      B_Key      : aliased std_String := to_std_String (interfaces.C.to_C ("b"));

      List       : aliased Node.Item;
      Counted    : aliased Node.Item;
      Flag       : aliased Node.Item;
      Name       : aliased Node.Item;
      Encoded    : aliased Node.Item;
      Sequence   : aliased Node.Item;

      Seven      : aliased interfaces.C.int := 7;
      Back       : aliased interfaces.C.int := 0;
      Truth      : aliased swig.bool        := interfaces.C.False;
      Its_Text   : aliased std_String;
      Numbers    : aliased Ints  .Item;
      the_Counts : aliased Counts.Item;
      the_List   : aliased yamlcpp.IntList.Item;
   begin
      Load (Text, Document'unchecked_Access);

      Node.child (Document, List_Key  'unchecked_Access, List   'unchecked_Access);
      Node.child (Document, Counts_Key'unchecked_Access, Counted'unchecked_Access);
      Node.child (Document, Flag_Key  'unchecked_Access, Flag   'unchecked_Access);
      Node.child (Document, Name_Key  'unchecked_Access, Name   'unchecked_Access);

      int_conversion.encode (Seven'unchecked_Access, Encoded'unchecked_Access);
      check (Node.as_int (Encoded) = 7,                                       "a number is encoded as a node, by an instance of 'convert'");
      check (Boolean (int_conversion.decode (Encoded'unchecked_Access, Back'unchecked_Access)) and Back = 7,
             "and decoded from it");
      check (not Boolean (int_conversion.decode (Name'unchecked_Access, Back'unchecked_Access)),
             "a node which is no number is refused");

      check (Boolean (bool_conversion.decode (Flag'unchecked_Access, Truth'unchecked_Access)) and Boolean (Truth),
             "a boolean is decoded, by a function of the library");
      check (Boolean (string_conversion.decode (Name'unchecked_Access, Its_Text'unchecked_Access)) and to_Ada (Its_Text) = "ada",
             "and a string");

      check (Boolean (ints_conversion.decode (List'unchecked_Access, Numbers'unchecked_Access)),
             "a sequence is decoded into a vector, by an instance of a partial specialisation");
      check (Ints.size (Numbers) = 3 and Ints.get (Numbers, 2).all = 3,     "which has its elements");

      Ints.add (Numbers, Seven'unchecked_Access);
      ints_conversion.encode (Numbers'unchecked_Access, Sequence'unchecked_Access);
      check (Boolean (Node.IsSequence (Sequence)) and Node.size (Sequence) = 4,  "a vector is encoded as a sequence");

      check (Boolean (counts_conversion.decode (Counted'unchecked_Access, the_Counts'unchecked_Access)),
             "a map is decoded into a map, by an instance of a partial specialisation");
      check (Counts.size (the_Counts) = 2 and Counts.get (the_Counts, B_Key'unchecked_Access).all = 2,
             "which has its elements");
      check (not Boolean (counts_conversion.decode (List'unchecked_Access, the_Counts'unchecked_Access)),
             "a sequence is not decoded into a map");

      check (Boolean (list_conversion.decode (List'unchecked_Access, the_List'unchecked_Access)),
             "a sequence is decoded into a list, by a partial specialisation which names the allocator of the list");
      check (yamlcpp.IntList.size (the_List) = 3 and yamlcpp.IntList.back (the_List).all = 3,
             "which has its elements");

      yamlcpp.IntList.destruct_0 (the_List);
      Counts.destruct_0 (the_Counts);
      Ints  .destruct_0 (Numbers);
      destruct (Its_Text);
      Node.destruct_0 (Sequence);
      Node.destruct_0 (Encoded);
      Node.destruct_0 (Name);
      Node.destruct_0 (Flag);
      Node.destruct_0 (Counted);
      Node.destruct_0 (List);
      destruct (B_Key);
      destruct (Name_Key);
      destruct (Flag_Key);
      destruct (Counts_Key);
      destruct (List_Key);
      Node.destruct_0 (Document);
      free (Text);
   end the_Conversions;

   all_the_Documents :
   declare
      Text      :         chars_ptr := new_String ("a: 1" & ASCII.LF & "---" & ASCII.LF & "b: 2" & ASCII.LF);
      Documents : aliased Nodes.Item;
   begin
      LoadAll (Text, Documents'unchecked_Access);
      check (Nodes.size (Documents) = 2,             "each document of a stream is loaded, into a vector of nodes");
      check (Boolean (Node.IsMap (Nodes.get (Documents, 1).all)),   "which are nodes");

      Nodes.destruct_0 (Documents);
      free (Text);
   end all_the_Documents;

   emitting :
   declare
      the_Emitter : aliased Emitter.Item := Emitter.construct;
      Word        : aliased std_String   := to_std_String (interfaces.C.to_C ("hello"));
      Same        : constant Emitter.Pointer := Emitter.Write (the_Emitter, Word'unchecked_Access);
   begin
      check (Same = the_Emitter'unchecked_Access,    "an emitter writes a scalar, and gives itself back");
      check (Value (Emitter.c_str (the_Emitter)) = "hello",   "as its text");
      check (Boolean (Emitter.good (the_Emitter)),   "and is good");

      destruct (Word);
      Emitter.destruct_0 (the_Emitter);
   end emitting;

   refusing :
   declare
      Text     :         chars_ptr := new_String ("{ a: [1, 2");
      Document : aliased Node.Item;
   begin
      Load (Text, Document'unchecked_Access);
      check (swig.Exceptions.is_Pending,             "a document which is not well formed is refused by an exception, which is recorded");
      check (ada.Strings.fixed.Index (swig.Exceptions.pending_Message, "line 1") /= 0,
             "with the message of the library's exception: " & swig.Exceptions.pending_Message);
      swig.Exceptions.clear;

      Node.destruct_0 (Document);
      free (Text);
   end refusing;

   finish;
end Tester;
