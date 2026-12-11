#pragma once

#include <memory>
#include <vector>
#include <utility>

#include "GeometryObject.h"
#include "Point.h"
#include "Vector.h"
#include "Plane.h"
#include "Matrix.h"
#include "BoundBox.h"

namespace youngcad
{
    // Abstract interface for all parametric curves.
    //
    // Parameter conventions per type:
    //   Line     -> arc-length from start  [0, length]
    //   Circle   -> angle in radians       [0, 2pi]
    //   Arc      -> angle in radians       [startAngle, endAngle]
    //   Spline   -> OCC native knot span
    //   Polyline -> arc-length from start  [0, totalLength]
    class Curve : public IGeometry
    {
    public:
        ~Curve() override = default;

        // ---- Parameter range -------------------------------------------------
        virtual double firstParam() const = 0;
        virtual double lastParam()  const = 0;

        // ---- Evaluation at parameter -----------------------------------------
        virtual Point  pointAt(double param)   const = 0;
        virtual Vector tangentAt(double param) const = 0;
        virtual Vector normalAt(double param)  const = 0;

        // ---- Arc-length operations -------------------------------------------
        virtual double length()                    const = 0;
        virtual double paramAtLength(double len)   const = 0;
        virtual double lengthAtParam(double param) const = 0;

        // ---- Closest-point projection ----------------------------------------
        virtual Point  closestPoint(const Point& pt) const = 0;
        virtual double closestParam(const Point& pt) const = 0;

        // ---- Intersection ----------------------------------------------------
        virtual std::vector<Point> intersect(const Curve& other) const = 0;

        // ---- Rigid-body / geometric transformations --------------------------
        virtual std::unique_ptr<Curve> transformed(const Matrix& mat) const = 0;
        virtual std::unique_ptr<Curve> projected(const Plane& plane)  const = 0;

        // =====================================================================
        // Advanced editing  (pure virtual -- each type must implement)
        // =====================================================================

        // Trim to [t0, t1]; values must lie within [firstParam(), lastParam()].
        virtual std::unique_ptr<Curve> trim(double t0, double t1) const = 0;

        // Return a copy with reversed parameterisation.
        virtual std::unique_ptr<Curve> reversed() const = 0;

        // Offset by signed distance within the plane whose normal is refNormal.
        // The offset direction at each point is: refNormal x tangent (normalised).
        virtual std::unique_ptr<Curve> offset(double distance,
                                               const Vector& refNormal) const = 0;

        // Extend one bound:  newParam < firstParam() extends the start,
        //                    newParam > lastParam()  extends the end.
        virtual std::unique_ptr<Curve> extend(double newParam) const = 0;

        // Decompose into primitive sub-curves (e.g. a compound wire -> segments).
        // Simple types return a one-element vector containing a clone.
        virtual std::vector<std::unique_ptr<Curve>> explode() const = 0;

        // ---- Bounding box -------------------------------------------------------
        virtual BoundBox boundBox() const = 0;

        // =====================================================================
        // Convenience methods -- default implementations in Curve.cpp.
        // Subclasses may override for efficiency.
        // =====================================================================

        // Split at t: returns { trim(firstParam,t), trim(t,lastParam) }.
        virtual std::pair<std::unique_ptr<Curve>, std::unique_ptr<Curve>>
            split(double t) const;

        // Split at N parameters (sorted internally); returns N+1 segments.
        virtual std::vector<std::unique_ptr<Curve>>
            multiSplit(std::vector<double> params) const;

        // Sample nPoints points at equal arc-length spacing (includes endpoints).
        // nPoints must be >= 2.
        virtual std::vector<Point> discretize(int nPoints) const;

        // Adaptively sample so chord-height error <= maxDeflection.
        // Uses recursive midpoint subdivision capped at depth 20.
        virtual std::vector<Point> discretize(double maxDeflection) const;
    };
}

