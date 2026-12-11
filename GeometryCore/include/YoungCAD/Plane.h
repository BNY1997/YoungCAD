#pragma once

#include <cmath>
#include "Vector.h"
#include "Point.h"

namespace youngcad
{
    class Plane
    {
    public:
        Plane(const Point& origin, const Vector& normal)
            : origin_(origin), normal_(normal.normalized()) {}

        const Point&  origin() const noexcept { return origin_; }
        const Vector& normal() const noexcept { return normal_; }
        void setOrigin(const Point& p)  noexcept { origin_ = p; }
        void setNormal(const Vector& n) noexcept { normal_ = n.normalized(); }

        // ── Distance & containment ────────────────────────────────────────────
        /// Signed distance (positive = normal side).
        double distanceTo(const Point& pt) const noexcept
        {
            return (pt - origin_).dot(normal_);
        }
        bool contains(const Point& pt, double tol = 1e-6) const noexcept
        {
            return std::abs(distanceTo(pt)) <= tol;
        }

        // ── Projection ────────────────────────────────────────────────────────
        Point projectPoint(const Point& pt) const noexcept
        {
            return pt - normal_ * distanceTo(pt);
        }

        // ── Local coordinate system (right-hand: xAxis × yAxis = normal) ──────
        /// An arbitrary unit vector in the plane (u-axis).
        Vector xAxis() const noexcept
        {
            const Vector ref = (std::abs(normal_.x()) < 0.9)
                             ? Vector(1, 0, 0) : Vector(0, 1, 0);
            return normal_.cross(ref).normalized();
        }
        /// v-axis = normal × xAxis, completing the right-hand frame.
        Vector yAxis() const noexcept { return normal_.cross(xAxis()); }

        // ── Flip ──────────────────────────────────────────────────────────────
        void  flip()  noexcept { normal_ = -normal_; }
        Plane flipped() const noexcept { return Plane(origin_, -normal_); }

        // Legacy names
        const Point&  originPoint() const noexcept { return origin_; }
        void setPoint(const Point& p)  noexcept { origin_ = p; }

    private:
        Point  origin_;
        Vector normal_;
    };
}