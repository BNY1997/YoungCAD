#pragma once
// OccConvert.h -- internal helpers: youngcad <-> OCC type conversion.
// Do NOT include this header from any public header under include/YoungCAD/.

#include <gp_Pnt.hxx>
#include <gp_Vec.hxx>
#include <gp_Dir.hxx>
#include <gp_Pln.hxx>
#include <gp_Ax2.hxx>
#include <gp_Trsf.hxx>
#include <Geom_Curve.hxx>
#include <GeomAdaptor_Curve.hxx>
#include <GCPnts_UniformAbscissa.hxx>
#include <GCPnts_QuasiUniformDeflection.hxx>

#include <YoungCAD/Point.h>
#include <YoungCAD/Vector.h>
#include <YoungCAD/Plane.h>
#include <YoungCAD/Matrix.h>

#include <vector>
#include <algorithm>

namespace youngcad { namespace internal {

// ---- youngcad -> OCC -------------------------------------------------------
inline gp_Pnt toOcc(const Point& p) noexcept
{
    return gp_Pnt(p.x(), p.y(), p.z());
}
inline gp_Vec toOcc(const Vector& v) noexcept
{
    return gp_Vec(v.x(), v.y(), v.z());
}
inline gp_Dir toOccDir(const Vector& v) noexcept
{
    const double m = v.magnitude();
    if (m < 1e-15) return gp::DX();
    return gp_Dir(v.x()/m, v.y()/m, v.z()/m);
}
inline gp_Ax2 toOccAx2(const Plane& pl) noexcept
{
    return gp_Ax2(toOcc(pl.origin()), toOccDir(pl.normal()), toOccDir(pl.xAxis()));
}
inline gp_Pln toOccPln(const Plane& pl) noexcept
{
    return gp_Pln(toOcc(pl.origin()), toOccDir(pl.normal()));
}
inline gp_Trsf toOcc(const Matrix& m) noexcept
{
    gp_Trsf t;
    t.SetValues(
        m.element(0,0), m.element(0,1), m.element(0,2), m.element(0,3),
        m.element(1,0), m.element(1,1), m.element(1,2), m.element(1,3),
        m.element(2,0), m.element(2,1), m.element(2,2), m.element(2,3));
    return t;
}

// ---- OCC -> youngcad -------------------------------------------------------
inline Point  fromOcc(const gp_Pnt& p) noexcept { return Point(p.X(), p.Y(), p.Z()); }
inline Vector fromOcc(const gp_Vec& v) noexcept { return Vector(v.X(), v.Y(), v.Z()); }
inline Vector fromOcc(const gp_Dir& d) noexcept { return Vector(d.X(), d.Y(), d.Z()); }

// ---- Shared discretize helpers (avoid duplication across *Impl files) ------

// Sample exactly nPoints points at equal arc-length spacing.
inline std::vector<Point> occDiscrByCount(
    const Handle(Geom_Curve)& curve, double t0, double t1, int nPoints)
{
    if (nPoints < 2) nPoints = 2;
    GeomAdaptor_Curve adaptor(curve, t0, t1);
    GCPnts_UniformAbscissa sampler(adaptor, nPoints);
    std::vector<Point> result;
    if (sampler.IsDone()) {
        result.reserve(static_cast<size_t>(sampler.NbPoints()));
        for (int i = 1; i <= sampler.NbPoints(); ++i)
            result.push_back(fromOcc(curve->Value(sampler.Parameter(i))));
    }
    return result;
}

// Sample points so the chord-height deviation <= maxDeflection.
inline std::vector<Point> occDiscrByDeflection(
    const Handle(Geom_Curve)& curve, double t0, double t1, double maxDeflection)
{
    GeomAdaptor_Curve adaptor(curve, t0, t1);
    GCPnts_QuasiUniformDeflection sampler(adaptor, maxDeflection);
    std::vector<Point> result;
    if (sampler.IsDone()) {
        result.reserve(static_cast<size_t>(sampler.NbPoints()));
        for (int i = 1; i <= sampler.NbPoints(); ++i)
            result.push_back(fromOcc(sampler.Value(i)));
    }
    return result;
}

} } // youngcad::internal
