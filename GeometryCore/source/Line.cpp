#include <YoungCAD/Line.h>
#include "OccConvert.h"

#include <Geom_Line.hxx>
#include <gp_Lin.hxx>
#include <GeomAdaptor_Curve.hxx>
#include <GeomAPI_ProjectPointOnCurve.hxx>
#include <GeomAPI_ExtremaCurveCurve.hxx>
#include <gp_Trsf.hxx>
#include <BndLib_Add3dCurve.hxx>
#include <Bnd_Box.hxx>
#include <YoungCAD/BoundBox.h>

#include <algorithm>
#include <cmath>
#include <stdexcept>

namespace youngcad
{

// 鈹€鈹€ Impl 鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€
struct Line::Impl
{
    Handle(Geom_Line) handle;
    double p0 = 0.0;
    double p1 = 1.0;
};

// 鈹€鈹€ Constructors 鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€
Line::Line(const Point& start, const Point& end)
    : m_impl(std::make_unique<Impl>())
{
    using namespace internal;
    const gp_Pnt s = toOcc(start), e = toOcc(end);
    const double len = s.Distance(e);
    if (len < 1e-15)
        throw std::invalid_argument("Line: start and end points are coincident");
    m_impl->handle = new Geom_Line(gp_Lin(s, gp_Dir(gp_Vec(s, e))));
    m_impl->p0 = 0.0;
    m_impl->p1 = len;
}

Line::Line(const Point& origin, const Vector& direction, double length)
    : Line(origin, origin + direction.normalized() * length) {}

Line::~Line() = default;

Line::Line(const Line& o) : m_impl(std::make_unique<Impl>(*o.m_impl)) {}
Line& Line::operator=(const Line& o)
{
    if (this != &o) m_impl = std::make_unique<Impl>(*o.m_impl);
    return *this;
}
Line::Line(Line&&) noexcept = default;
Line& Line::operator=(Line&&) noexcept = default;

// 鈹€鈹€ Accessors 鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€
Point  Line::startPoint() const { return internal::fromOcc(m_impl->handle->Value(m_impl->p0)); }
Point  Line::endPoint()   const { return internal::fromOcc(m_impl->handle->Value(m_impl->p1)); }
Vector Line::direction()  const { return internal::fromOcc(m_impl->handle->Lin().Direction()); }

// 鈹€鈹€ IGeometry 鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€
std::string Line::typeName() const { return "Line"; }
std::unique_ptr<IGeometry> Line::clone() const { return std::make_unique<Line>(*this); }

// 鈹€鈹€ Curve: parameter range 鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€
double Line::firstParam() const { return m_impl->p0; }
double Line::lastParam()  const { return m_impl->p1; }

// 鈹€鈹€ Curve: evaluation 鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€
Point Line::pointAt(double param) const
{
    return internal::fromOcc(m_impl->handle->Value(param));
}
Vector Line::tangentAt(double /*param*/) const
{
    return internal::fromOcc(m_impl->handle->Lin().Direction());
}
Vector Line::normalAt(double /*param*/) const
{
    // No curvature: return an arbitrary perpendicular to the direction.
    const Vector d = direction();
    const Vector ref = (std::abs(d.x()) < 0.9) ? Vector(1,0,0) : Vector(0,1,0);
    return d.cross(ref).normalized();
}

// 鈹€鈹€ Curve: arc-length 鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€
double Line::length() const { return m_impl->p1 - m_impl->p0; }

double Line::paramAtLength(double len) const
{
    return std::clamp(m_impl->p0 + len, m_impl->p0, m_impl->p1);
}
double Line::lengthAtParam(double param) const
{
    return std::clamp(param, m_impl->p0, m_impl->p1) - m_impl->p0;
}

// 鈹€鈹€ Curve: projection 鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€
Point Line::closestPoint(const Point& pt) const
{
    GeomAPI_ProjectPointOnCurve proj(internal::toOcc(pt), m_impl->handle,
                                     m_impl->p0, m_impl->p1);
    if (proj.NbPoints() > 0) return internal::fromOcc(proj.NearestPoint());
    // Fallback: nearest endpoint
    const gp_Pnt q = internal::toOcc(pt);
    const gp_Pnt s = m_impl->handle->Value(m_impl->p0);
    const gp_Pnt e = m_impl->handle->Value(m_impl->p1);
    return internal::fromOcc(q.Distance(s) <= q.Distance(e) ? s : e);
}
double Line::closestParam(const Point& pt) const
{
    GeomAPI_ProjectPointOnCurve proj(internal::toOcc(pt), m_impl->handle,
                                     m_impl->p0, m_impl->p1);
    if (proj.NbPoints() > 0)
        return std::clamp(proj.LowerDistanceParameter(), m_impl->p0, m_impl->p1);
    return m_impl->p0;
}

// 鈹€鈹€ Curve: intersection 鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€
std::vector<Point> Line::intersect(const Curve& other) const
{
    std::vector<Point> result;
    const Line* otherLine = dynamic_cast<const Line*>(&other);
    if (!otherLine) return result;

    GeomAPI_ExtremaCurveCurve extrema(
        m_impl->handle,         otherLine->m_impl->handle,
        m_impl->p0,             m_impl->p1,
        otherLine->m_impl->p0, otherLine->m_impl->p1);
    for (int i = 1; i <= extrema.NbExtrema(); ++i) {
        if (extrema.Distance(i) < 1e-6) {
            gp_Pnt p1, p2;
            extrema.Points(i, p1, p2);
            result.push_back(internal::fromOcc(p1));
        }
    }
    return result;
}

// 鈹€鈹€ Curve: transformations 鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€
std::unique_ptr<Curve> Line::transformed(const Matrix& mat) const
{
    const gp_Trsf trsf = internal::toOcc(mat);
    const Point s = internal::fromOcc(m_impl->handle->Value(m_impl->p0).Transformed(trsf));
    const Point e = internal::fromOcc(m_impl->handle->Value(m_impl->p1).Transformed(trsf));
    return std::make_unique<Line>(s, e);
}
std::unique_ptr<Curve> Line::projected(const Plane& plane) const
{
    const Point s = plane.projectPoint(startPoint());
    const Point e = plane.projectPoint(endPoint());
    if (s.isEqual(e, 1e-9))
        throw std::runtime_error("Line::projected: projection degenerates to a point");
    return std::make_unique<Line>(s, e);
}

// 鈹€鈹€ Advanced editing 鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€鈹€
BoundBox Line::boundBox() const
{
    return BoundBox(
        Point(std::min(startPoint().x(), endPoint().x()),
              std::min(startPoint().y(), endPoint().y()),
              std::min(startPoint().z(), endPoint().z())),
        Point(std::max(startPoint().x(), endPoint().x()),
              std::max(startPoint().y(), endPoint().y()),
              std::max(startPoint().z(), endPoint().z())));
}

std::unique_ptr<Curve> Line::trim(double t0, double t1) const
{
    return std::make_unique<Line>(pointAt(t0), pointAt(t1));
}

std::unique_ptr<Curve> Line::reversed() const
{
    return std::make_unique<Line>(endPoint(), startPoint());
}

std::unique_ptr<Curve> Line::offset(double distance, const Vector& refNormal) const
{
    // Offset direction: refNormal x tangent (in-plane perpendicular).
    const Vector offsetDir = refNormal.cross(direction()).normalized();
    return std::make_unique<Line>(
        startPoint() + offsetDir * distance,
        endPoint()   + offsetDir * distance);
}

std::unique_ptr<Curve> Line::extend(double newParam) const
{
    if (newParam < m_impl->p0)
        return std::make_unique<Line>(pointAt(newParam), endPoint());
    return std::make_unique<Line>(startPoint(), pointAt(newParam));
}

std::vector<std::unique_ptr<Curve>> Line::explode() const
{
    std::vector<std::unique_ptr<Curve>> v;
    v.push_back(std::make_unique<Line>(*this));
    return v;
}

std::vector<Point> Line::discretize(int nPoints) const
{
    if (nPoints < 2) nPoints = 2;
    std::vector<Point> result;
    result.reserve(static_cast<size_t>(nPoints));
    const double step = length() / (nPoints - 1);
    for (int i = 0; i < nPoints; ++i)
        result.push_back(pointAt(std::min(i * step, m_impl->p1)));
    return result;
}

std::vector<Point> Line::discretize(double /*maxDeflection*/) const
{
    // A straight line has zero chord height; just return the two endpoints.
    return { startPoint(), endPoint() };
}

} // namespace youngcad



