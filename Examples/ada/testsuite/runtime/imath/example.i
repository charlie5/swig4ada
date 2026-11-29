/* A binding to Imath, from its own headers: class templates of vectors, boxes and matrices, and what is made of
   them, each with operators, member templates and functions which are worked out by the compiler. */

%module imath

%{
#include <ImathVec.h>
#include <ImathBox.h>
#include <ImathShear.h>
#include <ImathMatrix.h>
#include <ImathQuat.h>
#include <ImathLine.h>
#include <ImathPlane.h>
#include <ImathSphere.h>
#include <ImathColor.h>
#include <ImathEuler.h>
#include <ImathFrustum.h>
%}

%include <ImathConfig.h>
%include <ImathNamespace.h>
%include <ImathPlatform.h>

//  What Imath marks its classes with for the linker, which is of no matter here.
//
#define IMATH_EXPORT
#define IMATH_EXPORT_CONST extern const
#define IMATH_EXPORT_TYPE
#define IMATH_EXPORT_ENUM
#define IMATH_EXPORT_TEMPLATE_TYPE

//  The traits by which Imath takes a vector of another library, and by which it gives a function to the vectors of
//  real numbers alone, are metaprogramming: the first is of no use to Ada, and the second is a parameter of a
//  template, with a default.
//
#undef  IMATH_FOREIGN_VECTOR_INTEROP
#define IMATH_FOREIGN_VECTOR_INTEROP 0
#define IMATH_ENABLE_IF(...) int = 0

//  An operator is a function of the name which is given it here.
//
%rename (plus)      operator+;
%rename (minus)     operator-;
%rename (times)     operator*;
%rename (over)      operator/;
%rename (element)   operator[];

%include <ImathVec.h>
%include <ImathBox.h>
%include <ImathShear.h>
%include <ImathMatrix.h>
%include <ImathQuat.h>
%include <ImathLine.h>
%include <ImathPlane.h>
%include <ImathSphere.h>
%include <ImathColor.h>
%include <ImathEuler.h>
%include <ImathFrustum.h>

//  The instances, each by the name which a typedef of Imath gives it. A box is named there through the typedef of
//  its vector ('typedef Box<V3f> Box3f;'), and here with the vector written out.
//
%template (V2f)        Imath::Vec2<float>;
%template (V3f)        Imath::Vec3<float>;
%template (V4f)        Imath::Vec4<float>;
%template (V3d)        Imath::Vec3<double>;
%template (V2i)        Imath::Vec2<int>;
%template (Box3f)      Imath::Box<Imath::Vec3<float> >;
%template (Box2i)      Imath::Box<Imath::Vec2<int> >;
%template (Shear6f)    Imath::Shear6<float>;
%template (M33f)       Imath::Matrix33<float>;
%template (M44f)       Imath::Matrix44<float>;
%template (Quatf)      Imath::Quat<float>;
%template (Line3f)     Imath::Line3<float>;
%template (Plane3f)    Imath::Plane3<float>;
%template (Sphere3f)   Imath::Sphere3<float>;
%template (Color3f)    Imath::Color3<float>;
%template (Color4f)    Imath::Color4<float>;
%template (Eulerf)     Imath::Euler<float>;
%template (Frustumf)   Imath::Frustum<float>;

//  The functions of a vector which are templates of parameters with defaults ('v.length ()', in C++) are named for
//  the instance which has them. The class is named by its own namespace, of which 'Imath' is another name, and
//  each argument of the template is given, as the core finds the template neither through the other name of the
//  namespace nor with an argument left to its default.
//
%extend IMATH_INTERNAL_NAMESPACE::Vec3<float>
{
   %template (length)       length<float, 0>;
   %template (normalize)    normalize<float, 0>;
   %template (normalized)   normalized<float, 0>;
}
