/* A binding to FLAC++, from its own headers and those of the C library which it is made on: an encoder and a decoder,
   each a class with virtual functions which a program overrides, and the classes of the metadata of a file. */

%module flac

%include <std_string.i>
%include <file.i>            // An encoder and a decoder may be given a 'FILE *'.
%include <sys_types.i>       // The place of a block of metadata in its file is an 'off_t'.

%{
#include <FLAC++/decoder.h>
#include <FLAC++/encoder.h>
#include <FLAC++/metadata.h>
%}

//  The decoder and the encoder each have a 'Stream' and a 'File', with a 'State' in it, and two classes of the
//  metadata a 'Status': the namespaces of C++ are no packages of Ada, so each is given a name of its own.
//
%rename (Decoder_Stream)    FLAC::Decoder::Stream;
%rename (Decoder_File)      FLAC::Decoder::File;
%rename (Decoder_State)     FLAC::Decoder::Stream::State;
%rename (Encoder_Stream)    FLAC::Encoder::Stream;
%rename (Encoder_File)      FLAC::Encoder::File;
%rename (Encoder_State)     FLAC::Encoder::Stream::State;
%rename (Iterator_Status)   FLAC::Metadata::SimpleIterator::Status;
%rename (Chain_Status)      FLAC::Metadata::Chain::Status;

//  The state of a decoder is a class which converts to the enumeration of C ('operator ::FLAC__StreamDecoderState ()',
//  a type which is written from the outermost scope): an operator is bound where it is given a name.
//
%rename (as_state)   FLAC::Decoder::Stream::State::operator ::FLAC__StreamDecoderState;

//  A function which the header declares for the library's own use, and which the library does not export.
//
%ignore FLAC::Metadata::local::construct_block;

%include <FLAC/export.h>
%include <FLAC++/export.h>
%include <FLAC/ordinals.h>
%include <FLAC/callback.h>
%include <FLAC/format.h>
%include <FLAC/stream_decoder.h>
%include <FLAC/stream_encoder.h>
%include <FLAC/metadata.h>
%include <FLAC++/decoder.h>
%include <FLAC++/metadata.h>
%include <FLAC++/encoder.h>
