#include <YoungCAD/Arc.h>
#include "OccConvert.h"

#include <Geom_TrimmedCurve.hxx>
#include <Geom_Circle.hxx>
#include <GC_MakeArcOfCircle.hxx>
#include <gp_Circ.hxx>
#include <gp_Ax2.hxx>
#include <GeomAdaptor_Curve.hxx>
#include <GCPnts_AbscissaPoint.hxx>
#include <GeomAPI_ProjectPointOnCurve.hxx>
#include <gp_Trsf.hxx>
#include <BndLib_Add3dCurve.hxx>
#include <Bnd_Box.hxx>
#include <YoungCAD/BoundBox.h>

#include <cmath>
#include <stdexcept>

namespace youngcad
{

struct Arc::Impl
{
    Handle(Geom_TrimmedCurve) handle;  // trimmed circle

    Handle(Geom_Circle) baseCircle() const
    {
        return Handle(Geom_Circle)::DownCast(handle->BasisCurve());
    }
};

Arc::Arc(const Point& center, const Vector& normal, double radius,
         double startAngle, double endAngle)
    : m_impl(std::make_unique<Impl>())
{
    if (radius <= 0.0)
        throw std::invalid_argument("Arc: radius must be positive");
    gp_Ax2 ax2 = internal::toOccAx2(Plane(center, normal));
    Handle(Geom_Circle) circ = new Geom_Circle(gp_Circ(ax2, radius));
    m_impl->handle = new Geom_TrimmedCurve(circ, startAngle, endAngle);
}

Arc Arc::fromThreePoints(const Point& p1, const Point& mid, const Point& p2)
{
    using namespace internal;
    GC_MakeArcOfCircle maker(toOcc(p1), toOcc(mid), toOcc(p2));
    if (!maker.IsDone())
        throw std::runtime_error("Arc::fromThreePoints: cannot construct arc");
    Handle(Geom_TrimmedCurve) tc = maker.Value();
    Handle(Geom_Circle) circ = Handle(Geom_Circle)::DownCast(tc->BasisCurve());
    return Arc(fromOcc(circ->Circ().Location()),
               fromOcc(circ->Circ().Axis().Direction()),
               circ->Circ().Radius(),
               tc->FirstParameter(), tc->LastParameter());
}

Arc::~Arc() = default;
Arc::Arc(const Arc& o) : m_impl(std::make_unique<Impl>(*o.m_impl)) {}
Arc& Arc::operator=(const Arc& o)
{
    if (this != &o) m_impl = std::make_unique<Impl>(*o.m_impl);
    return *this;
}
Arc::Arc(Arc&&) noexcept = default;
Arc& Arc::operator=(Arc&&) noexcept = default;

Point  Arc::center()     const { return internal::fromOcc(m_impl->baseCircle()->Circ().Location()); }
Vector Arc::normal()     const { return internal::fromOcc(m_impl->baseCircle()->Circ().Axis().Direction()); }
double Arc::radius()     const { return m_impl->baseCircle()->Circ().Radius(); }
double Arc::startAngle() const { return m_impl->handle->FirstParameter(); }
double Arc::endAngle()   const { return m_impl->handle->LastParameter();  }

std::string Arc::typeName() const { return "Arc"; }
std::unique_ptr<IGeometry> Arc::clone() const { return std::make_unique<Arc>(*this); }

double Arc::firstParam() const { return m_impl->handle->FirstParameter(); }
double Arc::lastParam()  const { return m_impl->handle->LastParameter();  }

Point Arc::pointAt(double param) const
{
    return internal::fromOcc(m_impl->handle->Value(param));
}
Vector Arc::tangentAt(double param) const
{
    gp_Pnt pt; gp_Vec v;
    m_impl->handle->D1(param, pt, v);
    return internal::fromOcc(v.Normalized());
}
Vector Arc::normalAt(double param) const
{
    return (center() - pointAt(param)).normalized();
}

double Arc::length() const
{
    GeomAdaptor_Curve adaptor(m_impl->handle, firstParam(), lastParam());
    return GCPnts_AbscissaPoint::Length(adaptor);
}
double Arc::paramAtLength(double len) const
{
    GeomAdaptor_Curve adaptor(m_impl->handle, firstParam(), lastParam());
    GCPnts_AbscissaPoint abs(adaptor, len, firstParam());
    return abs.IsDone() ? abs.Parameter() : firstParam();
}
double Arc::lengthAtParam(double param) const
{
    GeomAdaptor_Curve adaptor(m_impl->handle, firstParam(), param);
    return GCPnts_AbscissaPoint::Length(adaptor);
}

Point Arc::closestPoint(const Point& pt) const
{
    GeomAPI_ProjectPointOnCurve proj(internal::toOcc(pt), m_impl->handle,
                                     firstParam(), lastParam());
    return proj.NbPoints() > 0
         ? internal::fromOcc(proj.NearestPoint())
         : pointAt(firstParam());
}
double Arc::closestParam(const Point& pt) const
{
    GeomAPI_ProjectPointOnCurve proj(internal::toOcc(pt), m_impl->handle,
                                     firstParam(), lastParam());
    return proj.NbPoints() > 0 ? proj.LowerDistanceParameter() : firstParam();
}

std::vector<Point> Arc::intersect(const Curve& /*other*/) const { return {}; }

std::unique_ptr<Curve> Arc::transformed(const Matrix& mat) const
{
    const gp_Trsf trsf = internal::toOcc(mat);
    Handle(Geom_Geometry) g = m_impl->handle->Transformed(trsf);
    Handle(Geom_TrimmedCurve) tc = Handle(Geom_TrimmedCurve)::DownCast(g);
    if (tc.IsNull()) return std::make_unique<Arc>(*this);
    Handle(Geom_Circle) circ = Handle(Geom_Circle)::DownCast(tc->BasisCurve());
    return std::make_unique<Arc>(
        internal::fromOcc(circ->Circ().Location()),
        internal::fromOcc(circ->Circ().Axis().Direction()),
        circ->Circ().Radius(),
        tc->FirstParameter(), tc->LastParameter());
}
std::unique_ptr<Curve> Arc::projected(const Plane& plane) const
{
    return std::make_unique<Arc>(
        plane.projectPoint(center()), plane.normal(),
        radius(), startAngle(), endAngle());
}

// 鈹€鈹€ Advanced editing 鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€
static BoundBox Arc_boundBoxHelper(const Handle(Geom_Curve)& curve, double t0, double t1)
{
    Bnd_Box box;
    GeomAdaptor_Curve adaptor(curve, t0, t1);
    BndLib_Add3dCurve::Add(adaptor, 0.0, box);
    if (box.IsVoid()) return BoundBox();
    double x1,y1,z1,x2,y2,z2;
    box.Get(x1,y1,z1,x2,y2,z2);
    return BoundBox(Point(x1,y1,z1), Point(x2,y2,z2));
}

BoundBox Arc::boundBox() const { return Arc_boundBoxHelper(m_impl->handle, firstParam(), lastParam()); }

std::unique_ptr<Curve> Arc::trim(double t0, double t1) const
{
    return std::make_unique<Arc>(center(), normal(), radius(), t0, t1);
}

std::unique_ptr<Curve> Arc::reversed() const
{
    // Use OCC Reversed() to get a proper reversal without angle arithmetic pitfalls.
    Arc result(*this);
    Handle(Geom_Curve) rev = result.m_impl->handle->Reversed();
    result.m_impl->handle = Handle(Geom_TrimmedCurve)::DownCast(rev);
    return std::make_unique<Arc>(std::move(result));
}

std::unique_ptr<Curve> Arc::offset(double distance,
                                    const Vector& /*refNormal*/) const
{
    const double r = radius() + distance;
    if (r <= 0.0)
        throw std::runtime_error("Arc::offset: offset exceeds radius");
    return std::make_unique<Arc>(center(), normal(), r, startAngle(), endAngle());
}

std::unique_ptr<Curve> Arc::extend(double newParam) const
{
    if (newParam < firstParam())
        return std::make_unique<Arc>(center(), normal(), radius(), newParam, endAngle());
    return std::make_unique<Arc>(center(), normal(), radius(), startAngle(), newParam);
}

std::vector<std::unique_ptr<Curve>> Arc::explode() const
{
    std::vector<std::unique_ptr<Curve>> v;
    v.push_back(std::make_unique<Arc>(*this));
    return v;
}

std::vector<Point> Arc::discretize(int nPoints) const
{
    return internal::occDiscrByCount(m_impl->handle, firstParam(), lastParam(), nPoints);
}
std::vector<Point> Arc::discretize(double maxDeflection) const
{
    return internal::occDiscrByDeflection(m_impl->handle, firstParam(), lastParam(), maxDeflection);
}

} // namespace youngcad



