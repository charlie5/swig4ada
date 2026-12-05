with
     png.Binding,
     png.Pointers,
     png.png_image,
     png.png_structp,
     png.png_infop,

     Streams,

     swig,
     interfaces.C.Strings,
     System,

     Checks;


procedure Tester
--
--  A binding to libpng, made from its own headers. An image is written into memory and read again through the simpler
--  interface, which works in a structure that Ada declares, one of whose members is a handle of a structure which no
--  header defines; and again through the full interface, whose two structures are defined in no header, which calls
--  functions of Ada for what it writes, reads and warns of, and which takes the rows of an image as an array of
--  pointers to them.
--
is
   use png,
       png.Binding,
       interfaces.C,
       interfaces.C.Strings,
       Checks;

   use type System.Address,
            png.Pointers.png_struct_Pointer,
            png.Pointers.png_info_Pointer;

   Wide : constant := 4;     -- Of the first image, of four bytes to the pixel,
   High : constant := 3;

   function the_Pixels return png_byte_array
   is
      the_Bytes : png_byte_array (0 .. Wide * High * 4 - 1);
   begin
      for Each in the_Bytes'Range
      loop
         the_Bytes (Each) := png_byte (Each * 5 mod 256);
      end loop;

      return the_Bytes;
   end the_Pixels;

   Pixels   : aliased png_byte_array := the_Pixels;
   Memory   : aliased png_byte_array (0 .. 1023) := [others => 0];     -- The image as a file would hold it.
   Unpacked : aliased png_byte_array (0 .. Pixels'Length - 1) := [others => 0];

   a_blank_Image : constant png_image.Item := (opaque           => null,
                                               version          => PNG_IMAGE_VERSION,
                                               width            => 0,
                                               height           => 0,
                                               format           => 0,
                                               flags            => 0,
                                               colormap_entries => 0,
                                               warning_or_error => 0,
                                               message          => [others => nul]);
   Size : aliased png_alloc_size_t := Memory'Length;

begin
   check (String'(Value (png_get_libpng_ver (null))) = String'(Value (PNG_LIBPNG_VER_STRING)) and png_access_version_number = PNG_LIBPNG_VER,
                                                                    "the version of the library is that of its header, as a string and as a number");
   check (png_uint_32'Size = 32 and png_uint_16'Size = 16 and png_byte'Size = 8,
                                                                    "the integer types which the header chooses by the limits of <limits.h> are those which the compiler chooses");
   check (PNG_COLOR_TYPE_RGB_ALPHA = 6 and PNG_FORMAT_RGBA = 3,     "a macro which is an expression of other macros is a constant");

   --  'PNG_TRANSFORM_SCALE_16' is defined within '#if ~0U > 0xffffU'. (Until 2026-12-05 the core worked a conditional
   --  out in a signed 'long', in which that is false: the constant was no constant of the binding, with no warning.)
   --
   check (PNG_TRANSFORM_SCALE_16 = 16#8000#,                        "and so is one which a conditional of unsigned numbers guards");

   --  '#define PNG_UINT_32_MAX ((png_uint_32)(-1))' and '#define PNG_SIZE_MAX ((size_t)(-1))'. (Until 2026-12-05 a
   --  macro which casts a number to a typedef was no constant.)
   --
   check (PNG_UINT_32_MAX = png_uint_32'Last and PNG_SIZE_MAX = size_t'Last and PNG_FP_MIN = -PNG_FP_MAX,
                                                                    "and so is one which casts a number to a type of the library, with the value which the cast gives");

   --  The simpler interface: the image is described by a structure which the program declares, and whose first member
   --  is a handle of a structure which no header defines.
   --
   declare
      the_Image : aliased png_image.Item := a_blank_Image;
   begin
      the_Image.width  := Wide;
      the_Image.height := High;
      the_Image.format := PNG_FORMAT_RGBA;

      check (png_image_write_to_memory (the_Image'unchecked_Access, Memory'Address, Size'unchecked_Access, 0, Pixels'Address, 0, System.null_Address) /= 0,
                                                                    "an image is written into memory, from a structure which Ada declares");
      check (Size > 8 and Size < Memory'Length and png_sig_cmp (Memory (0)'unchecked_Access, 0, 8) = 0,
                                                                    "its length is set through a pointer, and it begins as a file of the format does");
   end;

   declare
      the_Image : aliased png_image.Item := a_blank_Image;
   begin
      check (png_image_begin_read_from_memory (the_Image'unchecked_Access, Memory'Address, Size) /= 0,
                                                                    "the image is begun to be read, into another such structure");
      check (the_Image.width = Wide and the_Image.height = High and the_Image.opaque /= null,
                                                                    "whose members the library sets, the handle of what it holds among them");
      the_Image.format := PNG_FORMAT_RGBA;

      check (png_image_finish_read (the_Image'unchecked_Access, null, Unpacked'Address, 0, System.null_Address) /= 0 and the_Image.opaque = null,
                                                                    "it is read to its end, and the handle is given up");
      check (Unpacked = Pixels,                                     "and the pixels are those which were written");
   end;

   declare
      the_Image : aliased png_image.Item  := a_blank_Image;
      Rubbish   : aliased png_byte_array  := [0 .. 63 => 7];
   begin
      check (png_image_begin_read_from_memory (the_Image'unchecked_Access, Rubbish'Address, Rubbish'Length) = 0 and the_Image.warning_or_error /= 0,
                                                                    "what is no image is refused, which a member of the structure says");
      check (to_Ada (the_Image.message)'Length > 0,                 "and another member, an array of characters, says why");
      png_image_free (the_Image'unchecked_Access);
   end;

   --  The full interface: a structure for what is written and one for what is known of the image, each defined in no
   --  header and made by the library, which calls functions of Ada for the bytes.
   --
   declare
      Wide : constant := 5;     -- Of an image of one byte to the pixel.
      High : constant := 4;

      Grey   : aliased png_byte_array (0 .. Wide * High - 1);
      Rows   : aliased png.Pointers.png_byte_Pointer_Array (0 .. High - 1);

      Again      : aliased png_byte_array (0 .. Wide * High - 1) := [others => 0];
      rows_Again : aliased png.Pointers.png_byte_Pointer_Array (0 .. High - 1);

      the_Png  : aliased png_structp.Item;
      the_Info : aliased png_infop  .Item;

      a_Warning : aliased char_array := to_C ("a warning of the program");

      the_Width, the_Height    : aliased png_uint_32 := 0;
      the_Depth, the_Kind      : aliased int         := -1;
   begin
      for Each in Grey'Range
      loop
         Grey (Each) := png_byte (Each * 11);
      end loop;

      for Each in Rows'Range
      loop
         Rows       (Each) := Grey  (Each * Wide)'unchecked_Access;
         rows_Again (Each) := Again (Each * Wide)'unchecked_Access;
      end loop;

      the_Png  := png_create_write_struct (PNG_LIBPNG_VER_STRING, System.null_Address, null, Streams.warn_it'Access);
      the_Info := png_create_info_struct  (the_Png);
      check (the_Png /= null and the_Info /= null,                  "the library makes the two structures of a writer, of which Ada has a pointer to each");

      png_set_write_fn (the_Png, Streams.Written'Address, Streams.write_it'Access, Streams.flush_it'Access);
      png_set_IHDR     (the_Png, the_Info, Wide, High, 8, PNG_COLOR_TYPE_GRAY, PNG_INTERLACE_NONE, PNG_COMPRESSION_TYPE_DEFAULT, PNG_FILTER_TYPE_DEFAULT);
      png_write_info   (the_Png, the_Info);
      png_write_image  (the_Png, Rows (0)'unchecked_Access);
      png_write_end    (the_Png, the_Info);

      check (Streams.Writes > 1 and Streams.Ours,                   "it calls a function of Ada for each run of bytes, with the pointer which the program gave");
      check (Streams.Count > 8 and then png_sig_cmp (Streams.Written (0)'Access, 0, 8) = 0,
                                                                    "and what that function was given is an image, written from rows which an array of pointers names");

      png_warning (the_Png, to_chars_ptr (a_Warning'unchecked_Access));
      check (Streams.Warning (1 .. Streams.Length) = "a warning of the program",
                                                                    "a warning goes to the function of Ada which the writer was made with");

      png_destroy_write_struct (the_Png'unchecked_Access, the_Info'unchecked_Access);
      check (the_Png = null and the_Info = null,                    "the two are given up through pointers to the pointers, which the library clears");

      the_Png  := png_create_read_struct (PNG_LIBPNG_VER_STRING, System.null_Address, null, Streams.warn_it'Access);
      the_Info := png_create_info_struct (the_Png);

      png_set_read_fn (the_Png, Streams.Written'Address, Streams.read_it'Access);
      png_read_info   (the_Png, the_Info);

      check (png_get_IHDR (the_Png, the_Info, the_Width'unchecked_Access, the_Height'unchecked_Access, the_Depth'unchecked_Access, the_Kind'unchecked_Access, null, null, null) /= 0,
                                                                    "a reader reads the start of the image by a function of Ada");
      check (the_Width = Wide and the_Height = High and the_Depth = 8 and the_Kind = PNG_COLOR_TYPE_GRAY and png_get_rowbytes (the_Png, the_Info) = Wide,
                                                                    "and gives what it found through pointers");
      png_read_image (the_Png, rows_Again (0)'unchecked_Access);
      png_read_end   (the_Png, null);

      check (Again = Grey and Streams.Reads > 1 and Streams.Place = Streams.Count and Streams.Ours,
                                                                    "it reads the rows into those which an array of pointers names, to the end of what was written");
      png_destroy_read_struct (the_Png'unchecked_Access, the_Info'unchecked_Access, null);
      check (the_Png = null and the_Info = null,                    "and is given up likewise");
   end;

   finish;
end Tester;
