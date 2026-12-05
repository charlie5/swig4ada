with
     library_c.Binding,
     library_c.Pointers,
     library_c.SWIGCDATA,

     interfaces.C.Strings,
     System,
     swig.pointers,
     ada.unchecked_Conversion,

     Checks;


procedure Tester
--
--  A binding to C which uses the further library files: parameters which are input, output or
--  both ('typemaps.i'), the arguments of a program ('argcargv.i'), a file ('file.i') and raw data ('cdata.i').
--
is
   use library_c,
       library_c.Binding,
       interfaces.C,
       interfaces.C.Strings,
       Checks;

   use type library_c.Pointers.FILE_Pointer;

   function to_Address is new ada.unchecked_Conversion (chars_ptr, System.Address);

begin
   input_and_output_Parameters :
   declare
      Whole : aliased int           := 0;
      Part  : aliased double        := 0.0;
      X     : aliased int           := 7;
      S     : aliased short         := 21;
      U     : aliased unsigned_long := 5;
      F     : aliased C_float       := 3.0;
   begin
      check (add (1.5, 2.25) = 3.75,                 "an input parameter is given by its value");
      check (is_set (1) = 1 and is_set (0) = 0,      "of another type");

      split (6.5, Whole'unchecked_Access, Part'unchecked_Access);
      check (Whole = 6 and Part = 0.5,               "an output parameter is set by C");

      negate (X'unchecked_Access);
      check (X = -7,                                 "a parameter which is both is read and set by C");

      scale_all (S'unchecked_Access, U'unchecked_Access, F'unchecked_Access);
      check (S = 42 and U = 15 and F = 1.5,          "of each of several types");
   end input_and_output_Parameters;

   the_arguments_of_a_Program :
   declare
      Arguments : aliased swig.pointers.chars_ptr_array := [new_String ("one"), new_String ("three"), new_String ("")];
   begin
      check (total_length (3, Arguments (Arguments'First)'unchecked_Access) = 8,   "a count and an array of strings are passed as they are");

      for Each of Arguments
      loop
         free (Each);
      end loop;
   end the_arguments_of_a_Program;

   a_File :
   declare
      the_File : constant library_c.Pointers.FILE_Pointer := open_scratch;
      the_Text :          chars_ptr                       := new_String ("twelve chars");
   begin
      check (the_File /= null,                       "a file is held by a pointer");
      check (put_text (the_File, the_Text) = 1,      "and passed back to C");
      check (size_of_file (the_File) = 12,           "which has written to it");
      check (close_file (the_File) = 0,              "and closes it");

      free (the_Text);
   end a_File;

   raw_Data :
   declare
      Numbers : aliased array (1 .. 3) of aliased int := [1, 2, 3];
      Copy    : aliased array (1 .. 3) of aliased int := [others => 0];
      Data    : constant SWIGCDATA.Item := cdata_int (Numbers (1)'unchecked_Access, 3);
      Bytes   : constant SWIGCDATA.Item := cdata (Numbers'Address, 5);
   begin
      check (Data.len = 3 * int'Size / char'Size,                "the data of an array is as long as its elements");
      check (Bytes.len = 5,                                      "and that of plain storage as long as is asked");
      check (sum_of_bytes (Data.data, Data.len) = 6,             "its bytes are read by C");

      memmove (Copy'Address, to_Address (Data.data), Data.len);
      check (Copy (1) = 1 and Copy (2) = 2 and Copy (3) = 3,     "and are copied");
   end raw_Data;

   a_parameter_typemap_which_a_result_matches :
   begin
      --  'long *INPUT' is applied to every 'long *'. The parameter is the value itself; the result is still a pointer.
      --
      check (kept (7).all = 7,                                   "a result of the type of an input parameter is a pointer");
   end a_parameter_typemap_which_a_result_matches;

   the_limits_of_the_integer_Types :
   begin
      --  The header chooses each type by a conditional on the limits of <limits.h>, which 'limits.i' gives to SWIG.
      --  (Until 2026-12-05 there was no such file, and a header which tests them, as that of libpng does, ended the
      --  run by its own '#error'.)
      --
      check (of_sixteen'Size = 16 and most_of_sixteen = 32_767,  "a type which a header chooses by the limits of 'short' is the one which the compiler chooses");
      check (of_thirty_two'Size = 32 and most_of_thirty_two = 4_294_967_295,
                                                                 "and so is one by those of 'unsigned', which is beyond a signed number of that size");
      check (of_eight'Size = 8 and most_of_eight = 255,          "and one by the bits of a 'char', with a negative limit");
      check (LONG_IS_WIDE = 1,                                   "and the limits of 'long' and 'long long' are those of sixty four bits");

      --  (Until 2026-12-05 SWIG worked a conditional out in a signed 'long': each of these two was 0.)
      --
      check (UNSIGNED_IS_BEYOND = 1 and LIMITS_ARE_EVERY_BIT = 1,
                                                                 "an unsigned limit is beyond the signed one of its type, and is every bit of it when it is shifted");
      check (limits_of_the_compiler = 11,                        "as the compiler has each");
   end the_limits_of_the_integer_Types;

   finish;
end Tester;
