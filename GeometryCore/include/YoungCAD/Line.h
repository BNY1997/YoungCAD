#pragma once

#include <memory>
#include <vector>
#include "Curve.h"

namespace youngcad
{
    // Bounded line segment from start to end.
    // Parameter: arc-length from start [0, length].
    class Line : public Curve
    {
    public:
        Line(const Point& start, const Point& end);
        Line(const Point& origin, const Vector& direction, double length);
        ~Line() override;
        Line(const Line&);
        Line& operator=(const Line&);
        Line(Line&&) noexcept;
        Line& operator=(Line&&) noexcept;

        Point  startPoint() const;
        Point  endPoint()   const;
        Vector direction()  const;  // unit vector start→end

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
    };
}


