//  Functions which take or return a 'std::array'. An object of one is laid out as the array of its elements, so a
//  pointer or a reference to one is a pointer to the first of them, as one to an array of C is. One which is passed
//  by value is given by such a pointer too, and the function of the wrapper makes its argument from it; and one which
//  is returned by value is put where the caller says, by a last parameter 'Result', as no function of C returns an
//  array.

#include <array>
#include <string>


namespace lib
{
   struct point { double x;  double y; };

   typedef double real;

   using triple = std::array<real, 3>;          //  An instance which a typedef names.
}


//  By a reference or a pointer.

inline double  first   (const std::array<double, 3>& a)                 { return a [0]; }
inline void    fill    (std::array<double, 3>& a, double with)          { a.fill (with); }
inline double  last    (const std::array<double, 3>* a)                 { return a == nullptr ? -1.0 : (*a) [2]; }
inline double  taken   (std::array<double, 3>&& a)                      { return a [1]; }
inline int     chosen  (const std::array<int, 4>& a, const std::array<bool, 2>& ends)
{
   return (ends [0] ? a [0] : 0) + (ends [1] ? a [3] : 0);
}
inline double  reach   (const std::array<lib::point, 2>& ends)          { return ends [1].x - ends [0].x; }

//  Two forms which differ in the length alone, or of which one takes the pointer itself, are one profile to Ada:
//  the first is bound, and each later one is left out.

inline double  edge    (const std::array<double, 2>& a)                 { return a [1]; }
inline double  edge    (const std::array<double, 4>& a)                 { return a [3] + 100.0; }
inline double  edge    (const double* a)                                { return a [0] + 200.0; }
inline double  edge    (const std::array<double, 2>& a, double plus)    { return a [1] + plus; }      //  Which Ada tells from them.
inline void    shift   (std::array<lib::point, 2>& ends, double by)     { ends [0].x += by;   ends [1].x += by; }


//  By value: each function changes its own, and that of the caller is left as it was.

inline double  total   (std::array<double, 3> a)                        //  Which C++ takes in storage,
{
   const double  sum = a [0] + a [1] + a [2];
   a.fill (0.0);
   return sum;
}
inline double  width   (std::array<double, 2> a)                        //  in two registers of real numbers,
{
   const double  across = a [1] - a [0];
   a.fill (0.0);
   return across;
}
inline int     both    (const std::array<int, 2> a)                     { return a [0] + a [1]; }     //  and in one of whole numbers.
inline int     mixed   (int before, std::array<short, 3> a, std::array<char, 2> b, int after)
{
   return before + a [0] + a [1] + a [2] + (b [0] - 'a') + (b [1] - 'a') + after;
}
inline double  across  (std::array<lib::point, 2> ends)                 { return ends [1].y - ends [0].y; }


//  Returned by value.

inline std::array<double, 3>       made     ()                          { return {1.0, 2.0, 3.0}; }           //  In storage of the caller,
inline std::array<double, 2>       halved   (std::array<double, 2> a)   { return {a [0] / 2, a [1] / 2}; }   //  in two registers,
inline const std::array<int, 4>    counted  (int from)                  { return {from, from + 1, from + 2, from + 3}; }
inline std::array<float, 2>        pair_of  (float one)                 { return {one, one + 0.5f}; }        //  and in one.
inline std::array<lib::point, 2>   ends_of  (double at)                 { return {{{at, at + 1.0}, {at + 2.0, at + 3.0}}}; }


//  Returned by a reference or a pointer: what C++ holds is read and written where it is.

inline std::array<double, 3>&        kept     ()                        { static std::array<double, 3>  k = {4.0, 5.0, 6.0};   return k; }
inline const std::array<double, 3>*  held     ()                        { return &kept (); }
inline double                        kept_at  (int place)               { return kept () [place]; }
inline const std::array<lib::point, 2>&  corners ()
{
   static const std::array<lib::point, 2>  c = {{{1.0, 2.0}, {3.0, 4.0}}};
   return c;
}


//  Of strings, which C++ constructs.

inline std::array<std::string, 2>  words    ()                                         { return {"one", "three"}; }
inline int                         letters  (std::array<std::string, 2> w)             { return (int) (w [0].size () + w [1].size ()); }
inline std::string                 joined   (const std::array<std::string, 2>& w)      { return w [0] + "-" + w [1]; }


//  Named through a typedef.

inline lib::real    middle   (const lib::triple& t)                     { return t [1]; }
inline lib::real    summed   (lib::triple t)                            { return t [0] + t [1] + t [2]; }
inline lib::triple  tripled  (lib::real of)                             { return {of, of * 2, of * 3}; }


//  Functions of a class, as PoDoFo declares them.

class gauge
{
public:
   gauge () = default;
   gauge (const std::array<double, 4>& coords, const std::array<bool, 2>& extend, const std::array<double, 2> domain)
     : m_coords (coords),
       m_extend (extend),
       m_domain (domain)
   {}

   virtual ~gauge () {}

   const std::array<double, 4>&  coords     () const                                  { return m_coords; }
   const std::array<bool, 2>&    extend     () const                                  { return m_extend; }
   std::array<double, 2>         domain     () const                                  { return m_domain; }
   void                          set_coords (const std::array<double, 4>& to)         { m_coords = to; }

   static std::array<int, 2>     limits     ()                                        { return {10, 20}; }
   static int                    widest     (const std::array<int, 2>& of)            { return of [1] - of [0]; }

   virtual double                 weigh  (const std::array<double, 3>& parts) const   { return parts [0] + parts [1] + parts [2]; }
   virtual double                 weigh  (const std::array<double, 2>& parts) const   { return parts [0] + parts [1]; }      //  Left out: its place is kept.
   virtual double                 scale  (std::array<double, 2> by) const             { return by [0] * by [1]; }
   virtual std::array<double, 2>  bounds () const                                     { return {m_coords [0], m_coords [3]}; }
   virtual int                    after  () const                                     { return 7; }

private:
   std::array<double, 4>  m_coords  {{1.0, 2.0, 3.0, 4.0}};
   std::array<bool, 2>    m_extend  {{true, false}};
   std::array<double, 2>  m_domain  {{0.0, 1.0}};
};

//  Each calls a virtual function from C++, so that what Ada overrides is reached.

inline double  weigh_of  (const gauge& g, double a, double b, double c)   { const std::array<double, 3>  parts = {a, b, c};   return g.weigh (parts); }
inline double  scale_of  (const gauge& g, double a, double b)             { const std::array<double, 2>  by    = {a, b};      return g.scale (by); }
inline double  bounds_of (const gauge& g)                                 { const std::array<double, 2>  r     = g.bounds (); return r [1] - r [0]; }
inline int     after_of  (const gauge& g)                                 { return g.after (); }


//  A function which is given to C++, and takes one by a reference.

typedef double (*measure) (const std::array<double, 3>&);

inline double  apply  (measure with, double a, double b, double c)        { const std::array<double, 3>  to = {a, b, c};   return with (to); }
inline double  longest (const std::array<double, 3>& of)                  { return of [0] > of [1] ? (of [0] > of [2] ? of [0] : of [2])
                                                                                                    : (of [1] > of [2] ? of [1] : of [2]); }


//  An array of arrays: a pointer to it is a pointer to the first of its elements, as that of C is. (Until 2026-12-18
//  neither was bound.) What is left out: a function which is given to C++ and takes one by value, which C++ does not
//  pass as Ada would take it.

inline double  cell   (const std::array<std::array<double, 3>, 2>& of)    { return of [1][2]; }

typedef double (*by_value) (std::array<double, 3>);

inline double  called (by_value with)                                     { const std::array<double, 3>  to = {1.0, 2.0, 3.0};   return with (to); }
