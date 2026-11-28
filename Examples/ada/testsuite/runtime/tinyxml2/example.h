//  The sizes of the classes of tinyxml2 which the tester declares, as C++ has them.
//
#include <cstddef>
#include <tinyxml2.h>

inline std::size_t size_of_document () { return sizeof (tinyxml2::XMLDocument); }
inline std::size_t size_of_printer  () { return sizeof (tinyxml2::XMLPrinter);  }
inline std::size_t size_of_visitor  () { return sizeof (tinyxml2::XMLVisitor);  }

//  How many items a block of a pool holds, which depends on the argument of the template: the compiler alone knows it.
//
inline int elements_per_block   () { return tinyxml2::MemPoolT<sizeof (tinyxml2::XMLElement)>  ::ITEMS_PER_BLOCK; }
inline int attributes_per_block () { return tinyxml2::MemPoolT<sizeof (tinyxml2::XMLAttribute)>::ITEMS_PER_BLOCK; }
