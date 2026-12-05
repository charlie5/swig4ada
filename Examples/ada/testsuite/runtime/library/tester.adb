with
     library.Binding,
     library.int_Multiset,
     library.int_double_Multimap,
     library.double_Complex,
     library.wstring,
     library.u16string,
     library.Label16,
     library.Gauge,
     library.Gauge_shared,
     library.Panel,
     library.Pointers,

     swig,
     interfaces.C,

     Checks;


procedure Tester
--
--  Further classes of the C++ standard library: a multiset, a multimap, a complex number and a wide
--  string, each made by Ada and used from both sides, and the streams, which are used by reference.
--
is
   use library,
       library.Binding,
       interfaces.C,
       Checks;

   use type swig.bool,
            library.Pointers.ostream_Pointer,
            library.Pointers.ostringstream_Pointer;

   function is_True (Value : in swig.bool) return Boolean
   is (Value /= swig.bool'Val (0));

   Unit : constant := interfaces.C.char'Size;

begin
   --  The size of each Ada type is that of the C++ type.
   --
   check (int_Multiset       .Item'Size / Unit = Integer (size_of_multiset),   "the size of a multiset");
   check (int_double_Multimap.Item'Size / Unit = Integer (size_of_multimap),   "the size of a multimap");
   check (double_Complex     .Item'Size / Unit = Integer (size_of_complex),    "the size of a complex number");
   check (wstring            .Item'Size / Unit = Integer (size_of_wstring),    "the size of a wide string");

   multiset :
   declare
      S : aliased int_Multiset.Item;
      X : aliased int := 2;
   begin
      check (is_True (int_Multiset.isEmpty (S)),               "a multiset with no initial value is empty");

      int_Multiset.add (S, X'unchecked_Access);
      int_Multiset.add (S, X'unchecked_Access);
      check (int_Multiset.size  (S) = 2,                       "an element may be added twice");
      check (int_Multiset.count (S, X'unchecked_Access) = 2,   "and is counted twice");
      check (is_True (int_Multiset.contains (S, X'unchecked_Access)),   "an element is found");

      fill (int_Multiset.Pointer'(S'unchecked_Access), 6);     -- Adds 1, 2, 0, 1, 2, 0.
      check (int_Multiset.size  (S) = 8,                       "elements added by C++");
      check (int_Multiset.count (S, X'unchecked_Access) = 4,   "are counted with those added from Ada");
      check (sum (int_Multiset.Pointer'(S'unchecked_Access)) = 10,   "C++ reads the whole multiset");

      check (int_Multiset.erase (S, X'unchecked_Access) = 4,   "every element of a value is erased");

      X := 7;
      check (not is_True (int_Multiset.contains (S, X'unchecked_Access)),   "an element which is absent is not found");

      int_Multiset.destruct_0 (S);
   end multiset;

   multimap :
   declare
      M   : aliased int_double_Multimap.Item;
      Key : aliased int    := 1;
      X   : aliased double := 10.0;
   begin
      check (is_True (int_double_Multimap.isEmpty (M)),               "a multimap with no initial value is empty");

      int_double_Multimap.add (M, Key'unchecked_Access, X'unchecked_Access);
      X := 20.0;
      int_double_Multimap.add (M, Key'unchecked_Access, X'unchecked_Access);

      check (int_double_Multimap.count (M, Key'unchecked_Access) = 2,   "a key may have two values");
      check (is_True (int_double_Multimap.has_key (M, Key'unchecked_Access)),   "a key is found");

      fill (int_double_Multimap.Pointer'(M'unchecked_Access), 4);     -- Adds 0.5 and 1.5 to the key 1, 1.0 and 2.0 to the key 0.
      check (int_double_Multimap.size  (M) = 6,                         "values added by C++");
      check (int_double_Multimap.count (M, Key'unchecked_Access) = 4,   "are counted with those added from Ada");
      check (total (int_double_Multimap.Pointer'(M'unchecked_Access)) = 35.0,   "C++ reads the whole multimap");

      check (int_double_Multimap.erase (M, Key'unchecked_Access) = 4,   "every value of a key is erased");
      check (int_double_Multimap.size  (M) = 2,                         "and the other keys remain");

      int_double_Multimap.clear (M);
      check (is_True (int_double_Multimap.isEmpty (M)),                 "a multimap is cleared");

      int_double_Multimap.destruct_0 (M);
   end multimap;

   complex_numbers :
   declare
      A      : aliased double_Complex.Item := double_Complex.construct (3.0, 4.0);
      B      : aliased double_Complex.Item := double_Complex.construct (1.0, 2.0);
      Real   : aliased double_Complex.Item := double_Complex.construct (6.0);
      Zero   : aliased double_Complex.Item := double_Complex.construct;
      Result :         double_Complex.Item;
   begin
      check (double_Complex.real (A) = 3.0 and double_Complex.imag (A) = 4.0,   "a complex number is made of its two parts");
      check (A.impl_M_real = 3.0           and A.impl_M_imag = 4.0,             "which are where C++ has them");
      check (double_Complex.real (Real) = 6.0 and double_Complex.imag (Real) = 0.0,   "the imaginary part may be left out");
      check (double_Complex.real (Zero) = 0.0 and double_Complex.imag (Zero) = 0.0,   "one made of nothing is zero");

      check (magnitude (A'unchecked_Access) = 5.0,                              "C++ reads a number made by Ada");

      Result := product (A'unchecked_Access, B'unchecked_Access);
      check (Result.impl_M_real = -5.0 and Result.impl_M_imag = 10.0,           "a complex result is returned");

      Result := conjugate (A);
      check (Result.impl_M_real = 3.0 and Result.impl_M_imag = -4.0,            "a complex number is passed by value");

      rotate (A'unchecked_Access);
      check (A.impl_M_real = -4.0 and A.impl_M_imag = 3.0,                      "C++ changes a number made by Ada");

      B.impl_M_imag := 9.0;
      check (double_Complex.imag (B) = 9.0,                                     "C++ reads a part which Ada has set");

      Result := B;
      check (Result.impl_M_real = 1.0 and Result.impl_M_imag = 9.0,             "a complex number is assigned in Ada, as it is a plain structure");
   end complex_numbers;

   wide_strings :
   declare
      Text  : aliased wchar_array := to_C (Wide_String'("wid"));
      Empty : aliased wstring.Item;
      Short : aliased wstring.Item := wstring.construct (Text (Text'First)'unchecked_Access);
      Made  : aliased wstring.Item;
   begin
      check (is_True (wstring.empty (Empty)) and wstring.length (Empty) = 0,   "a wide string with no initial value is empty");

      check (wstring.length (Short) = 3 and wstring.size (Short) = 3,          "a wide string is made of wide characters");
      check (wide_length (Short'unchecked_Access) = 3,                         "C++ reads its length");
      check (wide_at (Short'unchecked_Access, 1) = to_C (Wide_Character'('i')),   "and its characters");
      check (Short.impl_M_string_length = 3,                                   "its length is where C++ has it");
      check (to_Ada (Short.impl_M_local_buf, Trim_Nul => False) (1 .. 3) = "wid",   "a short one is held within the object");

      wide_append (Short'unchecked_Access);     -- Now too long to be held within the object.
      check (wstring.length (Short) = 72,                                      "a wide string is lengthened by C++");

      Copy :
      declare
         the_Copy : aliased wstring.Item := wstring.construct (Short'unchecked_Access);
      begin
         check (wstring.length (the_Copy) = 72,                                "a wide string is copied");
         wstring.clear (the_Copy);
         check (is_True (wstring.empty (the_Copy)) and wstring.length (Short) = 72,   "and the copy is cleared alone");
         wstring.destruct_0 (the_Copy);
      end Copy;

      wide_make (Made'unchecked_Access);
      check (wstring.length (Made) = 11,                                       "a wide string is returned");
      check (wide_at (Made'unchecked_Access, 0) = to_C (Wide_Character'('m')),    "with its characters");

      wstring.destruct_0 (Made);
      wstring.destruct_0 (Short);
      wstring.destruct_0 (Empty);
   end wide_strings;

   strings_of_UTF_16 :
   declare
      Text    : aliased char16_array   := to_C (Wide_String'("sixteen"));
      Short   : aliased u16string.Item := u16string.construct (Text (Text'First)'unchecked_Access);
      Doubled : aliased u16string.Item;
      Three   : aliased Label16.Item   := Label16.construct (3, to_C (Wide_Character'('q')));
      Made    : aliased Label16.Item;
   begin
      --  'std::u16string' is an instance of 'std::basic_string', and is declared as one: a class may be derived
      --  from 'std::basic_string<char16_t>', as the string of Poppler is. (Until 2026-12-06 the library had no file
      --  for it: the base of such a class was not known, and nor were the types which it has from it.)
      --
      check (u16string.Item'Size / Unit = Integer (size_of_u16string),         "the size of a string of UTF-16");

      check (u16string.length (Short) = 7 and units_of (Short'unchecked_Access) = 7,
                                                                               "a string of UTF-16 is made of characters of sixteen bits, and C++ reads its length");
      twice (Short'unchecked_Access, Doubled'unchecked_Access);
      check (         u16string.length (Doubled) = 14
             and then unit_at (Doubled'unchecked_Access, 7) = to_C (Wide_Character'('s')),
                                                                               "one is returned, with its characters");

      check (         Label16.units (Three) = 3
             and then u16string.length (Label16.as_u16string (Three).all) = 3
             and then unit_at (Label16.as_u16string (Three), 2) = to_C (Wide_Character'('q')),
                                                                               "a class which is derived from the instance has its functions, and a constructor of the types which the instance declares");
      labelled (4, Made'unchecked_Access);
      check (Label16.units (Made) = 4,                                         "and an object of it is returned");

      Label16  .destruct_0 (Made);
      Label16  .destruct_0 (Three);
      u16string.destruct_0 (Doubled);
      u16string.destruct_0 (Short);
   end strings_of_UTF_16;

   shared_pointers :
   declare
      use type library.Gauge.Pointer;

      Made      : aliased Gauge_shared.Item;
      the_Gauge : aliased Gauge.Item        := Gauge.construct;     -- Which Ada declares, and no pointer is to delete.
      Borrowed  : aliased Gauge_shared.Item;
      the_Panel : aliased Panel.Item        := Panel.construct;
   begin
      --  'std_shared_ptr.i' declares 'std::shared_ptr' with the members which it has, so that an instance is a
      --  record of its size, which a class may hold. (Until 2026-12-06 the library had no file for it, and a function
      --  which takes or returns one was left out. Found by qpdf, which gives what it makes away in shared pointers.)
      --
      check (Gauge_shared.Item'Size / Unit = Integer (size_of_shared),         "the size of a shared pointer");

      gauge_made (8, Made'unchecked_Access);
      check (         Gauge_shared.get (Made) /= null
             and then Gauge_shared.get (Made).reading = 8
             and then Gauge_shared.use_count (Made)   = 1,                     "a shared pointer is returned, and gives the object which it owns");

      check (gauge_read (Made) = 8 and gauge_holders (Made'unchecked_Access) = 1,
                                                                               "it is taken by value, as a copy which is gone when the function returns");
      a_Copy :
      declare
         the_Copy : aliased Gauge_shared.Item := Gauge_shared.construct (Made'unchecked_Access);
      begin
         check (Gauge_shared.use_count (Made) = 2,                             "a copy of it shares the object");
         Gauge_shared.destruct (the_Copy);
      end a_Copy;

      Panel.fit (the_Panel, Made);
      check (         Panel.shown (the_Panel) = 8
             and then Gauge_shared.use_count (Made) = 2
             and then the_Panel.tag = 9,                                       "a class holds one, and is of the size which C++ gives it");

      --  An object which Ada declares is given where a shared pointer is taken, by a pointer which does not own it.
      --
      the_Gauge.reading := 11;
      Gauge_shared.borrowed (the_Gauge'unchecked_Access, Borrowed'unchecked_Access);

      check (         gauge_read (Borrowed) = 11
             and then Gauge_shared.use_count (Borrowed) = 0,                   "an object of Ada is lent to a function which takes a shared pointer");

      Gauge_shared.destruct (Borrowed);
      Panel.destruct        (the_Panel);
      Gauge.destruct_0      (the_Gauge);
      Gauge_shared.destruct (Made);
   end shared_pointers;

   streams :
   declare
      the_Stream : constant library.Pointers.ostringstream_Pointer := new_stream;
      Output     : constant library.Pointers.ostream_Pointer       := as_ostream (the_Stream);
   begin
      check (the_Stream /= null and Output /= null,   "a stream is held by a pointer");
      check (is_True (is_good (Output)),              "and is passed back to C++");

      write (Output, 12);
      write (Output, 345);
      check (written (the_Stream) = 7,                "what is written through one pointer is seen through the other");

      check (standard_output /= null,                 "a standard stream is reached");
      check (is_True (is_good (standard_output)),     "and used");

      delete_stream (the_Stream);
   end streams;

   finish;
end Tester;
