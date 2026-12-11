#pragma once

#include <memory>
#include <vector>
#include "Curve.h"

namespace youngcad
{
    // B-spline curve (wraps OCC Geom_BSplineCurve).
    class Spline : public Curve
    {
    public:
        /// Interpolating B-spline through the given points.
        static Spline throughPoints(const std::vector<Point>& pts, int degree = 3);

        /// Explicit construction: control poles, knots, multiplicities, degree.
        Spline(const std::vector<Point>&  poles,
               const std::vector<double>& knots,
               const std::vector<int>&    multiplicities,
               int degree,
               const std::vector<double>& weights = {});

        ~Spline() override;
        Spline(const Spline&);
        Spline& operator=(const Spline&);
        Spline(Spline&&) noexcept;
        Spline& operator=(Spline&&) noexcept;

        int   degree()    const;
        int   nbPoles()   const;
        Point pole(int i) const;  // 0-based

        // IGeometry
        std::string typeName() const override;
        std::unique_ptr<IGeometry> clone() const override;

        // Curve
        double firstParam() const override;
        double lastParam()  const override;
        Point  pointAt(double param)   const override;
        Vector tangentAt(double param) const override;
        Vector normalAt(double param)  const override;
        double length()                        const override;
        double paramAtLength(double len)       const override;
        double lengthAtParam(double param)     const override;
        Point  closestPoint(const Point& pt)   const override;
        double closestParam(const Point& pt)   const override;
        std::vector<Point> intersect(const Curve& other) const override;
        std::unique_ptr<Curve> transformed(const Matrix& mat) const override;
        std::unique_ptr<Curve> projected(const Plane& plane)  const override;

        BoundBox boundBox() const override;
        std::unique_ptr<Curve> trim(double t0, double t1)         const override;
        std::unique_ptr<Curve> reversed()                          const override;
        std::unique_ptr<Curve> offset(double distance,
                                       const Vector& refNormal)   const override;
        std::unique_ptr<Curve> extend(double newParam)             const override;
        std::vector<std::unique_ptr<Curve>> explode()              const override;
        std::vector<Point> discretize(int nPoints)                 const override;
        std::vector<Point> discretize(double maxDeflection)        const override;
    private:
        struct Impl;
        std::unique_ptr<Impl> m_impl;
        Spline();
    };
}


