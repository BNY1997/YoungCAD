#pragma once

#include <cmath>
#include "Vector.h"

namespace youngcad
{
    class Point
    {
    public:
        Point(double x = 0.0, double y = 0.0, double z = 0.0) noexcept
            : x_(x), y_(y), z_(z) {}
        Point(const Point&) noexcept = default;
        Point& operator=(const Point&) noexcept = default;
        ~Point() = default;

        // ── Accessors ──────────────────────────────────────────────────────────
        double x() const noexcept { return x_; }
        double y() const noexcept { return y_; }
        double z() const noexcept { return z_; }
        void setX(double v) noexcept { x_ = v; }
        void setY(double v) noexcept { y_ = v; }
        void setZ(double v) noexcept { z_ = v; }

        // ── Distance & equality ───────────────────────────────────────────────
        double distanceTo(const Point& pt) const noexcept
        {
            return std::sqrt((x_-pt.x_)*(x_-pt.x_) +
                             (y_-pt.y_)*(y_-pt.y_) +
                             (z_-pt.z_)*(z_-pt.z_));
        }
        bool isEqual(const Point& pt, double tol = 1e-6) const noexcept
        {
            return distanceTo(pt) <= tol;
        }

        // ── Point ± Vector → new Point (const, return by value) ──────────────
        Point operator+(const Vector& v) const noexcept
        {
            return Point(x_ + v.x(), y_ + v.y(), z_ + v.z());
        }
        Point operator-(const Vector& v) const noexcept
        {
            return Point(x_ - v.x(), y_ - v.y(), z_ - v.z());
        }
        Point& operator+=(const Vector& v) noexcept
        { x_ += v.x(); y_ += v.y(); z_ += v.z(); return *this; }
        Point& operator-=(const Vector& v) noexcept
        { x_ -= v.x(); y_ -= v.y(); z_ -= v.z(); return *this; }

        // ── Point - Point → Vector ────────────────────────────────────────────
        Vector operator-(const Point& pt) const noexcept
        {
            return Vector(x_ - pt.x_, y_ - pt.y_, z_ - pt.z_);
        }

        bool operator==(const Point& rhs) const noexcept
        {
            constexpr double tol = 1e-10;
            return std::abs(x_ - rhs.x_) <= tol &&
                   std::abs(y_ - rhs.y_) <= tol &&
                   std::abs(z_ - rhs.z_) <= tol;
        }
        bool operator!=(const Point& rhs) const noexcept { return !(*this == rhs); }

        // Legacy compatibility
        double getDistance(const Point& pt) const noexcept { return distanceTo(pt); }

    private:
        double x_, y_, z_;
    };
}
