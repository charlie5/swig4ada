/* swig4ada: how the compiler which built the tool lays out a class, where compilers of C++ differ and the standard
   of the language counts. The Ada module lays out a record as that compiler lays out the class, as it takes the
   sizes of the types of that compiler's platform ('platform_macros.cxx'), and says its version where it is asked for
   the macros of a compiler ('-compiler-macros').

   This file is compiled as C++20, whatever standard the compiler has by default ('swig_applet.gpr' gives it
   '-std=c++20'), as what it asks is a rule of that standard: the compiler is asked, and its version is not. */


/* A class which declares a constructor that is left to the compiler, or deleted, is no aggregate from C++20, where it
   is one before. G++ took such a class for one which is no plain structure from C++20, and had a class which is
   derived from it begin in its unused tail there: 'On_left_to_it' was of 12 bytes at C++17 and of 8 at C++20, to GCC
   up to 15. That was a fault of its ABI, as one class had two layouts by the standard of the file which includes its
   header; from its ABI of version 21 (GCC 16) it lays the class out at every standard as it does at C++17 ('-Wabi=20':
   "offset of 'On_left_to_it::d' for '-std=c++20' and up changes in '-fabi-version=21' (GCC 16)"), as Clang always
   did. (Measured on 2027-01-01 with G++ 14.4, 15 and 16.2 and with Clang, each at C++17 and C++20, for a default, a
   copy and a move constructor, each left to the compiler and deleted: the six are alike to each compiler. A
   destructor or an assignment which is left to the compiler changes nothing to any of them, and one which the class
   defines frees the tail to all of them at each standard.) */

namespace
{
  struct Left_to_it    { Left_to_it () = default;   int n;   char c; };
  struct On_left_to_it : Left_to_it { char d; };

  struct Not_copied    { Not_copied (const Not_copied &) = delete;   Not_copied () = default;   int n;   char c; };
  struct On_not_copied : Not_copied { char d; };
}


/* Whether a class which is derived from one with such a constructor begins in the tail of that base, where the two
   are compiled as C++20 or later: 1 for GCC up to 15, and 0 for a later one and for Clang. */

extern "C" int swig4ada_tail_is_freed_in_cpp_20 (void)
{
  return    sizeof (On_left_to_it) == sizeof (Left_to_it)
         && sizeof (On_not_copied) == sizeof (Not_copied);
}
