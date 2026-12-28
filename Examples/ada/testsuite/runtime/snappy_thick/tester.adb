with
     snappy_thick.Binding,
     snappy_thick.CompressionOptions,

     swig.std_Strings,
     interfaces.C.Strings,
     ada.Strings.unbounded,

     Checks;


procedure Tester
--
--  A binding to snappy which is generated with '-thicken'. A text, and bytes with nuls among them, are compressed and
--  expanded by the forms of the library's functions: each buffer which the library reads is a string of Ada, and each
--  string of the library which it fills an unbounded string of Ada. What is compressed is bytes, so nothing of it may
--  be cut at a nul, on its way out of the library or back into it.
--
is
   use snappy_thick,
       snappy_thick.Binding,
       ada.Strings.unbounded,
       interfaces.C,
       Checks;

   use type swig.bool;

   Nul      : constant Character := Character'Val (0);
   the_Text : constant String    := "a text which says the same thing, the same thing, the same thing, and again the same thing, as often as it can";


   function has_a_Nul (the_Bytes : in String) return Boolean
   is (for some Each of the_Bytes => Each = Nul);


   function Bytes_of_every_Value return String
   --
   --  Every value of a byte, each several times over, and runs of nuls between them.
   --
   is
      Result : String (1 .. 2048);
   begin
      for i in Result'Range
      loop
         Result (i) := (if i mod 5 = 0 then Nul
                                       else Character'Val ((i / 8) mod 256));
      end loop;

      return Result;
   end Bytes_of_every_Value;

   the_Bytes : constant String := Bytes_of_every_Value;

begin
   --  A text is compressed into an unbounded string, and expanded into another.
   --
   a_Text :
   declare
      Packed   : unbounded_String := to_unbounded_String ("what the string held is lost");
      Unpacked : unbounded_String;
      Count    : size_t;
      Found    : aliased size_t := 0;
   begin
      Count := Compress (the_Text, the_Text'Length, Packed);

      check (Count = size_t (Length (Packed)) and Length (Packed) in 1 .. the_Text'Length - 1,
                                                                    "a string of Ada is compressed into an unbounded string, whose length the function returns");
      check (        Boolean (IsValidCompressedBuffer (to_String (Packed),  Count))
             and not Boolean (IsValidCompressedBuffer (the_Text, the_Text'Length)),
                                                                    "what is compressed is given back to the library as a string of Ada, and told from what is not");
      check (Boolean (GetUncompressedLength (to_String (Packed), Count, Found'unchecked_Access)) and Found = the_Text'Length,
                                                                    "the length of the text is read from it");
      check (Boolean (Uncompress (to_String (Packed), Count, Unpacked)) and Unpacked = the_Text,
                                                                    "and it is expanded into another unbounded string, to the text");
   end a_Text;

   --  Bytes: what is compressed has nuls among its bytes, and so has what is expanded.
   --
   some_Bytes :
   declare
      Packed   : unbounded_String;
      Unpacked : unbounded_String;
      Count    : size_t;
   begin
      Count := Compress (the_Bytes, the_Bytes'Length, Packed);

      check (Count = size_t (Length (Packed)) and Length (Packed) < the_Bytes'Length,
                                                                    "bytes of every value are compressed, and the unbounded string is as long as the library says");
      check (has_a_Nul (to_String (Packed)),                        "what is compressed has a nul among its bytes, and is whole");
      check (Boolean (Uncompress (to_String (Packed), Count, Unpacked))
             and then Length (Unpacked) = the_Bytes'Length
             and then to_String (Unpacked) = the_Bytes,             "it is expanded to the same bytes, each nul among them");
   end some_Bytes;

   --  Nothing: the library compresses no bytes to one byte, which is a nul.
   --
   no_Bytes :
   declare
      Packed   : unbounded_String;
      Unpacked : unbounded_String := to_unbounded_String ("what the string held is lost");
   begin
      check (Compress ("", 0, Packed) = 1 and then to_String (Packed) = [1 => Nul],
                                                                    "no bytes are compressed to a nul alone, which is one character of the unbounded string");
      check (Boolean (Uncompress (to_String (Packed), 1, Unpacked)) and Length (Unpacked) = 0,
                                                                    "and that is expanded to the string of no characters");
   end no_Bytes;

   --  What is no compressed text is refused, and the result says so.
   --
   declare
      Unpacked : unbounded_String;
   begin
      check (not Boolean (Uncompress (the_Text, the_Text'Length, Unpacked)),  "what is not compressed is not expanded, and the function says so");
   end;

   --  Options are a class which is passed by value, beside the strings.
   --
   with_Options :
   declare
      use snappy_thick.CompressionOptions;

      Higher   : constant CompressionOptions.Item := construct (MaxCompressionLevel);
      Packed   : unbounded_String;
      Unpacked : unbounded_String;
      Count    : size_t;
   begin
      Count := Compress (the_Bytes, the_Bytes'Length, Packed, Higher);

      check (Count = size_t (Length (Packed))
             and then Boolean (Uncompress (to_String (Packed), Count, Unpacked))
             and then to_String (Unpacked) = the_Bytes,             "a form takes a class by value beside its strings");
   end with_Options;

   --  The subprogram itself is beside its form, and gives the same bytes.
   --
   beside_the_Form :
   declare
      use swig.std_Strings,
          interfaces.C.Strings;

      Input    :         chars_ptr  := new_String (the_Text);
      thin     : aliased std_String := to_std_String;
      Packed   :         unbounded_String;
      Count    :         size_t;
   begin
      Count := Compress (Input, the_Text'Length, thin'unchecked_Access);

      check (Compress (the_Text, the_Text'Length, Packed) = Count
             and then to_Ada (thin) = to_String (Packed),           "the subprogram itself, with a string of the library, gives the bytes which its form gives");
      destruct (thin);
      free     (Input);
   end beside_the_Form;

   --  The functions of C read what is compressed as a string of Ada too.
   --
   of_C :
   declare
      Packed : unbounded_String;
      Count  : size_t;
      Found  : aliased size_t := 0;
   begin
      Count := Compress (the_Bytes, the_Bytes'Length, Packed);

      check (snappy_validate_compressed_buffer (to_String (Packed), Count)              = SNAPPY_OK
             and snappy_validate_compressed_buffer (the_Text,       the_Text'Length)    = SNAPPY_INVALID_INPUT,
                                                                    "a function of C reads what is compressed, bytes with nuls, as a string of Ada");
      check (snappy_uncompressed_length (to_String (Packed), Count, Found'unchecked_Access) = SNAPPY_OK
             and Found = the_Bytes'Length,                          "and the length of what it expands to");
   end of_C;

   --  A buffer which the function fills is no string which it reads: the form gives the function a copy of the
   --  string of Ada, so what the function writes is not seen. Such a function is called by the subprogram itself.
   --
   a_filled_Buffer :
   declare
      use interfaces.C.Strings;

      Packed : unbounded_String;
      Count  : size_t;
      Shown  : String (the_Text'Range) := [others => '#'];
   begin
      Count := Compress (the_Text, the_Text'Length, Packed);

      check (Boolean (RawUncompress (to_String (Packed), Count, Shown))
             and then Shown = [the_Text'Range => '#'],              "the form of a function which fills a buffer fills a copy, and the string of Ada is as it was");

      declare
         Given  : aliased char_array := to_C (to_String (Packed));     -- Every byte of it: 'new_String' would end at the first nul.
         Filled : aliased char_array := [0 .. the_Text'Length => interfaces.C.nul];
      begin
         check (Boolean (RawUncompress (to_chars_ptr (Given'unchecked_Access,  nul_Check => False),
                                        Count,
                                        to_chars_ptr (Filled'unchecked_Access, nul_Check => False)))
                and then to_Ada (Filled) = the_Text,                "the subprogram itself fills the buffer which it is given");
      end;
   end a_filled_Buffer;

   finish;
end Tester;
