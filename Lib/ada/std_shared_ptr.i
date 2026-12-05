/* -----------------------------------------------------------------------------
 * std_shared_ptr.i
 *
 * SWIG library file for handling std::shared_ptr.
 *
 * A 'std::shared_ptr' is bound like any other class, so this file declares the
 * data members of the GNU libstdc++ implementation, which give the Ada record
 * the layout of the C++ object. An instance must be named ('%template
 * (Klass_shared) std::shared_ptr<Klass>;') for the functions which take or
 * return one to be bound; otherwise they are left out, with a warning.
 *
 * It is not the 'std_shared_ptr.i' of the other languages, whose '%shared_ptr'
 * has every object of a class held by such a pointer: here the class is bound
 * as it is, and the pointer beside it.
 * ----------------------------------------------------------------------------- */

%{
#include <memory>
%}

namespace std {
  template <class T> class shared_ptr {
    public:
      T*    impl_M_ptr;
      void* impl_M_refcount;

      shared_ptr ();
      shared_ptr (T* p);                          // Of an object which 'new' made, which the pointers then own between them.
      shared_ptr (const shared_ptr& other);
     ~shared_ptr ();
      T*   get () const;
      long use_count () const;
      void reset ();

      %extend {
        // A pointer to an object which the caller keeps, and which no pointer owns: one which is declared in Ada, say,
        // and is not to be deleted. It is given where a function takes a shared pointer; the object must outlast each
        // copy of the pointer which the function keeps.
        //
        static std::shared_ptr< T > borrowed (T* p)   { return std::shared_ptr< T > (std::shared_ptr< void > (), p); }
      }
  };
}
