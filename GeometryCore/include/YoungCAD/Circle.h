#pragma once

#include <memory>
#include <vector>
#include "Curve.h"

namespace youngcad
{
    // Full circle in 3-D space.
    // Parameter: angle in radians [0, 2π].
    class Circle : public Curve
    {
    public:
        Circle(const Point& center, const Vector& normal, double radius);
        ~Circle() override;
        Circle(const Circle&);
        Circle& operator=(const Circle&);
        Circle(Circle&&) noexcept;
        Circle& operator=(Circle&&) noexcept;

        Point  center() const;
        Vector normal() const;
        double radius() const;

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


