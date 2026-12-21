/* A container of another library, which the interface of 'moves' does not show, as absl's 'flat_hash_map' (included by 'example.h'
   alone). Its copy is not constrained, so 'std::is_copy_constructible' and 'std::is_copy_assignable' are true of it, whatever its
   values, and a copy of one of values which are not copied does not compile. */

#include <cstddef>
#include <utility>
#include <vector>

namespace other
{
   template <class K, class T>
   class hash_map
   {
   public:
      std::size_t size  () const       { return slots.size (); }
      void        add   (K k, T t)     { slots.emplace_back (std::move (k), std::move (t)); }
      const T    &first () const       { return slots [0].second; }

   private:
      std::vector<std::pair<K, T>> slots;
   };
}
