with
     flac.Encoder_File,
     flac.Decoder_File,
     flac.FLAC_a_Frame,
     flac.FLAC_a_StreamMetadata,
     flac.pointer_Pointers,

     interfaces.C;


package Coders
--
-- An encoder and a decoder of FLAC which are declared in Ada, each derived from a class of FLAC++ and overriding
-- virtual functions of it which are protected, and which the library calls as it works: the decoder is given each
-- block of samples which it decodes, and what the file says of itself, and the encoder is told of its progress.
-- They are at library level, as C++ calls them through the tables of their types.
--
is
   use flac,
       interfaces;

   type Encoder is new Encoder_File.Item with
      record
         Progressed : Natural := 0;     -- How often FLAC has said how far it is.
         Written    : Unsigned_64 := 0;     -- The samples which it then said that it had written.
      end record;

   overriding
   procedure progress_callback (Self : in out Encoder;   bytes_written         : in FLAC_a_uint64;
                                                         samples_written       : in FLAC_a_uint64;
                                                         frames_written        : in Unsigned_32;
                                                         total_frames_estimate : in Unsigned_32);
   pragma Convention (CPP, progress_callback);


   type Decoder is new Decoder_File.Item with
      record
         Blocks      : Natural     := 0;     -- The blocks of samples which FLAC has given it.
         Samples     : Natural     := 0;     -- The samples of each channel, in all.
         Channels    : Unsigned_32 := 0;
         left_Sum    : Long_Long_Integer := 0;     -- Of the samples of each channel.
         right_Sum   : Long_Long_Integer := 0;
         Errors      : Natural     := 0;

         told_Rate   : Unsigned_32 := 0;     -- What the file says of itself.
         told_Total  : Unsigned_64 := 0;
      end record;

   overriding
   function  write_callback    (Self : access Decoder;   frame    : in FLAC_a_Frame.Pointer;
                                                         buffer   : in pointer_Pointers.FLAC_a_int32_Pointer_Pointer)
                                return FLAC_a_StreamDecoderWriteStatus;
   overriding
   procedure metadata_callback (Self : in out Decoder;   metadata : in FLAC_a_StreamMetadata.Pointer);

   overriding
   procedure error_callback    (Self : in out Decoder;   status   : in FLAC_a_StreamDecoderErrorStatus);

   pragma Convention (CPP, write_callback);
   pragma Convention (CPP, metadata_callback);
   pragma Convention (CPP, error_callback);

end Coders;
