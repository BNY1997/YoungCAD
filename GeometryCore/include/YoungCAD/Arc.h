#pragma once

#include <memory>
#include <vector>
#include "Curve.h"

namespace youngcad
{
    // Arc of a circle.
    // Parameter: angle in radians [startAngle, endAngle].
    class Arc : public Curve
    {
    public:
        Arc(const Point& center, const Vector& normal, double radius,
            double startAngle, double endAngle);
        static Arc fromThreePoints(const Point& p1,
                                   const Point& mid,
                                   const Point& p2);
        ~Arc() override;
        Arc(const Arc&);
        Arc& operator=(const Arc&);
        Arc(Arc&&) noexcept;
        Arc& operator=(Arc&&) noexcept;

        Point  center()     const;
        Vector normal()     const;
        double radius()     const;
        double startAngle() const;
        double endAngle()   const;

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


