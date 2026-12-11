#pragma once

#include <memory>
#include <vector>
#include "Curve.h"

namespace youngcad
{
    // Piecewise curve: each segment is either a straight line or an arc.
    // The arc shape is encoded as a bulge value per segment:
    //
    //   bulge = tan(theta/4)
    //
    // where theta is the signed included angle of the arc
    // (positive = CCW, negative = CW, 0 = straight line).
    //
    // Segments are indexed 0 .. nbVertices()-2.
    // bulge(i) defines the arc from vertex(i) to vertex(i+1).
    //
    // Parameter: arc-length from first vertex [0, totalLength].
    class Polyline : public Curve
    {
    public:
        // Construct from vertices; all segments are straight lines.
        explicit Polyline(const std::vector<Point>& pts);

        // Construct with per-segment bulge values.
        // bulges.size() must equal pts.size()-1 (one value per segment).
        Polyline(const std::vector<Point>& pts, const std::vector<double>& bulges);

        ~Polyline() override;
        Polyline(const Polyline&);
        Polyline& operator=(const Polyline&);
        Polyline(Polyline&&) noexcept;
        Polyline& operator=(Polyline&&) noexcept;

        // ---- Vertex access --------------------------------------------------
        int    nbVertices() const;
        Point  vertex(int i) const;        // 0-based
        double segBulge(int i) const;      // bulge for segment i->i+1
        int    nbSegments() const;         // = nbVertices()-1

        void addVertex(const Point& pt, double bulge = 0.0);
        void setSegBulge(int segIdx, double bulge);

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
        std::unique_ptr<Curve> offset(double d, const Vector& ref) const override;
        std::unique_ptr<Curve> extend(double newParam)             const override;
        std::vector<std::unique_ptr<Curve>> explode()              const override;
        std::vector<Point> discretize(int nPoints)                 const override;
        std::vector<Point> discretize(double maxDeflection)        const override;

    private:
        struct Impl;
        std::unique_ptr<Impl> m_impl;
    };
}
