#include <YoungCAD/Spline.h>
#include "OccConvert.h"

#include <Geom_BSplineCurve.hxx>
#include <Geom_OffsetCurve.hxx>
#include <GeomAPI_PointsToBSpline.hxx>
#include <TColgp_Array1OfPnt.hxx>
#include <TColStd_Array1OfReal.hxx>
#include <TColStd_Array1OfInteger.hxx>
#include <GeomAdaptor_Curve.hxx>
#include <GCPnts_AbscissaPoint.hxx>
#include <GeomAPI_ProjectPointOnCurve.hxx>
#include <GeomLProp_CLProps.hxx>
#include <gp_Trsf.hxx>
#include <BndLib_Add3dCurve.hxx>
#include <Bnd_Box.hxx>
#include <YoungCAD/BoundBox.h>

#include <stdexcept>
#include <cmath>

namespace youngcad
{

struct Spline::Impl
{
    Handle(Geom_BSplineCurve) handle;
};

// 鈹€鈹€ Private default ctor (used by factory) 鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€
Spline::Spline() : m_impl(std::make_unique<Impl>()) {}

// 鈹€鈹€ Factory: interpolate through points 鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€
Spline Spline::throughPoints(const std::vector<Point>& pts, int degree)
{
    if (pts.size() < 2)
        throw std::invalid_argument("Spline::throughPoints: need at least 2 points");
    TColgp_Array1OfPnt occ(1, static_cast<int>(pts.size()));
    for (int i = 0; i < static_cast<int>(pts.size()); ++i)
        occ.SetValue(i + 1, internal::toOcc(pts[i]));

    GeomAPI_PointsToBSpline builder(occ, degree, degree, GeomAbs_C2, 1e-3);
    if (!builder.IsDone())
        throw std::runtime_error("Spline::throughPoints: interpolation failed");
    Spline s;
    s.m_impl->handle = builder.Curve();
    return s;
}

// 鈹€鈹€ Explicit construction 鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€
Spline::Spline(const std::vector<Point>&  poles,
               const std::vector<double>& knots,
               const std::vector<int>&    mults,
               int degree,
               const std::vector<double>& weights)
    : m_impl(std::make_unique<Impl>())
{
    const int n = static_cast<int>(poles.size());
    TColgp_Array1OfPnt    occPoles(1, n);
    TColStd_Array1OfReal  occKnots(1, static_cast<int>(knots.size()));
    TColStd_Array1OfInteger occMults(1, static_cast<int>(mults.size()));

    for (int i = 0; i < n; ++i)
        occPoles.SetValue(i+1, internal::toOcc(poles[i]));
    for (int i = 0; i < static_cast<int>(knots.size()); ++i)
        occKnots.SetValue(i+1, knots[i]);
    for (int i = 0; i < static_cast<int>(mults.size()); ++i)
        occMults.SetValue(i+1, mults[i]);

    if (weights.empty()) {
        m_impl->handle = new Geom_BSplineCurve(occPoles, occKnots, occMults, degree);
    } else {
        TColStd_Array1OfReal occW(1, n);
        for (int i = 0; i < n; ++i) occW.SetValue(i+1, weights[i]);
        m_impl->handle = new Geom_BSplineCurve(occPoles, occW, occKnots, occMults, degree);
    }
}

Spline::~Spline() = default;
Spline::Spline(const Spline& o) : m_impl(std::make_unique<Impl>(*o.m_impl)) {}
Spline& Spline::operator=(const Spline& o)
{
    if (this != &o) m_impl = std::make_unique<Impl>(*o.m_impl);
    return *this;
}
Spline::Spline(Spline&&) noexcept = default;
Spline& Spline::operator=(Spline&&) noexcept = default;

int   Spline::degree()    const { return m_impl->handle->Degree(); }
int   Spline::nbPoles()   const { return m_impl->handle->NbPoles(); }
Point Spline::pole(int i) const { return internal::fromOcc(m_impl->handle->Pole(i + 1)); }

std::string Spline::typeName() const { return "Spline"; }
std::unique_ptr<IGeometry> Spline::clone() const { return std::make_unique<Spline>(*this); }

double Spline::firstParam() const { return m_impl->handle->FirstParameter(); }
double Spline::lastParam()  const { return m_impl->handle->LastParameter();  }

Point Spline::pointAt(double param) const
{
    return internal::fromOcc(m_impl->handle->Value(param));
}
Vector Spline::tangentAt(double param) const
{
    gp_Pnt pt; gp_Vec v;
    m_impl->handle->D1(param, pt, v);
    return internal::fromOcc(v.Normalized());
}
Vector Spline::normalAt(double param) const
{
    GeomLProp_CLProps props(m_impl->handle, 2, 1e-9);
    props.SetParameter(param);
    if (props.IsTangentDefined()) {
        gp_Dir n;
        props.Normal(n);
        return internal::fromOcc(n);
    }
    // Fallback for straight segments: arbitrary perpendicular.
    const Vector t = tangentAt(param);
    const Vector ref = (std::abs(t.x()) < 0.9) ? Vector(1,0,0) : Vector(0,1,0);
    return t.cross(ref).normalized();
}

double Spline::length() const
{
    GeomAdaptor_Curve adaptor(m_impl->handle, firstParam(), lastParam());
    return GCPnts_AbscissaPoint::Length(adaptor);
}
double Spline::paramAtLength(double len) const
{
    GeomAdaptor_Curve adaptor(m_impl->handle, firstParam(), lastParam());
    GCPnts_AbscissaPoint abs(adaptor, len, firstParam());
    return abs.IsDone() ? abs.Parameter() : firstParam();
}
double Spline::lengthAtParam(double param) const
{
    GeomAdaptor_Curve adaptor(m_impl->handle, firstParam(), param);
    return GCPnts_AbscissaPoint::Length(adaptor);
}

Point Spline::closestPoint(const Point& pt) const
{
    GeomAPI_ProjectPointOnCurve proj(internal::toOcc(pt), m_impl->handle,
                                     firstParam(), lastParam());
    return proj.NbPoints() > 0
         ? internal::fromOcc(proj.NearestPoint())
         : pointAt(firstParam());
}
double Spline::closestParam(const Point& pt) const
{
    GeomAPI_ProjectPointOnCurve proj(internal::toOcc(pt), m_impl->handle,
                                     firstParam(), lastParam());
    return proj.NbPoints() > 0 ? proj.LowerDistanceParameter() : firstParam();
}

std::vector<Point> Spline::intersect(const Curve& /*other*/) const { return {}; }

std::unique_ptr<Curve> Spline::transformed(const Matrix& mat) const
{
    const gp_Trsf trsf = internal::toOcc(mat);
    Handle(Geom_Geometry) g = m_impl->handle->Transformed(trsf);
    Handle(Geom_BSplineCurve) bs = Handle(Geom_BSplineCurve)::DownCast(g);
    if (bs.IsNull()) return std::make_unique<Spline>(*this);
    Spline result;
    result.m_impl->handle = bs;
    return std::make_unique<Spline>(result);
}
std::unique_ptr<Curve> Spline::projected(const Plane& plane) const
{
    // Project each pole onto the plane then rebuild.
    std::vector<Point> projPoles;
    projPoles.reserve(static_cast<size_t>(nbPoles()));
    for (int i = 0; i < nbPoles(); ++i)
        projPoles.push_back(plane.projectPoint(pole(i)));

    // Rebuild with same knot structure.
    std::vector<double> knots(static_cast<size_t>(m_impl->handle->NbKnots()));
    std::vector<int>    mults(knots.size());
    for (int i = 0; i < static_cast<int>(knots.size()); ++i) {
        knots[static_cast<size_t>(i)] = m_impl->handle->Knot(i + 1);
        mults[static_cast<size_t>(i)] = m_impl->handle->Multiplicity(i + 1);
    }
    return std::make_unique<Spline>(projPoles, knots, mults, degree());
}

// 鈹€鈹€ Advanced editing 鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€
static BoundBox Spline_boundBoxHelper(const Handle(Geom_Curve)& curve, double t0, double t1)
{
    Bnd_Box box;
    GeomAdaptor_Curve adaptor(curve, t0, t1);
    BndLib_Add3dCurve::Add(adaptor, 0.0, box);
    if (box.IsVoid()) return BoundBox();
    double x1,y1,z1,x2,y2,z2;
    box.Get(x1,y1,z1,x2,y2,z2);
    return BoundBox(Point(x1,y1,z1), Point(x2,y2,z2));
}

BoundBox Spline::boundBox() const { return Spline_boundBoxHelper(m_impl->handle, firstParam(), lastParam()); }

std::unique_ptr<Curve> Spline::trim(double t0, double t1) const
{
    Spline result;
    // Deep copy the handle before Segment() which modifies the curve in-place.
    result.m_impl->handle =
        Handle(Geom_BSplineCurve)::DownCast(m_impl->handle->Copy());
    result.m_impl->handle->Segment(t0, t1);
    return std::make_unique<Spline>(std::move(result));
}

std::unique_ptr<Curve> Spline::reversed() const
{
    Spline result;
    result.m_impl->handle =
        Handle(Geom_BSplineCurve)::DownCast(m_impl->handle->Copy());
    result.m_impl->handle->Reverse();
    return std::make_unique<Spline>(std::move(result));
}

std::unique_ptr<Curve> Spline::offset(double distance,
                                       const Vector& refNormal) const
{
    Handle(Geom_OffsetCurve) offCurve =
        new Geom_OffsetCurve(m_impl->handle, distance,
                             internal::toOccDir(refNormal));
    // Convert the offset curve back to a BSpline approximation.
    GeomAPI_PointsToBSpline builder;
    // Sample the offset curve and re-fit.
    const int n = 32;
    TColgp_Array1OfPnt pts(1, n);
    for (int i = 0; i < n; ++i) {
        const double t = firstParam() +
            (lastParam() - firstParam()) * i / (n - 1);
        pts.SetValue(i + 1, offCurve->Value(t));
    }
    builder.Init(pts, degree(), degree(), GeomAbs_C2, 1e-3);
    if (!builder.IsDone())
        throw std::runtime_error("Spline::offset: re-approximation failed");
    Spline result;
    result.m_impl->handle = builder.Curve();
    return std::make_unique<Spline>(std::move(result));
}

std::unique_ptr<Curve> Spline::extend(double newParam) const
{
    // Use OCC to extend/trim one bound.
    Spline result(*this);
    if (newParam < firstParam())
        result.m_impl->handle->Segment(newParam, lastParam());
    else
        result.m_impl->handle->Segment(firstParam(), newParam);
    return std::make_unique<Spline>(std::move(result));
}

std::vector<std::unique_ptr<Curve>> Spline::explode() const
{
    std::vector<std::unique_ptr<Curve>> v;
    v.push_back(std::make_unique<Spline>(*this));
    return v;
}

std::vector<Point> Spline::discretize(int nPoints) const
{
    return internal::occDiscrByCount(m_impl->handle, firstParam(), lastParam(), nPoints);
}
std::vector<Point> Spline::discretize(double maxDeflection) const
{
    return internal::occDiscrByDeflection(m_impl->handle, firstParam(), lastParam(), maxDeflection);
}

} // namespace youngcad



