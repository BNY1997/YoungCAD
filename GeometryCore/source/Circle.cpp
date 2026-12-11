#include <YoungCAD/Circle.h>
#include <YoungCAD/Arc.h>
#include "OccConvert.h"

#include <Geom_Circle.hxx>
#include <gp_Circ.hxx>
#include <gp_Ax2.hxx>
#include <GeomAdaptor_Curve.hxx>
#include <GCPnts_AbscissaPoint.hxx>
#include <GeomAPI_ProjectPointOnCurve.hxx>
#include <GeomLProp_CLProps.hxx>
#include <gp_Trsf.hxx>
#include <BndLib_Add3dCurve.hxx>
#include <Bnd_Box.hxx>
#include <YoungCAD/BoundBox.h>

#include <cmath>
#include <stdexcept>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

namespace youngcad
{

struct Circle::Impl
{
    Handle(Geom_Circle) handle;
};

Circle::Circle(const Point& center, const Vector& normal, double radius)
    : m_impl(std::make_unique<Impl>())
{
    if (radius <= 0.0)
        throw std::invalid_argument("Circle: radius must be positive");
    m_impl->handle = new Geom_Circle(
        gp_Circ(internal::toOccAx2(Plane(center, normal)), radius));
}

Circle::~Circle() = default;
Circle::Circle(const Circle& o) : m_impl(std::make_unique<Impl>(*o.m_impl)) {}
Circle& Circle::operator=(const Circle& o)
{
    if (this != &o) m_impl = std::make_unique<Impl>(*o.m_impl);
    return *this;
}
Circle::Circle(Circle&&) noexcept = default;
Circle& Circle::operator=(Circle&&) noexcept = default;

Point  Circle::center() const { return internal::fromOcc(m_impl->handle->Circ().Location()); }
Vector Circle::normal() const { return internal::fromOcc(m_impl->handle->Circ().Axis().Direction()); }
double Circle::radius() const { return m_impl->handle->Circ().Radius(); }

std::string Circle::typeName() const { return "Circle"; }
std::unique_ptr<IGeometry> Circle::clone() const { return std::make_unique<Circle>(*this); }

double Circle::firstParam() const { return 0.0; }
double Circle::lastParam()  const { return 2.0 * M_PI; }

Point Circle::pointAt(double param) const
{
    return internal::fromOcc(m_impl->handle->Value(param));
}
Vector Circle::tangentAt(double param) const
{
    gp_Pnt pt; gp_Vec v;
    m_impl->handle->D1(param, pt, v);
    return internal::fromOcc(v.Normalized());
}
Vector Circle::normalAt(double param) const
{
    // Principal normal for a circle points from the curve toward the center.
    return (center() - pointAt(param)).normalized();
}

double Circle::length() const
{
    GeomAdaptor_Curve adaptor(m_impl->handle, firstParam(), lastParam());
    return GCPnts_AbscissaPoint::Length(adaptor);
}
double Circle::paramAtLength(double len) const
{
    GeomAdaptor_Curve adaptor(m_impl->handle, firstParam(), lastParam());
    GCPnts_AbscissaPoint abs(adaptor, len, firstParam());
    return abs.IsDone() ? abs.Parameter() : firstParam();
}
double Circle::lengthAtParam(double param) const
{
    GeomAdaptor_Curve adaptor(m_impl->handle, firstParam(), param);
    return GCPnts_AbscissaPoint::Length(adaptor);
}

Point Circle::closestPoint(const Point& pt) const
{
    GeomAPI_ProjectPointOnCurve proj(internal::toOcc(pt), m_impl->handle,
                                     firstParam(), lastParam());
    return proj.NbPoints() > 0
         ? internal::fromOcc(proj.NearestPoint())
         : pointAt(firstParam());
}
double Circle::closestParam(const Point& pt) const
{
    GeomAPI_ProjectPointOnCurve proj(internal::toOcc(pt), m_impl->handle,
                                     firstParam(), lastParam());
    return proj.NbPoints() > 0 ? proj.LowerDistanceParameter() : firstParam();
}

std::vector<Point> Circle::intersect(const Curve& /*other*/) const
{
    return {};  // extend as needed
}

std::unique_ptr<Curve> Circle::transformed(const Matrix& mat) const
{
    const gp_Trsf trsf = internal::toOcc(mat);
    Handle(Geom_Geometry) g = m_impl->handle->Transformed(trsf);
    Handle(Geom_Circle) c = Handle(Geom_Circle)::DownCast(g);
    if (c.IsNull()) return std::make_unique<Circle>(*this);
    return std::make_unique<Circle>(
        internal::fromOcc(c->Circ().Location()),
        internal::fromOcc(c->Circ().Axis().Direction()),
        c->Circ().Radius());
}
std::unique_ptr<Curve> Circle::projected(const Plane& plane) const
{
    // Orthographic projection: project center onto plane, keep radius.
    return std::make_unique<Circle>(
        plane.projectPoint(center()), plane.normal(), radius());
}

// 鈹€鈹€ Advanced editing 鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€
static BoundBox Circle_boundBoxHelper(const Handle(Geom_Curve)& curve, double t0, double t1)
{
    Bnd_Box box;
    GeomAdaptor_Curve adaptor(curve, t0, t1);
    BndLib_Add3dCurve::Add(adaptor, 0.0, box);
    if (box.IsVoid()) return BoundBox();
    double x1,y1,z1,x2,y2,z2;
    box.Get(x1,y1,z1,x2,y2,z2);
    return BoundBox(Point(x1,y1,z1), Point(x2,y2,z2));
}

BoundBox Circle::boundBox() const { return Circle_boundBoxHelper(m_impl->handle, firstParam(), lastParam()); }

std::unique_ptr<Curve> Circle::trim(double t0, double t1) const
{
    return std::make_unique<Arc>(center(), normal(), radius(), t0, t1);
}

std::unique_ptr<Curve> Circle::reversed() const
{
    // Reverse by flipping the normal (reverses winding, same geometry).
    return std::make_unique<Circle>(center(), -normal(), radius());
}

std::unique_ptr<Curve> Circle::offset(double distance,
                                       const Vector& /*refNormal*/) const
{
    const double r = radius() + distance;
    if (r <= 0.0)
        throw std::runtime_error("Circle::offset: offset exceeds radius");
    return std::make_unique<Circle>(center(), normal(), r);
}

std::unique_ptr<Curve> Circle::extend(double /*newParam*/) const
{
    // A full circle has no bounds to extend.
    return std::make_unique<Circle>(*this);
}

std::vector<std::unique_ptr<Curve>> Circle::explode() const
{
    std::vector<std::unique_ptr<Curve>> v;
    v.push_back(std::make_unique<Circle>(*this));
    return v;
}

std::vector<Point> Circle::discretize(int nPoints) const
{
    return internal::occDiscrByCount(m_impl->handle, firstParam(), lastParam(), nPoints);
}
std::vector<Point> Circle::discretize(double maxDeflection) const
{
    return internal::occDiscrByDeflection(m_impl->handle, firstParam(), lastParam(), maxDeflection);
}

} // namespace youngcad



